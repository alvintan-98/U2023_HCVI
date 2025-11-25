#include <cmos_curi_platform.h>
#include <evxa/EVXA.hxx>
#include <evxa/EVX_Types.hxx>
#include "testerAccess.h"


/////////////////////////////////////////////////////
// 
// This file contains the initializers and the stub
// return functions.
// 

CtesterAccess::CtesterAccess() : m_access(NULL)
{
}

CtesterAccess::CtesterAccess(const CtesterAccess& ta) : m_access(NULL)
{
	m_access = ta.m_access;
}

CtesterAccess CtesterAccess::operator=(CtesterAccess& ta)
{
	m_access = ta.m_access;
	return *this;
}

CtesterAccess::~CtesterAccess()
{
	m_access =  NULL;
}

//#include <iostream>
//bool CtesterAccess::startActiveSites(unsigned long siteSize, int whichSites[], int xCoOrds[], int yCoOrds[])
//{
//	std::cout << "Wrong startActiveSites..." << std::endl;
//	return false;
//}

// The following are the default returns, an overloaded class that
// knows how to get the information should do the real work.
// In this case, it will be CfaTester, The curiMethod will overload it sightly differntly.
// 
// 
#if 0
bool CtesterAccess::getLotInformation(EVX_LOTINFO_TYPE whichInfo, std::string& lotInfo, long whichHead)
{
	return false;
}

bool CtesterAccess::setLotInformation(EVX_LOTINFO_TYPE whichInfo, const std::string& lotInfo, long whichHead)
{
	return false;
}

#endif
