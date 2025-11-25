/*****************************************************************************\*
 TYPE_GX_digital_dsp_send.cpp

 This file implements Property classes for DSP Send

 (1) TYPE_GX_DS_PSEND  handles property DIGITAL_PR_DT_DS_PSEND; methods are write and validate
     Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
     Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
     Task3: void ClearSend(StringS name)
     Task4: void ClearAllSends()

 (2) TYPE_GX_DS_SSEND  handles property DIGITAL_PR_DT_DS_SSEND; method is write,
     arguments  are validated by global_driver
     Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount,
                                  UnsignedS WordSize, WordOrientationS WordOrientation)
     Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef,
                                  UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)


 (3) TYPE_GX_DS_SDATA  handles property DIGITAL_PR_DT_DS_SDATA; methods are write and validate
     Task1: LoadSend(StringS Name, UnsignedM1D Data)
     Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
     Task3: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount, UnsignedM Ratio)

 (4) TYPE_GX_DS_START  handles property DIGITAL_PR_DT_DS_START; methods are write and validate
     Task1: StartSend(StringS1D Names)
     Task2: StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)

 *******************************************************************************/

#include <iostream>
#include <dev/UTLDigitalSupport.h>
#include <dev/UTLPatternSupport.h>
#include <support_lib/gx_digital/dsp_support/GX_DSPSendMgr.h>
#include "gx_digital.h"

#define DSP_MAX_WORD_COUNT (1<<24) 
#define RSP_MAX_WORD_COUNT (1024)


using namespace std;

namespace
{
    /////////////////////////////////////////////////////////////////////////////////
    UTL_ReferenceType getDspRefType(const char* refName)
    {
        PinML refPins;

        UTL_ReferenceType referenceType = UTLPatternSupport::GetPinReferenceInfo(refName, refPins);
        return referenceType;
    }
}

/*******************************************************************************
 DIGITAL_PR_DT_DS_PSEND Property

 Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
 Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
 Task3: void ClearSend(StringS name)
 Task4: void ClearAllSends()
 ******************************************************************************/
class TYPE_GX_DS_PSEND: public UTL_PROPERTY_STRUCT
{
public:

    ////////////////////////////////////////////////////////////////////////////
    TYPE_GX_DS_PSEND() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DS_PSEND, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ      |
                                                                                UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

////////////////////////////////////////////////////////////////////////////////
void TYPE_GX_DS_PSEND::Write(const UTL_GENERIC_STRUCT& value)
{
    UTL_DigitalPSendStruct* args = (UTL_DigitalPSendStruct *) &value;
    GX_DSPSendMgr *mgr = GX_DSPSendMgr::getInstance();
    UTL_ReferenceType refType;

    switch (args->Task)
    {
        ////////////////////////////////////////////////////////////////////////
        // DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount);
        // DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)

        case UTL_DigitalPSendStruct::PSend_NoRef:
        case UTL_DigitalPSendStruct::PSend_WRef:

            refType = getDspRefType(args->SendRef);
            mgr->addParallelSend(args->Pins, args->Name, args->SendRef, refType, args->GroupName, args->WordCount);

            break;

            ////////////////////////////////////////////////////////////////////
            // ClearSend(StringS name);
        case UTL_DigitalPSendStruct::PSend_Clear:

            mgr->removeSend(args->Name);

        break;

            ////////////////////////////////////////////////////////////////////
            // ClearAllSends();
        case UTL_DigitalPSendStruct::PSend_ClearAll:

            mgr->removeAllSends();

        break;
    }
}

////////////////////////////////////////////////////////////////////////////////
bool TYPE_GX_DS_PSEND::Validate(const UTL_GENERIC_STRUCT& value) const
                                {
    UTL_DigitalPSendStruct* args = (UTL_DigitalPSendStruct *) &value;
    GX_DSPSendMgr *mgr = GX_DSPSendMgr::getInstance();

    if (args->Task == UTL_DigitalPSendStruct::PSend_Clear || args->Task == UTL_DigitalPSendStruct::PSend_ClearAll)
    {
        return true;
    }


    if (args->Pins.GetNumPins() < 1 || args->Pins.GetNumPins() > 128)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "The number of pins is out of range of [1, 128]",
                        NO_SITES,
                        args->Name,
                        __FILE__,
                        __LINE__);
        return false;
    }

    UTL_ReferenceType refType = getDspRefType(args->SendRef);

    if (refType == UTL_PAT_REF_DSPSend)
    {
        if (!(args->WordCount > 0 && args->WordCount < DSP_MAX_WORD_COUNT))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "This waveform WordCount is out of range of [1, 2^24]",
                            NO_SITES,
                            args->Name,
                            __FILE__,
                            __LINE__);
            return false;
        }
    }

    if (refType == UTL_PAT_REF_RegSend)
    {
        if (!(args->WordCount > 0 && args->WordCount <= RSP_MAX_WORD_COUNT))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "This waveform WordCount is out of range of [1, 1024]",
                            NO_SITES,
                            args->Name,
                            __FILE__,
                            __LINE__);
            return false;
        }
    }

    return true;
}

