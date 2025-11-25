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
// Module: charUtils.cxx
//
// Purpose: Contains HSIO Char HW setup.
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "charUtils.hxx"



//*************************************
//*******************    Temparature test
//*****************************************************************************************************
double	charUtils::ADCIntToVolts(int32 temperature_int32)
{
	double voltage=0.0, tempR=0.0;

	if (temperature_int32>=0x8000){
		tempR= (double) (temperature_int32 -32768);
		voltage= (tempR * 153.0e-6)-2.5;
	}
	else{
		tempR= (double) temperature_int32;
		voltage= (tempR * 153.0e-6)+2.5;
	}

	return voltage;
}

bool charUtils::testTemperature( EV_Pgid pinId)
{

	boolean testStatus = true;
	double min_temp_value = 5.0;
	double max_temp_value = 70.0;
	int slot =0;
	EV_Pgid currPin;
	double temperature;
 	char  subTestStr[128], info[128];
	StiHsio *hsio;
	int firstHsioRes = UTL_GetFirstHsioResource();

	HsioPinGroupFilter filtBySlot(pinId, 5);
	evPinIterator pinInfoBySlot(filtBySlot.DlogGroup());

	sprintf (subTestStr," Board Temperature Test (I2C)");
	tester->DLogTestSubtitle(subTestStr);

	hsio = (StiHsio *)GetIDriverPointer(TH_SLOT_HSIO);

	pinInfoBySlot.Start();
	for (currPin = pinInfoBySlot.Next(); !pinInfoBySlot.Done(); currPin = pinInfoBySlot.Next())   {  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );

		int32 hsioChan = currPin.GetTCResource(1);

		// Only test the first pin on every HSIO Slot.
		slot= getDigitalSlotNum( hsioChan);
		temperature =	hsio->ReadTemperature(slot,1);
		if (EVt_CONNECTED_TO_TESTER == FALSE)  // if simulation
			temperature = 30.0;

		testStatus &= tester->DLog(abs(-1), "HSIO Board Temp", temperature,
								   min_temp_value, max_temp_value, U_deg_C, NULL, slot, getPinNumberOnCard( hsioChan));
	}

	sprintf (subTestStr," LODI Temperature Test (ADC)");
	tester->DLogTestSubtitle(subTestStr);
	min_temp_value = 20.0;
	max_temp_value = 110.0; // for the lodi
	int LodiNum=0; // Lodi number (0~7)
	//int32 ADC_MEAS_POS_SRC_SEL_WE=0x200000; // bit 21 Write Enable
	int32 ANY_BUSY=0x80000000;
	int32 ADC_LODI0_TEMP=0x10000;// bit 16 Lodi0 temperature select, shifting this bit left will select the next LODI (0~7)
	int32 hsioInstPin = 0;  //0..255
	int32 dataToWrite=0;
	int32 tempMask32 = 0xFFFF;
	int32 errval, *errptr = &errval;
	double adcRaw_volt=0.0;
	boolean busy=true;
	int maxCount=0;
	int32 temperature_int32;
	double lsb_pvmadc=16/65536;
	double voltage=0.0, Va=0.0, Vb=0.0;
	double gain, offset;
	HsioPinGroupFilter filtByLane(pinId, 2);
	evPinIterator pinInfoByLane(filtByLane.DlogGroup());
	int32 readBPest=0;
	int32 ADCSampleNum=1024; // number of ADC samples.

	pinInfoByLane.Start();
	for (currPin = pinInfoByLane.Next(); !pinInfoByLane.Done(); currPin = pinInfoByLane.Next()){  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );

		int32 hsioChan = currPin.GetTCResource(1);
		slot= getDigitalSlotNum( hsioChan);
		int pinOnCard=getPinNumberOnCard( hsioChan); //0~31
		LodiNum=pinOnCard>>2;// lanes 0~7
		hsioInstPin =  hsioChan - firstHsioRes; //0..255
		//		setup the mux
		tr_write_int(BCHCTL, currPin, 0x3 , 0); //  Enable Channel selection by hardware control register
		tr_write_int(BCHSEL, currPin,  0x1<<pinOnCard, 0); // HW_CH_SEL
		dataToWrite=(ADC_LODI0_TEMP<<LodiNum);// | ADC_MEAS_POS_SRC_SEL_WE;
		tr_write_int(BADCMUXHI, currPin, dataToWrite, 0); // set the ADC MuX to the right Lodi
		tr_write_int(BADCMUXLO, currPin, 0x8 , 0); // Tied to Ground
		tr_write_int(BPMUMD, currPin,  0x600, 0); // Calibration bypassed on PMU_ADC measurement

		waitForBpestBusy(currPin, BPEST_ANY_BUSY);

		tr_write_int(BPMUADC, currPin, ADCSampleNum, 0); // set the number of samples

		if (EVt_CONNECTED_TO_TESTER == FALSE){  // if simulation
			temperature_int32= 0xf600; // 2v
			busy=false;
		}
		else{
			busy= !waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			temperature_int32 = tr_read_int(TPA_0, BPMUADC, currPin, errptr); // read the instruction
		}

		voltage= ADCIntToVolts(temperature_int32);

		sprintf (info," LODI  Temp. BPMUADC=0x%x, Voltage=%2.4f", temperature_int32, voltage);

		gain = -242.72;
		offset = 571.12;
		temperature = (voltage * gain) + offset ;
		// We are seeing a 750 uS to 1mS delay on the datalogging.
			if (busy){
			testStatus &= tester->DLog(abs(-1-50), info, temperature,
									   min_temp_value, max_temp_value, U_deg_C, " *The ADC is busy doing measurement", slot, getPinNumberOnCard( hsioChan));
		}
		else{
			testStatus &= tester->DLog(abs(-1-50), info, temperature,
									   min_temp_value, max_temp_value, U_deg_C, NULL, slot, getPinNumberOnCard( hsioChan));
		}


	}
	min_temp_value = 25.0; // for the Pluto
	max_temp_value = 135.0; // for the Pluto

	HsioPinGroupFilter filtByPluto(pinId, 3);
	evPinIterator pinInfoByPluto(filtByPluto.DlogGroup());

	int32 ADC_PMU0_TEMP=0x1000;// bit 12 PLuto0 (PPMU) temperature select, shifting this bit left will select the next Pluto (0~3)
	int PlutoNum=0;

	//Get an alternate measurement of the Pluto Temperature.
	//It's two separate measurements, so is less dependant on ADC cal and ground reference issues.

	sprintf (subTestStr," PLUTO(PPMU) Temperature Test (ADC) Alt Meas");
	tester->DLogTestSubtitle(subTestStr);

		pinInfoByPluto.Start();
	for (currPin = pinInfoByPluto.Next(); !pinInfoByPluto.Done(); currPin = pinInfoByPluto.Next()){  //Check group.
		if (tr_sp->reset_flag != EVs_RUN_MODE)
			return( DcvHalted );

		int32 hsioChan = currPin.GetTCResource(1);

		slot= getDigitalSlotNum( hsioChan);
		int pinOnCard=getPinNumberOnCard( hsioChan); //0~31
		PlutoNum= pinOnCard>>3; //0~3
		hsioInstPin =  hsioChan - firstHsioRes; //0..255

		tr_write_int(BCHCTL, currPin, 0x3 , 0); //  Enable Channel selection by hardware control register
		tr_write_int(BCHSEL, currPin,  0x1<<pinOnCard, 0); // HW CH SEL
		tr_write_int(BADCMUXHI, currPin, 0x4, 0); // connects ADC to pmu monitor output
		tr_write_int(BADCMUXLO, currPin, 0x8 , 0); //connects instrument gnd to monitor output

		tr_write_int(BPMUMON, currPin,0x600 , 0); //BI_PMU_SEL_MON_OE, Select between EXT_MON_OE  orCPU_MON_EN
		tr_write_int(BPMUMD, currPin,  0x600, 0); // Calibration bypassed on PMU_ADC measurement
		WaitWithSlotWrite(1000, slot);// wait 1mS for settling	

		//~~~~~~ Meas Va  ~~~~~~~~~//
		tr_write_int(BPMUCHDIAG, currPin,  0x7A, 0);  //Va-Tj |  BI_PMU_SEL_MU_DIAG
		WaitWithSlotWrite(1000, slot);// wait 1mS for settling	

		waitForBpestBusy(currPin, BPEST_ANY_BUSY);

		tr_write_int(BPMUADC, currPin, ADCSampleNum, 0); // set the number of samples
		if (EVt_CONNECTED_TO_TESTER == FALSE){  // if simulation
			temperature_int32= 0xfad6; //2.31v
			busy=false;
		}
		else{
			busy= !waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			temperature_int32 = tr_read_int(TPA_0, BPMUADC, currPin, errptr); // read the ADC Meas
		}
		Va= ADCIntToVolts(temperature_int32);
		sprintf (info," PLUTO(PPMU) AltVa. BPMUADC=0x%x, VoltageA=%2.4f", temperature_int32, Va);
		testStatus &= 	tester->DLog(abs(-1-200),  info, Va,
									1.2 , 4.5, U_V, NULL, slot, getPinNumberOnCard( hsioChan));

		//~~~~~~ Meas Vb  ~~~~~~~~~//
		tr_write_int(BPMUCHDIAG, currPin,  0x7B, 0); //Vb-Tj |  BI_PMU_SEL_MU_DIAG
		WaitWithSlotWrite(1000, slot);// wait 1mS for settling	

		waitForBpestBusy(currPin, BPEST_ANY_BUSY);

		tr_write_int(BPMUADC, currPin, ADCSampleNum, 0); // set the number of samples
		if (EVt_CONNECTED_TO_TESTER == FALSE){  // if simulation
			temperature_int32= 0xf6c6; //2.15v
			busy=false;
		}
		else{
			busy |= !waitForBpestBusy(currPin, BPEST_ANY_BUSY);
			temperature_int32 = tr_read_int(TPA_0, BPMUADC, currPin, errptr); // read the ADC Meas
		}
		Vb= ADCIntToVolts(temperature_int32);
		sprintf (info," PLUTO(PPMU) AltVb. BPMUADC=0x%x, Voltageb=%2.4f", temperature_int32, Vb);
		testStatus &= 	tester->DLog(abs(-1-300),  info, Vb,
									1.2 , 4.5, U_V, NULL, slot, getPinNumberOnCard( hsioChan));



		sprintf (info," PLUTO(PPMU) Temp Alt. VoltageA=%2.4f, VoltageB=%2.4f", Va, Vb);
				temperature = (Va-Vb)*1637 -221;

		if (busy){
			testStatus &= tester->DLog(abs(-1-400), info, temperature,
									   min_temp_value, max_temp_value, U_deg_C, " *The ADC is busy doing measurement On Va/Vb", slot, getPinNumberOnCard( hsioChan));
		}
		else{
			testStatus &= tester->DLog( abs(-1-400), info, temperature,
										min_temp_value, max_temp_value, U_deg_C, NULL, slot, getPinNumberOnCard( hsioChan));
		}
		tr_write_int(BCHCTL, currPin, 0x2 , 0); //  Disable Channel selection by hardware control register
	}


        return testStatus ;
}


