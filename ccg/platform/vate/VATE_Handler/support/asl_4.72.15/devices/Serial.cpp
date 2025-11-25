// File:        SERIAL.CPP
//
#pragma hdrstop

////////////////////////////////////////////////////////////////////////////////
#include "stdafx.h"
#include <stdio.h>
#include <windows.h>
#include <conio.h>
#include <ctype.h>
#include <memory.h>
#include <io.h>
#include <time.h>
#include <serial.h>

// DEBUGGING SERIAL COMMUNICATIONS:
// To turn on a debugging circular buffer where all gets and puts are
// placed, just uncomment the next line.
#define DEBUG_SERIAL 1

#ifdef DEBUG_SERIAL
#define G_MAX_INDEX 20
char g_string[G_MAX_INDEX][80];
int g_index = 0;
#endif 

// special character definitions
#define ENQ_CHAR	5
#define ACK_CHAR	6
#define STX_CHAR	2
#define ETX_CHAR	3
#define MAX_RSP_CHARS 200

// ***************************************************************************
// Serial_comms internal error codes
enum
{
	COMM_INTERNAL_NO_ERROR,			// use up the zero slot just because
	COMM_INTERNAL_NO_BYTES_TO_READ	// user wants to read bytes, none available
};

enum	
{
	SERIAL_NO_PARITY,
	SERIAL_ODD_PARITY  = 0x08,
	SERIAL_EVEN_PARITY = 0x18,
};

struct baud_desc
{
	DWORD baud_rate_mask;
	unsigned int baud_rate;
};

// Baud rates supported by this software
baud_desc valid_baud_rates[] =
{
	{BAUD_110, 110},
	{BAUD_150, 150},
	{BAUD_300, 300},
	{BAUD_600, 600},
	{BAUD_1200, 1200},
	{BAUD_2400, 2400},
	{BAUD_4800, 4800},
	{BAUD_9600, 9600}
};

unsigned int num_baud_rates = sizeof(valid_baud_rates) / sizeof(baud_desc);

char *szCommPortName[] = 
{
	"\\\\.\\COM1", 
	"\\\\.\\COM2", 
	"\\\\.\\COM3", 
	"\\\\.\\COM4", 
	"\\\\.\\COM5", 
	"\\\\.\\COM6" 
};

unsigned int num_comm_ports = sizeof(szCommPortName) / sizeof(char *);


// ***************************************************************************

Serial_comms::Serial_comms()
{
	ignore_lf = TRUE;
	m_str_term = RETURN;
	add_cr = add_lf = TRUE;
	allow_lf_str_term = wait_for_dsr = FALSE;
	m_current_port = 0;

	m_hCommPort = NULL;

//	m_phold_buf = new char[HOLD_BUF_SIZE];
//	if(m_phold_buf == NULL)
//		DisplayError("Problem allocating memory for serial device");
	m_bytes_in_hold_buf = 0;
	m_displayerror = true;

	if((log = fopen("\\asl_nt\\system\\config\\SerialComm.log","w+b")) == NULL)
	{

		DisplayError("Error Opening SerialComm.log Log File.");
	}
}

// ***************************************************************************

Serial_comms::~Serial_comms()
{
	if (!m_hCommPort)
		return;

	// Restore the comm port to its original state
	if(!SetCommState (m_hCommPort, &m_dcb_saved))
	{
		char error_msg[80];

		m_last_error = GetLastError ();
		sprintf (error_msg, "Unable to restore Comm Port %d state. Error=0x%x", 
			m_current_port, m_last_error);
		DisplayError (error_msg);
		return;
	}

	// Clear all buffers after reconfiguring port
	reset_buffers ();

	if(m_hCommPort)
	{
		CloseHandle (m_hCommPort);
		m_hCommPort = NULL;
	}

//	if(m_phold_buf != NULL)
//	{
//		delete m_phold_buf;
//		m_phold_buf = NULL;
//	}
	if(log)
		fclose(log);
	log = NULL;
}

// ***************************************************************************

void Serial_comms::reset_buffers(void)
{
	DWORD dwFlags;
	DWORD dw_error_mask = 0;

	// Abort any outstanding writes and reads, return immediately, clear TX and RX buffers
	dwFlags = PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR;

	if(!PurgeComm (m_hCommPort, dwFlags))
	{
		char error_msg[80];

		m_last_error = GetLastError();
		sprintf (error_msg, "Unable to reset buffers on Comm Port %d. Error=0x%x",
			m_current_port, m_last_error);
		DisplayError (error_msg);
	}

	ClearCommError (m_hCommPort, &dw_error_mask, &m_comm_stat);
	if(dw_error_mask)
		process_error (COMM_ERROR, dw_error_mask);

	// Clear out the holding buffer for extra bytes received
	m_bytes_in_hold_buf = 0;
	m_phold_buf[m_bytes_in_hold_buf] = 0;
}

