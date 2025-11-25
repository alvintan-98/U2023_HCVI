//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDPSInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2004 Credence Systems Corporation
//
// Version: 1.0
// 
// Date: June 8, 2004
//
// Author: Regine Tai
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_CSCVISINTERFACE_H_HEADER_INCLUDED_BF3ECA24
#define INCLUDE_RTOM_CSCVISINTERFACE_H_HEADER_INCLUDED_BF3ECA24

#include <map>
#include <vector>
#include <string>
#include "CSCVISPerSignalInterface.h"
#include "DspWaveform.h"
#include "string"


/**
 Description:  
 \n The VIS interface class defines the interfaces allowing users to access the VIS API's. 
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to the VIS API's.
 \n
 \n
 The VIS is a 4-quadrant VI-Source instrument with 16 channels numbered from 0 to 15.
 Channel 16 is configured to gang channel 0 and 1, channel 17 is
 configured to gang channel 2 and 3 and so on. This makes the total available channels
 number from 0 to 23. 
 \n
 \n Even and odd ganged channels are capable of differential voltage measurements where the measurement is taken on the even numbered channel.
 The differential measure ranges start at 20mV and are available up to 5V.
 \n
 \n The supply power amp range is automatically selected when the voltage range is set. 
 That is, if the 60V range is selected, then the +/-72V supply power amp range is selected.
 Otherwise, if voltage range 2V, 6V or 20V is selected, then the +/-32V supply power amp range is selected. 
 \n
 \n The minimum and maximum force voltage values then work in conjunction with the power amp supply range to limit
 power loss as follows:
 \n
 \n +/-32V Power Amp Range: The maximum forcing/measure voltage range is 20V and current limit is 300mA 
 \n +/-72V Power Amp Range: The maximum forcing/measure voltage range is 60V and current limit is 100mA
*/
//##ModelId=40BCFA3C0107
class CSCVISInterface 
{
 public:
     virtual ~CSCVISInterface() {}

   /**
      Retrieves the per-signal VIS object with the given signal name or signal group. 
      \par Synopsis cscTester->VIS()->Signal(const std::string& name)
      \param[in] name specified signal name or signal group
      \return CSCVISPerSignalInterface* - returns the pointer for the Per Signal VIS object. 
      \par Example 
      \code
      CSCVISPerSignalInterface *visSig = cscTester->VIS()->Signal("Vcc"); 
      visSig->connect();

      //or it can be used in combination as follows:
      cscTester->VIS()->Signal("Vdd")->connect();
      \endcode
   */ 
   //##ModelId=40BCFF7B00D3
   virtual CSCVISPerSignalInterface* Signal(
      // The signal name.
      const std::string &name) = 0;

   /**
   Creates a new object of type VISSineWave with the given name. If a waveform (of any type) with the given name already
   exists, it is automatically deleted before the new waveform is created.
   \par Synopsis cscTester->VIS()->createSineWave(const std::string& name, CSC::DMD::CSCModulationMode mode)
   \param[in] name Name of the newly created waveform object
   \param[in] mode Modulation mode for the new waveform object. 
   \arg MODULATION_VOLTAGE
   \arg MODULATION_CURRENT (not fully verified)
   \return void
   \sa CSC::DMD::VISSineWave for available methods for the waveform.
   This waveform can be used in cscTester->VIS()->Signal("Vcc")->getGeneratorWaveform("Sine1"); to specify the
   generator output signal.
   */
   virtual void createSineWave(const std::string& name, CSC::DMD::CSCModulationMode mode) = 0;
   
