
#if !defined(_DMD_DCV_TASK_H_)
#define _DMD_DCV_TASK_H_

//#include "Unison.h"
#include "UnisonDriver.h"
//#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "dcInterfaceDef.h"
#include "sstream"
#include "stdarg.h"
#include "cstring"
#include "cstdio"
#include "cstdlib"
#include "dmd_task_map.h"

// This file contains declarations shared by the various system physical
// driver .cpp files.

class SYSTEM_PR_DCV_DMD_TASK_DMD: public UTL_PROPERTY_STRUCT
{

public:
	SYSTEM_PR_DCV_DMD_TASK_DMD() :  // xtor
		UTL_PROPERTY_STRUCT(UTL::SYSTEM_PR_DCV_DMD_TASK,  // property id
            (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE))
	{
      m_libHandle = 0;
      m_libDiagsHandle = 0;
      m_classInstance = 0;
      m_fullLibName = "";
	}

	virtual ~SYSTEM_PR_DCV_DMD_TASK_DMD() {} ;
	void Write(const UTL_GENERIC_STRUCT &DMD_Task_Struct);
   CTaskBase* GetTask(const std::string& className);
   static void read_from_tester(char* buff);
   static teDcAnswer GetAnswer(const char* szQuestion, teDcAnswerChoice type, teDcAnswer defaultAnswer);

private:
   // The following 5 member func's are not part of the regular physical
   // driver API; they are subroutines called by Write().  They've been
   // separated for code clarity.
	void initialize(const SYSTEM_DCV_DMD_TASK_STRUCT &DMD_Task_Struct);
	void execute( const SYSTEM_DCV_DMD_TASK_STRUCT &DMD_Task_Struct);
	void cleanup( const SYSTEM_DCV_DMD_TASK_STRUCT &DMD_Task_Struct);
	void  openLibrary(const SYSTEM_DCV_DMD_TASK_STRUCT &DMD_Task_Struct);
	void closeLibrary(const char *libName);
	void  openAuxLibraries(const SYSTEM_DCV_DMD_TASK_STRUCT &DMD_Task_Struct);
	void closeAuxLibraries(const SYSTEM_DCV_DMD_TASK_STRUCT &DMD_Task_Struct);

private:
   void *m_classInstance;  // just one instance for now; we'll use a "map" soon.
   void *m_libHandle;
   void *m_libDiagsHandle;
   std::string m_fullLibName;
   taskMap m_taskList;  // task map object residing in each diag library
};

#endif
