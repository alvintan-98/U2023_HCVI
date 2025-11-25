#ifndef INCLUDE_CSCINPUTCTRLINTERFACE_H_HEADER_INCLUDED_BD6C0CAC
#define INCLUDE_CSCINPUTCTRLINTERFACE_H_HEADER_INCLUDED_BD6C0CAC
#include "CscDmdApi.h"

// CLASS - Interface
//     CSCDIGInputCtrlInterface
// 
// ABSTRACT
// The CSCDIGInputCtrlInterface class defines public access to the input setups
// on the Digitizer.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// controlling the inputs on the DMSDIG (digitizer). This is the Customer API
// (Application Interface).
// 
// The responsibilities include:
// * Selecting the digitizers signal path
// 
// * Setting the low frequency path input level.
// * Setting the low frequency path offset level.
// * Setting the low frequency path input termination
// * Enabling the low frequency path notch filter
// * Selecting the low frequency path low pass filter
// * Setting the low frequency path input mode
// 
// * Setting the high frequency path input voltage
// * Setting the high frequency path input offset voltage
// * Setting the high frequency path positive input termination
// * Setting the high frequency path negative input termination
// * Setting the high frequency path common mode voltage
// * Setting the high frequency path termination voltage
// * Selecting the high frequency path low pass filter
//##ModelId=425C0BF10073
class CSCDIGInputCtrlInterface
{
  public:
      virtual ~CSCDIGInputCtrlInterface() {}

    // INTERFACE - APPLICATION
    // setLowFreqVoltage - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will set the Low Frequency input path full-scale voltage range. The
    // user will pass in a double that is in terms of single-ended peak-to-peak
    // voltage. The software will change the digitizer full-scale range based
    // on the input mode (single-ended or differential) the user selected.
    // 
    // NOTE: There are a limited number of actual ranges for some
    // instrumentation. The software will set the hardware to a voltage that is
    // greater than or equal to the user desired.
    //##ModelId=425C0C0A03E3
    virtual void setLowFreqVoltage(
        // The Single-ended peak-to-peak voltage.
        // See the Specific Instrument API Parameter Addendum for ranges.
        double volts_pp_single_ended) = 0;

    // INTERFACE - APPLICATION
    // getLowFreqVoltage - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current setting of the Single-ended peak-to-peak
    // voltage in hardware.
    // See the Specific Instrument API Parameter Addendum for more information.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the actual input voltage setting for the low frequency
    // input path full-scale voltage range. This will return a double that is
    // in terms of single-ended peak-to-peak voltage. 
    //##ModelId=425C0C0A03E5
    virtual double getLowFreqVoltage() const = 0;

    // INTERFACE - APPLICATION
    // setLowFreqOffset - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the input offset voltage per channel for the low frequency
    // input path. The user passes in a double equal to the desired offset
    // voltage.
    //##ModelId=425C0C0A03E6
    virtual void setLowFreqOffset(
        // The input offset in volts.
        // See the Specific Instrument API Parameter Addendum for more
        // information.
        double offset) = 0;

    // INTERFACE - APPLICATION
    // getLowFreqOffset - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current setting of the input offset in hardware in
    // volts.
    // See the Specific Instrument API Parameter Addendum for more information.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This gets the current value of the input offset voltage per channel for
    // the low frequency input path.
    //##ModelId=425C0C0A03E8
    virtual double getLowFreqOffset() const = 0;

    // INTERFACE - APPLICATION
    // enableLowFreqNotchFilter - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This enables the 1 kHz notch filter along with its 30db post-notch gain
    // in the low frequency input path.
    //##ModelId=425C0C0A03E9
    virtual void enableLowFreqNotchFilter() = 0;

    // INTERFACE - APPLICATION
    // isLowFreqNotchFilterEnable - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current State of the notch filter which can be
    // either:
    // true = enable
    // false = disable
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the state of the 1 kHz notch filter along with its 30db
    // post-notch gain in the low frequency input path.
    //##ModelId=425C0C0A03EB
    virtual bool isLowFreqNotchFilterEnable() const = 0;

