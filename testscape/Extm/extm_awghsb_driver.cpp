/************************************************************************************************
	extm_driver.c	-	Driver code to be implemented
	Copyright 2001-2010, LTX Corporation, Westwood, MA

	Driver code needs to be implemented for each function automatically created by Cadence Syntax Parser.
*************************************************************************************************/

#include "awghsb/extm_wrapper_auto.h"
#include "extm_awghsb.h"
#include "mtplib/mtp_endian.hxx"
/*	add files to be included here if needed	*/

#include "IDrivers.h"
#include "InitTester.h" 
#include "tester_resource.h"

extern CHANNEL_MAP  awghsb_map[AWGHSB_MAX_CHANS];

#define AWGHSB_RESOURCE(chan)  (chan + AWGHSB1 - 1)
#define SWGHSB_RESOURCE(chan)  (chan + SWGHSB1 - 1)		//	possible alternative
#define MAX_SLOT 32 * 4 //32 slots * 4 cages
#define SLOT(x)   ((UINT)(awghsb_map[x-1].slot))
#define PIN(x)    ((UINT)(awghsb_map[x-1].pin))

//global debug flag
BOOL  AwgHsb_Debug  = false;
unsigned short AwgHsb_Debug_List[AWGHSB_MAX_CHANS];
unsigned short AwgHsb_Debug_Chan_Num = 0;

/*  Function for define_awghsb_define - non PC version  */
                                                                                                                                                         
int define_awghsb_define_s(const unsigned short *chan, const unsigned short cnt, const FP_define_awghsb_define *fp_define_awghsb_define)
{
    STISTATUS stiStatus = STISTATUS_OK;
    int sts = EXTM_PASS;
    const char *seq = NULL;

    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    const FP_define_awghsb_define& fp_data = *fp_define_awghsb_define;
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    if(fp_data.flags & flag_define_awghsb_define_sequencer)
        seq = fp_data.sequencer;
    else
        seq = fp_data.seq;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        stiStatus = awghsb->DefineSequence(slot, pin, seq);
        if(stiStatus != STISTATUS_OK)
            sts = AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                             
    return sts;
}

/*  Function for load_awghsb_load_wavelet - non PC version  */
                                                                                                                                                         
int load_awghsb_load_wavelet_s(const unsigned short *chan, const unsigned short cnt, const FP_load_awghsb_load_wavelet *fp_load_awghsb_load_wavelet)
{
    STISTATUS stiStatus = STISTATUS_OK;
    int sts = EXTM_PASS;
    BOOL reset_addr = TRUE;
    USHORT repeat = 0; //repeate infinite
    ULONG stop_offset = 0;
    USHORT loop_count = 0;
    const char *loop_back_wavelet = NULL;
    const char *asPattern = NULL;
    BOOL end_triggered = FALSE;
    BOOL immediate = FALSE;
    BOOL seq_jump = FALSE;
    USHORT set_flags = 0;
    USHORT rst_flags = 0;
    BOOL marker_enabled = FALSE;
    BOOL single_shot = FALSE;
    AWGHSB_WAVEFORM_TYPE wave;

    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    const FP_load_awghsb_load_wavelet& fp_data = *fp_load_awghsb_load_wavelet;

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(fp_data.flags & flag_load_awghsb_load_wavelet_inphase)
            reset_addr = FALSE;
        if(fp_data.flags & flag_load_awghsb_load_wavelet_repeat)
        {
            repeat = fp_data.repeat;
            if(fp_data.flags & flag_load_awghsb_load_wavelet_plus_samples)
            {
                stop_offset = fp_data.plus_samples;
                repeat += 1;
            }
        }
        if(fp_data.flags & flag_load_awghsb_load_wavelet_loop)
        {
            loop_count = fp_data.loop + 1;
            loop_back_wavelet = fp_data.to_pattern;
        }
        if(fp_data.flags & flag_load_awghsb_load_wavelet_as_pattern)
            asPattern = fp_data.as_pattern;
        if(fp_data.flags & flag_load_awghsb_load_wavelet_end_on_trigger)
        {
            end_triggered = true;
            if(fp_data.flags & flag_load_awghsb_load_wavelet_immediate)
                immediate = true;
        }
        if(fp_data.flags & flag_load_awghsb_load_wavelet_jump)
            seq_jump = true;
        if(fp_data.flags & flag_load_awghsb_load_wavelet_flag)
        {
            if(fp_data.flag < 1 || fp_data.flag > 8)
                return AWGHSB_INVALID_FLAG_STS;

            if(fp_data.to_b)
                set_flags = 1 << (fp_data.flag-1);
            else 
                rst_flags = 1 << (fp_data.flag-1);
        }
        else if(fp_data.flags & flag_load_awghsb_load_wavelet_flags)
        {
            set_flags = fp_data.to_w & 0xFF;
            rst_flags = ~set_flags;
        }
     
        if(fp_data.flags & flag_load_awghsb_load_wavelet_enable_markers)
        {
            marker_enabled = true;
            if(fp_data.flags & flag_load_awghsb_load_wavelet_single_shot)
                single_shot = true;
        }

        stiStatus = awghsb->CreateSequenceWaveName(slot, pin, fp_data.pattern,reset_addr,repeat,stop_offset,marker_enabled,
                                                   single_shot, loop_count, loop_back_wavelet, end_triggered, immediate, seq_jump,
                                                   set_flags, rst_flags, asPattern);
        if(stiStatus != STISTATUS_OK)
            sts = AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                           
    return sts;   
}

/*  Function for end_awghsb_end - non PC version    */
                                                                                                                                                         
int end_awghsb_end_s(const unsigned short *chan, const unsigned short cnt, const FP_end_awghsb_end *fp_end_awghsb_end)
{  
    int sts = EXTM_PASS;
    STISTATUS stiStatus = STISTATUS_OK;

    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    const FP_end_awghsb_end& fp_data = *fp_end_awghsb_end;
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    
    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        stiStatus = awghsb->EndDefineSequence(slot, pin);
        if(stiStatus != STISTATUS_OK)
            sts = AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                     
    return sts;
}

/*  Function for set_awghsb_set_flag - non PC version   */
                                                                                                                                                         
int set_awghsb_set_flag_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_set_flag *fp_set_awghsb_set_flag)
{
    int sts = EXTM_PASS;
                                                                                                                                                         
    STISTATUS stiStatus = STISTATUS_OK;
    USHORT flags = 0;
    BOOL   flag_val = false;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    const FP_set_awghsb_set_flag& fp_data = *fp_set_awghsb_set_flag;
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    
    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(fp_data.flags & flag_set_awghsb_set_flag_flag)
        {
            if(fp_data.flag < 1 || fp_data.flag > 8)
                return AWGHSB_INVALID_FLAG_STS;
            flags = fp_data.flag;
            flag_val = fp_data.to_b;
            stiStatus = awghsb->SetSequencerFlag(slot, pin, flags, flag_val);
        }
        else if(fp_data.flags & flag_set_awghsb_set_flag_flags)
        {
            flags = fp_data.to_w & 0xFF;
            stiStatus = awghsb->SetSequencerFlags(slot, pin, flags);
        }
        
        if(stiStatus != STISTATUS_OK)
            return AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                         
    return sts;
}
/*  Function for set_awghsb_set_seq_jump - non PC version   */
                                                                                                                                                         
int set_awghsb_set_seq_jump_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_set_seq_jump *fp_set_awghsb_set_seq_jump)
{
    int sts = EXTM_PASS;
                                                                                                                                                         
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    const FP_set_awghsb_set_seq_jump& fp_data = *fp_set_awghsb_set_seq_jump;
    const char *pattern;
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    USHORT slot_arr[MAX_SLOT];
    memset(slot_arr, 0, sizeof(USHORT) * MAX_SLOT);
    for (int i = 0; i < cnt; i++)
    {
        for (int j = i; j < cnt; j++)
        {
            if((SLOT(chan[i]) == SLOT(chan[j])) && ((chan[i] == chan[j] + 1) || (chan[i] == chan[j] - 1)))
            {
                slot_arr[SLOT(chan[i])] = 1; //dual trigger
                break;
            }
        }
    }
    pattern = fp_data.to;
    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(slot_arr[slot] == 1)
            pin = AWGHSB_CHAN_DUAL;
        if(slot_arr[slot] != 2)
        {
            stiStatus = awghsb->SetSequencerJumpAddress(slot, pin, pattern);
            if(slot_arr[slot] == 1)
                slot_arr[slot] = 2;
        }
        if(stiStatus != STISTATUS_OK)
            sts = AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                         
    return sts;
}

