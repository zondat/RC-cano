#ifndef RF24_CH32_HPP
#define RF24_CH32_HPP

#include <stdint.h>
#include "ch32v00x.h"

/* T?c ?? d? li?u ¡ª gi?ng RF24 Arduino */
#define RF24_1MBPS    0x00
#define RF24_2MBPS    0x08
#define RF24_250KBPS  0x20

/* C?ng su?t ph¨¢t ¡ª gi?ng RF24 Arduino */
#define RF24_PA_MIN   0x00
#define RF24_PA_LOW   0x02
#define RF24_PA_HIGH  0x04
#define RF24_PA_MAX   0x06

class RF24 {
public:
    /* Khai b¨¢o to¨¤n b? ch?n m?t l?n duy nh?t */
    RF24(GPIO_TypeDef *ce_port,   uint16_t ce_pin,
         GPIO_TypeDef *csn_port,  uint16_t csn_pin,
         GPIO_TypeDef *sck_port,  uint16_t sck_pin,
         GPIO_TypeDef *mosi_port, uint16_t mosi_pin,
         GPIO_TypeDef *miso_port, uint16_t miso_pin,
         SPI_TypeDef  *spi,
         uint32_t      remap = 0);

    bool begin();

    void setChannel(uint8_t ch);
    void setPayloadSize(uint8_t size);
    void setDataRate(uint8_t rate);
    void setPALevel(uint8_t level);
    void setAutoAck(bool enable);

    void openWritingPipe(uint64_t addr);
    void openReadingPipe(uint8_t pipe, uint64_t addr);

    void startListening();
    void stopListening();

    bool available();
    void read(uint8_t *buf, uint8_t len);
    bool write(const uint8_t *buf, uint8_t len);

private:
    /* Ph?n c?ng */
    GPIO_TypeDef *ce_port_, *csn_port_;
    GPIO_TypeDef *sck_port_, *mosi_port_, *miso_port_;
    SPI_TypeDef  *spi_;
    uint16_t ce_pin_, csn_pin_, sck_pin_, mosi_pin_, miso_pin_;
    uint32_t remap_;

    /* C?u h¨¬nh RF */
    uint8_t channel_;
    uint8_t payload_size_;
    bool    auto_ack_;

    void ceHigh();
    void ceLow();
    void csnHigh();
    void csnLow();

    uint8_t spiTransfer(uint8_t data);
    void writeReg(uint8_t reg, uint8_t val);
    uint8_t readReg(uint8_t reg);
    void writeAddr(uint8_t reg, uint64_t addr);
    void writeCmd(uint8_t cmd);
};

#endif