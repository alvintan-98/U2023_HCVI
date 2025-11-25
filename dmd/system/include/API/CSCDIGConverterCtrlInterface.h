#ifndef INCLUDE_CSCCONVERTERCTRLINTERFACE_H_HEADER_INCLUDED_BD6C37EB
#define INCLUDE_CSCCONVERTERCTRLINTERFACE_H_HEADER_INCLUDED_BD6C37EB
#include "CscDmdApi.h"

// CLASS - Interface
//     CSCDIGConverterCtrlInterface
// 
// ABSTRACT
// The CSCDIGConverterCtrlInterface class defines public access to set the
// Decimation factors on the Digitizer.
// 
// DEFINITIONS
// HS = High Speed
// HR = High Resolution
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for the
// Converter selection and the Decimation factors available on the DMSDIG
// (digitizer). This is the Customer API (Application Interface).
// 
// The responsibilities include:
// * Setting the digitizer Converter (HS = High Speed or HR = High Resolution)
// * Setting the digitizers High Resolution converter decimation value
// * Setting the digitizers High Speed converter decimation value
// * Setting the Clock Divider selections available for the High Resolution
// path.
//##ModelId=425C06F30240
class CSCDIGConverterCtrlInterface
{
  public:
      virtual ~CSCDIGConverterCtrlInterface() {}

    // INTERFACE - APPLICATION
    // setDecimatorHR - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This selects a decimation value for the High Resolution Converter.
    //##ModelId=425C070A021B
    virtual void setDecimatorHR(
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int decimation) = 0;

    // INTERFACE - APPLICATION
    // getDecimatorHR - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // The current decimation value.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current decimation value for the High Resolution
    // Converter.
    //##ModelId=425C070A021D
    virtual unsigned int getDecimatorHR() const = 0;

    // INTERFACE - APPLICATION
    // setDecimatorHS - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This selects a decimation value for the High Speed Converter.
    //##ModelId=425C070A021E
    virtual void setDecimatorHS(
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int decimation) = 0;

    // INTERFACE - APPLICATION
    // getDecimatorHS - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // The current decimation value.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns a decimation value for the High Speed Converter.
    //##ModelId=425C070A0220
    virtual unsigned int getDecimatorHS() const = 0;

    // INTERFACE - APPLICATION
    // setHrClockDivider - public interface definition for the
    // CSCHrClkDivCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the clock divider that exists between the clock module output
    // and the High Resolution clock input. 
    //##ModelId=42B773A202E6
    virtual void setHrClockDivider(
        // The current divider value.
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int clock_divider) = 0;

    // INTERFACE - APPLICATION
    // getHrClockDivider - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // The current divider value.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current selection of the clock divider that exists
    // between the clock module output and the High Resolution clock input. 
    //##ModelId=42B773A7017E
    virtual unsigned int getHrClockDivider() const = 0;

    // INTERFACE - APPLICATION
    // setCaptureMemoryConverter - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the desired converter, High Speed or High Resolution,
    // destination to the Capture Memory.
    //##ModelId=425C070A0221
    virtual void setCaptureMemoryConverter(
        // The values that can be set are: 
        // a) DIG_HIGH_SPEED_CONVERTER = High Speed
        // b) DIG_HIGH_RESOLUTION_CONVERTER = High Resolution
        CSC::DMD::CSCDIGConverterSelection converter) = 0;

    // INTERFACE - APPLICATION
    // getCaptureMemoryConverter - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current converter selection which can be:
    // a) DIG_HIGH_SPEED_CONVERTER = High Speed
    // b) DIG_HIGH_RESOLUTION_CONVERTER = High Resolution
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current selection for the converter output being sent
    // to the capture memory.
    //##ModelId=425C070A022A
    virtual CSC::DMD::CSCDIGConverterSelection getCaptureMemoryConverter() const = 0;

    // INTERFACE - APPLICATION
    // setPowerMeterConverter - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the desired converter, High Speed or High Resolution,
    // destination to the Power Meter.
    //##ModelId=42B8462101CC
    virtual void setPowerMeterConverter(
        // The values that can be set are: 
        // a) DIG_HIGH_SPEED_CONVERTER = High Speed
        // b) DIG_HIGH_RESOLUTION_CONVERTER = High Resolution
        CSC::DMD::CSCDIGConverterSelection converter) = 0;


    // INTERFACE - APPLICATION
    // getPowerMeterConverter - public interface definition for the
    // CSCDIGConverterCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current converter selection which can be:
    // a) DIG_HIGH_SPEED_CONVERTER = High Speed
    // b) DIG_HIGH_RESOLUTION_CONVERTER = High Resolution
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current selection for the converter output being sent
    // to the Power Meter.
    //##ModelId=42B8466E0171
    virtual CSC::DMD::CSCDIGConverterSelection getPowerMeterConverter() const = 0;
};
#endif /* INCLUDE_CSCCONVERTERCTRLINTERFACE_H_HEADER_INCLUDED_BD6C37EB */
