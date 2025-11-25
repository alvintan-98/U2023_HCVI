#pragma once
//
//**************************************************************
//
//  Workfile:   CSCDibuDiagVerify.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//--------------------------------------------------------------

#if !defined( __CSCDIBU_DIAG_VERIFY_CLASS_H__ )
#define __CSCDIBU_DIAG_VERIFY_CLASS_H__



#include "CSCDibuDiagBaseClass.h"

#include "DPIN96CardImp.h"

class CTaskBase;

namespace CSC {
    namespace Diag {
	namespace Dibu {

	    const unsigned int testUtilPowerSupply   = 0x01;
	    const unsigned int testBPPowerSupply     = 0x02;
	    const unsigned int testCalRelay          = 0x04;
	    const unsigned int testUserPowerSupply   = 0x08;
	    const unsigned int testCbits             = 0x10;
	    const unsigned int testTriggering        = 0x20;
	    const unsigned int testLogicalEvents     = 0x40;
	    const unsigned int testInterBucketEvents = 0x80;

	    class CSCDibuDiagVerify : CSCDibuDiagBaseClass {

	    public:
		CSCDibuDiagVerify(int slot, CTaskBase *dcInterface);

		virtual ~CSCDibuDiagVerify ( );

		void getListOfDibuCards ( );

		bool canRunTriggerTest ( unsigned int slot );

		int  runTest( );

		void setTestToRun ( unsigned int testsToRun );

	    private:
		CSCDibuDiagVerify ( );
		CSCDibuDiagVerify ( CSCDibuDiagVerify& );
		CSCDibuDiagVerify& operator== ( CSCDibuDiagVerify& );

		void getUserPowerSuppliesStatus ( std::vector<CSC::DMD::CSCSupplyStatus>& pwrSupplyStatus );

		void checkPowerSupplyStatus ( bool& overAllTestPassed,
					      CSC::DMD::CSCSupplyStatus supplyStatus );

		void turnOnPowerSupplies ( CSC::DMD::CSCSupplyMode supplyMode );

		void turnOffPowerSupplies ( );

		void verifyUserPowerSuppliesTurnOn ( bool& overAllTestPassed );

		void verifyUserPowerSuppliesTurnOff ( bool& overAllTestPassed );

		void verifyUserPowerSupplies ( bool& testPassed );

		void verifyCalRelay ( bool& testPassed );

		void verifyBackPlanePowerSupplies ( bool& testPassed );

		unsigned int trigCmdStackBaseAdrs ( CSC::Services::Dibu::DIBUCardImp* dibu,
						    int                               triggerNumber );

		unsigned int trigCmdStackDataBaseAdrs ( CSC::Services::Dibu::DIBUCardImp* dibu,
							int                               triggerNumber );

		void setupTriggerCmds ( CSC::Services::Dibu::DIBUCardImp* dibu );

		void verifyLogicalEventsAndTriggerInterconnect ( bool& testPassed );

		bool verifyInterbucketInterconnect ( bool& testPassed );

		void verifytriggerInterconnect ( bool&        testPassed,
						 unsigned int dibuCardNumber );

		void verifyTriggerInterconnect ( bool& testPassed,
						 CSC::Services::Dibu::DIBUCardImp* sourceDibu,
						 CSC::Services::Dibu::DIBUCardImp* destDebu );

		void checkArmedStateOfAnInstrument ( CSC::Services::Dibu::DIBUCardImp* dibu );

		void checkArmedStateOfAll (  );

		void armOneInstrumentsAllTriggers ( CSC::Services::Dibu::DIBUCardImp* dibu );

		void armAllTriggers ( );

		void disArmOneInstrumentsAllTriggers ( CSC::Services::Dibu::DIBUCardImp* dibu );

		void disArmAllTriggers (  );

		CSC::Services::Dibu::DIBUCardImp* getTriggerDestDibu ( unsigned int cardNumber );

		void verifyOneEventOnOneTriggerToListen ( bool&                                    overAllTestPassed,
							  CSC::Services::Dibu::DIBUCardImp*        sourceDibu,
							  CSC::Services::Dibu::DIBUCardImp*        destDibu,
							  CSC::Services::BPMSpiInterfaceImp* bpm,
							  int                                      numberOfEvents,
							  int                                      logicalEvent ,
							  int                                      enabledTrigger,
							  int                                      triggerToListenOn );

		void verifyOneEventEnabelingOneTrigger ( bool&                                     overAllTestPassed,
							 CSC::Services::Dibu::DIBUCardImp*        sourceDibu,
							 CSC::Services::Dibu::DIBUCardImp*        destDibu,
							 CSC::Services::BPMSpiInterfaceImp* bpm,
							 int                                      numberOfEvents,
							 int                                      logicalEvent );

		void verifyLogicalEvents ( bool&        overAllTestPassed,
					   unsigned int dibuCardNumber );


		void verifytriggering ( bool& testPassed );

		void clearAllEventsSetup ( );

		void routeOneInstrumentsEvents ( int sourceSlot, int destSlot );

		void setupEventToSyncmodeMap ( std::map<int,bool>& instrumnetInEventSyncModeMap );

		void verifySetCbits ( bool& testPassed );

		void verifyTurnOnCbits ( bool& testPassed );

		void verifyTurnOffCbits ( bool& testPassed );

		void verifyReadCbits ( bool& testPassed );

		void verifyCbits ( bool& testPassed );

		void initForAtestRun ( );

		void cleanup ( );

		void reportTestStatus ( const std::string& testName,
					bool oneTestPassed,
					bool& overAlltestPassed );

		void displayEvent ( CSC::Services::BPMSpiInterfaceImp* bpm ,
				    int                                slotNum );

		CSC::Services::BPMSpiInterfaceImp* bpmSpiInterface ( );

		private:
		int m_currentModule;
		unsigned int                                   m_testsToRun;

		unsigned int                                   m_numberOfTriggers;

		std::vector<CSC::Services::Dibu::DIBUCardImp*> m_listOfDibuCardImp;
		std::vector<CSCDPIN96CardImp*> m_listOfDpinCardImp;

		std::vector<unsigned int>                      m_events;

		bool                                           m_displayEventsSetup;

                CTaskBase * 				       m_dcInterface;

	    };

	} // Dibu

    } // Diag

} // CSC

#endif // __CSCDIBU_DIAG_VERIFY_CLASS_H__
