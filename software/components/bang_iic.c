#include "bang_iic.h"

void _delay(void)
{
    for(uint8_t i=0;i<8;i++)
    {
        /*do nothing*/
    }
}

void _start(void)
{
    SCL_H;
    SDA_H;
    _delay();
    SDA_L;      //start event
    _delay();
    SCL_L;
}

void _stop(void)
{
    SDA_L;
    SCL_H;
    _delay();
    SDA_H;      //stop event
    _delay();
}

uint8_t _wait_ACK()
{
    uint8_t timeout = 0;

    SDA_H;
    _delay();
    SCL_H;
    _delay();
    while(1 == Read_SDA())
    {
        timeout++;
        if(timeout >= 200)
        {
            _stop();
            return 1;       //NACK
        }
    }
    SCL_L;

    return 0;       //ACK
}

void _send_byte(uint8_t* pByte)
{
    for(uint8_t i=0;i<8;i++)
    {
        if(1 == *pByte & 0x80)
            SDA_H;
        else
            SDA_L;
        *pByte <<= 1;
        _delay();
        SCL_H;
        _delay();
        SCL_L;
        _delay();
    }
}

uint8_t _read_byte(uint8_t ack)
{
    uint8_t receive = 0;
    SDA_H;      // Ensure SDA is High (input mode)
    for(uint8_t i=0;i<8;i++)
    for(uint8_t i = 0; i < 8; i++) {
        SCL_L; _delay();
        SCL_H;
        receive <<= 1;
        if(1 == Read_SDA()) receive++;
        _delay();
    }
    // Send ACK (0) or NACK (1)
    if(ack)
        SDA_L;
    else 
        SDA_H;
    SCL_H; _delay();
    SCL_L;

    return receive;
}

void _send_bytes(uint8_t* pByte, uint32_t Length)
{
    for(uint8_t i=0; i<Length; i++)
    {
        _send_byte(&pByte[i]);
    }
}

void iic_init(void)
{
    GPIO_InitTypeDef scl_struct, sda_struct;

    scl_struct.GPIO_Mode = GPIO_Mode_Out_PP;
    scl_struct.GPIO_Pin = GPIO_SCL;
    scl_struct.GPIO_Speed = GPIO_Speed_2MHz;

    sda_struct.GPIO_Mode = GPIO_Mode_Out_PP;
    sda_struct.GPIO_Pin = GPIO_SDA;
    sda_struct.GPIO_Speed = GPIO_Speed_2MHz;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    GPIO_Init(GPIOA, &scl_struct);
    GPIO_Init(GPIOA, &sda_struct);

    _delay();
    GPIO_SetBits(GPIOA, GPIO_SCL | GPIO_SDA);
}

void iic_deinit()
{
    /*TODO*/
}
