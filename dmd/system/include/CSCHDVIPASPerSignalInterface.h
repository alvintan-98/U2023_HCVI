//*******************************************************************
//
// RePASion Information:
//
//*******************************************************************
//
//	$Workfile: CSCHDVIPASPerSignalInterface.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Salland Engineering
//
// Version: 1.0
// 
// Date: January 15, 2007
//
// Author: $N. Colijn 
//
//-------------------------------------------------------------------
#ifndef INCLUDE_RTOM_HDVIPASPERSIGNALINTERFACE_H_HEADER_INCLUDED_
#define INCLUDE_RTOM_HDVIPASPERSIGNALINTERFACE_H_HEADER_INCLUDED_

#include <map>
#include <vector>
#include <string>
#include "CscDmdApi.h"
#include "DspWaveform.h"

using namespace CSC::DMD;

/**
 Description:  
 \n The HDVI PAS interface class defines the interfaces allowing users to access the HDVI PAS per signal API's. 
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to the HDVI PAS API's.
 \n
*/
class CSCHDVIPASPerSignalInterface
{
 public:
     virtual ~CSCHDVIPASPerSignalInterface() {}

    /**
    Sets the mode in which the PAS will operate
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->select(CSCHDVIPASMode mode)
    \return void
    \param [in] mode The mode of the PAS
    \arg HDVI_PAS_REGISTER - Select register mode. In this mode the settings can be changed and waveforms can be loaded. Waveforms cannot be run in this mode.
    \arg HDVI_PAS_MEMORY - Select memory mode. In this mode waveforms loaded into the memory can be run.
    \pre Default Condition: mode = HDVI_PAS_REGISTER
    \par Example
    \code
        CSCHDVIPASMode pas_mode;
        cscTester->HDVI()->Signal("SIG00")->PAS()->select(HDVI_PAS_MEMORY);
        pas_mode = cscTester->HDVI()->Signal("SIG00")->PAS()->getSelectedStatus();
    \endcode
    */
    virtual void select(CSCHDVIPASMode mode) = 0;
    
    /**
    Gets the mode in which the PAS is operating
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getSelectedStatus()
    \return CSCHDVIPASMode - The selected PAS mode
    \arg HDVI_PAS_REGISTER - Register mode is selected. In this mode the settings can be changed and waveforms can be loaded. Waveforms cannot be run in this mode.
    \arg HDVI_PAS_MEMORY - Memory mode is selected. In this mode waveforms loaded into the memory can be run.
    \par Example
    \code
        CSCHDVIPASMode pas_mode;
        cscTester->HDVI()->Signal("SIG00")->PAS()->select(HDVI_PAS_MEMORY);
        pas_mode = cscTester->HDVI()->Signal("SIG00")->PAS()->getSelectedStatus();
    \endcode
    */
    virtual CSCHDVIPASMode getSelectStatus() = 0;
     
    /**
    Gets the available voltage ranges
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getAvailableVRanges(std::vector<double>& availabeVRanges)
    \return void
    \param [out] availabeVRanges Vector containing doubles representing the availabe voltage ranges
    \arg UNIT Volt
    \par Example
    \code
    vector<double> vranges;
    cscTester->HDVI()->Signal("SIG00")->PAS()->getAvailableVRanges(vranges);
    for ( int i = 0 ; i < vranges.size() ; ++i)
    {
        std::cout << vranges.At(i) << std::endl;
    }
    \endcode
	Output: 
            <BR>3.0
            <BR>6.0
    */
    virtual void getAvailableVRanges(std::vector<double>& availabeVRanges) = 0;
    
