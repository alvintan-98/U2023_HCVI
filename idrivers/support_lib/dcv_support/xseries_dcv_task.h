#pragma once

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
//



//These are testscape headers - must include before UTL headers
#include "DeviceTestObject.h" 

//This is for StiInstrumentConfig
#include "Ovi/Ovi.h"   // for IDRIVERS_API

#include "UnisonDriver.h"





typedef void (*BOARDDRIVERLOAD) (int, TESTHEAD_SLOT_TYPE, void*);
typedef void (*BOXDRIVERLOAD)   (int, BOX_TYPE,           void*);
extern IDRIVERS_API void LoadIDriversInTestProgram (BOARDDRIVERLOAD loadBoardDriver, BOXDRIVERLOAD loadBoxDriver);

extern IDRIVERS_API StiInstrumentConfig* GetIDriverTesterConfig (void);

DRIVER_API int CheckCalWriteAccess(char *driverName, UINT slot);
DRIVER_API void EnvisionGetDlogDir(char * dir);
DRIVER_API void SetDLogFile(FILE* fp);
DRIVER_API void EnvisionGetVarDir(char * dir);

DRIVER_API TESTHEAD_SLOT_TYPE GetSlotType(int slot);

DRIVER_API int StartDiag (char *diag_name, int slot, VERIFY_TYPE vtype,unsigned int * extm_abort_flag);



// X-Series System physical driver properties for diags / DCV.  Implementation
// of physical driver functions related to X-Series instruments.  The basic
// orgainzation and structure is a copy of Ben White's DMD implementaion.  The
// execute function is an attempt to duplicate the functionality of the
// 'CheckerLoop' function in the current TestScape diagnostics.  The
// difference being that this function loops over all slots for a given task
// instead of looping over all tasks (described in the .var file) for a each
// slot.

// Diag driver properties.  By convention, the trailing "XS" in the name
// indicates the XS physical driver.  The "XS" in the middle is carried
// over from the generic driver property ID.
class SYSTEM_PR_DCV_XS_MS_TASK_XS : public UTL_PROPERTY_STRUCT
{

   public:
      SYSTEM_PR_DCV_XS_MS_TASK_XS() :  // xtor
         UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_XS_MS_TASK,  // property id
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE))
      {
         m_libHandle = 0;
         m_libDiagsHandle = 0;
         m_classInstance = 0;
         m_fullLibName = "";
      }

      virtual ~SYSTEM_PR_DCV_XS_MS_TASK_XS() {} ;
      void Write(const UTL_GENERIC_STRUCT &XS_Task_Struct);

   private:
      // The following 5 member func's are not part of the regular physical
      // driver API; they are subroutines called by Write().  They've been
      // separated for code clarity.
      void initialize(const SYSTEM_DCV_XS_TASK_STRUCT &DCV_XS_Task_Struct);
      void execute( const SYSTEM_DCV_XS_TASK_STRUCT &DCV_XS_Task_Struct);
      void SaveCalForXBoards(void); 
      void cleanup( const SYSTEM_DCV_XS_TASK_STRUCT &DCV_XS_Task_Struct);
      void  openLibrary(const SYSTEM_DCV_XS_TASK_STRUCT &DCV_XS_Task_Struct);
      void closeLibrary(const char *libName);
      void  openAuxLibraries(const SYSTEM_DCV_XS_TASK_STRUCT &DCV_XS_Task_Struct);
      void closeAuxLibraries(const SYSTEM_DCV_XS_TASK_STRUCT &DCV_XS_Task_Struct);
      void setCharParamsDCV(StiDeviceTestObject* testExec);

      void *m_classInstance;  // just one instance for now; we'll use a "map" soon.
      void *m_libHandle;
      void *m_libDiagsHandle;
      std::string m_fullLibName;

      //Define standard function pointers.  By 'standard' it is meant that all
      //legacy TestScape CCV programs have them defined
      typedef void (*BOARDDRIVERLOAD) (int, TESTHEAD_SLOT_TYPE, void*);
      typedef void (*BOXDRIVERLOAD)   (int, BOX_TYPE,           void*);
      typedef void       (*APPLOAD)    (StiDeviceTestObject*);
      typedef void       (*APPSTART)   (void);
      typedef CCV_STATE  (*APPEND)     (void);
      typedef void       (*APPUNLOAD)  (void);
      typedef void       (*APPINITTEST)  (void);
      typedef CCV_STATE  (*APPRUNTEST) (void);
      typedef void       (*APPCLEANUPTEST)  (void);
      typedef void       (*CALSETUP)   (int, VERIFY_TYPE);

      //Declare standard function pointers
      BOARDDRIVERLOAD loadBoardDriver;
      BOXDRIVERLOAD   loadBoxDriver;
      APPLOAD         initializeSystem;
      APPSTART        initializeTest;
      APPEND          endTest;
      APPUNLOAD       unloadTest;
      APPINITTEST     testInit;
      APPRUNTEST      runTest;
      APPCLEANUPTEST  testCleanup;
      CALSETUP        setupCheckCalVerify;

      StiDeviceTestObject *testExec;
      BOOL simulation;

      VERIFY_TYPE  progType;
      char boardName[128];
      const char *name;

      int startSlot, endSlot;
};  // class SYSTEM_PR_DCV_XS_MS_TASK_XS




// =============================================================================

// HSIO diag driver properties.  By convention, the trailing "XS" in the name
// indicates the XS physical driver.
class SYSTEM_PR_DCV_HSIO_TASK_XS : public UTL_PROPERTY_STRUCT
{

   public:
      SYSTEM_PR_DCV_HSIO_TASK_XS() :  // xtor
         UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_HSIO_TASK,  // property id
                             (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE))
      {
         m_libHandle = 0;
         m_libDiagsHandle = 0;
         m_classInstance = 0;
         m_fullLibName = "";
      }

      virtual ~SYSTEM_PR_DCV_HSIO_TASK_XS() {} ;
      void Write(const UTL_GENERIC_STRUCT &SYSTEM_DCV_XS_Task_Struct);

   private:
      // The following 5 member func's are not part of the regular physical
      // driver API; they are subroutines called by Write().  They've been
      // separated for code clarity.
      void initialize(const SYSTEM_DCV_HSIO_TASK_STRUCT &DCV_XS_Task_Struct);
      void execute( const SYSTEM_DCV_HSIO_TASK_STRUCT &DCV_XS_Task_Struct);
      void cleanup( const SYSTEM_DCV_HSIO_TASK_STRUCT &DCV_XS_Task_Struct);
      void  openLibrary(const SYSTEM_DCV_HSIO_TASK_STRUCT &DCV_XS_Task_Struct);
      void closeLibrary(const char *libName);
      void  openAuxLibraries(const SYSTEM_DCV_HSIO_TASK_STRUCT &DCV_XS_Task_Struct);
      void closeAuxLibraries(const SYSTEM_DCV_HSIO_TASK_STRUCT &DCV_XS_Task_Struct);

      void *m_classInstance;  // just one instance for now; we'll use a "map" soon.
      void *m_libHandle;
      void *m_libDiagsHandle;
      std::string m_fullLibName;
      BOOL simulation;

      //Define standard function pointers.  By 'standard' it is meant that all
      //legacy TestScape CCV programs have them defined
      typedef CCV_STATE  (*APPRUNTEST) (void);

      //Declare standard function pointers
      APPRUNTEST runTest;
      
      VERIFY_TYPE  progType;
      char boardName[128];
      const char *name;

      int startSlot, endSlot;
};  // class SYSTEM_PR_DCV_HSIO_TASK_XS



// ***************************************************************************** 
