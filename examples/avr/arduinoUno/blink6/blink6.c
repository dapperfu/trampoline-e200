/*
 * Six active-high LEDs on Arduino Uno digital pins 8 through 13.
 * Pin 8 is PORTB0 at 32 Hz. Each following pin is half that rate.
 * Pin 13 is PORTB5 at 1 Hz and is the onboard LED.
 * All six pins start low. The first edge of each rate turns that LED on.
 *
 * Timer1 compare-match A, set up in setup(), expires every 15.625 ms.
 * That is one half-period of the 32 Hz waveform. blink_alarm activates
 * blink6_task once per expiry. The task toggles every pin whose half
 * period has elapsed.
 */

#include <avr/io.h>

#include "tpl_os.h"

#define BLINK6_PORTB_MASK ((unsigned char)0x3FU)
#define BLINK6_OCR1A ((unsigned int)31249U)
#define BLINK6_BIT_D8 ((unsigned char)0x01U)
#define BLINK6_BIT_D9 ((unsigned char)0x02U)
#define BLINK6_BIT_D10 ((unsigned char)0x04U)
#define BLINK6_BIT_D11 ((unsigned char)0x08U)
#define BLINK6_BIT_D12 ((unsigned char)0x10U)
#define BLINK6_BIT_D13 ((unsigned char)0x20U)

/*
 * The Arduino core calls this from the Timer0 overflow ISR.
 * This example does not use that counter.
 */
void trampolineSystemCounter(void)
{
}

/*
 * Called by the Arduino main before StartOS. Interrupts are still off.
 * Timer1 is taken out of the PWM mode init() programs, then started.
 */
void setup(void)
{
	DDRB = (unsigned char)(DDRB | BLINK6_PORTB_MASK);
	PORTB = (unsigned char)(PORTB & (unsigned char)~BLINK6_PORTB_MASK);

	TCCR1A = 0U;
	TCCR1B = 0U;
	TCNT1 = 0U;
	OCR1A = BLINK6_OCR1A;
	TCCR1B = (unsigned char)((1U << WGM12) | (1U << CS11));
	TIFR1 = (unsigned char)(1U << OCF1A);
	TIMSK1 = (unsigned char)(1U << OCIE1A);
}

TASK(blink6_task)
{
	static unsigned char tick = 0;
	unsigned char mask;

	tick = (unsigned char)(tick + 1U);
	mask = BLINK6_BIT_D8;
	if ((tick & 1U) == 0U) {
		mask = (unsigned char)(mask | BLINK6_BIT_D9);
	}
	if ((tick & 3U) == 0U) {
		mask = (unsigned char)(mask | BLINK6_BIT_D10);
	}
	if ((tick & 7U) == 0U) {
		mask = (unsigned char)(mask | BLINK6_BIT_D11);
	}
	if ((tick & 15U) == 0U) {
		mask = (unsigned char)(mask | BLINK6_BIT_D12);
	}
	if ((tick & 31U) == 0U) {
		mask = (unsigned char)(mask | BLINK6_BIT_D13);
	}
	PORTB = (unsigned char)(PORTB ^ mask);
	TerminateTask();
}
