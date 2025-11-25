#ifndef _COMPAT_NI_HEADER_INCLUDED_

#include <cmos_curi_platform.h>

typedef uint8_t 		uInt8;
typedef uint16_t		uInt16;
typedef unsigned int		uInt32;
typedef signed int		int32;
typedef double			float64;
typedef uInt32			bool32;

/*#ifdef WINDOWS_CURI
typedef unsigned __int64	uInt64;
#else
typedef CURI_ULONGLONG  	uInt64;
#endif*/
typedef uint64_t uInt64;

//typedef uInt32				TaskHandle; // Will replace with class later.

#define CVICALLBACK			PLATFORM_CALLBACK

#define DAQmx_Val_GroupByChannel		0
#define DAQmx_Val_ChanForAllLines		1
#define DAQmx_Val_DoNotOverwriteUnreadSamps	10159
#define DAQmx_Val_FiniteSamps			10178
#define DAQmx_Val_ContSamps			10123
#define DAQmx_Val_ChangeDetectionEvent		12504

class __TaskHandle;


typedef __TaskHandle* TaskHandle;

typedef int32 (CVICALLBACK *DAQmxEveryNSamplesEventCallbackPtr)(TaskHandle taskHandle, int32 everyNsamplesEventType, uInt32 nSamples, void *callbackData);
typedef int32 (CVICALLBACK *DAQmxDoneEventCallbackPtr)(TaskHandle taskHandle, int32 status, void *callbackData);
typedef int32 (CVICALLBACK *DAQmxSignalEventCallbackPtr)(TaskHandle taskHandle, int32 signalID, void *callbackData);

int32 DAQmxGetSysDevNames             (char *data, uInt32 bufferSize);
int32 DAQmxGetDevProductType          (const char device[], char *data, uInt32 bufferSize);
int32 DAQmxGetExtendedErrorInfo       (char errorString[], uInt32 bufferSize);

int32 DAQmxCreateTask                 (const char taskName[], TaskHandle *taskHandle);
int32 DAQmxCreateDIChan               (TaskHandle taskHandle, const char lines[], const char nameToAssignToLines[], int32 lineGrouping);
int32 DAQmxCreateDOChan               (TaskHandle taskHandle, const char lines[], const char nameToAssignToLines[], int32 lineGrouping);
int32 DAQmxStartTask                  (TaskHandle taskHandle);
int32 DAQmxStopTask                   (TaskHandle taskHandle);
int32 DAQmxClearTask                  (TaskHandle taskHandle);
int32 DAQmxResetDevice                (const char deviceName[]);

int32 DAQmxSetBufInputBufSize         (TaskHandle taskHandle, uInt32 data);
int32 DAQmxSetReadOverWrite           (TaskHandle taskHandle, int32 data);
int32 DAQmxCfgHandshakingTiming       (TaskHandle taskHandle, int32 sampleMode, uInt64 sampsPerChan);
int32 DAQmxSetBufOutputBufSize        (TaskHandle taskHandle, uInt32 data);

int32 DAQmxWriteDigitalU8             (TaskHandle taskHandle, int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt8 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved);
int32 DAQmxWriteDigitalU16            (TaskHandle taskHandle, int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt16 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved);
int32 DAQmxWriteDigitalU32            (TaskHandle taskHandle, int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt32 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved);

int32 DAQmxReadDigitalU8              (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt8 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved);
int32 DAQmxReadDigitalU16             (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt16 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved);
int32 DAQmxReadDigitalU32             (TaskHandle taskHandle, int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt32 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved);

int32 DAQmxRegisterEveryNSamplesEvent (TaskHandle task, int32 everyNsamplesEventType, uInt32 nSamples, uInt32 options, DAQmxEveryNSamplesEventCallbackPtr callbackFunction, void *callbackData);
int32 DAQmxRegisterDoneEvent          (TaskHandle task, uInt32 options, DAQmxDoneEventCallbackPtr callbackFunction, void *callbackData);
int32 DAQmxRegisterSignalEvent        (TaskHandle task, int32 signalID, uInt32 options, DAQmxSignalEventCallbackPtr callbackFunction, void *callbackData);
int32 DAQmxCfgChangeDetectionTiming   (TaskHandle taskHandle, const char risingEdgeChan[], const char fallingEdgeChan[], int32 sampleMode, uInt64 sampsPerChan);

int32 DAQmxSetDIDigFltrMinPulseWidth(TaskHandle taskHandle, const char channel[], float64 data);
int32 DAQmxSetDIDigFltrEnable(TaskHandle taskHandle, const char channel[], bool32 data);


#define _COMPAT_NI_HEADER_INCLUDED_
#endif // _COMPAT_NI_HEADER_INCLUDED_
