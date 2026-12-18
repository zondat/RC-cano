/********************************** (C) COPYRIGHT *******************************
 * File Name          : main.c
 * Author             : WCH
 * Version            : V1.0.0
 * Date               : 2024/01/01
 * Description        : Main program body.
 *********************************************************************************
 * Copyright (c) 2021 Nanjing Qinheng Microelectronics Co., Ltd.
 * Attention: This software (modified or not) and binary are used for
 * microcontroller manufactured by Nanjing Qinheng Microelectronics.
 *******************************************************************************/

/*
 *@Note
 *Multiprocessor communication mode routine:
 *Master:USART1_Tx(PD5)\USART1_Rx(PD6).
 *This routine demonstrates that USART1 receives the data sent by CH341 and inverts
 *it and sends it (baud rate 115200).
 *
 *Hardware connection:PD5 -- Rx
 *                     PD6 -- Tx
 *
 */

#include "debug.h"
#include "LED/led.hpp"
#include "RF24/rf24.hpp"

Led *led = nullptr;

/* Global define */
RF24* radio = nullptr;

/* Global Variable */
vu8 val;

/*********************************************************************
 * @fn      USARTx_CFG
 *
 * @brief   Initializes the USART1 peripheral.
 *
 * @return  none
 */
void USARTx_CFG(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    USART_InitTypeDef USART_InitStructure = {0};

    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOD | RCC_PB2Periph_USART1, ENABLE);

    /* USART1 TX-->D.5   RX-->D.6 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;

    USART_Init(USART1, &USART_InitStructure);
    USART_Cmd(USART1, ENABLE);
}

/*********************************************************************
 * @fn      main
 *
 * @brief   Main program.
 *
 * @return  none
 */


/* LO1 (PA0) v¨¤ LO2 (PA2) m? ho¨¤n to¨¤n */
void Motor_LO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOA | RCC_PB2Periph_AFIO, ENABLE);

    AFIO->PCFR1 &= ~(0x3 << 6);
    AFIO->PCFR1 |= (0x4 << 6); /* 0100 */

    /* PA0 = LO1, PA2 = LO2, c?u h¨¬nh l¨¤ ??u ra push-pull */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_2;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* Xu?t m?c cao li¨ºn t?c, t??ng ???ng "m? ho¨¤n to¨¤n" */
    GPIO_SetBits(GPIOA, GPIO_Pin_0 | GPIO_Pin_2);
}

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();

    led = new Led(GPIOA, GPIO_Pin_5);
    led->init();

    radio = new RF24(GPIOD, GPIO_Pin_2,
                    GPIOA, GPIO_Pin_4,
                    GPIOD, GPIO_Pin_4,
                    GPIOD, GPIO_Pin_6,
                    GPIOD, GPIO_Pin_5,
                    SPI1,
                    GPIO_PartialRemap4_SPI1);

    if (!radio->begin()) led->isError();
    else led->isReady();

    

    // RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOA, ENABLE);
    // GPIO_InitTypeDef g = {0};
    // g.GPIO_Pin   = GPIO_Pin_5;
    // g.GPIO_Mode  = GPIO_Mode_Out_PP;
    // g.GPIO_Speed = GPIO_Speed_30MHz;
    // GPIO_Init(GPIOA, &g);
    // GPIO_SetBits(GPIOA, GPIO_Pin_5);
 
    // while(1) {
    //     GPIO_SetBits(GPIOA, GPIO_Pin_5);
    //     Delay_Ms(500);
    //     GPIO_ResetBits(GPIOA, GPIO_Pin_5);
    //     Delay_Ms(500);
    // }
    
    // uint8_t attempt = 3;
    // led.init();
    // led.isReady();
    
    // if (attempt>0) led.isReady();
    // else led.isError();
    // // radio.begin();
    //     // Motor_LO_Init();

    while(1);
}