// ***************************************************************************

int Serial_comms::setup(unsigned char port,unsigned int baud,unsigned char bits,unsigned char parity,unsigned int stop_bits)
{
	char error_msg[80];		

	unsigned int i = 0;
	BOOL b_was_opened = TRUE;
	DWORD settable_params;

	// Make sure we support the comm port
	if((port < 1) || (port > num_comm_ports))
	{
		DisplayError("Only ports 1-6 are supported");
		return(FALSE);
	}
	m_current_port = port;

	// Get access to the serial port if it hasn't been done yet
	if(!m_hCommPort)
	{
		b_was_opened = FALSE;
		m_hCommPort = CreateFile (szCommPortName[port-1],		// lpFileName
								  GENERIC_READ | GENERIC_WRITE,	// dwDesiredAccess
								  0,				// dwShareMode
								  NULL,				// lpSecurityAttribute
								  OPEN_EXISTING,	// dwCreationDistribution
								  0,				// dwFlagsAndAttributes
								  NULL);			// hTemplateFile
		if(m_hCommPort == INVALID_HANDLE_VALUE)
		{
			// An error occurred - comm port access denied
			m_last_error = GetLastError ();
			sprintf (error_msg, "Unable to open Comm Port %d. Error=0x%x", 
				port, m_last_error);
			DisplayError (error_msg);
		MessageBox(NULL,"error creatingfile in setup()","Devices.dll",MB_OK);		
			return (FALSE);
		}


		// Find out what settings are supported by the driver
		memset(&m_comm_props, 0, sizeof(m_comm_props));		//new
		m_comm_props.wPacketLength = sizeof(m_comm_props);	//new
		if(!GetCommProperties (m_hCommPort, &m_comm_props))
		{
			m_last_error = GetLastError ();
			sprintf (error_msg, "Unable to get Comm Port %d properties. Error=0x%x", 
				m_current_port, m_last_error);
			DisplayError (error_msg);
			return (FALSE);
		}


		// Make sure the properties we change are changeable
		settable_params = SP_BAUD | SP_DATABITS | SP_PARITY | SP_PARITY_CHECK | SP_STOPBITS;
		if((m_comm_props.dwSettableParams & settable_params) != settable_params) 
		{
			sprintf (error_msg, "Not allowed to modify parameters on COM%d", port); 
			DisplayError (error_msg);
			return (FALSE);
		}
		
		// Now make sure each changeable property is changeable to values we want.
		// Data bits 7 or 8
		settable_params = DATABITS_7 | DATABITS_8;
		if((m_comm_props.wSettableData & settable_params) != settable_params)
		{
			DisplayError ("Not allowed to set data bits to 7 or 8");
			return (FALSE);
		}
		// Stop bits 1 or 2
		settable_params = STOPBITS_10 | STOPBITS_20;
		if((m_comm_props.wSettableStopParity & settable_params) != settable_params)
		{
			DisplayError ("Not allowed to set stop bits to 1 or 2");
		}
		// Baud rate - checked further down
	}


	// Find out the current state of this comm port
	memset (&m_dcb, 0, sizeof(DCB));	// #psg, zero it out to be safe
	m_dcb.DCBlength = sizeof(m_dcb);	//new
	if(!GetCommState (m_hCommPort, &m_dcb))
	{
		m_last_error = GetLastError ();
		sprintf (error_msg, "Unable to get current comm port state. Error=0x%x", 
			m_last_error);
		DisplayError (error_msg);
		return (FALSE);
	}


	// If this was the first time through, save the current state of
	// this comm port so we can restore it later
	if(!b_was_opened)
		memcpy (&m_dcb_saved, &m_dcb, sizeof(DCB));


	// Now change properties to the caller's specification
	if((bits != 7) && (bits != 8))
	{
		DisplayError ("Only 7 or 8 data bits allowed");
		return (FALSE);
	}
	m_dcb.ByteSize = bits;

	if(parity == SERIAL_NO_PARITY)
	{
		m_dcb.fParity = FALSE;
		m_dcb.Parity = NOPARITY;
	}
	else if(parity == SERIAL_ODD_PARITY)
	{
		m_dcb.fParity = TRUE;
		m_dcb.Parity = ODDPARITY;
	}
	else if(parity != SERIAL_EVEN_PARITY)
	{
		m_dcb.fParity = TRUE;
		m_dcb.Parity = EVENPARITY;
	}
	else
	{
		DisplayError ("Only NO, ODD or EVEN parity allowed");
		return (FALSE);
	}

	if(stop_bits == 1)
		m_dcb.StopBits = ONESTOPBIT;
	else if(stop_bits == 2)
		m_dcb.StopBits = TWOSTOPBITS;
	else
	{
		DisplayError ("Only 1 or 2 stop bits allowed");
		return (FALSE);
	}

	// Make sure the baud rate is valid and is supported by comm port
	i = 0;
	while ((i < num_baud_rates) && (baud != valid_baud_rates[i].baud_rate))
		i++;

	if(i >= num_baud_rates)
	{
		sprintf (error_msg, "Baud rate of %d not supported by software", baud);
		DisplayError (error_msg);
		return (FALSE);
	}

	if((m_comm_props.dwSettableBaud & valid_baud_rates[i].baud_rate_mask) != 
		valid_baud_rates[i].baud_rate_mask)
	{
		sprintf (error_msg, "Baud rate of %d is not supported by Comm Port %d", 
			baud, m_current_port);
		DisplayError (error_msg);
		return (FALSE);
	}
	m_dcb.BaudRate = baud;
	
	// Reconfigure the comm port EXACTLY how we want it. Every bit needs to
	// be specified because there seems not to be any default settings. 
	// The comm port is left however the last user left it so we need 
	// to specify EVERY setting.

	// These settings are set in the above code based on user/caller input
	//	m_dcb.BaudRate
	//	m_dcb.fParity
	//	m_dcb.Parity
	//	m_dcb.StopBits 
	//  m_dcb.ByteSize
 
	// RTS/CTS settings which we do not use
	m_dcb.fOutxCtsFlow = 0;
	m_dcb.fRtsControl = RTS_CONTROL_ENABLE;

	// X-ON/X-OFF settings which we do not use
	m_dcb.fTXContinueOnXoff = 0;
	m_dcb.fOutX = 0;
	m_dcb.fInX = 0;
	m_dcb.XonLim = 2048;		// got this from the initial setting in dcb
	m_dcb.XoffLim = 512;		// got this from the initial setting in dcb
	m_dcb.XonChar = 17;
	m_dcb.XoffChar = 19;

	// Miscellaneous settings  
	m_dcb.fBinary = 1;			// must be binary data

	m_dcb.fErrorChar = 0;		// don't replace bad parity bytes with a specific character
	m_dcb.fNull = 0;			// don't discard NULL bytes when received
	m_dcb.fAbortOnError = 0;
	m_dcb.fDummy2 = 0;
	m_dcb.wReserved = 0;		// must be zero
	m_dcb.ErrorChar = 0;
	m_dcb.EofChar = 0;			// end of data character
	m_dcb.EvtChar = LINE_FEED;	// VERY IMPORTANT - character that signals an event
	m_dcb.wReserved1 = 0;

	// NOTE: To make the serial HP 34401A meter work on NT, the meter uses
	// the DTR/DSR Protocol - using DSR to indicate when the PC can transmit
	// data. The NT documentation is useless. By trial and error the following
	// combination of settings allowed this meter to work correctly using 
	// an event trigger (triggers on receipt of LINE_FEED) on the input string.

	if(wait_for_dsr)
	{
		m_dcb.fOutxDsrFlow = TRUE;		
		m_dcb.fDtrControl = DTR_CONTROL_ENABLE;
		m_dcb.fDsrSensitivity = 0;
	}
	else 
	{
		m_dcb.fOutxDsrFlow = 0;
		m_dcb.fDtrControl = DTR_CONTROL_ENABLE;
		m_dcb.fDsrSensitivity = 0;
	}

	if(!SetCommState (m_hCommPort, &m_dcb))		
	{
		m_last_error = GetLastError ();
		sprintf (error_msg, "Unable to reconfigure Comm Port %d. Error=0x%x", 
			port, m_last_error);
		DisplayError (error_msg);
		return (FALSE);
	}

	// Clear all buffers after reconfiguring port
	reset_buffers ();

	// Get and save the current timeout settings
	memset (&m_timeouts, 0, sizeof(COMMTIMEOUTS));
	if(!GetCommTimeouts (m_hCommPort, &m_timeouts))
	{
		m_last_error = GetLastError ();
		sprintf (error_msg, "Unable to get Comm timeout values. Error=0x%x",
			m_last_error);
		DisplayError (error_msg);
		return (FALSE);
	}

//....
	memcpy (&m_timeouts_saved, &m_timeouts, sizeof(COMMTIMEOUTS));
 
	// Make sure we can change the interval timeout settings
	if(!(m_comm_props.dwProvCapabilities & (PCF_INTTIMEOUTS && PCF_TOTALTIMEOUTS)))
		return (FALSE);	// can't change timeouts
	memset (&m_timeouts, 0, sizeof(m_timeouts));

	// Set the timeouts so that if a character doesn't come in or out within 5 ms
	// we time out and return from ReadFile() or WriteFile(). Got 5 ms like this:
	// o 9600 baud, 8 bit data, 2 stop bits means 10 bits per character
	// o 9600 / 10 = 960 characters per second = .960 chars per millisecond
	// So in 5 ms we should get about 4 characters. If we don't, there is a problem.

	// NOTE: I changed the times from 20 ms down to 2 ms. 20 ms increases the amount
	// of time it takes to access the serial port. There doesn't seem to be a difference
	// in performance between 5 and 10 ms. If you drop the number down to 2 milliseconds,
	// errors occur writing to the serial port.

	m_timeouts.ReadIntervalTimeout = MAXDWORD;	// DEFAULT in ms
	m_timeouts.ReadTotalTimeoutMultiplier = 0;	// DEFAULT in ms
	m_timeouts.ReadTotalTimeoutConstant = 0;	// DEFAULT in ms

	m_timeouts.WriteTotalTimeoutMultiplier = 0;	// DEFAULT in ms
	m_timeouts.WriteTotalTimeoutConstant = 0;	// DEFAULT in ms

	SetCommTimeouts (m_hCommPort, &m_timeouts);

	// Setup to be notified on receipt of a LINEFEED character
	if(!SetCommMask(m_hCommPort, EV_RXFLAG | EV_ERR))
	{
		process_error (OS_ERROR, 0);
	}

	return (TRUE);
}

