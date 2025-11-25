// TesterAPIWrap.cpp: implementation of the CTesterAPIWrap class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfx.h"
#include "TesterAPIWrap.h"

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CTesterAPIWrap::CTesterAPIWrap()
{
}

CTesterAPIWrap::~CTesterAPIWrap()
{
}


void CTesterAPIWrap::AddAPItoMap( CAPIMap &apimap )
{
	// Should call this function for all base classes for them to add their APIs to common map

	CRf16APIWrap::AddAPItoMap( apimap );
	COviAPIWrap::AddAPItoMap( apimap );
}
