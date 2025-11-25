/*****************************************************************************
 * File: FX1_ev_levels_oint.cxx
 *
 * Created: Rajshri
 *
 * Purpose: RTTS routines for levels portion of Object Interpreter.
 *
 * History: 
 *	
 ***************************************************************************/

#include <rtts_macros.h>
#include <car.h>
#include <tpa_context.h>
#include <unistd.h>
#include <ev_TM_vi.hxx>
#include <ev_stored_block.h>
#include <ev_hsio_support.h>

/* ***************************************************************************** */

static ev_VISettings vi16 [MAX_VI16_CHAN + 1];
static ev_VISettings vi16b [MAX_VI16B_CHAN + 1];
static ev_VISettings ovi  [MAX_OVI_CHAN + 1];
static ev_VISettings hcovi[MAX_HCOVI_CHAN + 1];

static tr_float_t    hsio_vih_arr[EV_NUM_HSIO_PINS/4];
static tr_float_t    hsio_vis_arr[EV_NUM_HSIO_PINS/4];


extern void  EV_Lodi_LevelPreSetup(const EV_Pgid &Pgid);
extern void  EV_Lodi_LevelPosSetup(const EV_Pgid &pgid);

#define EV_MAX_VI16_CLAMP_HI_VAL  0.001
#define EV_MAX_VI16_CLAMP_LO_VAL -0.001

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

/* ***************************************************************************** */

/* ***************************************************************************** */
/* Voltage Level driver */
/* ***************************************************************************** */

int32
evR_level_V_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_V_driver(%s, %d, %f %d)", reg_info[param].name, instance, value, range);
    if (value != TR_NO_FLOAT) {
#if HWP_PIN_LOOP_WORKS
	tr_write_f ((reg_names)param, instance, value, range);	/* write value to DAC */
#endif
	int32 channel;
	int32 binary_value;
	reg_names reg_name = (reg_names) param;
		
	    TPAChannelIterator Loop(instance, TRUE);
	    while ((channel = Loop.Next()) != TR_NULL_PIN ) {
		    binary_value = reg_info[reg_name].write_cal(reg_name, channel, value, range);
		    if (reg_name == PEDVH) {
			int pevpup_binary_value = reg_info[PEVPUP].write_cal(PEVPUP, channel, value, range);
			evReg.Write (PEDVH, channel, binary_value);
			evReg.Write (PEVPUP, channel, pevpup_binary_value);
		    }
		    else if (reg_name == PEDVL) {
			int pevpdn_binary_value = reg_info[PEVPDN].write_cal(PEVPDN, channel, value, range);
			evReg.Write (PEDVL, channel, binary_value);
			evReg.Write (PEVPDN, channel, pevpdn_binary_value);
		    }
		    else if (reg_name == PEVREF) {
			// For VX6/FX1 tester write to PEVREF goes to both PEVREF and PEVTRM and PEHVTRM(FX2)
			int pevtrm__binary_value = reg_info[PEVTRM].write_cal(PEVTRM, channel, value, range);
			int pehvtrm__binary_value = reg_info[PEHVTRM].write_cal(PEHVTRM, channel, value, range);
			evReg.Write (PEVREF, channel, binary_value);
			evReg.Write (PEVTRM, channel, pevtrm__binary_value);
			evReg.Write (PEHVTRM, channel, pehvtrm__binary_value);
		    }
		    else 
			evReg.Write (reg_name, channel, binary_value);
	}
 	ev_set_delay (EVr_LEVEL_DAC_DELAY); /*set the appropriate DAC settling time*/
    }
    else
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_V_driver() No action due to value = TR_NO_FLOAT");

    TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_V_driver complete");
    return 0;
}


/* ***************************************************************************** */
/* Voltage Clamp driver */
/* ***************************************************************************** */

