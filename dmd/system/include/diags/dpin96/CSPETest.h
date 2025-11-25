//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSPETest.h $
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

#ifndef __CSPETEST_H__
#define __CSPETEST_H__

#include <string>
#include "DPIN96CalDefs.h"
#include "CRedirect_cout.h"


class SPEController;    // forward declaration

/*-----------------------------------------------------------------------*/
class SPETest : public CRedirect_cout
{
public:
    SPETest (SPEController * _ctrl, TDpinCard* _dpin); 
    SPEController * parent();
    TDpinCard * get_dpin();
    bool execute(SPETest *test);
    std::string& set_name(char * _name);
    std::string& get_name();
    std::string& set_desc(char * _desc);
    std::string& get_desc();
    std::string& set_details(char * _details);
    std::string& add_details(char * _details);
    std::string& get_details();
    void set_test_mode(TTestMode mode);
    TTestMode get_test_mode();
private:
    SPEController * ctrl;
    TDpinCard     * dpin;
    std::string     name;
    std::string     desc;
    std::string     details;
    TTestMode       test_mode;
};

#endif // __CSPETEST_H__
