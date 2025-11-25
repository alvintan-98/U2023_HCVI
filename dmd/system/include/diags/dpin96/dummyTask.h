#ifndef _DUMMY_TASK_H_
#define _DUMMY_TASK_H_

#include "cdmTaskWriterInterface.h"

// This dummy task class intended for use with SPE controller rev 1.


class CSCdummyTask : public cdmTaskWriterInterface
{
public:
   CSCdummyTask()  {} ;
   virtual ~CSCdummyTask()  {} ;

   // registerTask() and runTask() should never be called
   // for this class, so let them assert if someone tries
   // to do so.
   void registerTask() { assert(0); };
   void runTask() { assert(0); };
};


#endif // _DUMMY_TASK_H_

