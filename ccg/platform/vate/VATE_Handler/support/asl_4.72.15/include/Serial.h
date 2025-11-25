// File:        SERIAL.H
// Revision:    NT 3.01a 
//
////////////////////////////////////////////////////////////////////////////////
#include "comdevice.h"

#ifndef INC_SERIAL
#define INC_SERIAL


#define COMM_PORT_1		1
#define COMM_PORT_2		2
#define COMM_PORT_3		3
#define COMM_PORT_4		4

#define RETURN			0x0D
#define LINE_FEED		0x0A
#define HOLD_BUF_SIZE 256

// Error types passed to process_error ()
enum
{
	OS_ERROR,
	COMM_ERROR,
	COMM_INTERNAL_ERROR
};

class DEVICES_CLASS Serial_comms : public  CommDevice
{
public:
					Serial_comms();
					~Serial_comms();
	void 			reset_buffers(void);
	int				setup(unsigned char port = 1, unsigned int baud = 9600,
							unsigned char bits = 8, unsigned char parity = FALSE,
							unsigned int stop_bits = 2);
	int				scan_port(void);
	BOOL			detect_serial_device();
	int				get_serial_char(char& val, int timeout = -1);
	int				put_serial_char(char val, char scan = TRUE, int timeout = -1);
	int				put_serial_string(char string[], char scan = TRUE, int timeout = -1);
	int				get_serial_string(char string[], int max_len, int timeout = -1);

	char			get_str_term(void);
	BOOL 			set_str_term(char str_term);
	BOOL			IsCharThere (void);
	void			SetDisplayErrorMode(bool sflag);
	void			process_error(int error_type, DWORD comm_error_mask);
	// comdevice virtual routines filled in
	BOOL Open(int timeout,unsigned int baud,unsigned char port, int flags, unsigned char bits_in_byte,unsigned char parity,unsigned int stop_bits);
	BOOL Close();
	int Receive(char *recvstr, int timeout=10);
	BOOL Send(char *sendstr, int timeout=10);
	BOOL WriteToLog(char *errstr);
	BOOL IsConnected();
	char			add_cr, add_lf, wait_for_dsr, allow_lf_str_term, ignore_lf;
	// new functions
	void SetTimeout(int timeout=10);

private:
	HANDLE			m_hCommPort;			// handle for port
	DCB				m_dcb;					// device control block for comm port
	DCB				m_dcb_saved;			// original state of comm port when first opened
	COMSTAT			m_comm_stat;			// used repeatedly so put it here
	COMMTIMEOUTS	m_timeouts;				// current timeout settings
	COMMTIMEOUTS	m_timeouts_saved;		// original timeout settings

	DWORD			m_last_error;			// FOR DEBUG, error value for last failed OS call
	DWORD			m_last_OS_error;		// FOR DEBUG, last GetLastError() passed to process_error()
	DWORD			m_last_comm_error;		// FOR DEBUG, last ClearCommError() error mast passed to process_error()
	long			m_bytes_in_hold_buf;	// bytes in buffer ready for user (extra bytes read)
	FILE			*log;
	unsigned char	m_current_port;			// FOR DEBUG error messages

	char			m_str_term;				// char that specifies string terminator
											// ..Must be private because it needs to be in sync
											// ..with m_dcb.EvtChar via call to SetCommState()

	char			m_phold_buf[HOLD_BUF_SIZE];			// holding buffer for extra bytes read

	bool			m_displayerror;
	COMMPROP		m_comm_props;			// properties supported by driver
	int				dummy[3];  // reserve some space
};

#endif INC_SERIAL