/*  Function for set_awghsb_sinewave - non PC version   */
                                                                                                                    
int set_awghsb_sinewave_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_sinewave *fp_set_awghsb_sinewave)
{
    int sts = EXTM_PASS;
                                                                                                                                                         
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    const FP_set_awghsb_sinewave& fp_data = *fp_set_awghsb_sinewave;
    USHORT slot_arr[MAX_SLOT];
    memset(slot_arr, 0, sizeof(USHORT) * MAX_SLOT);
    for (int i = 0; i < cnt; i++)
    {
        for (int j = i; j < cnt; j++)
        {
            if((SLOT(chan[i]) == SLOT(chan[j])) && ((chan[i] == chan[j] + 1) || (chan[i] == chan[j] - 1)))
            {
                slot_arr[SLOT(chan[i])] = 1; //dual trigger
                break;
            }
        }
    }
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    double freq = fp_data.freq_double;
    if(fp_data.flags & flag_set_awghsb_sinewave_freq_float)
        freq = (double)fp_data.freq_float;
    double phase = fp_data.phase_double;
    if(fp_data.flags & flag_set_awghsb_sinewave_phase_float)
        phase = fp_data.phase_float;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(slot_arr[slot] == 1)
            pin = AWGHSB_CHAN_DUAL;
        if(slot_arr[slot] != 2)
        {
            stiStatus = awghsb->GenerateSineWave(slot, pin, freq,phase);
            if(slot_arr[slot] == 1)
                slot_arr[slot] = 2;
        }
        if(stiStatus != STISTATUS_OK)
            sts = AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                         
    return sts;    
}

/*  Function for read_awghsb_read_flag - non PC version */
                                                                                                                                                         
int read_awghsb_read_flag_s(const unsigned short *chan, const unsigned short cnt, const FP_read_awghsb_read_flag *fp_read_awghsb_read_flag)
{
    int sts = EXTM_PASS;
                                                                                                                                                         
    STISTATUS stiStatus = STISTATUS_OK;
    USHORT val = 0;
    BOOL res = FALSE;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    const FP_read_awghsb_read_flag& fp_data = *fp_read_awghsb_read_flag;
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    if(fp_data.flags & flag_read_awghsb_read_flag_flag)
    {
        if (PUSH_START (cnt * sizeof(BOOL)) != EXTM_PASS)
            return EXTM_FAULT;
    }
    else
    {
        if (PUSH_START (cnt * sizeof(USHORT)) != EXTM_PASS)
            return EXTM_FAULT;
    }

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        stiStatus = awghsb->ReadSequencerFlag(slot, pin, &val);
        if(stiStatus != STISTATUS_OK)
            return AWGHSB_DRIVER_ERROR_STS;
        if(fp_data.flags & flag_read_awghsb_read_flag_flag)
        {
            USHORT mask = 1 << (fp_data.flag - 1);
            res = val & mask ? true : false;
            PUSH_BOOL(res);
        }
        else
            PUSH_WORD(val);    
    }
    
    PUSH_END ();  
    return sts;
}
/*	Function for connect_awghsb_channel - non PC version	*/

int connect_awghsb_channel_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_awghsb_channel *fp_connect_awghsb_channel)
{
    int sts = EXTM_PASS;
    BOOL external_offset = FALSE;   
    BOOL user_coax = FALSE;
    BOOL sys_coax  = FALSE;
    BOOL cal_coax  = FALSE;
    const FP_connect_awghsb_channel& fp_data = *fp_connect_awghsb_channel;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        AWGHSB_CONN_TYPE connectionType = AWGHSB_CONN_NONE;

        if (fp_data.flags & flag_connect_awghsb_channel_output_a)
        {
            if (fp_data.flags & flag_connect_awghsb_channel_balanced)
                connectionType = AWGHSB_CONN_DUT_DIFF_A;
            else if (fp_data.flags & flag_connect_awghsb_channel_single_ended_pos)
                connectionType = AWGHSB_CONN_DUT_SE_P_A;
            else if (fp_data.flags & flag_connect_awghsb_channel_single_ended_neg)
                connectionType = AWGHSB_CONN_DUT_SE_N_A;
        }
        else if (fp_data.flags & flag_connect_awghsb_channel_output_b)
        {
            if (fp_data.flags & flag_connect_awghsb_channel_balanced)
                connectionType = AWGHSB_CONN_DUT_DIFF_B;
            else if (fp_data.flags & flag_connect_awghsb_channel_single_ended_pos)
                connectionType = AWGHSB_CONN_DUT_SE_P_B;
            else if (fp_data.flags & flag_connect_awghsb_channel_single_ended_neg)
                connectionType = AWGHSB_CONN_DUT_SE_N_B;
        }
        else if (fp_data.flags & flag_connect_awghsb_channel_user_coax)
        {
            connectionType = AWGHSB_CONN_COAX_USER;
        }
        else if (fp_data.flags & flag_connect_awghsb_channel_system_coax)
        {
            connectionType = AWGHSB_CONN_COAX_SYS;
        }
        else if (fp_data.flags & flag_connect_awghsb_channel_system_cal_coax)
        {
            connectionType = AWGHSB_CONN_COAX_CAL;
        }
        if(fp_data.flags & flag_connect_awghsb_channel_user_coax_flag)
            user_coax = TRUE;
        if(fp_data.flags & flag_connect_awghsb_channel_system_coax_flag)
            sys_coax = TRUE;
        if(fp_data.flags & flag_connect_awghsb_channel_system_cal_coax_flag)
            cal_coax = TRUE;
        if (fp_data.flags & flag_connect_awghsb_channel_external_offset)
        {
            external_offset = TRUE;
        }
        if(awghsb->Connect( slot,  pin, connectionType, AWGHSB_RANGE_NO_CHANGE, AWGHSB_FILTER_NO_CHANGE, external_offset,user_coax,sys_coax,cal_coax) == STISTATUS_ERROR)
            sts = AWGHSB_DRIVER_ERROR_STS;
    }
	return sts;
}
/*  Function for connect_awghsb_analog - non PC version */
                                                                                                                                                       
