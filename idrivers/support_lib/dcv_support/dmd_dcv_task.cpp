//////////////////////////////////////////////////////////////////////////
// File:  dmd_dcv_task.cpp
//        System physical driver for Unison with Diamond hardware.
//        This file contains the dispatcher for legacy Diamond diags (only), 
//        as it is shared by multiple physical driver modules.
//
//////////////////////////////////////////////////////////////////////////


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

#include "dmd_dcv_task.h"
#include "include/dev/UTLSystem.h"
//#include "UTLDMDHelpers.h" // including UnisonDriver.h
//#include "CInstrumentType.h" // include here for simplicity
//#include "UTLDMDGlobals.h" // include here for simplicity
//#include "UTLDMDSites.h" // include here for simplicity
//#include "CSCInstrumentTypes.h"
//#include "CSCBasicTypes.h"
//#include "include/thread_exception.hxx"
#include "dcTaskBase.h"


#undef  DEBUG_PRINT
//#define DEBUG_PRINT 1

// DMD System physical driver properties for diags / DCV.

// Diag driver properties.  By convention, the trailing "DMD" in the name
// indicates the DMD physical driver.  The "DMD" in the middle is carried
// over from the generic driver property ID, and is just a coincidence.


// Diag driver functions start here

// GetTask looks up a task instance, given the name as input.  It looks up the
// name in a std::map that lives in the task library (one map per diag
// library).
CTaskBase * SYSTEM_PR_DCV_DMD_TASK_DMD::GetTask(const std::string& className)
{
   // 1. m_taskList is filled in openLibrary  function.

   // Lookup the class object in the map. The class name is the key, and is
   // stored in the map as a std::string.  The lookup syntax here returns
   // just the pointer to task class, not the entire map pair.  In other
   // words, it returns a CTaskBase *, not a <std::string, CTaskBase *>.
   //    
   CTaskBase* instance ;
   if (m_taskList.find(className) == m_taskList.end()) {
      instance = 0;
   }
   else {
      instance = (m_taskList.find(className))->second;
   }

   if (instance == 0) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Non-existent task name requested.", NO_SITES, StringS(className.c_str()), __FILE__, __LINE__);
      return instance;
   }

   return instance;
}


// This is used to keep track of what library was last opened.  If it's not
// the same as the requested library name, then the old library must be
// closed, and the new one opened.
static char previousLibName[256] = "";

// Called when property value == SYSTEM_DCV_DMD_TASK_INIT
void SYSTEM_PR_DCV_DMD_TASK_DMD::initialize(
   const SYSTEM_DCV_DMD_TASK_STRUCT &Value)
{
#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_DMD_TASK_DMD::initialize\n");
#endif
   // Close the previous shared library, if the current task has requested a
   // different library.
   if ((m_libHandle) && (strcmp(previousLibName, Value.LibName))) {
      closeLibrary(Value.LibName);
   }

   // Open shared library, if it isn't already open.
   if ((m_libDiagsHandle == 0))
   {
      openAuxLibraries(Value);
   }
   if ((m_libHandle == 0) || (strcmp(previousLibName, Value.LibName))) {
      openLibrary(Value);
      strcpy(previousLibName, Value.LibName);
   }

   // Find the wrapper we want to init, in the array of wrapper classes.
   CTaskBase* task = GetTask(Value.TaskName);


   if (! task) {
#if defined(DEBUG_PRINT)
      printf("Skipping initialize for non-existent task.\n");
#endif

      return;
   }


   // Execute registerTask() member function.  This is the legacy Diamond
   // init function.
   task->SetGetAnswer(GetAnswer);  // Initiate pointer to function in CTaskBase.
   task->registerTask();

}

// Waits user answer (usually one letter) from input stream of DataViewer
void SYSTEM_PR_DCV_DMD_TASK_DMD::read_from_tester(char* buff)
{
     StringS s;
     printf(buff);
     IO.Scan (IO.Stdin, "%s", s);
     if (s.Length() > 255)  // parameter buff has length 256
         strncpy(buff,(const char*)s,255);
     else    
         strcpy (buff, (const char*)s);
}

