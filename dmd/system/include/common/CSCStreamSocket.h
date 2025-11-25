#ifndef _CSC_STREAM_SOCKET_H_

#if defined(_MSC_VER)
#include <Winsock.h>
#endif
#include <string>

class CSCStreamSocket
{
public:
	CSCStreamSocket() :
#if defined(_MSC_VER)
	  m_socket(INVALID_SOCKET),
#else
	  m_socket(-1),
#endif
	  m_lastCount(0),
	  m_errno(0) {};
	CSCStreamSocket(int sock) : m_socket(sock), m_lastCount(0), m_errno(0) {};
	virtual ~CSCStreamSocket() { close(); };

	virtual bool create();
	void close();

	bool readChar(char& data, bool block = true);

	bool readUint(unsigned int& data, bool block = true);

	bool readString(std::string& data, unsigned int len, bool block = true);

	bool writeData(const unsigned char *data, unsigned int len);

#if defined(_MSC_VER)
	SOCKET getFd() const { return m_socket; }
#else
	int getFd() const { return m_socket; }
#endif
	int getLastCount() const { return m_lastCount; }
	int getLastError() const { return m_errno; }
	std::string getLastErrorString() const { return m_errStr; };

	static std::string host2IpAddress(const std::string &hostName);
	//static bool isLocalHost(const std::string& hostName);

protected:
	std::string getError() const;

#if defined(_MSC_VER)
	SOCKET m_socket;
#else
	int m_socket;
#endif
	int m_lastCount;
#if defined(_MSC_VER)
	DWORD m_errno;
#else
	int m_errno;
#endif
	std::string m_errStr;

private:
	CSCStreamSocket(const CSCStreamSocket& source);
	CSCStreamSocket& operator=(const CSCStreamSocket& source);

	int read(unsigned char *buf, unsigned int len, bool block);
	int write(const unsigned char *buf, unsigned int len);
};

#define  _CSC_STREAM_SOCKET_H_
#endif //-CSC_STREAM_SOCKET_H_
