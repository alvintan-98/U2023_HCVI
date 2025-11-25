#ifndef INCLUDE_COMMON_CSCFILEHANDLER_H_HEADER_INCLUDED_C01E66A4
#define INCLUDE_COMMON_CSCFILEHANDLER_H_HEADER_INCLUDED_C01E66A4
#include "CSCOutputHandler.h"
#include <fstream>

//##ModelId=3FFB00E2007B
class CSCFileHandler : public CSCOutputHandler
{
 public:
   //##ModelId=3FFB00E3034D
   void output(csc::CSCMsgType type, const std::string &msg);

   //##ModelId=3FFB00E30357
   CSCFileHandler(csc::CSCMsgType type, const std::string &filename);

   //##ModelId=3FFB00E30361
   virtual bool isSameType(csc::CSCMsgType type);


   // close the file descriptor.
   //##ModelId=40C4F19603CA
   void close();

   //##ModelId=3FFB00E3036C
   virtual ~CSCFileHandler();
 private:
   CSCFileHandler(const CSCFileHandler& source);
   CSCFileHandler& operator=(const CSCFileHandler& source);
   csc::CSCMsgType m_msgType;
   std::string m_file;
   std::ofstream m_fstream;

};



#endif /* INCLUDE_COMMON_CSCFILEHANDLER_H_HEADER_INCLUDED_C01E66A4 */
