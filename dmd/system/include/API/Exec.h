//*****************************************************************************
//
//  $Workfile: Exec.h $
//
//-----------------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
// All rights reserved
//
// @Author: Regine Tai
// @Version:
//*****************************************************************************
#ifndef INCLUDE_EXEC_H
#define INCLUDE_EXEC_H

#include "CSCBinInterface.h"
#include "CSCBinDefsInterface.h"
#include "CSCBinMapInterface.h"
#include "CSCDatalogInterface.h"
#include "OverrideInterface.h"
#include "TestInterface.h"
#include "CmdInterface.h"
#include "SiteCtrlInterface.h"
#include "ShmooInterface.h"
#include "CSCSpecInterface.h"
#include "CSCSelectorInterface.h"
#include "CSCPatternExecInterface.h"
#include "CSCPatternBurstInterface.h"
#include "UserFlagInterface.h"
#include "CSCProductionInterface.h"
#include "CSCRobotInterface.h"
#include "CSCSummaryInterface.h"
#include "CSCDisplayInterface.h"
#include "CSCTestMethodInterface.h"
#include "CSCTestObjectInterface.h"
#include "CSCTestFlowInterface.h"
#include "CSCPerTestFlowInterface.h"
#include "CSCJobInterface.h"
#include "CSCProfileInterface.h"
#include "CSCGlobalSpecInterface.h"

/**
     This class is the top level of the cscExec API heirarchy.
     It is a singleton class and can be instantiated only once at EOT.
 */    
class CSCExec {
    public:
#ifndef DOXYGEN_SHOULD_SKIP_THIS
        ~CSCExec();

   static CSCExec* getInstance();
#endif /* DOXYGEN_SHOULD_SKIP_THIS */

   /**
    Returns a pointer to the Datalog object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->Datalog()
    \return CSCDatalogInterface *
    \par Example 
    CSCDatalogInterface *dlog = cscExec->Datalog(); 
    */
   CSCDatalogInterface* Datalog(); 
   
   /**
    Returns a pointer to the Bin object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->Bin()
    \return CSCBinInterface *
    \par Example 
    CSCBinInterface *bin = cscExec->Bin(); 
    */
    CSCBinInterface* Bin();

    /**
     Returns the Bin Defs object pointer. It can access all soft bin
     information (bin name, bin number, and bin attribute.)
     \par Synopsis cscExec->BinDefs()
     \return CSCBinDefsInterface *
     \par Example
     CSCBinDefsInterface *bindef = cscExec->BinDefs();
    */
     CSCBinDefsInterface *BinDefs();

     /**
      Returns the Bin Map object pointer. It can access all bin map
      information, which include the hard bin number.
      \par Synopsis cscExec->BinMap()
      \return CSCBinMapInterface *
      \par Example
      CSCBinMapInterface *binmap = cscExec->BinMap();
     */
      CSCBinMapInterface *BinMap();

    /**
     Returns a pointer to the Sites object where the user can access the branch functions.
     There can be only one such object per program session.
     \par Synopsis cscExec->Sites()
     \return CSCSiteCtrlInterface *
     \par Example 
     CSCSiteCtrlInterface *sites = cscExec->Sites(); 
    */
   CSCSiteCtrlInterface* Sites();

   /**
    Returns a pointer to the Test object where the user can access the Test branch functions.
    There can be only one such object per program session.
    The tests involved include functional tests, pin pmu tests, pmu tests, DPS tests, VIS tests
    variable tests etc. Each test has its own attributes, such as test number and test name.
    The Test API's do not do the "setup", they only "run" the test.
    \par Synopsis cscExec->Test()
    \return CSCTestInterface *
    \par Example 
    CSCTestInterface *test = cscExec->Test(); 
   */
   CSCTestInterface* Test();

   /**
    Returns a pointer to the Cmd object where the user can access the branch functions.
    There can be only one such object per program session.
    Commands involved include all user customizable command APIs. 
    \par Synopsis cscExec->Cmd()
    \return CSCCmdInterface *
    \par Example 
    CSCCmdInterface *cmd = cscExec->Cmd(); 
   */
   CSCCmdInterface* Cmd();

