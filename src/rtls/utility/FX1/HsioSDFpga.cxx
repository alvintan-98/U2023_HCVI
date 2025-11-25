////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: HsioSDFpga.cxx
//
// Purpose: Contains HSIO Lapis HW setup.
//
// History:
//          2009/11/06 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HsioSDFpga.hxx"
#include <DiagHwAccess.hxx>           // For tr_write_int()
#include "evIterator.hxx"			// pg iterator
#include "IDrivers.h"          // For Sti Instrument pointers

StiHsio*         hsio; // for delays

void HsioSDFpga::lvdsBistClr_o(void ){

	int BF_BIST_GEN = 11;
	int BF_BIST_GEN_WE = 12;
	int SOFTRST_N=0x30;
	int RXBIST_ERROR_CLEAR=0x4000;

	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();

	//Loop on pins for current slot.
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 
		// Clear bist generation per channel
		tr_write_int (SRXBSTCTL, currPin,   (1<<BF_BIST_GEN_WE)| RXBIST_ERROR_CLEAR, 0);//fmt4
		
		hsio->WaituSec(200); //wait 0.2mS
	}
}

 //check SD for bist error
void  HsioSDFpga::lvdsBistCheck_o( int chData[]){
	
	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	int 	i=0;
	pinInfo.Start();

 //Loop on pins for current slot.
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 
		chData[i]=	tr_read_int (TPA_0,SRXBSTCTL, currPin, 0); //fmt4
		i++;
	}
}

// Reads and returns BF valid detection
int HsioSDFpga::linkStatus_o(EV_Pgid currPin ){
	int valid=0;
	int SD_RX_LAPIS_VALID=14;

	valid = tr_read_int (TPA_0,SRXLNCHST, currPin, 0);//fmt04
	return	valid;
}

void HsioSDFpga::lvdsBist_o( void){
	int bist_seed = 0x123;
	int BF_BIST_CHK=11;
	int BF_BIST_SEED_LO=0x400; //Write enable
	int SD_RX_DATA_PATH_RESET=7;

	
	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();

	//Loop on pins for current slot.
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 

		tr_write_int (SRXBSTCTL,currPin,  (bist_seed | BF_BIST_SEED_LO) | (2 << BF_BIST_CHK), 0);//fmt4	
		tr_write_int (SRXBSTCTL, currPin, (bist_seed | BF_BIST_SEED_LO) | (3 << BF_BIST_CHK), 0);//fmt16; // setup bist check in SD
	}

}

// Adjust LVDS Phase Request for a given resource. 
// return true if there is an error.
boolean HsioSDFpga::lvds90PhaseSetByRsrc_o( EV_Pgid pg, int phase){

	int done = 0;
	int rb = 0;
	int count, phase_rb, overflow;
	int SD_RX_PHASE_REQUEST=12;
	int SD_RX_PHASE_REQUEST_WE=0x200000; //bit21
	int SD_RX_PHASE_REQUEST_Mask=0x1FF000;
	int SD_RX_DCM_PHASE_VALID=0x400000;//bit22
	int SD_RX_DCM_OVERFLOW=0x800000;//bit23
	
	tr_write_int (SDCMCSR, pg, SD_RX_PHASE_REQUEST_WE | ((phase<<SD_RX_PHASE_REQUEST) & SD_RX_PHASE_REQUEST_Mask), 0);//fmt16	
	
	for (count = 100; (done == 0) && (count > 0); count--){
		rb =tr_read_int (TPA_0, SDCMCSR, pg, 0) ;  //dummy read to flush the fifo and make sure we don't read too early (I think).
		hsio->WaituSec(100); //wait
		rb =tr_read_int (TPA_0, SDCMCSR, pg, 0) ;  //fmt16
		done = rb & SD_RX_DCM_PHASE_VALID;
	}
	overflow = rb & SD_RX_DCM_OVERFLOW ;
	phase_rb = (rb &SD_RX_PHASE_REQUEST_Mask ) >> SD_RX_PHASE_REQUEST;

	if ((count == 0) || (overflow > 0) || (phase_rb != phase))
		return true;
	else
		return false;
}

void HsioSDFpga::clearBist_i(void ){

	int DF_BIST_GEN_STRT_WE= 0x5000;
	int SD_SDRAM_BIST_START= 3;


	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 

		tr_write_int (STXBSTCTL, currPin, DF_BIST_GEN_STRT_WE , 0);//fmt4
	}
}

