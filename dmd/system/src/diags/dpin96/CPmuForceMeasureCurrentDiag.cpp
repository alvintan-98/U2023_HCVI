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
// $Workfile: CSCPmuForceMeasureVoltageDiag.cpp $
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
//                Each PMU is checked for it ability to  FORCE CURRENT,
//                and MEASURE CURRENT.
//
//
//_____________________________________________________________________________
//
//

#include <iostream>
#include <cstring>
#include <stdlib.h>
#include <iomanip>
#include <unistd.h>
#include <cmath>

#include "CDCCalCommon.h"

#include "CPmuForceMeasureCurrentDiag.h"
#include "CDP96DiagUtil.h"
#include "PhxUtils.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace std;
using namespace dpin96;
using namespace pate;

const unsigned int NUM_SAMPLES = 10;


//##ModelId=405B46350346
void CSCPmuForceMeasureCurrentDiag::registerTest()
{
}


 //CONSTRUCTOR
CSCPmuForceMeasureCurrentDiag::CSCPmuForceMeasureCurrentDiag(int slot, CTaskBase *ptrDCInterface)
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
       m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   p_srv->cd_setAdcParams(10,  // # samples
        20,        // inter-sample delay (usec)
        20);       // pre-sampling delay (usec)

   m_diagDisplayUtil = new CSC::Diag::DiagDisplayUtil ( ptrDCInterface );

}


//DESTRUCTOR
//##ModelId=405B4635033C
CSCPmuForceMeasureCurrentDiag::~CSCPmuForceMeasureCurrentDiag()
{

   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

   delete m_diagDisplayUtil;
   m_diagDisplayUtil = 0;
}


////////////////////////////////////////////////////////////////////////////////
//
// CSCPmuForceMeasureCurrentDiag::runTest()
//
// Description: This diaglet will verify the SDC PPMU can FORCE CURRENT,
//              and MEASURE CURRENT.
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


//##ModelId=405B4635035A
int CSCPmuForceMeasureCurrentDiag::runTest()
{
    csc::UINT32 num_ch = DP96_MAX_PINS;
     //check channels
   if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;

      m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  msg.c_str());
      return keTR_FAILED;
   }

   int      result = CSC::Diag::keCalDiagPass; //set for initial PASS
   int      brdResult = keTR_PASSED; //set for initial PASS
   bool     continue_flag = true; // flag to stop test
   double   incSize;
   double   incFactor;
   double   measValue   = 0;
   double   measIValue;
   double   expectData;
   double   offsetAdj[8] = { DP96_PMU_I_LIMIT_RNG0_OFFSET,
                             DP96_PMU_I_LIMIT_RNG1_OFFSET,
                             DP96_PMU_I_LIMIT_RNG2_OFFSET,
                             DP96_PMU_I_LIMIT_RNG3_OFFSET,
                             DP96_PMU_I_LIMIT_RNG4_OFFSET,
                             DP96_PMU_I_LIMIT_RNG5_OFFSET,
                             DP96_PMU_I_LIMIT_RNG6_OFFSET,
                             DP96_PMU_I_LIMIT_RNG7_OFFSET };

  double   rngError[8] = { DP96_PMU_I_LIMIT_RNG0_ACC,     //GAIN
                            DP96_PMU_I_LIMIT_RNG1_ACC,
                            DP96_PMU_I_LIMIT_RNG2_ACC,
                            DP96_PMU_I_LIMIT_RNG3_ACC,
                            DP96_PMU_I_LIMIT_RNG4_ACC,
                            DP96_PMU_I_LIMIT_RNG5_ACC,
                            DP96_PMU_I_LIMIT_RNG6_ACC,
                            DP96_PMU_I_LIMIT_RNG7_ACC };
   //int      fail_cntr = 0;
   int      forceCurrent = 8;
   CSC::Diag::teUseCalValues      calValues = CSC::Diag::keUseCalNo;
   string   regName = "";
   STI_UNITS unit;
   string   buf1 = "";
   char     buf2[20];
   string   buf3 = "";
   string   brdType = "";
   string   btype = "";
   string   testLevel;
   char     slot[5];
   double   maxPosI;
   double   maxNegI;
   //double   mFactor;
   double   fIRngArr[8]   = { PPMU_CURRENT_RANGE_0,
                              PPMU_CURRENT_RANGE_1,
                              PPMU_CURRENT_RANGE_2,
                              PPMU_CURRENT_RANGE_3,
                              PPMU_CURRENT_RANGE_4,
                              PPMU_CURRENT_RANGE_5,
                              PPMU_CURRENT_RANGE_6,
                              PPMU_CURRENT_RANGE_7 };

#if 0
   double   ldValArr[8]   = { 1000000.0,
                              249000.0,
                              62000.0,
                              16000.0,
                              3900.0,
                              1000.0,
                              255.0,
                              64.0 };
