/*******************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                *
*   This computer program includes Confidential, Proprietary       *
*   Information and is a trade secret of LTX-Credence.             *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/

// .h is intentionally non self contained (see comment in .h)
// and requires prior necessary inclusions.

#include "UnisonDriver.h"
#include "vis72_cbit.h"
#include "vis72_cbit_gdt.h"
#include "support_lib/include/vis72/vis72.h"
#include "XDB/Phoenix/derived/registers/PHX_VIS72.h"

#include "dev/UTLDriverSupport.h"

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"

#include "target_name.h"   // SPR 134936 -- this is in the $CUSTOMER_DIR/include

#include "cbit/support/pmvi/idriver/pmvi_cbit.h"

// Enable threading use UTL_PROPERTY_THREAD_SAFE
// Disable threading use 0
#define PROPERTY_THREAD 0

using namespace VIS72_CBIT;
using namespace LTXC::PHX_VIS72::SEG1::HAWK;

namespace {
    UTL_DRIVER*                     driverInstance      = NULL;
    UTL_PROPERTY_MANAGER*           propMgr             = NULL;
}

int VIS72_CBIT_DRIVER::HWTypePMVIx_CBIT = UTL_INVALID_HARDWARE_TYPE;

VIS72_CBIT_DRIVER::VIS72_CBIT_DRIVER() :
    UTL_DRIVER(VIS72::CBIT::PHYSICAL_DRIVERNAME_PMVIx, VIS72::CBIT::GENERIC_DRIVERNAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
    // At this point, the resource for PMVIx hardware types are not created yet since this function
    // is called before calling the config createSpecialGroups(). Since we cannot check if one or both types exist,
    // need to register both but the function Initialize() will check and set HWTypePMVIx_CBIT
    // to invalid hardware type appropriately.
    HWTypePMVIx_CBIT = RegisterHardwareType(VIS72::CBIT::HARDWARE_TYPENAME_PMVIx);
}

void VIS72_CBIT_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    if (UTL_DRIVER_MODE_RUNTIME == mode)
    {
        // Register the resource descriptor:

        // PMVIx board
        LTXC::Core::Resource pmvixRsrc(VIS72::VI::HARDWARE_TYPENAME_PMVIx);
        if (!pmvixRsrc.any()) {
            // since no resource created for this PMVIx hardware type, set it to invalid
            HWTypePMVIx_CBIT = UTL_INVALID_HARDWARE_TYPE;
        }
        if (HWTypePMVIx_CBIT != UTL_INVALID_HARDWARE_TYPE) {
            UTL_RESOURCE_DESCRIPTOR* rsrcDesc = new UTL_RESOURCE_ANALOG_DESCRIPTOR(
                VIS72::CBIT::HARDWARE_TYPENAME_PMVIx,
                VIS72::MAX_CHANNELS_PER_BOARD,
                1,
                1,
                EVc_CBitPin,
                UTL::PINTYPE_CBIT_PIN);

            UTL_RESOURCE_BOARD_INFO boardInfo;
            boardInfo.HardwareType = HWTypePMVIx_CBIT;
            boardInfo.BoardName    = VIS72::BOARD_NAME_PMVIx;
            boardInfo.PartNumber   = "979-1534";
            boardInfo.Revision     = "";
            boardInfo.MinVariation = 0;
            boardInfo.MaxVariation = 255;
            rsrcDesc->AddHardwareType( HWTypePMVIx_CBIT, boardInfo );

            std::vector< std::string > cbitPrefixes;
            cbitPrefixes.push_back( "CBIT" );
            rsrcDesc->SetPrefixes( cbitPrefixes );

            RegisterResource(rsrcDesc);
        }
    }

    // determine tester type
    // must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());

    if (testerType.empty())
    {
        //return; // no tester type found (when no user_config)
        testerType = "PHX"; // TODO getSystemConfiguratorName() does not work with all unit tests
    }

    int maxChannels(0);
    if (!testerType.compare("PHX")) // PHX tester
    {
        maxChannels = VIS72::MAX_CHANNELS_PER_IMA_PHX;
    }
    else                    // this idriver does not support this tester type
    {
        return;
    }

    // Register properties here.
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * VIS72::MAX_CHANNELS_PER_BOARD);

    RegisterProperty(new VIS72_CBIT_PR_OPEN_CLOSE(
            static_cast<int>(CBIT_PR_OPEN_CLOSE), // property id
            static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_VALIDATE | PROPERTY_THREAD),        // property description
            maxResourcesPerBucket                 // number of instances
            ));

    // register the GDT instrument for the hardware type
    static VIS72_CBIT_GDT_Instrument *pGdtPmvix=0;
    if (HWTypePMVIx_CBIT != UTL_INVALID_HARDWARE_TYPE)
        RegisterGDTInstrument(pGdtPmvix = new VIS72_CBIT_GDT_Instrument(HWTypePMVIx_CBIT));
}

void VIS72_CBIT_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = true;
    if (HWTypePMVIx_CBIT != UTL_INVALID_HARDWARE_TYPE)
        UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, VIS72::BOARD_NAME_PMVIx);
}


static const LTXC::Core::Resource & GetPMVIxCbitResources()
{
    static bool buildResource = true;
    
    static LTXC::Core::Resource allResource;
    if (buildResource == true) {
	utl_HWAttr pmvix_hw;
        buildResource = false;
	pmvix_hw +=  VIS72_CBIT_DRIVER:: GetHardwareTypePMVIx();
	allResource = pmvix_hw.getTesterBusResource();
    }
    return (allResource);
}


void VIS72_CBIT_DRIVER::OpenAllCBITHardwareRelays()
{
    LTXC::Core::Resource allCbitResources = GetPMVIxCbitResources();
    LTXC::Core::HWContext hardwareContext;

    for(LTXC::Core::RsrcItemIter resourceIterator(allCbitResources); !resourceIterator.atEnd(); ++resourceIterator)
    {
        // set resource in hardwareContext
        LTXC::Core::HWContext::ResourcePusher pusher(hardwareContext, *resourceIterator);

        // get current register
        LTXC::Core::Register &reg = hardwareContext.getRegister();

        // by seting resource, the associated registerbus is attached to register
        reg.setResource(hardwareContext.getResource());

        reg.write(SWITCH_CONTROL, 0x0|(SWITCH_CONTROL_CBIT_WE));
    }
}

void VIS72_CBIT_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            OpenAllCBITHardwareRelays();
            GetProperty(static_cast<int>(CBIT_PR_OPEN_CLOSE))->InitializeCache();
            break;
        default:
            break;
    }
}

// ---------------------------------------------------------------------------

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_pmvix_cbit_driver_instance()
{
    if (static_cast<UTL_DRIVER*>(NULL) == driverInstance)
    {
        driverInstance = new VIS72_CBIT_DRIVER();
        propMgr = driverInstance->GetPropertyManager();
    }
    return driverInstance;
}

// ---------------------------------------------------------------------------
