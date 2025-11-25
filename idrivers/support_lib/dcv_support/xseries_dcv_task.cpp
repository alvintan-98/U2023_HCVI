//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2010 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: xseries_dcv_task.cpp
// Created: September 23, 2010
// Description:
//             Implementation of physical driver functions fpr dispatcher related to
//             CCV programs for legacy X-Series instruments.
//
// History:
//            2010/09/23  -mpb-  Created dispatcher for legacy TestScape instruments.
//            2011/01/20  -mpb-  SPR 133203 - Added HSIO dispatcher.
//            2012/10/30  -Asawaya SPR145393 - The decision to save the Cal file will now
//                         depends on the group tasks passing datalog.
//
//////////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////////////////////////////////////////////
// 
// WARNING: 
// This source file is compiled into multiple shared libraries.  Do not
// declare any global objects that have other than default constructor and
// destructors.  For further details about why not to do so, see
// http://stackoverflow.com/questions/469597/destruction-order-of-static-objects-in-c
// (section title "Destruction order of static objects in C++")
// This article describes the basic problem of unpredictable order, but does
// not specifically address the same object appearing in multiple libraries.
// 
//////////////////////////////////////////////////////////////////////////////////////


#include <ostream>


//These are testscape headers - must include before UTL headers

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

//This is for VI16B
#if !defined(Ovi_H)
#endif


#include "UnisonPlugin.h"

#include "dev/UTLSystem.h"
#include "xseries_dcv_task.h"

#include "UDSDiagSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#include "genericDlog.h"                  // for GenericDlog::
#include <stdlib.h>
#include "Source/IDrivers/Inventory/InstrumentConfig.h"


typedef void (*BOARDDRIVERLOAD) (int, TESTHEAD_SLOT_TYPE, void*);
typedef void (*BOXDRIVERLOAD)   (int, BOX_TYPE,           void*);


DRIVER_API int CheckCalWriteAccess(char *driverName, UINT slot);
DRIVER_API void EnvisionGetVarDir(char * dir);

DRIVER_API TESTHEAD_SLOT_TYPE GetSlotType(int slot);

#undef  DEBUG_PRINT
//#define DEBUG_PRINT 1

namespace 
{
    std::map<std::string, bool> & getErrorMap()
    {
        static std::map<std::string, bool> _errorMap;
        return _errorMap;
    }
}

// Legacy Testscape diag driver functions start here

