// comdevice.cpp   base class implementation file for communication devices
//
#include "stdafx.h"
#include <comdevice.h>


// hook for registering a way to display errors
void (*OnDeviceErrorMessage) (const char *mes,int)=0;

// C interface routines
void DEVICES_CLASS RegisterDeviceErrorMessageFunction (void (*f)(const char *,int))
{
	OnDeviceErrorMessage = f;
}

CommDevice::CommDevice()
{
	
}

CommDevice::~CommDevice()
{
	
}

// the following routines are declared virtual and should be filled in
// by the inherited class

BOOL CommDevice::Open(int timeout,unsigned int baud,unsigned char port, int flags, unsigned char bits_in_byte,unsigned char parity,unsigned int stop_bits)
{
	return(true);
}

BOOL CommDevice::Close()
{
	return(true);
}

BOOL CommDevice::GetStatus(char *status)
{
	return(true);
}

BOOL CommDevice::GetDeviceParameters(Device_params *dp)
{
	return(true);
}

BOOL CommDevice::SetDeviceParameters(Device_params dp)
{
	return(true);
}

BOOL CommDevice::IsConnected()
{
	return(true);
}

int CommDevice::Receive(char *recvstr, int timeout)
{
	return(DEVICES_OK);
}

BOOL CommDevice::Send(char *sendstr, int timeout)
{
	return(true);
}

BOOL CommDevice::SendReceive(char *sendstr, char *recvstr)
{
	return(true);
}

BOOL CommDevice::WriteToLog(char *errstr)
{
	return(true);
}

void CommDevice::DisplayError(char *err_str)
{
	if (!err_str)
		return;
	if (OnDeviceErrorMessage)
		// MessageBox windows standard, MB_OK
		OnDeviceErrorMessage(err_str,0);
	else
	{
		// just put up the standard message box
		::MessageBox(NULL,err_str,"Devices.dll",MB_OK);		
	}

}
