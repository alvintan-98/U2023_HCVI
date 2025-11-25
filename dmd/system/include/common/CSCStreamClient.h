#ifndef _CSC_STREAM_CLIENT_H_

#include "CSCStreamSocket.h"

class CSCStreamClient : public CSCStreamSocket
{
public:  
	CSCStreamClient() : m_port(static_cast<unsigned short>(-1)) {};
	CSCStreamClient(unsigned short port) : m_port(port) {};
	virtual ~CSCStreamClient() {};

	void setPort(unsigned short port) { m_port = port; }
	unsigned short getPort() const { return m_port; }

	//bool connect(const std::string& hostName, bool noDelay = true);
	bool isConnected() const {
#if defined(_MSC_VER)
		return m_socket == INVALID_SOCKET ? false : true;
#else
		return m_socket >= 0 ? true : false;
#endif
	};

private:
	CSCStreamClient(const CSCStreamClient& source);
	CSCStreamClient& operator=(const CSCStreamClient& source);

	unsigned short m_port;
};

#define  _CSC_STREAM_CLIENT_H_
#endif //-CSC_STREAM_CLIENT_H_
