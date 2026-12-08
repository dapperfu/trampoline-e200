/*
 * Two CAN heartbeats on an Arduino Uno.
 *
 * can_uint8_task runs every 500 ms. It sends ID 0x100, DLC 8.
 * Byte 0 is an 8-bit counter. Bytes 1 through 7 are 0.
 *
 * can_uint16_task runs every 100 ms. It sends ID 0x101, DLC 8.
 * Bytes 0 and 1 are a 16-bit counter, high byte first.
 * Bytes 2 through 7 are 0.
 *
 * Both counters start at 0. Each run sends the current value, then adds 1.
 * The counter advances even when the transmit does not complete, so a
 * missing number on the bus is a lost frame.
 *
 * Timer1 compare-match A, set up in setup(), expires every 10 ms.
 * The 16-bit alarm is 10 ticks. The 8-bit alarm is 50 ticks.
 * Timer1 stays stopped when the MCP2515 does not enter normal mode.
 */

#include <avr/io.h>

#include "mcp2515.h"
#include "tpl_os.h"

#define CAN_HEARTBEAT_OCR1A ((unsigned int)2499U)
#define CAN_HEARTBEAT_ID_UINT8 ((unsigned int)0x100U)
#define CAN_HEARTBEAT_ID_UINT16 ((unsigned int)0x101U)

static unsigned char can_uint8_value = 0U;
static unsigned int can_uint16_value = 0U;

static void can_heartbeat_clear(unsigned char *payload)
{
	unsigned char index;

	for (index = 0U; index < 8U; index++) {
		payload[index] = 0U;
	}
}

/*
 * Called by the Arduino main before StartOS. Interrupts are still off.
 * The MCP2515 is brought up first. Timer1 starts only after that succeeds.
 */
void setup(void)
{
	int init_status;

	init_status = mcp2515_init();
	if (init_status == MCP2515_OK) {
		TCCR1A = 0U;
		TCCR1B = 0U;
		TCNT1 = 0U;
		OCR1A = CAN_HEARTBEAT_OCR1A;
		TCCR1B = (unsigned char)((1U << WGM12) | (1U << CS11) |
			(1U << CS10));
		TIFR1 = (unsigned char)(1U << OCF1A);
		TIMSK1 = (unsigned char)(1U << OCIE1A);
	}
}

TASK(can_uint8_task)
{
	unsigned char payload[8];
	StatusType resource_status;

	can_heartbeat_clear(payload);
	payload[0] = can_uint8_value;
	resource_status = GetResource(can_spi);
	if (resource_status == E_OK) {
		(void)mcp2515_send_std(CAN_HEARTBEAT_ID_UINT8, payload);
		(void)ReleaseResource(can_spi);
	}
	can_uint8_value = (unsigned char)(can_uint8_value + 1U);
	TerminateTask();
}

TASK(can_uint16_task)
{
	unsigned char payload[8];
	StatusType resource_status;

	can_heartbeat_clear(payload);
	payload[0] = (unsigned char)((can_uint16_value >> 8) & 0xFFU);
	payload[1] = (unsigned char)(can_uint16_value & 0xFFU);
	resource_status = GetResource(can_spi);
	if (resource_status == E_OK) {
		(void)mcp2515_send_std(CAN_HEARTBEAT_ID_UINT16, payload);
		(void)ReleaseResource(can_spi);
	}
	can_uint16_value = (unsigned int)((can_uint16_value + 1U) & 0xFFFFU);
	TerminateTask();
}
