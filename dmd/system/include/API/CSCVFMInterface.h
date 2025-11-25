//**************************************************************
//
//  Revision Information:
//
//  $Revision: 1 $
//  $Date:  06/24/03 4:30p $
//  $Author:    rtai $
//
//**************************************************************
//
//  $Workfile:   CSCVFMInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       07/18/03
//
//  Author:     Regine Tai
//
//  Description:    The header file of class CSCVFMInterface. 
//
//--------------------------------------------------------------
#ifndef INCLUDE_RTOM_CSCVFMINTERFACE_H_HEADER_INCLUDED_C0EA25C9
#define INCLUDE_RTOM_CSCVFMINTERFACE_H_HEADER_INCLUDED_C0EA25C9

#include <vector>
#include "CSCVFMPerSignalInterface.h"

//##ModelId=3F0F369C00BB
//##Documentation
/**
 The Virtual Fail Memory (VFM) interface class defines the interfaces allowing the user to access VFM APIs. 
 It is a pure abstract interface class which gets exposed and included in the end 
 user's test program to allow access to the VFM APIs.
*/
class CSCVFMInterface
{
 public:
     virtual ~CSCVFMInterface() {}

   //##ModelId=3F81A9BB00B0
   /**
      Acquires the fail status for all sites. It reads all the functional boards and constructs the failed site buckets in the VFM (Virtual
      Fail Memory). Each failed site has its own failure records associated with it.  This function should be called after a functional 
      test and before any other VFM API's.
      \par Synopsis cscTester->VFM()->acquireFailStatus()
      \return void
      \par Example:
      \code
      ...
      cscExec->Test()->func();
      cscTester->VFM()->acquireFailStatus() ;
      ...
      \endcode
   */ 
   virtual void acquireFailStatus() = 0;

   //##ModelId=3F0F393400BF
   /**
      Acquires the failed cycles, vector memory addresss, the corresponding failed signals, vector tags and cycle offsets
      from each functional board and constructs the failure records for each failed site. There are no detailed failure records 
      until acquireFailData() is invoked. The acquireFailStatus() function should be called prior to calling this function.
      After these two functions are called, the VFM get functions for the above mentioned data can be called.
      \par Synopsis cscTester->VFM()->acquireFailData()
      \return void
      \pre Dependencies - acquireFailStatus() called prior to this API.
      \par Example:
      \code
      ...
      // display the VFM 
      cscTester->VFM()->setCaptureDepth(64);
      ...
      cscExec->Test()->func();
      cscTester->VFM()->acquireFailStatus();
      cscTester->VFM()->acquireFailData();
    
      vector<unsigned int> failSites;
      vector<string> failSignals;
      unsigned int failCycle;
      unsigned int vmemAddr;
      unsigned int failSite;
      string vecTag;
      unsigned int cycleOffset;
      unsigned int loopNestLevel = 0; 
      vector<unsigned int> loopCountList;

      CSCVFMInterface *vfm = cscTester->VFM();
      vfm->getFailSites(failSites);
      for (unsigned int i = 0; i < failSites.size(); i++) {
        failSite = failSites[i];
 	    cout << "Fail Site: " << failSite; 
	    //Get fail data for this site
	    int failCount = vfm->getFailCount(failSite);
	    cout << "\tCount = " << failCount << endl;
	    for (unsigned int failIdx=0; failIdx < failCount; failIdx++) {
	    vfm->setIndex(failSite, failIdx);
	    failCycle = vfm->getCycleCount(failSite);
	    vmemAddr = vfm->getVmemAddress(failSite);
	    vecTag = vfm->getVectorTag(failSite);
	    cycleOffset = vfm->getCycleOffset(failSite);
	    cout << "\tCycle = " << failCycle << endl;
	    cout << "\tVmemAddr = " << vmemAddr << endl;
	    cout << "\tVector Tag = " << vecTag << endl;
	    cout << "\tCycle Offset = " << cycleOffset << endl;
	    cout << "Fail Signals = ";
	    vfm->getFailSignals(failSite, failSignals); 
	    for (int sigIdx= 0; sigIdx < failSignals.size(); sigIdx++) {
	        cout << failSignals[i] << " ";
	    }
	    cout << endl; 
        } 
        cscTester->VFM()->getLoopCounts(siteNum, loopCountList);
        vector<unsigned int>::iterator itr; 
        loopNestLevel = 0; 
        for (itr=loopCountList.begin(); itr != loopCountList.end(); ++itr) 
            cout << "The iteration of loop at loop level " << ++loopNestLevel << " is " << *itr << endl;  
        } 
      } 
      \endcode
      Output:
      \n Fail Site: 0  Count = 1
      \n      Cycle = 15
      \n      VmemAddr = 14
      \n      Vector Tag = 
      \n      Cycle Offset = 16
      \n      Fail Signals = sigA sigD 
      \n      The iteration of loop at loop level 1 is 0 
      \n      The iteration of loop at loop level 2 is 0 
   */ 
   virtual void acquireFailData() = 0;