#endif

   int      loadResArr[8] = { CAL_BUS_F_TO_1MEG,
                              CAL_BUS_F_TO_256K,
                              CAL_BUS_F_TO_64K,
                              CAL_BUS_F_TO_16K,
                              CAL_BUS_F_TO_4K,
                              CAL_BUS_F_TO_1K,
                              CAL_BUS_F_TO_256,
                              CAL_BUS_F_TO_64 };


   string   IRngDisp[8] = { " IR0",
                            " IR1",
                            " IR2",
                            " IR3",
                            " IR4",
                            " IR5",
                            " IR6",
                            " IR7" };// for display


                                 // MAX pos I      MAX neg I
   double   iRngArr[8][2] =    { {   2.0e-6,   -2.0e-6 },      //IR0 min-max
                                 {   8.0e-6,   -8.0e-6 },      //IR1 min-max
                                 {  32.0e-6,  -32.0e-6 },      //IR2 min-max
                                 { 128.0e-6, -128.0e-6 },      //IR3 min-max
                                 { 512.0e-6, -512.0e-6 },      //IR4 min-max
                                 {   2.0e-3,   -2.0e-3 },      //IR5 min-max
                                 {   8.0e-3,   -8.0e-3 },      //IR6 min-max
                                 {  32.0e-3,  -32.0e-3 } };    //IR7 min-max

                                 //Create multiplication factor for range scaleing
                                 //to convert ADC voltage measuement to current
   int      testIDBase[8] = {0};

#if 0
   double   iRngFactor[8] =    {   1.0e-6,     //IR0
                                   4.0e-6,     //IR1
                                  16.0e-6,     //IR2
                                  64.0e-6,     //IR3
                                 256.0e-6,     //IR4
                                   1.0e-3,     //IR5
                                   4.0e-3,     //IR6
                                  16.0e-3 };   //IR7


    csc::UINT32   iRng[8] =    { PPMU_I_RANGE_0,     //IR0
                                 PPMU_I_RANGE_1,     //IR1
                                 PPMU_I_RANGE_2,     //IR2
                                 PPMU_I_RANGE_3,     //IR3
                                 PPMU_I_RANGE_4,     //IR4
                                 PPMU_I_RANGE_5,     //IR5
                                 PPMU_I_RANGE_6,     //IR6
                                 PPMU_I_RANGE_7 };   //IR7
#endif
    double guardBandHigh = 100.0;
    double guardBandLow  = 100.0;
   //csc:: UINT32 grpNumber = 0;
   CSCDPIN96PlanetATE  diagPate;

   //int id_gap;
   int id_inc = 0;

   /***/

   //setup broadcast items

   //**** set test detail here -STANDARD,EXHAUSTIVE,QUICK *******/
   testLevel = "Quick";


   if(testLevel == "Quick"){
      incFactor = 1.0;
	  //id_gap = 20;
   }

   if(testLevel == "Standard"){
      incFactor = .1;
	  //id_gap = 10;
   }

   if(testLevel == "Exhaustive"){
      incFactor = .01;  // just a multiplier factor
	  //id_gap = 1;
   }


//ALL cards  must  DISABLE START

   //*** RESET HARDWARE
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
   p_srv->init( m_boardOffset );
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );
   p_srv->getpPate()->setGain(dpin96::SIG_SysAll, Level_V_IForce, 0x7fff);
   p_srv->getpPate()->setOffset(dpin96::SIG_SysAll, Level_V_IForce, 0x7fff);
   //removed check for calibrated values until the spec is defined as per Jim Atkinson -mk
#if 0
   ////////////////////////////////////////////////////////////////////////////////////////
   ////// Determine if CalDiag or NO_CalDiag  should be run
   ////// The default is to run-with-cal values  (gaurdband = 100%)
   ///////////////////////////////////////////////////////////////////////////////////////


   if( p_srv->getNvm()->isDefaultValues()==TRUE){ //NOT-calibrated

      cout<<" ** This board is not DC calibrated. ** "<<endl;
      cout<<" ****** Using DEFAULT NO-Cal Values. ***** "<<endl;
      cout<<" ****** Using Expanded NO-Cal Limits.***** "<<endl;


   }else{

      cout<<" Using DC Calibrated Values. "<<endl;
   }
