//*****************************************************************************
//
// Revision Information
//
// $Revision: 5 $
// $Date: 3/03/03 2:24p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CDcRefCompareDiag.cpp $
//
//_____________________________________________________________________________
//
// Copyright(c) Credence Systems Inc. , 2003
//
// Version:    1.0
//
// Date:       Feb, 19, 2003
//
// Author:        KLadwig
//
// Description:   This module contains the Basic DC Comparator Reference
//                functional Diags. These diags are intended to check
//                the basic funtionality of the ADC measuring capability
//                of the SDC card and the ability to program the comparator
//                reference DACs.
//_____________________________________________________________________________
// 03/10/04 kladwig created
//
///////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <stdlib.h>
#include <sstream>

#include "CDiagDisplayUtil2.h"
#include "CDCCalCommon.h"
#include "CDcRefCompareDiag.h"
#include "CDP96DiagUtil.h"
#include "UtilImpl.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>



using namespace std;
using namespace dpin96;
using namespace pate;

//##ModelId=405B46320020
void CSCDcRefCompareDiag::registerTest()
{
}




 //CONSTRUCTOR
//##ModelId=405B463103D6
CSCDcRefCompareDiag::CSCDcRefCompareDiag(string &slot, CTaskBase *ptrDCInterface)

{
   string  str = " ";

   p_slot   = atoi(  slot.c_str());
   m_DCInterface = ptrDCInterface;
   //*
   p_MsgIf = CSCMessageDriverInterface::getInstance();
   m_boardOffset = p_MsgIf->getSlotConfig(p_slot).get_m_sequence();


   //load services level object*  (not used for ADC test
   p_srv = new CSCDPIN96CardImp ( p_MsgIf->getInstInfoObj(p_slot), p_slot, str );
   if ( p_srv->getFeature()->getisGoodADC() == 0 ){
       m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  "\n Invalid Part Number or FPGA Revision\n");
   }

}


//DESTRUCTOR
//##ModelId=405B46320016
CSCDcRefCompareDiag::~CSCDcRefCompareDiag()
{
   if (p_srv){
      delete p_srv;
      p_srv = 0;
   }

}


////////////////////////////////////////////////////////////////////////////////
//
// CDcRefCompareDiag::runTest( )
//
// Description:  This Diag walks voltages thu the Comparator reference DACs
//               while measuring the results with the ADC. The Driver and
//               Comparators reference has been separated because the setups
//               are different. The point of measuement is the monitor bus which
//                is internal to the PATE.
//
//
//
// Arguments:
//    INPUT:   void
//
//    OUTPUT:
//
//
// Return Value: void
//
// Comments:
//
////////////////////////////////////////////////////////////////////////////////

//##ModelId=405B46320034
int CSCDcRefCompareDiag::runTest()
{
   csc::UINT32 num_ch = DP96_MAX_PINS;
     //check channels
   if (  m_DCInterface->GetLastSelectedChannelID()>= static_cast<int>(num_ch))
   {
      char szRange[32]= {0};
      sprintf(szRange, "[0..%u] \n",static_cast<unsigned int>(num_ch)-1);
      string msg("Selected channels are out of instrument channels range ");
      msg+=szRange;

      m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(),  msg.c_str());
      return keTR_FAILED;
   }

   char vRefNameArr[10][7] = { " Voh  ",
                               " Vol  ",
                               " VohP ",
                               " VolP ",
                               " VFV  ",
                               " VFI  ",
                               " dummy",
                               " dummy",
                               " VClH ",
                               " VClL " };


   bool  continue_flag = true; // flag to stop test
   double   incSize;
   //***********************************************************************
   //* The DAC range is (-1.0V, 7.0V)
   //* The old checking range (-1.0V, 6.0V) may be the extreme case.
   //* In order to avoid the extreme case, the range (-0.5V, 6.5V) is used
   //* for new refernce checking.
   //***********************************************************************
   double   firstVoltage = 0;
   double   startVoltage = 6.5;
   double   lastVoltage  = -0.5;// SB -2V but need to change ranges in middle
                                // of loop
   double   endVoltage;         // This varable is used to hold lastVoltage
                                // for loop operation.

   double   rvoltage;
   int      result    = CSC::Diag::keCalDiagPass;
   int      brdResult    = CSC::Diag::keCalDiagPass;
   int      hdrflag   = 0;
   CSC::Diag::teUseCalValues calValues = CSC::Diag::keUseCalNo;  //default
   double   measValue = 0;
   double   expectData;
   double   range;
   //***********************************************************************
   //* Make the checking range wider, because Clamp Hi reference voltage
   //* is always lower than the expect value.
   //***********************************************************************
   double   uncaloffsetAdj = DP96_PMU_V_LIMIT_RNG1_OFFSET + 0.02; //this just supported for range 1 - 8V
   double   rngError  = DP96_PMU_V_LIMIT_RNG1_ACC;
   string   regName;
   STI_UNITS   unit = U_V;
   string   brdType = "";
   string   btype = "";
   string   testLevel;
   char     buf2[20];
   char     slot[5];
   CSCDPIN96PlanetATE  diagPate;
   int      maxCompareIndex = 10;
   int      vRefWIndx = 0;
   stringstream  sout;
   double   offsetAdj = uncaloffsetAdj;//default
   double guardBandHigh = 100.0;
   double guardBandLow  = 100.0;

   int id_gap;

   //** determine testLevel - voltage increment size