   /**
   Creates a new object of type VISRampWave with the given name. If a waveform (of any type) with the given name already
   exists, it is automatically deleted before the new waveform is created.
   \par Synopsis cscTester->VIS()->createRampWave(const std::string& name, CSC::DMD::CSCModulationMode mode)
   \param[in] name Name of the newly created waveform object
   \param[in] mode Modulation mode for the new waveform object.
   \arg MODULATION_VOLTAGE
   \arg MODULATION_CURRENT (not fully verified)
   \return void
   \sa CSC::DMD::VISRampWave for available methods for the waveform.
   This waveform can be used in cscTester->VIS()->Signal("Vcc")->getGeneratorWaveform("Ramp1"); to specify the
   generator output signal.
   */
   virtual void createRampWave(const std::string& name, CSC::DMD::CSCModulationMode mode) = 0;
   
   
   /**
   Creates a new object of type VISArbitraryWave with the given name. If a waveform (of any type) with the given name already
   exists, it is automatically deleted before the new waveform is created. 
   \par Synopsis cscTester->VIS()->createArbitraryWave(const std::string& name, CSC::DMD::CSCModulationMode mode)
   \param[in] name Name of the newly created waveform object
   \param[in] mode Modulation mode for the new waveform object.
   \arg MODULATION_VOLTAGE
   \arg MODULATION_CURRENT (not fully verified)
   \return void
   \sa CSC::DMD::VISRampWave for available methods for the waveform.
   This waveform can be used in cscTester->VIS()->Signal("Vcc")->getGeneratorWaveform("w1"); to specify the
   generator output signal.
   For arbitrary waveforms, waveform data must be downloaded with scTester->VIS()->Signal("Vcc")->getGeneratorWaveform("w1");
   */
   virtual void createArbitraryWave(const std::string& name, CSC::DMD::CSCModulationMode mode) = 0;
   
   
   /**
   Deletes the specified waveform if it exists. The waveform can be of any type.
   \par Synopsis cscTester->VIS()->deleteWaveform(const std::string& name)
   \param[in] name Name of a created waveform
   \return void
   */
   virtual void deleteWaveform(const std::string& name) = 0;
   
   
   /**
   Retrieves the names of all waveforms.
   \par Synopsis cscTester->VIS()->getWaveformNames(std::vector<std::string>& name)
   \param[out] names vector that stores the waveform names
   \return void
   */
   virtual void getWaveformNames(std::vector<std::string>& names) = 0;
   
   /**
   Deletes all existing VISWaveforms.
   \par Synopsis cscTester->VIS()->deleteAllWaveforms()
   \return void
   */
   virtual void deleteAllWaveforms() = 0;
   
  
#ifndef DOXYGEN_SHOULD_SKIP_THIS 
   /**
   Set the waveform repeat count.
   If the repeat count is set to 0 the generator loops while it is switched on.
   If the repeat count is set >0 only the specified number of waves is looped and
   the generator stops afterwards.
   Default repeat count is 0 which means run forever (as long as generator is on).
   This functions is supported by all waveform types.
   \par Synopsis cscTester->VIS()->setWaveformRepeat(const std::string& name, unsigned long count)
   \param[in] name Name of waveform
   \param[in] count Repeat count to be set
   \return void
   */
   //virtual void setWaveformRepeat(const std::string& name, unsigned long count) = 0;
   
   
   /**
   Read waveform repeat count previously set with setWaveformRepeat().
   This function is supported by all waveform types.
   \par Synopsis unsigned long cscTester->VIS()->getWaveformRepeat(const std::string& name)
   \param[in] name Name of waveform
   \return unsigned long - Number of waveform repeats for specified waveform
   */
   //virtual unsigned long getWaveformRepeat(const std::string& name) const = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */  
   
