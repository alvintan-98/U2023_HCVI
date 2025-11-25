//*****************************************************************************
//
// Revision Information
//
// $Revision: 4 $
// $Date: 3/03/03 2:25p $
// $Author: Kladwig $
//
//*****************************************************************************
//
// $Workfile: CDiagUtil.cpp $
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
// Description:   This module contains reuseable utility functions which support
//             the various diagnostics.
//
//
//_____________________________________________________________________________
//
// CSCDP96DiagUtil.cpp
//_____________________________________________________________________________
//
//
#include <unistd.h>
#include <iostream>


#include "CDiagController.h"
#include "CDP96DiagUtil.h"
#include "DPIN96TempSensors.h"

using namespace std;
using namespace dpin96;
using namespace csc;
using namespace pate;
using namespace CSC::DMD;
using namespace CSC::Services::DPIN96;
using LTXC::Cosmos::MicroSecDelay;


 //CONSTRUCTOR
//##ModelId=4096C8720097
CSCDP96DiagUtil::CSCDP96DiagUtil(/*string &configuration, string &slot*/)
{
}


//DESTRUCTOR
//##ModelId=4096C87201F6
CSCDP96DiagUtil::~CSCDP96DiagUtil()
{
}


//##ModelId=4092CE51024C
//##ModelId=4096C87200AC
void CSCDP96DiagUtil::dp96SetAdcMuxSelect( UINT32 psIndex, CSCDPIN96CardImp* padr )
//psIndex = which ADC input
{
    csc::UINT32 data;
    data = psIndex;
    if ( ( data ==  dpin96::CAL_FH_TO_ADCIN ) ||( data == dpin96::CAL_SH_TO_ADCIN ) ||
	 ( data ==  dpin96::CAL_FL_TO_ADCIN ) ||( data == dpin96::CAL_SL_TO_ADCIN ) ||
	 ( data ==  dpin96::MONITOR_TO_ADCIN ) ){
	//for FH, SH, FL, SL, MONITOR
	if ( padr->getFeature()->getisDD109632Dash10() ){
	    //connect PE GND to ADC GND
	    data = psIndex | dpin96::PE_GND_TO_ADC_GND;
	}
    }else{
	if ( padr->getFeature()->getisDD109632Dash10() ){
	    //connect LOCAL GND to ADC GND
	    data = psIndex | dpin96::LOCAL_GND_TO_ADC_GND;
	}
    }
   /***/
   padr->writePageDPIN96Reg( Page_IC_0,  A_ANS_ADC_IN_RLY_CNTL, data );
//   padr->hardware_Busy( HardwareBusy_ADCIN_CNTL );
   MicroSecDelay::wait(100);
}

///////////////probably won't use this!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
//##ModelId=4096C87200F2
void CSCDP96DiagUtil::dp96SetDAC( int vRefNum, csc:: UINT32 testPin, double value, double range, CSCDPIN96CardImp* padr )
{


   /***/


   switch(vRefNum){
      //testPin actually relates to grpNum without <<16 shift here
      case 0://VIH
         padr->setVIH( testPin, range, value ); break;
      case 1://VIL
         padr->setVIL( testPin, range, value ); break;
      //case 2://VTH - not supported
      //   /*padr->setVth( testPin, range, value );*/ break;
      case 2://VTT
         padr->setVIHH( testPin, range, value ); break;
      case 3://VOH
         padr->setVOH( testPin, range, value ); break;
      case 4://VOL
         padr->setVOL( testPin, range, value ); break;
      case 5://CVA_PPMU
         padr->setPPmuVHighLimit( testPin, range, value ); break;
      case 6://CVB_PPMU
         padr->setPPmuVLowLimit( testPin, range, value ); break;
      case 7://FV
         padr->setVForce( testPin, range, value ); break;
      case 8://FI
         padr->setIForce( testPin, range, value ); break;
      case 9://Clamp High
         padr->setVClampHi( testPin, range, value ); break;
      case 10://Clamp Low
         padr->setVClampLo( testPin, range, value ); break;
      default:
         break;
   }
   MicroSecDelay::wait(100);//DAC settle time
}

//##ModelId=4096C87200B7
void CSCDP96DiagUtil::dp96ConnectLoadResToCalBus( int whichConnection, CSCDPIN96CardImp* padr )
{
   /***/

   //0x54
   padr->writePageDPIN96Reg( Page_IC_0, A_ANS_ADC_CAL_RLY_CNTL, whichConnection );
   MicroSecDelay::wait(10);
}


 //##ModelId=4096C87200C2
void CSCDP96DiagUtil::dp96CloseCpuSvRelay( UINT32 testPin, CSCDPIN96CardImp* padr )
 {

   ///////////////////////////////////////////////change

   //0xC000108 - wrt 0x20 first write to sel CPU mode (SEL_RT_SV)
   padr->loadPateDataByPin( testPin, A_PE_DRV_CNTL,
                            PATE_SEL_RT_SV0_CPU_MODE );


   //0xC0001C4- wrt 0x30 now set CPU-SV high
   padr->loadPateDataByPin( testPin, A_PE_CPU_FORCE,
                            PATE_CPU_SV0_RELAY_CLOSE );

 }


