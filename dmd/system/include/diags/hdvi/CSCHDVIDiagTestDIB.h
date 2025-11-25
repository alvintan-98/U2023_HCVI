//Linux Style EOL

///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2018 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Hossein Moghadam
// Module : CSCHDVIDiagTestDIB.h
// Created: 06/05/2018
// Purpose: Class declarations for CSCHDVIDiagTestDIB Check task.
//              
// History:
//           06/05/2018   -hmoghada- Created.
//
///////////////////////////////////////////////////////////////////////////


#ifndef __HDVI_CSCHDVIDIAGTESTDIB__H__
#define __HDVI_CSCHDVIDIAGTESTDIB__H__
#include "CSCHDVITaskBase.h"

#include "CardImpCreator.h"

class CSCHDVIDiagTestDIB:
	public CSCHDVITaskBase
{
	public:
		// Construction/destruction
		CSCHDVIDiagTestDIB() {}
		~CSCHDVIDiagTestDIB() {}
		// Overrided:
		virtual void registerTask() {}

		virtual bool test();
		virtual void UpdateCharParams(); 

	private:

		CSCDMMInterface * m_meter;

		virtual std::string getBuildDate();
		virtual std::string getBuildTime();
		virtual csc::UINT32 getVersion();

		double  getJupiterJunctionTemperature(const csc::SignalID m_pSIG);
		void    doLoopMeasurement(int lnChannelStep, double lnVoltage);
		double  doResistorMeasurement(int lnChannel);
		bool    HDVICheckDIBPresenceAGilentMeter();
		void    EnablePowerSuppliesDIB();
		void    ConnectLoSRelays(int lnOption);
		void    doCALResistorMeasurement();
		int     monitorTemperature(const csc::SignalID m_pSIG);
		void    doJupiterTemperature();
		void    doTempCalibration();
		void    doFullLoadTest(double ldbIForce, int lnLoopCnt, int lnCoolDownCount);
		void    doFullLoadTestInterval(double ldbIForce, int lnLoopCntON, int lnLoopCntOFF, int lnLoopCount);

		unsigned long HWRead(unsigned long address);
		void HWWrite(unsigned long address, unsigned long data);
		void setCbit(unsigned long long cbitChannel, bool cbitStateOn);


		enum DIBLevels{
			GND_LEVEL=0,
			F0_LEVEL=1,
			F8_LEVEL=2
		};

		double vrange;
		double IForce;
		int    FulmlloopCount;
		int    FullCoolDownCount;
		double voltage;
		int MenuOption;
		bool isSimulation;
		unsigned int testID;
		bool debugEnable;

		double   MeasResult[72];
		int      TempResult[72];


		CSC::Services::Dibu::DIBUCardImp*    m_slot9Dibu;

		unsigned int GrRelK1[9];
		unsigned int GrRelK2[9];
		unsigned int GrRelK3[9];
		unsigned int GrRelK4[9];
		unsigned int GrRelK5[9];
		unsigned int GrRelK6[9];

};

#endif //      __HDVI_CSCHDVIDIAGTESTDIB__H__
