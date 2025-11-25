#include "compatNI.h"
#ifdef USE_ACCESIO
#include "accesio_handle.h"
#else
#include "ddk6509_handle.h"
#endif

std::string g_lastError("");


std::map <__TaskHandle *, __TaskHandle * > g_handleList;

int32 DAQmxGetSysDevNames(char *data, uInt32 bufferSize)
{
	g_lastError = "";

	std::vector<std::string> devVec;

	__TaskHandle::getDeviceNames(devVec, g_lastError);


	if (devVec.size() < 1) {
		g_lastError = "No Devices found in system";
		return -1;
	}

	if (bufferSize > devVec[0].length()) strcpy(data, devVec[0].c_str());
	else {
		g_lastError = "Memory, not enough space to copy device name";
		return -1;
	}
	return 0;
}

int32 DAQmxGetDevProductType(const char device[], char *data, uInt32 bufferSize)
{
	g_lastError = "";

	std::string prodType("");

	int32 ret = __TaskHandle::getDevProductType(device, prodType, g_lastError);

	if (bufferSize > prodType.length()) strcpy(data, prodType.c_str());
	else {
		g_lastError = "Memory, not enough space to copy device product type";
		return -2;
	}
	return ret;
}

int32 DAQmxGetExtendedErrorInfo       (char errorString[], uInt32 bufferSize)
{
	if (bufferSize > g_lastError.length()) strcpy(errorString, g_lastError.c_str());
	return 0;
}


int32 DAQmxCreateTask                 (const char taskName[], TaskHandle *taskHandle)
{
	g_lastError = "";
	__TaskHandle * th = new __TaskHandle(taskName);
	*taskHandle = th;
	if (NULL == taskHandle) {
		g_lastError = "Memory, not enough space to create task handle";
		return -3;
	}
		
	th->CreateTask(taskName);

	g_handleList[th] = th;

	return 0;
}

int32 DAQmxCreateDIChan               (TaskHandle taskHandle, const char lines[], const char nameToAssignToLines[], int32 lineGrouping)
{
	g_lastError = "";
	return taskHandle->CreateDIChan(lines, nameToAssignToLines, lineGrouping, g_lastError);
}

int32 DAQmxCreateDOChan               (TaskHandle taskHandle, const char lines[], const char nameToAssignToLines[], int32 lineGrouping)
{
	g_lastError = "";
	return taskHandle->CreateDOChan(lines, nameToAssignToLines, lineGrouping, g_lastError);
}

int32 DAQmxStartTask                  (TaskHandle taskHandle)
{
	g_lastError = "";
	return taskHandle->StartTask(g_lastError);
}

int32 DAQmxStopTask                   (TaskHandle taskHandle)
{
	g_lastError = "";
	return taskHandle->StopTask(g_lastError);
}

int32 DAQmxClearTask                  (TaskHandle taskHandle)
{
	g_lastError = "";
	if (NULL != taskHandle) {
		try {
			std::map <__TaskHandle *, __TaskHandle * >::iterator iter = g_handleList.find(taskHandle);
			delete taskHandle;
			taskHandle = NULL;
			if (g_handleList.end() != iter) g_handleList.erase(iter);
		}
		catch (...) {}
	}

	return 0;
}

int32 DAQmxResetDevice                (const char deviceName[])
{
	g_lastError = "";
	std::map <__TaskHandle *, __TaskHandle * >::iterator iter;
	
	for (iter = g_handleList.begin(); iter != g_handleList.end(); iter++) {
		delete iter->second;
	}

	g_handleList.clear();

	__TaskHandle::resetDevice(deviceName, g_lastError);

	return 0; // taskHandle->
}


int32 DAQmxSetBufInputBufSize         (TaskHandle taskHandle, uInt32 data)
{
	g_lastError = "";
	return taskHandle->SetBufInputBufSize(data, g_lastError);
}

int32 DAQmxSetReadOverWrite           (TaskHandle taskHandle, int32 data)
{
	g_lastError = "";
	return taskHandle->SetReadOverWrite(data, g_lastError);
}