int32
evR_level_TC_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_TC_driver(%s, %d, %f %d)", reg_info[param].name, instance, value, range);

    if (value != TR_NO_FLOAT) {
       if(ev_conf.HasPinAttr(instance, evAttr_PECHV) && ev_conf.HasMixedPECAttr(instance)) {//if has mixed board types containing HV then have to iterate by channel
	  int32 channel;
	  TPAChannelIterator Loop(instance, TRUE);
	  while ((channel = Loop.Next()) != TR_NULL_PIN ) {
	     if(ev_conf.GetFXBoardChanMap(channel) != EVb_PECFXHV) // Do nothing for now on HV until the Use Model for Clamps is decided	    
		evWrite((reg_names)param, evTestCh(channel), value, 0);
	  }
       }
       else //not a mixed type with HV
	  if(!ev_conf.HasPinAttr(instance, evAttr_PECHV))//if no HV 
	     tr_write_f ((reg_names)param, instance, value);	/* write value to DAC */

 	ev_set_delay (EVr_LEVEL_DAC_DELAY); /*set the appropriate DAC settling time*/
    }
    else
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_TC_driver() No action due to value = TR_NO_FLOAT");

    TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_TC_driver complete");
   return 0;
}

/* ***************************************************************************** */
/* Source Current Level driver */
/* ***************************************************************************** */

int32
evR_level_IOL_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_IOL_driver(%s, %d, %f %d)", reg_info[param].name, instance, value, range);
    
    if (value != TR_NO_FLOAT) {
	tr_write_f ((reg_names)param, instance, value);	/* write value to DAC */
	
 	ev_set_delay (EVr_LEVEL_DAC_DELAY); /*set the appropriate DAC settling time*/
    }
    else
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_IOL_driver() No action due to value = TR_NO_FLOAT");

    TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_IOL_driver complete");
   return 0; /* Added for C++3.0 compatability   Neela */
}

/* ***************************************************************************** */
/* Sink Current Level driver */
/* ***************************************************************************** */

int32
evR_level_IOH_driver (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_IOH_driver(%s, %d, %f %d)", reg_info[param].name, instance, value, range);

    if (value != TR_NO_FLOAT) {
	tr_write_f ((reg_names)param, instance, value);	/* write value to DAC */
	
 	ev_set_delay (EVr_LEVEL_DAC_DELAY); /*set the appropriate DAC settling time*/
    }
    else
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_IOH_driver() No action due to value = TR_NO_FLOAT");

    TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_IOH_driver complete");
    return 0;  /* Added for C++3.0 compatability   Neela */
}



int32
evR_set_ref_range (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_set_ref_range (%s, %d, %f %d)", reg_info[param].name, instance, value, range);

    reg_names reg_name = (reg_names) param;
    boolean lUseForceBinaryValue = FALSE;
    int32 force_binary_value = 0;
    if (value != TR_NO_FLOAT) {
        if(range & EVH_PPMU_PINS){ //There's PPMU 
            
            if (reg_name == SWIREFRNG) {
		float i_range = FLOAT_ABSOLUTE (value);
		int RangeIndex = 0;
		for (RangeIndex = 0; RangeIndex < ev_MaxFIRangeIndex; RangeIndex++) {
		    // Find the first range that is larger than the users
		    if (i_range <= ev_FIRangeVals[RangeIndex])
			break;
		}
		lUseForceBinaryValue = TRUE;
		force_binary_value = ev_FIRangeBits[RangeIndex];
            }
            else if (reg_name == SWVREFRNG) {
                // No Voltage range selection
            }
        }

        int32 channel;
        TPAChannelIterator Loop(instance, TRUE);
        if(range == EVH_PPMU_PINS) //PPMU only
        {
            // Now program the tester with proper binary value
            int32 binary_value;
            while ((channel = Loop.Next()) != TR_NULL_PIN) {
                if (lUseForceBinaryValue == TRUE) {
                    binary_value = force_binary_value;
                }
                else {
                    binary_value = reg_info[reg_name].write_cal (reg_name, channel, value, range);
                }
                evReg.Write (reg_name, channel, binary_value);
            }
        }
        else 
        {
            int32 binary_value;
            unsigned short VIchan;
            while ((channel = Loop.Next()) != TR_NULL_PIN) {
		if(ev_VI_TM::ValidVI(channel)) {
		    binary_value = *((int32 *)(&value));	// Convert the floating point to quivalent binary integer value
		    if(ev_VI_TM::ValidOVI(channel)) {
			VIchan = ev_VI_TM::GetOVIChan(channel);
			ovi[VIchan].ForceRange = value;
		    }
		    else if(ev_VI_TM::ValidVI16(channel)) {
			VIchan = ev_VI_TM::GetVI16Chan(channel);
			vi16[VIchan].ForceRange = value;
		    }
		    else if(ev_VI_TM::ValidVI16B(channel)) {
			VIchan = ev_VI_TM::GetVI16BChan(channel);
			vi16b[VIchan].ForceRange = value;
		    }
		    else if(ev_VI_TM::ValidHCOVI(channel)) {
			VIchan = ev_VI_TM::GetHCOVIChan(channel);
			hcovi[VIchan].ForceRange = value;
		    }
		    evReg.Write(reg_name, channel, binary_value); // to update the Cache in the ev_conf
		}
                else //PPMU
                {
                    // program the tester with proper binary value
                    if (lUseForceBinaryValue == TRUE) 
                        binary_value = force_binary_value;
                    else 
                        binary_value = reg_info[reg_name].write_cal (reg_name, channel, value, range);
                    evReg.Write (reg_name, channel, binary_value);
                }
            }
	}
    }
    return 0;
}
/* ***************************************************************************** */
/* Power Supply Sequenced Level driver */
/* ***************************************************************************** */

