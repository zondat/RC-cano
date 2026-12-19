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
#include "RF24/rfmessage.hpp"


Led *led = nullptr;

/* Global define */
RF24 *radio = nullptr;
RfMessage msg;
uint64_t address = 0x65646F4E31ULL;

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
#include "Motor/motor.hpp"
Motor *motorLeft = nullptr, *motorRight = nullptr;

#define JITTER 200
#define PPM_MID (PPM_MAX + PPM_MIN) / 2

int main(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
    SystemCoreClockUpdate();
    Delay_Init();

    led = new Led(GPIOA, GPIO_Pin_5);
    led->init();

    motorLeft = new Motor(GPIOA, GPIO_Pin_0);
    motorLeft->init();
    motorRight = new Motor(GPIOA, GPIO_Pin_2);
    motorRight->init();

    radio = new RF24(GPIOD, GPIO_Pin_2,
                     GPIOA, GPIO_Pin_4,
                     GPIOD, GPIO_Pin_4,
                     GPIOD, GPIO_Pin_6,
                     GPIOD, GPIO_Pin_5,
                     SPI1,
                     GPIO_PartialRemap4_SPI1);

    while(!radio->begin()) led->isError();
    led->isReady();

    // // radio->setChannel(76);
    radio->setPayloadSize(sizeof(RfMessage)); /* 32 byte */
    radio->setDataRate(RF24_1MBPS);
    radio->setPALevel(RF24_PA_LOW);
    radio->setAutoAck(true);

    uint8_t pipe = 1;
    radio->openReadingPipe(pipe, address);
    radio->startListening();

    while(1)
    {
        if(radio->available())
        {
            radio->read((uint8_t *)&msg, sizeof(RfMessage));
            if(msg.channels[CHN_ARM] && msg.channels[CHN_THRUST] > PPM_MIN + JITTER)
            {
                if(msg.channels[CHN_AILERON] < PPM_MID - JITTER)
                {
                    motorLeft->off();
                    motorRight->on();
                }
                else if(msg.channels[CHN_AILERON] > PPM_MID + JITTER)
                {
                    motorLeft->on();
                    motorRight->off();
                }
                else
                {
                    motorLeft->on();
                    motorRight->on();
                }
            }
            else
            {
                motorLeft->off();
                motorRight->off();
            }
        }
        else
        {
            motorLeft->off();
            motorRight->off();
        }
        Delay_Ms(35);
    }
}
