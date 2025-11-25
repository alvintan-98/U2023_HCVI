#ifndef INCLUDE_CSCDATAPOSTPROCESSINGINTERFACE_H_HEADER_INCLUDED_BD6C3F78
#define INCLUDE_CSCDATAPOSTPROCESSINGINTERFACE_H_HEADER_INCLUDED_BD6C3F78

// CLASS - Interface
//     CSCDIGDataPostProcessingInterface
// 
// ABSTRACT
// The CSCDIGDataPostProcessingInterface class defines public access to the
// Post processing hardware on the Digitizer.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for the
// Power Meter, scaling and Digital filtering available on the DMSDIG
// (digitizer). This is the Customer API (Application Interface).
// 
// The responsibilities include:
// * Setting the Post Processing Decimation Filter
// * Retrieving the power meter results
// * Getting the digitizer channels Least Significant Bit (LSB) value
//##ModelId=425C0836007B
class CSCDIGDataPostProcessingInterface
{
  public:
      virtual ~CSCDIGDataPostProcessingInterface() {}

    // INTERFACE - APPLICATION
    // setDecimationFilter - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the decimation factors for the either the hf or lf path as
    // determined by the currently selected path.
    //##ModelId=425C084A028D
    virtual void setDecimationFilter(
        // See the Instrument Specific API Parameter Addendum for more
        // information.
        unsigned int decimationValue) = 0;

    // INTERFACE - APPLICATION
    // getDecimationFilter - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // The current decimation value. See the Instrument Specific API Parameter
    // Addendum for more information.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current selection of the decimation factor for the
    // chosen lf or hf path.
    //##ModelId=425C084A028F
    virtual unsigned int getDecimationFilter() const = 0;

    // INTERFACE - APPLICATION
    // setCount - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Sets the number of samples to be used for collecting power meter data. 
    //##ModelId=42CEE1990231
    virtual void setCount(
        // The number of samples to be used while gather data.
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int sample_count) = 0;

    // INTERFACE - APPLICATION
    // getCount - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // Current setting for the sample count.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current number of samples that is to be used for
    // collecting power meter data. 
    //##ModelId=42CEE19E00C9
    virtual unsigned int getCount() const = 0;

    // INTERFACE - APPLICATION
    // getLsbValue- public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // Returns the actual lsb value (in volts) of the Digitizer.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the least significant bit value (in volts) for the current
    // setting of the digitizer.
    // 
    // fsr = full scale range ( like +1 to -1 = 2 volt range)
    // 
    //                             fsr
    // LsbValue =      ----------------
    //                                 18
    //                             2
    //##ModelId=425C084A029D
    virtual double getLsbValue() const = 0;

    // INTERFACE - APPLICATION
    // getPowerMeterRMS - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // Returns the RMS value.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Will return the RMS measurement result of the meter function. 
    //##ModelId=425C084A029E
    virtual double getPowerMeterRMS() const = 0;

    // INTERFACE - APPLICATION
    // getPowerMeterSTD - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // Returns the standard deviation.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Will return the STD measurement result of the meter function. 
    //##ModelId=425C084A029F
    virtual double getPowerMeterSTD() const = 0;

    // INTERFACE - APPLICATION
    // getPowerMeterMEAN - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // Returns the Mean value.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Will return the measured Mean result from the meter function. 
    //##ModelId=425C084A02A0
    virtual double getPowerMeterMEAN() const = 0;

    // INTERFACE - APPLICATION
    // getPowerMeterMIN - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // Returns the Minimum value.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Will return the minimum measurement result of the meter function. 
    //##ModelId=425C084A02A1
    virtual double getPowerMeterMIN() const = 0;

    // INTERFACE - APPLICATION
    // getPowerMeterMAX - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // Returns the Maximum value.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Will return the Maximum measurement result of the meter function. 
    //##ModelId=425C084A02A2
    virtual double getPowerMeterMAX() const = 0;

    // INTERFACE - APPLICATION
    // getPowerMeterPtoP - public interface definition for the
    // CSCDIGDataPostProcessingInterface class
    // 
    // RETURN VALUES
    // Returns the Peak to Peak value.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Will return the Peak To Peak measurement result of the meter function. 
    //##ModelId=425C084A02A3
    virtual double getPowerMeterPtoP() const = 0;
};
#endif /* INCLUDE_CSCDATAPOSTPROCESSINGINTERFACE_H_HEADER_INCLUDED_BD6C3F78 */
