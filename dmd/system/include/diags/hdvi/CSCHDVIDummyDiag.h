#ifndef __HDVI_DUMMY_DIAGNOSTIC_TASKS__H__
#define __HDVI_DUMMY_DIAGNOSTIC_TASKS__H__
#include "CSCHDVITaskBase.h"

// Revision: $Rev: 855 $

class dummyVerification:
	public CSCHDVITaskBase
{
 public:
// Construction/destruction
    dummyVerification() {}
    ~dummyVerification() {}
// Overrided:
   virtual void registerTask();
   virtual bool test();

   virtual std::string getBuildDate();
	virtual std::string getBuildTime();
	virtual csc::UINT32 getVersion();
};


#endif //      __HDVI_DUMMY_DIAGNOSTIC_TASKS__H__