////////////////////////////////////////////////////////////////////////
// initialize()
// Called when property value == SYSTEM_DCV_XS_MS_TASK_INIT
void SYSTEM_PR_DCV_XS_MS_TASK_XS::initialize(const SYSTEM_DCV_XS_TASK_STRUCT &Value)
{
   //NOTE: This function does the initialization of class scope variables.
   //These variables were, in the original X-Series 'CheckerLoop' function,
   //initialized only once.  The generic driver function that calls this
   //function keeps track of its usage so it should get called only once
   static char previousLibName[256] = "";
   bool isNewAuxLibOpened=true;

#if defined(DEBUG_PRINT)
   printf("<<<<<PHYSICAL>>>>> in SYSTEM_PR_DCV_XS_MS_TASK_XS::initialize\n");
#endif

   // Close the previous shared library, if the current task has requested a
   // different library.
   if ((m_libHandle) && (strcmp(previousLibName, Value.LibName)))
   {
      closeLibrary(previousLibName);
   }

   // Open shared library, if it isn't already open.
   if ((m_libDiagsHandle == 0))
   {
      openAuxLibraries(Value);
      isNewAuxLibOpened=true;
   }
   else 
     isNewAuxLibOpened=false;

   if ((m_libHandle == 0) || (strcmp(previousLibName, Value.LibName)))
   {
      openLibrary(Value);
      strcpy(previousLibName, Value.LibName);
   }
   else if(!isNewAuxLibOpened)// No new lib are opened and no new lib, there is nothing to do here.
   {
		return; 
   }


	if ( !m_libHandle) {
		return;
	}

      //Fill out standard function pointers

      //loadBoardDriver
      //This function, as the name implies, loads the driver for the
      //specified instrument.
      //It lives in /vobs/testscape/Source/Core/TestExecApi/TestExecApi.cpp
      //The pointer to this function os passed to LoadIDriversInTestProgram (see below)
      loadBoardDriver = (BOARDDRIVERLOAD) dlsym(m_libHandle, "LoadBoardDriver");

      //loadBoxDriver
      //This function, as the name implies, loads the driver for the
      //specified box (AWG, GPIB, IQ_MOD, METERMAN)
      //It lives in /vobs/testscape/Source/Core/TestExecApi/TestExecApi.cpp
      //The pointer to this function os passed to LoadIDriversInTestProgram (see below)
      loadBoxDriver  = (BOXDRIVERLOAD) dlsym(m_libHandle, "LoadBoxDriver");

      //initializeSystem
      //This function exists as a separate instance for each instrument's 
      //CCV program.  Its purpose is to set the local pointer 'testExec' to
      //the object passed in and to instantiate a new StiTesterApi object
      //using this local pointer as well as the sba pointer.
      initializeSystem  = (APPLOAD)  dlsym(m_libHandle, "InitializeSystem");

      //initializeTest
      //This function exists as a separate instance for each instrument's 
      //CCV program.  Its purpose is to initialize variable and status that
      //are 'global' to the entire CCV program
      initializeTest    = (APPSTART) dlsym(m_libHandle, "InitializeTest");

      //endTest
      //This function exists as a separate instance for each instrument's 
      //CCV program.  Its purpose is to return g_ccvStatus.
      endTest      = (APPEND)    dlsym(m_libHandle, "EndTest");

      //unLoadTest
      //This function exists as a separate instance for each instrument's 
      //CCV program.  Its purpose is to delete the 'tester' object.
      unloadTest   = (APPUNLOAD) dlsym(m_libHandle, "UnLoadTest");

      if (Value.TaskInitName) {
        testInit     = (APPINITTEST)    dlsym(m_libHandle, (Value.TaskInitName));
      }
      else {
        testInit     = 0;
      }

      runTest      = (APPRUNTEST)     dlsym(m_libHandle, "RunTest");

      if (Value.TaskCleanupName) {
        testCleanup  = (APPCLEANUPTEST) dlsym(m_libHandle, (Value.TaskCleanupName));
      }
      else {
        testCleanup  = 0;
      }

      //setupCheckCalVerify(slot,type)
      //This function exists as a separate instance for each instrument's 
      //CCV program, It is called at least once for each slot, prior to task execution.
      // All diags save the slot number as "g_slot"; g_slot = slot.
      // Diags which combine Cal and Verify into a single binary (e.g. Qtmu and Qfvi),
      // could also save the type to distinguish cal v.s. verify

      setupCheckCalVerify = (CALSETUP) dlsym(m_libHandle, "SetupCheckCalVerify");

      if (loadBoardDriver==NULL || loadBoxDriver==NULL || initializeSystem==NULL || 
          initializeTest==NULL || endTest==NULL || unloadTest==NULL)
      {
         //__TO_DO__
         //Put error here
      }

      //Assign pointers for system instrument objects
      LoadIDriversInTestProgram (loadBoardDriver, loadBoxDriver);

      testExec = new StiDeviceTestObject;
      simulation = StiIDriver::IsEmulating();

      if (simulation)
         testExec->SetEmulating();
      else
         testExec->ResetEmulating();

      //Call system init function.  Creates the StiTesterApi (*tester) object
      if (initializeSystem != NULL)
        (*initializeSystem)(testExec);

      name = Value.LibName;
      progType = CCV_TEST;

      //Get board name from library name
      boardName[0] = '\0';
      if (strstr(name, "Checker")!=NULL)
      {
         strncpy(boardName, name, strstr(name, "Checker")-name);
         boardName[strstr(name, "Checker")-name]='\0';
         progType = CCV_CHECKER;
      }
      if (strstr(name, "Calibration")!=NULL)
      {
         strncpy(boardName, name, strstr(name, "Calibration")-name);
         boardName[strstr(name, "Calibration")-name]='\0';
         progType = CCV_CALIBRATION;
      }
      if (strstr(name, "Verify")!=NULL)
      {
         strncpy(boardName, name, strstr(name, "Verify")-name);
         boardName[strstr(name, "Verify")-name]='\0';
         progType = CCV_VERIFY;
      }

      //Change board name to lower case
      for (UINT x = 0; (x < sizeof(boardName)) && (boardName[x] != '\0'); x++) boardName[x] = tolower(boardName[x]);

// \/\/__HACK__\/\/
      //This is a temporary hack to load the global sequence list with
      //data from the var file to fool cal into thinking that all sections
      //have been run.  This is NOT needed for all instruments as not all
      //instrument calibration programs are coded to look at the sequence
      //for determining cal completeness.
      char e_dir[1024];
      char e_path[1024];
      if (progType == CCV_CALIBRATION)
      {
         EnvisionGetVarDir(e_dir);
         snprintf(e_path, sizeof(e_path), "%s%s.var", e_dir, Value.LibName);

         //Load mode variable from var file - 1?????NEEDED?????
         //testExec->SetModeVarFile (e_path);

         //Load tests into global sequence list   
         testExec->SetSequenceFile (e_path);
      }
// /\/\__HACK__/\/

// Parse the char parameter list to add the parameter to the X-series legacy parameter table.
	  setCharParamsDCV(testExec);

}  //SYSTEM_PR_DCV_XS_MS_TASK_XS::initialize

