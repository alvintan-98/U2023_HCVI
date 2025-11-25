#include <iostream>
#include <sstream>
#include "CSCTestMethod.h"

std::map<std::string,CSCTestMethodClassInfo*>*
  CSCTestMethodClassInfo::m_classInfos = 0;

CSCTestMethodClassInfo::CSCTestMethodClassInfo(const std::string& className,
  cscTestMethodConstructor constructor)
  : m_className(className),
	m_constructor(constructor)
{
	if (m_classInfos == 0) {
		m_classInfos = new std::map<std::string,CSCTestMethodClassInfo*>;
	}
	m_classInfos->insert(std::make_pair(className, this));
}

CSCTestMethodClassInfo::~CSCTestMethodClassInfo()
{
	std::map<std::string,CSCTestMethodClassInfo*>::iterator pos =
	  m_classInfos->find(m_className);
	if (pos != m_classInfos->end()) {
		m_classInfos->erase(pos);
	}
}

