#pragma once
//
//**************************************************************
//
//  $Workfile:   CSCDpsDiagBaseClass.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Author:     Tom Chang
//
//  Description:    The header file of class  CSCDpsDiagBaseClass.cpp. This file
//                           defines the functions and variables used in all DPS diags and
//                           calibration.
//--------------------------------------------------------------
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGBASECLASS_H_HEADER_INCLUDED_BFE95DC5
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGBASECLASS_H_HEADER_INCLUDED_BFE95DC5



//##ModelId=4068BB3600FF



#include "CDiagControl.h"

#include "CSCDiagSigGroup.h"
#include "system/include/diags/common/CSCDpsDiagUtility.h"
#include "DiagDisplayUtil.h"

class CTaskBase;

namespace CSC {
    namespace Diag {
	namespace Dps16 {


	    //------------------------------------------------------------
	    //
	    enum CurrentRange {
		CurRange2A,
		CurRange200mA,
		CurRange2mA,
		CurRange200uA,
	    };

	    enum DpsGangMode {
		TwoAmpMode,
		FourAmpMode,
		EightAmpMode,
		SixteenAmpMode
	    };

	    enum eTestDetailLevel { eStandard, eQuick, eDetailed };

	    // used to indecate that the measurement
	    // on all the dps should be done
	    const int    AllDps  = 0xFFFF;

	    const double NoValue = 123456789.12345;

	     // if we get a false from a test it means it failed
	    const std::string unitAmp("A");
	    const std::string unitVolt("V");


	    static const std::string strVerbose ( "DISPLAYVERBOSE" );
	    static const std::string strPause ( "PAUSE" );
	    static const std::string strDebug ( "DEBUG" );
	    static const std::string strNoCalResistor ( "CAL_RESISTOR_OFF" );

	    static const std::string FAIL("*FAIL*");

	    //------------------------------------------------------------
	    //
	    extern teDcState reportMeasurementResultToSpeCtrler ( bool );

	    //------------------------------------------------------------
	    //
	    class CSCDpsDiagBaseClass
		{
		public:

		    //##ModelId=4068BB380177
		    CSCDpsDiagBaseClass( CTaskBase* dcInterface );

		    //##ModelId=4068BB380178
		    virtual ~CSCDpsDiagBaseClass();

		    //##ModelId=4068BB380187
		    virtual CSC::Diag::teDiagResult  runTest(void) = 0;

		    //##ModelId=4068BB36011F
		    struct VoltageStruct{
			//##ModelId=4068BB3701C9
			double m_slewRate;
		    } ;

            virtual void UpdateCharParams();

            void setTestName( const std::string& testName ) { m_currentTestName = testName; }
            std::string& getTestName() { return m_currentTestName; }

            void setDlogComment( const std::string& dlogComment ) { m_currentDlogComment = dlogComment; }
            std::string& getDlogComment() { return m_currentDlogComment; }

		    class DpsMeasureParameter {

		    public:
			void pushDpsToDisplay ( unsigned int dpsToDisplay ) {
			    m_dpsToDisplay = dpsToDisplay;
			}

			void popDpsToDisplay ( ) {
			    m_dpsToDisplay = 0;
			}

		    public:
			double            m_delay;
			double            m_rate;
			int               m_numSample;
			int               m_templateLoc;
			double            m_sampleInterval;
			dps16::MeasSource m_measSource;
			bool              m_displayResult;
			bool              m_useSfwAverage;
			bool              m_printStat;
			int               m_dpsToDisplay;

			csc::UINT32 m_adcCtrl;

			DpsMeasureParameter& operator=( const DpsMeasureParameter& rhs ) {
			    m_rate           = rhs.m_rate;
			    m_delay          = rhs.m_delay;
			    m_numSample      = rhs.m_numSample;
			    m_templateLoc    = rhs.m_templateLoc;
			    m_sampleInterval = rhs.m_sampleInterval;
			    m_measSource     = rhs.m_measSource;
			    m_adcCtrl        = rhs.m_adcCtrl;
			    m_displayResult  = rhs.m_displayResult;
			    m_useSfwAverage  = rhs.m_useSfwAverage;
			    m_dpsToDisplay   = rhs.m_dpsToDisplay;
			    return *this;
			}
		    };


		    //##ModelId=4068BB36013E
		    struct setupStruct {
			//##ModelId=4068BB3701E9
			csc::UINT32 m_signalID[14] ;
			//##ModelId=4068BB370207
			csc::UINT32 m_site[10];
			//##ModelId=4068BB370236
			csc::UINT32 m_qualSite[10];
		    } ;

