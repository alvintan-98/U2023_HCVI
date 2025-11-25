//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 5 $
//   $Date: 2/25/03 3:32p $
//   $Author: Dhoskin $
//
//****************************************************************************
//
//   $Workfile:  $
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
//   Description: unit test table individual entries
//
//-----------------------------------------------------------------------------
#ifndef _H_TT_UNIT_TEST_TABLE_ENTRY
#define _H_TT_UNIT_TEST_TABLE_ENTRY

#include "DS_Data.h"

//##ModelId=3EC9771001FB
enum TT_TEST_TYPE
{
	TT_UNIT_TEST,
	TT_BENCHMARK_TEST
};

//##ModelId=3E7910B202E9
class TT_TestTableEntry
{
  public:
    //##ModelId=3E7910B30308
      TT_TestTableEntry();
    //##ModelId=3E7910B30312
      ~TT_TestTableEntry();
      
    //##ModelId=3E7910B30313
      void  setName( char *name );
    //##ModelId=40B25B1C006D
      void  setPath( const char *path );
    //##ModelId=40B25B1C00D1
      void  setExeName( const char *test );
    //##ModelId=40B25B1C012B
      void  setToolPath( const char *tool_path );
    //##ModelId=40B25B1C0190
      void  setToolName( const char *tool_name );
    //##ModelId=40B25B1C01EA
      void  setScriptPath( const char *script_path );
    //##ModelId=40B25B1C0262
      void  setScriptName( const char *script_name );
    //##ModelId=40B25B1C02C6
      void  setToolLogPath( const char *tool_log_path );
    //##ModelId=40B25B1C032A
      void  setToolLogName( const char *tool_log_name );
    //##ModelId=40B25B1C038E
      void  setTpLogName( const char *tp_log_name );
    //##ModelId=40C09DED0082
      void  setDiagName( const char *diag );
    //##ModelId=40C09DED010E
      void  setLog( const char *log );
    //##ModelId=40B25B1D0097
      void  setTpLogFlag( bool tp_log_all );
    //##ModelId=3E7910B3031C
      const char    *getName();

    //##ModelId=3E7910B3031D
      void  setTest( bool( *newTest )( DS_Data *data ));
    //##ModelId=40B25B1D00FB
      void  setTest( bool( *newTest1 )( DS_Data *data, const char *path, const char *test ));
    //##ModelId=40B25B1D0169
      void  setTest( bool( *newTest2 )( DS_Data *data,
			      		const char *tool_path, const char *tool_name,
					const char *script_path, const char *script_name,
					const char *tool_log_path, const char *tool_log_name,
					const char *tp_log_name,
					bool tp_log_all ));
    //##ModelId=40C09DED0190
      void  setTest( bool( *newTest3 )( DS_Data *data,
			      		const char *path,
					const char *diag,
					const char *log ));

    //##ModelId=3E7910B30326
      bool  executeTest( DS_Data *data );

    //##ModelId=3E7910B30327
      void  setTestNumber( int newNum );
    //##ModelId=3E7910B30331
      int   getTestNumber();

    //##ModelId=3E7910B3033A
      void  setNext( TT_TestTableEntry *next );
    //##ModelId=3E7910B3033C
      TT_TestTableEntry *getNext();    

    //##ModelId=3EFB69EF00C1
      void setTestType( TT_TEST_TYPE type );
    //##ModelId=3EFB69EF0107
      TT_TEST_TYPE getTestType();
    
  private:
    //##ModelId=3E7910B302D6
      char  *m_name;
    //##ModelId=40B25B1B0166
      char  *m_path;
    //##ModelId=40B25B1B018E
      char  *m_exeName;
    //##ModelId=40B25B1B01C0
      char  *m_toolPath;
    //##ModelId=40B25B1B01F2
      char  *m_toolName;
    //##ModelId=40B25B1B0224
      char  *m_scriptPath;
    //##ModelId=40B25B1B0256
      char  *m_scriptName;
    //##ModelId=40B25B1B0288
      char  *m_toolLogPath;
    //##ModelId=40B25B1B02C5
      char  *m_toolLogName;
    //##ModelId=40B25B1B033D
      char  *m_tpLogName;
    //##ModelId=40C09DEC0334
      char  *m_diagName;
    //##ModelId=40C09DEC0398
      char  *m_log;
    //##ModelId=40B25B1B0379
      bool  m_tpLogFlag;
    //##ModelId=3E7910B302E0
      bool  ( *m_test )( DS_Data *data );
    //##ModelId=40B25B1B03BF
      bool  ( *m_test1 )( DS_Data *data, const char *path, const char *test );
    //##ModelId=40B25B1C001D
      bool  ( *m_test2 )( DS_Data *data,
		      	  const char *tool_path, const char *tool_name,
			  const char *script_path, const char *script_name,
			  const char *tool_log_path, const char *tool_log_name,
			  const char *tp_log_name,
			  bool tp_log_all );
    //##ModelId=40C09DED0014
      bool  ( *m_test3 )( DS_Data *data,
		      	  const char *path,
			  const char *diag,
			  const char *log );
    //##ModelId=3E7910B302F4
      int   m_thisTest;
    //##ModelId=3E7910B30301
      TT_TestTableEntry *m_next;

    //##ModelId=3EFB69EF0090
      TT_TEST_TYPE	m_type;
};

#endif
