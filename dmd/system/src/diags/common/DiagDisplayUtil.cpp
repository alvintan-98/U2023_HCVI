//
//*******************************************************************
//
//	DiagDisplayUtil.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//-------------------------------------------------------------------
//

//-----------------------------------------------------------------------------
//
#include <iostream>
#include <sstream>
#include <iomanip>

#include "CSCFormatNumber.h"
#include <math.h>

#include "DiagDisplayUtil.h"
using namespace DCV;

//-----------------------------------------------------------------------------
//

using namespace std;
using namespace CSC;
using namespace CSC::Diag;

//-----------------------------------------------------------------------------
//

DiagDisplayUtil::DiagDisplayUtil ( CTaskBase* dcInterface )
    : m_displayInterface ( 0 ), m_parameterGetter ( 0 ), m_dlog( 0 )
{
    m_dcInterface = dcInterface;

    m_parameterGetter = DiagParameterGetter::getNewDiagParameterGetter ( dcInterface );

    m_displayInterface = DisplayInterface::getNewDisplayInterface ( dcInterface );

    m_displayAddress = true;

    m_displayDataName = false;

    m_compareIDataHdrFunc3 = &DiagDisplayUtil::printIMeasureHdr3;

    m_dlog = new DCV::GenericDlog();
}

DiagDisplayUtil::~DiagDisplayUtil ( )
{
    delete m_displayInterface;

    delete m_parameterGetter;

    delete m_dlog;
}

//-----------------------------------------------------------------------------
//
bool
DiagDisplayUtil::isTraceLevelSet ( unsigned int traceLevl )
{
    return m_displayInterface->GetCurrentTraceFilter ( ) & traceLevl;
}

//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::setDataName ( const string& name )
{
    m_dataName = name;
}

//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::setDisplayDataName ( bool display )
{
    m_displayDataName = display;
}

//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::setDisplayAddress ( bool display )
{
    m_displayAddress = display;
}

//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::setCompareIData3HdrFunc ( int funcNum )
{
    switch ( funcNum ) {
    case 1:
	m_compareIDataHdrFunc3 = &DiagDisplayUtil::displayExpectDataHeader2;
	break;
    default:
	m_compareIDataHdrFunc3 = &DiagDisplayUtil::printIMeasureHdr3;
	break;
    }
}

//-----------------------------------------------------------------------------
//
bool
DiagDisplayUtil::displayResult ( teDiagResult cResult )
{
    return m_displayInterface->WillResultBeDisplayed(  cResult == keCalDiagPass ?
						       keDCLOG_PASS : keDCLOG_FAIL );
}

//-----------------------------------------------------------------------------
//
string&
DiagDisplayUtil::limitValue ( string& strVal, double value,
			      double maxVal, int precision )
{
    ostringstream  strStream;

    strStream << setprecision ( precision ) << fixed;
    if ( ::fabs(value) < maxVal ) strStream << value;
    else  strStream << '>' << maxVal ;

    strVal = strStream.str ( );

    return strVal;
}


//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::traceMsg ( stringstream& logStream,
			    int                logLevel,
			    int                flags )
{
#if 0
    m_displayInterface->traceMessage ( logStream, logLevel, flags );
#else
    // Unison specific SPR 128327
    m_dlog->DLogTestMessage( vrb, logStream.str().c_str() );
    logStream.str("");
#endif
}

//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::traceMsg ( const char*   msg,
			    int          logLevel,
			    int          flags )
{
#if 0
    m_displayInterface->traceMessage ( msg, logLevel, flags );
#else
    // Unison specific SPR 128327
    m_dlog->DLogTestMessage( vrb, msg );
#endif
}

//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::logOutPut ( stringstream& logStream,
			     int                logLevel,
			     int                flags )
{
#if 0
    m_displayInterface->LogMessage ( logStream, logLevel, flags );
#else
    // Unison specific SPR 128327
    m_dlog->DLogTestMessage( vrb, logStream.str().c_str() );
    logStream.str("");
#endif
}

//-----------------------------------------------------------------------------

void
DiagDisplayUtil::logFailOutPut( int slot,
                                int channel,
                                int testid,
                                const std::string& name,
                                std::stringstream& logStream )
{

    m_dlog->DLogFailMessage( slot, channel, testid,
                             name.c_str(), logStream.str().c_str() );
    logStream.str("");
}

