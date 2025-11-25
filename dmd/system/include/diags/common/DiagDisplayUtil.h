
//*****************************************************************************
//
//*****************************************************************************
//
// $Workfile: DiagDisplayUtil.h
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2006
//
//
//_____________________________________________________________________________
//

#if !defined( __DIAG_DISPLAY_UTIL_H__ )
#define __DIAG_DISPLAY_UTIL_H__

#include<iostream>
#include <vector>
#include <string>
#include <sstream>

#include "CSCBasicTypes.h"
#include "CRegInfo.h"

#include "CSCDiagTestParams.h"
#include "DisplayInterface.h"
#include "DiagCommonValues.h"


using namespace DCV;

class CTaskBase;

namespace CSC {
    namespace Diag {

	class DiagDisplayUtil {

	public:

	    DiagDisplayUtil ( CTaskBase* m_dcInterface = 0 );

	    ~DiagDisplayUtil ( );

	    teDcState reportMeasurementResultToSpeCtrler ( bool testPassed ) {
		return m_displayInterface->reportMeasurementResultToSpeCtrler ( testPassed );
	    }

	    bool WillResultBeDisplayed ( int cResult ) {
          // SPR 127635:  Only the low-level dcTrace() or dcLogMessage()
          // function should make the "will be displayed" decision.
         return (true);
	    }

	    bool shouldTestBeHalted ( ) { return m_displayInterface->shouldTestBeHalted ( ); }

	    bool isTraceLevelSet ( unsigned int traceLevl );

	    void traceMsg ( std::stringstream& logStream,
			    int                logLevel = keDCTRACE_ALL,
			    int                flags = 0 );

	    void traceMsg ( const char*   msg,
			    int          logLevel = keDCTRACE_ALL,
			    int          flags = 0 );

	    void logOutPut ( std::stringstream& logStream,
			     int                logLevel = keDCLOG_ALL,
			     int                flags = 0 );

        void logFailOutPut( int slot,
                            int channel,
                            int testid,
                            const std::string& name,
                            std::stringstream& logStream );

	    void printDiagSummery( int diagResult, std::string brdType );

	    void printDCIMeasureHdr();

	    void printDCIMeasureHdr2 ( );

	    void printDCMeasureHdr ( );

	    void printIMeasureHdr3();

	    void displayExpectDataHeader2 (  );

	    void displayExpectDataHeader (  );

	    int compareRegData( CSCRegInfo         reg,
				const std::string& regName,
				int                write_data,
				int                expect_data,
				int                actual_data,
				int&               hdrflag );


	    int compareDcData( const std::string&    regName,
			       const std::string&    unit,
			       double                expectData,
			       double                actualData,
			       double                highGB,
			       double                lowGB,
			       double                offsetAdj,
			       double                rngError,
			       int&                  hdrflag );


	    int compareDcData2( int test_id,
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
				int                calVal );

	    int compareDcData2( int test_id,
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
				CSC::Diag::teUseCalValues calVal );

	    int compareIData( int test_id,
			      int                   slot,
			      int                   chan,
			      const std::string&    regName,
			      STI_UNITS             unit,
			      double                expectData,
			      double                actualData,
			      double                highGB,
			      double                lowGB,
			      double                offsetAdj,
			      double                rngError,
			      int&                  hdrflag );


	    int compareIData2( int test_id,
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
			      int                calVal,
			      unsigned           gbflag = 0);

	    CSC::Diag::teDiagResult
		compareIData3(  const std::string& regName,
				const std::string& unit,
				double             expectData,
				double             actualData,
				double             highGB,
				double             lowGB,
				double             offsetAdj,
				double             rngError,
				int&               hdrflag,
				int                limitFlag = DISP_LIMIT_FLAG );

        CSC::Diag::teDiagResult
        compareIData3OSI( int                test_id,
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
                          int                limitFlag = DISP_LIMIT_FLAG );

        CSC::Diag::teDiagResult
        compareDpsIData3OSI( int             test_id,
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
                          int                limitFlag = DISP_LIMIT_FLAG );

	    void displaySubTitle ( const std::string& subtitle );

	    void displaySubTitle ( );

        bool printMeasuredValueOSI( int                 test_id,
                                    int                 slot,
                                    int                 chan,
                                    const std::string&  regName,
                                    STI_UNITS           unit,
                                    double              minData,
                                    double              maxData,
                                    double              actualData,
                                    const std::string&  comment );

        bool printMeasuredValueOSI( int                 test_id,
                                    int                 slot,
                                    int                 chan,
                                    const std::string&  regName,
                                    STI_UNITS           unit,
                                    int                 minData,
                                    int                 maxData,
                                    int                 actualData,
                                    const std::string&  comment );

	    CSC::Diag::teDiagResult
		compareAndDisplayExpectData ( double  expectedValue,
					      double  readValue,
					      double  eplsilon,
					      int&    hdrFlag );

        CSC::Diag::teDiagResult
        compareAndDisplayExpectData ( unsigned long long  expectedValue,
                          unsigned long long  readValue,
                          csc::UINT32         adrs,
                          unsigned long long  mask,
                          unsigned int  testID,
                          const char  *comment);

	    CSC::Diag::teDiagResult
		compareAndDisplayExpectData ( unsigned long long  expectedValue,
					      unsigned long long  readValue,
					      csc::UINT32         adrs,
					      unsigned long long  mask,
					      int&                hdrFlag );
		CSC::Diag::teDiagResult
		compareAndDisplayExpectDataDlog ( unsigned long long  expectedValue,
						  unsigned long long  readValue,
						  unsigned long long  mask,
						  int 				  testID,
						  const char * 		  comment1 = "",
						  const char * 		  comment2 = "");
        CSC::Diag::teDiagResult
        compareAndDisplayExpectDataOSI ( int           test_id,
                                         int           slot,
                                         int           chan,
                                         const std::string& regName,
                                         csc::UINT32   expectedValue,
                                         csc::UINT32   readValue,
                                         csc::UINT32   adrs,
                                         csc::UINT32   mask );

	    void setDisplayAddress ( bool display );

	    void setDisplayDataName ( bool display );

	    void setDataName ( const std::string& dataName );

	    void setCompareIData3HdrFunc ( int funcNum );

	private:
	    std::string& limitValue ( std::string& strVal, double value,
				      double maxVal, int precision );

	    bool displayResult ( CSC::Diag::teDiagResult cResult );

	private:

	    CTaskBase*            m_dcInterface;

	    DisplayInterface*     m_displayInterface;

	    DiagParameterGetter*  m_parameterGetter;

	    bool                  m_displayAddress;

	    bool                  m_displayDataName;

	    std::string           m_dataName;

	    std::string           m_subTitle;

        DCV::GenericDlog     *m_dlog;

        static const int vrb = 1;// Dlog mode

	    void (DiagDisplayUtil::*m_compareIDataHdrFunc3)() ;
	};

    } // namespace Diag

} // namespace CSC
#endif

