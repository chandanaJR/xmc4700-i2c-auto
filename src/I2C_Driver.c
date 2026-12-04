

#include <stdint.h>

#include "I2C_Driver.h"
#include <stdio.h>

/* =========================================================
   1. REGISTER ACCESS HELPER FUNCTIONS
   ========================================================= */

uint32_t REG_read(volatile uint32_t *address)
{
    return *address;
}

void REG_write(volatile uint32_t *address, uint32_t value)
{
    *address = value;
}

void REG_setbit(volatile uint32_t *address, uint32_t mask)
{
    *address |= mask;
}

void REG_clearbit(volatile uint32_t *address, uint32_t mask)
{
    *address &= ~mask;
}


/* =========================================================
   2. EXTERNAL OSCILLATOR INITIALIZATION
   ========================================================= */

static void Ext_Clock_Init(void)
{
    printf("\r\nChecking external crystal...\r\n");

    while (!(OSCHPSTAT & (1U << OSC_STABLE_POS)))
    {
        /* Wait until external crystal becomes stable */
    }

    printf("External crystal stable!\r\n");
}


/* =========================================================
   3. PLL CONFIGURATION
   ========================================================= */

static void PLL_Configure(void)
{
    printf("Configuring PLL...\r\n");

    /* Select backup clock during PLL configuration */
    REG_clearbit(&SYSCLKCR, SYSSEL_MASK);

    /* Prepare PLL */
    REG_setbit(&PLLCON0, VCOBYP_MASK);
    REG_setbit(&PLLCON0, VCOPWD_MASK);
    REG_setbit(&PLLCON0, PLLPWD_MASK);
    REG_setbit(&PLLCON0, FINDIS_MASK);

    /* Configure PLL divider values */
    PLLCON1 &= ~(PDIV_MASK | NDIV_MASK | K2_MASK);

    PLLCON1 |= (PDIV_VAL << PDIV_POS);
    PLLCON1 |= (NDIV_VAL << NDIV_POS);
    PLLCON1 |= (K2DIV_VAL << K2_POS);

    REG_clearbit(&PLLCON2, PINSEL_MASK);

    /* Enable PLL */
    REG_clearbit(&PLLCON0, FINDIS_MASK);
    REG_clearbit(&PLLCON0, PLLPWD_MASK);
    REG_clearbit(&PLLCON0, VCOPWD_MASK);
    REG_clearbit(&PLLCON0, VCOBYP_MASK);

    /* Request PLL lock */
    REG_setbit(&PLLCON0, RESLD_MASK);

    while (!(PLLSTAT & VCOLOCK_MASK))
    {
        /* Wait until PLL locks */
    }

    /* Switch system clock to PLL */
    REG_setbit(&SYSCLKCR, SYSSEL_MASK);

    /* Configure system clock divider */
    REG_clearbit(&SYSCLKCR, SYSDIV_MASK);

    printf("PLL locked successfully!\r\n");

    printf("PLL clock selected as system clock.\r\n");
}


/* =========================================================
   4. CLOCK INITIALIZATION
   ========================================================= */

void IIC_Clock_Init(void)
{
    printf("\r\n========== CLOCK INITIALIZATION ==========\r\n");

    Ext_Clock_Init();

    PLL_Configure();

    printf("Clock initialization completed.\r\n");
}


/* =========================================================
   5. CLOCK REGISTER DEBUG
   ========================================================= */

void IIC_Clock_Debug(void)
{
    printf("\r\n========== CLOCK DEBUG ==========\r\n");

    printf("SYSCLKCR = 0x%08lX\r\n",
                      (unsigned long)REG_read(&SYSCLKCR));

    printf("PLLCON0  = 0x%08lX\r\n",
                      (unsigned long)REG_read(&PLLCON0));

    printf("PLLCON1  = 0x%08lX\r\n",
                      (unsigned long)REG_read(&PLLCON1));

    printf("PLLCON2  = 0x%08lX\r\n",
                      (unsigned long)REG_read(&PLLCON2));

    printf("PLLSTAT  = 0x%08lX\r\n",
                      (unsigned long)REG_read(&PLLSTAT));

    printf("=================================\r\n");

}

void IIC_Module_Clock_Enable(void)
{
    printf("\r\nEnabling USIC1 module clock...\r\n");

    REG_write(&CGATCLR1, USIC1_CLK_MASK);

    if ((CGATSTAT1 & USIC1_CLK_MASK) == 0U)
    {
        printf("USIC1 module clock enabled!\r\n");
    }
    else
    {
        printf("ERROR: USIC1 clock is still gated!\r\n");
    }
}

void IIC_Module_Reset_Release(void)
{
    printf("\r\nReleasing USIC1 reset...\r\n");

    REG_write(&PRCLR1, USIC1RS_MASK);

    IIC_Module_Reset_Debug();
}

void IIC_Module_Reset_Debug(void)
{
    uint32_t status;

    status = REG_read(&PRSTAT1);

    printf("PRSTAT1 = 0x%08lX\r\n",
                      (unsigned long)status);

    if ((status & USIC1RS_MASK) == 0U)
    {
        printf("USIC1 reset RELEASED!\r\n");
    }
    else
    {
        printf("ERROR: USIC1 is still in RESET!\r\n");
    }
}

void IIC_Channel_Kernel_Enable(void)
{
    uint32_t status;

    printf("\r\nEnabling USIC1 Channel 1 kernel...\r\n");

    /* Enable MODEN using BPMODEN write protection */
    REG_write(&USIC1_CH1_KSCFG, USIC_KERNEL_ENABLE);

    /* Read back KSCFG to avoid pipeline effects */
    status = REG_read(&USIC1_CH1_KSCFG);

    printf("KSCFG = 0x%08lX\r\n",
                      (unsigned long)status);

    if ((status & USIC_MODEN_MASK) != 0U)
    {
        printf("USIC1 Channel 1 kernel ENABLED!\r\n");
    }
    else
    {
        printf("ERROR: Channel kernel is NOT enabled!\r\n");
    }
}

void IIC_FDR_Init(void)
{
    uint32_t status;

    printf("\r\nConfiguring FDR...\r\n");

    REG_write(&USIC1_CH1_FDR, FDR_CONFIG_VALUE);

    status = REG_read(&USIC1_CH1_FDR);

    printf("FDR = 0x%08lX\r\n",
                      (unsigned long)status);

    if ((status & (FDR_DM_MASK | FDR_STEP_MASK))
            == FDR_CONFIG_VALUE)
    {
        printf("FDR configuration successful!\r\n");
    }
    else
    {
        printf("ERROR: FDR configuration failed!\r\n");
    }
}

void IIC_BRG_Init(void)
{
    uint32_t status;

    printf("\r\nConfiguring BRG...\r\n");

    REG_write(&USIC1_CH1_BRG, BRG_CONFIG_VALUE);

    status = REG_read(&USIC1_CH1_BRG);

    printf("BRG = 0x%08lX\r\n",
                      (unsigned long)status);

    if ((status & (BRG_CLKSEL_MASK |
                   BRG_TMEN_MASK |
                   BRG_PPPEN_MASK |
                   BRG_CTQSEL_MASK |
                   BRG_PCTQ_MASK |
                   BRG_DCTQ_MASK |
                   BRG_PDIV_MASK |
                   BRG_MCLKCFG_MASK |
                   BRG_SCLKCFG_MASK))
        == BRG_CONFIG_VALUE)
    {
        printf("BRG configuration successful!\r\n");
    }
    else
    {
        printf("ERROR: BRG configuration failed!\r\n");
    }
}

void IIC_SCTR_Init(void)
{
    uint32_t status;
    uint32_t check_mask;

    printf("\r\nConfiguring SCTR...\r\n");

    REG_write(&USIC1_CH1_SCTR, SCTR_CONFIG_VALUE);

    status = REG_read(&USIC1_CH1_SCTR);

    printf("SCTR = 0x%08lX\r\n",
                      (unsigned long)status);

    check_mask = SCTR_WLE_MASK |
                 SCTR_FLE_MASK |
                 SCTR_TRM_MASK |
                 SCTR_DOCFG_MASK |
                 SCTR_DSM_MASK |
                 SCTR_PDL_MASK |
                 SCTR_SDIR_MASK;

    if ((status & check_mask) == SCTR_CONFIG_VALUE)
    {
        printf("SCTR configuration successful!\r\n");
    }
    else
    {
        printf("ERROR: SCTR configuration failed!\r\n");
    }
}

void IIC_TCSR_Init(void)
{
    uint32_t status;
    uint32_t check_mask;

    printf("\r\nConfiguring TCSR...\r\n");

    REG_write(&USIC1_CH1_TCSR, TCSR_CONFIG_VALUE);

    status = REG_read(&USIC1_CH1_TCSR);

    printf("TCSR = 0x%08lX\r\n",
                      (unsigned long)status);

    check_mask = TCSR_TDSSM_MASK |
                 TCSR_TDEN_MASK |
                 TCSR_TDVTR_MASK;

    if ((status & check_mask) == TCSR_CONFIG_VALUE)
    {
        printf("TCSR configuration successful!\r\n");
    }
    else
    {
        printf("ERROR: TCSR configuration failed!\r\n");
    }
}

void IIC_DX0CR_Init(void)
{
    uint32_t status;
    uint32_t check_mask;

    printf("\r\nConfiguring DX0CR (SDA input)...\r\n");

    REG_write(&USIC1_CH1_DX0CR, DX0CR_CONFIG_VALUE);

    status = REG_read(&USIC1_CH1_DX0CR);

    printf("DX0CR = 0x%08lX\r\n",
                      (unsigned long)status);

    check_mask = DX0CR_DSEL_MASK |
                 DX0CR_INSW_MASK |
                 DX0CR_DPOL_MASK;

    if ((status & check_mask) == DX0CR_CONFIG_VALUE)
    {
        printf("DX0CR configuration successful!\r\n");
    }
    else
    {
        printf("ERROR: DX0CR configuration failed!\r\n");
    }
}


