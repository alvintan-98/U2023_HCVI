#ifndef _CSC_APG_STEERING_PER_SIGNAL_INTERFACE_H_
#define _CSC_APG_STEERING_PER_SIGNAL_INTERFACE_H_

#include <CscDmdApi.h>

/**
 Description:
 \n CSCAPGSteeringPerSignalInterface is the abstract class with which the user can 
 access the Algorithmic Pattern Generator (APG) Steering information represented 
 in the test program. This class documents the contract between the user and the system for
 APG Steering access.
*/
class CSCAPGSteeringPerSignalInterface
{
   public:
       virtual ~CSCAPGSteeringPerSignalInterface() {}

   /**
      Retrieves the APG Steering information for the specified APG Steering block as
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
      \par Synopsis cscTester->APGSteering()->Signal()->getResource(CSC::DMD::CSCAPGSignalType &mainSignalType,  CSC::DMD::CSCAPGSignalType &altSignalType, CSC::DMD::CSCAPGResourceID &mainAPGResource, CSC::DMD::CSCAPGResourceID &altAPGResource)

      \param[out] mainSignalType - main signal type Enum.
      \arg APGSIGTYPE_IN: input signal
      \arg APGSIGTYPE_OUT: Output signal
      \arg APGSIGTYPE_IO: bidirectional signal
      \arg APGSIGTYPE_ADDR: address pin
      \param[out] altSignalType - alternate signal type Enum.
      \arg APGSIGTYPE_IN: input signal
      \arg APGSIGTYPE_OUT: Output signal
      \arg APGSIGTYPE_IO: bidirectional signal
      \arg APGSIGTYPE_ADDR: address pin
      \param[out] mainAPGResource - Enum.
      \arg X0-X15 - address counter X segment signals (starts at 0)
      \arg Y0-Y15 - address counter Y segment signals (starts at 16)
      \arg Z0-Z15 - address counter Z segment signals (starts at 32)
      \arg D0-D35 - input signals
      \arg O0-O35 - output signals
      \arg IO0-IO35 - bidirectional signals
      \param[out] altAPGResource - Enum.
      \arg X0-X15 - address counter X segment signals (starts at 0)
      \arg Y0-Y15 - address counter Y segment signals (starts at 16)
      \arg Z0-Z15 - address counter Z segment signals (starts at 32)
      \arg D0-D35 - input signals
      \arg O0-O35 - output signals
      \arg IO0-IO35 - bidirectional signals
      \par Example
      \code
       CSCAPGSignalType mainSignalType;
       CSCAPGSignalType altSignalType;
       CSCAPGResourceID mainAPGResource;
       CSCAPGResourceID altAPGResource;
       cscTester->APGSteering(myAPGSteering)->Signal("Sig049")->getResource(mainSignalType, 
                                                                              altSignalType,
                                                                              mainAPGResource, 
									      altAPGResource);
      \endcode
      \see Programming Reference - Algorithmic Pattern Generator
   */
    virtual void getResource(CSC::DMD::CSCAPGSignalType &mainSignalType,
                             CSC::DMD::CSCAPGSignalType &altSignalType,
                             CSC::DMD::CSCAPGResourceID &mainAPGResource,
                             CSC::DMD::CSCAPGResourceID &altAPGResource) = 0;
};

#endif
