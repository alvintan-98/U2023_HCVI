

///////////////////////////////////////////////////////
//
//		DIGITAL APPS DRIVER
//
//
///////////////////////////////////////////////////////

#if !defined (_digital_h_)
#define _digital_h_

//
#include "UnisonDriver.h"


//
/////////////////////////////////////////////////////////////////
//

class UTL_DRIVER_MESSAGE;

class DIGITAL_DRIVER : public UTL_DRIVER
{

	public:

	// static DIGITAL_DRIVER* DIGITALDriver;

  	// constructor creates single object 
  	DIGITAL_DRIVER( );
   DIGITAL_DRIVER( UTL_DRIVER_TYPE driver_type );
  	virtual ~DIGITAL_DRIVER( ) { } ;
  
  	// create and register resource and properties
	void Initialize( UTL_DRIVER_MODE driver_mode );
	
    //RceiveMessage
    //Used in System GDT to get DIGITAL SyncRef connect status
    void ReceiveMessage(const UTL_DRIVER_MESSAGE& message);

};


extern	DIGITAL_DRIVER		 *DIGITALDriver ;
extern	UTL_PROPERTY_MANAGER *digitalPropertyManager;


namespace UTL {
    void DoSetupSearch(const PinML& Pins, const Parameter& Param, const FloatS& Minimum, const FloatS& Maximum, const StringS& BurstName);
    void DoExecuteSearchStep(UnsignedM1D& Result, const StringS& BurstName, const FloatM1D& Value);
    void DoRestoreSearchParam();
    DigitalSearchStatusM DoExecuteSearch(const PinML& Pins, const Axis& AxisObject, const StringS& BurstName, DigitalSearchAlgorithmS Algorithm);
    void DoReadSearchResult(FloatM1D& Result, const FloatM1D& SimulatedValue);
    void DoReadSearchAllPass(FloatM& Result, const FloatM& SimulatedValue);
    void DoReadSearchLastPass(FloatM& Result, const FloatM& SimulatedValue);
}

#endif