void HsioSDFpga::softReset_i(void ){

	int SOFTRST_N=0x30;
	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 

		int32 hsioChan = currPin.GetTCResource(1);
		UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
		int slot, dPin;
		utl->GetSlotAndChannel(hsioChan, slot, dPin);
		dPin++; // Hsio is dlogging channel 1 based
		
		hsio->WaituSec(200); //wait 200uS

		tr_write_int (CMNCTL0, currPin, SOFTRST_N, 0);//fmt16
		tr_write_int (CMNCTL0, currPin, 0x20 ,0);//fmt16
		tr_write_int (CMNCTL0, currPin, SOFTRST_N, 0);//fmt16

		hsio->WaituSec(200); //wait 200uS

		tr_write_int (SCLOCKCSR, currPin, 0x3, 0);//fmt16. SD SYSCLOCK DCM RESET
		tr_write_int (SCLOCKCSR, currPin, 0x40, 0);//fmt16. SD SYSCLOCK DET Out of RESET

		// polling for the sysclock if it is running before taking it out of reset.
		int SYS_CLOCK_DET=0x10;
		int count=0, done=0, rb;
		for (count = 100; (done == 0) && (count > 0); count--){
			rb =tr_read_int (TPA_0, SCLOCKCSR, currPin, 0) ;  //dummy read to flush the fifo and make sure we don't read too early (I think).
			hsio->WaituSec(100); //wait 100uS
			rb =tr_read_int (TPA_0, SCLOCKCSR, currPin, 0) ;  //fmt16
			done = rb & SYS_CLOCK_DET;
		}
		if ((count == 0) || (done== 0) )
			printf ("^^^^^^^^^ In HsioSDFpga::softReset_i  Polling for SYSClock DET HSIO Slot= %d, Chan= %d; SCLOCKCSR= 0x%x \n", slot, dPin, rb);
				
		tr_write_int (SCLOCKCSR, currPin, 0xA, 0);//fmt16. SD SYSCLOCK DCM and RX Out of RESET
		done=0;

	for (count = 100; (done == 0) && (count > 0); count--){
		rb =tr_read_int (TPA_0, SCLOCKCSR, currPin, 0) ;  //dummy read to flush the fifo and make sure we don't read too early (I think).
		hsio->WaituSec(100); //wait 100uS
		rb =tr_read_int (TPA_0, SCLOCKCSR, currPin, 0) ;  //fmt16
		done = rb & SYS_CLOCK_DET; //DCMDetect
	}
	if ((count == 0) || (done== 0) )
		printf ("^^^^^^^^^ In HsioSDFpga::softReset_i (2)  Polling for SYSClock DET HSIO Slot= %d, Chan= %d; SCLOCKCSR= 0x%x \n", slot, dPin, rb);

	done=0;	
	int 	SD_TX_SYSCLK_DCM_LOCK=0x1, SD_TX_SYSCLK90_DCM_LOCK=0x8;
	for (count = 100; (done == 0) && (count > 0); count--){
		rb =tr_read_int (TPA_0, SDCMST, currPin, 0) ;  //dummy read to flush the fifo and make sure we don't read too early (I think).
		hsio->WaituSec(100); //wait 100uS
		rb =tr_read_int (TPA_0, SDCMST, currPin, 0) ;  //fmt16
		done = ((rb &(SD_TX_SYSCLK_DCM_LOCK|SD_TX_SYSCLK90_DCM_LOCK))==0x9)? 1:0 ; //SYSClock and SYSClock90 DCM LOCK
	}
	if ((count == 0) || (done== 0) )
		printf ("^^^^^^^^^ In HsioSDFpga::softReset_i (3)  Polling for SYSClock STAT DCM LOCK HSIO Slot= %d, Chan= %d; SDCMST= 0x%x \n", slot, dPin, rb);
	}
}

void HsioSDFpga::dfLvdsBist_i(void){
	int bist_seed=0x123;
	int DF_BIST_SEED_LO=0;
	int SD_TX_BIST_SEED_WE=0x400;
	int DF_BIST_GEN= 0x800;
	int DF_BIST_STRT= 0x2000;
	int DF_BIST_GEN_WE= 0x1000;
	int DF_BIST_STRT_WE= 0x4000;

	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 

		tr_write_int (STXBSTCTL, currPin, (bist_seed | SD_TX_BIST_SEED_WE) | (0 | DF_BIST_GEN_WE ), 0);//fmt4
		tr_write_int (STXBSTCTL, currPin,(bist_seed | SD_TX_BIST_SEED_WE) | (0 | DF_BIST_STRT_WE)  , 0);//fmt4
		tr_write_int (STXBSTCTL, currPin,(bist_seed | SD_TX_BIST_SEED_WE) | (DF_BIST_GEN | DF_BIST_GEN_WE)  , 0);//fmt4
	}

	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 
		tr_write_int (STXBSTCTL, currPin,(bist_seed | SD_TX_BIST_SEED_WE) | (DF_BIST_STRT | DF_BIST_STRT_WE)  , 0);//fmt4
	}

}

boolean HsioSDFpga::lvds90PhaseSetByRsrc_i( EV_Pgid pg, int phase){
	int done = 0;
	int rb = 0;
	int count, phase_rb, overflow;
	int SD_TX_PHASE_REQUEST=0;// bit0
	int SD_TX_PHASE_REQUEST_WE=0x200; //bit9
	int SD_TX_PHASE_REQUEST_Mask=0x1FF;
	int SD_TX_DCM_PHASE_VALID=0x400;//bit10
	int SD_TX_DCM_OVERFLOW=0x800;//bit11

	tr_write_int (SDCMCSR, pg, SD_TX_PHASE_REQUEST_WE | ((phase<<SD_TX_PHASE_REQUEST) & SD_TX_PHASE_REQUEST_Mask), 0);//fmt16	
	
	for (count = 100; (done == 0) && (count > 0); count--){
		rb =tr_read_int (TPA_0, SDCMCSR, pg, 0) ;  //dummy read to flush the fifo and make sure we don't read too early (I think).
		hsio->WaituSec(10); //wait 10uS
		rb =tr_read_int (TPA_0, SDCMCSR, pg, 0) ;  //fmt16
		done = rb & SD_TX_DCM_PHASE_VALID;
	}
	overflow = rb & SD_TX_DCM_OVERFLOW ;
	phase_rb = (rb &SD_TX_PHASE_REQUEST_Mask ) >> SD_TX_PHASE_REQUEST;

	if ((count == 0) || (overflow > 0) || (phase_rb != phase))
		return true;
	else
		return false;

}

HsioSDFpga::HsioSDFpga (EV_Pgid pg){
 //This pin group should contain only 4 resources per slot. These 4 resources should cover the 4 strobe channels on the slot.
    m_pg = pg; // one slot worth of pins
}
HsioSDFpga::~HsioSDFpga (void){
}