////////////////////////////////////////////////////////////////////////
// SaveCalForXBoards()
// Every X-series Calibration flow should have a Mandatory task with a parameter value = "EndOfFlowSaveCal" 
// that is setup at the end of the cal flow which causes the calibration to be saved.
// The dispatcher will check the task parameter and it will call this function if the parameter name is "EndOfFlowSaveCal"
// This function loops on all the slots for the given type and saves the calibration for every slot that passed.
void SYSTEM_PR_DCV_XS_MS_TASK_XS::SaveCalForXBoards(void)
{
  TESTHEAD_SLOT_TYPE slotType = StiInstrumentConfig::BoardStringToType(boardName);
  if (strncmp(boardName, "rf16vector", 10) == 0) {
    // SPR162279:  Given that the "boardName" is not a true boardname, just a
    // substring of the diag library name, the following line is to work
    // around the fact that rf16vectorcalibration.so does not parse correctly
    // as a board name.  It's a hack to work around somebody else's previous
    // hack.
    slotType = StiInstrumentConfig::BoardStringToType("Rf16");
  }
  
  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty ()) {
    testerType = " "; 
  }

  // Get Module and Slot of the board being tested
  std::vector<int> vSlot;
  DiagSupportLib::GetTargetLocation(vSlot);
  
   //=========================
   //Slot loop to save cal data
  for (int i = 0; i < vSlot.size(); ++ i) {
      int slot = vSlot[i];
       StiInstrumentConfig* testerConfig  =  StiIDriver::GetInstrumentConfig();
			// Special handling for RF16:  GetSlotType for slots 228 and 229 returns
			// different values, but we want to treat them as the same here.
      if ((GetSlotType(slot) == slotType) || (slotType == TH_SLOT_RF16) || (slotType == TH_SLOT_RF16_EVEN))
        {
          StiTestHeadBoard& testBoard =  testerConfig->GetTHBoard(slot);
          // get the pass/fail per slot for the whole cal group.
          tm_rslt calState =  DCV::GenericDlog::getSlotResult(slot); // will return PASS, NO_TEST or FAIL
          if ((calState == PASS) && (&testBoard))
            {
              if (slot != 229) {
                // RF16 is a special case:  cal data for both bricks is in the
                // cal file for slot 228, so skip slot 229.  RF16 is for Xseries
                // only, so slot 229 is not going to change.
                //Update calibration information in board object
                testBoard.SetCalibrated(CCV_PASSED);
                testBoard.SetLastCalTime();
                double temperature;
                if (testerType=="PHX")
                {
                   LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
                   std::ostringstream slotName;
                   // Compose slot # as a string, to identify the resource (board) we want to
                   // talk to via the TesterBus library.
                   slotName << "Slot" << slot ;
                   const LTXC::Core::Resource       rsrc(slotName.str());
                   LTXC::Core::HWContext::ResourcePusher pusher(hwc, rsrc);
                   LTXC::Core::InstrumentBase *iBase(rsrc.currInstrumentBase());
                   if (!iBase) {
                     std::cerr << "Can't get InstrumentBase, file " <<
                     __FILE__ << ", line " << __LINE__ << std::endl;
                   }

                   LTXC::Core::Instrument &instr(iBase->getInstrument());

                   bool sensor = true;   // true = sensor 1 (hot), false = sensor 0 (cold)
                   LTXC::Core::InstrumentBusSM &bus = instr.getBus();
                   temperature = bus.getTemp(hwc, sensor);
                }  // PHX
                else
                {
                  temperature = StiIDriver::ReadTemperature(slot);
                }
                testBoard.SetLastCalTemperature(temperature);
                
                //Have test executive save calibration files for this slot
                if (!(testExec->UpdateCalibration(slot)))
                {
                    throw DCV::DcvAbortException("ABORT of calibration");
 //                   DCV::GenericDlog::DLogAbortMessage(slot, 0,0,"ABORT of calibration",""); 
                }
             }  // slot != 229

             // Since "save cal task" for most X series instruments does not datalog
             // anything, no status gets stored in the PDB, and therefore SMC+ cannot
             // calculate time since last calibration, so SMC+ treats this instrument (or
             // just this task) as "never calibrated," and displays the cal expired icon.
             // The solution is to silently datalog a pass.  Doing that here avoids the
             // need to modify the internals of UpdateCalibration() for every X series
             // driver.
              DCV::GenericDlog::DLogPassMessage(slot, 0,0,"",""); 
            }// calState == PASS
        }  // GetSlotType
    }  // for i
}
// Only used for test title so the test IDs don't matter.
 static DiagRegistry Cleanup_Registry[]
 = {
    //////////////////////////////////////////////////////////////////////////
    // Description                                         First           Last+1
    // ------------------------------------------          -----           ------
    { "Cleanup",                                               0,               1 },
    //////////////////////////////////////////////////////////////////////////
    { "", 0, 0 } // Array terminator
 };

