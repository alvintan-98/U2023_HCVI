//*****************************************************************************
//
// Revision Information
//
// $Revision: 5 $
// $Date: 3/01/04 2:24p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CAdcMeasureDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2004
//
// Version:    1.0
//
// Date:       Mar, 1, 2004
//
// Author:        KLadwig
//
// Description:
//_____________________________________________________________________________
//
//
// 03/10/04 kladwig created
//
///////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <stdlib.h>
#include <sstream>
#ifdef DIAMOND_LINUX
   #include <unistd.h>
#endif

#include "CAdcMeasureDiag.h"
#include "CDiagDisplayUtil2.h"
#include "CDP96DiagUtil.h"

///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>


using namespace std;
using namespace dpin96;
using LTXC::Cosmos::MicroSecDelay;

const int id_gap = 10;
//##ModelId=405B4630023A
void CSCAdcMeasureDiag::registerTest()
{
   //setup paramiters here
      m_dlog->DLogTestMessage(0, "ADC Convert Diagnostic to SPE Controller " );
}





 //CONSTRUCTOR
CSCAdcMeasureDiag::CSCAdcMeasureDiag(int slot, CTaskBase *ptrDCInterface)

{
   string  str = " ";

   p_slot = slot;
   m_DCInterface = ptrDCInterface;
   //*
   p_MsgIf = CSCMessageDriverInterface::getInstance();
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();


   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp ( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
     m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }

}


//DESTRUCTOR
//##ModelId=405B46300230
CSCAdcMeasureDiag::~CSCAdcMeasureDiag()
{
   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }
      ///////////////////////////
}

////////////////////////////////////////////////////////////////////////////////
//
// CSCAdcMeasureDiag::runTest( )
//
// Description: This diaglet will verify that the SDC ADC is able to convert
//             an analog signal to a digital value by measuring the voltages
//             of the various on-board power supplys.
//
//
//
// Arguments:
//    INPUT:   void
//
//    OUTPUT:  void
//
//
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////



int CSCAdcMeasureDiag::runTest()
{
   int      brdResult = CSC::Diag::keCalDiagPass;
   stringstream sout;
   switch (p_srv->getFeature()->getNumPowerSupplies() ) {
   case 13:
      brdResult = runTest_rev3();
      break;
   case 0:   // offline mode
   case 16:
      brdResult = runTest_rev2();
      break;
   default:
      m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 2, DiagSupportLib::GetExternalName(), "Unknown Power Supply Configuration");
      brdResult = CSC::Diag::keCalDiagFail;
      break;
   }

   return(brdResult);
}

