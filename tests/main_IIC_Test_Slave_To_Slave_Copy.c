#include <stdint.h>
#include <stdio.h>
#include "I2C_Driver.h"

int enableuart(void);

volatile uint8_t test_pass_flag = 0U;   /* 1 = PASS, 0 = FAIL */

int main(void)
{
    uint8_t status;

    enableuart();

    IIC_Clock_Init();
    IIC_Module_Clock_Enable();
    IIC_Module_Reset_Release();
    IIC_Channel_Kernel_Enable();

    IIC_FDR_Init();
    IIC_BRG_Init();
    IIC_SCTR_Init();
    IIC_TCSR_Init();

    IIC_DX0CR_Init();
    IIC_DX1CR_Init();
    IIC_PCR_Init();
    IIC_CCR_Init();

    IIC_SDA_GPIO_Init();
    IIC_SCL_GPIO_Init();

    USIC1_CH1_PSCR = 0xFFFFFFFFU;

    status = IIC_Test_Slave_To_Slave_Copy();
    if (status == 0U)
    {
        test_pass_flag = 1U;
    }
    else
    {
        test_pass_flag = 0U;
    }

    printf("TEST_FLAG:IIC_Test_Slave_To_Slave_Copy:%u\r\n", (unsigned int)test_pass_flag);
    printf("SUITE_COMPLETE\r\n");

    while (1)
    {
    }
}
