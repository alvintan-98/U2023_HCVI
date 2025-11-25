// comdevice.h   base class for communication devices
//
#ifndef INC_COMDEVICE_H
#define  INC_COMDEVICE_H

#ifdef DEVICES_DLL
#define DEVICES_CLASS	__declspec(dllexport)
#else
#define DEVICES_CLASS	__declspec(dllimport)
#endif

#define CTRL_C 3
#define DEVICES_OK		1
#define DEVICES_ERROR	0
#define DEVICES_TIMEOUT	-1

#if !defined(MAX_FILENAME_LENGTH)
#define MAX_FILENAME_LENGTH	(_MAX_PATH)
#endif

typedef struct dvp {
	int port;
	unsigned char status;
} Device_params;

extern void (*OnDeviceErrorMessage) (const char *mes,int);

void DEVICES_CLASS RegisterDeviceErrorMessageFunction (void (*f)(const char *,int));

class DEVICES_CLASS CommDevice
{
private:

public:
	CommDevice();
	~CommDevice();
	virtual BOOL Open(int timeout,unsigned int baud,unsigned char port, int flags, unsigned char bits_in_byte,unsigned char parity,unsigned int stop_bits);
	virtual BOOL Close();
	virtual BOOL GetStatus(char *status);
	virtual BOOL GetDeviceParameters(Device_params *dp);
	virtual BOOL SetDeviceParameters(Device_params dp);
	virtual BOOL IsConnected();
	virtual int Receive(char *recvstr,int timeout=10);
	virtual BOOL Send(char *sendstr, int timeout=10);
	virtual BOOL SendReceive(char *sendstr, char *recvstr);
	virtual BOOL WriteToLog(char *errstr);
	void			DisplayError(char *err_str);
};

#endif