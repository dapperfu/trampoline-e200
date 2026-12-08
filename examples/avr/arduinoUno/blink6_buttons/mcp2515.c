/*
 * Minimal MCP2515 transmit path for the Uno button status frame.
 *
 * SPI is mode 0 at 4 MHz on PB3 (MOSI), PB4 (MISO), PB5 (SCK).
 * Chip select is PB2, active low. The INT pin is not used.
 * SPE is set only for the duration of a transfer.
 *
 * 500 kbit/s from the module's 8 MHz oscillator is 8 time quanta of 250 ns
 * (BRP = 0): sync 1, prop 1, phase segment 1 = 3, phase segment 2 = 3.
 * The sample point is 62.5 percent of the bit.
 *
 * Frames are standard data frames with DLC 1. Byte 0 is the button field.
 */

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <stddef.h>
#include <util/delay.h>

#include "mcp2515.h"

#define MCP2515_CMD_RESET ((unsigned char)0xC0U)
#define MCP2515_CMD_READ ((unsigned char)0x03U)
#define MCP2515_CMD_WRITE ((unsigned char)0x02U)
#define MCP2515_CMD_RTS_TXB0 ((unsigned char)0x81U)

#define MCP2515_CANSTAT ((unsigned char)0x0EU)
#define MCP2515_CANCTRL ((unsigned char)0x0FU)
#define MCP2515_CNF3 ((unsigned char)0x28U)
#define MCP2515_CNF2 ((unsigned char)0x29U)
#define MCP2515_CNF1 ((unsigned char)0x2AU)
#define MCP2515_CANINTE ((unsigned char)0x2BU)
#define MCP2515_TXB0CTRL ((unsigned char)0x30U)
#define MCP2515_TXB0SIDH ((unsigned char)0x31U)

#define MCP2515_OPMOD_MASK ((unsigned char)0xE0U)
#define MCP2515_REQOP_NORMAL ((unsigned char)0x00U)
#define MCP2515_REQOP_CONFIG ((unsigned char)0x80U)
#define MCP2515_OSM ((unsigned char)0x08U)
#define MCP2515_TXREQ ((unsigned char)0x08U)

#define MCP2515_CNF1_500K ((unsigned char)0x00U)
#define MCP2515_CNF2_500K ((unsigned char)0x90U)
#define MCP2515_CNF3_500K ((unsigned char)0x02U)
#define MCP2515_DLC_1 ((unsigned char)0x01U)

/*
 * About 1 ms of register polls. One poll is a 3-byte SPI read at 4 MHz,
 * which is under 10 us, so 100 polls stay near 1 ms.
 */
#define MCP2515_TX_SPIN_LIMIT ((unsigned int)100U)

#define MCP2515_STD_ID_MAX ((unsigned int)0x7FFU)

/*
 * PB0 through PB5 are the blink6 LEDs. During the reset wait the
 * application cannot restore its shadow, so those pins are driven low.
 */
#define MCP2515_LED_MASK ((unsigned char)0x3FU)

static unsigned char mcp2515_spi_byte(unsigned char outgoing)
{
	unsigned char transfer_done;
	unsigned char incoming;

	SPDR = outgoing;
	transfer_done = 0U;
	while (transfer_done == 0U) {
		transfer_done = (unsigned char)(SPSR & (1U << SPIF));
	}
	incoming = SPDR;
	return incoming;
}

static void mcp2515_cs_low(void)
{
	PORTB = (unsigned char)(PORTB & (unsigned char)~(1U << PB2));
}

static void mcp2515_cs_high(void)
{
	PORTB = (unsigned char)(PORTB | (1U << PB2));
}

/*
 * PB2 is chip select and must be an output driven high before SPE is set.
 * Otherwise a low SS pin drops the controller out of master mode.
 * PB3 and PB5 become SPI outputs while SPE is set. PB4 is MISO.
 */
static void mcp2515_spi_acquire(void)
{
	unsigned char outputs;

	outputs = (unsigned char)((1U << PB2) | (1U << PB3) | (1U << PB5));
	DDRB = (unsigned char)((DDRB | outputs) & (unsigned char)~(1U << PB4));
	PORTB = (unsigned char)(PORTB | (1U << PB2));
	SPSR = 0U;
	SPCR = (unsigned char)((1U << SPE) | (1U << MSTR));
}

static void mcp2515_spi_release(void)
{
	SPCR = (unsigned char)(SPCR & (unsigned char)~(1U << SPE));
}

static void mcp2515_leds_dark(void)
{
	DDRB = (unsigned char)(DDRB | MCP2515_LED_MASK);
	PORTB = (unsigned char)(PORTB & (unsigned char)~MCP2515_LED_MASK);
}

