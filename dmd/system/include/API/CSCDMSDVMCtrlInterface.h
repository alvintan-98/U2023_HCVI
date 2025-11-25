#ifndef INCLUDE_CSCDVMCTRLINTERFACE_H_HEADER_INCLUDED_BD6C7F4A
#define INCLUDE_CSCDVMCTRLINTERFACE_H_HEADER_INCLUDED_BD6C7F4A
#include "CscDmdApi.h"

// CLASS - Interface
//     CSCDMSDVMCtrlInterface
// 
// ABSTRACT
// The CSCDMSDVMCtrlInterface class defines public access to the local DVM
// Controls on the MSDIG and MSAWG.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for the
// DVM. This is the Customer API (Application Interface).
// 
// The responsibilities include:
// * Setting the digitizers Digital Voltmeter (DVM) connection
// * Setting the digitizers Digital Voltmeter (DVM) input mode
// * Setting the digitizers Digital Voltmeter (DVM) measurement range
//##ModelId=425C02650364
class CSCDMSDVMCtrlInterface
{
  public:
      virtual ~CSCDMSDVMCtrlInterface() {}

    // INTERFACE - APPLICATION
    // setInputConfiguration - public interface definition for the
    // CSCDMSDVMCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the DVM input mode as either single-ended, differential or
    // ground.
    //##ModelId=425C027E035C
    virtual void setInputConfiguration(
        // The input mode can be one of the following settings:
        // a) SINGLE_ENDED_PLUS = single-ended Plus (positive)
        // b) SINGLE_ENDED_MINUS = single-ended Minus (negative)
        // c) DIFFERENTIAL = differential
        // d) GROUND = ground
        CSC::DMD::CSCChannelConfiguration inputMode) = 0;

    // INTERFACE - APPLICATION
    // getInputConfiguration - public interface definition for the
    // CSCDMSDVMCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current input mode setting in the hardware. The
    // input mode can be one of the following settings:
    // a) SINGLE_ENDED_PLUS = single-ended Plus (positive)
    // b) SINGLE_ENDED_MINUS = single-ended Minus (negative)
    // c) DIFFERENTIAL = differential
    // d) GROUND = ground
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current DVM input mode settings as either single-ended,
    // differential or ground.
    //##ModelId=425C027E035E
    virtual CSC::DMD::CSCChannelConfiguration getInputConfiguration() const = 0;

    // INTERFACE - APPLICATION
    // setRange - public interface definition for the CSCDMSDVMCtrlInterface
    // class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the DVM measurement range.
    //##ModelId=425C027E0368
    virtual void setRange(
        // Current setting for the DVM measurement range voltage.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double range) = 0;

    // INTERFACE - APPLICATION
    // getRange - public interface definition for the CSCDMSDVMCtrlInterface
    // class
    // 
    // RETURN VALUES
    // Current setting for the DVM measurement range voltage.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current DVM measurement range settings.
    //##ModelId=425C027E036A
    virtual double getRange() const = 0;

    // INTERFACE - APPLICATION
    // read - public interface definition for the CSCDMSDVMCtrlInterface class
    // 
    // RETURN VALUES
    // The voltage value. See the Instrument Specific API Parameter Addendum
    // for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Will return the voltage measurement results from the DVM. 
    //##ModelId=425C027E036B
    virtual double read() const = 0;
};
#endif /* INCLUDE_CSCDVMCTRLINTERFACE_H_HEADER_INCLUDED_BD6C7F4A */