#endif

   /*if( getenv("VERBOSE") != 0){
      sout<<endl<<" +++ The PMU Force Current diag walks a programmed current (per Irange)from the PMU"<<endl
          <<" +++ (per channel) and ADC measures each current via PMU bus and then the Monitor bus."<<endl
          <<" +++ A differnent load resistor is used for each current range."<<endl<<endl;
    m_DCInterface->m_dlog->DLogTestMessage(1,  sout.str().c_str());
   }*/

   //0x180 - set FORCE CURRENT MODE, MEAS CURRENT, disable clamps - all PPMU pins
   CSCDP96DiagUtil::dp96SetPPmuConfig(   SIG_SysAll,
                                         PATE_PPMU_FORCE_CURRENT
                                       | PATE_PPMU_MEAS_CURRENT
                                       | PATE_PPMU_CLAMP_DISABLE
                                       | PATE_LOOP_SENSE,
                                         p_srv );


   //build board information
   sprintf(slot,   "s%-3u", CSCPmuForceMeasureCurrentDiag::p_slot);//32_to_64_porting

   //0x180 pmu config
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                PATE_PPMU_FORCE_CURRENT |   //0x3
                                PATE_PPMU_MEAS_CURRENT  |   //0xC
                                PATE_PPMU_CLAMP_DISABLE |   //0x800
                                PATE_PPMU_ENABLE        |   //0x2000
                                PATE_LOOP_SENSE );          //0x30


   //0xC000188 - wrt 0x80 select DAC inputs ALL PINS
   p_srv->loadPateDataByBrdAll( A_PE_PPMU_EXT_F_S,
                                PPMU_SEL_EXT_DAC );

   //for pin# loop
   continue_flag = true;//reset flag
   //fail_cntr = 0;       //reset
   //*** for(pin- first to last pin) must walk 1 thru pin group0
   //for current range loop
   {
      unsigned int id = 0;
      for(int i = 7; i >= 0; i--){
         testIDBase[i] = id;
         id += (unsigned int)(fabs((iRngArr[i][1]*0.6 - iRngArr[i][0] - 1e-6)/(incFactor * iRngArr[i][0])) * 10.0);
      }
   }
   for( int iRange = 7; iRange >=0 && continue_flag; iRange--){

      //determine increment size according to range
      incSize = incFactor * iRngArr[iRange][0];

      //0x800054 -  connect  load resistor according to iRange
      CSCDP96DiagUtil::dp96ConnectLoadResToCalBus( loadResArr[iRange], p_srv );

      //bool ch_pass;

   int iPinCounter = -1;
   PhxUtils::DmdBus_waitSecDly(DiagSupportLib::GetSlotNumber(), 100.0E-06);

//   FOR_EACH_SEL_CH{
   BEGIN_FOR_EACH_DPIN96_CHAN
   {
        iPinCounter++;

        if(!continue_flag)
          break;

        //ch_pass = true;
        csc::UINT32 testPin = CURRENT_DPIN96_CHAN;  //ch;

        csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);
         p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG, PATE_PPMU_ENABLE );

	 if ( testPin < 10 ){
	    buf1 =  brdType + " 0";
	    sprintf(buf2, "%-2u", testPin );//32_to_64_porting
         }else{
            buf1 =  brdType + " ";
	    sprintf(buf2, "%-2u ", testPin );//32_to_64_porting
         }
         //grpNumber = testPin + 1 << 16;
         continue_flag = true;//reset flag

         // close PMU cal bus/monitor relays- each relay connects 16 channels
         CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );

         //0x108 - 0x1C4 - CLOSE SV relay
         CSCDP96DiagUtil::dp96CloseCpuSvRelay( testPin,  p_srv );

         //0x188 - connect pin(x) to external force (relay) bus ->(grpNum)
         CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_ENABLE, p_srv );

         //connect pin(x) to monitor bus
         CSCDP96DiagUtil::connectMeasVtoMonitor( testPin, p_srv );
         p_srv->loadPateDataByPin( testPin, A_PE_PPMU_CFG,PATE_PPMU_MEAS_CURRENT );

         //set PPMU FI range
         //buf3 = buf1 + buf2 + IRngDisp[iRange];
		 buf3 = IRngDisp[iRange];

         //determine startI/stopI per range
         maxPosI = iRngArr[iRange][0];
         //cannot check to MAX neg current because the -3.6V supply sets a limit at lower current
         maxNegI = iRngArr[iRange][1] -(iRngArr[iRange][1] * .4);  //don't check last neg 30%

         unsigned int currTestID = 0;
         for( double IValue = maxPosI; IValue > (maxNegI-1e-6) && continue_flag; IValue-=incSize){

            expectData = IValue;
            regName = buf3 + " FI";

            if (iRange <= 4) {  //switch to display in uA units
                unit = U_A;
                //mFactor = 1e6;  //multiplication factor for display resolution
            }else{
                unit = U_mA;
                //mFactor = 1e3;
            }

            //set PMU Current
            CSCDP96DiagUtil::dp96SetDAC( forceCurrent,
                                         pinGroup,
                                         IValue,
                                         fIRngArr[iRange],
                                         p_srv );


            /////    FORCE CURRENT MODE //////////////////////
            //make voltage measurement from Cal bus at load resistor
            //calculate current

 #ifdef OLD_DEBUG  //this fails in IRANGs IR0, IR1, & IR2. Too much leakage in mux??
            //connect cal bus to ADC
            CSCDP96DiagUtil::dp96SetAdcMuxSelect( DP96_CAL_FH , p_srv );

//removed check for calibrated values until the spec is defined as per Jim Atkinson -mk
#if 0
            if( p_srv->getNvm()->isDefaultValues() == FALSE ){// calibrated values
	      calValues = CSC::Diag::keUseCalNo;  //dont use cal values for FI
	    }
#endif
            CSCDP96DiagUtil::getCalBusADCMeasureI(  iRngArr[iRange][1],
                                                    measIValue,
                                                    ldValArr[iRange],
                                                    p_srv );


            //*** compare result/Display
            result = m_diagDisplayUtil->compareIData2(
                                                       testIDBase[iRange] + currTestID,
                                                       //id_gap * id_inc++,
                                                       testPin,
                                                       regname,
                                                       DiagSupportLib::GetSlotNumber(),
                                                       unit,
                                                       expectData,
                                                       measIValue,
						       guardBandHigh,
						       guardBandLow,
                                                       offsetAdj[iRange],
                                                       rngError[iRange],
                                                       hdrflag,
                                                       calValues );


			bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
			if (reset_pushed)
			{
				string str ( DiagSupportLib::GetExternalName() );   // base class member func
				str += " Interrupted by User\n";
				m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
				return keTR_ABORTED;
			}

           if(CSC::Diag::keCalDiagFail == result){
              //keep track of fails
              if(0) {
                  continue_flag = false;//set flag to discontinue
                  cout<<"  MAX FAIL LIMIT REACHED!"<<endl;
              }

              brdResult = keTR_FAILED;
              //ch_pass = false;

              //*** check pause action
              ////////////////////////////////////////////////////////////////////

            }
#endif

            /////////// MEASURE CURRENT MODE /////////////////////////
            // now switch to measure CURRENT on monitor bus & measure/caluculate I

            //connect cal bus to ADC
            CSCDP96DiagUtil::dp96SetAdcMuxSelect( DP96_MONITOR, p_srv );

            regName = buf3 + " MI";

            measValue = p_srv->cd_adcMeasVolt(NUM_SAMPLES);

             //calculate actual current value from voltage/range +/-1v FS (2x)
            measIValue =   measValue * ( iRngArr[iRange][0]);

//removed check for calibrated values until the spec is defined as per Jim Atkinson -mk
#if 0
             if( p_srv->getNvm()->isDefaultValues() == FALSE ){// calibrated values
 	      imeas_cal = ( ( measIValue ) * ( nvm->getPpmuMIGainCor( testPin, ( IRangeSelect )iRange ) ) +
 			      nvm->getPpmuMIOffsetCor( testPin, ( IRangeSelect )iRange ) + Vmid );
 	      measIValue = imeas_cal;
 	      calValues = CSC::Diag::keUseCalYes;  //use cal values
 	    }
#endif
            //*** compare result/Display
	     result = m_diagDisplayUtil->compareIData2(
                                                        testIDBase[iRange] + currTestID + 1,
                                                        //id_gap * id_inc++,
                                                        DiagSupportLib::GetSlotNumber(),
                                                        testPin,
                                                        regName,
                                                        unit,
                                                        expectData,
                                                        measIValue,
                                                        guardBandHigh,
                                                        guardBandLow,
                                                        offsetAdj[iRange],
                                                        rngError[iRange],
                                                        calValues );

            currTestID += 2;

           double d = (double)NMB_OF_SELECTED_DPIN96_CHNLS;

	   bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
	   if (reset_pushed){
	      string str ( DiagSupportLib::GetExternalName() );   // base class member func
	      str += " Interrupted by User\n";
	      m_DCInterface->m_dlog->DLogTestMessage(1,  str.c_str());
	      return keTR_ABORTED;
	   }


            if(CSC::Diag::keCalDiagFail == result){
               brdResult = keTR_FAILED;
               //ch_pass = false;
            }
         } // for IValue

         //DISABLE PMU
         p_srv->loadPateDataByBrdAll( A_PE_PPMU_CFG,
                                      PATE_PPMU_DISABLE );

         //DISABLE MONITOR
         p_srv->loadPateDataByBrdAll( A_PE_CENT_MNTR,
                                      PATE_MONITOR_OE_DISABLE );

         CSCDP96DiagUtil::dp96PPmuSetExtForce( testPin, PPMU_EN_EXT_FORCE_DISABLE, p_srv );
      } //for testPin
      END_FOR_EACH_DPIN96_CHAN
   }  //for iRange

   //RESETS
   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   return(brdResult);
}