   /**
   Set single step mode for a waveform.
   When set to true, the generator advances a single step through the sample waveform
   when it receives an external event. The external event must be connected using the EventRouting API.
   When set to false, external events are ignored and the programmed frequency is used.
   \par Synopsis unsigned long cscTester->VIS()->setWaveformSingleStep(const std::string& name, bool single)
   \param[in] name Name of waveform
   \param[in] single
   \arg true  Enable  single step mode
   \arg false Disable single step mode
   \return void
   \note Values set with setSineFrequency() or setWaveformSampleFrequency() are ignored
   and the value set with setRampSlewRate() does not specify the actual slew rate
   when single step mode is enabled.
   */
   virtual void setWaveformSingleStep(const std::string& name, bool single) = 0;
   
   
   /**
   Read back single step mode value.
   \par Synopsis bool cscTester->VIS()->getWaveformSingleStep(const std::string& name)
   \param[in] name Name of waveform
   \return bool - Step mode of the waveform
   \arg true  Single step mode is enabled
   \arg false Single step mode is disabled
   */
   virtual bool getWaveformSingleStep(const std::string& name) const = 0;
   
   
   /**
   Set voltage/current range used for the waveform.
   The range set here is used when the waveform is activated with setGeneratorWaveform().
   There is no check that all channels the waveform refers to have
   the same range set or if it is the same range set as the waveform. If
   the ranges differ, the resulting amplitude is undefined.
   If this function is not called the range of the first active channel is used
   as the range of the waveform. 
   The benifit of calling this function is that read back of the range from
   hardware is avoided, resulting in a small throughput benefit.
   \par Synopsis cscTester->VIS()->setWaveformRange(const std::string& name, double range)
   \param[in] name Name of waveform
   \param[in] range Voltage or current range the waveform should use
   \return void
   */
   virtual void setWaveformRange(const std::string& name, double range) = 0;
   
   
   /**
   Retrieve the range currently set for the waveform.
   This function applies to all waveform types.
   \par Synopsis double cscTester->VIS()->getWaveformRange(const std::string& name)
   \param[in] name Name of waveform
   \return double - Range set with setWaveformRange() or 0.0 if range was not set.
   */
   virtual double getWaveformRange(const std::string& name) const = 0;
   
   
   /**
   Set the amplitude for sine and arbitrary waveforms. This function throws an
   exception for ramp waveforms.
   For arbitrary waveforms the waveform amplitude is already defined by the waveform
   data, so it is not required to use this function.
   Explicitely setting the amplitude can be used when the loaded waveform data
   is specified for the full range but a lower amplitude is required.
   Set an amplitude of 0.0 (default) to directly use the amplitude of the loaded 
   waveform. 
   \note The attenuation of the VIS loop is relatively high for high frequency
   so the amplitude seen on the output may differ significntly from what is 
   set here. The effective amplitude depends on the frequency of
   the output signal. Since the attenuation of the loop depends on external 
   configuration (application board, DUT) this can be only calibrated at the
   application level and not within the VIS API.
   \par Synopsis cscTester->VIS()->setWaveformAmplitude(const std::string& name, double amp)
   \param[in] name Name of waveform
   \param[in] amp Amplitude to be set
   \return void
   */
   virtual void setWaveformAmplitude(const std::string& name, double amp) = 0;             // Sine and arbitrary wave only
   
   
   /**
   Read the current/voltage amplitude setting.
   \par Synopsis double cscTester->VIS()->getWaveformAmplitude(const std::string& name)
   \param[in] name Name of waveform
   \return double - current/voltage amplitude set with setWaveformAplitude()
   */
   virtual double getWaveformAmplitude(const std::string& name) const = 0;               // Sine and arbitrary wave only
   
   
   /**
   Sets the frequency of the sine waveform that is generated.
   It is only available for sine waveforms.
   \par Synopsis cscTester->VIS()->setSineFrequency(const std::string& name, double freq)
   \param[in] name Name of sine waveform
   \param[in] freq Frequency of generated sine wave
   \return void
   */
   virtual void setSineFrequency(const std::string& name, double freq) = 0;               // Sine wave only
   
   /**
   Retrieve sine waveform frequency setting.
   \par Synopsis double cscTester->VIS()->getSineFrequency(const std::string& name)
   \param[in] name Name of sine waveform
   \return double - Frequency setting of the sine waveform
   */
   virtual double getSineFrequency(const std::string& name) const = 0;                   // Sine wave only
   
   /**
   Sets the phase offset of the sine waveform that is generated.
   Specifies the point at which the waveform output starts.
   This function is only available for sine waveforms.
   \par Synopsis cscTester->VIS()->setSinePhaseOffset(const std::string& name, double phase)
   \param[in] name Name of sine waveform
   \param[in] phase Phase offset of the generated waveform, in degrees (0-360)
   \return void
   */
   virtual void setSinePhaseOffset(const std::string& name, double phase) = 0;             // Sine wave only
   
   /**
   Retrieve sine phase offset setting.
   \par Synopsis double cscTester->VIS()->getSinePhaseOffset(const std::string& name)
   \param[in] name Name of sine waveform
   \return double - Phase offset setting of the waveform
   */
   virtual double getSinePhaseOffset(const std::string& name) const = 0;                 // Sine wave only
   
