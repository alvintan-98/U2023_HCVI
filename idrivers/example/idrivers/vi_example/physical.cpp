

///////////////////////////////////////////////////////
//
//		EXAMPLE PHYSICAL DRIVER
//
//	replace PHYSICAL below with the name of the driver
//
//	resources, hardware type, and properties below are 
//	as samples only and should modified and added to 
//	for the driver being created
//
///////////////////////////////////////////////////////


#include "UnisonDriver.h"
#include "physical.h"

//
//	this should be from the generic include file
//
enum GENERIC_GDT_PANEL
{
	GENERIC_GDT_PANEL_MAIN,
	GENERIC_GDT_PANEL_SECONDARY
};

PHYSICAL_DRIVER	*PHYSICALDriver = NULL;

// constructor creates single object 
PHYSICAL_DRIVER::PHYSICAL_DRIVER() 
	: UTL_DRIVER( PHYSICAL_NAME, PHYSICAL_GENERIC_NAME, PHYSICAL_VERSION, UTL_DRIVER_TYPE_PHYSICAL )
{
	// register all supported hardware types
	HWTypePHYSICAL	= RegisterHardwareType( "PHYSICAL" );
}

void PHYSICAL_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode)
{
  if ( UTL_DRIVER_MODE_RUNTIME ==  driver_mode )
	{
		UTL_RESOURCE_DESCRIPTOR *PHYSICAL_RESOURCE;

		//		args : Resource Type Name, IU Name, Number of Resources, Number Channels per Board, Instance Offset, Legacy Type
		PHYSICAL_RESOURCE = new UTL_RESOURCE_DESCRIPTOR( (const char *)"PHYSICAL", 4, 1, 1, EVc_AnalogPin );
#if 0
		PHYSICAL_RESOURCE->AddHardwareType( HWTypePHYSICAL, "PHYSICAL" );
		RegisterResource( PHYSICAL_RESOURCE );
#else
		return;
#endif
	}

	// register all properties
	RegisterProperty( new PHYSICAL_PR_VFORCE( UTL_PROPERTY_NORMAL ) );
	RegisterProperty( new PHYSICAL_PR_VRANGE( UTL_PROPERTY_NORMAL ) );

	//
	//	register the GDT panel for the hardware type
	// 		
	//	RegisterGDTPanel( HWTypePHYSICAL, GENERIC_GDT_PANEL_MAIN, "GDT_OVI_Link1", "PHYSICAL.xml", "PHYSICAL" );
}


//
//		keep instance name below lower case
//

extern "C" UTL_DRIVER* get_physical_driver_instance()
{
	if ( PHYSICALDriver == NULL )
	{
		PHYSICALDriver = new PHYSICAL_DRIVER();
	}

	return PHYSICALDriver;
}


