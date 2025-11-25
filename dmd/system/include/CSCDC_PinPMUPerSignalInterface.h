
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCDC_PinPMUPerSignalInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          July, 18, 2003
//
//   Author:        Hanna Cai
//
//   Description:   CSCPinPMUPerSignalInterface class exposes the user API to
//                  the per signal PinPMU API's.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//	 07/18/2003		1.0		Hanna Cai		Created
//   10/13/03 KS CR13785- Moved disable/enableComparator, disable/enableVClamp
//               to DCLevels.
//   10/16/03 KS CR13762- Add Error Exception
//   10/22/03 KS CR14796- Moved some API's to PinPMU() from DCLevels()
//   11/04/03 KS CR14846 Changed after PinPMU pass/fail data readback re-design.
//
//=============================================================================

#ifndef __CSCPINPMUPERSIGNALINTERFACE_H__
#define __CSCPINPMUPERSIGNALINTERFACE_H__

#include <string>
#include <vector>
#include "CscDmdApi.h"

/**
 CSCPinPMUPerSignalInterface is the abstract class with which the user can 
 access the PinPMU information represented in the test program.
 This class documents the contract between the user and the system for
  PinPMU access.
 */
class CSCPinPMUPerSignalInterface{
public:
    virtual ~CSCPinPMUPerSignalInterface() {}
  
  /**
    Makes all necessary settings to place PinPMU circuitry in one of the following modes:
    \n "Force current, measure voltage", 
    \n "Force Voltage, Measure Current", 
    \n "Force Voltage, Measure Voltage",
    \n "Force Current, Measure Current",
    \n "Force Resistive load, Measure Voltage", 
    \n "Force Resistive load, Measure Current". 
    \n Changing the mode in this way affects the settings of force value, clamp value, and threshold value.
    Therefore, this API call must be placed at the beginning of the code section that performs PinPMU testing. 
    \par synopsis cscTester->PinPMU()->Signal()->setForceMode(const enum CSCForceMode mode)
    \param [in] mode - Enum:
    \arg IFVM - set PinPMU test to "Force current, Measure voltage" mode
    \arg VFIM - set PinPMU test to "Force voltage, Measure current" mode
    \arg IFIM - set PinPMU test to "Force Current, Measure current" mode
    \arg VFVM - set PinPMU test to "Force Voltage, Measure voltage" mode
    \arg RFIM - set PinPMU test to "Force Resistive load, Measure current" mode
    \arg RFVM - set PinPMU test to "Force Resistive load, Measure voltage" mode  
    \return void 
    \par Example: IFVM Mode
    \code
    // setup for negative contact test using IFVM
    ** cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);			
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVClampHi(1.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVClampLo(-1.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->enableVClamp();

    // connect and turn on PinPMU
    cscTester->PinPMU()->Signal("allnopower")->connect();						
    cscTester->PinPMU()->Signal("allnopower")->turnOn();				
    // delay for current soak time
    cscUtil->wait(1.0 MS);
        
    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);
    \endcode
    \par Example: VFIM Mode
    \code
    // setup for a VFIM test
    ** cscTester->PinPMU()->Signal("allnopower")->setForceMode(VFIM);
    cscTester->PinPMU()->Signal("allnopower")->setVForce(4.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setILimitHi(1.5e-3, DPIN96_IRANGE_2MA);
    cscTester->PinPMU()->Signal("allnopower")->setILimitLo(-1.5e-3, DPIN96_IRANGE_2MA);

    // connect and turn on PinPMU
    cscTester->PinPMU()->Signal("allnopower")->connect();			
    cscTester->PinPMU()->Signal("allnopower")->turnOn();			
    // delay for current soak time
    cscUtil->wait(1.0 MS);
        
    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);
    \endcode
    \see getForceMode();
    */
    virtual void setForceMode(const CSC::DMD::CSCForceMode mode)  = 0;

    /**
    Reads back the current PinPMU test force mode setup for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used. 
    PinPMU force mode is set using API setForceMode().
    \par Synopsis cscTester->PinPMU()->Signal()->getForceMode()
    \return CSCForceMode - Enum:
    \arg IFVM - PinPMU circuitry is in "Force current, measure voltage" mode. 
    \arg VFIM - PinPMU circuitry is in "Force voltage, measure current" mode.
    \arg IFIM - PinPMU circuitry is in "Force current, measure current" mode
    \arg VFVM - PinPMU circuitry is in "Force voltage, measure voltage" mode
    \arg RFIM - PinPMU circuitry is on "Force resistive load, measure current" mode
    \arg RFVM - PinPMU circuitry is on "Force resistive load, measure voltage" mode 
    \par Example 
    \code
    CSCForceMode frMode = cscTester->PinPMU()->Signal("mySig")->getForceMode(); 
    \endcode
    \see setForceMode();
    */
    virtual CSC::DMD::CSCForceMode getForceMode()  = 0;

    /**
    Reads back the PinPMU current range value from hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used. 
    \par synopsis cscTester->PinPMU()->Signal()->getIRange()
    \return double - the programmed current range
    \arg Unit amp 
    \pre setILimitHi() or setILimitLo() must be called before getIRange() in order to initialize the range 
    \par Example 
    \code
    double currentRng = cscTester->PinPMU()->Signal("AllPins")->getIRange(); 
    \endcode
    */ 
    virtual double getIRange()  = 0;

