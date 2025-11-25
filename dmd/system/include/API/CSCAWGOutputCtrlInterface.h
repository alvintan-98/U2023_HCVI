#ifndef INCLUDE_CSCOUTPUTCTRLINTERFACE_H_HEADER_INCLUDED_BCA15450
#define INCLUDE_CSCOUTPUTCTRLINTERFACE_H_HEADER_INCLUDED_BCA15450

#include "CscDmdApi.h"

// CLASS - Interface
//     CSCAWGOutputCtrlInterface
// 
// ABSTRACT
// The CSCAWGOutputCtrlInterface class allows public access to Output Setups on
// the AWG.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// controlling the outputs on the AWG when generating waveforms. This is the
// Customer API (Application Interface).
// 
// This class provides functionality for DMSAWG Waveform generation, such as
// setting selections among memory-based waveform generation, ramp generation
// and DDS waveform generation, and arming a waveform.
// 
// The responsibilities include:
// * Setting the noise generator level
// * Selecting the signal path
// * Selecting performance optimization
// * Setting the output amplitude
// * Setting the common mode offset
// * Setting the pin offset
// * Setting a low frequency path filter
// * Setting a high frequency path filter
// * Setting output channel configuration
// * Setting output DAC sampling frequency
//##ModelId=4176D4D900CD
class CSCAWGOutputCtrlInterface
{
  public:
      virtual ~CSCAWGOutputCtrlInterface() {}

