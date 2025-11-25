#ifndef __HISTORYRAMINTERFACE_H__
#define __HISTORYRAMINTERFACE_H__

//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 07/20/06 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CSCHR_HistRAMInterface.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2006
//
//   Version:       1.0
//
//   Date:          July, 20, 2006
//
//   Author:        Hanna Cai
//
//   Description:   CSCHistRAMInterface class defines an abstract interface
//                  to the user for accessing the history RAM features 
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   07/20/06 1.0          hcai    Created
//
//=============================================================================

#include "CscDmdApi.h"
#include <string>
#include <vector>
#include <iostream>
#include "CSCBasicTypes.h"

/**
 Description:
 \n CSCHistRAMInterface is the abstract class through which the user can 
 \n access the functionality of the history RAM in the timing ASIC
*/
class CSCHistRAMInterface{
public:
    virtual ~CSCHistRAMInterface() {}

  /**
    To set the History RAM storage mode. 
    \par Synopsis cscTester->HistRAM()->setStorageMode(const unsigned int mode)
    \param[in] mode - The Storage mode to set.
	\arg CAPTURE_ALL - Store all tester cycles to History RAM up to 63 cycles.
    \arg CAPTURE_FAILS - only teser cycles with a strobe failure are stored to History RAM.
    \arg CAPTURE_TAGGED - Only tester cycles with store this vector(STV) bit in the URAMs are stored.
    \arg CAPTURE_TAGGED_AND_FAILS - Store cycles which are tagged and fail. 
    \return void
    \par Example
    \code
    // Store cycles which are tagged and with a strobe failure.
    cscTester->HistRAM()->setStorageMode(CAPTURE_TAGGED_AND_FAILS);
    \endcode
   */
   virtual void setStorageMode(const CSC::DMD::CSCCaptureMode  mode) = 0;
   
   /**
    To get the History RAM storage mode. 
    \par Synopsis cscTester->HistRAM()->getStorageMode()
    \return CSC::DMD::CSCCaptureMode - storage mode
    \par Example
    \code
    // Store cycles which are tagged and with a strobe failure.
    unsigned int mode;
    if(cscTester->HistRAM()->getStorageMode()==CAPTURE_TAGGED)
	  std::cout << "the History RAM storage mode is " << "CAPTURE_TAGGED"<< std::endl; 
    \endcode
   */
   virtual CSC::DMD::CSCCaptureMode getStorageMode()=0;


   /**
    To enable the arm event by programming resource with specified value. 
    After the arm event is set, the History RAM stores data.
    \par Synopsis cscTester->HistRAM()->setArmControl(CSC::DMD::CSCHistArm arm, unsigned long long value)
    \param[in] arm - set the target arm event
	  \arg HIST_ARM_LC0        // arm upon loop counter 0 reaching setup value
	  \arg HIST_ARM_LC1        // arm upon loop counter 1 reaching setup value
	  \arg HIST_ARM_LC2        // arm upon loop counter 2 reaching setup value
	  \arg HIST_ARM_LC3        // arm upon loop counter 3 reaching setup value
	  \arg HIST_ARM_URAM_ADDR  // arm upon uram address reaching setup value
	  \arg HIST_ARM_RPT        // arm upon repeat counter reaching setup value
	  \arg HIST_ARM_CCTR       // arm upon cycle counter reaching setup value
	  \arg HIST_ARM_ADDR_M     // arm upon address M reaching setup value
	  \arg HIST_ARM_ADDR_N     // arm upon address N reaching setup value
	  \arg HIST_ARM_DATA_M     // arm upon data M reaching setup value
	  \arg HIST_ARM_DATA_N     // arm upon data N reaching setup value 
		\param[in] value - 64 bits value for the arm event register specified by arm
    \return void
    \par Example
    \code
    // Set arm control before pattern burst.
    // Set value for arm event with uram_address to be 1
    cscTester->HistRAM()->setArmControl(HIST_ARM_URAM_ADDR, 1);
    //Set value for arm event with main_data to be 0x5555
    cscTester->HistRAM()->setArmControl(HIST_ARM_DATA_M, 0x5555);
    \endcode
   */
   virtual void setArmControl(CSC::DMD::CSCHistArm arm, unsigned long long value) = 0;
   
   /**
      Retrieves the list of arm events with the arm register programmed values.
    \par Synopsis cscExec->HistRAM()->getArmControl(std::map<unsigned int, unsigned long long>& armCtl)
    \param [out] arm_en;
    \param [out] arm_val;
    \return void
    \par Example 
    \code
    unsigned int j=0;
    std::vector< CSC::DMD::CSCHistArm > arm_en;
    std::vector<unsigned long long > arm_val;
    std::vector <CSC::DMD::CSCHistArm>::iterator posArm;
    std::vector <unsigned long long>::iterator posVal;

    cscTester->HistRAM()->getArmControl(arm_en, arm_val); 
    for (j=0, posArm = arm_en.begin(),posVal=arm_val.begin(); posArm != arm_en.end(); ++posArm,++posVal,++j)
    {
        std::cout << "arm event: at j= "<<j <<"with arm_en="<<*posArm << "and with value="<< *posVal << std::endl;
    }
    \endcode
   */ 
   virtual void getArmControl( std::vector< CSC::DMD::CSCHistArm >& arm_en, 
                               std::vector<unsigned long long>&  arm_val) = 0;  

