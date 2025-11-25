//*****************************************************************************
//
// Revision Information
//
// $Revision: 3 $
// $Date: 3/28/04 4:33p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CPmuForceMeasureVoltage.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:    1.0
//
// Date:       Mar, 19, 2004
//
// Author:        KLadwig
//
// Description:   This module contains the basic Planet ATE PMU functional diags.
//                Each PMU is checked for it ability to FORCE VOLTAGE, MEASURE 
//                VOLTAGE.
//                                        
//             
//_____________________________________________________________________________
//
//
#define	DLOG_ENABLE		1		// OSI conversion 

#include <iostream>
#include <cstring>
#include <stdlib.h>
#include <iomanip>
#include <string>
#include <unistd.h>

#include "CPmuForceMeasureVoltageDiag.h"
#include "CDCCalCommon.h"

#include "CDP96DiagUtil.h"
#include "PhxUtils.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif

#if (DLOG_ENABLE)

#include "TestIDRegistry_chk.h"	// Discuss with Lew
#else  // DLOG_ENABLE

// OSI conversion begin
//#include "DMDUnitConvert.h"
//#include "TestIDRegistry_chk.h"
//#include "DMDTesterApi.h"
//#include "DMDSetDcvDlog.h"
//extern DMDTesterApi *	tester;
// OSI conversion end

#endif // DLOG_ENABLE

using namespace std;
using namespace dpin96;
using namespace csc;
using namespace pate;

const unsigned int NUM_SAMPLES = 10;

#define CR100296_LOOSE_LIMIT    1


//##ModelId=405B46360102
void CSCPmuForceMeasureVoltageDiag::registerTest()
{
   /*
   setTestTarget(wxT("Dpin96"));
    setCategory(wxT("Default"));
    setTestType(cdmSpeTest::TestTypeDiagnostic);
    setTestName(wxT("PMU_Force_Measure_Voltages_Diag")); 
    setSerialNumber(wxT("100100"));
    setDescription(wxT("This_is_a_Description_of_the_PMU_Force_Measure_Voltages_Diag"));
    setReleaseStatus(cdmSpeTest::StatusRelease);
    setRevNumber(wxT("-001"));
    */
}


 //CONSTRUCTOR
CSCPmuForceMeasureVoltageDiag::CSCPmuForceMeasureVoltageDiag(unsigned int slot, CTaskBase *ptrDCInterface)
    : m_diagDisplayUtil ( 0 )
{
   string  str = " "; 
   p_slot   = slot;
   m_DCInterface = ptrDCInterface;
   //*  
   p_MsgIf = CSCMessageDriverInterface::getInstance();  
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();

   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp ( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
       m_dlog->DLogTestMessage(1,  "\n Invalid Part Number or FPGA Revision\n");
   }
   m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( ptrDCInterface ); 
   
}


//DESTRUCTOR
//##ModelId=405B463600F8
CSCPmuForceMeasureVoltageDiag::~CSCPmuForceMeasureVoltageDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }
     
   delete m_diagDisplayUtil;
}



////////////////////////////////////////////////////////////////////////////////
// 
// CSCPmuForceMeasureVoltageDiag::runTest()
//
// Description: This diaglet will verify the SDC PPMU can FORCE VOLTAGE,
//              and MEASURE VOLTAGE.
// 
//          
//
// Arguments:
//    INPUT:   
//
//    OUTPUT:
//
//
// Return Value; 
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////

