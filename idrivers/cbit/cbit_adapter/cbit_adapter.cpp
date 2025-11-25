//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// cbit EX to HF adapter physical driver

#include "IDrivers.h"  // this is a testscape header - must include before UTL headers

// TODO: temporary workaround - need to remove once header files are fixed
#undef min
#undef max
#undef data_t

#include "UnisonDriver.h"
#include "../apps/cbit_int.h"
#include "UTLShadowRegister.h"
#include "target_name.h"


static const char* CBIT_ADAPT_NAME = "cbit_adapter";
static const char* CBIT_ADAPT_GENERIC_NAME = "cbit";
static const char* CBIT_ADAPT_VERSION = BUILD_ID;

class UTL_ADAPT_SHADOW_REGISTER : public UTL_SHADOW_REGISTER_UCHAR {
private:
    virtual void HardwareWrite(const int sw_reg_index, const unsigned char regValue) const;
    int hwRegLookup(const int hw_reg_offset) const;
public:
    UTL_ADAPT_SHADOW_REGISTER(const int numRegisters) : UTL_SHADOW_REGISTER_UCHAR(numRegisters) {}
};

void UTL_ADAPT_SHADOW_REGISTER::HardwareWrite(const int sw_reg_index, const unsigned char regValue) const
{
    int hw_reg_index = hwRegLookup( sw_reg_index );
    if (hw_reg_index == -1) {
        return;
    }
    StiIDriver::WriteDutBusRegister( hw_reg_index, regValue);
}

// Translates as follows:
// Input   0 1 2 3  4  5  6  7
// Output  3 4 5 6 12 13 14 15
int UTL_ADAPT_SHADOW_REGISTER::hwRegLookup(const int hw_reg_offset) const
{
    static int hwLookupTable[] = {3, 4, 5, 6, 12, 13, 14, 15};
    
    // Check that the index is not out of bounds
    static const int numArrayElements = sizeof(hwLookupTable)/sizeof(int);
    if( hw_reg_offset >= numArrayElements ) {
        // TODO: Utl error report
        return -1;
    }

    return hwLookupTable[hw_reg_offset];
 }


class CBIT_ADAPT_DRIVER : public UTL_DRIVER {
private:
    int HWTypeCBIT_ADAPT;
    static const int NUM_CBIT_ADAPT_REG;
    UTL_ADAPT_SHADOW_REGISTER *shadowRegisters;
public:
    CBIT_ADAPT_DRIVER();
    ~CBIT_ADAPT_DRIVER();
    // create and register resource and properties
    void Initialize( UTL_DRIVER_MODE driver_mode );
    // handle each event accordingly
    void ProcessEvent( const UTL_DRIVER_EVENT driver_event );
    // use to tell the driver manager the board associated with adapter cbits
    void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
    inline unsigned char GetShadowRegister(int regOffset) { 
        return shadowRegisters->GetRegister(regOffset); }
    inline void SetShadowRegister(int regOffset, unsigned char value) { 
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

class CBIT_ADAPT_GDT_Instrument : public CBIT_GDT_Instrument
{

public:

	CBIT_ADAPT_GDT_Instrument( int hw_type )  : CBIT_GDT_Instrument( hw_type )
	{ 
		//	printf( "\n *****     Created CBIT_ADAPT_GDT_Instrument : hardware type %d\n", hw_type );
	}

	~CBIT_ADAPT_GDT_Instrument()
	{ }

	virtual	void 	InitializeSpecific( void );

};

// There are 8 hw registers. Each has 8 bits. For a total of 64 CBITs.
const int CBIT_ADAPT_DRIVER::NUM_CBIT_ADAPT_REG = 8;

//-------------------- Define Properties --------------------------------------

class CBIT_ADAPT_PR_OPEN_CLOSE : public UTL_PROPERTY_BOOL_PM1D {
public:
    CBIT_ADAPT_PR_OPEN_CLOSE( );
    void Write(const utl_IPinML& pins, const BoolM1D& value);
};

static const int UTL_CBIT_ADAPT_MAX_CHANNELS = 64;
static CBIT_ADAPT_DRIVER *CBIT_ADAPTDriver = NULL;

CBIT_ADAPT_DRIVER::CBIT_ADAPT_DRIVER() :
		UTL_DRIVER( CBIT_ADAPT_NAME, CBIT_ADAPT_GENERIC_NAME, CBIT_ADAPT_VERSION, UTL_DRIVER_TYPE_PHYSICAL )
{
    // register all supported hardware types
    //	HWTypeCBIT_ADAPT = RegisterHardwareType( CBIT_ADAPT_NAME );
    HWTypeCBIT_ADAPT = RegisterHardwareType( "CBIT" );
    // create shadow register object
    shadowRegisters = new UTL_ADAPT_SHADOW_REGISTER(NUM_CBIT_ADAPT_REG);
}

CBIT_ADAPT_DRIVER::~CBIT_ADAPT_DRIVER()
{
	delete shadowRegisters;
}

void CBIT_ADAPT_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode ) 
{
	if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )   // not in validate mode
	{
		UTL_RESOURCE_BOARD_INFO	boardInfo;
		int idx = GetResourceManager()->GetResourceType( "CBIT" );		//	originally registered by default by ResourceManager
		if ( idx != -1 )
		{
			UTL_RESOURCE_DESCRIPTOR *resource = GetResourceManager()->GetDescriptorByIndex( idx );
			if ( resource != NULL )
			{
				boardInfo.HardwareType = HWTypeCBIT_ADAPT;
				boardInfo.BoardName    = "CBIT";
				boardInfo.PartNumber   = "974-3230"; //~~~ MSRF_EX_HF_ADAPTER
				boardInfo.Revision     = "";
				boardInfo.MinVariation = 0;
				boardInfo.MaxVariation = 255;
				resource->AddHardwareType( HWTypeCBIT_ADAPT, boardInfo );

				std::vector< std::string > cbitPrefixes;
				cbitPrefixes.push_back( "CBIT" );
				resource->SetPrefixes( cbitPrefixes );

				GetResourceManager()->RegisterDescriptor( resource );
			}
		}
		else {
			UTL_RESOURCE_DESCRIPTOR *CBIT_ADAPT_RESOURCE = new UTL_RESOURCE_DESCRIPTOR(
                "CBIT",			// Resource Type Name
                UTL_CBIT_ADAPT_MAX_CHANNELS,    // Channels per board
                1,                         		// Resources per channel
                1,                         		// Instance Offset
                EVc_CBitPin,               		// initial pin type
                UTL::PINTYPE_CBIT_PIN ); 		// supportedPinType, Channel Offseted

			boardInfo.HardwareType = HWTypeCBIT_ADAPT;
			boardInfo.BoardName    = "CBIT";
			boardInfo.PartNumber   = "974-3230"; //~~~ MSRF_EX_HF_ADAPTER
			boardInfo.Revision     = "";
			boardInfo.MinVariation = 0;
			boardInfo.MaxVariation = 255;
			CBIT_ADAPT_RESOURCE->AddHardwareType( HWTypeCBIT_ADAPT, boardInfo );

			std::vector< std::string > cbitPrefixes;
			cbitPrefixes.push_back( "CBIT" );
			CBIT_ADAPT_RESOURCE->SetPrefixes( cbitPrefixes );

			RegisterResource( CBIT_ADAPT_RESOURCE );
    }
	}

