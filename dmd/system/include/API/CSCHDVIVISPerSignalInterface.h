//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCHDVIVISPerSignalInterface.h $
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
#ifndef INCLUDE_RTOM_HDVIVISPERSIGNALINTERFACE_H_HEADER_INCLUDED_
#define INCLUDE_RTOM_HDVIVISPERSIGNALINTERFACE_H_HEADER_INCLUDED_

#include <map>
#include <vector>
#include <string>
#include "CscDmdApi.h"
#include "DspWaveform.h"

using namespace CSC::DMD;

/**
 Description:  
 \n The HDVI VIS interface class defines the interfaces allowing users to access the HDVI VIS per signal API's. 
 It is a pure abstract interface class which gets exposed and included in the end
 user's test program to enable access to the HDVI VIS API's.
 \n
*/
class CSCHDVIVISPerSignalInterface
{
public:
    virtual ~CSCHDVIVISPerSignalInterface() {}

    /**
    Sets the mode in which the VIS will operate
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->select(CSCHDVIVISMode mode)
    \return void
    \param [in] mode The mode of the VIS
    \arg HDVI_VIS_REGISTER - Select register mode. In this mode the settings can be changed and waveforms can be loaded. Waveforms cannot be run in this mode.
    \arg HDVI_VIS_MEMORY - Select memory mode. In this mode waveforms loaded into the memory can be run.
    \pre Default Condition: mode = HDVI_VIS_REGISTER
    \par Example
    \code
        CSCHDVIVISMode vis_mode;
        cscTester->HDVI()->Signal("SIG00")->VIS()->select(HDVI_VIS_MEMORY);
        vis_mode = cscTester->HDVI()->Signal("SIG00")->VIS()->getSelectedStatus();
    \endcode
    */
    virtual void select(CSCHDVIVISMode mode) = 0;
    
    /**
    Gets the mode in which the VIS will operate
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getSelectedStatus()
    \return CSCHDVIVISMode - The selected VIS mode
    \arg HDVI_PAS_REGISTER - Register mode is selected. In this mode the settings can be changed and waveforms can be loaded. Waveforms cannot be run in this mode.
    \arg HDVI_PAS_MEMORY - Memory mode is selected. In this mode waveforms loaded into the memory can be run.
    \par Example
    \code
        CSCHDVIVISMode vis_mode;
        cscTester->HDVI()->Signal("SIG00")->VIS()->select(HDVI_VIS_MEMORY);
        vis_mode = cscTester->HDVI()->Signal("SIG00")->VIS()->getSelectedStatus();
    \endcode
    */
    virtual CSCHDVIVISMode getSelectStatus() = 0;
    
    /**
    Sets the force mode
    \n
    \n Note: If IFVM or IFIM mode is set and the signal is turned off, the VClamps are set to 0V.
    \n Once the signal is turned on the default or set VClamp values will be restored.
    \n If the VClamp levels are changed after an IF mode is set while the signal is turned off,
    \n the set VClamp levels will be used instead.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setForceMode(const CSCForceMode forceMode)
    \return void
    \param [in] forceMode The force/measure mode
    \arg VFIM - Select Force Voltage, Measure Current mode
    \arg VFVM - Select Force Voltage, Measure Voltage mode
    \arg IFVM - Select Force Current, Measure Voltage mode
    \arg IFIM - Select Force Current, Measure Current mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setForceMode(VFIM);
        CSCForceMode m_forcemode = cscTester->HDVI()->Signal("SIG00")->VIS()->getForceMode();
        switch ( m_forcemode ) 
        {
            case IFVM:
                std::cout << "Force: current ; Measure: voltage" << std::endl;
                break;
            case VFIM:
                std::cout << "Force: voltage ; Measure: current" << std::endl;
                break;
                case VFVM:
                std::cout << "Force: voltage ; Measure: voltage" << std::endl;
                break;
            case IFIM:
                std::cout << "Force: current ; Measure: current" << std::endl;
                break;
            defauld:
                break;
        }
    \endcode
	Output: 
	    <BR>Force: voltage ; Measure: current
    */
    virtual void setForceMode(const CSC::DMD::CSCForceMode forceMode) = 0;
    
    /**
    Sets the force mode
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getForceMode()
    \return CSCForceMode - The selected force/measure mode
    \arg VFIM - Mode Force Voltage, Measure Current is selected
    \arg VFVM - Mode Force Voltage, Measure Voltage is selected
    \arg IFVM - Mode Force Current, Measure Voltage is selected
    \arg IFIM - Mode Force Current, Measure Current is selected
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setForceMode(VFIM);
        CSCForceMode m_forcemode = cscTester->HDVI()->Signal("SIG00")->VIS()->getForceMode();
        switch ( m_forcemode ) 
        {
            case IFVM:
                std::cout << "Force: current ; Measure: voltage" << std::endl;
                break;
            case VFIM:
                std::cout << "Force: voltage ; Measure: current" << std::endl;
                break;
            case VFVM:
                std::cout << "Force: voltage ; Measure: voltage" << std::endl;
                break;
            case IFIM:
                std::cout << "Force: current ; Measure: current" << std::endl;
                break;
            defauld:
                break;
        }
    \endcode
	Output: 
	    <BR>Force: voltage ; Measure: current
    */
    virtual CSC::DMD::CSCForceMode getForceMode() = 0;
	
    /**
    Gets the available voltage ranges
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getAvailableVRanges(std::vector<double>& availabeVRanges)
    \return void
    \param [out] availabeVRanges - Vector containing doubles representing the availabe voltage ranges
    \arg UNIT Volt
    \par Example
    \code
        vector<double> vranges;
        cscTester->HDVI()->Signal("SIG00")->VIS()->getAvailableVRanges(vranges);
        for ( int i = 0 ; i < vranges.size() ; ++i)
        {
            std::cout << vranges[i] << std::endl;
        }
    \endcode
	Output: 
        <BR>1.8
        <BR>3.6
        <BR>7.0
    */
    virtual void getAvailableVRanges(std::vector<double>& availabeVRanges) = 0;
    
