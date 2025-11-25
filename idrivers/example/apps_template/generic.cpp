

///////////////////////////////////////////////////////
//
//		EXAMPLE GENERIC APPS DRIVER
//
//	replace GENERIC below with the name of the driver
//
//	properties below are as samples only and should 
//	modified and added to for the driver being created
//
///////////////////////////////////////////////////////
//

#include "Unison.h"
#include "GENERIC.h"		//	should get included in UnisonApplicationDrivers.h instead of here
#include "UnisonDriver.h"
#include "dev/UTLGenericSupport.h"

namespace UTL
{

	const	char *GENERIC_VERSION	=  	BUILD_ID;

	//
	/////////////////////////////////////////////////////////////////
	//

	class GENERIC_DRIVER : public UTL_DRIVER
	{

		public:

		static GENERIC_DRIVER* GENERICDriver;

		// constructor creates single object 
		GENERIC_DRIVER( );
  
		// create and register resource and properties
		void Initialize( UTL_DRIVER_MODE driver_mode );
  
		// handle each event accordingly
		void ProcessEvent( UTL_DRIVER_EVENT driver_event );
	};

	static	GENERIC_DRIVER	*GENERICDriver = NULL;

	//
	class GENERIC_GDT_Instrument : public UTL_GDT_INSTRUMENT
	{
		public:

			GENERIC_GDT_Instrument( const char *name, int hw_type )
				: UTL_GDT_INSTRUMENT( name, hw_type )
			{ }

			~GENERIC_GDT_Instrument()
			{ }

			int	 OnLoad( void )
			{
				return 0;
			}
			int	 OnUnload( void )
			{
				return 0;
			}

			int	 Initialize 	 (void);	
			void GetProperties   (const PinML& pins);
			void CheckProperties (const PinM&  pin);
			void ApplyProperties (const PinM&  pin);
			void DoOperation 	 (const PinML& pins, int operation);
	};

	//	Define the GDT property, operation, and panel IDs here. We are using the term “panel” instead of the old term “link”. 
	//	Note that the names should NOT be instrument specific (e.g.  // VI_GDT_PR_VFORCE), because we are looking for reusing 
	//	this code for multiple instruments with small modifications.
	//
	enum GENERIC_GDT_PR
	{
		GENERIC_GDT_PR_VFORCE,
		GENERIC_GDT_PR_VFORCE_RANGE,
		GENERIC_GDT_PR_CONNECT_PATH,
		GENERIC_GDT_PR_CONNECT_MODE
	};

	enum GENERIC_GDT_OP
	{
		GENERIC_GDT_OP_MEASURE,
		GENERIC_GDT_OP_INITIALIZE
	};

	//
	//	place into the generic include file
	//
#if 0
	enum GENERIC_GDT_PANEL
	{
		GENERIC_GDT_PANEL_MAIN,
		GENERIC_GDT_PANEL_SECONDARY
	};
#endif

	enum GENERIC_GDT_GRAPHIC_TAG
	{
		GENERIC_GDT_TAG_TEXT1,
		GENERIC_GDT_TAG_BOX1,
		GENERIC_GDT_TAG_LINE1
	};

	//
	/////////////////////////////////////////////////////////////////
	//
	//		Define the instance of Driver API class
	//		
	//		It is through this instance that the user accesses all
	//		driver methods.
	//
	//			For example user writes :  GENERIC.GetVal(...)
	//

	UTL_GENERIC GENERIC;

	// using namespace UTL;

};

// constructor creates single object 
GENERIC_DRIVER::GENERIC_DRIVER() 
	: UTL_DRIVER( GENERIC_NAME, GENERIC_VERSION, UTL_DRIVER_TYPE_GENERIC_APPS )
{
}

void GENERIC_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
	// register property names
	RegisterPropertyName( GENERIC_PR_VFORCE_ID, 	"VFORCE",		"V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_M1D );
	RegisterPropertyName( GENERIC_PR_VRANGE_ID, 	"VRANGE",		"V", UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_M1D );

	//	register the new fangle GDT panel 
	//
    //	RegisterGDTInstrument( new GENERIC_GDT_Instrument( GENERIC_NAME ) );
}

// handle each event accordingly
void GENERIC_DRIVER::ProcessEvent( UTL_DRIVER_EVENT driver_event )
{
	UTL_DRIVER::ProcessEvent( driver_event );		// likely want to do something different though
}

//-------------------------------------------------------------------------------------------------
// GENERIC_GDT_Instrument
//-------------------------------------------------------------------------------------------------