    /**
    Load a waveform into the memory of the PAS instrument
    \n
    \n Note: There are two PASs for odd and even channel. Calling load to different signals that use the same PAS will use the same PAS memory.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->loadWaveform(string& waveformName, DspWaveform waveform)
    \return void
    \param [in] waveformName The name of the waveform
    \param [in] waveform The DspWaveform
    \pre Only available in HDVI_PAS_REGISTER mode
    \par Example
    \code
        vector<double> waveformData;
        
        // TODO: Fill waveformData with waveform Data
        
        DspWaveform myWave(DspWaveform::wftRRect, "myWaveform", waveformData, NULL);
        cscTester->HDVI()->Signal("SIG00")->PAS()->loadWaveform("myWaveform", myWave);
    \endcode
    */
    virtual void loadWaveform(const std::string& waveformName, const DspWaveform waveform) = 0;
    
    /**
    Load a waveform into the memory of the PAS instrument
    \n
    \n Note: There are two PASs for odd and even channel. Calling load to different signals that use the same PAS will use the same PAS memory.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->loadWaveform(string& waveformName, string fileName)
    \return void
    \param [in] waveformName The name of the waveform
    \param [in] fileName The DspWaveform file
    \pre Only available in HDVI_PAS_REGISTER mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->PAS()->loadWaveform("myWave", myWaveformFile);
    \endcode
    */
    virtual void loadWaveform(const std::string& waveformName, const std::string fileName) = 0;
    
    /**
    Unload a waveform
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->unloadWaveform(string& waveformName)
    \return void
    \param [in] waveformName The name of the waveform to unload
    \pre Only available in HDVI_PAS_REGISTER mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->PAS()->unloadWaveform("myWave");
    \endcode
    */
    virtual void unloadWaveform(const std::string& waveformName) = 0;
    
    /**
    Unload all waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->unloadAllWaveforms()
    \return void
    \pre Only available in HDVI_PAS_REGISTER mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->PAS()->unloadAllWaveforms();
    \endcode
    */
    virtual void unloadAllWaveforms() = 0;
    
    /**
    Gets a vector with all the loaded waveforms, adresses and sizes
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getLoadedWaveforms(vector<string>& waveformNames, vector<unsigned int>& addresses, vector<unsigned int>& sizes)
    \return void
    \param [out] waveformNames Vector with the waveform names
    \param [out] addresses Vector with the waveform start addresses
    \param [out] sizes Vector with the waveform sizes
    \arg To caluculate the stopAddress: stopAddress = startAddress + size - 1
    \par Example
    \code
        vector<string> wfNames;
        vector<unsigned int> wfAddresses, wfSizes;
    
        cscTester->HDVI()->Signal("SIG00")->PAS()->getLoadedWaveforms(wfNames, wfAddresses, wfSizes);
    \endcode
    */
    virtual void getLoadedWaveforms(std::vector<std::string>& waveformNames, std::vector<unsigned int>& addresses, std::vector<unsigned int>& sizes) = 0;
    
    /**
    Send a trigger(event) to the PAS event.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->trigger()
    \return void
    \pre Only available in HDVI_PAS_MEMORY mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->PAS()->loadWaveform("myWave", myWaveformFile);
        cscTester->HDVI()->Signal("SIG00")->PAS()->setRunParameters("myWave");
        cscTester->HDVI()->Signal("SIG00")->PAS()->setRunMode(HDVI_SELF_CLOCKED);
        cscTester->HDVI()->Signal("SIG00")->PAS()->select(HDVI_PAS_MEMORY);
        cscTester->HDVI()->Signal("SIG00")->PAS()->trigger();
        while(cscTester->HDVI()->Signal("SIG00")->PAS()->isBusy())
        {
            // wait or do something
        }
        cscTester->HDVI()->Signal("SIG00")->PAS()->select(HDVI_PAS_REGISTER);
    \endcode   
    */
    virtual void trigger() = 0;
    
    /**
    Sets the loop mode
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->setLoopMode(const bool loopEnable)
    \return void
    \param [in] loopEnable Boolean to enable or disable the loop mode, true is enabled
    \arg true - Enable the loopMode
    \arg false - Disable the loopMode
    \pre Only available in HDVI_PAS_REGISTER mode
    \pre Default Condition: loopEnable = false
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->PAS()->setLoopMode(true);
    \endcode   
    */
    virtual void setLoopMode(const bool loopEnable) = 0;
    
