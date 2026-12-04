import os
import re
import sys
import time
import glob
import subprocess
from datetime import datetime
import serial
import serial.tools.list_ports
import openpyxl
from openpyxl.styles import Font, PatternFill, Alignment, Border, Side

# ==============================================================================
# 1. PATHS & HARDWARE CONFIGURATION
# ==============================================================================
# Automatically finds C:\xmc4700_i2c_auto even though this script is inside a subfolder
SCRIPT_DIR  = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT   = os.path.dirname(SCRIPT_DIR)
BUILD_DIR   = os.path.join(REPO_ROOT, "build")
REPORTS_DIR = os.path.join(SCRIPT_DIR, "reports")

COM_PORT    = None          # Leave None to auto-detect J-Link COM port, or set e.g. "COM5"
BAUD_RATE   = 19200        # Must match UART baud rate in src/uart.c
MCU_DEVICE  = "XMC4700-2048"
JLINK_EXE   = "JLink.exe"   # Or full path e.g. r"C:\Program Files\SEGGER\JLink\JLink.exe"
TIMEOUT_S   = 15.0          # Max seconds to wait per test binary

INCLUDE_WP  = ("--include-wp" in sys.argv)   # Skips Write_Protect unless --include-wp is passed
SKIP_GIT    = ("--no-git" in sys.argv)       # Pass --no-git to skip git pull


# ==============================================================================
# 2. STEP 1 & 2: PULL LATEST CODE FROM GITHUB & COMPILE ALL .ELF BINARIES
# ==============================================================================
def run_command(cmd, step_label):
    print(f"\n=== {step_label}: {' '.join(cmd)} ===")
    result = subprocess.run(cmd, cwd=REPO_ROOT, capture_output=True, text=True)
    if result.stdout:
        print(result.stdout.strip())
    if result.returncode != 0:
        if result.stderr:
            print(result.stderr.strip())
        raise RuntimeError(f"{step_label} failed (exit code {result.returncode})")


def pull_and_compile():
    if not SKIP_GIT:
        run_command(["git", "pull", "origin", "main"], "Step 1: Pull Latest Code from GitHub")
    run_command(["make", "clean"], "Step 2a: Clean Old Build Artifacts")
    run_command(["make"], "Step 2b: Compile All 13 Standalone Test .elf Binaries")


# ==============================================================================
# 3. STEP 3: DETECT XMC4700 COM PORT & FLASH EACH .ELF VIA SEGGER J-LINK
# ==============================================================================
def find_xmc_com_port():
    if COM_PORT:
        return COM_PORT
    ports = list(serial.tools.list_ports.comports())
    for p in ports:
        desc = (p.description or "").upper()
        if "JLINK" in desc or "J-LINK" in desc or "CDC" in desc or "INFINEON" in desc:
            return p.device
    if len(ports) == 1:
        return ports[0].device

    print("Available COM ports on this PC:")
    for p in ports:
        print(f"  {p.device}: {p.description}")
    raise RuntimeError("Could not auto-detect XMC4700 COM port. Set COM_PORT = 'COMx' at the top of this file.")


def flash_and_run_elf(elf_path):
    abs_elf = os.path.abspath(elf_path).replace("\\", "/")
    jlink_cmd_path = os.path.join(SCRIPT_DIR, "temp_flash.jlink")

    # Temporary J-Link commander sequence: reset -> halt -> flash .elf -> reset -> run -> quit
    with open(jlink_cmd_path, "w", encoding="ascii") as f:
        f.write("r\n")
        f.write("h\n")
        f.write(f'loadfile "{abs_elf}"\n')
        f.write("r\n")
        f.write("g\n")
        f.write("q\n")

    cmd = [
        JLINK_EXE,
        "-device", MCU_DEVICE,
        "-if", "SWD",
        "-speed", "4000",
        "-autoconnect", "1",
        "-ExitOnError", "1",
        "-CommandFile", jlink_cmd_path,
    ]
    res = subprocess.run(cmd, cwd=SCRIPT_DIR, capture_output=True, text=True)
    if os.path.exists(jlink_cmd_path):
        os.remove(jlink_cmd_path)

    if res.returncode != 0 or "Cannot connect to target" in res.stdout:
        print(res.stdout)
        print(res.stderr)
        raise RuntimeError(f"J-Link flashing failed for {elf_path}")


# ==============================================================================
# 4. STEP 4: CAPTURE UART OUTPUT & READ test_pass_flag (1 = PASS, 0 = FAIL)
# ==============================================================================
def run_single_test(ser, elf_path):
    test_name = os.path.splitext(os.path.basename(elf_path))[0]
    print("\n------------------------------------------------------------")
    print(f"Flashing & Executing: {test_name}")

    ser.reset_input_buffer()
    start_time = time.time()
    flash_and_run_elf(elf_path)

    uart_lines = []
    flag_value = None
    suite_done = False

    while (time.time() - start_time) < TIMEOUT_S:
        raw = ser.readline()
        if not raw:
            continue
        line = raw.decode("utf-8", errors="replace").strip()
        if line:
            uart_lines.append(line)
            print(f"  [UART] {line}")

        # Looks for "TEST_FLAG:<TestName>:1" or "TEST_FLAG:<TestName>:0"
        match = re.search(r"TEST_FLAG:([^:]+):([01])", line)
        if match:
            flag_value = int(match.group(2))

        if "SUITE_COMPLETE" in line:
            suite_done = True
            break

    elapsed_s = round(time.time() - start_time, 2)

    if flag_value == 1:
        verdict = "PASS"
    elif flag_value == 0:
        verdict = "FAIL"
    else:
        flag_value = 0
        verdict = "TIMEOUT (NO FLAG)" if not suite_done else "ERROR (NO FLAG)"

    print(f"==> Result: {test_name} = {verdict} (test_pass_flag = {flag_value}, {elapsed_s}s)")
    return {
        "test_name": test_name,
        "elf_file": os.path.basename(elf_path),
        "flag": flag_value,
        "status": verdict,
        "duration_s": elapsed_s,
        "log": "\n".join(uart_lines),
    }