   //##ModelId=3F15DEE2034F
   /**
      Returns a vector contining the failed site numbers. If no failures were detected, the returned vector is empty. 
      \par Synopsis cscTester->VFM()->getFailSites(std::vector<unsigned int> & siteList)
      \param[out] siteList: a vector containing the returned list of failed site numbers.
      \return void
      \pre Dependencies - acquireFailStatus() called prior to this API.
      \par Example:
      \code
      ...
      cscTester->VFM()->setCaptureDepth(64);
      ...
      cscExec->Test()->func();
      cscTester->VFM()->acquireFailStatus(); 

      vector<unsigned int> failSites;
      vector<unsigned int>::iterator iter;
      // get fail sites and print each failed site number
      cscTester->VFM()->getFailSites(failSites);
      cout << "Failed Sites: ";
      for (iter=failSites.begin(); iter != failSites.end(); ++iter) {
         cout << *iter << " ";
      }
      cout << endl;
      \endcode
      Output: Failed Sites: 2 5 etc...
    */ 
   virtual void getFailSites(
      std::vector<unsigned int> &siteList) = 0;

   //##ModelId=3F15F79F0236
   /**
      Returns the PASS/FAIL status for the specified site number. 
      \par Synopsis cscTester->VFM()->getSiteStatus(unsigned int siteNum)
      \param[in] siteNum: The desired site number
      \return CSCControlFlags Enum: 
      \arg PASS - If the site passed 
      \arg FAIL : If the site failed
      \pre Dependencies - acquireFailStatus() called prior to this API.
      \par Example:
      \code
      ...
      cscExec->Test()->func();
      cscTester->VFM()->acquireFailStatus(); 
      CSCControlFlags status = cscTester->VFM()->getSiteStatus(0); 
      if (status == FAIL) {
          cout << "Site 0: Failed" << endl;
      }
      \endcode
    */ 
   virtual CSC::DMD::CSCControlFlags getSiteStatus(
     unsigned int siteNum) = 0;

   //##ModelId=3F15DEE90395
   /**
      Returns the failure count for the specified site. It is the number of failures captured in the
      VFM during the last pattern burst. 
      If no failures were recorded, getFailCount returns 0. The fail count can be used to cycle through the
      failure records by calling setIndex() from 0 to getFailCount()-1; and calling the following API's:
      \n getCycleCount(); getVmemAddress(); getVectorTag(); getFailSignals(); getCycleOffset();      
      \n
      \n Note: The number of failures recorded by the VFM is limited by the setCaptureDepth() API.
      \par Synopsis cscTester->VFM()->getFailCount(unsigned int siteNum)
      \param[in] siteNum: The desired site number
      \return unsigned int - the number of failures
      \pre Dependencies - acquireFailStatus() called prior to this API.
      \par Example 
      \code
      cscTester->VFM()->setCaptureDepth(64);
      ...
      cscExec->Test()->func();
      cscTester->VFM()->acquireFailStatus(); 
      unsigned int failCount = cscTester->VFM()->getFailCount(0);
      ...
      \endcode
      \see setCaptureDepth()
    */ 
   virtual unsigned int getFailCount(
      unsigned int siteNum) = 0;

  
   //##ModelId=3F15DEEE031A
   /**
      Returns the cycle count of the failure number determined by the index specified in the last
      call to setIndex for the specified site number. 
      \n
      \n Note: Failure records in the VFM are sorted in increasing cycle count order.
      \par Synopsis cscTester->VFM()->getCycleCount(unsigned int siteNum)
      \param[in] siteNum: The site number
      \return unsigned int - the cycle count at the point of the failure 
      \pre Dependencies - acquireFailStatus() and acquireFailData() called prior to this API.
      \see Detailed example in acquireFailData()
   */ 
    virtual unsigned int getCycleCount(
      unsigned int siteNum) = 0;