//-----------------------------------------------------------------------------
//
// printDiagSummery()
//
// Description: This will print the PASS / FAIL summery of each diag.
//
//
//
// Arguments:
//    INPUT:   void
//
//
//    OUTPUT: disply PASS / FAIL test summery to display output
//
//
// Return Value:  void
//
// Comments: This func will be replaced by the diag controller.
//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::printDiagSummery( int diagResult, string brdType )
{

    stringstream strStrm;

    if( diagResult == keCalDiagFail ){
	strStrm <<"                                                                              "<<brdType
		<<"__ *FAIL*"<<endl;
    }else{
	strStrm <<"                                                                              "<<brdType
		<<"__  PASS "<<endl;
    }
#if 0
    m_displayInterface->LogMessage ( strStrm, keDCLOG_ALL );
#else
    // Unison specific SPR 128327
	m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
    strStrm.str("");
#endif
}

//-----------------------------------------------------------------------------
//
// printDCMeasureHdr( )
//
// Description: This Function will print to display output a generic header
//             for DC measu| SDC_LPE_OFFSETrements.
//
//
//
// Arguments:
//    INPUT:   void
//
//
//    OUTPUT: disply header to display output
//
//
// Return Value:  void
//
// Comments: This func will be replaced by the diag controller.
//
//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::printDCMeasureHdr ( )
{
    stringstream strStrm;
    strStrm <<endl;
    strStrm <<"                              Exp          Lower             Upper           low  high" << endl;
    strStrm <<" Mod Type Slt Chan  Name     Value  Unit   Limit   Actual    Limit    diff   GB   GB  Result " << endl;
    strStrm <<" ========================= ======== ==== =======  =======  =======  =======  ===  ===  ====== " << endl;
#if 0
    m_displayInterface->LogMessage ( strStrm, keDCLOG_ALL );
#else
    // Unison specific SPR 128327
	m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
    strStrm.str("");
#endif
}


//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::printIMeasureHdr3()
{
    std::stringstream strStrm;
    std::string m_dpsNum;

    strStrm << endl;
    strStrm <<  "Mod             Expected       Lower         Measured      Upper          Error     % Error   Guard" << endl;
    strStrm <<  "Slot Dps Num    Value (E)      Limit (L)     Value (M)     Limit (L)      M - E   (M-E)/(L-E) Band   Result " << endl;
    strStrm << "===== ======  ============== ============= ============= ============ ===========  ========== ===== ========" << endl;
      //    123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-
      //                        |              |             |             |             |             |
#if 0
    m_displayInterface->LogMessage ( strStrm, keDCLOG_ALL );
#else
    // Unison specific SPR 128327
	m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
    strStrm.str("");
#endif
}

//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::displayExpectDataHeader2( )
{
    std::stringstream strStrm;
    std::string m_dpsNum;

    strStrm << endl;
    strStrm <<  "Mod             Expected       Lower         Measured      Upper          Error     % Error   Guard" << endl;
    strStrm <<  "Slot            Value (E)      Limit (L)     Value (M)     Limit (L)      M - E   (M-E)/(L-E) Band   Result " << endl;
    strStrm << "===== ======  ============== ============= ============= ============ ===========  ========== ===== ========" << endl;
      //    123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-123456789-
      //                        |              |             |             |             |             |
#if 0
    m_displayInterface->LogMessage ( strStrm, keDCLOG_ALL );
#else
    // Unison specific SPR 128327
	m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
    strStrm.str("");
#endif
}

//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::displayExpectDataHeader ( )
{
    stringstream strStrm;
    string adrs ("    Address  ");
    string adrl (" =========== ");

    if ( false == m_displayAddress ) {
	adrs = "   ";
	adrl = " ";
    }

    string name ("                 Name                    ");
    string name1 (" ====================================== ");

    if ( false == m_displayDataName ) {
	name = "   ";
	name1 = " ";
    }

    strStrm << name << adrs << "   Expected Data         Actual Data " << endl;
    strStrm << name1 << adrl << "===================== ===================" << endl;
#if 0
    m_displayInterface->LogMessage ( strStrm, keDCLOG_ALL );
#else
    // Unison specific SPR 128327
	m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
    strStrm.str("");
#endif
}


//-----------------------------------------------------------------------------
//
void
DiagDisplayUtil::displaySubTitle ( const string& subtitle )
{
    m_dlog->DLogSubtitle(subtitle.c_str());
    m_subTitle = subtitle;
}

