#include "CSCDpsDiagReadFPGA.h"
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <sys/types.h>                       //    for mkdir()
#include <vector>

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;


CSCDpsDiagReadFPGA::CSCDpsDiagReadFPGA( const string &configuration,
					int           slot,
					CTaskBase    *dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);
}

//##ModelId=4123AAF700E8
CSCDpsDiagReadFPGA::~CSCDpsDiagReadFPGA()
{

}
                            
//##ModelId=4123AAF700EA
CSC::Diag::teDiagResult  CSCDpsDiagReadFPGA::runTest()
{
  m_strStrm << "Slot " << DiagSupportLib::GetSlotNumber() << endl;

  m_strStrm << "U82  FGPA FIRMWARE \t "<< getMasterFpgaRevLevel ( ) <<  endl;

  m_strStrm << "U112 FGPA FIRMWARE \t "<< getSecondFpgaRevLevel ( ) << endl;

  m_strStrm << endl << endl << endl;

  m_diagDisplayUtil->logOutPut ( m_strStrm );

  m_diagDisplayUtil->printMeasuredValueOSI( 0, DiagSupportLib::GetSlotNumber(), 0, "Test status", U_INT, 1, 1, 1, "" );
  
  return keCalDiagPass;
}

