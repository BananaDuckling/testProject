#include "lcd_display.h"
#include "stm32f0xx_hal.h"
#include "stm32f0xx_hal_gpio.h"

static void sendHalfCommand(LCD_HandleTypeDef *lcdh, uint8_t command);
static void sendFullCommand(LCD_HandleTypeDef *lcdh, uint8_t command);
static void readData(GPIO_TypeDef *enable_port, uint16_t enable_pin);


void clearDisplay(LCD_HandleTypeDef *lcdh)
{}

HAL_StatusTypeDef beginLCD(LCD_HandleTypeDef *lcdh)
{
    if (lcdh == NULL) return HAL_ERROR;
    
    HAL_Delay(40);
    HAL_GPIO_WritePin(lcdh->register_pin_port, lcdh->register_pin, GPIO_PIN_RESET);
    //Turn into 4 bit mode
    sendHalfCommand(lcdh, FUNC_SET);
    HAL_Delay(5);
    sendHalfCommand(lcdh, FUNC_SET);
    HAL_Delay(1);
    sendHalfCommand(lcdh, FUNC_SET);
    sendHalfCommand(lcdh, HALF_PIN_MODE);
    sendFullCommand(lcdh, 0x28); //4 bit mode, 2 lines, 5 by 8 dots
    sendFullCommand(lcdh, DISP_OFF);
    sendFullCommand(lcdh, CLEAR);
    HAL_Delay(2);
    sendFullCommand(lcdh, ENTRY);
    sendFullCommand(lcdh, DISP_ON);
    

    return HAL_OK;
}

void writeLCD(LCD_HandleTypeDef *lcdh, char *pMessage)
{
    while (*pMessage)
    {
        // Set RS high for data mode
        HAL_GPIO_WritePin(lcdh->register_pin_port, lcdh->register_pin, GPIO_PIN_SET);
        sendFullCommand(lcdh, *pMessage);
        pMessage++;
    }
    // Set RS low when done
    HAL_GPIO_WritePin(lcdh->register_pin_port, lcdh->register_pin, GPIO_PIN_RESET);
}

static void sendHalfCommand(LCD_HandleTypeDef *lcdh, uint8_t command)
{
    for (int i = 0; i < 4; i++)
        HAL_GPIO_WritePin(lcdh->data_pin_ports[i], lcdh->data_pin[i], (command >> i) & 0x01);
    readData(lcdh->enable_pin_port, lcdh->enable_pin);
}

static void sendFullCommand(LCD_HandleTypeDef *lcdh, uint8_t command)
{
    for (uint8_t j = 0; j < 2; j++)
    {
        uint8_t shiftCommand = (j == 0) ? (command >> 4) : (command & 0x0F);
        for (int i = 0; i < 4; i++)
            HAL_GPIO_WritePin(lcdh->data_pin_ports[i], lcdh->data_pin[i], (shiftCommand >> i) & 0x01);
        readData(lcdh->enable_pin_port, lcdh->enable_pin);
    }
    /*
    for (int j = 0; j < 7, j++)

        HAL_GPIO_WritePin(lcdh->data_pin_ports[i], lcdh->data_pin[i], (command << j) & 0x10);
    readData(lcdh->enable_pin_port, lcdh->enable_pin);
    */
}

static void readData(GPIO_TypeDef *enable_port, uint16_t enable_pin)
{
    HAL_GPIO_WritePin(enable_port, enable_pin, GPIO_PIN_SET);
    HAL_Delay(2);
    HAL_GPIO_WritePin(enable_port, enable_pin, GPIO_PIN_RESET);
    HAL_Delay(2);
}