// ***************************************************************************

char Serial_comms::get_str_term(void)
{
	return (m_str_term);
}

// ***************************************************************************

BOOL Serial_comms::set_str_term(char str_term)
{

	GetCommState (m_hCommPort, &m_dcb);

	// Only change the event character if it's not what we want
	if(m_dcb.EvtChar != str_term)
	{
		m_dcb.EvtChar = str_term;
		if(!SetCommState (m_hCommPort, &m_dcb))		
		{
			char error_msg[80];

			m_last_error = GetLastError ();
			sprintf (error_msg, "Unable to reconfigure Comm Port %d. Error=0x%x", 
				m_current_port, m_last_error);
			DisplayError (error_msg);
			return (FALSE);
		}

		// Clear all buffers after reconfiguring port
		reset_buffers ();

		m_str_term = str_term;
	}

	return (TRUE);
}

// ***************************************************************************

int Serial_comms::scan_port(void)
{
/*
	if((rec_in_ptr + 1) == rec_out_ptr)
	{
		Text_box box;
		struct text_info in;
		int i,j;
		unsigned char hold;

		gettextinfo(&in);

		box.capture();

		box.set_color(LIGHTGRAY,YELLOW);
		clrscr();

		box.set_color(BLUE,LIGHTGRAY);
		box.draw_box_3d(17,5,63,16,BLUE);
		box.set_color(YELLOW);
		box.border_text("Buffer Dump",TOP_LINE_TEXT);

		for(i=0;i<10;i++)
		{
			box.set_color(BLACK);
			gotoxy(18,(6 + i));
			cprintf("%02d  ",(i * 10));

			for(j=0;j<10;j++)
			{
				if(rec_in_ptr != ((i * 10) + j))
					box.set_color(WHITE);
				else
					box.set_color(RED);
				hold = rec_buff[(i * 10) + j];
				hold = (hold >> 4) & 0x0F;
				if(hold > 9)
					hold = 'A' + (hold - 10);
				else
					hold += '0';
				cprintf("%c",hold);

				hold = rec_buff[(i * 10) + j];
				hold &= 0x0F;
				if(hold > 9)
					hold = 'A' + (hold - 10);
				else
					hold += '0';
				cprintf("%c ",hold);
			}

			for(j=0;j<10;j++)
			{
				if(rec_in_ptr != ((i * 10) + j))
					box.set_color(WHITE);
				else
					box.set_color(RED);
				hold = rec_buff[(i * 10) + j];
				if((hold < ' ') || (hold > 0x80))
					hold = '.';
				cprintf("%c",hold);
			}
		}
		box.error("Serial Line Overflow.");

		box.restore();

		textattr(in.attribute);

		return(TRUE);
	}

	if(rec_in_ptr != rec_out_ptr)
		return(TRUE);
*/
	return(FALSE);
}

