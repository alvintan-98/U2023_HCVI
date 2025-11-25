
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
//   $Workfile: CSCDC_DCLevelsPerSignalInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          July, 17, 2003
//
//   Author:        Hanna Cai
//
//   Description:   The CSCDCLevelsPerSignalInterface class exposes the second layer
//                  user API for per-signal DCLevels.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//	 07/17/2003		1.0		Hanna Cai		Created
//   09/15/2003 KS: Add new APIs to read back drive, compare, FV voltage range from HW.              
//   10/03/03 KS: Changed API return type to meet API requirement.
//   10/22/03 KS CR14796- Moved some APIs to PinPMU()
//   06/07/06 EN  Add new APIs to support LDI instrument
//
//=============================================================================

#ifndef __CSCDCLEVELSPERSIGNALINTERFACE_H__
#define __CSCDCLEVELSPERSIGNALINTERFACE_H__

#include "CscDmdApi.h"
#include <vector>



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
//   $Workfile: CSCDC_DCLevelsPerSignalInterface.h $
// 
//-----------------------------------------------------------------------------
// 
//   Copyright(c) Credence Systems Inc., 2001
// 
//   Version:       1.0
// 
//   Date:          July, 17, 2003
// 
//   Author:        Hanna Cai
// 
//   Description:   CSCDCLevelsPerSignalInterface class exposes the second
// layer user API for per-signal DCLevels.
//                  
// 
//-----------------------------------------------------------------------------
// 
//   Change log:
// 
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//  07/17/2003		1.0		Hanna Cai		Created
//   09/15/2003 KS: Add new APIs to read back drive, compare, FV voltage range
// from HW.              
//   10/03/03 KS: Changed API return type to meet API requirement.
//   10/22/03 KS CR14796- Moved some APIs to PinPMU()
// 
//=============================================================================
/**
 Description:
 \n CSCDCLevelsPerSignalInterface is the abstract class with which the user can 
 access the DC Levels (PinState) information represented in the test program and/or
 STIL block. This class documents the contract between the user and the system for
  DC Levels access.
*/
class CSCDCLevelsPerSignalInterface{
public:
    /**
    Writes to the hardware the specified value of VIH for the specified signal or signal group.
    If a signal group is specified, all member signals of the group will be given the value. 
    \par Synopsis cscTester->DCLevels()->Signal()->setVIH(const double voltage, const double range)
    \param [in] voltage - VIH value to set
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param[in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +6.0v
    \return void
    \pre  Default Conditions: VIH value is set to 0.0v at SOT
    \par Example 
    \code
    // Setup Pins to run a functional test
    ** cscTester->DCLevels()->Signal("allin")->setVIH(3.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    cscTester->DCLevels()->Signal("allout")->setDriveModeHiZ();
    cscTester->DCLevels()->Signal("all")->setForcePattern();
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    */
    virtual void setVIH(const double voltage, const double range) = 0;
	
    /**
    Reads back the VIH level value from hardware for the given signal or signal group. 
    If a signal group is specified, the function reads back the VIH value of the first signal in the group.
    \par Synopsis cscTester->DCLevels()->Signal()->getVIH()
    \return double - the programmed VIH value  
    \arg UNIT volt
    \par Example 
    \code
    double vihValue = cscTester->DCLevels()->Signal("mySignal")->getVIH();
    \endcode
    */
    virtual double getVIH() = 0;

    /**
    Writes to the hardware the specified value of VIL for the specified signal or signal group.
    If a signal group is specified, all member signals in the group are given the value.
    \par Synopsis cscTester->DCLevels()->Signal()->setVIL(const double voltage, const double range)
    \param [in] voltage - VIL value to set
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param[in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +6.0v
    \return void
    \pre  Default Conditions: VIL value is set to 0.0v at SOT
    \par Example
    \code
    // Setup Pins to run a functional test
    cscTester->DCLevels()->Signal("allin")->setVIH(3.0 V, DPIN96_VRANGE_8V);
    ** cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    cscTester->DCLevels()->Signal("allout")->setDriveModeHiZ();
    cscTester->DCLevels()->Signal("all")->setForcePattern();
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    */
    virtual void setVIL( const double voltage, const double range) = 0;
   
