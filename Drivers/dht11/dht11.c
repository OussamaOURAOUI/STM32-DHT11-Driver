/*
 * dht11.c
 * DHT11 sensor driver implementation
 */

#include "dht11.h"
#include "main.h"

// Delay function
extern void delay_us(uint16_t us);

// Driver state
static uint8_t is_initialized = 0;

// Private prototype functions
static void DHT11_Mode_Output(void);
static void DHT11_Mode_Input(void);
static uint8_t DHT11_ReadByte(void);
static uint8_t DHT11_Start(void);

//--------------------------------------------------------------
// Private functions
//--------------------------------------------------------------

static void DHT11_Mode_Output(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = DHT11_PIN_Pin;
    gpio.Mode = GPIO_MODE_OUTPUT_PP;
    gpio.Pull = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DHT11_PIN_GPIO_Port, &gpio);
}

static void DHT11_Mode_Input(void)
{
    GPIO_InitTypeDef gpio = {0};
    gpio.Pin = DHT11_PIN_Pin;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(DHT11_PIN_GPIO_Port, &gpio);
}

static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, data = 0;

    for (i = 0; i < 8; i++)
    {
        while (HAL_GPIO_ReadPin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin) == GPIO_PIN_RESET);
        delay_us(40);

        if (HAL_GPIO_ReadPin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin) == GPIO_PIN_SET)
        {
            data |= (1 << (7 - i));
            while (HAL_GPIO_ReadPin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin) == GPIO_PIN_SET);
        }
    }
    return data;
}

static uint8_t DHT11_Start(void)
{
    DHT11_Mode_Output();
    HAL_GPIO_WritePin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin, GPIO_PIN_SET);
    delay_us(30);

    DHT11_Mode_Input();
    delay_us(40);

    if (HAL_GPIO_ReadPin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin) == GPIO_PIN_RESET)
    {
        while (HAL_GPIO_ReadPin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin) == GPIO_PIN_RESET);
        while (HAL_GPIO_ReadPin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin) == GPIO_PIN_SET);
        return DHT11_OK;
    }
    return DHT11_ERROR;
}

//--------------------------------------------------------------
// Public functions (APIs)
//--------------------------------------------------------------

void DHT11_Init(void)
{
    DHT11_Mode_Output();
    HAL_GPIO_WritePin(DHT11_PIN_GPIO_Port, DHT11_PIN_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
    is_initialized = 1;
}


uint8_t DHT11_Read(float *temp, float *humi)
{
    int t, h;
    uint8_t result = DHT11_Read_Int(&t, &h);
    if (result == DHT11_OK)
    {
        *temp = (float)t;
        *humi = (float)h;
    }
    return result;
}


uint8_t DHT11_Read_Int(int *temp, int *humi)
{
    uint8_t buffer[5];
    uint8_t i;

    if (!is_initialized)
        DHT11_Init();

    if (DHT11_Start() != DHT11_OK)
        return DHT11_ERROR;

    for (i = 0; i < 5; i++)
        buffer[i] = DHT11_ReadByte();

    if (buffer[0] + buffer[1] + buffer[2] + buffer[3] != buffer[4])
        return DHT11_ERROR;

    *humi = buffer[0];
    *temp = buffer[2];

    return DHT11_OK;
}

float DHT11_GetTemperature(void)
{
    int temp, humi;
    if (DHT11_Read_Int(&temp, &humi) == DHT11_OK)
        return (float)temp;
    return -999.0f;
}

float DHT11_GetHumidity(void)
{
    int temp, humi;
    if (DHT11_Read_Int(&temp, &humi) == DHT11_OK)
        return (float)humi;
    return -999.0f;
}