void IIC_DX1CR_Init(void)
{
    uint32_t status;
    uint32_t check_mask;

    printf("\r\nConfiguring DX1CR (SCL input)...\r\n");

    REG_write(&USIC1_CH1_DX1CR, DX1CR_CONFIG_VALUE);

    status = REG_read(&USIC1_CH1_DX1CR);

    printf("DX1CR = 0x%08lX\r\n",
                      (unsigned long)status);

    check_mask = DX1CR_DSEL_MASK |
                 DX1CR_DCEN_MASK |
                 DX1CR_INSW_MASK |
                 DX1CR_DFEN_MASK |
                 DX1CR_DSEN_MASK |
                 DX1CR_DPOL_MASK;

    if ((status & check_mask) == DX1CR_CONFIG_VALUE)
    {
        printf("DX1CR configuration successful!\r\n");
    }
    else
    {
        printf("ERROR: DX1CR configuration failed!\r\n");
    }
}

void IIC_PCR_Init(void)
{
    uint32_t status;
    uint32_t check_mask;

    printf("\r\nConfiguring PCR...\r\n");

    REG_write(&USIC1_CH1_PCR, PCR_CONFIG_VALUE);

    status = REG_read(&USIC1_CH1_PCR);

    printf("PCR = 0x%08lX\r\n", (unsigned long)status);

    check_mask = PCR_HDEL_MASK | PCR_STIM_MASK;

    if ((status & check_mask) == PCR_CONFIG_VALUE)
    {
        printf("PCR configuration successful!\r\n");
    }
    else
    {
        printf("ERROR: PCR configuration failed!\r\n");
    }
}

void IIC_PSR_Decode(const char *tag)
{
    uint32_t p = USIC1_CH1_PSR;
    printf("[%s] PSR=0x%08lX TCSR=0x%08lX\r\n", tag,
                      (unsigned long)p, (unsigned long)USIC1_CH1_TCSR);
    printf("  SLSEL=%lu WTDF=%lu SCR=%lu RSCR=%lu PCR=%lu NACK=%lu ARL=%lu SRR=%lu ERR=%lu ACK=%lu TBIF=%lu\r\n",
        (unsigned long)(p & 1U), (unsigned long)((p >> 1) & 1U),
        (unsigned long)((p >> 2) & 1U), (unsigned long)((p >> 3) & 1U),
        (unsigned long)((p >> 4) & 1U), (unsigned long)((p >> 5) & 1U),
        (unsigned long)((p >> 6) & 1U), (unsigned long)((p >> 7) & 1U),
        (unsigned long)((p >> 8) & 1U), (unsigned long)((p >> 9) & 1U),
        (unsigned long)((p >> 13) & 1U));
}

void IIC_CCR_Init(void)
{
    uint32_t status;
    uint32_t check_mask;

    printf("\r\nEnabling I2C protocol mode...\r\n");

    REG_write(&USIC1_CH1_CCR, CCR_CONFIG_VALUE);

    status = REG_read(&USIC1_CH1_CCR);

    printf("CCR = 0x%08lX\r\n",
                      (unsigned long)status);

    check_mask = CCR_MODE_MASK |
                 CCR_HPCEN_MASK |
                 CCR_PM_MASK;

    if ((status & check_mask) == CCR_CONFIG_VALUE)
    {
        printf("I2C protocol mode enabled successfully!\r\n");
    }
    else
    {
        printf("ERROR: CCR configuration failed!\r\n");
    }
}

void IIC_SDA_GPIO_Init(void)
{
    uint32_t status;
    uint32_t value;

    printf("\r\nConfiguring P3.15 as SDA...\r\n");

    /* Read current P3_IOCR12 value */
    value = REG_read(&P3_IOCR12);

    /* Clear PC15 field only */
    value &= ~P3_15_PC_MASK;

    /* Configure P3.15 as open-drain ALT2 */
    value |= P3_15_PC_I2C;

    /* Write updated value */
    REG_write(&P3_IOCR12, value);

    /* Read back for verification */
    status = REG_read(&P3_IOCR12);

    printf("P3_IOCR12 = 0x%08lX\r\n",
                      (unsigned long)status);

    if ((status & P3_15_PC_MASK) == P3_15_PC_I2C)
    {
        printf("P3.15 SDA configuration successful!\r\n");
    }
    else
    {
        printf("ERROR: P3.15 SDA configuration failed!\r\n");
    }
}

void IIC_SCL_GPIO_Init(void)
{
    uint32_t status;
    uint32_t value;

    printf("\r\nConfiguring P0.13 as SCL...\r\n");

    value = REG_read(&P0_IOCR12);
    value &= ~P0_13_PC_MASK;
    value |= P0_13_PC_I2C;
    REG_write(&P0_IOCR12, value);

    status = REG_read(&P0_IOCR12);

    printf("P0_IOCR12 = 0x%08lX\r\n",
                      (unsigned long)status);

    if ((status & P0_13_PC_MASK) == P0_13_PC_I2C)
        printf("P0.13 SCL configuration successful!\r\n");
    else
        printf("ERROR: P0.13 SCL configuration failed!\r\n");
}

uint8_t IIC_Check_EEPROM_ACK(void)
{
    uint32_t status;
    uint32_t timeout = 1000000U;
    uint32_t fail = IIC_PSR_NACK_MASK | IIC_PSR_ARL_MASK |
                    IIC_PSR_ERR_MASK | IIC_PSR_WTDF_MASK;

    printf("\r\nStarting EEPROM address test...\r\n");

    /* Clear all old flags: SCR, RSCR, PCR, NACK, ARL, ACK, ERR, WTDF */
    REG_write(&USIC1_CH1_PSCR, 0x3FEU);

    REG_write(&USIC1_CH1_TBUF00, 0x000004A0U);      /* START + 0xA0 */

    while (timeout > 0U)
    {
        status = REG_read(&USIC1_CH1_PSR);

        if ((status & IIC_PSR_ACK_MASK) != 0U)
        {
            printf("EEPROM ACK received!\r\n");

            REG_write(&USIC1_CH1_PSCR, IIC_PSR_PCR_MASK);
            REG_write(&USIC1_CH1_TBUF00, 0x00000600U);   /* STOP */

            timeout = 1000000U;
            while ((timeout > 0U) &&
                   ((REG_read(&USIC1_CH1_PSR) & IIC_PSR_PCR_MASK) == 0U))
            {
                timeout--;
            }
            printf("STOP %s.\r\n", (timeout > 0U) ? "sent" : "TIMEOUT");
            return 0U;                               /* 0 = OK */
        }

        if ((status & fail) != 0U)
        {
            printf("ERROR: no ACK, PSR=0x%08lX\r\n", (unsigned long)status);
            return 1U;
        }
        timeout--;
    }

    printf("ERROR: timeout, PSR=0x%08lX\r\n",
                      (unsigned long)REG_read(&USIC1_CH1_PSR));
    return 2U;
}

void IIC_Test_Start(void)
{
    uint32_t tbuf_value;

    // TDF = 100b: Generate START condition
    // TBUF[7:0] = 0xA0: EEPROM write address
    tbuf_value = (4U << 8U) | 0xA0U;

    printf("\r\nStarting I2C START test...\r\n");
    printf("TBUF value = 0x%08lX\r\n",
                      (unsigned long)tbuf_value);

    USIC1_CH1_TBUF00 = tbuf_value;

    printf("TCSR after TBUF = 0x%08lX\r\n",
                      (unsigned long)USIC1_CH1_TCSR);

    printf("PSR after TBUF = 0x%08lX\r\n",
                      (unsigned long)USIC1_CH1_PSR);

    printf("SCTR after TBUF = 0x%08lX\r\n",
                      (unsigned long)USIC1_CH1_SCTR);

    printf("START command written to TBUF!\r\n");
}

void IIC_GPIO_Register_Debug(void)
{
    uint32_t p0_value;
    uint32_t p3_value;

    p0_value = REG_read(&P0_IOCR12);
    p3_value = REG_read(&P3_IOCR12);

    printf("\r\n========== GPIO REGISTER DEBUG ==========\r\n");

    printf("P0_IOCR12 = 0x%08lX\r\n", (unsigned long)p0_value);
    printf("P3_IOCR12 = 0x%08lX\r\n", (unsigned long)p3_value);

    printf("=========================================\r\n");
}

void IIC_USIC_Register_Debug(void)
{
    printf("\r\n========== USIC1 CHANNEL 1 DEBUG ==========\r\n");

    printf("CCFG   = 0x%08lX\r\n", (unsigned long)USIC1_CH1_CCFG);
    printf("KSCFG  = 0x%08lX\r\n", (unsigned long)USIC1_CH1_KSCFG);

    printf("FDR    = 0x%08lX\r\n", (unsigned long)USIC1_CH1_FDR);
    printf("BRG    = 0x%08lX\r\n", (unsigned long)USIC1_CH1_BRG);

    printf("DX0CR  = 0x%08lX\r\n", (unsigned long)USIC1_CH1_DX0CR);
    printf("DX1CR  = 0x%08lX\r\n", (unsigned long)USIC1_CH1_DX1CR);

    printf("SCTR   = 0x%08lX\r\n", (unsigned long)USIC1_CH1_SCTR);
    printf("TCSR   = 0x%08lX\r\n", (unsigned long)USIC1_CH1_TCSR);
    printf("PCR    = 0x%08lX\r\n", (unsigned long)USIC1_CH1_PCR);

    printf("CCR    = 0x%08lX\r\n", (unsigned long)USIC1_CH1_CCR);
    printf("PSR    = 0x%08lX\r\n", (unsigned long)USIC1_CH1_PSR);

    printf("===========================================\r\n");
}


