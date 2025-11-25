//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 19 $
//   $Date: 2/25/03 3:29p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           3/18/03
//
//   Author:         don hoskin
//
//   Description: Test.exe main controller
//
//-----------------------------------------------------------------------------
#ifndef _H_TF_TEST
#define _H_TF_TEST

#include "TT_TestTable.h"

//##ModelId=3EA9AFB5018A
class TF_Test
{
public:
    //##ModelId=3EA9AFB701F3
    TF_Test();
    //##ModelId=3EA9AFB701F4
    ~TF_Test();

    //##ModelId=3EA9AFB701F5
    int	 		getNumTests();
    //##ModelId=3EA9AFB70202
    bool 		runTest( int whichTest, DS_Data *data );
    //##ModelId=3EA9AFB70205
    const char *const 	getTestName( int whichTest );
    //##ModelId=3EA9AFB70212
    void		addTest( char *name, bool( *test )( DS_Data *data ), TT_TEST_TYPE type );
    //##ModelId=40B25B1A00EC
    void		addTest( char *name, bool( *test )( DS_Data *data ));
    //##ModelId=40B25B1A0129
    void		addTest( char *name, 
		    		 bool( *test1 )( DS_Data *data, const char *path, const char *name ),
				 const char *path, const char *test );
    //##ModelId=40B25B1A01A1
    void		addTest( char *name, 
		    		 bool( *test2 )( DS_Data *data, const char *tool_path, const char *tool_name,
					 			const char *script_path, const char *script_name,
								const char *tool_log_path, const char *tool_log_name,
								const char *tp_log_name,
								bool tp_log_all ),
				 const char *tool_path, const char *tool_name,
				 const char *script_path, const char *script_name,
				 const char *tool_log_path, const char *tool_log_name,
				 const char *tp_log_name, bool tp_log_all );
    //##ModelId=40C09DEC00EF
    void		addTest( char *name, bool( *test3 )( DS_Data *data, const char *path,
			    						    const char *diag, 
									    const char *log ), 
		    		 const char *path, 
				 const char *diag, 
				 const char *log );
    //##ModelId=3EFB69EE03B9
    TT_TEST_TYPE	getTestType( int whichTest );
	
protected:
    //##ModelId=3EA9AFB701E4
    TT_TestTable   table;
};


#endif
