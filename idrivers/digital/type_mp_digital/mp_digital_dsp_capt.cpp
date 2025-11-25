/*
  This file implements following DSP Capture Property Handlers

 (1) DIGITAL_PR_DT_DC_PCAPT:

     void DefineParallelCapture(PinML Pins, StringS Name, UnsignedS MaxWords);
     void DefineParallelCapture(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords);

     void ClearCapture(StringS name);
     void ClearAllCaptures();

 (2) DIGITAL_PR_DT_DC_SCAPT:

     unsupported (returns error)
       void DefineSerialCapture(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation);
       void DefineSerialCapture(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation);

 (3) DIGITAL_PR_DT_DC_START:
     void UTL_DIGITAL::StartCapture(StringS1D Names);

     unsupported (returns error):
         void StartCapture(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)

 (4) DIGITAL_PR_DT_DC_RCAPT:
     void UTL_DIGITAL::ReadCapture(const StringS& Name, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue);

 (5) DIGITAL_PR_DT_DC_WORDC:
      void UTL_DIGITAL::ReadCaptureWordCount(const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue);

 (6) DIGITAL_PR_DT_DC_WAIT:
     BoolM UTL_DIGITAL::WaitForCapture(const StringS& Name);

It implements following DSP Send Property Handlers:

 (1) DIGITAL_PR_DT_DC_PCAPT:

     unsupported (returns error)
       void DefineParallelSend(PinML Pins, StringS Name, UnsignedS WordCount);
       void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount);
       void DefineParallelSend(PinML Pins, StringS Name, StringS SendRef, StringS GroupName, UnsignedS WordCount)

 (2) DIGITAL_PR_DT_DC_SCAPT:

     unsupported (returns error)
       void DefineSerialSend(PinML Pins, StringS Name, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation);
       void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation);
       void DefineSerialSend(PinML Pins, StringS Name, StringS SendRef, StringS GroupName, UnsignedS WordCount, UnsignedS WordSize, WordOrientationS WordOrientation)

*/

#include "mp_digital.h"
#include "burst_section_data.h"
#include "support_lib/mp_digital/dsp_capture_support/MP_DSPCAPT_CaptMgr.h"
#include "dev/UTLPatternSupport.h" // for UTLPatternSupport

using namespace UTL;

namespace
{
    UTL_PROPERTY_MANAGER *pMan = NULL;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_PCAPT Property
//
// void DefineParallelCapture(PinML Pins, StringS Name, UnsignedS MaxWords)
// void DefineParallelCapture(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords)
// void ClearCapture(StringS name)
// void ClearAllCaptures()
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MP_DC_PCAPT: public UTL_PROPERTY_STRUCT
{

public:

    MP_DC_PCAPT() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_PCAPT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ      |
                                                                                UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const UTL_GENERIC_STRUCT & value)
    {
        UTL_DigitalPCaptStruct* args = (UTL_DigitalPCaptStruct*) &value;
        MP_DSPCAPT::CaptMgr * const mgr = MP_DSPCAPT::GetInstance();

        switch (args->Task)
        {

            case UTL_DigitalPCaptStruct::PCapture_NoRef: // DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords);
            case UTL_DigitalPCaptStruct::PCapture_WRef:  // DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords);
            	mgr->AddCapture(args->Name, args->Pins, args->MaxWords);
                break;


            case UTL_DigitalPCaptStruct::PCapture_Clear:   // void ClearCapt(StringS name)
                mgr->RemoveCapture(args->Name);
            break;


            case UTL_DigitalPCaptStruct::PCapture_ClearAll: // void ClearAllCapts()
                mgr->RemoveAllCaptures();
            break;
        }

    }

