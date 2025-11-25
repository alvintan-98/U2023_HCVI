#ifndef __WAVEFORMTABLE_H__
#define __WAVEFORMTABLE_H__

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
//   $Workfile: WaveformTable.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          Apr, 28, 2003
//
//   Author:        Hanna Cai
//
//   Description:   CSCWaveformTable class defines an abstract interface that
//                  represents the STIL waveformtable information that the user API
//                  can use to communicate with the software system.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   04/28/03 1.0	   hcai    Created
//
//=============================================================================

#include <vector>
#include <string>
#include "CSCTM_TimingPerSignalInterface.h"

//##ModelId=3EB7F44F0183
/**
 Description:
 \n CSCWaveformTableInterface is the abstract class used to access middle
 timing information representing the STIL WaveformTable block.
 This class documents the contract between the user and the system for
 timing access.
*/
class CSCWaveformTableInterface{
public:
    virtual ~CSCWaveformTableInterface() {}

   //##ModelId=3EB7F44F030A
  /**
     Sets the specified period in the waveform table and programs it into the hardware.
     \par synopsis cscTester->Timing()->Wft()->setPeriod(const double period)
     \param [in] period - value to be programmed into the hardware.
     \arg UNIT - Seconds
     \arg MIN - 10ns
     \arg MAX - 327679ns
     \arg Resolution: 19.53125ps
     \return void 
     \pre The specified timing table and waveform table exist.
     \par Example 
     \code
     //set period of 10ns to the waveform table as well as to the hardware 
     cscTester->Timing("myTiming")->Wft("myWft")->setPeriod(10e-9);
     \endcode
  */   
  virtual void setPeriod(
                         // Description: Period value to be send down to the hardware
                         // Direction: Pass-In
                         // Unit: Seconds
                         // Min: 10ns
                         // Max: 327679ns
                         const double period) = 0;
  
   //##ModelId=3EB7F44F030D
  /**
     Gets the period value from the first compatible instrument in the system hardware 
     and updates the period value in the waveform table object.
     \par synopsis cscTester->Timing()->Wft()->getPeriod()
     \return double -  the period value 
     \arg UNIT Seconds
     \arg Resolution: 19.53125ps
     \pre The specified timing table and waveform table exist.
     \par Example 
     \code
     double period; 
     period = cscTester->Timing("myTiming")->Wft("myWft")->getPeriod(); 
     cout << "Period Value = " << period << endl; 
     \endcode

     Output: Period Value = 10e-9
  */  
  virtual double getPeriod() = 0;
  
  //  Creates a timing per signal object and adds it onto a waveform table object.
  // Attaches a signal to the signal list of the WFT and returns the pointer
  // to the added timing per signal object. If there a signal already
  // exists with the name, it displays a warning and returns a reference to the
  // existing object. The program continues. 
  //  Dependencies - None 
  // Description: The name of signal to be added
  // Direction: Pass-In
  // Unit:
  //virtual CSCTimingPerSignalInterface* addSignal(const std::string& name) = 0;

   //  The timing per signal object associated with the specified signal name
   // is released and removed from the signal list in the waveform table, provided
   // the signal name is found in the list. If it's not found, a warning gets
   // displayed. 
   //  Dependencies - This function assumes that the signal object already
   // exists in the signal list of the waveform table 
  // Description: The name of the signal object to be released.
  // Direction: Pass-In
  // Unit:
  // virtual void releaseSignal(const std::string& name) = 0;