//##ModelId=4096C8720124
void CSCDP96DiagUtil::dp96SetPPmuConfig( int testPin, int data, CSCDPIN96CardImp* padr )
{
   if( static_cast<csc::UINT32>(testPin) == SIG_SysAll){
     padr->loadPateDataByBrdAll( A_PE_PPMU_CFG, data );
   }
   // may need to add per pin if required later
}

//##ModelId=4096C8720119
void CSCDP96DiagUtil::dp96PPmuSetExtForce( UINT32 testPin, UINT32 data, CSCDPIN96CardImp* padr )
{

   /***/
   //0xC000188
   padr->loadPateDataByPin( testPin, A_PE_PPMU_EXT_F_S, data );
}



//##ModelId=4096C8720137
void CSCDP96DiagUtil::dp96ClosePMUGroupRelay( csc:: UINT32 testPin, CSCDPIN96CardImp* padr )
{
    UINT32 addr = A_IC_PE_GRP_SEL;

    if(( testPin >= 0 ) && ( testPin < 24 )){

	padr->writePageDPIN96Reg( Page_IC_0, addr, DP96_PMU_RELAY_CLOSE_0_23 );
    } else if(( testPin >= 24 ) && ( testPin < 48 )){
	padr->writePageDPIN96Reg( Page_IC_0, addr, DP96_PMU_RELAY_CLOSE_24_47 );
    } else if(( testPin >= 48 ) && ( testPin < 72 )){
	padr->writePageDPIN96Reg( Page_IC_0, addr, DP96_PMU_RELAY_CLOSE_48_71 );
    } else if(( testPin >= 72 ) && ( testPin < 96 )){
	padr->writePageDPIN96Reg( Page_IC_0, addr, DP96_PMU_RELAY_CLOSE_72_95 );
    }
    //  padr->hardware_Busy( HardwareBusy_ADCIN_CNTL );
}

//##ModelId=4096C8720107
void CSCDP96DiagUtil::dp96DiagReset(  UINT32 type, CSCDPIN96CardImp* padr )

{
   //0x1  IC & other chips
   //0x2  PG
   //0x4  IC chip
   //0x8  PE
   //0x10  Analog


   /***/  //          !!!!!!!!!! this needs to be fixed to ?????????
   //reset IC_RST
 //  padr->writePageDPIN96Reg( Page_IC_0, A_IC_RST, 0x1F ); //reseting all for now
    padr->writePageDPIN96Reg( Page_IC_0, A_IC_RST, type );


    // 20006-JUN-21:  Leave the driver enabled, and drive 0V using VTT as the
    // reference.
    // 1.  Set Driver mode to 1 (3-level driver with no HiZ).
    padr->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_DR_MODE_0_1);
    // 2.  Select CPU control of driver enable / disable.
    padr->loadPateDataByBrdAll( A_PE_DRV_CNTL, PATE_SEL_RT_EN_1_CPU_MODE);
    // 3.  Set CPU control value to "enable".
    padr->loadPateDataByBrdAll( A_PE_CPU_FORCE, PATE_CPU_EN_0_ENABLE);
    // 0x2000 = 0V on the VR1 range.  -1.0 <= V <= +8.0
    padr->loadPateDataByBrdAll( A_PE_LVL_VTT, 0x2000);
    // 4.  Also, enable fast HiZ mode.  Even though the driver is enabled,
    // this does help reduce ESD damage, by putting the part into a different
    // state.
    padr->loadPateDataByBrdAll( A_PE_DRV_CFG, PATE_FAST_HIZ_EN_1);

}

//##ModelId=4096C8720189
void CSCDP96DiagUtil::connectDrvToBusCpuMode( UINT32 channel, CSCDPIN96CardImp* p_adr )
{
  //0xC00188 - close Ext Force
  p_adr->loadPateDataByPin( channel, A_PE_PPMU_EXT_F_S,
                            PPMU_EN_EXT_FORCE_ENABLE );

  //0xC00108 - setup for CPU MODE
  p_adr->loadPateDataByPin( channel, A_PE_DRV_CNTL,
                            PATE_SEL_RT_SV0_CPU_MODE |
                            PATE_SEL_RT_EN_0_CPU_MODE |
                            PATE_SEL_RT_D0_CPU_MODE );
  //0xC001C4 - more setup for CPU MODE
  p_adr->loadPateDataByPin( channel, A_PE_CPU_FORCE,
                            PATE_CPU_EN_0_ENABLE |
                            PATE_CPU_D0_FORCE_HIGH |
                            PATE_CPU_SV0_RELAY_CLOSE );

}