// Create the GDT properties.
// The enumerated lists are supposed to be loaded by the GDT infrastructure from the XML files when such a file is selected.
//
int GENERIC_GDT_Instrument::Initialize ()	
{
	// Create and register properties by specifying an ID, name, type, 
	// units, editable flag and optional tool tip and property check flags.
	//

#if 0		//	intended as an example only

	RegisterProperty (GENERIC_GDT_PR_VFORCE,		  new UTL_GDT_PROPERTY ("Vforce",		GDT_PROPERTY_TYPE_FLOAT, "V",	true ) );
	RegisterProperty (GENERIC_GDT_PR_CONNECT_PATH, new UTL_GDT_PROPERTY ("Connect Path", GDT_PROPERTY_TYPE_ENUM,	 NULL,	true ) );

	// Create and register an operation. Again, the ID is passed to the constructor.
	//
	RegisterOperation (GENERIC_GDT_OP_MEASURE, new UTL_GDT_OPERATION ( "Measure" ) );

	// Create and register graphic tags.
	//
	RegisterGraphicTag (GENERIC_GDT_TAG_TEXT1, new UTL_GDT_GRAPHIC_TAG ( "TEXT1", true, COLOR_BLACK ) ); // name, visible, color

#endif

	return 0;
}

// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such 
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data 
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return 
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index 
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each 
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type 
// and its XML respectively and only then the corresponding instrument APIs should be called.
//
void GENERIC_GDT_Instrument::GetProperties (const PinML& pins)
{
	// Read the data from the driver and pass it to GDT only for the 
	// properties that are valid for the current XML/HW type:
	//

#if 0		//	intended as an example only

	if (PropertyExists(GENERIC_GDT_PR_VFORCE))
	{
		SetPropertyValue (GENERIC_GDT_PR_VFORCE, pins, GENERIC.GetForceV(pins));
	}

	if (PropertyExists (GENERIC_GDT_PR_CONNECT_PATH))
	{
		SetPropertyValue (GENERIC_GDT_PR_CONNECT_PATH, pins, GENERIC.GetConnectPath(pins));
	}

	// A pin site/loop will be necessary if a GUI property will need to be modified 
	// specifically based on M1D date read from the instrument. This can be 
	// graying/ungraying out, recalculation, coloring, etc.
	//
	// This requires the availability of pin/site-based APIs the
	// the GDT instrument and property classes should provide.
	//
	GENERICSomeModeM1D  mode = GENERIC.GetSomeMode(pins);
	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
		for (int p = 0; p < pins.GetNumberOfPins(); p++)
		{				
			// Handling the “editable” control based on another property:
			if (PropertyExists (GENERIC_GDT_PR_SOME_PROPERTY))
			{
				if (mode[*siter][p] == GENERIC_SOME_MODE)
					SetPropertyEditable (GENERIC_GDT_PR_SOME_PROPERTY, p, *siter, true);
				else
					SetPropertyEditable (GENERIC_GDT_PR_SOME_PROPERTY, p, *siter, false);
			}

			// If the value of one property depends on another:
			if (PropertyExists (GENERIC_GDT_PR_SOME_PROPERTY))
			{
				if (mode[*siter][p] == GENERIC_SOME_MODE)
					SetPropertyValue (GENERIC_GDT_PR_SOME_PROPERTY, p, *siter, SomeValue1);
				else
					SetPropertyValue (GENERIC_GDT_PR_SOME_PROPERTY, p, *siter, SomeValue2);
			}

			// Handling of graphic tags:
			if (GraphicTagExists (GENERIC_GDT_TAG_SOME_TAG))
			{
				if (mode[*siter][p] == GENERIC_SOME_MODE)
				{
					SetGraphicTagGENERICsible (GENERIC_GDT_TAG_SOME_TAG, p, *siter, true);
					SetGraphicTagColor (GENERIC_GDT_TAG_SOME_TAG, p, *siter, SOME_COLOR);
				}
				else
					SetGraphicTagGENERICsible (GENERIC_GDT_TAG_SOME_TAG, p, *siter, false);
			}
		} // end of pin/site loop
#endif
}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them 
// in the GDT. This method does not interact with the hardware.
//
void GENERIC_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// Check if specific properties have new values for the given pin,
	// then modify the data or the state of the related properties 
	// accordigly.
	// If a property does not exist for the given pin 
	// PropertyHasNewValue should return false.

#if 0		//	intended as an example only

	if (PropertyHasNewValue (GENERIC_GDT_PR_SOME_PROPERTY, pin))
		if (GetPropertyValueIntS (GENERIC_GDT_PR_SOME_PROPERTY, pin) == SomeValue)
			SetPropertyValue (GENERIC_GDT_PR_SOME_OTHER_PROPERTY, pin, Value1); 
		else
			SetPropertyValue (GENERIC_GDT_PR_SOME_OTHER_PROPERTY, pin, Value2); 

	if (PropertyHasNewValue (GENERIC_GDT_PR_SOME_PROPERTY, pin))
		if (GetPropertyValueIntS (GENERIC_GDT_PR_SOME_PROPERTY, pin) == SomeValue)
			SetPropertyEditable (GENERIC_GDT_PR_SOME_OTHER_PROPERTY, pin, false); 
		else
			SetPropertyEditable (GENERIC_GDT_PR_SOME_OTHER_PROPERTY, pin, true); 