    // INTERFACE - APPLICATION
    // setLowFreqFilter - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This selects which low pass filter will be used for the Low Frequency
    // path. The filters available are 63 kHz, 250 kHz or no filter at all.
    // This is for users that want total control of the digitizing process.
    // NOTE: The CaptureMode::setCapturesetup routine, a routine designed to
    // help the users set up a capture easily, will override this setting based
    // on the mode the user selects.
    //##ModelId=425C0C0A03EC
    virtual void setLowFreqFilter(
        // The values that can be set are: 
        // a) DIG_LF_BYPASS
        // b) DIG_LF_LOWPASS_63K
        // c) DIG_LF_LOWPASS_250K
        CSC::DMD::CSCDIGLowFreqFilter lowPassFilter) = 0;

    // INTERFACE - APPLICATION
    // getLowFreqFilter - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current selection of the low pass filter which can
    // be:
    // a) DIG_LF_BYPASS
    // b) DIG_LF_LOWPASS_63K
    // c) DIG_LF_LOWPASS_250K
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current low pass filter state chosen for the Low
    // Frequency path. The filters available are 63 kHz, 250 kHz or no filter
    // at all. 
    //##ModelId=425C0C0A03EE
    virtual CSC::DMD::CSCDIGLowFreqFilter getLowFreqFilter() const = 0;

    // INTERFACE - APPLICATION
    // setLowFreqTermination - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Setting the low frequency path input termination. This selects from any
    // of the following settings:
    // a) 600 ohm
    // b) high impedance termination.
    //##ModelId=425C0C0A03EF
    virtual void setLowFreqTermination(
        // Low Frequency input termination selection choices are either 600
        // ohms or high impedance termination, i.e. DIG_LF_TERMINATION_600 or
        // DIG_LF_TERMINATION_HIZ.
        CSC::DMD::CSCDIGLowFreqTermination termination) = 0;

    // INTERFACE - APPLICATION
    // getLowFreqTermination - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current setting of the Low Frequency input
    // termination which can be either DIG_LF_TERMINATION_600 or
    // DIG_LF_TERMINATION_HIZ.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the low frequency path input termination state which
    // can be any of the following settings:
    // a) 600 ohm
    // b) high impedance termination.
    //##ModelId=425C0C0A03F1
    virtual CSC::DMD::CSCDIGLowFreqTermination getLowFreqTermination() const = 0;

    // INTERFACE - APPLICATION
    // setLowFreqChannelConfig - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the input channel configuration to one of four possibilities,
    // which are:
    // a) SINGLE_ENDED_PLUS = single-ended plus
    // b) SINGLE_ENDED_MINUS = single-ended minus
    // c) DIFFERENTIAL = differential
    // d) GROUND = ground
    //##ModelId=425C0C0B000B
    virtual void setLowFreqChannelConfig(
        // The input channel configuration can be one of the following:
        // a) SINGLE_ENDED_PLUS = single-ended plus
        // b) SINGLE_ENDED_MINUS = single-ended minus
        // c) DIFFERENTIAL = differential
        // d) GROUND = ground
        CSC::DMD::CSCChannelConfiguration channelConfiguration) = 0;

    // INTERFACE - APPLICATION
    // getLowFreqChannelConfig - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // The input channel configuration can be one of the following:
    // a) SINGLE_ENDED_PLUS = single-ended plus
    // b) SINGLE_ENDED_MINUS = single-ended minus
    // c) DIFFERENTIAL = differential
    // d) GROUND = ground
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the input channel configuration.
    //##ModelId=425C0C0B000D
    virtual CSC::DMD::CSCChannelConfiguration getLowFreqChannelConfig() const = 0;

    // INTERFACE - APPLICATION
    // setHighFreqVoltage - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will set the high frequency path full-scale voltage range based on
    // the users input value, which is in terms of single-ended peak-to-peak.
    // 
    // NOTE: There are a limited number of actual ranges for some
    // instrumentation. The software will set the hardware to a voltage that is
    // greater than or equal to the user desired.
    //##ModelId=425C0C0B000E
    virtual void setHighFreqVoltage(
        // The Single-ended peak-to-peak voltage.
        // See the Specific Instrument API Parameter Addendum for more
        // information.
        double volts_pp_single_ended) = 0;

