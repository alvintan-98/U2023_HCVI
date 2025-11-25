#pragma once
//**************************************************************
//  //  Revision Information:
//
//  $Revision: 1 $
//  $Author:    Tom Chang $
//
//**************************************************************
//
//  $Workfile:   CSCDpsCalNist.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Author:     Tom Chang
//
//  Description:    The header file of class CSCDpsCalNist.cpp. This file uses the external 
//                           DVM to measure the load resistor and ref voltages on the DPS. It also
//                           store these values in the cal eeprom, for calibration usage later on.
//--------------------------------------------------------------
#ifndef SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalNIST_H_HEADER_INCLUDED
#define SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalNIST_H_HEADER_INCLUDED

#include "CSCHP34401AMeter.h"
#include "CSCDpsDiagBaseClass.h"
//##ModelId=4123AAF4003A



namespace CSC {
    namespace Diag { 
	namespace Dps16 {

	    typedef double (CSCHP34401AMeter::*MeasureFunc)( void );

	    class CSCDpsCalNIST : public CSC::Diag::Dps16::CSCDpsDiagBaseClass 
		{                                                   
		public:
		    //##ModelId=4123AAF6023B
		    CSCDpsCalNIST(  const std::string &configuration, 
				    int slot,
				    CTaskBase* dcInterface = 0 );

		    //##ModelId=4123AAF60246
		    ~CSCDpsCalNIST();

		    //##ModelId=4123AAF6024F
		    teDiagResult runTest(void);

		    //##ModelId=4123AAF6025A
		    void loadCalValToEEPROM(csc::UINT32 slot);

		protected:

		    void initForAtestRun ( DisplayStruct& grndDisplay,
					   DisplayStruct& ref3vDisplay,
					   DisplayStruct& resistorDisplay,
					   CSCDiagControl& Control );

		    void cleanup ( );


		    void createSlotSigName(std::string &name, const std::string &sigName);

		    double doDvmMeasureMent ( MeasureFunc measureFunc );

		    void calVoltage (  DisplayStruct& grndDisplay,
				       DisplayStruct& ref3vDisplay,
				       CSCDiagControl& Control,
				       bool& calOk);

		    void calResistors ( DisplayStruct& resistorDisplay,
					CSCDiagControl& Control,
					bool& calOk);


		    void setSampleSize( );

		private:

		    CSCHP34401AMeter* m_dvm;

		    std::vector<double> m_calR;

		    int    m_sampleSize;

		    double m_vRef;
		    double m_vGnd;

		    static double m_expectedCalRefResistors[ 4 ];
		};  

	} // name space Dps
    } // name space Diag
} // namespace CSC

#endif /* SRC_DIAGS_DESIGN_DESIGNLAYERS_SERVICES_LOLEVDIAGS_CSCDpsCalNIST_H_HEADER_INCLUDED*/

