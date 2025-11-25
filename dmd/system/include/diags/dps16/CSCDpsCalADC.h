#pragma once
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSCALADC_H_HEADER_INCLUDED_BFE95DC5
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSCALADC_H_HEADER_INCLUDED_BFE95DC5

#include <cstring>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <vector>
#include <fstream>                           //    file stream
#include <sys/stat.h>                        //    for mkdir()
#include <sys/types.h>                       //    for mkdir()
#include <unistd.h>                          //    for usleep()
#include <map>                               //    STL vector class
#include "CSCDpsDiagBaseClass.h"
#include <sstream>
#include <time.h>
#include <sys/time.h>
#include <set>
#include <string>


namespace CSC {
    namespace Diag { 
	namespace Dps16 {


	    class CSCDpsCalADC : public CSC::Diag::Dps16::CSCDpsDiagBaseClass 
		{                                                   
		public:
		    void readMemId(csc::UINT32 slot);

		    void writeMem(csc::UINT32 slot, std::vector<unsigned int>& testPattern);

		    //##ModelId=40BE827A0043
		    CSCDpsCalADC(const std::string &configuration, int slot, CTaskBase *dcInterface = 0);

		    //##ModelId=40BE827A004E
		    virtual ~CSCDpsCalADC();

		    //##ModelId=40BE827A0057
		    teDiagResult runTest(void);

		    //##ModelId=40BE827A007F
		    void loadCalValToEEPROM(csc::UINT32 slot);


		    //##ModelId=40BE827A0089
		    void readCalEEPROM(csc::UINT32 slot);

		    static void displayCalSubTitle ( const std::string& subtitle );

		protected:

		    void initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					   DisplayStruct& grndDisplay,
					   DisplayStruct& ref3vDisplay,
					   CSCDiagControl& Control );

		    void setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam );

		    void cleanup ( );

		    void calAmeasurementRange ( dps16::MeasSource msrSource,
						DpsMeasureParameter dpsMsrParam,
						std::vector<double>& gain,
						std::vector<double>& offset,
						DisplayStruct& grndDisplay,
						DisplayStruct& ref3vdisplay );

		    void measureGndRef ( dps16::MeasSource msrSource,
					 std::vector<double>& grndV,
					 const DpsMeasureParameter& dpsMsrParam,
					 DisplayStruct& display );

		    void measure3VRef ( dps16::MeasSource msrSource,
					std::vector<double>& ref3V,
					const DpsMeasureParameter& dpsMsrParam,
					DisplayStruct& display );


		    void calculateGainAndOffset ( dps16::MeasSource msrSource,
						  std::vector<double>& msrdGrndRef,
						  std::vector<double>& msrd3vRef,
						  std::vector<double>& gain,
						  std::vector<double>& offset );

		    void calculateGainAndOffset ( int dpsNum, 
						  dps16::MeasSource msrSource,
						  double expected3V , double expected0V,
						  double measured3V, double measured0V,
						  std::vector<double>& gain,
						  std::vector<double>& offset );

		    void displayMeasurementResult ( dps16::MeasSource msrSource,
						    const std::vector<double>& measuredV, 
						    double expectV,
						    DisplayStruct& display );

		    bool displayCalResult ( );


		private:
		    std::vector<double> m_4vAdcGain;
		    std::vector<double> m_4vAdcOffset;

		    std::vector<double> m_8vAdcGain;
		    std::vector<double> m_8vAdcOffset;
		    
		    typedef std::map<dps16::MeasSource, teDiagResult> ARangeStatus;
		    std::map<int /* dps num */, ARangeStatus>  m_calStatus;
		};  

	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalADC_H_HEADER_INCLUDED_BFE95DC5 */