	// register  all properties
	RegisterProperty( new CBIT_ADAPT_PR_OPEN_CLOSE( ) );

	// Register the GDT instrument for the hardware type
	RegisterGDTInstrument(new CBIT_ADAPT_GDT_Instrument(HWTypeCBIT_ADAPT));
}

// This is called by the driver manager
// Need to set OkayToUnload to false in the case of an adapter board
// The input value for OkayToUnload is true
void CBIT_ADAPT_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, "EX_HF_ADAPTER");
}

//
// Process system events
// This needs to be implemented for reset messages and possibly others
// (only physical drivers need to implement, not generic drivers)
//
void CBIT_ADAPT_DRIVER::ProcessEvent( const UTL_DRIVER_EVENT driver_event ) {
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

void CBIT_ADAPT_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "cbit_adapter.xml" ;

	//  register the first GDT panel for the hardware type
	//
	//	RegisterPanel( CBIT_ADAPT_NAME, CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_CBIT_ADAPT_Link1", xmlFile, "CBIT", GetHardwareType() ) ); 
	RegisterPanel( "CBIT", CBIT_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_CBIT_ADAPT_Link1", xmlFile, "CBIT", GetHardwareType() ) ); 

}
	
// called when shared library first opened as get_<directory name>_driver_instance()
// directory name must match exactly
extern "C" UTL_DRIVER* get_cbit_adapter_driver_instance() {
    if ( CBIT_ADAPTDriver == NULL ) {
        CBIT_ADAPTDriver = new CBIT_ADAPT_DRIVER();
    }
    return CBIT_ADAPTDriver;
}

//--------------------- cbit adapt properties --------------------------------//

CBIT_ADAPT_PR_OPEN_CLOSE::CBIT_ADAPT_PR_OPEN_CLOSE( )
: UTL_PROPERTY_BOOL_PM1D( CBIT_PR_OPEN_CLOSE, // property id
        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_READ), // property description
        UTL_CBIT_ADAPT_MAX_CHANNELS,               // number of instances
        false ) {                                // initial value
}

// override the Write function
void CBIT_ADAPT_PR_OPEN_CLOSE::Write(const utl_IPinML& pins, const BoolM1D& value) {
    UTL_TRACE << "cbit_adapt open_close" << endl;

    utl_IPinMLIter pinIter;
    utl_IRBoolM1DIter valueIter(value, pinIter);
    
    for (pinIter = pins.Begin(); !pinIter.End(); pinIter++) {
        int instance = (*pinIter).GetInstance();
        if( !IsRedundant( instance, *valueIter ) ) {
            int cbit = instance; // already 0 based
            // Each hardware reg_index contains one byte of information
            int sw_reg_index = cbit/8;
            unsigned char bitMask = 1 << (cbit % 8);
            // read current value from shadow
            unsigned char regValue = CBIT_ADAPTDriver->GetShadowRegister(sw_reg_index);
            if( *valueIter == true ) {
                // close - set bit in register
                UTL_TRACE << "close adapt " << cbit << endl;
                regValue |= bitMask;
            } else {
                // open - clear bit in register
                UTL_TRACE << "open adapt " << cbit << endl;
                regValue &= ~bitMask;
            }
            // update shadow
            CBIT_ADAPTDriver->SetShadowRegister(sw_reg_index, regValue);
            SetCache( instance, *valueIter);       // update UTL cache
        }
    }

    // update the hardware from the shadow registers
    CBIT_ADAPTDriver->UpdateHardware();
}