   /**
    Returns a pointer to the Override object where the user can access the branch functions.
    There can be only one such object per program session.
    Commands involved include all the override options. 
    \par Synopsis cscExec->Override()
    \return CSCOverrideInterface *
    \par Example 
    CSCOverrideInterface *override = cscExec->Override(); 
   */
   CSCOverrideInterface* Override();
   /**
    Returns a pointer to the Shmoo object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->Shmoo()
    \return CSCShmooInterface *
    \par Example 
    CSCShmooInterface *shmoo = cscExec->Shmoo();
   */
   CSCShmooInterface* Shmoo();

   /**
    Returns a pointer to the specified Spec object where the user can access the branch functions.
    \par Synopsis cscExec->Spec(const std::string &name)
    \param[in] name - spec name from STIL file
    \return CSCSpecInterface *
    \par Example 
    \code
    // Will only look for "fast_fast" in the spec block named "MySpec"
    std::vector<std::string> names;
    CSCSpecInterface *spec = cscExec->Spec("MySpec");
    spec->Category("fast_fast")->getVariableNames(names);
    \endcode
   */
   CSCSpecInterface * Spec(const std::string &name) const;

   /**
    Return a pointer to the complete Spec object where the user can access the branch functions.
    Using this API, the category name will be searched for in all the Spec block names.
    \par Synopsis cscExec->Spec()
    \return CSCSpecInterface * 
    \par Example
    \code
    // Will find "fast_fast" in any spec block loaded with the Job
    std::vector<std::string> names;
    cscExec->Spec()->Category("fast_fast")->getVariableNames(names);
    \endcode
   */
   CSCSpecInterface * Spec() const;

   /**
    Returns a pointer to the Global Spec object where the user can access the branch functions.
    \par Synopsis cscExec->GlobalSpec()
    \return CSCGlobalSpecInterface *
    \par Example 
    \code
    std::vector<std::string> names;
    CSCGlobalSpecInterface *spec = cscExec->GlobalSpec("MyGlobalSpec");
    spec->Category("fast_fast")->getPatternVariableNames(names);
    \endcode
   */
   CSCGlobalSpecInterface * GlobalSpec() const;

   /**
    Returns a pointer to the specified Selector object where the user can access the branch
    functions.
    \par Synopsis cscExec->Selector(const std::string &name)
    \param[in] name - selector name from STIL file
    \return CSCSelectorInterface *
    \par Example
    CSCSelectorInterface *selector = cscExec->Selector("FastFast");
   */
   CSCSelectorInterface *Selector(const std::string &name) const;

   /**
    Returns a pointer to the specified PatternExec object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->PatternExec()
    \param[in] name - pattern exec name from STIL file
    \return CSCPatternExecInterface *
    \par Example 
    CSCPatternExecInterface *patExec = cscExec->PatternExec("myExec");
   */
   CSCPatternExecInterface * PatternExec(const std::string &name) const;

   /**
    Returns a pointer to the specified PatternBurst object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->PatternBurst()
    \param[in] name - pattern burst name from STIL file
    \return CSCPatternBurstInterface *
    \par Example 
    CSCPatternBurstInterface *patBurst = cscExec->PatternBurst("myBurst");
   */
   CSCPatternBurstInterface * PatternBurst(const std::string &name) const;

   /**
      Returns the name of the last PatternExec that was run by the test program using the cscExec->PatternExec()->execute() API.
      \par Synosis cscExec->getCurrentPatternExecName()
      \return std::string - name of the PatternExec from STIL file
   */
   std::string getCurrentPatternExecName() const;

   /**
      Returns the names of all the PatternExec's
      \par Synosis cscExec->getPatternExecNames(std::vector<std::string>& nameList)
      \return std::string - names of the PatternExec's from STIL file
   */
   void getPatternExecNames(std::vector<std::string>& nameList) const;

   /**
    Returns a pointer to the UserFlag object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->UserFlagInterface()
    \return CSCUserFlagInterface *
    \par Example 
    CSCUserFlagInterface *userFlag = cscExec->UserFlag();
   */
   CSCUserFlagInterface *UserFlag() const;

   /**
    Returns a pointer to the Production object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->Production()
    \return CSCProductionInterface *
    \par Example 
    CSCProductionInterface *production = cscExec->Production();
   */
   CSCProductionInterface *Production() const;

   /**
    Returns a pointer to the Robot object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->Robot()
    \return CSCRobotInterface *
    \par Example 
    CSCRobotInterface *robot = cscExec->Robot();
   */
   CSCRobotInterface *Robot() const;