    /**
    Connect the current signal with the specified signal to use for differential measurements
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->connectDiffMeasPair(std::string& theOtherChannel)
    \return void
    \param [in] theOtherChannel The signal name with the channel to pair up with
    \par Example
    \code
        std::string diffmeas_pair;
        
        cscTester->HDVI()->Signal("Sig00")->VIS()->connectDiffMeasPair("Sig01");
        
        diffmeas_pair = cscTester->HDVI()->Signal("Sig00")->VIS()->getDiffMeasPair();
        if(diffmeas_pair == "")
            cout << "No differential pair defined" << endl;
        else
            cout << "This signal is paired up with " << diffmeas_pair << endl;
    
        cscTester->HDVI()->Signal("Sig00")->VIS()->disconnectDiffMeasPair();
        
        diffmeas_pair = cscTester->HDVI()->Signal("Sig00")->VIS()->getDiffMeasPair();
        if(diffmeas_pair == "")
            cout << "No differential pair defined" << endl;
        else
            cout << "This signal is paired up with " << diffmeas_pair << endl;
    \endcode
	Output: 
        <BR>This signal is paired up with Sig01
        <BR>No differential pair defined
    */
    virtual void connectDiffMeasPair(const std::string& theOtherChannel) = 0;
    
    /**
    Disconnect the current signal differential measure pair
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->disconnectDiffMeasPair()
    \return void
    \par Example
    \code
        std::string diffmeas_pair;
        
        cscTester->HDVI()->Signal("Sig00")->VIS()->connectDiffMeasPair("Sig01");
        
        diffmeas_pair = cscTester->HDVI()->Signal("Sig00")->VIS()->getDiffMeasPair();
        if(diffmeas_pair == "")
            cout << "No differential pair defined" << endl;
        else
            cout << "This signal is paired up with " << diffmeas_pair << endl;
    
        cscTester->HDVI()->Signal("Sig00")->VIS()->disconnectDiffMeasPair();
        
        diffmeas_pair = cscTester->HDVI()->Signal("Sig00")->VIS()->getDiffMeasPair();
        if(diffmeas_pair == "")
            cout << "No differential pair defined" << endl;
        else
            cout << "This signal is paired up with " << diffmeas_pair << endl;
    \endcode
	Output: 
        <BR>This signal is paired up with Sig01
        <BR>No differential pair defined
    */
    virtual void disconnectDiffMeasPair() = 0;
    
    /**
    Returns the differential measure paired signal. If none exists, an empty string is returned,
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getDiffMeasPair()
    \return std::string& - The signal name of the differential measure pair
    \par Example
    \code
        std::string diffmeas_pair;
        
        cscTester->HDVI()->Signal("Sig00")->VIS()->connectDiffMeasPair("Sig01");
        
        diffmeas_pair = cscTester->HDVI()->Signal("Sig00")->VIS()->getDiffMeasPair();
        if(diffmeas_pair == "")
            cout << "No differential pair defined" << endl;
        else
            cout << "This signal is paired up with " << diffmeas_pair << endl;
    
        cscTester->HDVI()->Signal("Sig00")->VIS()->disconnectDiffMeasPair();
        
        diffmeas_pair = cscTester->HDVI()->Signal("Sig00")->VIS()->getDiffMeasPair();
        if(diffmeas_pair == "")
            cout << "No differential pair defined" << endl;
        else
            cout << "This signal is paired up with " << diffmeas_pair << endl;
    \endcode
	Output: 
        <BR>This signal is paired up with Sig01
        <BR>No differential pair defined
    */
    virtual std::string& getDiffMeasPair() = 0;
    
    /**
    Gets the available current ranges
    \n
    \n Note: The following current ranges are not valid in force mode IFIM: 0.000015625A, 0.000125A, 0.001A
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getAvailableIRanges(std::vector<double>& availabeIRanges)
    \return void
    \param [out] availabeIRanges - Vector containing doubles representing the availabe current ranges
    \arg UNIT Ampere
    \par Example
    \code
        vector<double> iranges;
        cscTester->HDVI()->Signal("SIG00")->VIS()->getAvailableIRanges(iranges);
        for ( int i = 0 ; i < iranges.size() ; ++i)
        {
            std::cout << iranges.At(i) << std::endl;
        }
    \endcode
	Output: 
        <BR>0.000015625
        <BR>0.000125
        <BR>0.001
        <BR>0.008
        <BR>0.125
        <BR>0.200
    */
    virtual void getAvailableIRanges(std::vector<double>& availabeIRanges) = 0;
    
    /**
    Sets the voltage in the given range.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setVForce(double value, double range)
    \return void
    \param [in] value The voltage value
    \param [in] range The voltage range
    \arg UNIT Volt
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_7V (7.0)
    \arg MIN -7.0V
    \arg MAX 7.0V
    \arg RESOLUTION 244uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_3V6 (3.6)
    \arg MIN -3.6V
    \arg MAX 3.6V
    \arg RESOLUTION 122uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_1V8 (1.8)
    \arg MIN -1.8V
    \arg MAX 1.8V
    \arg RESOLUTION 61uV
    \pre Default Condition: value = 0
    \pre Default Condition: range = 7.0
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVForce(3.0, 7.0);
        std::cout << "VForce value = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVForce() << std::endl;
        std::cout << "VForce range = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getForceVRange() << std::endl;
    \endcode
    Output:
        <BR>VForce value = 3
        <BR>VForce range = 7
    */
    virtual void setVForce(const double value, const double range) = 0;
	
    /**
    Gets the force voltage
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getVForce()
    \return double - The set force voltage value
    \arg UNIT Volt
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVForce(3.0, 7.0);
        std::cout << "VForce value = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVForce() << std::endl;
        std::cout << "VForce range = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getForceVRange() << std::endl;
    \endcode
    Output:
        <BR>VForce value = 3
        <BR>VForce range = 7
    */
    virtual double getVForce(void) = 0;
    
