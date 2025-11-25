#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsCalILimit.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Description:      The header file of class  CSCDpsCalILimit.cpp. This file
//                               calibrates each of the 16 ADC on the Current clamps.  This is a
//                               software calibration, the correction factor are applied to the
//                               data as it is being written to the hardware
//--------------------------------------------------------------------------------------------------------------

#ifndef _CSCD_DPS_CAL_ILIMIT_
#define _CSCD_DPS_CAL_ILIMIT_


#include "CSCDpsDiagBaseClass.h"
//#include "idTranslations.h"                  //    ID translations

namespace CSC {
    namespace Diag {
	namespace Dps16 {

	    class CSCDpsCalILimit : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:

		    CSCDpsCalILimit( const std::string &configuration,
				     int slot,
				     CTaskBase* dcInterface = 0 );


		    ~CSCDpsCalILimit();

		    teDiagResult runTest(void);

		    double findMax( int numElements, double reference, double *&data);

		    void loadCalValToEEPROM(csc::UINT32 slot);

		protected:

		    void initForAtestRun ( DpsMeasureParameter& msrParam );

		    void cleanup ( );

		    void initGainAndOffsetTable ( );

		    void setUpMeasureParams ( DpsMeasureParameter& msrParam );

		    void calibrateOffset ( DpsMeasureParameter& msrParam,
					   CSCDiagControl&      control );

		    void calibrateOffset ( int                  dpsNum,
					   DpsMeasureParameter& msrParam,
					   CSCDiagControl&      control);

		    void getMaxDpsOffsets ( int                  dpsNum,
					    double&              measuredOffsets,
					    int                  intOffset,
					    DpsMeasureParameter& msrParam,
					    CSCDiagControl&      control);

		    void checkIfOffsetCanBeCalibrated ( int                  dpsNum,
							DpsMeasureParameter& msrParam,
							CSCDiagControl&      control );

		    void calibrateGain ( DpsMeasureParameter& msrParam,
					 CSCDiagControl&      control );

		    void calibrateGain ( int                  dpsNum,
					 DpsMeasureParameter& msrParam,
					 CSCDiagControl&      control );

		    bool calcSlopeOfOneGain ( int      dpsNum,
					      double&  iClampGain,
					      double   lowGain,
					      double   highGain,
					      double   lowGainSLope,
					      double   highGainSlop );

		    void measureSlope ( int                       dpsNum,
					double                    iClamp1,
					double                    iClamp2,
					double&                   slope,
					double                    gain,
					csc::UINT08               offset,
					DpsMeasureParameter&      msrParam,
					CSCDiagControl&           control);

		    void forceAndMeasureCurrent( int                  dpsNum,
						 double               vRef,
						 double&              measuredOffset,
						 DpsMeasureParameter& msrParam );


		    void sendGainAndOffsetToHdw ( std::vector<double>&      gain,
						  std::vector<csc::UINT08>& offset );
		    void sendGainToHdw ( int dpsNum, double gain );

		    void sendOffsetToHdw ( int dpsNum, csc::UINT08 offset );

		    bool displayCalResult ( );

		    void displayMeasureResult( int              dpsNum,
					       double           forcedIclamp,
					       double           measuredCurrent,
					       double           gain,
					       csc::UINT08      offset,
					       CSCDiagControl&  control);

		private:
		    std::vector<double>       m_IClampGain;
		    std::vector<csc::UINT08>  m_IClampOffset;
		    std::vector<teDiagResult> m_calStatus;

		    static double             m_clampOffsetToAdd;

		    static double             m_IClampCalPoint;
		};

	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif // _CSCD_DPS_CAL_ILIMIT_