//
////////////////////////////////////////////////////////////////////////
// execute()
// Called when property value == SYSTEM_DCV_TASK_EXECUTE
void SYSTEM_PR_DCV_XS_MS_TASK_XS::execute( const SYSTEM_DCV_XS_TASK_STRUCT &Value)
{
#if defined(DEBUG_PRINT)
   printf("<<<<<PHYSICAL>>>>> in SYSTEM_PR_DCV_XS_MS_TASK_XS::execute\n");
#endif

   //Open shared library if it isn't already open.
   if ((m_libDiagsHandle == 0))
   {
     openAuxLibraries(Value);
   }

   //Open task library if it isn't already open.
   if (m_libHandle == 0)
   {
      openLibrary(Value);
   }

   // If the task parameter name is = "EndOfFlowSaveCal", save the cal and then exit.
   // Every X-series Calibration flow should have a Mandatory task with a parameter 
   // called "EndOfFlowSaveCal" that is setup at the end of the cal flow 
   // which causes the calibration to be saved.
   const char* paramVal;
   if (DiagSupportLib::GetTaskParameter ("DCV_TEST_FUNCTION", paramVal, "No String") && (progType == CCV_CALIBRATION))
     {
       if (strcmp(paramVal, "EndOfFlowSaveCal") == 0){
         DCV::GenericDlog::useRegistry(Cleanup_Registry);
         DCV::GenericDlog::DLogTestTitle("Cleanup");
         SaveCalForXBoards();
         return;
       }
     }

   //Get pointer to the name of the current task passed down
   //in the 'Value' structure
   if ( !Value.TaskExecName || !Value.TaskExecName[0]) {
     return;
	}

	runTest = (APPRUNTEST) dlsym(m_libHandle, (Value.TaskExecName));

	if (!runTest) {
		std::ostringstream failBuff;
		failBuff
			<< "dlsym(" << '"' << Value.TaskExecName << '"' << ") failed" << std::endl
			<< "  missing function in library " << '"' << Value.LibName << '"' << std::endl
			<< "  " << dlerror() << std::endl;
		if (getErrorMap().count(Value.LibName) == 0) // not in map
		{
			getErrorMap().insert({Value.LibName, true});
			UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG ,
				failBuff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		}
		COSMOS_THROW(LTXC::Cosmos::AbortException,
			"SYSTEM_PR_DCV_XS_MS_TASK_XS::execute()", failBuff.str());
		return; // Can't get here after exception
	}

   TESTHEAD_SLOT_TYPE slotType = StiInstrumentConfig::BoardStringToType(boardName);

	// Parse the char parameter list to add the parameter to the X-series legacy parameter table.
	setCharParamsDCV(testExec);

  std::string testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty ()) {
    testerType = " "; 
  }

  std::vector<int> vSlot;
 
  if (strcmp(boardName, "cxosc") == 0)
  {
     //Default to slot 0 for Reference Clock
     vSlot.clear();
     vSlot.push_back(0);
  }
	else {
		// Get the Slot numbers for all boards being tested
		DiagSupportLib::GetTargetLocation(vSlot);

		// The RF16 instrument is a special case where 2 slots are assigned to one instrument and there is only one instrument per tester.
		// We need to remove the second slot and module from the vector to keep from testing twice.
		if (strcmp(boardName, "rf16") == 0 || strcmp(boardName, "rf16vector") == 0 )
		{
			vSlot.pop_back();
		}
	}

	//=========================
	//Slot loop
	for (int i = 0; i < vSlot.size(); ++ i)
	{
		int slot = vSlot[i];
		char e_dir[1024];

		//Check to see if we can write to the cal file
		if (progType == CCV_CALIBRATION && !CheckCalWriteAccess(boardName, slot))
		{
			std::string query;
			query  = "zenity --question --text=";
			query += "\"You do not have permissions to save calibration data. Abort calibration?\"";
			query += " --title=\"Permissions Error\"";
			query += " --ok-label=\"Abort\"";
			query += " --cancel-label=\"Continue\"";
			int yn = (system(query.c_str()) == 0);
			if (!yn) {
				continue;  // abort
			}
		}

		//Call the instrument initialize function.
		if (initializeTest != NULL)
			(*initializeTest)();

		//Setup global slot number and progType
		if (setupCheckCalVerify != NULL)
			(*setupCheckCalVerify)(slot, progType);

		//Call the instrument specific setup function which
		//connects the hardware.
		if (testInit != NULL) {
			(*testInit)();
		}

		//Run the specified task
		CCV_STATE slotResult = CCV_ABORTED;
		if (runTest != NULL)
			slotResult = (*runTest)();

		//Call the instrument specific cleanup function which
		//disconnects the hardware.
		//In calibration programs this also sets g_passFlag and g_ccvStatus
		//Note from Lew:
		// This is redundant; endTest() can do all of it
		if (testCleanup != NULL) {
			(*testCleanup)();
		}

		//Call the diag-specific cleanup function
		if (endTest != NULL)
			(*endTest)();

		if (slotResult == CCV_ABORTED) {
			// Ignore the return value unless it is CCV_ABORTED.
			// This is OK because the calling code gets the overall
			// and per-slot results from GenericDlog.
			std::string msg("DCV Library task: ");
			msg += Value.TaskExecName;
			msg += "() returned CCV_ABORTED";
			throw DCV::DcvAbortException(msg.c_str());
		}

	}  //slot loop

}  //SYSTEM_PR_DCV_XS_MS_TASK_XS::execute


