/*
 * Six active-high LEDs on Arduino Uno digital pins 8 through 13.
 * Pin 8 is PORTB0 at 32 Hz. Each following pin is half that rate.
 * Pin 13 is PORTB5 at 1 Hz and is the onboard LED.
 * All six pins start low. The first edge of each rate turns that LED on.
 *
 * Pins 10 through 13 are also the MCP2515 SPI pins. LED levels live in
 * blink6_led_shadow. SPI is enabled only during a transfer, then the
 * shadow is written back to PORTB.
 *
 * Pin 2 is an output driven low. It is the sink for the four buttons.
 * Pins 3 through 6 are inputs with internal pull-ups. A pressed button
 * reads low. The status frame is CAN ID 0x210, DLC 1, every 10 ms.
 * Bit 0 is pin 3, bit 1 is pin 4, bit 2 is pin 5, bit 3 is pin 6.
 * A 1 means pressed.
 *
 * Timer1 compare-match A, set up in setup(), expires every 625 us.
 * blink_alarm activates blink6_task every 25 ticks (15.625 ms).
 * button_alarm sets button_status_event every 16 ticks (10 ms).
 */

#include <avr/io.h>

#include "mcp2515.h"
#include "tpl_os.h"

#define BLINK6_PORTB_MASK ((unsigned char)0x3FU)
#define BLINK6_BUTTONS_OCR1A ((unsigned int)1249U)
#define BLINK6_BUTTONS_ID ((unsigned int)0x210U)
#define BLINK6_BIT_D8 ((unsigned char)0x01U)
#define BLINK6_BIT_D9 ((unsigned char)0x02U)
#define BLINK6_BIT_D10 ((unsigned char)0x04U)
#define BLINK6_BIT_D11 ((unsigned char)0x08U)
#define BLINK6_BIT_D12 ((unsigned char)0x10U)
#define BLINK6_BIT_D13 ((unsigned char)0x20U)
#define BLINK6_BUTTON_D3 ((unsigned char)0x01U)
#define BLINK6_BUTTON_D4 ((unsigned char)0x02U)
#define BLINK6_BUTTON_D5 ((unsigned char)0x04U)
#define BLINK6_BUTTON_D6 ((unsigned char)0x08U)

struct button_status_s {
	unsigned int d3 : 1;
	unsigned int d4 : 1;
	unsigned int d5 : 1;
	unsigned int d6 : 1;
};

static unsigned char blink6_led_shadow = 0U;
static unsigned char blink6_can_ready = 0U;

static void blink6_buttons_apply_leds(void)
{
	DDRB = (unsigned char)(DDRB | BLINK6_PORTB_MASK);
	PORTB = (unsigned char)((PORTB & (unsigned char)~BLINK6_PORTB_MASK) |
		(blink6_led_shadow & BLINK6_PORTB_MASK));
}

static void blink6_buttons_sample(struct button_status_s *buttons)
{
	unsigned char pins;

	pins = PIND;
	buttons->d3 = 0U;
	buttons->d4 = 0U;
	buttons->d5 = 0U;
	buttons->d6 = 0U;
	if ((pins & (1U << PD3)) == 0U) {
		buttons->d3 = 1U;
	}
	if ((pins & (1U << PD4)) == 0U) {
		buttons->d4 = 1U;
	}
	if ((pins & (1U << PD5)) == 0U) {
		buttons->d5 = 1U;
	}
	if ((pins & (1U << PD6)) == 0U) {
		buttons->d6 = 1U;
	}
}

static unsigned char blink6_buttons_pack(struct button_status_s buttons)
{
	unsigned char packed;

	packed = 0U;
	if (buttons.d3 != 0) {
		packed = (unsigned char)(packed | BLINK6_BUTTON_D3);
	}
	if (buttons.d4 != 0) {
		packed = (unsigned char)(packed | BLINK6_BUTTON_D4);
	}
	if (buttons.d5 != 0) {
		packed = (unsigned char)(packed | BLINK6_BUTTON_D5);
	}
	if (buttons.d6 != 0) {
		packed = (unsigned char)(packed | BLINK6_BUTTON_D6);
	}
	return packed;
}

/*
 * Called by the Arduino main before StartOS. Interrupts are still off.
 * The MCP2515 is brought up first. Timer1 starts after that attempt,
 * whether or not the controller entered normal mode.
 */
void setup(void)
{
	int init_status;

	blink6_led_shadow = 0U;
	DDRB = (unsigned char)(DDRB | BLINK6_PORTB_MASK);
	PORTB = (unsigned char)(PORTB & (unsigned char)~BLINK6_PORTB_MASK);

	DDRD = (unsigned char)((DDRD | (1U << PD2)) &
		(unsigned char)~((1U << PD3) | (1U << PD4) | (1U << PD5) |
		(1U << PD6)));
	PORTD = (unsigned char)((PORTD & (unsigned char)~(1U << PD2)) |
		(1U << PD3) | (1U << PD4) | (1U << PD5) | (1U << PD6));

	init_status = mcp2515_init();
	if (init_status == MCP2515_OK) {
		blink6_can_ready = 1U;
	}
	blink6_buttons_apply_leds();

	TCCR1A = 0U;
	TCCR1B = 0U;
	TCNT1 = 0U;
	OCR1A = BLINK6_BUTTONS_OCR1A;
	TCCR1B = (unsigned char)((1U << WGM12) | (1U << CS11));
	TIFR1 = (unsigned char)(1U << OCF1A);
	TIMSK1 = (unsigned char)(1U << OCIE1A);
}

TASK(blink6_task)
{
	static unsigned char tick = 0;
	unsigned char mask;
	StatusType resource_status;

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
	resource_status = GetResource(portb);
	if (resource_status == E_OK) {
		blink6_led_shadow = (unsigned char)(blink6_led_shadow ^ mask);
		blink6_buttons_apply_leds();
		(void)ReleaseResource(portb);
	}
	TerminateTask();
}

TASK(button_task)
{
	StatusType event_status;
	StatusType resource_status;
	struct button_status_s buttons;
	unsigned char payload[8];
	unsigned char index;
	unsigned char packed;

	for (;;) {
		event_status = WaitEvent(button_status_event);
		if (event_status == E_OK) {
			(void)ClearEvent(button_status_event);
			blink6_buttons_sample(&buttons);
			packed = blink6_buttons_pack(buttons);
			for (index = 0U; index < 8U; index++) {
				payload[index] = 0U;
			}
			payload[0] = packed;
			if (blink6_can_ready != 0U) {
				resource_status = GetResource(portb);
				if (resource_status == E_OK) {
					(void)mcp2515_send_std(BLINK6_BUTTONS_ID,
						payload);
					blink6_buttons_apply_leds();
					(void)ReleaseResource(portb);
				}
			}
		}
	}
}
