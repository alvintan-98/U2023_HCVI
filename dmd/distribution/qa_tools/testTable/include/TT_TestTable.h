//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 2/25/03 3:32p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile: $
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
//   Description: Table used for flow control of unit tests for a class
//
//-----------------------------------------------------------------------------
#ifndef _H_TT_UNIT_TEST_TABLE
#define _H_TT_UNIT_TEST_TABLE

#include "TT_TestTableEntry.h"
#include "DS_Data.h"

#define TT_UNIT_TEST_TABLE_SIZE 997

//##ModelId=3E7910B202AE
class TT_TestTable
{
  public: 
    //##ModelId=3E7910B3029A
      TT_TestTable();
    //##ModelId=3E7910B3029B
      ~TT_TestTable();

    //##ModelId=3E7910B302A4
      void  setNextEntry( char *name, bool( *test )( DS_Data *data ), TT_TEST_TYPE type );
    //##ModelId=40B25B1A0327
      void  setNextEntry( char *name,
		          bool( *test1 )( DS_Data *data, const char *path, const char *test ),
			  const char *path,
			  const char *test,
		     	  TT_TEST_TYPE type );
    //##ModelId=40B25B1A03B3
      void  setNextEntry( char *name,
		      	  bool( *test2 )( DS_Data *data,
				  	  const char *tool_path, const char *tool_name,
					  const char *script_path, const char *script_name,
					  const char *tool_log_path, const char *tool_log_name,
					  const char *tp_log_name,
					  bool tp_log_all ),
		  	  const char *tool_path, const char *tool_name,
			  const char *script_path, const char *script_name,
			  const char *tool_log_path, const char *tool_log_name,
			  const char *tp_log_name,
			  bool tp_log_all, 
			  TT_TEST_TYPE type );
    //##ModelId=40C09DEC01FE
      void  setNextEntry( char *name,
		      	  bool( *test3 )( DS_Data *data,
				  	  const char *path,
					  const char *diag,
					  const char *log ),
			  const char *path,
			  const char *diag,
			  const char *log,
			  TT_TEST_TYPE type );

    //##ModelId=3E7910B302AE
      bool  runTest( int whichTest, DS_Data *data );
    //##ModelId=3E7910B302B8
      int   getNumTests();
    //##ModelId=3E7910B302B9
      const char *const getTestName( int whichTest );
    //##ModelId=3EFB69EF0049
      TT_TEST_TYPE getTestType( int whichTest );

private:
    //##ModelId=3E7910B3025E
    int m_numTests;

    //##ModelId=3E7910B30291
    TT_TestTableEntry	*m_table[ TT_UNIT_TEST_TABLE_SIZE ];
        
    //##ModelId=3E7910B302C2
    TT_TestTableEntry   *getEntry( int test );
};



#endif

       