/*******************************************************************************
 DIGITAL_PR_DT_DS_SSEND Property

 Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation)
 Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
 *******************************************************************************/
class TYPE_GX_DS_SSEND: public UTL_PROPERTY_STRUCT
{
public:

    ////////////////////////////////////////////////////////////////////////////
    TYPE_GX_DS_SSEND() :
	UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DS_SSEND, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ      |
										UTL_PROPERTY_WITHOUT_CACHE     |
										UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const UTL_GENERIC_STRUCT& value)
    {
        UTL_DigitalSSendStruct* args = (UTL_DigitalSSendStruct *) &value;
        GX_DSPSendMgr *mgr = GX_DSPSendMgr::getInstance();
        UTL_ReferenceType refType;
        refType = getDspRefType(args->SendRef);
        mgr->addSerialSend(args->Pins, args->Name, args->SendRef, refType, args->GroupName, args->WordCount, args->WordSize, args->Orient);
    }

    ////////////////////////////////////////////////////////////////////////////
    bool Validate(const UTL_GENERIC_STRUCT& value) const
                  {
        UTL_DigitalSSendStruct* args = (UTL_DigitalSSendStruct *) &value;
        GX_DSPSendMgr *mgr = GX_DSPSendMgr::getInstance();
        UTL_ReferenceType refType;

        refType = getDspRefType(args->SendRef);

        if (!(args->WordCount > 0 && args->WordCount < (1 << 24)))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "This waveform WordCount is out of range of [0, 2^24]",
                            NO_SITES,
                            args->Name,
                            __FILE__,
                            __LINE__);
            return false;
        }


        if (args->WordSize < 1 || args->WordSize > 128)
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "This waveform wordSize is out of range of [1, 128]",
                            NO_SITES,
                            args->Name,
                            __FILE__,
                            __LINE__);
            return false;
        }

        refType = getDspRefType(args->SendRef);

        if (refType == UTL_PAT_REF_DSPSend)
        {
            if (!(args->WordCount > 0 && args->WordCount < DSP_MAX_WORD_COUNT))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "This waveform WordCount is out of range of [1, 2^24]",
                                NO_SITES,
                                args->Name,
                                __FILE__,
                                __LINE__);
                return false;
            }
        }

        if (refType == UTL_PAT_REF_RegSend)
        {
            if (!(args->WordCount > 0 && args->WordCount < RSP_MAX_WORD_COUNT))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "This waveform WordCount is out of range of [1, 1024]",
                                NO_SITES,
                                args->Name,
                                __FILE__,
                                __LINE__);
                return false;
            }
        }

        return true;
    }
};



/*******************************************************************************
DIGITAL_PR_DT_DS_SDATA Property

Task1: LoadSend(StringS Name, UnsignedM1D Data)
Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
Task3: LoadSend (StringS& Name, UnsignedM1D& DataM, UnsignedM& Offset, UnsignedM& WordCount, UnsignedM& Ratio)
*******************************************************************************/
class TYPE_GX_DS_SDATA: public UTL_PROPERTY_STRUCT
{
public:

    ////////////////////////////////////////////////////////////////////////////
    TYPE_GX_DS_SDATA() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DS_SDATA, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ      |
                                                                                UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};


////////////////////////////////////////////////////////////////////////////////
void TYPE_GX_DS_SDATA::Write(const UTL_GENERIC_STRUCT& value)
{
    bool result;
    UTL_DigitalSDataStruct* args = (UTL_DigitalSDataStruct *) &value;

    switch (args->Task)
    {
        // LoadSend(StringS Name, UnsignedM1D Data)
        case UTL_DigitalSDataStruct::SData_NoOffSet:
            result = GX_DSPSendMgr::getInstance()->loadSend(args->Name, args->Data);
            break;

        // LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
        case UTL_DigitalSDataStruct::SData_WOffSet:
            result = GX_DSPSendMgr::getInstance()->loadSend(args->Name, args->Data, args->Offset, args->WordCount);
            break;
    }

    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(args->Name);
    if (waveform)
    {
        waveform->SetIsLoaded(result);
    }
}