    /**
    Reads back the VIL level value from hardware for the given signal or signal group.
    If a signal group is specified, the function reads back the VIL value of the first signal in the group.
    \par Synopsis cscTester->DCLevels()->Signal()->getVIL()
    \return double - the programmed VIL value
    \arg UNIT volt 
    \par Example 
    \code
    double vilValue = cscTester->DCLevels()->Signal("mySignal")->getVIL(); 
    \endcode
    */
    virtual double getVIL() = 0;

    /**
    Writes to the hardware the specified value of VOH for the specified signal or signal group.
    If a signal group is specified, all member signals of the group will be given the value. 
    \par Synopsis cscTester->DCLevels()->Signal()->setVOH(const double voltage, const double range)
    \param [in] voltage - VOH value to set
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param[in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +6.0v
    \return void
    \pre  Default Conditions: VOH value is set to 0.0v at SOT 
    \par Example 
    \code
    // Setup Pins to run a functional test
    cscTester->DCLevels()->Signal("allin")->setVIH(3.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    ** cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    cscTester->DCLevels()->Signal("allout")->setDriveModeHiZ();
    cscTester->DCLevels()->Signal("all")->setForcePattern();
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    */
    virtual void setVOH(const double voltage, const double range) = 0;

    /** 
    Reads back the VOH level value from hardware for the given signal or signal group. 
    If a signal group is specified, the function reads back the VOH value of the first signal in the group.
    \par Synopsis cscTester->DCLevels()->Signal()->getVOH()
    \return double - the programmed VOH value  
    \arg UNIT volt 
    \par Example 
    \code
    double vohValue = cscTester->DCLevels()->Signal("mySignal")->getVOH();
    \endcode
    */
    virtual double getVOH() = 0;

    /**
    Writes to the hardware the specified value of VOL for the specified signal or signal group.
    If a signal group is specified, all member signals of the group will be given the value. 
    \par Synopsis cscTester->DCLevels()->Signal()->setVOL(const double voltage, const double range)
    \param [in] voltage - VOL value to set
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param[in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +6.0v
    \return void
    \pre  Default Conditions: VOL value is set to 0.0v at SOT 
    \par Example 
    \code
    // Setup Pins to run a functional test
    cscTester->DCLevels()->Signal("allin")->setVIH(3.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    ** cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    cscTester->DCLevels()->Signal("allout")->setDriveModeHiZ();
    cscTester->DCLevels()->Signal("all")->setForcePattern();
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    */
    virtual void setVOL(const double voltage, const double range) = 0;
   
    /**
    Reads back the VOL level value from hardware for the given signal or signal group. 
    If a signal group is specified, the function reads back the VOL value of the first signal in the group.
    \par Synopsis cscTester->DCLevels()->Signal()->getVOL()
    \return double - the programmed VOL value  
    \arg UNIT volt
    \par Example 
    \code
    double volValue = cscTester->DCLevels()->Signal("mySignal")->getVOL();
    \endcode
    */
    virtual double getVOL() = 0;
    
#ifndef DOXYGEN_SHOULD_SKIP_THIS
    /**
    \remarks concealed 
    */
    virtual void setVClampHi(const double voltage, const double range) = 0;

    /**
    \remarks concealed 
    */
    virtual void setVClampLo(const double voltage, const double range) = 0;

    /**
    \remarks concealed 
    */
    virtual double getVClampHi() = 0;
   
    /**
    \remarks concealed 
    */
    virtual double getVClampLo() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
    Applies VIH as a static drive high during pattern execution, overriding the
    pattern data for the specified signal or signal group.
    If a signal group is specified, all member signals of the group will be driven to VIH.
    \n Note: It also enables the driver for the specified signal or signal group.
    \par Synopsis cscTester->DCLevels()->Signal()->setForceHi()
    \return void 
    \par Example 
    \code
    // Setup Pins to run a functional test
    cscTester->DCLevels()->Signal("mySignal")->setForceHi();
    \endcode
    */
    virtual void setForceHi() = 0;

    /**
    Applies VIL as a static drive low during pattern execution, overriding the
    pattern data for the specified signal or signal group.
    If a signal group is specified, all member signals of the group will be driven to VIH.
    \n Note: It also enables the driver for the specified signal or signal group.
    \par synopsis cscTester->DCLevels()->Signal()->setForceLo()
    \return void
    \par Example 
    \code
    cscTester->DCLevels()->Signal("mySignal")->setForceLo(); 
    \endcode
    */
    virtual void setForceLo() = 0;