int connect_awghsb_analog_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_awghsb_analog *fp_connect_awghsb_analog)
{

    int sts = EXTM_PASS;
    const FP_connect_awghsb_analog& fp_data = *fp_connect_awghsb_analog;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        AWGHSB_CONN_TYPE connectionType = AWGHSB_CONN_NONE;

        if (fp_data.flags & flag_connect_awghsb_analog_analog_bus) 
        {
            if (fp_data.flags & flag_connect_awghsb_analog_output_a)
            {
                if (fp_data.flags & flag_connect_awghsb_analog_kelvin)
                {
                    if (fp_data.flags & flag_connect_awghsb_analog_balanced)
                        connectionType = AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN;
                    else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_pos)
                        connectionType = AWGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN;
                    else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_neg)
                        connectionType = AWGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN;
                }
                else
                {
                    if (fp_data.flags & flag_connect_awghsb_analog_balanced)
                        connectionType = AWGHSB_CONN_DUT_DIFF_A_ABUS_1_3;
                    else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_pos)
                        connectionType = AWGHSB_CONN_DUT_SE_P_A_ABUS_1;
                    else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_neg)
                        connectionType = AWGHSB_CONN_DUT_SE_N_A_ABUS_3;
                }
            }
            else if (fp_data.flags & flag_connect_awghsb_analog_output_b)
            {
                if (fp_data.flags & flag_connect_awghsb_analog_kelvin)
                {
                    if (fp_data.flags & flag_connect_awghsb_analog_balanced)
                        connectionType = AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN;
                    else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_pos)
                        connectionType = AWGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN;
                    else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_neg)
                        connectionType = AWGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN;                  
                }
                else
                {
                    if (fp_data.flags & flag_connect_awghsb_analog_balanced)
                        connectionType = AWGHSB_CONN_DUT_DIFF_B_ABUS_1_3;
                    else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_pos)
                        connectionType = AWGHSB_CONN_DUT_SE_P_B_ABUS_1;
                    else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_neg)
                        connectionType = AWGHSB_CONN_DUT_SE_N_B_ABUS_3;
                }
            }
            else
            {
                if (fp_data.flags & flag_connect_awghsb_analog_balanced)
                    connectionType = AWGHSB_CONN_ABUS_DIFF;
                else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_pos)
                    connectionType = AWGHSB_CONN_ABUS_SE_P;
                else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_neg)
                    connectionType = AWGHSB_CONN_ABUS_SE_N;
            }
        }
        else if (fp_data.flags & flag_connect_awghsb_analog_cal_bus)
        {
            if (fp_data.flags & flag_connect_awghsb_analog_balanced)    
                connectionType = AWGHSB_CONN_CAL_DIFF;
            else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_pos)
                connectionType = AWGHSB_CONN_CAL_SE_P;
            else if (fp_data.flags & flag_connect_awghsb_analog_single_ended_neg)
                connectionType = AWGHSB_CONN_CAL_SE_N;
        }
        
        if(awghsb->Connect( slot,  pin, connectionType, AWGHSB_RANGE_NO_CHANGE, AWGHSB_FILTER_NO_CHANGE, FALSE,FALSE,FALSE,FALSE) == STISTATUS_ERROR)
            sts = AWGHSB_DRIVER_ERROR_STS;
    }
    return sts;  
}
                                                                                                                                                       
/*	Function for connect_awghsb_trigger - non PC version	*/

int connect_awghsb_trigger_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_awghsb_trigger *fp_connect_awghsb_trigger)
{
    int sts = EXTM_PASS;
    const FP_connect_awghsb_trigger& fp_data = *fp_connect_awghsb_trigger;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    int syncLine;
    AWGHSB_SYNC_CONNECT sync_con;

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    
    sync_con = AWGHSB_SYNC_TRIGGER;
    if(fp_data.flags & flag_connect_awghsb_trigger_start)
        sync_con = AWGHSB_SYNC_START;
    else if(fp_data.flags & flag_connect_awghsb_trigger_stop)
        sync_con = AWGHSB_SYNC_STOP;
    else if(fp_data.flags & flag_connect_awghsb_trigger_singlestep)
        sync_con = AWGHSB_SYNC_SINGLESTEP;
    else if(fp_data.flags & flag_connect_awghsb_trigger_next)
        sync_con = AWGHSB_SYNC_NEXT;
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        if(fp_data.flags & flag_connect_awghsb_trigger_syncref)
		{
            syncLine = 0;	//	evm_get_syncref_destination_line(fp_data.syncref, AWGHSB_RESOURCE(*chan));
			if ( syncLine < 0 ) 
			{
				syncLine = 0;	//	evm_get_syncref_destination_line(fp_data.syncref, SWGHSB_RESOURCE(*chan));
			}
		}
        else if(fp_data.flags & flag_connect_awghsb_trigger_sync)
            syncLine = fp_data.sync;
        else
            syncLine = fp_data.syncw;
        stiStatus = awghsb->ConnectSyncTrigger ( slot,  pin, sync_con, (SYNCBUS_LINE)(syncLine - 1));
        if(stiStatus != STISTATUS_OK)
            sts =  AWGHSB_DRIVER_ERROR_STS;
    }

    return sts;       
}

/*  Function for connect_awghsb_marker_to - non PC version  */
                                                                                                                                                           
int connect_awghsb_marker_to_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_awghsb_marker_to *fp_connect_awghsb_marker_to)
{
    int sts = EXTM_PASS;
    const FP_connect_awghsb_marker_to& fp_data = *fp_connect_awghsb_marker_to;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    int syncLine;

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin  = PIN  (*chan);

        if(fp_data.flags & flag_connect_awghsb_marker_to_syncref)
		{
            syncLine = 0;	//	evm_get_syncref_source_line(fp_data.syncref, AWGHSB_RESOURCE(*chan));
			if ( syncLine < 0 ) 
			{
				syncLine = 0;	//	evm_get_syncref_source_line(fp_data.syncref, SWGHSB_RESOURCE(*chan));
			}
		}
        else if(fp_data.flags & flag_connect_awghsb_marker_to_sync)
            syncLine = fp_data.sync;
        else
            syncLine = fp_data.syncw;
        stiStatus = awghsb->ConnectMarker ( slot,  pin, (SYNCBUS_LINE)(syncLine - 1));
        if(stiStatus != STISTATUS_OK)
            sts =  AWGHSB_DRIVER_ERROR_STS;
    }

    return sts;          
}
                                                                                                                                                           
/*  Function for disconnect_awghsb_marker_from - non PC version */
                                                                                                                                                           
int disconnect_awghsb_marker_from_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_awghsb_marker_from *fp_disconnect_awghsb_marker_from)
{
    int sts = EXTM_PASS;
                                                                                                                                                           
    const FP_disconnect_awghsb_marker_from& fp_data = *fp_disconnect_awghsb_marker_from;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin  = PIN  (*chan);

        stiStatus = awghsb->DisconnectMarker ( slot,  pin);
        if(stiStatus != STISTATUS_OK)
            sts =  AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                           
    return sts;
}

/*  Function for load_awghsb_markers - non PC version   */
                                                                                                                                                           
int load_awghsb_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_load_awghsb_marker *fp_load_awghsb_marker)
{
    int sts = EXTM_PASS;
                                                                                                                                                           
    const FP_load_awghsb_marker& fp_data = *fp_load_awghsb_marker;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    BOOL singleShot = false;

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    if(fp_data.flags & flag_load_awghsb_marker_single_shot)
        singleShot = true;
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin  = PIN  (*chan);

        stiStatus = awghsb->LoadMarker ( slot, pin, fp_data.pattern, fp_data.with, singleShot);
        if(stiStatus != STISTATUS_OK)
            sts =  AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                           
    return sts;
}

/*  Function for clear_awghsb_all_marker - non PC version   */
                                                                                                                                                           
int clear_awghsb_all_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_clear_awghsb_all_marker *fp_clear_awghsb_all_marker)
{
    int sts = EXTM_PASS;
                                                                                                                                                           
    const FP_clear_awghsb_all_marker& fp_data = *fp_clear_awghsb_all_marker;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin  = PIN  (*chan);

        stiStatus = awghsb->ClearAllMarkers( slot, pin);
        if(stiStatus != STISTATUS_OK)
            sts =  AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                           
    return sts;
}

/*  Function for clear_awghsb_a_marker - non PC version */
                                                                                                                                                      
int clear_awghsb_a_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_clear_awghsb_a_marker *fp_clear_awghsb_a_marker)
{
    int sts = EXTM_PASS;
                                                                                                                                                      
    const FP_clear_awghsb_a_marker& fp_data = *fp_clear_awghsb_a_marker;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin  = PIN  (*chan);

        stiStatus = awghsb->ClearMarker( slot, pin,fp_data.pattern);
        if(stiStatus != STISTATUS_OK)
            sts =  AWGHSB_DRIVER_ERROR_STS;
    }
                                                                                                                                                      
    return sts;
}

/*	Function for connect_awghsb_flag - non PC version	*/

int connect_awghsb_flag_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_awghsb_flag *fp_connect_awghsb_flag)
{
	int sts = EXTM_PASS;

	/* Implement the function here */

	return sts;
}

/*	Function for disconnect_awghsb_channel - non PC version	*/