		    //##ModelId=4068BB36013F
		    struct CurrentStruct{
			//##ModelId=4068BB370265
			double m_iClamp;
			//##ModelId=4068BB370266
			double m_iRange;
		    }   ;


		    //##ModelId=4068BB36014D
		    struct DisplayStruct{
			//##ModelId=4068BB370273
			double   m_highGB    ;//=dps16::DPS16_GUARD_BAND_HIGH;
			//##ModelId=4068BB370274
			double   m_lowGB     ;//=dps16::DPS16_GUARD_BAND_LOW;
			//##ModelId=4068BB370275
			double   m_offsetAdj ;//=dps16::DPS16_V_LIMIT_ACC;
			//##ModelId=4068BB370276
			double   m_rngError  ;//=dps16::DPS16_V_LIMIT_OFFSET;
			//##ModelId=4068BB370277
			int m_fail_cntr ;//= 0;
			//##ModelId=4068BB370284
			teTestDetail m_TestDetail;
		    };


		protected:

		    void init(int slot,
				const std::string             &configuration,
				CSC::Diag::Dps16::DpsGangMode dpsGangMode =
				CSC::Diag::Dps16::TwoAmpMode );

		    void initAllDps16 ( );

		    void initializeDiag(csc::UINT32 signalID, csc::UINT32 slot);

		    virtual void initForAtestRun ( CSC::Diag::Dps16::DpsGangMode dpsGangMode,
						   double filter = dps16::SlowFilterTime );

		    void clearCalRelays ( );

		    void connectCalResistorForCurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange );

		    void connectDpsToCalBus ( int dpsNum, double current );

		    void setHcalBus( int dpsNum );

		    void setLcalBus( int dpsNum );

		    void vFdacOffset ( csc::UINT32 config );


		    unsigned int dpsConfigurationFor ( CSC::Diag::Dps16::DpsGangMode dpsGangMode ) {
			return m_gangModeConfiguration [ dpsGangMode ];
		    }

		    csc::UINT32 signalIdFor(int signal, int slot);

		    csc::UINT32 signalIdFor ( int signal ) {
			return m_cscSigGroup->signalIdFor(signal, m_currentSlot);
		    }

		    void setQualifiedSite ( const std::vector<int>& validSites );

		    void setQualifiedSite ( int site );

		    void initMeasureParameter( DpsMeasureParameter& msrParam,
					       dps16::MeasSource msrSource = dps16::V_MEAS_4V,
					       bool accumulateMode = true);

		    int getPulsedMeasurement ( int dpsNum,
					       double vForce,
					       double resistor,
					       std::vector<double>& result,
					       const DpsMeasureParameter& msrParam,
					       bool calibrated = true,
					       double actualVoltage = -1);

		    int getMeasurementFromAdc ( unsigned int dpssToRead,
						std::vector<double>& result,
						const DpsMeasureParameter& msrParam,
						bool calibrated = true,
						bool clearResultFirst = true,
						std::vector<double>* uncaledData = nullptr);


		    void averageMeasurement ( std::vector<double>& result,
					      std::vector<double>& measuredData,
					      unsigned int dpssToMeasure = 0xffff );

		    void averageMeasurementWithStat ( std::vector<double>& result,
						      const std::vector<double>& measuredData,
						      unsigned int dpssToMeasure = 0xffff );

		    void doPreMeasurementSetup ( const DpsMeasureParameter& msrParam,
						 int signals = CSC::Diag::SigAllChannel );

		    unsigned int getMasterFpgaRevLevel ( );

		    unsigned int getSecondFpgaRevLevel ( );


		    virtual void initDisplayParam ( DisplayStruct& Display,
						    CSCDiagControl& Control,
						    double accuracy  = dps16::DPS16_VREF_LIMIT_ACC,
						    double tolerance = dps16::DPS16_VREF_LIMIT_OFFSET);

		    teDcState reportAtestResult ( bool testPassed );

            CSC::Diag::teDiagResult
            displayOneCompareResultOSI ( csc::UINT32  expectedValue,
                                         csc::UINT32  readValue,
                                         csc::UINT32  address,
                                         bool         reportResult = true,
                                         csc::UINT32  mask = 0xFFFFFFFF );

		    CSC::Diag::teDiagResult
			displayOneMeasurmentResult ( const std::string& regName,
						     double             measuredValue,
						     double             expectV,
						     const std::string& unit,
						     DisplayStruct&     display,
						     int                limitFlag = DISP_LIMIT_FLAG,
						     bool               reportResult = true);