   //##ModelId=3F15DF030361
   /**  
      Returns the vector memory address of the failure number determined by the index specified in the last
      call to setIndex for the specified site number. 
      \par Synopsis cscTester->VFM()->getVmemAddress(unsigned int siteNum)
      \param[in] siteNum: The site number
      \return unsigned int - returns the vector memory address 
      \pre Dependencies - The function should be called after acquireFailData() and setIndex(). 
      \see Detailed example in acquireFailData()
   */ 
   virtual unsigned int getVmemAddress(
      unsigned int siteNum) = 0;

   //##ModelId=3F15DF0800F1
   /**
      Returns a vector containing the signal names that failed for the failure determined by the index specified in the last
      call to setIndex for the specified site number. 
      \par Synopsis cscTester->VFM()->getFailSignals(unsigned int site, std::vector<std::string> & signalList)
      \param[in] site: The site number, ranging from 0 to the job site count.
      \param[out] signalList: a vector containing the returned list of failed signal names
      \return void
      \pre Dependencies - The function should be called after acquireFailData() and setIndex(). 
      \see Detailed example in acquireFailData()
    */ 
   virtual void getFailSignals(
      unsigned int site, 
      std::vector<std::string> &signalList) = 0;

   //##ModelId=3F184B9B0198
   /**
      Sets the index into the VFM failure records for the specified site number. This index setting is used
      by the following API's to determine which record to access:
      \n getCycleCount(); getVmemAddress(); getVectorTag(); getFailSignals(); getCycleOffset();
      \n
      \n Note: Failure records in the VFM are sorted in increasing cycle count order.

      \par Synopsis cscTester->VFM()->setIndex(unsigned int siteNumber, unsigned int index)
      \param[in] siteNumber The desired site number
      \param[in] index The index into the failed records in the VFM to retrieve data from.
      \return void
      \pre Dependencies - acquireFailStatus() and acquireFailData() called prior to this API.
      \see Detailed example in acquireFailData()
   */ 
   virtual void setIndex(
      // Description: The site number from 0 and up to job site count
      // Direction: Pass-In
      // Unit: N/A
      unsigned int siteNumber, 
       // Description: The index of failed records in the VFM.
      // Direction: Pass-In
      // Unit: N/A
      unsigned int index) = 0;

   /**
      Gets the current index into the recorded failures for the specified site number in the VFM. 
      The function gets the index value that was set by the last call to setIndex().
      \par Synopsis cscTester->VFM()->getIndex(unsigned int siteNum)
      \param[in] siteNum The site number, ranging from 0 to the job site count.
      \return unsigned int - index number into the failed records 
      \pre Dependencies - This function must be called after acquireFailData()
      \par Example
      \code
      ...
      cscTester->VFM()->setCaptureDepth(64);
      ...
      cscExec->Test()->func();

      // display the VFM 
      cscTester->VFM()->acquireFailStatus();
      cscTester->VFM()->acquireFailData();
      vector<unsigned int> failSites;
      unsigned int failSite;

      CSCVFMInterface *vfm = cscTester->VFM();
      vfm->getFailSites(failSites);
      for (unsigned int i = 0; i < failSites.size(); i++) {
        failSite = failSites[i];
	cout << "Max Fail Index for Site " << failSite << ": ";
	//Get fail data for this site
	int failCount = vfm->getFailCount(failSite);
	for (unsigned int failIdx=0; failIdx < failCount; failIdx++) {
	    vfm->setIndex(failSite, failIdx);
	}
	cout << vfm->getIndex(failSite) << endl;
      }
      \endcode
      Output:
      \n Max Fail Index for Site 0: 3
      \n Max Fail index for Site 2: 2
    */ 
   //##ModelId=3F2ED308019B
   virtual unsigned int getIndex(
      // Description: The site number, ranging from 0 to the job site count.
      // Direction: Pass-In
      // Unit: N/A
      unsigned int siteNum) = 0;

