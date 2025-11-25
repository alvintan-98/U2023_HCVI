

///////////////////////////////////////////////////////
//
//		DIGITAL DIAG DRIVER
//
//
///////////////////////////////////////////////////////

#if !defined (_digital_diag_h_)
#define _digital_diag_h_

//
#include "digital.h"


//
/////////////////////////////////////////////////////////////////
//


class DIGITAL_DIAG_DRIVER : public DIGITAL_DRIVER
{

	public:

	static DIGITAL_DIAG_DRIVER* DIGITALDriver;

  	// constructor creates single object 
   DIGITAL_DIAG_DRIVER( UTL_DRIVER_TYPE driver_type );
  	virtual ~DIGITAL_DIAG_DRIVER( )  { } ;
  
  	// create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode );
};



#endif