//##ModelId=405B4636010C
int CSCPmuForceMeasureVoltageDiag::runTest()
{

  csc::UINT32 num_ch = DP96_MAX_PINS;
     //check channels

   // OSI conversion begin
   int		ID_step_increment;

//#  if (DLOG_ENABLE)
   //m_dlog->useRegistry(localRegistry);
//#  else  // DLOG_ENABLE
   // Register the localRegistry array here and ...
   // This function requires libexec and shared memeory access. The SMC environments 
   // is not able to support that, so this function call is commented out. When we
   // have new DcvCriteria library, we must uncommented out this line.
   // Since the localRegistry is not registered, the base ID of the datalog always
   // starts from 0.
   //
   //m_dlog->useRegistry(localRegistry);
//#  endif // DLOG_ENABLE

   // Always register the localRegistry and set the test title at the beginning
   // of the test.
   //m_dlog->DLogTestTitle("PMU FV-MV Test"); 
   // OSI conversion end

   if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;
            
      // OSI conversion
      m_dlog->DLogFailMessage(p_slot, 0, 0, "PMU FV/MV Test", msg.c_str());

      return keTR_FAILED;
   }

   int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
   int      brdResult = keTR_PASSED; //set for initial PASS
   bool     continue_flag = true; // flag to stop test
   double   incSize;
   double   firstVoltage = 0;
   double   lastVoltage  = 0;
   double   voltage;
   double   measValue  = 0;
   double   expectData = 0;
//   double   highGB    = DP96_GUARD_BAND_HIGH ; //tempory!!!!!!!!!!!!!!!!!!!!!!!
//   double   lowGB     = DP96_GUARD_BAND_LOW ;  //get real GB values from DIAG CONTROLLER settings
   double   nocaloffsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET;   //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   //int      fail_cntr  = 0;
   int      forceVoltage = 7;
   CSC::Diag::teUseCalValues calValues = CSC::Diag::keUseCalNo;//default
   string   regName;
   STI_UNITS   unit = U_V;
   string   testLevel;
   string   buf3;
   int      fVRngArr[2] = { PATE_FV_VR1, PATE_FV_VR2 };
   string   VRngDisp[2] = { " VR1", " VR2" };
   double   vRngArr[2][2] =    {{  6.5, -1.0 },      //VR1 min-max
                                {  13.0, -2.0 } };    //VR2 min-max, can't check to 14v
   double   pmuVRngArr[2] = { 8.0, 16.0 };                 
   //   double   Vmid = 0.0;
   //   CSCSDPIN96Nvm  *nvm = p_srv->getNvm();
   //   double   vmeas_cal =  0.0;
   double   offsetAdj = nocaloffsetAdj;//default
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;
   CSCDPIN96PlanetATE  diagPate;

   /***/ 

   //setup broadcast items

   //**** set test detail here -STANDARD,EXHAUSTIVE,QUICK *******/
   
 // testLevel =  getStringVaue("TestLevel");
//   testLevel = "Quick";
//   testLevel = "Standard";
   testLevel = "Standard";


   if(testLevel == "Quick"){
      incSize = 2.0;
      // OSI conversion
	  ID_step_increment = 20;
   }

   if(testLevel == "Standard"){
      incSize = 1.0;
      // OSI conversion
	  ID_step_increment = 10;
   }
   
   if(testLevel == "Exhaustive"){
      incSize = 0.100;
      // OSI conversion
	  ID_step_increment = 1;
   }

        //ALL card objects must have DISABLE START 
   
   
   //*** RESET HARDWARE

    p_srv->init( m_boardOffset );
    p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
    CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
    p_srv->cd_setAdcParams(10,  // # samples
        20,        // inter-sample delay (usec)
        20);       // pre-sampling delay (usec)
   
#if 0
    //removed check for calibrated values until the spec is defined as per Jim Atkinson -mk 
    ////////////////////////////////////////////////////////////////////////////////////////
    ////// Determine if CalDiag or NO_CalDiag  should be run
    ////// The default is to run-with-cal values  (gaurdband = 100%)
    ///////////////////////////////////////////////////////////////////////////////////////

    if( p_srv->getNvm()->isDefaultValues()==TRUE){ //NOT-calibrated

       cout<<" ** This board is not DC calibrated. ** "<<endl;
       cout<<" ****** Using DEFAULT  NO-Cal Values. ***** "<<endl;
       cout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;   
       offsetAdj = nocaloffsetAdj;
       calValues = CSC::Diag::keUseCalNo;

   }else{

       cout<<" Using DC Calibrated Values. "<<endl;
   }
#endif

    // Need to test with hardware
