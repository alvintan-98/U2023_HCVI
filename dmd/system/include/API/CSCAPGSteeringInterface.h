#ifndef _CSC_APG_STEERING_INTERFACE_H_
#define _CSC_APG_STEERING_INTERFACE_H_

#include <vector>
#include "CSCAPGSteeringPerSignalInterface.h"
#include "CSCAPGSteeringPerResourceInterface.h"

/**
 Description:
 \n The Algorithmic Pattern Generator (APG) Steering Interface class defines the interfaces
 allowing users to access the APG Steering APIs. It is a pure abstract interface class which gets 
 exposed and included in the end user's test program to enable access to the APG Steering related API's.
 */
class CSCAPGSteeringInterface 
{
   public:
       virtual ~CSCAPGSteeringInterface() {}

    /**
       Returns the list of signals and signal groups defined by the specified 
       APG Steering block. An example APG Steering block is as follows:
       \code
       UserAPGSteering FlashMem1 {
       //          Main    Alt     Main      Alt
       //  Signal  Signal  Signal  APG       APG
       //  Name    Type    Type    Resource  Resource
         { Sig001, Addr,   Addr,    X0,       X14 };
	 { Sig002, Addr,   Addr,    X1,       X15 };
	 { Sig024, Addr,   Addr,    Y0,       Y14 };
	 { Sig025, Addr,   Addr,    Y1,       Y15 };
	 { Sig048, IO,     IO,      Z0,       D18 };
	 { Sig049, IO,     IO,      Z1,       D19 };
       }
       \endcode
       \par Synopsis cscTester->APGSTeering()->getSignalNames(std::vector<std::string> & sigNames)
       \param[out] sigNames Signal names - if the vector contains elements before it is passed to the 
       function those elements will be removed before adding the defined signals and signal groups.
       \return void
       \par Example 
       \code
       // Assumes that Signal1, Signal2 and Group1 are defined in the 
       // APG Sterring block in the STIL file
       std::vector<std::string> sigList; 
       std::vector<std::string>::const_iterator iter;
       cscTester->APGSteering("myAPGSteering")->getSignalNames(sigList); 
       std::cout << "APG Steering Signals and Groups: ";
       for(iter = sigList.begin(); iter != sigList.end(); ++iter)
       {
           std::cout << *iter << " ";
       }
       std::cout << std::endl;
       \endcode
       Output: APG Steering Signals and Groups: Signal1 Signal2 Group1
       \see Programming Reference - Algorithmic Pattern Generator
    */
    virtual void getSignalNames(std::vector<std::string> &sigNames) = 0;

    
    /**
       Retrieves the per signal APGSteering object for the specified signal name or signal group. 
       \par synopsis cscTester->APGSteering()->Signal(const std::string& name)
       \param [in] name - specified signal name
       \return CSCAPGSteeringPerSignalInterface *
       \par Example 
       \code
       CSCAPGSignalType mainSignalType;
       CSCAPGSignalType altSignalType;
       CSCAPGResourceID mainAPGResource;
       CSCAPGResourceID altAPGResource;
       CSCAPGSteeringPerSignalInterface* perSignalAPGSteering;

       perSignalAPGSteering = cscTester->APGSteering("myAPGSteering")->Signal("mySignal");
       perSignalAPGSteering->getResource(mainSignalType, altSignalType,
                                         mainAPGResource, altAPGResource);


       //or it can be used in combination as follows:
       CSCAPGSignalType mainSignalType;
       CSCAPGSignalType altSignalType;
       CSCAPGResourceID mainAPGResource;
       CSCAPGResourceID altAPGResource;
       cscTester->APGSteering(myAPGSteering)->Signal("mySignal")->getResource(mainSignalType, 
                                                                              altSignalType,
                                                                              mainAPGResource, 
									      altAPGResource);
       \endcode
    */ 
    virtual CSCAPGSteeringPerSignalInterface * Signal(const std::string &name) = 0;

    /**
     Directs the sequencer to apply the specified STIL APG Steering block
     when the next pattern burst occurs.
     \par Synopsis cscTester->APGSteering(const std::string &name)->apply()
     \return void
     \par Example
     \code
     cscTester->APGSteering("myAPGSteering")->apply();
     cscExec->Test()->setCurrentName("Func_APG");
     cscExec->Test()->setCurrentNumber(200);
     cscExec->Test()->func();
     if (cscExec->Test()->getResult() == FAIL) {
         cscExec->Bin()->set("ffail_bin", STOP);
     }
     \endcode
    */    
    virtual void apply() = 0;


    /**
       Retrieves the per resource APGSteering object for the specified APG resource. 
       \par synopsis cscTester->APGSteering()->Resource(const CSCAPGResourceID apgResource)
       \param [in] apgResource - specified APG resource
       \return CSCAPGSteeringPerResourceInterface *
       \par Example 
       \code
       CSCAPGSteeringPerResourceInterface* perResourceAPGSteering;
       vector<string> signalNameListMain, signalNameListAlt;
       perResourceAPGSteering = cscTester->APGSteering("myAPGSteering")->Resource(X0);
       perResourceAPGSteering->getSignalNames(signalNameListMain, signalNameListAlt);


       //or it can be used in combination as follows:
       vector<string> signalNameListMain, signalNameListAlt;
       cscTester->APGSteering("myAPGSteering")->Resource(X0)->getSignalNames(signalNameListMain, 
                                                                             signalNameListAlt);
       \endcode
    */ 
    virtual CSCAPGSteeringPerResourceInterface * Resource(const CSC::DMD::CSCAPGResourceID apgResource) = 0;
};

#endif