/****
void charUtils::lvdsBistClr_o(void ){

	int BF_BIST_GEN = 11;
	int BF_BIST_GEN_WE = 12;
	//int SD_RST_CTRL_All = 0x7ff; // reset all of the following
	//SD_SDRAM_RESET | SD_TX_PLOG_RESET | SD_RX_DLOG_RESET | SD_RX_DATA_PATH_RESET | SD_TX_DATA_PATH_RESET:
    // | SD_EYEMASK_RESET | SD_TX_MOON_RESET | SD_TRACK_RESET | SD_OOB_RESET | SD_RX_PS_RESET | SD_TX_PS_RESET:


 // Clear bist generation per channel
	tr_write_int (SRXBSTCTL, m_pg,  (0 << BF_BIST_GEN) | (1<<BF_BIST_GEN_WE), 0);//fmt4
	//reg.write(D6436o.Brundle_Fly.BF_BIST_CONTROL, 0 << BF_BIST_GEN);


	//tr_write_int (SRSTCTL, m_pg, 0, 0);//fmt16
	//tr_write_int (SRSTCTL, m_pg, SD_RST_CTRL_All, 0);//fmt16
	int SOFTRST_N=0x30;
	tr_write_int (CMNCTL0, m_pg, SOFTRST_N, 0);//fmt16

	//   reg.write(D6436o.Brundle_Fly.BF_RESET_CONTROL,
	//          D6436o.Brundle_Fly.BF_RESET_CONTROL_BF_AC_CAL_RESET_WE_MASK |
	//          D6436o.Brundle_Fly.BF_RESET_CONTROL_BF_AC_CAL_RESET_N_MASK |
	//          D6436o.Brundle_Fly.BF_RESET_CONTROL_BF_UI_RESET_WE_MASK |
	//          D6436o.Brundle_Fly.BF_RESET_CONTROL_BF_UI_RESET_N_MASK |
	//            .......

}

 //check SD for bist error
void  charUtils::lvdsBistCheck_o( int chData[]){

	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	int 	i=0;
	pinInfo.Start();
	//int chDatalen= sizeof(chData)/sizeof(chData[0]);
 //Loop on pins for current slot.
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {
		//read = reg.read(D6436o.Brundle_Fly.BF_BIST_CONTROL);
		chData[i]=	tr_read_int (TPA_0,SRXBSTCTL, currPin, 0); //fmt4
		i++;
	}
}

// Reads and returns BF valid detection
int charUtils::linkStatus_o(EV_Pgid currPin ){
	int valid=0;
	int SD_RX_LAPIS_VALID=14;

	//valid = (reg.read(D6436o.Brundle_Fly.BF_LAUNCH_STATUS) >> BF_LAPIS_VALID_0) & 0x3;
	valid = tr_read_int (TPA_0,SRXLNCHST, currPin, 0);//fmt04
	return	valid;
}

void charUtils::lvdsBist_o( ){
	int bist_seed = 0x123;
	int BF_BIST_GEN=11;
	int BF_BIST_SEED_LO=0x400; //Write enable
	int SD_RX_DATA_PATH_RESET=7;

		//	reg.write(D6436o.Brundle_Fly.BF_BIST_CONTROL,bist_seed << BF_BIST_SEED_LO | 0 << BF_BIST_GEN );
		tr_write_int (SRXBSTCTL,m_pg,  (bist_seed | BF_BIST_SEED_LO) | (2 << BF_BIST_GEN), 0);//fmt16
		//reg.write(D6436o.Brundle_Fly.BF_RESET_CONTROL,(0 << BF_RX_DATA_RESET_N | 1 << BF_RX_DATA_RESET_WE));
	//	reg.write(D6436o.Brundle_Fly.BF_RESET_CONTROL,(1 << BF_RX_DATA_RESET_N | 1 << BF_RX_DATA_RESET_WE));

	//	tr_write_int (SRSTCTL, m_pg,  1<<SD_RX_DATA_PATH_RESET, 0);//fmt16

		tr_write_int (SRXBSTCTL, m_pg,  (bist_seed | BF_BIST_SEED_LO) | (3 << BF_BIST_GEN), 0);//fmt16; Start Bist


}

// Check Home Keep Alive per BF. If any BF not ready, returns false
boolean charUtils::checkHka_o(){
	evPinIterator pinInfo(m_pg);
	EV_Pgid currPin;
	int chk1 = 0;
	int chk2 = 0;
	int count;
	int SD_RX_SEGMGR_STATE=0xE;
	int SD_RX_SEGMGR_STATE_keepAlive=2;
	//int keepAlive=1;
	boolean ready = false;
	int SD_RX_READY_FOR_LAUNCH =0x1;

	pinInfo.Start();
	for (currPin = pinInfo.Next(); !pinInfo.Done(); currPin = pinInfo.Next()) {
		ready = false;
		for (count = 100; (!ready) && (count > 0); count--){
			//	chk1 = reg.read(D6436o.Brundle_Fly.BF_LAUNCH_STATUS) & D6436o.Brundle_Fly.BF_LAUNCH_STATUS_BF_DOMAIN_ALIGN_STATE_P_MASK;
			chk1=tr_read_int (TPA_0, SRXLNCHST, currPin, 0) & SD_RX_READY_FOR_LAUNCH;  //fmt04

			//	chk2 = reg.read(D6436o.Brundle_Fly.BF_LAUNCH_STATUS) &  D6436o.Brundle_Fly.BF_LAUNCH_STATUS_BF_HKA_P_MASK;
			chk1=((tr_read_int (TPA_0, SRXLNCHST, currPin, 0) & SD_RX_SEGMGR_STATE) == SD_RX_SEGMGR_STATE_keepAlive)? 0:1;  //fmt04

			if ((chk1 > 0) && (chk2 > 0))
				ready = true;
		}
	}
	return ready;
}

// Adjust LVDS Phase Request for a given resource.
// return true if there is an error.
boolean charUtils::lvds90PhaseSetByRsrc_o( EV_Pgid pg, int phase){

	int done = 0;
	int rb = 0;
	int count, phase_rb, overflow;
	int SD_RX_PHASE_REQUEST=12;
	int SD_RX_PHASE_REQUEST_WE=0x200000; //bit21
	int SD_RX_PHASE_REQUEST_Mask=0x1FF000;
	int SD_RX_DCM_PHASE_VALID=0x400000;//bit22
	int SD_RX_DCM_OVERFLOW=0x800000;//bit23

	//	reg.write(D6436o.Brundle_Fly.BF_CLOCK_CONTROL, D6436o.Brundle_Fly.BF_CLOCK_CONTROL_BF_PHASE_REQUEST_WE_MASK |
	//           ((phase << BF_PHASE_REQUEST_LO) &  D6436o.Brundle_Fly.BF_CLOCK_CONTROL_BF_PHASE_REQUEST_MASK));
	tr_write_int (SDCMCSR, pg, SD_RX_PHASE_REQUEST_WE | ((phase<<SD_RX_PHASE_REQUEST) & SD_RX_PHASE_REQUEST_Mask), 0);//fmt16

	for (count = 100; (done == 0) && (count > 0); count--){
		//rb = reg.read(D6436o.Brundle_Fly.BF_CLOCK_STATUS);
		//done = rb & D6436o.Brundle_Fly.BF_CLOCK_STATUS_BF_DCM_PHASE_VALID_P_MASK;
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

void charUtils::clearBist_i(void ){
	int DF_BIST_GEN= 11;
	int DF_BIST_GEN_WE= 12;
	int SD_SDRAM_BIST_START= 3;

	tr_write_int (STXBSTCTL, m_pg, (0 << DF_BIST_GEN) | (1<<DF_BIST_GEN_WE) , 0);//fmt4
	//	reg.write(D6436i.Data_Format.DF_BIST_CONTROL, 0 << DF_BIST_GEN );

	tr_write_int (SSDRBEA, m_pg, 0 <<SD_SDRAM_BIST_START , 0);//fmt16
	//reg.write(D6436i.Data_Format.DF_GENERAL_CONTROL, (0 << DF_BIST_START | 1 << DF_BIST_START_WE));

}

void charUtils::softReset_i(void ){

	//int SD_RST_CTRL_All = 0x7ff; // reset all of the following
	//SD_SDRAM_RESET | SD_TX_PLOG_RESET | SD_RX_DLOG_RESET | SD_RX_DATA_PATH_RESET | SD_TX_DATA_PATH_RESET:
    // | SD_EYEMASK_RESET | SD_TX_MOON_RESET | SD_TRACK_RESET | SD_OOB_RESET | SD_RX_PS_RESET | SD_TX_PS_RESET:

	//tr_write_int (SRSTCTL, m_pg, 0, 0);//fmt16
	//tr_write_int (SRSTCTL, m_pg, SD_RST_CTRL_All, 0);//fmt16
	int SOFTRST_N=0x30;
	tr_write_int (CMNCTL0, m_pg, SOFTRST_N, 0);//fmt16

	//   reg.write(D6436o.Brundle_Fly.BF_RESET_CONTROL,
	//          D6436o.Brundle_Fly.BF_RESET_CONTROL_BF_AC_CAL_RESET_WE_MASK |
	//          D6436o.Brundle_Fly.BF_RESET_CONTROL_BF_AC_CAL_RESET_N_MASK |
	//          D6436o.Brundle_Fly.BF_RESET_CONTROL_BF_UI_RESET_WE_MASK |
	//          D6436o.Brundle_Fly.BF_RESET_CONTROL_BF_UI_RESET_N_MASK |
	//            .......

}
void charUtils::dfLvdsBist_i(){
	int bist_seed=0x123;
	int DF_BIST_SEED_LO=0;
	int SD_TX_BIST_SEED_WE=10;
	int DF_BIST_GEN= 11;
	int DF_BIST_GEN_WE= 12;

	tr_write_int (STXBSTCTL, m_pg, (bist_seed << DF_BIST_GEN) | (1 << SD_TX_BIST_SEED_WE) | (1<<DF_BIST_GEN_WE) | (0<<DF_BIST_GEN) , 0);//fmt4
	tr_write_int (STXBSTCTL, m_pg, (bist_seed << DF_BIST_GEN) | (1 << SD_TX_BIST_SEED_WE) | (1<<DF_BIST_GEN_WE) | (1<<DF_BIST_GEN) , 0);//fmt4

	//reg.write(D6436i.Data_Format.DF_BIST_CONTROL, bist_seed << DF_BIST_SEED_LO | 0 << DF_BIST_GEN );
	//reg.write(D6436i.Data_Format.DF_BIST_CONTROL,bist_seed << DF_BIST_SEED_LO | 1 << DF_BIST_GEN );
}

boolean charUtils::lvds90PhaseSetByRsrc_i( EV_Pgid pg, int phase){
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
*/

charUtils::charUtils (EV_Pgid pgtx, EV_Pgid pgrx){
 //This pin group should contain only 4 resources per slot. These 4 resources should cover the 4 strobe channels on the slot.
    m_pgtx = pgtx; // one slot worth of pins
    m_pgrx = pgrx; // one slot worth of pins
}
charUtils::~charUtils (void){
}
