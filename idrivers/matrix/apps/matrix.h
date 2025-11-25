
#if !defined(_matrix_h_)
#define _matrix_h_

//#include "Unison.h"
//#include "UnisonDriver.h"
#include "target_name.h"
#include "UTLDriver.h"

class MATRIX_DRIVER : public UTL_DRIVER {
public:
    // constructor creates single object
    MATRIX_DRIVER( );
    MATRIX_DRIVER( UTL_DRIVER_TYPE driver_type ) : UTL_DRIVER("matrix", BUILD_ID, driver_type) {} ; 

    // create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode );
};

// global pointer to single driver instance
//extern MATRIX_DRIVER *MATRIXDriver ;
// instance of UTL_MATRIX to be exported to applications
//extern UTL_MATRIX UTL::MATRIX;


#endif
