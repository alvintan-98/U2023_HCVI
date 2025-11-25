#ifndef __CCEA_CORBALINK_HEADER_INCLUDED__

#include <robotInterface.h>
#include <string>

class externalToCuri {
	CORBA::ORB_var orb;
	CORBA::Object_var obj;
	com::credence::apps::isg::interfaceControl::robots_var curiConn;
	std::string m_sior;
	bool m_haveCorbaLink;

public:
	externalToCuri(const std::string& oirStr);
	bool init(void);
	inline const std::string& IOR(void) { return m_sior; }
    bool equipmentCommand(const std::string& token, std::string& value);
	bool equipmentCommand(const std::string& token, const std::string& param);
	bool equipmentCommand(const std::string& token, const std::string& param, std::string& value);
	bool getS(const std::string& token, std::string& value);
	bool setS(const std::string& token, const std::string& value);

};
	
#define __CCEA_CORBALINK_HEADER_INCLUDED__
#endif // __CCEA_CORBALINK_HEADER_INCLUDED__