// This version is applicable to DPIN96-2 boards, with 16 distinct power
// supplies, and includes the 10.5V supply test.
int CSCAdcMeasureDiag::runTest_rev2()
{


   int      result = CSC::Diag::keCalDiagPass;
   int      brdResult = CSC::Diag::keCalDiagPass;
   int      hdrflag = 0;
   CSC::Diag::teUseCalValues      calValues;
   double   measValue;
   double   expectData;
   double   bpOffset;
   double   offsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET;   //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   string   buf1= "";
   string   brdType = "";
   string   btype = "";
   char     slot[5];
   string   regName;
   STI_UNITS	unit = U_V;
   const    int numSupplies = 16;
   char   psVNameArr[numSupplies][7] = { "13.2V", "11.0V ","7.0V","3.3V","2.5V","2.5V","1.8Voh","1.8Vol",
                               "1.5V","-3.3V","-9.0V","3.3VBp","2.5VBp","1.8VBp","BPGND", "AGND"};
   double   psVoltageArr[numSupplies] = { 13.2, 11.0, 7.0, 3.3, 2.5, 2.5, 1.8, 1.8,
                               1.5, -3.3, -9.0, 3.3, 2.5, 1.8, 0.0, 0.0 };//expected voltages
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;
   stringstream  sout;

   // Prepare correct expected data depending on instrument part number
   // Adjust psVoltageArr[1] to be 9.0 or 10.5 Volt depending on part number
    psVoltageArr[1] = p_srv->getFeature()->getProperExpectedVoltage(1);
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
     m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   sprintf(&(psVNameArr[1][0]), "%.1fV", (float)psVoltageArr[1]);

   /***/

   //sout<<endl<<" ==ADC Convert Diag (rev 2, internal)"<<endl;
   //m_DCInterface->LogMessage(1,sout);

   /*** reset all DACs ***/
   brdResult = CSC::Diag::keCalDiagPass; //reset status flag
   hdrflag = 0; //reset header flag

   ////////////////////////////////////////////////////////////////////////////////////////
   ////// Determine if CalDiag or NO_CalDiag  should be run
   ////// The default is to run-with-cal values  (gaurdband = 100%)
   ///////////////////////////////////////////////////////////////////////////////////////

   CSCDiagUtil3 util;
   calValues = util.checkCalValues(p_srv, m_DCInterface);


   /*{
      sout<<endl<<" +++ This diag uses the ADC to measure each of the power supplies."<<endl
          <<" +++ It tests the functionality of the ADC to convert an analog voltage to "<<endl
          <<" +++ a digital voltage value, as well as checking the on board power "<<endl
          <<" +++ converters and ADC MUX functionality."<<endl<<endl;
      m_DCInterface->LogMessage(1,sout);
   }*/

   //build board information
   //btype = "       ";
   sprintf(slot,   "s%-3u", CSCAdcMeasureDiag::p_slot);//32_to_64 porting
   //brdType = btype + slot;   //build name
   //sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
   //m_DCInterface->LogMessage(1,sout);
   p_srv->setPPmuBankRelays(false, 0xFF);

   //first eight inputs are cal stuff--- 8-15 are power supply inputs

   //first get backplane ground offset for future calculations
   CSCDP96DiagUtil::dp96SetAdcMuxSelect( 0x4000 , p_srv );
   //make measurement
   MicroSecDelay::wait(400);
   p_srv->startADCConversion();
   MicroSecDelay::wait(10);
   p_srv->getADCMeasResult( bpOffset );
   for(int psIndex = 0; psIndex < numSupplies; psIndex++){
      //which power supply
      expectData = psVoltageArr[psIndex];
      //regName = brdType + "   "  + psVNameArr[psIndex];//connect supply to ADC input
      regName = psVNameArr[psIndex];//connect supply to ADC input

      //connect to test supply
      //no services mux control for power supplies
      CSCDP96DiagUtil::dp96SetAdcMuxSelect( 1<< psIndex , p_srv );
      MicroSecDelay::wait(600);
      //make measurement
      p_srv->startADCConversion();
      MicroSecDelay::wait(10);
      p_srv->getADCMeasResult( measValue );
      int testID = id_gap * psIndex;
      //returns a voltage value
      switch(psIndex){
         case 1:
             if(psVoltageArr[psIndex] == 9.0){
                 testID += 1;
             }else if(psVoltageArr[psIndex] == 10.5){
                 testID += 2;
             }
         case 0:
         case 9:
            measValue *= 2; //meas values must be doubled
            break;
         case 10:
            measValue *= 10;
            break;
         case 11:
         case 12:
         case 13:
            measValue -= bpOffset; //adjust for offset

         default:
            break;
      }

                //*** compare result/Display

// The code below is obsolete (and contains bug! - if ADC_9_TO_10_5_CHANGE is not defined
// adc_change_flag remains uninitialized which would bring release version to unpredictable results)
// Besides, it's a very unsafe thing to rely on equestions like 'if(double_value_1 == double_value_2)'.
// Often during calculation or even at compiling time there can be a tiny difference added to a variable
// and '==' operator would return false (!).
// (Andranik)

//#	    ifdef ADC_9_TO_10_5_CHANGE
//           adc_change_flag = 0;
//            if (expectData == 11.0) {
//               adc_change_flag = 1;	// Any unique number used as a flag
//            }
//#	    endif  /* ADC_9_TO_10_5_CHANGE */
            if(calValues == CSC::Diag::keUseCalYes){
                testID += 3;
            }
            result = CSCDiagDisplayUtil2::compareDcData2(testID,
                                                         TR_NO_INT,
                                                         regName,
                                                         unit,
                                                         expectData,
                                                         measValue,
                                                         guardBandHigh,
                                                         guardBandLow,
                                                         offsetAdj,
                                                         rngError,
                                                         hdrflag,
                                                         calValues,
                                                         m_DCInterface,
                                                         0); //adc_change_flag); (Andranik)

      //pause action here
/*      int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
						  ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Repeat last measurement ("Repeat" on "Pause on pass/fail"
          // or "Loop on pass/fail")
          psIndex--;
          m_dlog->DLogTestMessage(1, "Repeating the measurement\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_dlog->DLogTestMessage(1,  str.c_str());

          // TODO: Put the tester in a safe state and...
          CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType,
             m_DCInterface );
          CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
          return keTR_ABORTED;
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_dlog->DLogTestMessage(1,  str.c_str());

          return keTR_ABORTED;
      }

      //update fail info here
      if(CSC::Diag::keCalDiagFail == result){
         brdResult = CSC::Diag::keCalDiagFail;
      }
   }


   //CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType, m_DCInterface );


   CSCDP96DiagUtil::dp96DiagReset(IC_RST_GLB, p_srv );

   return(brdResult);
}


// This version is applicable to DPIN96-3 boards, with 13 distinct power
// supplies, and includes the 10.5V supply test.
int CSCAdcMeasureDiag::runTest_rev3()
{


   int      result = CSC::Diag::keCalDiagPass;
   int      brdResult = CSC::Diag::keCalDiagPass;
   int      hdrflag = 0;
   CSC::Diag::teUseCalValues      calValues;
   double   measValue;
   double   expectData;
   double   bpOffset;
   double   offsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET;   //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   string   buf1= "";
   string   brdType = "";
   string   btype = "";
   char     slot[5] = "";
   string   regName = "";
   STI_UNITS	unit = U_V;
   const    int numSupplies = 16;
   //   const    string   dash10("-10");
   char   psVNameArr[numSupplies][8] = {
      "13.2V",
      "10.5V",
      "7.0V",
      "5.0V",
      "3.3V",
      "1.8V",
      "---",
      "---",
      "1.2V",
      "-3.3V",
      "-9.0V",
      "3.3VBp",
      "2.5VBp",
      "1.8VBp",
      "BPGND",
      "AGND"
      };
   double   psVoltageArr[numSupplies] = {
      13.2,    // 0
      10.5,    // 1
      7.0,     // 2
      5.0,     // 3
      3.3,     // 4
      1.8,     // 5
      -9999,   // 6
      -9999,   // 7
      1.2,     // 8
      -3.3,    // 9
      -9.0,    // 10
      3.3,     // 11
      2.5,     // 12
      1.8,     // 13
      0.0,     // 14
      0.0      // 15
      };
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;
   stringstream  sout;

   // Prepare correct expected data depending on instrument part number
   //   Adjust psVoltageArr[1] to be 10.5V or 2.5V depending on part number
   psVoltageArr[1] = p_srv->getFeature()->getProperExpectedVoltage(1);
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
       m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   sprintf(&(psVNameArr[1][0]), "%.1fV", (float)psVoltageArr[1]);
   //   Adjust psVoltageArr[10] to be -9V or -7V depending on part number
   psVoltageArr[10] = p_srv->getFeature()->getProperExpectedVoltage(10);
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
       m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   sprintf(&(psVNameArr[10][0]), "%.1fV", (float)psVoltageArr[10]);
   /***/

   //sout<<endl<<" ==ADC Convert Diag (rev 3, internal)"<<endl;
   //m_DCInterface->LogMessage(1,sout);

   /*** reset all DACs ***/
   brdResult = CSC::Diag::keCalDiagPass; //reset status flag
   hdrflag = 0; //reset header flag

   ////////////////////////////////////////////////////////////////////////////////////////
   ////// Determine if CalDiag or NO_CalDiag  should be run
   ////// The default is to run-with-cal values  (gaurdband = 100%)
   ///////////////////////////////////////////////////////////////////////////////////////

   CSCDiagUtil3 util;
   calValues = util.checkCalValues(p_srv, m_DCInterface);


   /*{
      sout<<endl<<" +++ This diag uses the ADC to measure each of the power supplies."<<endl
          <<" +++ It tests the functionality of the ADC to convert an analog voltage to "<<endl
          <<" +++ a digital voltage value, as well as checking the on board power "<<endl
          <<" +++ converters and ADC MUX functionality."<<endl<<endl;
      m_DCInterface->LogMessage(1,sout);
   }*/

   //build board information
   //btype = "       ";
   sprintf(slot,   "s%-3u", CSCAdcMeasureDiag::p_slot);//32_to_64_porting
   //brdType = btype + slot;   //build name
   //sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
   //m_DCInterface->LogMessage(1,sout);

   p_srv->setPPmuBankRelays(false, 0xFF);

   //first eight inputs are cal stuff--- 8-15 are power supply inputs

   //first get backplane ground offset for future calculations
   CSCDP96DiagUtil::dp96SetAdcMuxSelect( 0x4000 , p_srv );
   //make measurement
   MicroSecDelay::wait(400);
   p_srv->startADCConversion();
   MicroSecDelay::wait(10);
   p_srv->getADCMeasResult( bpOffset );

   for(int psIndex = 0; psIndex < numSupplies; psIndex++){
      //which power supply
      //regName = brdType + "   "  + psVNameArr[psIndex];//connect supply to ADC input
      regName = psVNameArr[psIndex];//connect supply to ADC input
      expectData = psVoltageArr[psIndex];

      if (psVoltageArr[psIndex] < -1000) {
          // Skip "open" or missing power supplies.
          continue;
      }

      //connect to test supply
      //no services mux control for power supplies
      CSCDP96DiagUtil::dp96SetAdcMuxSelect( 1<< psIndex , p_srv );
      MicroSecDelay::wait(600);
      //make measurement
      p_srv->startADCConversion();
      MicroSecDelay::wait(10);
      p_srv->getADCMeasResult( measValue );
      int testID = id_gap * psIndex + 5;
      //returns a voltage value
      switch(psIndex){
         case 0:     //  13.2V
         case 9:     //  -3.3V
            measValue *= 2; //meas values must be doubled
            break;
         case 1:
             if(psVoltageArr[psIndex] == 2.5){
                 testID += 1;
             }
             if ( p_srv->getFeature()->getisDD109632Dash10() ){
                 break;
             }else{ //  10.5V
                 measValue *= 2; //meas values must be doubled
                 break;
             }
         case 10:    //  -9.0V
            if(psVoltageArr[psIndex] == -7.0){
                testID += 1;
            }
            measValue *= 6;
            break;
         case 11:     //  3.3VBp
         case 12:     //  2.5VBp
         case 13:     //  1.8VBp
	     if ( p_srv->getFeature()->getisDD109632Dash10() ){
		 break;
	     }else{
            measValue -= bpOffset; //adjust for offset
		 break;
	     }
         default:
            break;
      }

                //*** compare result/Display


            if(calValues == CSC::Diag::keUseCalYes){
                testID += 2;
            }
            result = CSCDiagDisplayUtil2::compareDcData2(testID,
                                                         TR_NO_INT,
                                                         regName,
                                                         unit,
                                                         expectData,
                                                         measValue,
                                                         guardBandHigh,
                                                         guardBandLow,
                                                         offsetAdj,
                                                         rngError,
                                                         hdrflag,
                                                         calValues,
                                                         m_DCInterface,
                                                         0); //adc_change_flag); (Andranik)

      //pause action here
/*      int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
						  ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Repeat last measurement ("Repeat" on "Pause on pass/fail"
          // or "Loop on pass/fail")
          psIndex--;
          m_dlog->DLogTestMessage(1, "Repeating the measurement\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_dlog->DLogTestMessage(1,  str.c_str());

          // TODO: Put the tester in a safe state and...
          CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType,
             m_DCInterface );
          CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
          return keTR_ABORTED;
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_dlog->DLogTestMessage(1,  str.c_str());

          return keTR_ABORTED;
      }

      //update fail info here
      if(CSC::Diag::keCalDiagFail == result){
         brdResult = CSC::Diag::keCalDiagFail;
      }
   }


   CSCDP96DiagUtil::dp96DiagReset(IC_RST_GLB, p_srv );

   return(brdResult);
}


int CSCAdcMeasureDiag::runAbridgedTest()
{
   int      brdResult = CSC::Diag::keCalDiagPass;
   stringstream sout;

   switch (p_srv->getFeature()->getNumPowerSupplies() ) {
   case 13:
       //      brdResult = runAbridgedTest_rev3();
       // as per Ted all DD10963 boards now have rework so no need to run AbridgedTest--mk
       brdResult = runTest_rev3();
      break;
   case 0:   // offline mode
   case 16:
      brdResult = runAbridgedTest_rev2();
      break;
   default:
      m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 2, DiagSupportLib::GetExternalName(), "Unknown Power Supply Configuration");
      brdResult = CSC::Diag::keCalDiagFail;
      break;
   }

   return(brdResult);
}

// The abridged test omits the 10.5V power supply, since many field units have
// the incorrect rework.  _rev2 applies to the DPIN96-2 board, with 16
// distinct power supplies.
int CSCAdcMeasureDiag::runAbridgedTest_rev2()
{


   int      result = CSC::Diag::keCalDiagPass;
   int      brdResult = CSC::Diag::keCalDiagPass;
   int      hdrflag = 0;
   CSC::Diag::teUseCalValues      calValues;
   double   measValue;
   double   expectData;
   double   bpOffset;
   double   offsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET;   //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   string   buf1= "";
   string   brdType = "";
   string   btype = "";
   char     slot[5];
   string   regName;
   STI_UNITS	unit = U_V;
   const    int numSupplies = 16;
   char   psVNameArr[numSupplies][7] = { "13.2V", "11.0V ","7.0V","3.3V","2.5V","2.5V","1.8Voh","1.8Vol",
                               "1.5V","-3.3V","-9.0V","3.3VBp","2.5VBp","1.8VBp","BPGND", "AGND"};
   double   psVoltageArr[numSupplies] = { 13.2, 11.0, 7.0, 3.3, 2.5, 2.5, 1.8, 1.8,
                               1.5, -3.3, -9.0, 3.3, 2.5, 1.8, 0.0, 0.0 };//expected voltages
   stringstream  sout;
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;
   // Prepare correct expected data depending on instrument part number
   // Adjust psVoltageArr[1] to be 9.0 or 10.5 Volt depending on part number
    psVoltageArr[1] = p_srv->getFeature()->getProperExpectedVoltage(1);
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
     m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   sprintf(&(psVNameArr[1][0]), "%.1fV", (float)psVoltageArr[1]);

   /***/

   //sout<<endl<<" ==ADC Convert Diag (rev 2)"<<endl;
   //m_DCInterface->LogMessage(1,sout);

   /*** reset all DACs ***/
   brdResult = CSC::Diag::keCalDiagPass; //reset status flag
   hdrflag = 0; //reset header flag

   ////////////////////////////////////////////////////////////////////////////////////////
   ////// Determine if CalDiag or NO_CalDiag  should be run
   ////// The default is to run-with-cal values  (gaurdband = 100%)
   ///////////////////////////////////////////////////////////////////////////////////////

   CSCDiagUtil3 util;
   calValues = util.checkCalValues(p_srv, m_DCInterface);


   /*{
      sout<<endl<<" +++ This diag uses the ADC to measure each of the power supplies."<<endl
          <<" +++ It tests the functionality of the ADC to convert an analog voltage to "<<endl
          <<" +++ a digital voltage value, as well as checking the on board power "<<endl
          <<" +++ converters and ADC MUX functionality."<<endl<<endl;
      m_DCInterface->LogMessage(1,sout);
   }*/

   //build board information
   //btype = "       ";
   sprintf(slot,   "s%-3u", CSCAdcMeasureDiag::p_slot);//32_to_64_porting
   //brdType = btype + slot;   //build name
   //sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
   //m_DCInterface->LogMessage(1,sout);
   p_srv->setPPmuBankRelays(false, 0xFF);

   //first eight inputs are cal stuff--- 8-15 are power supply inputs

   //first get backplane ground offset for future calculations
   CSCDP96DiagUtil::dp96SetAdcMuxSelect( 0x4000 , p_srv );
   //make measurement
   MicroSecDelay::wait(400);
   p_srv->startADCConversion();
   MicroSecDelay::wait(10);
   p_srv->getADCMeasResult( bpOffset );

   for(int psIndex = 0; psIndex < numSupplies; psIndex++){
      //which power supply
      if (psIndex == 1)  {
         // Skip the 9.0 / 10.5V supply -- too many boards are missing the
         // necessary rework.      BJW, 2006-11-20
         continue;
      }
      expectData = psVoltageArr[psIndex];
      //regName = brdType + "   "  + psVNameArr[psIndex];//connect supply to ADC input
      regName = psVNameArr[psIndex];//connect supply to ADC input

      //connect to test supply
      //no services mux control for power supplies
      CSCDP96DiagUtil::dp96SetAdcMuxSelect( 1<< psIndex , p_srv );
      MicroSecDelay::wait(600);
      //make measurement
      p_srv->startADCConversion();
      MicroSecDelay::wait(10);
      p_srv->getADCMeasResult( measValue );
      //returns a voltage value
      int testID = id_gap * psIndex;
      switch(psIndex){
         case 0:
         case 1:
         case 9:
            measValue *= 2; //meas values must be doubled
            break;
         case 10:
            measValue *= 10; //10X
            break;
         case 11:
         case 12:
         case 13:
            measValue -= bpOffset; //adjust for offset

         default:
            break;
      }

                //*** compare result/Display


        if(calValues == CSC::Diag::keUseCalYes){
            testID += 2;
        }
        result = CSCDiagDisplayUtil2::compareDcData2(testID,
                                                     TR_NO_INT,
                                                     regName,
                                                     unit,
                                                     expectData,
                                                     measValue,
                                                     guardBandHigh,
                                                     guardBandLow,
                                                     offsetAdj,
                                                     rngError,
                                                     hdrflag,
                                                     calValues,
                                                     m_DCInterface,
                                                     0); //adc_change_flag); (Andranik)

      //pause action here
/*      int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
						  ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Repeat last measurement ("Repeat" on "Pause on pass/fail"
          // or "Loop on pass/fail")
          psIndex--;
          m_dlog->DLogTestMessage(1, "Repeating the measurement\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_dlog->DLogTestMessage(1,  str.c_str());

          // TODO: Put the tester in a safe state and...
          CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType,
             m_DCInterface );
          CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
          return keTR_ABORTED;
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_dlog->DLogTestMessage(1,  str.c_str());

          return keTR_ABORTED;
      }

      //update fail info here
      if(CSC::Diag::keCalDiagFail == result){
         brdResult = CSC::Diag::keCalDiagFail;
      }
   }


   //CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType, m_DCInterface );


   CSCDP96DiagUtil::dp96DiagReset(IC_RST_GLB, p_srv );

   return(brdResult);
}

#if 0
// The abridged test omits the 10.5V power supply, since many field units have
// the incorrect rework.  _rev3 applies to the DPIN96-3 board, with 13
// distinct power supplies.
int CSCAdcMeasureDiag::runAbridgedTest_rev3()
{


//   teDiagResult  tresult;
   int      result = CSC::Diag::keCalDiagPass;
   int      brdResult = CSC::Diag::keCalDiagPass;
   int      hdrflag = 0;
//   unsigned adc_change_flag; (Andranik)
   CSC::Diag::teUseCalValues      calValues;
   double   measValue;
   double   expectData;
   double   bpOffset;
//   double   highGB    = DP96_GUARD_BAND_HIGH; //tempory!!!!!!!!!!!!!!!!!!!!!!!
//   double   lowGB     = DP96_GUARD_BAND_LOW;
   double   offsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET;   //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   string   buf1= "";
   string   brdType= "";
   string   btype= "";
   char     slot[5]= "";
   string   regName= "";
   STI_UNITS	unit = U_V;
   const    int numSupplies = 16;
   char   psVNameArr[numSupplies][8] = {
      "13.2V",
      "10.5V",
      "7.0V",
      "5.0V",
      "3.3V",
      "1.8V",
      "---",
      "---",
      "1.2V",
      "-3.3V",
      "-9.0V",
      "3.3VBp",
      "2.5VBp",
      "1.8VBp",
      "BPGND",
      "AGND"
      };
   double   psVoltageArr[numSupplies] = {
      13.2,    // 0
      10.5,    // 1
      7.0,     // 2
      5.0,     // 3
      3.3,     // 4
      1.8,     // 5
      -9999,   // 6
      -9999,   // 7
      1.2,     // 8
      -3.3,    // 9
      -9.0,    // 10
      3.3,     // 11
      2.5,     // 12
      1.8,     // 13
      0.0,     // 14
      0.0      // 15
      };
   stringstream  sout;
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;
   // Prepare correct expected data depending on instrument part number
   //   Adjust psVoltageArr[1] to be 10.5V or 2.5V depending on part number
   psVoltageArr[1] = p_srv->getFeature()->getProperExpectedVoltage(1);
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
       m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   sprintf(&(psVNameArr[1][0]), "%.1fV", (float)psVoltageArr[1]);
   //   Adjust psVoltageArr[10] to be -9V or -7V depending on part number
   psVoltageArr[10] = p_srv->getFeature()->getProperExpectedVoltage(10);
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
       m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }
   sprintf(&(psVNameArr[10][0]), "%.1fV", (float)psVoltageArr[10]);
   /***/

   sout<<endl<<" ==ADC Convert Diag (rev 3)"<<endl;
   m_DCInterface->LogMessage(1,sout);

   /*** reset all DACs ***/
   brdResult = CSC::Diag::keCalDiagPass; //reset status flag
   hdrflag = 0; //reset header flag

   ////////////////////////////////////////////////////////////////////////////////////////
   ////// Determine if CalDiag or NO_CalDiag  should be run
   ////// The default is to run-with-cal values  (gaurdband = 100%)
   ///////////////////////////////////////////////////////////////////////////////////////

   CSCDiagUtil3 util;
   calValues = util.checkCalValues(p_srv, m_DCInterface);


   {
      sout<<endl<<" +++ This diag uses the ADC to measure each of the power supplies."<<endl
          <<" +++ It tests the functionality of the ADC to convert an analog voltage to "<<endl
          <<" +++ a digital voltage value, as well as checking the on board power "<<endl
          <<" +++ converters and ADC MUX functionality."<<endl<<endl;
      m_DCInterface->LogMessage(1,sout);
   }

   //build board information
   //btype = "       ";
   sprintf(slot,   "s%-3lu", CSCAdcMeasureDiag::p_slot);
   //brdType = btype + slot;   //build name
   //sout<<"     Testing "<<btype<<" in slot "<<slot<<"..."<<endl;
   //m_DCInterface->LogMessage(1,sout);
   p_srv->setPPmuBankRelays(false, 0xFF);

   //first eight inputs are cal stuff--- 8-15 are power supply inputs

   //first get backplane ground offset for future calculations
   CSCDP96DiagUtil::dp96SetAdcMuxSelect( 0x4000 , p_srv );
   //make measurement
   MicroSecDelay::wait(400);
   p_srv->startADCConversion();
   MicroSecDelay::wait(10);
   p_srv->getADCMeasResult( bpOffset );
   for(int psIndex = 0; psIndex < numSupplies; psIndex++){
      //which power supply
     //      if (psIndex == 1)  {
         // Skip the 9.0 / 10.5V supply -- too many boards are missing the
         // necessary rework.      BJW, 2006-11-20
     //         continue;
     //      }
     // as per Ted all boards now have rework --mk

      expectData = psVoltageArr[psIndex];
      //regName = brdType + "   "  + psVNameArr[psIndex];//connect supply to ADC input
      regName = psVNameArr[psIndex];//connect supply to ADC input

      if (psVoltageArr[psIndex] < -1000) {
          // Skip "open" or missing power supplies.
          continue;
      }

      //connect to test supply
      //no services mux control for power supplies
      CSCDP96DiagUtil::dp96SetAdcMuxSelect( 1<< psIndex , p_srv );
      MicroSecDelay::wait(600);
      //make measurement
      p_srv->startADCConversion();
      MicroSecDelay::wait(10);
      p_srv->getADCMeasResult( measValue );
      //returns a voltage value
      int testID = id_gap * psIndex + 5;
      switch(psIndex){
         case 1:     //  11.0V
             if(psVoltageArr[psIndex] == 2.5){
                 testID += 1;
             }
         case 0:     //  13.2V
         case 9:     //  -3.3V
            measValue *= 2; //meas values must be doubled
            break;
         case 10:    //  -9.0V
            if(psVoltageArr[psIndex] == -7.0){
                testID += 1;
            }
            measValue *= 6;
            break;
         case 11:     //  3.3VBp
         case 12:     //  2.5VBp
         case 13:     //  1.8VBp
            measValue -= bpOffset; //adjust for offset

         default:
            break;
      }

                //*** compare result/Display
            if (calValues != CSC::Diag::keUseCalYes){
                testID += 2;
            }
            result = CSCDiagDisplayUtil2::compareDcData2(testID,
                                                         TR_NO_INT,
                                                         regName,
                                                         unit,
                                                         expectData,
                                                         measValue,
                                                         guardBandHigh,
                                                         guardBandLow,
                                                         offsetAdj,
                                                         rngError,
                                                         hdrflag,
                                                         calValues,
                                                         m_DCInterface,
                                                         0); //adc_change_flag); (Andranik)

      //pause action here
/*      int ret = m_DCInterface->ReportMsrmntResult((CSC::Diag::keCalDiagPass == result)
						  ? keTR_PASSED : keTR_FAILED);
      if (ret == keCMD_REPEAT_MEASUREMENT) {
          // Repeat last measurement ("Repeat" on "Pause on pass/fail"
          // or "Loop on pass/fail")
          psIndex--;
          m_dlog->DLogTestMessage(1, "Repeating the measurement\n");

          continue;
      }
      else if (ret == keCMD_STOP || ret == keCMD_MAX_FAIL) {
          string str = m_DCInterface->GetName();
          str += " Interrupted by User\n";
          m_dlog->DLogTestMessage(1,  str.c_str());

          // TODO: Put the tester in a safe state and...
          CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType,
             m_DCInterface );
          CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
          return keTR_ABORTED;
      }
*/
		bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
		if (reset_pushed)
		{
			string str ( DiagSupportLib::GetExternalName() );   // base class member func
			str += " Interrupted by User\n";
			m_dlog->DLogTestMessage(1,  str.c_str());

          return keTR_ABORTED;
      }

      //update fail info here
      if(CSC::Diag::keCalDiagFail == result){
         brdResult = CSC::Diag::keCalDiagFail;
      }
   }


   CSCDiagDisplayUtil2::printDiagSummery( brdResult, brdType, m_DCInterface );


   CSCDP96DiagUtil::dp96DiagReset(IC_RST_GLB, p_srv );

   return(brdResult);
}

#endif