    /**  
    Applies pattern data on the driver for the specified signal or signal group.
    If a signal group is specified, all member signals of the group will be driven to VIH.
    \par Synopsis cscTester->DCLevels()->Signal()->setForcePattern()
    \return void
    \par Example 
    \code
    // Setup Pins to run a functional test
    cscTester->DCLevels()->Signal("allin")->setVIH(3.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    cscTester->DCLevels()->Signal("allout")->setDriveModeHiZ();
    ** cscTester->DCLevels()->Signal("all")->setForcePattern();
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    */
    virtual void setForcePattern() = 0;
    
    /**
    Forces the current value in vector memory at the time that this function is called 
    for the given signal or signal group. 
    \par synopsis cscTester->DCLevels()->Signal()->setForceHold()
    \return void
    \par Example
    \code
    cscTester->DCLevels()->Signal("mySignal")->setForceHold();
    \endcode
    */
    virtual void setForceHold() = 0;

     /**
	This function is a duplicate of disableDriver().
	Use of setForceOff() is discouraged.
     */
    virtual void setForceOff() = 0;
      
    /**
    Returns the data setup status for the specified signal or signal group.
    If a signal group is specified, the function reads back the setup for the first signal in the group.
    \par Synopsis cscTester->DCLevels()->Signal()->getForce()
    \return CSCVForceMode - Enum:
    \arg FORCE_HI - VIH is applied as static drive high 
    \arg FORCE_LO - VIL is applied as static drive low 
    \arg FORCE_PATTERN - pattern data is applied on driver
    \arg FORCE_HOLD - Hold the current value
    \arg FORCE_OFF - driver is disabled (see disableDriver())
    \par Example 
    \code
    CSCVForceMode vForceStat = cscTester->DCLevels()->Signal("mySignal")->getForce(); 
    \endcode
    */
    virtual CSC::DMD::CSCVForceMode getForce() = 0;

    /**
    Disables channel drivers for the specified signal or signal group. The resulting
    output depends on whether setDriveModeHiZ() or setDriveModeVIHH() was called before
    this API.
    \n
    \n Note: The channels associated with the signal or signal group exhibit a 
    high impedance output state that is good for drive levels between -1V and 12V,
    when setDriveModeHiZ() is called before disableDriver().
    \n
    \n Note: The channels associated with the signal or signal group force the
    third drive level, that is set by calling setVIHH() when setDriveModeVIHH() 
    is called before disableDriver().
    \par synopsis cscTester->DCLevels()->Signal()->disableDriver()
    \return void
    \pre  Drivers are disabled at SOT 
    \par Example 1
    \code
    // Setup Output Pins to run a functional test
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    ** cscTester->DCLevels()->Signal("allout")->disableDriver(); 
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    \par Example 2
    \code
    // Drive VIHH on mySignal1 during the next functional test
    cscTester->DCLevels()->Signal("mySignal1")->setVIHH(3.5, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("mySignal1")->setDriveModeVIHH();
    cscTester->DCLevels()->Signal("mySignal1")->disableDriver();

    // Drive HiZ on mySignal2 during the next functional test
    cscTester->DCLevels()->Signal("mySignal2")->setDriveModeHiZ();
    cscTester->DCLevels()->Signal("mySignal2")->disableDriver();
    cscTester->Seq()->setStartAddress("Pat2");
    cscExec->Test()->func();
    \endcode
    */
    virtual void disableDriver() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    /**
    \remarks concealed 
    */
    virtual void enableDriver() = 0;
       
    /**
    \remarks concealed 
    */
    virtual void forceOverrideDriver() = 0;

    /**
    \remarks concealed 
    */
    //virtual double getVRange() = 0;

    /**
    \remarks concealed 
    */
    virtual void setIOMode() = 0;

    /**
    \remarks concealed 
    */ 
    virtual void resetIOMode() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

