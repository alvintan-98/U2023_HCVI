// ***************************************************************************** 
// dmd_digital_dsp_capt.cpp
// This file contains code that implements DSP capt properties

// ***************************************************************************** 

#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dmd_digital.h"
#include <dev/UTLDigitalSupport.h>

static UTL_PROPERTY_MANAGER *pMan = NULL;
static std::map<StringS, UTL_PIN2DRIVER_LIST> driverMap; // 'DSP capture name' --> 'List of UTL_DRIVERs'
static std::map<UTL_DRIVER *, bool> startWithPatRunningMap;

// **********************  utility functions  ****************************

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
    	UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
						"The Round property method is no longer supported.",
						NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ***************************************************************************** 
// Ten Property classes for DSP Capt
//  (1) DMD_DC_PCAPT
//  (2) DMD_DC_SCAPT
// 
//  (6) DMD_DC_START
//
//  (8) DMD_DC_RCAPT
//  (9) DMD_DC_WORDC
// (10) DMD_DC_WAIT
// *****************************************************************************

// (Capt.1) DMD_DC_PCAPT Property
// Task1: void DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords)
// Task2: void DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords)
// Task3: void ClearCapt(StringS Name)
// Task4: void ClearAllCapts()  
                      
class DMD_DC_PCAPT : public  UTL_PROPERTY_STRUCT  
{
public:
    DMD_DC_PCAPT () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DC_PCAPT,
					  GetUsageFlags(false, true, true, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void DMD_DC_PCAPT::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalPCaptStruct* pValue = (UTL_DigitalPCaptStruct *)&value;
    if (pValue->Task == UTL_DigitalPCaptStruct::PCapture_ClearAll) {
	pMan->WriteProperty(DIGITAL_PR_DT_DC_PCAPT, value);
    }
    else {
        std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(pValue->Name);
        if(itr !=  driverMap.end()) {
            pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_DC_PCAPT, value, itr->second);
        }
    }
}

bool DMD_DC_PCAPT::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalPCaptStruct* pValue = (UTL_DigitalPCaptStruct *)&value;
    switch(pValue->Task) {
    case UTL_DigitalPCaptStruct::PCapture_NoRef:      // task 1, without CaptRef defined
    case UTL_DigitalPCaptStruct::PCapture_WRef:       // task 2, with CaptRef defined
        {
	    UTL_PIN2DRIVER_LIST driver;
	    // type driver need to register DIGITAL_PR_DT_DC_RCAPT property for it to be picked up
	    pMan->GetDrivers(DIGITAL_PR_DT_DC_RCAPT, pValue->Pins, driver);
	    if(driver.size() > 1) {
		UTL_ReportError(UTL_ERR_INVALID_PIN,
				"\"DefineParallelCapture\" with pins on more than one instrument type. Pins can only be on instrument(s) of the same type.",
				NO_SITES, 
				pValue->Pins,
				__FILE__, 
				__LINE__);
		return false;
	    }
	    if(driver.size() == 0) {
		UTL_ReportError(UTL_ERR_INVALID_PIN,
		                "\"DefineParallelCapture\" on pins with an instrument type that does not support Parallel Capture.",
				NO_SITES, 
				pValue->Pins,
				__FILE__, 
				__LINE__);
		return false;
	    }
	    driverMap[pValue->Name] = driver;
	}
    default:
	break;
    }
    return true;
}

// *****************************************************************************
// (Capt.2) DMD_DC_SCAPT Property
// Task1: void DefineSerialCapt(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
// Task2: void DefineSerialCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)                        

class DMD_DC_SCAPT : public  UTL_PROPERTY_STRUCT  
{
public:
    DMD_DC_SCAPT () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DC_SCAPT,
					  GetUsageFlags(false, true, true, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void DMD_DC_SCAPT::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalSCaptStruct* pValue = (UTL_DigitalSCaptStruct *)&value;
    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(pValue->Name);
    if(itr !=  driverMap.end()) {
	pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_DC_SCAPT, value, itr->second);
    }
}

bool DMD_DC_SCAPT::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalSCaptStruct* pValue = (UTL_DigitalSCaptStruct *)&value;
    UTL_PIN2DRIVER_LIST driver;
    pMan->GetDrivers(DIGITAL_PR_DT_DC_RCAPT, pValue->Pins, driver);
    if(driver.size() > 1) {
	UTL_ReportError(UTL_ERR_INVALID_PIN,
			"\"DefineSerialCapture\" with pins on more than one instrument type. Pins can only be on instrument(s) of the same type.",
			NO_SITES, 
			pValue->Pins,
			__FILE__, 
			__LINE__);
	return false;
    }
    if(driver.size() == 0) {
	UTL_ReportError(UTL_ERR_INVALID_PIN,
			"\"DefineSerialCapture\" on pins with an instrument type that does not support Serial Capture.",
			NO_SITES, 
			pValue->Pins,
			__FILE__, 
			__LINE__);
	return false;
    }
    driverMap[pValue->Name] = driver;
    return true;
}

