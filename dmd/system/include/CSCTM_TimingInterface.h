#ifndef __TIMINGINTERFACE_H__
#define __TIMINGINTERFACE_H__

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
//   $Workfile: TimingInterface.h $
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
//   Description:   CSCTimingInterface class defines an abstract interface that
//                  represents the STIL timing block information that the user API
//                  can use to communicate with the software system.
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   04/28/03 1.0          hcai    Created
//   03/15/04 1.1          hcai    remove the API functions that are not perscribed
//                                 for the May delievery
//
//=============================================================================

#include <string>
#include <vector>
#include <iostream>
#include "CSCTM_WaveformTableInterface.h"

//##ModelId=3EB30F4D022D
/**
 Description:
 \n CSCTimingInterface is the abstract class with which the user can access the
 timing information represented in the STIL timing block.
 This class documents the contract between the user and the system for
 timing access.
*/
class CSCTimingInterface{
public:
    virtual ~CSCTimingInterface() {}

#ifndef DOXYGEN_SHOULD_SKIP_THIS
      //  This function sends all the timing data contained in specified timing object to the
   // hardware. 
   //  All the timing set up values contained in a timing block are sent    
   // into the hardware when this function gets invoked with the timing block name.
   // The data sent to the hardware is not displayed during this function call.
   // Dependencies - The timing block with the specified name must exist as a
   // run time object. This would require either a cscTester->createTiming()
   // call or that the object be created during compilation time. 
   /// \remarks concealed
   virtual void apply(const CSC::DMD::CSCApplyType type) = 0;
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

   //  This function reads back from the hardware all the data contained in the
   // specified timing block. 
   //  The data contained in the timing object with the specified name
   // is updated with the current value from the hardware. The values are not
   // displayed in the process. No notice is given of the changes made,
   // unless other APIs are invoked to view the data. 
   //  Dependencies - This function requires that the timing object reference
   // returned by the cscTester->Timing() function be a valid timing object. 
   
  //virtual void retrieve() = 0;

   //  Creates a waveformtable of the specified name and returns a reference to
   // the object. If the name specified is found in the lists of the waveform
   // table objects, the reference to the existent waveform table object
   // will be returned. No exception will be thrown. 
   //  Dependencies - This function requires only that a timing object exists in
   // which to create the waveformtable object. 
  // Description: The name of the waveform table object to be created
  // Direction: Pass-In
  // Unit: N/A
  //virtual CSCWaveformTableInterface* createWft(const std::string &name) = 0;

   //##ModelId=3EB30F50021B
  /**
     Returns the collection of all the waveform table names defined in a timing block.
     The function will first clear the container and then fill it with the waveform table names.
     \par synopsis cscTester->Timing()->getWftNames(std::vector<std::string>& nameList)
     \param [out] nameList - a string vector to be filled with the waveform table names defined in the specified timing block.
     \return void
     \pre The specified timing table exists.
     \par Example 
     \code
     std::vector<std::string> nameList; 
     std::vector<std::string>::iterator iter; 
     cscTester->Timing("myTiming") ->getWftNames(nameList); 
     cout << "myTiming - WFTNames: ";
     for (iter = nameList.begin(); iter != nameList.end(); ++iter) { 
       cout << *iter << " ";"
     } 
     cout << endl; 
     \endcode
     
     Output: myTiming - WFTNames: wft1 wft2 ...
  */
  virtual void getWftNames(
                           // Description: The list of names of exisiting waveform table objects
                           // Direction: Pass-Out
                           // Unit: N/A
                           std::vector<std::string>& nameList) const = 0;


  //##ModelId=3EB30F50021D
  /**
    Finds the waveform table object with the specified name and returns a pointer to that object. 
     \par synopsis cscTester->Timing()->Wft(const std::string & name)
     \param [in] name - the name of a Wft object to be returned.

     \return CSCWaveformTableInterface* - a reference to the specified waveform table object.
     \pre  The specified waveform table exists.
     \par Example 
     \code
     CSCWaveformTableInterface* wft; 
     wft = cscTester->Timing("myTiming") ->Wft("myWFT"); 
     wft->setPeriod(10e-9); 
     //or it can be used in combination as follows:
     cscTester->Timing("myTiming") ->Wft("myWFT") ->setPeriod(10e-9);
     \endcode
  */
  virtual CSCWaveformTableInterface* Wft(
                                         // Description:The list of signal names in the waveform table
                                         // object
                                         // Direction: Pass In
                                         const std::string &name) const = 0;
  
  /**
    Output the detailed timing data for a timing block to the specified output stream.
    \par synopsis cscTester->Timing()->showData(std::ostream& os)
    \param [in] os - the output stream to receive the timing data.
    \return void
    \pre The specified timing table exists.
    \par Example 
    \code
    cscTester->Timing("myTiming")->showData(cout);
    \endcode

    Output: The printed timing data is very detailed and too verbose to be shown here.
  */

  //##ModelId=3F2ED30703AC
  virtual void showData(std::ostream& os) = 0;
  
};

#endif