  //##ModelId=3F13376601E0
  /**
     Gathers the names of all the signals defined in a waveform table block and
     returns them in a string vector container. The function will first 
     clear the container and then fill it with the signal names.
     \par Synopsis cscTester->Timing()->Wft()->getSignalNames(std::vector<std::string>& nameList)
     \param [out] nameList - a string vector to be filled with the signal names defined in the specified waveform table block.
     \return void
     \pre The specified timing table and waveform table exist.
     \par Example 
     \code
     vector<string> nameList;
     vector<string>::iterator iter; 
     cscTester->Timing("myTiming")->Wft("myWft")->getSignalNames(nameList);
     cout << "myTiming:myWft - "SignalNames: "; 
     for (iter = nameList.begin(); iter != nameList.end(); ++iter) {
       cout << *iter << " ";
     }
     cout << endl; 
     \endcode
    
     Output: myTiming:myWft - SignalNames: sig0 sig1 ...
  */
  virtual void getSignalNames(
                              // Description: The list of signal names in the waveform table object
                              // Direction: Pass-Out
                              std::vector<std::string>& nameList) const  = 0;
  
  //##ModelId=3EB7F44F031A
  /**
    Finds the timing per signal interface object with the specified name 
    and returns a pointer to that object. 
     \par synopsis cscTester->Timing()->Wft()->Signal(const std::string & name)
     \param [in] name - the name of the signal or signal group to be found.
     \return CSCTimingPerSignalInterface*
     \pre The specified timing table, waveform table and signal name or group must exist.
     \par Example 
     \code
     CSCTimingPerSignalInterface* perSignalTiming; 
     perSignalTiming = cscTester->Timing("myTiming")->Wft("myWft")->Signal("mySignal"); 
     perSignalTiming->Wfc("myWfc")->setTime(0, 12e-9);
     
     //or it can be used in combination as follows:
     cscTester->Timing("myTiming")->Wft("myWft")->Signal("mySignal" ->setTime(0, 12e-9);
     \endcode
  */
  virtual CSCTimingPerSignalInterface* Signal(
                                              // Description: The name of the timing per signal object whose reference
                                              // is to be returned
                                              // Direction: Pass-In
                                              const std::string &name) = 0;

  /** 
    Performs a period search on the first active site between the start and stop values with the
    resolution specified. It does this by finding a transition from PASS to FAIL or FAIL to PASS. 
    It can be binary or linear.
     \par Synopsis cscTester->Timing()->Wft()->search(CSCSearchParams srchParam, double from ...)
     \param [in] srchParam - the parameter to be searched.
        \arg SRCH_PERIOD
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
     \return double - the search result for the first active site. 
     If no transition was found it returns UNUSED_VALUE (999999999.9). 
     \pre The specified timing table, waveform table and signal name or group must exist.
     \par Example 
     \code
     double transition = cscTester->Timing("myTiming")->Wft("myWft")->search(SRCH_PERIOD, 25e-9, 125e-9, 5e-9, BINARY, FAIL, PASS);
     \endcode
   */
  virtual double search(
                        CSC::DMD::CSCSearchParams srchParam, 
                        double from, 
                        double to, 
                        double resolution, 
                        CSC::DMD::CSCSearchMethod srchMethod, 
                        CSC::DMD::CSCControlFlags firstPassFail, 
                        CSC::DMD::CSCControlFlags lastPassFail) = 0;

  /** 
    Performs a period search on each active site between the start and stop values with the
    resolution specified. It does this by finding a transition from PASS to FAIL or FAIL to PASS on each site. 
    It can be binary or linear.
    \par Synopsis cscTester->Timing()->Wft()->search(CSCSearchParams srchParam, double from ...)
    \param [in] srchParam - the parameter to be searched.
        \arg SRCH_PERIOD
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
    \param [out] result - a double vector where each element corresponds to a site. 
    If the site is not active, then its return value is set to UNUSED_VALUE (999999999.9).

    \return void
     \pre The specified timing table, waveform table and signal name or group must exist.
     \par Example 
     \code
     vector<double> siteResults;
     cscTester->Timing("myTiming")->Wft("myWft")->search(SRCH_PERIOD, 25e-9, 125e-9, 5e-9, LINEAR, OFF, PASS, siteResults);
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
                         std::vector<double> &result) = 0;

};
#endif