static unsigned char mcp2515_read_reg(unsigned char addr)
{
	unsigned char value;

	mcp2515_cs_low();
	mcp2515_spi_byte(MCP2515_CMD_READ);
	mcp2515_spi_byte(addr);
	value = mcp2515_spi_byte(0U);
	mcp2515_cs_high();
	return value;
}

static void mcp2515_write_regs(unsigned char addr,
	const unsigned char *bytes, unsigned char count)
{
	unsigned char index;

	mcp2515_cs_low();
	mcp2515_spi_byte(MCP2515_CMD_WRITE);
	mcp2515_spi_byte(addr);
	for (index = 0U; index < count; index++) {
		mcp2515_spi_byte(bytes[index]);
	}
	mcp2515_cs_high();
}

static void mcp2515_write_reg(unsigned char addr, unsigned char value)
{
	unsigned char byte;

	byte = value;
	mcp2515_write_regs(addr, &byte, 1U);
}

/*
 * Programs pins and SPI, resets the MCP2515, sets 500 kbit/s, and leaves
 * the controller in normal mode with one-shot transmit. One-shot clears
 * TXREQ when a frame is not acknowledged, so the next status frame is not
 * stuck behind a retry. SPE is clear on return. Returns 0, or
 * MCP2515_ERR_MODE.
 */
int mcp2515_init(void)
{
	int status;
	unsigned char cnf[3];
	unsigned char canstat;
	unsigned char normal_mode;

	status = MCP2515_ERR_MODE;
	mcp2515_spi_acquire();
	mcp2515_cs_low();
	mcp2515_spi_byte(MCP2515_CMD_RESET);
	mcp2515_cs_high();
	mcp2515_spi_release();
	mcp2515_leds_dark();
	_delay_ms(10.0);

	mcp2515_spi_acquire();
	mcp2515_write_reg(MCP2515_CANCTRL, MCP2515_REQOP_CONFIG);
	canstat = mcp2515_read_reg(MCP2515_CANSTAT);
	if ((canstat & MCP2515_OPMOD_MASK) == MCP2515_REQOP_CONFIG) {
		cnf[0] = MCP2515_CNF3_500K;
		cnf[1] = MCP2515_CNF2_500K;
		cnf[2] = MCP2515_CNF1_500K;
		mcp2515_write_regs(MCP2515_CNF3, cnf, 3U);
		mcp2515_write_reg(MCP2515_CANINTE, 0U);
		normal_mode = (unsigned char)(MCP2515_REQOP_NORMAL | MCP2515_OSM);
		mcp2515_write_reg(MCP2515_CANCTRL, normal_mode);
		canstat = mcp2515_read_reg(MCP2515_CANSTAT);
		if ((canstat & MCP2515_OPMOD_MASK) == MCP2515_REQOP_NORMAL) {
			status = MCP2515_OK;
		}
	}
	mcp2515_spi_release();

	return status;
}

/*
 * Loads TXB0 with one standard data frame of 1 byte and requests
 * transmission. Polls TXREQ about 1 ms first. SPE is clear on return.
 * Returns 0, or a negative error code when the buffer stays busy or the
 * arguments are rejected.
 */
int mcp2515_send_std(unsigned int id, const unsigned char data[8])
{
	int status;
	unsigned char acquired;
	unsigned char txctrl;
	unsigned int spins;
	unsigned char frame[6];

	status = MCP2515_OK;
	acquired = 0U;
	if (data == NULL) {
		status = MCP2515_ERR_PARAM;
	} else if (id > MCP2515_STD_ID_MAX) {
		status = MCP2515_ERR_PARAM;
	} else {
		mcp2515_spi_acquire();
		acquired = 1U;
		txctrl = mcp2515_read_reg(MCP2515_TXB0CTRL);
		spins = 0U;
		while (((txctrl & MCP2515_TXREQ) != 0U) &&
			(spins < MCP2515_TX_SPIN_LIMIT)) {
			txctrl = mcp2515_read_reg(MCP2515_TXB0CTRL);
			spins++;
		}
		if ((txctrl & MCP2515_TXREQ) != 0U) {
			status = MCP2515_ERR_TX;
		} else {
			frame[0] = (unsigned char)((id >> 3) & 0xFFU);
			frame[1] = (unsigned char)((id & 0x07U) << 5);
			frame[2] = 0U;
			frame[3] = 0U;
			frame[4] = MCP2515_DLC_1;
			frame[5] = data[0];
			mcp2515_write_regs(MCP2515_TXB0SIDH, frame, 6U);
			mcp2515_cs_low();
			mcp2515_spi_byte(MCP2515_CMD_RTS_TXB0);
			mcp2515_cs_high();
		}
	}
	if (acquired != 0U) {
		mcp2515_spi_release();
	}

	return status;
}
