//
// awghr.cpp
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-03-02 jfulco
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
#include <cmath>

// unison
#include "UnisonDriver.h"
#include "UTLConnectionManager.h"
#include "awghr.h"
#include "target_name.h"

// IDrivers
#include "DspHr/AwgHr.h"
#include "DspHr/AwgHrIDriver.h"
#include "InitTester.h"

#include "xseries_awghr/AWGHRGlobals.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// Define to enable AWGHR tracing, 
//#define TRACE_AWGHR                                        1          

// Macro for SetCache - sets cache for all shared hw resources
#define SET_CACHE_4(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffC );                     \
        for (int ii= 0; ii<4; ii++) Property->SetCache( firstInstance+ii, Value);    \
    }                                                                                \
)

#define SET_CACHE_8(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffff8 );                     \
        for (int ii= 0; ii<8; ii++) Property->SetCache( firstInstance+ii, Value);    \
    }                                                                                \
)

#define SET_CACHE_2(Property, Instance, Value)                                       \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffE );                     \
        for (int ii= 0; ii<2; ii++) Property->SetCache( firstInstance+ii, Value);    \
    }                                                                                \
)

// Macro for SetCacheDirty - sets cache for all shared hw resources
#define SET_CACHE_DIRTY_4(Property, Instance)                                        \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffffC );                     \
        for (int ii= 0; ii<4; ii++) Property->SetCacheDirty( firstInstance+ii);      \
    }                                                                                \
)

#define SET_CACHE_DIRTY_8(Property, Instance)                                        \
(                                                                                    \
    {                                                                                \
        int firstInstance = ( Instance & 0xfffffff8 );                     \
        for (int ii= 0; ii<8; ii++) Property->SetCacheDirty( firstInstance+ii);      \
    }                                                                                \
)


static AWGHR_DRIVER* AWGHRDriver = NULL;
static UTL_PROPERTY_MANAGER* AWGHRPropertyManager = NULL;
static unsigned abusConnectionID = 0; // used for abus connection management
UTL_DELAY_MANAGER    *DelayManager = UTL_DELAY_MANAGER::GetDelayManager();


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//	GDT CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
// Define the GDT class here to be used up by this physical driver
//

class AWGHR_GDT_Instrument : public DSP_GDT_Instrument
{

public:

	AWGHR_GDT_Instrument( int hw_type )  : DSP_GDT_Instrument( hw_type )
	{ 
		//	printf( "\n *****     Created AWGHR_GDT_Instrument : hardware type %d\n", hw_type );
	}

	~AWGHR_GDT_Instrument()
	{ }

	virtual	void 	InitializeSpecific( void );

};


void AWGHR_GDT_Instrument::InitializeSpecific( void )
{
	const	char	*xmlFile = "AwgHR.xml" ;

	//	printf( "\n *****     Initialize Specific AWGHR_GDT_Instrument\n" );

	//
	//	register the GDT panel for the hardware type
	//
	RegisterPanel( "awghr", DSP_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_AWGHR_Link", xmlFile, "awghr", GetHardwareType() ) ); 

	//
 	//	register the all possible enum values for this physical GDT instrument
	//
	//	force types
	//
	//	StringS1D 	forceTypes( 2 ) ;
	//	forceTypes[ 0 ] = "VI_FORCE_V";
	//	forceTypes[ 1 ] = "VI_FORCE_I";
	//	LoadEnums( VI_GDT_PR_FORCE_TYPE, forceTypes );

#if 0
	//	connect paths enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 			0,	"VI_TO_DUT",  			VI_TO_DUT );				//	DUT
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 			1,	"VI_TO_COAX1",  		VI_TO_COAX1 );				//	COAX1
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 			2,	"VI_DISCONNECTED",		VI_DISCONNECTED );			//	DISCONNECTED
#endif

	//	connect mode enums
	//
	LoadEnum( DSP_GDT_PR_CONNECT_MODE_DUT, 		0,	"DSP_MODE_SE",  		DSP_MODE_SE );
	LoadEnum( DSP_GDT_PR_CONNECT_MODE_DUT, 		1,	"DSP_MODE_DIFF",  		DSP_MODE_DIFF );

	LoadEnum( DSP_GDT_PR_CONNECT_MODE_COAX1, 	0,	"DSP_MODE_SE",  		DSP_MODE_SE );
	LoadEnum( DSP_GDT_PR_CONNECT_MODE_COAX1, 	1,	"DSP_MODE_DIFF",  		DSP_MODE_DIFF );

	//	connect method enums
	//
	LoadEnum( DSP_GDT_PR_CONNECT_METHOD, 		0,	"CONNECT_REPLACE",  	CONNECT_REPLACE );
	LoadEnum( DSP_GDT_PR_CONNECT_METHOD, 		1,	"CONNECT_ADD",  		CONNECT_ADD );

	//	configuration enums
	//
	LoadEnum( DSP_GDT_PR_CONFIGURATION, 		0,	"DSP_CONFIG_DIRECT",	DSP_CONFIG_DIRECT );

	//	connect DZ mode enums
	//
	LoadEnum( DSP_GDT_PR_CONNECT_DZ, 			0,	"DSP_DZ_LOCAL",			DSP_DZ_LOCAL );				//	LOCAL and REMOTE
	LoadEnum( DSP_GDT_PR_CONNECT_DZ, 			1,	"DSP_DZ_REMOTE",		DSP_DZ_REMOTE );

	//	offset mode enums
	//
	LoadEnum( DSP_GDT_PR_OFFSET_MODE, 			0,	"DSP_OFFSET_INTERNAL",	DSP_OFFSET_INTERNAL );		//	OFFSET_INTERNAL only

	//	resolution mode enums
	//
	LoadEnum( DSP_GDT_PR_RESOLUTION, 			0,	"DSP_RESOLUTION_HR",	DSP_RESOLUTION_HR );		//	RESOLUTION_HR only

#if 0
	//	filter type enums
	//
	LoadEnum( DSP_GDT_PR_WAVEFORM_BAND_REJECT,	0,	"DSP_FILTER_BYPASS",	DSP_FILTER_BYPASS );		//	BYPASS only
#endif

	LoadEnum( DSP_GDT_PR_WAVEFORM_FILTER_TYPE,	0,	"DSP_FILTER_BYPASS", 	DSP_FILTER_BYPASS );
	LoadEnum( DSP_GDT_PR_WAVEFORM_FILTER_TYPE,	1,	"DSP_FILTER_LOW_PASS", 	DSP_FILTER_LOW_PASS );
	LoadEnum( DSP_GDT_PR_WAVEFORM_FILTER_TYPE,	2,	"DSP_FILTER_BANDPASS", 	DSP_FILTER_BANDPASS );
	LoadEnum( DSP_GDT_PR_WAVEFORM_FILTER_TYPE,	3,	"DSP_FILTER_NOISE", 	DSP_FILTER_NOISE );

	//	clock type enums
	//
	LoadEnum( DSP_GDT_PR_CLOCK_SOURCE,			0, "DSP_CLOCK_INTERNAL",	DSP_CLOCK_INTERNAL );
	LoadEnum( DSP_GDT_PR_CLOCK_SOURCE,			1, "DSP_CLOCK_SYNCBUS",		DSP_CLOCK_SYNCBUS );

	LoadEnum( DSP_GDT_PR_CLOCK_REFERENCE,		0, "DSP_CLOCK_REF_AUTO",	DSP_CLOCK_REF_AUTO );		//	REF AUTO only

	//	output clock enums
	//
	LoadEnum( DSP_GDT_PR_OUTPUT_CLOCK_MODE,		0, "DSP_CLOCK_MODE_OFF",	DSP_CLOCK_MODE_OFF );
	LoadEnum( DSP_GDT_PR_OUTPUT_CLOCK_MODE,		1, "DSP_CLOCK_MODE_SINE",	DSP_CLOCK_MODE_SINE );
	LoadEnum( DSP_GDT_PR_OUTPUT_CLOCK_MODE,		2, "DSP_CLOCK_MODE_SQUARE",	DSP_CLOCK_MODE_SQUARE );

	//	start trigger enums
	//
	LoadEnum( DSP_GDT_PR_TRIGGER_START_STATE,	0, "CONNECT_OFF",			CONNECT_OFF );
	LoadEnum( DSP_GDT_PR_TRIGGER_START_STATE,	1, "CONNECT_ON",			CONNECT_ON );

	LoadEnum( DSP_GDT_PR_TRIGGER_START_EVENT,	0, "DSP_TRIGGER_RISING",	DSP_TRIGGER_RISING );		//	TRIGGER RISING only

	LoadEnum( DSP_GDT_PR_TRIGGER_START_SOURCE,	0, "DSP_TRIGGER_SYNCBUS",	DSP_TRIGGER_SYNCBUS );		//	TRIGGER SYNCBUS only
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PROPERTY CLASSES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ATOMIC PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONFIGURATION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONFIGURATION : public UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>
{
  public:

    // constructor
    UTL_AWGHR_PR_CONFIGURATION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG> (property_id, description, maxResourcesPerBucket, DSP_CONFIG_DIRECT)
    {
      AddConstraint(DSP_CONFIG_DIRECT);
      AddConstraint(DSP_CONFIG_NULL);
    }

    // write (empty version needed to prevent saving to cache)
    void Write(const utl_IPinML& pins, const DSPConfigM1D& config)
    {
    }
};

static UTL_AWGHR_PR_CONFIGURATION* AWGHRConfiguration = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONNECT_MODE_DUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONNECT_MODE_DUT : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGHR_PR_CONNECT_MODE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResourcesPerBucket, DSP_MODE_SE)
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_AWGHR_PR_CONNECT_MODE_DUT* AWGHRConnectModeDUT = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONNECT_MODE_ABUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONNECT_MODE_ABUS : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGHR_PR_CONNECT_MODE_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResourcesPerBucket, DSP_MODE_SE)
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_AWGHR_PR_CONNECT_MODE_ABUS* AWGHRConnectModeABUS = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONNECT_MODE_COAX1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONNECT_MODE_COAX1 : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE>
{
  public:

    // constructor
    UTL_AWGHR_PR_CONNECT_MODE_COAX1(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_MODE> (property_id, description, maxResourcesPerBucket, DSP_MODE_SE)
    {
      // add valid connection modes: differential and single ended
      AddConstraint(DSP_MODE_SE);
      AddConstraint(DSP_MODE_DIFF);
    }
};

static UTL_AWGHR_PR_CONNECT_MODE_COAX1* AWGHRConnectModeCOAX1 = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONNECT_STATE_DUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONNECT_STATE_DUT : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHR_PR_CONNECT_STATE_DUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResourcesPerBucket, CONNECT_OFF)
    {
      // add valid connection paths: DUT, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHR_PR_CONNECT_STATE_DUT* AWGHRConnectStateDUT = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONNECT_STATE_ABUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHR_PR_CONNECT_STATE_ABUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResourcesPerBucket, CONNECT_OFF)
    {
      // add valid connection paths: ABUS, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHR_PR_CONNECT_STATE_ABUS* AWGHRConnectStateABUS = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONNECT_STATE_COAX1
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONNECT_STATE_COAX1 : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHR_PR_CONNECT_STATE_COAX1(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResourcesPerBucket, CONNECT_OFF)
    {
      // add valid connection paths: COAX1, analog bus and auxiliary
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
};

static UTL_AWGHR_PR_CONNECT_STATE_COAX1* AWGHRConnectStateCOAX1 = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONNECT_DZ
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONNECT_DZ : public UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_DZ_MODE>
{
  public:

    // constructor
    UTL_AWGHR_PR_CONNECT_DZ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_CONNECT_DZ_MODE> (property_id, description, maxResourcesPerBucket, DSP_DZ_LOCAL)
    {
      AddConstraint( DSP_DZ_LOCAL );
      AddConstraint( DSP_DZ_REMOTE );
    }

    // validate path and mode
	//
    bool Validate (const utl_IPinML& pins, DSPConnectDZModeM1D const &value) const
    {
		utl_IPinMLIter ipin;
        utl_IREnumM1DIter dzModeIter ( value, ipin );
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			// get instance
			//
			int instance = (*ipin).GetInstance();
			if ( *dzModeIter == DSP_DZ_REMOTE )  
			{
				//	only P sides can be connected for remote
				//
				if ( (instance & 1) == 1 )
				{
					UTL_ReportError(UTL_ERR_INVALID_PIN, "DZ Remote not available for negative pins", *ipin, "Property", this->GetName(), __FILE__, __LINE__);
					return false;
				}

				//	can only connect remote when mode is SE
				//
				if ( ( ( AWGHRConnectStateDUT->GetCache( instance ) == CONNECT_ON ) 
							&& ( AWGHRConnectModeDUT->GetCache( instance ) != DSP_MODE_SE ) ) ||
					 ( ( AWGHRConnectStateCOAX1->GetCache( instance ) == CONNECT_ON )
					   		&& ( AWGHRConnectModeCOAX1->GetCache( instance ) != DSP_MODE_SE ) ) )
				{
					UTL_ReportError(UTL_ERR_INVALID_PIN, "DZ Remote available in SE mode only", *ipin, "Property", this->GetName(), __FILE__, __LINE__);
					return false;
				}
			}
		}
		return true;
	}

	void Write(utl_IPinML const &pins, DSPConnectDZModeM1D const &value)
	{
		// loop pins
		//
		utl_IPinMLIter ipin;
		utl_IREnumM1DIter dzModeIter ( value, ipin );
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			// get instance
			//
			int instance = (*ipin).GetInstance();

			// check for redundancy
			//
			if ( this->IsRedundant (instance, *dzModeIter ) )
			{
				continue;		//	nothing to do here - go on
			}

			bool positive = ((instance % 2) == 0);

			AWGHR_CONNECTIONTYPE dutConn	= AWGHR_CONNECTIONTYPE_MAX;
			ConnectStateS 	dutState		= AWGHRConnectStateDUT->GetCache( instance );
			DSPConnectModeS dutMode			= AWGHRConnectModeDUT->GetCache( instance );

			AWGHR_CONNECTIONTYPE coax1Conn	= AWGHR_CONNECTIONTYPE_MAX;
			ConnectStateS 	coax1State		= AWGHRConnectStateCOAX1->GetCache( instance );
			DSPConnectModeS coax1Mode		= AWGHRConnectModeCOAX1->GetCache( instance );
				 
			if ( dutState == CONNECT_ON )
			{
				if ( dutMode == DSP_MODE_SE )
				{
					if ( positive )
					{
						if ( *dzModeIter == DSP_DZ_REMOTE )
						{
							dutConn = AWGHR_SINGLE_ENDED_POS_REM;
						}
						else
						{
							dutConn = AWGHR_SINGLE_ENDED_POS_LOC;
						}
					}
					else
					{
						dutConn = AWGHR_SINGLE_ENDED_NEG;
					}
				}
				else
				{
					dutConn = AWGHR_DIFFERENTIAL;
				}

				// make connection
				//
				AwgHrConnect( (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), dutConn );
			}

			if ( coax1State == CONNECT_ON )
			{
				if ( coax1Mode == DSP_MODE_SE )
				{
					if ( positive )
					{
						if ( *dzModeIter == DSP_DZ_REMOTE )
						{
							coax1Conn = AWGHR_AUX_SINGLE_ENDED_POS_REM;
						}
						else
						{
							coax1Conn = AWGHR_AUX_SINGLE_ENDED_POS_LOC;
						}
					}
					else
					{
						coax1Conn = AWGHR_AUX_SINGLE_ENDED_NEG;
					}
				}
				else
				{
					coax1Conn = AWGHR_AUX_DIFFERENTIAL;
				}

				// make connection
				//
				AwgHrConnect( (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), coax1Conn );
			}

			// cache path and mode
			//
			this->SetCache( instance, *dzModeIter );
		}
	}

};