   /**
   Sets the minimum value (voltage or current, depending on the
   modulation mode) of the ramp waveform. This function together with setMaxValue() and setSlewRate() 
   specifies the ramp. With positive slew rate this is the start value, with negative slew rate
   this is the stop value.
   \par Synopsis cscTester->VIS()->setRampMinValue(const std::string& name, double value)
   \param[in] name Name of ramp waveform
   \param[in] value Minimum (lower bound) value of the ramp
   \return void
   */
   virtual void setRampMinValue(const std::string& name, double value) = 0;                // Ramp wave only
   
   /**
   Retrieve ramp waveform minimum value setting.
   \par Synopsis double cscTester->VIS()->getRampMinValue(const std::string& name)
   \param[in] name Name of ramp waveform
   \return double - ramp waveform minimum value
   */
   virtual double getRampMinValue(const std::string& name) const = 0;                     // Ramp wave only
   
   /**
   Sets the maximum value (voltage or current, depending on the
   modulation mode) of the ramp. This function together with setMinValue() and setSlewRate() 
   specifies the ramp. With positive slew rate this is the stop value, with negative slew rate
   this is the start value.
   \par Synopsis cscTester->VIS()->setRampMaxValue(const std::string& name, double value)
   \param[in] name Name of ramp waveform
   \param[in] value Maximum (lower bound) value of the ramp
   \return void
   */
   virtual void setRampMaxValue(const std::string& name, double value) = 0;                // Ramp wave only
   
   /**
   Get ramp waveform maximum value setting.
   \par Synopsis double cscTester->VIS()->getRampMaxValue(const std::string& name)
   \param[in] name Name of ramp waveform
   \return double - ramp waveform maximum value
   */
   virtual double getRampMaxValue(const std::string& name) const = 0;                    // Ramp wave only
   
   /**
   Sets the slew rate (voltage or current, depending on the
   modulation mode) of the ramp waveform. This function together with setMinValue() and setMaxValue() 
   specifies the ramp.
   \par Synopsis cscTester->VIS()->setRampSlewRate(const std::string& name, double rate)
   \param[in] name Name of ramp waveform
   \param[in] rate Slew rate of the ramp
   \return void
   */
   virtual void setRampSlewRate(const std::string& name, double rate) = 0;                 // Ramp wave only
   
   /**
   Retrieve ramp waveform slew rate setting.
   \par Synopsis double cscTester->VIS()->getRampSlewRate(const std::string& name)
   \param[in] name Name of ramp waveform
   \return double - ramp waveform slew rate
   */
   virtual double getRampSlewRate(const std::string& name) const = 0;                    // Ramp wave only
   
   /**
   Sets the sample frequency that is used to output the arbitrary waveform.
   The valid range for VIS16 channels is 1Hz - 250kHz.
   \par Synopsis cscTester->VIS()->setWaveformSampleFrequency(const std::string& name, double frequency)
   \param[in] name Name of arbitrary waveform
   \param[in] frequency Sample Frequency
   \return void
   */
   virtual void setWaveformSampleFrequency(const std::string& name, double frequency) = 0; // Arbitrary wave only
   
   
   /**
   Retrieve arbitrary waveform sample frequency setting.
   \par Synopsis double cscTester->VIS()->getWaveformSampleFrequency(const std::string& name)
   \param[in] name Name of arbitrary waveform.
   \return double - arbitrary waveform sample frequency setting
   */
   virtual double getWaveformSampleFrequency(const std::string& name) const = 0;         // Arbitrary wave only
   

#ifndef DOXYGEN_SHOULD_SKIP_THIS 
    /**
   Sets the start position used by this waveform. This is the memory location of the first sample
   that should be used. After setWaveformData() this is always 0. 
   The waveform loops between start pos and stop pos.
   Changing this value can be used to only execute parts of a waveform.
   It is also possible set an arbitrary waveform whose data is not loaded with 
   cscTester->VIS()->Signal(const std::string& signal)->loadWaveform(const std::string& name) and use
   setWaveformStartPos() and setWaveformStopPos() to select a part of a previously loaded waveform.
   This way it is possible tp use multiple arbitrary waveforms, if they all use the same range settings.
   \par Synopsis cscTester->VIS()->setWaveformStartPos(const std::string& name, unsigned long pos)
   \param[in] name Name of arbitrary waveform.
   \param[in] pos Position of first sample.
   \return void
   */
   //virtual void setWaveformStartPos(const std::string& name, unsigned long pos) = 0;        // Arbitrary wave only
   
   
   /**
   Retrieve arbitrary waveform  start position setting.
   \par Synopsis unsigned long cscTester->VIS()->getWaveformStartPos(const std::string& name)
   \param[in] name Name of arbitrary waveform.
   \return unsigned long - arbitrary waveform start position setting, set with setWaveformStartPos().
   */
   //virtual unsigned long getWaveformStartPos(const std::string& name) const = 0;          // Arbitrary wave only
   
