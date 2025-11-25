#ifndef _DDK_6509_HANDLE_HEADER_INCLUDED_

#include "compatNI.h"

// #define showDebugInfo 0

class __ddk6509_decodeTask;

class __ddk6509_TaskHandle {
private:
	std::string m_taskName;
	__ddk6509_decodeTask *m_decode;
	bool m_enabled;
	bool m_input;
	bool m_taskStarted;



	void commonInit(void) {
		m_taskName = "";
		m_decode   = NULL;
		m_enabled  = false;
		m_input    = true;
		m_taskStarted  = false;


	};
public:
	__ddk6509_TaskHandle() { commonInit(); }

	__ddk6509_TaskHandle(const std::string& taskName) {
		commonInit();
		m_taskName = taskName;
	}

	virtual ~__ddk6509_TaskHandle();


	int32 CreateTask                 (const char taskName[]) {
		m_taskName = taskName;
		return 0;
	}

	int32 CreateDIChan               (const char lines[], const char nameToAssignToLines[], int32 lineGrouping, std::string& errorStr);
	int32 CreateDOChan               (const char lines[], const char nameToAssignToLines[], int32 lineGrouping, std::string& errorStr);
	int32 StartTask                  (std::string& errorStr);
	int32 StopTask                   (std::string& errorStr);

	int32 SetBufInputBufSize         (uInt32 data, std::string& errorStr) { 
		return 0;
	}
	int32 SetReadOverWrite           (int32 data, std::string& errorStr) { 
		return 0;
	}
	int32 CfgHandshakingTiming       (int32 sampleMode, uInt64 sampsPerChan, std::string& errorStr) { 
		return 0;
	}
	int32 SetBufOutputBufSize        (uInt32 data, std::string& errorStr) { 
		return 0;
	}


	int32 WriteDigitalU8             (int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt8 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr);
	int32 WriteDigitalU16            (int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt16 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr);
	int32 WriteDigitalU32            (int32 numSampsPerChan, bool32 autoStart, float64 timeout, bool32 dataLayout, const uInt32 writeArray[], int32 *sampsPerChanWritten, bool32 *reserved, std::string& errorStr);

	int32 ReadDigitalU8              (int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt8 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr);
	int32 ReadDigitalU16             (int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt16 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr);
	int32 ReadDigitalU32             (int32 numSampsPerChan, float64 timeout, bool32 fillMode, uInt32 readArray[], uInt32 arraySizeInSamps, int32 *sampsPerChanRead, bool32 *reserved, std::string& errorStr);

	int32 RegisterEveryNSamplesEvent (__TaskHandle* funcTask, int32 everyNsamplesEventType, uInt32 nSamples, uInt32 options, DAQmxEveryNSamplesEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr);
	int32 RegisterDoneEvent          (__TaskHandle* funcTask, uInt32 options, DAQmxDoneEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr);
	int32 RegisterSignalEvent        (__TaskHandle* funcTask, int32 signalID, uInt32 options, DAQmxSignalEventCallbackPtr callbackFunction, void *callbackData, std::string& errorStr);
	int32 CfgChangeDetectionTiming   (__TaskHandle* funcTask, const char risingEdgeChan[], const char fallingEdgeChan[], int32 sampleMode, uInt64 sampsPerChan, std::string& errorStr);
 
        int32 SetDIDigFltrMinPulseWidth(const char channel[], float64 data, std::string& errorStr);
        int32 SetDIDigFltrEnable(const char channel[], bool32 data, std::string& errorStr);

	int32 SetChangeDetection(bool changeDetect);
	bool  GetChangeDetection();
	bool  GetBufReadValid();

	static int32 getDeviceNames(std::vector<std::string>& devVec, std::string& errorStr);
	static int32 getDevProductType(const std::string& device, std::string& prodType, std::string& errorStr);
	static int32 resetDevice(const std::string& device, std::string& errorStr);

};

class __TaskHandle : public __ddk6509_TaskHandle {
public:
	__TaskHandle() {
	};
	__TaskHandle(const std::string& taskName) : __ddk6509_TaskHandle(taskName) {
	};
	virtual ~__TaskHandle() {};
};


#define _DDK_6509_HANDLE_HEADER_INCLUDED_
#endif // _DDK_6509_HANDLE_HEADER_INCLUDED_