// ***************************************************************************

int Serial_comms::get_serial_char (char& val, int timeout)
{
	DWORD dw_error_mask;			// communications error mask
	DWORD num_bytes_read = 0;		// number of bytes actually read

	ClearCommError (m_hCommPort, &dw_error_mask, &m_comm_stat);
	if(dw_error_mask)
		process_error (COMM_ERROR, dw_error_mask);

	if(m_comm_stat.cbInQue <= 0)
	{
		// There's nothing in the read buffer. If we read it now we'll hang
		// waiting for bytes to arrive. I don't think that's what we want so
		// return zero bytes read to the caller.
		if (m_displayerror)
			process_error (COMM_INTERNAL_ERROR, COMM_INTERNAL_NO_BYTES_TO_READ);
		return (FALSE);
	}
	else if(!ReadFile (m_hCommPort, &val, 1, &num_bytes_read, NULL))
	{
		process_error (OS_ERROR, 0);
		return (FALSE);
	}
	else
	{
		// Make sure they got something - number of bytes they want may be the size of buffer
		if((int)num_bytes_read == 1)
		{
			return (TRUE);
		}
		return (FALSE);
	}
}

// ***************************************************************************

int Serial_comms::put_serial_char (char val, char scan, int timeout)
{
//	return (write_serial_chars (&val, 1, scan, timeout));
	DWORD dw_error_mask;			// communications error mask
	DWORD num_bytes_written = 0;	// number of bytes actually written

	ClearCommError (m_hCommPort, &dw_error_mask, &m_comm_stat);
	if(dw_error_mask)
		process_error (COMM_ERROR, dw_error_mask);

	if(val == CTRL_C)
	{
		if(!TransmitCommChar(m_hCommPort, val))
		{
			process_error (OS_ERROR, 0);
			return (FALSE);
		}
	}
	else if(!WriteFile (m_hCommPort, &val, 1, &num_bytes_written, NULL))
	{
		process_error (OS_ERROR, 0);
		return (FALSE);
	}
	else
	{
		if(num_bytes_written != 1)
			return (FALSE);
	}
	return (TRUE);

}