   /**
   Set the stop position used by this waveform. This is the memory location of the last sample
   that should be used. After setWaveformData() this is always (sample count -1). 
   The waveform loops between start pos and stop pos.
   Changing this value can be used to only execute parts of a waveform.
   It is also possible set an arbitrary waveform whose data is not loaded with 
   cscTester->VIS()->Signal(const std::string& signal)->loadWaveform(const std::string& name) and use
   setWaveformStartPos() and setWaveformStopPos() to select a part of a previously loaded waveform.
   This way it is possible tp use multiple arbitrary waveforms, if they all use the same range settings.
   \par Synopsis cscTester->VIS()->setWaveformStopPos(const std::string& name, unsigned long pos)
   \param[in] name Name of arbitrary waveform.
   \param[in] pos Position of last sample.
   \return void
   */
   //virtual void setWaveformStopPos(const std::string& name, unsigned long pos) = 0;         // Arbitrary wave only
   
   /**
   Retrieve arbitrary waveform stop position setting.
   \par Synopsis unsigned long cscTester->VIS()->getWaveformStopPos(const std::string& name)
   \param[in] name Name of arbitrary waveform.
   \return unsigned long - arbitrary waveform stop position setting, set with setWaveformStopPos().
   */
   //virtual unsigned long getWaveformStopPos(const std::string& name) const = 0;           // Arbitrary wave only

#endif /* DOXYGEN_SHOULD_SKIP_THIS */  
   
   /**
   Asigns a DspWaveform to specified arbitrary waveform. The DspWaveform contains the data that can
   be loaded into the channels with cscTester->VIS()->Signal(const std::string& signal)->loadWaveform(const std::string& name).
   There is no check whether the DspWaveform of a waveform that is set in the generator is actually loaded.
   Also there is no check if the start and stop values are valid.
   This makes it possible to define arbitrary waveforms that contain no DspWaveform and just sets up other parameters
   including start and stop value and then reuses the waveform data from another arbitrary waveform. Thus
   making it possible to have muliple waveform setups that can be changed without the need for loading
   new waveform data.
   Ownership of the DspWaveform object is not taken by the arbitrary waveform so if the DspWaveform was
   created with the new operator it must be explicitely destroyed when it is no longer needed. 
   \note The DspWaveform object is accessed when the data is loaded with cscTester->VIS()->Signal(const std::string& signal)->loadWaveform(const std::string& name)
   and therefore must still be valid when this function is called.
   \par Synopsis cscTester->VIS()->setWaveformData(const std::string& name, DspWaveform* wave)
   \param[in] name Name of arbitrary waveform.
   \param[in] wave DspWaveform that contains the samples assigned to this waveform.
   \return void
   */
   virtual void setWaveformData(const std::string& name, DspWaveform* wave) = 0;  
          
   /**
   Retrieve arbitrary waveform pointer to related DspWaveform.
   \par Synopsis DspWaveform* cscTester->VIS()->getWaveformData(const std::string& name)
   \param[in] name Name of arbitrary waveform.
   \return DSPWaveform* - pointer to the DspWaveform object, set with setWaveformData().
   */
   virtual DspWaveform* getWaveformData(const std::string& name) const = 0;              // Arbitrary wave only
   
   /**
   Retrieve type of waveform.
   \par Synopsis double cscTester->VIS()->getWaveformType(const std::string& name)
   \param[in] name Name of sine waveform.
   \return CSC::DMD::CSCVISWaveformType  
   \arg WF_SINE
   \arg WF_RAMP
   \arg WF_ARBITRARY.  
   */
   virtual CSC::DMD::CSCVISWaveformType getWaveformType(const std::string& name) const = 0;
};



#endif /* INCLUDE_RTOM_CSCVISINTERFACE_H_HEADER_INCLUDED_BF3ECA24 */