    /**
    Gets the loop mode
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getLoopMode()
    \return bool - Status of the loopMode
    \arg true - loopMode is enabled
    \arg false - loopMode is disabled
    \par Example
    \code
        bool loopmode = cscTester->HDVI()->Signal("SIG00")->PAS()->getLoopMode();
    \endcode   
    */
    virtual bool getLoopMode() = 0;
    
    /**
    Sets the start and stop address for sourcing waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->setRunParameters(const unsigned int startAddress, const unsigned int stopAddress)
    \return void
    \param [in] startAddress The start address
    \arg MIN = 0
    \arg MAX = HDVI_PAS_SAMPLES_MAX (128000)
    \param [in] stopAddress The stop address
    \arg MIN = 0
    \arg MAX = HDVI_PAS_SAMPLES_MAX (128000)
    \pre Only available in HDVI_PAS_REGISTER mode
    \pre Default Condition: startAddress = 0
    \pre Default Condition: stopAddress = 0
    \par Example
    \code
        unsigned int startAddress = 0x0;
        unsigned int stopAddress = 0x100;
        cscTester->HDVI()->Signal("SIG00")->PAS()->setRunParameters(startAddress, stopAddress);
        std::cout << std::hex << "Start address : 0x" << cscTester->HDVI()->Signal("SIG00")->PAS()->getStartAddress() << std::endl;
        std::cout << std::hex << "Stop address  : 0x" << cscTester->HDVI()->Signal("SIG00")->PAS()->getStopAddress() << std::endl;
    \endcode   
    Output:
        <BR>Start address : 0x0
        <BR>Stop address  : 0x100  
    */
    virtual void setRunParameters(const unsigned int startAddress, const unsigned int stopAddress) = 0;

    /**
    Sets the start and stop address for sourcing waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->setRunParameters(const string& waveformName)
    \return void
    \param [in] waveformName The name of a loaded waveform
    \arg The waveform name must be a name of a previous loaded waveform.
    \pre Only available in HDVI_PAS_REGISTER mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->PAS()->loadWaveform("aWaveform", "aWafeFormFilename");
        cscTester->HDVI()->Signal("SIG00")->PAS()->setRunParameters("aWaveform");
        std::cout << std::hex << "Start address : 0x" << cscTester->HDVI()->Signal("SIG00")->PAS()->getStartAddress() << std::endl;
        std::cout << std::hex << "Stop address  : 0x" << cscTester->HDVI()->Signal("SIG00")->PAS()->getStopAddress() << std::endl;
    \endcode
    Output:
        <BR>Start address : 0x0
        <BR>Stop address  : 0x100
    */
    virtual void setRunParameters(const std::string& waveformName) = 0;

    /**
    Gets the start address for sourcing waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getStartAddress()
    \return unsigned int - The start address of the PAS Instrument.
    \par Example
    \code
        unsigned int startAddress = 0x0;
        unsigned int stopAddress = 0x100;
        cscTester->HDVI()->Signal("SIG00")->PAS()->setRunParameters(startAddress, stopAddress);
        std::cout << std::hex << "Start address : 0x" << cscTester->HDVI()->Signal("SIG00")->PAS()->getStartAddress() << std::endl;
        std::cout << std::hex << "Stop address  : 0x" << cscTester->HDVI()->Signal("SIG00")->PAS()->getStopAddress() << std::endl;
    \endcode   
    Output:
        <BR>Start address : 0x0
        <BR>Stop address  : 0x100  
    */
    virtual unsigned int getStartAddress() = 0;
    
