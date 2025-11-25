// ***************************************************************************** 
// D96_digital_dsp_send.cpp
// This file contains code that implements DSP send properties

// ***************************************************************************** 

#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "D96_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "DMD_DSPSend.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;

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
// (1) D96_DS_PSEND
// (2) D96_DS_SSEND
// (3) D96_DS_SNAMES
// (4) D96_DS_NAME
// (5) D96_DS_SINFO
// (6) D96_DS_SDATA
// (7) D96_DS_START
// *****************************************************************************


// (Send.1) D96_DS_PSEND Property
// Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
// Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
// Task3: void ClearSend(StringS name)
// Task4: void ClearAllSends()
                        
class D96_DS_PSEND : public  UTL_PROPERTY_STRUCT  
{
public:
    D96_DS_PSEND () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DT_DS_PSEND,
					  GetUsageFlags(false, true, true, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void D96_DS_PSEND::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalPSendStruct* pValue = (UTL_DigitalPSendStruct *)&value;
    DMD_DSPSendMgr *sendMgr = DMD_DSPSendMgrs::getInstance();
    switch(pValue->Task) {
    case UTL_DigitalPSendStruct::PSend_NoRef:     // task 1, without SendRef defined
    case UTL_DigitalPSendStruct::PSend_WRef:      // task 2, with SendRef defined
	break;
    case UTL_DigitalPSendStruct::PSend_Clear:     // task 3, ClearSend
	sendMgr->clearDSPSendMap(pValue->Name);
	break;
    case UTL_DigitalPSendStruct::PSend_ClearAll:  // task 4, ClearAllSends
	sendMgr->clearDSPSendMap();
	break;
    }
}

bool D96_DS_PSEND::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalPSendStruct* pValue = (UTL_DigitalPSendStruct *)&value;
    switch(pValue->Task) {
    case UTL_DigitalPSendStruct::PSend_NoRef:     // task 1, without SendRef defined
    case UTL_DigitalPSendStruct::PSend_WRef:      // task 2, with SendRef defined
	if( !DMD_DSPSendMgrs::getInstance()->getExtendedDSPStatus() && (pValue->Pins.GetNumPins() > 32))
	{
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
			    "Attempt made to perform \"DefineParallelSend\" with more than 32 pins per site.",
			    NO_SITES, pValue->Name, __FILE__, __LINE__);
	    return false;
	}
	break;
    default:
	break;
    }
    return true;
}

// *****************************************************************************
// (Send.2) D96_DS_SSEND Property
// Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation)
// Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
                        
class D96_DS_SSEND : public  UTL_PROPERTY_STRUCT  
{
public:
    D96_DS_SSEND () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DT_DS_SSEND,
					  GetUsageFlags(false, false, true, true, false, false, false)
					  )
    {
    }
                                                                                               
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};
bool D96_DS_SSEND::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalSSendStruct* pValue = (UTL_DigitalSSendStruct *)&value;
    switch(pValue->Task) {
    case UTL_DigitalSSendStruct::SSend_NoRef:     // task 1, without SendRef defined
    case UTL_DigitalSSendStruct::SSend_WRef:      // task 2, with SendRef defined
	break;
    default:
	break;
    }
    return true;
}

// *****************************************************************************
// (Send.6) D96_DS_SDATA Property
// Task1: LoadSend(StringS Name, UnsignedM1D Data)
// Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
// Task3: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount, UnsignedM Ratio, StringS WECell)
// *****************************************************************************
                      
class D96_DS_SDATA : public  UTL_PROPERTY_STRUCT  
{
public:
    D96_DS_SDATA () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DT_DS_SDATA,
					  GetUsageFlags(false, true, true, true, false, false, false)
					  )
    {
    }
                                                                                              
    void Write(const UTL_GENERIC_STRUCT & value);    
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

void D96_DS_SDATA::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalSDataStruct* pValue = (UTL_DigitalSDataStruct *)&value;
    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(pValue->Name);
    if(!waveform) {
	return;
    }

    DMD_DSPSendMgr *dspSendMgr = DMD_DSPSendMgrs::getInstance();
    UTL_DIGITAL_SEND_GROUP *group = waveform->GetDigitalSendGroup();
    DMD_DSPSend * dspSend;
    if(group) {
	dspSend = dspSendMgr->findDSPSendGroup(group->GetName());
    }
    else {
       dspSend = dspSendMgr->findDSPSend(pValue->Name);
    }
    
    if(dspSend == NULL) {
	UTL_ReportError(UTL_ERR_INTERNAL, 
			"INTERNAL ERROR: \"LoadSend\" doesn't have the information on where to load the data .");
	return;
    }

    dspSend->loadSend(pValue->Name, pValue->Data, DMD_DSPSendMgrs::getInstance()->getExtendedDSPStatus() );

    waveform->SetIsLoaded(true);
}

