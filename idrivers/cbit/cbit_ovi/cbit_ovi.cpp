//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// cbit ovi physical driver

#include "Ovi.h" // this is a testscape header - must include before UTL headers

// TODO: temporary workaround - need to remove once header files are fixed
#undef min
#undef max

#include "UnisonDriver.h"
#include "../apps/cbit_int.h"
#include "InitTester.h" // for GetIDriverPointer
#include "target_name.h"

using namespace std;

static const char* CBIT_OVI_NAME = "cbit_ovi";
static const char* CBIT_OVI_GENERIC_NAME = "cbit";
static const char* CBIT_OVI_VERSION = BUILD_ID;

class CBIT_OVI_DRIVER : public UTL_DRIVER {
private:
    int HWTypeCBIT_OVI;
public:
    CBIT_OVI_DRIVER();
    // create and register resource and properties
    void Initialize( UTL_DRIVER_MODE driver_mode );
    // handle each event accordingly
    void ProcessEvent( const UTL_DRIVER_EVENT driver_event );
    // use to tell the driver manager that cbit is associated with the ovi board
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >& crate_board_info, bool &OkayToUnload );
};

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
//	Declare the GDT class here to be used up by this physical driver
//

class CBIT_OVI_GDT_Instrument : public CBIT_GDT_Instrument
{

public:

	CBIT_OVI_GDT_Instrument( int hw_type )  : CBIT_GDT_Instrument( hw_type )
	{ 
		//	printf( "\n *****     Created CBIT_OVI_GDT_Instrument : hardware type %d\n", hw_type );
	}

	~CBIT_OVI_GDT_Instrument()
	{ }

	virtual	void 	InitializeSpecific( void );

};


//-------------------- Define Properties --------------------------------------

class CBIT_OVI_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D {
public:
    CBIT_OVI_PR_OPEN_CLOSE( );
    void Write(const utl_IPinML& pins, const BoolM1D& value);
};

static const int UTL_CBIT_OVI_MAX_CHANNELS = 640; 
static CBIT_OVI_DRIVER *CBIT_OVIDriver = NULL;

CBIT_OVI_DRIVER::CBIT_OVI_DRIVER()
: UTL_DRIVER( CBIT_OVI_NAME, CBIT_OVI_GENERIC_NAME, CBIT_OVI_VERSION, UTL_DRIVER_TYPE_PHYSICAL ) {
    // register all supported hardware types
    HWTypeCBIT_OVI = RegisterHardwareType( "OVICBIT" ); // name is user visible - should be same as Resource Type
}

void CBIT_OVI_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode ) {
    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode ) { // not in validate mode
        UTL_RESOURCE_DESCRIPTOR *CBIT_OVI_RESOURCE = new UTL_RESOURCE_DESCRIPTOR(
                "OVICBIT",   // Resource Type Name
                8,                         // Channels per board
                1,                         // Resources per channel
                1,                         // Instance Offset
                EVc_CBitPin,               // initial pin type
                UTL::PINTYPE_CBIT_PIN ); 	// supportedPinType

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = HWTypeCBIT_OVI;
        boardInfo.BoardName    = "OVICBIT";
        boardInfo.PartNumber   = "974-0122";
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        CBIT_OVI_RESOURCE->AddHardwareType(HWTypeCBIT_OVI, boardInfo );

        std::vector< std::string > cbitPrefixes;
        cbitPrefixes.push_back( "CBIT" );
        CBIT_OVI_RESOURCE->SetPrefixes( cbitPrefixes );

        RegisterResource( CBIT_OVI_RESOURCE );
    }

    // register  all properties
    RegisterProperty( new CBIT_OVI_PR_OPEN_CLOSE( ) );
	
    // Register the GDT instrument for the hardware type
    RegisterGDTInstrument(new CBIT_OVI_GDT_Instrument(HWTypeCBIT_OVI));
}

// this is called by the driver manager
// need to set OkayToUnload to false in the case of OVI boards
// the input value for OkayToUnload is true
void CBIT_OVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "OCTAL_VI");
}

//
// Process system events
// This needs to be implemented for reset messages and possibly others
// (only physical drivers need to implement, not generic drivers)
//
void CBIT_OVI_DRIVER::ProcessEvent( const UTL_DRIVER_EVENT driver_event ) {
    switch ( driver_event ) {
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST: 
            break;
        case UTL_DRIVER_EVENT_POWER_CYCLED:
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            // initialize HW
            // -- in this case,the CBIT HW is initialized by the OVI driver --
            // initialize property cache to match the hardware
            GetProperty(CBIT_PR_OPEN_CLOSE)->InitializeCache();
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

void CBIT_OVI_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "cbit_ovi.xml" ;

	//  register the first GDT panel for the hardware type
	//
	RegisterPanel( CBIT_OVI_NAME, CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_CBIT_OVI_Link1", xmlFile, "CBIT_OVI", GetHardwareType() ) ); 

}
	
// called when shared library first opened as get_<class name>_driver_instance()
// class name must be lower case
extern "C" UTL_DRIVER* get_cbit_ovi_driver_instance() {
    if ( CBIT_OVIDriver == NULL ) {
        CBIT_OVIDriver = new CBIT_OVI_DRIVER();
    }
    return CBIT_OVIDriver;
}

//--------------------- cbit ovi properties --------------------------------//

CBIT_OVI_PR_OPEN_CLOSE::CBIT_OVI_PR_OPEN_CLOSE( )
: UTL_PROPERTY_BOOL_PM1D( CBIT_PR_OPEN_CLOSE, // property id
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ), // property description
        UTL_CBIT_OVI_MAX_CHANNELS,               // number of instances
        false ) {                                // initial value
}

// override the Write function
void CBIT_OVI_PR_OPEN_CLOSE::Write(const utl_IPinML& pins, const BoolM1D& value) {
    StiVi* ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
    
    UTL_TRACE << "cbit_ovi open_close" << endl;
    utl_IPinMLIter pinIter;
    utl_IRBoolM1DIter valueIter(value, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
        int instance = (*pinIter).GetInstance();
        if( !IsRedundant( instance, *valueIter ) ) {
            VI_RELAY_COMMAND command =  ( *valueIter == true ) ? VI_RELAY_CLOSE  : VI_RELAY_OPEN;
            int slot = (*pinIter).GetBoardSlot();
            int chan = (*pinIter).GetBoardChannel();
            UTL_TRACE << "slot = " << slot << " chan = " << chan << " command = " << (command==VI_RELAY_CLOSE? "close" : "open") << endl;

            ovi->SetCBits(slot, chan, command);    // write to hardware
            SetCache( instance, *valueIter);       // cache results in software
        }
    }
}