   /**
    Returns a pointer to the summary object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->Summary()
    \return CSCSummaryInterface *
    \par Example
    CSCSummaryInterface *sumIF = cscExec->Summary();
   */
   CSCSummaryInterface *Summary() const;

   /**
    Returns a pointer to the display object where the user can access the branch functions.
    \par Synopsis cscExec->Display()
    \return CSCDisplayInterface *
    \par Example
    CSCDisplayInterface *displayIF = cscExec->Display();
   */
   CSCDisplayInterface *Display() const;

/**
    Returns a pointer to the job object where the user can access the branch functions.
    \par Synopsis cscExec->Job()
    \return CSCJobInterface *
    \par Example
    CSCJobInterface *jobIF = cscExec->Job();
   */
   CSCJobInterface *Job() const;

#ifndef DOXYGEN_SHOULD_SKIP_THIS
   /**
    Returns a pointer to the TestMethod object where the user can access the test method functions.
    \par Synopsis cscExec->TestMethod()
    \return CSCTestMethodInterface *
   */
   CSCTestMethodInterface *TestMethod() const;

  /**
     Fills the given container of strings with the names of all the test
     objects.
     This function clears the string vector parameter, if necessary, and adds
     the test object names to the list.
     \par synopsis cscExec->getTestObjectNames(std::vector<std::string>& nameList)
     \param [out] nameList - container to receive the names of the test objects.
     \return nothing
     \par Example 
     \code
     vector<string>::iterator iter; vector<string> myNameList; 
     cscExec->getTestObjectNames(myNameList); 
     for(iter = myNameList.begin(); iter != myNameList.end(); ++iter) { 
       cout << *iter;
     }
     cout << endl; 
     \endcode
    
     Output: MyObject1 MyObject2 ...
  */
   void getTestObjectNames(std::vector<std::string>& nameList) const;

   /**
    Returns a pointer to the specified TestObject where the user can access the branch functions.
    \par Synopsis cscExec->TestObject(const std::string &name)
    \param[in] name - test object name
    \return CSCTestObjectInterface *
    \par Example 
    \code
    try {
	     CSCTestObjectcInterface *testObject = cscExec->TestObject("Fast Continuity");
	     testObject->execute();
	} 
	catch (CSCErrorException& e) {
	     std::cerr << e.getMessage() << std::endl;
	} 
    \endcode
   */
   CSCTestObjectInterface *TestObject(const std::string &name) const;

   /**
    Returns a pointer to the TestFlow object where the user can access the flow functions.
    \par Synopsis cscExec->TestFlow()
    \return CSCTestFlowInterface *
   */
   CSCTestFlowInterface *TestFlow() const;

  /**
     Fills the given container of strings with the names of all the test
     flows.
     This function clears the string vector parameter, if necessary, and adds
     the test flow names to the list.
     \par synopsis cscExec->getTestFlowNames(std::vector<std::string>& nameList)
     \param [out] nameList - container to receive the names of the flows.
     \return nothing
     \par Example 
     \code
     vector<string>::iterator iter; vector<string> myNameList; 
     cscExec->getTestFlowNames(myNameList); 
     for(iter = myNameList.begin(); iter != myNameList.end(); ++iter) { 
       cout << *iter;
     }
     cout << endl; 
     \endcode
   */
   void getTestFlowNames(std::vector<std::string>& nameList) const;

   /**
    Returns a pointer to the specified per TestFlow object where the user can access the flow functions.
    \par Synopsis cscExec->TestFlow(const std::string &name)
    \param[in] name - test flow name
    \return CSCPerTestFlowInterface *
    \par Example 
    \n try {
	\n     CSCPerTestFlowInterface *testFlow = cscExec->TestFlow("final_test");
	\n     testFlow->execute();
	\n } catch (CSCErrorException& e) {
    \n     std::cerr << e.getMessage() << std::endl;
	\n }
   */
   CSCPerTestFlowInterface *TestFlow(const std::string &name) const;

   /**
    Returns a pointer to the Profile object where the user can access the branch functions.
    There can be only one such object per program session.
    \par Synopsis cscExec->Profile()
    \return CSCProfileInterface *
    \par Example 
    CSCProfileInterface *dlog = cscExec->Profile(); 
    */
   CSCProfileInterface* Profile();

 #endif /* DOXYGEN_SHOULD_SKIP_THIS */

 private:
        CSCExec();
};

#endif // INCLUDE_EXEC_H
