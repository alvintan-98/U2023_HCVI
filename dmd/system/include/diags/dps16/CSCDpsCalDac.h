#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsCalADC.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Tom Chang
//
//    Description:      The header file of class  CSCDpsCalADC.cpp. This file
//                               calibrates each
//                               of the 16 ADC on the DPS.  This is a
//                               software calibration, the correction factor are applied to the
//                               software reading. Final cal values are stored on the cal eeprom.
//--------------------------------------------------------------------------------------------------------------

#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalDAC_H_HEADER_INCLUDED_BFE95DC5
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalDAC_H_HEADER_INCLUDED_BFE95DC5


#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"
//#include "idTranslations.h"                  //    ID translations

namespace CSC {
    namespace Diag {
	namespace Dps16 {

	    //##ModelId=419507C4026A
	    class CSCDpsCalDac : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		    typedef std::map<csc::UINT08, double>     AdpsGainSlopeErroMap;
		    typedef std::vector<AdpsGainSlopeErroMap*> AllDpsGainSlopeErrors;

		public:
		    //##ModelId=40BE827A00ED
		    CSCDpsCalDac( const std::string &configuration,
				  int                slot,
				  CTaskBase         *dcInterface = 0 );

		    //##ModelId=40BE827A00F7
		    ~CSCDpsCalDac();

		    //##ModelId=419507C702AC
		    teDiagResult runTest(void);

		    //##ModelId=419507C702C9
		    double findMax( int numElements, double reference, double *&data);

		    //##ModelId=40BE827A012B
		    void loadCalValToEEPROM(csc::UINT32 slot);

		protected:

		    void initForAtestRun ( DpsMeasureParameter& msrParam );

		    void cleanup ( );

		    void initGainAndOffsetTable ( );

		    void setUpMeasureParams ( DpsMeasureParameter& msrParam );

		    void calibrateOffset ( DpsMeasureParameter& msrParam,
					   CSCDiagControl&      control);

		    void getMaxDpsOffsets ( std::vector<double>& measuredOffsets,
					    int                  intOffset,
					    DpsMeasureParameter& msrParam,
					    CSCDiagControl&      control);

		    void clearDpsToCalFlag ( unsigned int& dpsToCalFlag, int dpsNum ) {
			dpsToCalFlag &= ~(1 << dpsNum);
		    }

		    bool dpsNeedsCal ( unsigned int dpsToCalFlag, int dpsNum ) {
			return dpsToCalFlag & (1 << dpsNum);
		    }

		    void checkIfOffsetCanBeCalibrated ( DpsMeasureParameter& msrParam,
							CSCDiagControl&      control );

		    void calibrateTheOffsetOfAdps ( int dpsNum, DpsMeasureParameter& msrParam );

		    void calibrateGain ( DpsMeasureParameter& msrParam, CSCDiagControl& control );

		    void prtAcceptGainMessage ( csc::UINT08 gain ,
						double error );

		    void initCheckDorSlopeOfOneVars ( AllDpsGainSlopeErrors& gainSlopeError,
						      unsigned int& dpsToCalFlag );

		    csc::UINT08 getGainWithSmallestSlopeError ( AdpsGainSlopeErroMap& adpsGainSlopeError);

		    void checkForSlopeOfOne ( DpsMeasureParameter& msrParam,
					      double vPt1, double vPt2,
					      CSCDiagControl& control);

		    //##ModelId=419507C702D5
		    void measureSlope(double v1, double v2,
				      std::vector<double>&      slope,
				      DpsMeasureParameter&      msrParam,
				      std::vector<csc::UINT08>& gain,
				      std::vector<csc::UINT08>& offset,
				      CSCDiagControl&           control);

		    //##ModelId=419507C702E6
		    void forceAndMeasureVoltage(std::vector<double>& offset, double vRef,
						DpsMeasureParameter& msrParam );

		    bool calculateGain (std::vector<csc::UINT08>& gain1,
					std::vector<csc::UINT08>& gain2,
					std::vector<double>&      slope1,
					std::vector<double>&      slope2 );

		    void sendGainAndOffsetToHdw ( std::vector<csc::UINT08>& gain,
						  std::vector<csc::UINT08>& offset );

		    void sendGainAndOffsetToHdw ( csc::UINT08 gain, csc::UINT08 offset );

		    void sendGainToHdw ( std::vector<csc::UINT08>& gain );

		    bool displayCalResult ( );

		    void displayMeasureResult( double                    forcedV,
					       std::vector<double>&      measuredV,
					       std::vector<csc::UINT08>& gain,
					       std::vector<csc::UINT08>& offset,
					       CSCDiagControl&           control);

		private:
		    std::vector<csc::UINT08>  m_VforceGain;
		    std::vector<csc::UINT08>  m_VforceOffset;
		    std::vector<teDiagResult> m_calStatus;
		    bool                      m_displayMeasureResult;

		    static double             m_OffsetCalVoltage;

		};

	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalDAC_H_HEADER_INCLUDED_BFE95DC5 */