void IIC_Pin_Level_Debug(const char *tag)
{
    printf("[%s] P3.15=%lu P0.13=%lu DX0S=%lu DX1S=%lu PSR=0x%08lX TCSR=0x%08lX\r\n",
        tag,
        (unsigned long)((P3_IN >> 15) & 1U),
        (unsigned long)((P0_IN >> 13) & 1U),
        (unsigned long)((USIC1_CH1_DX0CR >> 15) & 1U),
        (unsigned long)((USIC1_CH1_DX1CR >> 15) & 1U),
        (unsigned long)USIC1_CH1_PSR,
        (unsigned long)USIC1_CH1_TCSR);
}


/* ================================================================
 * CPU CYCLE COUNTER (used to measure the EEPROM write time)
 * ================================================================ */

void IIC_Cycle_Counter_Init(void)
{
    IIC_DEMCR     |= IIC_DEMCR_TRCENA_MASK;
    IIC_DWT_CYCCNT = 0UL;
    IIC_DWT_CTRL  |= IIC_DWT_CYCCNTENA_MASK;
}


uint32_t IIC_Get_Cycles(void)
{
    return IIC_DWT_CYCCNT;
}


/* ================================================================
 * FLAG AND BUFFER HELPERS
 * ================================================================ */

/* Clear the old protocol flags: SCR, RSCR, PCR, NACK, ARL, ERR, ACK, WTDF */
void IIC_Clear_Flags(void)
{
    REG_write(&USIC1_CH1_PSCR, IIC_PSCR_CLEAR_FLAGS);
}


/* Wait until TBUF is free (TCSR.TDV = 0) so a new command can be written. */
uint8_t IIC_Wait_TBUF_Empty(void)
{
    uint32_t timeout = IIC_TRANSFER_TIMEOUT;

    while ((REG_read(&USIC1_CH1_TCSR) & IIC_TCSR_TDV_MASK) != 0U)
    {
        if (timeout-- == 0U)
        {
            printf("ERROR: TBUF not free, TCSR=0x%08lX PSR=0x%08lX\r\n",
                   (unsigned long)REG_read(&USIC1_CH1_TCSR),
                   (unsigned long)REG_read(&USIC1_CH1_PSR));
            return IIC_ST_TIMEOUT;
        }
    }

    return IIC_ST_OK;
}


/* Wait until the STOP condition has appeared on the bus (PSR.PCR). */
uint8_t IIC_Wait_Stop(void)
{
    uint32_t timeout = IIC_TRANSFER_TIMEOUT;

    while ((REG_read(&USIC1_CH1_PSR) & IIC_PSR_PCR_MASK) == 0U)
    {
        if (timeout-- == 0U)
        {
            printf("ERROR: STOP timeout, PSR=0x%08lX\r\n",
                   (unsigned long)REG_read(&USIC1_CH1_PSR));
            IIC_Clear_Flags();
            return IIC_ST_TIMEOUT;
        }
    }

    REG_write(&USIC1_CH1_PSCR, IIC_PSR_PCR_MASK);

    return IIC_ST_OK;
}


/*
 * Wait for the ACK bit of the byte that was just sent.
 * ACK      -> IIC_ST_OK
 * NACK     -> nack_status (the USIC master sends the STOP by itself, this
 *             function waits for it so the bus is idle when it returns)
 * other    -> arbitration lost / protocol error / timeout
 */
uint8_t IIC_Wait_ACK(uint8_t nack_status)
{
    uint32_t timeout = IIC_TRANSFER_TIMEOUT;
    uint32_t status;

    while (timeout > 0U)
    {
        status = REG_read(&USIC1_CH1_PSR);

        if ((status & IIC_PSR_ARL_MASK) != 0U)
        {
            IIC_Clear_Flags();
            return IIC_ST_ARB_LOST;
        }

        if ((status & (IIC_PSR_ERR_MASK | IIC_PSR_WTDF_MASK)) != 0U)
        {
            printf("ERROR: protocol error, PSR=0x%08lX\r\n", (unsigned long)status);
            IIC_Clear_Flags();
            return IIC_ST_PROTOCOL;
        }

        if ((status & IIC_PSR_NACK_MASK) != 0U)
        {
            (void)IIC_Wait_Stop();
            IIC_Clear_Flags();
            return nack_status;
        }

        if ((status & IIC_PSR_ACK_MASK) != 0U)
        {
            REG_write(&USIC1_CH1_PSCR, IIC_PSR_ACK_MASK);
            return IIC_ST_OK;
        }

        timeout--;
    }

    printf("ERROR: ACK timeout, PSR=0x%08lX\r\n",
           (unsigned long)REG_read(&USIC1_CH1_PSR));
    IIC_Clear_Flags();
    return IIC_ST_TIMEOUT;
}


/* ================================================================
 * BUILDING BLOCKS OF A TRANSFER
 * ================================================================ */

/*
 * START (tdf = IIC_TDF_START) or repeated START (tdf = IIC_TDF_RESTART)
 * followed by the address byte (7-bit address << 1 | R/W).
 * Waits for the slave ACK of the address.
 */
uint8_t IIC_Send_Address(uint32_t tdf, uint8_t address_byte)
{
    uint8_t status;

    status = IIC_Wait_TBUF_Empty();
    if (status != IIC_ST_OK)
    {
        return status;
    }

    REG_write(&USIC1_CH1_PSCR, IIC_PSR_ACK_MASK | IIC_PSR_NACK_MASK);
    REG_write(&USIC1_CH1_TBUF00, tdf | (uint32_t)address_byte);

    return IIC_Wait_ACK(IIC_ST_NACK_ADDR);
}


/* Send one data byte and wait for the slave ACK. */
uint8_t IIC_Send_Byte(uint8_t data)
{
    uint8_t status;

    status = IIC_Wait_TBUF_Empty();
    if (status != IIC_ST_OK)
    {
        return status;
    }

    REG_write(&USIC1_CH1_PSCR, IIC_PSR_ACK_MASK | IIC_PSR_NACK_MASK);
    REG_write(&USIC1_CH1_TBUF00, IIC_TDF_SEND_DATA | (uint32_t)data);

    return IIC_Wait_ACK(IIC_ST_NACK_DATA);
}


/*
 * Receive one byte from the slave.
 * send_ack = 1: master sends ACK (more bytes follow)
 * send_ack = 0: master sends NACK (this is the last byte)
 */
uint8_t IIC_Receive_Byte(uint8_t send_ack, uint8_t *data)
{
    uint32_t timeout = IIC_TRANSFER_TIMEOUT;
    uint32_t status;
    uint8_t  result;

    result = IIC_Wait_TBUF_Empty();
    if (result != IIC_ST_OK)
    {
        return result;
    }

    REG_write(&USIC1_CH1_PSCR, IIC_PSR_RIF_MASK | IIC_PSR_AIF_MASK);
    REG_write(&USIC1_CH1_TBUF00,
              (send_ack != 0U) ? IIC_TDF_RX_ACK : IIC_TDF_RX_NACK);

    while (timeout > 0U)
    {
        status = REG_read(&USIC1_CH1_PSR);

        if ((status & (IIC_PSR_RIF_MASK | IIC_PSR_AIF_MASK)) != 0U)
        {
            *data = (uint8_t)(REG_read(&USIC1_CH1_RBUF) & 0xFFU);
            REG_write(&USIC1_CH1_PSCR, IIC_PSR_RIF_MASK | IIC_PSR_AIF_MASK);
            return IIC_ST_OK;
        }

        if ((status & (IIC_PSR_ARL_MASK | IIC_PSR_ERR_MASK | IIC_PSR_WTDF_MASK)) != 0U)
        {
            printf("ERROR: receive failed, PSR=0x%08lX\r\n", (unsigned long)status);
            IIC_Clear_Flags();
            return IIC_ST_PROTOCOL;
        }

        timeout--;
    }

    printf("ERROR: receive timeout, PSR=0x%08lX\r\n",
           (unsigned long)REG_read(&USIC1_CH1_PSR));
    IIC_Clear_Flags();
    return IIC_ST_TIMEOUT;
}


/* Send the STOP condition and wait until it is on the bus. */
uint8_t IIC_Send_Stop(void)
{
    uint8_t status;

    REG_write(&USIC1_CH1_PSCR, IIC_PSR_PCR_MASK);

    status = IIC_Wait_TBUF_Empty();
    if (status != IIC_ST_OK)
    {
        return status;
    }

    REG_write(&USIC1_CH1_TBUF00, IIC_TDF_STOP);

    return IIC_Wait_Stop();
}


const char *IIC_Status_String(uint8_t status)
{
    switch (status)
    {
        case IIC_ST_OK:        return "OK";
        case IIC_ST_NACK_ADDR: return "NACK (address)";
        case IIC_ST_NACK_DATA: return "NACK (data)";
        case IIC_ST_TIMEOUT:   return "TIMEOUT";
        case IIC_ST_ARB_LOST:  return "ARBITRATION LOST";
        case IIC_ST_PROTOCOL:  return "PROTOCOL ERROR";
        case IIC_ST_PARAM:     return "BAD PARAMETER";
        default:               return "UNKNOWN";
    }
}


/* ================================================================
 * MULTI-DEVICE EEPROM HELPERS (7-bit device address parameter)
 * ================================================================ */

