

///////////////////////////////////////////////////////
//
//		DIGITAL APPS DRIVER
//
//
///////////////////////////////////////////////////////

//
#include "digital.h"    // class def for DIGITAL_DRIVER 


//
/////////////////////////////////////////////////////////////////
//


// global instance of DIGITAL_DRIVER class.
DIGITAL_DRIVER	*DIGITALDriver = NULL;


//
//		keep instance name below lower case
//

//---------------------------------------------------------
// get_digital_driver_instance
//---------------------------------------------------------

extern "C" UTL_DRIVER* get_digital_driver_instance()
{
 	if ( DIGITALDriver == NULL )
	{
		DIGITALDriver = new DIGITAL_DRIVER();
	}
	return DIGITALDriver;
}

