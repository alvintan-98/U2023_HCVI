//****************************************************************************
//
//   File Name: CSCDC_ADCInterface.h 
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2004, 2005, 2006
//
//   Description:   CSCADCInterface class exposes the user to ADC APIs. 
//                 
//-----------------------------------------------------------------------------
//=============================================================================


//##ModelId=400EC2CA0285
#ifndef __CSCADCINTERFACE_H__
#define __CSCADCINTERFACE_H__

#include <string>
#include <vector>
#include "CSCDC_ADCPerSignalInterface.h"

/**
 Description: 
 \n The ADC interface class defines the interfaces allowing the user to access the ADC API's.
 It is a pure abstract interface class which will be exposed and included at the end
 user's test program to allow access to the ADC API's.
*/
class CSCADCInterface
{
public:
    virtual ~CSCADCInterface() {}

    /**  
    Retrieves the per signal ADC object with the given signal name or signal group. 
    \par Synopsis cscTester->ADC()->Signal(const std::string& name)
    \param [in] name - specified signal name or signal group
    \return CSCADCPerSignalInterface* - returns the pointer of for the Per Signal ADC object.  
    \par Example 
    \code
    CSCADCPerSignalInterface *perSignalADC = cscTester->ADC()->Signal("myADCsigs");
    perSignalADC->connect();

    //or it can be used in combination as follows:
    cscTester->ADC()->Signal("myADCsigs")->connect();
    \endcode
    */
   //##ModelId=400EC2CE017C
    virtual CSCADCPerSignalInterface* Signal( const std::string& name) = 0;

    /**
    Triggers the start of an Analog-to-Digital conversion. 
    Before calling this API, you must call connect() to connect the signal to be used for the conversion to the ADC and
    set a long enough delay to allow time for the conversion to be completed.
    \par Synopsis cscTester->ADC()->start()
    \return void
    \pre Dependency: connect(), setDelay(); 
    \par Example 
    \code
    double delay = 1.0e-3;      // give 1ms delay
    cscTester->ADC()->Signal("mySig")->connect();
    cscTester->ADC()->setDelay(delay);
    cscTester->ADC()->start();
    double rawData = cscTester->ADC()->get();
    // To apply the ADC calibration factor add one of these calls depending on the measure type
    double measResult = cscTester->PinPMU()->Signal("mySig")->convertMI(rawData, DPIN96_IRANGE_512UA, forceVolts);
    double measResult = cscTester->PinPMU()->Signal("mySig")->convertMV(rawData, DPIN96_VRANGE_8V);
    \endcode
    \see get();
    \n setDelay();
    */
   //##ModelId=4047E9E30067
    virtual void start() = 0;

    /**
    Reads back the raw uncalibrated conversion result from the ADC. 
    Before calling this API it is necessary to set a long enough delay to allow time for the conversion to be completed.
    \par Synopsis cscTester->ADC()->get()
    \return double - the voltage conversion from the ADC.
    \pre Dependency: setDelay(), start(); 
    \par Example
    \code
    double delay = 1.0e-3;      // give 1ms delay
    cscTester->ADC()->Signal("mySig")->connect();
    cscTester->ADC()->setDelay(delay);
    cscTester->ADC()->start();
    double rawData = cscTester->ADC()->get();
    // To apply the ADC calibration factor add one of these calls depending on the measure type
    double measResult = cscTester->PinPMU()->Signal("mySig")->convertMI(rawData, DPIN96_IRANGE_512UA, forceVolts);
    double measResult = cscTester->PinPMU()->Signal("mySig")->convertMV(rawData, DPIN96_VRANGE_8V);
    \endcode
    \see start();
    \n setDelay();
    */
   //##ModelId=4047E9E30071
    virtual double get() = 0;

    /**
    Sets the settling delay time used by the ADC API: start(). Call this API before triggering an ADC to do a conversion.
    After this API is called, the specified delay time will be stored in software. When ADC->start() is
    called, this delay time gets applied before the ADC is triggered to do the conversion. 
    \param [in] delayTime - delay time to set in seconds
    \arg UNIT seconds
    \return void
    \pre  The default delay time is set to zero.
    \par Example 
    \code
    double delay = 1.0e-3;      // give 1ms delay
    cscTester->ADC()->Signal("mySig")->connect();
    cscTester->ADC()->setDelay(delay);
    \endcode
    \see getDelay();
    */
   //##ModelId=42095DA800D2
    virtual void setDelay(const double delayTime) = 0;

    /**
    Reads back the delay time set by the last call to the API: setDelay().
    \par Synopsis cscTester->ADC()->getDelay()
    \return double -   Return delay time setting. 
    \arg UNIT seconds 
    \par Example 
    \code
    double delay = cscTester->ADC()->getDelay();
    \endcode
    \see setDelay(); 
    */
   //##ModelId=42095DA80122
    virtual double getDelay() = 0;


    /**
    Returns the connected signal names by connectMultiple(). 
    \par Synopsis cscTester->ADC()->getConnectedSignals()
    \return void.
    \pre Dependency: connectMultiple(); 
    \par Example
    \code
    cscTester->ADC()->Signal("mySigA")->connectMultiple();
    cscTester->ADC()->Signal("mySigB")->connectMultiple();
    vector<string> signalList;
    vector<string>::iterator iter;
    cscTester->ADC()->getConnectedSignals(signalList);
    for (iter = signalList.begin(); iter != signalList.end(); ++iter) {
       cout << *iter << endl;
    }
    // The output will be:
    // mySigA
    // mySigB
    \endcode
    */
    virtual void getConnectedSignals(std::vector<std::string> &listOfSignals) = 0;


};


#endif // __CSCADCINTERFACE_H__





