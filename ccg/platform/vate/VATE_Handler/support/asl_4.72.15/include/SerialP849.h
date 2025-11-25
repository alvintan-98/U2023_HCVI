// File:        SERIALP849.H
// Revision:    NT 3.01a 
//
////////////////////////////////////////////////////////////////////////////////
#include "comdevice.h"
#include <serial.h>

#ifndef INC_SERIALP849
#define INC_SERIALP849


#define COMM_PORT_1		1
#define COMM_PORT_2		2
#define COMM_PORT_3		3
#define COMM_PORT_4		4

#define RETURN			0x0D
#define LINE_FEED		0x0A
#define HOLD_BUF_SIZE 256


class DEVICES_CLASS SerialP849 : public  Serial_comms
{
public:
	SerialP849();
	~SerialP849();
	void log_entry(char *str,char *preamble=NULL);
	bool command_handler(char *output_str,char *response_str);
	bool SendAutoReprobeCommand(int site_no);
	bool send_string(char *sendstr);
	bool get_string(char *getstr);
	bool SendENQGetACK(void);
	bool GetENQSendACK(void);
	// control variables
	USHORT ACK_ENQ_WAIT;	// 100 times in the loop
	USHORT ENQ_ACK_WAIT;	// 500 times in the loop
	USHORT ENQ_ACK_DELAY;	// 5ms from receiving ENQ to sending ACK
	USHORT ACK_STR_DELAY;	// 1ms from sending ACK to reading the string
	USHORT STX_STR_DELAY;	// 1ms from receiving STX to reading the rest of the string
	USHORT STR_ENQ_DELAY;	// 75ms
private:
	FILE *log;
	bool m_logging;
};

#endif INC_SERIALP849