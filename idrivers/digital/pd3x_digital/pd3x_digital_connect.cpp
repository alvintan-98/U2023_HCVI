// *****************************************************************************
// PD3X_digital_connect.cpp
// This is the physical driver connect syntax of the PD3X digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "pd3x_digital.h"

#include "registers/PHX_PD3x.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

static UTL_PROPERTY_MANAGER* propMgr;

// *****************************************************************************
//	Property: DCL_PATH
//	Description: Connect/Disconnect
// *****************************************************************************
class PD3X_DCL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:

    PD3X_DCL(int maxChannels, CONNECT_STATE init = CONNECT_OFF) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>( DIGITAL_PR_DCL_PATH,
                                           UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_CACHE | 
                                                                     UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                                     UTL_PROPERTY_THREAD_SAFE),
                                           maxChannels, init)
    {
        AddConstraint( CONNECT_OFF );
        AddConstraint( CONNECT_ON );
    }
    void Write(const utl_IPinML& pins, const ConnectStateM1D& value);
    void Read(const utl_IPinML& pins, ConnectStateM1D& value);

private:
    void setDCLConnect(Core::HWContext &hwc, CONNECT_STATE connectState) const;
};

void PD3X_DCL::setDCLConnect(Core::HWContext &hwc, CONNECT_STATE connectState) const
{
    Core::Register &reg(hwc.getRegister());
    if (connectState == CONNECT_ON)
        reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_CONNECT_WE | PE_DUT_CONNECT_DCL_CONNECT);
    else
        reg.write(PE_DUT_CONNECT, PE_DUT_CONNECT_DCL_CONNECT_WE);
}

void PD3X_DCL::Write(const utl_IPinML& pins, const ConnectStateM1D& value)
{
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    if (value.GetDataConfig() == SV_SCALAR_S)
    {
        const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
        const CONNECT_STATE connectState(value.GetScalarValue());
        for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
        {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            reg.setResource(*segItr);
            setDCLConnect(hwc, connectState);
            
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
                setDCLConnect(hwc,(CONNECT_STATE)*valueIter);
            }
            
            Core::HwStatus::TagPtr settlingTag(reg.getTag(0));
            if (!Core::TesterBusIf().isSimMode())
                settlingTag->append(Core::HwStatus::Event(reg.getStatusItem("PE_BUSY"), Core::HwStatus::IsClear), 10000);
            hwc.usDelay() |= settlingTag.get();
        }
    }
}

void PD3X_DCL::Read(const utl_IPinML& pins, ConnectStateM1D& value)
{
    utl_IPinMLIter pinIter;
    utl_IRWEnumM1DIter valueIter(value, pinIter);

    std::map <int, unsigned> readConnectData;
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
    {
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
            dmabuff.setResource(*rsrciter);
            dmabuff.postRead(PE_DUT_CONNECT, readConnectData[rsrciter.getIterId()]);            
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
            unsigned int connectState = readConnectData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
            if ( (connectState & PE_DUT_CONNECT_DCL_CONNECT) >> PE_DUT_CONNECT_DCL_CONNECT_OFFSET)
                *valueIter = CONNECT_ON;
            else
                *valueIter = CONNECT_OFF;
        }
    }
}

// *****************************************************************************
//	Property: ALL_PATH
//	Description: Disconnect
// *****************************************************************************
class PD3X_ALL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
    public:
    PD3X_ALL (int maxChannels, CONNECT_STATE init = CONNECT_OFF) : 
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(DIGITAL_PR_ALL_PATH,
                                          UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | 
                                                                   UTL_PROPERTY_WITHOUT_CACHE | 
                                                                   UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                                          maxChannels, init)
    {
        AddConstraint(CONNECT_OFF);
    }

    void Write(const utl_IPinML& pins, const ConnectStateM1D& value)
    {
        propMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, value);
    }
};

// *****************************************************************************
//	Property: CONNECT_SETUP
//	Description: Connect/Disconnect
// *****************************************************************************
class PD3X_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML 
{
public:
    PD3X_CONNECT_SETUP() :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CONNECT_SETUP, 
                              UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WRITE_ONLY))
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) 
    {
        // Intentionally left blank
    }
    bool Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
    {
        const UTL_DIGITAL_CONNECT_STRUCT &st(static_cast<const UTL_DIGITAL_CONNECT_STRUCT &>(value));
        bool result = true;
        switch (st.Task)
        {
            case UTL_DIGITAL_CONNECT_TASK: //
                if (! (st.Path == DIGITAL_DCL_TO_DUT) ) {
                  UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid path passed to DIGITAL.Connect()." );
                  result = false;
                }
                break;
            case UTL_DIGITAL_DISCONNECT_TASK: //
                if (! (st.Path == DIGITAL_ALL_PATHS) ) {
                  UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid path passed to DIGITAL.Disconnect()." );
                  result = false;
                }
                break;
        }
        return result;
    }      
};

// *****************************************************************************
//	Property: Class for PATH properties that are not supported by PD3x
//	Description: GetConnectState 
// *****************************************************************************
class PD3x_PATH_NoSupport : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:

    PD3x_PATH_NoSupport( int maxChannels, DIGITAL_PR propId, CONNECT_STATE init = CONNECT_OFF ) :
    UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(propId,                                  
                                          UTL_PROPERTY_DESCRIPTION( UTL_PROPERTY_WITHOUT_WRITE | 
                                                                    UTL_PROPERTY_WITHOUT_CACHE |
                                                                    UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                                          maxChannels, init )
    {
        // Intentionally left blank
    }

    void Read(const utl_IPinML& pins, ConnectStateM1D& value);
};

void PD3x_PATH_NoSupport::Read(const utl_IPinML& pins, ConnectStateM1D& value)
{
    UTL_ReportError( UTL_ERR_INVALID_PARAMETER, "Invalid path passed to DIGITAL.GetConnectState()." );
}

// *****************************************************************************
// PD3x_DRIVER
// *****************************************************************************
void PD3x_DRIVER::InitializeConnect()
{
    propMgr = GetPropertyManager();

    RegisterProperty (new PD3x_PATH_NoSupport  (_maxChannels, DIGITAL_PR_ABUS_PATH));
    RegisterProperty (new PD3x_PATH_NoSupport  (_maxChannels, DIGITAL_PR_LIN_DCL_PATH));
    RegisterProperty (new PD3x_PATH_NoSupport  (_maxChannels, DIGITAL_PR_CAN_DCL_PATH));

    RegisterProperty(new PD3X_DCL(_maxChannels));
    RegisterProperty(new PD3X_ALL(_maxChannels));
    RegisterProperty(new PD3X_CONNECT_SETUP());
}