    /**
    Reads back the PinPMU voltage limit range value from the hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used.  
    \par Synopsis cscTester->PinPMU()->Signal()->getLimitVRange()
    \return double - the programmed voltage limit range
    \arg UNIT volt
    \pre setVLimitHi() or setVLimitLo() must be called before getLimitVRange() in order to initialize the range 
    \par Example 
    \code
    double limitVRng = cscTester->PinPMU()->Signal("AllPins")->getLimitVRange(); 
    \endcode
    */
    virtual double getLimitVRange()  = 0;
                    
    /**
    Writes to the hardware the specified value of the PinPMU comparator high voltage limit for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be set. 
    \par Synopsis cscTester->PinPMU()->Signal()->setVLimitHi(const double highLimit, const double range)
    \param [in] highLimit - the comparator high voltage limit to set  
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param [in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +7.0v
    \arg CONDITION DPIN96_VRANGE_16V (16.0)
    \arg MIN -2.0v
    \arg MAX +14.0v
    \return void 
    \pre  Default Conditions: comparator high voltage limit value is set to 0.0v at SOT
    \par Example 
    \code
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    ** cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);			
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    ...
    \endcode
    */
    virtual void setVLimitHi(const double highLimit, const double range) = 0;

    /** 
    Writes to the hardware the specified value of the PinPMU comparator low voltage limit for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be set.
    \par Synopsis cscTester->PinPMU()->Signal()->setVLimitHi(const double lowLimit, const double range)
    \param [in] lowLimit - the comparator low voltage limit to set  
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param [in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +7.0v
    \arg CONDITION DPIN96_VRANGE_16V (16.0)
    \arg MIN -2.0v
    \arg MAX +14.0v
    \return void 
    \pre  Default Conditions: comparator low voltage limit value is set to 0.0v at SOT
    \par Example 
    \code
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);			
    ** cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    ...
    \endcode
    */
    virtual void setVLimitLo(const double lowLimit, const double range)  = 0;

    /**
    Reads back the PinPMU comparator high voltage limit value from the hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used.  
    \par Synopsis cscTester->PinPMU()->Signal()->getVLimitHi()
    \return double -  the programmed comparator high voltage limit value 
    \arg UNIT volt
    \par Example
    \code
    double vLimitHi = cscTester->PinPMU()->Signal("AllPins")->getVLimitHi(); 
    \endcode
    \see setVLimitHi();
    */
    virtual double getVLimitHi() = 0;

    /**
    Reads back the PinPMU comparator low voltage limit value from the hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used.  
    \par Synopsis cscTester->PinPMU()->Signal()->getVLimitLo()
    \return double -  the programmed comparator low voltage limit value 
    \arg UNIT volt
    \par Example 
    \code
    double vLimitLo = cscTester->PinPMU()->Signal("AllPins")->getVLimitLo();
    \endcode
    \see setVLimitLo();
    */  
    virtual double getVLimitLo() = 0;

    /**
    Writes to the hardware the specified value of the PinPMU comparator high current limit for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be set. 
    \par Synopsis cscTester->PinPMU()->Signal()->setILimitHi(const double highLimit, const double range)
    \param[in] highLimit - the comparator  high current limit to set
    \arg UNIT amp
    \arg CONDITION - must be within the specified range
    \param [in] range - current range to use
    \arg UNIT amp
    \arg CONDITION DPIN96_IRANGE_2UA (2.0e-6)
    \arg MIN -2.0e-6
    \arg MAX +2.0e-6
    \arg CONDITION DPIN96_IRANGE_8UA (8.0e-6)
    \arg MIN -8.0e-6
    \arg MAX +8.0e-6
    \arg CONDITION DPIN96_IRANGE_32UA (32.0e-6)
    \arg MIN -32.0e-6
    \arg MAX +32.0e-6
    \arg CONDITION DPIN96_IRANGE_128UA (128.0e-6)
    \arg MIN -128.0e-6
    \arg MAX +128.0e-6
    \arg CONDITION DPIN96_IRANGE_512UA (512.0e-6)
    \arg MIN -512.0e-6
    \arg MAX +512.0e-6
    \arg CONDITION DPIN96_IRANGE_2MA (2.0e-3)
    \arg MIN -2.0e-3
    \arg MAX +2.0e-3
    \arg CONDITION DPIN96_IRANGE_8MA (8.0e-3)
    \arg MIN -8.0e-3
    \arg MAX +8.0e-3
    \arg CONDITION DPIN96_IRANGE_32MA (32.0e-3)
    \arg MIN -32.0e-3
    \arg MAX +32.0e-3
    \return void 
    \pre  Default Conditions: comparator high current limit value is set to 0.0v at SOT
    \par Example
    \code
    // setup for a VFIM test
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(VFIM);
    cscTester->PinPMU()->Signal("allnopower")->setVForce(4.0, DPIN96_VRANGE_8V);
    ** cscTester->PinPMU()->Signal("allnopower")->setILimitHi(1.5e-3, DPIN96_IRANGE_2MA);
    cscTester->PinPMU()->Signal("allnopower")->setILimitLo(-1.5e-3, DPIN96_IRANGE_2MA);
    \endcode
    */
    virtual void setILimitHi(const double highLimit, const double range) = 0;
   
