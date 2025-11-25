#ifndef INCLUDE_EXEUTIL_INPUTINTERFACE_H_HEADER_INCLUDED_C0BD1A97
#define INCLUDE_EXEUTIL_INPUTINTERFACE_H_HEADER_INCLUDED_C0BD1A97

#include "CscDmdApi.h"
#include <string>

// *********************************************************************
// CLASS
//     CSCInputInterface
// Description:
//     Input interface class. It has the API functions input(), gets()
// **********************************************************************
class CSCInputInterface
{
 public:
   //  This API gets a line of input from stdin or dmd client (ite or other dmd client)
   virtual void input(char* buffer) = 0;

   //  This API implements STDIO gets for input from stdin or dmd client (ite or other dmd client)
   virtual char* gets(char* buffer) = 0;

   static CSCInputInterface* getInstance();

   // Name
   //     setInstance
   // Description
   //     set the instance for the class. This is set by test executive at init
   // time to pass the implementation object.
   static void setInstance(
      // Description:
      // Direction:
      // Unit:
      CSCInputInterface* obj);

 protected:

   CSCInputInterface();
   // copy constructor.
   CSCInputInterface(
      // Description:
      // Direction:
      // Unit:
      const CSCInputInterface & right);

 private:
   // singleton instance. It will be set at init time.
   static CSCInputInterface *m_instance;
};


#endif /* INCLUDE_EXEUTIL_INPUTINTERFACE_H_HEADER_INCLUDED_C0BD1A97 */
