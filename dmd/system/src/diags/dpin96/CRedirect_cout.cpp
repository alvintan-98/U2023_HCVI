//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CRedirect_cout.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
//
// Date:
// Author:  Emil Goranov
//
// Description:
//
//
// 02/28/05 EG: Created
//

#include "CRedirect_cout.h"

using namespace std;

/*-----------------------------------------------------------------------*/
// class CRedirect_cout - redirects 'cout' to (the input arg.) 'ostream & os'
/*-----------------------------------------------------------------------*/

CRedirect_cout::CRedirect_cout(ostream& os)
    : cout(os.rdbuf()), m_os(os), sb(os.rdbuf())
{
}

/*-----------------------------------------------------------------------*/
CRedirect_cout::~CRedirect_cout()
{
   cout.flush(); m_os.rdbuf(sb);
}