static UTL_AWGHR_PR_CONNECT_DZ *AWGHRConnectDZ = NULL;


//-------------------------------------------------------------------------------
//  UTL_AWGHR_PR_ABUS_CONNECT_QUERY
//-------------------------------------------------------------------------------

class UTL_AWGHR_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    UTL_AWGHR_PR_ABUS_CONNECT_QUERY (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML(propertyId, description)
        {}

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value); 
};


void UTL_AWGHR_PR_ABUS_CONNECT_QUERY::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    utl_IPinMLIter   piter;

    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance   = (*piter).GetInstance();
        UINT channel   = (*piter).GetBoardChannel();
        UINT slot      = (*piter).GetBoardSlot();
        SITE site      = (*piter).GetSite();
        int  pin_index = (*piter).GetPinIndex();

        if (SYS_PATH_INSTRUMENT == query.Path)
        {
            if ( SYS_DSP_MODE_SE == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 2;
                int chanType = instance % 4;
                if (chanType == 0)        // OddPos
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1;
                else if (chanType == 1)  // OddNeg 
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_2;
                else if (chanType == 2)  // EvenPos 
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_3;
                else if (chanType == 3)  // EvenNeg 
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_4;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
                query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
                query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
            }
            else if ( SYS_DSP_MODE_DIFF == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 2;
                int chanType = instance % 4;
                if (chanType == 0 || chanType == 1 )        // Odd
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_1 | UTL_ABUS_2;
                else  // chanType == 2 || chanType == 3   Even
                    query.ConnectionPoints[site][pin_index][0] = UTL_ABUS_3 | UTL_ABUS_4;
                query.ConnectionID[site][pin_index][0] = ++abusConnectionID;
                query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF | UTL_CALBUS_LF;
                query.ConnectionID[site][pin_index][1] = ++abusConnectionID;
            }
    		else
            {
        		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Mode Specified",  
                        NO_SITES, UTL_VOID, __FILE__, __LINE__); 
        		return;
    		}
        }
        else
    	{
        	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid ABUS Connect Path Specified",  
                        NO_SITES, UTL_VOID, __FILE__, __LINE__); 
	        return;
    	}
    }

    return;
}

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
////////////////////////////////////////////////////////////////////////////////

class UTL_AWGHR_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:    
    UTL_AWGHR_PR_ABUS_CONNECT_SETUP (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION description) :
            UTL_PROPERTY_STRUCT_PINML (propertyId, description)
        {}
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
};

bool UTL_AWGHR_PR_ABUS_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    if ( (SYS_DSP_MODE_SE == setup.Mode)
         || (SYS_DSP_MODE_DIFF == setup.Mode) )
    {
      // valid mode for AWGHR
      return true;
    }
    
    return false;
}

bool UTL_AWGHR_PR_ABUS_CONNECT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    if ( (SYS_DSP_MODE_SE == setup.Mode)
         || (SYS_DSP_MODE_DIFF == setup.Mode) )
    {
      // valid mode for AWGHR
      return true;
    }
    
    return false;
}

void UTL_AWGHR_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    int              num_pins = pins.GetNumPins();
    utl_IPinMLIter   piter;

    SITE             site;
    int              instance  = 0;
    int              pin_index = 0;
    UINT             channel   = 0;
    UINT             slot      = 0;
    UINT             points    = 0;

    AWGHR_CONNECTIONTYPE connectionType = AWGHR_CONNECTIONTYPE_MAX;

    
#ifdef TRACE_AWGHR
    const char *     ctype;    // used for debug messages
#endif

    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

#ifdef TRACE_AWGHR
    printf( "TRACE[AWGHR] => _PR_ABUS_CONNECT_SETUP::Write");
    printf ("  %s %d pins  ", (setup.Task == UTL_ABUS_CONNECT_TASK) ? "Connect" : "Disconnect", num_pins);
    printf (" Path: 0x%x, Mode: 0x%x\n", (int)setup.Path, (int)setup.Mode);
    
    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        instance = (*piter).GetInstance();
        channel = (*piter).GetBoardChannel();
        slot = (*piter).GetBoardSlot();
        pin_index = (*piter).GetPinIndex();
        site = (*piter).GetSite();
        printf ("TRACE[AWGHR] => ConnectionID[Site %d][%d] = %d  instance = %d, channel = %d, slot = %d\n",site, pin_index,
                setup.ConnectionID[site][pin_index], instance, channel, slot);
    }
#endif

    if ( SYS_PATH_INSTRUMENT == setup.Path )
    {
        if (setup.Task == UTL_ABUS_CONNECT_TASK)
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance  = (*piter).GetInstance();
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];
                bool positive = ((instance % 2) == 0);
                switch (setup.Mode)
                {
                    case SYS_DSP_MODE_SE:
                        if ( positive)
                        {
                            #ifdef TRACE_AWGHR
                            ctype          = "AWGHR_ANA_SINGLE_ENDED_POS_LOC";
                            #endif
                            connectionType =  AWGHR_ANA_SINGLE_ENDED_POS_LOC; 
                        }
                        else 
                        {
                            #ifdef TRACE_AWGHR
                            ctype          = "AWGHR_ANA_SINGLE_ENDED_NEG";
                            #endif
                            connectionType =  AWGHR_ANA_SINGLE_ENDED_NEG;
                        }
                        break;
                    case SYS_DSP_MODE_DIFF:
                        #ifdef TRACE_AWGHR
                        ctype          = "AWGHR_ANA_DIFFERENTIAL";
                        #endif
                        connectionType =  AWGHR_ANA_DIFFERENTIAL;
                        break;
                    default:
                        #ifdef TRACE_AWGHR
                        ctype = " Huh???";   // if validate properly, should never happen
                        #endif
                        break;
                }

				// check if calbus is to be used
				if (points == (UTL_CALBUS_HF | UTL_CALBUS_LF))
				{
				  switch (setup.Mode)
				  {
					case SYS_DSP_MODE_SE:
					  if ( positive)
					  {
						connectionType =  AWGHR_CAL_SINGLE_ENDED_POS_LOC;
					  }
					  else 
					  {
						connectionType =  AWGHR_CAL_SINGLE_ENDED_NEG;
					  }
					  break;
					case SYS_DSP_MODE_DIFF:
					  connectionType =  AWGHR_CAL_DIFFERENTIAL;
					  break;
					default:
					  break;
				  }
				}
                // call AwgHrConnect() in legacy driver
                
                AwgHrConnect( slot,channel, connectionType );

                // save to appropriate cache
                if (setup.Mode == SYS_DSP_MODE_DIFF)
                {
                    SET_CACHE_2(AWGHRConnectStateABUS, instance, CONNECT_ON);
                    SET_CACHE_2(AWGHRConnectModeABUS,  instance, DSP_MODE_DIFF);
                }
                else
                {
                    AWGHRConnectStateABUS->SetCache(instance, CONNECT_ON);
                    AWGHRConnectModeABUS->SetCache(instance, DSP_MODE_SE);
                }
            }
        }
        else  //UTL_ABUS_DISCONNECT_TASK
        {
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance  = (*piter).GetInstance();
                site      = (*piter).GetSite();
                pin_index = (*piter).GetPinIndex();
                channel   = (*piter).GetBoardChannel();
                slot      = (*piter).GetBoardSlot();
                points    = setup.ConnectionPoints[site][pin_index];

                AwgHrDisconnect(slot, channel);

                #ifdef TRACE_AWGHR
                printf("TRACE[AWGHR] => Calling AwgHrDisconnect(slot=%d, channel=%d)\n", slot, channel);
                #endif
                SET_CACHE_2(AWGHRConnectStateABUS, instance, CONNECT_OFF);
            }
        }
    }
    DelayManager->QueueSystemDelay (1e-3);
    return;
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_RESOLUTION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_RESOLUTION : public UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION>
{
  public:

    // constructor
    UTL_AWGHR_PR_RESOLUTION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_RESOLUTION>( property_id, description, maxResourcesPerBucket, DSP_RESOLUTION_HR )
    {
      AddConstraint( DSP_RESOLUTION_HR );
    }
};

static UTL_AWGHR_PR_RESOLUTION* AWGHRResolution = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_DUT_IMPEDANCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_DUT_IMPEDANCE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_DUT_IMPEDANCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_FLOAT_PM1D( property_id, description, maxResourcesPerBucket, FLT_MAX )
    {
    }

    // get constraints
	//
    void GetConstraints(double& mini, double& maxi) const
    {
      mini = FLT_MAX;
      maxi = FLT_MAX;
    }
};

static UTL_AWGHR_PR_DUT_IMPEDANCE *AWGHRDutImpedance = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_STATIC_DC
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_STATIC_DC : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_STATIC_DC(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_FLOAT_PM1D( property_id, description, maxResourcesPerBucket, 0.0 )
    {
    }

    // get constraints
	//
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: -6V to +6V
	  //
      mini = -AWGHR_OFFSET_DAC_LIMIT;
      maxi =  AWGHR_OFFSET_DAC_LIMIT;
    }

    // write
	//
    void Write (const utl_IPinML& pins, const FloatM1D &value) 
  	{
		// loop pins
		//
		utl_IPinMLIter ipin;
		utl_IRFloatM1DIter iStaticDC( value, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			// get pin info
			//
			int instance = (*ipin).GetInstance();

			if ( this->IsRedundant( instance, *iStaticDC ) )
			{
				continue;
			}

			AwgHrSetDCOutput( (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), *iStaticDC );

			this->SetCache( instance, *iStaticDC );
		}
	}

};

static UTL_AWGHR_PR_STATIC_DC *AWGHRStaticDC = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_FILTER_TYPE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
  public:

    // constructor
    UTL_AWGHR_PR_FILTER_TYPE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (property_id, description, maxResourcesPerBucket, DSP_FILTER_BYPASS)
    {
      AddConstraint(DSP_FILTER_BYPASS);
      AddConstraint(DSP_FILTER_LOW_PASS);
      AddConstraint(DSP_FILTER_BANDPASS);
      AddConstraint(DSP_FILTER_NOISE);
    }
};

static UTL_AWGHR_PR_FILTER_TYPE* AWGHRFilterType = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_FILTER_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
{
  public:
    // constructor
    UTL_AWGHR_PR_FILTER_FREQUENCY(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResourcesPerBucket, 0.0)
    {
    }

    // get constraints
	//
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0 Hz to 1 MHz
	  //
      mini = 0.0;
      maxi = AWGHR_MAX_FREQUENCY;
    }
};

static UTL_AWGHR_PR_FILTER_FREQUENCY* AWGHRFilterFreq = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_SELECTED_PATTERN_NAME
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_SELECTED_PATTERN_NAME : public UTL_PROPERTY_STRING_PM1D
{
  public:
    // constructor
	UTL_AWGHR_PR_SELECTED_PATTERN_NAME(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
		UTL_PROPERTY_STRING_PM1D (property_id, description, maxResourcesPerBucket, "")
    {
    }

};

static UTL_AWGHR_PR_SELECTED_PATTERN_NAME* AWGHRWaveformName = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_BAND_REJECT_FILTER
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_BAND_REJECT_FILTER : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE>
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_BAND_REJECT_FILTER(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<UTL::DSP_FILTER_TYPE> (property_id, description, maxResourcesPerBucket, DSP_FILTER_BYPASS)
    {
      AddConstraint(DSP_FILTER_BYPASS);
      AddConstraint(DSP_FILTER_BAND_REJECT);
    }
};

static UTL_AWGHR_PR_BAND_REJECT_FILTER* AWGHRBandRejectFilter = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_SAMPLE_CLOCK_SOURCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_SAMPLE_CLOCK_SOURCE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_SOURCE>
{
  public:

    // constructor
    UTL_AWGHR_PR_SAMPLE_CLOCK_SOURCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_SOURCE>( property_id, description, maxResourcesPerBucket, DSP_CLOCK_INTERNAL )
    {
      AddConstraint( DSP_CLOCK_INTERNAL );
      AddConstraint( DSP_CLOCK_SYNCBUS );
    }
};

static UTL_AWGHR_PR_SAMPLE_CLOCK_SOURCE *AWGHRClockSource = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_SMPL_CLK_SRC_SYNCLINE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//

typedef UTL_PROPERTY_INT_PM1D UTL_AWGHR_PR_SMPL_CLK_SRC_SYNCLINE;

static UTL_AWGHR_PR_SMPL_CLK_SRC_SYNCLINE* AWGHRSampleClkSrcSyncLine = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_SAMPLE_CLOCK_REFERENCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_SAMPLE_CLOCK_REF : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_REF>
{
  public:

    // constructor
    UTL_AWGHR_PR_SAMPLE_CLOCK_REF(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_REF>( property_id, description, maxResourcesPerBucket, DSP_CLOCK_REF_AUTO )
    {
      AddConstraint( DSP_CLOCK_REF_AUTO );
    }
};

static UTL_AWGHR_PR_SAMPLE_CLOCK_REF *AWGHRClockReference = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_SAMPLE_CLOCK_SOURCE_SYNCREF
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//

typedef UTL_PROPERTY_STRING_PM1D UTL_AWGHR_PR_SAMPLE_CLOCK_SYNCREF;

static UTL_AWGHR_PR_SAMPLE_CLOCK_SYNCREF *AWGHRClockSyncRef = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_SAMPLE_CLOCK
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_SAMPLE_CLOCK : public  UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_AWGHR_PR_SAMPLE_CLOCK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_STRUCT_PINML( property_id, description ) 
    {
    }

	bool Validate ( const utl_IPinML& pins, 	const UTL_GENERIC_STRUCT& value ) const 
	{ 
		const UTL_DSP_SAMPLE_CLOCK_STRUCT& st = (const UTL_DSP_SAMPLE_CLOCK_STRUCT&)value;

		switch( st.Task )
		{
			case	UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK			:
			{
				DSPClockSourceM1D  clockSource( pins.GetNumPins(), DSPClockSourceM( st.Source ) );
				if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, pins, clockSource ) )
				{
					return false;
				}
				return true;
			}
			case	UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK			:
			{
				DSPClockRefM1D  clockRef( pins.GetNumPins(), DSPClockRefM( st.Reference ) );
				if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, pins, clockRef ) )
				{
					return false;
				}
				return true;
			}
			case	UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK	:
			{
				if ( st.SourceSyncRef.Length() < 1 )
				{
					return false;
				}
				return true;
			}
			case	UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK	:
			{
				return false;
			}
		}
		return false; 
	}

    bool Validate ( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const 
	{ 
		const UTL_DSP_SAMPLE_CLOCK_STRUCT& st = (const UTL_DSP_SAMPLE_CLOCK_STRUCT&)value;

		switch( st.Task )
		{
			case	UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK			:
			{
				if ( ! AWGHRClockSource->Validate( hw_type, DSPClockSourceM(st.Source) ) )
				{
					return false;
				}
				return true;
			}
			case	UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK			:
			{
				if ( ! AWGHRClockReference->Validate( hw_type, DSPClockRefM(st.Reference) ) )
				{
					return false;
				}
				return true;
			}
			case	UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK	:
			{
				if ( st.SourceSyncRef.Length() < 1 )
				{
					return false;
				}
				return true;
			}
			case	UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK	:
			{
				return false;
			}
		}
		return false; 
	}
	
	void Write 	  ( const utl_IPinML& pins, 	const UTL_GENERIC_STRUCT& value ) 
	{
		const UTL_DSP_SAMPLE_CLOCK_STRUCT& st = (const UTL_DSP_SAMPLE_CLOCK_STRUCT&)value;

		switch( st.Task )
		{
			case	UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK			:
			{
				DSPClockSourceM1D  clockSource( pins.GetNumPins(), DSPClockSourceM( st.Source ) );

				utl_IPinMLIter		ipin;
				utl_IREnumM1DIter	iClockSource( clockSource, ipin);
				for (ipin = pins.Begin(); !ipin.End(); ipin++)
				{
					int instance = (*ipin).GetInstance();

					AWGHRClockSource->SetCache(instance, *iClockSource);
				}
        break;
			}
			case	UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK			:
			{
				DSPClockRefM1D  clockRef( pins.GetNumPins(), DSPClockRefM( st.Reference ) );

				utl_IPinMLIter		ipin;
				utl_IREnumM1DIter	iClockRef( clockRef, ipin);
				for (ipin = pins.Begin(); !ipin.End(); ipin++)
				{
					int instance = (*ipin).GetInstance();

					AWGHRClockReference->SetCache(instance, *iClockRef);
				}
        break;
			}
			case	UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK	:
			{
				utl_IPinMLIter		ipin;
                utl_IRIntM1DIter    isyncline(st.SourceSyncLine, ipin);
				for (ipin = pins.Begin(); !ipin.End(); ipin++)
				{
					int instance = (*ipin).GetInstance();

					AWGHRClockSyncRef->SetCache(instance, st.SourceSyncRef);
                    AWGHRSampleClkSrcSyncLine->SetCache((*ipin).GetInstance(), *isyncline);
				}
        break;
			}
			case	UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK	:
			{
        break;
			}
		}
	}	
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_OUT_CLOCK_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHR_PR_OUTPUT_CLOCK_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_MODE>
{
  public:

    // constructor
    UTL_AWGHR_PR_OUTPUT_CLOCK_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<UTL::DSP_CLOCK_MODE>( property_id, description, maxResourcesPerBucket, DSP_CLOCK_MODE_OFF )
    {
      AddConstraint( DSP_CLOCK_MODE_OFF );
      AddConstraint( DSP_CLOCK_MODE_SINE );
      AddConstraint( DSP_CLOCK_MODE_SQUARE );
    }
};

static UTL_AWGHR_PR_OUTPUT_CLOCK_MODE* AWGHROutputClockMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CLOCK_FREQUENCY
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class UTL_AWGHR_PR_OUTPUT_CLOCK_FREQ : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_OUTPUT_CLOCK_FREQ(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_FLOAT_PM1D( property_id, description, maxResourcesPerBucket, 1.0e6 )
    {
    }

    // get constraints
	//
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 1MHz to 25MHz
	  //
      mini =  0.0e6;
      maxi = 25.0e6;		//	~ AWGHR_MAX_FREQUENCY * AWGHR_CLOCK_FACTOR;
    }
};

