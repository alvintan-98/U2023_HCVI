#ifndef INCLUDE_CSCSAMPLECTRLINTERFACE_H_HEADER_INCLUDED_BD6C48D0
#define INCLUDE_CSCSAMPLECTRLINTERFACE_H_HEADER_INCLUDED_BD6C48D0

#include <string>
#include "DspWaveform.h"
#include "CscDmdApi.h"

// CLASS - Interface
//     CSCDIGSampleCtrlInterface
// 
// ABSTRACT
// The CSCDIGSampleCtrlInterface class  defines public access to the capture
// sample controls on the Digitizer.
// 
// DESCRIPTION
// The main role of this object type is to expose a customer interface for the
// digitizer's sample control selections available for a capture on the DMSDIG
// (digitizer). This is the Customer API (Application Interface).
// 
// The responsibilities include:
// * Setting the sampling frequency
// * Setting the digitizers sample size
// * Setting the digitizers sample hold off
// * Retrieving the digitizers sample data
//##ModelId=425C0C9100BB
class CSCDIGSampleCtrlInterface
{
  public:
      virtual ~CSCDIGSampleCtrlInterface() {}

    // INTERFACE - APPLICATION
    // setFrequency - public interface definition for the
    // CSCDIGSampleCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This sets the sampling frequency seen at the input of the digitizer
    // module.
    // 
    // NOTE: The users actual sample rate will depend on the decimation factor
    // selected as well as the signal path. (i.e. the lf path has an additional
    // decimation factor of 8).
    //##ModelId=42EABC92011B
    virtual void setFrequency(
        // The desired sample frequency.
        // See the Instrument Specific API Parameter Addendum for ranges.
        double frequency) = 0;

    // INTERFACE - APPLICATION
    // getFrequency - public interface definition for the
    // CSCDIGSampleCtrlInterface class
    // 
    // RETURN VALUES
    // This returns the actual sample frequency.
    // See the Instrument Specific API Parameter Addendum for ranges.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This returns the actual setting for the sampling frequency seen at the
    // input of the digitizer module. This actual frequency is calculated by
    // the signal path stages for clock generation. The user already knows
    // their desired. This is the value the user can count on to be seen at the
    // input of the digitizer module.
    //##ModelId=42EABC95030F
    virtual double getFrequency() const = 0;

    // INTERFACE - APPLICATION
    // setCount - public interface definition for the CSCDIGSampleCtrlInterface
    // class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // Sets the number of samples to be acquired. Sampling always begins at the
    // first location in the capture memory.
    //##ModelId=425C0CA601B2
    virtual void setCount(
        // The number of samples to be acquired. 
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int sample_count) = 0;

    // INTERFACE - APPLICATION
    // getCount - public interface definition for the CSCDIGSampleCtrlInterface
    // class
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
    //##ModelId=425C0CA601B4
    virtual unsigned int getCount() const = 0;

    // INTERFACE - APPLICATION
    // wait - public interface definition for the CSCDIGSampleCtrlInterface
    // class
    // 
    // RETURN VALUES
    // An enumeration to represent the current condition of the capturing of
    // sample data. The values that can be set are: 
    // a) TIMEOUT - No Trigger event has occurred, where:
    //     1) Either, the instrument is armed and no trigger event has occurred
    //     - OR -
    //     2) The instrument has not been armed.
    //     - OR -
    //     3) The instrument is in the process of collecting data and the user
    // did not wait for enough time.
    // b) NOTIMEOUT - A trigger event has occurred; where:
    //     1) The instrument had been armed.
    //     2) A trigger event has occurred.
    //     3) Data Sampling has completed and the aquired waveform is in the
    // capture memory.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This API will return an indication that either the Timeout has expired
    // or that all the data has been captured.
    //##ModelId=42D40CCC0171
    virtual CSC::DMD::CSCTimeoutStatus wait(
        // The most amout of time, in seconds, that a user is willing to wait
        // for a capture to complete.
        double timeout) const = 0;

