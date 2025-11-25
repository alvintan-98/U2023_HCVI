#include "CSCStreamSocket.h"
#include "CSCMessageTypes.h"

#if defined(_MSC_VER)
#pragma warning(disable : 4100)
#endif

#include <cstring>

namespace CSC {
namespace CommunicationUtils {

bool sendMessage(CSCStreamSocket& sock, csc::CSCMsgType msgType,
  const std::string& message)
{
	// NOTE: The preferred method to send a message is in three pieces;
	// the type, the length, and the message.  However, even with TCP_NODELAY
	// option set for the TCP layer, buffering is sometimes seen causing
	// upto a 40ms delay in receiving the message.  Thus, the only reliable
	// way to send a message with no buffering in the TCP layer is to send
	// it in one write (send(2) in the socket class).  Thus, repacked
	// the message in a buffer and send all at once.  GPZ - 01/18/07
#if 0
	char type = static_cast<char>(msgType);
	if (sock.writeChar(type) == false) {
		return false;
	}
	unsigned int len = static_cast<unsigned int>(message.size());
	if (sock.writeUint(len) == false) {
		return false;
	}
	return sock.writeString(message);
#endif
	char type = static_cast<char>(msgType);
	unsigned int len = static_cast<unsigned int>(message.size());
	unsigned int msgLen = sizeof(type) + sizeof(len) + len;
	unsigned char *msgBuf = new unsigned char[msgLen];
	unsigned char *mp = msgBuf;
	::memcpy(mp, &type, sizeof(type));
	mp += sizeof(type);
	::memcpy(mp, &len, sizeof(len));
	mp += sizeof(len);
	::memcpy(mp, message.data(), len);
	bool status = sock.writeData(msgBuf, msgLen);
	delete [] msgBuf;
	return status;
}

bool receiveMessage(CSCStreamSocket& sock, csc::CSCMsgType& msgType,
  std::string& message, bool block)
{
	char type;
#if defined(_MSC_VER)
	if (sock.readChar(type) == false) {
#else
	if (sock.readChar(type, block) == false) {
#endif
		return false;
	}
	msgType = static_cast<csc::CSCMsgType>(type);
	unsigned int len;
	if (sock.readUint(len) == false) {
		return false;
	}
	return sock.readString(message, len);
}
  
} // namespace CommunicationUtils
} // namespace CSC
