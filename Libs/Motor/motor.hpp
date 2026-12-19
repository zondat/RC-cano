#ifndef MOTOR_HPP
#define MOTOR_HPP

#include <stdint.h>
#include "ch32v00x.h"

/* Ch? cho ph¨¦p bi¨ºn d?ch tr¨ºn d¨°ng CH32M (c¨® pre-driver LO/HO t¨ªch h?p) */
#if !defined(CH32M007) && !defined(CH32M007E8) && !defined(BOARD_CH32M007)
    #warning  "Motor library only supports CH32M007 (CH32M series with integrated pre-driver)"
#endif

class Motor {
public:
    /* port: GPIOA, pin: GPIO_Pin_0 (LO1) ho?c GPIO_Pin_2 (LO2) */
    Motor(GPIO_TypeDef *port, uint16_t pin);

    void init();
    void on();
    void off();

private:
    GPIO_TypeDef *port_;
    uint16_t      pin_;
};

#endif