    // INTERFACE - APPLICATION
    // getData - public interface definition for the CSCDIGSampleCtrlInterface
    // class
    // 
    // RETURN VALUES
    // unsigned int actualSamples = the actual number of samples returned in
    // the array.
    // If a zero is returned,  then there is no sample data available. This
    // could be a result of one of the following conditions:
    //     1) Either, the instrument was armed and no trigger event occurred
    //     - OR -
    //     2) The instrument has not been armed.
    //     - OR -
    //     3) The instrument is in the process of collecting data and the
    // internal timeout was not for enough time.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This retrieves the acquired, captured, values for the specified number
    // of samples from local capture memory. The sample data is collected
    // beginning at the first location in the capture memory.
    // 
    // NOTE: This API will watch for the capture to complete for a maximum of 5
    // seconds before giving up. Effectively, the user program will pause,
    // waiting, for a capture to complete. The user has the option to use the
    // wait() function for controlling the timeout or wait time if necessary.
    // 
    // This method also requires a pointer to a char type array that the User
    // maintains. The array memory will be filled with the raw sample data.
    // Currently, the sample size for a MSDIG instrument is a unsigned int,
    // i.e. 32 bits. Therefore, each sample will be 4 * char size. To calculate
    // the amount of memory to allocate for a MSDIG instrument is:
    // Memory Allocation Size = (sizeof(unsigned int)/sizeof(char) ) *
    // sample_count;
    // 
    //##ModelId=425C0CA601B8
    virtual unsigned int getData(
        // The number of samples to be returned.
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int sample_count, 
        // This is a pointer to a char type array that will be filled with the
        // raw sample data. 
        unsigned char* samples) const = 0;

    // INTERFACE - APPLICATION
    // getWaveform - public interface definition for the
    // CSCDIGSampleCtrlInterface class
    // 
    // RETURN VALUES
    // DspWaveform*
    // NOTE: If a null DspWaveform pointer is returned,  then there is no
    // sample data available. This could be a result of one of the following
    // conditions:
    //     1) Either, the instrument was armed and no trigger event occurred
    //     - OR -
    //     2) The instrument has not been armed.
    //     - OR -
    //     3) The instrument is in the process of collecting data and the
    // internal timeout was not for enough time.
    // 
    // EXCEPTIONS
    // None.
    // 
    // BEHAVIOR DESCRIPTION
    // This retrieves the acquired, captured, values for the specified number
    // of samples from local memory.
    //##ModelId=42D4685A0232
    virtual DspWaveform* getWaveform(
        // This will define that the waveform data is in one of two formats,
        // DspWaveform::wftRLong (integer values) or DspWaveform::wftRRect
        // (double values)...
        DspWaveform::WaveformType waveformType, 
        // User name of the waveform.
        const std::string & waveformName, 
        // The number of samples to be returned.
        // See the Instrument Specific API Parameter Addendum for ranges.
        unsigned int sample_count) const = 0;

    // INTERFACE - APPLICATION
    // startClock - public interface definition for the
    // CSCDIGSampleCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This api allows the client program to start the master clock on the DMSI
    // digitizer cards. Typically, management of the clock output is handled
    // internally by the service layer code but there could be circumstances
    // where the test programmer may want to assert control over the clock
    // enable.
    //##ModelId=443D370601C5
    virtual void startClock() = 0;

    // INTERFACE - APPLICATION
    // stopClock - public interface definition for the
    // CSCDIGSampleCtrlInterface class
    // 
    // RETURN VALUES
    // None
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This api allows the client program to stop the master clock on the DMSI
    // digitizer cards. Typically, management of the clock output is handled
    // internally by the service layer code but there could be circumstances
    // where the test programmer may want to assert control over the clock
    // enable.
    //##ModelId=443D3791008C
    virtual void stopClock() = 0;

    // INTERFACE - APPLICATION
    // isClockRunning - public interface definition for the
    // CSCDIGSampleCtrlInterface class
    // 
    // RETURN VALUES
    // True if clock is running, else false.
    // 
    // EXCEPTIONS
    // None
    // 
    // BEHAVIOR DESCRIPTION
    // This api allows the client program to query the master clock enabled
    // state on the DMSI digitizer cards.
    //##ModelId=443D4BBB01F4
    virtual bool isClockRunning() const = 0;
};

#endif /* INCLUDE_CSCSAMPLECTRLINTERFACE_H_HEADER_INCLUDED_BD6C48D0 */