int32
evR_level_PS_seq_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    
    static ev_VI_TM *VISeqLevel = NULL;

    TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_PS_seq_driver(%s, %d, %f %d)", reg_info[param].name, instance, value, range);

    HW_OINT_StoredState CreateHWOintBlockIfNeeded (param, instance, value, value64, range);

    if (VISeqLevel == NULL) 
        VISeqLevel = new ev_VI_TM;
    if(param == EVp_SEQ_TRIG)
    {
        VISeqLevel->SeqTrigger(); 
        delete VISeqLevel;
        VISeqLevel = NULL;
        return 0;
    }
    if (value != TR_NO_FLOAT)
    {
	evTestCh channel = 0;
	
	TPAChannelIterator Loop(instance, TRUE);
	while((channel = Loop.Next()) != TR_NULL_PIN) 
        {
	    if ( ev_VI_TM::ValidVI(channel) ) 
            {
                switch( param ) 
                {
                    case EVp_VCC_SEQ:
                        VISeqLevel->ForceSeqVoltage(channel,value,instance);
                        break;

                    case EVp_SEQ_STEP:
                        VISeqLevel->SeqStepSize(channel,value,instance);
                        break;

                    case EVp_STEP_DELAY:
                        VISeqLevel->SeqStepDelay(channel,value,instance);
                        break;

                    default:
                        break;
                }
            } 
	}
    }
    else
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_PS_seq_driver() No action due to value = TR_NO_FLOAT");
    TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_PS_seq_driver complete");

   return 0;
}

/* ***************************************************************************** */
/* Power Supply Level driver */
/* ***************************************************************************** */

int32
evR_level_PS_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    HW_OINT_StoredState CreateHWOintBlockIfNeeded (param, instance, value, value64, range);
  if (range & 3)
    evR_ps_vlimit_driver(param, instance, value, TR_NO_FLOAT, range);
  else {
    boolean need_delay = FALSE;
    
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_PS_driver(%s, %d, %f %d)", reg_info[param].name, instance, value, range);
    if (value != TR_NO_FLOAT) {
        evTestCh channel;
        evTestCh chan_list[MAX_VI];
        unsigned short chan_num = 0;
        TPAChannelIterator Loop(instance, TRUE);
	while((channel = Loop.Next()) != TR_NULL_PIN) 
            if(ev_VI_TM::ValidVI(channel))
                chan_list[chan_num++] = channel;
        if(chan_num)
        {
            ev_VISettings vis;
            vis.ForceValue = value;
            vis.ForceMode = ev_VISettings::VOLTAGE; //The power column supports voltage only
            ev_vi_action_execute(chan_list, chan_num, VI_SET, &vis, NULL, FALSE);
        }
    }
    else
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_PS_driver() No action due to value = TR_NO_FLOAT");
    TR_DEBUG0 (OINT, BIT_3, 0, "evR_level_PS_driver complete");
  }
   return 0;
}


