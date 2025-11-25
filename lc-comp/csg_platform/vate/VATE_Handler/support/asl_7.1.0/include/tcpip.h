/*
THIS SOFTWARE CONTAINS TRADE SECRET AND CONFIDENTIAL INFORMATION,
AND  IS FURNISHED PURSUANT TO A LICENSE TO THE USER FROM GENERAL SCANNING, INC.

USE AND REPRODUCTION OF THE SOFTWARE IS RESTRICTED UNDER THE TERMS OF THE  LICENSE 

COPYRIGHT 1998 AS AN UNPUBLISHED WORK BY GENERAL SCANNING INC.
 
USE, DUPLICATION, OR DISCLOSURE BY THE GOVERNMENT IS SUBJECT TO
RESTRICTIONS AS SET FORTH IN PARAGRAPH (B)(3)(B) OF THE RIGHTS IN
TECHNICAL DATA AND COMPUTER SOFTWARE CLAUSE IN DAR 7-104.9(A).

GENERAL SCANNING INC., 60 FORDHAM ROAD, WILMINGTON, MA 01887
*/


#ifndef GSICLIENT
#define GSICLIENT

//#define WIN32_LEAN_AND_MEAN
//#include <winsock2.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "comdevice.h"

#ifndef sockaddr_in
    #include <winsock.h>
#endif

#define CLT_PORTNUMBER 12345

#define ESCAPE			0x1B

#ifdef DEVICES_DLL
#define DEVICES_CLASS	__declspec(dllexport)
#else
#define DEVICES_CLASS	__declspec(dllimport)
#endif

class  DEVICES_CLASS Tcp_ip : public  CommDevice
{
	/* Translator (Client-Side) commands */
//private:
protected:
	char			CLT_buf[1024];
	bool			err_mess,connected,poll_error;
	struct			hostent *CLT_hp;
	struct			sockaddr_in CLT_socket;
	short			CLT_s,disp_line,file_line;
	FILE			*log;
	unsigned long	*fil_ptr;


	short			CreateSocketClient(char *thehost);
	bool			ConnectSocketClient(char *thehost);
	bool			ListenSocketClient(void);
	bool			CloseSocketClient(void);
	bool			CloseConnectionClient(void);
	bool			SendDataClient(char *endchar);
	short			ReceiveDataClient(void);
	int				err_mess_type;
	char			log_file_name[_MAX_PATH];
	bool			listening;

public:
					Tcp_ip();
					~Tcp_ip();
	void			setup(void);
	void			teardown(void);

	unsigned short	portNum;
	BOOL			IsConnected(void);	
	void			ErrorMessOn(void);
	void			ErrorMessOff(void);
	void			SetLogFilename(char *logfn);
	BOOL			Open(char *thehost);
	BOOL			Close(void);
	BOOL			GetStatus(char *thestatus);
	bool			Read(char *buf, unsigned short timeout = 0);
	bool			Write(char *buf);
	bool			ScanForData(unsigned char& keyb_char);
	void			SetListening(bool bflag);

	void			log_entry(char *str, char *preamble = NULL);
};

#endif