    /**
    Gets the stop address for sourcing waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getStopAddress()
    \return unsigned int - The stop address of the PAS Instrument.
    \par Example
    \code
        unsigned int startAddress = 0x0;
        unsigned int stopAddress = 0x100;
        cscTester->HDVI()->Signal("SIG00")->PAS()->setRunParameters(startAddress, stopAddress);
        std::cout << std::hex << "Start address : 0x" << cscTester->HDVI()->Signal("SIG00")->PAS()->getStartAddress() << std::endl;
        std::cout << std::hex << "Stop address  : 0x" << cscTester->HDVI()->Signal("SIG00")->PAS()->getStopAddress() << std::endl;
    \endcode   
    Output:
        <BR>Start address : 0x0
        <BR>Stop address  : 0x100  
    */
    virtual unsigned int getStopAddress() = 0;
    
    /**
    Sets the run mode
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->setRunMode(const enum CSCHDVIRunMode runMode)
    \return void
    \param [in] runMode The run mode
    \arg HDVI_SELF_CLOCKED - Use the programmed clock frequency, start on the first trigger or event.
    \arg HDVI_SINGLE_STEP - Use triggers or events to step through the waveform.
    \arg HDVI_START_STOP - Same as HDVI_SELF_CLOCKED, but will stop on the second trigger or event.
    \pre Only available in HDVI_PAS_REGISTER mode
    \pre Default Condition: runMode = HDVI_SELF_CLOCKED
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->PAS()->setRunMode(HDVI_SELF_CLOCKED);
    \endcode
    */
    virtual void setRunMode(const CSCHDVIRunMode runMode) = 0;
    
    /**
    Gets the run mode
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->setRunMode(const enum CSCHDVIRunMode runMode)
    \return CSCHDVIRunMode - The runMode of the PAS instrument.
    \par Example
    \code
        CSCHDVIRunMode myRunMode = cscTester->HDVI()->Signal("SIG00")->PAS()->getRunMode();
    \endcode
    */
    virtual CSCHDVIRunMode getRunMode() = 0;
    
    /**
    Sets the clock frequency
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->setClockFrequency(const double clockFrequency)
    \return void
    \param [in] clockFrequency The clock frequency for the PAS to source at
    \arg UNIT Hz
    \arg MIN = HDVI_PAS_SAMPLE_FREQ_MIN (1)
    \arg MAX = HDVI_PAS_SAMPLE_FREQ_MAX (100000)
    \pre Only available in HDVI_PAS_REGISTER mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->PAS()->setClockFrequency(1000);
    \endcode
    */
    virtual void setClockFrequency(const double clockFrequency) = 0;
    
    /**
    Gets the selected clock frequency
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getClockFrequency()
    \return double - The clock frequency of the PAS instrument.
    \arg UNIT Hz
    \par Example
    \code
        double clkFrequency = cscTester->HDVI()->Signal("SIG00")->PAS()->getClockFrequency();
    \endcode
    */
    virtual double getClockFrequency() = 0;
    
    /**
    Checks if the hardware is busy with sourcing or measuring
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->isBusy()
    \return bool
    \arg true - The PAS Instrument is busy
    \arg false - The PAS Instrument is not busy
    \par Example
    \code
        while (cscTester->HDVI()->Signal("SIG00")->PAS()->isBusy())
            usleep(100);
    \endcode   
    */
    virtual bool isBusy() = 0;
    
    /**
    Sets the voltage value
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->setVForce(double value)
    \param [in] value The voltage value to set at the output of the PAS
    \param [in] vrange The voltage range of the PAS
    \arg UNIT Volt
    \arg CONDITION HDVI_PAS_VFORCE_RANGE_6V (6.0)
    \arg MIN 0.0V
    \arg MAX 6.0V
    \arg RESOLUTION 90uV
    \arg CONDITION HDVI_PAS_VFORCE_RANGE_3V (3.0)
    \arg MIN 0.0V
    \arg MAX 3.0V
    \arg RESOLUTION 45uV
    \pre Only available in HDVI_PAS_REGISTER mode
    \par Example
    \code
    cscTester->HDVI()->Signal("SIG00")->PAS()->setVForce(3.0, 6.0);
    std::cout << "Value set to PAS: " << cscTester->HDVI()->Signal("SIG00")->PAS()->getVForce() << std::endl;
    std::cout << "Range           : " << cscTester->HDVI()->Signal("SIG00")->PAS()->getForceVRange() << std::endl;
    \endcode
    Output: 
        <BR>Value set to PAS: 3.0
        <BR>Range           : 6.0
    */
    virtual void setVForce(const double value, const double vrange) = 0;

