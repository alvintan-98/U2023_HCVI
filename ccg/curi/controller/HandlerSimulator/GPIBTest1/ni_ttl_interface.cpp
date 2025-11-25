#include "stdafx.h"
#include <string>
#include <constants.h>
#include "ni_ttl_interface.h"
#include "NIDAQmx.h"
#include "stdafx.h"


ni_ttl_interface::ni_ttl_interface(void)
{
	m_portIdRefs.clear();
}

ni_ttl_interface::~ni_ttl_interface(void)
{
	negativeOutputPulse=true; // by default negative
	negativeInputPulse=true;
	if (m_portIdRefs.size() > 0) {
		T_NI_PORT_REFS::iterator iter;
		for (iter = m_portIdRefs.begin(); iter != m_portIdRefs.end(); iter++) {
			DAQmxStopTask(iter->second);
			DAQmxClearTask(iter->second);
		}
	}
}

bool ni_ttl_interface::createOutputPort(const std::string& portRef, const std::string& portInfo, bool negative)
{
	TaskHandle  theHandle;
	int32 error = DAQmxCreateTask("",&theHandle);
	if (error) return false;
	m_portIdRefs[portRef] = theHandle;
	negativeOutputPulse=negative;
	error = DAQmxCreateDOChan(theHandle, portInfo.c_str(), "", DAQmx_Val_ChanForAllLines);

	error = DAQmxStartTask(theHandle);

	if(!error)
		return true;
	else
		return false;
}
bool ni_ttl_interface::createInputPort(const std::string& portRef, const std::string& portInfo)
{
	TaskHandle  theHandle;
	int32 error = DAQmxCreateTask("",&theHandle);
	if (error) return false;
	m_portIdRefs[portRef] = theHandle;

	error = DAQmxCreateDIChan(theHandle, portInfo.c_str(), "", DAQmx_Val_ChanForAllLines);
	if (error) 
		return false;

	// Just start it for now
	error = DAQmxStartTask(theHandle);

	if(!error)
		return true;
	else
		return false;
}

#define MY_WRITE_BUF_SIZE 3000
#define MY_WRITE_BUF_SIZE2 3000

bool ni_ttl_interface::writeToPort(const std::string& portRef, unsigned long portData, const std::string& sotRef)
{
	TaskHandle sotHandle = 0;
	TaskHandle outputHandle = 0;
	uInt32 sotData = 0x00;
	int32 written = 0;

#if 1
	try {
		outputHandle = m_portIdRefs.find(portRef)->second;
	} catch (...) {}

	if (!outputHandle) return false;
	unsigned long writeBuffer[MY_WRITE_BUF_SIZE];
	int i=0;
	for (i = 0; i < MY_WRITE_BUF_SIZE; i++) {
		if(negativeOutputPulse == true)
		{
			writeBuffer[i] = (unsigned long) -1;
			if ((i > 3) && (i < (MY_WRITE_BUF_SIZE-3))) {
				writeBuffer[i] &=  0xFFFFFEFF; // DO NOT USE BIT #16 for SYNC SOT
			}
			if ((i > 10) && (i < (MY_WRITE_BUF_SIZE-10))) {
				unsigned int middle = ((~portData & 0xFF));
				writeBuffer[i] &= (0xFFFFFE00 | middle);
			}
		}
		else
		{
			writeBuffer[i] = (unsigned long) 0;
			if ((i > 3) && (i < (MY_WRITE_BUF_SIZE-3))) {
				writeBuffer[i] = 0x0;
			}
			if ((i > 10) && (i < (MY_WRITE_BUF_SIZE-10))) {
				writeBuffer[i] = ~(portData); // DO NOT USE BIT #16 for SYNC SOT
			}
		}
	}
	if (DAQmxWriteDigitalU32(outputHandle,MY_WRITE_BUF_SIZE,1,10.0,DAQmx_Val_GroupByChannel,writeBuffer,&written,NULL) != 0) 
	{
		return false;	
	}
#else
	if (sotRef.length() > 0) {
		try {
			sotHandle = m_portIdRefs.find(sotRef)->second;
		} catch (...) {}
	}

	try {
		outputHandle = m_portIdRefs.find(portRef)->second;
	} catch (...) {}



	if (sotHandle) {
		if (DAQmxWriteDigitalU32(sotHandle,1,1,10.0,DAQmx_Val_GroupByChannel,&sotData,&written,NULL) != 0) return false;
	}

	if (sotHandle) {
		sotData ^= (uInt32) (-1);
		if (DAQmxWriteDigitalU32(sotHandle,1,1,10.0,DAQmx_Val_GroupByChannel,&sotData,&written,NULL) != 0) return false;
	}
#endif
	return true;
}

