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

#ifndef __CREDIRECT_COUT_H__
#define __CREDIRECT_COUT_H__


#include <ostream>
#include <streambuf>



/*-----------------------------------------------------------------------*/
// class CRedirect_cout - redirects 'cout' to (the input arg.) 'ostream & os'
/*-----------------------------------------------------------------------*/
class CRedirect_cout
{
public:
    CRedirect_cout(std::ostream& os);
    ~CRedirect_cout();
    std::ostream cout;
private:
    std::ostream &    m_os;
    std::streambuf  * sb;
};

#endif // __CREDIRECT_COUT_H__
