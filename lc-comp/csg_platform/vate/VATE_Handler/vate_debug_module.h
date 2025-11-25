#ifndef __VATE_DEBUG_MODULE_H_INCLUDED__
#if 0
#define _INCLUDE_DEBUG_FUNCTIONS_
bool debugStreamActive(void);
bool debugStreamActive(bool active);
bool debugStreamActive(bool active, const std::string& debugFile);
std::ostream& getDebugStream(void);

#define MINIMUM_TRACE_LEVEL (0x00000001 << 0)
#define FUNCTION_TRACE		(0x00000001 << 1)
bool sendToDebugStream(const std::string& data, unsigned long debugLevel = MINIMUM_TRACE_LEVEL);
#else
//#define debugStreamActive(a)
#define debugStreamActive(a, b)
#define  sendToDebugStream(d, FUNCTION_TRACE)
#endif

#define __VATE_DEBUG_MODULE_H_INCLUDED__
#endif // __VATE_DEBUG_MODULE_H_INCLUDED__
