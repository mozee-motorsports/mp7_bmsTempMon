/*
 * init.c
 *
 *  Created on: Nov 21, 2026
 *      Author: leptichj
 */
#include "stm32g491xx.h"
#include "init.h"

#define PB1_ON (1U << 1)
#define PB2_ON (1U << 2)
#define PB7_ON (1U << 7)
#define CAN_RAM_BYTES  0x350U
#define CAN1_RAM   (SRAMCAN_BASE)


#define V_REF (float) 3.3
#define SIZE 33
#define ORION_THERM_BCAST_ID   0x1839F380UL


temp_lookup vt_lookup[SIZE] = {
		{2.44, -40},
		{2.42, -35},
		{2.40, -30},
		{2.38, -25},
		{2.35, -20},
		{2.32, -15},
		{2.27, -10},
		{2.23, -5},
		{2.17, 0},
		{2.11, 5},
		{2.05, 10},
		{1.99, 15},
		{1.92, 20},
		{1.86, 25},
		{1.80, 30},
		{1.74, 35},
		{1.68, 40},
		{1.63, 45},
		{1.59, 50},
		{1.55, 55},
		{1.51, 60},
		{1.48, 65},
		{1.45, 70},
		{1.43, 75},
		{1.40, 80},
		{1.38, 85},
		{1.37, 90},
		{1.35, 95},
		{1.34, 100},
		{1.33, 105},
		{1.32, 110},
		{1.31, 115},
		{1.30, 120}
};


 void delay_cycles(volatile uint32_t n) { while (n--); }


void fpu_enable(void)
{
    SCB->CPACR |= (0xFU << 20);     /* CP10 + CP11 = full access (PM0214)   */
    __DSB();                        /* make sure the write completes...     */
    __ISB();                        /* ...before any FPU instruction runs   */
}


//Uses PC0 for ADC1
void init_adc1(void){
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOCEN | RCC_AHB2ENR_ADC12EN;

	ADC12_COMMON->CCR &= ~ADC_CCR_CKMODE_Msk;
	ADC12_COMMON ->CCR |= ADC_CCR_CKMODE_0;


	GPIOC -> MODER |= GPIO_MODER_MODE0;

	ADC1->CR &= ~ADC_CR_DEEPPWD;
	ADC1->CR |= ADC_CR_ADVREGEN;
	delay_cycles(1000);

	ADC1->CR &= ~ADC_CR_ADCALDIF;
	ADC1->CR |= ADC_CR_ADCAL;
	while (ADC1->CR & ADC_CR_ADCAL);
	delay_cycles(100);


	ADC1->ISR = ADC_ISR_ADRDY;
	ADC1->CR |= ADC_CR_ADEN;
	while (!(ADC1->ISR & ADC_ISR_ADRDY));
	ADC1->ISR = ADC_ISR_ADRDY;

	 ADC1->SQR1  = (0U  << ADC_SQR1_L_Pos)| (6U << ADC_SQR1_SQ1_Pos);
	 ADC1->SMPR1 = (4U  << ADC_SMPR1_SMP6_Pos);

	 ADC1 ->CR |= ADC_CR_ADSTART;

}
//Uses PA4 for ADC2
void init_adc2(void){
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_ADC12EN;

	ADC12_COMMON ->CCR |= ADC_CCR_CKMODE_0;


	GPIOA -> MODER |= GPIO_MODER_MODE4;

	ADC2->CR &= ~ADC_CR_DEEPPWD;
	ADC2->CR |= ADC_CR_ADVREGEN;
	delay_cycles(1000);

	ADC2->CR &= ~ADC_CR_ADCALDIF;
	ADC2->CR |= ADC_CR_ADCAL;
	while (ADC2->CR & ADC_CR_ADCAL);
	delay_cycles(100);


	ADC2->ISR = ADC_ISR_ADRDY;
	ADC2->CR |= ADC_CR_ADEN;
	while (!(ADC2->ISR & ADC_ISR_ADRDY));
	ADC2->ISR = ADC_ISR_ADRDY;

	 ADC2->SQR1  = (0U  << ADC_SQR1_L_Pos)| (17U << ADC_SQR1_SQ1_Pos);
	 ADC2->SMPR2 = (4U  << ADC_SMPR2_SMP17_Pos);

	 ADC2 ->CR |= ADC_CR_ADSTART;
}
//Uses PB0 for ADC3
void init_adc3(void){
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN | RCC_AHB2ENR_ADC345EN;


	ADC345_COMMON ->CCR |= ADC_CCR_CKMODE_0;

	GPIOB -> MODER &= GPIO_MODER_MODE0_Pos;
	GPIOB -> MODER |= GPIO_MODER_MODE0;

	ADC3->CR &= ~ADC_CR_DEEPPWD;
	ADC3->CR |= ADC_CR_ADVREGEN;
	delay_cycles(1000);

	ADC3->CR &= ~ADC_CR_ADCALDIF;
	ADC3->CR |= ADC_CR_ADCAL;
	while (ADC3->CR & ADC_CR_ADCAL);
	delay_cycles(100);


	ADC3->ISR = ADC_ISR_ADRDY;
	ADC3->CR |= ADC_CR_ADEN;
	while (!(ADC3->ISR & ADC_ISR_ADRDY));
	ADC3->ISR = ADC_ISR_ADRDY;

	 ADC3->SQR1  = (0U  << ADC_SQR1_L_Pos)| (12U << ADC_SQR1_SQ1_Pos);
	 ADC3->SMPR2 = (4U  << ADC_SMPR2_SMP12_Pos);

	ADC3 ->CR |= ADC_CR_ADSTART;

}
//Sets PB1 PB2 PB7 as outputs, PB7 = A, PB2 = B, PB1 = C
void GPIO_init(void){
	RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;

	GPIOB->MODER &= ~(GPIO_MODER_MODE1 | GPIO_MODER_MODE2 | GPIO_MODER_MODE7 | GPIO_MODER_MODE8);
	GPIOB->MODER |=  (GPIO_MODER_MODE1_0 | GPIO_MODER_MODE2_0 | GPIO_MODER_MODE7_0 |GPIO_MODER_MODE8_1);

	GPIOB->ODR &= ~PB1_ON;
	GPIOB->ODR &= ~PB2_ON;
	GPIOB->ODR &= ~PB7_ON;

}


