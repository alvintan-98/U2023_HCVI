/*****************************************************************************\*
 xs_digital_dsp_send.cpp

 This file implements Property classes for DSP Send

 (1) XS_DS_PSEND  handles property DIGITAL_PR_DS_PSEND; methods are write and validate
 Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
 Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
 Task3: void ClearSend(StringS name)
 Task4: void ClearAllSends()

 (2) XS_DS_SSEND  handles property DIGITAL_PR_DS_SSEND; method is write,
 arguments  are validated by global_driver
 Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount,
 UnsignedS WordSize, WordOrientationS WordOrientation)
 Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef,
 UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)


 (3) XS_DS_SDATA  handles property DIGITAL_PR_DS_SDATA; methods are write and validate
 Task1: LoadSend(StringS Name, UnsignedM1D Data)
 Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
 Task3: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount, UnsignedM Ratio)

 (4) XS_DS_START  handles property DIGITAL_PR_DS_START; methods are write and validate
 Task1: StartSend(StringS1D Names)
 Task2: StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)

 *******************************************************************************/

#include <dev/UTLDigitalSupport.h>

#include "xs_digital.h"                 // XS_DIGITAL_DRIVER
#include "XS_DSPSend.h"

using namespace std;
using namespace UTL;

#define LOCAL static

#define INCLUDE_DEBUG_CODE false

#if INCLUDE_DEBUG_CODE == true
// DEBUG
////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__).c_str()
#define FUNCTION_NAME if (0) cout<<__FILE__ << ":" << __LINE__ <<":info: " <<  __CLASS_NAME__ << ":"<< __FUNCTION__ << endl
#define CASE_NAME(name) if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: " << __CLASS_NAME__ << ":"<< __FUNCTION__<<"   ( " <<name<<" )" << endl
#define COMMENTED(msg) if (1) cout<<__FILE__ << ":" << __LINE__ <<":error: " <<  __CLASS_NAME__ << "::"<< __FUNCTION__ << " commented ( "<< msg <<")" << endl
#else
#define FUNCTION_NAME
#define CASE_NAME(name)
#define COMMENTED(msg)
#endif


////////////////////////////////////////////////////////////////////////////////
#define dout if(0) cout
#define derr if(1) cout<<__FILE__ << ":" << __LINE__ <<":error: "
#define cinfo  if (0) cout<<__FILE__ << ":" << __LINE__ <<":warning: "

/*******************************************************************************
 DIGITAL_PR_DS_PSEND Property

 Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
 Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
 Task3: void ClearSend(StringS name)
 Task4: void ClearAllSends()
 ******************************************************************************/
class XS_DS_PSEND: public UTL_PROPERTY_STRUCT
{
public:
    XS_DS_PSEND() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DS_PSEND,