// ***************************************************************************

int Serial_comms::put_serial_string (char string[], char scan, int timeout)
{
	BOOL status = TRUE;
	int num_bytes_to_write;
	char *p_writebuf = NULL;
	char *ptr = NULL;
	DWORD dw_error_mask;			// communications error mask
	DWORD num_bytes_written = 0;	// number of bytes actually written

	num_bytes_to_write = strlen (string);
	ptr = string;

	// If additional bytes need to be added on, allocate a buffer,
	// copy the data into it and tack on the additional bytes.
	// This should be faster than making separate calls.
	if(add_cr || add_lf)
	{
		// Just ask for both bytes
		p_writebuf = new char[num_bytes_to_write + 2];
		if(p_writebuf == NULL)
				DisplayError("Problem allocating memory for serial device");

		// Copy the original buffer into this new bigger buffer
		// and add on the extra characters.
		ptr = p_writebuf;
		memcpy(ptr, string, num_bytes_to_write);
		ptr = ptr + num_bytes_to_write;
		if(add_cr)
		{
			*ptr++ = RETURN;
			num_bytes_to_write++;
		}

		if(add_lf)
		{
			*ptr++ = LINE_FEED;
			num_bytes_to_write++;
		}
		ptr = p_writebuf;
	}

	ClearCommError (m_hCommPort, &dw_error_mask, &m_comm_stat);
	if(dw_error_mask)
		process_error (COMM_ERROR, dw_error_mask);

#ifdef DEBUG_SERIAL
//	printf("PUT: %s\n",ptr);
	memmove(g_string[g_index], ptr, num_bytes_to_write);
	g_string[g_index][num_bytes_to_write] = NULL;
	g_index++;
	if(g_index >= G_MAX_INDEX)
		g_index = 0;
#endif

	if(!WriteFile (m_hCommPort, ptr, num_bytes_to_write, &num_bytes_written, NULL))
	{
		process_error (OS_ERROR, 0);
		status = FALSE;
	}
	else
	{
		// NOTE: This covers the case where a meter is busy processing the 
		// last command and can't handle another one yet. It apparently
		// is able to accept one byte but does not allow/accept anymore. WriteFile()
		// returns with num_bytes_written equal to 1. The meter will accept the 
		// remaining bytes on a subsequent call to WriteFile(). 
		// This situation was seen using the HP34401A meter after the following
		// sequence of commands:
		// SYST:REM
		// FUNC "VOLT:DC"
		// VOLT:DC:RANG 10.0
		// FUNC "VOLT:AC"
		// VOLT:AC:RANG 1.0
		// READ?	The put_serial_string() call only writes 1 byte on first call to
		//			WriteFile().
		while (num_bytes_written != (DWORD)num_bytes_to_write)
		{
			num_bytes_to_write -= num_bytes_written;
			ptr += num_bytes_written;
			if(!WriteFile (m_hCommPort, ptr, num_bytes_to_write, &num_bytes_written, NULL))
			{
				process_error (OS_ERROR, 0);
				status = FALSE;
				break;
			}
		}
	}

	if(p_writebuf != NULL)
		delete p_writebuf;

	return (status);
}

