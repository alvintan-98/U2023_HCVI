//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// cbit fx physical driver

#include "UnisonDriver.h"
#include "rtts_stubs.h" // for tr_read_int and tr_write_int
#include "ALL_register_names.h" // for X_TMCBITS
#include "dev/UTLDigitalSupport.h" // for evRead and evWrite
#include "../apps/cbit_int.h"
#include "UTLShadowRegister.h"
#include "target_name.h"

using namespace std;

static const char* CBIT_FX_NAME = "cbit_fx";
static const char* CBIT_FX_GENERIC_NAME = "cbit";
static const char* CBIT_FX_VERSION = BUILD_ID;

class UTL_FX_SHADOW_REGISTER : public UTL_SHADOW_REGISTER_UINT {
private:
    virtual void HardwareWrite(const int sw_reg_index, const unsigned int regValue) const;

public:
    UTL_FX_SHADOW_REGISTER(const int numRegisters) : UTL_SHADOW_REGISTER_UINT(numRegisters) {}
};

void UTL_FX_SHADOW_REGISTER::HardwareWrite(const int sw_reg_index, const unsigned int regValue) const
{
    // multiply tmbd_index by 128 because there are 128 digital channels per tmbd
    tr_write_int(X_TMCBITS, ~( 128 * sw_reg_index ), (0x01000100 | regValue), 0);
}

class CBIT_FX_DRIVER : public UTL_DRIVER {
private:
    int HWTypeCBIT_FX;
    static const int NUM_CBIT_FX_REG;
    UTL_FX_SHADOW_REGISTER *shadowRegisters;
public:
    CBIT_FX_DRIVER();
    virtual ~CBIT_FX_DRIVER();
    // create and register resource and properties
    void Initialize( UTL_DRIVER_MODE driver_mode );
    // handle each event accordingly
    void ProcessEvent( const UTL_DRIVER_EVENT driver_event );
    // use to tell the driver manager the board associated with fxcibits
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
    inline unsigned int GetShadowRegister(int regOffset) { 
        return shadowRegisters->GetRegister(regOffset); }
    inline void SetShadowRegister(int regOffset, unsigned int value) { 
        shadowRegisters->SetRegister(regOffset, value); }
    inline void UpdateHardware() { shadowRegisters->UpdateHardware(); }
};

//
////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
//	Declare the GDT class here to be used up by this physical driver
//

class CBIT_FX_GDT_Instrument : public CBIT_GDT_Instrument
{

public:

	CBIT_FX_GDT_Instrument( int hw_type )  : CBIT_GDT_Instrument( hw_type )
	{ 
		//	printf( "\n *****     Created CBIT_FX_GDT_Instrument : hardware type %d\n", hw_type );
	}

	~CBIT_FX_GDT_Instrument()
	{ }

	virtual	void 	InitializeSpecific( void );

};


// There are 4 hw registers. Each has 16 CBITs. For a total of 64 CBITs.
const int CBIT_FX_DRIVER::NUM_CBIT_FX_REG = 4;


//-------------------- Define Properties --------------------------------------

class CBIT_FX_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D {
public:
    CBIT_FX_PR_OPEN_CLOSE( );
    void Write(const utl_IPinML& pins, const BoolM1D& value);
};

static const int UTL_CBIT_FX_MAX_CHANNELS = 64;
static CBIT_FX_DRIVER *CBIT_FXDriver = NULL;

CBIT_FX_DRIVER::CBIT_FX_DRIVER()
: UTL_DRIVER( CBIT_FX_NAME, CBIT_FX_GENERIC_NAME, CBIT_FX_VERSION, UTL_DRIVER_TYPE_PHYSICAL ) {
    // register all supported hardware types
    HWTypeCBIT_FX = RegisterHardwareType( "FXCBIT" );  // name is user visible - should be same as Resource Type
    // create shadow register object
    shadowRegisters = new UTL_FX_SHADOW_REGISTER(NUM_CBIT_FX_REG);
}

CBIT_FX_DRIVER::~CBIT_FX_DRIVER() {
    delete shadowRegisters;
}

void CBIT_FX_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode ) {
    if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode ) { // not in validate mode
        UTL_RESOURCE_DESCRIPTOR *CBIT_FX_RESOURCE = new UTL_RESOURCE_DESCRIPTOR(
                "FXCBIT",   // Resource Type Name
                16,                       // Channels per board 
                1,                   	  // Resources per channel
                1,                        // Instance Offset
                EVc_CBitPin,              // initial pin type
                UTL::PINTYPE_CBIT_PIN );  // supportedPinType, Channel Offseted

        UTL_RESOURCE_BOARD_INFO boardInfo;
        boardInfo.HardwareType = HWTypeCBIT_FX;
        boardInfo.BoardName    = "FXCBIT";
        boardInfo.PartNumber   = "974-1107";								//	TH_TMBDFX_DIR
        boardInfo.Revision     = "";
        boardInfo.MinVariation = 0;
        boardInfo.MaxVariation = 255;
        CBIT_FX_RESOURCE->AddHardwareType(HWTypeCBIT_FX, boardInfo );

        boardInfo.PartNumber   = "974-1108";								//	TH_TMBDFX_DIR_TMP
        CBIT_FX_RESOURCE->AddHardwareType(HWTypeCBIT_FX, boardInfo );

        boardInfo.PartNumber   = "974-1109";								//	TH_TMBDFX_DIR_REFCLK
        CBIT_FX_RESOURCE->AddHardwareType(HWTypeCBIT_FX, boardInfo );

        boardInfo.PartNumber   = "974-1110";								//	TH_TMBDFX_DIR_TMP_REFCLK
        CBIT_FX_RESOURCE->AddHardwareType(HWTypeCBIT_FX, boardInfo );

        std::vector< std::string > cbitPrefixes;
        cbitPrefixes.push_back( "CBIT" );
        CBIT_FX_RESOURCE->SetPrefixes( cbitPrefixes );

        RegisterResource( CBIT_FX_RESOURCE );
    }
    
    // register  all properties
    RegisterProperty( new CBIT_FX_PR_OPEN_CLOSE( ) );
	
    // Register the GDT instrument for the hardware type
    RegisterGDTInstrument(new CBIT_FX_GDT_Instrument(HWTypeCBIT_FX));
}

