/*************************************************************************\
* (c) Copyright 2015-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* DPS1x CBIT Physical driver                                              *
\*************************************************************************/

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include "cbit_dps1.h"
#include "config/phx_dps1/DPS1Globals.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"
//#include "cbit/apps/cbit_int.h"

#include "dev/UTLDriverSupport.h"

#include "testerbus/manager/TesterBusIf.h"
//#include "UTL_CosmosExceptions.h"

#include "target_name.h"   // for BUILD_ID
#include "cbit_dps1_gdt.h"

using namespace LTXC;
using namespace LTXC::PHX_DPS1::SEG1::HHOG;

namespace {
    //UTL_DELAY_MANAGER*              delayMgr(UTL_DELAY_MANAGER::GetDelayManager());
    UTL_PROPERTY_MANAGER*           propMgr(NULL);
    UTL_RESOURCE_DESCRIPTOR*        rsrcDesc(NULL);

    int const RESOURCE_INSTANCE_OFFSET(1);

    double const usTimeoutMaxCBitSWBusy(22.0);  // 22us

    /** @class CBIT_DPS1_PR_OPEN_CLOSE
     *  @brief
    */
    class CBIT_DPS1_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D
    {
      public:
        CBIT_DPS1_PR_OPEN_CLOSE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket);
        virtual void Write(utl_IPinML const &pins, BoolM1D const &value);

      private:
        UTL_SERIALIZE_CRITERIA Criteria;

        enum CRITERIA_ID {
            CRITERIA_ID_OPEN_CLOSE
        };
    };
}

//**************************************************************************************************
namespace {
  // CBIT_DPS1 is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class CBIT_DPS1Factory : public UTL_DRIVER_MANAGER::PluginFactory<CBIT_DPS1_DRIVER> {
  public:
    CBIT_DPS1Factory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<CBIT_DPS1_DRIVER>(DPS1_CBIT::DRIVER_NAME) {
      propMgr = getPropertyManager();
    }
    ~CBIT_DPS1Factory() {}
  };
  CBIT_DPS1Factory myFac;  // Out load-time instantiator. Replaces the extern C get_driver interface.
}
//**************************************************************************************************

int CBIT_DPS1_DRIVER::hwType = 0;

CBIT_DPS1_DRIVER::CBIT_DPS1_DRIVER() :
//  UTL_DRIVER(PHYSICAL_DRIVERNAME, GENERIC_DRIVERNAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
    UTL_DRIVER(DPS1_CBIT::DRIVER_NAME, "cbit", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
	hwType = RegisterHardwareType(UTL_PHX_HWTYPE_DPS1CBIT);
}

void CBIT_DPS1_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;

    std::string testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if ( testerType.empty() || testerType.compare("PHX") )
      return; // no tester type found (when no user_config) OR this idriver does not support this tester type

    // BoardIDs is defined in the driver base class.
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_DPS1);
}

void CBIT_DPS1_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    if ( testerType.empty() || testerType.compare("PHX") ) {
        return; // no tester type found (when no user_config) OR this idriver does not support this tester type
    }

    if ( UTL_DRIVER_MODE_RUNTIME == mode ) {
        // Register the resource descriptor:
        rsrcDesc = new UTL_RESOURCE_DESCRIPTOR(
        	UTL_PHX_HWTYPE_DPS1CBIT,
            MAX_RESOURCES_PER_BOARD_DPS1,
            1,
            RESOURCE_INSTANCE_OFFSET,
            EVc_CBitPin,
            UTL::PINTYPE_CBIT_PIN);

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = hwType;
        boardInfo.BoardName    = UTL_PHX_BOARD_NAME_DPS1;
        boardInfo.PartNumber   = "979-1652";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;

        rsrcDesc->AddHardwareType(hwType, boardInfo);
        rsrcDesc->SetPrefix("CBIT");
        RegisterResource(rsrcDesc);
    }

    // Register properties here.
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_RESOURCES_PER_BOARD_DPS1);

    RegisterProperty(new CBIT_DPS1_PR_OPEN_CLOSE(
            static_cast<int>(CBIT_PR_OPEN_CLOSE), // property id
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_SAFE),        // property description
            maxResourcesPerBucket                 // number of instances
            ));

    // register the GDT instrument for the hardware type
    RegisterGDTInstrument(new CBIT_DPS1_GDT_Instrument(hwType));
}