void initTimer(void){
	RCC->APB1RSTR1 |= RCC_APB1RSTR1_TIM6RST;
	TIM6->CR1 |= TIM_CR1_OPM;

	TIM6->PSC = 15999;
	TIM6->ARR = 99;

	TIM6->EGR  = TIM_EGR_UG;
	TIM6->SR   = ~TIM_SR_UIF;
	TIM6->CR1  |= TIM_CR1_CEN;


}
void cycle(int count){
	switch(count){
		case(0):
			GPIOB->ODR &= ~PB1_ON;
			GPIOB->ODR &= ~PB2_ON;
			GPIOB->ODR &= ~PB7_ON;
			break;
		case(1):
			GPIOB->ODR |= PB1_ON;
			GPIOB->ODR &= ~PB2_ON;
			GPIOB->ODR &= ~PB7_ON;
			break;
		case(2):
			GPIOB->ODR &= ~PB1_ON;
			GPIOB->ODR |= PB2_ON;
			GPIOB->ODR &= ~PB7_ON;
			break;
		case(3):
			GPIOB->ODR |= PB1_ON;
			GPIOB->ODR |= PB2_ON;
			GPIOB->ODR &= ~PB7_ON;
			break;
		case(4):
			GPIOB->ODR &= ~PB1_ON;
			GPIOB->ODR &= ~PB2_ON;
			GPIOB->ODR |= PB7_ON;
			break;
		case(5):
			GPIOB->ODR |= PB1_ON;
			GPIOB->ODR &= ~PB2_ON;
			GPIOB->ODR |= PB7_ON;
			break;
		case(6):
			GPIOB->ODR &= ~PB1_ON;
			GPIOB->ODR |= PB2_ON;
			GPIOB->ODR |= PB7_ON;
			break;
		case(7):
			GPIOB->ODR |= PB1_ON;
			GPIOB->ODR |= PB2_ON;
			GPIOB->ODR |= PB7_ON;
			break;
	}
	return;
}