// This is called by the driver manager
// Set OkayToUnload to false in the case of FX digital boards
// The input value for OkayToUnload is true
void CBIT_FX_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  // As long as there is a board name that begins with "TH_TMBDFX_DIR" then keep this driver
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "TH_TMBDFX_DIR");
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "TH_TMBDFX_DIR_REFCLK");
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "TH_TMBDFX_DIR_TMP");
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "TH_TMBDFX_DIR_TMP_REFCLK");
}

//
// Process system events
// This needs to be implemented for reset messages and possibly others
// (only physical drivers need to implement, not generic drivers)
//
void CBIT_FX_DRIVER::ProcessEvent( const UTL_DRIVER_EVENT driver_event ) {
    switch ( driver_event ) {
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_START:
            break;
        case UTL_DRIVER_EVENT_END_OF_TEST:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
            break;
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: 
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
            // initialize the shadowRegisters and force the hardware to init as well
            shadowRegisters->Init(true); 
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

void CBIT_FX_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "cbit_fx.xml" ;

	//  register the first GDT panel for the hardware type
	//
	RegisterPanel( CBIT_FX_NAME, CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_FXT_OVI_Link1", xmlFile, "CBIT_FX", GetHardwareType() ) ); 

}
	
// called when shared library first opened as get_<directory name>_driver_instance()
// directory name must match exactly
extern "C" UTL_DRIVER* get_cbit_fx_driver_instance() {
    if ( CBIT_FXDriver == NULL ) {
        CBIT_FXDriver = new CBIT_FX_DRIVER();
    }
    return CBIT_FXDriver;
}

//--------------------- cbit fx properties --------------------------------//

CBIT_FX_PR_OPEN_CLOSE::CBIT_FX_PR_OPEN_CLOSE( )
: UTL_PROPERTY_BOOL_PM1D( CBIT_PR_OPEN_CLOSE, // property id
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | // property description
            UTL_PROPERTY_WITHOUT_READ | 
            UTL_PROPERTY_WITHOUT_GLOBAL_SS), // cannot be read by bus manager for sequences
        UTL_CBIT_FX_MAX_CHANNELS,                // number of instances
        false ) {                                // initial value
}

static unsigned int getFxCbitBitMask(int cbit)
{
    static unsigned int maskLookupTable[] = {
        0x80,       // 0
        0x40,       // 1
        0x20,       // 2
        0x10,       // 3
        0x08,       // 4
        0x04,       // 5
        0x02,       // 6
        0x01,       // 7
        0x800000,   // 8
        0x400000,   // 9
        0x200000,   // 10
        0x100000,   // 11
        0x080000,   // 12
        0x040000,   // 13
        0x020000,   // 14
        0x010000,   // 15
    };
    
    int bitNum = cbit % 16;
    // Check that the index is not out of bounds
    static const int numArrayElements = sizeof(maskLookupTable)/sizeof(int);
    if( bitNum >= numArrayElements ) {
        // TODO: Utl error report
        return 0;
    }

    return maskLookupTable[bitNum];
}
// override the Write function
void CBIT_FX_PR_OPEN_CLOSE::Write(const utl_IPinML& pins, const BoolM1D& value) {
    UTL_TRACE << "cbit_hcovi open_close" << endl;
    utl_IPinMLIter pinIter;
    utl_IRBoolM1DIter valueIter(value, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
        int instance = (*pinIter).GetInstance();
        if( !IsRedundant( instance, *valueIter ) ) {
            int cbit = instance; // already 0 based
            int tmbd_index = cbit / 16; // Each tmbd contains 16-bit cbit data
            unsigned int bit_mask = getFxCbitBitMask(cbit);

            // read current value from shadow
            unsigned int regValue = CBIT_FXDriver->GetShadowRegister(tmbd_index);
            if( *valueIter == true ) {
                // close
                UTL_TRACE << "close fxcbit " << cbit << endl;
                regValue |= bit_mask;
            } else {
                // open
                UTL_TRACE << "open fxcbit " << cbit << endl;
                regValue &= ~bit_mask;
            }
            CBIT_FXDriver->SetShadowRegister(tmbd_index, regValue);
            SetCache( instance, *valueIter);       // update UTL cache
        }
    }

    // update the hardware from the shadow registers
    CBIT_FXDriver->UpdateHardware();
}
