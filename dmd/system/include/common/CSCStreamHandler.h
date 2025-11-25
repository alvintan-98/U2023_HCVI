#ifndef INCLUDE_COMMON_CSCSTREAMHANDLER_H_HEADER_INCLUDED_C01E1349
#define INCLUDE_COMMON_CSCSTREAMHANDLER_H_HEADER_INCLUDED_C01E1349
#include "CSCOutputHandler.h"

//##ModelId=3FFB00E20111
class CSCStreamHandler : public CSCOutputHandler
{
 public:
   //##ModelId=3FFB00E40024
   CSCStreamHandler() : m_fd(0) {};
   //##ModelId=414B75F2008E
   CSCStreamHandler(int fd) : m_fd(fd) {};

   //##ModelId=3FFB00E40025
   virtual ~CSCStreamHandler() {};

   //##ModelId=3FFB00E4001B
   void output(csc::CSCMsgType type, const std::string &msg);

   //##ModelId=414B75F200E8
   virtual bool isMatch(int fd) { return fd == m_fd ? true : false; };

 private:
   //##ModelId=414B75F2003E
   int m_fd;
};


#endif /* INCLUDE_COMMON_CSCSTREAMHANDLER_H_HEADER_INCLUDED_C01E1349 */
