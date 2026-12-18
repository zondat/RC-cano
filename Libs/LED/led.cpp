#include "led.hpp"
#include "ch32v00x_rcc.h"
#include "ch32v00x_gpio.h"
// #include "debug.h"

/* Constructor*/
Led::Led(GPIO_TypeDef* port, uint16_t pin)
{
    port_ = port;
    pin_  = pin;
}

void Led::init() {
    if (port_ == GPIOA) {
        RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOA, ENABLE);
    }  else if (port_ == GPIOC) {
        RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOC, ENABLE);
    }  else if(port_ == GPIOD) {
        RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOD, ENABLE);
    }

    GPIO_InitTypeDef g = {0};
    g.GPIO_Pin   = pin_;
    g.GPIO_Mode  = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_Init(port_, &g);

    off();
}

void Led::on()     { GPIO_SetBits(port_, pin_);   }
void Led::off()    { GPIO_ResetBits(port_, pin_); }
void Led::toggle() { GPIO_WriteBit(port_, pin_,
                        (BitAction)(1 - GPIO_ReadOutputDataBit(port_, pin_))); }

void Led::blink(uint8_t times, uint16_t on_ms, uint16_t off_ms)
{
    for(uint8_t i = 0; i < times; i++) {
        on();
        Delay_Ms(on_ms);
        off();
        Delay_Ms(off_ms);
    }
}

void Led::isReady()
{
    blink(3, 75, 75);
    blink(3, 450, 250);
    on();
}

void Led::isConnecting()
{
    blink(7, 50, 50);
    off();
}

void Led::isError()
{
    for(uint8_t i = 0; i < 3; i++) {
        blink(3, 75, 100);
        blink(1, 450, 300);
    }
    off();
}