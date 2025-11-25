#ifndef _H_TF_CONTROLLER
#define _H_TF_CONTROLLER
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 20 $
//   $Date: 3/06/03 9:51a $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: CTestExecutive.cpp $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version: 1.0      
//
//   Date: 3/19/03
//
//   Author: dhoskin
//
//   Description: unit test controller
//
//-----------------------------------------------------------------------------
#include <iostream>
#include <fstream>
#include <sys/types.h>
#include "TF_CUTInterface.h"
#include "TF_Test.h"

#define TF_CONFIG_BUFFER_SIZE 100

//##ModelId=3E7BBFF60093
enum TF_ReportingMode
{
	TF_REPORTING_MODE_ALL,
	TF_REPORTING_MODE_FAILS_ONLY
};

//##ModelId=3E7BBFF6013D
struct TF_TestCaseName
{
    //##ModelId=3E7BBFF7012C
	char *name;
    //##ModelId=3E7BBFF7013F
	struct TF_TestCaseName *next;
};

class TF_Controller
{
  public:
    //##ModelId=3EA9AFB5014C
    TF_Controller();

    //##ModelId=3EA9AFB70167
    TF_Controller(const TF_Controller& right);

    //##ModelId=3EA9AFB70176
    ~TF_Controller();

    //##ModelId=3EA9AFB70177
    void runTests( const char *const configPathName );

    //##ModelId=3EA9AFB70179
    void getTestsFromDisk( const char *const configPathName );

    //##ModelId=3EA9AFB70187
    void cleanUp();

    //##ModelId=3EA9AFB70188
    void openLog();

    //##ModelId=3EA9AFB70189
    void run();

    //##ModelId=3EA9AFB7018A
    void showHelp();

    //##ModelId=3EA9AFB70195
    void setTests( TF_Test *tests );

    //##ModelId=3EA9AFB70197
    void addErrorLog();

    //##ModelId=3EB8350C01EE
    void getToken( char *token );

    //##ModelId=3EC163AE00AD
    void getTestType();

  private:
    //##ModelId=3EA9AFB700CB
    char 	*m_name;
    //##ModelId=3EA9AFB700CC
    char	*m_logPathName;
    //##ModelId=3EA9AFB700DB
    enum TF_ReportingMode	m_reportingMode;
    //##ModelId=3EA9AFB700EB
    struct TF_TestCaseName 	*m_testCaseList;
    //##ModelId=3EA9AFB7010A
    struct TF_TestCaseName	*m_testCaseListEnd;
    //##ModelId=3EA9AFB70128
    std::ofstream	m_flog;
    //##ModelId=3EA9AFB70129
    bool	m_runAll;
    //##ModelId=3EA9AFB70138
    bool	m_overAllPass;
    //##ModelId=3EA9AFB70147
    int		m_numFails;

    //##ModelId=3EA9AFB70148
    int		m_numRun;
    //##ModelId=3EB8350C00B6
    std::ifstream	m_finput;
    //##ModelId=3EA9AFB70158
    TF_CUTInterface	m_CUTInterface;
};



#endif 
