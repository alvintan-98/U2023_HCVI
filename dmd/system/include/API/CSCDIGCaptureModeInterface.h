#ifndef INCLUDE_CSCCAPTUREMODEINTERFACE_H_HEADER_INCLUDED_BD6C5F6A
#define INCLUDE_CSCCAPTUREMODEINTERFACE_H_HEADER_INCLUDED_BD6C5F6A
#include "CscDmdApi.h"

// CLASS - Interface
//     CSCDIGCaptureModeInterface
// 
// ABSTRACT
// The CSCDIGCaptureModeInterface class defines public access to set the
// predefined capture mode on the MSDIG.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// setting the instrument to a predefined capture mode on the DMSDIG
// (digitizer). This is the Customer API (Application Interface).
// 
// The responsibilities include:
// * Setting the digitizers capture mode
//##ModelId=425C065C03DC
class CSCDIGCaptureModeInterface
{
  public:
      virtual ~CSCDIGCaptureModeInterface() {}

    // INTERFACE - APPLICATION
    // setCaptureSetup - public interface definition for the
    // CSCDIGCaptureModeInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the instrument to a predefined capture mode that includes path
    // selection, decimation value and clock setup associated with the selected
    // mode. The user passes in the capture mode option, the number of samples
    // to acquire and desired sampling frequency.  This will simplify
    // instrument setup for the user that does not want to deal with all the
    // housekeeping associated with path selection, decimation values, and
    // clock settings.
    // 
    // NOTE: See the "DMSACP-AVX Digitizer Modes" section for more information.
    //##ModelId=425C0675026D
    virtual void setCaptureSetup(
        // The values that can be set are: 
        // a) DIG_CAPTURE_LF_39k
        // b) DIG_CAPTURE_LF_78k
        // c) DIG_CAPTURE_LF_156k
        // d) DIG_CAPTURE_LF_312k
        // e) DIG_CAPTURE_LF_625k
        // f) DIG_CAPTURE_LF_1p25M
        // g) DIG_CAPTURE_HF_HR_1p2M
        // h) DIG_CAPTURE_HF_1p5M
        // i) DIG_CAPTURE_HF_3p1M
        // j) DIG_CAPTURE_HF_6p25M
        // k) DIG_CAPTURE_HF_12p5M
        // l) DIG_CAPTURE_HF_20M
        // m) DIG_CAPTURE_HF_20M_1X
        // n) DIG_CAPTURE_HF_ETS_A
        // o) DIG_CAPTURE_HF_ETS_B
        // p) DIG_CAPTURE_HF_MAX
        // q) DIG_CAPTURE_UNKNOWN
        CSC::DMD::CSCDIGCaptureSetups capture_mode, 
        
        // The number of samples to be acquired. 
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int sample_count, 
        // The desired sample clock frequency setting for captured waveform
        // data by the user for a selected capture mode.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double sampling_freq) = 0;

    // INTERFACE - APPLICATION
    // getCaptureSetupMode - public interface definition for the
    // CSCDIGCaptureModeInterface class
    // 
    // RETURN VALUES
    // The values that can be returned are: 
    // a) DIG_CAPTURE_LF_39k
    // b) DIG_CAPTURE_LF_78k
    // c) DIG_CAPTURE_LF_156k
    // d) DIG_CAPTURE_LF_312k
    // e) DIG_CAPTURE_LF_625k
    // f) DIG_CAPTURE_LF_1p25M
    // g) DIG_CAPTURE_HF_HR_1p2M
    // h) DIG_CAPTURE_HF_1p5M
    // i) DIG_CAPTURE_HF_3p1M
    // j) DIG_CAPTURE_HF_6p25M
    // k) DIG_CAPTURE_HF_12p5M
    // l) DIG_CAPTURE_HF_20M
    // m) DIG_CAPTURE_HF_20M_1X
    // n) DIG_CAPTURE_HF_ETS_A
    // o) DIG_CAPTURE_HF_ETS_B
    // p) DIG_CAPTURE_HF_MAX
    // q) DIG_CAPTURE_UNKNOWN
    // 
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current choice of the predefined capture mode for the
    // instrument.
    //##ModelId=425C06750270
    virtual CSC::DMD::CSCDIGCaptureSetups getCaptureSetupMode() const = 0;

    // INTERFACE - APPLICATION
    // getCaptureSetupSampleCount - public interface definition for the
    // CSCDIGCaptureModeInterface class
    // 
    // RETURN VALUES
    // Current setting for the sample count.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current number of samples that is to be acquired. 
    //##ModelId=430A5B520220
    virtual unsigned int getCaptureSetupSampleCount() const = 0;

    // INTERFACE - APPLICATION
    // getCaptureSetupSamplingFreq - public interface definition for the
    // CSCDIGCaptureModeInterface class
    // 
    // RETURN VALUES
    // The desired sample clock frequency setting for captured waveform data by
    // the user for a selected capture mode. The sampling frequency the user
    // gets as a result of the clock divider and decimation value. This is
    // derived from the capture mode the user selected.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the current setting in hardware for the captured
    // waveform data sampling frequency based on the capture mode. This was set
    // using the setCaptureSetup() API. 
    //##ModelId=425C06750271
    virtual double getCaptureSetupSamplingFreq() const = 0;
};
#endif /* INCLUDE_CSCCAPTUREMODEINTERFACE_H_HEADER_INCLUDED_BD6C5F6A */
