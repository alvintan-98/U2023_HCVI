#ifndef INCLUDE_CSCTRIGGERCTRLINTERFACEBASE_H_HEADER_INCLUDED_BD6C2DE9
#define INCLUDE_CSCTRIGGERCTRLINTERFACEBASE_H_HEADER_INCLUDED_BD6C2DE9
#include "CscDmdApi.h"

// CLASS - Interface 
//     CSCDMSTriggerCtrlInterface
// 
// ABSTRACT
// The CSCDMSTriggerCtrlInterface class allows public access to the trigger
// controls that are common or basic to both MSI instruments,  MSDIG and MSAWG.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// controlling the Trigger's common to both MSI instruments. This is the
// Customer API (Application Interface).
// 
// The responsibilities include:
// * Selecting the digitizers trigger input signal
// * Setting the digitizers trigger mode
// * Forcing a digitizer trigger
//##ModelId=425C030D0014
class CSCDMSTriggerCtrlInterface
{
  public:
      virtual ~CSCDMSTriggerCtrlInterface() {}




    // INTERFACE - APPLICATION
    // setInput - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This selects which system trigger will be used as a trigger input. 
    // 
    // MSI Trigger Inputs are as follows:
    // a) Four DM triggers from the digitizer modules (A trigger will occur
    // when the input signal passes a defined threshold.)
    // b) Eight trigger inputs via the utility pins
    // c) F_START line from the backplane
    // d) Eight backplane trigger inputs 
    //##ModelId=425C03270055
    virtual void setInput(
        // The values that can be set are: 
        // a) DMS_FUNC_START_TRIGGER_IN
        // b) DMS_DM1_TRIGGER_IN
        // c) DMS_DM2_TRIGGER_IN
        // d) DMS_DM3_TRIGGER_IN
        // e) DMS_DM4_TRIGGER_IN
        // f) DMS_BP1_TRIGGER_IN
        // g) DMS_BP2_TRIGGER_IN
        // h) DMS_BP3_TRIGGER_IN
        // i) DMS_BP4_TRIGGER_IN
        // j) DMS_BP5_TRIGGER_IN
        // k) DMS_BP6_TRIGGER_IN
        // l) DMS_BP7_TRIGGER_IN
        // m) DMS_BP8_TRIGGER_IN
        // n) DMS_UP1_TRIGGER_IN
        // o) DMS_UP2_TRIGGER_IN
        // p) DMS_UP3_TRIGGER_IN
        // q) DMS_UP4_TRIGGER_IN
        // r) DMS_UP5_TRIGGER_IN
        // s) DMS_UP6_TRIGGER_IN
        // t) DMS_UP7_TRIGGER_IN
        // u) DMS_UP8_TRIGGER_IN
        CSC::DMD::CSCDMSTriggerInput triggerSelect) = 0;

    // INTERFACE - APPLICATION
    // getInput - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // The current user selected input trigger. The values that can be set are:
    // a) DMS_FUNC_START_TRIGGER_IN
    // b) DMS_DM1_TRIGGER_IN
    // c) DMS_DM2_TRIGGER_IN
    // d) DMS_DM3_TRIGGER_IN
    // e) DMS_DM4_TRIGGER_IN
    // f) DMS_BP1_TRIGGER_IN
    // g) DMS_BP2_TRIGGER_IN
    // h) DMS_BP3_TRIGGER_IN
    // i) DMS_BP4_TRIGGER_IN
    // j) DMS_BP5_TRIGGER_IN
    // k) DMS_BP6_TRIGGER_IN
    // l) DMS_BP7_TRIGGER_IN
    // m) DMS_BP8_TRIGGER_IN
    // n) DMS_UP1_TRIGGER_IN
    // o) DMS_UP2_TRIGGER_IN
    // p) DMS_UP3_TRIGGER_IN
    // q) DMS_UP4_TRIGGER_IN
    // r) DMS_UP5_TRIGGER_IN
    // s) DMS_UP6_TRIGGER_IN
    // t) DMS_UP7_TRIGGER_IN
    // u) DMS_UP8_TRIGGER_IN
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current system trigger selection.
    // 
    //##ModelId=425C03270057
    virtual CSC::DMD::CSCDMSTriggerInput getInput() const = 0;

    // INTERFACE - APPLICATION
    // setPolarity - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This selects the polarity of the trigger that will be used as a trigger
    // input. 
    // 
    // MSI Trigger Inputs are as follows:
    // a) Four DM triggers from the digitizer modules (A trigger will occur
    // when the input signal passes a defined threshold.)
    // b) Eight trigger inputs via the utility pins
    // c) F_START line from the backplane
    // d) Four backplane trigger inputs (Note: Only 4 of 8 possible backplane
    // triggers are used)
    // e) Two to the DMSClock Module
    // f) Two to the Instrument Control FPGA (Schoolmaster)
    //##ModelId=425C03270058
    virtual void setPolarity(
        // The values can be:
        // POSITIVE or NEGATIVE
        CSC::DMD::CSCPolarity polarity) = 0;