/*    CSCInstrumentManager *pIManager = CSCInstrumentManager::getIMInstance();
    pIManager->initIM();
    pIManager->initInstruments();
    pIManager->initCleanup();
   
      

    if( p_srv->init( 0 )== false ){
       cout << "error init() " << endl;
    }
//    CSCDP96DiagUtil::resetFiFo( p_srv );
    
*/   

/*#   if (DLOG_ENABLE)
	// First parameter 0 means Display only when datalog all is enabled.
	m_dlog->DLogTestMessage(0, " +++ The PMU Force Voltage diag walks a programmed voltage from the PMU");
	m_dlog->DLogTestMessage(0, " +++ (per channel) and ADC measures each voltage via PMU bus and then the Monitor bus.\n");
#	else	// DLOG_ENABLE
    if( getenv("VERBOSE") != 0){
       cout<<endl<<" +++ The PMU Force Voltage diag walks a programmed voltage from the PMU"<<endl
           <<" +++ (per channel) and ADC measures each voltage via PMU bus and then the Monitor bus."<<endl
           <<" "<<endl<<endl;
    }
#   endif // end DLOG_ENABLE*/

    //if (n != 0) {
    //   cerr << "Error at system() " << endl;
    //}
    //0x180 -  
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                 PATE_PPMU_FORCE_VOLTAGE |   //0x2
                                 PATE_PPMU_MEAS_VOLTAGE  |   //0x8
                                 PATE_PPMU_CLAMP_DISABLE |   //0x800
                                 PATE_PPMU_DISABLE       |   //0x2000
                                 PATE_SEL_MV0            |   //0x200
                                 PATE_LOOP_SENSE );          //0x30

   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10.0E-06); /////////////////////////////////
   //0xC000188 - wrt 0x80 select DAC inputs ALL PINS
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S, PPMU_SEL_EXT_DAC );
 
                                
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10.0E-06);//////////////////////////////////

   //0x800054 - connect  load resistor                         
   CSCDP96DiagUtil::dp96ConnectLoadResToCalBus( CAL_BUS_FORCE_TO_4K, p_srv );
   //for pin# loop
   continue_flag = true;//reset flag
   //fail_cntr = 0; //reset
   
   //*** for(pin- first to last pin) must walk 1 thru pin group0
   //for( csc::UINT32 testPin = 0; testPin < DP96_MAX_PINS && continue_flag;testPin++){
//   int selChnls = m_DCInterface->GetNumberOfSelectedChannels();
//   int ch;
   //bool ch_pass;
   
   int iPinCounter = -1;

   //m_DCInterface->SetProgressText("Procesing channels:");
   //m_DCInterface->SetProgressState(0.0);

   // OSI conversion begin
   const int	ID_start     	 = 10;
   const int	ID_grp_increment = 60;
   // OSI conversion end