int disconnect_awghsb_channel_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_awghsb_channel *fp_disconnect_awghsb_channel)
{
	int sts = EXTM_PASS;
    const FP_disconnect_awghsb_channel& fp_data = *fp_disconnect_awghsb_channel;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    if(cnt == 0) //disconnect all boards
    {
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (awghsb->IsThis(i))
            {
                if(awghsb->Disconnect(i,AWGHSB_CHAN_DUAL) == STISTATUS_ERROR)
                    return AWGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        for (int i = 0 ; i < cnt ; i++)
        {
            UINT slot = SLOT (chan[i]);
            UINT pin = PIN (chan[i]);
            if (awghsb->Disconnect ( slot,  pin) == STISTATUS_ERROR)
                sts = AWGHSB_DRIVER_ERROR_STS;
        }
    }
    return sts;
}

/*	Function for disconnect_awghsb_trigger - non PC version	*/

int disconnect_awghsb_trigger_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_awghsb_trigger *fp_disconnect_awghsb_trigger)
{
    int sts = EXTM_PASS;
    const FP_disconnect_awghsb_trigger& fp_data = *fp_disconnect_awghsb_trigger;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    AWGHSB_SYNC_CONNECT sync_con;

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    sync_con = AWGHSB_SYNC_TRIGGER;
    if(fp_data.flags & flag_disconnect_awghsb_trigger_start)
        sync_con = AWGHSB_SYNC_START;
    else if(fp_data.flags & flag_disconnect_awghsb_trigger_stop)
        sync_con = AWGHSB_SYNC_STOP;
    else if(fp_data.flags & flag_disconnect_awghsb_trigger_singlestep)
        sync_con = AWGHSB_SYNC_SINGLESTEP;
    else if(fp_data.flags & flag_disconnect_awghsb_trigger_next)
        sync_con = AWGHSB_SYNC_NEXT;
    
    if(cnt == 0) //disconnect all boards
    {
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (awghsb->IsThis(i))
            {
                if(awghsb->DisconnectSyncTrigger(i,AWGHSB_CHAN_DUAL,sync_con) == STISTATUS_ERROR)
                    return AWGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        for (int i = 0 ; i < cnt ; i++)
        {
            UINT slot = SLOT (chan[i]);
            UINT pin = PIN (chan[i]);
            if (awghsb->DisconnectSyncTrigger( slot,  pin,sync_con) == STISTATUS_ERROR)
                sts = AWGHSB_DRIVER_ERROR_STS;
        }
    }
    return sts;  
}

/*	Function for disconnect_awghsb_flag - non PC version	*/

int disconnect_awghsb_flag_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_awghsb_flag *fp_disconnect_awghsb_flag)
{
	int sts = EXTM_PASS;

	/* Implement the function here */

	return sts;
}

/*	Function for execute_awghsb_ltx_rly_dump - non PC version	*/

int execute_awghsb_ltx_rly_dump_s(const unsigned short *chan, const unsigned short cnt, const FP_execute_awghsb_ltx_rly_dump *fp_execute_awghsb_ltx_rly_dump)
{
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(awghsb->DumpAllRelaysInfo (slot, pin) != STISTATUS_OK)
            return AWGHSB_DRIVER_ERROR_STS;
    }
    
    return EXTM_PASS;         
}
/*	Function for execute_awghsb_ltx_seq_dump - non PC version	*/

int execute_awghsb_ltx_seq_dump_s(const unsigned short *chan, const unsigned short cnt, const FP_execute_awghsb_ltx_seq_dump *fp_execute_awghsb_ltx_seq_dump)
{
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(awghsb->DumpAllSequences (slot, pin) != STISTATUS_OK)
            return AWGHSB_DRIVER_ERROR_STS;
    }
    
    return EXTM_PASS;         
}
/*	Function for initialize_awghsb_board - non PC version	*/

int initialize_awghsb_board_s(const unsigned short *chan, const unsigned short cnt, const FP_initialize_awghsb_board *fp_initialize_awghsb_board)
{

    int sts = EXTM_PASS;
    STISTATUS stiStatus = STISTATUS_OK;
    const FP_initialize_awghsb_board& fp_data = *fp_initialize_awghsb_board;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    BOOL hard_reset = FALSE;

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    if(fp_data.flags & flag_initialize_awghsb_board_ltx_internal)
        hard_reset = TRUE;

    if(cnt == 0)
    {
        //stiStatus = awghsb->AllBoardInit();
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (awghsb->IsThis(i))
            {
                if(fp_data.flags & flag_initialize_awghsb_board_sequencer ||
                   fp_data.flags & flag_initialize_awghsb_board_seq)
                    stiStatus = awghsb->InitSequencer(i,AWGHSB_CHAN_DUAL);
                else 
                    stiStatus = awghsb->BoardInit(i,hard_reset,FALSE);
                if(stiStatus == STISTATUS_ERROR)
                    sts = AWGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        UINT last_slot = 0;
        UINT slot;
        UINT pin;
        for(int i = 0 ; i < cnt ; i++)
        {
            slot = SLOT (chan[i]);
            pin  = PIN(chan[i]);
            if(fp_data.flags & flag_initialize_awghsb_board_sequencer ||
               fp_data.flags & flag_initialize_awghsb_board_seq)
                    stiStatus = awghsb->InitSequencer(slot,pin);
            else
                if(slot != last_slot)
                {
                    if (awghsb->IsThis(slot))
                    {
                       stiStatus = awghsb->BoardInit(slot,hard_reset,FALSE);
                       
                    }
                    last_slot = slot;
                }
                
        }
    }

    return sts;
}

/*	Function for load_awghsb_pattern - non PC version	*/

int load_awghsb_pattern_s(const unsigned short *chan, const unsigned short cnt, const FP_load_awghsb_pattern *fp_load_awghsb_pattern)
{
    int sts = EXTM_PASS;
    BOOL complex = false;
    BOOL scaling = TRUE;
    const FP_load_awghsb_pattern& fp_data = *fp_load_awghsb_pattern;
    STISTATUS stiStatus = STISTATUS_OK;
    double sampleRate = 0.0;

    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    if(fp_data.flags & flag_load_awghsb_pattern_complex)
        complex = true;
    if(fp_data.flags & flag_load_awghsb_pattern_disable_scaling)
        scaling = false;
    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin  = PIN (chan[i]);
        if(fp_data.flags & flag_load_awghsb_pattern_sample_rate)
            sampleRate =  fp_data.sample_rate;
        else
			scaling = FALSE;
        if(fp_data.flags & flag_load_awghsb_pattern_data_word)
        {
            if(sampleRate != 0)
                return AWGHSB_FEATURE_NOT_SUPPORTED_STS;
            
            ULONG points = fp_data.data_word_len;
            stiStatus = awghsb->LoadWaveNameBinary(slot, pin, fp_data.pattern, points,complex, fp_data.data_word);
            if(stiStatus == STISTATUS_ERROR)
                sts = AWGHSB_DRIVER_ERROR_STS;
        }
        else if(fp_data.flags & flag_load_awghsb_pattern_data_float)
        { 
            ULONG points = fp_data.data_float_len;
            stiStatus = awghsb->LoadWaveName(slot, pin, fp_data.pattern, points,complex, fp_data.data_float, NULL, sampleRate,scaling);
            if(stiStatus == STISTATUS_ERROR)
                sts = AWGHSB_DRIVER_ERROR_STS;
        }
        else
        {
            ULONG points = fp_data.data_double_len;
            stiStatus = awghsb->LoadWaveName(slot, pin, fp_data.pattern, points, complex, fp_data.data_double, NULL, sampleRate,scaling);
            if(stiStatus == STISTATUS_ERROR)
                sts = AWGHSB_DRIVER_ERROR_STS;
        }
    } 
	return sts;
}

