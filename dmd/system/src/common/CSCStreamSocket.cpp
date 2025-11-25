#if !defined(_MSC_VER)
#include <string.h>
#include <netdb.h>
#include <fcntl.h>
#include <unistd.h>
#endif
#include "CSCStreamSocket.h"


static const std::string noSocket = "CSCStreamSocket: need to create socket";

bool CSCStreamSocket::create()
{
	m_errStr.clear();
	m_errno = 0;
#if defined(_MSC_VER)
	if ((m_socket = ::socket(PF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
#else
	if ((m_socket = ::socket(PF_INET, SOCK_STREAM, 0)) < 0) {
#endif
#if defined(_MSC_VER)
		m_errno = ::WSAGetLastError();
#else
		m_errno = errno;
#endif
		m_errStr = "CSCStreamSocket::create::socket():";
		m_errStr += getError();
	}
	return m_errno == 0 ? true : false;
}

void CSCStreamSocket::close()
{
#if defined(_MSC_VER)
	if (m_socket != INVALID_SOCKET) {
		::closesocket(m_socket);
	}
	m_socket = INVALID_SOCKET;
#else
	if (m_socket >= 0) {
		::close(m_socket);
	}
	m_socket = -1;
#endif
}

bool CSCStreamSocket::readChar(char& data, bool block)
{
	m_errStr.clear();
	if (m_socket >= 0) {
		if (read((unsigned char *)&data, sizeof(char), block) != 0) {
			m_errStr = "CSCStreamSocket::readChar::read():";
		}
		if (m_errStr.empty() == false) {
			m_errStr += getError();
		}
	} else {
		m_errStr = noSocket;
	}
	return m_errno == 0 ? true : false;
}


bool CSCStreamSocket::readUint(unsigned int& data, bool block)
{
	m_errStr.clear();
	if (m_socket >= 0) {
		if (read((unsigned char *)&data, sizeof(unsigned int), block) != 0) {
			m_errStr = "CSCStreamSocket::readUint::read():";
		}
		if (m_errStr.empty() == false) {
			m_errStr += getError();
		}
	} else {
		m_errStr = noSocket;
	}
	return m_errno == 0 ? true : false;
}

bool CSCStreamSocket::readString(std::string& data, unsigned int len,
  bool block)
{
	m_errStr.clear();
	if (m_socket >= 0) {
		data.clear();
		unsigned char *buffer = new unsigned char[len];
		if (read(buffer, len, block) != 0) {
			m_errStr = "CSCStreamSocket::readString::read():";
		} else {
			data.append((const char *)buffer, len);
		}
		delete [] buffer;
	} else {
		m_errStr = noSocket;
	}
	if (m_errStr.empty() == false) {
		m_errStr += getError();
	}
	return m_errno == 0 ? true : false;
}

bool CSCStreamSocket::writeData(const unsigned char *data, unsigned int len)
{
	m_errStr.clear();
	if (m_socket >= 0) {
		if (write(data, len) != 0) {
			m_errStr = "CSCStreamSocket::writeString::write():";
		}
		if (m_errStr.empty() == false) {
			m_errStr += getError();
		}
	} else {
		m_errStr = noSocket;
	}
	return m_errno == 0 ? true : false;
}

std::string CSCStreamSocket::getError() const
{
	std::string error;
#if defined(_MSC_VER)
	LPTSTR lpMsgBuf;
	if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER |
	  FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
	  0, m_errno, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
	  (LPTSTR)&lpMsgBuf, 0, 0) != 0) {
		error = lpMsgBuf;
		LocalFree(lpMsgBuf);
	}
#else
    char szError[1024];
	error = strerror_r(m_errno, szError, 1024);
#endif
	return error;
}


int CSCStreamSocket::read(unsigned char *buf, unsigned int len, bool block)
{
	m_errno = 0;
	int bytesRead, totalRead = 0;
#if !defined(_MSC_VER)
	int saveFlags;
#endif
	if (block == false) {
#if !defined(_MSC_VER)
		saveFlags = fcntl(m_socket, F_GETFL);
		fcntl(m_socket, F_SETFL, saveFlags | O_NONBLOCK);
#endif
	}
	while (len > 0) {
#if defined(_MSC_VER)
		bytesRead = ::recv(m_socket, (char *)buf + totalRead, len, 0);
		if (bytesRead == 0) {
			// Other side has closed the socket.
			m_errno = WSAESHUTDOWN;
			break;
		} else if (bytesRead == SOCKET_ERROR) {
			m_errno = ::WSAGetLastError();
			break;
		} else {
			totalRead += bytesRead;
			len -= bytesRead;
		}
#else
		errno = 0;
		bytesRead = ::recv(m_socket, buf + totalRead, len, MSG_WAITALL);
		if (bytesRead >= 0) {
			totalRead += bytesRead;
		}
		if (bytesRead < static_cast<int>(len) && block == false) {
			m_errno = EAGAIN;
			break;
		}
		if (errno != 0 && errno != EINTR && errno != EAGAIN) {
			m_errno = errno;
			break;
		}
		if (bytesRead >= 0) {
			len -= bytesRead;
		}
#endif
	}
	if (block == false) {
#if !defined(_MSC_VER)
		fcntl(m_socket, F_SETFL, saveFlags);
#endif
	}
	m_lastCount = totalRead;
	return m_errno;
}

int CSCStreamSocket::write(const unsigned char *buf, unsigned int len)
{
	m_errno = 0;
	int bytesWritten, totalWritten = 0;
	while (len > 0) {
#if !defined(_MSC_VER)
		errno = 0;
#endif
		const char *msg = (char *)buf + totalWritten;
		bytesWritten = ::send(m_socket, msg, len, 0);
#if defined(_MSC_VER)
		if (bytesWritten == SOCKET_ERROR) {
			m_errno = ::WSAGetLastError();
			break;
		}
#else
		if (errno != 0 && errno != EINTR && errno != EAGAIN) {
			m_errno = errno;
			break;
		}
#endif
		if (bytesWritten >= 0) {
			len -= bytesWritten;
			totalWritten += bytesWritten;
		}
	}
	m_lastCount = totalWritten;
	return m_errno;
}