    ////////////////////////////////////////////////////////////////////////////
    bool Validate(const UTL_GENERIC_STRUCT& value) const
    {
        UTL_DigitalPCaptStruct* args = (UTL_DigitalPCaptStruct *) &value;

        if (args->Task == UTL_DigitalPCaptStruct::PCapture_ClearAll || args->Task == UTL_DigitalPCaptStruct::PCapture_Clear)
        {
            return true;
        }

        PinML refPins;
        UTL_ReferenceType refType = UTL_PAT_REF_Invalid;

        try
        {
            refType = UTLPatternSupport::GetPinReferenceInfo(args->CaptureRef, refPins);
        }
        catch (...)
        {
        }

        if (refType != UTL_PAT_REF_Capture)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "CaptureRef is not valid",
                            NO_SITES,
                            args->Name,
                            __FILE__,
                            __LINE__);
            return false;
        }

        if ((args->Pins.GetNumPins() < 1) || (args->Pins.GetNumPins() > 128))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "The number of pins is out of range of [1, 128]",
                            NO_SITES,
                            args->Name,
                            __FILE__,
                            __LINE__);
            return false;
        }

        return true;
    }
};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_START Property
//
// void StartCapture(StringS1D Names)
// void StartCapture(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MP_DC_START: public UTL_PROPERTY_STRUCT
{

public:
    ////////////////////////////////////////////////////////////////////////////
    MP_DC_START() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }
    ////////////////////////////////////////////////////////////////////////////
    void Read(UTL_GENERIC_STRUCT& value)
    {
	UTL_Digital_DT_CStartStruct* args = (UTL_Digital_DT_CStartStruct *)&value;
	UTL_DigitalCStartStruct* parent = (UTL_DigitalCStartStruct *)&(args->Parent);
	parent->Result = true; // support starting captures while pattern is running
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const UTL_GENERIC_STRUCT & value)
    {
        UTL_Digital_DT_CStartStruct* args = (UTL_Digital_DT_CStartStruct *) &value;
        MP_DSPCAPT::GetInstance()->StartCapture(args->CaptureList);
    }

    ////////////////////////////////////////////////////////////////////////////
    bool Validate(const UTL_GENERIC_STRUCT& value) const
                  {
        UTL_Digital_DT_CStartStruct* args = (UTL_Digital_DT_CStartStruct *) &value;

        std::map<int /*sliceIdx*/, UTL_DIGITAL_CAPTURE_WAVEFORM* /*waveform*/ > firstWaveform;

        for (std::vector<StringS>::const_iterator it = args->CaptureList.begin(); it != args->CaptureList.end(); it++)
        {
            UTL_DIGITAL_CAPTURE_WAVEFORM* waveform = UTL_DIGITAL_CAPTURE_WAVEFORM_MANAGER::GetInstance()->FindDigitalCaptureWaveform(*it, false);
            if (waveform)
            {
                int sliceIdx = waveform->GetSliceIdx();

                if (firstWaveform[sliceIdx] == 0) firstWaveform[sliceIdx] = waveform;

                if (firstWaveform[sliceIdx]->GetDigitalCaptureType() != waveform->GetDigitalCaptureType())
                {
                    std::stringstream msg;

                    msg << "Attempt made to perform \"StartCapture\" on a capture1, " << waveform->GetName()
                        << ", whose Type(serial/parallel) \"" << waveform->GetDigitalCaptureType()
                        << "\" is not the same as the Type \"" << firstWaveform[sliceIdx]->GetDigitalCaptureType()
                        << "\" of the capture, " << firstWaveform[sliceIdx]->GetName() << ", that has already been started.";

                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }

                if (firstWaveform[sliceIdx]->GetWordCount() != waveform->GetWordCount())
                {
                    std::stringstream msg;

                    msg << "Attempt made to perform \"StartCapture\" on a capture, "  << waveform->GetName()
                        << ", whose WordCount \""  << waveform->GetWordCount()
                        << "\" is not the same as the WordCount \""  << firstWaveform[sliceIdx]->GetWordCount()
                        << "\" of the capture, " << firstWaveform[sliceIdx]->GetName()<< ", that has already been started.";

                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return false;
                }

                if (waveform->GetDigitalCaptureType() == DIGITAL_CAPTURE_SERIAL)
                {
                    if (waveform->GetWordSize() != firstWaveform[sliceIdx]->GetWordSize())
                    {
                        std::stringstream msg;

                        msg << "Attempt made to perform \"StartCapture\" on a capture, " << waveform->GetName()
                            << ", whose WordSize \"" << waveform->GetWordSize()
                            << "\" is not the same as the WordSize\"" << firstWaveform[sliceIdx]->GetWordSize()
                            << "\" of the capture, " <<  firstWaveform[sliceIdx]->GetName() << ", that has already been started.";

                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                    if (waveform->GetOrientation() != firstWaveform[sliceIdx]->GetOrientation())
                    {
                        std::stringstream msg;

                        msg << "Attempt made to perform \"StartCapture\" on a capture, " << waveform->GetName()
                            << ", whose WordOrientation \"" << waveform->GetOrientation()
                            << "\" is not the same as the WordOrientation\"" << firstWaveform[sliceIdx]->GetOrientation()
                            << "\" of the capture, " << firstWaveform[sliceIdx]->GetName() << ", that has already been started.";

                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
                        return false;
                    }
                }
            }
            else return false;
        }

        if (!(args->Parent.Offset == UTL_VOID || args->Parent.Offset == 0))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "\"StartCapture\" with Offset != 0 is not supported on MP instruments.",
                            NO_SITES,
                            args->CaptureList[0],
                            __FILE__,
                            __LINE__);

            return false;
        }

        if (!(args->Parent.MaxWords == UTL_VOID || args->Parent.MaxWords == 0))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "\"StartCapture\" with MaxWords != 0 is not supported on MP instruments.",
                            NO_SITES,
                            args->CaptureList[0],
                            __FILE__,
                            __LINE__);

            return false;
        }

        return true;

    }
};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_RCAPT Property
//
// void UTL_DIGITAL::ReadCapture(const StringS& Name, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue)
// void UTL_DIGITAL::ReadCapture(const StringS& Name, const UnsignedM& Offset, const UnsignedS& WordCount, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MP_DC_RCAPT: public UTL_PROPERTY_STRUCT
{
public:

    MP_DC_RCAPT() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_RCAPT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE     |
                                                                                UTL_PROPERTY_WITHOUT_VALIDATE  |
                                                                                UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Read(UTL_GENERIC_STRUCT& value)
    {
        UTL_DigitalCReadStruct* args = (UTL_DigitalCReadStruct *) &value;

        if ((args->Task == UTL_DigitalCReadStruct::CRead_NoOffSet) || ((args->Offset == UTL_VOID) && (args->WordCount == UTL_VOID)))
        {
            MP_DSPCAPT::GetInstance()->ReadCapture(args->Name, args->Data);
        }
        else
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "\"ReadCapture\" with Offset and/or WordCount is not supported on MP instruments.",
                            NO_SITES,
                            args->Name,
                            __FILE__,
                            __LINE__);
        }
    }
};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_WORDC Property
//
//void UTL_DIGITAL::ReadCaptureWordCount(const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MP_DC_WORDC: public UTL_PROPERTY_STRUCT
{
public:

    MP_DC_WORDC() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_WORDC, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE     |
                                                                                UTL_PROPERTY_WITHOUT_VALIDATE  |
                                                                                UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Read(UTL_GENERIC_STRUCT& value)
    {
        UTL_DigitalCWordCountStruct* args = (UTL_DigitalCWordCountStruct *) &value;
        MP_DSPCAPT::GetInstance()->ReadCaptureWordCount(args->Name,args->WordCount);
    }
};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_WAIT Property
//
//BoolM UTL_DIGITAL::WaitForCapture(const StringS& Name)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MP_DC_WAIT: public UTL_PROPERTY_STRUCT
{
public:
    MP_DC_WAIT() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_WAIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_WRITE     |
                                                                               UTL_PROPERTY_WITHOUT_VALIDATE  |
                                                                               UTL_PROPERTY_WITHOUT_CACHE     |
                                                                               UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Read(UTL_GENERIC_STRUCT& value)
    {
        UTL_DigitalCWaitStruct* args = (UTL_DigitalCWaitStruct *) &value;
        pMan->WriteProperty(DIGITAL_PR_PB_PAT_TASK, IntS(TASK_PAT_WAIT_RES));

        MP_BSD::BURST_SECTION_DATA* bsd = MP_BSD::BURST_SECTION_DATA::GetInstance();
        if (bsd->timeoutOccurred())
        {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                args->TimeOut[*siteItr] = true;
            }
            return;
        }
        else
        {
            MP_DSPCAPT::GetInstance()->WaitForCapture(args->Name, args->TimeOut);
        }
    }
};

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// UNSUPPORTED PROPERTIES FOR MP Type Instruments
//
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_SCAPT Property
//
// Unsupported:
//   void DefineSerialCapture(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
//   void DefineSerialCapture(PinML Pins, StringS Name, StringS CaptureRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class MP_DC_SCAPT: public UTL_PROPERTY_STRUCT
{

public:

    MP_DC_SCAPT() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_SCAPT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ      |
                                                                                UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }


    ////////////////////////////////////////////////////////////////////////////
    bool Validate(const UTL_GENERIC_STRUCT& value) const
    {
        const UTL_DigitalSCaptStruct* args = static_cast<const UTL_DigitalSCaptStruct *>(&value);

        UTL_ReportError(UTL_ERR_INVALID_PIN,
                        "\"DefineSerialCapture\" with pins on an MP type instrument that does not supported Serial Capture.",
                        NO_SITES,
                        args->Name,
                        __FILE__,
                        __LINE__);
        return false;
    }
};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Create and Register property handler objects
//
// MP_DC_PCAPT handles DIGITAL_PR_DT_DC_PCAPT Property
// MP_DC_START handles DIGITAL_PR_DT_DC_START Property
// MP_DC_RCAPT handles DIGITAL_PR_DT_DC_RCAPT Property
// MP_DC_WORDC handles DIGITAL_PR_DT_DC_WORDC Property
// MP_DC_WAIT  handles DIGITAL_PR_DT_DC_WAIT  Property
//
// Also handles the following unsupported property:
//
// MP_DC_SCAPT handles DIGITAL_PR_DT_DC_SCAPT Property
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void MP_DIGITAL_DRIVER::InitializeDSPCapt()
{
    pMan = GetPropertyManager();

    RegisterProperty(new MP_DC_PCAPT());

    RegisterProperty(new MP_DC_START());
    RegisterProperty(new MP_DC_RCAPT());
    RegisterProperty(new MP_DC_WORDC());
    RegisterProperty(new MP_DC_WAIT());

    // Unsupported property

    RegisterProperty(new MP_DC_SCAPT());
}