    /**
    Reads back the driver voltage range value from hardware for the given signal or signal group. 
    The range is set by calling setVIH() or setVIL.
    If a signal group is specified, the function reads back the voltage range value of the first signal in the group.
    \par Synopsis cscTester->DCLevels()->Signal()->getDriveVRange()
    \return double - the programmed driver voltage value
    \arg UNIT volt 
    \par Example 
    \code
    double driveRange = cscTester->DCLevels()->Signal("mySignal")->getDriveVRange();
    \endcode
    */
    virtual double getDriveVRange() = 0;

    /** 
    Reads back the comparator voltage range value from hardware for the given signal or signal group. 
    The range is set by calling setVOH() or setVOL.
    If a signal group is specified, the function reads back the voltage range value of the first signal in the group.
    \par Synopsis cscTester->DCLevels()->Signal()->getCompareVRange()
    \return double - the programmed comparator voltage range
    \arg UNIT volt 
    \par Example 
    \code
    double cmpVRange = cscTester->DCLevels()->Signal("mySignal")->getCompareVRange(); 
    \endcode
    */
    virtual double getCompareVRange() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
    /**
    \remarks concealed 
    */
    virtual double getForceClampVRange() = 0;

    /**
    \remarks concealed 
    */
    virtual void enableVClamp() = 0;
    
    /**
    \remarks concealed 
    */
    virtual void disableVClamp() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
   
    /**
    Enables the comparator(s) for the specified signal or signal group. 
    \par Synopsis cscTester->DCLevels()->Signal()->enableComparator()
    \return void
    \par Example 
    \code
    // Setup Pins to run a functional test
    cscTester->DCLevels()->Signal("allin")->setVIH(3.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    ** cscTester->DCLevels()->Signal("allout")->enableComparator();
    cscTester->DCLevels()->Signal("allout")->setDriveModeHiZ();
    cscTester->DCLevels()->Signal("all")->setForcePattern();
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    */ 
    virtual void enableComparator() = 0;
   
    /**
    Disables the comparator(s) for the specified signal or signal group
    \par Synopsis cscTester->DCLevels()->Signal()->disableComparator()
    \return void
    \par Example 
    \code
    // Setup Input Pins to run a functional test
    cscTester->DCLevels()->Signal("allin")->setVIH(3.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    ** cscTester->DCLevels()->Signal("allin")->disableComparator();
    cscTester->DCLevels()->Signal("allin")->setForcePattern();
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    */
    virtual void disableComparator() = 0;

    /**
    Writes to the hardware the specified value of VIHH for the specified signal or signal group.
    If a signal group is specified, all member signals of the group will be given the value.
    This value can be forced statically when disableDriver() is set or will be forced instead
    of HiZ when 'Z' is encountered in the pattern data. The impedance (HiZ) output state
    is good for drive levels between -1V and 6V.
    \n
    \n Note: This voltage level is effective only after setDriveModeVIHH() is called.   
    \par Synopsis cscTester->DCLevels()->Signal()->setVIHH(const double voltage, const double range)
    \param [in] voltage the VIHH value to set
    \arg UNIT volt
    \arg CONDITION - must be within the specified range
    \param[in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \arg MIN -1.0v
    \arg MAX +6.0v
    \return void
    \pre  Default Conditions: VIHH value is set to 0.0v at SOT
    \par Example 
    \code
    // Setup Pins to run a functional test using VIHH for 'Z' pattern data
    cscTester->DCLevels()->Signal("allin")->setVIH(5.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    ** cscTester->DCLevels()->Signal("allin")->setVIHH(3.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    ** cscTester->DCLevels()->Signal("allin")->setDriveModeVIHH();
    cscTester->DCLevels()->Signal("all")->setForcePattern();
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->setStartAddress("Pat1");
    cscExec->Test()->func();
    \endcode
    \see Detailed example in disableDriver()
    \n setDriveModeVIHH()
    */
    virtual void setVIHH(const double voltage, const double range) = 0; 

    /**
    Reads back the VIHH level value from hardware for the given signal or signal group. 
    If a signal group is specified, the function reads back the VIH value of the first signal in the group.
    \par Synopsis cscTester->DCLevels()->Signal()->getVIHH()
    \return double - the programmed VIHH value
    \arg UNIT volt 
    \par Example 
    \code
    double vihhValue = cscTester->DCLevels()->Signal("mySignal")->getVIHH();
    \endcode
    */
    virtual double getVIHH() = 0;

