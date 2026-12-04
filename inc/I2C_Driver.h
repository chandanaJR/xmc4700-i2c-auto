/*
 * iic.h
 *
 * XMC4700 USIC1_CH1 register level I2C driver (single header:
 * register / bit definitions + function prototypes).
 *
 *  SDA = P3.15, SCL = P0.13
 */

#ifndef IIC_H_
#define IIC_H_

#include <stdint.h>


//USB RESET CONTROL

#define PRSET2      (*(volatile uint32_t*)0x50004428)
#define PRCLR2      (*(volatile uint32_t*)0x5000442C)
#define PRSTAT2     (*(volatile uint32_t*)0x50004424)


#define SCU_BASE	(0x50004000UL)

#ifndef PORT0_BASE
#define PORT0_BASE  (0x48028000UL)
#endif

#define CLKSET 		(*(volatile uint32_t*)(SCU_BASE + 0x0604))
#define CLKCLR 		(*(volatile uint32_t*)(SCU_BASE + 0x0608))
#define SYSCLKCR	(*(volatile uint32_t*)(SCU_BASE + 0x060C))

//clock Gating
#define CGATCLR2    (*(volatile uint32_t*)(SCU_BASE + 0x0660))
#define CGATSTAT2   (*(volatile uint32_t*)(SCU_BASE + 0x0658))
#define CLKSTAT     (*(volatile uint32_t*)(SCU_BASE + 0x0600))


#define OSCHPSTAT	(*(volatile uint32_t*)(SCU_BASE + 0x0700))
#define OSCHPCTRL	(*(volatile uint32_t*)(SCU_BASE + 0x0704))

#define PLLCON0		(*(volatile uint32_t*)(SCU_BASE + 0x0714))
#define PLLCON1		(*(volatile uint32_t*)(SCU_BASE + 0x0718))
#define PLLCON2		(*(volatile uint32_t*)(SCU_BASE + 0x071C))

#define PLLSTAT		(*(volatile uint32_t*)(SCU_BASE + 0x0710))


#define EXTCLKCR 	(*(volatile uint32_t*)(SCU_BASE + 0x0628))

#define P0_IOCR8 	(*(volatile uint32_t*)(0x48028018))
#define P0_HWSEL 	(*(volatile uint32_t*)(0x48028074))
#define P0_PDR1 	(*(volatile uint32_t*)(PORT0_BASE + 0x0044U))


/* PLL CONFIG VALUE */

#define XTAL_FREQ	(12000000UL)
#define CR_CLK_100_150MHZ (0x1U)   // CR=1 -> HCLK/62 for MDC

#define PDIV_VAL	(1U)
#define NDIV_VAL	(47U)
#define K2DIV_VAL	(1U)
#define SYSDIV_POS   (0U)
#define SYSDIV_MASK  (0xFFU << SYSDIV_POS)



/* Bit Position */

#define SYSSEL_POS			(16U)
#define OSC_STABLE_POS		(0U)
#define USB_PLL_LOCK_POS	(7U)
#define USB_SEL_POS			(16U)

#define PDIV_POS 			(24U)
#define NDIV_POS			(8U)
#define K2_POS				(16U)

#define PINSEL_POS			(0U)


#define VCOBYP_POS			(0U)
#define VCOBYST_POS			(0U)
#define VCOLOCK_POS			(2U)
#define VCOPWD_POS			(1U)
#define PLLPWD_POS			(16U)
#define FINDIS_POS			(4U)
#define RESLD_POS			(18U)

#define PLLLV_POS			(7U)
#define PLLHV_POS			(8U)

#define ECKSEL_POS			(0U)
#define ECKDIV_POS			(16U)

#define PC8_POS				(3U)

#define HWSEL8_POS			(16U)
#define PDR1_8_POS			(0U)




/* Masks value */

#define SYSSEL_MASK			(0x1U << SYSSEL_POS)
#define PDIV_MASK 			(0xFU << PDIV_POS)
#define NDIV_MASK			(0x7FU << NDIV_POS)
#define K2_MASK				(0x7FU << K2_POS)

#define PINSEL_MASK			(0x1U << PINSEL_POS)

