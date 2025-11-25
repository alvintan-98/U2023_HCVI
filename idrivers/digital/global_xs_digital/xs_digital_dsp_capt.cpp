/*
  This file implements following DSP Capture Property Handlers

 (1) DIGITAL_PR_DC_PCAPT:

     void DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords);
     void DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords);

     void ClearCapt(StringS name);
     void ClearAllCapts();

 (2) DIGITAL_PR_DC_SCAPT:

     void DefineSerialCapt(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation);
     void DefineSerialCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation);

 (3) DIGITAL_PR_DC_START:
     void UTL_DIGITAL::StartCapt(StringS1D Names);

     unsupported (returns error):
         void StartCapt(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)

 (4) DIGITAL_PR_DC_RCAPT:
     void UTL_DIGITAL::ReadCapture (const StringS& Name, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue);

 (5) DIGITAL_PR_DC_WORDC:
      void UTL_DIGITAL::ReadCaptureWordCount (const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue);

 (6) DIGITAL_PR_DC_WAIT:
     BoolM UTL_DIGITAL::WaitForCapture (const StringS& Name);
*/
// ***************************************************************************** 

#include <dev/UTLDigitalSupport.h>

#include "xs_digital.h"   //XS_DIGITAL_DRIVER
#include "XS_DSPCapt.h"

#include <iostream>

using namespace std;
using namespace UTL;

#define LOCAL static
#define GLOBAL 1
#define TYPE   2
#define DRIVER_TYPE GLOBAL


////////////////////////////////////////////////////////////////////////////////
LOCAL UTL_PROPERTY_MANAGER *pMan = NULL;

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

////////////////////////////////////////////////////////////////////////////////
// XS_DC_PCAPT Property
//
// void DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords)
// void DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords)
// void ClearCapt(StringS name)
// void ClearAllCapts()
////////////////////////////////////////////////////////////////////////////////