    /**
    Gets the force voltage range
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getForceVRange()
    \return double - The set voltage range
    \arg UNIT Volt
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVForce(3.0, 7.0);
        std::cout << "VForce value = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVForce() << std::endl;
        std::cout << "VForce range = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getForceVRange() << std::endl;
    \endcode
    Output:
        <BR>VForce value = 3
        <BR>VForce range = 7
    */
    virtual double getForceVRange() = 0;
    
    /**
    Sets the current in the given range.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setIForce(double current, double range)
    \return void
    \param [in] current The current value
    \n When ganging channels the current value is the total current for the ganged channels
    \param [in] range The current range
    \n When ganging channels the current range is the current range for the individual channels
    \arg UNIT Ampere
    \arg CONDITION HDVI_VIS_IRANGE_256MA (0.256)
    \arg MIN -0.256A
    \arg MAX 0.256A
    \arg RESOLUTION 16uA
    \arg CONDITION HDVI_VIS_IRANGE_128MA (0.128)
    \arg MIN -0.128A
    \arg MAX 0.128A
    \arg RESOLUTION 4uA
    \arg CONDITION HDVI_VIS_IRANGE_8MA (0.008)
    \arg MIN -0.008A
    \arg MAX 0.008V
    \arg RESOLUTION 244nA
    \pre Default Condition: current = 0
    \pre Default Condition: range = 0.256
    \par Example
    \code
        // single channel
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIForce(0.002, 0.008);
        std::cout << "IForce value = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIForce() << std::endl;
        std::cout << "IForce range = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIRange() << std::endl;
        // 4 channel gang 
        cscTester->HDVI()->Signal("SIG0123")->VIS()->setIForce(1.0, 0.256);
        std::cout << "IForce value = " << cscTester->HDVI()->Signal("SIG0123")->VIS()->getIForce() << std::endl;
        std::cout << "IForce range = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIRange() << std::endl;
    \endcode
    Output:
        <BR>IForce value = 0.002
        <BR>IForce range = 0.008
        <BR>IForce value = 1.000
        <BR>IForce range = 0.256
    */
    virtual void setIForce(const double current, const double range) = 0;
    
    /**
    Gets the force current value 
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getIForce()
    \return double - The set force current value
    \arg UNIT Ampere
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIForce(0.002, 0.008);
        std::cout << "IForce value = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIForce() << std::endl;
        std::cout << "IForce range = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIRange() << std::endl;
    \endcode
    Output:
        <BR>IForce value = 0.002
        <BR>IForce range = 0.008
    */
    virtual double getIForce() = 0;
  
    /**
    Gets the force current range 
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getIRange()
    \return double - The set current range
    \arg UNIT Ampere
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIForce(0.002, 0.008);
        std::cout << "IForce value = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIForce() << std::endl;
        std::cout << "IForce range = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIRange() << std::endl;
    \endcode
    Output:
        <BR>IForce value = 0.002
        <BR>IForce range = 0.008
    */
    virtual double getIRange(void) = 0;

    /**
    Sets the value for the voltage clamp high
    \n
    \n Note: range is independent from the force/mease range
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setVClampHi(double voltage, double range)
    \return void
    \param [in] voltage The value for the voltage clamp high
    \param [in] range The voltage range
    \arg UNIT Volt
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_7V (7.0)
    \arg MIN -7.5V
    \arg MAX 7.5V
    \arg RESOLUTION 244uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_3V6 (3.6)
    \arg MIN -3.75V
    \arg MAX 3.75V
    \arg RESOLUTION 122uV
    \pre Default Condition: voltage = 7.5
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIForce(0.002, 0.008);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVClampHi(3, 4);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVClampLo(-3, 4);
        std::cout << "VClamp Hi = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVClampHi() << std::endl;
        std::cout << "VClamp Lo = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVClampLo() << std::endl;
    \endcode
    Output:
        <BR>VClamp Hi = 3
        <BR>VClamp Lo = -3
    */
    virtual void setVClampHi(const double voltage, const double range) = 0;
    
    /**
    Sets the value for the voltage clamp low
    \n
    \n Note: range is independent from the force/mease range
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setVClampLo(double voltage, double range)
    \return void
    \param [in] voltage The value for the voltage clamp low
    \param [in] range The voltage range
    \arg UNIT Volt
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_7V (7.0)
    \arg MIN -7.5V
    \arg MAX 7.5V
    \arg RESOLUTION 244uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_3V6 (3.6)
    \arg MIN -3.75V
    \arg MAX 3.75V
    \arg RESOLUTION 122uV
    \pre Default Condition: voltage = -7.5
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIForce(0.002, 0.008);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVClampHi(3, 4);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVClampLo(-3, 4);
        std::cout << "VClamp Hi = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVClampHi() << std::endl;
        std::cout << "VClamp Lo = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVClampLo() << std::endl;
    \endcode
    Output:
        <BR>VClamp Hi = 3
        <BR>VClamp Lo = -3
    */
    virtual void setVClampLo(const double voltage, const double range) = 0;
    
    /**
    Gets the value for the voltage clamp high
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getVClampHi()
    \return double - The set high voltage clamp value
    \arg UNIT Volt
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIForce(0.002, 0.008);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVClampHi(3, 4);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVClampLo(-3, 4);
        std::cout << "VClamp Hi = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVClampHi() << std::endl;
        std::cout << "VClamp Lo = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVClampLo() << std::endl;
    \endcode
    Output:
        <BR>VClamp Hi = 3
        <BR>VClamp Lo = -3
    */
    virtual const double getVClampHi() = 0;
    
    /**
    Gets the value for the voltage clamp low
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getVClampLo()
    \return double - The set low voltage clamp value
    \arg UNIT Volt
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIForce(0.002, 0.008);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVClampHi(3, 4);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVClampLo(-3, 4);
        std::cout << "VClamp Hi = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVClampHi() << std::endl;
        std::cout << "VClamp Lo = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getVClampLo() << std::endl;
    \endcode
    Output:
        <BR>VClamp Hi = 3
        <BR>VClamp Lo = -3
    */
    virtual const double getVClampLo() = 0;
    