            CSC::Diag::teDiagResult
            displayOneMeasurmentResultOSI ( const std::string& regName,
                                            double             measuredValue,
                                            double             expectV,
                                            int                chan,
                                            STI_UNITS          unit,
                                            DisplayStruct&     display,
                                            int                limitFlag = DISP_LIMIT_FLAG,
                                            bool               reportResult = true);

            CSC::Diag::teDiagResult
            displayDpsOneMeasurmentResultOSI ( const std::string& regName,
                                            double             measuredValue,
                                            double             expectV,
                                            int                chan,
                                            STI_UNITS          unit,
                                            DisplayStruct&     display,
                                            int                limitFlag = DISP_LIMIT_FLAG,
                                            bool               reportResult = true);

            CSC::Diag::teDiagResult
            displayMeasurementResultOSI( const std::vector<double>& measuredV,
                                         double                     expectV,
                                         STI_UNITS                  unit,
                                         DisplayStruct&             display,
                                         int                        limitFlag = DISP_LIMIT_FLAG,
                                         unsigned int               dpsToDisplay = 0xFFFF );

		    void markTime ( );

		    signed int getTimeSinceMarkedkTime ( );

		    void clearTimeMarker ( );

		    void dutyCyclePowerOff ( csc::UINT32 signalID, double voltage, double resistor);

		    //##ModelId=4161BA590113
		    void pause( const std::string& msg = "", double value = CSC::Diag::Dps16::NoValue );

		    //##ModelId=4194F3F70210
		    bool checkLoop(void);


		    void findSpread( const std::vector<double>& data,
				     std::vector<double>& maxValue,
				     std::vector<double>& minValue,
				     std::vector<double>& stdValue,
				     std::vector<double>& avgValue,
				     unsigned int dpssToMeasure = 0xFFFF);
		    void slotDpsName(std::string &name, int m_currentSlot, int dpsNum, int dpsNum2 = -1);

		    void getCurrentRangeToTestTestParam ( );

		    void getDpsToTestTestParam ( );

		    int numOfDpsToTest ( ) {
			if ( 0 == m_dpsToTest ) getDpsToTestTestParam( );
			return m_dpsToTest->size ( );
		    }

		    int dpsToTest ( int index ) {
			if ( 0 == m_dpsToTest ) getDpsToTestTestParam( );
			return m_dpsToTest->at(index);
		    }
		    unsigned int dpsToTestFlag ( );

		    int numOfCurrentRangeToTest ( ) {
			if ( 0 == m_currentRangeToTest ) getCurrentRangeToTestTestParam ( );
			return m_currentRangeToTest->size ( );
		    }

		    CSC::Diag::Dps16::CurrentRange currentRangeToTest ( int index ) {
			if ( 0 == m_currentRangeToTest ) getCurrentRangeToTestTestParam ( );
			return static_cast<CSC::Diag::Dps16::CurrentRange>(m_currentRangeToTest->at(index));
		    }

		    double calcSlopeOfOneGain ( double  lowGain,
						double  highGain,
						double  lowGainSLope,
						double  highGainSlop,
						double  desiredGain = 1.0);


		    double calcGain ( double y1, double y2, double x1, double x2 );

		    double calcOffset ( double gain, double y, double x);

		    eTestDetailLevel getTestDetailLevel ( ) { return m_testDetailLevel; }

		    void setTestDetailLevel ( );

            class CurTestID
            {
                public:
                    CurTestID() : m_curID(0), m_incrID(10) {}

                    int get() { return m_curID; }

                    void set( int curID ) { m_curID = curID; }

                    void incr() { m_curID += m_incrID; }

                    void setIncr( int incrID ) { m_incrID = incrID; }

                private:
                    int m_curID;
                    int m_incrID;
            };

		protected:

		    CTaskBase* m_dcInterface;

		    CSC::Diag::DiagDisplayUtil*        m_diagDisplayUtil;

		    int                                m_hdrDisplayedFlag;

		    //##ModelId=4068BB370293
		    CSC::Diag::teDiagResult m_diagStatus;

		    //##ModelId=4068BB3702B2
		    CSCRM_ServicesResMapInterfaceImpl* m_ResMapIfImpl;

		    //##ModelId=4068BB3702C2
		    CSCRM_ServicesResMapInterface*     m_ResMap;