// ***************************************************************************


int Serial_comms::get_serial_string (char string[], int max_len, int timeout)
{
	int i = 0;
	long num_bytes_read = 0;
	char val = 0;
	DWORD dw_error_mask;
	DWORD dwEvtMask;
	int total_bytes = 0;
	int string_index = 0;
	BOOL bSkip_read = FALSE;


#ifdef DEBUG_SERIAL
	//	printf("GET\n");
#endif

	// Clear out the array just to be safe
	// TBD...this should be in a try/catch statement just in case max_len is wrong
	memset(string, 0, max_len);


	// The following code was done to cover the following set of events which
	// occurs specifically with the FLUKE 45 meter but might occur with other
	// serial communication.
	// - comm port is configured to trigger an event when LINE_FEED is received
	// - output command to device (one that generates a response)
	// - data (response) comes back terminated with a LINE_FEED followed by a prompt
	//		which (terminated w/ LF) indicates device is ready to receive next command.
	//		...LF...LF
	// - wait for event
	// - event triggered as a result of first LINE_FEED
	// - data is read based on number of bytes in buffer (contains both LINE_FEEDS)
	// - output next command
	// - wait for event
	// - event triggered as a result of second LINE_FEED but # of bytes is zero because
	//		the data was already read
	// - wait for event
	// - event triggered as a result of response to second command
	// 
	// Basically, for each get_serial_string() call, one line of data will be returned. 
	// If more than that is read, the bytes are saved in a holding buffer and returned
	// to the next caller.

	// See if we have any data in the holding buffer before attempting to do
	// another read
	string_index = 0;
	bSkip_read = FALSE;
	if(m_bytes_in_hold_buf > 0)
	{
		// Transfer all bytes including a LINE_FEED, 
		// until we encounter a LINE_FEED or end of holding buffer
		i = 0;
		if (m_bytes_in_hold_buf > HOLD_BUF_SIZE-1)
			m_bytes_in_hold_buf = HOLD_BUF_SIZE-1;
		while (i <= m_bytes_in_hold_buf) 
		{
			string[i] = m_phold_buf[i];
			i++;
			if(string[i-1] == LINE_FEED)
				break;
		}

		if(i >= m_bytes_in_hold_buf)
		{
			// All the data we want was in the temporary buffer - no need to read 
			// Just transfer the data to user's buffer
			m_bytes_in_hold_buf = 0;
			m_phold_buf[0] = NULL;
			bSkip_read = TRUE;
		}
		else
		{
			// Got some data but doesn't contain a LINE_FEED so we moved what we 
			// had but need to read until the LINE_FEED comes in
			string_index = i;
			m_phold_buf[0] = NULL;
			m_bytes_in_hold_buf = 0;
		}
	}

	if(!bSkip_read)
	{
		int attempts;

		attempts = 0;
		while (attempts < 3)
		{
			// Wait for a str_term character to arrive or an error
			dwEvtMask = 0;
			if(!WaitCommEvent(m_hCommPort, &dwEvtMask, NULL))
			{
				// WaitCommEvent() error occurred, find out why
				process_error (OS_ERROR, 0);
				return (FALSE);
			}

			ClearCommError (m_hCommPort, &dw_error_mask, &m_comm_stat);
			if(dw_error_mask)
				process_error (COMM_ERROR, dw_error_mask);

			// There's a terminator character (LINEFEED or RETURN) character in the receive buffer.
			// Read all bytes including the str_term character. 
			// NOTE: In HP34401, RETURN is used as the terminator when actually the meter
			// sends 0x0D 0x0A. Reading through the 0x0D leaves a 0x0A in the serial drivers
			// receive buffer. The meter logic relies on all commands being followed by
			// a reset_buffers() to wipe out what's been left i.e. the 0x0A. This logic
			// is exactly as is found on DOS with respect to this 0x0A and reset_buffers().

			if((dwEvtMask == EV_RXFLAG) && (m_comm_stat.cbInQue > 0))
			{
				break;
			}
			else if(attempts >= 3)
			{
				// There's nothing in the read buffer. If we read it now we'll hang
				// waiting for bytes to arrive. I don't think that's what we want so
				// return zero bytes read to the caller.
				process_error (COMM_INTERNAL_ERROR, COMM_INTERNAL_NO_BYTES_TO_READ);
				return (0);
			}
			attempts++;

		}	// end while attempts < 3

		if(!ReadFile (m_hCommPort, &string[string_index], m_comm_stat.cbInQue, (unsigned long*)&num_bytes_read, NULL))
		{
			// ReadFile() error occurred, find out why
			process_error (OS_ERROR, 0);
			return (0);
		}

	#ifdef DEBUG_SERIAL
		memmove(g_string[g_index], &string[string_index], num_bytes_read);
		g_string[g_index][num_bytes_read] = NULL;
		g_index++;
		if(g_index >= G_MAX_INDEX)
			g_index = 0;
	#endif

		for (i=string_index; i<(string_index+num_bytes_read); i++)
		{
			if((string[i] == RETURN) || (string[i] == LINE_FEED))
			{
				break;
			}
		}
		total_bytes = i;

		// Get past the LINE_FEED (end of one line of data) 
		if(string[i] == RETURN)
		{	
			i++;	//bump past RETURN
			while (string[i] != LINE_FEED && string[i])
				i++;
		}
		string[total_bytes] = NULL;	// terminate the string for the caller

		i++;		// bump i to get past LINE_FEED
					// Now i should equal total number of bytes in one line of data
		if(i != num_bytes_read)
		{	// We got more data than we wanted - save it for next time
			if (i < num_bytes_read)
			{
				m_bytes_in_hold_buf = num_bytes_read - i;
				if (m_bytes_in_hold_buf > HOLD_BUF_SIZE-1)
					m_bytes_in_hold_buf = HOLD_BUF_SIZE-1;
				memmove(m_phold_buf, &string[i], m_bytes_in_hold_buf);
				m_phold_buf[m_bytes_in_hold_buf] = NULL;
			}
		}
	}	// end of if(!bSkip_read)

	return (total_bytes);
}

