/*
 * Copyright (C) 2015 Infineon Technologies AG. All rights reserved.
 *
 * Infineon Technologies AG (Infineon) is supplying this software for use with
 * Infineon's microcontrollers.
 * This file can be freely distributed within development tools that are
 * supporting such microcontrollers.
 *
 * THIS SOFTWARE IS PROVIDED "AS IS". NO WARRANTIES, WHETHER EXPRESS, IMPLIED
 * OR STATUTORY, INCLUDING, BUT NOT LIMITED TO, IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE APPLY TO THIS SOFTWARE.
 * INFINEON SHALL NOT, IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL,
 * OR CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.
 *
 */

/**
 * @file
 * @date 13 Oct, 2015
 * @version 1.0.0
 * @brief XMC4700/4800 Relax Kit UART demo example based on XMC Lib.
 *
 * The UART example initializes the UART with 19200baud, 8 data bits, 1 stop bit, no parity.
 * First the zero terminated string "Infineon" is send. Afterwards 10 bytes are
 * received and returned to sender.
 *
 * History <br>
 *
 * Version 1.0.0 Initial <br>
 *
 */

#include "xmc_uart.h"
#include "xmc_gpio.h"
#include "xmc_usic.h"

int enableuart(void)
{
  uint8_t Send_Data[] = "Infineon\n";
  uint8_t Rec_Data[10];
  uint8_t index = 0;

  //status = DAVE_Init();
  XMC_GPIO_CONFIG_t rx_config = {
                                  .mode             = XMC_GPIO_MODE_INPUT_TRISTATE,
                                  .output_level     = XMC_GPIO_OUTPUT_LEVEL_HIGH,
                                  .output_strength  = XMC_GPIO_OUTPUT_STRENGTH_STRONG_SOFT_EDGE
                                };


  XMC_GPIO_CONFIG_t tx_config = {
                                   .mode             = XMC_GPIO_MODE_OUTPUT_PUSH_PULL_ALT2,
                                   .output_level     = XMC_GPIO_OUTPUT_LEVEL_HIGH,
                                   .output_strength  = XMC_GPIO_OUTPUT_STRENGTH_STRONG_SOFT_EDGE
                                 };

  XMC_UART_CH_CONFIG_t uart_config = {
                                        .baudrate       = 19200,
                                        .data_bits      = 8,
                                        .frame_length   = 8,
                                        .stop_bits      = 1,
                                        .oversampling   = 16,
                                        .parity_mode    = XMC_USIC_CH_PARITY_MODE_NONE
                                      };




  /*Initialize and configure UART0 on channel 0 */
  XMC_UART_CH_Init(XMC_UART0_CH0, &uart_config);

  /*Configure RX*/
  XMC_GPIO_Init(P1_4, &rx_config);

  /*Configure TX*/
  XMC_GPIO_Init(P1_5, &tx_config);

  /*Set input source path*/
  XMC_USIC_CH_SetInputSource(XMC_UART0_CH0, XMC_USIC_CH_INPUT_DX0, 1U);

  /*Configure transmit FIFO*/
  XMC_USIC_CH_TXFIFO_Configure(XMC_UART0_CH0, 16U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 1U);

  /*Configure receive FIFO*/
  XMC_USIC_CH_RXFIFO_Configure(XMC_UART0_CH0, 0U, XMC_USIC_CH_FIFO_SIZE_16WORDS, 15U);

  /*Start UART */
  XMC_UART_CH_Start(XMC_UART0_CH0);

#if 0
  /*Transmit the string "Infineon" */
  while(Send_Data[index] != 0)
    {
      XMC_UART_CH_Transmit(XMC_UART0_CH0,Send_Data[index]);
      index++;

      /*Wait for transmit buffer interrupt to fill it again with remaining data */
      while((XMC_USIC_CH_TXFIFO_GetEvent(XMC_UART0_CH0) & XMC_USIC_CH_TXFIFO_EVENT_STANDARD) == 0);
      XMC_USIC_CH_TXFIFO_ClearEvent(XMC_UART0_CH0, 256);
    }

  /* Receive 10 bytes input */
  index = 0;
  /* Wait till 10 bytes are received */
  while (index < 5)
    {
      if (!XMC_USIC_CH_RXFIFO_IsEmpty (XMC_UART0_CH0))
        {
          Rec_Data[index] = XMC_UART_CH_GetReceivedData(XMC_UART0_CH0);
          index++;
        }
    }

  /*Transmit the received data */
  index = 0;
  while( index < 5 )
    {
      XMC_UART_CH_Transmit(XMC_UART0_CH0,Rec_Data[index]);
      index++;

      /*Wait for transmit buffer interrupt to fill it again with remaining data */
       while ((XMC_USIC_CH_TXFIFO_GetEvent (XMC_UART0_CH0) & XMC_USIC_CH_TXFIFO_EVENT_STANDARD) == 0);
       XMC_USIC_CH_TXFIFO_ClearEvent(XMC_UART0_CH0, 256);
    }
#endif
  return 1U;
}


int putchar(int ch) 
{
      XMC_UART_CH_Transmit(XMC_UART0_CH0, ch);

      /*Wait for transmit buffer interrupt to fill it again with remaining data */
      while((XMC_USIC_CH_TXFIFO_GetEvent(XMC_UART0_CH0) & XMC_USIC_CH_TXFIFO_EVENT_STANDARD) == 0);
      XMC_USIC_CH_TXFIFO_ClearEvent(XMC_UART0_CH0, 256);
      return ch;
}

#if 0
int _write(int file, unsigned char *buf, int nbytes)
{
    int i;
    for (i = 0; i < nbytes; i++)
    {
        putchar(*(char*) buf++);
    }
    return (nbytes);
}
#endif

int _write(int file, char *buf, int nbytes)
{
    for (int i = 0; i < nbytes; i++)
    {
        putchar(buf[i]);
    }
    return nbytes;
}

