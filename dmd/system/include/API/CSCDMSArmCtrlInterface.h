#ifndef INCLUDE_CSCARMCTRLINTERFACE_H_HEADER_INCLUDED_BD6C1915
#define INCLUDE_CSCARMCTRLINTERFACE_H_HEADER_INCLUDED_BD6C1915
#include "CscDmdApi.h"

// CLASS - Interface
//     CSCDMSArmCtrlInterface
// 
// ABSTRACT
// The CSCDMSArmCtrlInterface class defines public access to Arm the MSI
// Instruments.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// controlling the Arming the AWG to generate a waveform and Arming the ACP for
// a capture. This is the Customer API (Application Interface).
// 
// The responsibilities include:
// * Arming the generator on the AWG.
// * Arming the digitizer on the ACP.
//##ModelId=425B13BD0314
class CSCDMSArmCtrlInterface
{
  public:
      virtual ~CSCDMSArmCtrlInterface() {}

    // INTERFACE - APPLICATION
    // Arm - public interface definition for the CSCDMSArmCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will do one of two things depending on if the Signal Group includes
    // AWG's and/or DIG's. This is a per channel feature as identified by the
    // Signal Group Identifier.
    // 
    // For a Signal that is an AWG: Arm the AWG in preparation of waveform
    // generation. In reality, this operation will prepare the instrument so
    // that it starts properly. 
    // 
    // For a Signal that is an DIG: This will arm a digitizer channel in
    // preparation of data capture.
    // 
    // NOTE: The clock will be started by the arming process and set to the
    // programmed or default value.
    //##ModelId=425B13F701EB
    virtual void Arm() = 0;

    // INTERFACE - APPLICATION
    // getStatus - public interface definition for the CSCDMSArmCtrlInterface
    // class
    // 
    // RETURN VALUES
    // This returns the status of the arm condition. The values may be:
    // a) The instrument is DMS_ARMED:
    //     1) The Arm() method has been called
    //     2) The instrument is setup for a trigger.
    //     3) The instrument is now waiting for trigger event.
    // b) The instrument is DMS_DISARMED:
    //     1) Either the Arm() method has not been called
    //     - OR -
    //     2) The instrument was armed and a trigger event has occured.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will do one of two things depending on if the Signal Group includes
    // AWG's and/or ACP's.
    // 
    // For a Signal that is an AWG: This will return if the waveform generator
    // is armed or disarmed.
    // 
    // For a Signal that is an DIG: This will return if the digitizer channel
    // is armed or disarmed. 
    //##ModelId=425B13FB01DB
    virtual CSC::DMD::CSCDMSArmStatus getStatus() const = 0;
};
#endif /* INCLUDE_CSCARMCTRLINTERFACE_H_HEADER_INCLUDED_BD6C1915 */