uint8_t IIC_EEPROM_Probe_Dev(uint8_t dev_addr_7bit)
{
    uint8_t status;
    uint8_t addr_w = (uint8_t)((dev_addr_7bit << 1U) & 0xFEU);

    IIC_Clear_Flags();

    status = IIC_Send_Address(IIC_TDF_START, addr_w);
    if (status != IIC_ST_OK)
    {
        return status;
    }

    return IIC_Send_Stop();
}


uint8_t IIC_EEPROM_Write_Page_Dev(uint8_t dev_addr_7bit, uint16_t mem_address,
                                  const uint8_t *data, uint8_t length)
{
    uint8_t  status;
    uint32_t i;
    uint8_t  addr_w = (uint8_t)((dev_addr_7bit << 1U) & 0xFEU);

    if ((data == (const uint8_t *)0) ||
        (length == 0U) ||
        (length > IIC_EEPROM_PAGE_SIZE) ||
        (mem_address >= IIC_EEPROM_SIZE) ||
        (((uint32_t)(mem_address % IIC_EEPROM_PAGE_SIZE) + length) > IIC_EEPROM_PAGE_SIZE))
    {
        printf("ERROR: bad write parameters (dev 0x%02X, address 0x%04X, length %u)\r\n",
               (unsigned int)dev_addr_7bit,
               (unsigned int)mem_address,
               (unsigned int)length);
        return IIC_ST_PARAM;
    }

    IIC_Clear_Flags();

    status = IIC_Send_Address(IIC_TDF_START, addr_w);
    if (status != IIC_ST_OK) { return status; }

    status = IIC_Send_Byte((uint8_t)((mem_address >> 8) & 0x7FU));   /* bit 7 = don't care */
    if (status != IIC_ST_OK) { return status; }

    status = IIC_Send_Byte((uint8_t)(mem_address & 0xFFU));
    if (status != IIC_ST_OK) { return status; }

    for (i = 0U; i < length; i++)
    {
        status = IIC_Send_Byte(data[i]);
        if (status != IIC_ST_OK) { return status; }
    }

    return IIC_Send_Stop();
}


uint8_t IIC_EEPROM_Write_Byte_Dev(uint8_t dev_addr_7bit, uint16_t mem_address, uint8_t data)
{
    return IIC_EEPROM_Write_Page_Dev(dev_addr_7bit, mem_address, &data, 1U);
}


uint8_t IIC_EEPROM_Ack_Poll_Dev(uint8_t dev_addr_7bit, uint32_t *elapsed_us, uint32_t *polls)
{
    uint32_t start = IIC_Get_Cycles();
    uint32_t count = 0U;
    uint8_t  status;

    while (1)
    {
        count++;

        status = IIC_EEPROM_Probe_Dev(dev_addr_7bit);

        *elapsed_us = (IIC_Get_Cycles() - start) / IIC_CYCLES_PER_US;
        *polls      = count;

        if (status == IIC_ST_OK)
        {
            return IIC_ST_OK;
        }

        if (status != IIC_ST_NACK_ADDR)
        {
            return status;                       /* a real bus error */
        }

        if (*elapsed_us > (IIC_EEPROM_TWR_MAX_US + 2000UL))
        {
            return IIC_ST_TIMEOUT;               /* never became ready */
        }
    }
}


uint8_t IIC_EEPROM_Read_Dev(uint8_t dev_addr_7bit, uint16_t mem_address,
                            uint8_t *buffer, uint8_t length)
{
    uint8_t  status;
    uint32_t i;
    uint8_t  addr_w = (uint8_t)((dev_addr_7bit << 1U) & 0xFEU);
    uint8_t  addr_r = (uint8_t)((dev_addr_7bit << 1U) | 0x01U);

    if ((buffer == (uint8_t *)0) ||
        (length == 0U) ||
        (mem_address >= IIC_EEPROM_SIZE))
    {
        printf("ERROR: bad read parameters (dev 0x%02X, address 0x%04X, length %u)\r\n",
               (unsigned int)dev_addr_7bit,
               (unsigned int)mem_address,
               (unsigned int)length);
        return IIC_ST_PARAM;
    }

    IIC_Clear_Flags();

    status = IIC_Send_Address(IIC_TDF_START, addr_w);
    if (status != IIC_ST_OK) { return status; }

    status = IIC_Send_Byte((uint8_t)((mem_address >> 8) & 0x7FU));
    if (status != IIC_ST_OK) { return status; }

    status = IIC_Send_Byte((uint8_t)(mem_address & 0xFFU));
    if (status != IIC_ST_OK) { return status; }

    status = IIC_Send_Address(IIC_TDF_RESTART, addr_r);
    if (status != IIC_ST_OK) { return status; }

    for (i = 0U; i < length; i++)
    {
        status = IIC_Receive_Byte((uint8_t)(((i + 1U) < length) ? 1U : 0U), &buffer[i]);
        if (status != IIC_ST_OK) { return status; }
    }

    return IIC_Send_Stop();
}


/* Current-address read (no dummy write, uses internal EEPROM address counter) */
uint8_t IIC_EEPROM_Read_Current_Dev(uint8_t dev_addr_7bit, uint8_t *buffer, uint8_t length)
{
    uint8_t  status;
    uint32_t i;
    uint8_t  addr_r = (uint8_t)((dev_addr_7bit << 1U) | 0x01U);

    if ((buffer == (uint8_t *)0) || (length == 0U))
    {
        return IIC_ST_PARAM;
    }

    IIC_Clear_Flags();

    status = IIC_Send_Address(IIC_TDF_START, addr_r);
    if (status != IIC_ST_OK) { return status; }

    for (i = 0U; i < length; i++)
    {
        status = IIC_Receive_Byte((uint8_t)(((i + 1U) < length) ? 1U : 0U), &buffer[i]);
        if (status != IIC_ST_OK) { return status; }
    }

    return IIC_Send_Stop();
}


/* ================================================================
 * DEFAULT EEPROM WRAPPERS (Dev 0 = 0x50 / 0xA0)
 * ================================================================ */

uint8_t IIC_EEPROM_Probe(void)
{
    return IIC_EEPROM_Probe_Dev(IIC_EEPROM_DEV0_7BIT);
}

uint8_t IIC_EEPROM_Write_Page(uint16_t mem_address, const uint8_t *data, uint8_t length)
{
    return IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV0_7BIT, mem_address, data, length);
}

uint8_t IIC_EEPROM_Write_Byte(uint16_t mem_address, uint8_t data)
{
    return IIC_EEPROM_Write_Byte_Dev(IIC_EEPROM_DEV0_7BIT, mem_address, data);
}

uint8_t IIC_EEPROM_Ack_Poll(uint32_t *elapsed_us, uint32_t *polls)
{
    return IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV0_7BIT, elapsed_us, polls);
}

uint8_t IIC_EEPROM_Read(uint16_t mem_address, uint8_t *buffer, uint8_t length)
{
    return IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, mem_address, buffer, length);
}


/* ================================================================
 * EEPROM: WRITE + READ-BACK TEST
 *
 * 1. read the 16 bytes at 0x0100 (what is stored now)
 * 2. write the bitwise inverse of them (so the data always changes and a
 *    write that did not happen cannot look like a pass)
 * 3. ACK polling, prints the write time tWR
 * 4. read the 16 bytes back and compare
 * Returns 0 = PASS, 1 = FAIL.
 * ================================================================ */

uint8_t IIC_EEPROM_Test(void)
{
    uint8_t  before[IIC_EEPROM_TEST_LENGTH];
    uint8_t  written[IIC_EEPROM_TEST_LENGTH];
    uint8_t  readback[IIC_EEPROM_TEST_LENGTH];
    uint8_t  status;
    uint8_t  pass = 1U;
    uint32_t i;
    uint32_t twr_us = 0U;
    uint32_t polls = 0U;

    printf("\r\n---------- EEPROM write / read test ----------\r\n");
    printf("Test area: address 0x%04X, %u bytes\r\n",
           (unsigned int)IIC_EEPROM_TEST_ADDRESS,
           (unsigned int)IIC_EEPROM_TEST_LENGTH);

    IIC_Cycle_Counter_Init();

    /* 1. current contents */
    status = IIC_EEPROM_Read(IIC_EEPROM_TEST_ADDRESS, before, IIC_EEPROM_TEST_LENGTH);
    printf("[1] Read current data : %s\r\n", IIC_Status_String(status));
    if (status != IIC_ST_OK)
    {
        return 1U;
    }

    /* 2. write the inverse */
    for (i = 0U; i < IIC_EEPROM_TEST_LENGTH; i++)
    {
        written[i] = (uint8_t)(~before[i]);
    }

    status = IIC_EEPROM_Write_Page(IIC_EEPROM_TEST_ADDRESS, written, IIC_EEPROM_TEST_LENGTH);
    printf("[2] Page write        : %s\r\n", IIC_Status_String(status));
    if (status != IIC_ST_OK)
    {
        return 1U;
    }

    /* 3. wait for the internal write cycle */
    status = IIC_EEPROM_Ack_Poll(&twr_us, &polls);
    printf("[3] ACK polling       : %s, tWR = %lu us (%lu polls)\r\n",
           IIC_Status_String(status),
           (unsigned long)twr_us,
           (unsigned long)polls);
    if ((status != IIC_ST_OK) || (twr_us > IIC_EEPROM_TWR_MAX_US))
    {
        pass = 0U;
    }

    /* 4. read back and compare */
    status = IIC_EEPROM_Read(IIC_EEPROM_TEST_ADDRESS, readback, IIC_EEPROM_TEST_LENGTH);
    printf("[4] Read back         : %s\r\n", IIC_Status_String(status));
    if (status != IIC_ST_OK)
    {
        return 1U;
    }

    printf("    idx  before  written  readback\r\n");
    for (i = 0U; i < IIC_EEPROM_TEST_LENGTH; i++)
    {
        printf("    %02lu    0x%02X    0x%02X     0x%02X%s\r\n",
               (unsigned long)i,
               (unsigned int)before[i],
               (unsigned int)written[i],
               (unsigned int)readback[i],
               (written[i] == readback[i]) ? "" : "   <-- MISMATCH");

        if (written[i] != readback[i])
        {
            pass = 0U;
        }
    }

    if (pass == 0U)
    {
        printf("Data did not match: check that WP (pin 7) is at GND.\r\n");
    }

    printf("[RESULT] EEPROM write/read test: %s\r\n", (pass != 0U) ? "PASS" : "FAIL");

    return (pass != 0U) ? 0U : 1U;
}