#define VCOBYP_MASK			(0x1U << VCOBYP_POS)
#define VCOBYST_MASK		(0x1U << VCOBYST_POS)
#define VCOPWD_MASK			(0x1U << VCOPWD_POS)
#define FINDIS_MASK			(0x1U << FINDIS_POS)
#define PLLPWD_MASK			(0x1U << PLLPWD_POS)
#define VCOLOCK_MASK		(0x1U << VCOLOCK_POS)
#define RESLD_MASK			(0x1U << RESLD_POS)
#define PLLLV_MASK			(0x1U << PLLLV_POS)
#define PLLHV_MASK			(0x1U << PLLHV_POS)



#define ECKSEL_MASK 		(0x3U << ECKSEL_POS)
#define ECKDIV_MASK 		(0x1FF << ECKDIV_POS)

#define PC8_MASK			(0x1FU << PC8_POS)

#define HWSEL8_MASK			(0x3U << HWSEL8_POS)

#define ECKSEL_PLL_CLOCK	(0x3U)
#define ECKSEL_SYS_CLOCK	(0x0U)

#define P0_8_ALT1_OUTPUT   	(0x11U)
#define PDR1_8_MASK			(0x7U << PDR1_8_POS)

#define SOFTWARE_CONTROL   	(0x0U)


/* =========================================================
   USIC MODULE CLOCK GATING
   ========================================================= */

/* USIC1 CLOCK GATING */

#define CGATSTAT1   (*(volatile uint32_t*)(SCU_BASE + 0x064CU))
#define CGATSET1    (*(volatile uint32_t*)(SCU_BASE + 0x0650U))
#define CGATCLR1    (*(volatile uint32_t*)(SCU_BASE + 0x0654U))

#define USIC1_CLK_POS   (7U)
#define USIC1_CLK_MASK  (1U << USIC1_CLK_POS)

/* USIC1 Channel 1 Base Address */
#define USIC1_CH1_BASE  (0x48020200UL)


/* USIC1 CHANNEL 1 REGISTERS */

#define USIC1_CH1_CCFG   (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x004U))
#define USIC1_CH1_KSCFG  (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x00CU))

#define USIC1_CH1_FDR    (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x010U))
#define USIC1_CH1_BRG    (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x014U))

#define USIC1_CH1_DX0CR  (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x01CU))
#define USIC1_CH1_DX1CR  (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x020U))

#define USIC1_CH1_SCTR   (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x034U))
#define USIC1_CH1_TCSR   (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x038U))
#define USIC1_CH1_PCR    (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x03CU))

#define USIC1_CH1_CCR    (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x040U))
#define USIC1_CH1_PSR    (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x048U))
#define USIC1_CH1_PSCR   (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x04CU))


/* USIC1 RESET CONTROL */

#define PRSTAT1 (*(volatile uint32_t *)(SCU_BASE + 0x0418U))
#define PRSET1  (*(volatile uint32_t *)(SCU_BASE + 0x041CU))
#define PRCLR1  (*(volatile uint32_t *)(SCU_BASE + 0x0420U))

#define USIC1RS_POS  7U
#define USIC1RS_MASK (1U << USIC1RS_POS)

/* KSCFG BIT DEFINITIONS */

#define USIC_MODEN_POS       (0U)
#define USIC_BPMODEN_POS     (1U)

#define USIC_MODEN_MASK      (1U << USIC_MODEN_POS)
#define USIC_BPMODEN_MASK    (1U << USIC_BPMODEN_POS)

#define USIC_KERNEL_ENABLE   (USIC_MODEN_MASK | USIC_BPMODEN_MASK)

/* FDR register configuration */

#define FDR_DM_POS          (14U)
#define FDR_STEP_POS        (0U)

#define FDR_DM_MASK         (0x3U << FDR_DM_POS)
#define FDR_STEP_MASK       (0x3FFU << FDR_STEP_POS)

#define FDR_NORMAL_MODE     (0x1U << FDR_DM_POS)

#define FDR_STEP_VALUE      (880U)

#define FDR_CONFIG_VALUE    (FDR_NORMAL_MODE | FDR_STEP_VALUE)

/* USIC1 Channel 1 BRG register fields */

#define BRG_CLKSEL_POS       (0U)
#define BRG_CLKSEL_MASK      (0x3U << BRG_CLKSEL_POS)
#define BRG_CLKSEL_FDR       (0x0U << BRG_CLKSEL_POS)

