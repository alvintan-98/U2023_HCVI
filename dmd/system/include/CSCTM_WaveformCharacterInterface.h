#ifndef __WAVEFORMCHARACTER_H__
#define __WAVEFORMCHARACTER_H__
#include "CscDmdApi.h"
#include "CSCTM_DPIN96RawInterface.h"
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
//   $Workfile: WaveformCharacter.h $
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
//   Description:   CSCWaveformCharacterInterface class defines an abstract 
//                  interface that represents the STIL waveformcharacter information  
//                  with which the user API can communicate with the software system.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   04/28/03 1.0          hcai    Created
//
//=============================================================================


//##ModelId=3EB7F44F0144
/**
 Description:
 \n CSCWaveformCharacterInterface is the abstract class that the User uses to access
 WFC timing information representing the STIL WaveformCharacters.
 This class documents the contract between the user and the system for
 timing access.
*/

class CSCWaveformCharacterInterface{
public:
    virtual ~CSCWaveformCharacterInterface() {}

  //##ModelId=3EB7F44F026D
  /**
     Sets a timing edge placement of a specific STIL event number to the hardware. 
     \par synopsis cscTester->Timing()->Wft()->Signal()->Wfc()->setTime(const unsigned int eventNum, const double time)
     \param[in] eventNum - 0-based event number of the STIL events defined for the waveform character.
     \arg MIN - 0 
     \arg MAX - number of STIL events defined for the Wfc.
     \param[in] time - timing edge placement value to which the timing is to be adjusted.
     \arg UNIT - Seconds
     \arg MIN - 0ns
     \arg MAX - 4 times the period value
     \return void  
     \par Example

     \code
     cscTester->Timing("MyTiming")->Wft("MyWFT")->Signal("mySignal")->Wfc('0')->setTime(0, 10e-9);
     \endcode
  */ 
  virtual void setTime(
                       // Description: The 0-based event number of the stil events defined for
                       // the wavefor character.
                       // Direction: Pass In
                       // Min: 0 
                       // Max: number of stil events defined for the WFC.
                       //  
                       const unsigned int eventNum,
                       // Description: The timing edge placement value to adjust the
                       // timing to.
                       // Direction: Pass In
                       // Unit: Seconds
                       // Min: 0ns
                       // Max: 4xperiod value for DPIN96
                       const double time) = 0;
  
  //##ModelId=3EB7F44F0271
  /**
     Gets the timing edge placement specifed for the Waveform Character Interface object
     from the hardware.  It gets the first signal of the first site that is 
     associated with the signal or signal group.
     \par synopsis cscTester->Timing()->Wft()->Signal()->Wfc()->getTime(const unsigned int eventNum)
     \param[in] eventNum - 0-based event number of the STIL events defined for the waveform character.
     \arg MIN - 0 
     \arg MAX - number of STIL events defined for the Wfc.
     \return double -  the timing edge placement value for the event.
     \arg UNIT - Seconds
     \arg MIN - 0ns
     \arg MAX - 4 times the period value
     \par Example 

     \code
     double eventTime = cscTester->Timing("MyTiming")->Wft("MyWFT")->Signal("mySignal")->Wfc('0')->getTime(1);
     \endcode
  */ 
  virtual double getTime(
                         // Description: The 0-based event number of the stil events defined for
                         // the wavefor character.
                         // Direction: Pass In
                         // Min: 0 
                         // Max: number of stil events defined for the WFC.
                         //  
                         const unsigned int eventNum) = 0;
  
  //##ModelId=400DDC7B0013
  /**
     Gets the event type for the Waveform Character Interface object.
     \par synopsis cscTester->Timing()->Wft()->Signal()->Wfc()->getEvent(const unsigned int eventNum)
     \param [in] eventNum - 0-based event number of the STIL events defined for the waveform character.
     \arg MIN - 0 
     \arg MAX - number of STIL events defined for the Wfc.
     \return std::string - the event type string for the event number. 
     \par Example 

     \code
     CSCWaveformCharacterInterface* wfc = cscTester->Timing("MyTiming")->Wft("MyWFT")->Signal("mySignal")->Wfc('0');
     std::string event = wfc->getEvent(0);
     cout << "Event 0: " << event << endl;
     std::string event = wfc->getEvent(1);
     cout << "; Event 1: " << event << endl;
     std::string event = wfc->getEvent(2);
     cout << "; Event 2: " << event << endl;
     \endcode
     
     Output: Event 0: P; Event 1: D Event 2: U
     */ 
  virtual std::string getEvent(
                               // Description: The 0-based event number of the stil events defined for
                               // the wavefor character.
                               // Direction: Pass In
                               // Min: 0 
                               // Max: number of stil events defined for the WFC.
                               //  
                               const unsigned int eventNum) const = 0;
  
