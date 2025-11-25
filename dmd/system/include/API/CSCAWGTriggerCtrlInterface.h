#ifndef INCLUDE_CSCAWGTRIGGERCTRLINTERFACE_H_HEADER_INCLUDED_BCA10313
#define INCLUDE_CSCAWGTRIGGERCTRLINTERFACE_H_HEADER_INCLUDED_BCA10313

#include "CSCDMSTriggerCtrlInterface.h"

// CLASS - Interface
//     CSCAWGTriggerCtrlInterface
// 
// ABSTRACT
// The CSCAWGTriggerCtrlInterface class defines public access to the trigger
// controls specifically on the Analog Waveform Generator.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// controlling the Trigger's on the DMSAWG (Analog Waveform Generator). This is
// the Customer API (Application Interface).
// 
// The responsibilities include:
// * Selecting the AWG trigger input signal
// * Selecting the AWG trigger output signal
// * Setting the AWG trigger mode
// * Forcing a AWG trigger
//##ModelId=434C4CF701C7
class CSCAWGTriggerCtrlInterface : public CSCDMSTriggerCtrlInterface
{
  public:
      virtual ~CSCAWGTriggerCtrlInterface() {}

    // INTERFACE - SYSTEM
    // setWaveformEvent - public interface definition for the
    // CSCAWGTriggerCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will select a sample number in the waveform that will be
    // used to generate an output pulse on the "Scope Sync" on utility pins 0
    // and 1 when the sample number address is clocked.
    //##ModelId=434FDC40021A
    virtual void setWaveformEvent(
        // A sample number in the currently active waveform that will be used
        // to generate an output trigger. If a value for sample number that is
        // less than 0 is specified, all output trigger generation will be
        // inhibited. Passing a sample number value of LONG_MAX always causes
        // output trigger generation on the last sample of whatever waveform is
        // currently set to be the active waveform.
        // 
        // See the Instrument Specific API Parameter Addendum for ranges.
        signed int sampleNumber) = 0;

    // INTERFACE - SYSTEM
    // getWaveformEvent - public interface definition for the
    // CSCAWGTriggerCtrlInterface class
    // 
    // RETURN VALUES
    // The current sample number in the waveform that will be used to generate
    // an output trigger.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the sample number in the waveform that will
    // be used to generate an output pulse on the "Scope Sync" on utility pins
    // 0 and 1 when the sample number address is clocked.
    // 
    // If output trigger generation had been turned off by a previous
    // setWaveformEvent call, the value returned here will be -1 (a sample
    // number of -1 can never exist).
    // 
    // A returned value of LONG_MAX indicates that output trigger generation
    // had previously been specified for the last sample of whatever waveform
    // is currently set to be the active one.
    // 
    // Any value between 0 and (LONG_MAX - 1) is treated as a sample number in
    // the namespace of the currently active waveform. If the value is greater
    // than the # of samples in the currently active waveform the net effect
    // will be no output trigger generation.
    //##ModelId=434FDCED00CE
    virtual signed int getWaveformEvent() const = 0;

    // INTERFACE - SYSTEM
    // forcePacketAdvance - public interface definition for the
    // CSCAWGTriggerCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will send a software trigger to force the packet advance condition. This
    // is an instrument card feature where the instrument card is identified by
    // the Signal Group Identifier. Therefore, every channel on the identified
    // instrument card that is armed will trigger.
    //##ModelId=425C0327006B
    virtual void forcePacketAdvance() = 0;

};

#endif /* INCLUDE_CSCAWGTRIGGERCTRLINTERFACE_H_HEADER_INCLUDED_BCA10313 */

