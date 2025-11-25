//-----------------------------------------------------------------------------
// cmpu.h
//-----------------------------------------------------------------------------

#if !defined(_cpmu_h_)
#define _cpmu_h_

#include "UnisonDriver.h"


extern const	char *CPMU_VERSION;

class CPMU_DRIVER : public UTL_DRIVER
{
    public:
      // constructor creates single object 
      CPMU_DRIVER() : UTL_DRIVER(
            CPMU_NAME, CPMU_VERSION, UTL_DRIVER_TYPE_GENERIC_APPS )
      { };
      CPMU_DRIVER(UTL_DRIVER_TYPE  driver_type) : UTL_DRIVER(
            CPMU_NAME, CPMU_VERSION, driver_type)
      { };
      virtual ~CPMU_DRIVER() {} ;
      // create and register resource and properties
	  void Initialize( UTL_DRIVER_MODE driver_mode );

      // Define the load priority. 0 means the lowest priority. We need that for the CPMU property
      // manager to get a high ID number, otherwise the pin cache can get resized during a CPMU call of
      // the digital or other drivers and cause a crash.
      virtual int GetLoadPriority () {return 65535;}; 
    
};

extern CPMU_DRIVER	*CPMUDriver;


#endif
