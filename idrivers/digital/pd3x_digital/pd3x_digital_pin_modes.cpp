// *****************************************************************************
// pd3x_digital_pin_modes.cpp
// This is the physical driver for the pin modes syntax of the PD3x digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "pd3x_digital.h"
#include "waveform_compile/PD_WFCompiler.h"

#include "registers/PHX_PD3x.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include <string>

using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

using namespace std;

static UTL_PROPERTY_MANAGER* propMgr = NULL;

// *****************************************************************************
// Property: DRVMODE
// Description: Set/Get drive mode for the specified digital pins.
// *****************************************************************************
class PD3x_DRVMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>
{
public:
    PD3x_DRVMODE(int maxChannels, DIGITAL_DRV_MODE init = DIGITAL_DRV_MODE_OFF) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> (DIGITAL_PR_DRVMODE, 
                                              UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | 
                                                                       UTL_PROPERTY_WITHOUT_WRITE |
                                                                       UTL_PROPERTY_WITHOUT_CACHE |
                                                                       UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                       UTL_PROPERTY_THREAD_SAFE), 
                                              maxChannels, init)
    {
        AddConstraint( DIGITAL_DRV_MODE_OFF );
    }
};

// *****************************************************************************
// Property: CMPMODE
// Description: Set/Get compare mode for the specified digital pins.
// *****************************************************************************
class PD3x_CMPMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>
{
public:
    PD3x_CMPMODE(int maxChannels, DIGITAL_CMP_MODE init = DIGITAL_CMP_MODE_MASK) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE> (DIGITAL_PR_CMPMODE,
                                              UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | 
                                                                       UTL_PROPERTY_WITHOUT_GLOBAL_SS), 
                                              maxChannels, init)
    {
        AddConstraint( DIGITAL_CMP_MODE_PATTERN );
        AddConstraint( DIGITAL_CMP_MODE_MASK );
    }
    void Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value);
    void Read(const utl_IPinML& pins, DigitalCmpModeM1D& value);

private:
    void setCmpMode(Core::HWContext &hwc, DIGITAL_CMP_MODE cmpMode) const;
};

void PD3x_CMPMODE::setCmpMode(Core::HWContext &hwc, DIGITAL_CMP_MODE cmpMode) const
{
    Core::Register &reg(hwc.getRegister());
    switch (cmpMode)
    {
        case DIGITAL_CMP_MODE_PATTERN: 
        {
            reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE);
            PD::WFCompilerManager::instance()->UpdateSetCompareMode(hwc.getResource(), true);
            break;
        }
        case DIGITAL_CMP_MODE_MASK: 
        {
            reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK);
            PD::WFCompilerManager::instance()->UpdateSetCompareMode(hwc.getResource(), false);
            break;
        }
        default:
            break;
    }
}
void PD3x_CMPMODE::Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value)
{

    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    if (value.GetDataConfig() == SV_SCALAR_S)
    {
        const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
        const DIGITAL_CMP_MODE cmpMode(value.GetScalarValue());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            reg.setResource(*segItr);
            setCmpMode(hwc, cmpMode);
        }
    }
    else
    {
        utl_IPinMLIter pinIter;
        utl_IREnumM1DIter valueIter(value, pinIter);
        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segIter);
            for (pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
            {
                const Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
                Core::HWContext::ResourcePusher pushit(hwc, rsrc);// register selected correctly even if this line is committed
                reg.setResource(rsrc);
                setCmpMode(hwc, (DIGITAL_CMP_MODE)*valueIter);
            }
        } // for
    }
}

void PD3x_CMPMODE::Read(const utl_IPinML& pins, DigitalCmpModeM1D& value)
{
    value = DIGITAL_CMP_MODE_PATTERN;
    utl_IPinMLIter pinIter;
    utl_IRWEnumM1DIter valueIter(value, pinIter);

    std::map <int, unsigned> readCmpModeData;
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
    {
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            dmabuff.setResource(*rsrciter);
            dmabuff.postRead(PSR_MODE_STB, readCmpModeData[rsrciter.getIterId()]);
        }
        dmabuff.doDma();
        dmabuff.clear();

        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segiter);
        for (pinIter = segPins.Begin(); !pinIter.End(); ++pinIter) {
            unsigned int regData = readCmpModeData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
            if ( (regData & PSR_MODE_STB_MASK) >> PSR_MODE_STB_MASK_OFFSET )
                *valueIter = DIGITAL_CMP_MODE_MASK;
            else
                *valueIter = DIGITAL_CMP_MODE_PATTERN;
        }
    }
}

// *****************************************************************************
// Property: LOADMODE
// Description: Set/Get load mode for the specified digital pins.
// *****************************************************************************
class PD3x_LOADMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
    PD3x_LOADMODE(int maxChannels, DIGITAL_LOAD_MODE init = DIGITAL_LD_MODE_OFF) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> (DIGITAL_PR_LOADMODE,
                                               UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | 
                                                                        UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                        UTL_PROPERTY_THREAD_SAFE), 
                                               maxChannels, init)
    {
        AddConstraint( DIGITAL_LD_MODE_OFF);
        AddConstraint( DIGITAL_LD_MODE_ACTIVE_LOAD);
        AddConstraint( DIGITAL_LD_MODE_RLOAD);
    }
    void Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value);
    void Read(const utl_IPinML& pins, DigitalLoadModeM1D& value);