    /**
    Sets 3 levels drive mode (VIH, VIL, VIHH) for the specified signal or signal group.
    This mode will drive the VIHH value when either statically forcing with disableDriver()
    or when the pattern data forces the 'Z' state. If a signal group is specified, 
    all member signals in the group will be set to this drive mode.
    \par Synopsis cscTester->DCLevels()->Signal()->setDriveModeVIHH()
    \return void
    \pre  Default Conditions: The drive mode is set to normal HiZ mode
    \par Example 
    \code
    // Setup Pins to run a functional test
    cscTester->DCLevels()->Signal("allin")->setVIH(5.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIHH(3.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    ** cscTester->DCLevels()->Signal("allout")->setDriveModeVIHH();
    cscTester->DCLevels()->Signal("all")->setForcePattern();
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    \see
    setVIHH();
    \n setDriveModeHiZ();
    \n getDriveMode();
    */ 
    virtual void setDriveModeVIHH() = 0; 

    /**
    Sets normal drive level mode (VIH, VIL, HiZ) for the specified signal or signal group. 
    This mode will drive HiZ when either statically forcing with disableDriver()
    or when the pattern data forces the 'Z' state. If a signal group is specified, 
    all member signals in the group will be set to this drive mode.
    \par Synopsis cscTester->DCLevels()->Signal()->setDriveModeHiZ()
    \return void
    \pre  The drive mode is set to normal HiZ mode by default.
    \par Example 
    \code
    // Setup Pins to run a functional test
    cscTester->DCLevels()->Signal("allin")->setVIH(3.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allin")->setVIL(0.0 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOH(1.5 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->setVOL(1 V, DPIN96_VRANGE_8V);
    cscTester->DCLevels()->Signal("allout")->enableComparator();
    ** cscTester->DCLevels()->Signal("allout")->setDriveModeHiZ();
    cscTester->DCLevels()->Signal("all")->setForcePattern();
    // Settling time
    cscUtil->wait(1.0 MS);
    // Run fuctional test
    cscTester->Seq()->start("Pat1");
    \endcode
    \see
    setDriveModeVIHH(); 
    \n getDriveMode();
    */  
    virtual void setDriveModeHiZ() = 0;

    /**
    Gets the current drive level mode value for the given signal or signal group of the first active site.
    If a signal group is specified, the value for the first signal in the group for the first active site is used.
    \n Note: Use setDriveModeVIHH() or setDriveModeHiZ() to set the drive level mode.  
    \par Synopsis cscTester->DCLevels()->Signal()->getDriveMode()
    \return CSCDriveMode -  Enum:
    \arg DRIVE_VIHH - driver is set to 3 levels mode (VIH, VIL, VIHH)
    \arg DRIVE_HIZ - driver is set to normal HiZ mode (VIH, VIL, HiZ)
    \par Example 
    \code
    //Toggle the drive level mode
    CSCDriveMode drMode;
    drMode = cscTester->DCLevels()->Signal("mySig")->getDriveMode();
    if (drMode == DRIVE_VIHH) {
      cscTester->DCLevels()->Signal("mySig")->setDriveModeHiZ();
    } else {
      cscTester->DCLevels()->Signal("mySig")->setDriveModeVIHH();
    }
    \endcode
    \see
    setDriveModeVIHH();
    \n setDriveModeHiZ();
    */ 
    virtual CSC::DMD::CSCDriveMode getDriveMode() = 0;

