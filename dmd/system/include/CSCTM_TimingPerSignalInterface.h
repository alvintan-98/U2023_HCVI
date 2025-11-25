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
//   $Workfile: CSCTM_TimingPerSignalInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          July, 02, 2003
//
//   Author:        Hanna Cai
//
//   Description:   CSCTimingPerSignalInterface is an abstract class that exposes
//                  the functions used to get per-signal timing structures.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   07/02/03 1.0          hcai    Created
//
//=============================================================================

#ifndef __CSCTM_TIMINGPERSIGNALINTERFACE_H__
#define __CSCTM_TIMINGPERSIGNALINTERFACE_H__

#include <vector>
#include "CSCTM_WaveformCharacterInterface.h"

//##ModelId=3F0B608C020C
/**
 Description:
 \n CSCTimingPerSignalInterface is the abstract class with which the user can access the
 \n signal timing information represented in the STIL timing block.
 \n This class documents the contract between the user and the system for
 \n signal timing access.
*/
class CSCTimingPerSignalInterface{
public: 
    virtual ~CSCTimingPerSignalInterface() {}

  //##ModelId=400DDC7903BD
  /**
    Gathers the names of all the waveform characters defined for a signal 
    in a waveform table block and returns them in a string vector container.
    The function will first clear the container and then fill it with the 
    waveform characters.
     \par synopsis cscTester->Timing()->Wft()->Signal()->getWfcNames(std::vector<char>& nameList)
     \param [out] nameList - a char vector to be filled with the waveform characters defined
     for the specified signal in the waveform table.
     \return void
     \par Example 

     \code
     vector<char> nameList; 
     vector<string>::iterator iter; 
     cscTester->Timing("myTiming")->Wft("myWFT")->Signal("mySignal")->getWfcNames(nameList); 
     cout << "myTiming:myWft:mySignal - Wfc: ";
     for (iter = nameList.begin(); iter != nameList.end(); ++iter) { 
       cout << *iter << " ";
     }
     cout <<  endl;
     \endcode

     Output: myTiming:myWft:mySignal - Wfc: 0 1 ...
  */ 
  virtual void getWfcNames(
                           // Description: The list of waveform character names in the waveform
                           // table object
                           // Direction: Pass-Out
                           std::vector<char>& nameList) const = 0;
  
  //##ModelId=3F0B608E0204
  /**
    Finds the waveform character interface object with the specified name 
    and returns a pointer to that object. 
     \par synopsis cscTester->Timing()->Wft()->Signal()->Wfc(const char wfc)
     \param [in] wfc - the waveform character to be found.
     \return CSCWaveformCharacterInterface*
     \par Example

     \code
     CSCWaveformCharacaterInterface* wfc; 
     wfc = cscTester->Timing("MyTiming")->Wft("MyWft")->Signal("sig1")->Wfc('0');
     wfc->setTime(0, 12e-9); 
     \endcode
  */
  virtual CSCWaveformCharacterInterface* Wfc(
                                             // Description: The actual waveform character that identified the
                                             // waveform character object.
                                             // Direction: Pass-In
                                             const char wfc) const = 0;
};

#endif