//   testLevel =  getStringVaue("TestLevel");
   testLevel = "Standard";

   if(testLevel == "Quick"){
      incSize = 6.0;
	  id_gap = 20;
   }

   if(testLevel == "Standard"){
      incSize = 1.0;
	  id_gap = 10;
   }

   if(testLevel == "Exhaustive"){
      incSize = .100;
	  id_gap = 1;
   }




   brdResult = CSC::Diag::keCalDiagPass; //reset status flag


   //*** reset HARDWARE
   btype = "       ";
   //this also loads VPM defaults
   p_srv->init( m_boardOffset );
   p_srv->setDriveModeHiZ( dpin96::SIG_SysAll );

   /*{
      sout<<endl<<" +++ The Compare Reference diag walks a voltage thru each of the compare DACs"<<endl
          <<" +++ (per channel) and ADC measures each voltage via the test&cal / monitor path. "<<endl
          <<" +++ The DACs checked are: VOH, VOL, VOH-PMU, VOL-PMU, V-FV, V-FI, VCl-Hi, and VCl-Lo "<<endl
          <<" "<<endl<<endl;
      m_DCInterface->LogMessage(1,sout);
   }*/

   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );
   sprintf(slot,   "s%-3u", CSCDcRefCompareDiag::p_slot);//32_to_64_porting
   CSCDP96DiagUtil::disableMonitorAllChan( p_srv );


   //close ADC Relay mux to monitor bus
   CSCDP96DiagUtil::dp96SetAdcMuxSelect( MONITOR_TO_ADCIN, p_srv);

   //bool ch_pass;

   int iPinCounter = -1;

//   FOR_EACH_SEL_CH{
   BEGIN_FOR_EACH_DPIN96_CHAN
   {
      iPinCounter++;

      //ch_pass = true;
      csc::UINT32 testPin = CURRENT_DPIN96_CHAN;   //ch;

      // close PMU cal bus/monitor relays- each relay connects 16 channels - set page reg
      CSCDP96DiagUtil::dp96ClosePMUGroupRelay( testPin, p_srv );


      int id_index = 0;//increment id for both vrefNum and rvoltage
      //close path  to MONITOR buss
      CSCDP96DiagUtil::connectTestNCalToMonitor( testPin, p_srv );
      vRefWIndx = 0;
      for( int vRefIndx = 0; vRefIndx < maxCompareIndex && continue_flag; vRefWIndx++, vRefIndx++ ){
         firstVoltage = startVoltage;
         csc::UINT32 pinGroup = testPin + (m_boardOffset * 96);

         //0xC0018C - test & Cal mux
         p_srv->loadPateDataByPin( testPin, A_PE_PPMU_DIAG, vRefIndx + 0x10 /*add write bit */);

         if( (vRefIndx == 5)||(vRefIndx == 6)||(vRefIndx == 7) ){
              vRefIndx = vRefIndx; //don't index
            if ((vRefIndx == 6)||(vRefIndx == 7))
                vRefWIndx--;
         }else{
            //*************************************************************
            //* According Planet ATE specification, the Clamp Hi range
            //* should be 1.0V to 7.0V. We select range 1.0V to 6.5V to
            //* test. The Clamp Lo test range is still kept within -1.0V
            //* to 6.5V.
            //*************************************************************
            if (vRefIndx == 8) {
                endVoltage = 1.0;
            }
            else {
                 endVoltage = lastVoltage;
            }

            for( rvoltage = firstVoltage; rvoltage >= endVoltage && continue_flag;
                                                           rvoltage-=incSize ){
               range = 8.0;
               expectData = rvoltage;

	       if ( testPin < 10 ){
		  brdType =  brdType + "0";
	          sprintf(buf2, "%-3u", testPin );//32_to_64_porting
	       }else{
	          sprintf(buf2, "%-3u ", testPin );//32_to_64_porting
	       }
	       regName = vRefNameArr[vRefIndx];

               //*** setDACLevel *** mux select has offset of +3 in for loop
               CSCDP96DiagUtil::dp96SetDAC( vRefWIndx + 3,
                                            pinGroup,
                                            rvoltage,
                                            range,
                                            p_srv );

               //*** ADCMeas
	       CSCUtilImpl::DMD_wait(400.0E-06); //wait for setup settling
               p_srv->startADCConversion();
               CSCUtilImpl::DMD_wait(10.0E-06);

               //returns a voltage value
               p_srv->getADCMeasResult( measValue );

	       switch ( vRefIndx ){
	       case 0:
	       case 1:
	       case 2:
	       case 3:
	       case 4:
	       case 5:
	       case 6:
	       case 7:
	       case 8:
	       case 9:
		 //VFV, VFI, VClH, VClL dont use calibrated values
		 break;
	       default:
		 break;
	       }

               // compare result/Display
	       result = CSCDiagDisplayUtil2::compareDcData2( id_gap * id_index++,
							     testPin,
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
							     m_DCInterface);

	       brdType = btype + slot;

	       bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
	       if (reset_pushed){
		  string str ( DiagSupportLib::GetExternalName() );   // base class member func
		  str += " Interrupted by User\n";
		  m_dlog->DLogTestMessage(1,  str.c_str());

		  return keTR_ABORTED;
	       }
	       //update fail info
               if(CSC::Diag::keCalDiagFail == result){
                  //keep track of fails
                  brdResult = CSC::Diag::keCalDiagFail;

                  //ch_pass = false;
	       }
	    }//for rvoltage
	 }//else vRefIndx
      }

      CSCDP96DiagUtil::disableMonitorAllChan( p_srv );
   }//for testPin
   END_FOR_EACH_DPIN96_CHAN

   CSCDP96DiagUtil::dp96DiagReset( IC_RST_GLB, p_srv );

   return(brdResult);
}//CDcRefCompareDiag