void Serial_comms::process_error (int error_type, DWORD dw_error)
{
	char str[80];

	switch (error_type)
	{
		case COMM_ERROR:
		{
			m_last_comm_error = dw_error;
			sprintf(str, "Serial_comms received COMM error = x%x", dw_error);
			break;
		}

		case OS_ERROR:
		{
			// This is already done when GetLastError() is called
			m_last_OS_error = GetLastError();
			sprintf(str, "Serial_comms received Win32 error = x%x", m_last_OS_error);
			break;
		}

		case COMM_INTERNAL_ERROR:
		{
			// Serial comm logic detected something funny - code is used to
			// identify exactly where in the code it occurred. Add new codes
			// as the need arises.
			sprintf(str, "Serial_comms error detected = x%x", dw_error);
			break;
		}

		default:
		{
			strcpy(str, "Serial_comms unknown error received");
			break;
		}
	}
	if (m_displayerror)
		WriteToLog(str);
	reset_buffers ();
}

// Determine if there's anything present on the serial port - even a modem
BOOL Serial_comms::detect_serial_device( )
{
	DWORD dwStatus;

	if(!GetCommModemStatus( m_hCommPort, &dwStatus ))
	{
		process_error( OS_ERROR, 0 );
		return FALSE;
	}
	if(dwStatus || (MS_CTS_ON & MS_DSR_ON & MS_RING_ON & MS_RLSD_ON))
		return TRUE;
	else 
		return FALSE;
}

BOOL Serial_comms::Open(int timeout,unsigned int baud,unsigned char port, int flags, unsigned char bits_in_byte,unsigned char parity,unsigned int stop_bits)
{
	return (setup(port,baud,bits_in_byte,parity,stop_bits));
}