    /**
    Sets the value for the current clamp source
    \n
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setIClampSrc(double current, double range)
    \return void
    \param [in] current The value for the current clamp source
    \n When ganging channels the value is the current value for the individual channels
    \arg UNIT Ampere
    \arg MIN -0.306A
    \arg MAX 0.306A
    \arg RESOLUTION 31uA
    \param [in] range The current range
    \n Range is fixed at 1.024A. Provide a range value <= 1.024A
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVForce(4, 7);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIClampSrc(0.020, 1.024);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIClampSink(0.020, 1.024);
        std::cout << "IClamp Src  = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIClampSrc() << std::endl;
        std::cout << "IClamp Sink = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIClampSink() << std::endl;
    \endcode
    Output:
        <BR>IClamp Src  = 0.02
        <BR>IClamp Sink = 0.02
    */
    virtual void setIClampSrc(const double current, const double range) = 0;
    
    /**
    Sets the value for the current clamp sink
    \n
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setIClampSink(double current, double range)
    \return void
    \param [in] current The value for the current clamp sink
    \n When ganging channels the value is the current value for the individual channels
    \arg UNIT Ampere
    \arg MIN -0.306A
    \arg MAX 0.306A
    \arg RESOLUTION 31uA
    \param [in] range The current range
    \n Range is fixed at 1.024A. Provide a range value <= 1.024A
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVForce(4, 7);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIClampSrc(0.020, 1.024);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIClampSink(0.020, 1.024);
        std::cout << "IClamp Src  = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIClampSrc() << std::endl;
        std::cout << "IClamp Sink = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIClampSink() << std::endl;
    \endcode
    Output:
        <BR>IClamp Src  = 0.02
        <BR>IClamp Sink = 0.02
    */
    virtual void setIClampSink(const double current, const double range) = 0;
    
    /**
    Gets the value for the current clamp source
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getIClampSrc()
    \return double - The set high current clamp value
    \arg UNIT Ampere
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVForce(4, 7);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIClampSrc(0.020, 1.024);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIClampSink(0.020, 1.024);
        std::cout << "IClamp Src  = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIClampSrc() << std::endl;
        std::cout << "IClamp Sink = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIClampSink() << std::endl;
    \endcode
    Output:
        <BR>IClamp Src  = 0.02
        <BR>IClamp Sink = 0.02
    */
    virtual double getIClampSrc() = 0;
    
    /**
    Gets the value for the current clamp sink
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getIClampSink()
    \return double - The set low current clamp value
    \arg UNIT Ampere
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVForce(4, 7);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIClampSrc(0.020, 1.024);
        cscTester->HDVI()->Signal("SIG00")->VIS()->setIClampSink(0.020, 1.024);
        std::cout << "IClamp Src  = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIClampSrc() << std::endl;
        std::cout << "IClamp Sink = " << cscTester->HDVI()->Signal("SIG00")->VIS()->getIClampSink() << std::endl;
    \endcode
    Output:
        <BR>IClamp Src  = 0.02
        <BR>IClamp Sink = 0.02
    */
    virtual double getIClampSink() = 0;
    
    /**
    Sets the output compensation
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setCompensation(CSCCompensationSetting compensation)
    \return void
    \param [in] compensation The compensation setting
    \arg COMP_VERY_SLOW -
    \arg COMP_SLOW - 
    \arg COMP_NORMAL -
    \arg COMP_FAST - Same as COMP_NORMAL
    \arg COMP_VERY_FAST - 
    \pre Default Condition: slew rate = COMP_NORMAL
    \par Note: COMP_FAST is the same as COMP_NORMAL. If COMP_FAST is set, COMP_NORMAL will be returned.
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setCompensation(COMP_NORMAL);
        CSCCompensationSetting compOption = cscTester->HDVI()->Signal("SIG00")->VIS()->getCompensation();
    \endcode
    */
    virtual void setCompensation(const CSCCompensationSetting compensation) = 0;
    
    /**
    Gets tthe output compensation
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getCompensation()
    \return CSCCompensationSetting -  The set compensation setting
    \arg COMP_VERY_SLOW -
    \arg COMP_SLOW - 
    \arg COMP_NORMAL -
    \arg COMP_VERY_FAST - 
    \par Note: COMP_FAST is the same as COMP_NORMAL. If COMP_FAST is set, COMP_NORMAL will be returned.
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setCompensation(COMP_NORMAL);
        CSCCompensationSetting compOption = cscTester->HDVI()->Signal("SIG00")->VIS()->getCompensation();
    \endcode
    */
    virtual CSCCompensationSetting getCompensation() = 0;
    
    /**
    Sets the voltage slew rate
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setVoltageSlewRate(CSCSlewRateSetting voltageSlewRate)
    \return void
    \param [in] voltageSlewRate The slew rate setting
    \arg SLEW_SLOW - Set the slewrate to slow
    \arg SLEW_NORMAL - Set the slewrate to normal
    \arg SLEW_FAST - Set the slewrate to fast
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVoltageSlewRate(SLEW_NORMAL);
        CSCSlewRateSetting slewOption = cscTester->HDVI()->Signal("SIG00")->VIS()->getVoltageSlewRate();
    \endcode
    */
    virtual void setVoltageSlewRate(const CSCSlewRateSetting voltageSlewRate) = 0;
    
    /**
    Gets the voltage slew rate
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getVoltageSlewrate()
    \return CSCSlewRateSetting - The set slewrate setting
    \arg SLEW_SLOW - The slewrate is set to slow
    \arg SLEW_NORMAL - The slewrate is set to normal
    \arg SLEW_FAST - The slewrate is set to fast
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVoltageSlewRate(SLEW_NORMAL);
        CSCSlewRateSetting slewOption = cscTester->HDVI()->Signal("SIG00")->VIS()->getVoltageSlewRate();
    \endcode
    */
    virtual CSCSlewRateSetting getVoltageSlewRate() = 0;
    