   /**
      Returns a vector containing the failed signal names for all failures that occurred at the specified site during
      the last pattern burst. 
      \par Synopsis cscTester->VFM()->getCumulativeFail(unsigned int site, std::vector<std::string> & signalList)
      \param[in] site The desired site number
      \param[out] signalList a vector containing the returned list of failed signal names
      \return void
      \pre Dependencies - acquireFailStatus() and acquireFailData() called prior to this API.
      \par Example 
      \code
      ...
      // display the VFM fail signals for each failing site
      vector<unsigned int> failSites;
      vector<string> failSignals;

      CSCVFMInterface *vfm = cscTester->VFM();
      vfm->setCaptureDepth(64);
      ...
      cscExec->Test()->func();

      // display the VFM 
      vfm->acquireFailStatus();
      vfm->acquireFailData();
      vfm->getFailSites(failSites);

      for (unsigned int i = 0; i < failSites.size(); i++) {
        failSite = failSites[i];
	cout << "Fail Site: " << failSite; 
	vfm->getCumulativeFail(failSite, failSignals);
	cout << "Fail Signals = ";
	for (int sigIdx= 0; sigIdx < failSignals.size(); sigIdx++) {
	    cout << failSignals[i] << " ";
	}
	cout << endl; 
      }
      \endcode
    */ 
   //##ModelId=40DCD86F029A
   virtual void getCumulativeFail(
      unsigned int site, 
      std::vector<std::string> &signalList) = 0;
   /**
   Sets the capture depth for all boards. Each board has its own fail history RAM. 
   The capture depth determines the number of failing cycles that can be stored
   for each board.
   \par Synopsis cscTester->VFM()->setCaptureDepth(unsigned int depth)
       \param[in] depth The capture depth of VFM 
       \return void
       \pre Default Conditions: Capture Depth is set to zero
       \par Example
       \code 
       cscTester->VFM()->setCaptureDepth(5); 
       \endcode
   */
   //##ModelId=40DCD86F03A8
   virtual void setCaptureDepth(
       // Description: The capture depth
       // Direction: Pass-In
       unsigned int depth) = 0;

   /**
      Gets the current setting of the capture depth. This is the maximum number of failures that the
      VFM will store.
      \par Synopsis cscTester->VFM()->getCaptureDepth()
       \return unsigned int - the capture depth set by the last call to setCaptureDepth()
       \pre Default Conditions: Capture Depth is set to zero
       \par Example 
       \code
       unsigned int depth = cscTester->VFM()->getCaptureDepth(); 
       \endcode
    */ 
   //##ModelId=40DCD8700060
   virtual unsigned int getCaptureDepth() = 0;
   /**
      Retrieves the per signal VFM object with the specified signal name or signal group. 
      The returned pointer can be used to access the CSCVFMPerSignalInterface API's.
      \par Synopsis cscTester->VFM()->Signal(const std::string & name)
      \param [in] name specified signal name or group
      \return CSCVFMPerSignalInterface* - returns the pointer for the Per Signal VFM object. 
      \par Example 
      \code
      CSCVFMPerSignalInterface *vfmSig;
      vfmSig = cscTester->VFM()->Signal("SignalA");
      \endcode
      Output: SignalA H/L
   */ 
   //##ModelId=4165EE380267
   virtual CSCVFMPerSignalInterface* Signal(
      // The signal name.
      const std::string &name) = 0;

   /**  
      Returns the vector tag name of the failure number determined by the index specified in the last
      call to setIndex for the specified site number. The Vector tag can be a pattern name, cross reference,
      beginning or end of a match loop, beginning or end of scan pattern (shift), beginning or end of APG pattern.
      \par Synopsis cscTester->VFM()->getVectorTag(unsigned int siteNum)
      \param[in] siteNum The site number
      \return std::string - the vector tag name
      \pre Dependencies - The function should be called after acquireFailData() and setIndex(). 
      \see Detailed example in acquireFailData()
   */ 
   virtual std::string getVectorTag(unsigned int siteNum) = 0;

   /**  
      Returns the cycle offset from the nearest vector tag name before the failure number determined 
      by the index specified in the last call to setIndex for the specified site number. 
      \par Synopsis cscTester->VFM()->getCycleOffset(unsigned int siteNum)
      \param[in] siteNum The site number
      \return unsigned int - the cycle offset relative to the previous vector tag.
      \pre Dependencies - The function should be called after acquireFailData() and setIndex(). 
      \see Detailed example in acquireFailData()
      \see getVectorTag()
   */
   virtual unsigned int getCycleOffset(unsigned int siteNum) = 0;

// The following are new and mainly for Deep Fail Capture and datalog support