private:
    void setLoadMode(Core::HWContext &hwc, DIGITAL_LOAD_MODE loadMode) const;
};

void PD3x_LOADMODE::setLoadMode(Core::HWContext &hwc, DIGITAL_LOAD_MODE loadMode) const
{
    Core::Register &reg(hwc.getRegister());
    switch (loadMode) {
        case DIGITAL_LD_MODE_OFF:
        reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE);
        break;
    case DIGITAL_LD_MODE_ACTIVE_LOAD:
        reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE | (0x1 << PE_DUT_CONNECT_DCL_LOAD_OFFSET));
        break;
    case DIGITAL_LD_MODE_RLOAD:
        reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_LOAD_WE | (0x2 << PE_DUT_CONNECT_DCL_LOAD_OFFSET));
        break;
    default:
        break;
    }
}

void PD3x_LOADMODE::Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value)
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());

    if (value.GetDataConfig() == SV_SCALAR_S)
    {
        const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
        const DIGITAL_LOAD_MODE loadMode(value.GetScalarValue());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);

            reg.setResource(*segItr);
            setLoadMode(hwc, loadMode);
            
            
            Core::HwStatus::TagPtr settlingTag(reg.getTag(0));
            if (!Core::TesterBusIf().isSimMode())
                settlingTag->append(Core::HwStatus::Event(reg.getStatusItem("PE_BUSY"), Core::HwStatus::IsClear), 10000);
            hwc.usDelay() |= settlingTag.get();
        }
    }
    else
    {
        utl_IPinMLIter pinIter;
        utl_IREnumM1DIter valueIter(value, pinIter);
        for (Core::SegmentRsrcIter segIter(pins.GetFilteredTesterBusResource()); !segIter.atEnd(); ++segIter)
        {
            utl_IPinML segPins(pins);
            segPins.FilterToTesterBusRsrc(*segIter);
            for (pinIter = segPins.Begin(); !pinIter.End(); ++pinIter)
            {
                const Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
                Core::HWContext::ResourcePusher pushit(hwc, rsrc);
                reg.setResource(rsrc);
                setLoadMode(hwc, (DIGITAL_LOAD_MODE)*valueIter);
            }
            
            Core::HwStatus::TagPtr settlingTag(reg.getTag(0));
            if (!Core::TesterBusIf().isSimMode())
                settlingTag->append(Core::HwStatus::Event(reg.getStatusItem("PE_BUSY"), Core::HwStatus::IsClear), 10000);
            hwc.usDelay() |= settlingTag.get();
        }
    }
}

void PD3x_LOADMODE::Read(const utl_IPinML& pins, DigitalLoadModeM1D& value)
{
    utl_IPinMLIter pinIter;
    utl_IRWEnumM1DIter valueIter(value, pinIter);

    std::map <int, unsigned> readLoadModeData;
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
    {
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            dmabuff.setResource(*rsrciter);
            dmabuff.postRead(PE_DUT_CONNECT, readLoadModeData[rsrciter.getIterId()]);
        }
        
        Core::HWContext::ResourcePusher pushit(hwc, *segiter);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segiter);
        
        Core::HwStatus::TagPtr settlingTag(reg.getTag(0));
        if (!Core::TesterBusIf().isSimMode())
                settlingTag->append(Core::HwStatus::Event(reg.getStatusItem("PE_BUSY"), Core::HwStatus::IsClear), 10000);
        hwc.usDelay() |= settlingTag.get();
        hwc.usDelay().wait();
        
        dmabuff.doDma();
        dmabuff.clear();

        utl_IPinML segPins(pins);
        segPins.FilterToTesterBusRsrc(*segiter);
        for (pinIter = segPins.Begin(); !pinIter.End(); ++pinIter) {
            unsigned int regData = readLoadModeData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
            regData = (regData & PE_DUT_CONNECT_DCL_LOAD) >> PE_DUT_CONNECT_DCL_LOAD_OFFSET;
            if (regData == 0x1)
                *valueIter = DIGITAL_LD_MODE_ACTIVE_LOAD;    
            else if (regData == 0x2)
                *valueIter = DIGITAL_LD_MODE_RLOAD;
            else
                *valueIter = DIGITAL_LD_MODE_OFF;
        }
    }
}

// *****************************************************************************
// PD3x_DRIVER
// *****************************************************************************
void PD3x_DRIVER::InitializePinModes()
{
    propMgr = GetPropertyManager();

    RegisterProperty(new PD3x_DRVMODE(_maxChannels));
    RegisterProperty(new PD3x_CMPMODE(_maxChannels));
    RegisterProperty(new PD3x_LOADMODE(_maxChannels));
}