    // INTERFACE - APPLICATION
    // getHighFreqVoltage - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current setting of the Single-ended peak-to-peak
    // voltage in hardware.
    // See the Instrument Specific API Parameter Addendum for more information.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the actual input voltage setting for the high frequency
    // path full-scale voltage range. The value will be a double that is in
    // terms of single-ended peak-to-peak voltage.
    //##ModelId=425C0C0B0010
    virtual double getHighFreqVoltage() const = 0;

    // INTERFACE - APPLICATION
    // setHighFreqOffset - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the input offset voltage per channel for the high frequency
    // path. The user passes in a double equal to the desired offset voltage.
    // 
    // NOTE: This will most likely see use when attempting a single-ended
    // measurement.
    //##ModelId=425C0C0B0011
    virtual void setHighFreqOffset(
        // The input offset in volts.
        // See the Instrument Specific API Parameter Addendum for more
        // information.
        double offset) = 0;

    // INTERFACE - APPLICATION
    // getHighFreqOffset - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current setting of the input offset in hardware.
    // See the Instrument Specific API Parameter Addendum for more information.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This gets the current value of the input offset voltage per channel for
    // the hf path.
    //##ModelId=425C0C0B0013
    virtual double getHighFreqOffset() const = 0;

    // INTERFACE - APPLICATION
    // setHighFreqPlusTermination - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Setting the high frequency path positive input termination. Independent
    // settings for each input are for single-ended measurements enabling the
    // user to terminate to either impedance on the unused input.
    // This selects from any of the following settings:
    // a) 50 ohm
    // b) 500 ohm
    //##ModelId=425C0C0B0014
    virtual void setHighFreqPlusTermination(
        // High Frequency input termination selection choices are either 50
        // ohms or 500 ohms, i.e. DIG_HF_TERMINATION_50 or
        // DIG_HF_TERMINATION_500
        CSC::DMD::CSCDIGHighFreqTermination termination) = 0;

    // INTERFACE - APPLICATION
    // getHighFreqPlusTermination - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current setting of the High Frequency input
    // termination selection choices are either DIG_HF_TERMINATION_50 or
    // DIG_HF_TERMINATION_500
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the positive high frequency path input termination
    // state which can be any of the following settings:
    // a) 50 ohm
    // b) 500 ohm
    //##ModelId=425C0C0B0016
    virtual CSC::DMD::CSCDIGHighFreqTermination getHighFreqPlusTermination() const = 0;

    // INTERFACE - APPLICATION
    // setHighFreqMinusTermination - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Setting the high frequency path negative input termination. Independent
    // settings for each input are for single-ended measurements enabling the
    // user to terminate to either impedance on the unused input.
    // This selects from any of the following settings:
    // a) 50 ohm
    // b) 500 ohm
    //##ModelId=425C0C0B0017
    virtual void setHighFreqMinusTermination(
        // High Frequency input termination selection choices are either 50
        // ohms or 500 ohms, i.e. DIG_HF_TERMINATION_50 or
        // DIG_HF_TERMINATION_500
        CSC::DMD::CSCDIGHighFreqTermination termination) = 0;

    // INTERFACE - APPLICATION
    // getHighFreqMinusTermination - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current setting of the High Frequency input
    // termination selection choices are either DIG_HF_TERMINATION_50 or
    // DIG_HF_TERMINATION_500
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the negative high frequency path input termination
    // state which can be any of the following settings:
    // a) 50 ohm
    // b) 500 ohm
    //##ModelId=425C0C0B001A
    virtual CSC::DMD::CSCDIGHighFreqTermination getHighFreqMinusTermination() const = 0;