    /**
    Writes to the hardware the specified value of the PinPMU comparator low current limit for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be set.
    \par Synopsis cscTester->PinPMU()->Signal()->setILimitLo(const double lowLimit, const double range)
    \param[in] lowLimit - the comparator  low current limit to set
    \arg UNIT amp
    \arg CONDITION - must be within the specified range
    \param [in] range - current range to use
    \arg UNIT amp
    \arg CONDITION DPIN96_IRANGE_2UA (2.0e-6)
    \arg MIN -2.0e-6
    \arg MAX +2.0e-6
    \arg CONDITION DPIN96_IRANGE_8UA (8.0e-6)
    \arg MIN -8.0e-6
    \arg MAX +8.0e-6
    \arg CONDITION DPIN96_IRANGE_32UA (32.0e-6)
    \arg MIN -32.0e-6
    \arg MAX +32.0e-6
    \arg CONDITION DPIN96_IRANGE_128UA (128.0e-6)
    \arg MIN -128.0e-6
    \arg MAX +128.0e-6
    \arg CONDITION DPIN96_IRANGE_512UA (512.0e-6)
    \arg MIN -512.0e-6
    \arg MAX +512.0e-6
    \arg CONDITION DPIN96_IRANGE_2MA (2.0e-3)
    \arg MIN -2.0e-3
    \arg MAX +2.0e-3
    \arg CONDITION DPIN96_IRANGE_8MA (8.0e-3)
    \arg MIN -8.0e-3
    \arg MAX +8.0e-3
    \arg CONDITION DPIN96_IRANGE_32MA (32.0e-3)
    \arg MIN -32.0e-3
    \arg MAX +32.0e-3
    \arg UNIT amp
    \return void 
    \pre  Default Conditions: comparator low current limit value is set to 0.0v at SOT
    \par Example
    \code
    // setup for a VFIM test
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(VFIM);
    cscTester->PinPMU()->Signal("allnopower")->setVForce(4.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setILimitHi(1.5e-3, DPIN96_IRANGE_2MA);
    ** cscTester->PinPMU()->Signal("allnopower")->setILimitLo(-1.5e-3, DPIN96_IRANGE_2MA);
    \endcode
    */ 
    virtual void setILimitLo(const double lowLimit, const double range) = 0;

    /**
    Reads back the PinPMU comparator high current limit value from the hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used.  
    \par Synopsis cscTester->PinPMU()->Signal()->getILimitHi()
    \return double - the programmed comparator high current limit value 
    \arg UNIT amp
    \par Example 
    \code
    double hiLimit = cscTester->PinPMU()->Signal("mySignal")->getILimitHi();
    \endcode
    \see setILImitHi() 
    */ 
    virtual double getILimitHi() = 0;

    /**
    Reads back the PinPMU comparator low current limit value from the hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used.  
    \par Synopsis cscTester->PinPMU()->Signal()->getILimitLo()
    \return double - the programmed comparator low current limit value 
    \arg UNIT amp 
    \par Example 
    \code
    double lowLimit = cscTester->PinPMU()->Signal("mySignal")->getILimitLo();
    \endcode
    \see setILimitLo();
    */    
    virtual double getILimitLo() = 0;

    /**
    Connect the PinPMU circuitry to the DUT for the specified signal or signal group 
    in order to enable a PinPMU Go-NoGo test. The Pass/Fail functional path is disconnected and replaced by 
    the path to the PinPMU comparators. If a signal group is specified, all member signals in the group will be connected. 
    \par Synopsis cscTester->PinPMU()->Signal()->connect()
    \return void
    \par Example 
    \code
    // setup the test
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    
    ...

    // connect and turn on PinPMU
    ** cscTester->PinPMU()->Signal("allnopower")->connect();						
    cscTester->PinPMU()->Signal("allnopower")->turnOn();				

    // delay for current soak time
    cscUtil->wait(1.0 MS);

    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);
    \endcode
    \see 
    disconnect();
    \n connectByPattern();
     */ 
    virtual void connect()  = 0;

    /**
    Disconnects the PinPMU circuitry from the DUT and establishes a connection to the functional path for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be disconnected. 
    \par Synopsis cscTester->PinPMU()->Signal()->disconnect()
    \return void
    \par Example 
    \code
    cscTester->PinPMU()->Signal("mySignal")->disconnect();
    \endcode
    \see connect();
    \ nconnectByPattern();
    */ 
    virtual void disconnect()  = 0;

    /**
    Turns on the PinPMU circuitry to force a value depending on the test type on the specified signal or signal group. 
    If a signal group is specified, all member signals in the group will be turned on.  
    \par Synopsis cscTester->PinPMU()->Signal()->turnOn()
    \return void
    \par Example 
    \code
    // setup the test
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    
    ...

    // connect and turn on PinPMU
    cscTester->PinPMU()->Signal("allnopower")->connect();						
    ** cscTester->PinPMU()->Signal("allnopower")->turnOn();				

    // delay for current soak time
    cscUtil->wait(1.0 MS);

    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);
    \endcode
    \see turnOff();
    */
    virtual void turnOn()  = 0;
   
    /**
    Turns off the PinPMU force value on the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be turned off. 
    \par Synopsis cscTester->PinPMU()->Signal()->turnOff()
    \return void
    \par Example
    \code
    cscTester->PinPMU()->Signal("mySignal")->turnOff();
    \endcode
    \see turnOn();
    */
    virtual void turnOff()  = 0;
   
