/*
 * init.h
 *
 *  Created on: Nov 22, 2026
 *      Author: leptichj
 */

#ifndef INIT_H_
#define INIT_H_

typedef struct{
	float voltage;
	int temp;
} temp_lookup;

void init_adc3(void);
void init_adc2(void);
void init_adc1(void);

void initTimer(void);

int fdcan1_send_ext(uint32_t id, const uint8_t *data, uint8_t len);

void cycle(int count);

void GPIO_init(void);

void fdcan_init(void);

void delay_cycles(volatile uint32_t n);
void fpu_enable(void);

int mintemp(int temperature1, int temperature2, int temperature3);

int maxtemp(int temperature1, int temperature2, int temperature3);

void sendCan(uint8_t min_temp, uint8_t avg_temp, uint8_t max_temp);

int temperature_calc(float volt);


#endif /* INIT_H_ */