int read_awghsb_read_s(const unsigned short *chan, const unsigned short cnt, const FP_read_awghsb_read *fp_read_awghsb_read)
{
    
    unsigned short   *shortData = NULL;
    ULONG            *longData  = NULL;
    ULONG             numPoints = 0;
    ULONG             startAddress;
    int               pushError;
    int               i,j;
    BOOL              complex = false;
    BOOL              sixteenBits = false;

    const FP_read_awghsb_read& fp_data = *fp_read_awghsb_read;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
   
    numPoints = fp_data.for_; 
    startAddress = fp_data.mem_addr;

    if(fp_data.flags & flag_read_awghsb_read_complex)
        complex = true;

    if (fp_data.flags & flag_read_awghsb_read_into_word)
    {
        sixteenBits = true;
        shortData = (unsigned short *)malloc(numPoints * sizeof(unsigned short));
        if (NULL == shortData)
            return AWGHSB_DRIVER_ERROR_STS;
        pushError = PUSH_START(cnt * numPoints * sizeof (short));
        if (EXTM_PASS != pushError)
        {
            free ((void *)shortData);
            return pushError;
        }
    }
    
    else if (fp_data.flags & flag_read_awghsb_read_into_lword)
    {
        sixteenBits = false;
        longData = (ULONG *)malloc(numPoints * sizeof(ULONG));
        if (NULL == longData)
            return AWGHSB_DRIVER_ERROR_STS;
        pushError = PUSH_START(cnt * numPoints * sizeof (ULONG));
        if (EXTM_PASS != pushError)
        {
            free ((void *)longData);
            return pushError;
        }
    }
    for (i = 0 ; i < cnt ; i++)
    {      
        UINT slot = SLOT (chan[i]);
        UINT pin  = PIN (chan[i]);
        if(sixteenBits)
        {
            
            awghsb->Read16BitData(slot, pin, startAddress, numPoints, shortData, complex);
            if (STISTATUS_ERROR == stiStatus)
            {
                free ( (void *)shortData );
                return AWGHSB_DRIVER_ERROR_STS;
            }
            pushError = PUSH_BLOCK((void*)shortData, numPoints * sizeof(unsigned short));
            if (EXTM_PASS != pushError)
            {
                free ((void *)shortData);
                return pushError;
            }
        }
        else
        {
            awghsb->Read32BitData(slot, pin, startAddress, numPoints, longData, complex);
            if (STISTATUS_ERROR == stiStatus)
            {
                free ( (void *)longData );
                return AWGHSB_DRIVER_ERROR_STS;
            }
            pushError = PUSH_BLOCK((void*)longData, numPoints * sizeof(unsigned int));
            if (EXTM_PASS != pushError)
            {
                free ((void *)longData);
                return pushError;
            }
        }        
    }

    
    // Finish Data Transfer
    pushError = PUSH_END();
    if (EXTM_PASS != pushError)
        return pushError;
    // free data
    if(shortData)
        free((void *)shortData);
    else if(longData)
        free((void*)longData);

    return EXTM_PASS;   
}

/*  Function for read_awghsb_read_intp - non PC version */
                                                                                                                        
int read_awghsb_read_intp_s(const unsigned short *chan, const unsigned short cnt, const FP_read_awghsb_read_intp *fp_read_awghsb_read_intp)
{
    const FP_read_awghsb_read_intp& fp_data = *fp_read_awghsb_read_intp;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    AWGHSB_WAVEFORM_TYPE wave;
    USHORT size = sizeof(unsigned short);

    if(fp_data.flags & flag_read_awghsb_read_intp_sample_rate)
        size = sizeof(double);

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    
    if (PUSH_START (cnt * size) != EXTM_PASS)
        return AWGHSB_DRIVER_ERROR_STS;
    
    for (int i = 0 ; i < cnt ; i++)
    {

        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        if(!(awghsb->GetWaveform(slot, pin, fp_data.pattern, wave)))
            return AWGHSB_UNLOADED_WAVEFORM_STS;
        
        if(fp_data.flags & flag_read_awghsb_read_intp_sample_rate)
            PUSH_DOUBLE(wave.dacRate);
        else if(fp_data.flags & flag_read_awghsb_read_intp_sw)
            PUSH_WORD(wave.swIntpRatio);
        else if(fp_data.flags & flag_read_awghsb_read_intp_hw)
            PUSH_WORD(wave.hwIntpRatio);
        else
            return EXTM_FAULT;
    }
    PUSH_END ();            
    return EXTM_PASS;
    int sts = EXTM_PASS;
                                                                                                                        
    /* Implement the function here */
                                                                                                                        
    return sts;
}
/*	Function for read_awghsb_ltx_reg - non PC version	*/

int read_awghsb_ltx_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_read_awghsb_ltx_reg *fp_read_awghsb_ltx_reg)
{
    const FP_read_awghsb_ltx_reg& fp_data = *fp_read_awghsb_ltx_reg;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    if (PUSH_START (cnt * sizeof(unsigned short)) != EXTM_PASS)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {

        UINT slot = SLOT (chan[i]);
        unsigned short value;
        boolean twice = false;
        if(fp_data.flags & flag_read_awghsb_ltx_reg_twice)
            twice = true;
        awghsb->ReadRegister(slot, fp_data.reg, &value, twice);
        PUSH_WORD(value);
    }
    PUSH_END ();            
    return EXTM_PASS;
}

/*	Function for set_awghsb_offset - non PC version	*/

int set_awghsb_offset_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_offset *fp_set_awghsb_offset)
{
	int sts = EXTM_PASS;

    const FP_set_awghsb_offset& fp_data = *fp_set_awghsb_offset;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        AWGHSB_OFFSET_TYPE offsetType = AWGHSB_OFFSET_NONE;
        float dacValue = 0.0;
        if (fp_data.flags & flag_set_awghsb_offset_ground)
        {
            offsetType = AWGHSB_OFFSET_GND;
        }
        else if (fp_data.flags & flag_set_awghsb_offset_val_float)
        {
            offsetType = AWGHSB_OFFSET_DAC;
            dacValue = fp_data.val_float;
        }
        else if(fp_data.flags & flag_set_awghsb_offset_val_double)
        {
            offsetType = AWGHSB_OFFSET_DAC;
            dacValue = (float)fp_data.val_double;
        }
        stiStatus = awghsb->SetOffsetReference (slot, pin, offsetType, dacValue);
        if(stiStatus == STISTATUS_ERROR)
            sts = AWGHSB_DRIVER_ERROR_STS;
    }
	return sts;
}

/*	Function for set_awghsb_offset - PC version	*/

int set_awghsb_offset_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_offset fp_set_awghsb_offset[])
{
    int sts = EXTM_PASS;
    
    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_awghsb_offset_s(chan, 1, &fp_set_awghsb_offset[i]);
        if(sts != EXTM_PASS)
        {
            sts = AWGHSB_DRIVER_ERROR_STS;
            break;
        }
    }
    return sts;
}

/*	Function for set_awghsb_max - non PC version	*/

int set_awghsb_range_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_range *fp_set_awghsb_range)
{
    int sts = EXTM_PASS;

    const FP_set_awghsb_range& fp_data = *fp_set_awghsb_range;
    STISTATUS stiStatus = STISTATUS_OK;
    AWGHSB_FILTER filtr;
    double filter_val;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        if(fp_data.flags & flag_set_awghsb_range_lpf)
        {
            if((fp_data.flags & flag_set_awghsb_range_val_float) || (fp_data.flags & flag_set_awghsb_range_val_double))
            {
                if (fp_data.flags & flag_set_awghsb_range_val_float)
                    filter_val = fp_data.val_float;
                else
                    filter_val = fp_data.val_double;
                stiStatus = awghsb->SetFilter(slot, pin, filter_val);
            }
            else
            {
                filtr = AWGHSB_FILTER_BYPASS;
                if(fp_data.flags & flag_set_awghsb_range_enum_filter)
                {
                    if((awghsb->IsSwgHsb(slot) && fp_data.enum_filter == AWGHSB_FILTER_70MHZ) ||
                       (!awghsb->IsSwgHsb(slot) && fp_data.enum_filter == AWGHSB_FILTER_10MHZ))
                        return AWGHSB_INVALID_FILTER_STS;
                    filtr = (AWGHSB_FILTER)(AWGHSB_FILTER_NONE + fp_data.enum_filter);
                }
                stiStatus = awghsb->SetFilter(slot, pin,filtr);
            }
        }

        if(stiStatus == STISTATUS_OK)
        {
            if(fp_data.flags & flag_set_awghsb_range_max_float)
                stiStatus = awghsb->SetRange(slot, pin, fp_data.max_float);
            else if(fp_data.flags & flag_set_awghsb_range_max_double)
                stiStatus = awghsb->SetRange(slot, pin, fp_data.max_double);
            if(stiStatus == STISTATUS_ERROR)
                return AWGHSB_DRIVER_ERROR_STS;
        }     
    }

    return sts;
}