int32 DAQmxCfgHandshakingTiming       (TaskHandle taskHandle, int32 sampleMode, uInt64 sampsPerChan)
{
	g_lastError = "";
	return taskHandle->CfgHandshakingTiming(sampleMode, sampsPerChan, g_lastError);
}

int32 DAQmxSetBufOutputBufSize        (TaskHandle taskHandle, uInt32 data)
{
	g_lastError = "";
	return taskHandle->SetBufOutputBufSize(data, g_lastError);
}

int32 DAQmxWriteDigitalU8             (TaskHandle taskHandle, int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt8 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved)
{
	g_lastError = "";
	return taskHandle->WriteDigitalU8(numSampsPerChan, autoStart, timeout, dataLayout, writeArray, sampsPerChanWritten, reserved, g_lastError);
}

int32 DAQmxWriteDigitalU16            (TaskHandle taskHandle, int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt16 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved)
{
	g_lastError = "";
	return taskHandle->WriteDigitalU16(numSampsPerChan, autoStart, timeout, dataLayout, writeArray, sampsPerChanWritten, reserved, g_lastError);
}

int32 DAQmxWriteDigitalU32            (TaskHandle taskHandle, int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt32 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved)
{
	g_lastError = "";
	return taskHandle->WriteDigitalU32(numSampsPerChan, autoStart, timeout, dataLayout, writeArray, sampsPerChanWritten, reserved, g_lastError);
}


int32 DAQmxReadDigitalU8              (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt8 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved)
{
	g_lastError = "";
	return taskHandle->ReadDigitalU8(numSampsPerChan, timeout, fillMode, readArray, arraySizeInSamps, sampsPerChanRead, reserved, g_lastError);
}

int32 DAQmxReadDigitalU16             (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt16 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved)
{
	g_lastError = "";
	return taskHandle->ReadDigitalU16(numSampsPerChan, timeout, fillMode, readArray, arraySizeInSamps, sampsPerChanRead, reserved, g_lastError);
}

int32 DAQmxReadDigitalU32             (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt32 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved)
{
	g_lastError = "";
	return taskHandle->ReadDigitalU32(numSampsPerChan, timeout, fillMode, readArray, arraySizeInSamps, sampsPerChanRead, reserved, g_lastError);
}


int32 DAQmxRegisterEveryNSamplesEvent (TaskHandle task, int32 everyNsamplesEventType, uInt32 nSamples, uInt32 options, DAQmxEveryNSamplesEventCallbackPtr callbackFunction, void *callbackData)
{
	g_lastError = "";
	return task->RegisterEveryNSamplesEvent(task, everyNsamplesEventType, nSamples, options, callbackFunction, callbackData, g_lastError);
}

int32 DAQmxRegisterDoneEvent          (TaskHandle task, uInt32 options, DAQmxDoneEventCallbackPtr callbackFunction, void *callbackData)
{
	g_lastError = "";
	return task->RegisterDoneEvent(task, options, callbackFunction, callbackData, g_lastError);
}

int32 DAQmxRegisterSignalEvent        (TaskHandle task, int32 signalID, uInt32 options, DAQmxSignalEventCallbackPtr callbackFunction, void *callbackData)
{
	g_lastError = "";
	return task->RegisterSignalEvent(task, signalID, options, callbackFunction, callbackData, g_lastError);
}

int32 DAQmxCfgChangeDetectionTiming   (TaskHandle taskHandle, const char risingEdgeChan[], const char fallingEdgeChan[], int32 sampleMode, uInt64 sampsPerChan)
{
	g_lastError = "";
	return taskHandle->CfgChangeDetectionTiming(taskHandle, risingEdgeChan, fallingEdgeChan, sampleMode, sampsPerChan, g_lastError);
}

int32 DAQmxSetDIDigFltrMinPulseWidth(TaskHandle taskHandle, const char channel[], float64 data)
{
	g_lastError = "";
	return taskHandle->SetDIDigFltrMinPulseWidth(channel, data, g_lastError);
}

int32 DAQmxSetDIDigFltrEnable(TaskHandle taskHandle, const char channel[], bool32 data)
{
	g_lastError = "";
	return taskHandle->SetDIDigFltrEnable(channel, data, g_lastError);
}