    /**
    Returns the Pass/Fail status after a PinPMU Go-No_Go test for the specified signal or signal group.
    If a signal group is specified, "FAIL" is returned if one or more signals in the group has a FAIL status.
    \par Synopsis cscTester->PinPMU()->Signal()->getFailStatus()
    \return CSCControlFlags - Enum:
    \arg PASS - the PinPMU test passed
    \arg FAIL - the PinPMU test failed
    \par Example 
    \code
    // setup for negative contact test using IFVM
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);

    ...

    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);

    // Get the pass/fail status
    ** CSCControlFlags testStatus = cscTester->PinPMU()->Signal("allnopower")->getFailStatus();
    if (testStatus == PASS) {
        cout "PinPMU contact test passed" << endl;
    } else {
        cout "PinPMU contact test failed" << endl;
    }
    \endcode
    */ 
   virtual CSC::DMD::CSCControlFlags getFailStatus() = 0;

    /**  
     Returns the collection of the failing signals after a PinPMU Go-No_Go test for a specified signal group on the specified site number.
     The returned fail signal(s) are elemental signal(s). 
     \par Synopsis cscTester->PinPMU()->Signal()->getFailSignalsBySite(const unsigned long siteNum, std::vector<std::string>& nameList)
     \param[in] siteNum - site number
     \arg MIN 0
     \arg MAX The maximum active site number
     \param[out] nameList - container to be filled with the list of failing signals
     \return void
     \par Example 
     \code
    // setup for negative contact test using IFVM
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);

    ...

    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);

    // Get the pass/fail status and if there are failures, check site 2 for fail signals
    CSCControlFlags testStatus = cscTester->PinPMU()->Signal("allnopower")->getFailStatus();
    if (testStatus == FAIL) {
	vector<std::string> failSigList;
	** cscTester->PinPMU()->Signal("allnopower")->getFailSignalsBySite(2, failSigList);
	if (!failSigList.empty) {
	    vector<std::string>::iterator iter;
	    for (iter = failSigList.begin(); iter < failSigList.end(); iter++) {
	        cout "Site 2:Signal "<< *iter << " failed PinPMU contact test" << endl;
            }
	}
    }
     \endcode
     Output:
     \n Site 2:Signal adr3 failed PinPMU contact test
     \n Site 2:Signal adr7 failed PinPMU contact test
    */
    virtual void getFailSignalsBySite(const unsigned long siteNum, std::vector<std::string>& nameList) = 0;

    /**
    Returns a collection of the failing sites for the specifed signal or signal group after a PinPMU test. 
    If a signal group is specified, "FAIL" is returned for that site if one or more signals in the group has a FAIL status.
    \par Synopsis cscTester->PinPMU()->Signal()->getFailSites(std::vector<unsigned long>& siteList)
    \param [out] siteList - container to be filled with the list of failing sites.
    \return void
    \par Example 
    \code
    // setup for negative contact test using IFVM
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);

    ...

    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);

    // Get the pass/fail status and if there are failures, check all sites for failures
    CSCControlFlags testStatus = cscTester->PinPMU()->Signal("allnopower")->getFailStatus();
    if (testStatus == FAIL) {
	vector<std::string> failSigList;
	cscTester->PinPMU()->Signal("allnopower")->getFailSignals(failSigList);
	if (!failSigList.empty) {
	    vector<std::string>::iterator sigIter;
	    for (sigIter = failSigList.begin(); sigIter < failSigList.end(); sigIter++) {
	        vector<unsigned long> failSiteList;
	        vector<unsigned long>::iterator siteIter
	        ** cscTester->PinPMU()->Signal(*iter)->getFailSites(failSiteList); 
		for (siteIter = failSiteList.begin(); siteIter < failSiteList.end(); siteIter++) {
	            cout "Site " << *siteIter << ":Signal "<< *sigIter << " failed PinPMU contact test" << endl;
		}
            }
	}
    }
    \endcode
     Output:
     \n Site 1:Signal adr3 failed PinPMU contact test
     \n Site 3:Signal adr3 failed PinPMU contact test
     \n Site 2:Signal adr7 failed PinPMU contact test
    */
    virtual void getFailSites(std::vector<unsigned long>& siteList)  = 0;

    /**
    Writes to the hardware the specified PinPMU force current value for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be set.
    \par Synopsis cscTester->PinPMU()->Signal()->setIForce(const double current, const double range)
    \param[in] current - the force current value to set
    \arg UNIT amp
    \arg CONDITION - must be within the specified range
    \param [in] range - current range to use
    \arg UNIT amp
    \arg CONDITION DPIN96_IRANGE_2UA (2.0e-6)
    \arg MIN -2.0e-6
    \arg MAX +2.0e-6
    \arg CONDITION DPIN96_IRANGE_8UA (8.0e-6)
    \arg MIN -8.0e-6
    \arg MAX +8.0e-6
    \arg CONDITION DPIN96_IRANGE_32UA (32.0e-6)
    \arg MIN -32.0e-6
    \arg MAX +32.0e-6
    \arg CONDITION DPIN96_IRANGE_128UA (128.0e-6)
    \arg MIN -128.0e-6
    \arg MAX +128.0e-6
    \arg CONDITION DPIN96_IRANGE_512UA (512.0e-6)
    \arg MIN -512.0e-6
    \arg MAX +512.0e-6
    \arg CONDITION DPIN96_IRANGE_2MA (2.0e-3)
    \arg MIN -2.0e-3
    \arg MAX +2.0e-3
    \arg CONDITION DPIN96_IRANGE_8MA (8.0e-3)
    \arg MIN -8.0e-3
    \arg MAX +8.0e-3
    \arg CONDITION DPIN96_IRANGE_32MA (32.0e-3)
    \arg MIN -32.0e-3
    \arg MAX +32.0e-3
    \return void 
    \par Example 
    \code
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    ** cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);			
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    ...
    \endcode
    */
    virtual void setIForce(const double current, const double range) = 0;

