/*************************************************************************\
* (c) Copyright 2018-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "include/PixelAdd.h" // Assure can compile standalone
#include "pdAddonSupport.h"
#include "dev/UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#include "testerbus/manager/TesterBusIf.h"   // isSimMode()

using namespace LTXC;
using namespace PixelAddon;
using namespace LTXC::PHX_PD1::SEG1::PDIG;

/// Create an instance of the plug in.
LTXC::PixelPlugin pixelPluginInstance;

     
void LTXC::PixelPlugin::ProcessEvent(LTXC::RunTime::PluginEvent event)
{
    switch (event) {
        case PLUGIN_EVENT_PROGRAM_START:
//            std::cout << "Enter programstart" << std::endl;
            break;
        case PLUGIN_EVENT_PROGRAM_END_OF_TEST:
//            std::cout << "Enter EOT" << std::endl;
            break;
        case PLUGIN_EVENT_PROGRAM_PRE_UNLOAD:
//            std::cout << "Enter preunload" << std::endl;
            break;
        case PLUGIN_EVENT_PROGRAM_POST_UNLOAD:
        {
//            std::cout << "Enter postunload" << std::endl;
            // clean up cache vol, voh and delete instance PDPatternExecMgr* obj
            PdAddSupport pdSupport;
            pdSupport.Cleanup(); 
            break;
        }
        case PLUGIN_EVENT_PROGRAM_ENTER_RUNNING:
//            std::cout << "Enter enterrunning" << std::endl;
            break;
        case PLUGIN_EVENT_PROGRAM_LEAVE_RUNNING:
//            std::cout << "Enter leaverunning" << std::endl;
            break;        
        case PLUGIN_EVENT_PROGRAM_PRE_LOAD:
//            std::cout << "Enter preload" << std::endl;
            break;
        case PLUGIN_EVENT_PROGRAM_POST_LOAD: 
        {
//            std::cout << "Enter postload" << std::endl;
            break;
        }
        case PLUGIN_EVENT_PROGRAM_PINMAP_UPDATED: 
        {
//          std::cout << "Enter pinmap" << std::endl;        
            unsigned int vecData[1024][20];  // 1K vecs of 20words per vec
            int bufSize = 1024 * 20;
            memset(vecData, 0xffffffff, sizeof(unsigned int) * bufSize);   // default to DONT CARE        
            const Core::SitelessHwResource &pdRsrcs = GetAllPixelResources();
            Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();
            for (Core::SegmentRsrcIter segItr(pdRsrcs); !segItr.atEnd(); ++segItr) 
            {
                reg.setResource(LTXC::Core::SitelessHwResource(*segItr));
                reg.write(CMP_MEM_P, 0);
                Cosmos::ConstArrayOfInt data((int *)vecData, bufSize, false);
                reg.dmaWrite(CMP_MEM, data);
                reg.write(CMPL, 0);
                reg.write(CMPH, 0);
            }

            // initialize all vol/voh caches
            PdAddSupport pdSupport;
            pdSupport.InitCache();
            break;
        }
        case PLUGIN_EVENT_PROGRAM_ENTER_BREAKPOINT:
            break;
        case PLUGIN_EVENT_PROGRAM_LEAVE_BREAKPOINT:
            break;
        case PLUGIN_EVENT_FOCUS_CAL_START:
            break;
        case PLUGIN_EVENT_FOCUS_CAL_STOP:
            break;
        case PLUGIN_EVENT_START_LOT:
            break;
    }  // switch event
}


// *****************************************************************************
//      PdAdd class implementation
//      Description:
//              Support functions test for pixel addon
// *****************************************************************************
PdAdd::PdAdd(void)
{
}


void PdAdd::SetVoh(const PinML& Pins, const FloatM& voh)
{
    IDRIVER_TRACE();

    FloatM1D vMRange = VI.GetMeasureVRange(Pins);
    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();        
    PdAddSupport pdSupport;    
    FloatM1D Voh = pdSupport.ValidateLevel(iPins, voh, vMRange, "Voh");
    if (Voh != UTL_VOID) 
        pdSupport.WriteVoh(iPins, Voh);
}
   


void PdAdd::SetVol(const PinML& Pins, const FloatM& vol)
{
    IDRIVER_TRACE();

    FloatM1D vMRange = VI.GetMeasureVRange(Pins);
    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();
    PdAddSupport pdSupport;    
    FloatM1D Vol= pdSupport.ValidateLevel(iPins, vol, vMRange, "Vol");
    if (Vol != UTL_VOID)
        pdSupport.WriteVol(iPins, Vol);
}


void PdAdd::SetVohVol(const PinML& Pins, const FloatM& voh, const FloatM& vol)
{
    IDRIVER_TRACE();

    FloatM1D vMRange = VI.GetMeasureVRange(Pins);
    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter()); 
    iPins.DisableInvalidPins();           
    PdAddSupport pdSupport;
    int numPins = iPins.GetNumPins();
    FloatM1D Voh(numPins, 0.0);  
    FloatM1D Vol(numPins, 0.0);  

    bool valid = pdSupport.ValidateLevels(iPins, vol, voh, vMRange, "Vol", "Voh", Vol, Voh);
    if (valid)
    {
        pdSupport.WriteVolVoh(iPins, Vol, Voh);
   }   
}

FloatM1D PdAdd::GetVoh(const PinML& Pins)
{
    IDRIVER_TRACE();

    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());    
    iPins.DisableInvalidPins();
    PdAddSupport pdSupport;
    FloatM1D Voh(iPins.GetNumPins());
    FloatM1D vMRange = VI.GetMeasureVRange(Pins);
    pdSupport.ReadVoh(iPins, Voh, vMRange);
    return Voh;
}


FloatM1D PdAdd::GetVol(const PinML& Pins)
{
    IDRIVER_TRACE();

    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();
    PdAddSupport pdSupport;
    FloatM1D Vol(iPins.GetNumPins());
    FloatM1D vMRange = VI.GetMeasureVRange(Pins);
    pdSupport.ReadVol(iPins, Vol, vMRange);    
    return Vol;
}

bool PdAdd::AllocatePattern(const StringS& PatternName, const PinML& Pins, const IntS& Size)
{
    IDRIVER_TRACE();

    GetPixelHWAttrFilter();
    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();    
    PdAddSupport pdSupport;
    return (pdSupport.AllocatePattern(PatternName, iPins, Size));
}

bool PdAdd::AllocatePattern(const StringS1D& PatternNames, const PinML& Pins, const IntS1D& Sizes)
{
    IDRIVER_TRACE();

    bool status = true;
    if (PatternNames.GetSize() != Sizes.GetSize())
    {
        std::stringstream msg;
        msg << "Pixel Addon: AllocatePattern() - Failed to allocate memory for pattern list \"" << PatternNames << "\". "
            << "PatternNames = " << PatternNames << " and Sizes = " << Sizes << " dimensions are not compatible." << std::endl;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);        
        return false;
    }
    for (int patIndex = 0; patIndex < PatternNames.GetSize(); ++patIndex)
    {
        status &= AllocatePattern(PatternNames[patIndex], Pins, Sizes[patIndex]);
    }
    return status;
}

void PdAdd::DeallocatePattern(const StringS& PatternName)
{
    IDRIVER_TRACE();

    PdAddSupport pdSupport;
    pdSupport.DeallocatePattern(PatternName);
}

void PdAdd::LoadPattern(const StringS& PatternName, const PinML& Pins, const UnsignedS2D& PatternData)
{
    IDRIVER_TRACE();

    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();
    PdAddSupport pdSupport;
    pdSupport.LoadPattern(PatternName, iPins, PatternData);
}

void PdAdd::EnablePattern(const StringS& PatternName, const PinML& Pins)
{
    IDRIVER_TRACE();

    PdAddSupport pdSupport;
    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();    
    pdSupport.EnablePattern(PatternName, iPins);
}


TMResultM PdAdd::GetPatternResult(const TMResultM& SimulatedValue)
{
    IDRIVER_TRACE();

    bool const isSim(Core::TesterBusIf().isSimMode());
    if (isSim && SimulatedValue != UTL_VOID)
        return SimulatedValue;
    PdAddSupport pdSupport;
    return (pdSupport.GetPatternResult());
}

void PdAdd::ReadDatalogStates(const PinML& Pins, UnsignedM& Offset, UnsignedM1D &States, const UnsignedM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (States.GetSize() == 0)
        States.Resize(Pins.GetNumPins());
    States = SimulatedValue;
    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();    
    PdAddSupport pdSupport;
    pdSupport.ReadDatalogStates(iPins, Offset, States);
}


void PdAdd::ReadDatalogString(const PinML& Pins, UnsignedM& Offset, StringM& Datalog)
{
    IDRIVER_TRACE();

    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();    
    PdAddSupport pdSupport;
    pdSupport.ReadDatalogString(iPins, Offset, Datalog);    
}


void PdAdd::ReadFailCounter(const PinML& Pins, UnsignedM1D& Value, const UnsignedM1D& SimulatedValue)
{
    IDRIVER_TRACE();

    if (Value.GetSize() == 0)
        Value.Resize(Pins.GetNumPins());
    bool const isSim(Core::TesterBusIf().isSimMode());
    if (isSim && SimulatedValue != UTL_VOID)
    {
        Value = SimulatedValue;
        return;
    }
    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();    
    PdAddSupport pdSupport;
    pdSupport.ReadFailCounter(iPins, Value);

}

UnsignedM PdAdd::ReadExecCount(const PinML& Pins)
{
    IDRIVER_TRACE();

    utl_IPinML iPins = UTL_GetInternalPinML(Pins);
    iPins.SetFilter(GetPixelHWAttrFilter());
    iPins.DisableInvalidPins();    
    PdAddSupport pdSupport;
    return (pdSupport.ReadExecCount(iPins));
}
