#if !defined(_MSC_VER)
#include <sys/select.h>
#endif
#include "CSCOICRemoteInputHandler.h"
#include "CSCOICRemoteInterface.h"

using namespace CSC::OIC;

wxThread::ExitCode RemoteInputHandler::Entry()
{
	while (TestDestroy() == false) {
#if !defined(_MSC_VER)
		fd_set readFds;
		FD_ZERO(&readFds);
#endif
		int asyncFd;
		// Interface::getInputSocket
		try {
			asyncFd = RemoteInterface::getInstance()->getInputSocket();
		} catch (...) {
			break;
		}
		if (asyncFd == CSC::Remote::InvalidSocket) {
			break;
		}
#if !defined(_MSC_VER)
		FD_SET(asyncFd, &readFds);
		struct timeval tv;
		tv.tv_sec = 0;
		tv.tv_usec = 100000;
		if (::select(asyncFd + 1, &readFds, 0, 0, &tv) <= 0) {
			continue;
		}
		if (FD_ISSET(asyncFd, &readFds)) {
#endif
			try {
				RemoteInterface::getInstance()->processInput();
			} catch (...) {
				break;
			}
#if !defined(_MSC_VER)
		}
#endif
	}
	return 0;
}