   /**
    Performs a level search on the first active site between the start and stop values with the
    resolution specified. It does this by finding a transition from PASS to FAIL or FAIL to PASS. 
    It can be binary or linear.
    \par Synopsis cscTester->DCLevels()->Signal()->search(CSCSearchParams srchParam, double from ...)
    \param [in] srchParam - the parameter to be searched.
        \arg SRCH_VIH
        \arg SRCH_VIL
        \arg SRCH_VIHH
        \arg SRCH_VOH
        \arg SRCH_VOL
     \param [in] from - the starting point of the search.
     \param [in] to - the stopping point of the search.
     \param [in] resolution - the interval between each search point.
     \param [in] srchMethod - the search method to be used
        \arg BINARY
        \arg LINEAR
     \param [in] firstPassFail - the expected result of the first search point.
     If it does not match, a warning message will display and 
     UNUSED_VALUE (999999999.9) will be returned.
     \arg PASS - first point should be PASS.
     \arg FAIL - first point should be FAIL.
     \arg OFF - the first point can be either  PASS or FAIL.
     \param [in] lastPassFail - the expected result of the last search point.
     \arg PASS 
        \n if firstPassFail is set to PASS, return last PASS point.
        \n if firstPassFail is set to FAIL, return first PASS point.
        \n if firstPassFail is set to OFF, return the first PASS point if the first transition is FAIL to PASS, 
	otherwise return the last PASS point if the first transition is PASS to FAIL.
     \arg FAIL
        \n if firstPassFail is set to PASS, return first FAIL point.
        \n if firstPassFail is set to FAIL, return last FAIL point.
        \n if firstPassFail is set to OFF, return the first FAIL point if the first transition is PASS to FAIL, 
	otherwise return the last FAIL point if the first transition is FAIL to PASS.
    \param[in] range - voltage range to use
    \arg UNIT volt
    \arg CONDITION DPIN96_VRANGE_8V (8.0)
    \return double - The search result for the first active site. 
    If no transition was found it returns UNUSED_VALUE (999999999.9). 
    \par Example 
    \code
    ...
    cscExec->Test()->func();

    // Search for the VOL transition using the previous functional test
    double transition = cscTester->DCLevels()->Signal("mySignal")->search(SRCH_VOL, 50e-3, 1.5, 50e-3, BINARY, 
                                                                          FAIL, PASS, DPIN96_VRANGE_8V);
    \endcode
   */
   virtual double search(
      CSC::DMD::CSCSearchParams srchParam, 
      double from, 
      double to, 
      double resolution, 
      CSC::DMD::CSCSearchMethod srchMethod, 
      CSC::DMD::CSCControlFlags firstPassFail, 
      CSC::DMD::CSCControlFlags lastPassFail,
	  double range) = 0;

   /** 
    Performs a levels search on each active site between the start and stop values with the
    resolution specified. It does this by finding a transition from PASS to FAIL or FAIL to PASS on each site. 
    It can be a binary or a linear search.
    \par Synopsis cscTester->DCLevels()->Signal()->search(CSCSearchParams srchParam, double from ...)
    \param [in] srchParam - the parameter to be searched.
        \arg SRCH_VIH
        \arg SRCH_VIL
        \arg SRCH_VIHH
        \arg SRCH_VOH
        \arg SRCH_VOL
    \param [in] from - the starting point of the search.
    \param [in] to - the stopping point of the search.
    \param [in] resolution - the interval between each search point.
    \param [in] srchMethod - the search method to be used
        \arg BINARY
        \arg LINEAR
    \param [in] firstPassFail - the expected result of the first search point.
    If it does not match, a warning message will display and result will be 
    set to UNUSED_VALUE (999999999.9). 
    \arg PASS - first point should be PASS.
    \arg FAIL - first point should be FAIL.
    \arg OFF - the first point can be either PASS or FAIL.
    \param [in] lastPassFail - the expected result of the last search point.
    \arg PASS 
        \n if firstPassFail is set to PASS, result will be set to the last PASS point.
        \n if firstPassFail is set to FAIL, result will be set to the first PASS point.
        \n if firstPassFail is set to OFF, result will be set to the first PASS point if the first transition is FAIL to PASS, otherwise set the result to the last PASS point if the first transition is PASS to FAIL.
    \arg FAIL
        \n if firstPassFail is set to PASS, result will be set to the first FAIL point.
        \n if firstPassFail is set to FAIL, result will be set to the last FAIL point.
        \n if firstPassFail is set to OFF, result will be set to the first FAIL point if the first transition is PASS to FAIL, otherwise set the result to the last FAIL point if the first transition is FAIL to PASS.
    \param[in] range - voltage range to ues
    \param [out] result - a double vector where each element corresponds to the transition point for each site. 
    If the site is not active, then its return value is set to UNUSED_VALUE (999999999.9).
    \return void
    \par Example 
    \code
    ...
    cscExec->Test()->func();

    // Search for the period transition using the previous functional test
    vector<double> siteResults;
    cscTester->DCLevels()->Signal("mySignal")->search(SRCH_PERIOD, 25e-9, 125e-9, 5e-9, LINEAR, 
                                                      OFF, PASS, DPIN96_VRANGE_8V, siteResults);
    \endcode
   */
   virtual void search(
      CSC::DMD::CSCSearchParams srchParam, 
      double from, 
      double to, 
      double resolution, 
      CSC::DMD::CSCSearchMethod srchMethod, 
      CSC::DMD::CSCControlFlags firstPassFail, 
      CSC::DMD::CSCControlFlags lastPassFail,
      double range,
      std::vector<double> &result) = 0;