/* ================================================================
 * INTERNAL HELPER FOR TEST SUITE: Single-byte write + poll + verify
 * ================================================================ */

static uint8_t IIC_Helper_Verify_Single_Byte(uint8_t dev_addr_7bit, uint16_t addr, uint8_t val)
{
    uint8_t  status;
    uint8_t  rb = 0U;
    uint32_t twr_us = 0U;
    uint32_t polls  = 0U;

    status = IIC_EEPROM_Write_Byte_Dev(dev_addr_7bit, addr, val);
    if (status != IIC_ST_OK)
    {
        printf("    Write 0x%02X @ 0x%04X failed: %s\r\n",
               (unsigned int)val, (unsigned int)addr, IIC_Status_String(status));
        return 1U;
    }

    status = IIC_EEPROM_Ack_Poll_Dev(dev_addr_7bit, &twr_us, &polls);
    if ((status != IIC_ST_OK) || (twr_us > IIC_EEPROM_TWR_MAX_US))
    {
        printf("    ACK poll @ 0x%04X failed: %s (tWR=%lu us)\r\n",
               (unsigned int)addr, IIC_Status_String(status), (unsigned long)twr_us);
        return 1U;
    }

    status = IIC_EEPROM_Read_Dev(dev_addr_7bit, addr, &rb, 1U);
    if (status != IIC_ST_OK)
    {
        printf("    Read @ 0x%04X failed: %s\r\n",
               (unsigned int)addr, IIC_Status_String(status));
        return 1U;
    }

    if (rb != val)
    {
        printf("    Mismatch @ 0x%04X: wrote 0x%02X, read 0x%02X\r\n",
               (unsigned int)addr, (unsigned int)val, (unsigned int)rb);
        return 1U;
    }

    return 0U;
}


/* ================================================================
 * TEST 1: IIC_Test_Single_Byte
 * Writes and reads 1 byte at normal address (0x0123), overwrites it,
 * and repeats at first address (0x0000) and last address (0x7FFF).
 * ================================================================ */

static uint8_t IIC_Run_Single_Byte_On_Dev(uint8_t dev_addr_7bit)
{
    const uint16_t test_addrs[3] = { 0x0123U, IIC_EEPROM_FIRST_ADDR, IIC_EEPROM_LAST_ADDR };
    uint32_t i;
    uint8_t  orig = 0U;
    uint8_t  val1;
    uint8_t  val2;

    for (i = 0U; i < 3U; i++)
    {
        if (IIC_EEPROM_Read_Dev(dev_addr_7bit, test_addrs[i], &orig, 1U) != IIC_ST_OK)
        {
            return 1U;
        }

        val1 = (uint8_t)(~orig);
        val2 = (uint8_t)(orig ^ 0x5AU);

        printf("  [Dev 0x%02X] Addr 0x%04X: write 0x%02X -> overwrite 0x%02X\r\n",
               (unsigned int)dev_addr_7bit, (unsigned int)test_addrs[i],
               (unsigned int)val1, (unsigned int)val2);

        if (IIC_Helper_Verify_Single_Byte(dev_addr_7bit, test_addrs[i], val1) != 0U)
        {
            return 1U;
        }

        if (IIC_Helper_Verify_Single_Byte(dev_addr_7bit, test_addrs[i], val2) != 0U)
        {
            return 1U;
        }
    }

    return 0U;
}

uint8_t IIC_Test_Single_Byte(void)
{
    uint8_t fail;

    printf("\r\n---------- TEST 1: IIC_Test_Single_Byte ----------\r\n");
    IIC_Cycle_Counter_Init();

    fail = IIC_Run_Single_Byte_On_Dev(IIC_EEPROM_DEV0_7BIT);

    printf("[RESULT] IIC_Test_Single_Byte: %s\r\n", (fail == 0U) ? "PASS" : "FAIL");
    return fail;
}


/* ================================================================
 * TEST 2: IIC_Test_Page_Write_Read
 * - Full 64-byte page write & read
 * - Partial write with unchanged neighbours
 * - Refusal of writes crossing page boundary, > 0x7FFF, or > 64 bytes
 * - First page (0x0000) and last page (0x7FC0)
 * - Hardware page wrap inside a 64-byte page (raw write > page end)
 * - Sequential read wrapping from 0x7FFF to 0x0000
 * ================================================================ */

static uint8_t IIC_Run_Page_Test_On_Dev(uint8_t dev_addr_7bit)
{
    uint8_t  tx[64];
    uint8_t  rx[64];
    uint8_t  before[64];
    uint8_t  status;
    uint32_t i;
    uint32_t twr_us = 0U;
    uint32_t polls  = 0U;
    uint8_t  addr_w = (uint8_t)((dev_addr_7bit << 1U) & 0xFEU);

    /* 2A. Full 64-byte page on first page (0x0000) and last page (0x7FC0) */
    const uint16_t pages[2] = { 0x0000U, 0x7FC0U };
    uint32_t p;

    for (p = 0U; p < 2U; p++)
    {
        for (i = 0U; i < 64U; i++)
        {
            tx[i] = (uint8_t)(0xA0U + i + p);
        }

        status = IIC_EEPROM_Write_Page_Dev(dev_addr_7bit, pages[p], tx, 64U);
        if (status != IIC_ST_OK)
        {
            printf("  Full 64B write @ 0x%04X failed: %s\r\n",
                   (unsigned int)pages[p], IIC_Status_String(status));
            return 1U;
        }

        status = IIC_EEPROM_Ack_Poll_Dev(dev_addr_7bit, &twr_us, &polls);
        if (status != IIC_ST_OK) { return 1U; }

        status = IIC_EEPROM_Read_Dev(dev_addr_7bit, pages[p], rx, 64U);
        if (status != IIC_ST_OK) { return 1U; }

        for (i = 0U; i < 64U; i++)
        {
            if (rx[i] != tx[i])
            {
                printf("  Full page mismatch @ 0x%04X idx %lu\r\n",
                       (unsigned int)pages[p], (unsigned long)i);
                return 1U;
            }
        }
        printf("  [2A] Full 64B page @ 0x%04X OK (tWR=%lu us)\r\n",
               (unsigned int)pages[p], (unsigned long)twr_us);
    }

    /* 2B. Partial write (16 bytes at offset +16 of page 0x0200) with unchanged neighbours */
    for (i = 0U; i < 64U; i++)
    {
        before[i] = (uint8_t)(0x10U + i);
    }
    if (IIC_EEPROM_Write_Page_Dev(dev_addr_7bit, 0x0200U, before, 64U) != IIC_ST_OK) { return 1U; }
    if (IIC_EEPROM_Ack_Poll_Dev(dev_addr_7bit, &twr_us, &polls) != IIC_ST_OK)       { return 1U; }

    for (i = 0U; i < 16U; i++)
    {
        tx[i] = (uint8_t)(~before[16U + i]);
    }
    if (IIC_EEPROM_Write_Page_Dev(dev_addr_7bit, 0x0210U, tx, 16U) != IIC_ST_OK)   { return 1U; }
    if (IIC_EEPROM_Ack_Poll_Dev(dev_addr_7bit, &twr_us, &polls) != IIC_ST_OK)      { return 1U; }
    if (IIC_EEPROM_Read_Dev(dev_addr_7bit, 0x0200U, rx, 64U) != IIC_ST_OK)         { return 1U; }

    for (i = 0U; i < 64U; i++)
    {
        uint8_t expected = ((i >= 16U) && (i < 32U)) ? tx[i - 16U] : before[i];
        if (rx[i] != expected)
        {
            printf("  [2B] Neighbour corruption at offset %lu: got 0x%02X, exp 0x%02X\r\n",
                   (unsigned long)i, (unsigned int)rx[i], (unsigned int)expected);
            return 1U;
        }
    }
    printf("  [2B] Partial write with unchanged neighbours OK\r\n");

    /* 2C. Driver refusal of invalid writes: crossing page, >0x7FFF, >64 bytes */
    if (IIC_EEPROM_Write_Page_Dev(dev_addr_7bit, 0x003EU, tx, 4U)  != IIC_ST_PARAM) { return 1U; }
    if (IIC_EEPROM_Write_Page_Dev(dev_addr_7bit, 0x8000U, tx, 1U)  != IIC_ST_PARAM) { return 1U; }
    if (IIC_EEPROM_Write_Page_Dev(dev_addr_7bit, 0x0000U, tx, 65U) != IIC_ST_PARAM) { return 1U; }
    printf("  [2C] Boundary/length parameter refusal OK\r\n");

    /* 2D. Device hardware wrap inside a 64-byte page (bypass driver check via raw frames) */
    for (i = 0U; i < 64U; i++) { before[i] = 0xCCU; }
    if (IIC_EEPROM_Write_Page_Dev(dev_addr_7bit, 0x0300U, before, 64U) != IIC_ST_OK) { return 1U; }
    if (IIC_EEPROM_Ack_Poll_Dev(dev_addr_7bit, &twr_us, &polls) != IIC_ST_OK)        { return 1U; }

    /* Raw write of 4 bytes starting at 0x033E: bytes 0,1 -> 0x033E..0x033F; bytes 2,3 wrap -> 0x0300..0x0301 */
    IIC_Clear_Flags();
    if (IIC_Send_Address(IIC_TDF_START, addr_w) != IIC_ST_OK) { return 1U; }
    if (IIC_Send_Byte(0x03U) != IIC_ST_OK)                    { return 1U; }
    if (IIC_Send_Byte(0x3EU) != IIC_ST_OK)                    { return 1U; }
    if (IIC_Send_Byte(0x11U) != IIC_ST_OK)                    { return 1U; }
    if (IIC_Send_Byte(0x22U) != IIC_ST_OK)                    { return 1U; }
    if (IIC_Send_Byte(0x33U) != IIC_ST_OK)                    { return 1U; }
    if (IIC_Send_Byte(0x44U) != IIC_ST_OK)                    { return 1U; }
    if (IIC_Send_Stop() != IIC_ST_OK)                         { return 1U; }
    if (IIC_EEPROM_Ack_Poll_Dev(dev_addr_7bit, &twr_us, &polls) != IIC_ST_OK) { return 1U; }

    if (IIC_EEPROM_Read_Dev(dev_addr_7bit, 0x0300U, rx, 64U) != IIC_ST_OK) { return 1U; }
    if ((rx[0x3EU] != 0x11U) || (rx[0x3FU] != 0x22U) ||
        (rx[0x00U] != 0x33U) || (rx[0x01U] != 0x44U))
    {
        printf("  [2D] Hardware page wrap mismatch: [00]=0x%02X [01]=0x%02X [3E]=0x%02X [3F]=0x%02X\r\n",
               rx[0], rx[1], rx[0x3E], rx[0x3F]);
        return 1U;
    }
    printf("  [2D] Device internal page wrap (0x033E -> 0x0300) OK\r\n");

    /* 2E. Sequential read wrapping from 0x7FFF to 0x0000 */
    if (IIC_Helper_Verify_Single_Byte(dev_addr_7bit, 0x7FFEU, 0x7EU) != 0U) { return 1U; }
    if (IIC_Helper_Verify_Single_Byte(dev_addr_7bit, 0x7FFFU, 0x7FU) != 0U) { return 1U; }
    if (IIC_Helper_Verify_Single_Byte(dev_addr_7bit, 0x0000U, 0x80U) != 0U) { return 1U; }
    if (IIC_Helper_Verify_Single_Byte(dev_addr_7bit, 0x0001U, 0x81U) != 0U) { return 1U; }

    if (IIC_EEPROM_Read_Dev(dev_addr_7bit, 0x7FFEU, rx, 4U) != IIC_ST_OK)   { return 1U; }
    if ((rx[0] != 0x7EU) || (rx[1] != 0x7FU) || (rx[2] != 0x80U) || (rx[3] != 0x81U))
    {
        printf("  [2E] Sequential wrap mismatch: %02X %02X %02X %02X\r\n",
               rx[0], rx[1], rx[2], rx[3]);
        return 1U;
    }
    printf("  [2E] Sequential read wrap (0x7FFF -> 0x0000) OK\r\n");

    return 0U;
}

