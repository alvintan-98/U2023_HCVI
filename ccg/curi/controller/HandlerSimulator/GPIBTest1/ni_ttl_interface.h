#pragma once
#ifndef __NI_TTL_INTERFACE_HEADER_INCLUDED__

#include <map>
#include <list>

typedef std::map<std::string, unsigned int, std::less<std::string> > T_NI_PORT_REFS;
class ni_ttl_interface {
private:
	T_NI_PORT_REFS m_portIdRefs;
	bool negativeOutputPulse;
	bool negativeInputPulse;
public:
	ni_ttl_interface();
	virtual ~ni_ttl_interface();

	bool createOutputPort(const std::string& portRef, const std::string& portInfo, bool negative);
	bool createInputPort(const std::string& portRef, const std::string& portInfo);
	bool writeToPort(const std::string& portRef, unsigned long portData, const std::string& sotRef = "");
	bool writeToPortEow(const std::string& portRef);
	bool writeToPortSotSync(const std::string& portRef);
	bool readFromPort(const std::string& portRef, unsigned long& portData, double timeout = 0.5);
};


#define __NI_TTL_INTERFACE_HEADER_INCLUDED__
#endif // __NI_TTL_INTERFACE_HEADER_INCLUDED__
