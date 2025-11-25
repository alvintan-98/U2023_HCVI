#ifndef INCLUDE_COMMON_CSCCONSOLEHANDLER_H_HEADER_INCLUDED_C01E29B6
#define INCLUDE_COMMON_CSCCONSOLEHANDLER_H_HEADER_INCLUDED_C01E29B6
#include "CSCOutputHandler.h"

//##ModelId=3FFB00E10159
class CSCConsoleHandler : public CSCOutputHandler
{
 public:
   //##ModelId=3FFB00E201BC
   void output(csc::CSCMsgType type, const std::string &msg);

   //##ModelId=3FFB00E201C6
   CSCConsoleHandler();

   //##ModelId=3FFB00E201C7
   virtual ~CSCConsoleHandler();

};



#endif /* INCLUDE_COMMON_CSCCONSOLEHANDLER_H_HEADER_INCLUDED_C01E29B6 */