uint8_t IIC_Test_Page_Write_Read(void)
{
    uint8_t fail;

    printf("\r\n---------- TEST 2: IIC_Test_Page_Write_Read ----------\r\n");
    IIC_Cycle_Counter_Init();

    fail = IIC_Run_Page_Test_On_Dev(IIC_EEPROM_DEV0_7BIT);

    printf("[RESULT] IIC_Test_Page_Write_Read: %s\r\n", (fail == 0U) ? "PASS" : "FAIL");
    return fail;
}


/* ================================================================
 * TEST 4: IIC_Test_Address_Config
 * Scans all 8 AT24C256C addresses (0x50..0x57) and verifies that ONLY
 * the configured devices (expected_mask bit i = 1 for 0x50 + i) ACK.
 * ================================================================ */

uint8_t IIC_Test_Address_Config(void)
{
    /* Set bit 0 for 0x50 (and bit 1 for 0x51 when two EEPROMs are connected) */
    //const uint8_t expected_mask = (1U << 0U);
    const uint8_t expected_mask = (1U << 0U) | (1U << 1U);   /* 0x03: 0x50 and 0x51 */
    uint8_t found_mask = 0U;
    uint8_t offset;
    uint8_t status;

    printf("\r\n---------- TEST 4: IIC_Test_Address_Config ----------\r\n");

    for (offset = 0U; offset < 8U; offset++)
    {
        uint8_t addr = (uint8_t)(IIC_EEPROM_BASE_7BIT + offset);
        status = IIC_EEPROM_Probe_Dev(addr);

        if (status == IIC_ST_OK)
        {
            found_mask |= (uint8_t)(1U << offset);
            printf("  0x%02X (8-bit 0x%02X): ACK\r\n",
                   (unsigned int)addr, (unsigned int)(addr << 1U));
        }
        else if (status == IIC_ST_NACK_ADDR)
        {
            printf("  0x%02X (8-bit 0x%02X): NACK\r\n",
                   (unsigned int)addr, (unsigned int)(addr << 1U));
        }
        else
        {
            printf("  0x%02X: BUS ERROR (%s)\r\n",
                   (unsigned int)addr, IIC_Status_String(status));
            printf("[RESULT] IIC_Test_Address_Config: FAIL\r\n");
            return 1U;
        }
    }

    printf("  Expected mask = 0x%02X, Found mask = 0x%02X\r\n",
           (unsigned int)expected_mask, (unsigned int)found_mask);

    if (found_mask != expected_mask)
    {
        printf("[RESULT] IIC_Test_Address_Config: FAIL\r\n");
        return 1U;
    }

    printf("[RESULT] IIC_Test_Address_Config: PASS\r\n");
    return 0U;
}


/* ================================================================
 * TEST 5: IIC_Test_NACK_Wrong_Address
 * Verifies 0x20 and every unconfigured EEPROM address NACKs on both
 * write and read transactions, and confirms the bus recovers cleanly.
 * ================================================================ */

uint8_t IIC_Test_NACK_Wrong_Address(void)
{
    //const uint8_t configured_mask = (1U << 0U);
    const uint8_t configured_mask = (1U << 0U) | (1U << 1U); /* 0x03: 0x50 and 0x51 */
    uint8_t dummy_tx = 0x55U;
    uint8_t dummy_rx = 0x00U;
    uint8_t status;
    uint8_t offset;

    printf("\r\n---------- TEST 5: IIC_Test_NACK_Wrong_Address ----------\r\n");

    /* 1. Write and Read to 0x20 must both report IIC_ST_NACK_ADDR */
    status = IIC_EEPROM_Write_Byte_Dev(IIC_TEST_WRONG_ADDR_7BIT, 0x0000U, dummy_tx);
    if (status != IIC_ST_NACK_ADDR)
    {
        printf("  Write to 0x20 expected NACK, got: %s\r\n", IIC_Status_String(status));
        printf("[RESULT] IIC_Test_NACK_Wrong_Address: FAIL\r\n");
        return 1U;
    }

    status = IIC_EEPROM_Read_Dev(IIC_TEST_WRONG_ADDR_7BIT, 0x0000U, &dummy_rx, 1U);
    if (status != IIC_ST_NACK_ADDR)
    {
        printf("  Read from 0x20 expected NACK, got: %s\r\n", IIC_Status_String(status));
        printf("[RESULT] IIC_Test_NACK_Wrong_Address: FAIL\r\n");
        return 1U;
    }
    printf("  Address 0x20 write & read NACKed cleanly\r\n");

    /* 2. Every unconfigured EEPROM address in 0x50..0x57 must NACK */
    for (offset = 0U; offset < 8U; offset++)
    {
        if ((configured_mask & (1U << offset)) == 0U)
        {
            uint8_t addr = (uint8_t)(IIC_EEPROM_BASE_7BIT + offset);
            if (IIC_EEPROM_Write_Byte_Dev(addr, 0x0000U, dummy_tx) != IIC_ST_NACK_ADDR)
            {
                printf("  Unconfigured 0x%02X write did not NACK\r\n", (unsigned int)addr);
                printf("[RESULT] IIC_Test_NACK_Wrong_Address: FAIL\r\n");
                return 1U;
            }
            if (IIC_EEPROM_Read_Dev(addr, 0x0000U, &dummy_rx, 1U) != IIC_ST_NACK_ADDR)
            {
                printf("  Unconfigured 0x%02X read did not NACK\r\n", (unsigned int)addr);
                printf("[RESULT] IIC_Test_NACK_Wrong_Address: FAIL\r\n");
                return 1U;
            }
        }
    }
    printf("  All unconfigured 0x50..0x57 addresses NACKed cleanly\r\n");

    /* 3. Verify bus still works normally on configured EEPROM afterwards */
    if (IIC_Helper_Verify_Single_Byte(IIC_EEPROM_DEV0_7BIT, 0x0050U, 0x99U) != 0U)
    {
        printf("  Bus failed to recover after NACK tests\r\n");
        printf("[RESULT] IIC_Test_NACK_Wrong_Address: FAIL\r\n");
        return 1U;
    }

    printf("[RESULT] IIC_Test_NACK_Wrong_Address: PASS\r\n");
    return 0U;
}