bool ni_ttl_interface::readFromPort(const std::string& portRef, unsigned long& portData, double timeout)
{
	TaskHandle theHandle = 0;
	bool foundValidHandle = false;

	if (portRef.length() > 0) {
		try {
			theHandle = m_portIdRefs.find(portRef)->second;
			if (theHandle != 0) foundValidHandle = true;
		} catch (...) {}
	}

	if (!foundValidHandle) {
		Sleep((DWORD)(timeout *1000)); // To prevent CPU maxing out.
		return false;
	}

	uInt32 readValue = 0;
	int32 read = 0;
	if (DAQmxReadDigitalU32(theHandle, 1, (float64)timeout, 
			DAQmx_Val_GroupByChannel, 
			&readValue, 1, &read, NULL) != 0) 
		return false;

	portData = (unsigned long) readValue;

	return true;
}


bool ni_ttl_interface::writeToPortSotSync(const std::string& portRef)
{
	TaskHandle sotSyncHandle = 0;
	TaskHandle outputHandle = 0;
	uInt32 sotData = 0x00;
	int32 written = 0;

	try {
		outputHandle = m_portIdRefs.find(portRef)->second;
	} catch (...) {}

	if (!outputHandle) return false;
	unsigned long writeBuffer[MY_WRITE_BUF_SIZE2];
	int i;
	for (i = 0; i < MY_WRITE_BUF_SIZE2; i++) {
		writeBuffer[i] = (unsigned long) -1;
		if ((i < 10) || (i > (MY_WRITE_BUF_SIZE2-10))) {
			writeBuffer[i] &= 0x0; // USE TOP BIT
		}
		else
		{
			writeBuffer[i] &= 0xFFFFFFFF; // 
		}
	}
	if (DAQmxWriteDigitalU32(outputHandle,MY_WRITE_BUF_SIZE2,1,10.0,DAQmx_Val_GroupByChannel,writeBuffer,&written,NULL) != 0) {
	//	MessageBox(GetFocus(), buffer, "Write Failed", MB_OK);
		return false;
	}

	return true;
}
bool ni_ttl_interface::writeToPortEow(const std::string& portRef)
{
	TaskHandle outputHandle = 0;
	uInt32 sotData = 0x00;
	int32 written = 0;

	try {
		outputHandle = m_portIdRefs.find(portRef)->second;
	} catch (...) {}

	if (!outputHandle) return false;
	unsigned long writeBuffer[MY_WRITE_BUF_SIZE2];
	int i;
	for (i = 0; i < MY_WRITE_BUF_SIZE2; i++) {
		writeBuffer[i] = (unsigned long) -1;
		if ((i < 10) || (i > (MY_WRITE_BUF_SIZE2-10))) {
			writeBuffer[i] &= 0xFFFFFFFF; // DO NOT USE BIT #7
		}
		else
		{
			writeBuffer[i] &= 0x0; // DO NOT USE BIT #7
		}
	}
	if (DAQmxWriteDigitalU32(outputHandle,MY_WRITE_BUF_SIZE2,1,10.0,DAQmx_Val_GroupByChannel,writeBuffer,&written,NULL) != 0) {
	//	MessageBox(GetFocus(), buffer, "Write Failed", MB_OK);
		return false;
	}

	return true;
}