void
DiagDisplayUtil::displaySubTitle ( )
{
#if 0
   m_displayInterface->LogMessage ( m_subTitle.c_str ( ) );
#else
    // Unison specific SPR 128327
    m_dlog->DLogSubtitle( m_subTitle.c_str() );
#endif
   m_subTitle.clear ( );
}

//
//-----------------------------------------------------------------------------
//
// CompareDcData( )
//
// Description: This will display the result for DC Voltage measurements
//
//
//
// Arguments:
//    INPUT:   string regName - register offset name, slot num, module num
//          string unit    - data value written
//          int expectData - data value expected (masking included)
//          int actualData - actual data read
//          double vHiLimit- HW specification hi limit
//          double vLoLimit- HW specification low
//          double highGB  - guardband hi limit
//          double lowGB   - guardband  low limit
//          CSCDiagControl* Control - datalog control...etc
//          int &hdrflag   - flag to keep track if header has already
//                         been displayed
//
//
//    OUTPUT:
//
//
// Return Value:  SUCCESS or FAIL status
//
// Comments: This func will be replaced by the diag controller.
//
//-----------------------------------------------------------------------------
//
int
DiagDisplayUtil::compareDcData( const string&  regName,
				const string&  unit,
				double         expectData,
				double         actualData,
				double         highGB,
				double         lowGB,
				double         offsetAdj,
				double         rngError,
				int&           hdrflag )
{

   double difference  = 0;
   double   vHiLimit  = 0;
   double   vLoLimit  = 0;



   //============================ guardband adjust ================= hardware error adjust =========
   //vHiLimit = expectData + ((((highGB - 100.0)/100.0) * rngError) + (::abs(expectData * rngError)) + offsetAdj);
   //vLoLimit = expectData - ((((lowGB  - 100.0)/100.0) * rngError) + (::abs(expectData * rngError)) + offsetAdj);
   vHiLimit = (         expectData +
                               (highGB /100.0) *  (  ::fabs ( expectData * rngError)    +  offsetAdj)
                     );
   vLoLimit =(       expectData -
                               (lowGB /100.0) *  (  ::fabs ( expectData * rngError)    +  offsetAdj)
                     );

   difference = actualData - expectData;

   teDiagResult cResult = keCalDiagPass;
   if ( actualData > vHiLimit ||  actualData < vLoLimit ) cResult = keCalDiagFail;

    if( displayResult ( cResult ) ) {

      if(hdrflag == 0){
	 displaySubTitle ( );
         printDCMeasureHdr();//print only once when fail
         hdrflag = 1;//set the flag so header is not printed again
      }

      stringstream strStrm;
      strStrm.unsetf(ios::right);//default to right justified
      strStrm.setf(ios::left);//set to left justified
      strStrm<<""<<setw(24)<<setfill(' ' )<<regName;
      strStrm.unsetf(ios::left);//reset left justified
      strStrm.setf(ios::right);//default to right justified
      strStrm<<"    "<< setw(6)<<setprecision(1)<<expectData;
      strStrm.unsetf(ios::right);//default to right justified
      strStrm.setf(ios::left);//set to left justified
      strStrm<<"  "<< setw(4)<<unit;
      strStrm.unsetf(ios::left);//reset left justified
      strStrm.setf(ios::right);//default to right justified
      strStrm<<"  "<< setw(6)<<setprecision(3);
      strStrm.setf(ios::fixed);
      strStrm<<vLoLimit;
      strStrm<<"  "<< setw(6)<<setprecision(4)<<actualData;
      strStrm<<"   "<< setw(6)<<setprecision(3)<<vHiLimit;
      strStrm<<"  "<< setw(6)<<setprecision(4)<<difference;
      strStrm<<"  "<< setw(3)<<setprecision(0) <<setfill(' ')<<lowGB;
      strStrm<<"  "<< setw(3)<<setfill(' ')<<highGB;

      if(cResult == keCalDiagPass)
         strStrm<<"   PASS "<<endl;
      else
         strStrm<<"  *FAIL* "<<endl;
#if 0
      m_displayInterface->LogMessage ( strStrm, cResult == keCalDiagPass
				       ? keDCLOG_PASS : keDCLOG_FAIL );
#else
      // Unison specific SPR 128327
	  m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
	  strStrm.str("");
#endif
  }
  return cResult;

}