            (UTL_PROPERTY_DESCRIPTION) (0
                                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                                        | UTL_PROPERTY_WITHOUT_READ
                                        | UTL_PROPERTY_WITHOUT_CACHE
                                ))

    {
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

////////////////////////////////////////////////////////////////////////////////
void XS_DS_PSEND::Write(const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalPSendStruct* pValue = (UTL_DigitalPSendStruct *) &value;

    XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();

    switch (pValue->Task)
    {
        case UTL_DigitalPSendStruct::PSend_NoRef:     // task 1, without SendRef defined
        case UTL_DigitalPSendStruct::PSend_WRef:      // task 2, with SendRef defined
        {
            sendMgr->addDSPSend(DIGITAL_SEND_PARALLEL,
                                pValue->Pins,
                                pValue->Name,
                                pValue->SendRef,
                                pValue->GroupName,
                                pValue->WordCount,
                                pValue->Pins.GetNumPins(), // dummy WordSize. Doesn't apply to parallel send
                                WORD_LSB_FIRST             // Orient. Doesn't apply to parallel send
                                );
        }
        break;

        case UTL_DigitalPSendStruct::PSend_Clear:     // task 3, ClearSend
        {
            sendMgr->clearDSPSendMap(pValue->Name);
        }
        break;

        case UTL_DigitalPSendStruct::PSend_ClearAll:  // task 4, ClearAllSends
        {
            sendMgr->clearDSPSendMap();
        }
        break;
    }
}

////////////////////////////////////////////////////////////////////////////////
bool XS_DS_PSEND::Validate(const UTL_GENERIC_STRUCT& value) const  //
{
    FUNCTION_NAME;
    bool result = true;

    UTL_DigitalPSendStruct* pValue = (UTL_DigitalPSendStruct *) &value;

    switch (pValue->Task)
    {
        case UTL_DigitalPSendStruct::PSend_NoRef:     // task 1, without SendRef defined
        case UTL_DigitalPSendStruct::PSend_WRef:      // task 2, with SendRef defined
            // All checks are done in generic driver
        break;

        case UTL_DigitalPSendStruct::PSend_ClearAll:  // task 4, ClearAllSends
        break;

        case UTL_DigitalPSendStruct::PSend_Clear:     // task 3, ClearSend
        {
            XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();
            XS_DSPSend * dspSend = sendMgr->findDSPSend(pValue->Name);
            if (dspSend == NULL)  // sanity check
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Attempt made to perform \"ClearSend\" with an invalid send name.",
                                NO_SITES,
                                pValue->Name,
                                __FILE__,
                                __LINE__);
                result = false;
            }
        }
        break;

        default:
            UTL_ReportError(UTL_ERR_INTERNAL, "SYSTEM ERROR: Attempt made to perform \"ParallelSend\" with invalid Task Number.");
            result = false;
        break;
    }

    return result;
}

/*******************************************************************************
 DIGITAL_PR_DS_SSEND Property

 Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation)
 Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
 *******************************************************************************/
class XS_DS_SSEND: public UTL_PROPERTY_STRUCT
{
public:
    XS_DS_SSEND() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DS_SSEND,