    /** 
    Set the expected high voltage
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setVLimitHi(double hiLimit, double vrange)
    \return void
    \param [in] hiLimit The high limit voltage value
    \param [in] vrange The voltage range
    \arg UNIT Volt
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_7V (7.0)
    \arg MIN -7.0V
    \arg MAX 7.0V
    \arg RESOLUTION 244uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_3V6 (3.6)
    \arg MIN -3.6V
    \arg MAX 3.6V
    \arg RESOLUTION 122uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_1V8 (1.8)
    \arg MIN -1.8V
    \arg MAX 1.8V
    \arg RESOLUTION 61uV
    \pre Default Condition: hiLimit = 7.0
    \pre Default Condition: vrange = 7.0
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVLimitHi(1.0, 3.6);
        double VLimitHi = cscTester->HDVI()->Signal("SIG00")->VIS()->getVLimitHi();
    \endcode
    */
    virtual void setVLimitHi (const double hiLimit, const double vrange) = 0;

    /** 
    Returns the expected high voltage
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getVLimitHi()
    \return void
    \arg UNIT Volt
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVLimitHi(1.0, 3.6);
        double VLimitHi = cscTester->HDVI()->Signal("SIG00")->VIS()->getVLimitHi();
    \endcode
    */
    virtual double getVLimitHi() = 0;

    /** 
    Set the expected low voltage
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setVLimitLo(double loLimit, double vrange)
    \return void
    \param [in] loLimit The low limit voltage value
    \param [in] vrange The voltage range
    \arg UNIT Volt
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_7V (7.0)
    \arg MIN -7.0V
    \arg MAX 7.0V
    \arg RESOLUTION 244uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_3V6 (3.6)
    \arg MIN -3.6V
    \arg MAX 3.6V
    \arg RESOLUTION 122uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_1V8 (1.8)
    \arg MIN -1.8V
    \arg MAX 1.8V
    \arg RESOLUTION 61uV
    \pre Default Condition: loLimit = -7.0
    \pre Default Condition: vrange = 7.0
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVLimitLo(-1.0, 3.6);
        double VLimitLo = cscTester->HDVI()->Signal("SIG00")->VIS()->getVLimitLo();
    \endcode
    */
    virtual void setVLimitLo(const double loLimit, const double vrange) = 0;

    /** 
    Returns the expected low voltage
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getVLimitLo()
    \return void
    \arg UNIT Volt
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setVLimitLo(-1.0, 3.6);
        double VLimitLo = cscTester->HDVI()->Signal("SIG00")->VIS()->getVLimitLo();
    \endcode
    */
    virtual double getVLimitLo() = 0;

    /** 
    Set the expected high current
	\n
    \n Note: The range argument changed both the measurement and the forcing current range.
	\n When the range is changed, the force current value is set again based on the new range.
	\n This could cause a spike on the output.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setILimitHi(double hiLimit, double irange)
    \return void
    \param [in] hiLimit The high limit current value
    \param [in] irange The current range
    \arg UNIT Ampere
    \arg CONDITION HDVI_VIS_IRANGE_256MA (0.256)
    \arg MIN -0.256A
    \arg MAX 0.256A
    \arg RESOLUTION 16uA
    \arg CONDITION HDVI_VIS_IRANGE_128MA (0.128)
    \arg MIN -0.128A
    \arg MAX 0.128A
    \arg RESOLUTION 4uA
    \arg CONDITION HDVI_VIS_IRANGE_8MA (0.008)
    \arg MIN -0.008A
    \arg MAX 0.008V
    \arg RESOLUTION 244nA
    \arg CONDITION HDVI_VIS_IRANGE_1MA (0.001)
    \arg MIN -0.001A
    \arg MAX 0.001A
    \arg RESOLUTION 31nA
    \arg CONDITION HDVI_VIS_IRANGE_125UA (0.000125)
    \arg MIN -0.000125A
    \arg MAX 0.000125A
    \arg RESOLUTION 4nA
    \arg CONDITION HDVI_VIS_IRANGE_15UA (0.000015625)
    \arg MIN -0.000015625A
    \arg MAX 0.000015625A
    \arg RESOLUTION 477pA
    \pre Default Condition: hiLimit = 0.256
    \pre Default Condition: irange = 0.256
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setILimitHi(0.001, 0.008);
        double ILimitHi = cscTester->HDVI()->Signal("SIG00")->VIS()->getILimitHi();
    \endcode
    */
    virtual void setILimitHi(const double hiLimit, const double irange) = 0;
    
    /** 
    Returns the expected high current
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getILimitHi()
    \return void
    \arg UNIT Ampere
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setILimitHi(0.001, 0.008);
        double ILimitHi = cscTester->HDVI()->Signal("SIG00")->VIS()->getILimitHi();
    \endcode
    */
    virtual double getILimitHi() = 0;

    /**
    Set the expected low current
	\n
    \n Note: The range argument changed both the measurement and the forcing current range.
	\n When the range is changed, the force current value is set again based on the new range.
	\n This could cause a spike on the output.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setILimitLo(double loLimit, double irange)
    \return void
    \param [in] loLimit The low limit current value
    \param [in] irange The current range
    \arg UNIT Ampere
    \arg CONDITION HDVI_VIS_IRANGE_256MA (0.256)
    \arg MIN -0.256A
    \arg MAX 0.256A
    \arg RESOLUTION 16uA
    \arg CONDITION HDVI_VIS_IRANGE_128MA (0.128)
    \arg MIN -0.128A
    \arg MAX 0.128A
    \arg RESOLUTION 4uA
    \arg CONDITION HDVI_VIS_IRANGE_8MA (0.008)
    \arg MIN -0.008A
    \arg MAX 0.008V
    \arg RESOLUTION 244nA
    \arg CONDITION HDVI_VIS_IRANGE_1MA (0.001)
    \arg MIN -0.001A
    \arg MAX 0.001A
    \arg RESOLUTION 31nA
    \arg CONDITION HDVI_VIS_IRANGE_125UA (0.000125)
    \arg MIN -0.000125A
    \arg MAX 0.000125A
    \arg RESOLUTION 4nA
    \arg CONDITION HDVI_VIS_IRANGE_15UA (0.000015625)
    \arg MIN -0.000015625A
    \arg MAX 0.000015625A
    \arg RESOLUTION 477pA
    \pre Default Condition: loLimit = -0.256
    \pre Default Condition: irange = 0.256
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setILimitLo(-0.001, 0.008);
        double ILimitLo = cscTester->HDVI()->Signal("SIG00")->VIS()->getILimitLo();
    \endcode
    */
    virtual void setILimitLo(const double loLimit, const double irange) = 0;

