
#if !defined(_cbit_h_)
#define _cbit_h_

//#include "Unison.h"
//#include "UnisonDriver.h"
#include "UTLDriver.h"
#include "target_name.h"


class CBIT_DRIVER : public UTL_DRIVER {
public:
    // constructor creates single object
    CBIT_DRIVER( );
    CBIT_DRIVER( UTL_DRIVER_TYPE driver_type ) : UTL_DRIVER("cbit", BUILD_ID, driver_type) {} ; 

    // create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode );
};

// global pointer to single driver instance
//extern CBIT_DRIVER *CBITDriver ;
// instance of UTL_CBIT to be exported to applications
//extern UTL_CBIT UTL::CBIT;


#endif