/*	Function for set_awghsb_max - PC version	*/

int set_awghsb_range_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_range fp_set_awghsb_range[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_awghsb_range_s(chan, 1, &fp_set_awghsb_range[i]);
        if(sts != EXTM_PASS)
            break;
    }

    return sts;
}

/*	Function for set_awghsb_dc_output - non PC version	*/

int set_awghsb_dc_output_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_dc_output *fp_set_awghsb_dc_output)
{
    int sts = EXTM_PASS;

    const FP_set_awghsb_dc_output& fp_data = *fp_set_awghsb_dc_output;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        float val = fp_data.dc_output_float;

        if(fp_data.flags & flag_set_awghsb_dc_output_dc_output_double)
            val = (float)fp_data.dc_output_double;

        stiStatus = awghsb->SetDcOutput(slot, pin, val);

        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;
}


/*	Function for set_awghsb_dc_output - PC version	*/

int set_awghsb_dc_output_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_dc_output fp_set_awghsb_dc_output[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_awghsb_dc_output_s(chan, 1, &fp_set_awghsb_dc_output[i]);
        if(sts != EXTM_PASS)
            break;
    }

    return sts;
}

/*  Function for set_awghsb_static_on_stop - non PC version */
                                                                                                                                               
int set_awghsb_static_on_stop_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_static_on_stop *fp_set_awghsb_static_on_stop)
{
    int sts = EXTM_PASS;

    const FP_set_awghsb_static_on_stop& fp_data = *fp_set_awghsb_static_on_stop;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        float val = fp_data.to_float;

        if(fp_data.flags & flag_set_awghsb_static_on_stop_to_double)
            val = (float)fp_data.to_double;

        stiStatus = awghsb->SetStaticDcOnStop(slot, pin, val);

        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;   
}
                                                                                                                                               
/*  Function for set_awghsb_static_on_stop - PC version */
                                                                                                                                               
int set_awghsb_static_on_stop_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_static_on_stop fp_set_awghsb_static_on_stop[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_awghsb_static_on_stop_s(chan, 1, &fp_set_awghsb_static_on_stop[i]);
        if(sts != EXTM_PASS)
            break;
    }

    return sts;   
}



/*  Function for set_awghsb_upconverter - non PC version    */

int set_awghsb_upconverter_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_upconverter *fp_set_awghsb_upconverter)
{
    BOOL invert = FALSE;

    const FP_set_awghsb_upconverter& fp_data = *fp_set_awghsb_upconverter;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    if(fp_data.flags & flag_set_awghsb_upconverter_invert)
        invert = TRUE;
    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        stiStatus = awghsb->SetUpconverterQ( slot, pin, invert);
        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;   
}

/*	Function for set_awghsb_sample_rate - non PC version	*/

int set_awghsb_sample_rate_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_sample_rate *fp_set_awghsb_sample_rate)
{
    int sts = EXTM_PASS;
    double sampleRate;
    double dac_rate;
    double lo_freq;
    double ratio;
    USHORT interpolation_ratio;
    StiAwgHsbBoard* board;
    StiAwgHsbShadow  *shadow;
    const FP_set_awghsb_sample_rate& fp_data = *fp_set_awghsb_sample_rate;
    STISTATUS stiStatus = STISTATUS_OK;
    AWGHSB_FILTER filtr;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        board = awghsb->GetBoard (slot);
        shadow = board->GetShadowPtr();
        if((fp_data.flags & flag_set_awghsb_sample_rate_dac_rate_double) ||
           (fp_data.flags & flag_set_awghsb_sample_rate_dac_rate_float))
        {
            dac_rate = fp_data.dac_rate_double;
            if(fp_data.flags & flag_set_awghsb_sample_rate_dac_rate_float)
                dac_rate = (double)fp_data.dac_rate_float;
            
            if(dac_rate < AWGHSB_MIN_CLOCK_FREQUENCY || dac_rate > AWGHSB_MAX_CLOCK_FREQUENCY)
                return AWGHSB_INVALID_DAC_RATE_STS;
            interpolation_ratio = 0;
            if(fp_data.flags & flag_set_awghsb_sample_rate_interpolation_ratio_word)
                interpolation_ratio = fp_data.interpolation_ratio_word;
            else if(fp_data.flags & flag_set_awghsb_sample_rate_interpolation_ratio_lword)
                interpolation_ratio = fp_data.interpolation_ratio_lword;
            else if(fp_data.flags & flag_set_awghsb_sample_rate_interpolation_ratio_int)
                interpolation_ratio = fp_data.interpolation_ratio_int;
            
            stiStatus = awghsb->SetClock( slot, AWGHSB_CLKSEL_DDS, dac_rate);
            if(stiStatus == STISTATUS_OK)
                stiStatus = awghsb->SetInterpolationRatio( slot, pin, (ULONG)interpolation_ratio);

            if(stiStatus != STISTATUS_OK)
                return AWGHSB_DRIVER_ERROR_STS;  
            shadow->SetSampleRate(pin, interpolation_ratio==0?dac_rate:dac_rate/interpolation_ratio);
        }
        else //user specified sample rate
        {      
            BOOL complex = FALSE;
            if(fp_data.flags & flag_set_awghsb_sample_rate_complex)
                complex = TRUE;
            sampleRate = fp_data.sample_rate_double;
            if(fp_data.flags & flag_set_awghsb_sample_rate_sample_rate_float)
                sampleRate = (double)fp_data.sample_rate_float;    
            
            stiStatus = awghsb->SetSampleRate( slot, AWGHSB_CLKSEL_DDS, sampleRate, complex);
            if(stiStatus != STISTATUS_OK)
                return AWGHSB_DRIVER_ERROR_STS;
            if(fp_data.flags & flag_set_awghsb_sample_rate_upconverter)
                dac_rate = shadow->GetClockFreq();
        }
        if(fp_data.flags & flag_set_awghsb_sample_rate_upconverter)
        {
            
            lo_freq = fp_data.carrier_freq_double;
            if(fp_data.flags & flag_set_awghsb_sample_rate_carrier_freq_float)
                lo_freq = (double)fp_data.carrier_freq_float;
            else if(fp_data.flags & flag_set_awghsb_sample_rate_lo_freq_double)
                lo_freq = fp_data.lo_freq_double;
            else if(fp_data.flags & flag_set_awghsb_sample_rate_lo_freq_float)
                lo_freq = (double)fp_data.lo_freq_float;

            awghsb->EnableDUC(slot,pin);
            stiStatus = awghsb->SetLoFrequency(slot, pin,lo_freq,dac_rate);
            if(stiStatus != STISTATUS_OK)
                return AWGHSB_DRIVER_ERROR_STS;
        }
        else
            awghsb->DisableDUC(slot,pin);
  

    }
    return EXTM_PASS;
}

/*	Function for set_awghsb_sample_rate - PC version	*/

int set_awghsb_sample_rate_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_sample_rate fp_set_awghsb_sample_rate[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_awghsb_sample_rate_s(chan, 1, &fp_set_awghsb_sample_rate[i]);
        if(sts != EXTM_PASS)
            break;
    }

    return sts;
}


/*	Function for set_awghsb_sample_clock - non PC version	*/

int set_awghsb_sample_clock_freq_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_sample_clock_freq *fp_set_awghsb_sample_clock_freq)
{
    int sts = EXTM_PASS;
    double sampleClock;
    StiAwgHsbBoard* board;
    StiAwgHsbShadow  *shadow;
    const FP_set_awghsb_sample_clock_freq& fp_data = *fp_set_awghsb_sample_clock_freq;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        board = awghsb->GetBoard (slot);
        shadow = board->GetShadowPtr();
        sampleClock = fp_data.sample_clock_double;
        if(fp_data.flags & flag_set_awghsb_sample_clock_freq_sample_clock_float)
            sampleClock = (double)fp_data.sample_clock_float;    
        awghsb->BoardInit(slot,FALSE,FALSE);
        stiStatus = awghsb->SetClock( slot, AWGHSB_CLKSEL_DDS, sampleClock);
        shadow->SetSampleRate(pin, sampleClock);
        if(stiStatus != STISTATUS_OK)
            return AWGHSB_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;
}
/*	Function for set_awghsb_sample_rate - PC version	*/