    /** 
    Returns the expected low current
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getILimitLo()
    \return void
    \arg UNIT Ampere
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setILimitLo(-0.001, 0.008);
        double ILimitLo = cscTester->HDVI()->Signal("SIG00")->VIS()->getILimitLo();
    \endcode
    */
    virtual double getILimitLo() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS   
    /**
      Gets the real time alarm status from the hardware
      \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getRealtimeAlarmStatus()
      \return An OR'ed value of the real time alarms
      \par Example
      \code
          unsigned int alarmStatus;
          alarmStatus = cscTester->HDVI()->Signal("SIG00")->VIS()->getRealtimeAlarmStatus();
          if (alarmStatus != HDVI_NONE )
          {
              if(alarmStatus & HDVI_KELVIN)
                  cout << "The real time Kelvin alarm is active!" << endl;
              if(alarmStatus & HDVI_VOLTAGE)
                  cout << "The real time Over Voltage alarm is active!" << endl;
              if(alarmStatus & HDVI_CURRENT)
                  cout << "The real time Over Current alarm is active!" << endl;
              if(alarmStatus & HDVI_TEMPERATURE)
                  cout << "The real time Over Temperature alarm is active!" << endl;
          }
      \endcode
    */
    virtual unsigned int getRealtimeAlarmStatus() = 0;
    
    /**
      Gets the latched alarm status from the hardware
      \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getLatchedAlarmStatus()
      \return An OR'ed value of the latched alarms
      \par Example
      \code
          unsigned int alarmStatus;
          alarmStatus = cscTester->HDVI()->Signal("SIG00")->VIS()->getLatchedAlarmStatus();
          if (alarmStatus != HDVI_NONE )
          {
              if(alarmStatus & HDVI_KELVIN)
                  cout << "The latched Kelvin alarm is active!" << endl;
              if(alarmStatus & HDVI_VOLTAGE)
                  cout << "The latched Over Voltage alarm is active!" << endl;
              if(alarmStatus & HDVI_CURRENT)
                  cout << "The latched Over Current alarm is active!" << endl;
              if(alarmStatus & HDVI_TEMPERATURE)
                  cout << "The latched Over Temperature alarm is active!" << endl;
          }
      \endcode
    */
    virtual unsigned int getLatchedAlarmStatus() = 0;
    
    /**
    Resets all specified alarm(s)
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->resetAlarm(unsigned int toBeReset)
    \return void
    \param [in] toBeReset The alarm that needs to be reset
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->resetAlarm(HDVI_ALARM_ALL);
    \endcode
    */
    virtual void resetAlarm(const unsigned int toBeReset) = 0;
#endif

    /**
    Triggers a measurement which is captured into capture memory and is also returned.
    This function will not return untill the measurement is finished.
    \n
    \n Note: when taking a measurement the measure value is returned, but also stored in the buffer memory of the VIS signal.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->measure()
    \return double - The measured value on the first channel
    \arg UNIT Volt   - when forcemode is set to VFVM or IFVM
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_7V (7.0)
    \arg RESOLUTION 305uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_3V6 (3.6)
    \arg RESOLUTION 153uV
    \arg CONDITION HDVI_VIS_VFORCE_RANGE_1V8 (1.8)
    \arg RESOLUTION 76uV
    \arg UNIT Ampere - when forcemode is set to IFVM or IFIM
    \arg CONDITION HDVI_VIS_IRANGE_256MA (0.256)
    \arg RESOLUTION 20uA
    \arg CONDITION HDVI_VIS_IRANGE_128MA (0.128)
    \arg RESOLUTION 5uA
    \arg CONDITION HDVI_VIS_IRANGE_8MA (0.008)
    \arg RESOLUTION 305nA
    \arg CONDITION HDVI_VIS_IRANGE_1MA (0.001)
    \arg RESOLUTION 38nA
    \arg CONDITION HDVI_VIS_IRANGE_125UA (0.000125)
    \arg RESOLUTION 5nA
    \arg CONDITION HDVI_VIS_IRANGE_15UA (0.000015625)
    \arg RESOLUTION 596pA
    \par Example
    \code
        double result = cscTester->HDVI()->Signal("SIG00")->VIS()->measure();
    \endcode   
    */
    virtual double measure() = 0;
    
    /**
    Gets the number of captured samples
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getCapturedSampleCount()
    \return unsigned int - The number of captured samples in memory
    \par Example
    \code
        unsigned int nrOfSamplesTaken = cscTester->HDVI()->Signal("SIG00")->VIS()->getCapturedSampleCount();
    \endcode   
    */
    virtual unsigned int getCapturedSampleCount() = 0;
    
    /**
    Sets the average count taken for each sample
    The value needs to be a power of two, for example: 1, 2, 4, 8, 16, 32, ..  up to 2^32 
    If the given number is not a power of two, the value will be rounded up to the nearest power of two.
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setSampleAverageCount()
    \return void
    \param [in] numberOfSamples The number of samples to be taken per averaged result
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setSampleAverageCount(1024);
        cout << "Average count per sample: " << cscTester->HDVI()->Signal("SIG00")->VIS()->getSampleAverageCount() << endl;
    \endcode   
    Output:
        <BR>Average count per sample: 1024   
    */
    virtual void setSampleAverageCount(const unsigned int numberOfSamples) = 0;
    
