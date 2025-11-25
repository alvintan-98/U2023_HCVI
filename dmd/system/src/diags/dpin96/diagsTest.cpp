//*****************************************************************************
//
//  Revision Information
//
//  $Revision: 2 $
//  $Date: 2/28/03 4:35p $
//  $Author: Kladwig $
//
//*****************************************************************************
//
//  $Workfile: diagsTest.cpp $
//
//_____________________________________________________________________________
//
//  Copyright(c) Credence Systems Inc. , 2003
//
//  Version:        1.0
//
//  Date:           Feb, 19, 2003
//
//  Author:         KLadwig
//
//  Description:    This file is the tempory command line entry for running
//          all the diags. This will be replaced by the smarter, gui
//          operated "diag Controller".
//
//
//_____________________________________________________________________________
//
//  diagsTest.cpp

// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY
#define COMPONENT "Diags"
#define CCASE_ID_STR ""
#define CCASE_BUGFIX_LABEL ""
#define BASELINE "DMD_Eureka_2.1.0_BLD5_2009-04-27_04-28-00"
// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY


#include <iostream>
#include <string>
#include <memory>

#include "CSCHP34401AMeter.h"
#include "CDiagController.h"
#include "CInstrumentInfo.h"
#include "CErrorException.h"
#include "CSCDpsDiagBaseClass.h"
#include "CSCDpsDiagVerifyADC.h"
#include "CSCDpsDiagForceVoltage.h"
#include "CSCDpsDiagCurrentMeasure.h"
#include "CSCDpsDiagIddq.h"
#include "CSCDpsDiagCurrentLimit.h"
#include "CSCDpsDiagBusMastering.h"
#include "CSCDpsDiagGangMode_4A.h"
#include "CSCDpsDiagGangMode_8A.h"
#include "CSCDpsDiagGangMode_16A.h"
#include "CSCDpsDiagMemTest.h"
#include "CSCDpsDiagPrintCal.h"
#include "CSCDpsDiagReadFPGA.h"
#include "CSCDpsDiagSetGet.h"
#include "CSCDpsDiagCalDacMonotocity.h"
#include "CSCDpsCalADC.h"
#include "CSCDpsCalDac.h"
#include "CSCDpsCalILimit.h"
#include "CSCDpsCalIMeasure.h"
#include "CSCDpsManufactureSuppt.h"
#include "CSCDpsCalNIST.h"
#include "CSCDpsCharacterise.h"
#include "CSCDpsSeqTest.h"
#include "CSCDps16Eeprom.h"
#include "CSCDps16CalContainer.h"
#include "CSCDpsDiagSiteCtrl.h"

#include "CBaseRegistersDataDiag.h"
#include "CAdcMeasureDiag.h"
#include "CDcRefDriverDiag.h"
#include "CDiagBaseClass.h"
#include "CSCTHConfigMap.h"
#include "CDriverDisableDiag.h"
#include "CPmuClampDiag.h"
#include "CHiSpeedCmpSwitchDiag.h"
#include "CErrorException.h"

#include "CSCDibuManufactureSuppt.h"
#include "CSCDibuDiagVerify.h"

#include "CSCDpsCpDiagTr.h"
#include "CSCDpsCpDiagGangMode.h"
#include "CSCDpsCpDiagContinuity.h"
#include "CSCDpsCpDiagIddq.h"
#include "CSCDpsCpDiag_2A.h"
#include "CSCDpsCpDiag_2A_Loop.h"
#include "CSCDpsCpDiag_2A_LoopHi.h"
#include "CSCDpsCpDiagGangMode_4A.h"
#include "CSCDpsCpDiagGangMode_8A.h"
#include "CSCDpsCpDiagGangMode_16A.h"

#include "CSCDpsCpDiag_32A_Loop.h"
#include "CSCDiagTestParams.h"
#include "DiagCommonValues.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

using namespace std;
using namespace CSC::Diag::Dps16;
using namespace CSC::Diag::Dibu;