    /**
    Reads back the PinPMU force current value from the hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used.  
    \par Synopsis cscTester->PinPMU()->Signal()->getIForce()
    \return double - the programmed force current value 
    \arg UNIT amp 
    \par Example 
    \code
    double current = cscTester->PinPMU()->Signal("mySignal")->getIForce();
    \endcode
    */
    virtual double getIForce() = 0;

    /**
    Writes to the hardware the specified PinPMU force voltage value for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be set.
    \par Synopsis cscTester->PinPMU()->Signal()->setVForce(const double voltage, const double range)
    \param[in] voltage - the force voltage value to set
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param [in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +7.0v
    \arg CONDITION DPIN96_VRANGE_16V (16.0)
    \arg MIN -2.0v
    \arg MAX +14.0v
    \return void
    \par Example
    \code
    // setup for a VFIM test
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(VFIM);
    ** cscTester->PinPMU()->Signal("allnopower")->setVForce(4.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setILimitHi(1.5e-3, 2.0e-3);
    cscTester->PinPMU()->Signal("allnopower")->setILimitLo(-1.5e-3, 2.0e-3);

    \endcode
    */
    virtual void setVForce(const double voltage, const double range) = 0;

    /**
    Reads back the PinPMU force voltage value from the hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used.  
    \par Synopsis cscTester->PinPMU()->Signal()->getVForce()
    \return double - the programmed force voltage value 
    \arg UNIT volt 
    \par Example 
    \code
    double voltage = cscTester->PinPMU()->Signal("mySignal")->getVForce();
    \endcode
    */
    virtual double getVForce()  = 0;

    /**
    Returns the collection of the failing signals for the specified signal group of the first
    active site after a PinPMU Go-No_Go test. The returned fail signals are elemental signals.  
    \par Synopsis cscTester->PinPMU()->Signal()->getFailSignals(std::vector<std::string>& nameList)
     \param[out] nameList - container to be filled with the list of failing signals
    \return void
    \par Example 
    \code
    // setup for negative contact test using IFVM
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);

    ...

    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);

    // Get the pass/fail status and if there are failures, check all sites for failures
    CSCControlFlags testStatus = cscTester->PinPMU()->Signal("allnopower")->getFailStatus();
    if (testStatus == FAIL) {
	vector<std::string> failSigList;
	vector<std::string>::iterator sigIter;
	** cscTester->PinPMU()->Signal("allnopower")->getFailSignals(failSigList);
	for (sigIter = failSigList.begin(); sigIter < failSigList.end(); sigIter++) {
	    cout "Signal "<< *sigIter << " failed PinPMU contact test" << endl;
	}
    }
    \endcode
     Output:
     \n Signal adr3 failed PinPMU contact test
     \n Signal adr7 failed PinPMU contact test
    */
    virtual void getFailSignals(std::vector<std::string>& nameList) = 0;

    /**
    Returns the Pass/Fail status after a PinPMU Go-No_Go test for the specified signal or signal group on the specified site number.
    If a signal group is specified, "FAIL" is returned if one or more signals in the group has a FAIL status on the specified site.
    \par Synopsis cscTester->PinPMU()->Signal()->getFailStatusBySite(const unsigned long siteNum)
    \param[in] siteNum - site number
    \arg MIN 0
    \arg MAX The maximum active site number
    \return CSCControlFlags - Enum:
    \arg PASS - the PinPMU test passed
    \arg FAIL - the PinPMU test failed
    \pre   Default Conditions: N/A 
    \par Example 
    \code
    // setup for negative contact test using IFVM
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);

    ...

    // do PinPMU gonogo test 
    cscExec->Test()->pinPmu("allnopower", PINPMU_GONOGO);

    // Get the pass/fail status and if there are failures, check site 2 for fail status
    CSCControlFlags testStatus = cscTester->PinPMU()->Signal("allnopower")->getFailStatus();
    if (testStatus == FAIL) {
	** CSCControlFlags status = cscTester->PinPMU()->Signal("allnopower")->getFailStatusBySite(2);
	if (status == FAIL) {
	   cout "Site 2 failed PinPMU contact test" << endl;
	} else {
	   cout "Site 2 passed PinPMU contact test" << endl;
    }
    \endcode
    */  
    virtual CSC::DMD::CSCControlFlags getFailStatusBySite(const unsigned long siteNum)  = 0;

    /**
    Gets the Connect/Disconnect status of the PinPMU for the specified signal or signal group on the first active site. 
    If a signal group is specified, the first signal element of the first active site is used to get the status.
    \n
    \n Note: Use the connect() and disconnect() API's to set the connect/disconnect status for the PinPMU.  
    \par Synopsis cscTester->PinPMU()->Signal()->getConnectStatus()
    \return CSCConnectStatus -  Enum:
    \arg CONNECT - the PinPMU is connected to the signal
    \arg DISCONNECT - the PinPMU is disconnected from the signal
    \par Example 
    \code
    CSCConnectStatus conStatus = cscTester->PinPMU()->Signal("myPPmu")->getConnectStatus(); 
    \endcode
    \see connect();
    \n disconnect()
    */ 
    virtual CSC::DMD::CSCConnectStatus getConnectStatus() = 0;