    /**
    Gets the average count taken for each sample
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getSampleAverageCount()
    \return unsigned int - The set number of avarage samples.
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setSampleAverageCount(1024);
        cout << "Average count per sample: " << cscTester->HDVI()->Signal("SIG00")->VIS()->getSampleAverageCount() << endl;
    \endcode   
    Output:
        <BR>Average count per sample: 1024
    */
    virtual unsigned int getSampleAverageCount() = 0;
    
    /**
    Get the captured data stored in the software after acquire is called
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getCapturedDataBySite(unsigned int siteNum, std::vector<double>& measuredvalues)
    \return void
    \param [in] siteNum The site number
    \param [in] measuredvalues Vector in which the results are placed. Vector will be cleared before adding new results.
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->measure();
        cscTester->HDVI()->Signal("SIG00")->acquire();
        
        std::vector<double> results;
        cscTester->HDVI()->Signal("SIG00")->VIS()->getCapturedDataBySite(0, results);
        for(int i = 0; i < results.size(); ++i)
        {
            std::cout << results[i] << std::endl;
        }
    \endcode   
    */
    virtual void getCapturedDataBySite(const unsigned int siteNum, std::vector<double>& measuredvalues) = 0;

    /**
    Get the captured data stored in the software after acquire is called
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getCapturedDataBySite( unsigned int siteNum, DspWaveform& waveform)
    \return void
    \param [in] siteNum The site number
    \param [in] waveform DSPWaveform in which the results are placed. The waveform will be cleared of any existing data.
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->measure();
        cscTester->HDVI()->Signal("SIG00")->acquire();
        
        DspWaveform waveform;
        cscTester->HDVI()->Signal("SIG00")->VIS()->getCapturedDataBySite(0, waveform);
    \endcode   
    */
    virtual void getCapturedDataBySite(const unsigned int siteNum, DspWaveform& waveform) = 0;
    
        /**
    Load a waveform
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->loadWaveform(string& waveformName, DspWaveform waveform)
    \return void
    \param [in] waveformName The name of the waveform
    \param [in] waveform The DspWaveform
    \par Example
    \code
        DspWaveform myWaveform;
        // Fill the waveform with some data
        cscTester->HDVI()->Signal("SIG00")->VIS()->loadWaveform("MyWaveform", myWaveform);
    \endcode
    */
    virtual void loadWaveform(const std::string& waveformName, const DspWaveform waveform) = 0;
    
    /**
    Load a waveform
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->loadWaveform(string& waveformName, string fileName)
    \return void
    \param [in] waveformName The name of the waveform
    \param [in] fileName The file name of the file contaning the Dsp waveform
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->loadWaveform("MyWaveform", "WF_FileName");
    \endcode
    */
    virtual void loadWaveform(const std::string& waveformName, const std::string fileName) = 0;
    
    /**
    Unload a waveform
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->unloadWaveform(string& waveformName)
    \return void
    \param [in] waveformName The name of the waveform to unload
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->unloadWaveform();
    \endcode
    */
    virtual void unloadWaveform(const std::string& waveformName) = 0;
    
    /**
    Unload all waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->unloadAllWaveforms()
    \return void
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->unloadAllWaveforms();
    \endcode
    */
    virtual void unloadAllWaveforms() = 0;
    
    /**
    Gets a vector with all the loaded waveforms, adresses and sizes
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getLoadedWaveforms(vector<string>& waveformNames, vector<unsigned int>& addresses, vector<unsigned int>& sizes)
    \return void
    \param [out] waveformNames Vector with the waveform names
    \param [out] addresses Vector with the waveform start addresses
    \param [out] sizes Vector with the waveform sizes
    \par Example
    \code
        vector<string> wfNames;
        vector<unsigned int> wfAddresses, wfSizes;
    
        cscTester->HDVI()->Signal("SIG00")->VIS()->getLoadedWaveforms(wfNames, wfAddresses, wfSizes);
    \endcode
    */
    virtual void getLoadedWaveforms(std::vector<std::string>& waveformNames, std::vector<unsigned int>& addresses, std::vector<unsigned int>& sizes) = 0;

    /**
    Manual trigger to start a waveform
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->trigger(CSCHDVIRunDirection runDirection)
    \return void
    \param [in] runDirection The direction in which the wave memory pointer should go.
    \arg INCREMENT - Sets the ouput to the value of the next sample
    \arg DECREMENT - Sets the ouput to the value of the previous sample
    \pre Only available in HDVI_VIS_MEMORY mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->trigger(INCREMENT);
    \endcode   
    */
    virtual void trigger(const CSCHDVIRunDirection runDirection) = 0;
    
    /**
    Sets the loop mode
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setLoopMode(const bool loopEnable)
    \return void
    \param [in] loopEnable Boolean to enable or disable the loop mode.
    \arg true - Enable loop mode
    \arg false - Disable loop mode
    \pre Only available in HDVI_VIS_REGISTER mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->setLoopMode(true);
    \endcode   
    */
    virtual void setLoopMode(const bool loopEnable) = 0;
    
    /**
    Gets the loop mode
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getLoopMode()
    \return bool - Enable status of the loop mode
    \arg true - Loop mode is enabled.
    \arg false - loop mode is disabled
    \par Example
    \code
        bool loopmode = cscTester->HDVI()->Signal("SIG00")->VIS()->getLoopMode();
    \endcode   
    */
    virtual bool getLoopMode() = 0;
    
    /**
    Sets the start address for sourcing waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setRunParameters(const unsigned int startAddress, const unsigned int stopAddress)
    \return void
    \param [in] startAddress The start address
    \arg MIN - 0
    \arg MAX - HDVI_VIS_WF_SAMPLES_MAX - 1 (4095)
    \param [in] stopAddress The stop address
    \arg MIN - 0
    \arg MAX - HDVI_VIS_WF_SAMPLES_MAX - 1 (4095)
    \pre Only available in HDVI_VIS_REGISTER mode
    \par Example
    \code
        unsigned int startAddress = 0x0;
        unsigned int stopAddress = 0x100;
        cscTester->HDVI()->Signal("SIG00")->VIS()->setRunParameters(startAddress, stopAddress);
        std::cout << std::hex << "Start address : 0x" << cscTester->HDVI()->Signal("SIG00")->VIS()->getStartAddress() << std::endl;
        std::cout << std::hex << "Stop address  : 0x" << cscTester->HDVI()->Signal("SIG00")->VIS()->getStopAddress() << std::endl;
    \endcode
    Output:
        <BR>Start address : 0x0
        <BR>Stop address  : 0x100
    */
    virtual void setRunParameters(const unsigned int startAddress, const unsigned int stopAddress) = 0;