    /**
    Gets the current state of the comparator for the specified signal or signal group on the first active site.
    If a signal group is specified, the status for the first signal in the group on the first active site is used.
    \n Note: Use disableComparator() and enableComparator() to set the signal comparator state.  
    \par Synopsis cscTester->DCLevels()->Signal()->getComparatorStatus()
    \return CSCCmpStatus - Enum:
    \arg CMP_ENABLE - comparator is enabled
    \arg CMP_DISABLE - comparator is disabled
    \par Example 
    \code
    //Toggle comparator state
    CSCCmpStatus cmpStatus;
    cmpStatus = cscTester->DCLevels()->Signal("mySig")->getComparatorStatus();
    if (cmpStatus == CMP_ENABLE) {
      cscTester->DCLevels()->Signal("mySig")->disableComparator();
    } else {
      cscTester->DCLevels()->Signal("mySig")->enableComparator();
    }
    \endcode
    \see
    disableComparator();
    \n enableComparator();
    */
    virtual CSC::DMD::CSCCmpStatus getComparatorStatus() = 0;

    /**
    Gets the current driver setup status from the hardware for the given signal or signal group of the first active site. 
    If the specified signal is a signal group, the status for the first signal element of the first active site is used.
    \n Note: Use disableDriver(), setForceHi(), setForceLo() and setForcePattern() to set the signal driver.
    \par Synopsis cscTester->DCLevels()->Signal()->getDriverStatus()
    \return CSCDriverStatus -  Enum:
    \arg DRIVER_ENABLE - driver is enabled
    \arg DRIVER_DISABLE - driver is disabled  
    \par Example 
    \code
    //Toggle drive state
    CSCDriverStatus drStatus;
    drStatus = cscTester->DCLevels()->Signal("mySig")->getDriverStatus();
    if (drStatus == DRIVER_ENABLE) {
      cscTester->DCLevels()->Signal("mySig")->disableDriver();
    }
    \endcode
    \see
    disableDriver();
    \n setForceHi();
    \n setForceLo();
    \n setForcePattern();
    \n setForceHold();
    */ 
    virtual CSC::DMD::CSCDriverStatus getDriverStatus() = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS   
    /**
    \remarks concealed 
    */
    virtual CSC::DMD::CSCVClampStatus getVClampStatus() = 0;

    /**New APIs support LDI Instrument*/

	/**
	Sets IOL value. This function is only applicable to LDI
    \par Synopsis cscTester->DCLevels()->Signal()->setIOL()
	\param[in] sourceCurrent 
     Description: the desired source current. the value depends on the range
	\arg UNIT Amp
    \arg RANGE
    \arg CONDITION
    \arg MIN 
    \arg MAX 
	\param[in] range 
     Description: valid range can be set
	\arg UNIT Amp
	\arg RANGE 4e-6 A, 40e-6A, 400e-6A, 4e-3A, 10e-3A
    \return void - 
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->setIOL();
	**/
	virtual void setIOL(const double sourceCurrent, const double range) = 0;

	/**
	Return read back of IOL value from hardware, which is set by setIOL() function
    \par Synopsis cscTester->DCLevels()->Signal()->getIOL()
    \return double - 
	\arg UNIT
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->getIOL();
	**/
	virtual double getIOL(void) = 0;

	/**
	Sets IOH value. This function is only applicable to LDI
    \par Synopsis cscTester->DCLevels()->Signal()->setIOH()
	\param[in] sinkCurrent 
     Description: the desired sink current. the value depends on the range
	\arg UNIT Amp
    \arg RANGE
    \arg CONDITION
    \arg MIN 
    \arg MAX 
	\param[in] range 
     Description: valid range can be set
    \arg UNIT Amp
	\arg RANGE 4e-6 A, 40e-6A, 400e-6A, 4e-3A, 10e-3A
    \return void - 
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->setIOH();
	**/
	virtual void setIOH(const double sinkCurrent, const double range) = 0;