    /**
    Gets the voltage value
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->getVForce()
    \return double - The voltage value of the PAS Instrument
    \arg UNIT Volt
    \par Example
    \code
    cscTester->HDVI()->Signal("SIG00")->PAS()->setVForce(3.0, 6.0);
    std::cout << "Value set to PAS: " << cscTester->HDVI()->Signal("SIG00")->PAS()->getVForce() << std::endl;
    std::cout << "Range           : " << cscTester->HDVI()->Signal("SIG00")->PAS()->getForceVRange() << std::endl;
    \endcode
    Output: 
        <BR>Value set to PAS: 3.0
        <BR>Range           : 6.0
    */
    virtual double getVForce() = 0;
    
    /**
    Gets the voltage range
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getForceVRange()
    \return double - The voltage range of the PAS Instrument
    \arg UNIT Volt
    \par Example
    \code
    cscTester->HDVI()->Signal("SIG00")->PAS()->setVForce(3.0, 6.0);
    std::cout << "Value set to PAS: " << cscTester->HDVI()->Signal("SIG00")->PAS()->getVForce() << std::endl;
    std::cout << "Range           : " << cscTester->HDVI()->Signal("SIG00")->PAS()->getForceVRange() << std::endl;
    \endcode
    Output:
        <BR>Value set to PAS: 3.0
        <BR>Range           : 6.0
    */
    virtual double getForceVRange() = 0;

    /**
    Execute a baseline calibration and set the interval for this baseline calibration after the test program is loaded.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->setBaselineCa(const CSCHDVIBASELINECALMODE mode, unsigned int interval)
    \param [in] mode The baseline calibration mode
    \arg IMMEDIATLY - perform the calibration now
    \arg EVERY_SOT - perform the calibration at every start-of-test
    \arg INTERVAL - perform the calibration now and then after every interval elapses
    \param [in] interval The calibration interval when the mode is set to INTERVAL
    \arg UNIT seconds
    \par Example
    \code
    // perform a basline calibration once (value of the interval is ignored)
    cscTester->HDVI()->Signal("SIG00")->PAS()->setBaselineCa(IMMEDIATELY, 0);
    // perform a basline calibration now and during every start of test (value of the interval is ignored)
    cscTester->HDVI()->Signal("SIG00")->PAS()->setBaselineCa(EVERY_SOT, 0);
    // perform a basline calibration now and then every hour during start of test
    cscTester->HDVI()->Signal("SIG00")->PAS()->setBaselineCa(INTERVAL, 3600);
    \endcode
    */
    virtual void setBaselineCal(const CSCHDVIBASELINECALMODE mode, unsigned int interval) = 0;

    /**
    Gets the baseline calibration mode and interval.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->PAS()->getBaselineCal(CSCHDVIBASELINECALMODE& mode, unsigned int& interval)
    \param [out] mode returned baseline calibration mode
    \arg IMMEDIATLY - perform the calibration now
    \arg EVERY_SOT - perform the calibration at every start-of-test
    \arg INTERVAL - perform the calibration now and then after every interval elapses
    \param [out] interval returned number of seconds of the interval
    \arg UNIT seconds
    \par Example
    \code
    // get the basline calibratio mode and interval
    CSCHDVIBASELINECALMODE mode;
    unsigned int interval;
    cscTester->HDVI()->Signal("SIG00")->PAS()->getBaselineCa(mode, interval);
    \endcode
    */
    virtual void getBaselineCal(CSCHDVIBASELINECALMODE& mode, unsigned int& interval) = 0;
};

#endif
