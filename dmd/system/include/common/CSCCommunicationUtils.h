#ifndef _CSC_COMMUNICATION_UTILS_H_

#include "CSCStreamSocket.h"
#include "CSCMessageTypes.h"

namespace CSC {
namespace CommunicationUtils {

extern bool sendMessage(CSCStreamSocket& sock, csc::CSCMsgType msgType,
  const std::string& message);
extern bool receiveMessage(CSCStreamSocket& sock, csc::CSCMsgType& msgType,
  std::string& message, bool block = false);
  
} // namespace CommunicationUtils
} // namespace CSC

#define  _CSC_COMMUNICATION_UTILS_H_
#endif //_CSC_COMMUNICATION_UTILS_H_