BOOL Serial_comms::Close()
{
	// Restore the comm port to its original state
	if(!SetCommState (m_hCommPort, &m_dcb_saved))
	{
		char error_msg[80];

		m_last_error = GetLastError ();
		sprintf (error_msg, "Unable to restore Comm Port %d state. Error=0x%x", 
			m_current_port, m_last_error);
		DisplayError (error_msg);
		return(false);
	}

	// Clear all buffers after reconfiguring port
	reset_buffers ();

	if(m_hCommPort)
	{
		CloseHandle (m_hCommPort);
		m_hCommPort = NULL;
	}

	return(true);
}

int Serial_comms::Receive(char *recvstr, int timeout)
{

	if (!recvstr)
		return(DEVICES_ERROR);
	// before calling get_serial_string have to check if characters 
	// are available to read otherwise get_serial_string will hang indefinitely
	char instr[500];

	char ctrlch;
	int i;
	int rtn;

	// now get their response string
	for(i=0; i < timeout*3; i++)
	{
		ctrlch = NULL;
		if (rtn = get_serial_char(ctrlch,2))
			break;
	}
	if ((i == timeout*3) && !rtn)
		return(false);

	i = 0;
	instr[i] = ctrlch;
	int savei = i;

	i++;
//	get the rest of the charactrs - 80 chars max
	for(;i < MAX_RSP_CHARS; i++)
	{
//		instr[i] = '\0';
		instr[i] = ' ';
		rtn = get_serial_char(instr[i],2);
		if (instr[i] == ETX_CHAR)
			break;
	}
	int j;
	int end = i;
	if (instr[savei] == STX_CHAR)
		i = savei + 1;
	else
		i = savei;
	for(j=0; i < end; i++)
	{
		recvstr[j++] = instr[i];
	}
	recvstr[j] = '\0';		

	return(true);
}

BOOL Serial_comms::Send(char *sendstr, int timeout)
{
	if (!sendstr)
		return(false);

	return(put_serial_string( sendstr, NULL, timeout));
}

BOOL Serial_comms::WriteToLog(char *errstr)
{
	if (!errstr)
		return(false);

	if (!log)
		return(false);

	// if the files too big start over
	if (_filelength (fileno (log)) > 100000) // trim the file if necessary
	{
		fclose(log);
		if((log = fopen("SerialComm.log","w+b")) == NULL)
		{		

			DisplayError("Error Opening SerialComm.log Log File.");
		}
	}
	// put the system time, date stamp on each entry
	char hold[500];
	SYSTEMTIME systm;
	GetSystemTime(&systm);
	sprintf(hold,"%d:%d:%d.%d",systm.wHour,systm.wMinute,systm.wSecond,systm.wMilliseconds);
	strcat(hold," ");
	strcat(hold,errstr);
	fprintf(log,"%s\r\n",hold);
	fflush(log);
	return(true);
}

BOOL Serial_comms::IsConnected()
{
	if (m_hCommPort)
		return(true);
	else
		return(false);
}

BOOL Serial_comms::IsCharThere (void)
{
	DWORD dw_error_mask;			// communications error mask
	DWORD num_bytes_read = 0;		// number of bytes actually read

	ClearCommError (m_hCommPort, &dw_error_mask, &m_comm_stat);
	if(dw_error_mask)
		process_error (COMM_ERROR, dw_error_mask);

	if(m_comm_stat.cbInQue <= 0)
		return(FALSE);
	else
		return(TRUE);
}

void Serial_comms::SetDisplayErrorMode(bool sflag)
{
	m_displayerror  = sflag;
}

void Serial_comms::SetTimeout(int timeout)
{
	// Make sure we can change the interval timeout settings
	if(!(m_comm_props.dwProvCapabilities & (PCF_INTTIMEOUTS && PCF_TOTALTIMEOUTS)))
		return;	// can't change timeouts
	memset (&m_timeouts, 0, sizeof(m_timeouts));

	m_timeouts.ReadIntervalTimeout = MAXDWORD;			// DEFAULT in ms
	m_timeouts.ReadTotalTimeoutMultiplier = MAXDWORD;	// DEFAULT in ms
	m_timeouts.ReadTotalTimeoutConstant = timeout;		// ms

	m_timeouts.WriteTotalTimeoutMultiplier = 0;			// DEFAULT in ms
	m_timeouts.WriteTotalTimeoutConstant = 0;			// DEFAULT in ms

	SetCommTimeouts (m_hCommPort, &m_timeouts);
}