static UTL_AWGHR_PR_OUTPUT_CLOCK_FREQ* AWGHROutputClockFreq = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_OUTPUT_CLOCK
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_OUTPUT_CLOCK : public  UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_AWGHR_PR_OUTPUT_CLOCK(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_STRUCT_PINML( property_id, description ) 
    {
    }

	bool Validate ( const utl_IPinML& pins, 	const UTL_GENERIC_STRUCT& value ) const
	{
		const UTL_DSP_OUTPUT_CLOCK_STRUCT& st = (const UTL_DSP_OUTPUT_CLOCK_STRUCT&)value;
	
		switch( st.Task )
		{
			case	UTL_DSP_OUTPUT_CLOCK_MODE_TASK :
			{
				DSPClockModeM1D  clockMode( pins.GetNumPins(), DSPClockModeM( st.Mode ) );

				if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_OUTPUT_CLOCK_MODE, pins, clockMode ) || 
					 ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, pins, st.Frequency ) )
				{
					return false;
				}
				return true;
			}
		}
		return false;
	}

    bool Validate ( int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value ) const
	{
		const UTL_DSP_OUTPUT_CLOCK_STRUCT& st = (const UTL_DSP_OUTPUT_CLOCK_STRUCT&)value;

		switch( st.Task )
		{
			case	UTL_DSP_OUTPUT_CLOCK_MODE_TASK :
			{
				if ( ! AWGHROutputClockMode->Validate( hw_type, DSPClockModeM(st.Mode) ) ||
					 ! AWGHROutputClockFreq->Validate( hw_type, st.Frequency[ pin_index ] ) )
				{
					return true;
				}
				return false;
			}
		}
		return false;
	}

	void Write 	  ( const utl_IPinML& pins, 	const UTL_GENERIC_STRUCT& value )
	{
		const UTL_DSP_OUTPUT_CLOCK_STRUCT& st = (const UTL_DSP_OUTPUT_CLOCK_STRUCT&)value;

		switch( st.Task )
		{
			case	UTL_DSP_OUTPUT_CLOCK_MODE_TASK :
			{
				DSPClockModeM1D  clockMode( pins.GetNumPins(), DSPClockModeM( st.Mode ) );

				utl_IPinMLIter		ipin;
				utl_IREnumM1DIter	iClockMode( clockMode, ipin);
				utl_IRFloatM1DIter	iClockFreq( st.Frequency, ipin);
				for (ipin = pins.Begin(); !ipin.End(); ipin++)
				{
					int instance = (*ipin).GetInstance();
					int	slot = (*ipin).GetBoardSlot();
					int	chan = (*ipin).GetBoardChannel();

					if ( AWGHROutputClockMode->IsRedundant( instance, *iClockMode ) &&
						 AWGHROutputClockFreq->IsRedundant( instance, *iClockFreq ) )
					{
						continue;
					}

					//	need to translate
					//
					DSPHR_PCLOCKMODE	dsphrClkMode;
					switch ( *iClockMode )
					{
						case	DSP_CLOCK_MODE_OFF    : { dsphrClkMode = DSPHR_PCLOCK_OFF;    break; }
						case	DSP_CLOCK_MODE_SINE   : { dsphrClkMode = DSPHR_PCLOCK_SINE;   break; }
						case	DSP_CLOCK_MODE_SQUARE : { dsphrClkMode = DSPHR_PCLOCK_SQUARE; break;
						}
					}

					AwgHrSetDutClock( slot, dsphrClkMode, *iClockFreq );

					//	DUT clock handles bnoth channels on the board - deal with it
					//	there are 4 instances - 2P + 2N
					//
					int	idx = ( instance & 0xFFFFFFFC ) + 1; 	//	instance is zero based

					AWGHROutputClockMode->SetCache( idx, *iClockMode );
					AWGHROutputClockFreq->SetCache( idx, *iClockFreq );

					AWGHROutputClockMode->SetCache( idx + 1, *iClockMode );
					AWGHROutputClockFreq->SetCache( idx + 1, *iClockFreq );

					AWGHROutputClockMode->SetCache( idx + 2, *iClockMode );
					AWGHROutputClockFreq->SetCache( idx + 2, *iClockFreq );

					AWGHROutputClockMode->SetCache( idx + 3, *iClockMode );
					AWGHROutputClockFreq->SetCache( idx + 3, *iClockFreq );
				}
        break;
			}
		}
	}

};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_OFFSET_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_OFFSET_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::DSP_OFFSET_MODE>
{
  public:

    // constructor
    UTL_AWGHR_PR_OFFSET_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) : 
			UTL_PROPERTY_ENUM_PM1D<UTL::DSP_OFFSET_MODE>( property_id, description, maxResourcesPerBucket, DSP_OFFSET_INTERNAL ) 
    {
      AddConstraint( DSP_OFFSET_INTERNAL );
    }

};

static UTL_AWGHR_PR_OFFSET_MODE* AWGHROffsetMode = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_OFFSET
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_OFFSET : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_OFFSET(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResourcesPerBucket, 0.0)
    {
    }

    // get constraints
	//
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: -6V to +6V
	  //
      mini = -AWGHR_OFFSET_DAC_LIMIT;
      maxi =  AWGHR_OFFSET_DAC_LIMIT;
    }

    // write
	//
    void Write (const utl_IPinML& pins, const FloatM1D &value) 
  	{
		// loop pins
		//
		utl_IPinMLIter ipin;
		utl_IRFloatM1DIter iOffset( value, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			// get pin info
			//
			int instance = (*ipin).GetInstance();

			if ( this->IsRedundant( instance, *iOffset ) )
			{
				continue;
			}

			// set the offset
			//
			AwgHrSetOffset( (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), *iOffset );

			this->SetCache( instance, *iOffset );
		}
	}

};

static UTL_AWGHR_PR_OFFSET *AWGHROffset = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_LOOP_COUNT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_LOOP_COUNT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_UNSIGNED_PM1D( property_id, description, maxResourcesPerBucket, 0 )
    {
	}

    // get constraints
	//
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const
    {
      // set constraints: 0 to 0x10000
	  //
      mini = 0; // infinite loop
      maxi = 0x10000;
    }
};

static UTL_AWGHR_PR_LOOP_COUNT *AWGHRLoopCount  = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_DIGITAL_GAIN
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_DIGITAL_GAIN : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_DIGITAL_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResourcesPerBucket, 1.0)
    {
    }

    // get constraints
	//
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0 to 1.8
	  //
      mini = 0.0;
      maxi = AWGHR_MAX_GAIN;
    }
};

static UTL_AWGHR_PR_DIGITAL_GAIN *AWGHRDigitalGain = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_GAIN
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_GAIN : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_AWGHR_PR_GAIN(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
	//
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
		// get reference to struct
		//
		const UTL_DSP_GAIN_STRUCT& st =(const UTL_DSP_GAIN_STRUCT&) value;

		switch ( st.Task )
		{
			case	UTL_DSP_GAIN_DIGITAL_TASK :
			case	UTL_DSP_GAIN_NO_TYPE_TASK :
			{
				if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_DIGITAL_GAIN, pins, st.Gain ) )
				{
					return false;
				}
				return true;
			}
		}
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

    // validate (hardware type)
	//
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
		// get reference to struct
		//
		const UTL_DSP_GAIN_STRUCT& st =(const UTL_DSP_GAIN_STRUCT&) value;

		switch ( st.Task )
		{
			case	UTL_DSP_GAIN_DIGITAL_TASK :
			case	UTL_DSP_GAIN_NO_TYPE_TASK :
			{
				if ( ! AWGHRDigitalGain->Validate( hw_type, st.Gain[ pin_index ] ) )
				{
					return false;
				}
				return true;
			}
		}
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;

	}

    // write
	//
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
  	{
		// get reference to struct
		//
		const UTL_DSP_GAIN_STRUCT& st =(const UTL_DSP_GAIN_STRUCT&) value;

		utl_IPinMLIter ipin;
		utl_IRFloatM1DIter iGain( st.Gain, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			int instance = (*ipin).GetInstance();

			if ( AWGHRDigitalGain->IsRedundant( instance, *iGain ) )
			{
				continue;
			}

			AwgHrSetGain( (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), *iGain );

			AWGHRDigitalGain->SetCache( instance, *iGain );
		}
	}

};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_INTERP_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_INTERP_MODE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_INTERP_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_BOOL_PM1D( property_id, description, maxResourcesPerBucket, false )
    {
    }
};

static UTL_AWGHR_PR_INTERP_MODE *AWGHRInterpMode  = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_INTERP_RATIO
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_INTERP_RATIO : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_INTERP_RATIO(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_UNSIGNED_PM1D( property_id, description, maxResourcesPerBucket, 1 )
    {
    }
};

static UTL_AWGHR_PR_INTERP_RATIO *AWGHRInterpRatio  = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_LOW_SAMPLING_MODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_LOW_SAMPLING_MODE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_LOW_SAMPLING_MODE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_BOOL_PM1D( property_id, description, maxResourcesPerBucket, false )
    {
    }
};

static UTL_AWGHR_PR_LOW_SAMPLING_MODE *AWGHRLowSamplingMode  = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_MARKER_STATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_MARKER_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_MARKER_STATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_BOOL_PM1D( property_id, description, maxResourcesPerBucket, false )
    {
    }
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_MARKER1_STATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_MARKER1_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_MARKER1_STATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_BOOL_PM1D( property_id, description, maxResourcesPerBucket, false )
    {
    }
};

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_MARKER2_STATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_MARKER2_STATE : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_MARKER2_STATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_BOOL_PM1D( property_id, description, maxResourcesPerBucket, false )
    {
    }
};

