#ifndef _CSC_APG_STEERING_PER_RESOURCE_INTERFACE_H_
#define _CSC_APG_STEERING_PER_RESOURCE_INTERFACE_H_

#include "iostream"
#include "sstream"
#include "InstrumentWaveformDefs.h"
#include <vector>

/**
 Description:
 \n CSCAPGSteeringPerResourceInterface is the abstract class with which the user can 
 access the Algorithmic Pattern Generator (APG) Steering information represented 
 in the test program. This class documents the contract between the user and the system for
 APG Steering access.
*/
class CSCAPGSteeringPerResourceInterface
{
   public:
       virtual ~CSCAPGSteeringPerResourceInterface() {}

   /**
      Retrieves per APG resource information for the specified APG Steering block as
      defined in the STIL files loaded for the job. An example APG Steering block is as follows:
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
      \par Synopsis cscTester->APGSteering()->Resource()->getSignalNames(std::vector<std::string>& signalNameListMain, std::vector<std::string>& signalNameListAlt)

      \param[out] signalNameListMain - list of main signal names.
      \param[out] signalNameListAlt - list of alternatei signal names.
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
      \see Programming Reference - Algorithmic Pattern Generator
   */
    virtual void getSignalNames(std::vector<std::string>& signalNameListMain, 
        std::vector<std::string>& signalNameListAlt) = 0;
};

#endif