// The function simulates dialog input for user using DataViewer in/out stream windows.
// It stops a test's execution and wait user answer.
// The function is called from  CTaskBase.h using pointer to function in CTaskBase.h
teDcAnswer SYSTEM_PR_DCV_DMD_TASK_DMD::GetAnswer(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer)
{
	char buffer[256];
	teDcAnswer returnCode = defaultAnswer;
	printf(szQuestion);
	switch (type)
	{
	case keDlgType_OK:
		sprintf(buffer, "\n Enter any character to continue:");
	    read_from_tester(buffer);	
		return  keDC_OK;

	case  keDlgType_YESNO:
		sprintf(buffer, "\n Enter y for YES / n for NO:");
		read_from_tester(buffer);
		if (buffer != 0) {
			buffer[0] = tolower(buffer[0]);
		}
		if (strncmp(buffer,"n", 1)==0) return keDC_NO;
		return keDC_YES;

	case keDlgType_OKCANCEL:
		sprintf(buffer, "\n Enter o for OK / c for CANCEL:");
		read_from_tester(buffer);
		if (buffer != 0) {
			buffer[0] = tolower(buffer[0]);
		}
		if (strncmp(buffer,"c", 1)==0) return keDC_CANCEL;
		return keDC_OK;

	case keDlgType_YESNOCANCEL:
		sprintf(buffer, "\n Enter y for YES / n for NO / c for CANCEL:");
		read_from_tester(buffer);
		if (buffer != 0) {
			buffer[0] = tolower(buffer[0]);
		}
		if (strncmp(buffer,"n", 1)==0) return keDC_NO;
		if (strncmp(buffer,"c", 1)==0) return keDC_CANCEL;
		return keDC_YES;
	}
	return defaultAnswer;
}


// Called when property value == SYSTEM_DCV_DMD_TASK_EXECUTE
void SYSTEM_PR_DCV_DMD_TASK_DMD::execute(
   const SYSTEM_DCV_DMD_TASK_STRUCT &Value)
{
#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_DMD_TASK_DMD::execute\n");
#endif

   // Close the previous shared library, if the current task has requested a
   // different library.
   // SPR 131758:  This step is necessary at both task init time, and task
   // execute time.
   if ((m_libHandle) && (strcmp(previousLibName, Value.LibName))) {
      closeLibrary(previousLibName);
   }

   // 1.  Open shared library, if it isn't already open.
   if ((m_libDiagsHandle == 0))
   {
      openAuxLibraries(Value);
   }
   if ((m_libHandle == 0) || (strcmp(previousLibName, Value.LibName))) {
      openLibrary(Value);
      strcpy(previousLibName, Value.LibName);
   }

   // 3.  Find the wrapper we want to run, in the array of wrapper classes.
   CTaskBase* task = GetTask(Value.TaskName);


   if (! task) {
#if defined(DEBUG_PRINT)
      printf("Skipping execute for non-existent task.\n");
#endif

      return;
   }


   // 4.  Execute runTask() member function.
   task->runTask();

}

// Called when property value == SYSTEM_DCV_DMD_TASK_CLEANUP
void SYSTEM_PR_DCV_DMD_TASK_DMD::cleanup( const SYSTEM_DCV_DMD_TASK_STRUCT &Value)
{
#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_DMD_TASK_DMD::cleanup\n");
#endif
   
   // There is no cleanup function in the legacy Diamond code, so currently,
   // this driver function is a no-op.

}

// Called when property value == SYSTEM_DCV_DMD_TASK_LOAD_LIBRARY
void SYSTEM_PR_DCV_DMD_TASK_DMD::openLibrary(
   const SYSTEM_DCV_DMD_TASK_STRUCT &Value)
{
#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_DMD_TASK_DMD::openLibrary\n");
#endif
   // 1.  Open the shared library.  The library name comes from the XML task
   // description file.
   m_fullLibName = Value.LibName;
   m_libHandle = dlopen(Value.LibName, (RTLD_NOW | RTLD_LOCAL));
   if (m_libHandle == 0) {
      std::ostringstream buff;
      buff << "Unable to open shared library " << Value.LibName <<
         std::endl << dlerror() << std::endl;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff.str().c_str(), NO_SITES, StringS(""), __FILE__, __LINE__);
      return;
   }

   // 2. Run the instantiator function, "OnLibraryLoadUnison(p_taskMap)"
   // which creates an instance of each wrapper class,
   // and stores them in the m_taskList.
   // which is an std::map object associating class names to instance pointers.
   //
   // This instantiates ALL wrappers in the library.

   bool (*ptr_OnLibraryLoadUnison)(p_taskMap);
   ptr_OnLibraryLoadUnison = (bool (*)(p_taskMap)) dlsym(m_libHandle, "OnLibraryLoadUnison");
   if (!ptr_OnLibraryLoadUnison) {
      m_libHandle = 0; // leak is ignored
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to find 'OnLibraryLoadUnison(p_taskMap)' in shared library", NO_SITES, StringS(Value.LibName), __FILE__, __LINE__);
      return;
   }
   // fill the m_taskList
   (*ptr_OnLibraryLoadUnison)(&m_taskList);

  // m_taskList will be freed in closeLibrary
}


