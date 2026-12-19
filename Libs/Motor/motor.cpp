#include "motor.hpp"
#include "ch32v00x_rcc.h"
#include "ch32v00x_gpio.h"

Motor::Motor(GPIO_TypeDef *port, uint16_t pin)
{
    port_ = port;
    pin_  = pin;
}

void Motor::init()
{
    /* B?t clock GPIOA + AFIO */
    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOA |
                           RCC_PB2Periph_AFIO, ENABLE);

    /* TIM1_RM = 0100: LO1/LO2 do PA0/PA2 ?i?u khi?n */
    AFIO->PCFR1 &= ~(0x3 << 6);
    AFIO->PCFR1 |=  (0x4 << 6);

    /* Ch?n ?i?u khi?n l¨¤ output push-pull th??ng */
    GPIO_InitTypeDef g = {0};
    g.GPIO_Pin   = pin_;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_Init(port_, &g);

    off();
}

void Motor::on()
{
    GPIO_SetBits(port_, pin_);
}

void Motor::off()
{
    GPIO_ResetBits(port_, pin_);
}