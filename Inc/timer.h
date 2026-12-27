#ifndef TIMER__H_
#define TIMER__H_

void SYSTICK_Init(void);
void SYSTICK_Delay(uint32_t x_uint32_Delay);
uint32_t SYSTICK_Get(void);

void DWT_Init(void);
void DWT_Delay(uint32_t x_uint32_us);
void TIM2_Init(void);
void delay_us(uint32_t x_uint32_micro);
void PWM_Init(void);
void PWM_SetDuty (uint16_t x_uint16_duty_pourmille);

#endif