#define BRG_TMEN_POS         (3U)
#define BRG_TMEN_MASK        (1U << BRG_TMEN_POS)

#define BRG_PPPEN_POS        (4U)
#define BRG_PPPEN_MASK       (1U << BRG_PPPEN_POS)

#define BRG_CTQSEL_POS       (6U)
#define BRG_CTQSEL_MASK      (0x3U << BRG_CTQSEL_POS)
#define BRG_CTQSEL_FDR       (0x0U << BRG_CTQSEL_POS)

#define BRG_PCTQ_POS         (8U)
#define BRG_PCTQ_MASK        (0x3U << BRG_PCTQ_POS)

#define BRG_DCTQ_POS         (10U)
#define BRG_DCTQ_MASK        (0x1FU << BRG_DCTQ_POS)
#define BRG_DCTQ_VALUE       (9U << BRG_DCTQ_POS)

#define BRG_PDIV_POS         (16U)
#define BRG_PDIV_MASK        (0x3FFU << BRG_PDIV_POS)

#define BRG_MCLKCFG_POS      (29U)
#define BRG_MCLKCFG_MASK     (1U << BRG_MCLKCFG_POS)

#define BRG_SCLKCFG_POS      (30U)
#define BRG_SCLKCFG_MASK     (0x3U << BRG_SCLKCFG_POS)

/* Standard mode: 100 kHz */
#define BRG_CONFIG_VALUE     (BRG_DCTQ_VALUE)

/* USIC1 Channel 1 - SCTR fields */

#define SCTR_WLE_POS       (24U)
#define SCTR_WLE_MASK      (0x1FU << SCTR_WLE_POS)
#define SCTR_WLE_VALUE     (7U << SCTR_WLE_POS)

#define SCTR_FLE_POS       (16U)
#define SCTR_FLE_MASK      (0x3FU << SCTR_FLE_POS)
#define SCTR_FLE_VALUE     (0x3FU << SCTR_FLE_POS)

#define SCTR_TRM_POS       (8U)
#define SCTR_TRM_MASK      (0x7U << SCTR_TRM_POS)
#define SCTR_TRM_VALUE     (0x3U << SCTR_TRM_POS)

#define SCTR_DOCFG_MASK    (0x3U << 6U)
#define SCTR_DSM_MASK      (0x3U << 2U)

#define SCTR_PDL_POS       (1U)
#define SCTR_PDL_MASK      (1U << SCTR_PDL_POS)
#define SCTR_PDL_VALUE     (1U << SCTR_PDL_POS)

#define SCTR_SDIR_POS      (0U)
#define SCTR_SDIR_MASK     (1U << SCTR_SDIR_POS)
#define SCTR_SDIR_VALUE    (1U << SCTR_SDIR_POS)

#define SCTR_CONFIG_VALUE  (SCTR_WLE_VALUE | \
                            SCTR_FLE_VALUE | \
                            SCTR_TRM_VALUE | \
                            SCTR_PDL_VALUE | \
                            SCTR_SDIR_VALUE)

/* TCSR Register Configuration */

#define TCSR_TDSSM_POS       (8U)
#define TCSR_TDSSM_MASK      (1U << TCSR_TDSSM_POS)
#define TCSR_TDSSM_VALUE     (1U << TCSR_TDSSM_POS)

#define TCSR_TDEN_POS        (10U)
#define TCSR_TDEN_MASK       (0x3U << TCSR_TDEN_POS)
#define TCSR_TDEN_VALUE      (0x1U << TCSR_TDEN_POS)

#define TCSR_TDVTR_MASK      (1U << 12U)

#define TCSR_CONFIG_VALUE    (TCSR_TDSSM_VALUE | \
                              TCSR_TDEN_VALUE)

/* DX0CR Register Configuration */

#define DX0CR_DSEL_POS       (0U)
#define DX0CR_DSEL_MASK      (0x7U << DX0CR_DSEL_POS)
#define DX0CR_DSEL_DX0A      (0x0U << DX0CR_DSEL_POS)

#define DX0CR_INSW_MASK      (1U << 4U)
#define DX0CR_DPOL_MASK      (1U << 8U)

#define DX0CR_CONFIG_VALUE   (DX0CR_DSEL_DX0A)

/* DX1CR Register Configuration */

