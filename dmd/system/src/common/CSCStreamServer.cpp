#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include "CSCStreamServer.h"
#include <string>

bool CSCStreamServer::create()
{
	m_errno = 0;
	int val = 1;
	if (CSCStreamSocket::create() == true) {
		if (::setsockopt(m_socket, SOL_SOCKET, SO_REUSEADDR, &val, sizeof val)
		  < 0) {
			m_errno = errno;
			m_errStr = "CSCStreamSocket::setsockopt::socket():";
			m_errStr += getError();
		}
		return m_errno == 0 ? true : false;
	} else {
		return false;
	}
}