    // INTERFACE - APPLICATION
    // setHighFreqCommonVoltage - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the common mode voltage for the high frequency path.
    //##ModelId=425C0C0B002A
    virtual void setHighFreqCommonVoltage(
        // The desired common mode voltage.
        // See the Instrument Specific API Parameter Addendum for more
        // information.
        double hf_cm_voltage) = 0;

    // INTERFACE - APPLICATION
    // getHighFreqCommonVoltage - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // The actual common mode voltage programmed in the hardware.
    // See the Instrument Specific API Parameter Addendum for more information.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the actual common mode voltage setting for the high
    // frequency path.
    //##ModelId=425C0C0B002C
    virtual double getHighFreqCommonVoltage() const = 0;

    // INTERFACE - APPLICATION
    // setHighFreqTerminationVoltage - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the termination voltage for the high frequency path
    // termination impedance. This is relative to the common mode voltage and
    // is referenced to user common sense.
    //##ModelId=425C0C0B002D
    virtual void setHighFreqTerminationVoltage(
        // The desired termination voltage.
        // See the Instrument Specific API Parameter Addendum for more
        // information.
        double hf_vterm) = 0;

    // INTERFACE - APPLICATION
    // getHighFreqTerminationVoltage - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // Returns the actual termination voltage.
    // See the Instrument Specific API Parameter Addendum for more information.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the termination voltage for the high frequency path
    // termination impedance. This is relative to the common mode voltage and
    // is referenced to user common sense.
    //##ModelId=425C0C0B002F
    virtual double getHighFreqTerminationVoltage() const = 0;

    // INTERFACE - APPLICATION
    // setHighFreqFilter - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This selects which low pass filter will be used for the High Frequency
    // path. The filters available are 20 MHz, 63 MHz or no filter at all. This
    // is for users that want total control of the digitizing process. 
    // 
    // NOTE: The CaptureMode::setCapturesetup routine, a routine designed to
    // help the users set up a capture easily, will override this setting based
    // on the mode the user selects.
    //##ModelId=425C0C0B0030
    virtual void setHighFreqFilter(
        // This will be an enumeration. The values that can be set are: 
        // a) DIG_HF_BYPASS
        // b) DIG_HF_LOWPASS_20M
        // c) DIG_HF_LOWPASS_63M
        CSC::DMD::CSCDIGHighFreqFilter lowPassFilter) = 0;

    // INTERFACE - APPLICATION
    // getHighFreqFilter - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current selection of the low pass filter which can
    // be:
    // a) DIG_HF_BYPASS
    // b) DIG_HF_LOWPASS_20M
    // c) DIG_HF_LOWPASS_63M
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current low pass filter state chosen for the High
    // Frequency path. The filters available are 20 MHz, 63 MHz or no filter at
    // all.
    //##ModelId=425C0C0B0032
    virtual CSC::DMD::CSCDIGHighFreqFilter getHighFreqFilter() const = 0;

    // INTERFACE - APPLICATION
    // setSignalPath - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the choice of input signal path, which can be Low Frequency or
    // High Frequency.
    //##ModelId=425C0C0B003A
    virtual void setSignalPath(
        // This will be an enumeration. The values that can be set are: 
        // a) LOW_FREQUENCY
        // b) HIGH_FREQUENCY
        CSC::DMD::CSCSignalPath signal_path) = 0;

    // INTERFACE - APPLICATION
    // getSignalPath - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // This will return the current setting of the input selection which will
    // be either: 
    // a) LOW_FREQUENCY
    // b) HIGH_FREQUENCY
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the current choice of the input signal path.
    //##ModelId=425C0C0B003C
    virtual CSC::DMD::CSCSignalPath getSignalPath() const = 0;
    // INTERFACE - APPLICATION
    // disableLowFreqNotchFilter - public interface definition for the
    // CSCDIGInputCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This disables the 1 kHz notch filter along with its 30db post-notch gain
    // in the low frequency input path.
    //##ModelId=439F5A850396
    virtual void disableLowFreqNotchFilter() = 0;

};
#endif /* INCLUDE_CSCINPUTCTRLINTERFACE_H_HEADER_INCLUDED_BD6C0CAC */