////////////////////////////////////////////////////////////////////////
// cleanup()
// Called when property value == SYSTEM_DCV_TASK_CLEANUP
// This is the overal program cleanup function to be called 
// at program UNLOAD time.
void SYSTEM_PR_DCV_XS_MS_TASK_XS::cleanup( const SYSTEM_DCV_XS_TASK_STRUCT &Value)
{

#if defined(DEBUG_PRINT)
   printf("<<<<<PHYSICAL>>>>> in SYSTEM_PR_DCV_XS_MS_TASK_XS::cleanup\n");
#endif
  //call UnloadTest function to delete 'tester'
   //object created by InitializeSystem
   if (unloadTest) {
	   (*unloadTest)();
   }

   if (testExec != NULL)
   {
      delete testExec;
      testExec = NULL;
   }
}


////////////////////////////////////////////////////////////////////////
// openLibrary()
// Called:
// 1) When property value == SYSTEM_DCV_TASK_LOAD_LIBRARY
// 2) Directly from 'initialize'
// 3) Directly from 'execute'
void SYSTEM_PR_DCV_XS_MS_TASK_XS::openLibrary(
   const SYSTEM_DCV_XS_TASK_STRUCT &Value)
{
#if defined(DEBUG_PRINT)
   printf("<<<<<PHYSICAL>>>>> in SYSTEM_PR_DCV_XS_MS_TASK_XS::openLibrary\n");
#endif

   // Open the shared library.  The library name comes from the XML task
   // description file.
   std::string libName = Value.LibName;
   std::string libPath;
   const char *extmlib=0;
   // Look for libraries first in $LTX_EXTMLIB.  If the environment variable
   // is undefined, or the specified path does not exist, then look in the
   // default location.
   if ((extmlib=getenv("LTX_EXTMLIB")) != 0) {
       std::string tempstr=std::string(extmlib);
       tempstr = tempstr + "/cx/lib/";
       struct stat statbuf;
       stat(tempstr.c_str(), &statbuf);
       if (S_ISDIR(statbuf.st_mode)) {
           libPath = tempstr;
       }
   }
   if(libPath.empty())
   {
        m_fullLibName = UTL::Plugin::FindPathFile(UTL::Plugin::GetPathFiles(UTL::Plugin::GePluginSupportPaths("xdiag_support")), Value.LibName);
   }
   else
   {
        m_fullLibName = libPath + libName;
   }

//__TO_DO__  Need to fix this
//   if (libPath == "")
//   {
//     EnvisionGetLtxDir(libPath);
//   }

#if defined(DEBUG_PRINT)
	std::cout << "<<<<<PHYSICAL>>>>> library = " << m_fullLibName << std::endl;
#endif

	m_libHandle = dlopen(m_fullLibName.c_str(), (RTLD_NOW | RTLD_LOCAL));  //RTLD_LAZY);

	if (!m_libHandle) {
		std::ostringstream failBuff;
		failBuff
			<< "Unable to open shared library: dlopen("
			<< '"' << m_fullLibName << '"' << ")" << std::endl 
			<< "  " << dlerror() << std::endl;
		if (getErrorMap().count(Value.LibName) == 0) // not in map
		{
			getErrorMap().insert({Value.LibName, true});
			UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG ,
				failBuff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		}
		COSMOS_THROW(LTXC::Cosmos::AbortException,
			"SYSTEM_PR_DCV_XS_MS_TASK_XS::openLibrary()",
			failBuff.str());
		return; // Can't get here after exception
	}

}

