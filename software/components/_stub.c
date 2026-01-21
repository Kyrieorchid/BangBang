#include "stm32f10x_usart.h"

uint32_t _write(int fd, const void* ptr, uint32_t len)
{
    (void)fd;

    for(uint8_t i=0;i<len;i++)
    {
        USART_SendData(USART1, *(uint8_t*)ptr);
        ptr++;
    }
    
    return len;
    (void)fd;
    (void)ptr;
    (void)len;

    return -1;
}