/* ================================================================
 * TEST 6: IIC_Test_Two_Devices
 * Writes distinct data to the same memory address (0x0400) on Dev0
 * (0x50) and Dev1 (0x51), verifies isolation, and runs Test 1 &
 * Test 2 on both devices.
 * ================================================================ */

uint8_t IIC_Test_Two_Devices(void)
{
    uint8_t  dev0_tx[16];
    uint8_t  dev1_tx[16];
    uint8_t  dev0_rx[16];
    uint8_t  dev1_rx[16];
    uint32_t i;
    uint32_t twr_us = 0U;
    uint32_t polls  = 0U;

    printf("\r\n---------- TEST 6: IIC_Test_Two_Devices ----------\r\n");
    IIC_Cycle_Counter_Init();

    if ((IIC_EEPROM_Probe_Dev(IIC_EEPROM_DEV0_7BIT) != IIC_ST_OK) ||
        (IIC_EEPROM_Probe_Dev(IIC_EEPROM_DEV1_7BIT) != IIC_ST_OK))
    {
        printf("  Both 0x50 and 0x51 must be connected for this test\r\n");
        printf("[RESULT] IIC_Test_Two_Devices: FAIL\r\n");
        return 1U;
    }

    for (i = 0U; i < 16U; i++)
    {
        dev0_tx[i] = (uint8_t)(0x10U + i);
        dev1_tx[i] = (uint8_t)(0xE0U - i);
    }

    /* Write different data to the exact same address 0x0400 on both EEPROMs */
    if (IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV0_7BIT, 0x0400U, dev0_tx, 16U) != IIC_ST_OK) { return 1U; }
    if (IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV0_7BIT, &twr_us, &polls) != IIC_ST_OK)        { return 1U; }

    if (IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV1_7BIT, 0x0400U, dev1_tx, 16U) != IIC_ST_OK) { return 1U; }
    if (IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV1_7BIT, &twr_us, &polls) != IIC_ST_OK)        { return 1U; }

    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0400U, dev0_rx, 16U) != IIC_ST_OK)     { return 1U; }
    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV1_7BIT, 0x0400U, dev1_rx, 16U) != IIC_ST_OK)     { return 1U; }

    for (i = 0U; i < 16U; i++)
    {
        if ((dev0_rx[i] != dev0_tx[i]) || (dev1_rx[i] != dev1_tx[i]))
        {
            printf("  Cross-device data mismatch at idx %lu\r\n", (unsigned long)i);
            printf("[RESULT] IIC_Test_Two_Devices: FAIL\r\n");
            return 1U;
        }
    }
    printf("  Address isolation @ 0x0400 across 0x50 and 0x51 OK\r\n");

    /* Run Test 1 and Test 2 on both devices */
    if (IIC_Run_Single_Byte_On_Dev(IIC_EEPROM_DEV0_7BIT) != 0U) { return 1U; }
    if (IIC_Run_Single_Byte_On_Dev(IIC_EEPROM_DEV1_7BIT) != 0U) { return 1U; }
    if (IIC_Run_Page_Test_On_Dev(IIC_EEPROM_DEV0_7BIT)   != 0U) { return 1U; }
    if (IIC_Run_Page_Test_On_Dev(IIC_EEPROM_DEV1_7BIT)   != 0U) { return 1U; }

    printf("[RESULT] IIC_Test_Two_Devices: PASS\r\n");
    return 0U;
}


/* ================================================================
 * TEST 7: IIC_Test_Write_Protect
 * Attempts to invert 16 bytes at 0x0500. When WP pin (pin 7) is at
 * VCC, the EEPROM ACKs the transfer but suppresses the write, so
 * readback must equal the original data.
 * ================================================================ */

uint8_t IIC_Test_Write_Protect(void)
{
    uint8_t  before[16];
    uint8_t  attempt[16];
    uint8_t  after[16];
    uint8_t  status;
    uint32_t i;
    uint32_t twr_us = 0U;
    uint32_t polls  = 0U;
    uint8_t  unchanged_count = 0U;

    printf("\r\n---------- TEST 7: IIC_Test_Write_Protect (tie WP=VCC) ----------\r\n");
    IIC_Cycle_Counter_Init();

    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0500U, before, 16U) != IIC_ST_OK)
    {
        printf("[RESULT] IIC_Test_Write_Protect: FAIL\r\n");
        return 1U;
    }

    for (i = 0U; i < 16U; i++)
    {
        attempt[i] = (uint8_t)(~before[i]);
    }

    /* With WP=VCC, EEPROM still ACKs every byte on the I2C bus */
    status = IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV0_7BIT, 0x0500U, attempt, 16U);
    if (status != IIC_ST_OK)
    {
        printf("  Expected bus ACK during WP write, got: %s\r\n", IIC_Status_String(status));
        printf("[RESULT] IIC_Test_Write_Protect: FAIL\r\n");
        return 1U;
    }

    (void)IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV0_7BIT, &twr_us, &polls);

    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0500U, after, 16U) != IIC_ST_OK)
    {
        printf("[RESULT] IIC_Test_Write_Protect: FAIL\r\n");
        return 1U;
    }

    for (i = 0U; i < 16U; i++)
    {
        if (after[i] == before[i])
        {
            unchanged_count++;
        }
    }

    printf("  Unchanged bytes: %u / 16 (polls=%lu)\r\n",
           (unsigned int)unchanged_count, (unsigned long)polls);

    if (unchanged_count != 16U)
    {
        printf("  FAIL: Data was modified! Check that WP (pin 7) is tied to VCC.\r\n");
        printf("[RESULT] IIC_Test_Write_Protect: FAIL\r\n");
        return 1U;
    }

    printf("[RESULT] IIC_Test_Write_Protect: PASS\r\n");
    return 0U;
}


/* ================================================================
 * ADDITIONAL DRIVER & PROTOCOL TESTS
 * ================================================================ */

/* TEST 8: Current Address Read (standalone Read without Repeated START) */
uint8_t IIC_Test_Current_Addr_Read(void)
{
    uint8_t  dummy = 0U;
    uint8_t  cur   = 0U;
    uint8_t  exp   = 0x67U;

    printf("\r\n---------- TEST 8: IIC_Test_Current_Addr_Read ----------\r\n");
    IIC_Cycle_Counter_Init();

    if (IIC_Helper_Verify_Single_Byte(IIC_EEPROM_DEV0_7BIT, 0x0600U, 0x66U) != 0U) { return 1U; }
    if (IIC_Helper_Verify_Single_Byte(IIC_EEPROM_DEV0_7BIT, 0x0601U, exp)   != 0U) { return 1U; }

    /* Position internal address counter at 0x0600 (after reading 0x0600, counter = 0x0601) */
    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0600U, &dummy, 1U) != IIC_ST_OK) { return 1U; }

    /* Current address read must fetch 0x0601 directly */
    if (IIC_EEPROM_Read_Current_Dev(IIC_EEPROM_DEV0_7BIT, &cur, 1U) != IIC_ST_OK) { return 1U; }

    if (cur != exp)
    {
        printf("  Expected 0x%02X, got 0x%02X\r\n", (unsigned int)exp, (unsigned int)cur);
        printf("[RESULT] IIC_Test_Current_Addr_Read: FAIL\r\n");
        return 1U;
    }

    printf("[RESULT] IIC_Test_Current_Addr_Read: PASS\r\n");
    return 0U;
}


/* TEST 9: Null Pointer, Zero Length, and Out-of-Range Parameter Guardrails */
uint8_t IIC_Test_Null_Zero_Params(void)
{
    uint8_t buf[4] = { 0U };

    printf("\r\n---------- TEST 9: IIC_Test_Null_Zero_Params ----------\r\n");

    if (IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV0_7BIT, 0x0000U, (const uint8_t *)0, 1U) != IIC_ST_PARAM) { return 1U; }
    if (IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV0_7BIT, 0x0000U, buf, 0U)                != IIC_ST_PARAM) { return 1U; }
    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0000U, (uint8_t *)0, 1U)             != IIC_ST_PARAM) { return 1U; }
    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0000U, buf, 0U)                      != IIC_ST_PARAM) { return 1U; }
    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x8000U, buf, 1U)                      != IIC_ST_PARAM) { return 1U; }

    printf("[RESULT] IIC_Test_Null_Zero_Params: PASS\r\n");
    return 0U;
}


/* TEST 10: Mid-Write Cycle NACK & Recovery */
uint8_t IIC_Test_Mid_Write_Abort(void)
{
    uint8_t  status;
    uint8_t  rb = 0U;
    uint32_t twr_us = 0U;
    uint32_t polls  = 0U;

    printf("\r\n---------- TEST 10: IIC_Test_Mid_Write_Abort ----------\r\n");
    IIC_Cycle_Counter_Init();

    if (IIC_EEPROM_Write_Byte_Dev(IIC_EEPROM_DEV0_7BIT, 0x0700U, 0x3CU) != IIC_ST_OK)
    {
        return 1U;
    }

    /* Immediately attempt a read while internal tWR is still running */
    status = IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0700U, &rb, 1U);
    printf("  Immediate read during tWR returned: %s\r\n", IIC_Status_String(status));

    /* Wait for write cycle to complete, then verify read succeeds */
    if (IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV0_7BIT, &twr_us, &polls) != IIC_ST_OK) { return 1U; }
    if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0700U, &rb, 1U) != IIC_ST_OK)    { return 1U; }

    if (rb != 0x3CU)
    {
        printf("[RESULT] IIC_Test_Mid_Write_Abort: FAIL\r\n");
        return 1U;
    }

    printf("[RESULT] IIC_Test_Mid_Write_Abort: PASS\r\n");
    return 0U;
}