  //##ModelId=400DDC7B0031
  /**
     Gets the total number of events for the Waveform Character Interface object.
     \par synopsis cscTester->Timing()->Wft()->Signal()->Wfc()->getNumberOfEvents()
     \return unsigned int - total number of events defined for the specified waveform character 
     \par Example 

     \code
     unsigned int numEvents = cscTester->Timing("MyTiming")->Wft("MyWFT")->Signal("mySignal")->Wfc('0')->getNumberOfEvents();
     cout << numEvents << endl;
     \endcode
     
     Output: 2
     */ 
  virtual unsigned int getNumberOfEvents() const = 0;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
  //##ModelId=417E972B0300
  /**
    Returns a pointer to the DPIN96Raw object for the Waveform Character Interface object
    which gives the user access to the more hardware oriented timing functions.
     \par synopsis cscTester->Timing()->Wft()->Signal()->Wfc()-DPIN96Raw()
     \return CSCDPIN96RawInterface*
     \par Example 

     \code
     CSCDPIN96RawInterface* rawTiming;
     rawTiming = cscTester->Timing("myTiming")->Wft("myWFT")->Signal("mySignal")->Wfc('0')->DPIN96raw();
     double edge0 = rawTiming->getEdgePlacement(0);
     cout << edge0 << endl;
     \endcode

     Output: 120e-9

     */ 
   virtual CSCDPIN96RawInterface* DPIN96Raw() = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */
 
  //##ModelId=4063714D0288
  /** 
    Performs a time edge search on the first active site between the start and stop values with the
    resolution specified. It does this by finding a transition from PASS to FAIL or FAIL to PASS. 
    It can be binary or linear, by group or by individual signal.
     \par synopsis cscTester->Timing()->Wft()->Signal()->Wfc()->search(CSCSearchParams srchParam, double from ...)
     \param [in] srchParam - the parameter to be searched.
         \arg SRCH_TIME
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
        \n if firstPassFail is set to OFF, return the first 
	PASS point if the first transition is FAIL to PASS, 
	otherwise return the last PASS point if the first transition is PASS to FAIL.
     \arg FAIL
        \n if firstPassFail is set to PASS, return first FAIL point.
        \n if firstPassFail is set to FAIL, return last FAIL point.
        \n if firstPassFail is set to OFF, return the first 
	FAIL point if the first transition is PASS to FAIL, 
	otherwise return the last FAIL point if the first transition is FAIL to PASS.
     \param[in] eventNum - 0-based event number of the STIL events defined for the waveform character.
     \return double - the search result for the first active site.
     If no transition was found it returns UNUSED_VALUE (999999999.9).
     \par Example 

     \code
     // must set the start address for the search routine
     cscTester->Seq()->setStartAddress("dpinFuncTest"); // or call cscExec->PatternExec()->execute() or cscExec->func()
     double transition = cscTester->Timing("myTiming")->Wft("myWft")->Signal("outs")->Wfc("H")->search(SRCH_TIME, 25e-9, 125e-9, 5e-9, BINARY, FAIL, PASS, 0);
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
                        int eventNum) = 0;


  /** 
    Performs a time edge search on each active site between the start and stop values with the
    resolution specified. It does this by finding a transition from PASS to FAIL or FAIL to PASS on each site. 
    It can be binary or linear, by group or by individual signal.
    \par Synopsis cscTester->Timing()->Wft()->Signal->Wfc()->search(CSCSearchParams srchParam, double from ...)
    \param [in] srchParam - the parameter to be searched.
         \arg SRCH_TIME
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
        \n if firstPassFail is set to OFF, result will be set to the first 
	PASS point if the first transition is FAIL to PASS, otherwise set 
	the result to the last PASS point if the first transition is PASS to FAIL.
    \arg FAIL
        \n if firstPassFail is set to PASS, result will be set to the first FAIL point.
        \n if firstPassFail is set to FAIL, result will be set to the last FAIL point.
        \n if firstPassFail is set to OFF, result will be set to the first 
	FAIL point if the first transition is PASS to FAIL, otherwise set 
	the result to the last FAIL point if the first transition is FAIL to PASS.
    \param[in] eventNum - 0-based event number of the STIL events defined for the waveform character.
    \param [out] result - a double vector where each element corresponds to a site. 
    If the site is not active, then its return value is set to UNUSED_VALUE(999999999.9).

    \return void
     \par Example 

     \code
     vector<double> siteResults;
     // must set the start address for the search routine
     cscTester->Seq()->setStartAddress("dpinFuncTest"); // or call cscExec->PatternExec()->execute() or cscExec->func()
     cscTester->Timing("myTiming")->Wft("myWft")->Signal("outs")->Wfc("H")->search(SRCH_TIME, 25e-9, 125e-9, 5e-9, BINARY, FAIL, PASS, 1, siteResults);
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
                      int eventNum,
                      std::vector<double> &result) = 0;
  
};


#endif
