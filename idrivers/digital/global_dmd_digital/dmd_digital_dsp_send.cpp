// ***************************************************************************** 
// dmd_digital_dsp_send.cpp
// This file contains code that implements DSP send properties

// ***************************************************************************** 

#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dmd_digital.h"
#include <dev/UTLDigitalSupport.h>

static UTL_PROPERTY_MANAGER *pMan = NULL;
static std::map<StringS, UTL_PIN2DRIVER_LIST> driverMap; // 'DSP send name' --> 'List of UTL_DRIVERs'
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
// Seven Property classes for DSP Send
// (1) DMD_DS_PSEND
// (2) DMD_DS_SSEND
// 
// (6) DMD_DS_SDATA
// (7) DMD_DS_START
// *****************************************************************************


// (Send.1) DMD_DS_PSEND Property
// Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
// Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
// Task3: void ClearSend(StringS name)
// Task4: void ClearAllSends()
                        
class DMD_DS_PSEND : public  UTL_PROPERTY_STRUCT  
{
public:
    DMD_DS_PSEND () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DS_PSEND,
					  GetUsageFlags(false, true, true, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void DMD_DS_PSEND::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalPSendStruct* pValue = (UTL_DigitalPSendStruct *)&value;
    if (pValue->Task == UTL_DigitalPSendStruct::PSend_ClearAll) {
	pMan->WriteProperty(DIGITAL_PR_DT_DS_PSEND, value);
    }
    else {
        std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(pValue->Name);
        if(itr !=  driverMap.end()) {
            pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_DS_PSEND, value, itr->second);
        }
    }
}