// *****************************************************************************
// (Capt.6) DMD_DC_START Property
// Task1: void StartCapt(StringS1D Names)
// Task2: void StartCapt(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)  
                      
class DMD_DC_START : public  UTL_PROPERTY_STRUCT  
{
public:
    DMD_DC_START () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DC_START,
					  GetUsageFlags(false, true, false, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
};

void DMD_DC_START::Write(const UTL_GENERIC_STRUCT& value)
{
    typedef std::map< UTL_DRIVER *, std::vector<StringS> > CaptureListMap;
    CaptureListMap captureListMap;

    // populate captureList for each type driver
    UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER *captureMgr = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance();

    UTL_DigitalCStartStruct* pValue = (UTL_DigitalCStartStruct *)&value;

    for(int i = 0; i < pValue->Names.GetSize(); i++) {

	const StringS &capture_name = pValue->Names[i];
	UTL_DIGITAL_CAPTURE_WAVEFORM* capture = captureMgr->FindDigitalCaptureWaveform(capture_name, false);
	if(capture) {
	    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(capture_name);
	    if(itr !=  driverMap.end()) {
		UTL_PIN2DRIVER_LIST driverList = itr->second;
		UTL_DRIVER *drv = driverList[0].Driver;
		captureListMap[drv].push_back(capture_name);
	    }
	}
    }

    BoolS startWithPatRunningOK = false;

    // is pattern running
    DigitalPatternStatusM pattern_status = DIGITAL_PATTERN_IDLE;
    pMan->ReadProperty(DIGITAL_PR_PB_PAT_STAT, pattern_status, (DigitalPatternStatusM)UTL_VOID);

    // call the type drivers one by one
    for(CaptureListMap::iterator iter = captureListMap.begin(); iter != captureListMap.end(); iter++) {

	UTL_DRIVER *drv = iter->first;
	std::vector<StringS> &captureList = iter->second;

	// not all digital instruments support starting of captures while pattern is running.
	// check it now
	if(pattern_status == DIGITAL_PATTERN_RUNNING) {

	    std::map<UTL_DRIVER *, bool>::iterator itr0 = startWithPatRunningMap.find(drv);

	    if(itr0 != startWithPatRunningMap.end()) {
		// we've already know if this type of instrument supports starting captures while pattern is running
		startWithPatRunningOK = itr0->second; 
	    }
	    else {
		// ask the driver and cache its return value
		UTL_DigitalCStartStruct value0(UTL_DigitalCStartStruct::CStart_WPatRunning, UTL_VOID);
		UTL_Digital_DT_CStartStruct value1(value0, captureList);
		std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(captureList[0]);
		if(itr !=  driverMap.end()) {
		    pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_DC_START, value1,  itr->second);
		    startWithPatRunningOK = value0.Result;
		    startWithPatRunningMap[drv] = startWithPatRunningOK;
		}
	    }

	    if(!startWithPatRunningOK) {
		captureMgr->ClearStartedDigitalCaptures();
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
				"Attempt to \"StartCapture\" while pattern is running. It's not supported for the type of instrument this capture is on",
				NO_SITES, 
				captureList[0],
				__FILE__, 
				__LINE__);
		break; // get out of the loop, don't process any capture waveform names any more
	    }
	}

	// now call the type driver
	UTL_Digital_DT_CStartStruct dtValue(*pValue, captureList);
	std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(captureList[0]);
	if(itr !=  driverMap.end()) {
	    pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_DC_START, dtValue, itr->second);
	}
    }

    // pass this information back to generic driver, so that it can move these capture waveforms from 'Started' to 'Active' state
    pValue->Result = ((pattern_status == DIGITAL_PATTERN_RUNNING) && startWithPatRunningOK) ;   
}

// *****************************************************************************
// (Capt.7) DMD_DC_RCAPT Property
// Task1: UnsignedM1D ReadCapture(StringS Name)
// task2: UnsignedM1D ReadCapture(StringS Name, UnsignedM Offset, UnsignedS WordCount)
                     
class DMD_DC_RCAPT : public  UTL_PROPERTY_STRUCT
{
public:
    DMD_DC_RCAPT () : UTL_PROPERTY_STRUCT(
					 DIGITAL_PR_DC_RCAPT,
					 GetUsageFlags(false, true, true, true, false, false, false)
					 )
    {
    }
                                                                                              