//
//-----------------------------------------------------------------------------
//
// CompareDcData2( )
//
// Description: This will display the result for DC Voltage measurements
//
//
//
// Arguments:
//    INPUT:   string regName - register offset name, slot num, module num
//          string unit    - data value written
//          int expectData - data value expected (masking included)
//          int actualData - actual data read
//          double vHiLimit- HW specification hi limit
//          double vLoLimit- HW specification low
//          double highGB  - guardband hi limit
//          double lowGB   - guardband  low limit
//          CSCDiagControl* Control - datalog control...etc
//          int &hdrflag   - flag to keep track if header has already
//                         been displayed
//
//
//    OUTPUT:
//
//
// Return Value:  SUCCESS or FAIL status
//
// Comments: This func will be replaced by the diag controller.
//
//-----------------------------------------------------------------------------
//
int
DiagDisplayUtil::compareDcData2(int test_id,
				 int                slot,
				 int                chan,
				 const std::string& regName,
				 STI_UNITS          unit,
				 double             expectData,
				 double             actualData,
				 double             highGB,
				 double             lowGB,
				 double             offsetAdj,
				 double             rngError,
				 int                calVal )
{
   double   vHiLimit  = 0;
   double   vLoLimit  = 0;

   double noCalError      = 1; //1=no additional error
   teDiagResult cResult   = keCalDiagPass;


   if( calVal ){// for calibrated values mk
     vHiLimit = expectData  + ( ( highGB/100.0 ) * offsetAdj );
     vLoLimit = expectData  - ( ( lowGB/100.0  ) * offsetAdj );
   }
   else{//no cal values

	noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values
	// ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========
    vHiLimit = ((expectData) + ((::fabs ((expectData) * rngError) + (noCalError * offsetAdj))) + (((highGB - 100.0)/100.0) * offsetAdj));
    vLoLimit = ((expectData) - ((::fabs ((expectData) * rngError) + (noCalError * offsetAdj))) - (((lowGB - 100.0)/100.0) * offsetAdj));
   }

   bool	result = m_dlog->DLog(test_id, regName.c_str(), actualData, vLoLimit, vHiLimit, unit, "", slot, chan);
   if (result)
   {
	  cResult = keCalDiagPass;
   }
   else
   {
	  cResult = keCalDiagFail;
   }

  return cResult;

}

//-----------------------------------------------------------------------------
//
int
DiagDisplayUtil::compareDcData2(int test_id,
				 int                slot,
				 int                chan,
				 const std::string& regName,
				 STI_UNITS          unit,
				 double             expectData,
				 double             actualData,
				 double             highGB,
				 double             lowGB,
				 double             offsetAdj,
				 double             rngError,
				 CSC::Diag::teUseCalValues calVal )
{
   teDiagResult cResult = keCalDiagPass;

   cResult = static_cast<teDiagResult>(compareDcData2( test_id, slot, chan, regName, unit, expectData,
      actualData, highGB, lowGB, offsetAdj, rngError, (calVal == keUseCalYes) ? 1 : 0) );

  return cResult;
}


//-----------------------------------------------------------------------------
//
int
DiagDisplayUtil::compareIData2( int test_id,
				int                slot,
				int                chan,
				const std::string& regName,
				STI_UNITS          unit,
				double             expectData,
				double             actualData,
				double             highGB,
				double             lowGB,
				double             offsetAdj,
				double             rngError,
				//int&               hdrflag,
				int                calVal,
				unsigned           gbflag  )
{

   double difference      = 0.0;
   double iHiLimit        = 0.0;
   double iLoLimit        = 0.0;
   double noCalError      = 1; //1=no additional error
   /***/

   if(!calVal){ //no cal values
      noCalError = NO_CALIBRATION_ERROR_MULTIPLIER; //more error room WITHOUT cal values
   }
   //use noCalError multiplier x offset error??

   //                          ======== hardware % gain error + offset adjust ===========    =========== guardband adjust ==========
   iHiLimit = ((expectData) + ((::fabs ((expectData) * rngError) + (noCalError * offsetAdj))) + (((highGB - 100.0)/100.0) * offsetAdj));
   iLoLimit = ((expectData) - ((::fabs ((expectData) * rngError) + (noCalError * offsetAdj))) - (((lowGB - 100.0)/100.0) * offsetAdj));


   difference = actualData - expectData;

   bool cResult = m_dlog->DLog(test_id, regName.c_str(), actualData, iLoLimit, iHiLimit, unit, "", slot, chan)
      ? keCalDiagPass : keCalDiagFail;

   return cResult;
}

