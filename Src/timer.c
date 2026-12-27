#include <stdint.h>
#include "stm32f446xx.h"
#include "timer.h"

uint32_t SystemCoreClock = 16000000;
volatile uint32_t g_uint32_ticks = 0;

//////////////////////////////////////////////
////////////// SYSTICK TIMER /////////////////
//////////////////////////////////////////////

void SYSTICK_Init(void){
	SysTick_Config(SystemCoreClock / 1000);
}

/**
 * Millisecond delays with Systick Timer, blocking function
 * @param x_uint32_Delay : milliseconds to wait
 */
void SYSTICK_Delay(uint32_t x_uint32_Delay)
{
	uint32_t l_uint32_tickstart = SYSTICK_Get();

	while((SYSTICK_Get() - l_uint32_tickstart) < x_uint32_Delay);
}

uint32_t SYSTICK_Get(void){
	return g_uint32_ticks;
}

//////////////////////////////////////////////
////////////// DW TIMER //////////////////////
//////////////////////////////////////////////

void DWT_Init(void)
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	//    DWT->LAR = 0xC5ACCE55;  // For Cortex M7
	DWT->CYCCNT = 0;
	DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

/**
 * Microsecond delays with DW Timer, blocking function
 * @param x_uint32_us : microseconds to wait
 */
void DWT_Delay(uint32_t x_uint32_us)
{
	uint32_t l_uint32_startTick  = DWT->CYCCNT;
	uint32_t l_uint32_targetTick = DWT->CYCCNT + x_uint32_us * (SystemCoreClock/1000000);

	// No overflow
	if (l_uint32_targetTick > l_uint32_startTick)
		while (DWT->CYCCNT < l_uint32_targetTick);

	// With overflow
	else
		while (DWT->CYCCNT > l_uint32_startTick || DWT->CYCCNT < l_uint32_targetTick);

}



// Get MCO HSE to PA8 (D7)
// the MCO1PRE[2:0] and MCO1[1:0]


//////////////////////////////////////////////
///////////////// DELAY US ///////////////////
//////////////////////////////////////////////

void TIM2_Init(void){
	RCC->APB1ENR |=RCC_APB1ENR_TIM2EN;
	TIM2->PSC = (SystemCoreClock / 1000000) -1;
	TIM2->ARR = 0xFFFFFFFF;
	TIM2->EGR = TIM_EGR_UG;
	TIM2->CR1 |= TIM_CR1_CEN;
}

void delay_us(uint32_t x_uint32_micro){
	uint32_t l_uint32_start = TIM2->CNT;
	while((TIM2->CNT- l_uint32_start) <= x_uint32_micro){}
}

//////////////////////////////////////////////
/////////////////// PWM //////////////////////
//////////////////////////////////////////////

void PWM_Init(void){
	/* 1. Horloges */
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	RCC->APB1ENR |= RCC_APB1ENR_TIM5EN;

	/* 2. PA1 en fonction alternative AF2 (= TIM5_CH2) */
	GPIOA->MODER  &= ~(3U << (1*2));
	GPIOA->MODER  |=  (2U << (1*2));        // 10 = alternate function
	GPIOA->AFR[0] &= ~(0xFU << (1*4));
	GPIOA->AFR[0] |=  (2U   << (1*4));      // AF2 ; AFR[0] = broches 0-7, AFR[1] = 8-15

	/* 3. Fréquence : 16 MHz / (PSC+1) / (ARR+1) = 16 MHz / 16 / 1000 = 1 kHz */
	TIM5->PSC  = 16 - 1;                     // compteur à 1 MHz
	TIM5->ARR  = 1000 - 1;                   // période de 1000 µs

	/* 4. Rapport cyclique : CCR2 / (ARR+1) */
	TIM5->CCR2 = 500;                        // 50 %

	/* 5. Canal 2 en mode PWM 1 */
	TIM5->CCMR1 &= ~TIM_CCMR1_OC2M;
	TIM5->CCMR1 |= (6U << TIM_CCMR1_OC2M_Pos);   // 110 = PWM mode 1
	TIM5->CCMR1 |= TIM_CCMR1_OC2PE;              // préchargement de CCR2
	TIM5->CCER  |= TIM_CCER_CC2E;                // sortie du canal activée

	/* 6. Démarrage */
	TIM5->CR1 |= TIM_CR1_ARPE;
	TIM5->EGR  = TIM_EGR_UG;                 // charge PSC/ARR/CCR
	TIM5->CR1 |= TIM_CR1_CEN;
}

void PWM_SetDuty(uint16_t x_uint16_duty_pourmille){   // 0 à 1000
	TIM5->CCR2 = x_uint16_duty_pourmille;
}