//   FOR_EACH_SEL_CH{
   BEGIN_FOR_EACH_DPIN96_CHAN
   {

   	  // OSI conversion begin
      int	voltage_index;
      int	current_ID = ID_start;
      // OSI conversion end

      iPinCounter++;

     if(!continue_flag)
       break;

     //ch_pass = true;
     csc::UINT32 testPin = CURRENT_DPIN96_CHAN; //ch;               
     
     csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);

      // Disable the driver   BJW, 2006-JUN-22
      p_srv->loadPateDataByPin( testPin, A_PE_DRV_CNTL, PATE_DR_MODE_0_0);
      p_srv->loadPateDataByPin( testPin, A_PE_CPU_FORCE, PATE_CPU_EN_0_DISABLE);

      // close PMU cal bus/monitor relays- each relay connects 16 channels
      CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );

      int pmuEn = 0; //set flag disable - (HIGH IMPEADENCE TEST)
                                     
      //0xC000108 - CLOSE SV relay
      CSCDP96DiagUtil::dp96CloseCpuSvRelay( testPin, p_srv );

      //0xC000188 - wrt 0x3 connect pin(x) to external force (relay) bus ->(grpNum)
       CSCDP96DiagUtil::dp96PPmuSetExtForce(  testPin,  PPMU_EN_EXT_FORCE_ENABLE, p_srv );

       //0xC000184 - set current range (32ma)
       p_srv->loadPateDataByPin( testPin,A_PE_PPMU_IR, 0x180 ); /*PPMU_CURRENT_RANGE_7*/                                  

        //connect pin(x) to monitor bus
       CSCDP96DiagUtil::connectMeasVtoMonitor( testPin, p_srv );

      //for voltage range loop
      //JUST SET FOR RANGE 1 FOR NOW!!!!
      //for( int vrange = 1; vrange < MAX_PPMU_VRANGE && continue_flag;

       //13V range cannot be measured yet because ADC only reads 8V max                                                            vrange++){ }
 //     for( int vrange = 0; vrange < 2 && continue_flag; vrange++){ }
        for( int vrange = 0; vrange < 1 && continue_flag; vrange++){
                                                                   

         //set PPMU FV range   CHANGE TO PER PIN!!!!
         p_srv->loadPateDataByBrdAll( A_PE_PPMU_VR,
                                      fVRngArr[vrange] );
         
         buf3 = VRngDisp[vrange];
         firstVoltage = vRngArr[vrange][0];
         lastVoltage = vRngArr[vrange][1];

		// OSI conversion
		voltage_index = 0;

         //**VOLTAGE FORCE********************************
         //for voltage loop
         for( voltage = firstVoltage; voltage >= lastVoltage && continue_flag;
                                                            voltage-=incSize){

			// OSI conversion
			voltage_index++;

            //close ADC input to calF  --need to reconnect after monitor                                          ,
            //connect cal bus
//            p_srv->writeDPIN96Reg( Page_IC_0,
//                                   A_ANS_ADC_IN_RLY_CNTL,
//                                   CAL_FH_TO_ADCIN );
            //switch ADC input to CAL BUS
#if 1
            CSCDP96DiagUtil::dp96SetAdcMuxSelect( CAL_FH_TO_ADCIN, p_srv );
#else
            CSCDP96DiagUtil::dp96SetAdcMuxSelect( CAL_SH_TO_ADCIN, p_srv );
#endif
            //set PMU Fvoltage (fixed)
            CSCDP96DiagUtil::dp96SetDAC( forceVoltage,
                                         pinGroup,
                                         voltage,
                                         pmuVRngArr[vrange],
                                         p_srv );


             //CHECK PMU DISABLE HERE - run only once per channel
            if( pmuEn == 0){
               expectData = 0;
               regName = buf3 + "Off";
         
               //first disable pin
               p_srv->loadPateDataByPin( testPin, 
                                         A_PE_PPMU_CFG,
                                         PATE_PPMU_DISABLE );
#if 0
	       //removed check for calibrated values until the spec is defined as per Jim Atkinson -mk 
	       if( p_srv->getNvm()->isDefaultValues() == FALSE ){// calibrated values
		 offsetAdj = nocaloffsetAdj;
		 calValues = CSC::Diag::keUseCalNo;  //dont use cal values for OFF
	       }
#endif
#if 0
               p_srv->startADCConversion();
               PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10.0E-06);
               //returns a voltage value 
               p_srv->getADCMeasResult( measValue );
#else
            measValue = p_srv->cd_adcMeasVolt(NUM_SAMPLES);
#endif

               //*** compare result/Display
            result = m_diagDisplayUtil->compareDcData2( current_ID,
							DiagSupportLib::GetSlotNumber(),
							testPin,
							regName,
							unit,
							expectData,
							measValue,
							guardBandHigh,
							guardBandLow,
							offsetAdj,
							rngError,
							calValues ); 
                           
            int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result) 
							? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // Repeat last measurement ("Repeat" on "Pause on pass/fail" 
                // or "Loop on pass/fail")
                voltage+=incSize;
#				if (DLOG_ENABLE)
                m_dlog->DLogTestMessage(0, "Repeating the measurement\n");
#				else   // DLOG_ENABLE
                m_dlog->DLogTestMessage(1, "Repeating the measurement\n");
#				endif   // end DLOG_ENABLE

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
               string str = m_DCInterface->GetName();
               str += " Interrupted by User\n";
               m_dlog->DLogTestMessage(1,  str.c_str());

                // Put the tester in a safe state and...
               brdResult = keTR_FAILED;
               p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                            PATE_PPMU_DISABLE );
               p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                                            PATE_MONITOR_OE_DISABLE );
                                          
               CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );

               //RESET
               CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

               return keTR_ABORTED;
            }
            //update fail info
               if(CSC::Diag::keCalDiagFail == result)  
               {
                  //keep track of fails
                  brdResult = keTR_FAILED; //set summery FAIL
                  //ch_pass = false;

               }
            } //if hardware

            pmuEn = 1;  //set flag
            //0xC000180 - ENABLE PMU
            p_srv->loadPateDataByPin(testPin, 
                                  A_PE_PPMU_CFG,
                                  PATE_PPMU_ENABLE );
            // The PATE data sheet says there is a long settling time
            // when enabling the PMU force.
            PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 20.0E-06);

            expectData = voltage;

            regName = buf3 + " VF";