//-----------------------------------------------------------------------------
//
CSC::Diag::teDiagResult
DiagDisplayUtil::compareIData3(  const string& regName,
				 const string& unit,
				 double             expectData,
				 double             actualData,
				 double             highGB,
				 double             lowGB,
				 double             offsetAdj,
				 double             rngError,
				 int&               hdrflag,
				 int                limitFlag )
{
    static string strDlogPrec ("DATALOG_PRECISION");

    int precision = 3;

    CSCDiagTestParams* diagTestParams = new CSCDiagTestParams ( m_dcInterface );
    diagTestParams->getTestParam ( strDlogPrec, precision, precision);
    delete diagTestParams;

    double error             = actualData - expectData;
    double rangeError        =  ::fabs ( expectData * rngError);
    double iHiLimit          = expectData;
    if (limitFlag & DISP_HILIMIT_FLAG ) {
	iHiLimit = expectData + (highGB /100.0) *  rangeError +  offsetAdj;
    }

    double iLoLimit          = expectData;
    if (limitFlag & DISP_LOWLIMIT_FLAG ) {
	iLoLimit = expectData - (lowGB /100.0)  *  rangeError -  offsetAdj;
    }

    double errorBudget       = ::fabs ( expectData - ( ( error < 0 ) ? iLoLimit : iHiLimit ));
    double percentErrorBudget = ::fabs (  error / errorBudget ) * 100 ;

    CSC::Diag::teDiagResult cResult = keCalDiagPass;
    if ( actualData > iHiLimit || actualData < iLoLimit ) cResult = keCalDiagFail;

    int fieldWidth = 14 + (precision - 3 );

    if( displayResult ( cResult ) ) {

	if( hdrflag == 0 ) {
	    (this->*m_compareIDataHdrFunc3)( );
	    hdrflag = 1;//set the flag so header is not printed again
	}

	stringstream strStrm;

	strStrm<< setw( 10 ) << setfill(' ' ) << regName;
	strStrm.setf(ios::right);//default to right justified
	strStrm.setf(ios::fixed);

	strStrm<< setw( fieldWidth + 1)  << CSCFormatNumber ( expectData, unit, precision + 1 )
	       << setw( fieldWidth )  << CSCFormatNumber (iLoLimit, unit, precision )
	       << setw( fieldWidth )  << CSCFormatNumber (actualData, unit, precision + 1 )
	       << setw( fieldWidth )  << CSCFormatNumber ( iHiLimit, unit, precision )
	       << setw( fieldWidth )  << CSCFormatNumber ( actualData - expectData, unit, precision );

	string tmp2;
	strStrm	<< setw( 9 ) << limitValue ( tmp2, percentErrorBudget , 999, 3)  << '%'
		<< "  " << setw( 4 ) << setprecision(0) << lowGB
		<< setprecision( 6 ); // restore the presion

	if( keCalDiagPass == cResult ){
	    strStrm <<"   PASS  " << endl;
	} else {
	    strStrm <<"  *FAIL* " << endl;
	}
#if 0
	m_displayInterface->LogMessage ( strStrm, cResult == keCalDiagPass
					 ? keDCLOG_PASS : keDCLOG_FAIL );
#else
    // Unison specific SPR 128327
	m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
    strStrm.str("");
#endif
    }

    return cResult;
}

//-----------------------------------------------------------------------------
//
CSC::Diag::teDiagResult
DiagDisplayUtil::compareIData3OSI( int                test_id,
                                   int                slot,
                                   int                chan,
                                   const string&      regName,
                                   STI_UNITS          unit,
                                   double             expectData,
                                   double             actualData,
                                   double             highGB,
                                   double             lowGB,
                                   double             offsetAdj,
                                   double             rngError,
                                   int                limitFlag )
{
    double rangeError        =  ::fabs ( expectData * rngError);
    double iHiLimit          = expectData;
    if (limitFlag & DISP_HILIMIT_FLAG ) {
        iHiLimit = expectData + (highGB /100.0) *  rangeError +  offsetAdj;
    }

    double iLoLimit          = expectData;
    if (limitFlag & DISP_LOWLIMIT_FLAG ) {
        iLoLimit = expectData - (lowGB /100.0)  *  rangeError -  offsetAdj;
    }

    CSC::Diag::teDiagResult cResult = keCalDiagPass;

    bool result = m_dlog->DLog( test_id, regName.c_str(), actualData,
                                iLoLimit, iHiLimit, unit, "", slot, chan);

    if( result )
        cResult = keCalDiagPass;
    else
        cResult = keCalDiagFail;

    return cResult;
}

