#include <stm32f401xc.h>
#include <stdint.h>
#include <stdbool.h>

static void led_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
    (void)RCC->AHB1ENR;

    GPIOC->ODR |= (0b1u << 13);
    GPIOC->MODER &= ~(0b11u << 26);
    GPIOC->MODER |= (0b01u << 26);
}

static void tim2_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
    (void)RCC->APB1ENR;

    TIM2->CR1 = 0u;
    TIM2->PSC = 15999u;
    TIM2->ARR = 99u;
    TIM2->EGR = TIM_EGR_UG;
    while ((TIM2->SR & TIM_SR_UIF) == 0u) {}
    TIM2->SR = 0u;
    TIM2->DIER |= TIM_DIER_UIE;
    NVIC_EnableIRQ(TIM2_IRQn);
    TIM2->CR1 |= TIM_CR1_CEN;
}

void TIM2_IRQHandler(void)
{
    static int ticks = 0;
    TIM2->SR = 0u;
    ticks++;

    if (ticks == 5)
    {
        GPIOC->ODR ^= (0b1u << 13);
        ticks = 0;
    }
}

static void button_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
    (void)RCC->AHB1ENR;

    GPIOB->MODER &= ~0b11u;
    GPIOB->PUPDR &= ~0b11u;
    GPIOB->PUPDR |= 0b01u;
}

static bool button_is_pressed(void)
{
    if ((GPIOB->IDR & 0b1u) == 0u)
    {
        return true;
    }
    return false;
}

int main(void)
{
    led_init();
    button_init();
    tim2_init();
    NVIC_DisableIRQ(TIM2_IRQn);  // Temporarily let main control the LED.
    bool was_pressed = button_is_pressed();
    for (;;)
    {
        bool pressed = button_is_pressed();
        if (!was_pressed && pressed)
        {
            GPIOC->ODR ^= (0b1 << 13);
        }
        was_pressed = pressed;

    }
}
