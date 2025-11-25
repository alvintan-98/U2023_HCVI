// ISmeGpib.h: interface for the ISmeGpib class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ISMEGPIB_H__CB310FBF_D6BA_46F7_890A_8019139921F8__INCLUDED_)
#define AFX_ISMEGPIB_H__CB310FBF_D6BA_46F7_890A_8019139921F8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "../IDriver.h"
#include <list>
#include <string>
using std::string;

typedef std::list<char*> StrLst;

// Interface for SME GPIB syntax
class IDRIVERS_API ISmeGpib  
{
public:
	ISmeGpib();
	virtual ~ISmeGpib();

};

#endif // !defined(AFX_ISMEGPIB_H__CB310FBF_D6BA_46F7_890A_8019139921F8__INCLUDED_)