    void Read(UTL_GENERIC_STRUCT & value);    
};

//------------------------------------------------------------------------------------------
//- Begin of Read capture with threaded support. -------------------------------------------

// The following paragraphs were taken from DigitalSyntax.doc, to be used as my
// reference for implementing DIGITAL.ReadCapture(Names)

// " These statements wait for the specified capture to finish or time out and read 
// the capture data back. Each capture word is padded with zeroes on the left side
// up to a 32-bit boundary. If the capture word is wider than 32 bits, each word 
// is stored in multiple consecutive Unsigned words (32 bits) starting with the least significant one. 
//
// The number of capture words the first statement returns is equal to the MaxWords 
// setting for the capture. The second statement allows for a partial read to start at 
// an offset from the beginning of the memory allocated for the capture. 
//
// In case the capture has been started with no offset and is being read with no offset, 
// it should be padded after the valid capture words up to the requested length with capture
// words containing the invalid integer value right-aligned (see the DIGITAL.SetInvalidIntegerValue statement). 
//
// If a capture is started or read with an offset, no padding with the invalid value will be
// performed. In that case the user should read the exact number of points taken 
// (see the DIGITAL.ReadCaptureWordCount) routine or be aware that there may be garbage in the 
// capture memory or results from previous test."

void DMD_DC_RCAPT::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalCReadStruct* pValue = (UTL_DigitalCReadStruct *)&value;
    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(pValue->Name);
    if(itr !=  driverMap.end()) {
	pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_DC_RCAPT, value, itr->second);
    }
}

// *****************************************************************************
// (Capt.9) DMD_DC_WORDC Property
// UnsignedM1D ret
                                                                                          
class DMD_DC_WORDC : public UTL_PROPERTY_STRUCT  
{
public:
    DMD_DC_WORDC () : UTL_PROPERTY_STRUCT(
					      DIGITAL_PR_DC_WORDC,
					  GetUsageFlags(true, false, false, true, false, false, false)
					  )
    {
    }
                                                                                          
    void Read(UTL_GENERIC_STRUCT& value);  
};
                                                                                          

void DMD_DC_WORDC::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalCWordCountStruct* pValue = (UTL_DigitalCWordCountStruct *)&value;
    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(pValue->Name);
    if(itr !=  driverMap.end()) {
	pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_DC_WORDC, value, itr->second);
    }
}

// *****************************************************************************
// (Capt.10) DMD_DC_WAIT Property

                                                                                          
class DMD_DC_WAIT : public UTL_PROPERTY_STRUCT
{
public:
    DMD_DC_WAIT () : UTL_PROPERTY_STRUCT(
					 DIGITAL_PR_DC_WAIT,
					 GetUsageFlags(true, false, false, true, false, false, false)
					 )
    {
    }
                                                                                          
    void Read(UTL_GENERIC_STRUCT& value);
};
                                                                                          

void DMD_DC_WAIT::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalCWaitStruct* pValue = (UTL_DigitalCWaitStruct *)&value;
    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(pValue->Name);
    if(itr !=  driverMap.end()) {
	pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_DC_WAIT, value, itr->second);
    }  
}

void DIGITAL_DMD_DRIVER::InitializeDSPCapt()
{
    pMan = GetPropertyManager();

    //---------------------------------------
    // RegisterProperty calls for DSP Capt
    //---------------------------------------

    // Task1: void DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords)
    // Task2: void DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords)
    // Task3: void ClearCapt(StringS Name)
    // Task4: void ClearAllCapts()
    RegisterProperty (new DMD_DC_PCAPT()); // --Capt.1--

    // Task1: void DefineSerialCapt(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
    // Task2: void DefineSerialCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
    RegisterProperty (new DMD_DC_SCAPT()); // --Capt.2--

    // Task1: void StartCapt(StringS1D Names)
    // Task2: void StartCapt(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)
    RegisterProperty (new DMD_DC_START()); // --Capt.6--

    // Task1: UnsignedM1D ReadCapt(StringS Name)
    // task2: UnsignedM1D ReadCapt(StringS Name, UnsignedM Offset, UnsignedS WordCount)
    RegisterProperty (new DMD_DC_RCAPT()); // --Capt.8--

    // UnsignedM1D ret
    // UnsignedM ReadCaptWordCount(StringS Name)
    RegisterProperty (new DMD_DC_WORDC()); // --Capt.9--

    // 
    RegisterProperty (new DMD_DC_WAIT()); // --Capt.10--
}