bool DMD_DS_PSEND::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalPSendStruct* pValue = (UTL_DigitalPSendStruct *)&value;
    switch(pValue->Task) {
    case UTL_DigitalPSendStruct::PSend_NoRef:     // task 1, without SendRef defined
    case UTL_DigitalPSendStruct::PSend_WRef:      // task 2, with SendRef defined
	{
	    UTL_PIN2DRIVER_LIST driver;
	    // type driver need to register DIGITAL_PR_DT_DS_SDATA property for it to be picked up
	    pMan->GetDrivers(DIGITAL_PR_DT_DS_SDATA, pValue->Pins, driver); 
	    if(driver.size() > 1) {
		UTL_ReportError(UTL_ERR_INVALID_PIN,
				"\"DefineParallelSend\" with pins on more than one instrument type. Pins can only be on instrument(s) of the same type.",
				NO_SITES, 
				pValue->Pins,
				__FILE__, 
				__LINE__);
		return false;
	    }
	    if(driver.size() == 0) {
		UTL_ReportError(UTL_ERR_INVALID_PIN,
				"\"DefineParallelSend\" with pins on an instrument type that does not support Parallel Send.",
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
// (Send.2) DMD_DS_SSEND Property
// Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation)
// Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
                        
class DMD_DS_SSEND : public  UTL_PROPERTY_STRUCT  
{
public:
    DMD_DS_SSEND () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DS_SSEND,
					  GetUsageFlags(false, true, true, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void DMD_DS_SSEND::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalSSendStruct* pValue = (UTL_DigitalSSendStruct *)&value;
    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(pValue->Name);
    if(itr !=  driverMap.end()) {
	pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_DS_SSEND, value, itr->second);
    }
}

bool DMD_DS_SSEND::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalSSendStruct* pValue = (UTL_DigitalSSendStruct *)&value;
    UTL_PIN2DRIVER_LIST driver;
    pMan->GetDrivers(DIGITAL_PR_DT_DS_SDATA, pValue->Pins, driver);
    if(driver.size() > 1) {
	UTL_ReportError(UTL_ERR_INVALID_PIN,
			"\"DefineSerialSend\" with pins on more than one instrument type. Pins can only be on instrument(s) of the same type.",
			NO_SITES, 
			pValue->Pins,
			__FILE__, 
			__LINE__);
	return false;
    }
    if(driver.size() == 0) {
	UTL_ReportError(UTL_ERR_INVALID_PIN,
			"\"DefineSerialSend\" with pins on an instrument type that does not support Serial Send.",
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
// (Send.6) DMD_DS_SDATA Property
// Task1: LoadSend(StringS Name, UnsignedM1D Data)
// Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
// Task3: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount, UnsignedM Ratio, StringS WECell)
// *****************************************************************************
                      
class DMD_DS_SDATA : public  UTL_PROPERTY_STRUCT  
{
public:
    DMD_DS_SDATA () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DS_SDATA,
					  GetUsageFlags(false, true, false, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);
};

void DMD_DS_SDATA::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalSDataStruct* pValue = (UTL_DigitalSDataStruct *)&value;
    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(pValue->Name);
    if(itr !=  driverMap.end()) {
	pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_DS_SDATA, value, itr->second);
    }
}

// *****************************************************************************
// (Send.7) DMD_DS_START Property// For StartSend
// Task1: viod StartSend(StringS1D Names)
// Task2: viod StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)
                   
class DMD_DS_START : public  UTL_PROPERTY_STRUCT  
{
public:
    DMD_DS_START () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DS_START,
					  GetUsageFlags(false, true, false, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
};

void DMD_DS_START::Write(const UTL_GENERIC_STRUCT& value)
{
    typedef std::map< UTL_DRIVER *, std::vector<SStartSendInfo> > SendListMap;
    SendListMap sendListMap;
    bool isRegSendType = false;

    // populate sendList for each type driver
    UTL_DIGITAL_SEND_WAVEFORM_MANAGER *sendMgr = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance();
    
    UTL_DigitalSStartStruct* pValue = (UTL_DigitalSStartStruct *)&value;
    for(int i = 0; i < pValue->Names.GetSize(); i++) {
	UTL_DIGITAL_SEND_WAVEFORM* send = sendMgr->FindDigitalSendWaveform(pValue->Names[i], false);
	if(send) {
	    UTL_DIGITAL_SEND_GROUP *group = send->GetDigitalSendGroup();
	    if(group) {
		UTL_DIGITAL_SEND_LIST::iterator sItr;
		const UTL_DIGITAL_SEND_WAVEFORM * send_in_group = group->GetFirstSend(sItr);
		while(send_in_group != NULL) {
		    StringS send_name(send_in_group->GetName());
		    SStartSendInfo sInfo = SStartSendInfo(send_name, i);
		    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(send_name);
		    if(itr !=  driverMap.end()) {
			UTL_PIN2DRIVER_LIST driverList = itr->second;
			UTL_DRIVER *drv = driverList[0].Driver;
			sendListMap[drv].push_back(sInfo);
                    }
		    send_in_group = group->GetNextSend(sItr);
		}
	    }
	    else {
		StringS send_name(pValue->Names[i]);
		std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(send_name);
		if(itr !=  driverMap.end()) {
		    UTL_PIN2DRIVER_LIST driverList = itr->second;
		    UTL_DRIVER *drv = driverList[0].Driver;
		    sendListMap[drv].push_back(SStartSendInfo(send_name, i));
		}
	    }
	    // get the RegSend/DSPSend type for all the sends
	    if(i == 0) {
		isRegSendType = send->GetRegSendType();
	    }
	}
    }

    BoolS startWithPatRunningOK = false;

    // is pattern running
    DigitalPatternStatusM pattern_status = DIGITAL_PATTERN_IDLE;
    pMan->ReadProperty(DIGITAL_PR_PB_PAT_STAT, pattern_status, (DigitalPatternStatusM)UTL_VOID);

    // call the type drivers one by one
    for(SendListMap::iterator iter = sendListMap.begin(); iter != sendListMap.end(); iter++) {

	UTL_DRIVER *drv = iter->first;
	std::vector<SStartSendInfo> &sendList = iter->second;

	// if pattern is busy, we need to make sure that this type driver supports starting sends while pattern is running
	
	if(pattern_status == DIGITAL_PATTERN_RUNNING) {
	    if(isRegSendType) {
		std::map<UTL_DRIVER *, bool>::iterator itr0 = startWithPatRunningMap.find(drv);

		if(itr0 != startWithPatRunningMap.end()) {
		    // we've already know if this type of instrument supports starting register sends while pattern is running
		    startWithPatRunningOK = itr0->second; 
		}
		else {
		    // ask the driver and cache its return value
		    UTL_DigitalSStartStruct value0(UTL_DigitalSStartStruct::SStart_WPatRunning, UTL_VOID);
		    UTL_Digital_DT_SStartStruct value1(value0, sendList);
		    std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(sendList[0].Name);
		    if(itr !=  driverMap.end()) {
			pMan->ReadPropertyPerDriverList(DIGITAL_PR_DT_DS_START, value1, itr->second);
			startWithPatRunningOK = value0.Result;
			startWithPatRunningMap[drv] = startWithPatRunningOK;
		    }
		}

		if(!startWithPatRunningOK) {
		    sendMgr->ClearStartedRegSend();
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
				    "Attempt to \"StartSend\" while pattern is running. It's not supported for the type of instrument this register send is on.",
				    NO_SITES, 
				    sendList[0].Name,
				    __FILE__, 
				    __LINE__);
		    break; // get out of the loop, don't process any type drivers any more
		}
	    }
	    else {
		sendMgr->ClearStartedDSPSends();
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
				"Attempt to \"StartSend\" while pattern is running. It's not supported for DSP send.",
				NO_SITES, 
				sendList[0].Name,
				__FILE__, 
				__LINE__);
		break; // get out of the loop, don't process any type drivers any more
	    }
	}

	// now call the type driver
	UTL_Digital_DT_SStartStruct dtValue(*pValue, sendList);
	std::map<StringS, UTL_PIN2DRIVER_LIST>::iterator itr = driverMap.find(sendList[0].Name);
	if(itr !=  driverMap.end()) {
	    pMan->WritePropertyPerDriverList(DIGITAL_PR_DT_DS_START, dtValue, itr->second);
	}
    }

    // pass this information back to generic driver, so that it can move these register send waveforms from 'Started' to 'Active' state
    pValue->Result = ((pattern_status == DIGITAL_PATTERN_RUNNING) && startWithPatRunningOK) ;
}

void DIGITAL_DMD_DRIVER::InitializeDSPSend()
{
    pMan = GetPropertyManager();

    //------------------------------------
    // RegisterProperty calls for DSP Send
    //------------------------------------

    // Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
    // Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
    // Task3: void ClearSend(StringS name)
    // Task4: void ClearAllSends()
    RegisterProperty (new DMD_DS_PSEND()); // --Send.1--

    // Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation)
    // Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
    RegisterProperty (new DMD_DS_SSEND()); // --Send.2--

    // Task1: LoadSend(StringS Name, UnsignedM1D Data)
    // Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
    // Task3: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount, UnsignedM Ratio, StringS WECell)
    RegisterProperty (new DMD_DS_SDATA()); // --Send.6--

    // Task1: viod StartSend(StringS1D Names)
    // Task2: viod StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)
    RegisterProperty (new DMD_DS_START()); // --Send.7--
}