#if defined(ENABLE_CBIT_DPS1_OPEN_ALL_CBITS)
void CBIT_DPS1_DRIVER::OpenAllCBITHardwareRelays()
{
    LTXC::Core::Resource allCbitResources(UTL_PHX_HWTYPE_DPS1CBIT); // get all the resources for the DPS1 cbit
    LTXC::Core::HWContext hardwareContext;

    for ( LTXC::Core::RsrcItemIter resourceIterator(allCbitResources); !resourceIterator.atEnd(); ++resourceIterator ) {
        // set resource in hardwareContext
        LTXC::Core::HWContext::ResourcePusher pusher(hardwareContext, *resourceIterator);

        // get current register
        LTXC::Core::Register &reg = hardwareContext.getRegister();

        // by setting resource, the associated registerbus is attached to register
        reg.setResource(hardwareContext.getResource());

        reg.write(MEAS_CONFIG, MEAS_CONFIG_IDDQ_FET_SW_WE);
    }
}
#endif

void CBIT_DPS1_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch ( event ) {
      case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        break; // hw already initialized via config fullreset

      case UTL_DRIVER_EVENT_PROGRAM_PINMAP: {
        // initialize all property cache to match the hardware
        for ( int idx = GetPropertiesNum(); --idx >= 0; ) {
            if ( GetProperty(idx) )
                GetProperty(idx)->InitializeCache();
        }
        break;
      }

      case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
        break;

      case UTL_DRIVER_EVENT_END_OF_TEST: { // = EOT
        break;
      }

      case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
#if defined(ENABLE_CBIT_DPS1_OPEN_ALL_CBITS)
        OpenAllCBITHardwareRelays();
#endif
        GetProperty(static_cast<int>(CBIT_PR_OPEN_CLOSE))->InitializeCache();
        break;

      case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
      case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
      case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
      case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
      case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
      case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
      case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
      case UTL_DRIVER_EVENT_POST_INITIALIZE:
      default:
        break;
    }
}

CBIT_DPS1_PR_OPEN_CLOSE::CBIT_DPS1_PR_OPEN_CLOSE(int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
    : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false)
{
    Criteria.AddBool(CRITERIA_ID_OPEN_CLOSE, UTL_CRITERION_SCALAR, this);
}

void CBIT_DPS1_PR_OPEN_CLOSE::Write(utl_IPinML const &pins, BoolM1D const &value)
{
    UTL_SERIALIZER serializer(pins, Criteria);
    serializer.SetBool(CRITERIA_ID_OPEN_CLOSE, value);

    // As per F/W, CBIT control is handled as last write wins, thus no interlock governing back-to-back writes to the MEAS_CONFIG register
    UTL_SERIALIZER_PHX_ITER iter(serializer, true); // true = sync with the HW for each segment
    for ( iter.Begin(); !iter.End(); ++iter ) {
        Core::Register &reg(iter.GetRegister());
        if ( iter.GetNewBoolValue(CRITERIA_ID_OPEN_CLOSE) ) {
        	// close = Output FET Enabled
            reg.write(MEAS_CONFIG, (MEAS_CONFIG_IDDQ_FET_SW_WE | MEAS_CONFIG_IDDQ_FET_SW));
        } else {
        	// open = Output FET Disabled
            reg.write(MEAS_CONFIG, MEAS_CONFIG_IDDQ_FET_SW_WE);
        }
        // CBIT (queued in firmware) settling delay is accounted for in the handling of start measurement requests
#if 0
        Core::HwStatus::TagPtr tag(reg.getTag(0));
        Core::HwStatus::ItemPtr busy(reg.getStatusItem("MEAS_CFG_BUSY"));
        if ( !Core::TesterBusIf().isSimMode() )
          tag->append(Core::HwStatus::Event(busy, Core::HwStatus::IsClear), usTimeoutMaxCBitSWBusy);
        reg.waitForTag(tag);
        if ( busy->isSet() ) {
          std::ostringstream msg;
          msg << "Timeout waiting for CBit switch for resources " << iter.GetResource();
          COSMOS_THROW(Cosmos::RuntimeError, "CBit timeout", msg.str());
        }
#endif
    }
}
