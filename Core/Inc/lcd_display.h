#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include "stm32f0xx_hal.h"
#include <stdint.h>

#define CLEAR 0x01
#define FUNC_SET 0x03
#define HALF_PIN_MODE 0x02
#define DISP_OFF 0x08
#define DISP_ON 0x0C
#define ENTRY 0x06

typedef struct
{
    //8 bit Mode
    GPIO_TypeDef *data_pin_ports[4];
    uint16_t data_pin[4];

    //Enable pin
    GPIO_TypeDef *enable_pin_port;
    uint16_t enable_pin;

    //Register Select
    GPIO_TypeDef *register_pin_port;
    uint16_t register_pin;

}LCD_HandleTypeDef ;

HAL_StatusTypeDef beginLCD(LCD_HandleTypeDef *lcdh);
void clearDisplay(LCD_HandleTypeDef *lcdh);
void writeLCD(LCD_HandleTypeDef *lcdh, char *pMessage);

#endif