            (UTL_PROPERTY_DESCRIPTION) (0
                                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                                        | UTL_PROPERTY_WITHOUT_READ
                                        | UTL_PROPERTY_WITHOUT_CACHE
                                ))
    {
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

////////////////////////////////////////////////////////////////////////////////
void XS_DS_SSEND::Write(const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalSSendStruct* pValue = (UTL_DigitalSSendStruct *) &value;
    XS_DSPSendMgr::getInstance()->addDSPSend(DIGITAL_SEND_SERIAL,
                                             pValue->Pins,
                                             pValue->Name,
                                             pValue->SendRef,
                                             pValue->GroupName,
                                             pValue->WordCount,
                                             pValue->WordSize,
                                             pValue->Orient);
}

////////////////////////////////////////////////////////////////////////////////
bool XS_DS_SSEND::Validate(const UTL_GENERIC_STRUCT& value) const  //
{
    FUNCTION_NAME;
    bool result = true;

    UTL_DigitalSSendStruct* pValue = (UTL_DigitalSSendStruct *) &value;

    switch (pValue->Task)
    {
        case UTL_DigitalSSendStruct::SSend_NoRef:  // task 1, without SendRef defined
        case UTL_DigitalSSendStruct::SSend_WRef:   // task 2, with SendRef defined
            // All checks are done in generic driver
        break;

        default:
            UTL_ReportError(UTL_ERR_INTERNAL, "SYSTEM ERROR: Attempt made to perform \"SerialSend\" with invalid Task Number.");
            result = false;
        break;
    }
    return result;
}

/*******************************************************************************
 DIGITAL_PR_DS_SDATA Property

 Task1: LoadSend(StringS Name, UnsignedM1D Data)
 Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
 Task3: LoadSend (StringS& Name, UnsignedM1D& DataM, UnsignedM& Offset, UnsignedM& WordCount, UnsignedM& Ratio)
 *******************************************************************************/
class XS_DS_SDATA: public UTL_PROPERTY_STRUCT

{
public:
    XS_DS_SDATA() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DS_SDATA,

            (UTL_PROPERTY_DESCRIPTION) (0
                                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                                        | UTL_PROPERTY_WITHOUT_READ
                                        | UTL_PROPERTY_WITHOUT_CACHE
                                ))

    {
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

////////////////////////////////////////////////////////////////////////////////
void XS_DS_SDATA::Write(const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalSDataStruct* pValue = (UTL_DigitalSDataStruct *) &value;

    XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();
    XS_DSPSend * dspSend = sendMgr->findDSPSend(pValue->Name);

    UnsignedS offset(0), wordCount(0), ratio(1);

    switch (pValue->Task)
    {
        case UTL_DigitalSDataStruct::SData_NoOffSet:     // task 1
        {
            unsigned int num_of_words = pValue->Data.GetSize() / ((dspSend->getWordSize() + 31) / 32);
            wordCount = (num_of_words < dspSend->getMaxWordCount()) ? num_of_words : dspSend->getMaxWordCount();
        }
        break;

        case UTL_DigitalSDataStruct::SData_WOffSet:      // task 2
        {
            offset = pValue->Offset[*ActiveSites.Begin()];
            wordCount = pValue->WordCount[*ActiveSites.Begin()];
        }
        break;

        case UTL_DigitalSDataStruct::SData_Ratio:       // task 3
        {
            offset = pValue->Offset[*ActiveSites.Begin()];
            wordCount = pValue->WordCount[*ActiveSites.Begin()];
            ratio = pValue->Ratio[*ActiveSites.Begin()];
        }
        break;
    }

    if (dspSend->getRefType() == UTL_PAT_REF_DSPSend) {
  
        dspSend->loadDSPSend(pValue->Data, ratio);
    }
    else if (dspSend->getRefType() == UTL_PAT_REF_RegSend) {
    
        dspSend->loadRegSend(pValue->Data, offset, wordCount);
    }

    UTL_DIGITAL_SEND_WAVEFORM* waveform = UTL_DIGITAL_SEND_WAVEFORM_MANAGER::GetInstance()->FindDigitalSendWaveform(pValue->Name);

    if (waveform)
    {
        waveform->SetIsLoaded(true);
    }
}

////////////////////////////////////////////////////////////////////////////////
bool XS_DS_SDATA::Validate(const UTL_GENERIC_STRUCT& value) const //
{
    FUNCTION_NAME;

    UTL_DigitalSDataStruct* pValue = (UTL_DigitalSDataStruct *) &value;

    XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();
    XS_DSPSend * dspSend = sendMgr->findDSPSend(pValue->Name);
    UnsignedM offset(0), wordCount(0), ratio(0);

    if (dspSend == NULL)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Attempt made to perform \"LoadSend\" with an invalid send name.",
                        NO_SITES,
                        pValue->Name,
                        __FILE__,
                        __LINE__);
        return false;
    }

    if ((pValue->Data != UTL_VOID) && (pValue->Data.GetSize() <= 0))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "Attempt made to perform \"LoadSend\" with invalid data size.",
                        NO_SITES,
                        pValue->Name,
                        __FILE__,
                        __LINE__);
        return false;
    }

    if (dspSend->getRefType() == UTL_PAT_REF_DSPSend)  // DSPSend
    {
        switch (pValue->Task)
        {
            case UTL_DigitalSDataStruct::SData_NoOffSet:     // task 1
            break;

            case UTL_DigitalSDataStruct::SData_WOffSet:      // task 2
            {
                offset = pValue->Offset;
                wordCount = pValue->WordCount;
            }
            break;

            case UTL_DigitalSDataStruct::SData_Ratio:       // task 3
            {
                ratio = pValue->Ratio;
                if (ratio != ratio[*ActiveSites.Begin()])
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Persite value for Ratio is not supported.",
                                    NO_SITES,
                                    pValue->Name,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
                if (ratio < 1 || ratio > 65535)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Invalid Ratio! Must be 1 to 65535 inclusive.",
                                    NO_SITES,
                                    pValue->Name,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            break;

            default:
                UTL_ReportError(UTL_ERR_INTERNAL,
                                "SYSTEM ERROR: Attempt made to perform \"LoadSend\" with invalid Task Number.");
                return false;
        }

        if ((offset != UTL_VOID && offset != 0) || (wordCount != UTL_VOID && wordCount != 0))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "A value other than zero for \"Offset\" and \"WordCount\" is not supported for DSP reference of type \"SendRef\". Offset and WordCount are only supported on DSP reference of type \"RegSendRef\".",
                            NO_SITES,
                            pValue->Name,
                            __FILE__,
                            __LINE__);
            return false;
        }
    }
    else                                                 // RegSend
    {
        switch (pValue->Task)
        {
            case UTL_DigitalSDataStruct::SData_NoOffSet:     // task 1
            break;

            case UTL_DigitalSDataStruct::SData_WOffSet:      // task 2
            {
                offset = pValue->Offset;
                wordCount = pValue->WordCount;
                if (offset != offset[*ActiveSites.Begin()] || wordCount != wordCount[*ActiveSites.Begin()])
                {

                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Persite value for Offset and WordCount is not supported.",
                                    NO_SITES,
                                    pValue->Name,
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
            break;

            case UTL_DigitalSDataStruct::SData_Ratio:       // task 3
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Ratio does not apply to Register type of send memory.",
                                NO_SITES,
                                pValue->Name,
                                __FILE__,
                                __LINE__);
                return false;
            }
            break;

            default:
                UTL_ReportError(UTL_ERR_INTERNAL,
                                "SYSTEM ERROR: Attempt made to perform \"LoadSend\" with invalid Task Number.");
                return false;
        }
    }

    if (UTL_DRIVER_MANAGER::IsExtendedValidation())
        dspSend->checkLoadDataForSharedPins(pValue->Data); 

    return true;
}

