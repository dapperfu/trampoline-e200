/*
 * MCP2515 driver for one standard CAN transmit buffer.
 * The controller uses its own 8 MHz crystal. Chip select is Arduino D10.
 *
 * SPI is enabled only while a transfer runs. mcp2515_init and
 * mcp2515_send_std clear SPE before they return so D11 and D13 can be
 * GPIO again. The caller writes the LED shadow back to PORTB.
 *
 * mcp2515_init returns 0 when the controller is in normal mode.
 * mcp2515_send_std returns 0 after TXB0 is asked to send one 1-byte frame.
 * A negative value is an error.
 */

#ifndef BLINK6_BUTTONS_MCP2515_H
#define BLINK6_BUTTONS_MCP2515_H

#pragma once

#define MCP2515_OK ((int)0)
#define MCP2515_ERR_PARAM ((int)-1)
#define MCP2515_ERR_MODE ((int)-2)
#define MCP2515_ERR_TX ((int)-3)

int mcp2515_init(void);
int mcp2515_send_std(unsigned int id, const unsigned char data[8]);

#endif /* BLINK6_BUTTONS_MCP2515_H */
