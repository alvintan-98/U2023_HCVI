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
// Module: HsioLapisFpga.cxx
//
// Purpose: Contains HSIO Lapis HW setup.
//
// History:
//          2009/11/05 Adel Sawaya.  Rev. 1.0  Created
//
////////////////////////////////////////////////////////////////////////////////////

#include "HsioLapisFpga.hxx"

#include "HsioDcvLibrary.hxx"

void HsioLapisFpga::softReset_o(void ){

	int LA_SOFTRST_OFF             = 0x30;
	int LA_SOFTRST_ON              = 0x20;
	int  SD_RX_RESET             = 0x2;
	int LA_CDM_BISTCHK_WE             = 0x4000; // remove the cdm bist check
	int firstHsioRes = UTL_GetFirstHsioResource();

	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 

		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes; //0..255
		//	printf ("^^^^^^^^^ In HsioLapisFpga::softReset_o HSIO Chan (0~255)= %d \n", hsioInstPin);

		//turn off  RX Moon Ant Arm
		tr_write_int (LNCTRL1, currPin, 0x2, 0);
		//strobe soft reset
		tr_write_int (CMNCTL0, currPin, LA_SOFTRST_OFF, 0);
		tr_write_int (CMNCTL0, currPin, LA_SOFTRST_ON, 0);
		tr_write_int (CMNCTL0, currPin, LA_SOFTRST_OFF, 0);
		tr_write_int (SRESET, currPin, SD_RX_RESET, 0);//reset the RX Modules in the SD
		tr_write_int (LNCDMBIST, currPin, LA_CDM_BISTCHK_WE, 0);

	}
}

//This test enables BIST mode per channel on Lapis"""
void HsioLapisFpga::lvdsRXBist_o(void ){

	int LA_CDM_BIST_GEN = 0x4800;
	int RXMOON0_VALID=0x3;
	int bist_seed = 0x123;
	int firstHsioRes = UTL_GetFirstHsioResource();
 
    //Set the bist seed and enable BIST mode for each resource in Lapis
 	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 

		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes; //0..255
		//	printf ("^^^^^^^^^ In HsioLapisFpga::lvdsRXBist_o HSIO Chan (0~255)= %d \n", hsioInstPin);

		tr_write_int (LNCDMBIST, currPin, ((1 << 10) | bist_seed) | LA_CDM_BIST_GEN, 0);
	
	}

}


//This enable BIST mode per channel on lapis
void HsioLapisFpga::lvdsBist_i(void ){

	//1<<10 = 1024 or 0x400
	int bist_seed = 0x123;
	int LA_CDM_BISTCHK             = 0x5000;
	int firstHsioRes = UTL_GetFirstHsioResource();

	//Set the bist seed and enable BIST
	//mode for each resource in Lapis
	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 

		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes; //0..255
		//	printf ("^^^^^^^^^ In HsioLapisFpga::lvdsBist_i HSIO Chan (0~255)= %d \n", hsioInstPin);

		tr_write_int (LNCDMBIST, currPin, (LA_CDM_BISTCHK | (1 << 10) | bist_seed), 0);
	}
}
//This Disable BIST mode per channel on lapis
void HsioLapisFpga::stopLvdsBist_i(void ){

	int LA_CDM_BISTCHK_WE            = 0x4000;
	int firstHsioRes = UTL_GetFirstHsioResource();

	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) { 

		int32 hsioChan = currPin.GetTCResource(1);
		int32 hsioInstPin =  hsioChan - firstHsioRes; //0..255
		//	printf ("^^^^^^^^^ In HsioLapisFpga::lvdsBist_i HSIO Chan (0~255)= %d \n", hsioInstPin);

		tr_write_int (LNCDMBIST, currPin, LA_CDM_BISTCHK_WE, 0);
	}
}

void  HsioLapisFpga::lvdsBistChk_i(int chData[] ){
	
	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	int 	i=0;
	//	int chDatalen= sizeof(chData)/sizeof(chData[0]);

	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {  //Loop on pins for current slot.
		chData[i]=	tr_read_int (TPA_0,LNCDMBIST, currPin, 0);
		i++;
	}
}

HsioLapisFpga::HsioLapisFpga (EV_Pgid pg){
    m_pg = pg;
}
HsioLapisFpga::~HsioLapisFpga (void){
}
