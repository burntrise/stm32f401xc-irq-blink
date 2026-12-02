#include <stm32f401xc.h>
#include <stdint.h>

static void led_init()
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    (void)RCC->AHB1ENR;
    GPIOC->ODR |= (0b1 << 13);
    GPIOC->MODER &= ~(0b11 << 26);
    GPIOC->MODER |= (0b01 << 26);
    
}

static void tim2_init()
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    (void)RCC->APB1ENR;
    TIM2->CR1 = 0;
    TIM2->PSC = 15999;
    TIM2->ARR = 99;
    TIM2->EGR = TIM_EGR_UG;
    while ((TIM2->SR & TIM_SR_UIF) == 0) {}
    TIM2->SR = 0;
    TIM2->DIER |= TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM2_IRQn);
    TIM2->CR1 |= TIM_CR1_CEN;
}

void TIM2_IRQHandler(void)
{
    static int ticks = 0;
    TIM2->SR = 0;
    ticks++;
    if (ticks == 5)
    {
        GPIOC->ODR ^= (0b1 << 13);
        ticks = 0;
    }
}

int main(void)
{
    led_init();
    tim2_init();
    for(;;) {}
}