/* TEST 11: 50 Back-to-Back Tight-Loop Reads (USIC Flag Hygiene) */
uint8_t IIC_Test_Back_To_Back_Burst(void)
{
    uint32_t i;
    uint8_t  rb = 0U;

    printf("\r\n---------- TEST 11: IIC_Test_Back_To_Back_Burst ----------\r\n");
    IIC_Cycle_Counter_Init();

    if (IIC_Helper_Verify_Single_Byte(IIC_EEPROM_DEV0_7BIT, 0x0710U, 0xA5U) != 0U) { return 1U; }

    for (i = 0U; i < 50U; i++)
    {
        if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0710U, &rb, 1U) != IIC_ST_OK)
        {
            printf("  Failed at iteration %lu\r\n", (unsigned long)i);
            printf("[RESULT] IIC_Test_Back_To_Back_Burst: FAIL\r\n");
            return 1U;
        }
        if (rb != 0xA5U)
        {
            printf("[RESULT] IIC_Test_Back_To_Back_Burst: FAIL\r\n");
            return 1U;
        }
    }

    printf("[RESULT] IIC_Test_Back_To_Back_Burst: PASS\r\n");
    return 0U;
}


/* TEST 12: Electrical Bit Patterns (0x00, 0xFF, 0xAA, 0x55) */
uint8_t IIC_Test_Bit_Patterns(void)
{
    const uint8_t patterns[4] = { 0x00U, 0xFFU, 0xAAU, 0x55U };
    uint8_t  tx[16];
    uint8_t  rx[16];
    uint32_t p;
    uint32_t i;
    uint32_t twr_us = 0U;
    uint32_t polls  = 0U;

    printf("\r\n---------- TEST 12: IIC_Test_Bit_Patterns ----------\r\n");
    IIC_Cycle_Counter_Init();

    for (p = 0U; p < 4U; p++)
    {
        for (i = 0U; i < 16U; i++) { tx[i] = patterns[p]; }

        if (IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV0_7BIT, 0x0740U, tx, 16U) != IIC_ST_OK) { return 1U; }
        if (IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV0_7BIT, &twr_us, &polls) != IIC_ST_OK)    { return 1U; }
        if (IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, 0x0740U, rx, 16U) != IIC_ST_OK)       { return 1U; }

        for (i = 0U; i < 16U; i++)
        {
            if (rx[i] != patterns[p])
            {
                printf("  Pattern 0x%02X mismatch at idx %lu\r\n",
                       (unsigned int)patterns[p], (unsigned long)i);
                printf("[RESULT] IIC_Test_Bit_Patterns: FAIL\r\n");
                return 1U;
            }
        }
    }

    printf("[RESULT] IIC_Test_Bit_Patterns: PASS\r\n");
    return 0U;
}


/* ================================================================
 * MASTER SUITE RUNNER
 * ================================================================ */

uint8_t IIC_Run_All_Tests(void)
{
    uint8_t failures = 0U;

    printf("\r\n====================================================\r\n");
    printf("       XMC4700 I2C EEPROM FULL VALIDATION SUITE     \r\n");
    printf("====================================================\r\n");

    /* ------------------------------------------------------------
     * GROUP A: Read-Only & Bus Framing Tests (Safe with WP=GND or WP=VCC)
     * ------------------------------------------------------------ */
    failures += IIC_Test_Address_Config();
    failures += IIC_Test_NACK_Wrong_Address();
    failures += IIC_Test_Null_Zero_Params();

    /* ------------------------------------------------------------
     * GROUP B: Single EEPROM Write/Read Tests (Requires WP = GND)
     * Comment out this block when testing WP = VCC
     * ------------------------------------------------------------ */

    failures += IIC_Test_Single_Byte();
    failures += IIC_Test_Bit_Patterns();
    failures += IIC_Test_Current_Addr_Read();
    failures += IIC_Test_Back_To_Back_Burst();
    failures += IIC_Test_Page_Write_Read();
    failures += IIC_Test_Mid_Write_Abort();


    /* ------------------------------------------------------------
     * GROUP C: Write-Protect Test (Requires WP = VCC / 3.3V)
     * Uncomment this line when testing WP = VCC
     * ------------------------------------------------------------ */
    //failures += IIC_Test_Write_Protect();

    /* ------------------------------------------------------------
     * GROUP D: Two-EEPROM Multi-Slave Test (Requires 0x50 & 0x51, WP = GND)
     * Uncomment this line when 2nd EEPROM is wired
     * ------------------------------------------------------------ */
     failures += IIC_Test_Two_Devices();
     failures += IIC_Test_Slave_To_Slave_Copy();

    printf("\r\n====================================================\r\n");
    printf("TOTAL FAILED TESTS: %u\r\n", (unsigned int)failures);
    printf("====================================================\r\n");

    return (failures == 0U) ? 0U : 1U;
}

/* ================================================================
 * TEST 13: IIC_Test_Slave_To_Slave_Copy
 * 1. Seeds distinct data in Slave 1 (0x50) and Slave 2 (0x51) at 0x0440
 * 2. XMC4700 reads 16 bytes from Slave 1 (0x50)
 * 3. XMC4700 writes that exact data into Slave 2 (0x51)
 * 4. XMC4700 reads back from Slave 2 (0x51) and verifies all 3 match
 * ================================================================ */

uint8_t IIC_Test_Slave_To_Slave_Copy(void)
{
    const uint16_t copy_addr = 0x0440U;
    const uint8_t  copy_len  = 16U;
    uint8_t  seed_s1[16];
    uint8_t  seed_s2[16];
    uint8_t  read_from_s1[16];
    uint8_t  read_from_s2[16];
    uint8_t  status;
    uint8_t  pass = 1U;
    uint32_t i;
    uint32_t twr_us = 0U;
    uint32_t polls  = 0U;

    printf("\r\n---------- TEST 13: IIC_Test_Slave_To_Slave_Copy (0x50 -> XMC -> 0x51) ----------\r\n");
    IIC_Cycle_Counter_Init();

    if ((IIC_EEPROM_Probe_Dev(IIC_EEPROM_DEV0_7BIT) != IIC_ST_OK) ||
        (IIC_EEPROM_Probe_Dev(IIC_EEPROM_DEV1_7BIT) != IIC_ST_OK))
    {
        printf("  Both 0x50 and 0x51 must be connected for this test\r\n");
        printf("[RESULT] IIC_Test_Slave_To_Slave_Copy: FAIL\r\n");
        return 1U;
    }

    /* Step 0: Seed Slave 1 with known data and Slave 2 with its inverse */
    for (i = 0U; i < copy_len; i++)
    {
        seed_s1[i] = (uint8_t)(0x30U + i);
        seed_s2[i] = (uint8_t)(~seed_s1[i]);
    }

    if (IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV0_7BIT, copy_addr, seed_s1, copy_len) != IIC_ST_OK) { return 1U; }
    if (IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV0_7BIT, &twr_us, &polls) != IIC_ST_OK)              { return 1U; }

    if (IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV1_7BIT, copy_addr, seed_s2, copy_len) != IIC_ST_OK) { return 1U; }
    if (IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV1_7BIT, &twr_us, &polls) != IIC_ST_OK)              { return 1U; }

    /* Step 1: XMC reads data from Slave 1 (0x50) */
    status = IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV0_7BIT, copy_addr, read_from_s1, copy_len);
    printf("[1] Read from Slave 1 (0x50) : %s\r\n", IIC_Status_String(status));
    if (status != IIC_ST_OK)
    {
        return 1U;
    }

    /* Step 2: XMC writes the exact same data into Slave 2 (0x51) */
    status = IIC_EEPROM_Write_Page_Dev(IIC_EEPROM_DEV1_7BIT, copy_addr, read_from_s1, copy_len);
    printf("[2] Write to Slave 2 (0x51)  : %s\r\n", IIC_Status_String(status));
    if (status != IIC_ST_OK)
    {
        return 1U;
    }

    status = IIC_EEPROM_Ack_Poll_Dev(IIC_EEPROM_DEV1_7BIT, &twr_us, &polls);
    printf("[3] Slave 2 ACK polling      : %s, tWR = %lu us (%lu polls)\r\n",
           IIC_Status_String(status), (unsigned long)twr_us, (unsigned long)polls);
    if ((status != IIC_ST_OK) || (twr_us > IIC_EEPROM_TWR_MAX_US))
    {
        return 1U;
    }

    /* Step 3: XMC reads back from Slave 2 (0x51) */
    status = IIC_EEPROM_Read_Dev(IIC_EEPROM_DEV1_7BIT, copy_addr, read_from_s2, copy_len);
    printf("[4] Read back Slave 2 (0x51) : %s\r\n", IIC_Status_String(status));
    if (status != IIC_ST_OK)
    {
        return 1U;
    }

    /* Step 4: Verify Slave 1 source == XMC read buffer == Slave 2 readback */
    printf("    idx  S1_src  XMC_buf  S2_readback\r\n");
    for (i = 0U; i < copy_len; i++)
    {
        uint8_t match = ((seed_s1[i] == read_from_s1[i]) &&
                         (read_from_s1[i] == read_from_s2[i])) ? 1U : 0U;

        printf("    %02lu    0x%02X     0x%02X       0x%02X%s\r\n",
               (unsigned long)i,
               (unsigned int)seed_s1[i],
               (unsigned int)read_from_s1[i],
               (unsigned int)read_from_s2[i],
               (match != 0U) ? "" : "   <-- MISMATCH");

        if (match == 0U)
        {
            pass = 0U;
        }
    }

    printf("[RESULT] IIC_Test_Slave_To_Slave_Copy: %s\r\n", (pass != 0U) ? "PASS" : "FAIL");
    return (pass != 0U) ? 0U : 1U;
}
