//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// cbit hcovi physical driver

#include "Hcovi/Hcovi.h" // this is a testscape header - must include before UTL headers

// TODO: temporary workaround - need to remove once header files are fixed
#undef min
#undef max

#include "UnisonDriver.h"
#include "../apps/cbit_int.h"
#include "InitTester.h" // for GetIDriverPointer
#include "target_name.h"

using namespace std;

static const char* CBIT_HCOVI_NAME = "cbit_hcovi";
static const char* CBIT_HCOVI_GENERIC_NAME = "cbit";
static const char* CBIT_HCOVI_VERSION = BUILD_ID;

class CBIT_HCOVI_DRIVER : public UTL_DRIVER {
private:
    int HWTypeCBIT_HCOVI;
public:
    CBIT_HCOVI_DRIVER();
    // create and register resource and properties
    void Initialize( UTL_DRIVER_MODE driver_mode );
    // handle each event accordingly
    void ProcessEvent( const UTL_DRIVER_EVENT driver_event );
    // use to tell the driver manager that cbit is associated with the ovi board
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
};

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
//	Declare the GDT class here to be used up by this physical driver
//

class CBIT_HCOVI_GDT_Instrument : public CBIT_GDT_Instrument
{

public:

	CBIT_HCOVI_GDT_Instrument( int hw_type )  : CBIT_GDT_Instrument( hw_type )
	{ 
		//	printf( "\n *****     Created CBIT_HCOVI_GDT_Instrument : hardware type %d\n", hw_type );
	}

	~CBIT_HCOVI_GDT_Instrument()
	{ }

	virtual	void 	InitializeSpecific( void );

};


//-------------------- Define Properties --------------------------------------

class CBIT_HCOVI_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D {
public:
    CBIT_HCOVI_PR_OPEN_CLOSE( );
    void Write(const utl_IPinML& pins, const BoolM1D& value);
};

static const int UTL_CBIT_HCOVI_MAX_CHANNELS = 640; 
static CBIT_HCOVI_DRIVER *CBIT_HCOVIDriver = NULL;

CBIT_HCOVI_DRIVER::CBIT_HCOVI_DRIVER()
: UTL_DRIVER( CBIT_HCOVI_NAME, CBIT_HCOVI_GENERIC_NAME, CBIT_HCOVI_VERSION, UTL_DRIVER_TYPE_PHYSICAL ) {
    // register all supported hardware types
    HWTypeCBIT_HCOVI = RegisterHardwareType( "HCOVICBIT" ); // name is user visible - should be same as Resource Type
}

void CBIT_HCOVI_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode ) {
    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode ) { // not in validate mode
        UTL_RESOURCE_DESCRIPTOR *CBIT_HCOVI_RESOURCE = new UTL_RESOURCE_DESCRIPTOR(
                (const char *)"HCOVICBIT",   // Resource Type Name
                8,                           // Channels per board
                1,                         	 // Resources per channel
                1,                           // Instance Offset
                EVc_CBitPin,               // initial pin type
                UTL::PINTYPE_CBIT_PIN ); 	// supportedPinType

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = HWTypeCBIT_HCOVI;
        boardInfo.BoardName    = "HCOVICBIT";
        boardInfo.PartNumber   = "974-1014";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        CBIT_HCOVI_RESOURCE->AddHardwareType(HWTypeCBIT_HCOVI, boardInfo );

        std::vector< std::string > cbitPrefixes;
        cbitPrefixes.push_back( "CBIT" );
        CBIT_HCOVI_RESOURCE->SetPrefixes( cbitPrefixes );

        RegisterResource( CBIT_HCOVI_RESOURCE );
    }
    
    // register  all properties
    RegisterProperty( new CBIT_HCOVI_PR_OPEN_CLOSE( ) );

    // Register the GDT instrument for the hardware type
    RegisterGDTInstrument(new CBIT_HCOVI_GDT_Instrument(HWTypeCBIT_HCOVI));
}

// this is called by the driver manager
// need to set OkayToUnload to false in the case of HCOVI boards
// the input value for OkayToUnload is true
void CBIT_HCOVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "HCOVI");
}

//
// Process system events
// This needs to be implemented for reset messages and possibly others
// (only physical drivers need to implement, not generic drivers)
//
void CBIT_HCOVI_DRIVER::ProcessEvent( const UTL_DRIVER_EVENT driver_event ) {
    switch ( driver_event ) {
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
        case UTL_DRIVER_EVENT_POWER_CYCLED:
            // initialize HW
            // -- in this case,the CBIT HW is initialized by the OVI driver --
            // initialize property cache to match the hardware
            GetProperty(CBIT_PR_OPEN_CLOSE)->InitializeCache();
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD: 
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
            break;
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
            break;
        default:
            break;
    }
}

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
//	Define the GDT class here to be used up by this physical driver
//

void CBIT_HCOVI_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "cbit_hcovi.xml" ;

	//  register the first GDT panel for the hardware type
	//
	RegisterPanel( CBIT_HCOVI_NAME, CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_CBIT_HCOVI_Link1", xmlFile, "CBIT_HCOVI", GetHardwareType() ) ); 

}
	
// called when shared library first opened as get_<class name>_driver_instance()
// class name must be lower case
extern "C" UTL_DRIVER* get_cbit_hcovi_driver_instance() {
    if ( CBIT_HCOVIDriver == NULL ) {
        CBIT_HCOVIDriver = new CBIT_HCOVI_DRIVER();
    }
    return CBIT_HCOVIDriver;
}

//--------------------- cbit hcovi properties --------------------------------//

CBIT_HCOVI_PR_OPEN_CLOSE::CBIT_HCOVI_PR_OPEN_CLOSE( )
: UTL_PROPERTY_BOOL_PM1D( CBIT_PR_OPEN_CLOSE, // property id
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ), // property description
        UTL_CBIT_HCOVI_MAX_CHANNELS,               // number of instances
        false ) {                                // initial value
}

// override the Write function
void CBIT_HCOVI_PR_OPEN_CLOSE::Write(const utl_IPinML& pins, const BoolM1D& value) {
    StiHcovi* hcovi = (StiHcovi*) GetIDriverPointer(TH_SLOT_HCOVI);
    
    UTL_TRACE << "cbit_hcovi open_close" << endl;
    utl_IPinMLIter pinIter;
    utl_IRBoolM1DIter valueIter(value, pinIter);
    
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
        int instance = (*pinIter).GetInstance();
        if( !IsRedundant( instance, *valueIter ) ) {
            HCOVI_RELAY_COMMAND command =  ( *valueIter == true ) ? HCOVI_RELAY_CLOSE  : HCOVI_RELAY_OPEN;
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            UTL_TRACE << "slot = " << slot << " chan = " << chan << " command = " << (command==HCOVI_RELAY_CLOSE? "close" : "open") << endl;

            hcovi->SetCBits(slot, chan, command);   // write to hardware
            SetCache( instance, *valueIter);        // cache results in software
        }
    }
}
