#ifndef _CSC_STREAM_SERVER_H_

#include "CSCStreamSocket.h"

class CSCStreamServer : public CSCStreamSocket
{
public:
	CSCStreamServer() : m_port(static_cast<unsigned short>(-1)) {};
	CSCStreamServer(unsigned short port) : m_port(port) {};
	virtual ~CSCStreamServer() {};

	void setPort(unsigned short port) { m_port = port; }
	unsigned short getPort() const { return m_port; }

	virtual bool create();

	//bool listen(int pending = 1);

private:
	CSCStreamServer(const CSCStreamServer& source);
	CSCStreamServer& operator=(const CSCStreamServer& source);

	unsigned short m_port;
};

#define  _CSC_STREAM_SERVER_H_
#endif //-CSC_STREAM_SERVER_H_