/*******************************************************************************
 DIGITAL_PR_DS_START Property

 Task1: StartSend(StringS1D Names)
 Task2: StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)
 ******************************************************************************/
class XS_DS_START: public UTL_PROPERTY_STRUCT
{
public:
    XS_DS_START() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DS_START,

            (UTL_PROPERTY_DESCRIPTION) (0
                                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                                        | UTL_PROPERTY_WITHOUT_CACHE
                                ))
    {
    }

    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

////////////////////////////////////////////////////////////////////////////////
void XS_DS_START::Write(const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalSStartStruct* pValue = (UTL_DigitalSStartStruct *) &value;
    XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();

    switch (pValue->Task)
    {
        case UTL_DigitalSStartStruct::SStart_NoSwitchMode:   // task 1, without SwitchMode defined
        {

            sendMgr->startDSPSend(pValue->Names, UTL_VOID, UTL_VOID, DIGITAL_SEND_SWITCH_START);
        }
        break;

        case UTL_DigitalSStartStruct::SStart_WSwitchMode:    // task 2, with SwitchMode defined
        {
            sendMgr->startDSPSend(pValue->Names, (pValue->Offset == UTL_VOID) ? UTL_VOID : pValue->Offset[*ActiveSites.Begin()],
                                  (pValue->WordCount == UTL_VOID) ? UTL_VOID : pValue->WordCount[*ActiveSites.Begin()],
                                  pValue->Mode);

        }
        break;
    }
}

