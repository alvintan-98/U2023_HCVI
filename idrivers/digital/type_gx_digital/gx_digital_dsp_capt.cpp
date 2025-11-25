/*
  This file implements following DSP Capture Property Handlers

 (1) DIGITAL_PR_DT_DC_PCAPT:

     void DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords);
     void DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords);

     void ClearCapt(StringS name);
     void ClearAllCapts();

 (2) DIGITAL_PR_DT_DC_SCAPT:

     void DefineSerialCapt(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation);
     void DefineSerialCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation);

 (3) DIGITAL_PR_DT_DC_START:
     void UTL_DIGITAL::StartCapt(StringS1D Names);

     unsupported (returns error):
         void StartCapt(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)

 (4) DIGITAL_PR_DT_DC_RCAPT:
     void UTL_DIGITAL::ReadCapture (const StringS& Name, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue);

 (5) DIGITAL_PR_DT_DC_WORDC:
      void UTL_DIGITAL::ReadCaptureWordCount (const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue);

 (6) DIGITAL_PR_DT_DC_WAIT:
     BoolM UTL_DIGITAL::WaitForCapture (const StringS& Name);
*/

#include <dev/UTLDigitalSupport.h>
#include "gx_digital.h"
#include <testerbus/manager/TesterBusIf.h>
#include <support_lib/gx_digital/dsp_support/GX_DSPCaptMgr.h>

//#include <Profiler/ProfilerTimer.hxx> // for ProfilerTimer rt("Something", __FILE__, __LINE__, 0);


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
namespace
{

static UTL_PROPERTY_MANAGER *pMan = NULL;

//static UTL_ReferenceType getDspRefType(const char* refName)
//{
//    PinML refPins;
//
//    UTL_ReferenceType referenceType = UTLPatternSupport::GetPinReferenceInfo(refName, refPins);
//    return referenceType;
//}

}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_PCAPT Property
//
// void DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords)
// void DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords)
// void ClearCapt(StringS name)
// void ClearAllCapts()
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TYPE_GX_DC_PCAPT: public UTL_PROPERTY_STRUCT
{

public:

    TYPE_GX_DC_PCAPT() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_PCAPT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ      |
                                                                                UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const UTL_GENERIC_STRUCT & value)
    {
        UTL_DigitalPCaptStruct* args = (UTL_DigitalPCaptStruct*) &value;
        GX_DSPCaptMgr *mgr = GX_DSPCaptMgr::getInstance();

        switch (args->Task)
        {
            //////////////////////////////////////////////////////////////////////////////////////
            // DefineParallelCapt(PinML Pins, StringS Name, UnsignedS MaxWords);
            // DefineParallelCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords);
            case UTL_DigitalPCaptStruct::PCapture_NoRef:
            case UTL_DigitalPCaptStruct::PCapture_WRef:
                mgr->addParallelCapture(args->Pins, args->Name, args->MaxWords);
                break;

            case UTL_DigitalPCaptStruct::PCapture_Clear:   // void ClearCapt(StringS name)
                mgr->removeCapture(args->Name);
                break;

            case UTL_DigitalPCaptStruct::PCapture_ClearAll: // void ClearAllCapts()
                mgr->removeAllCaptures();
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

        return true;
    }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_SCAPT Property
//
// void DefineSerialCapt(PinML Pins, StringS Name, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
// void DefineSerialCapt(PinML Pins, StringS Name, StringS CaptRef, UnsignedS MaxWords, UnsignedS WordSize, WordOrientationS WordOrientation)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TYPE_GX_DC_SCAPT: public UTL_PROPERTY_STRUCT
{
public:

    TYPE_GX_DC_SCAPT() :
        UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_SCAPT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_READ      |
                                                                                UTL_PROPERTY_WITHOUT_CACHE     |
                                                                                UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const UTL_GENERIC_STRUCT & value)
    {
        UTL_DigitalSCaptStruct* args = (UTL_DigitalSCaptStruct *) &value;
        GX_DSPCaptMgr::getInstance()->addSerialCapture(args->Pins, args->Name, args->MaxWords, args->WordSize, args->Orient);
    }

    bool Validate(const UTL_GENERIC_STRUCT& value) const
    {
        return true;
    }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_START Property
//
// void StartCapt(StringS1D Names)
// void StartCapt(StringS1D Names, UnsignedM1D Offset, UnsignedS1D MaxWords)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TYPE_GX_DC_START: public UTL_PROPERTY_STRUCT
{

public:
    ////////////////////////////////////////////////////////////////////////////
    TYPE_GX_DC_START() :
	UTL_PROPERTY_STRUCT(DIGITAL_PR_DT_DC_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE     |
										UTL_PROPERTY_WITHOUT_GLOBAL_SS ))
    {
    }

    ////////////////////////////////////////////////////////////////////////////
    void Read(UTL_GENERIC_STRUCT& value)
    {
        UTL_Digital_DT_CStartStruct* args = (UTL_Digital_DT_CStartStruct *) &value;
        UTL_DigitalCStartStruct* parent = (UTL_DigitalCStartStruct *) &(args->Parent);
        parent->Result = true; // support starting captures while pattern is running
    }

    ////////////////////////////////////////////////////////////////////////////
    void Write(const UTL_GENERIC_STRUCT & value)
    {
        UTL_Digital_DT_CStartStruct* args = (UTL_Digital_DT_CStartStruct *) &value;
        GX_DSPCaptMgr::getInstance()->startCapture(args->CaptureList);
    }

    ////////////////////////////////////////////////////////////////////////////
    bool Validate(const UTL_GENERIC_STRUCT& value) const
    {
        UTL_Digital_DT_CStartStruct* args = (UTL_Digital_DT_CStartStruct *) &value;

        std::map<int /*sliceIdx*/, UTL_DIGITAL_CAPTURE_WAVEFORM* /*waveform*/> firstWaveform;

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

                    msg << "Attempt made to perform \"StartCapture\" on a capture, " << waveform->GetName()
                        << ", whose WordCount \"" << waveform->GetWordCount()
                        << "\" is not the same as the WordCount \"" << firstWaveform[sliceIdx]->GetWordCount()
                        << "\" of the capture, " << firstWaveform[sliceIdx]->GetName() << ", that has already been started.";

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
                            << "\" of the capture, " << firstWaveform[sliceIdx]->GetName() << ", that has already been started.";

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
                            "\"StartCapture\" with Offset != 0 is not supported on GX instruments.",
                            NO_SITES,
                            args->CaptureList[0],
                            __FILE__,
                            __LINE__);

            return false;
        }

        if (!(args->Parent.MaxWords == UTL_VOID || args->Parent.MaxWords == 0))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                            "\"StartCapture\" with MaxWords != 0 is not supported on GX instruments.",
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
// void UTL_DIGITAL::ReadCapture (const StringS& Name, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue)
// void UTL_DIGITAL::ReadCapture (const StringS& Name, const UnsignedM& Offset, const UnsignedS& WordCount, UnsignedM1D & Data, const UnsignedM1D& SimulatedValue)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TYPE_GX_DC_RCAPT: public UTL_PROPERTY_STRUCT
{
public:

    TYPE_GX_DC_RCAPT() :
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

        if (args->Offset != UTL_VOID)
        {
            SiteIter it = ActiveSites.Begin();
            uint32_t ref = args->Offset[*it];
            for (++it; !it.End(); ++it)
            {
                if (ref != args->Offset[*it])
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                                    "\"ReadCapture\" with Offset, which is not the same for all sites is not supported on GX instruments.",
                                    NO_SITES,
                                    args->Name,
                                    __FILE__,
                                    __LINE__);
                    return;

                }
            }
        }

        if (LTXC::Core::TesterBusIf().isSimMode())
        {
            BoolM timeout;
            GX_DSPCaptMgr::getInstance()->waitForCapture(args->Name, timeout);
        }

        GX_DSPCaptMgr::getInstance()->readCapture(args->Name, args->Data, args->Offset, args->WordCount);
    }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_WORDC Property