//##ModelId=4096C872019B
void CSCDP96DiagUtil::disConnectDrvToBusCpuMode( UINT32 channel, CSCDPIN96CardImp* p_adr )
{


  //0xC00188 - close Ext Force
  p_adr->loadPateDataByPin( channel, A_PE_PPMU_EXT_F_S,
                            PPMU_EN_EXT_FORCE_DISABLE |
                            PPMU_EN_EXT_SENSE_DISABLE );


  //0xC001C4 - setup for CPU MODE
  p_adr->loadPateDataByPin( channel, A_PE_CPU_FORCE,
                            PATE_CPU_EN_0_DISABLE |
                            PATE_CPU_D0_FORCE_HIGH |  //doesn't matter
                            PATE_CPU_SV0_RELAY_OPEN );
}



 //this is per pin connection
//##ModelId=4096C87201A6
void CSCDP96DiagUtil::connectTestNCalToMonitor( UINT32 channel, CSCDPIN96CardImp* p_adr )
{
   UINT32 pin;

   //0xC0018C - test & Cal mux
   p_adr->loadPateDataByPin( channel, A_PE_PPMU_DIAG,
                             PATE_SEL_MU0_TEST_CAL );

   MicroSecDelay::wait(10);

   //0xC00180 - connect vsense
   p_adr->loadPateDataByPin( channel, A_PE_PPMU_CFG,
                             PATE_SEL_MU0_VSENSE_0 );
   MicroSecDelay::wait(10);

   //monitor must keep track of even or odd pin on PATE
   if (channel %2) {
      pin = PATE_SEL_MONITOR_1;  //odd
   }else{
      pin = PATE_SEL_MONITOR_0;  //even
   }
   //0xC001C0 - connect sel mon & mon EN
   p_adr->loadPateDataByPin( channel, A_PE_CENT_MNTR,
                             pin |
                             PATE_MONITOR_OE_ENABLE );
   MicroSecDelay::wait(10);
}

//##ModelId=4096C87201C3
void CSCDP96DiagUtil::connectMeasVtoMonitor( UINT32 channel, CSCDPIN96CardImp* p_adr )
{
   UINT32 pin;

   //0xC00180 - wrt 0x88 connect vsense
   p_adr->loadPateDataByPin( channel, A_PE_PPMU_CFG,
                             PATE_SEL_MU0_VSENSE_0 |
                             PATE_PPMU_MEAS_VOLTAGE );

   //0xC0018C - wrt 0x80 connect to meas
   p_adr->loadPateDataByPin( channel, A_PE_PPMU_DIAG,
                             PATE_SEL_MU0_DIAG_MEAS );

      //monitor must keep track of even or odd pin on PATE
   if (channel %2) {
      pin = PATE_SEL_MONITOR_1;  //0xC
   }else{
      pin = PATE_SEL_MONITOR_0;  //0x8
   }
   //0xC001C0 - connect sel mon & mon EN
   p_adr->loadPateDataByPin( channel, A_PE_CENT_MNTR,
                             pin |
                             PATE_MONITOR_OE_ENABLE );

}

//##ModelId=4096C87201D8
void CSCDP96DiagUtil::disableMonitorAllChan(  CSCDPIN96CardImp* p_adr )
{
//  p_adr->loadPateDataByBrdAll( A_PE_CENT_MNTR, SIG_SysAll );//?????fix
  for( csc::UINT32 ch = 0; ch<96; ch++){
     p_adr->loadPateDataByPin( ch, A_PE_CENT_MNTR, 2 );
  }
}

//##ModelId=40A8FA1201F5
void CSCDP96DiagUtil::resetFiFo(  CSCDPIN96CardImp* p_adr )
{
   //0x8 - BI RESET
   p_adr->writePageDPIN96Reg( Page_IC_0, A_BI_RST, 0x1 );


   //0x8 - IC RESET
   p_adr->writePageDPIN96Reg( Page_IC_0, A_IC_RST, 0x4 ); //IC reset only
}

//##ModelId=40C9C6930125
void CSCDP96DiagUtil::dp96SetAllDAC( int vRefNum,  double value, double range, CSCDPIN96CardImp* padr )
{

   for (int pin = 0; pin < 96; pin++) {

      CSCDP96DiagUtil::dp96SetDAC( vRefNum, pin,  value,  range, padr );


   }


}

//
// readVenusSensor - Read the temperature on the Venus sensor of the
//                   specified dpin channel. Perform averaging on the result
//                   with the specified numAvgs. The first call on any sensor
//                   of a DPIN will need extra setups.
//
void CSCDP96DiagUtil::readVenusSensor(CSCDPIN96CardImp *dpin,
                                      int channel, int numAvgs,
                                      double &temperature,
                                      bool setup)
{
//     if (setup)
//         dp96DiagReset(CSC::Services::DPIN96::IC_RST_GLB, dpin);

    DPIN96TempSensors(dpin).readVenusSensor(channel, numAvgs,
                                            temperature, setup);
}

//
// readPCBSensors - Read the temperature on the specified PCB dpin sensors.
//                  Perform averaging on the result with the specified
//                  numAvgs. The result will be set to -999.0 if the
//                  temperature is failed to be read.
//
void CSCDP96DiagUtil::readPCBSensor(CSCDPIN96CardImp *dpin,
                                    int sensor, int numAvgs,
                                     double &temperature)
{
    DPIN96TempSensors(dpin).readPCBSensor(sensor, numAvgs, temperature);
}
