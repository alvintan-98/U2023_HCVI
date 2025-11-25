#ifndef __XXX_TASK_EXAMPLE__H__
#define __XXX_TASK_EXAMPLE__H__

//////////////////////////////////////////////////////////////////
//
//      An example of Task class.
//      (Actually, to creatre a new task, you may copy this file 
//      with another name, change XXX below to your task name and
//      start to customize it
//
//////////////////////////////////////////////////////////////////

#include "dcTaskBase.h"
#include <string>


class taskXXX:public CTaskBase
{
   std::string m_strSerNumber;
   std::string m_strRevNumber;

 public:
// Construction/destruction
     taskXXX()
   {
   }
    ~taskXXX()
   {
   }

// Overrided:
   virtual void RegisterTask();
   virtual int RunTask();
};

#endif //      __XXX_TASK_EXAMPLE__H__
