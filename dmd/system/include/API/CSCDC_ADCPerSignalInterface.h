
//##ModelId=400EC2CA039E
#ifndef __CSCADCPERSIGNALINTERFACE_H__
#define __CSCADCPERSIGNALINTERFACE_H__

#include <string>
#include <vector>
#include "CscDmdApi.h"

/**
Description:
 \n CSCADCPerSignalInterface is the abstract class with which the user can 
 access the ADC information represented in the test program.
 This class documents the contract between the user and the system for
  ADC access.
*/
class CSCADCPerSignalInterface{
public:    
    virtual ~CSCADCPerSignalInterface() {}

    /**
    Connect the ADC circuitry to the DUT for the specified signal or signal group 
    in order to enable an ADC conversion. The Pass/Fail functional path is disconnected and replaced by 
    the path to the ADC. If a signal group is specified, only the first elemental signal of the first qualified site 
    will be connected.
    \par Synopsis cscTester->ADC()->Signal()->connect()
    \return void
    \par Example 
    \code
    cscTester->ADC()->Signal("mySig")->connect();
    \endcode
    \see disconnect();  
    */
    //##ModelId=400EC2CE0277
    virtual void connect() = 0;
   
    /**
    Disconnects the ADC circuitry from the DUT and establishes a connection to the functional path for the specified signal or signal group.
    If a signal group is specified, only the first elemental signal of the first qualiifed site will be disconnected
    \par Synopsis cscTester->ADC()->Signal()->disconnect()
    \return void
    \pre   Default Conditions: disconnect 
    \par Example
    \code
    cscTester->ADC()->Signal("mySig")->disconnect();
    \endcode
    \see connect(); 
    */
    //##ModelId=400EC2CE0279
    virtual void disconnect() = 0;
      
    /**
    Gets the Connect/Disconnect status of the ADC for the specified signal or signal group on the first active site. 
    If a signal group is specified, the first signal element of the first active site is used to get the status.
    \n
    \n Note: Use the connect() and disconnect() API's to set the connect/disconnect status for the ADC.
    \par Synopsis cscTester->ADC()->Signal()->getConnectStatus()
    \return CSCConnectStatus -  Enum CSCConnectStatus
    \arg CONNECT - the ADC is connected to the signal
    \arg DISCONNECT - the ADC is disconnected from the signal
    \par Example 
    \code
    CSCConnectStatus status = cscTester->ADC()->Signal("mySig")->getConnectStatus();
    \endcode
    \see connect();
    \n disconnect();
    */
    //##ModelId=415CB90002F6
    virtual CSC::DMD::CSCConnectStatus getConnectStatus() = 0;

    /**
    Connect multiple ADC circuitry to the DUT for the specified signal or signal group 
    in order to enable an ADC conversion. The Pass/Fail functional path is disconnected and replaced by 
    the path to the ADC. If a signal group is specified, all member signals in the group will be connected if they 
    are all on different DPIN96's since there is only one ADC on each board. 
    If a multisite signal or a signal group has more than one channel on the same DPIN96, only one channel will be connected to 
    each DPIN96.  
    \n NOTE: Do not mix with cscTester->ADC()->connect()/disconnect(). Use only connectMultiple() and disconnectMultiple() as a pair.
    \n NOTE: Do not use cscTester->ADC()->start()/get(). Use only with cscTester->ADC()->Signal()->start()/get().
    \par Synopsis cscTester->ADC()->Signal()->connectMultiple()
    \return void
    \par Example 
    \code
    cscTester->ADC()->Signal("mySig")->connectMultiple();
    \endcode
    \see disconnectMultiple();  
    */
    virtual void connectMultiple() = 0;

    /**
    Disconnects multiple ADC circuitry from the DUT and establishes a connection to the functional path for the specified signal or signal group.
    It is designed for the signal that uses only one channel on each DPIN96, so that they can disconnect from each DPIN96's ADC 
    at the same time. 
    \n NOTE: Do not mix with cscTester->ADC()->connect()/disconnect(). Use only connectMultiple() and disconnectMultiple() as a pair.
    \n NOTE: Do not use cscTester->ADC()->start()/get(). Use only with cscTester->ADC()->Signal()->start()/get().
    It is not recommended to mix with the connect() and disconnect().  
    The connectMultiple() and disconnectMultiple() should be used as a pair. The connect() and disconnect() should be used as a pair.
    \par Synopsis cscTester->ADC()->Signal()->disconnectMultiple()
    \return void
    \pre   Default Conditions: disconnect 
    \par Example
    \code
    cscTester->ADC()->Signal("mySig")->disconnectMultiple();
    \endcode
    \see connectMultiple(); 
    */
    virtual void disconnectMultiple() = 0;

    /**
    Triggers the start of an Analog-to-Digital conversion. 
    Before calling this API, you must call connectMultiple() to connect the signals to be used for the conversion to the ADC and
    set a long enough delay to allow time for the conversion to be completed.
    \par Synopsis cscTester->ADC()->Signal("mySig")->start()
    \return void
    \pre Dependency: connectMultiple(), setDelay(); 
    \par Example 
    \code
    double delay = 1.0e-3;      // give 1ms delay
    // assume that it is multi-site and "mySig" uses only one channel on each DPIN96 for each site
    cscTester->ADC()->Signal("mySig")->connectMultiple();
    cscTester->ADC()->setDelay(delay);
    cscTester->ADC()->Signal("mySig")->start();
    double rawData;
    CSC_SERIAL_BLOCK_BEGIN
        rawData = cscTester->ADC()->Signal("mySig")->get();
        cout << "site " << *cscIter << " result = " << rawData;
	// To apply the ADC calibration factor add one of these calls depending on the measure type
	double measResult = cscTester->PinPMU()->Signal("mySig")->convertMI(rawData, DPIN96_IRANGE_512UA, forceVolts);
	double measResult = cscTester->PinPMU()->Signal("mySig")->convertMV(rawData, DPIN96_VRANGE_8V);
    CSC_SERIAL_BLOCK_END
    cscTester->ADC()->Signal("mySig")->disconnectMultiple();
    \endcode
    \see also get();
    */
    virtual void start() = 0;

    /**
    Reads back the raw uncalibrated conversion result from the ADC. 
    Before calling this API it is necessary to set a long enough delay to allow time for the conversion to be completed.
    \par Synopsis cscTester->ADC()->Signal("mySig")->get()
    \return double - the voltage conversion from the ADC.
    \pre Dependency: setDelay(), start(); 
    \code
    double delay = 1.0e-3;      // give 1ms delay
    // assume that it is multi-site and "mySig" uses only one channel on each DPIN96 for each site
    cscTester->ADC()->Signal("mySig")->connectMultiple();
    cscTester->ADC()->setDelay(delay);
    cscTester->ADC()->Signal("mySig")->start();
    double rawData;
    CSC_SERIAL_BLOCK_BEGIN
        rawData = cscTester->ADC()->Signal("mySig")->get();
        cout << "site " << *cscIter << " result = " << rawData;
	// To apply the ADC calibration factor add one of these calls depending on the measure type
	double measResult = cscTester->PinPMU()->Signal("mySig")->convertMI(rawData, DPIN96_IRANGE_512UA, forceVolts);
	double measResult = cscTester->PinPMU()->Signal("mySig")->convertMV(rawData, DPIN96_VRANGE_8V);
    CSC_SERIAL_BLOCK_END
    cscTester->ADC()->Signal("mySig")->disconnectMultiple();
    \endcode
    \see also setDelay();
    */
    virtual double get() = 0;


};


#endif // __CSCADCPERSIGNALINTERFACE_H__