    // INTERFACE - APPLICATION
    // getPolarity - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // The values can be:
    // POSITIVE or NEGATIVE
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current selection for the polarity of the trigger that
    // will be used as a trigger input. 
    //##ModelId=425C03270064
    virtual CSC::DMD::CSCPolarity getPolarity() const = 0;

    // INTERFACE - APPLICATION
    // setStartDelay - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // For a DIG instrument (Digitizer), if no delay time is specified, the
    // acquisition will begin when a trigger occurs. In this case, the clock
    // starts when a trigger signal is received. However, the user may pass in
    // a delay time, in seconds, which will set a desired delay time to hold
    // off before the acquisition is started. 
    // 
    // For an AWG instrument, if no delay time is specified, the waveform
    // generation will begin when a trigger occurs. If the user passes in a
    // delay time, in seconds, the instrument will hold off before the waveform
    // generation is started. This time could be used to wait for an analog
    // filter or some other hardware to settle.
    // 
    // This one-time event requires the user to re-arm to use again.
    //##ModelId=425C03270065
    virtual void setStartDelay(
        // No parameter indicates to begin capture or waveform generation
        // immediately. Otherwise, this parameter is the desired delay time, in
        // seconds, of the trigger from its starting condition.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double delay = 0) = 0;

    // INTERFACE - APPLICATION
    // getStartDelay - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // 0 = no delay.
    // Otherwise, this is the desired delay time, in seconds, of the trigger
    // from its starting condition is returned.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the desired delay time of the trigger from its starting
    // condition. 
    // 0 = no delay, i.e. setStartDelay() was called with no parameter.
    // 
    //##ModelId=425C03270067
    virtual double getStartDelay() const = 0;

    // INTERFACE - APPLICATION
    // forceEvent - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will send a software trigger to force the trigger condition. This
    // is an instrument card feature where the instrument card is identified by
    // the Signal Group Identifier. Therefore, every channel on the identified
    // instrument card that is armed will trigger.
    //##ModelId=425C0327006B
    virtual void forceEvent() = 0;

    // INTERFACE - APPLICATION
    // setOutput - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the trigger output. When used as a backplane trigger, the
    // purpose of this operation would be to pass a trigger signal from the
    // DMSDIG or the DMSAWG to the Diamond backplane. This trigger signal could
    // then be picked up by another instrument in the tester.
    // 
    // DMS Instrument Trigger Outputs are as follows:
    // a) Eight backplane trigger outputs
    //##ModelId=425C0AA70139
    virtual void setOutput(
        // The values that can be set are: 
        // a) DMS_BP1_TRIGGER_OUT
        // b) DMS_BP2_TRIGGER_OUT
        // c) DMS_BP3_TRIGGER_OUT
        // d) DMS_BP4_TRIGGER_OUT
        // e) DMS_BP5_TRIGGER_OUT
        // f) DMS_BP6_TRIGGER_OUT
        // g) DMS_BP7_TRIGGER_OUT
        // h) DMS_BP8_TRIGGER_OUT
        // i) DMS_DISCONNECT_TRIGGER_OUT
        CSC::DMD::CSCDMSTriggerOutput triggerSelect) = 0;

    // INTERFACE - APPLICATION
    // getOutput - public interface definition for the
    // CSCDIGTriggerCtrlInterface and CSCAWGTriggerCtrlInterface classes
    // 
    // RETURN VALUES
    // The current selection of the output trigger. The values that can be set
    // are: 
    // a) DMS_BP1_TRIGGER_OUT
    // b) DMS_BP2_TRIGGER_OUT
    // c) DMS_BP3_TRIGGER_OUT
    // d) DMS_BP4_TRIGGER_OUT
    // e) DMS_BP5_TRIGGER_OUT
    // f) DMS_BP6_TRIGGER_OUT
    // g) DMS_BP7_TRIGGER_OUT
    // h) DMS_BP8_TRIGGER_OUT
    // i) DMS_DISCONNECT_TRIGGER_OUT
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current trigger output selection from the ACP.
    //##ModelId=425C0AA7013B
    virtual CSC::DMD::CSCDMSTriggerOutput getOutput() const = 0;
};
#endif /* INCLUDE_CSCTRIGGERCTRLINTERFACEBASE_H_HEADER_INCLUDED_BD6C2DE9 */