/* ***************************************************************************** */
int32
evR_set_ref_clamps (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{

    TR_DEBUG4 (OINT, BIT_3, 0, "evR_set_ref_clamps (%s, %d, %f 0x%x)", reg_info[param].name, instance, value, range);
    bool enable_ppmu_vclamps = (range & EVH_ENABLE_VCLAMPS) ? true : false;
    range = range & EVH_INSTRUMENT_MASK;  // strip off any behavior flags
    reg_names reg_name = (reg_names) param;
    reg_names dest_reg = reg_name;	// by default dest_reg is same
    if (value != TR_NO_FLOAT) 
    {
        if(range & EVH_PPMU_PINS) // PPUM exists
        {
            switch (reg_name) 
            {
                case SWIREFCLAMPLO:
                    // No testers at present supports low current clamps
                    break;
                case SWVREFCLAMPLO:
                    dest_reg = PEPPCL;
                    break;
                case SWIREFCLAMPHI:
                    // No testers at present supports high current clamps
                    break;
                case SWVREFCLAMPHI:
                    dest_reg = PEPPCH;
                    break;
                default:
                    break;
            }
        }
	// Now program the tester with proper binary value
	int32 channel;
	TPAChannelIterator Loop(instance, TRUE);
        if(range == EVH_PPMU_PINS) //PPMU only
        {
            int32 binary_value;
            while ((channel = Loop.Next()) != TR_NULL_PIN)
            {
		if (enable_ppmu_vclamps == true)
		    evReg.Write(PPMUCR, channel, 0xC0); // Enable the PPMU voltage clamps before writting the dac value.
		else 
		    evReg.Write(PPMUCR, channel, 0x80); // Disable the PPMU voltage clamps before writting the dac value.
                binary_value = reg_info[dest_reg].write_cal (dest_reg, channel, value, range);
                evReg.Write (reg_name, channel, binary_value);	// binary value in terms of dest_reg, write it to reg_name
            }
        }
        else // OVI/VI16/HCOVI or a mixture of PPMU
        {
            int32 binary_value;
            int32 VIchan;
            while ((channel = Loop.Next()) != TR_NULL_PIN)
            {
                if(ev_VI_TM::ValidVI(channel)) 
                {
		    binary_value = *((int32 *)(&value));	// Convert the floating point to quivalent binary integer value
                    if((reg_name == SWVREFCLAMPLO) || (reg_name == SWIREFCLAMPLO))
                    {
                        if(ev_VI_TM::ValidOVI(channel))
                        {
                            VIchan = ev_VI_TM::GetOVIChan(channel); 
                            ovi[VIchan].ClampMin = value;
                        }
                        else if(ev_VI_TM::ValidVI16(channel))
                        {
                            VIchan = ev_VI_TM::GetVI16Chan(channel); 
			    if(value <  EV_MAX_VI16_CLAMP_LO_VAL)
				value = EV_MAX_VI16_CLAMP_LO_VAL;
                            vi16[VIchan].ClampMin = value;
                        }
			else if(ev_VI_TM::ValidVI16B(channel))
                        {
                            VIchan = ev_VI_TM::GetVI16BChan(channel); 
                            vi16b[VIchan].ClampMin = value;
                        }
                        else if(ev_VI_TM::ValidHCOVI(channel))
                        {
                            VIchan = ev_VI_TM::GetHCOVIChan(channel); 
                            hcovi[VIchan].ClampMin = value;
                        }
                       
                    }
                    else if((reg_name == SWVREFCLAMPHI) || (reg_name == SWIREFCLAMPHI))
                    {
                        if(ev_VI_TM::ValidOVI(channel))
                        {
                            VIchan = ev_VI_TM::GetOVIChan(channel); 
                            ovi[VIchan].ClampMax = value;
                        }
                        else if(ev_VI_TM::ValidVI16(channel))
                        {
                            VIchan = ev_VI_TM::GetVI16Chan(channel); 
			    if(value > EV_MAX_VI16_CLAMP_HI_VAL)
				value = EV_MAX_VI16_CLAMP_HI_VAL;
                            vi16[VIchan].ClampMax = value;
                        }
			else if(ev_VI_TM::ValidVI16B(channel))
                        {
                            VIchan = ev_VI_TM::GetVI16BChan(channel); 
                            vi16b[VIchan].ClampMax = value;
                        }
                        else if(ev_VI_TM::ValidHCOVI(channel))
                        {
                            VIchan = ev_VI_TM::GetHCOVIChan(channel); 
                            hcovi[VIchan].ClampMax = value;
                        }
                    }
 		    evReg.Write(reg_name, channel, binary_value); // to update the Cache in the ev_conf
		}
                else //PPMU
                {
		    if (enable_ppmu_vclamps == true)
			evReg.Write(PPMUCR, channel, 0xC0); // Enable the PPMU voltage clamps before writting the dac value.
		    else 
			evReg.Write(PPMUCR, channel, 0x80); // Disable the PPMU voltage clamps before writting the dac value.
                    binary_value = reg_info[dest_reg].write_cal (dest_reg, channel, value, range);
                    evReg.Write (reg_name, channel, binary_value);	// binary value in terms of dest_reg, write it to reg_name
                }
            }
        }
    }
    return 0;
}

/* ***************************************************************************** */

int32
evR_set_ref_mode (int32 param, int32 instance, tr_float_t value, float64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_set_ref_mode (%s, %d, %f %d)", reg_info[param].name, instance, value, range);
    int32 channel;
    TPAChannelIterator Loop(instance, TRUE);

    if(range == EVH_PPMU_PINS) //PPMU
    {
        int32 binary_value = *((int32 *)(&value));	// Convert the floating point to quivalent binary integer value
        while ((channel = Loop.Next()) != TR_NULL_PIN) 
            evReg.Write ((reg_names)param, channel, binary_value);
    }
    else 
    {
        int32 binary_value = *((int32 *)(&value));
        unsigned short VIchan;
        while ((channel = Loop.Next()) != TR_NULL_PIN) {
	    if(ev_VI_TM::ValidVI(channel)) {
		if(ev_VI_TM::ValidOVI(channel)) {
		    VIchan = ev_VI_TM::GetOVIChan(channel);
		    if(param == SWDCREFMDI)
			ovi[VIchan].ForceMode = ev_VISettings::CURRENT;
		    else
			ovi[VIchan].ForceMode = ev_VISettings::VOLTAGE;			
		}
		else if(ev_VI_TM::ValidVI16(channel)) {
		    VIchan = ev_VI_TM::GetVI16Chan(channel);
		    if(param == SWDCREFMDI)
			vi16[VIchan].ForceMode = ev_VISettings::CURRENT;
		    else
			vi16[VIchan].ForceMode = ev_VISettings::VOLTAGE;		    
		}
		else if(ev_VI_TM::ValidVI16B(channel)) {
		    VIchan = ev_VI_TM::GetVI16BChan(channel);
		    if(param == SWDCREFMDI)
			vi16b[VIchan].ForceMode = ev_VISettings::CURRENT;
		    else
			vi16b[VIchan].ForceMode = ev_VISettings::VOLTAGE;		    
		}
		else if(ev_VI_TM::ValidHCOVI(channel)) {
		    VIchan = ev_VI_TM::GetHCOVIChan(channel);
		    if(param == SWDCREFMDI)
			hcovi[VIchan].ForceMode = ev_VISettings::CURRENT;
		    else
			hcovi[VIchan].ForceMode = ev_VISettings::VOLTAGE;			
		}
		evReg.Write ((reg_names)param, channel, binary_value); // to update the Cache in the ev_conf
	    }
            else
                evReg.Write ((reg_names)param, channel, binary_value);
        }
    }

    return 0;
}

/* ***************************************************************************** */

int32
evR_set_peppmu_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_set_peppmu_driver (%s (PEPPMU), %d, %f %d)", reg_info[param].name, instance, value, range);
    
    if (value != TR_NO_FLOAT) { 
	
        int32 channel;
	reg_names reg_name = (reg_names) param;
	reg_names dest_reg = reg_name;	// by default dest_reg is same

        if(range == EVH_PPMU_PINS){ //PPMU only
            switch (reg_name){ 
	           case SWDCREFFI:
		        dest_reg = PEPPMUFI;
			break;
	           case SWDCREFFV:
		        dest_reg = PEPPMUFV;
			break;
                   default:
		       break;
            }
 	    evWrite(dest_reg, instance, value, range);
	}
        else 
        {
            evTestCh chan_list[MAX_VI];
            unsigned short chan_num = 0;
            unsigned short VIchan;
            int32 binary_value;
            TPAChannelIterator Loop(instance, TRUE);
            while ((channel = Loop.Next()) != TR_NULL_PIN) {
		if(ev_VI_TM::ValidVI(channel)) {
		    binary_value = *((int32 *)(&value));	// Convert the floating point to quivalent binary integer value
		    if(ev_VI_TM::ValidOVI(channel)) {
			chan_list[chan_num++] = channel;
			VIchan = ev_VI_TM::GetOVIChan(channel);
			ovi[VIchan].ForceValue = value;
		    }
		    else if(ev_VI_TM::ValidVI16(channel)) {
			chan_list[chan_num++] = channel;
			VIchan = ev_VI_TM::GetVI16Chan(channel);
			vi16[VIchan].ForceValue = value;
		    }
		    else if(ev_VI_TM::ValidVI16B(channel)) {
			chan_list[chan_num++] = channel;
			VIchan = ev_VI_TM::GetVI16BChan(channel);
			vi16b[VIchan].ForceValue = value;
		    }
		    else if(ev_VI_TM::ValidHCOVI(channel)) {
			chan_list[chan_num++] = channel;
			VIchan = ev_VI_TM::GetHCOVIChan(channel);
			hcovi[VIchan].ForceValue = value;
		    }
		    evReg.Write(reg_name, channel, binary_value); // to update the Cache in the ev_conf
		}
                else {//PPMU
		    binary_value = reg_info[(reg_names)param].write_cal ((reg_names)param, channel, value, range);
                    evReg.Write ((reg_names)param, channel, binary_value);
                }
            }
            
            //ForceValue is safely assumed sent down last from EVTC
            //This was told by Mark Deome - SPR 95783
            if(chan_num)
            {
                ev_VISettings *vis = (ev_VISettings *)malloc(chan_num * sizeof(ev_VISettings));
                if(!vis)
                {
                    perror("malloc");
                    exit(1);
                }
                for(int i = 0; i < chan_num; i++)
                {
                    if(ev_VI_TM::ValidOVI(chan_list[i])) 
                    {
                        VIchan = ev_VI_TM::GetOVIChan(chan_list[i]);
			if(param == SWDCREFFI)
			    ovi[VIchan].ForceMode =  ev_VISettings::CURRENT;
			if(param == SWDCREFFV)
			    ovi[VIchan].ForceMode = ev_VISettings::VOLTAGE;
			vis[i] = ovi[VIchan];
			ovi[VIchan].Init();
                    }
                    else if(ev_VI_TM::ValidVI16(chan_list[i])) 
                    {
                        VIchan = ev_VI_TM::GetVI16Chan(chan_list[i]);
			if(param == SWDCREFFI)
			    vi16[VIchan].ForceMode =  ev_VISettings::CURRENT;
			if(param == SWDCREFFV)
			    vi16[VIchan].ForceMode = ev_VISettings::VOLTAGE;
                        vis[i] = vi16[VIchan];
                        vi16[VIchan].Init();
                    }
		    else if(ev_VI_TM::ValidVI16B(chan_list[i])) 
                    {
                        VIchan = ev_VI_TM::GetVI16BChan(chan_list[i]);
			if(param == SWDCREFFI)
			    vi16b[VIchan].ForceMode =  ev_VISettings::CURRENT;
			if(param == SWDCREFFV)
			    vi16b[VIchan].ForceMode = ev_VISettings::VOLTAGE;
                        vis[i] = vi16b[VIchan];
                        vi16b[VIchan].Init();
                    }
                    else if(ev_VI_TM::ValidHCOVI(chan_list[i])) 
                    {
                        VIchan = ev_VI_TM::GetHCOVIChan(chan_list[i]);
			if(param == SWDCREFFI)
			    hcovi[VIchan].ForceMode =  ev_VISettings::CURRENT;
			if(param == SWDCREFFV)
			    hcovi[VIchan].ForceMode = ev_VISettings::VOLTAGE;
                        vis[i] = hcovi[VIchan];
                        hcovi[VIchan].Init();
                    }
                }

		HW_OINT_StoredState CreateHWOintBlockIfNeeded (param, instance, value, value64, range);
                ev_vi_action_execute(chan_list, chan_num, VI_MULTI_SET, vis, NULL, FALSE);
                free(vis);
            }
        }
            
    }
    return 0;
}

