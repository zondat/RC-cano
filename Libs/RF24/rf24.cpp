#include "rf24.hpp"
#include "ch32v00x_rcc.h"
#include "ch32v00x_gpio.h"
#include "ch32v00x_spi.h"
#include "debug.h"

/* Thanh ghi */
#define REG_CONFIG      0x00
#define REG_EN_AA       0x01
#define REG_EN_RXADDR   0x02
#define REG_SETUP_AW    0x03
#define REG_SETUP_RETR  0x04
#define REG_RF_CH       0x05
#define REG_RF_SETUP    0x06
#define REG_STATUS      0x07
#define REG_RX_ADDR_P0  0x0A
#define REG_RX_ADDR_P1  0x0B
#define REG_TX_ADDR     0x10
#define REG_RX_PW_P0    0x11
#define REG_RX_PW_P1    0x12

/* L?nh */
#define CMD_R_REGISTER    0x00
#define CMD_W_REGISTER    0x20
#define CMD_R_RX_PAYLOAD  0x61
#define CMD_W_TX_PAYLOAD  0xA0
#define CMD_FLUSH_TX      0xE1
#define CMD_FLUSH_RX      0xE2
#define CMD_NOP           0xFF

RF24::RF24(GPIO_TypeDef *ce_port,   uint16_t ce_pin,
           GPIO_TypeDef *csn_port,  uint16_t csn_pin,
           GPIO_TypeDef *sck_port,  uint16_t sck_pin,
           GPIO_TypeDef *mosi_port, uint16_t mosi_pin,
           GPIO_TypeDef *miso_port, uint16_t miso_pin,
           SPI_TypeDef  *spi,
           uint32_t      remap)
{
    ce_port_   = ce_port;   ce_pin_   = ce_pin;
    csn_port_  = csn_port;  csn_pin_  = csn_pin;
    spi_       = spi;
    sck_port_  = sck_port;  sck_pin_  = sck_pin;
    mosi_port_ = mosi_port; mosi_pin_ = mosi_pin;
    miso_port_ = miso_port; miso_pin_ = miso_pin;
    remap_     = remap;

    channel_      = 76;
    payload_size_ = 32;
    auto_ack_     = true;
}

void RF24::ceHigh()  { GPIO_SetBits(ce_port_, ce_pin_); }
void RF24::ceLow()   { GPIO_ResetBits(ce_port_, ce_pin_); }
void RF24::csnHigh() { GPIO_SetBits(csn_port_, csn_pin_); }
void RF24::csnLow()  { GPIO_ResetBits(csn_port_, csn_pin_); }

