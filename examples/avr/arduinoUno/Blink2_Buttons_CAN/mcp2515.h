/*
 * MCP2515 driver for one standard CAN transmit buffer.
 * The controller uses its own 8 MHz crystal. Chip select is Arduino D10.
 * MOSI, MISO, and SCK stay on D11, D12, and D13. SPI stays enabled
 * after init so those pins remain the SPI bus.
 *
 * mcp2515_init returns 0 when the controller is in normal mode.
 * mcp2515_send_std returns 0 after TXB0 is asked to send one 1-byte frame.
 * A negative value is an error.
 */

#ifndef BLINK2_BUTTONS_CAN_MCP2515_H
#define BLINK2_BUTTONS_CAN_MCP2515_H

#pragma once

#define MCP2515_OK ((int)0)
#define MCP2515_ERR_PARAM ((int)-1)
#define MCP2515_ERR_MODE ((int)-2)
#define MCP2515_ERR_TX ((int)-3)

int mcp2515_init(void);
int mcp2515_send_std(unsigned int id, const unsigned char data[8]);

#endif /* BLINK2_BUTTONS_CAN_MCP2515_H */