    /**
    Gets the On/Off status of the PinPMU for the specified signal or signal group on the first active site. 
    If a signal group is specified, the first signal element of the first active site is used to get the status.
    \n
    \n Note: Use the turnOn() and turnOff() API's to set the on/off status for the PinPMU.
    \par Synopsis cscTester->PinPMU()->Signal()->getPinPMUStatus()
    \return CSCPinPMUStatus Enum:
    \arg PINPMU_ON - PinPMU is turned on for the signal
    \arg PINPMU_OFF - PinPMU is turned off for the signal
    \par Example 
    \code
    CSCPinPMUStatus ppmuStatus = cscTester->PinPMU()->Signal()->getPinPMUStatus();
    \endcode
    \see turnOn();
    \n turnOff();
    */
    virtual CSC::DMD::CSCPinPMUStatus getPinPMUStatus() = 0;

    /**
    Reads back the PinPMU force voltage range value from the hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used.  
    \n
    \n Note: The voltage range settings for Force Voltage and Voltage Clamp are the same in the hardware.
    \par Synopsis cscTester->PinPMU()->Signal()->getForceVRange()
    \return double - the programmed force voltage range
    \arg UNIT volt 
    \pre setVForce(), setVClampHi() or setVClampLo() must be called before getForceVRange() in order to initialize the range
    \par Example 
    \code
    double rngValue;
    rngValue = cscTester->PinPMU()->Signal("mySig")->getForceVRange();
    \endcode
    \see setVForce();
    \n setVClampHi()
    \n setVClampLo()
    */
    virtual double getForceVRange() = 0;

    /**
    Returns the value of a PinPMU measurement in amps. 
    The return value is derived by applying the ADC Calibration factor to the value read 
    from the ADC API: cscTester->ADC()->get().
    \par Synopsis cscTester->PinPMU()->Signal()->convertMI(const double valueFromADC, const double range, const double forceVoltage)
    \param [in] valueFromADC - the measurement value from the call to the API: cscTester->ADC()->get()  
    \arg UNIT volt 
    \param [in] range - current range to use for the conversion.
    \arg UNIT amp
    \arg CONDITION DPIN96_IRANGE_2UA (2.0e-6)
    \arg MIN -2.0e-6
    \arg MAX +2.0e-6
    \arg CONDITION DPIN96_IRANGE_8UA (8.0e-6)
    \arg MIN -8.0e-6
    \arg MAX +8.0e-6
    \arg CONDITION DPIN96_IRANGE_32UA (32.0e-6)
    \arg MIN -32.0e-6
    \arg MAX +32.0e-6
    \arg CONDITION DPIN96_IRANGE_128UA (128.0e-6)
    \arg MIN -128.0e-6
    \arg MAX +128.0e-6
    \arg CONDITION DPIN96_IRANGE_512UA (512.0e-6)
    \arg MIN -512.0e-6
    \arg MAX +512.0e-6
    \arg CONDITION DPIN96_IRANGE_2MA (2.0e-3)
    \arg MIN -2.0e-3
    \arg MAX +2.0e-3
    \arg CONDITION DPIN96_IRANGE_8MA (8.0e-3)
    \arg MIN -8.0e-3
    \arg MAX +8.0e-3
    \arg CONDITION DPIN96_IRANGE_32MA (32.0e-3)
    \arg MIN -32.0e-3
    \arg MAX +32.0e-3
    \param [in] forceVoltage - the voltage that was forced by the API setVForce()
    \arg UNIT volt 
    \return double - the PinPMU current measurement
    \arg UNIT amp
    \par Example 
    \code
    //Get ADC measure raw data
    double rawAdcData = cscTester->ADC()->get();
    //Convert ADC voltage to PinPMU current measurement
    double forceVolts = cscTester->PinPMU()->Signal("mySignal")->getVForce();
    double measResult = cscTester->PinPMU()->Signal("mySignal")->convertMI(rawAdcData, DPIN96_IRANGE_512UA, forceVolts);
    \endcode
    */
    virtual double convertMI( const double valueFromADC, const double range, const double forceVoltage) = 0;

    /**
    Returns the value of a PinPMU voltage measurement in volts. 
    The return value is derived by applying the ADC Calibration factor to the value read 
    from the ADC API: cscTester->ADC()->get().
    \par Synopsis cscTester->PinPMU()->Signal()->convertMV(const double valueFromADC, const double range)
    \param [in] valueFromADC - the measurement value from the call to the API: cscTester->ADC()->get()  
    \arg UNIT volt
    \param [in] range - voltage range to use for the conversion
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +7.0v
    \arg CONDITION DPIN96_VRANGE_16V (16.0)
    \arg MIN -2.0v
    \arg MAX +14.0v
    \par Example 
    \code
    // Get ADC raw data measurement
    double rawAdcData = cscTester->ADC()->get();
    // Convert ADC voltage to PinPMU voltage measurement
    double measResult = cscTester->PinPMU()->Signal("mySignal")->convertMV(rawAdcData, DPIN96_VRANGE_8V);
    \endcode
    */
    virtual double convertMV(const double valueFromADC, const double range) = 0;

    /**
    Establishes a connection between the PinPMU circuitry and the DUT controlled by the pattern vector data 
    for the specified signal or signal group.
    This function enables the use of PinPMU force as a super voltage source controlled by the pattern data.
    The function affects only the force path. The measurment path remains the same as for a functional test.
    If a signal group is specified, all member signals in the group will be affected.
    \n
    \n Note: Force resistive load mode (RFIM, RFVM) must be chosen for this API to work correctly. 
    \par Synopsis cscTester->PinPMU()->Signal()->connectByPattern()
    \return void
    \par Example 
    \code
    cscTester->PinPMU()->Signal("mySignal")->connectByPattern();
    \endcode
    \see setForceMode();
     */ 
    virtual void connectByPattern() = 0;