////////////////////////////////////////////////////////////////////////////////
bool XS_DS_START::Validate(const UTL_GENERIC_STRUCT& value) const //
{
    FUNCTION_NAME;

    UTL_DigitalSStartStruct* pValue = (UTL_DigitalSStartStruct *) &value;
    XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();

    switch (pValue->Task)
    {
        case UTL_DigitalSStartStruct::SStart_WSwitchMode:    // task 2, with SwitchMode defined
        {

            XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();
            for (int idx = 0; idx < pValue->Names.GetSize(); idx++)
            {
                XS_DSPSend * dspSend = sendMgr->findDSPSend(pValue->Names[idx]);
                if (dspSend == NULL)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Attempt made to perform \"StartSend\" with an invalid send name.",
                                    NO_SITES,
                                    pValue->Names[idx],
                                    __FILE__,
                                    __LINE__);
                    return false;
                }

                if (dspSend->getRefType() == UTL_PAT_REF_DSPSend)  // DSPSend
                {
                    if ((pValue->Offset != UTL_VOID && pValue->Offset != 0) || (pValue->WordCount != UTL_VOID && pValue->WordCount != 0))
                    {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "A value other than zero for \"Offset\" and \"WordCount\" is not supported for DSP reference of type \"SendRef\". Offset and WordCount are only supported on DSP reference of type \"RegSendRef\".",
                                        NO_SITES,
                                        UTL_VOID,
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
                else                                                // RegSend
                {
                    if ((pValue->Offset != UTL_VOID && (pValue->Names.GetSize() != pValue->Offset.GetSize())) ||
                            (pValue->WordCount != UTL_VOID && (pValue->Names.GetSize() != pValue->WordCount.GetSize())))
                    {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Names, Offset and WordCount should have same array size.",
                                        NO_SITES,
                                        UTL_VOID,
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }

                    if (pValue->Offset != UTL_VOID)
                    {
                        UnsignedM offset = pValue->Offset[idx];
                        if (offset != offset[*ActiveSites.Begin()])
                        {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Persite value for Offset is not supported.",
                                            NO_SITES,
                                            pValue->Names[idx],
                                            __FILE__,
                                            __LINE__);
                            return false;
                        }
                    }

                    if (pValue->WordCount != UTL_VOID)
                    {
                        UnsignedM wordCount = pValue->WordCount[idx];
                        if (wordCount != wordCount[*ActiveSites.Begin()])
                        {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                            "Persite value for WordCount is not supported.",
                                            NO_SITES,
                                            pValue->Names[idx],
                                            __FILE__,
                                            __LINE__);
                            return false;
                        }
                    }
                }
            }
        }
        break;

        case UTL_DigitalSStartStruct::SStart_NoSwitchMode:   // task 1, without SwitchMode defined
        {
            XS_DSPSendMgr *sendMgr = XS_DSPSendMgr::getInstance();
            for (int idx = 0; idx < pValue->Names.GetSize(); idx++)
            {
                XS_DSPSend * dspSend = sendMgr->findDSPSend(pValue->Names[idx]);
                if (dspSend == NULL)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Attempt made to perform \"StartSend\" with an invalid send name",
                                    NO_SITES,
                                    pValue->Names[idx],
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }
        }
        break;

        default:
            UTL_ReportError(UTL_ERR_INTERNAL,
                            "SYSTEM ERROR: Attempt made to perform \"StartSend\" with invalid Task Number.");
            return false;
    }

    return true;
}

void XS_DIGITAL_DRIVER::InitializeDspSend()
{
    FUNCTION_NAME;

    //------------------------------------
    // RegisterProperty calls for DSP Send
    //------------------------------------

    // Task1: void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount)
    // Task2: void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount)
    // Task3: void ClearSend(StringS name)
    // Task4: void ClearAllSends()
    RegisterProperty(new XS_DS_PSEND());

    // Task1: void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation)
    // Task2: void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
    RegisterProperty(new XS_DS_SSEND());

    // Task1: LoadSend(StringS Name, UnsignedM1D Data)
    // Task2: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount)
    // Task3: LoadSend(StringS Name, UnsignedM1D Data, UnsignedM Offset, UnsignedM WordCount, UnsignedM Ratio, StringS WECell)
    RegisterProperty(new XS_DS_SDATA());

    // Task1: viod StartSend(StringS1D Names)
    // Task2: viod StartSend(StringS1D Names, UnsignedM1D Offset, UnsignedM1D WordCount, DigitalSendSwitchModeS SwitchMode)
    RegisterProperty(new XS_DS_START());
}