static UTL_AWGHR_PR_MARKER_STATE	*AWGHRMarkerState  = NULL;
static UTL_AWGHR_PR_MARKER1_STATE	*AWGHRMarker1State = NULL;
static UTL_AWGHR_PR_MARKER2_STATE	*AWGHRMarker2State = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_MARKER 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_MARKER : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_MARKER( UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description ) : 
			UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

	// validate
	//
	bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
	{
		const UTL_DSP_MARKER_STRUCT& st =(const UTL_DSP_MARKER_STRUCT&) value;

		// validate tasks
		//
		switch ( st.Task )
		{
			case UTL_DSP_MARKER_ENABLE_TASK		:
			case UTL_DSP_MARKER_DISABLE_TASK	:
			case UTL_DSP_MARKER_READ_TASK		: 
			case UTL_DSP_MARKER_LOAD_TASK     :
			case UTL_DSP_MARKER_CLEAR_TASK		: 
			{
				// validate marker type
				//
				switch ( st.Marker )
				{
					case UTL::DSP_MARKER_1   :
					case UTL::DSP_MARKER_2   :
					case UTL::DSP_MARKER_ALL :
					{
						return true;
					}
				}
				break;
			}
			case UTL_DSP_MARKER_GET_STATE_TASK		: 
			{
				// validate marker type
				//
				switch ( st.Marker )
				{
					case UTL::DSP_MARKER_1   :
					case UTL::DSP_MARKER_2   :
					{
						return true;
					}
				}
				break;
			}
			default :
			{
				// invalid task
				//
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
				return false;
			}
		}
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
    }

	// validate (hardware type)
	//
	bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
	{
		const UTL_DSP_MARKER_STRUCT& st =(const UTL_DSP_MARKER_STRUCT&) value;

		// validate tasks
		//
		switch ( st.Task )
		{
			case UTL_DSP_MARKER_ENABLE_TASK		:
			case UTL_DSP_MARKER_DISABLE_TASK	:
			case UTL_DSP_MARKER_READ_TASK		  : 
			case UTL_DSP_MARKER_LOAD_TASK     :
			case UTL_DSP_MARKER_CLEAR_TASK		: 
			{
				// validate marker type
				//
				switch ( st.Marker )
				{
					case UTL::DSP_MARKER_1   :
					case UTL::DSP_MARKER_2   :
					case UTL::DSP_MARKER_ALL :
					{
						return true;
					}
				}
				break;
			}
			case UTL_DSP_MARKER_GET_STATE_TASK		: 
			{
				// validate marker type
				//
				switch ( st.Marker )
				{
					case UTL::DSP_MARKER_1   :
					case UTL::DSP_MARKER_2   :
					{
						return true;
					}
				}
				break;
			}
			default :
			{
				// invalid task
				//
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
				return false;
			}
		}
		UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of Range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
      }

	// UTL_DSP_MARKER_ENABLE_TASK
	//
	void WriteEnable (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
	{
		// define marker
		//
		bool marker1 = (st.Marker == UTL::DSP_MARKER_1 || st.Marker == DSP_MARKER_ALL);
		bool marker2 = (st.Marker == UTL::DSP_MARKER_2 || st.Marker == DSP_MARKER_ALL);
		DSPHR_MARKERTYPE marker = (marker1 && marker2 ? DSPHR_MARKER_BOTH : (marker1 ? DSPHR_MARKER_1 : DSPHR_MARKER_2));

		utl_IPinMLIter ipin;
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			int instance = (*ipin).GetInstance();

			// redundancy check
			//
			if ( ! ( (marker1 && ! AWGHRMarker1State->IsRedundant(instance, marker1))
				  || (marker2 && ! AWGHRMarker2State->IsRedundant(instance, marker2)) ) )
			{
				continue;
			}

			// enable marker
			//
			if (AwgHrEnableMarker((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), marker) != STISTATUS_OK)
			{
				return;
			}

			// save to cache
			//
			if (marker1)
			{
				AWGHRMarker1State->SetCache(instance, true);
			}
			if (marker2)
			{
				AWGHRMarker2State->SetCache(instance, true);
			}
		}
	}

	// UTL_DSP_MARKER_DISABLE_TASK
	//
	void WriteDisable (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
	{
		// define marker
		bool marker1 = (st.Marker == UTL::DSP_MARKER_1 || st.Marker == DSP_MARKER_ALL);
		bool marker2 = (st.Marker == UTL::DSP_MARKER_2 || st.Marker == DSP_MARKER_ALL);
		DSPHR_MARKERTYPE marker = (marker1 && marker2 ? DSPHR_MARKER_BOTH : (marker1 ? DSPHR_MARKER_1 : DSPHR_MARKER_2));

		utl_IPinMLIter ipin;
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			int instance = (*ipin).GetInstance();

			// redundancy check
			//
			if ( ! ((marker1 && AWGHRMarker1State->IsRedundant(instance, true)) || (marker2 && AWGHRMarker2State->IsRedundant(instance, true)) ) )
			{
				continue;
			}

			// disable driver
			//
			if (AwgHrDisableMarker((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), marker) != STISTATUS_OK)
			{
				return;
			}

			// save to cache
			//
			if (marker1)
			{
				AWGHRMarker1State->SetCache(instance, false);
			}
			if (marker2)
			{
				AWGHRMarker2State->SetCache(instance, false);
			}
		}
	}

	// UTL_DSP_GET_STATE_TASK
	//
	void WriteGetState (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
	{
		utl_IPinMLIter ipin;
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			// save to cache (copy from _1 or _2 properties to base one)
			//
			int instance = (*ipin).GetInstance();
			if ( st.Marker == UTL::DSP_MARKER_1 )
			{
				AWGHRMarkerState->SetCache(instance, AWGHRMarker1State->GetCache(instance) );
			}
			else
			{
				AWGHRMarkerState->SetCache(instance, AWGHRMarker2State->GetCache(instance) );
			}
		}
	}

	// UTL_DSP_MARKER_READ_TASK
	//
	void WriteReadData (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
	{
		// nothing to do
	}

	// UTL_DSP_MARKER_LOAD_TASK
	// HUT and EUT in not implemented
	void WriteLoadMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
	{
	  // get waveform
	  const UTL_DSP_WAVEFORM* waveform = st.Waveform;
	  
	  DSPHR_MARKERTYPE legacyMarker;
	  if (st.Marker == UTL::DSP_MARKER_1)
		  legacyMarker = DSPHR_MARKER_1;
	  else if (st.Marker == UTL::DSP_MARKER_2)
		  legacyMarker = DSPHR_MARKER_2;
	  else
		  legacyMarker = DSPHR_MARKER_BOTH;
	
	  ULONG points = st.Data.GetSize();
	  USHORT *data = new  USHORT[points];
	  utl_IPinMLIter ipin;
	  // loop pins
	  for (ipin = pins.Begin(); !ipin.End(); ipin++)
	  {
		 int i ;
		 // merge two dimensional source marker array (st.Data) to one dimensional array (data) 
		 // in the array word - bit0 is marker 1, bit1 is marker 2
		 for (USHORT *ptr = data, i = 0; i < points; i++)
			 *ptr++ =  (USHORT)(st.Data[(*ipin).GetSite()][0][i] + (st.Data[(*ipin).GetSite()][1][i] << 1));
        if (STISTATUS_ERROR == AwgHrLoadMarker((*ipin).GetBoardSlot(),(*ipin).GetBoardChannel(),
											   legacyMarker, waveform->GetName(),
											   points, data) )
        {
		  UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to LoadMarker in legacy driver failed",  
						  *((const utl_PinSRec*)ipin), UTL_VOID, 
						  __FILE__, __LINE__); 
        }
	  }
	  delete [] data;
	}

	// UTL_DSP_MARKER_CLEAR_TASK
	// HUT and EUT in not implemented
	void WriteClearMarker (const utl_IPinML& pins, const UTL_DSP_MARKER_STRUCT& st)
	{
	  // get waveform
	  const UTL_DSP_WAVEFORM* waveform = st.Waveform;
	  
	  DSPHR_MARKERTYPE legacyMarker;
	  if (st.Marker == UTL::DSP_MARKER_1)
		  legacyMarker = DSPHR_MARKER_1;
	  else if (st.Marker == UTL::DSP_MARKER_2)
		  legacyMarker = DSPHR_MARKER_2;
	  else
		  legacyMarker = DSPHR_MARKER_BOTH;
		
	  utl_IPinMLIter ipin;
	  // loop pins
	  for (ipin = pins.Begin(); !ipin.End(); ipin++)
	  {
			// last parameter of function has value 0 - clear marker.  1 - set marker
			if (STISTATUS_ERROR == AwgHrSetMarker((*ipin).GetBoardSlot(),(*ipin).GetBoardChannel(),
																						 legacyMarker, waveform->GetName(), 0) )
			{
				UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to AwgHrSetMarker in legacy driver failed",  
												*((const utl_PinSRec*)ipin), UTL_VOID, 
												__FILE__, __LINE__); 
			}
	  }
	}

	// write
	//
	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
	{
		const UTL_DSP_MARKER_STRUCT& st = (const UTL_DSP_MARKER_STRUCT&) value;

		switch( st.Task )
		{
			case	UTL_DSP_MARKER_ENABLE_TASK	:
			{
				WriteEnable (pins, st);          
				break;
			}
			case	UTL_DSP_MARKER_DISABLE_TASK	:
			{
				WriteDisable (pins, st);         
				break;
			}
			case	UTL_DSP_MARKER_GET_STATE_TASK	:
			{
				WriteGetState (pins, st);        
				break;
			}
			case	UTL_DSP_MARKER_READ_TASK	:
			{
				WriteReadData (pins, st);            
				break;
			}
		  case	UTL_DSP_MARKER_LOAD_TASK	:
			{
				WriteLoadMarker (pins, st);            
				break;
			}
			case	UTL_DSP_MARKER_CLEAR_TASK	:
			{
				WriteClearMarker (pins, st);            
				break;
			}
		}
	}
};




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_TRIGGER_STATUS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_TRIGGER_STATUS : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
{
  public:

    // constructor
    UTL_AWGHR_PR_TRIGGER_STATUS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
		 	UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>( property_id, description, maxResourcesPerBucket, CONNECT_OFF )
    {
      AddConstraint( CONNECT_OFF );
      AddConstraint( CONNECT_ON );
    }
};

static UTL_AWGHR_PR_TRIGGER_STATUS* AWGHRTriggerStatusStart = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_TRIGGER_SOURCE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_TRIGGER_SOURCE : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE>
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_TRIGGER_SOURCE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_SOURCE> (property_id, description, maxResourcesPerBucket, DSP_TRIGGER_SYNCBUS)
    {
      // add valid trigger sources: syncbus
	  //
      AddConstraint(DSP_TRIGGER_SYNCBUS);
    }
};

static UTL_AWGHR_PR_TRIGGER_SOURCE	*AWGHRTriggerSourceStart = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_TRIGGER_EVENT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_TRIGGER_EVENT : public UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT>
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_TRIGGER_EVENT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_TRIGGER_EVENT> (property_id, description, maxResourcesPerBucket, DSP_TRIGGER_RISING)
    {
      // add valid trigger events: rising
	  //
      AddConstraint(DSP_TRIGGER_RISING);
    }
};

static UTL_AWGHR_PR_TRIGGER_EVENT	*AWGHRTriggerEventStart = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_TRIGGER_SYNCREF
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_TRIGGER_SYNCREF : public UTL_PROPERTY_STRING_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_TRIGGER_SYNCREF(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_STRING_PM1D (property_id, description, maxResourcesPerBucket, "")
    {
    }
};


static UTL_AWGHR_PR_TRIGGER_SYNCREF	*AWGHRTriggerSyncRefStart = NULL;
static UTL_AWGHR_PR_TRIGGER_SYNCREF	*AWGHRTriggerSyncRefMarker1  = NULL;
static UTL_AWGHR_PR_TRIGGER_SYNCREF	*AWGHRTriggerSyncRefMarker2  = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_TRIGGER_SYNCLINE_START
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_TRIGGER_SYNCLINE : public UTL_PROPERTY_INT_PM1D
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_TRIGGER_SYNCLINE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_INT_PM1D (property_id, description, maxResourcesPerBucket, 0)
    {
    }
};

static UTL_AWGHR_PR_TRIGGER_SYNCLINE	*AWGHRTriggerSyncLineStart = NULL;
static UTL_AWGHR_PR_TRIGGER_SYNCLINE	*AWGHRTriggerSyncLineMarker1  = NULL;
static UTL_AWGHR_PR_TRIGGER_SYNCLINE	*AWGHRTriggerSyncLineMarker2  = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_TRIGGER_CONNECT 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_TRIGGER_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_STRUCT_PINML(property_id, description) 
    {
    }

    // validate
	//
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
	  //
      const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;
  
      // validate trigger type
	  //
      if (st.Type != DSP_TRIGGER_START  && st.Type != DSP_TRIGGER_MARKER_1 && st.Type != DSP_TRIGGER_MARKER_2)
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, "Property", this->GetName(), "Value", st.Type, __FILE__, __LINE__);
        return false;
      }
  
      // task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
	  //
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
      {
        // validate event
		//
        DSPTriggerEventM1D event(pins.GetNumPins(), DSPTriggerEventM(st.Event));
        if ( (st.Type == DSP_TRIGGER_START) && ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_TRIGGER_EVENT_START, pins, event ) ) )
		{
          return false;
		}
        // return valid if we got here
		//
        return true;
      }

      // task UTL_DSP_TRIGGER_DISCONNECT_TASK
	  //
      else if ( st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK )
	  {
        return true;
	  }

      // invalid task
	  //
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // validate (hardware type)
	//
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
	  //
      const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

      // validate trigger type
	  //
      if ( st.Type != DSP_TRIGGER_START )
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, "Property", this->GetName(), "Value", st.Type, __FILE__, __LINE__);
        return false;
      }

      // task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
	  //
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
      {
        // validate event
	    //
        if (st.Type == DSP_TRIGGER_START && !(AWGHRTriggerEventStart->Validate(hw_type, DSPTriggerEventM(st.Event))))
		{
          return false;
		}

        // return valid if we got here
		//
        return true;
      }

      // task UTL_DSP_TRIGGER_DISCONNECT_TASK
	  //
      else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
	  {
        return true;
	  }

      // invalid task
	  //
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // write
	//
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
      // get reference to struct
	  //
      const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

      // task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK
	  //
      if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) 
      {
        // loop pins
		//
        utl_IPinMLIter ipin;
        utl_IRIntM1DIter isyncline(st.SyncLine, ipin);
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
          // save to cache
		  //
          int instance = (*ipin).GetInstance();
          if (st.Type == DSP_TRIGGER_START)
          {
            AWGHRTriggerStatusStart->SetCache(instance, CONNECT_ON);
            AWGHRTriggerSyncRefStart->SetCache(instance, st.SyncRef);
            AWGHRTriggerSyncLineStart->SetCache(instance, *isyncline);
          }
          else if (st.Type == DSP_TRIGGER_MARKER_1)
					{
						if ( STISTATUS_OK ==  AwgHrConnectMarker((*ipin).GetBoardSlot(),             // slot
																										 (*ipin).GetBoardChannel(),          // channel 1 or 2
																										 DSPHR_MARKER_1, //legacyMarker,
																										 (SYNCBUS_LINE)(*isyncline)) )  // syncLine
						{
							AWGHRTriggerSyncRefMarker1->SetCache(instance, st.SyncRef);
							AWGHRTriggerSyncLineMarker1->SetCache(instance, *isyncline);
						}
						else
						{
							UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to AwgHrConnectMarker in legacy driver failed",  
															*((const utl_PinSRec*)ipin), UTL_VOID, 
															__FILE__, __LINE__); 
            }							
					}
					else if (st.Type == DSP_TRIGGER_MARKER_2)
				  {
						if ( STISTATUS_OK ==  AwgHrConnectMarker((*ipin).GetBoardSlot(),             // slot
																										 (*ipin).GetBoardChannel(),          // channel 1 or 2
																										 DSPHR_MARKER_2, //legacyMarker,
																										 (SYNCBUS_LINE)(*isyncline)) )    // syncLine
						{
							AWGHRTriggerSyncRefMarker2->SetCache(instance, st.SyncRef);
							AWGHRTriggerSyncLineMarker2->SetCache(instance, *isyncline);
						}
						else
						{
							UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to AwgHrConnectMarker in legacy driver failed",  
															*((const utl_PinSRec*)ipin), UTL_VOID, 
															__FILE__, __LINE__); 
					  }
					}
          else //  DSP_TRIGGER_STEP is not supported for AWGHR.
          {
            UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to AwgHrConnectMarker in legacy driver failed. Unsupported Trigger type",  
															*((const utl_PinSRec*)ipin), UTL_VOID, 
															__FILE__, __LINE__); 
          }
	
        }
      }
			// task UTL_DSP_TRIGGER_DISCONNECT_TASK
	  //
      else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
      {
        utl_IPinMLIter ipin;
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
        {
          // save to cache
		  //
          if (st.Type == DSP_TRIGGER_START)
          {
            AWGHRTriggerStatusStart->SetCache((*ipin).GetInstance(), CONNECT_OFF);
            AWGHRTriggerSyncRefStart->SetCache((*ipin).GetInstance(), "");
          }
          else if (st.Type == DSP_TRIGGER_MARKER_1)
            AWGHRTriggerSyncRefMarker1->SetCache((*ipin).GetInstance(), "");
          else if (st.Type == DSP_TRIGGER_MARKER_2)
            AWGHRTriggerSyncRefMarker2->SetCache((*ipin).GetInstance(), "");
        }
      }
    }
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_FUNCTION
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_FUNCTION : public UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>
{
  public:

    // constructor
    UTL_AWGHR_PR_FUNCTION(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION> (property_id, description, maxResourcesPerBucket, DSP_FUNCTION_AC)
    {
      AddConstraint( DSP_FUNCTION_AC );
      AddConstraint( DSP_FUNCTION_DC );
    }

};

static UTL_AWGHR_PR_FUNCTION* AWGHRFunction = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_TIMEOUT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
{
  public:

    // constructor
    UTL_AWGHR_PR_TIMEOUT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_FLOAT_S (property_id, description, 1.0) 
    {
    }

    // get constraints
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0s to 100s
      mini = 0.0;
      maxi = 100.0;
    }
};

static UTL_AWGHR_PR_TIMEOUT *AWGHRTimeout = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_WAIT
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_WAIT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_BOOL_PM1D (property_id, description, maxResourcesPerBucket, false)
    {
    }

    // read
	//
    void Read(const utl_IPinML& pins, BoolM1D& wait)
    {
      // loop pins
	  //
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      {
		int slot	= (*ipin).GetBoardSlot();
		int channel = (*ipin).GetBoardChannel();

        // wait
		//
        STISTATUS status = AwgHrWait( slot, channel, AWGHRTimeout->GetCache() );
        if (status == STISTATUS_ERROR)
          return;

        // save result
		//
        wait[(*ipin).GetSite()][(*ipin).GetPinIndex()] = (status == STISTATUS_OK ? true : false);
      }
    }
};

static UTL_AWGHR_PR_WAIT *AWGHRWait = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_POINTS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_POINTS : public UTL_PROPERTY_UNSIGNED_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_POINTS(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_UNSIGNED_PM1D (property_id, description, maxResourcesPerBucket, AWGHR_MEM_SIZE)
    {
    }

    // get constraints
	//
    void GetConstraints(unsigned int& mini, unsigned int& maxi) const
    {
      // set constraints: 1 to 2M
	  //
      mini = 1;
      maxi = AWGHR_MEM_SIZE;
    }
};