////////////////////////////////////////////////////////////////////////
// openAuxLibraries()
// Open any "extra" libraries (dependencies) that the legacy diags might
// depend on.  Examples:  libexec.so (contains DiagSupportLib), and
// libdiags.so (contains DCVLib).
void SYSTEM_PR_DCV_XS_MS_TASK_XS::openAuxLibraries(const SYSTEM_DCV_XS_TASK_STRUCT &Value)
{
// We might not need to open libexec (I think it's already opened by Unison).
// However, I have observed that libdiags is needed here.  B.White
// Note from Lew: Fri Nov  2 21:34:19 PDT 2012
// This function must *never* be needed.  dlopen() automatically loads the additional libraries.
// The diag must do a build-time link -ldiags
// and any other libraries it needs.

#if defined(DEBUG_PRINT)
	printf("in SYSTEM_PR_DCV_XS_MS_TASK_XS::openAuxLibraries\n");
#endif

	m_libDiagsHandle = dlopen("libdiags.so", (RTLD_NOW | RTLD_GLOBAL));

	if (!m_libDiagsHandle) {
		std::ostringstream failBuff;
		failBuff
			<< "Unable to open shared library: dlopen("
			<< '"' << "libdiags.so" << '"' << ")" << std::endl 
			<< "  " << dlerror() << std::endl;
		COSMOS_THROW(LTXC::Cosmos::AbortException,
			"SYSTEM_PR_DCV_XS_MS_TASK_XS::openAuxLibraries()",
			failBuff.str());
		return; // Can't get here after exception
	}

#if defined(DEBUG_PRINT)
	printf("Successfully opened shared lib %s\n", "libdiags.so");
#endif
}

////////////////////////////////////////////////////////////////////////
// closeLibrary()
// Called when property value == SYSTEM_DCV_TASK_UNLOAD_LIBRARY
void SYSTEM_PR_DCV_XS_MS_TASK_XS::closeLibrary(const char *LibName)
{
#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_XS_MS_TASK_XS::closeLibrary\n");
#endif

#if DONT_COMPILE_YET

   // Call the library Unload function, if any, to perform cleanup.
   // The Unload function is optional for now, because no libraries have one.
   // There is no error message if the function is not found

   bool (*ptr_OnLibraryUnloadUnison)(void);
   ptr_OnLibraryUnloadUnison = (bool (*)(void)) dlsym(m_libHandle, "OnLibraryUnloadUnison");
   if (ptr_OnLibraryUnloadUnison) {
      (*ptr_OnLibraryUnloadUnison)();
   }

   // Empty out the taskList (if any)
   // Calls the destructors for all tasks in the list.
   m_taskList->clear();
#endif

   // Close the shared library
   int closeStatus = dlclose(m_libHandle);
   m_libHandle = 0;
   if (closeStatus != 0) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to close shared library", NO_SITES, StringS(LibName), __FILE__, __LINE__);
      return;
   }
   m_fullLibName = "";

}