# ==============================================================================
# 5. STEP 5: EXPORT COLOR-CODED EXCEL TEST REPORT
# ==============================================================================
def save_excel_report(results, port_name):
    os.makedirs(REPORTS_DIR, exist_ok=True)
    timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    excel_path = os.path.join(REPORTS_DIR, f"I2C_Test_Report_{timestamp}.xlsx")

    wb = openpyxl.Workbook()
    ws = wb.active
    ws.title = "I2C Test Results"

    hdr_fill  = PatternFill(start_color="1F4E78", end_color="1F4E78", fill_type="solid")
    hdr_font  = Font(color="FFFFFF", bold=True, size=11)
    pass_fill = PatternFill(start_color="C6EFCE", end_color="C6EFCE", fill_type="solid")
    pass_font = Font(color="006100", bold=True)
    fail_fill = PatternFill(start_color="FFC7CE", end_color="FFC7CE", fill_type="solid")
    fail_font = Font(color="9C0006", bold=True)
    thin_side = Side(style="thin", color="BFBFBF")
    border    = Border(left=thin_side, right=thin_side, top=thin_side, bottom=thin_side)

    ws["A1"] = "XMC4700 Bare-Metal I2C Automated Test Execution Report"
    ws["A1"].font = Font(bold=True, size=14, color="1F4E78")
    ws["A2"] = f"Date/Time: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')} | Target: {MCU_DEVICE} | Port: {port_name}"

    passed_count = sum(1 for r in results if r["flag"] == 1)
    failed_count = len(results) - passed_count
    ws["A3"] = f"Total Tests Run: {len(results)} | Passed: {passed_count} | Failed: {failed_count}"
    ws["A3"].font = Font(bold=True)

    headers = ["#", "Test Case Name", "ELF Binary", "test_pass_flag", "Status", "Duration (s)", "Full UART Log"]
    header_row = 5
    for col_idx, heading in enumerate(headers, start=1):
        cell = ws.cell(row=header_row, column=col_idx, value=heading)
        cell.fill = hdr_fill
        cell.font = hdr_font
        cell.alignment = Alignment(horizontal="center", vertical="center")
        cell.border = border

    for idx, r in enumerate(results, start=1):
        row_num = header_row + idx
        row_values = [idx, r["test_name"], r["elf_file"], r["flag"], r["status"], r["duration_s"], r["log"]]
        for col_idx, val in enumerate(row_values, start=1):
            clean_val = re.sub(r"[\x00-\x08\x0b\x0c\x0e-\x1f]", "", str(val)) if isinstance(val, str) else val; cell = ws.cell(row=row_num, column=col_idx, value=clean_val)
            cell.border = border
            if col_idx in (1, 4, 5, 6):
                cell.alignment = Alignment(horizontal="center", vertical="center")
            else:
                cell.alignment = Alignment(horizontal="left", vertical="center", wrap_text=(col_idx == 7))

        flag_cell   = ws.cell(row=row_num, column=4)
        status_cell = ws.cell(row=row_num, column=5)
        if r["flag"] == 1:
            flag_cell.fill = pass_fill
            flag_cell.font = pass_font
            status_cell.fill = pass_fill
            status_cell.font = pass_font
        else:
            flag_cell.fill = fail_fill
            flag_cell.font = fail_font
            status_cell.fill = fail_fill
            status_cell.font = fail_font

    ws.column_dimensions["A"].width = 6
    ws.column_dimensions["B"].width = 34
    ws.column_dimensions["C"].width = 36
    ws.column_dimensions["D"].width = 16
    ws.column_dimensions["E"].width = 18
    ws.column_dimensions["F"].width = 14
    ws.column_dimensions["G"].width = 65

    wb.save(excel_path)
    print("\n============================================================")
    print(f"Excel Report Generated: {excel_path}")
    print(f"Final Summary: {passed_count}/{len(results)} PASSED | {failed_count} FAILED")
    print("============================================================")


# ==============================================================================
# 6. MAIN AUTOMATION ENTRY POINT
# ==============================================================================
def main():
    pull_and_compile()

    elf_files = sorted(glob.glob(os.path.join(BUILD_DIR, "*.elf")))
    if not INCLUDE_WP:
        elf_files = [e for e in elf_files if "Write_Protect" not in os.path.basename(e)]

    if not elf_files:
        raise RuntimeError(f"No .elf files found inside {BUILD_DIR}!")

    port_name = find_xmc_com_port()
    print(f"\n=== Step 3: Opening Serial Port {port_name} @ {BAUD_RATE} baud ===")

    all_results = []
    with serial.Serial(port_name, BAUD_RATE, timeout=0.2) as ser:
        time.sleep(0.5)
        for elf in elf_files:
            all_results.append(run_single_test(ser, elf))

    save_excel_report(all_results, port_name)


if __name__ == "__main__":
    main()

