/*
 * Copyright 2019 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "board.h"
#include "app.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* Tipuri de elemente Morse */
#define DOT   0
#define DASH  1
#define END   255  /* Marcheaza sfarsitul unei litere */
#define MORSE_UNIT_MS       200U

/* Durate in unitati */
#define MORSE_DOT           1U   /* 200ms */
#define MORSE_DASH          3U   /* 600ms */
#define MORSE_SYM_PAUSE     1U   /* 200ms - pauza intre simboluri */
#define MORSE_LETTER_PAUSE  3U   /* 600ms - pauza intre litere */
/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static void morse_blink(uint8_t duration_units);
static void morse_send_letter(const uint8_t *pattern);
static void delay_ms(uint32_t ms);
static const uint8_t MORSE_S[] = {DOT, DOT, DOT, END};
static const uint8_t MORSE_A[] = {DOT, DASH, END};
static const uint8_t MORSE_L[] = {DOT, DASH, DOT, DOT, END};
static const uint8_t MORSE_U[] = {DOT, DOT, DASH, END};
static const uint8_t MORSE_T[] = {DASH, END};

static const uint8_t * const message[] = {
    MORSE_S, MORSE_A, MORSE_L, MORSE_U, MORSE_T,
    NULL
};
/*******************************************************************************
 * Variables
 ******************************************************************************/
/* Variabila incrementata in SysTick_Handler la fiecare 1ms */
volatile uint32_t g_ms_counter = 0;
/*******************************************************************************
 * Code
 ******************************************************************************/
void SysTick_Handler(void)
{
    /* Toggle pin connected to LED */
    //GPIO_PortToggle(BOARD_LED_GPIO, 1u << BOARD_LED_GPIO_PIN);
    g_ms_counter++;
}

static void delay_ms(uint32_t ms)
{
    uint32_t start = g_ms_counter;
    /* Asteapta pana trec 'ms' milisecunde */
    while ((g_ms_counter - start) < ms)
    {
        /* nu face nimic, doar asteapta */
    }
}

static void morse_blink(uint8_t duration_units)
{
    uint32_t on_time = (uint32_t)duration_units * MORSE_UNIT_MS;

    /* Aprinde LED (nivel LOW = aprins pe majoritatea boardurilor NXP) */
    GPIO_PinWrite(BOARD_LED_GPIO, BOARD_LED_GPIO_PIN, 0U);
    delay_ms(on_time);

    /* Stinge LED */
    GPIO_PinWrite(BOARD_LED_GPIO, BOARD_LED_GPIO_PIN, 1U);
}

static void morse_send_letter(const uint8_t *pattern)
{
    uint8_t i = 0;

    while (pattern[i] != END)
    {
        if (pattern[i] == DOT)
        {
            morse_blink(MORSE_DOT);
        }
        else /* DASH */
        {
            morse_blink(MORSE_DASH);
        }

        /* Pauza intre simboluri (nu dupa ultimul simbol) */
        if (pattern[i + 1] != END)
        {
            delay_ms(MORSE_SYM_PAUSE * MORSE_UNIT_MS);
        }

        i++;
    }
}

/*!
 * @brief Main function
 */
int main(void)
{
	BOARD_InitHardware();

	    /*
	     * IMPORTANT: Configureaza SysTick sa genereze intrerupere la fiecare 1ms.
	     * SystemCoreClock este setat de BOARD_InitHardware() (150MHz pe MCXN947).
	     * Impartind la 1000 obtinem tick la fiecare 1ms.
	     */
	    SysTick_Config(SystemCoreClock / 1000U);

	    /* Asigura-te ca LED-ul incepe stins (nivel HIGH = stins) */
	    GPIO_PinWrite(BOARD_LED_GPIO, BOARD_LED_GPIO_PIN, 1U);

	    while (1)
	    {
	        /* Parcurge fiecare litera din mesaj */
	        for (uint8_t i = 0; message[i] != NULL; i++)
	        {
	            morse_send_letter(message[i]);

	            /* Pauza intre litere */
	            delay_ms(MORSE_LETTER_PAUSE * MORSE_UNIT_MS);
	        }

	        /* Pauza lunga intre repetitii ale mesajului (7 unitati = pauza cuvant) */
	        delay_ms(7U * MORSE_UNIT_MS);
	    }
	}

