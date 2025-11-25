#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsCpDiagGangMode.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:
//
//    Description:      The header file of class  CSCDpsCpDiagGangMode.cpp. This class
//                      is super class for the four ganged mode tests. It does most of the
//                      work.
//--------------------------------------------------------------------------------------------------------------

#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCpDiagGangMode_H_HEADER_INCLUDED_BFE8DBD2
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCpDiagGangMode_H_HEADER_INCLUDED_BFE8DBD2

#include "CSCDpsDiagBaseClass.h"

namespace CSC {
    namespace Diag {
	namespace Dps16 {

	    //##ModelId=404908C80284
	    class CSCDpsCpDiagGangMode  : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:
		    //##ModelId=404908CB007B
		    CSCDpsCpDiagGangMode( const std::string &configuration,
					int                slot,
					CSC::Diag::Dps16::DpsGangMode dpsGangMode,
					CTaskBase         *dcInterface = 0);

		    //##ModelId=404908CB008C
		    ~CSCDpsCpDiagGangMode();

		    //##ModelId=404908CB008E
		    virtual teDiagResult  runTest();

		    //##ModelId=404908CB005D
		    teDiagResult m_diagStatus;

		protected:
		    void  setGangModeVars (std::string     trGangMode,
					   unsigned int    dpsImeasureFlag,
					   unsigned int    dpsVmeasureFlag,
					   unsigned int    calBusCtrl,
					   int 	     startingChannelNumber,
					   int 	     numOfGangedDps,
					   int 	     numOfDpsPerGangedDps,
					   double 	     iclamp,
					   DpsGangMode      gangMode,
					   SignalChannelIDs gangedAllChannels);

		private:

		    void setUpMeasureParams ( DpsMeasureParameter& msrParam );

		    void initDisplayParams ( DisplayStruct& perDpsDisplay,
					     DisplayStruct& gangDisplay,
					     CSCDiagControl Control );

		    void initForAtestRun ( DpsMeasureParameter&  msrParam );

		    void cleanup ( );

		    void debug ( );

		    CSC::Diag::teDiagResult
			testAcurrentRange ( CSC::Diag::Dps16::CurrentRange currentRange,
					    DpsMeasureParameter&        iMsrParam,
					    DpsMeasureParameter&        vMsrParam,
					    DisplayStruct&              gangDisplay,
					    DisplayStruct&              display );

		    CSC::Diag::teDiagResult
			displayFullGangLoad ( int             startingDpsNum,
					      int             lastDpsNum,
					      double          measuredCurrent,
					      double          expectedCurrent,
					      DisplayStruct&  display );

		    CSC::Diag::teDiagResult
			displayLoadSharing ( int                  startingDpsNum,
					     int                  lastDpsNum,
					     std::vector<double>& iMeasured,
					     double               currentExpect,
					     DisplayStruct&       display );

		    double measureCurrent ( csc::UINT32          signalID,
					    std::vector<double>& iMeasured,
					    DpsMeasureParameter& iMsrParam,
					    int startDpsNum, int endDpsNum,
					    double vFore,
					    double resistor );

		protected:

		    std::string  m_strGangMode     ;
		    unsigned int m_dpsImeasureFlag ;
		    unsigned int m_dpsVmeasureFlag ;
		    unsigned int m_calBusCtrl;
		    int 	 m_startingChannelNumber;
		    int 	 m_numOfGangedDps;
		    int 	 m_numOfDpsPerGangedDps;
		    double 	 m_iclamp;

		    CSC::Diag::Dps16::DpsGangMode      m_gangMode ;
		    CSC::Diag::SignalChannelIDs        m_gangedAllChannels;
		};

	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCpDiagGangMode_H_HEADER_INCLUDED_BFE8DBD2 */