//Main command line entry point to diags at this time. This will be replaced
//by the gui controlled DIAG CONTROLLER later.
int main( int argc, char **argv )
{ 
    // teDiagResult result = 0;
    // teDiagResult totalResult = CSC::Diag::keCalDiagPass;
    // CSCDiagBaseClass m_diagStatus;
    // teDiagResult totalResult;
    // totalResult->teDiagResult.m_diagStatus = CSC::Diag::keCalDiagPass;

    CSC::Diag::teDiagResult diagStatus = CSC::Diag::keCalDiagPass;

    CSCDiagControl Control;

    //ClearCase version id - Khang
    if (argc > 1 && !strcmp(argv[1],"-v")) {
	//cout << "ClearCase Version ID:" << CCASE_ID_STR << endl;
	cout << "Baseline: " << BASELINE << endl;
	exit(0);
    }

    int offLine = 0;
   
    bool mode=false;
    bool hardwareCal=false;

    /***/

    try{
  
	// ----------------------------------------------------------------------
	// DPS related environment variables
	if( mode = getenv("DPSQUICK") != NULL){
	    unsetenv("DPSSTANDARD");
	    unsetenv("DPSEXHAUSTIVE");
	    Control.m_TestDetail= CSC::Diag::QUICK;
	    m_dlog->DLogTestMessage(0, "Setting DPS to Quick Diagnostics" );
	}
      
	if( mode = getenv("DPSSTANDARD") != NULL){
	    unsetenv("DPSQUICK");
	    unsetenv("DPSEXHAUSTIVE");
	    Control.m_TestDetail= CSC::Diag::STANDARD;
	    m_dlog->DLogTestMessage(0, "Setting DPS to STANDARD Diagnostics" );
	}
      
	if( mode = getenv("DPSEXHAUSTIVE") != NULL){
	    unsetenv("DPSQUICK");
	    unsetenv("DPSSTANDARD");
	    Control.m_TestDetail= CSC::Diag::EXHAUSTIVE;
	    m_dlog->DLogTestMessage(0, "Setting DPS to Exhaustive Diagnostics" );
	}
      
	if( mode = getenv("HARD") != NULL){
	    hardwareCal = true;
	}
      
	// ----------------------------------------------------------------------
	CSCTHConfigMap *pTHConfig            = CSCTHConfigMap::getInstance();
	csc::teOnlineMode thOnLineMode       = pTHConfig->get_THConfigMode();
	if( thOnLineMode != csc::keOnline ){
      
	    offLine = 1;
	    //OfflineInstrumentList.push_back(*pInstrumentInfoDcCard);
	    m_dlog->DLogTestMessage(0, "          **********************************************************************");
	    m_dlog->DLogTestMessage(0, "          *                 NO HARDWARE DETECTED!!!!!                          *");
	    m_dlog->DLogTestMessage(0, "          *                 NO HARDWARE DETECTED!!!!!                          *");
	    m_dlog->DLogTestMessage(0, "          *            Diags will run DP96 slot 0 offline only!!!!    *");
	    m_dlog->DLogTestMessage(0, "          **********************************************************************");
   
	} else { // end of offline if
	    m_dlog->DLogTestMessage(0, "************ Load Boards should NOT be installed to run Diags ************");
	}
   
	if ( ( 3 == argc ) && ('d' == *argv[1]) && 'h' == (*argv[2]) ) {
	    //	    CSCDiagDisplayUtil::display96Help();
	    return 0;
	}
	if ( ( 3 == argc ) && ('p' == *argv[1]) && 'h' == (*argv[2]) ) {
	    // CSCDiagDisplayUtil::displayDPSHelp();
	    return 0;
	}
                        
	if( ( 2 == argc ) && ('h' == *argv[1]) )
	    {
		string str3;
		m_dlog->DLogTestMessage(0, "\t  For DPIN96 help,  please enter 1. " );
		m_dlog->DLogTestMessage(0, "\t  For DPS16 help,  please enter 2. " );
		getline(cin, str3);
		int choice =  atoi(str3.c_str());

		if (choice == 1) {
		    ; //		    CSCDiagDisplayUtil::display96Help();
		}
		else if (choice == 2) {
		    ; // CSCDiagDisplayUtil::displayDPSHelp();
		}
		else{
		    m_dlog->DLogTestMessage(0, "INVALID choice. Please enter again " );
		}
		return 0;
	    }
   
	for ( size_t i = 0; i < pTHConfig->get_m_configMapSize( ) ; i++ )  {

	    const CSCTHConfigMap::SlotConfigMap& entry = pTHConfig->getConfigMapEntry( i ) ;

	    int slotNum = entry.get_m_slot( );
	    csc::teInstrumentType instrument_type = entry.get_m_instrumentType ( );

	    if( instrument_type == csc::keInstrumentType_DIBU ){

		if ( 3 == argc && ( 'd' == *argv[1] ) && ( 'm' == *argv[2] )  ) {
		    CSCDibuManufactureSuppt ManSuppt(slotNum);
		    ManSuppt.runTest ( );
		}

		if ( 3 == argc && ( 'd' == *argv[1] ) && ( 'v' == *argv[2] )  ) {
		    CSCDibuDiagVerify dibuVerify(slotNum, 0);
		    if ( CSC::Diag::keCalDiagFail == dibuVerify.runTest ( ) ) {
			diagStatus = CSC::Diag::keCalDiagFail;
		    }
		}
	    }

	    if( instrument_type == csc::keInstrumentType_DPS16 ) {
   
		const static std::string config("DUMMY");

		CSCDpsDiagReadFPGA readFirmware(config, slotNum);
		readFirmware.runTest();
   
             
		if ( ( 3 == argc && ('p' == *argv[1]) && strcmp ( argv[2], "initCal" ) == 0 ) ) {
		    CSCDps16CalContainer calContainer(slotNum);
		    calContainer.initCal ( );
		}

		if( (4 == argc && ('p' == *argv[1]) && 'c' == (*argv[2]) && 'n' == (*argv[3]) ) ||
		    (3 == argc && ('p' == *argv[1]) && ( strcmp("calNist",argv[2] ) == 0 ) ) ) {
		    CSCDpsCalNIST NISTCal(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass == NISTCal.runTest() ) {
			NISTCal.loadCalValToEEPROM(slotNum);
		    } else {
			diagStatus = CSC::Diag::keCalDiagFail;
		    }
		}
   
		if( 4 == argc && ('p' == *argv[1]) && 'c' == (*argv[2]) && 'a' == (*argv[3]) ){
		    CSCDpsCalADC ADCCal(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass == ADCCal.runTest() ) {
			ADCCal.loadCalValToEEPROM(slotNum);
		    } else {
			diagStatus = CSC::Diag::keCalDiagFail;
		    }
		}
   
		if( 4 == argc && ('p' == *argv[1]) && ('a' == (*argv[2])) && ('1' == (*argv[3])) )
		    {
			CSCDpsDiagVerifyADC ADCTest(config, slotNum);
			if ( CSC::Diag::keCalDiagPass != ADCTest.runTest() )
			    diagStatus = CSC::Diag::keCalDiagFail;
		    }
   
		if( 4 == argc && ('p' == *argv[1]) && 'c' == (*argv[2]) && 'x' == (*argv[3]) ) {
		    CSCDpsCalDac DACCal(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass == DACCal.runTest() ) {
			DACCal.loadCalValToEEPROM(slotNum);
		    } else {
			diagStatus = CSC::Diag::keCalDiagFail;
		    }
		}
   
		if( 4 == argc && ('p' == *argv[1]) && 'f' == (*argv[2]) && '1' == (*argv[3]) ) {
		    CSCDpsDiagForceVoltage voltageTest(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != voltageTest.runTest() )
			diagStatus = CSC::Diag::keCalDiagFail;
		}
   
		if( 4 == argc && ('p' == *argv[1]) && 'c' == (*argv[2]) && 'i' == (*argv[3]) ){
		    CSCDpsCalIMeasure ICal(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass == ICal.runTest() ) {
			ICal.loadCalValToEEPROM( slotNum);
		    } else {
			diagStatus = CSC::Diag::keCalDiagFail;
		    }
		}
	     
		if( (4 == argc) && ('p' == *argv[1]) && ('i' == (*argv[2])) && ('m' == *argv[3]) ) {
		    CSCDpsDiagCurrentMeasure iMeasureTest(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != iMeasureTest.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if( 4 == argc && ('p' == *argv[1]) && 'c' == (*argv[2]) && ('c' == (*argv[3]) 
									    || 'l' == (*argv[3]) ) ){
		    CSCDpsCalILimit ilimitCal(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass == ilimitCal.runTest() ) {
			ilimitCal.loadCalValToEEPROM(slotNum);
		    } else {
			diagStatus = CSC::Diag::keCalDiagFail;
		    }
		}

		if( 4 == argc && ('p' == *argv[1]) && 'i' == (*argv[2]) && 'l' == (*argv[3]) ){
		    CSCDpsDiagCurrentLimit iLimitTest(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != iLimitTest.runTest() )
			diagStatus = CSC::Diag::keCalDiagFail;
		}
   
		if( (4 == argc) && ('p' == *argv[1]) && ('d' == (*argv[2])) && ('m' == *argv[3]) ) {
		    CSCDpsDiagCalDacMonotocity CalDacMonotonic(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != CalDacMonotonic.runTest() )
			diagStatus = CSC::Diag::keCalDiagFail;
		}
                                                                                                        
		if( (4 == argc) && ('p' == *argv[1]) && ('i' == (*argv[2])) && ('o' == *argv[3]) ) {
		    CSCDpsDiagCurrentMeasure iMeasureTest(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != iMeasureTest.runOpenTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}
   
		if( (3 == argc) && ('p' == *argv[1]) && ( strcmp("digitize", argv[2]) == 0 ) )
		    {
			CSCDpsDiagCurrentMeasure iMeasureTest(config, slotNum);
			if ( CSC::Diag::keCalDiagPass != iMeasureTest.digitize() )
			    diagStatus = CSC::Diag::keCalDiagFail;
		    }
   
		if( (3 == argc) && ('p' == *argv[1]) && ( strcmp("iddq", argv[2]) == 0 ) )
		    {
			CSCDpsDiagIddq iddqTest( config, slotNum);
			if ( CSC::Diag::keCalDiagPass != iddqTest.runTest() ) 
			    diagStatus = CSC::Diag::keCalDiagFail;
		    }
   
		if( 4 == argc && ('p' == *argv[1]) && 'g' == (*argv[2]) && 'm' == (*argv[3]) ){
		    CSCDpsDiagGangMode_4A t1_4A(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != t1_4A.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;

		    CSCDpsDiagGangMode_8A t2_8A(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != t2_8A.runTest() )
			diagStatus = CSC::Diag::keCalDiagFail;
	
		    CSCDpsDiagGangMode_16A t3_16A(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != t3_16A.runTest() )
			diagStatus = CSC::Diag::keCalDiagFail;
		}
   
		if ( ( 3 == argc && ('p' == *argv[1]) && strcmp ( argv[2], "siteCtrl" ) == 0 ) ) {
		    CSCDpsDiagSiteCtrl siteCtrl( config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != siteCtrl.runTest ( ) )
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( ( 3 == argc && ('p' == *argv[1]) && strcmp ( argv[2], "memTest" ) == 0 ) ) {
		    CSCDpsDiagMemTest memTest( config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != memTest.runTest ( ) )
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( ( 3 == argc && ('p' == *argv[1]) && strcmp ( argv[2], "seqTest" ) == 0 ) ) {
		    CSCDpsSeqTest seqTest( config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != seqTest.runTest ( ) )
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if  ( 4 == argc && ('p' == *argv[1]) && 'r' == (*argv[2]) && 'e' == (*argv[3] ) ) {
		    CSCDps16CalContainer calContainer( slotNum);
		    bool printPerDps = true;
		    calContainer.printCal ( std::cout, printPerDps );
		}

		if ( 3 == argc && ('p' == *argv[1]) && ( strcmp ( argv[2], "dumpState" ) == 0 )) {
		    CSCDpsDiagSetGet stateDumper( config, slotNum, 0 );
		    stateDumper.runTest (  );
		}

		if ( 3 == argc && ('p' == *argv[1]) && ( strcmp ( argv[2], "printCal" ) == 0 
							 || strcmp ( argv[2], "readCal" ) == 0 ) ) {
		    CSCDpsDiagPrintCal printCal( config, slotNum, 0 );
		    printCal.runTest (  );
		}

		if ( 3 == argc && ('p' == *argv[1]) && ( strcmp( "printParam", argv[ 2 ] ) == 0 ) ) { 
		    CSC::Diag::CSCDps16DiagTestParams diagTestParams ( 0 );
		    diagTestParams.displayParams ( );
		}

		if ( 2 == argc && ( 'm' == *argv[1] ) ) {
		    CSCDpsManufactureSuppt ManSuppt(config, slotNum);
		    ManSuppt.runTest ( );
		}

		if ( 3 == argc && 'p' == *argv[1] && (strcmp ( argv[2], "char" ) == 0 ) ) {
		    CSCDpsCharacterise characterise(config, slotNum);
		    characterise.runTest ( );
		}

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "out" ) == 0 ) ) {
		    CSCDpsCpContinuityDiags CpContinuity(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != CpContinuity.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		} 

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "iddq" ) == 0 ) ) {
		    CSCDpsCpIddqDiags CpIddq(config, slotNum);    
		    if ( CSC::Diag::keCalDiagPass != CpIddq.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
                       
		} 

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "2a" ) == 0 ) ) {
		    CSCDpsCp2ADiags Cp2A(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != Cp2A.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "16alooplo" ) == 0 ) ) {
		    CSCDpsCp2ADiagsLoop Cp2AL(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != Cp2AL.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "16aloophi" ) == 0 ) ) {
		    CSCDpsCp2ADiagsLoopHi Cp2ALH(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != Cp2ALH.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "4a" ) == 0 ) ) {
		    CSCDpsCpDiagGangMode_4A Cp4A(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != Cp4A.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "8a" ) == 0 ) ) {
		    CSCDpsCpDiagGangMode_8A Cp8A(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != Cp8A.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "16a" ) == 0 ) ) {
		    CSCDpsCpDiagGangMode_16A Cp16A(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != Cp16A.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

 
		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "32aloop" ) == 0 ) ) {
		    CSCDpsCp32ADiagsLoop Cp32AL(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != Cp32AL.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "32afull" ) == 0 ) ) {
		    CSCDpsCp32ADiagsLoop Cp32AL (config, slotNum);
		    setenv("32a_max", "1", 1);
		    if ( CSC::Diag::keCalDiagPass != Cp32AL.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}

		if ( 3 == argc && (strcmp ( argv[1], "cp") == 0) && (strcmp ( argv[2], "tr" ) == 0 ) ) {
		    CSCDpsCpDiagTr CpTr(config, slotNum);
		    if ( CSC::Diag::keCalDiagPass != CpTr.runTest() ) 
			diagStatus = CSC::Diag::keCalDiagFail;
		}


	    } //end of dps
   
	}   // for instrument list
   
	if( diagStatus != CSC::Diag::keCalDiagPass ) {
      
	    m_dlog->DLogTestMessage(0, " TOTAL DIAG SUMMARY..........................................................................*FAIL*");
	}else{
	    m_dlog->DLogTestMessage(0, " TOTAL DIAG SUMMARY...........................................................................PASS");
	}
	if(offLine){
	    m_dlog->DLogTestMessage(0, "          **********************************************************************");
	    m_dlog->DLogTestMessage(0, "          ***                    End of OFFLINE DP96 Diags                   ***");
	    m_dlog->DLogTestMessage(0, "          **********************************************************************");
	}

    }//try


    catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    }
    catch (exception  &e)  {
	cerr << e.what() << endl;
    }

    return(0); //always return 0 for UNIT TEST
}
