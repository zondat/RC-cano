#ifndef LED_CH32_HPP
#define LED_CH32_HPP

#include <stdint.h>
#include "ch32v00x.h"

class Led {
public:
    Led(GPIO_TypeDef *port = GPIOA, uint16_t pin = GPIO_Pin_5);

    void init();
    void isReady();        
    void isConnecting();  
    void isError();        
    void on();
    void off();
    void toggle();
    void blink(uint8_t times, uint16_t on_ms, uint16_t off_ms);

private:
    GPIO_TypeDef *port_;
    uint16_t      pin_;
};

#endif