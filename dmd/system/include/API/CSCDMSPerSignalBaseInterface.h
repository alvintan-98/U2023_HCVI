#ifndef INCLUDE_CSCANALOGPERSIGNALBASEINTERFACE_H_HEADER_INCLUDED_BD6C3454
#define INCLUDE_CSCANALOGPERSIGNALBASEINTERFACE_H_HEADER_INCLUDED_BD6C3454
#include "CSCDMSArmCtrlInterface.h"
#include "CSCDMSUtilityPinCtrlInterface.h"
#include "CSCDMSConnectionCtrlInterface.h"

// CLASS - Interface
//     CSCDMSPerSignalBaseInterface
// 
// ABSTRACT
// The CSCDMSPerSignalBaseInterface class defines public access to the
// interface of the subsystems that are common or basic to both MSI
// instruments,  DIG and AWG.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// access to the subsystems that are common to both MSI instruments. This is
// the Customer API (Application Interface).
// 
// The responsibilities are to provide access to the following Control
// Interface Classes:
// * CSCDMSArmCtrlInterface
// * CSCDMSDVMCtrlInterface
// * CSCDMSConnectionCtrlInterface
//##ModelId=425B0DE5039A
class CSCDMSPerSignalBaseInterface
{
  public:
      virtual ~CSCDMSPerSignalBaseInterface() {}

    // INTERFACE - APPLICATION
    // ArmCtrl - public interface definition for the CSCDIGPerSignalInterface
    // and CSCAWGPerSignalInterface classes
    // 
    // RETURN VALUES
    // The function returns the object pointer to Arming control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Arming Control pointer for access to a logical
    // grouping of the top level API's for the Analog Digitizer (DIG) and the
    // Analog Waveform Generator (AWG) modes and controls. The returned
    // interface class documents the contract between the user and the system
    // for Arm Control access.
    //##ModelId=425B0E1803D6
    virtual CSCDMSArmCtrlInterface* ArmCtrl() = 0;



    // INTERFACE - APPLICATION
    // UtilityPinCtrl - public interface definition for the
    // CSCDIGPerSignalInterface and CSCAWGPerSignalInterface classes
    // 
    // RETURN VALUES
    // The function returns the object pointer to Utility Pin control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Utility Pin Control pointer for access to a
    // logical grouping of the top level API's for the Analog Digitizer (DIG)
    // and the Analog Waveform Generator (AWG) modes and controls. The returned
    // interface class documents the contract between the user and the system
    // for Utility Pin Control access.
    //##ModelId=425B0E2801E2
    virtual CSCDMSUtilityPinCtrlInterface* UtilityPinCtrl() = 0;
    // INTERFACE - APPLICATION
    // ConnectionCtrl - public interface definition for the
    // CSCDIGPerSignalInterface and CSCAWGPerSignalInterface classes
    // 
    // RETURN VALUES
    // The function returns the object pointer to Connection control.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // The User will use the Connection Control pointer for access to a logical
    // grouping of the top level API's for the Analog Digitizer (DIG) and the
    // Analog Waveform Generator (AWG) modes and controls. The returned
    // interface class documents the contract between the user and the system
    // for Connection Control access.
    //##ModelId=43F26A1E017C
    virtual CSCDMSConnectionCtrlInterface* ConnectionCtrl() = 0;

};
#endif /* INCLUDE_CSCANALOGPERSIGNALBASEINTERFACE_H_HEADER_INCLUDED_BD6C3454 */