void fdcan_init(void){
	 /* ---- 1. Clocks ------------------------------------------------------ */
	    RCC->APB1ENR1 |= RCC_APB1ENR1_FDCANEN;          /* bus clock             */
	    RCC->CCIPR    &= ~RCC_CCIPR_FDCANSEL_Msk;
	    RCC->CCIPR    |=  RCC_CCIPR_FDCANSEL_1;         /* kernel clock = PCLK1  */
	    RCC->AHB2ENR  |= RCC_AHB2ENR_GPIOAEN;
	    (void)RCC->AHB2ENR;

	    /* ---- 2. Pins: PA11 = RX, PA12 = TX, AF9 (BOTH needed) -------------- */
	    GPIOA->MODER  &= ~((3U << (11*2)) | (3U << (12*2)));
	    GPIOA->MODER  |=  ((2U << (11*2)) | (2U << (12*2)));
	    GPIOA->AFR[1] &= ~((0xFU << ((11-8)*4)) | (0xFU << ((12-8)*4)));
	    GPIOA->AFR[1] |=  ((9U   << ((11-8)*4)) | (9U   << ((12-8)*4)));

	    /* ---- 3. Configuration mode ------------------------------------------ */
	    FDCAN1->CCCR |= FDCAN_CCCR_INIT;
	    while (!(FDCAN1->CCCR & FDCAN_CCCR_INIT));
	    FDCAN1->CCCR |= FDCAN_CCCR_CCE;

	    /* ---- 4. Clear message RAM ------------------------------------------- */
	    for (uint32_t i = 0; i < CAN_RAM_BYTES / 4; i++){
	      	  ((volatile uint32_t *)CAN1_RAM)[i] = 0;
	    }
	    /* ---- 5. Classic CAN, auto-retransmit on ----------------------------- */
	    FDCAN1->CCCR &= ~(FDCAN_CCCR_FDOE | FDCAN_CCCR_BRSE | FDCAN_CCCR_DAR);

	    /* ---- 6. Internal loopback: DELETE these 2 lines for a real bus ------ */
	    FDCAN1->CCCR |= FDCAN_CCCR_TEST | FDCAN_CCCR_MON;
	    FDCAN1->TEST |= FDCAN_TEST_LBCK;

	    /* ---- 7. Bit timing: 16 MHz / (2 * 16 tq) = 500 kbit/s, SP 87.5 % --- */
	    FDCAN1->NBTP = (0U  << FDCAN_NBTP_NSJW_Pos)     /* SJW   = 1  */
	                 | (1U  << FDCAN_NBTP_NBRP_Pos)     /* BRP   = 2  */
	                 | (12U << FDCAN_NBTP_NTSEG1_Pos)   /* TSEG1 = 13 */
	                 | (1U  << FDCAN_NBTP_NTSEG2_Pos);  /* TSEG2 = 2  */

	    /* ---- 8. Receive nothing --------------------------------------------- */
	    FDCAN1->RXGFC = (0U << FDCAN_RXGFC_LSS_Pos)
	                  | (2U << FDCAN_RXGFC_ANFS_Pos)
	                  | (2U << FDCAN_RXGFC_ANFE_Pos)
	                  | FDCAN_RXGFC_RRFS | FDCAN_RXGFC_RRFE;
	    FDCAN1->CCCR &= ~FDCAN_CCCR_INIT;
	        while (FDCAN1->CCCR & FDCAN_CCCR_INIT);
}


int fdcan1_send_ext(uint32_t id, const uint8_t *data, uint8_t len)
{
    if (FDCAN1->TXFQS & FDCAN_TXFQS_TFQF) return -1;           /* queue full */

    uint32_t idx = (FDCAN1->TXFQS & FDCAN_TXFQS_TFQPI_Msk) >> FDCAN_TXFQS_TFQPI_Pos;
    volatile uint32_t *e = (volatile uint32_t *)(CAN1_RAM + 0x278) + idx * 18U;

    e[0] = (1U << 30)                     /* T0: XTD = 1 -> extended ID    */
         | (id & 0x1FFFFFFFU);            /*     29-bit ID in bits 28:0    */
    e[1] = ((uint32_t)len & 0xFU) << 16;  /* T1: DLC, classic CAN, no BRS  */

    uint32_t w0 = 0, w1 = 0;
    for (uint8_t i = 0; i < len && i < 8; i++) {
        if (i < 4) w0 |= (uint32_t)data[i] << (8 * i);
        else       w1 |= (uint32_t)data[i] << (8 * (i - 4));
    }
    e[2] = w0;
    e[3] = w1;

    FDCAN1->TXBAR = (1U << idx);          /* request transmission          */
    return 0;
}




int temperature_calc(float volt){
	int temp = 0;
	for(int i = 0; i < SIZE; i++){
		if(volt <= vt_lookup[i].voltage ){
			temp = vt_lookup[i].temp;
		}
	}
	return temp;
}


void sendCan(uint8_t min_temp, uint8_t avg_temp, uint8_t max_temp){
	uint8_t trans[8];


	trans[0] =  0x00;
	trans[1] = min_temp;
	trans[2] = avg_temp;
	trans[3] = max_temp;
	trans[4] = 0x28;
	trans[5] = 0x54;
	trans[6] = 0x01;
	trans[7] = trans[0] + trans[1] + trans[2] + trans[3] + trans[4] + trans[5] + trans[6] + 0x39 + 0x08;

	fdcan1_send_ext(ORION_THERM_BCAST_ID, trans, 8);
}

int maxtemp(int temperature1, int temperature2, int temperature3){
	if(temperature1 >= temperature2){
					if(temperature1 >= temperature3){
						return temperature1;
					}
					else{
						return temperature3;
					}
				}
				else if(temperature2 > temperature1){
					if(temperature2 > temperature3){
						return temperature2;
					}
					else{
						return temperature3;
					}
				}
				else{
					return temperature3;
				}
}

int mintemp(int temperature1, int temperature2, int temperature3){
	if(temperature1 <= temperature2){
					if(temperature1 <= temperature3){
						return temperature1;
					}
					else{
						return temperature3;
					}
				}
				else if(temperature2 < temperature1){
					if(temperature2 < temperature3){
						return temperature2;
					}
					else{
						return temperature3;
					}
				}
				else{
					return temperature3;
				}
}