    /**
    Sets the start address for sourcing waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setRunParameters(const string& waveformName)
    \return void
    \param [in] waveformName The name of a loaded waveform
    \pre Only available in HDVI_VIS_REGISTER mode
    \par Example
    \code
        cscTester->HDVI()->Signal("SIG00")->VIS()->loadWaveform("aWaveform", "aWafeFormFilename");
        cscTester->HDVI()->Signal("SIG00")->VIS()->setRunParameters("aWaveform");
        std::cout << std::hex << "Start address : 0x" << cscTester->HDVI()->Signal("SIG00")->VIS()->getStartAddress() << std::endl;
        std::cout << std::hex << "Stop address  : 0x" << cscTester->HDVI()->Signal("SIG00")->VIS()->getStopAddress() << std::endl;
    \endcode
    Output:
        <BR>Start address : 0x0
        <BR>Stop address  : 0x100
    */
    virtual void setRunParameters(const std::string& waveformName) = 0;

    /**
    Gets the start address for sourcing waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getStartAddress()
    \return unsigned int
    \par Example
    \code
        unsigned int startAddress = 0x0;
        unsigned int stopAddress = 0x100;
        cscTester->HDVI()->Signal("SIG00")->VIS()->setRunParameters(startAddress, stopAddress);
        std::cout << std::hex << "Start address : 0x" << cscTester->HDVI()->Signal("SIG00")->VIS()->getStartAddress() << std::endl;
        std::cout << std::hex << "Stop address  : 0x" << cscTester->HDVI()->Signal("SIG00")->VIS()->getStopAddress() << std::endl;
    \endcode   
    Output:
        <BR>Start address : 0x0
        <BR>Stop address  : 0x100
    */
    virtual unsigned int getStartAddress() = 0;
    
    /**
    Gets the stop address for sourcing waveforms
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->getStopAddress()
    \return unsigned int
    \par Example
    \code
        unsigned int startAddress = 0x0;
        unsigned int stopAddress = 0x100;
        cscTester->HDVI()->Signal("SIG00")->VIS()->setRunParameters(startAddress, stopAddress);
        std::cout << std::hex << "Start address : 0x" << cscTester->HDVI()->Signal("SIG00")->VIS()->getStartAddress() << std::endl;
        std::cout << std::hex << "Stop address  : 0x" << cscTester->HDVI()->Signal("SIG00")->VIS()->getStopAddress() << std::endl;
    \endcode   
    Output:
        <BR>Start address : 0x0
        <BR>Stop address  : 0x100
    */
    virtual unsigned int getStopAddress() = 0;
    
    /**
    Checks if the hardware is busy with sourcing or measuring
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->isBusy()
    \return bool
    \par Example
    \code
        while (cscTester->HDVI()->Signal("SIG00")->VIS()->isBusy())
            usleep(100);
    \endcode   
    */
    virtual bool isBusy() = 0;
    
    /**
    Sets the accuracy mode of the VIS output
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setAccuracyMode()
    \param [in] mode The accuracy mode
    \arg HDVI_ACCURACY_HIGH - Select the high accuray mode. Force voltage will be more accurate, time to set the value = ~50us
    \arg HDVI_ACCURACY_LOW - Select the low accuray mode. Force voltage will be less accurate, time to set the value = ~2us
    \return void
    \pre Only available in force voltage mode (VFIM or VFVF)
    \par Example
    \code
        CSCHDVIAccuracyMode m_AccuracyMode;
        cscTester->HDVI()->Signal("SIG00")->VIS()->setAccuracyMode(HDVI_ACCURACY_HIGH);
        m_AccuracyMode = cscTester->HDVI()->Signal("SIG00")->VIS()->getAccuracyMode();
        if(m_AccuracyMode == HDVI_ACCURACY_HIGH)
        {
            std::cout << "HDVI VIS channel is operating in HIGH accuracy mode" << std::endl;
        }
        if(m_AccuracyMode == HDVI_ACCURACY_LOW)
        {
            std::cout << "HDVI VIS channel is operating in LOW accuracy mode" << std::endl;
        }
    \endcode   
    Output:
        <BR>HDVI VIS channel is operating in HIGH accuracy mode
    */
    virtual void setAccuracyMode(const CSCHDVIAccuracyMode mode) = 0;
    
    /**
    Sets the accuracy mode of the VIS output
    \par Synopsis cscTester->HDVI()->Signal(const std::string)->VIS()->setAccuracyMode()
    \return CSCHDVIAccuracyMode - The set accuracy mode.
    \arg HDVI_ACCURACY_HIGH - The high accuray mode is selected.
    \arg HDVI_ACCURACY_LOW - The low accuray mode is selected.
    \par Example
    \code
        CSCHDVIAccuracyMode m_AccuracyMode;
        cscTester->HDVI()->Signal("SIG00")->VIS()->setAccuracyMode(HDVI_ACCURACY_HIGH);
        m_AccuracyMode = cscTester->HDVI()->Signal("SIG00")->VIS()->getAccuracyMode();
        if(m_AccuracyMode == HDVI_ACCURACY_HIGH)
        {
            std::cout << "HDVI VIS channel is operating in HIGH accuracy mode" << std::endl;
        }
        if(m_AccuracyMode == HDVI_ACCURACY_LOW)
        {
            std::cout << "HDVI VIS channel is operating in LOW accuracy mode" << std::endl;
        }
    \endcode   
    Output:
        <BR>HDVI VIS channel is operating in HIGH accuracy mode
    */
    virtual CSCHDVIAccuracyMode getAccuracyMode() = 0;
    

};

#endif 