//-----------------------------------------------------------------------------
//
//    Upon Dave Leip's special request
//
CSC::Diag::teDiagResult
DiagDisplayUtil::compareDpsIData3OSI( int             test_id,
                                   int                slot,
                                   int                chan,
                                   const string&      regName,
                                   STI_UNITS          unit,
                                   double             expectData,
                                   double             actualData,
                                   double             highGB,
                                   double             lowGB,
                                   double             offsetAdj,
                                   double             rngError,
                                   int                limitFlag )
{
    double hiRangeError      =  ::fabs ( expectData * rngError);
    double loRangeError      =  ::fabs ( expectData * 0.005);		// Upon Dave Leip's special request
    double iHiLimit          = expectData;
    if (limitFlag & DISP_HILIMIT_FLAG ) {
        iHiLimit = expectData + (highGB /100.0) *  hiRangeError +  offsetAdj;
    }

    double iLoLimit          = expectData;
    if (limitFlag & DISP_LOWLIMIT_FLAG ) {
        iLoLimit = expectData - (lowGB /100.0)  *  loRangeError -  0.001;
    }

    CSC::Diag::teDiagResult cResult = keCalDiagPass;

    bool result = m_dlog->DLog( test_id, regName.c_str(), actualData,
                                iLoLimit, iHiLimit, unit, "", slot, chan);

    if( result )
        cResult = keCalDiagPass;
    else
        cResult = keCalDiagFail;

    return cResult;
}

//-----------------------------------------------------------------------------
//
bool
DiagDisplayUtil::printMeasuredValueOSI( int             test_id,
                                        int             slot,
                                        int             chan,
                                        const string&   regName,
                                        STI_UNITS       unit,
                                        double          minData,
                                        double          maxData,
                                        double          actualData,
                                        const string&   comment )
{
    return m_dlog->DLog( test_id, regName.c_str(), actualData,
                         minData, maxData, unit, comment, slot, chan);
}

//-----------------------------------------------------------------------------
//
bool
DiagDisplayUtil::printMeasuredValueOSI( int             test_id,
                                        int             slot,
                                        int             chan,
                                        const string&   regName,
                                        STI_UNITS       unit,
                                        int             minData,
                                        int             maxData,
                                        int             actualData,
                                        const string&   comment )
{
    return m_dlog->DLog( test_id, regName.c_str(), actualData,
                         minData, maxData, unit, comment, slot, chan);
}

//-----------------------------------------------------------------------------
//
CSC::Diag::teDiagResult
    DiagDisplayUtil::compareAndDisplayExpectData ( unsigned long long  expectedValue,
                                                  unsigned long long  readValue,
                                                  csc::UINT32         adrs,
                                                  unsigned long long  mask,
                                                  unsigned int  testID,
                                                  const char  *comment)
{
    expectedValue &= mask;
    readValue     &= mask;

    char comment2[50] = "";
    sprintf(comment2," Address 0x%x", adrs);
    bool res = m_dlog->DLog(
        testID,
        comment,
        readValue,
        expectedValue,
        expectedValue,
        U_HEX32,
        comment2,
        DiagSupportLib::GetSlotNumber(),
        TR_NO_INT
        );

    return res ? keCalDiagPass : keCalDiagFail;

}

CSC::Diag::teDiagResult
DiagDisplayUtil::compareAndDisplayExpectData ( double  expectedValue,
					       double  readValue,
					       double  epsilon,
					       int&    hdrFlag )
{
    CSC::Diag::teDiagResult cResult =  ( fabs ( readValue - expectedValue ) <= epsilon )
	? keCalDiagPass : keCalDiagFail ;

    if( displayResult ( cResult ) ) {

	if( hdrFlag == 0 ) {
	    displaySubTitle ( );
	    displayExpectDataHeader( );
	    hdrFlag = 1;
	}

	stringstream strStrm;

	if ( m_displayDataName ) {
	    strStrm.setf(ios::left);
	    strStrm << setfill ('.') << setw ( 39 ) << m_dataName << setfill (' ');
	    strStrm.setf(ios::right);
	}

	strStrm << setw ( 20 ) << expectedValue
		<< setw ( 20 ) << readValue
		<< setw( 12 ) << ( cResult == keCalDiagPass ? " PASS" : " FAIL" )
		<< endl;
#if 0
	m_displayInterface->LogMessage ( strStrm, cResult == keCalDiagPass
					 ? keDCLOG_PASS : keDCLOG_FAIL );
#else
    // Unison specific SPR 128327
	m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
    strStrm.str("");
#endif
    }

    return cResult;

}

