/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "testerbus/manager/TesterBusIf.h"   // for TesterBusIf
#include "testerbus/resource/SlotRsrcIter.h"
#include "target_name.h"
//#include "PXIVNA.h"   // register definitions
#include "pxivna.h"
#include "pxivna_rf.h"
#include "cosmlib/thread_support/ThreadTagger.h"

using namespace LTXC::PXIVNA;
using namespace std;

int PXIVNA_RF_DRIVER::HWTypePXIVNA_RF = 0;

// constructor creates single object
PXIVNA_RF_DRIVER::PXIVNA_RF_DRIVER()
    : UTL_DRIVER( PXIVNA::PHYSICAL_DRIVERNAME, PXIVNA::GENERIC_DRIVERNAME, BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL )
{
    Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
                << " Hello from " << __PRETTY_FUNCTION__ << endl;
    // Must create hardware type name to match testerbus resource name, in
    // order to meet requirements of SMC+.
    if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
        HWTypePXIVNA_RF = RegisterHardwareType( PXIVNA::HARDWARE_TYPENAME );
    }
}

PXIVNA_RF_DRIVER::~PXIVNA_RF_DRIVER( void  )
{
};

void PXIVNA_RF_DRIVER::Initialize( const UTL_DRIVER_MODE driver_mode )
{
    // Determine tester type.
    // This must be done only after board inventory in UTLDriverManager::bootTP()
    std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType.empty())
    {
        //return; // no tester type found (when no user_config)
        testerType = "PHX"; // TODO getSystemConfiguratorName() does not work with all unit tests
    }

    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
    {
        UTL_RESOURCE_ANALOG_DESCRIPTOR *PXIVNA_RF_RESOURCE((UTL_RESOURCE_ANALOG_DESCRIPTOR *)NULL);
        UTL_RESOURCE_BOARD_INFO boardInfo;

        // PHX infrastructure
        // args : Resource Type Name, IU Name, Number of Resources (per IMA), Number Channels per Board, first Instance Offset, Legacy Type, pin type, IMA mode, hwInstalled flag

        // Must create at least 1 user pin / resource in order to meet
        // requirements of SMC+.
        if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
            PXIVNA_RF_RESOURCE = new UTL_RESOURCE_ANALOG_DESCRIPTOR(
                PXIVNA::HARDWARE_TYPENAME,
                1, // Max Channels
                1,
                1,
                EVc_AnalogPin,
                UTL::PINTYPE_RF_PIN);
            boardInfo.HardwareType   = HWTypePXIVNA_RF;
            boardInfo.BoardName      = PXIVNA::BOARD_NAME;
            // TODO:  Need PXIVNA part number here.
            boardInfo.PartNumber     = "118-8429";
            boardInfo.Revision       = "";
            boardInfo.MinVariation = 0;
            boardInfo.MaxVariation = 255;

            PXIVNA_RF_RESOURCE->AddHardwareType( HWTypePXIVNA_RF, boardInfo );

            std::vector< std::string > pxivnaPrefixes;
            pxivnaPrefixes.push_back( "RF" );
            PXIVNA_RF_RESOURCE->SetPrefixes( pxivnaPrefixes );

            RegisterResource( PXIVNA_RF_RESOURCE );
        }
    }

    ///////////////////////////////////////////////////////////////////
    // No driver properties to register for this example instrument.

    ///////////////////////////////////////////////////////////////////
    // No GDT (Graphical Debug Tool) for this example instrument.
    // RegisterGDTInstrument( new PXIVNA_RF_GDT_Instrument( HWTypePXIVNA_RF ) );
}

void PXIVNA_RF_DRIVER::ProcessEvent(const UTL_DRIVER_EVENT driver_event)
{
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
            // Write properties to default
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            //Initialize Hardware
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
            break;
        case UTL_DRIVER_EVENT_POST_INITIALIZE:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
        case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
        default:
            break;
    }
}

void PXIVNA_RF_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
                << " Hello from " << __PRETTY_FUNCTION__ << endl;
    OkayToUnload = true;
    // BoardIDs is defined in the driver base class.
    UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, PXIVNA::BOARD_NAME );
    Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
                << " OkayToUnload = " << OkayToUnload << endl;
}

//******************************************************

// Old-style instantiator, does not require plugin factory or config driver.
static PXIVNA_RF_DRIVER * pxivnaViDriver = NULL;
extern "C" UTL_DRIVER* get_pxivnaRf_driver_instance()
{
    using namespace LTXC;
    Cosmos::ThreadTagger(Cosmos::ThreadTagger::getProcessTagFile())
                << " Hello from get_pxivnaRf_driver_instance" << endl;
    if ( !pxivnaViDriver )
        pxivnaViDriver = new PXIVNA_RF_DRIVER();
    return pxivnaViDriver;
}