#define DX1CR_DSEL_POS       (0U)
#define DX1CR_DSEL_MASK      (0x7U << DX1CR_DSEL_POS)
#define DX1CR_DSEL_DX1B      (0x1U << DX1CR_DSEL_POS)

#define DX1CR_DCEN_MASK      (1U << 3U)
#define DX1CR_INSW_MASK      (1U << 4U)
#define DX1CR_DFEN_MASK      (1U << 5U)
#define DX1CR_DSEN_MASK      (1U << 6U)
#define DX1CR_DPOL_MASK      (1U << 8U)

#define DX1CR_CONFIG_VALUE   (DX1CR_DSEL_DX1B)


/* CCR Register Configuration */

#define CCR_MODE_POS          (0U)
#define CCR_MODE_MASK         (0xFU << CCR_MODE_POS)
#define CCR_MODE_IIC          (0x4U << CCR_MODE_POS)

#define CCR_HPCEN_MASK        (0x3U << 6U)
#define CCR_PM_MASK           (0x3U << 8U)

#define CCR_CONFIG_VALUE      (CCR_MODE_IIC)

/* PCR Register Configuration (IIC mode) */

#define PCR_HDEL_POS         (26U)
#define PCR_HDEL_MASK        (0xFU << PCR_HDEL_POS)
#define PCR_HDEL_VALUE       (1U << PCR_HDEL_POS)    /* HDEL = 1 */

#define PCR_STIM_POS         (17U)
#define PCR_STIM_MASK        (1U << PCR_STIM_POS)    /* 0 = 100 kHz, 1 = 400 kHz */

#define PCR_ACK00_MASK       (1U << 16U)
#define PCR_SLAD_MASK        (0xFFFFU)

/* Standard mode (STIM = 0), HDEL = 1 */
#define PCR_CONFIG_VALUE     (PCR_HDEL_VALUE)


/* USIC1 CHANNEL 1 - DATA BUFFER REGISTERS */

#define USIC1_CH1_TBUF00  (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x080U))
#define USIC1_CH1_TBUF04  (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x090U))
#define USIC1_CH1_RBUF    (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x054U))
#define USIC1_CH1_RBUFSR  (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x050U))
//#define USIC1_CH1_TRBSR   (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x114U))

#define USIC1_CH1_TBUF06  (*(volatile uint32_t *)(USIC1_CH1_BASE + 0x098U))


#define IIC_PSR_ARL_MASK (1U << 6U)
#define IIC_PSR_ACK_POS   (9U)
#define IIC_PSR_ACK_MASK  (1U << IIC_PSR_ACK_POS)

#define IIC_PSR_ERR_MASK  (1U << 8U)
#define IIC_PSR_WTDF_MASK (1U << 1U)    /* was bit 2 */
#define IIC_PSR_SCR_MASK  (1U << 2U)    /* was bit 4 */
#define IIC_PSR_PCR_MASK  (1U << 4U)    /* was bit 5 */
#define IIC_PSR_NACK_MASK (1U << 5U)    /* new */


/* GPIO REGISTERS FOR I2C */

#define P0_IOCR12  (*(volatile uint32_t *)(0x4802801CUL))

#define PORT3_BASE (0x48028300UL)
#define P3_IOCR12  (*(volatile uint32_t *)(PORT3_BASE + 0x001CUL))

/* I2C GPIO PIN CONFIGURATION */

/* P3.15 - SDA */
#define P3_15_PC_POS   (27U)
#define P3_15_PC_MASK  (0x1FU << P3_15_PC_POS)
#define P3_15_PC_I2C   (0x1AU << P3_15_PC_POS)

/* P0.13 - SCL */
#define P0_13_PC_POS   (11U)
#define P0_13_PC_MASK  (0x1FU << P0_13_PC_POS)
#define P0_13_PC_I2C   (0x1AU << P0_13_PC_POS)


/* ================================================================
 * PIN INPUT REGISTERS (used by IIC_Pin_Level_Debug)
 * ================================================================ */

#define P3_IN (*(volatile uint32_t*)(0x48028300UL + 0x24U))
#define P0_IN (*(volatile uint32_t*)(0x48028000UL + 0x24U))


/* ================================================================
 * DATA TRANSFER DEFINITIONS (write / read)
 * ================================================================ */