static UTL_AWGHR_PR_POINTS* AWGHRPoints = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_RANGE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_RANGE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_RANGE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResourcesPerBucket, 0.0)
    {
    }

    // get constraints
	//
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: -6V to +6V
	  //
      mini = -AWGHR_OFFSET_DAC_LIMIT;
      maxi =  AWGHR_OFFSET_DAC_LIMIT;
    }
};

static UTL_AWGHR_PR_RANGE* AWGHRRange = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_SAMPLE_RATE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
{
  public:

    // constructor
    UTL_AWGHR_PR_SAMPLE_RATE(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
			UTL_PROPERTY_FLOAT_PM1D (property_id, description, maxResourcesPerBucket, 0.0)
    {
    }

    // get constraints
	//
    void GetConstraints(double& mini, double& maxi) const
    {
      // set constraints: 0Hz to 768kHz
	  //
      mini = 0.0;
      maxi = AWGHR_MAX_FREQUENCY;
    }
};

static UTL_AWGHR_PR_SAMPLE_RATE* AWGHRSampleRate = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_INITIALIZE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
    UTL_AWGHR_PR_INITIALIZE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_INT_PINML(property_id, description) 
    {
    }

	// write
	//
	void Write (const utl_IPinML& pins, const int& value) 
	{
		utl_IPinMLIter ipin;
		int	awghr_slots[ OEM_TOTAL_SLOTS ];

		// create local list of awghr boards to be initialized
		//
		for (int  bslot = 0 ; bslot < OEM_TOTAL_SLOTS ; bslot++)
		{
			awghr_slots[ bslot ] = false;
		}

		// loop all pins and save slot
		//
		for ( ipin = pins.Begin() ; ! ipin.End() ; ipin++ )
		{
			int		instance	= (*ipin).GetInstance();
			SITE	site		= (*ipin).GetSite();
			int		pinIndex	= (*ipin).GetPinIndex();
			int		slot		= (*ipin).GetBoardSlot();
			int		channel		= (*ipin).GetBoardChannel();

			//	initialize boards slot at time
			//
			if ( awghr_slots[ slot ] == false )	
			{
				//	resets memory as well
				//
				AwgHrBoardInit( slot, 1 );		

				//	output clock per slot and already initialized
				//
				AwgHrSetDutClock( slot, DSPHR_PCLOCK_OFF, 1.0e6 );
			}
			// added to force to zero an output of AWGHR during initialization
			AwgHrSetDCOutput( slot, channel, 0.0 );
			AWGHROutputClockMode->  SetCache( instance, DSP_CLOCK_MODE_OFF );
			AWGHROutputClockFreq->  SetCache( instance, 1.0e6			   );

			//	set the clock for the sample rate
			//
			if ( channel == 1 )
			{
				AwgHrSetClock( slot, DSPHR_DDS_A, AWGHR_MAX_FREQUENCY );
			}
			else
			{
				AwgHrSetClock( slot, DSPHR_DDS_B, AWGHR_MAX_FREQUENCY );
			}
			AWGHRSampleRate->		SetCache( instance, AWGHR_MAX_FREQUENCY );
			AWGHRClockSource->		SetCache( instance, DSP_CLOCK_INTERNAL  );
			AWGHRClockReference->	SetCache( instance, DSP_CLOCK_REF_AUTO  );	//	never changes
			AWGHRClockSyncRef->		SetCache( instance, ""  				);

			AWGHRConnectModeDUT->   SetCache( instance, DSP_MODE_SE );
			AWGHRConnectStateDUT->  SetCache( instance, CONNECT_OFF );

			AWGHRConnectModeCOAX1-> SetCache( instance, DSP_MODE_SE );
			AWGHRConnectStateCOAX1->SetCache( instance, CONNECT_OFF );

			// set the offset
			//
			AwgHrSetOffset( slot, channel, 0.0 );
			AWGHROffsetMode->SetCache( instance, DSP_OFFSET_INTERNAL	);
			AWGHROffset->    SetCache( instance, 0.0	);

			AwgHrSetGain( slot, channel, 1.0 );
			AWGHRDigitalGain->SetCache( instance, 1.0 );
			AWGHRRange->	  SetCache( instance, AWGHR_OFFSET_DAC_LIMIT );
			// The legacy disconnect messes with the static output level
			// and we need to mark it dirty, otherwise the redundancy check
			// may skip the next attempt to set it.
			AWGHRStaticDC->SetCacheDirty( instance);
			//	set the filter
			//
			AwgHrSetFilter( slot, channel, AWGHR_FILTER_BYPASS );
			AWGHRFilterType-> 	   SetCache( instance, DSP_FILTER_BYPASS );
			AWGHRFilterFreq-> 	   SetCache( instance, 1.0e6			 );
			AWGHRBandRejectFilter->SetCache( instance, DSP_FILTER_BYPASS );	//	never changes

			AWGHRConfiguration->SetCache( instance, DSP_CONFIG_DIRECT 	);	//	never changes
			AWGHRResolution->   SetCache( instance, DSP_RESOLUTION_HR 	);	//	never changes
			AWGHRFunction->     SetCache( instance, DSP_FUNCTION_AC   	);	//	never changes
			AWGHRDutImpedance-> SetCache( instance, FLT_MAX   		  	);	//	never changes
			AWGHRInterpMode->   SetCache( instance, false				);	//	never changes
			AWGHRInterpRatio->  SetCache( instance, 1					);	//	never changes

			awghr_slots[ slot ] = true;

		}
	}
};

static UTL_AWGHR_PR_INITIALIZE* AWGHRInitialize = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_START
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_START: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructoEnum
		//
		UTL_AWGHR_PR_START (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket)
			: UTL_PROPERTY_INT_PINML(property_id, description), maxResourcesPerBucket(maxResourcesPerBucket)
		{
		}

		// write
		//
		void Write (const utl_IPinML& pins, const int& value) 
		{

      // create local list of instances
			//
			bool my_instances[ maxResourcesPerBucket+ 1];
      for (short instance = 0 ; instance <=  maxResourcesPerBucket; instance++)
			{
        my_instances[instance] = false;
			}

      // loop all pins and save instance
			//
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
			{
        my_instances[(*ipin).GetInstance()] = true;
			}

      // loop all pins
			//
      for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
      {
        // get pin info
				//
        int instance = (*ipin).GetInstance();
        UINT slot    = (*ipin).GetBoardSlot();
        UINT channel = (*ipin).GetBoardChannel();

        // get # of points
				//
				ULONG points = AwgHrBoard(slot)->GetPoints(channel);

        // get trigger
        //
        DSPHR_TRIGGERSRC trigger;
        if (AWGHRTriggerStatusStart->GetCache(instance) == CONNECT_ON)
          trigger = (DSPHR_TRIGGERSRC) (AWGHRTriggerSyncLineStart->GetCache(instance) + DSPHR_TRIGGER_SYNC_1); // cache is 0 based, triggers go from 1 to 8
        else
          trigger = DSPHR_TRIGGER_CPU;

        // select appropriate clock
        //
        DSPHR_CLOCKSELECT clockSelect;
        DSPClockSourceS clock = (DSPClockSourceS)(AWGHRClockSource->GetCache(instance));
        if (clock == DSP_CLOCK_INTERNAL)
            clockSelect = (((instance % 2) == 0) ? DSPHR_CLOCK_A : DSPHR_CLOCK_B);
        else // DSP_CLOCK_SYNCBUS
            clockSelect = (DSPHR_CLOCKSELECT)(AWGHRSampleClkSrcSyncLine->GetCache(instance) + DSPHR_CLOCK_SYNC_1); // cache is 0 based, clocks go from 8 to 15
        AwgHrSelectClock(slot, channel, clockSelect);
      
        USHORT loopCount = AWGHRLoopCount->GetCache(instance);

        // start channel (check for dual channel)
				//
		const char *wfName = AWGHRWaveformName->GetCache( instance );
        if (((instance % 2) == 0) && my_instances[instance+1])
		{
			AwgHrStart( slot, AWGHR_DUAL_CHAN, wfName, trigger, loopCount, false );
		}
        else if ((((instance % 2) == 0) && (!my_instances[instance+1])) || (((instance % 2) != 0) && !my_instances[instance-1]))
		{
			AwgHrStart( slot, channel, wfName, trigger, loopCount, false );
		}
      }
    }
private:
	int maxResourcesPerBucket;
};