   /**  
      Returns the iteration count of each nested loop count executed on current 
      index of the failed cycle. The size of the returned vector is the number 
      of nested loop levels. If the cycle is not in a loop, the vector
      size will be one and the value of the element will be 0. 
      \n Note: The values returned are zero-based
      \par Synopsis void cscTester->VFM()->getLoopCounts(unsigned int siteNum, vector<unsigned int>& loopCountList)
      \param[in] siteNum The site number.
      \param[out] loopCountList - the first element is the iteration of outermost loop. The second element
      is the next level of loop iteration for the current index of the failed cycle and so on.
      \return void
      \pre Dependencies - The function should be called after acquireFailData() and setIndex(). 
      \see Detailed example in acquireFailData()
   */
   virtual void getLoopCounts(unsigned int siteNum, std::vector<unsigned int>& loopCountList) = 0;

   /** 
      Sets the capture source for Virtual Fail Memory to either HRAM or DCM. 
      \n If set to HRAM, the maximum number of fails that can be captured is 64 per channel. 
      \n If set to DCM, the maximum number of fails that can be captured is 16Meg (DD1096-16) 
      or 32Meg (DD1096-32).
      \n If DCM mode is desired, it must be set prior to calling cscExec->func() or 
      \n cscExec->PatternExec()->execute(). In this case, the default capture range 
      \n is from the start of the pattern to the end of the pattern unless modified by 
      \n the cscTester->DCM->add() API. 
      \n Note: If cscTester->Seq()->start() is used to execute the pattern burst, the DCM  
      \n capture range must be defined in the test program prior to starting the sequencer 
      \n (i.e. there is no default). 
      \par Synopsis cscTester->VFM()->setCaptureSource(CSC::DMD::CSCCaptureSource captureSource)
       \param[in] captureSource
       \arg HRAM - History RAM 
       \arg DCM - Data Capture Memory
       \return void
       \pre Default Conditions: Capture source is from HRAM
       \par Example
       \code 
       #include <iomanip>
       #include <string>
       #include "CscDmd.h"
       using namespace std;

       // assume that the DC levels are setup already

       // setup the fail capture range
       vector<string> startLabel, endLabel;
       vector<CSCCaptureMode> captureMode;
       startLabel.push_back("FuncPattern0.FuncPattern0Start");
       endLabel.push_back("FuncPattern1.FuncPatternStop");
       captureMode.push_back(CAPTURE_FAILS);
       cscTester->DCM()->add("set1", startLabel, endLabel, "ch0_95", captureMode);
       cscTester->DCM()->enable("set1");
           
       // start the pattern burst
       cscTester->Seq()->setStartAddress("FuncPattern0");
       cscTester->Seq()->start();
       while (cscTester->Seq()->getRunStatus() == BUSY);

       // acquire fail data and write to a log file 
       vector<unsigned int> siteList, loopCountList; 
       vector<unsigned int>::iterator siteItr;
       vector<string> failSignals, signals; 
       vector<string>::iterator sigItr;
       int failCount, failCtr;
       CSCPatternMemoryInterface *patMemPtr = cscTester->PatternMemory();
       unsigned long long vMemAddr, startVmemAddr, vecAddr, patStartVmemAddr;
       CSCSequencerInterface *seq = cscTester->Seq();
       string patName, vecTag;
       char vecAddrStr[512];
       unsigned int cycleOffset=0, startCycle=0, cycleCount;
       int size =0 ;
       CSCCompareState actual, expected;
       vector<unsigned long long> cycleCountList;
       CSCControlFlags passFailResult;
       string tagName = "", prev_tagName = "";

       ofstream logFile;
       logFile.open("data.log");
       if (!logFile.is_open()) {
        cerr << "Log file open error" << endl;
        return(1);
       }

       CSCVFMInterface *vfm = cscTester->VFM();
       vfm->setCaptureSource(DCM); 
       vfm->setCaptureDepth(200);
       vfm->acquireFailData();
       vfm->getFailSites(siteList);
       for (siteItr = siteList.begin(); siteItr != siteList.end(); ++siteItr) {
        logFile << "Site " << *siteItr << " : " << endl;
        logFile << "Cumulative fail signals are : " ;
        vfm->getCumulativeFail(*siteItr, failSignals);
        for (sigItr = failSignals.begin(); sigItr != failSignals.end(); ++sigItr) {
            logFile << sigItr->c_str() << " ";
        }
        failCount = vfm->getFailCount(*siteItr);
        logFile << endl << "fail count = " << failCount << endl;
        logFile << endl;
        logFile << "----------------------------------------------------------------------------------------------------------------------------------" << endl;
        logFile.setf( ios::left);
        logFile << setw(10) << "Cycle";
        logFile << setw(15) << "VecMemAddr";
        logFile << setw(20) << "VecLocation";
        logFile << setw(35) << "VecTag";
        logFile << setw(10) << "CycOffset";
        logFile << setw(10) << "loopCount" << endl;
        logFile << "----------------------------------------------------------------------------------------------------------------------------------" << endl;
        for (failCtr=0; failCtr < failCount; failCtr++) {
            vfm->setIndex(*siteItr, failCtr);
            vMemAddr = vfm->getVmemAddress(*siteItr);
            patName = patMemPtr->getPatternNameAtAddress(vMemAddr);
            patStartVmemAddr = patMemPtr->getStartVmemAddress(patName);
            vecAddr = vMemAddr - patStartVmemAddr;
            sprintf(vecAddrStr, "%s:%d", patName.c_str(), vecAddr);
            tagName = vfm->getVectorTag(*siteItr);
            if (prev_tagName == "") {
                prev_tagName = tagName;
            }
            cycleOffset = vfm->getCycleOffset(*siteItr);
            vfm->getLoopCounts(*siteItr, loopCountList);
            if (vfm->getCaptureSource() == DCM) { // to calculate absolute cycle count for DCM mode
                // specify length in the following API to get better performance if the vector is in a loop
                cscTester->PatternMemory()->getCycleCounts(startVmemAddr, vMemAddr, cycleCountList, 2);
                if (cycleCountList.size() == 1) {
                    cycleCount = cycleCountList[0];
                } else if (cycleCountList.size() > 1) { // the vector is in a loop or repeat
                    if (tagName != prev_tagName) {
                        prev_tagName = tagName;
                        startCycle = cycleCountList[0];
                    }
                    cycleCount = startCycle + cycleOffset - 1;
                }
                logFile <<  setw(10) << dec << cycleCount;
            } else {
                logFile <<  setw(10) << dec << vfm->getCycleCount(*siteItr);
            }
            logFile << setw(15) << dec << vMemAddr;
            logFile << setw(20) << vecAddrStr;
            logFile << setw(35) << tagName;
            logFile << setw(10) << cycleOffset;
            switch (loopCountList.size()) {
            case 0: // no loops or repeats
                logFile << setw(10) << 1 << endl;
                break;
            case 1: // 1-level loop or repeat
                logFile << setw(10) << loopCountList[0] + 1 << endl;
                break;
            case 2: // 2-level nested loop
                logFile << setw(10) << loopCountList[0] + 1 << " , " << loopCountList[1] << endl;
                break;
            }
            vfm->getFailSignals(*siteItr, signals);
            size = 0;
            logFile << setw(25) << "             FailSignals:";
            for (sigItr = signals.begin(); sigItr != signals.end(); ++sigItr) {
                // use this API to get actual and expected data. For DCM mode, they both are unknown
                // users can use passFailResult to determine pass or fail
                vfm->Signal(*sigItr)->getMeasData(*siteItr, actual, expected, passFailResult);
                if (passFailResult == PASS) {
                    cout << "something wrong, it should get FAIL" << endl;
                }
                size = size + sigItr->size();
                if (size > 50) {
                    logFile << endl;
                    logFile << setw(25) << " ";
                    size = 0;
                }
                logFile << sigItr->c_str() << " ";
            }
            logFile << endl;
        } // end of fail count loop
      }  // end of site loop

       \endcode
   */
   virtual void setCaptureSource(CSC::DMD::CSCCaptureSource captureSource) = 0;


   /**
      Gets the current capture source setting from the Virtual Fail Memory
      \par Synopsis CSC::DMD::CSCCaptureSource cscTester->VFM()->getCaptureSource()
       \return CSC::DMD::CSCCaptureSource
       \arg HRAM - History RAM (first 64 vectors)
       \arg DCM - Data Capture Memory (deep)
       \pre Default Conditions: Capture source is from HRAM
       \par Example
       \code 
       if (cscTester->VFM()->getCaptureSource() == HRAM) {
       ..........
       } 
       \endcode
   */
   virtual CSC::DMD::CSCCaptureSource getCaptureSource() = 0;
};



#endif /* INCLUDE_RTOM_CSCVFMINTERFACE_H_HEADER_INCLUDED_C0EA25C9 */

