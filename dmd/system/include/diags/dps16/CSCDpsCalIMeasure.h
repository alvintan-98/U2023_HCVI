#pragma once
//*****************************************************************************
//
//    $Workfile:   CSCDpsCalIMeasure.h $
//
//-----------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:     Tom Chang
//
//    Description:      The header file of class  CSCDpsCalIMeasure.cpp. This file
//                              calibrates the current measure. This is a software calibration.
//                              Hence the correction values (gain and offset) are stored in the
//                              calibration eeprom. These values are read in DPS16Type class
//                              is instantiated. 
//-----------------------------------------------------------------------------

#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSCALIMEASURE_H_HEADER_INCLUDED_BFE95DC5
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDPSCALIMEASURE_H_HEADER_INCLUDED_BFE95DC5


#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"



namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    class CSCDpsCalIMeasure : public CSC::Diag::Dps16::CSCDpsDiagBaseClass 
		{                                                   
		public:
		    //##ModelId=4123AAF601BB
		    CSCDpsCalIMeasure(  const std::string &configuration, 
					int slot,
					CTaskBase* dcInterface = 0 );

		    //##ModelId=4123AAF601CD
		    ~CSCDpsCalIMeasure();

		    //##ModelId=4123AAF601D7
		    teDiagResult runTest(void);

		    //##ModelId=4123AAF601ED
		    double findMax( int numElements, double reference, double *&data);

		    //##ModelId=4123AAF601FF
		    void loadCalValToEEPROM(csc::UINT32 slot);

		protected:

		    void cleanup ( );

		    bool displayCalResult ( );

		    void calibrateACurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange,
						  DpsMeasureParameter&    dpsVoltMsrParam,
						  DpsMeasureParameter&    dpsCurrentMsrParam ); 

		    void doTwoPointCal ( int dpsNum, 
					 CSC::Diag::Dps16::CurrentRange currentRange, 
					 double                  rangeValue,
					 DpsMeasureParameter&    dpsVoltMsrParam,
					 DpsMeasureParameter&    dpsCurrentMsrParam );

		    void doSegmentedCal ( int dpsNum, CSC::Diag::Dps16::CurrentRange currentRange,
					  DpsMeasureParameter& dpsVoltMsrParam,
					  DpsMeasureParameter& dpsCurrentMsrParam );

		    void getMeasurements ( csc::UINT32 signalID, int dpsNum,
					   DpsMeasureParameter& dpsVoltMsrParam,
					   DpsMeasureParameter& dpsCurrentMsrParam,
					   double voltForce,
					   double& voltMeasured,
					   double& currentMeasured, 
					   double& currentExpected, 
					   double resistor );

		    double measureVoltage (  int dpsNum, DpsMeasureParameter& msrParam,
					   double vForce, double resistor);

		    double measureCurrent (  int dpsNum, 
					   DpsMeasureParameter& msrParam,
					   double currentRange,
					   double vForce,
					   double resistor);

		    void calGainOffset(double numStep, double startVolt, 
				       double endVolt, double* gain, double *offset);

		    void forceCurrent( int dpsNum, double currentValue, 
				       CSC::Diag::Dps16::CurrentRange currentRange, 
				       double& currentExpect, double& currentMeasure,
				       DpsMeasureParameter dpsVoltMsrParam,
				       DpsMeasureParameter dpsCurrentMsrParam );
   
		    // User sets up the necessary cal loadResistor and IRange path.  
		    // iValue [ numSegment + 1] boundaries of the segment, starting from 0 and ending at maxRange. User define.
		    // gain [segment][channel]         return gain correction
		    // offset [segment][channel]       return offset correction
		    // numSegment                       number of segment
		    void lookUpTable(int channel, int numSegment, CSC::Diag::Dps16::CurrentRange currentRange, 
				     double iVal[ ], double gain[ ][16], 
				     double offset1[ ][16],double offset2[ ][16],
				     DpsMeasureParameter& dpsVoltMsrParam,
				     DpsMeasureParameter& dpsCurrentMsrParam );


		private:
		    void initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					   DisplayStruct&       display,
					   CSCDiagControl&      control );

		    void initDisplayParam ( DisplayStruct&  display,
					    CSCDiagControl& control );

		    void setupMeasurementParmameters ( DpsMeasureParameter& dpsMsrParam );

		    void initCalData ( );

		    void checkCalibration ( int dpsNum, 
					    CSC::Diag::Dps16::CurrentRange currentRange );

		    void checkIfExternalResistorIsToBeUsed ( );

		private:
		      // Current   0=2A, 1=200mA, 2=2mA, 3=200uA
		    double m_Imeasure_gain[dps16::numOfCurrentRanges][dps16::numPhysicalDPS][dps16::maxSegment];
		    double m_Imeasure_offset[dps16::numOfCurrentRanges][dps16::numPhysicalDPS][dps16::maxSegment];
		    double m_current_boundary[dps16::numOfCurrentRanges][dps16::numPhysicalDPS][dps16::maxSegment];

		    typedef std::map<CSC::Diag::Dps16::CurrentRange, teDiagResult> ACurrentRangeCalStatus;
		    std::map<int /*dpsNum*/, ACurrentRangeCalStatus> m_calStatus;
		};  

	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalIMeasure_H_HEADER_INCLUDED_BFE95DC5 */