int set_awghsb_sample_clock_freq_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_sample_clock_freq fp_set_awghsb_sample_clock_freq[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_awghsb_sample_clock_freq_s(chan, 1, &fp_set_awghsb_sample_clock_freq[i]);
        if(sts != EXTM_PASS)
            break;
    }

    return sts;
}

/*  Function for set_awghsb_pattern_gain - non PC version   */

int set_awghsb_pattern_gain_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_pattern_gain *fp_set_awghsb_prn_gain)
{
     int sts = EXTM_PASS;

    const FP_set_awghsb_pattern_gain& fp_data = *fp_set_awghsb_prn_gain;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        float val = fp_data.pattern_gain_float;

        if(fp_data.flags & flag_set_awghsb_pattern_gain_pattern_gain_double)
            val = (float)fp_data.pattern_gain_double;

        stiStatus = awghsb->SetPatternGain(slot, pin, val);

        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
    }

    return sts;  
}

/*  Function for set_awghsb_pattern_gain - PC version   */

int set_awghsb_pattern_gain_m(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_pattern_gain fp_set_awghsb_pan_gain[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_awghsb_pattern_gain_s(chan, 1, &fp_set_awghsb_pan_gain[i]);
        if(sts != EXTM_PASS)
            break;
    }

    return sts;  
}

/*  Function for enable_awghsb_clock_mode - non PC version  */

int enable_awghsb_clock_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_enable_awghsb_clock_mode *fp_enable_awghsb_clock_mode)
{
    int sts = EXTM_PASS;

    const FP_enable_awghsb_clock_mode& fp_data = *fp_enable_awghsb_clock_mode;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(fp_data.flags & flag_enable_awghsb_clock_mode_low)
            stiStatus = awghsb->EnablePointClockDivider( slot, pin); //enable
        else
            stiStatus = awghsb->EnableExtendedMode( slot, pin); //enable

        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
    }

    return sts;
}
   
/*  Function for disable_awghsb_clock_mode - non PC version */

int disable_awghsb_clock_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_disable_awghsb_clock_mode *fp_disable_awghsb_clock_mode)
{   
    int sts = EXTM_PASS;
    
    const FP_disable_awghsb_clock_mode& fp_data = *fp_disable_awghsb_clock_mode;
    STISTATUS stiStatus = STISTATUS_OK;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(fp_data.flags & flag_disable_awghsb_clock_mode_low)
            stiStatus = awghsb->DisablePointClockDivider( slot, pin); //enable
        else
            stiStatus = awghsb->DisableExtendedMode( slot,pin); //disable
        
        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
    }
    
    return sts;
}


/*	Function for set_awghsb_clock - non PC version	*/

int set_awghsb_clock_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_clock *fp_set_awghsb_clock)
{
    int sts = EXTM_PASS;

    const FP_set_awghsb_clock& fp_data = *fp_set_awghsb_clock;
    STISTATUS stiStatus = STISTATUS_OK;
    AWGHSB_FILTER filtr;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(fp_data.flags & flag_set_awghsb_clock_clock)
        {
            AWGHSB_CLKSEL clockSelect = AWGHSB_CLKSEL_NONE;
            if(fp_data.flags & flag_set_awghsb_clock_internal)
                clockSelect = AWGHSB_CLKSEL_DDS;
            else if(fp_data.flags & flag_set_awghsb_clock_ltx_internal_use_coax)
                clockSelect =  AWGHSB_CLKSEL_EXT_SYS;
            stiStatus = awghsb->SelectClock( slot, clockSelect);
        }
        
        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;
}

/*	Function for set_awghsb_ltx_reg - non PC version	*/

int set_awghsb_ltx_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_ltx_reg *fp_set_awghsb_ltx_reg)
{
    const FP_set_awghsb_ltx_reg& fp_data = *fp_set_awghsb_ltx_reg;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
  
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        awghsb->WriteRegister(slot, fp_data.reg_s, fp_data.to_s);
    }
    return EXTM_PASS;
}

/*	Function for set_awghsb_ltx_debug - non PC version	*/

int set_awghsb_ltx_debug_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_ltx_debug *fp_set_awghsb_ltx_debug)
{
    const FP_set_awghsb_ltx_debug& fp_data = *fp_set_awghsb_ltx_debug;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
  
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        //Calling APIs that are not exposed to cadence - temporary code
        if(fp_data.flags & flag_set_awghsb_ltx_debug_debug_on)
        {
            awghsb->CadenceDebug(slot, pin, fp_data.debug);
        }
    }

    return EXTM_PASS;      
}

/*	Function for set_awghsb_ltx_rly_debug - non PC version	*/

int set_awghsb_ltx_rly_debug_s(const unsigned short *chan, const unsigned short cnt, const FP_set_awghsb_ltx_rly_debug *fp_set_awghsb_ltx_rly_debug)
{
    const FP_set_awghsb_ltx_rly_debug& fp_data = *fp_set_awghsb_ltx_rly_debug;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
  
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    AwgHsb_Debug = false;
    AwgHsb_Debug_Chan_Num = 0;
    if(fp_data.flags & flag_set_awghsb_ltx_rly_debug_on)
    {
        AwgHsb_Debug = true;
        for(AwgHsb_Debug_Chan_Num; AwgHsb_Debug_Chan_Num < cnt; AwgHsb_Debug_Chan_Num++)
            AwgHsb_Debug_List[AwgHsb_Debug_Chan_Num] = chan[AwgHsb_Debug_Chan_Num];
    }
    return EXTM_PASS;       
}

/*	Function for start_awghsb_pattern - non PC version	*/

int start_awghsb_pattern_s
(const unsigned short *chan, const unsigned short cnt, const FP_start_awghsb_pattern *fp_start_awghsb_pattern)
{
    
    STISTATUS status = STISTATUS_OK;
    USHORT slot_arr[MAX_SLOT];
    const FP_start_awghsb_pattern& fp_data = *fp_start_awghsb_pattern;
    BOOL triggered = FALSE;
    BOOL singlestep = FALSE;
    BOOL dual = FALSE;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    const char *seq = NULL;

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    unsigned long offset = 0;
    unsigned long points = 0;
    unsigned short loop  = 0;

    memset(slot_arr, 0, sizeof(USHORT) * MAX_SLOT);
    if(fp_data.flags & flag_start_awghsb_pattern_triggered)
        triggered = TRUE;
    if(fp_data.flags & flag_start_awghsb_pattern_singlestep)
        singlestep = TRUE;
    if(fp_data.flags & flag_start_awghsb_pattern_sequencer)
        seq = fp_data.sequencer;
    else
        seq = fp_data.seq;
    if(fp_data.flags & flag_start_awghsb_pattern_dual)
        dual = TRUE;
    for (int i = 0; i < cnt; i++)
    {
        for (int j = i; j < cnt; j++)
        {
            if((SLOT(chan[i]) == SLOT(chan[j])) && ((chan[i] == chan[j] + 1) || (chan[i] == chan[j] - 1)))
            {
                slot_arr[SLOT(chan[i])] = 1; //dual trigger
                break;
            }
        }
    }
    
    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        
        if(fp_data.flags & flag_start_awghsb_pattern_at_word)
            offset = fp_data.at_word;
        else if(fp_data.flags & flag_start_awghsb_pattern_at_lword)
            offset = fp_data.at_lword;
        else if(fp_data.flags & flag_start_awghsb_pattern_at_int)
            offset = fp_data.at_int;
        if(fp_data.flags & flag_start_awghsb_pattern_for__word)
            points = fp_data.for__word;
        else if(fp_data.flags & flag_start_awghsb_pattern_for__lword)
            points = fp_data.for__lword;
        else if(fp_data.flags & flag_start_awghsb_pattern_for__int)
            points = fp_data.for__int;

        if(fp_data.flags & flag_start_awghsb_pattern_loop_word)
            loop = fp_data.loop_word;
        else if(fp_data.flags & flag_start_awghsb_pattern_loop_lword)
            loop = fp_data.loop_lword;
        else if(fp_data.flags & flag_start_awghsb_pattern_loop_int)
            loop = fp_data.loop_int;
 
        /*
        if(triggered)
            status = awghsb->StartWaveName(slot, pin, fp_data.pattern, offset, points, loop, triggered,singlestep);
        else
        {
            if(slot_arr[slot] == 1) //dual trigger
            {
                status = awghsb->StartWaveName(slot, AWGHSB_CHAN_DUAL, fp_data.pattern, offset, points, loop, triggered,singlestep);
                slot_arr[slot] = 2; //done for this slot
            }
            else if(slot_arr[slot] != 2)
                status = awghsb->StartWaveName(slot, pin, fp_data.pattern, offset, points, loop, triggered,singlestep);
        }
        */

        if(slot_arr[slot] == 1)
            pin = AWGHSB_CHAN_DUAL;

        if(slot_arr[slot] != 2)
        {
            if(fp_data.flags & flag_start_awghsb_pattern_sequencer ||
               fp_data.flags & flag_start_awghsb_pattern_seq)
                status = awghsb->StartSequencer(slot, pin, seq, offset, triggered, dual);
            else
                status = awghsb->StartWaveName(slot, pin, fp_data.pattern, offset, points, loop, triggered,singlestep);
            if(slot_arr[slot] == 1)
                slot_arr[slot] = 2;
        }
        if(status == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
    }
        
    return EXTM_PASS;    
}