#if 0
	    //removed check for calibrated values until the spec is defined as per Jim Atkinson -mk 
           if( p_srv->getNvm()->isDefaultValues() == FALSE ){// calibrated values
	     p_srv->applyLevelCal( Level_V_VForce );
	     offsetAdj = nocaloffsetAdj;
             calValues = CSC::Diag::keUseCalNo;  //dont use cal values for FV
	   }
#endif
            //make measurement
            //*** ADCMeas    
#if 0
            p_srv->startADCConversion();
            PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10.0E-06);
            p_srv->getADCMeasResult( measValue );
#else
            measValue = p_srv->cd_adcMeasVolt(NUM_SAMPLES);
#endif
                                                       
            //returns a voltage value                 
               //*** compare result/Display

            result = m_diagDisplayUtil->compareDcData2( current_ID + voltage_index * ID_step_increment,
							DiagSupportLib::GetSlotNumber(),
							testPin,
							regName,
							unit,
							expectData,
							measValue,
							guardBandHigh,
							guardBandLow,
							offsetAdj,
							rngError,
							calValues );                                                        

            int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result) 
							? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // Repeat last measurement ("Repeat" on "Pause on pass/fail" 
                // or "Loop on pass/fail")
                voltage+=incSize;
#  	  			if (DLOG_ENABLE)
                m_dlog->DLogTestMessage(0, "Repeating the measurement\n");
#  	  			else	// DLOG_ENABLE
                m_dlog->DLogTestMessage(1, "Repeating the measurement\n");
#  	  			endif  // end DLOG_ENABLE

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
               string str = m_DCInterface->GetName();
               str += " Interrupted by User\n";
#  	  		   if (DLOG_ENABLE)
               m_dlog->DLogTestMessage(0, "%s", str.c_str());
#  	  		   else	// DLOG_ENABLE
               m_dlog->DLogTestMessage(1,  str.c_str());
#  	  		   endif  // end DLOG_ENABLE

                // Put the tester in a safe state and...
               brdResult = keTR_FAILED;
               p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                            PATE_PPMU_DISABLE );
               p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                                            PATE_MONITOR_OE_DISABLE );
                                          
               CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );

               //RESET
               CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

               return keTR_ABORTED;
            }
            if(CSC::Diag::keCalDiagFail == result)  
            {
               //keep track of fails
                if(0)
               //if(CSCDiagController::check_fail_limit(++fail_cntr) == FAIL_LIMIT_REACHED)
               {
                  continue_flag = false;//set flag to discontinue
                  m_dlog->DLogTestMessage(0, "  MAX FAIL LIMIT REACHED!");
               }

               brdResult = keTR_FAILED;
               //ch_pass = false;
               
               //*** check pause action
               ////////////////////////////////////////////////////////////////////
               
           }
            //****** SWiTCH ADC MUX and DO VOLTAGE MEASURE *****//
            //*****************VOLTAGE MEASURE********************************
            //****************************************************************
            regName = buf3 + " VM";

            // The expect data for Measure Voltage is the actual measured
            // value from the Force Voltage (previous step).
            //expectData = measValue;

            //switch ADC input to MONITOR BUS
            CSCDP96DiagUtil::dp96SetAdcMuxSelect( MONITOR_TO_ADCIN, p_srv );
            //*** ADCMeas