bool D96_DS_SDATA::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_DigitalSDataStruct* pValue = (UTL_DigitalSDataStruct *)&value;
    switch(pValue->Task) {
    case UTL_DigitalSDataStruct::SData_WOffSet:      // task 2
    case UTL_DigitalSDataStruct::SData_Ratio:  // task 3
	{     
	    std::stringstream msg;
	    msg << "\"LoadSend\" with offset is not supported on Diamond instruments. Offset value seen: " << pValue->Offset;
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			    msg.str().c_str(),
			    NO_SITES, 
			    pValue->Name, 
			    __FILE__, 
			    __LINE__);
	    return false;
	}
	break;
    case UTL_DigitalSDataStruct::SData_NoOffSet:     // task 1
	{
	    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(pValue->Name);
	    if(!waveform) {
		return false;
	    }

	    DMD_DSPSendMgr *dspSendMgr = DMD_DSPSendMgrs::getInstance();
	    UTL_DIGITAL_SEND_GROUP *group = waveform->GetDigitalSendGroup();
	    if(group) {
		DMD_DSPSend * dspSend = dspSendMgr->findDSPSendGroup(group->GetName());
		if(dspSend == NULL)
		{ 
		    // if it's a group, we'll need allocate scan resources for the whole group
		    dspSend = dspSendMgr->addDSPSend(group->GetName(), true /*group*/, DIGITAL_D96_DRIVER::Get_DD1096_32_HWType());
		    if(!dspSend->resolveScanConfig())
		    {
			return false;
		    }
		}
		return true;
	    }
	    else {
		DMD_DSPSend * dspSend = dspSendMgr->findDSPSend(pValue->Name);
		if(dspSend == NULL)
		{ 
		    //otherwise, allocate scan resources for this send only
		    dspSend = dspSendMgr->addDSPSend(pValue->Name, false /*group*/, DIGITAL_D96_DRIVER::Get_DD1096_32_HWType());
		    if(!dspSend->resolveScanConfig())
		    {
			return false;
		    }
		}
		return true;
	    }
	}
	break;
    default:
	UTL_ReportError(UTL_ERR_INTERNAL, 
			"SYSTEM ERROR: Attempt made to perform \"LoadSend\" with invalid Task Number.");
	return false;
    }
    return true;
}

// *****************************************************************************
// (Send.7) D96_DS_START Property// For StartSend
// Task1: viod StartSend(StringS1D Names)
// Task2: viod StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)
                   
class D96_DS_START : public  UTL_PROPERTY_STRUCT  
{
public:
    D96_DS_START () : UTL_PROPERTY_STRUCT(
					  DIGITAL_PR_DT_DS_START,
					  GetUsageFlags(true, false, true, true, false, false, false)
					  )
    {
    }
    void Read(UTL_GENERIC_STRUCT& value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};
    
void D96_DS_START::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_Digital_DT_SStartStruct* pValue = (UTL_Digital_DT_SStartStruct *)&value;
    UTL_DigitalSStartStruct* parent = (UTL_DigitalSStartStruct *)&(pValue->Parent);
    parent->Result = false; // don't support starting register sends while pattern is running
}

bool D96_DS_START::Validate(const UTL_GENERIC_STRUCT& value) const
{
    UTL_Digital_DT_SStartStruct* pValue = (UTL_Digital_DT_SStartStruct *)&value;
    switch(pValue->Parent.Task) {
    case UTL_DigitalSStartStruct::SStart_WSwitchMode:    // task 2, with SwitchMode defined
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, 
			    "\"StartSend\" with Offset, WordCount or SwitchMode is not supported on Diamond instruments.",
			    NO_SITES, 
			    pValue->Parent.Names,
			    __FILE__, 
			    __LINE__);
	    return false;
	break;
    case UTL_DigitalSStartStruct::SStart_NoSwitchMode:   // task 1, without SwitchMode defined
	break;
    default:
	UTL_ReportError(UTL_ERR_INTERNAL, 
			"SYSTEM ERROR: Attempt made to perform \"StartSend\" with invalid Task Number.");
	return false;
    }
    return true;
}

void DIGITAL_D96_DRIVER::InitializeDSPSend()
{
    pMan = GetPropertyManager();

    //------------------------------------
    // RegisterProperty calls for DSP Send
    //------------------------------------

    // Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
    // Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
    // Task3: void ClearSend(StringS name)
    // Task4: void ClearAllSends()
    RegisterProperty (new D96_DS_PSEND()); // --Send.1--

    // Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation)
    // Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
    RegisterProperty (new D96_DS_SSEND()); // --Send.2--

    // Task1: LoadSend(StringS Name, UnsignedM1D Data)
    // Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
    // Task3: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount, UnsignedM Ratio, StringS WECell)
    RegisterProperty (new D96_DS_SDATA()); // --Send.6--

    // Task1: viod StartSend(StringS1D Names)
    // Task2: viod StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)
    RegisterProperty (new D96_DS_START()); // --Send.7--
}
