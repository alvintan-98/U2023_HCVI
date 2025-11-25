#ifndef  _CSC_PORTS_H_

namespace CSC {
namespace Ports {

const unsigned short Control = 3001;
const unsigned short Stdin = 3002;
const unsigned short StdinParser = 3003;
const unsigned short Async = 3004;
const unsigned short AsyncRemoteInterface = 3005;
const unsigned short AsyncControl = 3006;
const unsigned short AWTData = 3007;
const unsigned short AWTNotification = 3008;
const unsigned short PriorityDaemon = 3009;

const unsigned short SessionMin = 1;
const unsigned short SessionMax = 99;

} // namespace CSC
} // namespace Ports

#define   _CSC_PORTS_H_
#endif // _CSC_PORTS_H_
