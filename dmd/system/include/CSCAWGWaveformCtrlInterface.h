#ifndef INCLUDE_CSCWAVEFORMCTRLINTERFACE_H_HEADER_INCLUDED_BCA1698D
#define INCLUDE_CSCWAVEFORMCTRLINTERFACE_H_HEADER_INCLUDED_BCA1698D

#include "CscDmdApi.h"
class DspWaveform;

// CLASS - Interface
//     CSCAWGWaveformCtrlInterface
// 
// ABSTRACT
// The CSCAWGWaveformCtrlInterface class allows public access to Waveform
// Management on the AWG.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for
// Waveform Management for the AWG to generate waveforms. This is the Customer
// API (Application Interface).
// 
// This class supports reading composite waveforms into tester memory.
// Currently, it supports reading AWAV composite waveforms for subsequent
// loading into a DMS AWG.
// 
// The responsibilities include:
// * Loading AWG waveform memory
// * Selecting a waveform in AWG waveform memory
// * Replacing a waveform in AWG waveform memory
// * Clear AWG waveform memory
// * Selecting the waveform source
// * Setting up the ramp generator
// * Setting up the waveform synthesizer
// 
// 
// Remember:
// Default source is Ramp, 16 levels, full range.
// Output default is 0 volts 0 offset
// Frequency default is ?
//##ModelId=4176D4CE0233
class CSCAWGWaveformCtrlInterface
{
  public:
      virtual ~CSCAWGWaveformCtrlInterface() {}


    // INTERFACE - SYSTEM
    // loadWaveform - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // CSCAWGWaveformId - A "Waveform handle identifier" that represents the
    // loaded waveform to use in waveform generation. The Waveform handle
    // identifier is associated with a container of waveform information.
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will load a waveform identified by the "DSP Waveform
    // identifier" into the AWG waveform memory. 
    //##ModelId=43581A6602FC
    virtual CSC::DMD::CSCAWGWaveformId loadWaveform(
        // This is the DSP waveform to load.
        const DspWaveform& waveform) const = 0;

    // INTERFACE - SYSTEM
    // setActiveWaveform - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation activates one of the loaded waveforms to be used for
    // waveform generation.
    //##ModelId=43581A66030C
    virtual void setActiveWaveform(
        // This is the selection of the loaded waveform to use in waveform
        // generation.
        CSC::DMD::CSCAWGWaveformId waveformId) = 0;

    // INTERFACE - SYSTEM
    // getActiveWaveform - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // CSCAWGWaveformId - This is the current selected loaded waveform to use
    // in waveform generation. 
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation returns the current active, loaded, waveform that is
    // being used for waveform generation.
    //##ModelId=43581A66030F
    virtual CSC::DMD::CSCAWGWaveformId getActiveWaveform() const = 0;

    // INTERFACE - SYSTEM
    // setWaveformRepeat - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation sets the current repeat count for all the packet
    // waveforms that are being used for waveform generation.
    //##ModelId=435E9ED000B6
    virtual void setWaveformRepeat(
        // Sets the count for repeating a waveform.
        unsigned int waveformRepeat) = 0;

    // INTERFACE - SYSTEM
    // getWaveformRepeat - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // The current count value for the waveform repeat.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation returns the current repeat count for the loaded waveform
    // that is being used for waveform generation.
    //##ModelId=43581A660310
    virtual unsigned int getWaveformRepeat() const = 0;

    // INTERFACE - SYSTEM
    // deleteWaveform - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation will delete a loaded waveform in the AWG waveform memory.
    // The given waveform Id is now invalid.
    //##ModelId=43581A660311
    virtual void deleteWaveform(
        // This is the waveform handle Id of the loaded waveform to delete. 
        CSC::DMD::CSCAWGWaveformId waveformId) = 0;

    // INTERFACE - SYSTEM
    // deleteAllWaveforms - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This operation deletes all previously loaded waveforms. All current
    // waveform Id's are now invalid.
    //##ModelId=43581A66031B
    virtual void deleteAllWaveforms() = 0;

    // INTERFACE - SYSTEM
    // setSource - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will select one of three possible waveform sources (waveform
    // memory, ramp generator or direct digital synthesizer) to supply data to
    // the waveform DAC.
    //##ModelId=43581A66031C
    virtual void setSource(
        // The values that can be set are: 
        // AWG_WAVEFORM_MEMORY - Select the Waveform defined it Waveform Memory
        // for Waveform Generation.
        // AWG_RAMP_GENERATOR - Select the Ramp Generator for Waveform
        // Generation.
        // AWG_SINE_GENERATOR - Select DDS for Waveform Generation.
        CSC::DMD::CSCAWGSourceSelection source_selection) = 0;

    // INTERFACE - SYSTEM
    // getSource - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // Returns the waveform source selection. The values that can be are:
    // AWG_WAVEFORM_MEMORY - Select the Waveform defined it Waveform Memory for
    // Waveform Generation.
    // AWG_RAMP_GENERATOR - Select the Ramp Generator for Waveform Generation.
    // AWG_SINE_GENERATOR - Select DDS for Waveform Generation.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the current selection of the waveform source to supply
    // data to the waveform DAC.
    //##ModelId=43581A66031E
    virtual CSC::DMD::CSCAWGSourceSelection getSource() const = 0;

    // INTERFACE - SYSTEM
    // setRampSamples - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will set up the number of samples (step size) parameter required to
    // produce a user defined ramp.
    //##ModelId=43581A66031F
    virtual void setRampSamples(
        // Number of samples (Step count) value for ramp generation.
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int samples) = 0;



    // INTERFACE - SYSTEM
    // getRampSamples - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // This is the current setting of the number of samples (step count) value
    // for ramp generation.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This will return the current samples (step count) value programmed into
    // the hardware to produce a user defined ramp.
    //##ModelId=43581A66032D
    virtual unsigned int getRampSamples() const = 0;

    // INTERFACE - SYSTEM
    // setSineFrequency - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION:
    // This operation is for setting up the waveform sine generator to produce
    // the desired frequency based on the current master clock frequency. This
    // will set the DDS to produce a sine wave.
    //##ModelId=43581A66032E
    virtual void setSineFrequency(
        // The desired frequency for sine generation.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double freq) = 0;


    // INTERFACE - SYSTEM
    // getSineFrequency - public interface definition for the
    // CSCAWGWaveformCtrlInterface class
    // 
    // RETURN VALUES
    // double - actual frequency based on the user desired and the current
    // master clock frequency.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION:
    // This operation will return the current setting for the waveform sine
    // generator to produce the desired frequency based on the current master
    // clock frequency. This will set the DDS to produce a sine wave.
    //##ModelId=43581A66033C
    virtual double getSineFrequency() const = 0;
};

#endif /* INCLUDE_CSCWAVEFORMCTRLINTERFACE_H_HEADER_INCLUDED_BCA1698D */