    /**
    Writes to the hardware the specified PinPMU voltage high clamp level for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be set.
    \par Synopsis cscTester->PinPMU()->Signal()->setVClampHi(const double voltage, const double range)
    \param[in] voltage - the high voltage clamp level to set
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param [in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +7.0v
    \arg CONDITION DPIN96_VRANGE_16V (16.0)
    \arg MIN -2.0v
    \arg MAX +14.0v
    \return void
    \par Example 
    \code
    // setup for negative contact test using IFVM
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);			
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    ** cscTester->PinPMU()->Signal("allnopower")->setVClampHi(1.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVClampLo(-1.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->enableVClamp();
    \endcode
    */
    virtual void setVClampHi(const double voltage, const double range) = 0;

    /**  
    Writes to the hardware the specified PinPMU voltage low clamp level for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be set.
    \par Synopsis cscTester->PinPMU()->Signal()->setVClampLo(const double voltage, const double range)
    \param[in] voltage - the low voltage clamp level to set
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param [in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +7.0v
    \arg CONDITION DPIN96_VRANGE_16V (16.0)
    \arg MIN -2.0v
    \arg MAX +14.0v
    \return void
    \par Example 
    \code
    // setup for negative contact test using IFVM
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);			
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVClampHi(1.0, DPIN96_VRANGE_8V);
    ** cscTester->PinPMU()->Signal("allnopower")->setVClampLo(-1.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->enableVClamp();
    \endcode
    */
    virtual void setVClampLo(const double voltage, const double range) = 0;

    /**
    Reads back the PinPMU voltage high clamp level from hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used. 
    \par Synopsis cscTester->PinPMU()->Signal()->getVClampHi()
    \return double - the programmed voltage high clamp level
    \arg UNIT volt 
    \par Example 
    \code
    double vClampHi = cscTester->PinPMU()->Signal("mySignal")->getVClampHi();
    \endcode
    */
    virtual double getVClampHi() = 0;
   
    /**
    Reads back the PinPMU voltage low clamp level from hardware for the specified signal or signal group of the first
    active site. If a signal group is specified, the first signal element of the first active site in the group is used. 
    \par Synopsis cscTester->PinPMU()->Signal()->getVClampLo()
    \return double - the programmed voltage low clamp level
    \arg UNIT volt 
    \par Example 
    \code
    double vClampLo = cscTester->PinPMU()->Signal("mySignal")->getVClampLo();
    \endcode
    */
    virtual double getVClampLo() = 0;

    /**
    Enables the voltage clamp circuitry for the specified signal or signal group.
    If a signal group is specified, all member signals in the group will be enabled.
    \par Synopsis cscTester->PinPMU()->Signal()->enableVClamp()
    \return void
    \par Example 
    \code
    // setup for negative contact test using IFVM
    cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
    cscTester->PinPMU()->Signal("allnopower")->setIForce(-100.0e-6, DPIN96_IRANGE_128UA);
    cscTester->PinPMU()->Signal("allnopower")->setVLimitHi(-0.1, DPIN96_VRANGE_8V);			
    cscTester->PinPMU()->Signal("allnopower")->setVLimitLo(-0.8, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVClampHi(1.0, DPIN96_VRANGE_8V);
    cscTester->PinPMU()->Signal("allnopower")->setVClampLo(-1.0, DPIN96_VRANGE_8V);
    ** cscTester->PinPMU()->Signal("allnopower")->enableVClamp();
    \endcode
    */
    virtual void enableVClamp() = 0;
    
    /**
    Disables the voltage clamp circuitry for the specified signal or signal group. 
    If a signal group is specified, all member signals in the group will be disabled.
    \par Synopsis cscTester->PinPMU()->Signal()->disableVClamp()
    \return void
    \par Example 
    \code
    cscTester->PinPMU()->Signal("mySignal")->disableVClamp();
    \endcode
    */
    virtual void disableVClamp() = 0;

    /**
    Gets the Enabled/Disabled status of the PinPMU voltage clamp for a specified signal or signal group of the first active site. 
    If a signal group is specified, the first signal element of the first active site is used to get the status.
    \n
    \n Note: Use the disableVClamp() and enableVClamp() API's to set the voltage clamp status for the PinPMU.  
    \par synopsis cscTester->PinPMU()->Signal()->getVClampStatus()
    \return CSCVClampStatus -  Enum:
    \arg VCLAMP_ENABLE - the PinPMU voltage clamp is enabled for the signal(s)
    \arg VCLAMP_DISABLE - the PinPMU voltage clamp is disabled for the signal(s)
    \par Example 
    \code
    CSCVClampStatus vcStatus = cscTester->PinPMU("myDCs")->Signal("mySig")->getVClampStatus();
    \endcode
    \see disableVClamp();
    \n enableVClamp();
    */ 
    virtual CSC::DMD::CSCVClampStatus getVClampStatus() = 0;

    // Added for support of the PinPMU Circuit Path Resistance Calibration Correction for Voltage Measurement Compensation
    /**
    Gets the PinPU path resistance in the unit of ohms.
    \n
    \par synopsis cscTester->PinPMU()->Signal()->getPathResistance()
    \return double - path resistance correction value
    \arg UNIT ohms
    \par Example 
    \code
    double pathResistanceVal = cscTester->PinPMU()->Signal("mySignal")->getPathResistance();
    \endcode
    */
	virtual double getPathResistance() = 0;