//
//void UTL_DIGITAL::ReadCaptureWordCount (const StringS& Name, UnsignedM &Count, const UnsignedM& SimulatedValue)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TYPE_GX_DC_WORDC: public UTL_PROPERTY_STRUCT
{
public:

    TYPE_GX_DC_WORDC() :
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
        GX_DSPCaptMgr::getInstance()->getNumWords(args->Name, args->WordCount);
    }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// DIGITAL_PR_DT_DC_WAIT Property
//
//BoolM UTL_DIGITAL::WaitForCapture (const StringS& Name)
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class TYPE_GX_DC_WAIT: public UTL_PROPERTY_STRUCT
{
public:
    TYPE_GX_DC_WAIT() :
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
        GX_DSPCaptMgr::getInstance()->waitForCapture(args->Name, args->TimeOut);
    }
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Create and Register property handler objects
// TYPE_GX_DC_PCAPT handles DIGITAL_PR_DT_DC_PCAPT Property
// TYPE_GX_DC_SCAPT handles DIGITAL_PR_DT_DC_SCAPT Property
// TYPE_GX_DC_START handles DIGITAL_PR_DT_DC_START Property
// TYPE_GX_DC_RCAPT handles DIGITAL_PR_DT_DC_RCAPT Property
// TYPE_GX_DC_WORDC handles DIGITAL_PR_DT_DC_WORDC Property
// TYPE_GX_DC_WAIT  handles DIGITAL_PR_DT_DC_WAIT  Property
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void GX_DIGITAL_DRIVER::InitializeDSPCapt()
{

    pMan = GetPropertyManager();

    RegisterProperty(new TYPE_GX_DC_PCAPT());
    RegisterProperty(new TYPE_GX_DC_SCAPT());
    RegisterProperty(new TYPE_GX_DC_START());
    RegisterProperty(new TYPE_GX_DC_RCAPT());
    RegisterProperty(new TYPE_GX_DC_WORDC());
    RegisterProperty(new TYPE_GX_DC_WAIT());

}