/* ***************************************************************************** */

int32
evR_attenuator_control_driver (int32 param, int32 instance, tr_float_t value, float64, int32)
{
    TR_DEBUG3(OINT, BIT_3, 0, "evR_attenuator_control_driver (%s, %d, %d)", reg_info[param].name, instance, (int)value);
    int32 channel;
    boolean Attn_Enable = (value > 0.5) ? TRUE : FALSE;
    TPAChannelIterator Loop (instance, TRUE);
    while (((channel = Loop.Next()) != TR_NULL_PIN)) {
	evReg.Write ((reg_names)param, channel, Attn_Enable); // Sets the flag 

	if(ev_conf.GetFXBoardChanMap(channel) == EVb_PECFXHV) {
	    if(Attn_Enable)
		tr_write(DCLCR, channel,  0x30000000);
	    else
		tr_write(DCLCR, channel,  0x20000000);	    
	}
    }

    TR_DEBUG0(OINT, BIT_3, 0, "evR_attenuator_control_driver complete");
    return 0;
}

/* ***************************************************************************** */


int32
evR_hsio_peppmu_driver (int32 param, int32 instance, tr_float_t value, float64 value64, int32 range)
{
    TR_DEBUG4 (OINT, BIT_3, 0, "evR_hsio_set_peppmu_driver (%s (PEPPMU), %d, %f %d)", reg_info[param].name, instance, value, range);
    if (value != TR_NO_FLOAT) { 	
        int32 channel;
	//int32 binary_value;
	reg_names reg_name = (reg_names) param;
	TPAChannelIterator Loop(instance, TRUE);
	while ((channel = Loop.Next()) != TR_NULL_PIN ) {
	    /*binary_value    =*/ reg_info[reg_name].write_cal(reg_name, channel, value, range);
	    switch( reg_name ) {
	    case EVp_VCOM:
		ev_conf.HSIO_State.SetHSIOVComVal( channel, value );
		break;
	    default:
		break;
	    }	   
	}    
    	ev_set_delay (EVr_HSIO_LEVEL_DAC_DELAY);	
    } else {
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_hsio_set_peppmu_driver No action due to value = TR_NO_FLOAT");	
    }
    return 0;
}

