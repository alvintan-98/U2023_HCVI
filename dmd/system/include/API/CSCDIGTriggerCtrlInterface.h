#ifndef INCLUDE_CSCDIGTRIGGERCTRLINTERFACE_H_HEADER_INCLUDED_BD6C792D
#define INCLUDE_CSCDIGTRIGGERCTRLINTERFACE_H_HEADER_INCLUDED_BD6C792D
#include "CSCDMSTriggerCtrlInterface.h"

// CLASS - Interface
//     CSCDIGTriggerCtrlInterface
// 
// ABSTRACT
// The CSCDIGTriggerCtrlInterface class defines public access to the trigger
// controls specifically on the Digitizer.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// controlling the Trigger's on the DMSDIG (digitizer). This is the Customer
// API (Application Interface).
// 
// The responsibilities include:
// * Selecting the digitizers trigger input signal
// * Selecting the digitizers trigger output signal
// * Setting the digitizers trigger mode
// * Forcing a digitizer trigger
// * Getting the trigger status of a digitizer module
// * Selecting the digitizer modules comparator trigger level
// * Enabling the digitzer modules triggers.
//##ModelId=425C0A8C01F0
class CSCDIGTriggerCtrlInterface : public CSCDMSTriggerCtrlInterface
{
  public:
      virtual ~CSCDIGTriggerCtrlInterface() {}

    // INTERFACE - APPLICATION
    // setDigitizerLevel - public interface definition for the
    // CSCDIGTriggerCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the threshold level of the comparator used to generate
    // digitizer module (DM) trigger. This is used to generate a trigger based
    // on the users signal passing through the DM comparator threshold. If the
    // digitizer module is selected as the input trigger and enabled, this
    // trigger event would be used to begin waveform sampling.
    //##ModelId=425C0AA70149
    virtual void setDigitizerLevel(
        // This sets the digitizer trigger level based on the pins in the
        // signal group.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double desired_vtrig) = 0;

    // INTERFACE - APPLICATION
    // getDigitizerLevel - public interface definition for the
    // CSCDIGTriggerCtrlInterface class
    // 
    // RETURN VALUES
    // This returns the digitizer trigger level based on the pins in the signal
    // group.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current threshold level of the comparator used to
    // generate digitizer module (DM) trigger. This is used to check the DM
    // trigger level to see what it is currently set to and determine if it
    // needs to be changed.
    //##ModelId=425C0AA7014B
    virtual double getDigitizerLevel() const = 0;

    // INTERFACE - SUBSYSTEM
    //   setDigitizerEnable - public interface definition for the
    // CSCDIGTriggerCtrlInterface class
    // 
    // RETURN VALUE
    //   None.
    // 
    // EXCEPTIONS
    // 
    // 
    // BEHAVIOR DESCRIPTION
    // This will enable the digitizer trigger. When enabled, the digitizer will
    // be permitted to generate an input trigger when the the input waveform
    // crosses the threshold.
    //##ModelId=42BC3CA503B9
    virtual void setDigitizerEnable() = 0;

    // INTERFACE - SUBSYSTEM
    //   isDigitizerEnable - public interface definition for the
    // CSCDIGTriggerCtrlInterface class
    // 
    // RETURN VALUE
    // An enable will permit trigger generation. 
    // false = Disabled
    // true = Enabled
    // 
    // EXCEPTIONS
    // 
    // 
    // BEHAVIOR DESCRIPTION
    // This is the method for getting the digitizer trigger enable state. When
    // enabled, the digitizer will be permited to generate an input trigger
    // when the the input waveform crosses the threshold.
    //##ModelId=42BC3CAA00BB
    virtual bool isDigitizerEnable() const = 0;
    // INTERFACE - SUBSYSTEM
    //   setDigitizerDisable - public interface definition for the
    // CSCDIGTriggerCtrlInterface class
    // 
    // RETURN VALUE
    //   None.
    // 
    // EXCEPTIONS
    // 
    // 
    // BEHAVIOR DESCRIPTION
    // This will disable the digitizer trigger. When disabled, the digitizer
    // will not be permitted to generate an input trigger.
    //##ModelId=439F01EA0029
    virtual void setDigitizerDisable() = 0;

};
#endif /* INCLUDE_CSCDIGTRIGGERCTRLINTERFACE_H_HEADER_INCLUDED_BD6C792D */