// Open any "extra" libraries (dependencies) that the legacy diags might
// depend on.  Examples:  libexec.so (contains DiagSupportLib), and
// libdiags.so
void SYSTEM_PR_DCV_DMD_TASK_DMD::openAuxLibraries(
   const SYSTEM_DCV_DMD_TASK_STRUCT &Value)
{

// We might not need to open libexec (I think it's already opened by Unison).
// However, I have observed that libdiags is needed here.  B.White

#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_DMD_TASK_DMD::openAuxLibraries\n");
#endif

   m_libDiagsHandle = dlopen("libdiags.so", (RTLD_NOW | RTLD_GLOBAL));
   if (m_libDiagsHandle == 0) {
      char buff[4096];
      snprintf(buff, sizeof(buff),
         "Unable to open shared library %s, reason: %s\n",
         "libdiags.so", dlerror());
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff, NO_SITES, StringS("libdiags.so"), __FILE__, __LINE__);
      return;
   }
#if defined(DEBUG_PRINT)
   printf("Successfully opened shared lib %s\n", "libdiags.so");
#endif


}

// Called when property value == SYSTEM_DCV_DMD_TASK_UNLOAD_LIBRARY
void SYSTEM_PR_DCV_DMD_TASK_DMD::closeLibrary(
   const char *LibName)
{
#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_DMD_TASK_DMD::closeLibrary\n");
#endif

   // Call the library Unload function, if any, to perform cleanup.
   // The Unload function is optional for now, because no libraries have one.
   // There is no error message if the function is not found

   bool (*ptr_OnLibraryUnloadUnison)(void);
   ptr_OnLibraryUnloadUnison = (bool (*)(void)) dlsym(m_libHandle, "OnLibraryUnloadUnison");
   if (ptr_OnLibraryUnloadUnison) {
      (*ptr_OnLibraryUnloadUnison)();
   }

   // Empty out the m_taskList that was filled after OnLibraryLoadUnison function call.
   // Iterate though the whole map and delete all pointed to objects
   for (taskMap::iterator tmIter = m_taskList.begin(); tmIter != m_taskList.end(); ++tmIter)
   {
      delete tmIter->second;
   }
   
   m_taskList.clear();

   // Close the shared library
   int closeStatus = dlclose(m_libHandle);
   m_libHandle = 0;
   if (closeStatus != 0) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to close shared library", NO_SITES, StringS(LibName), __FILE__, __LINE__);
      return;
   }
   m_fullLibName = "";

}


// Called when property value == SYSTEM_DCV_DMD_TASK_UNLOAD_LIBRARY
void SYSTEM_PR_DCV_DMD_TASK_DMD::closeAuxLibraries(
   const SYSTEM_DCV_DMD_TASK_STRUCT &Value)
{
#if defined(DEBUG_PRINT)
   printf("in SYSTEM_PR_DCV_DMD_TASK_DMD::closeAuxLibraries\n");
#endif

   // Close the shared libraries

   int closeStatus = dlclose(m_libDiagsHandle);
   if (closeStatus != 0) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to close shared library", NO_SITES, StringS("libdiags.so"), __FILE__, __LINE__);
      return;
   }
   m_libDiagsHandle = 0;

}

void SYSTEM_PR_DCV_DMD_TASK_DMD::Write(
   const UTL_GENERIC_STRUCT &Value)
{
	const SYSTEM_DCV_DMD_TASK_STRUCT &value = static_cast<SYSTEM_DCV_DMD_TASK_STRUCT const &> (Value);
   switch (value.Action) {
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



