#if !defined(_MSC_VER)
#include <unistd.h>
#endif
#include <stdlib.h>
#include "CSCStreamHandler.h"

//##ModelId=3FFB00E4001B
void CSCStreamHandler::output(csc::CSCMsgType type, const std::string &msg)
{
	switch (type) {
	  case csc::DmdCommand_T:
		break;
	  default:
		lock();
		write(m_fd, msg.c_str(), msg.size());
		unlock();
		break;
	}
}
