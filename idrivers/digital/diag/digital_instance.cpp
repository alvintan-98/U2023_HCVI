

///////////////////////////////////////////////////////
//
//		DIGITAL DIAG DRIVER
//
//
///////////////////////////////////////////////////////

//
#include "digital_diag.h"    // class def for DIGITAL_DIAG_DRIVER 


//
/////////////////////////////////////////////////////////////////
//


// global instance of DIGITAL_DRIVER class.
DIGITAL_DRIVER	*DIGITALDiagDriver = NULL;


//
//		keep instance name below lower case
//

//---------------------------------------------------------
// get_digital_driver_instance
//---------------------------------------------------------

extern "C" UTL_DRIVER* get_digital_driver_instance()
{
 	if ( DIGITALDiagDriver == NULL )
	{
		DIGITALDiagDriver = new DIGITAL_DIAG_DRIVER(UTL_DRIVER_TYPE_GENERIC_DIAG);
	}
	return DIGITALDiagDriver;
}