#if 0
            p_srv->startADCConversion();
            PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 10.0E-06);
            p_srv->getADCMeasResult( measValue );
#else
            measValue = p_srv->cd_adcMeasVolt(NUM_SAMPLES);
#endif
#if 0
	    //removed check for calibrated values until the spec is defined as per Jim Atkinson -mk 
           if( p_srv->getNvm()->isDefaultValues() == FALSE ){// calibrated values
		   vmeas_cal = ( ( measValue - Vmid ) * nvm->getPpmuMVGainCor( testPin ) +
              		         nvm->getPpmuMVOffsetCor( testPin ) + Vmid );
                   measValue = vmeas_cal;
#                  if (CR100296_LOOSE_LIMIT)
		   offsetAdj = 30e-3;
#                  else
		   offsetAdj = 20e-3;
#                  endif
		   calValues = CSC::Diag::keUseCalYes;  //use cal values
	   }
#endif                                                      
            //returns a voltage value                 
               //*** compare result/Display
            result = m_diagDisplayUtil->compareDcData2( current_ID + 25 + voltage_index * ID_step_increment,
							DiagSupportLib::GetSlotNumber(),
							testPin,
							regName,
							unit,
							expectData,
							measValue,
							guardBandHigh,
							guardBandLow,
							offsetAdj,
							rngError,
							calValues ); 

            // Indicate progress
            //m_DCInterface->SetProgressState(100 * iPinCounter / (double)NMB_OF_SELECTED_DPIN96_CHNLS);

            ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result )
						    ? keTR_PASSED : keTR_FAILED);
            if (ret == keCMD_REPEAT_MEASUREMENT) {
                // Repeat last measurement ("Repeat" on "Pause on pass/fail" 
                // or "Loop on pass/fail")
                voltage+=incSize;
#				if (DLOG_ENABLE)
                m_dlog->DLogTestMessage(0, "Repeating the measurement\n");
#				else 	//  DLOG_ENABLE
                m_dlog->DLogTestMessage(1, "Repeating the measurement\n");
#				endif 	// end DLOG_ENABLE

                continue;
            }
            else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
               string str = m_DCInterface->GetName();
               str += " Interrupted by User\n";
               m_dlog->DLogTestMessage(1,  str.c_str());

                // Put the tester in a safe state and...
               brdResult = keTR_FAILED;
               p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                            PATE_PPMU_DISABLE );
               p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                                            PATE_MONITOR_OE_DISABLE );
                                          
               CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );

               //RESET
               CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

               return keTR_ABORTED;
            }
                  //update fail info
            if(CSC::Diag::keCalDiagFail == result)  
            {
                  //keep track of fails
               if(0)
               //if(CSCDiagController::check_fail_limit(++fail_cntr) == FAIL_LIMIT_REACHED)
               {
                  continue_flag = false;//set flag to discontinue
                  m_dlog->DLogTestMessage(0, "  MAX FAIL LIMIT REACHED!");
               }
               brdResult = keTR_FAILED;
               //ch_pass = false;

               //*** check pause action
               ////////////////////////////////////////////////////////////////////
               
            }

			// OSI conversion
			current_ID += ID_grp_increment;

         }//for voltage
      }//for PPMU range
      //DISABLE PMU
      p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                   PATE_PPMU_DISABLE );

                                     
      //DISABLE MONITOR
      p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                                   PATE_MONITOR_OE_DISABLE );
                                 
      CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );
      
      //m_DCInterface->SetChannelResult(ch_pass?keTR_PASSED:keTR_FAILED, testPin);

   }//for pin num
   END_FOR_EACH_DPIN96_CHAN
    
      //RESET
      CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   return(brdResult);
}



