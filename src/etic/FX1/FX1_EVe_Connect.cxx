/****************************************************************************
    Created:   Rajshri Kumar

    Module:    FX1_EVe_Connect.cxx

    Description:

    History:
    
******************************************************************************/

#include <tpa_context.h>
#include <rtts_macros.h>
#include <etic/EVe_Connect.hxx>
#include <ev_TM_vi.hxx>

void eve_connect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay);
void eve_disconnect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay);
tr_error_codes_t eve_get_connect(const EV_Pgid& pin_def, ev_RTLS_relays& relay_cntl, float delay);
extern void eve_GetCPMUs(EV_Pgid PinDef, evTestCh *cpmu_list, unsigned short *chan_num);

void EVe_Connect::
Execute()
{
    if (Action == VALIDATE)
    {

        Region_Timer rt( "EVe_Connect::Execute -- VALIDATE", __FILE__, __LINE__, this );
	RTTS_TRACE0(TR_CONNECT,"EVe_Connect::Execute-VALIDATE");

        ev_dcref_setup_t setup;

        while ((!TCSetupReqDone) && (!ev_tpa_pause_flag)) {
      
            if (TCSetupNum != -1) {
    
                ev_dcref_setup_t tc_setup;
                ev_conf.GetDCRefSetup (TCSetupNum, tc_setup);
    
                setup.force_range   = tc_setup.force_range;
                setup.force_unit    = tc_setup.force_unit;
    
                TCSetupNum = -1;   // reset tester channel number flag
    
                Data.Send ((void *) &setup, sizeof (setup));
    
                Data.WaitTillReceived();
            }
        }
    }
    if (Action == CONNECT)
    {
        Region_Timer rt( "EVe_Connect::Execute -- CONNECT", __FILE__, __LINE__,
  			this );
	RTTS_TRACE3(TR_CONNECT,"EVe_Connect::Execute-CONNECT(%d, 0x%x, %f)", (int)PinDef, RelayCntl, Delay);

	eve_connect(PinDef, RelayCntl, Delay);

	RTTS_TRACE0(TR_CONNECT,"EVe_Connect::Execute-CONNECT complete");
    }
    else if (Action == DISCONNECT)
    {
       Region_Timer rt( "EVe_Connect::Execute -- DISCONNECT", __FILE__,
			__LINE__, this );
	RTTS_TRACE3(TR_DISCONNECT,"EVe_Connect::Execute-DISCONNECT(%d, 0x%x, %f)",
		    (int)PinDef, RelayCntl, Delay);

	eve_disconnect(PinDef, RelayCntl, Delay);

	RTTS_TRACE0(TR_DISCONNECT,"EVe_Connect::Execute-DISCONNECT complete");
    }
    else if (Action == GETCONNECT)
    {
       Region_Timer rt( "EVe_Connect::Execute -- GET CONNECT", __FILE__,
			__LINE__, this );
	RTTS_TRACE3(TR_CONNECT,"EVe_Connect::Execute-GETCONNECT(%d, 0x%x, 0x%X)", (int)PinDef, &RelayCntl, &Delay);

	Error = eve_get_connect(PinDef, RelayCntl, Delay);

	RTTS_TRACE0(TR_CONNECT,"EVe_Connect::Execute-GETCONNECT complete");
    }
}