////////////////////////////////////////////////////////////////////////////////
bool TYPE_GX_DS_SDATA::Validate(const UTL_GENERIC_STRUCT& value) const  //
{
    UTL_DigitalSDataStruct* args = (UTL_DigitalSDataStruct *) &value;

    switch (args->Task)
    {
        // LoadSend(const StringS& Name, const UnsignedM1D& DataM)
        case UTL_DigitalSDataStruct::SData_NoOffSet:
            break;

            // LoadSend (const StringS& Name, const UnsignedM1D& DataM, const UnsignedM& Offset, const UnsignedM& WordCount)
        case UTL_DigitalSDataStruct::SData_WOffSet:
            break;

            //LoadSend (const StringS& Name, const UnsignedM1D& DataM, const UnsignedM& Offset, const UnsignedM& WordCount, const UnsignedM& Ratio)
        case UTL_DigitalSDataStruct::SData_Ratio:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "\"LoadSend\" with Ratio  is not supported on GX instruments.",
                            NO_SITES,
                            args->Name,
                            __FILE__,
                            __LINE__);
            return false;

        default:
            {
            stringstream s;
            s << "Unsupported LoadSend (task =" << IntS(args->Task) << ") API on GX instruments.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            return false;
    }
    return true;
}

/*******************************************************************************
 DIGITAL_PR_DT_DS_START Property

 Task1: StartSend(StringS1D Names)
 Task2: StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)
 ******************************************************************************/
class TYPE_GX_DS_START: public UTL_PROPERTY_STRUCT
{
public:

    ////////////////////////////////////////////////////////////////////////////
    TYPE_GX_DS_START() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DS_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

////////////////////////////////////////////////////////////////////////////////
void TYPE_GX_DS_START::Read(UTL_GENERIC_STRUCT& value)
{
    UTL_Digital_DT_SStartStruct* args = (UTL_Digital_DT_SStartStruct *)&value;
    UTL_DigitalSStartStruct* parent = (UTL_DigitalSStartStruct *) &(args->Parent);
    parent->Result = true; // support starting register send while pattern is running
}

////////////////////////////////////////////////////////////////////////////////
void TYPE_GX_DS_START::Write(const UTL_GENERIC_STRUCT& value)
{
    //UTL_DigitalSStartStruct* args = (UTL_DigitalSStartStruct *) &value;
    UTL_Digital_DT_SStartStruct* args = (UTL_Digital_DT_SStartStruct *)&value;
    vector<StringS> names;
    vector<uint32_t> selectNums;

    uint32_t numSends = args->SendList.size();

    for (uint32_t i = 0; i < numSends; i++)
    {
        names.push_back(args->SendList[i].Name);
        selectNums.push_back(args->SendList[i].SelectNum);
    }

    if (names.size() <= 128)
    {
        GX_DSPSendMgr::getInstance()->startSend(names, selectNums);
    }
    else
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "\"StartSend\" with number of sends greater than 128.",
                        NO_SITES,
                        args->Parent.Names,
                        __FILE__,
                        __LINE__);
    }
}

////////////////////////////////////////////////////////////////////////////////
bool TYPE_GX_DS_START::Validate(const UTL_GENERIC_STRUCT& value) const  //
{
    UTL_Digital_DT_SStartStruct* args = (UTL_Digital_DT_SStartStruct *) &value;

    switch (args->Parent.Task)
    {
        ////////////////////////////////////////////////////////////////////////
        // StartSend(StringS1D Names);
        case UTL_DigitalSStartStruct::SStart_NoSwitchMode:
            break;

        case UTL_DigitalSStartStruct::SStart_WSwitchMode:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "\"StartSend\" with SwitchMode is not supported on GX instruments.",
                            NO_SITES,
                            args->Parent.Names,
                            __FILE__,
                            __LINE__);
            return false;

        ////////////////////////////////////////////////////////////////////////
        default:  //
        {
            stringstream s;
            s << "Unsupported API (TMU_PR_CONNECT_SETUP task =" << IntS(args->Parent.Task) << ") on GX instruments.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
            return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////

void GX_DIGITAL_DRIVER::InitializeDSPSend()
{
    // RegisterProperty calls for DSP Send
    RegisterProperty(new TYPE_GX_DS_PSEND());   // DIGITAL_PR_DT_DS_PSEND
    RegisterProperty(new TYPE_GX_DS_SSEND());   // DIGITAL_PR_DT_DS_SSEND
    RegisterProperty(new TYPE_GX_DS_SDATA());   // DIGITAL_PR_DT_DS_SDATA
    RegisterProperty(new TYPE_GX_DS_START());   // DIGITAL_PR_DT_DS_START
}