    /**
       Writes to the hardware the specified PinPMU force current value, comparator high voltage limit and comparator lo voltage limit
       for the specified signal or signal group. If the enable path resistance correction parameter is set to true, the
       compensation voltage will be subtracted from the high and lo voltage limits.
       \n The compensation voltage is calculated for each signal by multiplying the force current and the PinPMU path resistance for each signal.
       \par Synopsis cscTester->PinPMU()->Signal()->setIForceVLimit(const double IForce, const double IForceRange , 
       const double VLimitHi, const double VLimitLo, const double VLimitRange, const bool enablePathResistanceCorrection)
       \param[in] IForce - force current value
       \arg UNIT amp
       \arg CONDITION - must be within the specified range
       \param [in] IForceRange - current range
       \arg UNIT amp
       \arg CONDITION DPIN96_IRANGE_2UA (2.0e-6)
       \arg MIN -2.0e-6
       \arg MAX +2.0e-6
       \arg CONDITION DPIN96_IRANGE_8UA (8.0e-6)
       \arg MIN -8.0e-6
       \arg MAX +8.0e-6
       \arg CONDITION DPIN96_IRANGE_32UA (32.0e-6)
       \arg MIN -32.0e-6
       \arg MAX +32.0e-6
       \arg CONDITION DPIN96_IRANGE_128UA (128.0e-6)
       \arg MIN -128.0e-6
       \arg MAX +128.0e-6
       \arg CONDITION DPIN96_IRANGE_512UA (512.0e-6)
       \arg MIN -512.0e-6
       \arg MAX +512.0e-6
       \arg CONDITION DPIN96_IRANGE_2MA (2.0e-3)
       \arg MIN -2.0e-3
       \arg MAX +2.0e-3
       \arg CONDITION DPIN96_IRANGE_8MA (8.0e-3)
       \arg MIN -8.0e-3
       \arg MAX +8.0e-3
       \arg CONDITION DPIN96_IRANGE_32MA (32.0e-3)
       \arg MIN -32.0e-3
       \arg MAX +32.0e-3
       \param [in] VLimitHi - comparator high voltage limit to set  
       \arg UNIT volt
       \arg CONDITION - must be within the specified range
       \param [in] VLimitLo - comparator low voltage limit to set  
       \arg UNIT volt
       \arg CONDITION - must be within the specified range
       \param [in] VLimitRange - voltage limit range
       \arg UNIT volt
       \arg CONDITION DPIN96_VRANGE_8V (8.0)
       \arg MIN -1.0v
       \arg MAX +7.0v
       \arg CONDITION DPIN96_VRANGE_16V (16.0)
       \arg MIN -2.0v
       \arg MAX +14.0v
       \param [in] enablePathResistanceCorrection - enable/disable PinPMU path resistance correction
       \arg true - enable PinPMU path resistance correction
       \arg false - disable PinPMU path resistance correction
       \pre  Default Conditions: comparator high voltage limit value is set to 0.0v at SOT
       \pre  Default Conditions: comparator low voltage limit value is set to 0.0v at SOT
       \return void 
       \par Example 
       \code
       cscTester->PinPMU()->Signal("allnopower")->setForceMode(IFVM);
       ** cscTester->PinPMU()->Signal("allnopower")->setIForceVLimit(-100.0e-6, DPIN96_IRANGE_128UA, -0.1, -0.8, DPIN96_VRANGE_8V, true);
       ...
       \endcode
    */

	virtual void setIForceVLimit(const double IForce, const double IForceRange , 
                                 const double VLimitHi, const double VLimitLo, 
	                             const double VLimitRange, 
                                 const bool   enablePathResistanceCorrection= false) = 0;

    /**
       Returns the value of a PinPMU voltage measurement in volts by applying the ADC Calibration factor to the return value.
       If the enable path resistance correction parameter is set to true, the compensation voltage will also be applied to the return value.
       \n The compensation voltage is calculated for each signal by multiplying the force current and the PinPMU path resistance for the signal.
       \par Synopsis cscTester->PinPMU()->Signal()->convertMV(const double valueFromADC, const double range, const bool enablePathResistanceCorrection)
       \param [in] valueFromADC - the measurement value from the call to the API: cscTester->ADC()->get()  
       \arg UNIT volt
       \param [in] range - voltage range to use for the conversion
       \arg UNIT volt
       \arg CONDITION DPIN96_VRANGE_8V (8.0)
       \arg MIN -1.0v
       \arg MAX +7.0v
       \arg CONDITION DPIN96_VRANGE_16V (16.0)
       \arg MIN -2.0v
       \arg MAX +14.0v
       \param [in] enablePathResistanceCorrection - enable/disable PinPMU path resistance correction
       \arg true - enable PinPMU path resistance correction
       \arg false - disable PinPMU path resistance correction
       \par Example 
       \code
       // Get ADC raw data measurement
       double rawAdcData = cscTester->ADC()->get();
       // Convert ADC voltage to PinPMU voltage measurement and apply the PinPMU Path Resistance Compensation Voltage
       double measResult = cscTester->PinPMU()->Signal("mySignal")->convertMV(rawAdcData, DPIN96_VRANGE_8V, true);
       \endcode
    */
    virtual double convertMV(const double valueFromADC, const double range, const bool enablePathResistanceCorrection) = 0;

};


#endif