void eve_connect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay)
{
   Region_Timer rt( "eve_connect", __FILE__, __LINE__, 0 );

    RTTS_TRACE3(TR_CONNECT,"eve_connect(%d, %d, %f)", (int)pin_def, relay_cntl, delay);

    int32 perly_word = 0;
    int32 pecal_word = 0;
    evTestCh cpmu_list[MAX_CPMU];
    ev_VISettings abus;
    unsigned short chan_num = 0;
    
    if (ev_conf.HasPinAttr(pin_def, evAttr_PECFX)){	    
	
	evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter

	if (relay_cntl & PMU_RELAY) {
	    pecal_word |= EVr_PMU_RELAY_ON;
	    perly_word |= EVr_CAL_RELAY_ON;      /* BUS relay */
	}
	
	if (relay_cntl & MEAS_RELAY)
	    perly_word |= EVr_MEAS_RELAY_ON;
	
	if (relay_cntl & PPMU_RELAY)
	    perly_word |= EVr_PPMU_RELAY_ON;   
	
	if (relay_cntl & DCL_RELAY)
	    perly_word |=  EVr_DUT_RELAY_ON;
	
	if (relay_cntl & MEAS_KELVIN) // Use MEAS_KELVIN to connect to DVM
	    EVe_TH_Matrix(EVe_DVMConnect, pin_def, EVe_DPSZeroOhm);
	
	if (((relay_cntl & PMU) == PMU) || ((relay_cntl & ADC) == ADC)) {
	    //connect ovi as CPMU to analog bus 
	    abus.AbusMode = ev_VISettings::ABUS_ON;
	    eve_GetCPMUs(pin_def, cpmu_list, &chan_num);
	    ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
	    ev_delay (1.0e-3);
	}
	
	if ((relay_cntl & ABUS1) == ABUS1){
	    perly_word |=  (EVr_MEAS_RELAY_ON | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_PMU_RELAY_ON;
	}
	
	if ((relay_cntl & ABUS3) == ABUS3){
	    perly_word |=  (EVr_MEAS_RELAY_ON | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_ABUS3_RELAY_ON;
	}
	
	if ((relay_cntl & CALBUSHI) == CALBUSHI){
	    perly_word |= (EVr_MEAS_RELAY_ON | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_CALBUS_HI_RELAY_ON;
	}
	
	if (pecal_word != 0)
	    evWrite (PECAL, pin_def, pecal_word);
	
	if (perly_word != 0)
	    evWrite (PERLY, pin_def, perly_word);
	
	if((relay_cntl & DC_REF) == DC_REF){
	    evTestCh Channel = 0;
	    int Pin = 0;
	    TPAPinIterator PinLoop(pin_def);
	    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
		TPASinglePinIterator SLoop(Pin);
		while((Channel = SLoop.Next()) != TR_NULL_PIN){
		    if(Channel < MAX_TESTER_PINS){ // PPMU pins
			if(cxt -> used_dc_ref_tch [Channel]){
			    evWrite(PERLY, Channel, (EVr_PPMU_RELAY_ON | EVr_MEAS_RELAY_ON)); //Close PPMU and MEAS RELAY
			    int32 pprng_value = evReg.Read (PPMUCR, Channel);
			    if(!(pprng_value & EVr_PPMU_VFORCE_BIT)) { // Force Voltage Mode
				int32 hiZ_val = evRead (PPMUCR, Channel, hiZ_val);
				if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
				    evWrite (PERLY, Channel, EVr_PPMU_RELAY_OFF);
				    ev_delay (200e-6);
				    evWrite (PPMUCR, Channel, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
				    evWrite (PPMUCR, Channel, EVr_PPMU_ENABLE);//gate on PPMU
				    ev_delay (10e-3);			 
				}
			    }
			    else{ // Force Current Mode			   
				int32 perly_val = evRead (PERLY, Channel, perly_val);
				if ((perly_val & EVr_MEAS_RELAY_MASK) == 0) {
				    evWrite (PERLY, Channel, EVr_MEAS_RELAY_ON);
				    ev_delay (500e-6);
				}
				
				if((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK)
				    evWrite (PERLY, Channel, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			    }
			}//if(cxt -> used_dc_ref_tch [Channel]){
		    }
		    else{ // for OVI/HCOVI/VI16
			ev_VISettings vis;
			evTestCh   vi_chan_list[2];
			vi_chan_list[0] = Channel;
			vis.Gate = ev_VISettings::GATE_ON;
			vis.ConnectMode = ev_VISettings::REMOTE;
			ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis, NULL, FALSE);
		    }
		}
	    }
	}
	
    }

    if (ev_conf.HasPinAttr(pin_def, evAttr_PECHV)) {	    
	
	evTestChAttrFilter HV_Filter (evAttr_PECHV); // Set the PECHV filter

	if (relay_cntl & PMU_RELAY) {
	    pecal_word |= EVr_PMU_RELAY_ON;
	    perly_word |= EVr_CAL_RELAY_ON;      /* BUS relay */
	}
	
 	if (relay_cntl & MEAS_RELAY)    
 	    perly_word |= EVr_MEAS_RELAY_ON;
	
	if (relay_cntl & PPMU_RELAY)
	    perly_word |= EVr_PPMU_RELAY_ON;   
	
	if (relay_cntl & DCL_RELAY)
	    perly_word |=  EVr_DUT_RELAY_ON;	
	
	if (((relay_cntl & PMU) == PMU) || ((relay_cntl & ADC) == ADC)) {
	    //connect ovi as CPMU to analog bus 
	    abus.AbusMode = ev_VISettings::ABUS_ON;
	    eve_GetCPMUs(pin_def, cpmu_list, &chan_num);
	    ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
	    ev_delay (1.0e-3);
	}
	
	if ((relay_cntl & ABUS1) == ABUS1){
	    perly_word |=  (EVr_MEAS_RELAY_ON | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_PMU_RELAY_ON;
	}
	
	if ((relay_cntl & ABUS3) == ABUS3){
	    perly_word |= (EVr_MEAS_RELAY_ON | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_ABUS3_RELAY_ON;
	}
	
	if ((relay_cntl & CALBUSHI) == CALBUSHI){
	    perly_word |= (EVr_MEAS_RELAY_ON | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_CALBUS_HI_RELAY_ON;
	}
	
	if (pecal_word != 0)
	    evWrite (PECAL, pin_def, pecal_word);
	
	if (perly_word != 0)
	    evWrite (PERLY, pin_def, perly_word);
	
	if((relay_cntl & DC_REF) == DC_REF){
	    evTestCh Channel = 0;
	    int Pin = 0;
	    TPAPinIterator PinLoop(pin_def);
	    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
		TPASinglePinIterator SLoop(Pin);
		while((Channel = SLoop.Next()) != TR_NULL_PIN){
		    if(Channel < MAX_TESTER_PINS){ // PPMU pins
			if(cxt -> used_dc_ref_tch [Channel]){
			    evWrite(PERLY, Channel, (EVr_PPMU_RELAY_ON | EVr_MEAS_RELAY_ON)); //Close PPMU and MEAS RELAY
			    int32 pprng_value = evReg.Read (PPMUCR, Channel);
			    if(!(pprng_value & EVr_PPMU_VFORCE_BIT)) { // Force Voltage Mode
				int32 hiZ_val = evRead (PPMUCR, Channel, hiZ_val);
				if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
				    evWrite (PERLY, Channel, EVr_PPMU_RELAY_OFF);
				    ev_delay (200e-6);
				    evWrite (PPMUCR, Channel, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
				    evWrite (PPMUCR, Channel, EVr_PPMU_ENABLE);//gate on PPMU
				    ev_delay (10e-3);			 
				}
			    }
			    else{ // Force Current Mode			   
				int32 perly_val = evRead (PERLY, Channel, perly_val);
				if ((perly_val & EVr_MEAS_RELAY_MASK) == 0) {
				    evWrite (PERLY, Channel, EVr_MEAS_RELAY_ON);
				    ev_delay (500e-6);
				}
				
				if((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK)
				    evWrite (PERLY, Channel, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			    }
			}//if(cxt -> used_dc_ref_tch [Channel])
		    }
		    else{ // for OVI/HCOVI/VI16
			ev_VISettings vis;
			evTestCh   vi_chan_list[2];
			vi_chan_list[0] = Channel;
			vis.Gate = ev_VISettings::GATE_ON;
			vis.ConnectMode = ev_VISettings::REMOTE;
			ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis, NULL, FALSE);
		    }
		}
	    }
	}	
    }

    if (ev_conf.HasPinAttr(pin_def, evAttr_PECHS)){
	
	evTestChAttrFilter HS_Filter (evAttr_PECHS); // Set the PECHS filter

	if (relay_cntl & PMU_RELAY) {
	    pecal_word |= EVr_PMU_RELAY_ON;
	    perly_word |= EVr_CAL_RELAY_ON;      /* BUS relay */
	}
	
	if (relay_cntl & MEAS_RELAY)
	    perly_word |= EVr_MEAS_RELAY_ON;
	
	if (relay_cntl & PPMU_RELAY)
	    perly_word |= EVr_PPMU_RELAY_ON;   
	
	if (relay_cntl & DCL_RELAY)
	    perly_word |=  EVr_DUT_RELAY_ON;
	
	if (((relay_cntl & PMU) == PMU) || ((relay_cntl & ADC) == ADC)) {
	    //connect ovi as CPMU to analog bus 
	    abus.AbusMode = ev_VISettings::ABUS_ON;
	    eve_GetCPMUs(pin_def, cpmu_list, &chan_num);
	    ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
	    ev_delay (1.0e-3);
	}
	
	if ((relay_cntl & ABUS1) == ABUS1){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_PMU_RELAY_ON;
	}
	
	if ((relay_cntl & ABUS3) == ABUS3){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_ABUS3_RELAY_ON;
	}
	
	if ((relay_cntl & CALBUSHI) == CALBUSHI){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_CALBUS_HI_RELAY_ON;
	}
	
	if (pecal_word != 0)
	    evWrite (PECAL, pin_def, pecal_word);
	
	if (perly_word != 0)
	    evWrite (PERLY, pin_def, perly_word);
	
// 	if((relay_cntl & (MEAS_RELAY | EVr_PPMU_RELAY_ON | EVr_DUT_RELAY_ON))) {
// 	    CheckBusyBit(PPBUG, pin_def);
// 	}
	
	if((relay_cntl & DC_REF) == DC_REF){
	    evTestCh Channel = 0;
	    int Pin = 0;
	    TPAPinIterator PinLoop(pin_def);
	    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
		TPASinglePinIterator SLoop(Pin);
		while((Channel = SLoop.Next()) != TR_NULL_PIN){
		    if(Channel < MAX_TESTER_PINS){ // PPMU pins
			if(cxt -> used_dc_ref_tch [Channel]){
			    evWrite(PERLY, Channel, (EVr_PPMU_RELAY_ON | EVr_MEAS_RELAY_ON)); //Close PPMU and MEAS RELAY
			    int32 pprng_value = evReg.Read (PPMUCR, Channel);
			    if(!(pprng_value & EVr_PPMU_VFORCE_BIT)) { // Force Voltage Mode
				int32 hiZ_val = evRead (PPMUCR, Channel, hiZ_val);
				if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
				    evWrite (PERLY, Channel, EVr_PPMU_RELAY_OFF);
				    ev_delay (200e-6);
				    evWrite (PPMUCR, Channel, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
				    evWrite (PPMUCR, Channel, EVr_PPMU_ENABLE);//gate on PPMU
				    ev_delay (10e-3);			 
				}
			    }
			    else{ // Force Current Mode			   
				int32 perly_val = evRead (PERLY, Channel, perly_val);
				if ((perly_val & EVr_MEAS_RELAY_MASK) == 0) {
				    evWrite (PERLY, Channel, EVr_MEAS_RELAY_ON);
				    ev_delay (500e-6);
				}
				
				if((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK)
				    evWrite (PERLY, Channel, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			    }
			}//if(cxt -> used_dc_ref_tch [Channel])
		    }
		    else{ // for OVI/HCOVI/VI16
			ev_VISettings vis;
			evTestCh   vi_chan_list[2];
			vi_chan_list[0] = Channel;
			vis.Gate = ev_VISettings::GATE_ON;
			vis.ConnectMode = ev_VISettings::REMOTE;
			ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis, NULL, FALSE);
		    }
		}
	    }
	}	
    }

    if (ev_conf.HasPinAttr(pin_def, evAttr_PECHD)){
	
	evTestChAttrFilter HS_Filter (evAttr_PECHD); // Set the PECHD filter

	if (relay_cntl & PMU_RELAY) {
	    pecal_word |= EVr_PMU_RELAY_ON;
	    perly_word |= EVr_CAL_RELAY_ON;      /* BUS relay */
	}
	
	if (relay_cntl & MEAS_RELAY)
	    perly_word |= EVr_MEAS_RELAY_ON;
	
	if (relay_cntl & PPMU_RELAY)
	    perly_word |= EVr_PPMU_RELAY_ON;   
	
	if (relay_cntl & DCL_RELAY)
	    perly_word |=  EVr_DUT_RELAY_ON;
	
	if (((relay_cntl & PMU) == PMU) || ((relay_cntl & ADC) == ADC)) {
	    //connect ovi as CPMU to analog bus 
	    abus.AbusMode = ev_VISettings::ABUS_ON;
	    eve_GetCPMUs(pin_def, cpmu_list, &chan_num);
	    ev_vi_action_execute(cpmu_list, chan_num, VI_SET, &abus, NULL, FALSE);
	    ev_delay (1.0e-3);
	}
	
	if ((relay_cntl & ABUS1) == ABUS1){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_PMU_RELAY_ON;
	}
	
	if ((relay_cntl & ABUS3) == ABUS3){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_ABUS3_RELAY_ON;
	}
	
	if ((relay_cntl & CALBUSHI) == CALBUSHI){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_ON);
	    pecal_word |= EVr_CALBUS_HI_RELAY_ON;
	}
	
	if (pecal_word != 0)
	    evWrite (PECAL, pin_def, pecal_word);
	
	if (perly_word != 0)
	    evWrite (PERLY, pin_def, perly_word);
	
// 	if((relay_cntl & (MEAS_RELAY | EVr_PPMU_RELAY_ON | EVr_DUT_RELAY_ON))) {
// 	    CheckBusyBit(PPBUG, pin_def);
// 	}

	if((relay_cntl & DC_REF) == DC_REF){
	    evTestCh Channel = 0;
	    int Pin = 0;
	    TPAPinIterator PinLoop(pin_def);
	    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
		TPASinglePinIterator SLoop(Pin);
		while((Channel = SLoop.Next()) != TR_NULL_PIN){
		    if(Channel < MAX_TESTER_PINS){ // PPMU pins
			if(cxt -> used_dc_ref_tch [Channel]){
			    evWrite(PERLY, Channel, (EVr_PPMU_RELAY_ON | EVr_MEAS_RELAY_ON)); //Close PPMU and MEAS RELAY
			    int32 pprng_value = evReg.Read (PPMUCR, Channel);
			    if(!(pprng_value & EVr_PPMU_VFORCE_BIT)) { // Force Voltage Mode
				int32 hiZ_val = evRead (PPMUCR, Channel, hiZ_val);
				if(!(hiZ_val & EVr_PPMU_MASK)){//PPMU in HiZ mode
				    evWrite (PERLY, Channel, EVr_PPMU_RELAY_OFF);
				    ev_delay (200e-6);
				    evWrite (PPMUCR, Channel, EVr_PPMU_VFORCE_MODE); //  force voltage mode 
				    evWrite (PPMUCR, Channel, EVr_PPMU_ENABLE);//gate on PPMU
				    ev_delay (10e-3);			 
				}
			    }
			    else{ // Force Current Mode			   
				int32 perly_val = evRead (PERLY, Channel, perly_val);
				if ((perly_val & EVr_MEAS_RELAY_MASK) == 0) {
				    evWrite (PERLY, Channel, EVr_MEAS_RELAY_ON);
				    ev_delay (500e-6);
				}
				
				if((perly_val & EVr_PPMU_RELAY_MASK) != EVr_PPMU_RELAY_MASK)
				    evWrite (PERLY, Channel, EVr_PPMU_RELAY_ON);   //Connect PPMU to MEAS
			    }
			}//if(cxt -> used_dc_ref_tch [Channel])
		    }
		    else{ // for OVI/HCOVI/VI16
			ev_VISettings vis;
			evTestCh   vi_chan_list[2];
			vi_chan_list[0] = Channel;
			vis.Gate = ev_VISettings::GATE_ON;
			vis.ConnectMode = ev_VISettings::REMOTE;
			ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis, NULL, FALSE);
		    }
		}
	    }
	}
	
    }

    ev_delay(EVr_DELAY_VALUE(delay, EVr_PIN_RELAY_DELAY));

    RTTS_TRACE0(TR_CONNECT,"eve_connect complete");
}

void eve_disconnect(const EV_Pgid& pin_def, ev_RTLS_relays relay_cntl, float delay)
{
   Region_Timer rt( "eve_disconnect", __FILE__, __LINE__, 0 );

    RTTS_TRACE3(TR_DISCONNECT,"eve_disconnect(%d, %d, %f)", (int)pin_def, relay_cntl, delay);

    int32 perly_word = 0;
    int32 pecal_word = 0;
    if (ev_conf.HasPinAttr(pin_def, evAttr_PECFX)){	    
	
	evTestChAttrFilter FX_Filter (evAttr_PECFX); // Set the PECFX filter
	
	if (relay_cntl & PMU_RELAY) {
	    pecal_word |= EVr_PMU_RELAY_OFF;
	    perly_word  |= EVr_CAL_RELAY_OFF;
	}
	
	if (relay_cntl & MEAS_RELAY)
	    perly_word |= EVr_MEAS_RELAY_OFF;
	
	if (relay_cntl & PPMU_RELAY)
	    perly_word |= EVr_PPMU_RELAY_OFF;
	
	if (relay_cntl & DCL_RELAY)
	    perly_word |= EVr_DUT_RELAY_OFF;
	
	if (relay_cntl & MEAS_KELVIN) // Use MEAS_KELVIN to connect to DVM
	    EVe_TH_Matrix(EVe_DVMDisconn, pin_def, EVe_DPSZeroOhm);
	
	//need to update for FX1  
	if (((relay_cntl & PMU) == PMU) || ((relay_cntl & ADC) == ADC)){
	    //need to disconnect pmu
	}
	
	
	if ((relay_cntl & ABUS1) == ABUS1){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_PMU_RELAY_OFF;
	}
	
	if ((relay_cntl & ABUS3) == ABUS3){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_ABUS3_RELAY_OFF;
	}
	
	if ((relay_cntl & CALBUSHI) == CALBUSHI){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_CALBUS_HI_RELAY_OFF;
	}
	
	if (pecal_word != 0)
	    evWrite (PECAL, pin_def, pecal_word);
	
	if (perly_word != 0)
	    evWrite (PERLY, pin_def, perly_word);       
 
	if((relay_cntl & DC_REF) == DC_REF){
	    evTestCh Channel = 0;
	    int Pin = 0;
	    TPAPinIterator PinLoop(pin_def);
	    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
		TPASinglePinIterator SLoop(Pin);
		while((Channel = SLoop.Next()) != TR_NULL_PIN){
		    if(Channel < MAX_TESTER_PINS){
			if(Channel == (cxt -> used_dc_ref_tch [Channel])){
			    evWrite(PERLY, Channel, (EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF)); // PPMU and Meas realy off
			    int32 pprng_value = evReg.Read (PPMUCR, Channel);
			    if(pprng_value & EVr_PPMU_VFORCE_BIT) { // Force Voltage Mode
				evWrite (PPMUCR, Channel, ev_IRangeBits[0]); // Lowest Current Range
			    }
			    else{ // Force Current Mode			 
				evWrite (PERLY, Channel, EVr_PPMU_RELAY_OFF);
				ev_delay (200e-6);
				evWrite (PPMUCR, Channel, EVr_PPMU_DISABLE); 
				evWrite (PPMUCR, Channel, ev_IRangeBits[0]); // Lowest Current Range		     
			    }         
			}
		    }
		    else{ // for OVI/HCOVI/VI16
			ev_VISettings vis;
			evTestCh   vi_chan_list[2];
			vi_chan_list[0] = Channel;
			vis.Gate = ev_VISettings::GATE_OFF;
			vis.ConnectMode = ev_VISettings::DISCONNECTED;
			ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis, NULL, FALSE);
		    }
		}
	    }
	}
    }
     
    if (ev_conf.HasPinAttr(pin_def, evAttr_PECHV)){	    
	
	evTestChAttrFilter HV_Filter (evAttr_PECHV); // Set the PECHV filter
	
	if (relay_cntl & PMU_RELAY) {
	    pecal_word |= EVr_PMU_RELAY_OFF;
	    perly_word  |= EVr_CAL_RELAY_OFF;
	}
	
	if (relay_cntl & MEAS_RELAY)
	    perly_word |= EVr_MEAS_RELAY_OFF;
	
	if (relay_cntl & PPMU_RELAY)
	    perly_word |= EVr_PPMU_RELAY_OFF;
	
	if (relay_cntl & DCL_RELAY)
	    perly_word |= EVr_DUT_RELAY_OFF;
	
	if (relay_cntl & MEAS_KELVIN) // Use MEAS_KELVIN to connect to DVM
	    EVe_TH_Matrix(EVe_DVMDisconn, pin_def, EVe_DPSZeroOhm);
	
	//need to update for FX1  
	if (((relay_cntl & PMU) == PMU) || ((relay_cntl & ADC) == ADC)){
// 	    perly_word |= EVr_DUT_RELAY_OFF;
	}	
	
	if ((relay_cntl & ABUS1) == ABUS1){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_PMU_RELAY_OFF;
	}
	
	if ((relay_cntl & ABUS3) == ABUS3){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_ABUS3_RELAY_OFF;
	}
	
	if ((relay_cntl & CALBUSHI) == CALBUSHI){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_CALBUS_HI_RELAY_OFF;
	}
	
	if (pecal_word != 0)
	    evWrite (PECAL, pin_def, pecal_word);
	
	if (perly_word != 0)
	    evWrite (PERLY, pin_def, perly_word);       
 
	if((relay_cntl & DC_REF) == DC_REF){
	    evTestCh Channel = 0;
	    int Pin = 0;
	    TPAPinIterator PinLoop(pin_def);
	    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
		TPASinglePinIterator SLoop(Pin);
		while((Channel = SLoop.Next()) != TR_NULL_PIN){
		    if(Channel < MAX_TESTER_PINS){
			if(Channel == (cxt -> used_dc_ref_tch [Channel])){
			    evWrite(PERLY, Channel, (EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF)); // PPMU and Meas realy off
			    int32 pprng_value = evReg.Read (PPMUCR, Channel);
			    if(pprng_value & EVr_PPMU_VFORCE_BIT) { // Force Voltage Mode
				evWrite (PPMUCR, Channel, ev_IRangeBits[0]); // Lowest Current Range
			    }
			    else{ // Force Current Mode			 
				evWrite (PERLY, Channel, EVr_PPMU_RELAY_OFF);
				ev_delay (200e-6);
				evWrite (PPMUCR, Channel, EVr_PPMU_DISABLE); 
				evWrite (PPMUCR, Channel, ev_IRangeBits[0]); // Lowest Current Range		     
			    }         
			}
		    }
		    else{ // for OVI/HCOVI/VI16
			ev_VISettings vis;
			evTestCh   vi_chan_list[2];
			vi_chan_list[0] = Channel;
			vis.Gate = ev_VISettings::GATE_OFF;
			vis.ConnectMode = ev_VISettings::DISCONNECTED;
			ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis, NULL, FALSE);
		    }
		}
	    }
	}
    }
     
    if (ev_conf.HasPinAttr(pin_def, evAttr_PECHS)){	    
	
	evTestChAttrFilter HS_Filter (evAttr_PECHS); // Set the PECHS filter
	
	if (relay_cntl & PMU_RELAY) {
	    pecal_word |= EVr_PMU_RELAY_OFF;
	    perly_word  |= EVr_CAL_RELAY_OFF;
	}
	
	if (relay_cntl & MEAS_RELAY)
	    perly_word |= EVr_MEAS_RELAY_OFF;
	
	if (relay_cntl & PPMU_RELAY)
	    perly_word |= EVr_PPMU_RELAY_OFF;
	
	if (relay_cntl & DCL_RELAY)
	    perly_word |= EVr_DUT_RELAY_OFF;
	
	if (relay_cntl & MEAS_KELVIN) // Use MEAS_KELVIN to connect to DVM
	    EVe_TH_Matrix(EVe_DVMDisconn, pin_def, EVe_DPSZeroOhm);
	
	//need to update for FX1  
	if (((relay_cntl & PMU) == PMU) || ((relay_cntl & ADC) == ADC)){
	    //need to disconnect pmu
	}
	
	if ((relay_cntl & ABUS1) == ABUS1){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_PMU_RELAY_OFF;
	}
	
	if ((relay_cntl & ABUS3) == ABUS3){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_ABUS3_RELAY_OFF;
	}
	
	if ((relay_cntl & CALBUSHI) == CALBUSHI){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_CALBUS_HI_RELAY_OFF;
	}
	
	if (pecal_word != 0)
	    evWrite (PECAL, pin_def, pecal_word);
	
	if (perly_word != 0)
	    evWrite (PERLY, pin_def, perly_word);       
 
// 	if((relay_cntl & (MEAS_RELAY | EVr_PPMU_RELAY_ON | EVr_DUT_RELAY_ON))) {
// 	    CheckBusyBit(PPBUG, pin_def);
// 	}

	if((relay_cntl & DC_REF) == DC_REF){
	    evTestCh Channel = 0;
	    int Pin = 0;
	    TPAPinIterator PinLoop(pin_def);
	    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
		TPASinglePinIterator SLoop(Pin);
		while((Channel = SLoop.Next()) != TR_NULL_PIN){
		    if(Channel < MAX_TESTER_PINS){
			if(Channel == (cxt -> used_dc_ref_tch [Channel])){
			    evWrite(PERLY, Channel, (EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF)); // PPMU and Meas realy off
			    int32 pprng_value = evReg.Read (PPMUCR, Channel);
			    if(pprng_value & EVr_PPMU_VFORCE_BIT) { // Force Voltage Mode
				evWrite (PPMUCR, Channel, ev_IRangeBits[0]); // Lowest Current Range
			    }
			    else{ // Force Current Mode			 
				evWrite (PERLY, Channel, EVr_PPMU_RELAY_OFF);
				ev_delay (200e-6);
				evWrite (PPMUCR, Channel, EVr_PPMU_DISABLE); 
				evWrite (PPMUCR, Channel, ev_IRangeBits[0]); // Lowest Current Range		     
			    }         
			}
		    }
		    else{ // for OVI/HCOVI/VI16
			ev_VISettings vis;
			evTestCh   vi_chan_list[2];
			vi_chan_list[0] = Channel;
			vis.Gate = ev_VISettings::GATE_OFF;
			vis.ConnectMode = ev_VISettings::DISCONNECTED;
			ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis, NULL, FALSE);
		    }
		}
	    }
	}
    }

    if (ev_conf.HasPinAttr(pin_def, evAttr_PECHD)){	    
	
	evTestChAttrFilter HS_Filter (evAttr_PECHD); // Set the PECHS filter
	
	if (relay_cntl & PMU_RELAY) {
	    pecal_word |= EVr_PMU_RELAY_OFF;
	    perly_word  |= EVr_CAL_RELAY_OFF;
	}
	
	if (relay_cntl & MEAS_RELAY)
	    perly_word |= EVr_MEAS_RELAY_OFF;
	
	if (relay_cntl & PPMU_RELAY)
	    perly_word |= EVr_PPMU_RELAY_OFF;
	
	if (relay_cntl & DCL_RELAY)
	    perly_word |= EVr_DUT_RELAY_OFF;
	
	if (relay_cntl & MEAS_KELVIN) // Use MEAS_KELVIN to connect to DVM
	    EVe_TH_Matrix(EVe_DVMDisconn, pin_def, EVe_DPSZeroOhm);
	
	//need to update for FX1  
	if (((relay_cntl & PMU) == PMU) || ((relay_cntl & ADC) == ADC)){
	    //need to disconnect pmu
	}
	
	
	if ((relay_cntl & ABUS1) == ABUS1){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_PMU_RELAY_OFF;
	}
	
	if ((relay_cntl & ABUS3) == ABUS3){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_ABUS3_RELAY_OFF;
	}
	
	if ((relay_cntl & CALBUSHI) == CALBUSHI){
	    perly_word |= (EVr_MEAS_RELAY_OFF | EVr_CAL_RELAY_OFF);
	    pecal_word |= EVr_CALBUS_HI_RELAY_OFF;
	}
	
	if (pecal_word != 0)
	    evWrite (PECAL, pin_def, pecal_word);
	
	if (perly_word != 0)
	    evWrite (PERLY, pin_def, perly_word);       
 
// 	if((relay_cntl & (MEAS_RELAY | EVr_PPMU_RELAY_ON | EVr_DUT_RELAY_ON))) {
// 	    CheckBusyBit(PPBUG, pin_def);
// 	}

	if((relay_cntl & DC_REF) == DC_REF){
	    evTestCh Channel = 0;
	    int Pin = 0;
	    TPAPinIterator PinLoop(pin_def);
	    while((Pin = PinLoop.Next()) != TR_NULL_PIN){
		TPASinglePinIterator SLoop(Pin);
		while((Channel = SLoop.Next()) != TR_NULL_PIN){
		    if(Channel < MAX_TESTER_PINS){
			if(Channel == (cxt -> used_dc_ref_tch [Channel])){
			    evWrite(PERLY, Channel, (EVr_PPMU_RELAY_OFF | EVr_MEAS_RELAY_OFF)); // PPMU and Meas realy off
			    int32 pprng_value = evReg.Read (PPMUCR, Channel);
			    if(pprng_value & EVr_PPMU_VFORCE_BIT) { // Force Voltage Mode
				evWrite (PPMUCR, Channel, ev_IRangeBits[0]); // Lowest Current Range
			    }
			    else{ // Force Current Mode			 
				evWrite (PERLY, Channel, EVr_PPMU_RELAY_OFF);
				ev_delay (200e-6);
				evWrite (PPMUCR, Channel, EVr_PPMU_DISABLE); 
				evWrite (PPMUCR, Channel, ev_IRangeBits[0]); // Lowest Current Range		     
			    }         
			}
		    }
		    else{ // for OVI/HCOVI/VI16
			ev_VISettings vis;
			evTestCh   vi_chan_list[2];
			vi_chan_list[0] = Channel;
			vis.Gate = ev_VISettings::GATE_OFF;
			vis.ConnectMode = ev_VISettings::DISCONNECTED;
			ev_vi_action_execute(vi_chan_list, 1, VI_SET, &vis, NULL, FALSE);
		    }
		}
	    }
	}
    }

    ev_delay(EVr_DELAY_VALUE(delay, EVr_PIN_RELAY_DELAY));

    RTTS_TRACE0(TR_DISCONNECT,"eve_disconnect complete");

}