/*	Function for stop_awghsb_pattern - non PC version	*/

int stop_awghsb_pattern_s(const unsigned short *chan, const unsigned short cnt, const FP_stop_awghsb_pattern *fp_stop_awghsb_pattern)
{
    int sts = EXTM_PASS;
    BOOL triggered = FALSE;
    BOOL holdLastVal = FALSE;
    USHORT slot_arr[MAX_SLOT];

    const FP_stop_awghsb_pattern& fp_data = *fp_stop_awghsb_pattern;

    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
                       
    if(fp_data.flags & flag_stop_awghsb_pattern_triggered)
        triggered = TRUE;
    if(fp_data.flags & flag_stop_awghsb_pattern_hold_last_val)
        holdLastVal = TRUE;
    if(cnt == 0) //disconnect all chans
    {
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (awghsb->IsThis(i))
            {
                if(awghsb->Stop(i,AWGHSB_CHAN_DUAL,triggered,holdLastVal) == STISTATUS_ERROR)
                    return AWGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        memset(slot_arr, 0, sizeof(USHORT) * MAX_SLOT);
        for (int i = 0; i < cnt; i++)
        {
            for (int j = i; j < cnt; j++)
            {
                if((SLOT(chan[i]) == SLOT(chan[j])) && ((chan[i] == chan[j] + 1) || (chan[i] == chan[j] - 1)))
                {
                    slot_arr[SLOT(chan[i])] = 1; //dual trigger
                    break;
                }
            }
        }
        for (int i = 0 ; i < cnt ; i++)
        {
            UINT slot = SLOT (chan[i]);
            UINT pin = PIN (chan[i]);
            if(slot_arr[slot] == 1)
                pin = AWGHSB_CHAN_DUAL;

            if(slot_arr[slot] != 2)
            {
                if(awghsb->Stop(slot, pin,triggered,holdLastVal) == STISTATUS_ERROR)
                    return AWGHSB_DRIVER_ERROR_STS;
                if(slot_arr[slot] == 1)
                    slot_arr[slot] = 2;
            }
        } 
    }
    return sts;
}

/*	Function for unload_awghsb_pattern - non PC version	*/

int unload_awghsb_pattern_s(const unsigned short *chan, const unsigned short cnt, const FP_unload_awghsb_pattern *fp_unload_awghsb_pattern)
{
    int sts = EXTM_PASS;

    const FP_unload_awghsb_pattern& fp_data = *fp_unload_awghsb_pattern;
    STISTATUS stiStatus = STISTATUS_OK;

    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin  = PIN (chan[i]);
        
        stiStatus = awghsb->UnloadWaveName(slot, pin, fp_data.pattern);
        if(stiStatus == STISTATUS_ERROR)
            sts = AWGHSB_DRIVER_ERROR_STS;
    } 
    return sts;
	
}

/*	Function for unload_awghsb_all - non PC version	*/

int unload_awghsb_all_s(const unsigned short *chan, const unsigned short cnt, const FP_unload_awghsb_all *fp_unload_awghsb_all)
{
    int sts = EXTM_PASS;

    const FP_unload_awghsb_all& fp_data = *fp_unload_awghsb_all;
    STISTATUS stiStatus = STISTATUS_OK;

    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;
    if(cnt == 0)
    {
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (awghsb->IsThis(i))
            {
                stiStatus = awghsb->UnloadAllWaveNames(i, AWGHSB_CHAN_DUAL);
                if(stiStatus == STISTATUS_ERROR)
                    sts = AWGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        for (int i = 0 ; i < cnt ; i++)
        {
            UINT slot = SLOT (chan[i]);
            UINT pin  = PIN (chan[i]);
        
            stiStatus = awghsb->UnloadAllWaveNames(slot, pin);
            if(stiStatus == STISTATUS_ERROR)
                sts = AWGHSB_DRIVER_ERROR_STS;
        }
    }
    return sts;   	
}

/*  Function for wait_awghsb_pattern_done_s - non PC version    */

int wait_awghsb_flag_s(const unsigned short *chan, const unsigned short cnt, const FP_wait_awghsb_flag *fp_wait_awghsb_flag)
{
    const FP_wait_awghsb_flag& fp_data = *fp_wait_awghsb_flag;
    boolean res = FALSE;
    STISTATUS stiStatus = STISTATUS_OK;
    BOOL timeoutFlag = FALSE;
    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    int sts = EXTM_PASS;

    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    if ((sts = PUSH_START (cnt * sizeof(boolean))) != EXTM_PASS)
        return sts;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        double time_out = fp_data.timeout_double;
	if(fp_data.flags & flag_wait_awghsb_flag_timeout_float)
            time_out = (float)fp_data.timeout_float;
        
        stiStatus =  awghsb->WaitForFlag( slot, pin, fp_data.flag, fp_data.bool_val, time_out, &res);
        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
        PUSH_BOOL(res);
    }

    PUSH_END ();

    return sts;
}

/*	Function for wait_awghsb_pattern_done - non PC version	*/

int wait_awghsb_pattern_done_s(const unsigned short *chan, const unsigned short cnt, const FP_wait_awghsb_pattern_done *fp_wait_awghsb_pattern_done)
{
    const FP_wait_awghsb_pattern_done& fp_data = *fp_wait_awghsb_pattern_done;
    STISTATUS stiStatus = STISTATUS_OK;
    int sts = EXTM_PASS;

    StiAwgHsb* awghsb = (StiAwgHsb *) GetIDriverPointer (TH_SLOT_AWGHSB);
    
    if (awghsb == NULL)
        return AWGHSB_DRIVER_ERROR_STS;

    if ((sts = PUSH_START (cnt * sizeof(boolean))) != EXTM_PASS)
        return sts;
    BOOL timeoutFlag = FALSE;
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        float time_out = fp_data.timeout_float;
	if(fp_data.flags & flag_wait_awghsb_pattern_done_timeout_double)
            time_out = (float)fp_data.timeout_double;
        stiStatus = awghsb->Wait( slot, pin, time_out);
        if(stiStatus == STISTATUS_ERROR)
            return AWGHSB_DRIVER_ERROR_STS;
        timeoutFlag =  awghsb->GetTimeOutFlag( slot, pin);
        PUSH_BOOL(timeoutFlag);
    }
    
    PUSH_END ();

    return EXTM_PASS;
}

/*	Function for wait_awghsb_pattern_done - PC version	*/

int wait_awghsb_pattern_done_m(const unsigned short *chan, const unsigned short cnt, const FP_wait_awghsb_pattern_done fp_wait_awghsb_pattern_done[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = wait_awghsb_pattern_done_s(chan, 1, &fp_wait_awghsb_pattern_done[i]);
        if(sts != EXTM_PASS)
            break;
    }
    return sts;
}
