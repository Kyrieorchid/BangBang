#ifndef BANG_IIC_H
#define BANG_IIC_H

#include <stdint.h>
#include "stm32f10x.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"

#define GPIO_SCL 15
#define GPIO_SDA 16

#define SCL_H (GPIOA->ODR |= (1 << GPIO_SCL))
#define SCL_L (GPIOA->ODR &= ~(1 << GPIO_SCL))
#define SDA_H (GPIOA->ODR |= (1 << GPIO_SDA))
#define SDA_L (GPIOA->ODR &= ~(1 << GPIO_SDA))

#define Read_SDA() ((GPIOA->ODR >> GPIO_SDA) & 1U)

#endif