    // INTERFACE - SYSTEM
    // setNoiseLevel - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation is used for setting the noise generator level. This
    // injects a programmed level (relative to Full Scale) of noise into the
    // output of the waveform DAC.
    // 
    // This noise level will affect both the high and low frequency paths.
    //##ModelId=4176DDF50335
    virtual void setNoiseLevel(
        // Noise level to program into the output.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double noise_level) = 0;

    // INTERFACE - SYSTEM
    // getNoiseLevel - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // The current Noise level value programmed into the output.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the actual noise level value that is used for
    // setting the noise generator level. This will return a double that is in
    // terms of voltage. 
    //##ModelId=4176DDF901AE
    virtual double getNoiseLevel() const = 0;

    // INTERFACE - SYSTEM
    // setSignalPath - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation is used for selecting the output signal path, which can
    // be Low Frequency or High Frequency signal paths.
    //##ModelId=4355499B0333
    virtual void setSignalPath(
        // Selection of the signal path. The values that may be are:
        // a) LOW_FREQUENCY
        // b) HIGH_FREQUENCY
        CSC::DMD::CSCSignalPath path) = 0;

    // INTERFACE - SYSTEM
    // getSignalPath - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // The current selection of the signal path in hardware. The values that
    // may be are:
    // a) LOW_FREQUENCY
    // b) HIGH_FREQUENCY
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the current selection for the signal path,
    // which can be Low Frequency or High Frequency signal paths.
    //##ModelId=4355499B0335
    virtual CSC::DMD::CSCSignalPath getSignalPath() const = 0;

    // INTERFACE - SYSTEM
    // setOptimization - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will select the performance optimization as noise or
    // distortion.
    //##ModelId=4355499B0343
    virtual void setOptimization(
        // Selection of the performance optimization. The values that can be
        // set are: 
        // a) OPTIMIZE_FOR_NOISE
        // b) OPTIMIZE_FOR_DISTORTION
        CSC::DMD::CSCOptimization optimization) = 0;

    // INTERFACE - SYSTEM
    // getOptimization - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // The current selection of the performance optimization. The values that
    // can be set are: 
    // a) OPTIMIZE_FOR_NOISE
    // b) OPTIMIZE_FOR_DISTORTION
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the current selection of the performance
    // optimization as for noise or distortion.
    //##ModelId=4355499B0353
    virtual CSC::DMD::CSCOptimization getOptimization() const = 0;

    // INTERFACE - SYSTEM
    // setAmplitude - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will set the output amplitude. Sets the peak-to-peak
    // single-ended output level.
    //##ModelId=4355499B0354
    virtual void setAmplitude(
        // This is the users desired amplitude to program into the output.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double amplitude) = 0;

    // INTERFACE - SYSTEM
    // getAmplitude - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // This is the current setting of the amplitude programmed in the output
    // hardware.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the current setting of the output amplitude.
    // The value is the peak-to-peak single-ended output level.
    //##ModelId=4355499B0362
    virtual double getAmplitude() const = 0;

    // INTERFACE - SYSTEM
    // setCommonOffset - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will set the common mode offset. This sets the common
    // mode offset used for all channels. This value can be further refined by
    // using the pin offsets which will induce a minor adjustment if desired,
    // i.e. setOffset() function.
    // 
    // NOTE: Once you set this for one pin, all pins will be set to this level.
    //##ModelId=4355499B0372
    virtual void setCommonOffset(
        // This is the users desired common mode offset to program into the
        // output HW.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double cm_offset) = 0;

    // INTERFACE - SYSTEM
    // getCommonOffset - public method for the OutputCtrl class
    // 
    // RETURN VALUES
    // This is the actual common mode offset.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the actual the common mode offset programmed
    // into the hardware. This is the value used for all channels on a AWG
    // Instrument. This value can be further refined by using the pin offsets
    // which will induce a minor adjustment if desired, i.e. setOffset()
    // function.
    //##ModelId=4355499B0374
    virtual double getCommonOffset() const = 0;

    // INTERFACE - SYSTEM
    // setOffset - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will set the channel offset (pin pair). In reality, this
    // adjusts the common mode offset on a per channel basis based on the
    // signal group. This is a minor offset adjustment for the common mode
    // offset, setCommonOffset(), function.
    //##ModelId=4355499B0382
    virtual void setOffset(
        // This is the users desired offset to program into the output channel
        // HW.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double offset) = 0;

    // INTERFACE - SYSTEM
    // getOffset - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // The return value is the actual channel offset.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the channel (pin pair) offset on a per
    // channel basis based on the signal group. This is a minor offset
    // adjustment for the common mode offset, setCommonOffset(), function.
    //##ModelId=4355499B0391
    virtual double getOffset() const = 0;

    // INTERFACE - SYSTEM
    // setLowFreqFilter - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will set a low frequency path filter. This selects one of
    // the possible filters used in the low frequency path.
    //##ModelId=4355499B03A1
    virtual void setLowFreqFilter(
        // The desired selection of the low frequency path filter. The values
        // that may be are:
        // AWG_LF_BYPASS
        // AWG_LF_BANDPASS_1KHZ
        // AWG_LF_LOWPASS_2KHZ
        // AWG_LF_LOWPASS_20KHZ
        // AWG_LF_LOWPASS_200KHZ
        CSC::DMD::CSCAWGLowFreqFilter lf_filter) = 0;

    // INTERFACE - SYSTEM
    // getLowFreqFilter - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // The current selection of the low frequency path filter. The values that
    // may be are:
    // AWG_LF_BYPASS
    // AWG_LF_BANDPASS_1KHZ
    // AWG_LF_LOWPASS_2KHZ
    // AWG_LF_LOWPASS_20KHZ
    // AWG_LF_LOWPASS_200KHZ
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the current selection of the low frequency
    // path filter. 
    //##ModelId=4355499B03A3
    virtual CSC::DMD::CSCAWGLowFreqFilter getLowFreqFilter() const = 0;

    // INTERFACE - SYSTEM
    // setHighFreqFilter - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will set a high frequency path filter. This selects one
    // of the possible filters used in the high frequency path.
    //##ModelId=4355499B03B0
    virtual void setHighFreqFilter(
        // The desired selection of the high frequency path filter. The values
        // that may be are:
        // AWG_HF_LOWPASS_2MHZ
        // AWG_HF_LOWPASS_6p3MHZ
        // AWG_HF_LOWPASS_20MHZ
        // AWG_HF_LOWPASS_63MHZ
        // AWG_HF_BYPASS
        CSC::DMD::CSCAWGHighFreqFilter hf_filter) = 0;

    // INTERFACE - SYSTEM
    // getHighFreqFilter - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // The current selection of the high frequency path filter. The values that
    // may be are:
    // AWG_HF_LOWPASS_2MHZ
    // AWG_HF_LOWPASS_6p3MHZ
    // AWG_HF_LOWPASS_20MHZ
    // AWG_HF_LOWPASS_63MHZ
    // AWG_HF_BYPASS
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the current selection of the high frequency
    // path filter. 
    //##ModelId=4355499B03C0
    virtual CSC::DMD::CSCAWGHighFreqFilter getHighFreqFilter() const = 0;

    // INTERFACE - SYSTEM
    // setChannelConfig - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the output channel configuration. This sets all of the outputs
    // to either single-ended or differential.
    //##ModelId=4355499B03C1
    virtual void setChannelConfig(
        // The output channel configuration can be one of the following:
        // SINGLE_ENDED = single-ended
        // DIFFERENTIAL = differential
        CSC::DMD::CSCChannelConfiguration outputMode) = 0;

    // INTERFACE - SYSTEM
    // getChannelConfig - public method for the OutputCtrl class
    // 
    // RETURN VALUES
    // The output channel configuration can be one of the following:
    // SINGLE_ENDED = single-ended
    // DIFFERENTIAL = differential
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current setting of the output channel configuration. 
    //##ModelId=4355499B03D0
    virtual CSC::DMD::CSCChannelConfiguration getChannelConfig() const = 0;

    // INTERFACE - SYSTEM
    // setClockFrequency - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will set the output DAC sampling clock frequency. 
    //##ModelId=43593C490068
    virtual void setClockFrequency(
        // Output DAC Sampling Clock Frequency value used for waveform
        // generation.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double clock_frequency) = 0;

    // INTERFACE - SYSTEM
    // getAmplitude - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // This is the current setting of the Output DAC Clock Frequency.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will return the current setting of the output DAC
    // sampling clock frequency. 
    //##ModelId=43593C4B03E2
    virtual double getClockFrequency() const = 0;

    // INTERFACE - APPLICATION
    // startClock - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This api allows the client program to start the master clock on the DMSI
    // AWG cards. Typically, management of the clock output is handled
    // internally by the service layer code but there could be circumstances
    // where the test programmer may want to assert control over the clock
    // enable.
    //##ModelId=443D3EC802CE
    virtual void startClock() = 0;

    // INTERFACE - APPLICATION
    // stopClock - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This api allows the client program to stop the master clock on the DMSI
    // AWG cards. Typically, management of the clock output is handled
    // internally by the service layer code but there could be circumstances
    // where the test programmer may want to assert control over the clock
    // enable.
    //##ModelId=443D3EC802DE
    virtual void stopClock() = 0;

    // INTERFACE - APPLICATION
    // isClockRunning - public interface definition for the
    // CSCAWGOutputCtrlInterface class
    // 
    // RETURN VALUES
    // True if clock is running, else false.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This api allows the client program to query the master clock enabled
    // state on the DMSI AWG cards.
    //##ModelId=443D4EFB0119
    virtual bool isClockRunning() const = 0;
};

#endif /* INCLUDE_CSCOUTPUTCTRLINTERFACE_H_HEADER_INCLUDED_BCA15450 */