		    //##ModelId=4068BB3702E1
		    CSCInstrumentManager *m_IManager;

		    //##ModelId=4068BB370300
		    CSCMessageDriverInterface *m_MsgIF;

		    //##ModelId=4068BB370320
		    CSCTHConfigMap *m_THConfig;

		    //##ModelId=4068BB37033F
		    CSCDPS16Type *m_DPS16Type;

		    CSCDPS16CardImp *m_DPS16CardImp;

		    //##ModelId=4068BB3703CB
		    csc::UINT32 m_currentSlot;

		    //##ModelId=4068BB38004F
		    double m_incrementSize;

		    //##ModelId=4068BB38005F
		    double m_filterTime;

		    DpsMeasureParameter ADC;

		    //##ModelId=4068BB38010B
		    CurrentStruct Current;

		    //##ModelId=4068BB38012A
		    VoltageStruct Voltage;

		    //##ModelId=4068BB38014A
		    DisplayStruct Display;

		    double m_refLoad[4];

		    double m_refGnd;

		    double m_ref3V;

		    std::stringstream   m_strStrm;

		    std::vector<double> m_minMeasuredValue;
		    std::vector<double> m_maxMeasuredValue;

		    //##ModelId=4194F3F60327
		    bool loop ;

		    CSC::Diag::CSCDps16DiagTestParams*    m_testParams;

		    teDcState                   m_userResponse;

		    const std::vector<int>*     m_dpsToTest ;

		    const std::vector<int>*     m_currentRangeToTest ;

		    //##ModelId=4068BB380040
		    static int m_numInstantiation;

		    static csc::UINT08 m_iLimitDacOffset[16];

		    static std::map<CSC::Diag::Dps16::CurrentRange, dps16::CalCtrlFunc>  m_resistorCalCtrlForCurRange;

		    static std::map<CSC::Diag::Dps16::CurrentRange, double>  m_refResistorForCurRange;

		    static std::map<CSC::Diag::Dps16::CurrentRange, double> m_currentRangeCtrl;

		    static std::map<CSC::Diag::Dps16::CurrentRange, double> m_maxCurrentRangeValue;

		    static std::map<CSC::Diag::Dps16::DpsGangMode, unsigned int> m_gangModeConfiguration;

            static const int m_defChan = 0; // const to use in Dlog functions

            CurTestID m_curTestID;

		private:

		    size_t startIndexForAveraging ( const std::vector<double>& measuredData ) {
			// if we have more that 50 measurements for each dps start averaging at the
			// 50th measurement
			// return measuredData.size( ) > ( dps16::numPhysicalDPS * 50) ? dps16::numPhysicalDPS * 50 : 0;
			return 0;
		    }

		    void getTestParams ( CTaskBase* dcInterface );

		    void getReferanceLoad ( );

		    void getReferanceVoltages ( );

		    void setupCurrentRangeMaps ( );

		    void displayMeasuredData ( std::vector<double>& measuredData,
					       unsigned int dpsToDisplay );

		    double usec2Sec ( int usec ) { return usec / 1.0e6; }


		private:

		    struct timeval              m_timeVal;

		    std::map<int, csc::UINT32>  m_signalIdMap;

		    int                         m_freeDps16SigGroupNumber;

		    CSCDiagSigGroup*            m_cscSigGroup;

		    eTestDetailLevel            m_testDetailLevel;

            std::string m_currentTestName;
            std::string m_currentDlogComment;

		};

	    //------------------------------------------------------------
	    //
	    class AdcRawDataAdder {
	    public:
		AdcRawDataAdder ( std::vector<double>& avResult );
		void operator( ) ( double rawValue );
	    private:
		AdcRawDataAdder ( );

	    private:
		int                  m_dpsNum;
		int                  m_numOfSamples;
		std::vector<double>& m_ValuePerDps;
	    };

	    class AdcDataAnalyzer {
	    public:
		AdcDataAnalyzer ( std::vector<double>& avResult );
		void operator( ) (std::vector<double>::const_iterator itor );
		void doAnalysis ( );

	    private:
		AdcDataAnalyzer ( );
		void calcAverage ( std::vector<double>::iterator itor );
		void calcStdDeviation ( std::vector<double>::iterator itor );

	    private:
		int                  m_dpsNum;
		int                  m_numOfSamples;
		std::vector<double>& m_avgValues;
	    };

	} // name space Dps
    } // name space Diag
} // namespace CSC


#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSDIAGBASECLASS_H_HEADER_INCLUDED_BFE95DC5 */