////////////////////////////////////////////////////////////////////////
// closeAuxLibraries()
// Called when property value == SYSTEM_DCV_XS_MS_TASK_UNLOAD_LIBRARY
void SYSTEM_PR_DCV_XS_MS_TASK_XS::closeAuxLibraries(const SYSTEM_DCV_XS_TASK_STRUCT &Value)
{
#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_XS_MS_TASK_XS::closeAuxLibraries\n");
#endif

#if DONT_COMPILE_YET

   // Close the shared libraries

   int closeStatus = dlclose(m_libDiagsHandle);
   if (closeStatus != 0)
   {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to close shared library", NO_SITES, StringS("libdiags.so"), __FILE__, __LINE__);
      return;
   }

   m_libDiagsHandle = 0;

#endif
}

////////////////////////////////////////////////////////////////////////
// Write()
// The top-level interface from the property into the diag.
void SYSTEM_PR_DCV_XS_MS_TASK_XS::Write(const UTL_GENERIC_STRUCT &Value)
{
   const SYSTEM_DCV_XS_TASK_STRUCT &value = static_cast<SYSTEM_DCV_XS_TASK_STRUCT const &> (Value);

   switch (value.Action)
   {
      case SYSTEM_DCV_TASK_INIT:
         initialize(value);
         break;
      case SYSTEM_DCV_TASK_EXECUTE:
         execute(value);
         break;
      case SYSTEM_DCV_TASK_CLEANUP:
         cleanup(value);
         break;
      case SYSTEM_DCV_TASK_LOAD_LIBRARY:
         openLibrary(value);
         break;
      case SYSTEM_DCV_TASK_UNLOAD_LIBRARY:
         closeLibrary(value.LibName);
         closeAuxLibraries(value);
         break;
      default:
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unknown task.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
         return;
   }
}

////////////////////////////////////////////////////////////////////////
// setCharParamsDCV()
// Copies the UTL "char" parameters (from the .xml file)
// into the StiDeviceTestObject as Global Parameters (aka GParm)
void SYSTEM_PR_DCV_XS_MS_TASK_XS::setCharParamsDCV(StiDeviceTestObject* testExec)
{
    if(!testExec)
        return;
        
    // Parse the char parameter list to add the parameter to the X-series legacy parameter table.
    const char* paramList;
    if (DiagSupportLib::GetCharParameter ("DCV_CHAR_PARAM_LIST", paramList))
    {
        string CharParamList(paramList);
        int    position;
        int    start;
        int    total_len;
        int    current_len;
        int    space;
        string substr;


        position    = -1;
        start       = 0;
        total_len   = CharParamList.length();

        do {
            int          int_data;
            unsigned int unsign_data;
            double       float_data;
            bool         bool_data;
            const char*  string_data;

            if (total_len == 0) break;

            position = CharParamList.find(",", position + 1);
            if (position == -1) current_len = total_len - start + 1;
            else                current_len = position - start;

            substr = CharParamList.substr(start, current_len);
            while (1)
            {   
                space = substr.find(" ", 0);
                if (space == -1) break;
                substr.erase(space, 1);
            }
            start  = position + 1;


            if (substr != "")
            {
                int par_itype;
                if (DiagSupportLib::GetCharParamType(substr.c_str(), par_itype))
                {
                    UTL::SV_TYPE par_type = static_cast<UTL::SV_TYPE>(par_itype);
                    switch (par_type)
                    {
                        case SV_INT:
                        default:
                            if (DiagSupportLib::GetCharParameter (substr.c_str(), int_data))
                            {
                                testExec->SetGlobalParameter (substr.c_str(), int_data);
                            }
                            break;
                        case SV_UINT:
                            if (DiagSupportLib::GetCharParameter (substr.c_str(), unsign_data))
                            {
                                testExec->SetGlobalParameter (substr.c_str(), static_cast<int>(unsign_data));
                            }
                            break;
                        case SV_FLOAT:
                            if (DiagSupportLib::GetCharParameter (substr.c_str(), float_data))
                            {
                                testExec->SetGlobalParameterFloat (substr.c_str(), float_data);
                            }
                            break;
                        case SV_BOOL:
                            if (DiagSupportLib::GetCharParameter (substr.c_str(), bool_data))
                            {
                                testExec->SetGlobalParameter (substr.c_str(), bool_data ? 1:0 );
                            }
                            break;
                        case SV_STRING:
                            if (DiagSupportLib::GetCharParameter (substr.c_str(), string_data))
                            {
                                testExec->SetGlobalParameterString (substr.c_str(), string_data);
                            }
                            break;
                    }
                }
            }
        } while (position != -1);
    }
}