class XS_DC_PCAPT: public UTL_PROPERTY_STRUCT
{
public:
    XS_DC_PCAPT() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DC_PCAPT,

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
void XS_DC_PCAPT::Write(const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalPCaptStruct* pValue = (UTL_DigitalPCaptStruct *) &value;

    XS_DSPCaptMgr *captMgr = XS_DSPCaptMgr::getInstance();

    switch (pValue->Task)
    {
        case UTL_DigitalPCaptStruct::PCapture_NoRef:     // task 1, without CaptRef defined
        case UTL_DigitalPCaptStruct::PCapture_WRef:      // task 2, with CaptRef defined

            captMgr->addDSPCapt(DIGITAL_CAPTURE_PARALLEL,
                                pValue->Pins,
                                pValue->Name,
                                pValue->CaptureRef,
                                pValue->MaxWords,
                                8, // WordSize. Doesn't apply to parallel capture
                                WORD_MSB_FIRST // Orient. Doesn't apply to parallel capture
                                );
            break;
        case UTL_DigitalPCaptStruct::PCapture_Clear:     // task 3, ClearCapt
            captMgr->clearDSPCaptureMap(pValue->Name);
            break;

        case UTL_DigitalPCaptStruct::PCapture_ClearAll:  // task 4, ClearAllCapts
            captMgr->clearDSPCaptureMap();
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
bool XS_DC_PCAPT::Validate(const UTL_GENERIC_STRUCT& value) const  //
{
    FUNCTION_NAME;

    UTL_DigitalPCaptStruct* pValue = (UTL_DigitalPCaptStruct *) &value;
    switch (pValue->Task)
    {
        case UTL_DigitalPCaptStruct::PCapture_NoRef:      // task 1, without CaptRef defined
        case UTL_DigitalPCaptStruct::PCapture_WRef:       // task 2, with CaptRef defined
            // All checks are done in generic driver
            break;

        case UTL_DigitalPCaptStruct::PCapture_ClearAll:   // task 4, ClearAllCapts
            break;

        case UTL_DigitalPCaptStruct::PCapture_Clear:      // task 3, ClearCapt
        {
            XS_DSPCaptMgr *captMgr = XS_DSPCaptMgr::getInstance();
            const XS_DSPCapt * dspCapt = captMgr->findDSPCapt(pValue->Name);
            if (dspCapt == NULL)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Attempt made to perform \"ClearCapture\" with an invalid capture name.",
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
                            "SYSTEM ERROR: Attempt made to perform \"Parallel Capture\" with an invalid Task Number.");
            return false;
    }

    return true;
}

////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DC_SCAPT Property
//
// void DefineSerialCapt(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
// void DefineSerialCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
////////////////////////////////////////////////////////////////////////////////
class XS_DC_SCAPT: public UTL_PROPERTY_STRUCT
{
public:
    XS_DC_SCAPT() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DC_SCAPT,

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
void XS_DC_SCAPT::Write(const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalSCaptStruct* pValue = (UTL_DigitalSCaptStruct *) &value;

    XS_DSPCaptMgr *captMgr = XS_DSPCaptMgr::getInstance();

    captMgr->addDSPCapt(DIGITAL_CAPTURE_SERIAL,
                        pValue->Pins,
                        pValue->Name,
                        pValue->CaptureRef,
                        pValue->MaxWords,
                        pValue->WordSize,
                        pValue->Orient);
}

////////////////////////////////////////////////////////////////////////////////
bool XS_DC_SCAPT::Validate(const UTL_GENERIC_STRUCT& value) const //
{
    FUNCTION_NAME;

    UTL_DigitalSCaptStruct* pValue = (UTL_DigitalSCaptStruct *) &value;

    switch (pValue->Task)
    {
        case UTL_DigitalSCaptStruct::SCapture_NoRef:      // task 1, without CaptRef defined
        case UTL_DigitalSCaptStruct::SCapture_WRef:       // task 2, with CaptRef defined
            // All checks are done in generic driver
            break;

        default:
            UTL_ReportError(UTL_ERR_INTERNAL,
                            "SYSTEM ERROR: Attempt made to perform \"DefineSerialCapture\" with an invalid Task Number.");
            return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_START Property
//
// void StartCapt(StringS1D Names)
// void StartCapt(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)
////////////////////////////////////////////////////////////////////////////////

class XS_DC_START: public UTL_PROPERTY_STRUCT
{
public:
    XS_DC_START() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DC_START,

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
void XS_DC_START::Write(const UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalCStartStruct* pValue = (UTL_DigitalCStartStruct *) &value;
    XS_DSPCaptMgr *captMgr = XS_DSPCaptMgr::getInstance();
    switch (pValue->Task)
    {
        case UTL_DigitalCStartStruct::CStart_NoOffset:     // task 1, without Offset defined

            captMgr->startDSPCapture(pValue->Names, UTL_VOID, UTL_VOID);
            break;

        case UTL_DigitalCStartStruct::CStart_WOffset:      // task 2, with Offset defined
            // Kui: Need to issue error if different sites have different offset or wordCount value
            captMgr->startDSPCapture(pValue->Names, (pValue->Offset == UTL_VOID) ? UTL_VOID : pValue->Offset[*ActiveSites.Begin()],
                                     (pValue->MaxWords == UTL_VOID) ? UTL_VOID : pValue->MaxWords);
            break;
    }
}

////////////////////////////////////////////////////////////////////////////////
bool XS_DC_START::Validate(const UTL_GENERIC_STRUCT& value) const //
{
    FUNCTION_NAME;
    UTL_DigitalCStartStruct* pValue = (UTL_DigitalCStartStruct *) &value;

    switch (pValue->Task)
    {
        case UTL_DigitalCStartStruct::CStart_NoOffset:     // task 1, without Offset defined
        case UTL_DigitalCStartStruct::CStart_WOffset:      // task 2, with Offset defined
        {
            XS_DSPCaptMgr *captMgr = XS_DSPCaptMgr::getInstance();

            for (int i = 0; i < pValue->Names.GetSize(); i++)
            {
                const XS_DSPCapt * dspCapt = captMgr->findDSPCapt(pValue->Names[i]);
                if (dspCapt == NULL)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "Attempt made to perform \"StartCapture\" with an invalid capture name.",
                                    NO_SITES,
                                    pValue->Names[i],
                                    __FILE__,
                                    __LINE__);
                    return false;
                }
            }

            if (pValue->Names.GetSize() > 1)
            {
                // make sure that no two captures are on the same board
                typedef std::map<int, const XS_DSPCapt *> SlotCaptMap;
                SlotCaptMap slotCaptMap;

                for (int i = 0; i < pValue->Names.GetSize(); i++)
                {
                    const XS_DSPCapt * dspCapt = captMgr->findDSPCapt(pValue->Names[i]);

                    const utl_IPinML ip1 = UTL_GetInternalPinML(dspCapt->getPins());
                    utl_IPinMLIter ipi1 = ip1.Begin();
                    for (; !ipi1.End(); ipi1++)
                    {
                        int slot = (*ipi1).GetBoardSlot();
                        SlotCaptMap::iterator itr = slotCaptMap.find(slot);
                        if (itr == slotCaptMap.end())
                        {
                            slotCaptMap[slot] = dspCapt;
                        }
                        else
                        {
                            const XS_DSPCapt *currentCapt = itr->second;
                            if (dspCapt != currentCapt)
                            {
                                std::stringstream msg;
                                msg << "Pin \"" << dspCapt->getName() << "\" in capture \"" << pValue->Names[i]
                                    << "\" shares the same pin card with pin \"" << currentCapt->getPins()
                                    << "\" in capture \"" << currentCapt->getName()
                                    << "\". Two captures on the same pin card cannot be started together.";
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                                msg.str().c_str(),
                                                NO_SITES,
                                                UTL_VOID,
                                                __FILE__,
                                                __LINE__);
                                return false;
                            }
                        }
                    }
                }
            }

            if (pValue->Task == UTL_DigitalCStartStruct::CStart_NoOffset) break;

            if ((pValue->Offset != UTL_VOID && (pValue->Names.GetSize() != pValue->Offset.GetSize())) ||
                    (pValue->MaxWords != UTL_VOID && (pValue->Names.GetSize() != pValue->MaxWords.GetSize())))
            {

                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "Names, Offset and MaxWords should have same array size.",
                                NO_SITES,
                                UTL_VOID,
                                __FILE__,
                                __LINE__);
                return false;
            }

            for (int i = 0; i < pValue->Names.GetSize(); i++)
            {
                if (pValue->Offset != UTL_VOID)
                {
                    UnsignedM offset = pValue->Offset[i];
                    if (offset != offset[*ActiveSites.Begin()])
                    {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                        "Persite value for Offset is not supported.",
                                        NO_SITES,
                                        pValue->Names[i],
                                        __FILE__,
                                        __LINE__);
                        return false;
                    }
                }
            }
        }
            break;

            ////////////////////////////////////////////////////////////////////
        default:
            UTL_ReportError(UTL_ERR_INTERNAL,
                            "SYSTEM ERROR: Attempt made to perform \"StartCapture\" with an invalid Task Number.");
            return false;
    }
    return true;
}

////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DC_RCAPT Property
//
// void UTL_DIGITAL::ReadCapture (const StringS& Name, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue)
// void UTL_DIGITAL::ReadCapture (const StringS& Name, const UnsignedM& Offset, const UnsignedS& WordCount, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue)
////////////////////////////////////////////////////////////////////////////////

#if 1

class XS_DC_RCAPT: public UTL_PROPERTY_STRUCT
{
public:
    XS_DC_RCAPT() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DC_RCAPT,

            (UTL_PROPERTY_DESCRIPTION) (0
                                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                                        | UTL_PROPERTY_WITHOUT_WRITE
                                        | UTL_PROPERTY_WITHOUT_VALIDATE
                                        | UTL_PROPERTY_WITHOUT_CACHE
                                ))
    {
    }

    void Read(UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
void XS_DC_RCAPT::Read(UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalCReadStruct* args = (UTL_DigitalCReadStruct *) &value;

    if (args->Offset != UTL_VOID)
    {
        SiteIter it = ActiveSites.Begin();

        SITE site = it.GetValue();
        uint32_t ref = args->Offset[site];

        for (++it; !it.End(); ++it)
        {
            SITE site = it.GetValue();
            if (ref != args->Offset[site])
            {

                UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                "\"ReadCapture\" with Offset, which is not the same for all sites is not supported on XS instruments.",
                                NO_SITES,
                                args->Name,
                                __FILE__,
                                __LINE__);
                return;

            }
        }
    }

    XS_DSPCaptMgr *captMgr = XS_DSPCaptMgr::getInstance();
    XS_DSPCapt * dspCapt = captMgr->findDSPCapt(args->Name);

    if (dspCapt != NULL)
    {
        // QQQ
        UnsignedS Offset = args->Offset == UTL_VOID ? (UnsignedS) 0 : args->Offset[*ActiveSites.Begin()];
        UnsignedS WordCount = args->WordCount == UTL_VOID ? (UnsignedS) dspCapt->getMaxWordCount() : args->WordCount;
        UnsignedM1D& Data = args->Data;

        dspCapt->readDSPCapture(Data, Offset, WordCount);
    }
}

#endif



////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_WORDC Property
//
//void UTL_DIGITAL::ReadCaptureWordCount (const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue)
////////////////////////////////////////////////////////////////////////////////

#if 1
class XS_DC_WORDC: public UTL_PROPERTY_STRUCT
{
public:
    XS_DC_WORDC() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DC_WORDC,

            (UTL_PROPERTY_DESCRIPTION) (0
                                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                                        | UTL_PROPERTY_WITHOUT_WRITE
                                        | UTL_PROPERTY_WITHOUT_VALIDATE
                                        | UTL_PROPERTY_WITHOUT_CACHE
                                ))
    {
    }
    void Read(UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
void XS_DC_WORDC::Read(UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalCWordCountStruct* args = (UTL_DigitalCWordCountStruct *) &value;

    XS_DSPCaptMgr *captMgr = XS_DSPCaptMgr::getInstance();
    XS_DSPCapt * dspCapt = captMgr->findDSPCapt(args->Name);

    if (dspCapt != NULL)
    {
        dspCapt->readDSPCaptureCount(args->WordCount);
    }
}

#endif

////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_WAIT Property
//
//BoolM UTL_DIGITAL::WaitForCapture (const StringS& Name)
////////////////////////////////////////////////////////////////////////////////

class XS_DC_WAIT: public UTL_PROPERTY_STRUCT
{
public:
    XS_DC_WAIT() :
            UTL_PROPERTY_STRUCT(DIGITAL_PR_DC_WAIT,

            (UTL_PROPERTY_DESCRIPTION) (0
                                        | UTL_PROPERTY_WITHOUT_GLOBAL_SS
                                        | UTL_PROPERTY_WITHOUT_WRITE
                                        | UTL_PROPERTY_WITHOUT_VALIDATE
                                        | UTL_PROPERTY_WITHOUT_CACHE
                                ))

    {
    }
    void Read(UTL_GENERIC_STRUCT& value);
};

////////////////////////////////////////////////////////////////////////////////
void XS_DC_WAIT::Read(UTL_GENERIC_STRUCT& value)
{
    FUNCTION_NAME;

    UTL_DigitalCWaitStruct* args = (UTL_DigitalCWaitStruct *) &value;

    FloatS timeout(double(0.0));
    pMan->GetProperty(DIGITAL_PR_TIMEOUT, timeout);

    XS_DSPCaptMgr *captMgr = XS_DSPCaptMgr::getInstance();
    XS_DSPCapt * dspCapt = captMgr->findDSPCapt(args->Name);

    if (dspCapt != NULL)
    {
        dspCapt->waitForDSPCapture(timeout, args->TimeOut);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Create and Register property handler objects
// XS_DC_PCAPT handles DIGITAL_PR_DT_DC_PCAPT Property
// XS_DC_SCAPT handles DIGITAL_PR_DT_DC_SCAPT Property
// XS_DC_START handles DIGITAL_PR_DT_DC_START Property
// XS_DC_RCAPT handles DIGITAL_PR_DC_RCAPT Property
// XS_DC_WORDC handles DIGITAL_PR_DT_DC_WORDC Property
// XS_DC_WAIT  handles DIGITAL_PR_DT_DC_WAIT  Property
////////////////////////////////////////////////////////////////////////////////
void XS_DIGITAL_DRIVER::InitializeDspCapt()
{
    FUNCTION_NAME;

    pMan = GetPropertyManager();

    RegisterProperty(new XS_DC_PCAPT());
    RegisterProperty(new XS_DC_SCAPT());
    RegisterProperty(new XS_DC_START());
    RegisterProperty(new XS_DC_RCAPT());
    RegisterProperty(new XS_DC_WORDC());
    RegisterProperty(new XS_DC_WAIT());
}