tr_error_codes_t
eve_get_connect(const EV_Pgid& pin_def, ev_RTLS_relays& relay_cntl, float delay)
{
   Region_Timer rt( "eve_get_connect", __FILE__, __LINE__, 0 );
    int32 work_word;
    int32 relay_word;

    RTTS_TRACE3(TR_CONNECT,"eve_get_connect(%d, 0x%x, 0x%x)", (int)pin_def, &relay_cntl, delay);

    if (delay != 0.0)
        delay = EVr_PIN_RELAY_DELAY;
    
	relay_word = 0;
	relay_cntl = (ev_RTLS_relays)0; 

    	work_word = evReadDigital(PERLY, pin_def, work_word);
	if (work_word == TR_MULTI_INT)
	    return (EVe_MULTI_VALUES);
	else
	{

	    // Here relay_cntrl should be the register bit value, use enum EVr_xx_RELAY_MASK 
	    if (work_word & EVr_DUT_RELAY_MASK) relay_word |= DCL_RELAY;
	    if (work_word & EVr_MEAS_RELAY_MASK) relay_word |= MEAS_RELAY;
	    if (work_word & EVr_PPMU_RELAY_MASK) relay_word |= PPMU_RELAY;
	    if (work_word & EVr_PE_RELAY_MSK) 	relay_word |= PE_RELAY;
	    if (work_word & EVr_ATTN_ENABLE_MSK) relay_word |= ATTN_ENABLE_RELAY;
	    
    	    work_word = evRead(PECAL, pin_def, work_word);
	    if (work_word == TR_MULTI_INT)
	    	return (EVe_MULTI_VALUES);
	    else 
	    {
	      if (work_word & EVr_PMU_RELAY_MASK) relay_word |= PMU_RELAY;
		relay_cntl = (ev_RTLS_relays)relay_word;
	    }
	}

    RTTS_TRACE0(TR_CONNECT,"eve_get_connect complete");

    return (EVe_NO_ERROR);
}
