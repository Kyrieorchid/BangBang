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
    SDA_L;
    _delay();
    SCL_L;
}

void _stop(void)
{
    /*TODO*/
}

void _send_byte(uint8_t* pByte)
{
    /*TODO*/
}

void _send_bytes(uint8_t* pByte, uint32_t Length)
{
    /*TODO*/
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