/* TBUF command: TDF code in bits [10:8], address or data byte in bits [7:0] */
#define IIC_TDF_SEND_DATA        (0x0U << 8U)
#define IIC_TDF_RX_ACK           (0x2U << 8U)    /* receive byte, send ACK  */
#define IIC_TDF_RX_NACK          (0x3U << 8U)    /* receive byte, send NACK */
#define IIC_TDF_START            (0x4U << 8U)
#define IIC_TDF_RESTART          (0x5U << 8U)
#define IIC_TDF_STOP             (0x6U << 8U)

/* Extra PSR / PSCR flags (same bit positions in PSR and PSCR) */
#define IIC_PSR_RIF_MASK         (1U << 14U)     /* receive indication       */
#define IIC_PSR_AIF_MASK         (1U << 15U)     /* alternative receive ind. */
#define IIC_PSCR_CLEAR_FLAGS     (0x3FEU)        /* SCR RSCR PCR NACK ARL ... */

/* TCSR.TDV: 1 = a word is waiting in TBUF */
#define IIC_TCSR_TDV_MASK        (1U << 7U)

/* Polling time-out (loop counts) */
#define IIC_TRANSFER_TIMEOUT     (1000000U)

/* Return codes of the transfer functions */
#define IIC_ST_OK                (0U)
#define IIC_ST_NACK_ADDR         (1U)    /* slave did not ACK its address   */
#define IIC_ST_NACK_DATA         (2U)    /* slave did not ACK a data byte   */
#define IIC_ST_TIMEOUT           (3U)
#define IIC_ST_ARB_LOST          (4U)
#define IIC_ST_PROTOCOL          (5U)    /* PSR.ERR or PSR.WTDF             */
#define IIC_ST_PARAM             (6U)    /* bad argument                    */

/* CPU cycle counter (DWT), used to measure the EEPROM write time */
#define IIC_DEMCR                (*(volatile uint32_t *)0xE000EDFCUL)
#define IIC_DWT_CTRL             (*(volatile uint32_t *)0xE0001000UL)
#define IIC_DWT_CYCCNT           (*(volatile uint32_t *)0xE0001004UL)
#define IIC_DEMCR_TRCENA_MASK    (1UL << 24U)
#define IIC_DWT_CYCCNTENA_MASK   (1UL << 0U)
#define IIC_CYCLES_PER_US        (144UL)


/* ================================================================
 * EEPROM DEFINITIONS (AT24C256C, A2 = A1 = A0 = GND, WP = GND)
 * ================================================================ */

#define IIC_EEPROM_ADDRESS_WRITE (0xA0U)         /* 1010 000 + W */
#define IIC_EEPROM_ADDRESS_READ  (0xA1U)         /* 1010 000 + R */
#define IIC_EEPROM_PAGE_SIZE     (64U)
#define IIC_EEPROM_SIZE          (32768U)
#define IIC_EEPROM_TWR_MAX_US    (5000UL)        /* datasheet: 5 ms max */

#define IIC_EEPROM_TEST_ADDRESS  (0x0100U)       /* page aligned */
#define IIC_EEPROM_TEST_LENGTH   (16U)

/* Multi-device & validation test suite definitions */
#define IIC_EEPROM_BASE_7BIT     (0x50U)
#define IIC_EEPROM_DEV0_7BIT     (0x50U)         /* A2=0, A1=0, A0=0 -> 0xA0/0xA1 */
#define IIC_EEPROM_DEV1_7BIT     (0x51U)         /* A2=0, A1=0, A0=1 -> 0xA2/0xA3 */
#define IIC_TEST_WRONG_ADDR_7BIT (0x20U)         /* 0x40/0x41 - unpopulated */

#define IIC_EEPROM_FIRST_ADDR    (0x0000U)
#define IIC_EEPROM_LAST_ADDR     (0x7FFFU)


/* ================================================================
 * FUNCTION PROTOTYPES
 * ================================================================ */

/* Register access helper functions */
uint32_t REG_read(volatile uint32_t *address);
void REG_write(volatile uint32_t *address, uint32_t value);
void REG_setbit(volatile uint32_t *address, uint32_t mask);
void REG_clearbit(volatile uint32_t *address, uint32_t mask);

/* Clock initialization */
void IIC_Clock_Init(void);

/* Clock register debugging */
void IIC_Clock_Debug(void);