	/**
	Return read back of IOH value from hardware, which is set by setIOH() function
    \par Synopsis cscTester->DCLevels()->Signal()->getIOH()
    \return double - 
	\arg UNIT
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->getIOH();
	**/
	virtual double getIOH(void) = 0;

	/**
	Returns read backof current range setup from hardware, which is set by setIOL() and setIOH()
    \par Synopsis cscTester->DCLevels()->Signal()->getLoadIRange()
    \return double - 
	\arg UNIT
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->getLoadIRange();
	**/
	virtual double getLoadIRange(void) = 0;
	
    /**
	Sets up one of commuter voltage (#0)
    \par Synopsis cscTester->DCLevels()->Signal()->setLoadVRef0()
	\param[in] commutatingVoltage 
     Description: the desired voltage the value depends on the range
	\arg UNIT Volt
    \arg RANGE
    \arg CONDITION
    \arg MIN 
    \arg MAX 
	\param[in] commutatingVRange 
     Description: Valid voltage range
	\arg RANGE 4, 8, 16, 32
	\arg UNIT volt
    \return void - 
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->setLoadVRef0();
	**/
	virtual void setLoadVRef0(const double commutatingVoltage, const double commutatingVRange) = 0;

	/**
	Returns read back of commutator voltage #0 from hardware
    \par Synopsis cscTester->DCLevels()->Signal()->getLoadVRef0()
    \return double - 
	\arg UNIT
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->getLoadVRef0();
	**/
	virtual double getLoadVRef0(void) = 0;

	/**
	Sets up one of commuter voltage (#1)
    \par Synopsis cscTester->DCLevels()->Signal()->setLoadVRef1()
	\param[in] commutatingVoltage 
     Description: the desired voltage the value depends on the range
	\arg UNIT volt
    \arg RANGE
    \arg CONDITION
    \arg MIN 
    \arg MAX 
	\param[in] commutatingVRange 
     Description: Valid voltage range
	\arg UNIT volt
	\arg RANGE 4, 8, 16, 32
    \return void - 
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->setLoadVRef1();
	**/
	virtual void setLoadVRef1(const double commutatingVoltage, const double commutatingVRange) = 0;

	/**
	Returns read back of commutator voltage #0 from hardware
    \par Synopsis cscTester->DCLevels()->Signal()->getLoadVRef1()
    \return double -
	\arg UNIT
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->getLoadVRef1();
	**/
	virtual double getLoadVRef1(void) = 0;

	/**
	Returns read back of commutator volt range #0 from hardware
    \par Synopsis cscTester->DCLevels()->Signal()->getLoadVRange0()
    \return double -
	\arg UNIT
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->getLoadVRange0();
	**/
	virtual double getLoadVRange0(void) = 0;

	/**
	Returns read back of commutator volt range #1 from hardware
    \par Synopsis cscTester->DCLevels()->Signal()->getLoadVRange1()
    \return double -
	\arg UNIT
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->getLoadVRange1();
	**/
	virtual double getLoadVRange1(void) = 0;

	/**
	Selects LoadVRef #0
    \par Synopsis cscTester->DCLevels()->Signal()->setForceLoadVRef0()
    \return void - 
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->setForceLoadVRef0();
	**/
	virtual void setForceLoadVRef0(void) = 0;

	/**
	Selects LoadVRef #1
    \par Synopsis cscTester->DCLevels()->Signal()->setForceLoadVRef1()
    \return void - 
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->setForceLoadVRef1();
	**/
	virtual void setForceLoadVRef1(void) = 0;

	/**
	Returns which commutator voltage is selected. On LDI, either 0 or 1 will be returned
    \par Synopsis cscTester->DCLevels()->Signal()->getLoadVRefSelectStatus()
    \return unsigned int - 
    \pre 
    \par Example 
    \n CSCDriverStatus drStatus = cscTester->DCLevels("myDCLevels")->Signal("mySig")->getLoadVRefSelectStatus();
	**/
	virtual unsigned int getLoadVRefSelectStatus(void) = 0;


	/**End of new APIs support LDI Instrument*/


   
	virtual ~CSCDCLevelsPerSignalInterface() {}
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

};


#endif