  /**
    To enable the trigger event by programming the resource with specified value. 
    Once armed, a trigger event will cause the History RAM to stop storing data after Stop Cycle counter cycles.
    \par Synopsis cscTester->HistRAM()->setTrigControl(CSC::DMD::CSCHistTrig trig, unsigned long long value)
    \param[in] trig - set the target trigger event
    \arg HIST_TRIG_LC0        // trigger upon loop counter 0 reaching setup value
    \arg HIST_TRIG_LC1        // trigger upon loop counter 1 reaching setup value
    \arg HIST_TRIG_LC2        // trigger upon loop counter 2 reaching setup value
    \arg HIST_TRIG_LC3        // trigger upon loop counter 3 reaching setup value
    \arg HIST_TRIG_URAM_ADDR  // trigger upon uram address reaching setup value
    \arg HIST_TRIG_RPT        // trigger upon repeat counter reaching setup value
    \arg HIST_TRIG_CCTR       // trigger upon cycle counter reaching setup value
    \arg HIST_TRIG_ADDR_M     // trigger upon address M reaching setup value
    \arg HIST_TRIG_ADDR_N     // trigger upon address N reaching setup value
    \arg HIST_TRIG_DATA_M     // trigger upon data M reaching setup value
    \arg HIST_TRIG_DATA_N     // trigger upon data N reaching setup value 
    \arg HIST_TRIG_SF         // trigger on any one of all chan fails
    \param[in] value - 64 bits value for the trigger event register specified by trig
    \return void
    \par Example
    \code
    // Need to set trigger control before pattern burst
    // Set value for trigger event with loop counter 0 to be 10
    cscTester->HistRAM()->setTrigControl(HIST_TRIG_LC0, 10);
    //Set trigger event on any one of all channel fails
    cscTester->HistRAM()->setTrigControl(HIST_TRIG_SF, 0); //The value does not have effect 
    \endcode
   */
   virtual void setTrigControl(CSC::DMD::CSCHistTrig trig, unsigned long long value) = 0;

   /**
      Retrieves the list of trigger events with the trigger register programmed values.
      \par Synopsis cscExec->HistRAM()->getTrigControl(std::map<unsigned int, unsigned long long>& trigCtl)
      \param [out] trig_en;
      \param [out] trig_val;
      \return void
      \par Example 
      \code
      unsigned int j=0;
      std::vector< CSC::DMD::CSCHistTrig > trig_en;
      std::vector<unsigned long long > trig_val;
      std::vector <CSC::DMD::CSCHistTrig>::iterator posTrig;
      std::vector <unsigned long long>::iterator posVal;
   
      cscTester->HistRAM()->getTrigControl(trig_en, trig_val); 
      for (j=0, posTrig = trig_en.begin(),posVal=trig_val.begin(); posTrig != trig_en.end(); ++posTrig,++posVal,++j)
      {
          std::cout << "Trig event: at j= "<< j <<"with trig_en="<<*posTrig << "and with value="<< *posVal << std::endl;
  
      }
      \endcode
   */ 
   virtual   void getTrigControl( std::vector< CSC::DMD::CSCHistTrig >& trig_en, 
                                  std::vector<unsigned long long>&  trig_val)=0;  

  
   /**
    Set the Stop Cycle Counter value. 
    \par Synopsis cscTester->HistRAM()->setStopCounter(unsigned int stopCounter)
    \return void
    \par Example
    \code
    cscTester->HistRAM()->setStopCounter(63);
    \endcode
   */
   virtual void setStopCounter(unsigned int stopCounter) = 0;

   /**
    Returns the Stop Cycle Counter value. 
    \par Synopsis cscTester->HistRAM()->getStopCounter()
    \return - the Stop Cycle Counter value
    \par Example
    \code
    unsigned int stopCounter;
    stopCounter=cscTester->HistRAM()->getStopCounter();
    std::cout << "the Stop Cycle Counter value="<< stopCounter << std::endl; 
    \endcode
   */
   virtual  unsigned int getStopCounter() = 0;

   /**
    Reset arm and trigger control to be the default condition, arming and trigger on the first cycle
    with Stop Cycle Counter =63.
    \par Synopsis cscExec->HistRAM()->resetArmTrig()
    \return void
   */
   virtual void resetArmTrig() = 0;
 
   /**
    Reset DCM to do DC/FC/Both.
    \par Synopsis cscExec->HistRAM()->setDCMQualifyMode(csc::UINT32 mode)
    \return void
   */
   virtual void setDCMQualifyMode(csc::UINT32 mode) = 0;

};
#endif