static UTL_AWGHR_PR_START* AWGHRStart = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_STOP
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
{
  public:   

    // constructor
	//
    UTL_AWGHR_PR_STOP (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
	UTL_PROPERTY_STRUCT_PINML(property_id, description)
    {
    }

    // write
	//
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
  	{
      // iterate pins and stop channel
		//
		utl_IPinMLIter ipin;
		for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
		{
			if ( AwgHrStop((*ipin).GetBoardSlot(), (*ipin).GetBoardChannel()) != STISTATUS_OK )
			{
				UTL_ReportError(UTL_ERR_XLEGACY_CRITICAL, "Call to Stop in AwgHR driver failed", 
                    *((const utl_PinSRec*)ipin), UTL_VOID, __FILE__, __LINE__);
			}
		}
    }
};

static UTL_AWGHR_PR_STOP* AWGHRStop = NULL;

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_WAVEFORM_SETUP_READ
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
{
public:
    UTL_AWGHR_PR_WAVEFORM_SETUP_READ (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
        : UTL_PROPERTY_STRUCT_PINML (propertyId, usageFlags ) 
	{}

	void	Read( const utl_IPinML& pins, UTL_GENERIC_STRUCT& value );

};

void UTL_AWGHR_PR_WAVEFORM_SETUP_READ::Read( const utl_IPinML& pins, UTL_GENERIC_STRUCT& value )
{
	//	if ( DEBUG_FLAG ) printf( "\t\tUTL_AWGHR_PR_WAVEFORM_SETUP_READ::Validate called\n" );

	const UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&)value;

	utl_IPinMLIter 	ipin;

	// task UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK
	//
	if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK)
	{
		utl_IRWEnumM1DIter ifilter(st.BandRejectFilter, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			*ifilter = AWGHRBandRejectFilter->GetCache((*ipin).GetInstance());
		}
	}
	// task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK
	//
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK)
	{
		utl_IRWFloatM1DIter ifrequency(st.FilterFrequency, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			*ifrequency = AWGHRFilterFreq->GetCache((*ipin).GetInstance());
		}
	}
	// task UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK
	//
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK)
	{
		utl_IRWFloatM1DIter irange(st.Range, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			*irange = AWGHRRange->GetCache((*ipin).GetInstance());
		}
	}
	// task UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK
	//
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK)
	{
		utl_IRWFloatM1DIter isample_rate(st.SampleRate, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			*isample_rate = AWGHRSampleRate->GetCache((*ipin).GetInstance());
		}
	}
	// task UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK
	//
	else if (st.Task == UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK)
	{
		utl_IRWEnumM1DIter iFilterType(st.Filter, ipin);
		for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			*iFilterType = AWGHRFilterType->GetCache((*ipin).GetInstance());
		}
	}
	// invalid task
	//
	else
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	}

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_WAVEFORM_LOAD
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
    UTL_AWGHR_PR_WAVEFORM_LOAD(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_STRUCT_PINML (property_id, description) 
    {
    }

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
	{
		UTL_DSP_WAVEFORM_LOAD_STRUCT const &st = static_cast<UTL_DSP_WAVEFORM_LOAD_STRUCT const &>(value);

		const UTL_DSP_WAVEFORM 	*waveform = st.Waveform;
		int		numPins = pins.GetNumPins();
		bool 	isValid = true;

		UnsignedM1D			points		( numPins, waveform->GetPoints() );
		FloatM1D			range		( numPins, waveform->GetRange() );

		switch( st.Task )
		{
			case	UTL_DSP_WAVEFORM_LOAD_TASK :
			{
#ifdef	DEBUGGING
				printf( "\tUTL_DSP_WAVEFORM_LOAD_TASK : Load waveform %s : type %d\n", waveform->GetName(), waveform->GetType() );
#endif

				//	very rough check for number of points since there may already be waveforms loaded
				//	i.e., insrument may reject waveform due to size
				//
				if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_POINTS,	pins,  points ) )
				{
					UTL_ReportError( UTL_ERR_INVALID_SETUP,
						(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : data points exceeds constraints", UTL_VOID, NO_SITES,
						"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
					isValid = false;
				}
				if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_RANGE,	pins,  range  ) )
				{
					UTL_ReportError( UTL_ERR_INVALID_SETUP,
						(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : range exceeds constraints", UTL_VOID, NO_SITES,
						"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
					isValid = false;
				}

				switch( waveform->GetType() )
				{
					case	UTL_WAVEFORM_TYPE_SINE :
					{
						const UTL_DSP_SINE_WAVEFORM *sineWaveform(dynamic_cast<const UTL_DSP_SINE_WAVEFORM *>(waveform));
						FloatM1D	amplitude( numPins, (sineWaveform != NULL ? sineWaveform->GetAmplitude() : -1 ));
						FloatM1D	offset   ( numPins, (sineWaveform != NULL ? sineWaveform->GetOffset() : -1 ));

						//	amplitude and offset need to within the full range
						//
						if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_RANGE, pins, amplitude ) )
						{
							UTL_ReportError( UTL_ERR_INVALID_SETUP,
								(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : Amplitude exceeds range constraints", UTL_VOID, NO_SITES,
								"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
							isValid = false;
						}
						if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_RANGE, pins, offset ) )
						{
							UTL_ReportError( UTL_ERR_INVALID_SETUP,
								(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : Offset exceeds range constraints", UTL_VOID, NO_SITES,
								"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
							isValid = false;
						}

#if 0
						// loop all pins 
						//
						utl_IPinMLIter ipin;
						for( ipin = pins.Begin() ;  ! ipin.End() ; ipin++ )
						{
							// get pin info
							//
							int  instance	= (*ipin).GetInstance();
							SITE site		= (*ipin).GetSite();
							int	 pinIndex	= (*ipin).GetPinIndex();

							if  ( fabs( offset[ site ][ pinIndex ] ) > range[ site ][ pinIndex ] )
							{
								UTL_ReportError( UTL_ERR_INVALID_SETUP,
									(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : offset greater than range setting", *ipin,
									"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
								isValid = false;
							}

							if  ( fabs( amplitude[ site ][ pinIndex ] ) > range[ site ][ pinIndex ] )
							{
								UTL_ReportError( UTL_ERR_INVALID_SETUP,
									(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : amplitude greater than range setting", *ipin,
									"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
								isValid = false;
							}

							if  ( (fabs( amplitude[ site ][ pinIndex ] ) + fabs( offset[ site ][ pinIndex ] )) > range[ site ][ pinIndex ] )
							{
								UTL_ReportError( UTL_ERR_INVALID_SETUP,
									(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : amplitude + offset greater than range setting", *ipin,
									"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
								isValid = false;
							}
						}
#endif

						break;
					}

					case	UTL_WAVEFORM_TYPE_RAMP :
					{
						const UTL_DSP_RAMP_WAVEFORM *rampWaveform(dynamic_cast<const UTL_DSP_RAMP_WAVEFORM *>(waveform));
						FloatM1D	startLevel( numPins, (rampWaveform != NULL ? rampWaveform->GetStartLevel() : -1 ));
						FloatM1D	stopLevel ( numPins, (rampWaveform != NULL ? rampWaveform->GetStopLevel() : -1 ));

						//	startLevel and stopLevel need to within the full range
						//
						if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_RANGE, pins, startLevel ) )
						{
							UTL_ReportError( UTL_ERR_INVALID_SETUP,
								(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : StartLevel exceeds range constraints", UTL_VOID, NO_SITES,
								"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
							isValid = false;
						}
						if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_RANGE, pins, stopLevel ) )
						{
							UTL_ReportError( UTL_ERR_INVALID_SETUP,
								(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : StopLevel exceeds range constraints", UTL_VOID, NO_SITES,
								"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
							isValid = false;
						}

#if 0
						// loop all pins 
						//
						utl_IPinMLIter ipin;
						for( ipin = pins.Begin() ;  ! ipin.End() ; ipin++ )
						{
							// get pin info
							//
							int  instance	= (*ipin).GetInstance();
							SITE site		= (*ipin).GetSite();
							int	 pinIndex	= (*ipin).GetPinIndex();

							if  ( fabs( startLevel[ site ][ pinIndex ] ) > range[ site ][ pinIndex ] )
							{
								UTL_ReportError( UTL_ERR_INVALID_SETUP,
									(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : startLevel greater than range setting", *ipin,
									"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
								isValid = false;
							}

							if  ( fabs( stopLevel[ site ][ pinIndex ] ) > range[ site ][ pinIndex ] )
							{
								UTL_ReportError( UTL_ERR_INVALID_SETUP,
									(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : stopLevel greater than range setting", *ipin,
									"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
								isValid = false;
							}
						}
#endif

						break;
					}

					case	UTL_WAVEFORM_TYPE_TRIANGLE :
					{
						const UTL_DSP_TRIANGLE_WAVEFORM *triWaveform(dynamic_cast<const UTL_DSP_TRIANGLE_WAVEFORM *>(waveform));
						FloatM1D	startLevel( numPins, (triWaveform != NULL ? triWaveform->GetStartLevel(): -1  ));
						FloatM1D	peakLevel ( numPins, (triWaveform != NULL ? triWaveform->GetPeakLevel(): -1  ));

						//	startLevel and stopLevel need to within the full range
						//
						if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_RANGE, pins, startLevel ) )
						{
							UTL_ReportError( UTL_ERR_INVALID_SETUP,
								(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : StartLevel exceeds range constraints", UTL_VOID, NO_SITES,
								"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
							isValid = false;
						}
						if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_RANGE, pins, peakLevel ) )
						{
							UTL_ReportError( UTL_ERR_INVALID_SETUP,
								(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : PeakLevel exceeds range constraints", UTL_VOID, NO_SITES,
								"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
							isValid = false;
						}

#if 0
						// loop all pins 
						//
						utl_IPinMLIter ipin;
						for( ipin = pins.Begin() ;  ! ipin.End() ; ipin++ )
						{
							// get pin info
							//
							int  instance	= (*ipin).GetInstance();
							SITE site		= (*ipin).GetSite();
							int	 pinIndex	= (*ipin).GetPinIndex();

							if  ( fabs( startLevel[ site ][ pinIndex ] ) > range[ site ][ pinIndex ] )
							{
								UTL_ReportError( UTL_ERR_INVALID_SETUP,
									(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : startLevel greater than range setting", *ipin,
									"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
								isValid = false;
							}

							if  ( fabs( peakLevel[ site ][ pinIndex ] ) > range[ site ][ pinIndex ] )
							{
								UTL_ReportError( UTL_ERR_INVALID_SETUP,
									(const char *)"(AWGHR/DSP_WAVEFORM_LOAD) : peakLevel greater than range setting", *ipin,
									"Property", this->GetName(), "Waveform Name", StringS(waveform->GetName()), __FILE__, __LINE__);
								isValid = false;
							}
						}
#endif

						break;
					}

					default :
					{
						UTL_ReportError( UTL_ERR_INVALID_SETUP,
							(const char *)"Unsupported API (AWGHR/DSP_WAVEFORM_LOAD)", UTL_VOID, NO_SITES,
							"Property", this->GetName(), 
							"Waveform Name", StringS(waveform->GetName()),
							"Waveform Type", IntS(waveform->GetType()),
							__FILE__, __LINE__);
						isValid = false;
					}
				}

				// loop all pins 
				//
				utl_IPinMLIter ipin;
				FloatM1D	sampleRate	( numPins, waveform->GetSampleRate() );
				for( ipin = pins.Begin() ;  ! ipin.End() ; ipin++ )
				{
					// get pin info
					//
					int  instance	= (*ipin).GetInstance();
					SITE site		= (*ipin).GetSite();
					int	 pinIndex	= (*ipin).GetPinIndex();
					UINT slot		= (*ipin).GetBoardSlot();
					UINT channel	= (*ipin).GetBoardChannel();

          //      #define	DEBUGGING
#ifdef	DEBUGGING
					printf( "\t\tInstance : %3d : ", 	instance );
					printf( "Site : %d : ",  			site     );
					printf( "Slot : %3d : ", 			slot     );
					printf( "Channel : %3d : ",  		channel  );
					printf( "Points : %6d : ",	 		points[ site ][ pinIndex ] );
					printf( "Range : %.3f : ", 			range[ site ][ pinIndex ] );
					printf( "Sample Rate : %.3f\n", 	sampleRate[ site ][ pinIndex ] );
#endif

				}
#ifdef	DEBUGGING
				printf( "\n" );
#endif

				break;
			}

			case	UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK :
			case	UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK :
			{
#ifdef	DEBUGGING
				printf( "\tUTL_DSP_WAVEFORM_LOAD_WITH_DATA_ TASK : Load waveform %s\n", waveform->GetName() );
#endif

				// loop all pins 
				//
				utl_IPinMLIter ipin;
				for( ipin = pins.Begin() ;  ! ipin.End() ; ipin++ )
				{
					// get pin info
					//
					int  instance	= (*ipin).GetInstance();
					SITE site		= (*ipin).GetSite();
					int	 pinIndex	= (*ipin).GetPinIndex();
					UINT slot		= (*ipin).GetBoardSlot();
					UINT channel	= (*ipin).GetBoardChannel();

#ifdef	DEBUGGING
					printf( "\t\tInstance : %3d : ", 	instance );
					printf( "Site : %d : ",  			site     );
					printf( "Slot : %3d : ", 			slot     );
					printf( "Channel : %3d : ",  		channel  );
					printf( "Points : %6d : ",	 		points[ site ][ pinIndex ] );
					printf( "Range : %.3f\n", 			range[ site ][ pinIndex ] );
#endif

				}
#ifdef	DEBUGGING
				printf( "\n" );
#endif

				break;
			}

			default :
			{
				UTL_ReportError( UTL_ERR_INVALID_PARAMETER,
					"Unsupported API (AWGHR/DSP_WAVEFORM_LOAD)", UTL_VOID, NO_SITES,
					"Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
			}
		}

		return isValid;
	}

    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
	{
		UTL_DSP_WAVEFORM_LOAD_STRUCT const &st = static_cast<UTL_DSP_WAVEFORM_LOAD_STRUCT const &>(value);


		return false;
	}

    // read
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
    {
		UTL_DSP_WAVEFORM_LOAD_STRUCT const &st = static_cast<UTL_DSP_WAVEFORM_LOAD_STRUCT const &>(value);

		// if no data, generate it
		//
		FloatM1D Data;
		if (st.Task == UTL_DSP_WAVEFORM_LOAD_TASK)
		{
			Data = st.Waveform->GenerateData();
		}

		// iterate pins
		//
		FloatM 			NewRanges;
		utl_IPinMLIter	ipin;
		for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
		{
			// get pin info
			//
			int		instance	= (*ipin).GetInstance();
			SITE	site		= (*ipin).GetSite();
			UINT	slot		= (*ipin).GetBoardSlot();
			UINT	channel		= (*ipin).GetBoardChannel();
			int		pinIndex	= (*ipin).GetPinIndex();

			// get internal data pointers and check them
			//
			const double *data_ptr = NULL, *data_ptr_end = NULL;
            FloatS1D data   = Data[site];
			switch( st.Task )
			{
				case	UTL_DSP_WAVEFORM_LOAD_TASK	:
				{
					data   = Data[site];
					data.GetPointers(data_ptr, data_ptr_end);
					if (data_ptr == NULL)
					{
						return;
					}
					break;
				}
				case	UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK :
				case	UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK :				{
					data   = st.Data[site];
					data.GetPointers(data_ptr, data_ptr_end);
					if (data_ptr == NULL)
					{
						return;
					}
					break;
				}
			}
			if (!data_ptr)
			{
				return;
			}

			float	range = st.Waveform->GetRange()[ site ];

			AWGHR_RANGETYPE	hrRange = AWGHR_RANGE_6V;

			if ( range <= 0.375 )
			{
				range   = 0.375;
				hrRange = AWGHR_RANGE_0_375V;
			}
			else if ( range <= 0.75 )
			{
				range   = 0.75;
				hrRange = AWGHR_RANGE_0_75V;
			}
			else if ( range <= 1.5 )
			{
				range   = 1.5;
				hrRange = AWGHR_RANGE_1_5V;
			}
			else if ( range <= 3.0 )
			{
				range   = 3.0;
				hrRange = AWGHR_RANGE_3V;
			}
			else
			{
				range = 6.0;
			}

			// load waveform
			//
			AwgHrLoadWaveform( slot, channel, (char*)((st.Waveform)->GetName()), st.Waveform->GetPoints()[site], (double*)data_ptr, range);

			NewRanges[ site ] = range;
		}
		st.Waveform->SetRange( NewRanges );		//	reset range based in physical instrument
}
};

static UTL_AWGHR_PR_WAVEFORM_LOAD* AWGHRWaveformLoad = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// STRUCT PROPERTIES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_CONNECT 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_CONNECT : public UTL_PROPERTY_STRUCT_PINML
{
  public:

    // constructor
	//
    UTL_AWGHR_PR_CONNECT(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResourcesPerBucket) :
		UTL_PROPERTY_STRUCT_PINML(property_id, description),  maxResourcesPerBucket(maxResourcesPerBucket)
    {
    }

    // validate path and mode
	//
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
    {
      // get reference to struct
      //
      const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&) value;
  
      // check connect task
      //
      if (st.Task == UTL_DSP_CONNECT_TASK)
      {
        // validate path
        //

        // convert modes from S to M1D
        DSPConnectModeM1D mode(pins.GetNumPins(), DSPConnectModeM(st.Mode));

        for ( utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++)
        {
          SITE site   = (*ipin).GetSite();
          UINT pinIdx = (*ipin).GetPinIndex();

          DSPConnectPathS  pathS = st.Path[site][pinIdx];

          if (pathS != DSP_TO_DUT && pathS != DSP_TO_COAX1)
          {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Out of range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
            return false;
          }

          // valide modes
          //
          if (pathS == DSP_TO_DUT && !(AWGHRPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT, pins, mode)))
          {
            return false;
          }
          else if (pathS == DSP_TO_COAX1 && !(AWGHRPropertyManager->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_COAX1, pins, mode)))
          {
            return false;
          }
          // ABUS connection handled via SYS.Connect
        }

        // reject duplicated channels if dut or coax connection
        // create channel array
		//

        bool channels[ maxResourcesPerBucket / 2 ];
        for (short channel = 0 ; channel < (maxResourcesPerBucket / 2) ; channel++)
		{
			channels[ channel ] = false;
		}

        // loop pins and check for duplicated channels
		//
        utl_IPinMLIter ipin;
		utl_IRWEnumM1DIter modeIter( mode, ipin );
        for (ipin = pins.Begin(); !ipin.End(); ipin++)
		{
			int instance = (*ipin).GetInstance();
			if ( channels[ instance / 2 ] )
			{
				UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid duplicate channel", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
				return false;
			}
			channels[ instance / 2 ] = true;

			//	can not connect DZ remote if connected differentially
			//
			DSPConnectDZModeS	dzMode = AWGHRConnectDZ->GetCache( instance );
			if ( dzMode == DSP_DZ_REMOTE ) 
			{
				if (*modeIter == DSP_MODE_DIFF )
				{
					UTL_ReportError(UTL_ERR_INVALID_PIN, "Remote DZ connection not allowed with differential connection", *ipin, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return false;
				}
			}
		}

        // if all ok return valid
		//
        return true;
      }

      // check disconnect task
	  //
      else if (st.Task == UTL_DSP_DISCONNECT_TASK)
      {
        // validate path
	    //
        for ( utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++)
        {
          SITE site   = (*ipin).GetSite();
          UINT pinIdx = (*ipin).GetPinIndex();

          DSPConnectPathS  pathS = st.Path[site][pinIdx];

	  if (pathS != DSP_TO_DUT && pathS != DSP_TO_COAX1)
	  {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Bad path", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	    return false;
	  }
	}
        // if all ok return valid
		//
        return true;
      }

      // report invalid task and return not valid
	  //
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }

    // UTL_DSP_CONNECT_TASK
	//
    void WriteConnect (const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
    {
      // loop pins
	  //
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get instance
	    //
        int instance = (*ipin).GetInstance();
	UINT pinIdx  = (*ipin).GetPinIndex();
	SITE site    = (*ipin).GetSite();

	DSPConnectPathS pathS = st.Path[site][pinIdx];

        // check for redundancy
		//
        if ( ( pathS == DSP_TO_DUT ) && 
			 AWGHRConnectStateDUT->IsRedundant (instance, CONNECT_ON) && AWGHRConnectModeDUT->IsRedundant (instance, st.Mode) )
		{
          continue;		//	nothing to do here - go on
		}
        else if ( ( pathS == DSP_TO_COAX1 ) && 
				  AWGHRConnectStateCOAX1->IsRedundant (instance, CONNECT_ON) && AWGHRConnectModeCOAX1->IsRedundant (instance, st.Mode) )
		{
          continue;		//	nothing to do here - go on
		}
		// ABUS connection handled via SYS.Connect

        // define connection
		//
        AWGHR_CONNECTIONTYPE conn = AWGHR_CONNECTIONTYPE_MAX;
        bool positive = ((instance % 2) == 0);
		bool local(AWGHRConnectDZ->GetCache(instance) == DSP_DZ_LOCAL);
		switch( pathS )
		{
			case DSP_TO_DUT  :
			{
				if ( st.Mode == DSP_MODE_SE )
				{
					conn = positive ? (local ? AWGHR_SINGLE_ENDED_POS_LOC : AWGHR_SINGLE_ENDED_POS_REM ) :
										AWGHR_SINGLE_ENDED_NEG;
				}
				else if ( st.Mode == DSP_MODE_DIFF )
				{
				  conn = AWGHR_DIFFERENTIAL;
				}
				break;
			}
			case DSP_TO_COAX1  :
			{
				if ( st.Mode == DSP_MODE_SE )
				{
					conn = positive ? (local ? AWGHR_AUX_SINGLE_ENDED_POS_LOC : AWGHR_AUX_SINGLE_ENDED_POS_REM) :
										AWGHR_AUX_SINGLE_ENDED_NEG;
				}
				else if ( st.Mode == DSP_MODE_DIFF )
				{
				  conn = AWGHR_AUX_DIFFERENTIAL;
				}
				break;
			}
			case DSP_TO_ABUS: // ABUS connection handled via SYS.Connect
			default:
				break;
		}

        // make connection
		//
        AwgHrConnect( (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel(), conn );

        // cache path and mode
		//
		if (pathS == DSP_TO_DUT)
		{
			if (st.Mode == DSP_MODE_DIFF)
			{
				SET_CACHE_2(AWGHRConnectStateDUT, instance, CONNECT_ON);
				SET_CACHE_2(AWGHRConnectModeDUT,  instance, st.Mode);
			}
			else
			{
				AWGHRConnectStateDUT->SetCache(instance, CONNECT_ON);
				AWGHRConnectModeDUT->SetCache(instance, st.Mode);
			}
		}
        else if (pathS == DSP_TO_COAX1)
        {
          AWGHRConnectStateCOAX1->SetCache(instance, CONNECT_ON);
          AWGHRConnectModeCOAX1->SetCache(instance, st.Mode);
        }
        // ABUS connection handled via SYS.Connect
      }
    }

    // UTL_DSP_DISCONNECT_TASK
	//
    void WriteDisconnect (const utl_IPinML& pins, const UTL_DSP_CONNECT_STRUCT& st)
    {
      // loop pins
	  //
      utl_IPinMLIter ipin;
      for (ipin = pins.Begin(); !ipin.End(); ipin++)
      {
        // get instance
		//
		int instance = (*ipin).GetInstance();
		int firstInstance = ( instance & 0xfffffffE );
		bool connectionON = false;
		for (int ii= 0; ii<2; ii++) 
		{
			if ( AWGHRConnectStateDUT->GetCache(firstInstance+ii) == CONNECT_ON  ||
				AWGHRConnectStateCOAX1->GetCache(firstInstance+ii) == CONNECT_ON )
				connectionON = true;
		}
        if (connectionON == false)
			continue;		//	nothing to do here - go on
        // disconnect path	- for the AwgHR, everything disconnects
		//
        AwgHrDisconnect( (*ipin).GetBoardSlot(), (*ipin).GetBoardChannel() );

        // cache path and mode
		//
		SET_CACHE_2(AWGHRConnectStateDUT    , instance, CONNECT_OFF);
        SET_CACHE_2(AWGHRConnectModeDUT    , instance, DSP_MODE_SE);

        AWGHRConnectStateCOAX1->SetCache(instance, CONNECT_OFF);
        AWGHRConnectModeCOAX1 ->SetCache(instance, DSP_MODE_SE );

        AWGHRConnectDZ->SetCache(instance, DSP_DZ_LOCAL );
      }
    }

	// make connection
	//
	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
	{
		// get reference to struct
		const UTL_DSP_CONNECT_STRUCT& st =(const UTL_DSP_CONNECT_STRUCT&) value;

		// check task
		switch (st.Task)
		{
			case UTL_DSP_CONNECT_TASK:
			{
				if ( CONNECT_REPLACE == st.Method )
				{
					WriteDisconnect (pins, st);
				}
				WriteConnect (pins, st);
				break;
			}

			case UTL_DSP_DISCONNECT_TASK:
			{
				WriteDisconnect (pins, st); 
				break;
			}
		}
	}
private:
	int maxResourcesPerBucket;
};


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_PREPARE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_PREPARE: public UTL_PROPERTY_INT_PINML
{
  public:   

    // constructor
	//
    UTL_AWGHR_PR_PREPARE (UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
			UTL_PROPERTY_INT_PINML(property_id, description)
    {
    }

    bool Validate(utl_IPinML const &pins, int const &value) const
	{
		// get waveform manager instance
		//
		UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
		if ( ! waveform_manager)
		{
			return false;
		}

		// waveform iterator
		//
		UTL_CONST_WAVEFORM_ITERATOR iwave;

		// get first selected waveform
		//
		const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstSelectedWaveform( iwave ));

		// loop all waveforms
		//
		bool isValid = true;
		while( waveform )
		{
			int		numPins = pins.GetNumPins();

			UnsignedM1D			points		( numPins, waveform->GetPoints() );
			FloatM1D			range		( numPins, waveform->GetRange() );
			FloatM1D			sampleRate	( numPins, waveform->GetSampleRate() );
			DSPFilterTypeM1D	filter		( numPins, (DSPFilterTypeM)(waveform->GetFilter()) );
			FloatM1D			filterFreq	( numPins, waveform->GetFilterFrequency() );
			DSPFilterTypeM1D	bandReject	( numPins, (DSPFilterTypeM)waveform->GetBandRejectFilter() );
			UnsignedM1D			loopCount	( numPins, waveform->GetLoopCount() );

			if ( ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_POINTS,				pins,  points 	  ) ||
				 ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_RANGE, 				pins,  range 	  ) ||
				 ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_SAMPLE_RATE,			pins,  sampleRate ) ||
				 ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_FILTER, 				pins,  filter 	  ) ||
				 ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_FILTER_FREQUENCY, 	pins,  filterFreq ) ||
				 ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_BAND_REJECT_FILTER,	pins,  bandReject )	||
				 ! AWGHRPropertyManager->ValidateProperty( UTL_DSP_PR_LOOP_COUNT, 			pins,  loopCount  )	)
			{
				isValid = false;
			}

			// get next waveform
			//
			waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetNextSelectedWaveform(iwave));
		}

		return isValid;
	}

    bool Validate(int hwType, int pinIdx, int const &value) const
	{
		// get waveform manager instance
		//
		UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
		if ( ! waveform_manager)
		{
			return false;
		}

		// waveform iterator
		//
		UTL_CONST_WAVEFORM_ITERATOR iwave;

		// get first selected waveform
		//
		const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstSelectedWaveform( iwave ));

		// loop all waveforms
		//
		bool isValid = true;
		while( waveform )
		{
			if ( ! AWGHRPoints->Validate( UTL_DSP_PR_POINTS, waveform->GetPoints() ) )
			{
				isValid = false;
			}

			if ( ! AWGHRRange->Validate( UTL_DSP_PR_RANGE, waveform->GetRange() ) )
			{
				isValid = false;
			}

			if ( ! AWGHRSampleRate->Validate( UTL_DSP_PR_SAMPLE_RATE, waveform->GetSampleRate() ) )
			{
				isValid = false;
			}

			if ( ! AWGHRFilterType->Validate( UTL_DSP_PR_FILTER, DSPFilterTypeM(waveform->GetFilter()) ) )
			{
				isValid = false;
			}

			if ( ! AWGHRFilterFreq->Validate( UTL_DSP_PR_FILTER_FREQUENCY, waveform->GetFilterFrequency() ) )
			{
				isValid = false;
			}

			if ( ! AWGHRLoopCount->Validate( UTL_DSP_PR_LOOP_COUNT, waveform->GetLoopCount() ) )
			{
				isValid = false;
			}

			// get next waveform
			//
			waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetNextSelectedWaveform(iwave));
		}

		return isValid;
	}

    // Prepare all selected waveforms for DIGHR
	//
    void Write (const utl_IPinML& pins, const int& value) 
  	{
      // get waveform manager instance
	  //
      UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
      if ( ! waveform_manager)
	  {
        return;
	  }

      // waveform iterator
	  //
      UTL_CONST_WAVEFORM_ITERATOR iwave;

      // get first selected waveform
	  //
      UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstSelectedWaveform(iwave));

      // loop all waveforms
	  //
      while( waveform )
      {
        // get selected pins, convert to internal and filter by hardware type
		//
        utl_IPinML wave_pins = UTL_GetInternalPinML( waveform->GetSelectedPins() );
        wave_pins.SetFilter( utl_HWAttr( AWGHRDriver->HWTypeAWGHR ) );

#ifdef	DEBUGGING
		printf( "\tPrepare waveform %s : type %d\n", waveform->GetName(), waveform->GetType() );
#endif

        // loop all pins and prepare waveform
		//
        utl_IPinMLIter ipin;
        for (ipin = wave_pins.Begin() ;  ! ipin.End() ; ipin++)
        {
          // get pin info
		  //
          int instance = (*ipin).GetInstance();
          SITE site = (*ipin).GetSite();
          UINT slot    = (*ipin).GetBoardSlot();
          UINT channel = (*ipin).GetBoardChannel();

#ifdef	DEBUGGING
		  printf( "\t\tInstance : %d : ", instance );
		  printf( "Site     : %d : ", site     );
		  printf( "Slot     : %d : ", slot     );
		  printf( "Channel  : %d : \n", channel  );

		  printf( "             Points : %d\n",		(int)  ( waveform->GetPoints()[site] ) );
		  printf( "        Sample Rate : %.3f\n",	(float)( waveform->GetSampleRate()[site] ) );
		  printf( "              Range : %.3f\n",	(float)( waveform->GetRange()[site] ) );
		  printf( "        Band Reject : %d\n",		(int)  ( waveform->GetBandRejectFilter() ) );
		  printf( "             Filter : %d\n",		(int)  ( waveform->GetFilter() ) );
		  printf( "        Filter Freq : %.3f\n",	(float)( waveform->GetFilterFrequency()[site] ) );
		  printf( "            UTP Ave : %d\n",		(int)  ( waveform->GetUTPAverages()[site] ) );
		  printf( "         Loop Count : %d\n",		(int)  ( waveform->GetLoopCount()[site] ) );
		  printf( "\n" );
#endif

		  //	set up the clocking
		  //
          //	set dds frequency if internal
		  //
          double sample_rate = waveform->GetSampleRate()[site]; 
          AwgHrSetClock(slot, ((instance % 2) == 0) ? DSPHR_DDS_A : DSPHR_DDS_B, sample_rate);

          // select clock source
          DSPHR_CLOCKSELECT clockSelect;
          DSPClockSourceS clock = (DSPClockSourceS)(AWGHRClockSource->GetCache(instance));
          if (clock == DSP_CLOCK_INTERNAL)
              clockSelect = (((instance % 2) == 0) ? DSPHR_CLOCK_A : DSPHR_CLOCK_B); 
          else // DSP_CLOCK_SYNCBUS
              clockSelect = (DSPHR_CLOCKSELECT)(AWGHRSampleClkSrcSyncLine->GetCache(instance) + DSPHR_CLOCK_SYNC_1); // cache is 0 based, clocks go from 8 to 15
          AwgHrSelectClock(slot, channel, clockSelect);

		  //	set up the filtering
		  //
		  AWGHR_FILTERTYPE hrFilter;
		  int	filter = waveform->GetFilter();
		  float	filterFreq;

		  switch ( filter )
		  {
			  case	DSP_FILTER_BYPASS	:
			  {
				  hrFilter = AWGHR_FILTER_BYPASS;
				  filterFreq = 1.0e6;
				  break;
			  }
			  case	DSP_FILTER_LOW_PASS :
			  {
				  hrFilter = AWGHR_FILTER_RECONSTRUCTION;
				  filterFreq = 50.0e3;
				  break;
			  }
			  case	DSP_FILTER_BANDPASS :
			  {
				  hrFilter = AWGHR_FILTER_BANDPASS;
				  filterFreq = 1.0e3;
				  break;
			  }
			  case	DSP_FILTER_NOISE	:
			  {
				  hrFilter = AWGHR_FILTER_NOISE_REDUCTION;
				  filterFreq = 50.0e3;
				  break;
			  }

		  }
		  AwgHrSetFilter( slot, channel, hrFilter );

		  float	range = waveform->GetRange()[ site ];

		  AWGHR_RANGETYPE	hrRange = AWGHR_RANGE_6V;

		  if ( range <= 0.375 )
		  {
			  range   = 0.375;
			  hrRange = AWGHR_RANGE_0_375V;
		  }
		  else if ( range <= 0.75 )
		  {
			  range   = 0.75;
			  hrRange = AWGHR_RANGE_0_75V;
		  }
		  else if ( range <= 1.5 )
		  {
			  range   = 1.5;
			  hrRange = AWGHR_RANGE_1_5V;
		  }
		  else if ( range <= 3.0 )
		  {
			  range   = 3.0;
			  hrRange = AWGHR_RANGE_3V;
		  }
		  else
		  {
			  range = 6.0;
		  }

          // save values to cache
		  //
          AWGHRSampleRate->SetCache( instance, sample_rate );
          AWGHRRange	 ->SetCache( instance, waveform->GetRange()[ site ] );
          AWGHRFilterType->SetCache( instance, filter );
          AWGHRFilterFreq->SetCache( instance, filterFreq );
		  AWGHRBandRejectFilter->SetCache( instance, DSP_FILTER_BYPASS );				//	never changes
		  AWGHRLoopCount ->SetCache( instance, waveform->GetLoopCount()[site] );

          // set as prepared
		  //
          waveform->SetStatus((*ipin).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);

        }
#ifdef	DEBUGGING
		printf( "\n" );
#endif

        // get next waveform
		//
        waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform_manager->GetNextSelectedWaveform(iwave));
      }
    }
};

static UTL_AWGHR_PR_PREPARE* AWGHRPrepare = NULL;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_AWGHR_PR_WAVEFORM
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
class UTL_AWGHR_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
{
	public:

		// constructor
		UTL_AWGHR_PR_WAVEFORM(UTL_DSP_PR property_id, UTL_PROPERTY_DESCRIPTION description) : 
				UTL_PROPERTY_STRUCT(property_id, description) 
		{
		}

		// write
		void Write (const UTL_GENERIC_STRUCT& value) 
		{
			// get reference to struct
			//
			const UTL_DSP_WAVEFORM_STRUCT& st = (const UTL_DSP_WAVEFORM_STRUCT&) value;

			// check task
			switch (st.Task)
			{
				case UTL_DSP_WAVEFORM_DELETE_TASK: 
				{
					const char *waveformName	= st.Waveform->GetName();

#ifdef	DEBUGGING
					printf( "\tDeleting waveform %s\n", waveformName );
#endif

					// get selected pins, convert to internal and filter by hardware type
					//
					utl_IPinML wavePins = UTL_GetInternalPinML( st.Waveform->GetPins() );
					wavePins.SetFilter( utl_HWAttr( AWGHRDriver->HWTypeAWGHR ) );

					// loop all pins 
					//
					utl_IPinMLIter ipin;
					for( ipin = wavePins.Begin() ;  ! ipin.End() ; ipin++ )
					{
						// get pin info
						//
						int			instance	= (*ipin).GetInstance();
						SITE		site		= (*ipin).GetSite();
						int			pinIndex	= (*ipin).GetPinIndex();
						UINT		slot		= (*ipin).GetBoardSlot();
						UINT		channel		= (*ipin).GetBoardChannel();

#ifdef	DEBUGGING
						printf( "\t\tInstance : %3d : ", instance );
						printf( "Site     : %d : ",  site     );
						printf( "Slot     : %3d : ", slot     );
						printf( "Channel  : %3d\n",  channel  );
#endif

						WaveformDelete( slot, channel, waveformName );

					}
#ifdef	DEBUGGING
					printf( "\n" );
#endif

					break;
				}

				case UTL_DSP_WAVEFORM_DELETE_ALL_TASK:
				{

#ifdef	DEBUGGING
					printf( "\tDeleting ALL waveforms\n" );
#endif

					// get waveform manager instance
					//
					UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
					if ( ! waveform_manager)
					{
						return;
					}

					// waveform iterator
					//
					UTL_CONST_WAVEFORM_MAP_ITERATOR iwave;

					// get first selected waveform
					//
					const UTL_DSP_WAVEFORM* waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstWaveform(iwave));

					// loop all waveforms
					//
					while( waveform )
					{
						// get selected pins, convert to internal and filter by hardware type
						//
						utl_IPinML wavePins = UTL_GetInternalPinML( waveform->GetPins() );
						wavePins.SetFilter( utl_HWAttr( AWGHRDriver->HWTypeAWGHR ) );

#ifdef	DEBUGGING
						printf( "\t\tDeleting waveform : %s\n", waveform->GetName() );
#endif

						// loop all pins 
						//
						utl_IPinMLIter ipin;
						for( ipin = wavePins.Begin() ;  ! ipin.End() ; ipin++ )
						{
							// get pin info
							//
							int  instance	= (*ipin).GetInstance();
							SITE site		= (*ipin).GetSite();
							int	 pinIndex	= (*ipin).GetPinIndex();
							UINT slot		= (*ipin).GetBoardSlot();
							UINT channel	= (*ipin).GetBoardChannel();

#ifdef	DEBUGGING
							printf( "\t\tInstance : %3d : ", instance );
							printf( "Site     : %d : ",  site     );
							printf( "Slot     : %3d : ", slot     );
							printf( "Channel  : %3d\n",  channel  );
#endif

							WaveformDeleteAll( slot, channel );

						}
#ifdef	DEBUGGING
						printf( "\n" );
#endif

						// get next waveform
						//
						waveform = dynamic_cast<const UTL_DSP_WAVEFORM*>(waveform_manager->GetNextWaveform(iwave));

					}

					break;
				}

				default:
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
					return;
				}
			}
		}
};




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_DRIVER CLASS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_DRIVER::AWGHR_DRIVER()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
AWGHR_DRIVER::AWGHR_DRIVER() : UTL_DRIVER("awghr", "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // register all supported hardware types
  HWTypeAWGHR = RegisterHardwareType(UTL_HWTYPE_AWGHR);

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_DRIVER::Initialize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AWGHR_DRIVER::Initialize(UTL_DRIVER_MODE driver_mode )
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("Xseries") && testerType.compare("PHX")))
    return; // no tester type found (when no user_config)

  int maxResourcesPerBucket(MAX_RESOURCES_PER_BOARD_AWGHR);
  // if runtime 
	//
  if (UTL_DRIVER_MODE_RUNTIME == driver_mode) {
    UTL_RESOURCE_BOARD_INFO	boardInfo;
    if (!testerType.compare("Xseries")) { // legacy tester
      maxResourcesPerBucket *= MAX_BOARDS_XSERIES_AWGHR;
      boardInfo.HardwareType = HWTypeAWGHR;
      boardInfo.BoardName    = "AWGHR";
      boardInfo.PartNumber   = "974-0239";
      boardInfo.Revision   	 = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
    }
    else if (!testerType.compare("PHX")) { // PHX tester
      Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
      maxResourcesPerBucket *= translator.getMaxPhysicalSlotsPerCage();
      boardInfo.HardwareType = HWTypeAWGHR;
      boardInfo.BoardName    = "PHX_AWGHR";
      boardInfo.PartNumber   = "982-0239";
      boardInfo.Revision   	 = "";
      boardInfo.MinVariation = 0;
      boardInfo.MaxVariation = 255;
    }

    // Register the resource descriptor
    UTL_RESOURCE_DESCRIPTOR *rsrc = new UTL_RESOURCE_DSP_DESCRIPTOR(UTL_HWTYPE_AWGHR, MAX_CHANNELS_PER_BOARD_AWGHR, MAX_RESOURCES_PER_CHANNEL_AWGHR, 1, EVc_AnalogPin );

    // add hardware types
    rsrc->AddHardwareType( HWTypeAWGHR, boardInfo );

    std::vector< std::string > awgPrefixes;
    awgPrefixes.push_back( "AWG" );
    rsrc->SetPrefixes( awgPrefixes );

    std::vector< std::string > awgSuffixes;
    awgSuffixes.push_back( "P" );
    awgSuffixes.push_back( "N" );
    rsrc->SetSuffixes( awgSuffixes );

    // register descriptor with resource manager
    RegisterResource(rsrc);
  }

  // register atomic properties
    //
  RegisterProperty (AWGHRConfiguration      = new UTL_AWGHR_PR_CONFIGURATION        (UTL_DSP_PR_CONFIGURATION,          (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ ), maxResourcesPerBucket));

  RegisterProperty (AWGHRConnectModeDUT     = new UTL_AWGHR_PR_CONNECT_MODE_DUT     (UTL_DSP_PR_CONNECT_MODE_DUT,       (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRConnectModeABUS    = new UTL_AWGHR_PR_CONNECT_MODE_ABUS    (UTL_DSP_PR_CONNECT_MODE_ABUS,      (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRConnectModeCOAX1   = new UTL_AWGHR_PR_CONNECT_MODE_COAX1   (UTL_DSP_PR_CONNECT_MODE_COAX1,     (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));

  RegisterProperty (AWGHRConnectStateDUT    = new UTL_AWGHR_PR_CONNECT_STATE_DUT    (UTL_DSP_PR_CONNECT_STATE_DUT,      (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRConnectStateABUS   = new UTL_AWGHR_PR_CONNECT_STATE_ABUS   (UTL_DSP_PR_CONNECT_STATE_ABUS,     (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRConnectStateCOAX1	= new UTL_AWGHR_PR_CONNECT_STATE_COAX1  (UTL_DSP_PR_CONNECT_STATE_COAX1,    (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));

	RegisterProperty (AWGHRConnectDZ          = new UTL_AWGHR_PR_CONNECT_DZ			  (UTL_DSP_PR_CONNECT_DZ,			  UTL_PROPERTY_WITHOUT_READ, maxResourcesPerBucket));

  RegisterProperty (AWGHRResolution         = new UTL_AWGHR_PR_RESOLUTION			(UTL_DSP_PR_RESOLUTION,				(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty (AWGHRDutImpedance       = new UTL_AWGHR_PR_DUT_IMPEDANCE		(UTL_DSP_PR_DUT_IMPEDANCE,			(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty (AWGHRStaticDC	       	= new UTL_AWGHR_PR_STATIC_DC			(UTL_DSP_PR_STATIC_DC,				(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_READ ), maxResourcesPerBucket));
  RegisterProperty (AWGHRFunction           = new UTL_AWGHR_PR_FUNCTION             (UTL_DSP_PR_FUNCTION,               (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
	RegisterProperty (AWGHRInitialize         = new UTL_AWGHR_PR_INITIALIZE           (UTL_DSP_PR_INITIALIZE,             (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ  | UTL_PROPERTY_WITHOUT_VALIDATE )));
	RegisterProperty (AWGHROffsetMode         = new UTL_AWGHR_PR_OFFSET_MODE          (UTL_DSP_PR_OFFSET_MODE,            (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ ), maxResourcesPerBucket));
  RegisterProperty (AWGHROffset             = new UTL_AWGHR_PR_OFFSET               (UTL_DSP_PR_OFFSET,                 (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_READ ), maxResourcesPerBucket));
  RegisterProperty (AWGHRDigitalGain        = new UTL_AWGHR_PR_DIGITAL_GAIN         (UTL_DSP_PR_DIGITAL_GAIN,           (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));

  RegisterProperty (AWGHRClockSource        = new UTL_AWGHR_PR_SAMPLE_CLOCK_SOURCE  (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,    (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
	RegisterProperty (AWGHRClockReference     = new UTL_AWGHR_PR_SAMPLE_CLOCK_REF     (UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket ) );
  RegisterProperty (AWGHRClockSyncRef       = new UTL_AWGHR_PR_SAMPLE_CLOCK_SYNCREF (UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCREF,(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket, ""));
  RegisterProperty (AWGHRSampleClkSrcSyncLine= new UTL_AWGHR_PR_SMPL_CLK_SRC_SYNCLINE(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE,(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket, -1));
  RegisterProperty (AWGHROutputClockMode    = new UTL_AWGHR_PR_OUTPUT_CLOCK_MODE    (UTL_DSP_PR_OUTPUT_CLOCK_MODE,      (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHROutputClockFreq    = new UTL_AWGHR_PR_OUTPUT_CLOCK_FREQ    (UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRInterpMode        	= new UTL_AWGHR_PR_INTERP_MODE          (UTL_DSP_PR_INTERPOLATION_MODE,     (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty (AWGHRInterpRatio       	= new UTL_AWGHR_PR_INTERP_RATIO         (UTL_DSP_PR_INTERPOLATION_RATIO,    (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty (AWGHRLowSamplingMode    = new UTL_AWGHR_PR_LOW_SAMPLING_MODE    (UTL_DSP_PR_LOW_SAMPLING_MODE,      (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));

  RegisterProperty (AWGHRMarkerState        = new UTL_AWGHR_PR_MARKER_STATE         (UTL_DSP_PR_MARKER_STATE,           (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRMarker1State       = new UTL_AWGHR_PR_MARKER1_STATE        (UTL_DSP_PR_MARKER_STATE_1,         (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRMarker2State       = new UTL_AWGHR_PR_MARKER2_STATE        (UTL_DSP_PR_MARKER_STATE_2,         (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));

  RegisterProperty (AWGHRTriggerStatusStart = new UTL_AWGHR_PR_TRIGGER_STATUS       (UTL_DSP_PR_TRIGGER_STATUS_START,   (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRTriggerSourceStart = new UTL_AWGHR_PR_TRIGGER_SOURCE       (UTL_DSP_PR_TRIGGER_SOURCE_START,   (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRTriggerEventStart  = new UTL_AWGHR_PR_TRIGGER_EVENT	    (UTL_DSP_PR_TRIGGER_EVENT_START,    (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRTriggerSyncRefStart= new UTL_AWGHR_PR_TRIGGER_SYNCREF      (UTL_DSP_PR_TRIGGER_SYNCREF_START,  (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket ) );
  RegisterProperty (AWGHRTriggerSyncLineStart= new UTL_AWGHR_PR_TRIGGER_SYNCLINE    (UTL_DSP_PR_TRIGGER_SYNCLINE_START, (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket ) );

	RegisterProperty (AWGHRTriggerSyncRefMarker1 = new UTL_AWGHR_PR_TRIGGER_SYNCREF      (UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_1,   (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket ) );
  RegisterProperty (AWGHRTriggerSyncLineMarker1= new UTL_AWGHR_PR_TRIGGER_SYNCLINE     (UTL_DSP_PR_TRIGGER_SYNCLINE_MARKER_1,  (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket ) );
	RegisterProperty (AWGHRTriggerSyncRefMarker2 = new UTL_AWGHR_PR_TRIGGER_SYNCREF      (UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_2,   (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket ) );
  RegisterProperty (AWGHRTriggerSyncLineMarker2= new UTL_AWGHR_PR_TRIGGER_SYNCLINE     (UTL_DSP_PR_TRIGGER_SYNCLINE_MARKER_2,  (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket ) );

	RegisterProperty (AWGHRPoints             = new UTL_AWGHR_PR_POINTS               (UTL_DSP_PR_POINTS,                 (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket));
	RegisterProperty (AWGHRLoopCount          = new UTL_AWGHR_PR_LOOP_COUNT           (UTL_DSP_PR_LOOP_COUNT,             (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRSampleRate         = new UTL_AWGHR_PR_SAMPLE_RATE          (UTL_DSP_PR_SAMPLE_RATE,            (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRBandRejectFilter   = new UTL_AWGHR_PR_BAND_REJECT_FILTER   (UTL_DSP_PR_BAND_REJECT_FILTER,     (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ ), maxResourcesPerBucket));
  RegisterProperty (AWGHRFilterType         = new UTL_AWGHR_PR_FILTER_TYPE          (UTL_DSP_PR_FILTER,            		(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
	RegisterProperty (AWGHRFilterFreq    	  = new UTL_AWGHR_PR_FILTER_FREQUENCY     (UTL_DSP_PR_FILTER_FREQUENCY,       (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));
  RegisterProperty (AWGHRRange              = new UTL_AWGHR_PR_RANGE                (UTL_DSP_PR_RANGE,                  (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY ), maxResourcesPerBucket));

  RegisterProperty (AWGHRStart              = new UTL_AWGHR_PR_START                (UTL_DSP_PR_START,                  (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket ));
  RegisterProperty (AWGHRStop               = new UTL_AWGHR_PR_STOP                 (UTL_DSP_PR_STOP,                   (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty (AWGHRWaveformLoad       = new UTL_AWGHR_PR_WAVEFORM_LOAD        (UTL_DSP_PR_WAVEFORM_LOAD,          (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty (AWGHRTimeout            = new UTL_AWGHR_PR_TIMEOUT              (UTL_DSP_PR_TIMEOUT,                (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (AWGHRWaveformName       = new UTL_AWGHR_PR_SELECTED_PATTERN_NAME(UTL_DSP_PR_SELECTED_PATTERN_NAME,  (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE ), maxResourcesPerBucket));
  RegisterProperty (AWGHRWait               = new UTL_AWGHR_PR_WAIT                 (UTL_DSP_PR_WAIT,                   (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE ), maxResourcesPerBucket) );

  // register struct properties
	//
  RegisterProperty (new UTL_AWGHR_PR_CONNECT    		( UTL_DSP_PR_CONNECT,    			(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ ), maxResourcesPerBucket ) );
  RegisterProperty (new UTL_AWGHR_PR_SAMPLE_CLOCK      	( UTL_DSP_PR_SAMPLE_CLOCK,    		(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ )));
  RegisterProperty (new UTL_AWGHR_PR_OUTPUT_CLOCK      	( UTL_DSP_PR_OUTPUT_CLOCK,    		(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ )));
  RegisterProperty (new UTL_AWGHR_PR_GAIN            	( UTL_DSP_PR_GAIN,    				(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ )));
  RegisterProperty (new UTL_AWGHR_PR_MARKER     		( UTL_DSP_PR_MARKER,    			(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ )));
  RegisterProperty (new UTL_AWGHR_PR_TRIGGER_CONNECT    ( UTL_DSP_PR_TRIGGER_CONNECT,       (UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ )));
	RegisterProperty (new UTL_AWGHR_PR_PREPARE    		( UTL_DSP_PR_PREPARE,    			(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ )));
  RegisterProperty (new UTL_AWGHR_PR_WAVEFORM			( UTL_DSP_PR_WAVEFORM,				(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ  | UTL_PROPERTY_WITHOUT_VALIDATE )));
  RegisterProperty (new UTL_AWGHR_PR_WAVEFORM_SETUP_READ( UTL_DSP_PR_WAVEFORM_SETUP_READ,	(UTL_PROPERTY_DESCRIPTION)( UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE )));

  RegisterProperty (new UTL_AWGHR_PR_ABUS_CONNECT_QUERY    (UTL_DSP_PR_ABUS_CONNECT_QUERY,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_READ_ONLY )));
  RegisterProperty (new UTL_AWGHR_PR_ABUS_CONNECT_SETUP    (UTL_DSP_PR_ABUS_CONNECT_SETUP,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY)));

  // get instance of property manager
	//
  AWGHRPropertyManager = ::AWGHRDriver->GetPropertyManager();

	//	register the GDT instrument for the hardware type
	//
	RegisterGDTInstrument( new AWGHR_GDT_Instrument( HWTypeAWGHR ) );

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_DRIVER::InitializeEntirePropertyCache()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AWGHR_DRIVER::InitializeEntirePropertyCache ()
{
  for (short id = 0 ; id < GetPropertiesNum() ; id++)
    if (GetProperty (id))
      GetProperty(id)->InitializeCache();
}

//-------------------------------------------------------------------------------
// AWGHR_DRIVER::SetBoardIDs()
//-------------------------------------------------------------------------------
// This is called by the driver manager to set OkayToUnload to false 
// in the case of AWGHR boards; the input value for OkayToUnload is true

void AWGHR_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload) 
{
	Core::TesterBusIf testerBusIf;
  OkayToUnload = true;
  std::string boardName(testerBusIf.getSystemConfiguratorName());  // available only after testerBusIf.probeBus()
  if (!boardName.compare("PHX"))
    boardName += '_'; // PHX tester
  else if (! boardName.compare("Xseries"))
    boardName.clear(); // legacy tester
  else {
		// DMD, Generic, and anything else not supported for awghr
    return; // not supported system
	}
	boardName += UTL_HWTYPE_AWGHR;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AWGHR_DRIVER::ProcessEvent()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
void AWGHR_DRIVER::ProcessEvent (UTL_DRIVER_EVENT driver_event)
{
	AwgHR *stiAwgHR = (AwgHR*)GetIDriverPointer(TH_SLOT_AWGHR);

  switch (driver_event)
  {
    	case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
      		InitializeEntirePropertyCache (); 
    	case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
	  		stiAwgHR->AllBoardInit();    
      		break;

		case UTL_DRIVER_EVENT_PROGRAM_START:
		{
			break;
		}

    	case UTL_DRIVER_EVENT_END_OF_TEST:            
		{
			abusConnectionID = 0;                  // used in abus connection management
			break;
		}

		case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
		{
			break; 
		}

		case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
		{
			break;
		}

		case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
		{
			break;
		}

		case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
		{
			break;
		}

		case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
		{
			break;
		}

		default:
		{
			break;
		}
  }
}




//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// get_awghr_driver_instance()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
extern "C" UTL_DRIVER* get_awghr_driver_instance()
{
	if ( ! AWGHRDriver )
	{
		AWGHRDriver = new AWGHR_DRIVER();
	}
	return AWGHRDriver;
}