void IIC_Module_Clock_Enable(void);

void IIC_Module_Reset_Release(void);
void IIC_Module_Reset_Debug(void);

void IIC_GPIO_Register_Debug(void);
void IIC_USIC_Register_Debug(void);

void IIC_Channel_Kernel_Enable(void);

void IIC_FDR_Init(void);
void IIC_BRG_Init(void);

void IIC_SCTR_Init(void);

void IIC_TCSR_Init(void);
void IIC_DX0CR_Init(void);
void IIC_DX1CR_Init(void);

void IIC_CCR_Init(void);

void IIC_SDA_GPIO_Init(void);
void IIC_SCL_GPIO_Init(void);
void IIC_Test_Start(void);

void IIC_Pin_Level_Debug(const char *);
void IIC_PCR_Init(void);
void IIC_PSR_Decode(const char *);

/* EEPROM address test: 0 = ACK + STOP ok, 1 = NACK/error, 2 = timeout */
uint8_t IIC_Check_EEPROM_ACK(void);


/* ---------------- Transfer helpers ---------------- */

void IIC_Cycle_Counter_Init(void);
uint32_t IIC_Get_Cycles(void);
void IIC_Clear_Flags(void);
uint8_t IIC_Wait_TBUF_Empty(void);
uint8_t IIC_Wait_Stop(void);
uint8_t IIC_Wait_ACK(uint8_t nack_status);
uint8_t IIC_Send_Address(uint32_t tdf, uint8_t address_byte);
uint8_t IIC_Send_Byte(uint8_t data);
uint8_t IIC_Receive_Byte(uint8_t send_ack, uint8_t *data);
uint8_t IIC_Send_Stop(void);
const char *IIC_Status_String(uint8_t status);

/* ---------------- EEPROM data write / read ---------------- */

uint8_t IIC_EEPROM_Probe(void);
uint8_t IIC_EEPROM_Write_Page(uint16_t mem_address, const uint8_t *data, uint8_t length);
uint8_t IIC_EEPROM_Write_Byte(uint16_t mem_address, uint8_t data);
uint8_t IIC_EEPROM_Ack_Poll(uint32_t *elapsed_us, uint32_t *polls);
uint8_t IIC_EEPROM_Read(uint16_t mem_address, uint8_t *buffer, uint8_t length);
uint8_t IIC_EEPROM_Test(void);

/* ---------------- Multi-device EEPROM helpers ---------------- */

uint8_t IIC_EEPROM_Probe_Dev(uint8_t dev_addr_7bit);
uint8_t IIC_EEPROM_Write_Page_Dev(uint8_t dev_addr_7bit, uint16_t mem_address,
                                  const uint8_t *data, uint8_t length);
uint8_t IIC_EEPROM_Write_Byte_Dev(uint8_t dev_addr_7bit, uint16_t mem_address, uint8_t data);
uint8_t IIC_EEPROM_Ack_Poll_Dev(uint8_t dev_addr_7bit, uint32_t *elapsed_us, uint32_t *polls);
uint8_t IIC_EEPROM_Read_Dev(uint8_t dev_addr_7bit, uint16_t mem_address,
                            uint8_t *buffer, uint8_t length);
uint8_t IIC_EEPROM_Read_Current_Dev(uint8_t dev_addr_7bit, uint8_t *buffer, uint8_t length);

/* ---------------- Full Validation Test Suite (0 = PASS, 1 = FAIL) ---------------- */

uint8_t IIC_Test_Single_Byte(void);
uint8_t IIC_Test_Page_Write_Read(void);
uint8_t IIC_Test_Address_Config(void);
uint8_t IIC_Test_NACK_Wrong_Address(void);
uint8_t IIC_Test_Two_Devices(void);
uint8_t IIC_Test_Write_Protect(void);
uint8_t IIC_Test_Current_Addr_Read(void);
uint8_t IIC_Test_Null_Zero_Params(void);
uint8_t IIC_Test_Mid_Write_Abort(void);
uint8_t IIC_Test_Back_To_Back_Burst(void);
uint8_t IIC_Test_Bit_Patterns(void);
uint8_t IIC_Run_All_Tests(void);
uint8_t IIC_Test_Slave_To_Slave_Copy(void);


#endif /* IIC_H_ */
