/*
 * dht11.h
 *
 *  Created on: 24 mai 2026
 *      Author: OURAOUI
 *
 *  Description : Driver for DHT11 sensor (Temperature and Humidity)
 */

#ifndef DHT11_DHT11_H_
#define DHT11_DHT11_H_

#include <stdint.h>


#define DHT11_OK        0
#define DHT11_ERROR     1
#define DHT11_TIMEOUT   2

/*
 * Initializes the DHT11 sensor
 * Must be called once at startup
 * */
//void DHT11_init();
void DHT11_Init(void);
/**
* Reads temperature and humidity
* @param temp: pointer to store temperature (degrees Celsius)
* @param humi: pointer to store humidity (percentage)
* @return DHT11_OK if successful, error code otherwise
*/
//uint8_t DHT11_Read(float* temp, float* humi);
uint8_t DHT11_Read_Int(int *temp, int *humi);

/**
* Reads only the temperature
* @return temperature in degrees Celsius, -999.0 if error
*/
float DHT11_GetTemperature(void);


/**
* Reads only humidity
* @return humidity as a percentage, -999.0 if error
*/
float DHT11_GetHumidity(void);


#endif /* DHT11_DHT11_H_ */