#endif
}

// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be used for syntax generation, 
// hence the use of the macro.
//
void GENERIC_GDT_Instrument::ApplyProperties (const PinM& pin)
{
	// For each instrument statement, check if all corresponding 
	// properties exist and if any of them have new values, call the 
	// statement.

#if 0		//	intended as an example only

	if ( PropertyExists (GENERIC_GDT_PR_VFORCE)
			&& PropertyExists (GENERIC_GDT_PR_VFORCE_RANGE)
			&& (PropertyHasNewValue (GENERIC_GDT_PR_VFORCE, pin) || PropertyHasNewValue (GENERIC_GDT_PR_VFORCE_RANGE, pin)) )
		UTL_GDT_SYNTAX (GENERIC.ForceV, pin, 
			GetPropertyValueFloatS (GENERIC_GDT_PR_VFORCE, pin), GetPropertyValueFloatS (GENERIC_GDT_PR_VFORCE_RANGE, pin));
	
	// Do the same for enums, getting the value as integer.
	if ( PropertyExists (GENERIC_GDT_PR_CONNECT_PATH)
			&& PropertyExists (GENERIC_GDT_PR_CONNECT_MODE)
			&& (PropertyHasNewValue (GENERIC_GDT_PR_CONNECT_PATH, pin) || PropertyHasNewValue (GENERIC_GDT_PR_CONNECT_MODE, pin)) )
		UTL_GDT_SYNTAX (GENERIC.Connect, pin, 
			GetPropertyValueIntS (GENERIC_GDT_PR_CONNECT_PATH, pin), GetPropertyValueIntS (GENERIC_GDT_PR_CONNECT_MODE, pin));
#endif
}

// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams 
// and those are hardware type specific.
//
void GENERIC_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
#if 0		//	intended as an example only

	switch (operation)
	{
		case GENERIC_GDT_OP_INITIALIZE:
			GENERIC.Initialize (pins);
			break;
		case GENERIC_GDT_OP_MEASURE:
			GENERIC.StartMeasure (pins, 
				GetPropertyValueIntM1D      (GENERIC_GDT_PR_MEASURE_TYPE,	pins),
				GetPropertyValueFloatM1D    (GENERIC_GDT_PR_MEASURE_RANGE,	pins),
				GetPropertyValueIntM1D      (GENERIC_GDT_PR_MEASURE_MODE,	pins),
				GetPropertyValueUnsignedM1D (GENERIC_GDT_PR_MEASURE_SAMPLES,pins),
				GetPropertyValueFloatM1D    (GENERIC_GDT_PR_MEASURE_DELAY,	pins),
				GetPropertyValueIntM1D      (GENERIC_GDT_PR_TRIGGER_MODE,	pins));
			break;
	}
#endif
}

//
//		keep function name below all lower case
//

//-------------------------------------------------------------------------------------------------
// get_generic_driver_instance
//-------------------------------------------------------------------------------------------------

extern "C" UTL_DRIVER* get_generic_driver_instance()
{
 	if ( GENERICDriver == NULL )
	{
		GENERICDriver = new GENERIC_DRIVER();
	}
	return GENERICDriver;
}


//-------------------------------------------------------------------------------------------------
// Start of Generic API
//-------------------------------------------------------------------------------------------------

void UTL_GENERIC::SetForceV ( const IntM	&volts )
{
	//	Profiler support
	IDRIVER_TRACE();

	//	GENERICDriver->GetPropertyManager()->SetProperty( GENERIC_PR_VFORCE_ID, volts );
}

IntM UTL_GENERIC::GetForceV ( void )
{
	//	Profiler support
	IDRIVER_TRACE();

	IntM volts;

	GENERICDriver->GetPropertyManager()->GetProperty( GENERIC_PR_VFORCE_ID, volts );

	return volts;
}

void UTL_GENERIC::SetRangeV (const IntM	&volts )
{
	//	Profiler support
	IDRIVER_TRACE();

	//	GENERICDriver->GetPropertyManager()->SetProperty( GENERIC_PR_VRANGE_ID, volts );
}

IntM UTL_GENERIC::GetRangeV ( void )
{
	//	Profiler support
	IDRIVER_TRACE();

	IntM volts;

 	GENERICDriver->GetPropertyManager()->GetProperty( GENERIC_PR_VRANGE_ID, volts );

	return volts;
}