uint8_t RF24::spiTransfer(uint8_t data)
{
    while(SPI_I2S_GetFlagStatus(spi_, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(spi_, data);
    while(SPI_I2S_GetFlagStatus(spi_, SPI_I2S_FLAG_RXNE) == RESET);
    return (uint8_t)SPI_I2S_ReceiveData(spi_);
}

void RF24::writeReg(uint8_t reg, uint8_t val)
{
    csnLow();
    spiTransfer(CMD_W_REGISTER | reg);
    spiTransfer(val);
    csnHigh();
}

uint8_t RF24::readReg(uint8_t reg)
{
    csnLow();
    spiTransfer(CMD_R_REGISTER | reg);
    uint8_t v = spiTransfer(CMD_NOP);
    csnHigh();
    return v;
}

void RF24::writeAddr(uint8_t reg, uint64_t addr)
{
    csnLow();
    spiTransfer(CMD_W_REGISTER | reg);
    for(int i = 0; i < 5; i++)
        spiTransfer((addr >> (8 * i)) & 0xFF);
    csnHigh();
}

void RF24::writeCmd(uint8_t cmd)
{
    csnLow();
    spiTransfer(cmd);
    csnHigh();
}

bool RF24::begin()
{
    /* B?t clock */
    RCC_PB2PeriphClockCmd(RCC_PB2Periph_GPIOA |
                           RCC_PB2Periph_GPIOC |
                           RCC_PB2Periph_GPIOD |
                           RCC_PB2Periph_AFIO |
                           RCC_PB2Periph_SPI1, ENABLE);

    /* CE, CSN: GPIO th??ng */
    GPIO_InitTypeDef g = {0};
    g.GPIO_Mode  = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_30MHz;

    g.GPIO_Pin = ce_pin_;  GPIO_Init(ce_port_, &g);
    g.GPIO_Pin = csn_pin_; GPIO_Init(csn_port_, &g);

    ceLow();
    csnHigh();

    /* Remap SPI n?u c? y?u c?u */
    if(remap_) GPIO_PinRemapConfig(remap_, ENABLE);

    /* SCK, MOSI: AF push-pull */
    g.GPIO_Pin   = sck_pin_;
    g.GPIO_Mode  = GPIO_Mode_AF_PP;
    g.GPIO_Speed = GPIO_Speed_30MHz;
    GPIO_Init(sck_port_, &g);

    g.GPIO_Pin = mosi_pin_;
    GPIO_Init(mosi_port_, &g);

    /* MISO: input floating */
    g.GPIO_Pin  = miso_pin_;
    g.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(miso_port_, &g);

    /* SPI: master, mode 0, ~1.5MHz */
    SPI_InitTypeDef s = {0};
    s.SPI_Direction         = SPI_Direction_2Lines_FullDuplex;
    s.SPI_Mode              = SPI_Mode_Master;
    s.SPI_DataSize          = SPI_DataSize_8b;
    s.SPI_CPOL              = SPI_CPOL_Low;
    s.SPI_CPHA              = SPI_CPHA_1Edge;
    s.SPI_NSS               = SPI_NSS_Soft;
    s.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_32;
    s.SPI_FirstBit          = SPI_FirstBit_MSB;
    s.SPI_CRCPolynomial     = 7;
    SPI_Init(spi_, &s);
    SPI_Cmd(spi_, ENABLE);

    /* Ki?m tra chip */
    Delay_Ms(50);
    writeReg(REG_CONFIG, 0x08);
    Delay_Ms(5);

    uint8_t cfg = readReg(REG_CONFIG);
    if(cfg == 0x00 || cfg == 0xFF) return false;

    /* C?u h?nh RF */
    writeAddr(REG_TX_ADDR,    0x314E6F6465ULL);
    writeAddr(REG_RX_ADDR_P0, 0x314E6F6465ULL);
    writeAddr(REG_RX_ADDR_P1, 0x314E6F6465ULL);

    writeReg(REG_EN_AA,      auto_ack_ ? 0x03 : 0x00);
    writeReg(REG_EN_RXADDR,  0x03);
    writeReg(REG_SETUP_AW,   0x03);
    writeReg(REG_SETUP_RETR, 0x1A);
    writeReg(REG_RF_CH,      channel_);
    writeReg(REG_RF_SETUP,   0x06);
    writeReg(REG_RX_PW_P0,   payload_size_);
    writeReg(REG_RX_PW_P1,   payload_size_);

    writeCmd(CMD_FLUSH_TX);
    writeCmd(CMD_FLUSH_RX);
    writeReg(REG_STATUS, 0x70);
    writeReg(REG_CONFIG, 0x0F);
    Delay_Ms(5);

    return true;
}

void RF24::setChannel(uint8_t ch)
{
    channel_ = ch;
    writeReg(REG_RF_CH, ch);
}

void RF24::setPayloadSize(uint8_t size)
{
    if(size > 32) size = 32;
    payload_size_ = size;
    writeReg(REG_RX_PW_P0, size);
    writeReg(REG_RX_PW_P1, size);
}

void RF24::setDataRate(uint8_t rate)
{
    uint8_t v = readReg(REG_RF_SETUP);
    v &= ~0x28; v |= rate;
    writeReg(REG_RF_SETUP, v);
}

void RF24::setPALevel(uint8_t level)
{
    uint8_t v = readReg(REG_RF_SETUP);
    v &= ~0x06; v |= level;
    writeReg(REG_RF_SETUP, v);
}

void RF24::setAutoAck(bool enable)
{
    auto_ack_ = enable;
    writeReg(REG_EN_AA, enable ? 0x03 : 0x00);
}

void RF24::openWritingPipe(uint64_t addr)
{
    writeAddr(REG_TX_ADDR, addr);
    writeAddr(REG_RX_ADDR_P0, addr);
}

void RF24::openReadingPipe(uint8_t pipe, uint64_t addr)
{
    if(pipe == 0)      writeAddr(REG_RX_ADDR_P0, addr);
    else if(pipe == 1) writeAddr(REG_RX_ADDR_P1, addr);
}

void RF24::startListening()
{
    writeReg(REG_CONFIG, 0x0F);
    ceHigh();
    Delay_Ms(1);
}

void RF24::stopListening()
{
    ceLow();
    writeReg(REG_CONFIG, 0x0E);
    Delay_Ms(1);
}

bool RF24::available()
{
    return (readReg(REG_STATUS) & 0x40) ? true : false;
}

void RF24::read(uint8_t *buf, uint8_t len)
{
    csnLow();
    spiTransfer(CMD_R_RX_PAYLOAD);
    for(uint8_t i = 0; i < len; i++)
        buf[i] = spiTransfer(CMD_NOP);
    csnHigh();
    writeReg(REG_STATUS, 0x40);
}

bool RF24::write(const uint8_t *buf, uint8_t len)
{
    ceLow();
    writeCmd(CMD_FLUSH_TX);
    writeReg(REG_STATUS, 0x70);

    csnLow();
    spiTransfer(CMD_W_TX_PAYLOAD);
    for(uint8_t i = 0; i < len; i++)
        spiTransfer(buf[i]);
    csnHigh();

    ceHigh();
    Delay_Ms(1);
    ceLow();

    uint32_t timeout = 100000;
    uint8_t s;
    while(timeout--) {
        s = readReg(REG_STATUS);
        if(s & 0x30) break;
    }
    writeReg(REG_STATUS, 0x70);
    return (s & 0x20) ? true : false;
}