// =============================================================================

// HSIO diag driver property implementation.  By convention, the trailing "XS"
// in the name indicates the XS physical driver.

////////////////////////////////////////////////////////////////////////
// execute()
// Called when property value == SYSTEM_DCV_TASK_EXECUTE
void SYSTEM_PR_DCV_HSIO_TASK_XS::execute( const SYSTEM_DCV_HSIO_TASK_STRUCT &Value)
{

#if defined(DEBUG_PRINT)
	printf(">>> SYSTEM_PR_DCV_HSIO_TASK_XS::execute <<<\n");
#endif

    std::string fullLibName = UTL::Plugin::FindPathFile(UTL::Plugin::GetPathFiles(UTL::Plugin::GetDiagnosticTasklibPaths()), Value.LibName);

	m_libHandle = dlopen(fullLibName.c_str(), (RTLD_NOW | RTLD_LOCAL));  //RTLD_LAZY);

	if (!m_libHandle) {
		std::ostringstream failBuff;
		failBuff
			<< "Unable to open shared library: dlopen("
			<< '"' << fullLibName << '"' << ")" << std::endl 
			<< "  " << dlerror() << std::endl;
		  if (getErrorMap().count(Value.LibName) == 0) // not in map
		  {
				getErrorMap().insert({Value.LibName, true});
				UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG ,
					failBuff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		  }
		COSMOS_THROW(LTXC::Cosmos::AbortException,
			"SYSTEM_PR_DCV_HSIO_TASK_XS::execute()",
			failBuff.str());
		return; // Can't get here after exception
	}

	runTest = (APPRUNTEST) dlsym(m_libHandle, (Value.TaskName));

	if (!runTest) {
		std::ostringstream failBuff;
		failBuff
			<< "dlsym(" << '"' << Value.TaskName << '"' << ") failed" << std::endl
			<< "  in library " << '"' << fullLibName << '"' << std::endl
			<< "  " << dlerror() << std::endl;
		  if (getErrorMap().count(Value.LibName) == 0) // not in map
		  {
				getErrorMap().insert({Value.LibName, true});
				UTL_ReportError(UTL_ERR_GENERIC_OK_DIALOG ,
					failBuff.str().c_str(),  NO_SITES, UTL_VOID, __FILE__, __LINE__);
		  }
		COSMOS_THROW(LTXC::Cosmos::AbortException,
			"SYSTEM_PR_DCV_HSIO_TASK_XS::execute()",
			failBuff.str());
		return; // Can't get here after exception
	}

	CCV_STATE slotResult = CCV_ABORTED;
	if (runTest != NULL)
		slotResult = (*runTest)();
	if (slotResult == CCV_ABORTED) {
		std::string msg("DCV Library task: ");
		msg += Value.TaskName;
		msg += "() returned CCV_ABORTED";
		throw DCV::DcvAbortException(msg.c_str());
	}

}

void SYSTEM_PR_DCV_HSIO_TASK_XS::Write(const UTL_GENERIC_STRUCT &Value)
{
   const SYSTEM_DCV_HSIO_TASK_STRUCT &value = static_cast<SYSTEM_DCV_HSIO_TASK_STRUCT const &> (Value);

   switch (value.Action)
   {
      case SYSTEM_DCV_TASK_EXECUTE:
         execute(value);
         break;
   }
}

// ***************************************************************************** 

