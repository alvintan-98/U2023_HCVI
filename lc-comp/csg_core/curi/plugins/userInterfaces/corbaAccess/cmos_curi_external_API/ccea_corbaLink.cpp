#include "stdafx.h"

#include "ccea_corbaLink.h"
#include <string>


externalToCuri::externalToCuri(const std::string& oirStr)
{
	m_sior = oirStr;
	m_haveCorbaLink = false;
}

bool externalToCuri::init(void)
{
	try {
			int argc = 0;
			char *argv[] = { "" };

			orb = CORBA::ORB_init(argc, argv, "omniORB3");
			obj = orb->string_to_object(m_sior.c_str());
			curiConn = com::credence::apps::isg::interfaceControl::robots::_narrow(obj);
			m_haveCorbaLink = true;
//	curiConn->invoke_param("GPIB Link:Meter:write", "Hello World");
//	curiConn->invoke("GPIB Link:Meter:Read"); // No backgrounding <Not really implemented yet!>

//	std::string result = curiConn->getS("GPIB Link:Meter:Read");
//	int len = result.length();
//	len++;
	} catch (...) {}

	return m_haveCorbaLink;
}

bool externalToCuri::equipmentCommand(const std::string& token, std::string& value)
{
	if (CORBA::is_nil(curiConn)) return false;
	try {
		curiConn->invoke(token.c_str());
		value = curiConn->getS(token.c_str());
	}
	catch (...) {
		return false;
	}
	return true;
}

bool externalToCuri::equipmentCommand(const std::string& token, const std::string& param)
{
	if (CORBA::is_nil(curiConn)) return false;
	try {
		curiConn->invoke_param(token.c_str(), param.c_str());
	}
	catch (...) {
		return false;
	}
	return true;
}

bool externalToCuri::equipmentCommand(const std::string& token, const std::string& param, std::string& value)
{
	if (CORBA::is_nil(curiConn)) return false;
	try {
		curiConn->invoke_param(token.c_str(), param.c_str());
		value = curiConn->getS(token.c_str());
	}
	catch (...) {
		return false;
	}
	return true;
}

bool externalToCuri::getS(const std::string& token, std::string& value)
{
	if (CORBA::is_nil(curiConn)) return false;
	try {
		value = curiConn->getS(token.c_str());
	}
	catch (...) {
		return false;
	}
	return true;
}

bool externalToCuri::setS(const std::string& token, const std::string& value)
{
	if (CORBA::is_nil(curiConn)) return false;
	try {
		curiConn->setS(token.c_str(), value.c_str());
	}
	catch (...) {
		return false;
	}
	return true;
}