int32
evR_hsio_level_V_driver(int32 param, int32 instance, tr_float_t value, float64 value64, int32 range ) 
{
    
    int32     channel;
    int32     binary_value;
    float     tmp_value = TR_NO_FLOAT;
    boolean   wr_cache[EV_NUM_HSIO_PINS/4];    // fmt4 register cache
    reg_names reg_name = (reg_names) param;

    if( param <= LAST_REG ) {
	TR_DEBUG4 (OINT, BIT_3, 0, "evR_level_V_driver(%s, %d, %f %d)", reg_info[param].name, instance, value, range);
    }

    if (value != TR_NO_FLOAT) {

	int32 channel;
	int32 binary_value;
	memset( wr_cache, 0, sizeof(wr_cache) );
	reg_names reg_name = (reg_names) param;
	
	//evReg.Write( CBALL,    0x0,  0x3 );
	//evReg.Write( BPEINH,   0x0,  0x3 );
	//evReg.Write( SLVLCTRL, 0x0,  0x3 ); 
	//evReg.Write( CBALL,    0x0,  0x2 );

	
	switch( reg_name ) {
	    
	case EVp_VIH_HSIO: {
	    
	    TPAChannelIterator Loop(instance, TRUE);
	    while ((channel = Loop.Next()) != TR_NULL_PIN ) {
		int iidx     = (channel- HSIOTX1P) / 4;
		if( wr_cache[iidx] == FALSE ) {
		    hsio_vih_arr[iidx] = value;
		    //binary_value       = reg_info[reg_name].write_cal(reg_name, channel, value, range);
		    //evReg.Write( reg_name, channel, binary_value );
		    wr_cache[iidx]     = TRUE;		
		}
	    }
	}
	    break;
	    
	case EVp_VIL_HSIO: {
	    
	    EV_Lodi_LevelPreSetup( instance );
	    
	    TPAChannelIterator Loop(instance, TRUE);
	    while ((channel = Loop.Next()) != TR_NULL_PIN ) {
		int iidx     = (channel- HSIOTX1P) / 4;
		if( wr_cache[iidx] == FALSE ) {

		    reg_name           = BDRHREF;
		    binary_value       = reg_info[reg_name].write_cal(reg_name, channel, hsio_vih_arr[iidx], range);
		    evReg.Write( reg_name, channel, binary_value );
		    // sw register, need to convert to hardware register
		    reg_name           = BDRSREF;
		    hsio_vis_arr[iidx] = value - hsio_vih_arr[iidx];
		    binary_value       = reg_info[reg_name].write_cal(reg_name, channel, hsio_vis_arr[iidx], range);
		    evReg.Write( reg_name, channel, binary_value );
		    wr_cache[iidx]     = TRUE;		
		}
	    }
	    
	    EV_Lodi_LevelPosSetup( instance );
	    TR_DEBUG4 (OINT, BIT_3, 0, "evR_hsio_level_V_driver(%s, %d, %f %d)", reg_info[reg_name].name, instance, value, range);
	}
	    break;
	    
	case EVp_VOB: {
	    
	    TPAChannelIterator Loop(instance, TRUE);
	    while ((channel = Loop.Next()) != TR_NULL_PIN ) {
		int iidx     = (channel- HSIOTX1P) / 4;
		if( wr_cache[iidx] == FALSE ) {
		    tmp_value          = value -  hsio_vih_arr[iidx];
		    binary_value       = reg_info[reg_name].write_cal(reg_name, channel, tmp_value, range);
		    evReg.Write( BVSFTP, channel, binary_value );
		    evReg.Write( BVSFTN, channel, binary_value );
		    ev_conf.HSIO_State.SetHSIOVSFTVal( channel, tmp_value );
		    wr_cache[iidx]     = TRUE;
		}
	    }
	    TR_DEBUG4 (OINT, BIT_3, 0, "evR_hsio_level_V_driver(%s, %d, %f %d)", reg_info[reg_name].name, instance, value, range);
	}
	    break;
	    
	case EVp_EMPHASIS: {
	    
	    TPAChannelIterator Loop(instance, TRUE);
	    while ((channel = Loop.Next()) != TR_NULL_PIN ) {
		int iidx     = (channel- HSIOTX1P) / 4;
		if( wr_cache[iidx] == FALSE ) {
		    binary_value       = computePeakSettingFromPercentage(value);
		    evReg.Write( LOTXPRPKSD, channel, binary_value );
		    evReg.Write( LOTXPRPKSI, channel, binary_value );
		    wr_cache[iidx]     = TRUE;
		}
	    }
	}
	    break;
	    
	case EVp_EQUALIZATION: {
	    
	    TPAChannelIterator Loop(instance, TRUE);
	    while ((channel = Loop.Next()) != TR_NULL_PIN ) {
		int iidx     = (channel- HSIOTX1P) / 4;
		if( wr_cache[iidx] == FALSE ) {
		    binary_value       = compute_equalizer_bit( value );
		    evReg.Write( reg_name, channel, binary_value );
		    wr_cache[iidx]     = TRUE;	
		}
	    }
	}
	    break;
	case EVp_VOD:
	case EVp_VREF_HSIO: {
	    
	    TPAChannelIterator Loop(instance, TRUE);
	    while ((channel = Loop.Next()) != TR_NULL_PIN ) {
		int iidx     = (channel- HSIOTX1P) / 4;
		if( wr_cache[iidx] == FALSE ) {
		    binary_value       = reg_info[reg_name].write_cal(reg_name, channel, value, range);
		    evReg.Write( reg_name, channel, binary_value );
			wr_cache[iidx]     = TRUE;	
		}
	    }
	}
	    break;
	default: {
	    
	    TPAChannelIterator Loop(instance, TRUE);
	    while ((channel = Loop.Next()) != TR_NULL_PIN ) {
		int iidx     = (channel- HSIOTX1P) / 4;
		if( wr_cache[iidx] == FALSE ) {
		    binary_value      = reg_info[reg_name].write_cal(reg_name, channel, value, range);
		    evReg.Write( reg_name, channel, binary_value );
		    wr_cache[iidx]    = TRUE;	
		}
	    }
	}
	    break;   
	}  // switch
	
	
	//evReg.Write( CBALL,    0x0,  0x3 );
	//evReg.Write( BPEINH,   0x0,  0x2 );
	//evReg.Write( SLVLCTRL, 0x0,  0x2 ); 
	//evReg.Write( CBALL,    0x0,  0x2 );
	ev_set_delay (EVr_HSIO_LEVEL_DAC_DELAY);
	
    } else {
	TR_DEBUG0 (OINT, BIT_3, 0, "evR_hsio_level_V_driver() No action due to value = TR_NO_FLOAT");	
    }
    
    TR_DEBUG0 (OINT, BIT_3, 0, "evR_hsio_level_V_driver complete");
    return 0;
}
    