//-----------------------------------------------------------------------------
//
CSC::Diag::teDiagResult
DiagDisplayUtil::compareAndDisplayExpectData ( unsigned long long  expectedValue,
					       unsigned long long  readValue,
					       csc::UINT32         adrs,
					       unsigned long long  mask,
					       int&                hdrFlag )
{
    expectedValue &= mask;
    readValue     &= mask;

    CSC::Diag::teDiagResult cResult = (expectedValue == readValue)
	? keCalDiagPass : keCalDiagFail ;

    if( displayResult ( cResult ) ) {

	if( hdrFlag == 0 ) {
	    displaySubTitle ( );
	    displayExpectDataHeader( );
	    hdrFlag = 1;
	}

	stringstream strStrm;

	if ( m_displayDataName ) {
	    strStrm.setf(ios::left);
	    strStrm << setfill ('.') << setw ( 39 ) << m_dataName << setfill (' ');
	    strStrm.setf(ios::right);
	}

	strStrm << showbase << hex ;
	if ( m_displayAddress ) strStrm << setw ( 12 ) << adrs;

	strStrm << setw ( 20 ) << expectedValue
		<< setw ( 20 ) << readValue
		<< noshowbase << dec
		<< setw( 12 ) << ( cResult == keCalDiagPass ? " PASS" : " FAIL" )
		<< endl;
#if 0
	m_displayInterface->LogMessage ( strStrm, cResult == keCalDiagPass
					? keDCLOG_PASS : keDCLOG_FAIL );
#else
    // Unison specific SPR 128327
	m_dlog->DLogTestMessage( vrb, strStrm.str().c_str() );
    strStrm.str("");
#endif
    }

    return cResult;

}

//-----------------------------------------------------------------------------
//
CSC::Diag::teDiagResult
	DiagDisplayUtil::compareAndDisplayExpectDataDlog ( unsigned long long  expectedValue,
												  unsigned long long  readValue,
												  unsigned long long  mask,
												  int testID,
												  const char * comment1,
												  const char * comment2)
{
    expectedValue &= mask;
    readValue     &= mask;

	bool res = m_dlog->DLog(testID,
				 comment1,
				 readValue,
				 expectedValue,
				 expectedValue,
				 U_HEX32,
				 comment2,
				 DiagSupportLib::GetSlotNumber(),
				 TR_NO_INT);



    return (res ? keCalDiagPass : keCalDiagFail);

}

//-----------------------------------------------------------------------------
//
CSC::Diag::teDiagResult
DiagDisplayUtil::compareAndDisplayExpectDataOSI ( int           test_id,
                                                  int           slot,
                                                  int           chan,
                                                  const string& comm,
                                                  csc::UINT32   expectedValue, /* Can use csc::UINT32           */
                                                  csc::UINT32   readValue,     /* instead of unsigned long long */
                                                  csc::UINT32   adrs,          /* because csc::UINT32 is        */
                                                  csc::UINT32   mask )         /* passed actually               */
{
    expectedValue &= mask;
    readValue     &= mask;

    stringstream strStrm;
    strStrm << " address ";
    strStrm << showbase << hex ;
    strStrm << setw ( 10 ) << adrs;

    CSC::Diag::teDiagResult cResult = keCalDiagPass;

#   if (0)  // CWLEE
    bool result = m_dlog->DLog( test_id, comm.c_str(), static_cast<int>(readValue),
                                expectedValue, expectedValue, U_HEX32, strStrm.str(), slot, chan);
#   else
    bool result = m_dlog->DLog( test_id, comm.c_str(), readValue,
                                expectedValue, expectedValue, U_HEX32, strStrm.str(), slot, chan);
#   endif

    if( result )
        cResult = keCalDiagPass;
    else
        cResult = keCalDiagFail;

    return cResult;

    return cResult;
}

