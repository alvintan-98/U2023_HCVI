/************************************************************************************************
	extm_driver.c	-	Driver code to be implemented
	Copyright 2001-2010, LTX Corporation, Westwood, MA

	Driver code needs to be implemented for each function automatically created by Cadence Syntax Parser.
*************************************************************************************************/

#include "dighsb/extm_wrapper_auto.h"
#include "extm_dighsb.h"
#include "mtplib/mtp_endian.hxx"
/*	add files to be included here if needed	*/

#include "IDrivers.h"
#include "InitTester.h"
#include "DigHsb/DigHsbIDriver.h"
#include "tester_resource.h"

extern CHANNEL_MAP  dighsb_map[DIGHSB_MAX_CHANS];

#define SLOT(x)   ((UINT)(dighsb_map[x-1].slot))
#define PIN(x)    ((UINT)(dighsb_map[x-1].pin))
#define CHAN_A(x) (dighsb_map[x-1].pin % 2 ? true : false)
#define DIGHSB_RESOURCE(chan)  (chan + DIGHSB1 - 1)
//global debug flag
BOOL  DigHsb_Debug  = false;
unsigned short DigHsb_Debug_List[DIGHSB_MAX_CHANS];
unsigned short DigHsb_Debug_Chan_Num = 0;

/*	Function for connect_dighsb_channel - non PC version	*/

int connect_dighsb_channel_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_dighsb_channel *fp_connect_dighsb_channel)
{
    int  sts = EXTM_PASS;
    BOOL external_offset = FALSE;
    const FP_connect_dighsb_channel& fp_data = *fp_connect_dighsb_channel;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);

        DIGHSB_CONN_TYPE connectionType = DIGHSB_CONN_NONE;

        if (fp_data.flags & flag_connect_dighsb_channel_input_a)
        {
            if (fp_data.flags & flag_connect_dighsb_channel_balanced)
            {
                connectionType = DIGHSB_CONN_DUT_DIFF_A;
                if (fp_data.flags &  flag_connect_dighsb_channel_ac_coupled)
                    connectionType = DIGHSB_CONN_DUT_A_AC_COUPLED;
            }
            else if (fp_data.flags & flag_connect_dighsb_channel_single_ended_pos)
                connectionType = DIGHSB_CONN_DUT_SE_P_A;
            else if (fp_data.flags & flag_connect_dighsb_channel_single_ended_neg)
                connectionType = DIGHSB_CONN_DUT_SE_N_A;
        }
        else if (fp_data.flags & flag_connect_dighsb_channel_input_b)
        {
            if (fp_data.flags & flag_connect_dighsb_channel_balanced)
            {
                connectionType = DIGHSB_CONN_DUT_DIFF_B;
                if (fp_data.flags &  flag_connect_dighsb_channel_ac_coupled)
                    connectionType = DIGHSB_CONN_DUT_B_AC_COUPLED;
             }
            else if (fp_data.flags & flag_connect_dighsb_channel_single_ended_pos)
                connectionType = DIGHSB_CONN_DUT_SE_P_B;
            else if (fp_data.flags & flag_connect_dighsb_channel_single_ended_neg)
                connectionType = DIGHSB_CONN_DUT_SE_N_B;
        }
        else if (fp_data.flags & flag_connect_dighsb_channel_user_coax)
        {
            connectionType = DIGHSB_CONN_COAX_USER;           
        }
        else if (fp_data.flags & flag_connect_dighsb_channel_system_coax)
        {
            connectionType = DIGHSB_CONN_COAX_SYS;           
        }
        else if (fp_data.flags & flag_connect_dighsb_channel_system_cal_coax)
        {
            connectionType = DIGHSB_CONN_COAX_CAL;           
        }

        if (fp_data.flags & flag_connect_dighsb_channel_external_offset)
        {
            external_offset = TRUE;
        }
       
        stiStatus = dighsb->Connect( slot,  pin, connectionType, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE, external_offset);
        if (stiStatus == STISTATUS_ERROR)
            sts =  DIGHSB_DRIVER_ERROR_STS;
    }
	return sts;
}
/*  Function for connect_dighsb_analog - non PC version */
                                                                                                                                                       
int connect_dighsb_analog_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_dighsb_analog *fp_connect_dighsb_analog)
{
    int sts = EXTM_PASS;
    const FP_connect_dighsb_analog& fp_data = *fp_connect_dighsb_analog;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);

        DIGHSB_CONN_TYPE connectionType = DIGHSB_CONN_NONE;

        if (fp_data.flags & flag_connect_dighsb_analog_analog_bus) 
        {
            if (fp_data.flags & flag_connect_dighsb_analog_input_a)
            {
                if (fp_data.flags & flag_connect_dighsb_analog_kelvin)
                {
                    if (fp_data.flags & flag_connect_dighsb_analog_balanced)
                        connectionType = DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3_KELVIN;
                    else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_pos)
                        connectionType = DIGHSB_CONN_DUT_SE_P_A_ABUS_1_KELVIN;
                    else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_neg)
                        connectionType = DIGHSB_CONN_DUT_SE_N_A_ABUS_3_KELVIN;
                }
                else
                {
                    if (fp_data.flags & flag_connect_dighsb_analog_balanced)
                        connectionType = DIGHSB_CONN_DUT_DIFF_A_ABUS_1_3;
                    else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_pos)
                        connectionType = DIGHSB_CONN_DUT_SE_P_A_ABUS_1;
                    else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_neg)
                        connectionType = DIGHSB_CONN_DUT_SE_N_A_ABUS_3;
                }
            }
            else if (fp_data.flags & flag_connect_dighsb_analog_input_b)
            {
                if (fp_data.flags & flag_connect_dighsb_analog_kelvin)
                {
                    if (fp_data.flags & flag_connect_dighsb_analog_balanced)
                        connectionType = DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3_KELVIN;
                    else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_pos)
                        connectionType = DIGHSB_CONN_DUT_SE_P_B_ABUS_1_KELVIN;
                    else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_neg)
                        connectionType = DIGHSB_CONN_DUT_SE_N_B_ABUS_3_KELVIN;                  
                }
                else
                {
                    if (fp_data.flags & flag_connect_dighsb_analog_balanced)
                        connectionType = DIGHSB_CONN_DUT_DIFF_B_ABUS_1_3;
                    else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_pos)
                        connectionType = DIGHSB_CONN_DUT_SE_P_B_ABUS_1;
                    else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_neg)
                        connectionType = DIGHSB_CONN_DUT_SE_N_B_ABUS_3;
                }
            }
            else
            {
                if (fp_data.flags & flag_connect_dighsb_analog_balanced)
                {
                    connectionType = DIGHSB_CONN_ABUS_DIFF;
                    if (fp_data.flags & flag_connect_dighsb_analog_ac_coupled)
                        connectionType = DIGHSB_CONN_ABUS_AC_COUPLED;
                }
                else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_pos)
                    connectionType = DIGHSB_CONN_ABUS_SE_P;
                else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_neg)
                    connectionType = DIGHSB_CONN_ABUS_SE_N;
            }
        }
        else if (fp_data.flags & flag_connect_dighsb_analog_cal_bus)
        {
            if (fp_data.flags & flag_connect_dighsb_analog_balanced)    
                connectionType = DIGHSB_CONN_CALBUS_DIFF;
            else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_pos)
                connectionType = DIGHSB_CONN_CALBUS_SE_P;
            else if (fp_data.flags & flag_connect_dighsb_analog_single_ended_neg)
                connectionType = DIGHSB_CONN_CALBUS_SE_N;
        }
        
        if(dighsb->Connect( slot,  pin, connectionType, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE, FALSE) == STISTATUS_ERROR)
            sts = DIGHSB_DRIVER_ERROR_STS;
    }
    return sts;  
}
 
/*	Function for connect_dighsb_trigger - non PC version	*/

int connect_dighsb_trigger_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_dighsb_trigger *fp_connect_dighsb_trigger)
{
	int sts = EXTM_FAULT;
        const FP_connect_dighsb_trigger& fp_data = *fp_connect_dighsb_trigger;
        STISTATUS stiStatus = STISTATUS_OK;
        StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
        int syncLine;
        DIGHSB_SYNC_CONNECT sync_con;

        if (dighsb == NULL)
            return DIGHSB_DRIVER_ERROR_STS;

        sync_con = DIGHSB_SYNC_TRIGGER;
        if(fp_data.flags & flag_connect_dighsb_trigger_start)
            sync_con = DIGHSB_SYNC_START;
        else if(fp_data.flags & flag_connect_dighsb_trigger_stop)
            sync_con = DIGHSB_SYNC_STOP;
        else if(fp_data.flags & flag_connect_dighsb_trigger_singlestep)
            sync_con = DIGHSB_SYNC_SINGLESTEP;
        
        for (int i = 0 ; i < cnt ; i++, chan++)
        {
            UINT slot = SLOT (*chan);
            UINT pin = PIN (*chan);
            
            if(fp_data.flags & flag_connect_dighsb_trigger_syncref)
                syncLine = 0;	//	evm_get_syncref_destination_line(fp_data.syncref, DIGHSB_RESOURCE(*chan));
            else if(fp_data.flags & flag_connect_dighsb_trigger_sync)
                syncLine = fp_data.sync;
            else
                syncLine = fp_data.syncw;
            stiStatus = dighsb->ConnectSyncTrigger ( slot,  pin, sync_con, (SYNCBUS_LINE)(syncLine-1));
            if(stiStatus != STISTATUS_OK)
                return DIGHSB_DRIVER_ERROR_STS;
            sts = EXTM_PASS;
        }

	return sts;
}

/*	Function for connect_dighsb_flag - non PC version	*/

int connect_dighsb_flag_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_dighsb_flag *fp_connect_dighsb_flag)
{
	int sts = EXTM_PASS;

	/* Implement the function here */

	return sts;
}

/*	Function for define_dighsb_capture - non PC version	*/

int define_dighsb_capture_s(const unsigned short *chan, const unsigned short cnt, const FP_define_dighsb_capture *fp_define_dighsb_capture)
{
    int      sts = EXTM_PASS;
    ULONG    startAddress;
    ULONG    numPoints;
    USHORT   loops;
    BOOL     sixteenBits = FALSE;

    const FP_define_dighsb_capture& fp_data = *fp_define_dighsb_capture;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    

    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        startAddress = 0;
        if(fp_data.flags & flag_define_dighsb_capture_start_addr)
            startAddress = fp_data.start_addr;
        numPoints = fp_data.length_int;
        if(fp_data.flags & flag_define_dighsb_capture_length_word)
            numPoints = fp_data.length_word;
        else if(fp_data.flags & flag_define_dighsb_capture_length_lword)
            numPoints = fp_data.length_lword;
        
        loops = 1;
        if(fp_data.flags & flag_define_dighsb_capture_loops_word)
            loops = fp_data.loops_word;
        else if(fp_data.flags & flag_define_dighsb_capture_loops_lword)
            loops = fp_data.loops_lword;
        else if(fp_data.flags & flag_define_dighsb_capture_loops_int)
            loops = fp_data.loops_int;
        if(fp_data.flags & flag_define_dighsb_capture_low)
            sixteenBits = TRUE;

        stiStatus = dighsb->DefineWaveform( slot, pin, fp_data.capture, startAddress, numPoints, loops, sixteenBits); 
        if(stiStatus != STISTATUS_OK)
            return EXTM_FAULT;
    }

    return sts;          
}

/*	Function for disconnect_dighsb_channel - non PC version	*/

int disconnect_dighsb_channel_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_dighsb_channel *fp_disconnect_dighsb_channel)
{
    int sts = EXTM_PASS;

    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if(cnt == 0) //disconnect all boards
    {
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (dighsb->IsThis(i))
            {
                if(dighsb->Disconnect(i,DIGHSB_CHAN_DUAL) == STISTATUS_ERROR)
                    return DIGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        for (int i = 0 ; i < cnt ; i++, chan++)
        {
            UINT slot = SLOT (*chan);
            UINT pin = PIN (*chan);
            stiStatus = dighsb->Disconnect ( slot,  pin);
            if(stiStatus != STISTATUS_OK)
                sts =  DIGHSB_DRIVER_ERROR_STS;
        }
    }
    return sts;
}

/*	Function for disconnect_dighsb_trigger - non PC version	*/

int disconnect_dighsb_trigger_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_dighsb_trigger *fp_disconnect_dighsb_trigger)
{
    
    int sts = EXTM_PASS;

    STISTATUS stiStatus = STISTATUS_OK;
    const FP_disconnect_dighsb_trigger& fp_data = *fp_disconnect_dighsb_trigger;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    DIGHSB_SYNC_CONNECT sync_con;

    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    sync_con = DIGHSB_SYNC_TRIGGER;
    if(fp_data.flags & flag_connect_dighsb_trigger_start)
        sync_con = DIGHSB_SYNC_START;
    else if(fp_data.flags & flag_connect_dighsb_trigger_stop)
        sync_con = DIGHSB_SYNC_STOP;
    else if(fp_data.flags & flag_connect_dighsb_trigger_singlestep)
        sync_con = DIGHSB_SYNC_SINGLESTEP;

    if(cnt == 0) //disconnect all boards
    {
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (dighsb->IsThis(i))
            {
                if(dighsb->DisconnectSyncTrigger(i,DIGHSB_CHAN_DUAL,sync_con) == STISTATUS_ERROR)
                    return DIGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        for (int i = 0 ; i < cnt ; i++, chan++)
        {
            UINT slot = SLOT (*chan);
            UINT pin = PIN (*chan);
            stiStatus = dighsb->DisconnectSyncTrigger( slot, pin,sync_con);
            if(stiStatus != STISTATUS_OK)
                sts =  DIGHSB_DRIVER_ERROR_STS;
        }
    }
    return sts;          
}

/*	Function for disconnect_dighsb_flag - non PC version	*/

int disconnect_dighsb_flag_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_dighsb_flag *fp_disconnect_dighsb_flag)
{
	int sts = EXTM_PASS;

	/* Implement the function here */

	return sts;
}

/*	Function for execute_dighsb_ltx_rly_dump - non PC version	*/

int execute_dighsb_ltx_rly_dump_s(const unsigned short *chan, const unsigned short cnt, const FP_execute_dighsb_ltx_rly_dump *fp_execute_dighsb_ltx_rly_dump)
{
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        if(dighsb->DumpAllRelaysInfo (slot, pin) != STISTATUS_OK)
            return DIGHSB_DRIVER_ERROR_STS;

    }
    return EXTM_PASS;  
}

/*	Function for execute_dighsb_ltx_cal_dump - non PC version	*/

int execute_dighsb_ltx_cal_dump_s(const unsigned short *chan, const unsigned short cnt, const FP_execute_dighsb_ltx_cal_dump *fp_execute_dighsb_ltx_cal_dump)
{
    int sts = EXTM_PASS;
    const FP_execute_dighsb_ltx_cal_dump& fp_data =  *fp_execute_dighsb_ltx_cal_dump;

    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if (cnt > 1)
        return DIGHSB_INVALID_CHANNEL_STS;

    UINT slot = SLOT (chan[0]);
    BOOL nominal = false;
    const char *fileName;

    if(fp_data.flags & flag_execute_dighsb_ltx_cal_dump_nominal)
        nominal = true;
    if(fp_data.flags & flag_execute_dighsb_ltx_cal_dump_into)
        fileName = fp_data.into; 
    else
        fileName = "/tmp/dighsb_cal.txt";
    dighsb->DumpCal(slot, fileName, nominal);
    
    return sts;
}

/*	Function for generate_dighsb_trigger - non PC version	*/
/*
int generate_dighsb_trigger_s(const unsigned short *chan, const unsigned short cnt, const FP_generate_dighsb_trigger *fp_generate_dighsb_trigger)
{   // Obsolete
    const FP_generate_dighsb_trigger& fp_data = *fp_generate_dighsb_trigger;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan); 
        if(dighsb->Trigger(slot, pin) == STISTATUS_ERROR)
            return DIGHSB_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;
}
*/
/*	Function for initialize_dighsb_board - non PC version	*/

int initialize_dighsb_board_s(const unsigned short *chan, const unsigned short cnt, const FP_initialize_dighsb_board *fp_initialize_dighsb_board)
{
    int sts = EXTM_PASS;
    const FP_initialize_dighsb_board& fp_data = *fp_initialize_dighsb_board;
   
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if(cnt == 0) //init all boards
    {
        //stiStatus = dighsb->AllBoardInit();
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (dighsb->IsThis(i))
            {
                if(dighsb->BoardInit(i,FALSE) == STISTATUS_ERROR)
                    return DIGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        UINT last_slot = 0;
        UINT slot;
        for(int i = 0 ; i < cnt ; i++)
        {
            slot = SLOT (chan[i]);
            if(slot != last_slot)
            {
                if (dighsb->IsThis(slot))
                {
                    if(dighsb->BoardInit(slot,FALSE) == STISTATUS_ERROR)
                        return DIGHSB_DRIVER_ERROR_STS;
                }
                last_slot = slot;
            }

        }
    }
	    
    return sts;
}

/*  Function for load_dighsb_cal_factors - non PC version   */

int load_dighsb_cal_factors_s(const unsigned short *chan, const unsigned short cnt, const FP_load_dighsb_cal_factors *fp_load_dighsb_cal_factors)
{
    const FP_load_dighsb_cal_factors& fp_data = *fp_load_dighsb_cal_factors;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
   
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        DIGHSB_CAL_TYPE calType = DIGHSB_NO_CAL;
        if(fp_data.flags & flag_load_dighsb_cal_factors_nominal)
            calType = DIGHSB_NOMINAL_CAL;
        else if(fp_data.flags & flag_load_dighsb_cal_factors_actual)
            calType = DIGHSB_ACTUAL_CAL;
        dighsb->SetCalType(slot, pin, calType);
    }
    return EXTM_PASS;
}

/*	Function for read_dighsb_capture - non PC version	*/

int read_dighsb_capture_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_capture *fp_read_dighsb_capture)
{
   
    float            *floatData = NULL;
    BOOL              isDouble = false;
    DIGHSB_WAVEFORM   wave;
    ULONG             numPoints = 0;
    ULONG             pointCount = 0;
    ULONG             offset = 0;
    ULONG             availablePoints;
    int               pushError;
    UINT              slot, pin;
    int               i,j;
    BOOL              sixteenBits = TRUE;
    const FP_read_dighsb_capture& fp_data = *fp_read_dighsb_capture;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if(fp_data.flags & flag_read_dighsb_capture_offset_word)
        offset = fp_data.offset_word;
    if(fp_data.flags & flag_read_dighsb_capture_offset_lword)
        offset = fp_data.offset_lword;
    else if(fp_data.flags & flag_read_dighsb_capture_offset_int)
        offset = fp_data.offset_int;
    
    if(fp_data.flags & flag_read_dighsb_capture_for__word)
        pointCount = fp_data.for__word; //take the number of points from user if specified
    if(fp_data.flags & flag_read_dighsb_capture_for__lword)
        pointCount = fp_data.for__lword;
    else if(fp_data.flags & flag_read_dighsb_capture_for__int)
        pointCount = fp_data.for__int;

    for (i = 0 ; i < cnt ; i++)
    {      
        slot = SLOT (chan[i]);
        pin = PIN (chan[i]);  
        
        if(!(dighsb->GetWaveform(slot, pin, fp_data.capture,wave)))
            return DIGHSB_UNDEFINED_WAVEFORM_STS;
        if(numPoints < wave.numPoints * wave.loops)
            numPoints = wave.numPoints * wave.loops; //get the max number of points from all chans
    }
    
    availablePoints = numPoints - offset; 
    if (pointCount == 0)
        numPoints = availablePoints;
    else
        numPoints = pointCount;
        
    if (numPoints > availablePoints)
        numPoints = availablePoints;
    if(wave.complex)
        numPoints *= 2;

    
    if(fp_data.flags & flag_read_dighsb_capture_32bit)
       sixteenBits = FALSE;
       
    if (fp_data.flags & flag_read_dighsb_capture_into_float)
    { 
        floatData = (float *)malloc(numPoints * sizeof(float));
        if (NULL == floatData)
            return DIGHSB_DRIVER_ERROR_STS;
        pushError = PUSH_START(cnt * numPoints * sizeof (float));
        if (EXTM_PASS != pushError)
        {
            free ((void *)floatData);
            return pushError;
        }
    }
    else if (fp_data.flags & flag_read_dighsb_capture_into_double)
    { 
        floatData = (float *)malloc(numPoints * sizeof(float));
        isDouble = true;
        if (NULL == floatData)
            return DIGHSB_DRIVER_ERROR_STS;
        pushError = PUSH_START(cnt * numPoints * sizeof (double));
        if (EXTM_PASS != pushError)
        {
            free ((void *)floatData);
            return pushError;
        }
    }
    for (i = 0 ; i < cnt ; i++)
    {      
        slot = SLOT (chan[i]);
        pin = PIN (chan[i]);
        
        stiStatus = dighsb->ReadWaveform(slot, pin, fp_data.capture, floatData, NULL, pointCount, offset, sixteenBits);
        if (STISTATUS_ERROR == stiStatus)
        {
            free ( (void *)floatData );
            return DIGHSB_DRIVER_ERROR_STS;
        }
        if(isDouble)
        {
            for (j = 0 ; j < numPoints ; j++)
            {
                pushError = PUSH_DOUBLE(floatData[j]);
                if (EXTM_PASS != pushError)
                {
                    free ((void *)floatData);
                    return pushError;
                }
            }
        }
        else
        {
            // Transfer Data
            pushError = PUSH_BLOCK((void*)floatData, numPoints * sizeof(float));
            if (EXTM_PASS != pushError)
            {
                free ((void *)floatData);
                return pushError;
            }
        }
    }

    
    // Finish Data Transfer
    pushError = PUSH_END();
    if (EXTM_PASS != pushError)
        return pushError;
    if (floatData)
        free((void *)floatData);

    return EXTM_PASS;   
       
}

int read_dighsb_read_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_read *fp_read_dighsb_read)
{
    
    float            *floatData = NULL;
    unsigned short   *shortData = NULL;
    ULONG            *longData  = NULL;
    BOOL              isFloat = false;
    BOOL              isDouble = false;
    ULONG             numPoints = 0;
    ULONG             startAddress;
    int               pushError;
    UINT              slot, pin;
    int               i,j;
    BOOL              complex = false;
    BOOL              sixteenBits = true;

    const FP_read_dighsb_read& fp_data = *fp_read_dighsb_read;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;
   
    numPoints = fp_data.for_; 
    startAddress = fp_data.mem_addr;

    if(fp_data.flags & flag_read_dighsb_read_real32)
        sixteenBits = false;
    else if(fp_data.flags & flag_read_dighsb_read_complex32)
    {
        complex = true;
        sixteenBits = false;
    }
    else if(fp_data.flags & flag_read_dighsb_read_complex16)
        complex = true;

    if ((fp_data.flags & flag_read_dighsb_read_into1_float)||
        (fp_data.flags & flag_read_dighsb_read_into2_float))
    {            
        floatData = (float *)malloc(numPoints * sizeof(float));
        isFloat = true;
        if (NULL == floatData)
            return DIGHSB_DRIVER_ERROR_STS;
        pushError = PUSH_START(cnt * numPoints * sizeof (float));
        if (EXTM_PASS != pushError)
        {
            free ((void *)floatData);
            return pushError;
        }
    }
    else if ((fp_data.flags & flag_read_dighsb_read_into1_double)||
             (fp_data.flags & flag_read_dighsb_read_into2_double))
    {                        
        floatData = (float *)malloc(numPoints * sizeof(float));
        isDouble = true;
        if (NULL == floatData)
            return DIGHSB_DRIVER_ERROR_STS;
        pushError = PUSH_START(cnt * numPoints * sizeof (double));
        if (EXTM_PASS != pushError)
        {
            free ((void *)floatData);
            return pushError;
        }
    }

    else if (fp_data.flags & flag_read_dighsb_read_into1_word)
    {
        shortData = (unsigned short *)malloc(numPoints * sizeof(unsigned short));
        if (NULL == shortData)
            return DIGHSB_DRIVER_ERROR_STS;
        pushError = PUSH_START(cnt * numPoints * sizeof (short));
        if (EXTM_PASS != pushError)
        {
            free ((void *)shortData);
            return pushError;
        }
    }
    
    else if (fp_data.flags & flag_read_dighsb_read_into2_lword)
    {
        longData = (ULONG *)malloc(numPoints * sizeof(ULONG));
        if (NULL == longData)
            return DIGHSB_DRIVER_ERROR_STS;
        pushError = PUSH_START(cnt * numPoints * sizeof (ULONG));
        if (EXTM_PASS != pushError)
        {
            free ((void *)longData);
            return pushError;
        }
    }
    for (i = 0 ; i < cnt ; i++)
    {      
        slot = SLOT (chan[i]);
        pin = PIN (chan[i]);
        
        if (isFloat || isDouble)
        {

            stiStatus = dighsb->ReadByAddress(slot, pin, startAddress, numPoints, floatData, NULL, complex, sixteenBits,1);
            if (STISTATUS_ERROR == stiStatus)
            {
                free ( (void *)floatData );
                return DIGHSB_DRIVER_ERROR_STS;
            }
            if(isDouble)
            {
                for (j = 0 ; j < numPoints ; j++)
                {
                    pushError = PUSH_DOUBLE(floatData[j]);
                    if (EXTM_PASS != pushError)
                    {
                        free ((void *)floatData);
                        return pushError;
                    }
                }
            }
            else
            {
                // Transfer Data
                pushError = PUSH_BLOCK((void*)floatData, numPoints * sizeof(float));
                if (EXTM_PASS != pushError)
                {
                    free ((void *)floatData);
                    return pushError;
                }
            }
        }
        else 
        {
            if(sixteenBits)
            {
                
                dighsb->ReadBinary16BitDataByAddress(slot, pin, startAddress, numPoints, shortData, complex);
                if (STISTATUS_ERROR == stiStatus)
                {
                    free ( (void *)shortData );
                    return DIGHSB_DRIVER_ERROR_STS;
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
                dighsb->ReadBinary32BitDataByAddress(slot, pin, startAddress, numPoints, longData, complex);
                if (STISTATUS_ERROR == stiStatus)
                {
                    free ( (void *)longData );
                    return DIGHSB_DRIVER_ERROR_STS;
                }
                pushError = PUSH_BLOCK((void*)longData, numPoints * sizeof(unsigned int));
                if (EXTM_PASS != pushError)
                {
                    free ((void *)longData);
                    return pushError;
                }
            }
        }        
    }

    
    // Finish Data Transfer
    pushError = PUSH_END();
    if (EXTM_PASS != pushError)
        return pushError;
    // free data
    if (floatData)
        free((void *)floatData);
    else if(shortData)
        free((void *)shortData);
    else if(longData)
        free((void*)longData);

    return EXTM_PASS;   
       
}
/*	Function for read_dighsb_overrange - non PC version	*/

int read_dighsb_overrange_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_overrange *fp_read_dighsb_overrange)
{
    const FP_read_dighsb_overrange& fp_data = *fp_read_dighsb_overrange;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;
    if (PUSH_START (cnt * sizeof(boolean)) != EXTM_PASS)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        BOOL overRangeFlag = dighsb->GetOverRangeFlag(slot, pin);
        
        PUSH_BOOL(overRangeFlag);
    }
    PUSH_END ();
    return EXTM_PASS;
}

/*  Function for read_dighsb_overrange_arr - non PC version */

int read_dighsb_overrange_arr_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_overrange_arr *fp_read_dighsb_overrange_arr)
{

    const FP_read_dighsb_overrange_arr& fp_data = *fp_read_dighsb_overrange_arr;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if (PUSH_START (cnt * sizeof(boolean)) != EXTM_PASS)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        BOOL overRangeFlag = dighsb->GetOverRangeFlag(slot, pin);
        
        PUSH_BOOL(overRangeFlag);
    }
    PUSH_END ();
    return EXTM_PASS;

}

static int read_dighsb_loopcount_s(const unsigned short *chan, const unsigned short cnt)
{
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if (PUSH_START (cnt * sizeof(unsigned short)) != EXTM_PASS)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {

        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        unsigned short loopCount = 0;
        dighsb->ReadLoopCount(slot, pin, &loopCount);
        PUSH_WORD(loopCount);
    }
    PUSH_END ();   

    return EXTM_PASS;
}
/*	Function for read_dighsb_loopcount - non PC version	*/

int read_dighsb_loopcount_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_loopcount *fp_read_dighsb_loopcount)
{
    return read_dighsb_loopcount_s(chan, cnt);
}

/*  Function for read_dighsb_marker - non PC version    */
                                                                                                                            
int read_dighsb_marker_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_marker *fp_read_dighsb_marker)
{
    ULONG     *result  = NULL;
    UINT       slot, pin;
    USHORT     temp = 0, markerCount = 0;
    STISTATUS  stiStatus = STISTATUS_OK;
    int        sts = EXTM_PASS;

    const FP_read_dighsb_marker& fp_data = *fp_read_dighsb_marker;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;
   
   
    //get the largest mark count among all channels
    for (int i = 0 ; i < cnt ; i++)
    {      
        slot = SLOT (chan[i]);
        pin = PIN (chan[i]);
        stiStatus = dighsb->ReadMarkerCount(slot,pin, &temp);
        if(stiStatus == STISTATUS_ERROR)
            return DIGHSB_DRIVER_ERROR_STS;
        if(temp > markerCount)
            markerCount = temp;
    }

    result = (ULONG *)malloc(markerCount * sizeof(ULONG));
    if (NULL == result)
        return DIGHSB_DRIVER_ERROR_STS;

    sts = PUSH_START(cnt * markerCount * sizeof (ULONG));
    if (sts != EXTM_PASS)
    {
        free ((void *)result);
        return sts;
    }
    
    for (int i = 0 ; i < cnt ; i++)
    {      
        slot = SLOT (chan[i]);
        pin = PIN (chan[i]);
        
        stiStatus = dighsb->ReadMarkers(slot, pin, result);
        if (STISTATUS_ERROR == stiStatus)
        {
            free ( (void *)result );
            return DIGHSB_DRIVER_ERROR_STS;
        }
        sts = PUSH_BLOCK((void*)result, markerCount * sizeof(ULONG));
        if (EXTM_PASS != sts)
        {
            free ((void *)result);
            return sts;
        }     
    }

    // Finish Data Transfer
    sts = PUSH_END();
    free ((void *)result);
    return sts;    
}
                                                                                                                             /*  Function for read_dighsb_marker_cnt - non PC version    */
                                                                                                                            
int read_dighsb_marker_cnt_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_marker_cnt *fp_read_dighsb_marker_cnt)
{
    const FP_read_dighsb_marker_cnt& fp_data = *fp_read_dighsb_marker_cnt;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    USHORT pushSize = sizeof(USHORT);
    if(fp_data.flags & flag_read_dighsb_marker_cnt_into_lword)
        pushSize = sizeof(ULONG);
    else if(fp_data.flags & flag_read_dighsb_marker_cnt_into_int)
        pushSize = sizeof(int);

    if (PUSH_START (cnt * pushSize) != EXTM_PASS)
        return DIGHSB_DRIVER_ERROR_STS;

    
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        unsigned short markerCount;
        stiStatus = dighsb->ReadMarkerCount(slot, pin, &markerCount);
        if(stiStatus == STISTATUS_ERROR)
            return DIGHSB_DRIVER_ERROR_STS;
        if(fp_data.flags & flag_read_dighsb_marker_cnt_into_word)
            PUSH_WORD(markerCount);
        else if(fp_data.flags & flag_read_dighsb_marker_cnt_into_lword)
            PUSH_LWORD(markerCount);
        else
            PUSH_INT(markerCount);
    }
    PUSH_END ();
    return EXTM_PASS;
    
}

/*  Function for read_dighsb_loopcount_arr - non PC version */

int read_dighsb_loopcount_arr_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_loopcount_arr *fp_read_dighsb_loopcount_arr)
{
    return read_dighsb_loopcount_s(chan, cnt);   
}


/*	Function for read_dighsb_ltx_reg - non PC version	*/

int read_dighsb_ltx_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_read_dighsb_ltx_reg *fp_read_dighsb_ltx_reg)
{
    const FP_read_dighsb_ltx_reg& fp_data = *fp_read_dighsb_ltx_reg;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;
    if (PUSH_START (cnt * sizeof(unsigned short)) != EXTM_PASS)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {

        UINT slot = SLOT (*chan);
        unsigned short value;
        boolean twice = false;
        if(fp_data.flags & flag_read_dighsb_ltx_reg_twice)
            twice = true;
        dighsb->ReadRegister(slot, fp_data.reg, &value, twice);
        PUSH_WORD(value);
    }
    PUSH_END ();            
    return EXTM_PASS;
}

/*	Function for set_dighsb_offset - non PC version	*/

int set_dighsb_offset_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_offset *fp_set_dighsb_offset)
{
    const FP_set_dighsb_offset& fp_data = *fp_set_dighsb_offset;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        DIGHSB_OFFSET_TYPE offsetType = DIGHSB_OFFSET_NONE;
        float dacValue = 0.0;
        if (fp_data.flags & flag_set_dighsb_offset_ground)
        {
            offsetType = DIGHSB_OFFSET_GND;
        }
        else if (fp_data.flags & flag_set_dighsb_offset_val_float)
        {
            offsetType = DIGHSB_OFFSET_DAC;
            dacValue = fp_data.val_float;
        }
        else if(fp_data.flags & flag_set_dighsb_offset_val_double)
        {
            offsetType = DIGHSB_OFFSET_DAC;
            dacValue = (float)fp_data.val_double;
        }
        stiStatus = dighsb->SetOffsetReference (slot, pin, offsetType, dacValue);
    }
    return EXTM_PASS;
}

/*	Function for set_dighsb_offset - PC version	*/

int set_dighsb_offset_m(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_offset fp_set_dighsb_offset[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_dighsb_offset_s(chan, 1, &fp_set_dighsb_offset[i]);
        if(sts != EXTM_PASS)
            break;
    }
    return sts;
}

/*	Function for set_dighsb_range - non PC version	*/

int set_dighsb_range_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_range *fp_set_dighsb_range)
{
    const FP_set_dighsb_range& fp_data = *fp_set_dighsb_range;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    double filter_val;
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
       
        if (fp_data.flags & flag_set_dighsb_range_max_float)
             stiStatus = dighsb->SetRange( slot,  pin, fp_data.max_float);
        else if(fp_data.flags & flag_set_dighsb_range_max_double)
            stiStatus = dighsb->SetRange(slot, pin, fp_data.max_double);
        if(stiStatus == STISTATUS_ERROR)
            return DIGHSB_DRIVER_ERROR_STS;

        if ((fp_data.flags & flag_set_dighsb_range_val_float) || (fp_data.flags & flag_set_dighsb_range_val_double))
        {
            if (fp_data.flags & flag_set_dighsb_range_val_float)
                filter_val = fp_data.val_float;
            else
                filter_val = fp_data.val_double;
            
            stiStatus = dighsb->SetFilter (slot, pin, filter_val);
        }
        else
        {
            DIGHSB_FILTER filter = DIGHSB_FILTER_BYPASS;
            if (fp_data.flags & flag_set_dighsb_range_filter)
                filter = (DIGHSB_FILTER) fp_data.filter;
            stiStatus = dighsb->SetFilter ( slot, pin, filter);
        }
        if(stiStatus == STISTATUS_ERROR)
            return DIGHSB_DRIVER_ERROR_STS;
    }

    return EXTM_PASS;
}

/*	Function for set_dighsb_range - PC version	*/

int set_dighsb_range_m(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_range fp_set_dighsb_range[])
{
	int sts = EXTM_PASS;

	for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_dighsb_range_s(chan, 1, &fp_set_dighsb_range[i]);
        if(sts != EXTM_PASS)
            break;
    }

	return sts;
}

/*	Function for set_dighsb_sample_rate - non PC version	*/

int set_dighsb_sample_rate_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_sample_rate *fp_set_dighsb_sample_rate)
{
    double sampleRate;
    double adc_rate;
    double carrier_freq;
    double if_freq;
    double lo_freq;
    double ratio;
    USHORT decimation_ratio;
    StiDigHsbBoard*   board ;
    StiDigHsbShadow  *shadow;

    const FP_set_dighsb_sample_rate& fp_data = *fp_set_dighsb_sample_rate;
    STISTATUS stiStatus;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);

        board = dighsb->GetBoard (slot);
        shadow= board->GetShadowPtr();

        if((fp_data.flags & flag_set_dighsb_sample_rate_adc_rate_double) ||
           (fp_data.flags & flag_set_dighsb_sample_rate_adc_rate_float))
        {
            adc_rate = fp_data.adc_rate_double;
            if(fp_data.flags & flag_set_dighsb_sample_rate_adc_rate_float)
                adc_rate = (double)fp_data.adc_rate_float;

            if(adc_rate < DIGHSB_MIN_CLOCK_FREQUENCY || adc_rate > DIGHSB_MAX_CLOCK_FREQUENCY)
                return DIGHSB_INVALID_ADC_RATE_STS;
            
            decimation_ratio = 0;
            if(fp_data.flags & flag_set_dighsb_sample_rate_decimation_ratio_word)
                decimation_ratio = fp_data.decimation_ratio_word;
            else if(fp_data.flags & flag_set_dighsb_sample_rate_decimation_ratio_lword)
                decimation_ratio = fp_data.decimation_ratio_lword;
            else if(fp_data.flags & flag_set_dighsb_sample_rate_decimation_ratio_int)
                decimation_ratio = fp_data.decimation_ratio_int;

            stiStatus = dighsb->SetClock( slot, DIGHSB_CLKSEL_DDS, adc_rate);
            if(stiStatus == STISTATUS_OK)
                stiStatus = dighsb->SetDecimationRatio( slot, pin, decimation_ratio);
            if(stiStatus != STISTATUS_OK)
                return DIGHSB_DRIVER_ERROR_STS;    
            
            shadow->SetSampleRate(pin, DIGHSB_CLKSEL_DDS, decimation_ratio==0?adc_rate:adc_rate/decimation_ratio);
        }
        else //user specified sample rate
        {       
            sampleRate = fp_data.sample_rate_double;
            if(fp_data.flags & flag_set_dighsb_sample_rate_sample_rate_float)
                sampleRate = (double)fp_data.sample_rate_float;    

            stiStatus = dighsb->SetSampleRate( slot, DIGHSB_CLKSEL_DDS, sampleRate);
            if(stiStatus != STISTATUS_OK)
                return DIGHSB_DRIVER_ERROR_STS;

            if(fp_data.flags & flag_set_dighsb_sample_rate_downconverter)
                adc_rate = shadow->GetClockFreq();
            
        }
        if(fp_data.flags & flag_set_dighsb_sample_rate_downconverter)
        {
            carrier_freq = fp_data.carrier_freq_double;
            if(fp_data.flags & flag_set_dighsb_sample_rate_carrier_freq_float)
                carrier_freq = (double)fp_data.carrier_freq_float;
            shadow->SetCarrierFrequency(pin,carrier_freq);
            if((fp_data.flags & flag_set_dighsb_sample_rate_if_freq_double)||
               (fp_data.flags & flag_set_dighsb_sample_rate_if_freq_float))
            {
                if_freq = fp_data.if_freq_double;
                if(fp_data.flags & flag_set_dighsb_sample_rate_if_freq_float)
                    if_freq = (double)fp_data.if_freq_float;
                lo_freq = carrier_freq - if_freq;
                if(lo_freq < 0)
                    return DIGHSB_INVALID_IF_FREQ_STS;
            }
            else
            {
                lo_freq = fp_data.lo_freq_double;
                if(fp_data.flags & flag_set_dighsb_sample_rate_lo_freq_float)
                    lo_freq = (double)fp_data.lo_freq_float;
            }
            dighsb->EnableDDC(slot,pin);
            stiStatus = dighsb->SetLoFrequency(slot, pin,lo_freq,adc_rate);
            if(stiStatus != STISTATUS_OK)
                return DIGHSB_DRIVER_ERROR_STS;
        }
        else
            dighsb->DisableDDC(slot,pin);     
    }
    return EXTM_PASS;
}
/*  Function for load_dighsb_data - non PC version  */

int load_dighsb_data_s(const unsigned short *chan, const unsigned short cnt, const FP_load_dighsb_data *fp_load_dighsb_data)
{
    
    int sts = EXTM_PASS;
    BOOL complex = false;
    STISTATUS stiStatus = STISTATUS_OK;
    const FP_load_dighsb_data& fp_data =  *fp_load_dighsb_data; 

    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;
    if(fp_data.flags & flag_load_dighsb_data_complex)
        complex = true;
    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin  = PIN (chan[i]);
        if(fp_data.flags & flag_load_dighsb_data_data_word)
        {
            ULONG points = fp_data.data_word_len;
            dighsb->Load16BitData(slot, pin, fp_data.mem, points,complex, fp_data.data_word, 1);
        }
        else if(fp_data.flags & flag_load_dighsb_data_data_lword)
        { 
            ULONG points = fp_data.data_lword_len;
            dighsb->Load32BitData(slot, pin, fp_data.mem, points,complex, fp_data.data_lword, 1);
        }
    } 
    return sts;
}

/*	Function for set_dighsb_sample_rate - PC version	*/

int set_dighsb_sample_rate_m(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_sample_rate fp_set_dighsb_sample_rate[])
{
    int sts = EXTM_PASS;
    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_dighsb_sample_rate_s(chan, 1, &fp_set_dighsb_sample_rate[i]);
        if(sts != EXTM_PASS)
            break;
    }

    return sts;
}

/*	Function for set_dighsb_sample_clock - non PC version	*/

int set_dighsb_sample_clock_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_sample_clock *fp_set_dighsb_sample_clock)
{
    const FP_set_dighsb_sample_clock& fp_data = *fp_set_dighsb_sample_clock;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    DIGHSB_CLKSEL clockSelect = DIGHSB_CLKSEL_NONE;
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        if (fp_data.flags & flag_set_dighsb_sample_clock_internal)
        {
            clockSelect = DIGHSB_CLKSEL_DDS;           
        }
        else if (fp_data.flags & flag_set_dighsb_sample_clock_ltx_internal_use_coax)
        {
            clockSelect = DIGHSB_CLKSEL_EXT_SYS;           
        }
//        else if (fp_data.flags & flag_set_dighsb_sample_clock_dut)
//        {
//            clockSelect = DIGHSB_CLKSEL_EXT_DUT;           
//        }
//        else if (fp_data.flags & flag_set_dighsb_sample_clock_sync)
//        {
//            short syncLine = fp_data.sync;
//            clockSelect = (DIGHSB_CLKSEL) (DIGHSB_CLKSEL_SYNC_1 + syncLine);           
//        }

        if(dighsb->SelectClock( slot, clockSelect) != STISTATUS_OK)
            return DIGHSB_DRIVER_ERROR_STS;
    }

    return EXTM_PASS;
}

/*	Function for set_dighsb_sample_clock_freq - non PC version	*/

int set_dighsb_sample_clock_freq_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_sample_clock_freq *fp_set_dighsb_sample_clock_freq)
{
    int sts = EXTM_PASS;
    double sampleClock;
    StiDigHsbBoard*   board ;
    StiDigHsbShadow  *shadow;
    const FP_set_dighsb_sample_clock_freq& fp_data = *fp_set_dighsb_sample_clock_freq;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);

    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        board = dighsb->GetBoard (slot);
        shadow= board->GetShadowPtr();
        sampleClock = fp_data.sample_clock_double;
        if(fp_data.flags & flag_set_dighsb_sample_clock_freq_sample_clock_float)
            sampleClock = (double)fp_data.sample_clock_float;    
        dighsb->BoardInit(slot,FALSE);
        stiStatus = dighsb->SetClock( slot, DIGHSB_CLKSEL_DDS, sampleClock);
        shadow->SetSampleRate(pin, DIGHSB_CLKSEL_DDS,sampleClock);
        if(stiStatus != STISTATUS_OK)
            return DIGHSB_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;
}
/*	Function for set_dighsb_sample_clock_freq_m - PC version	*/

int set_dighsb_sample_clock_freq_m(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_sample_clock_freq fp_set_dighsb_sample_clock_freq[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_dighsb_sample_clock_freq_s(chan, 1, &fp_set_dighsb_sample_clock_freq[i]);
        if(sts != EXTM_PASS)
            break;
    }

    return sts;
}

/*  Function for enable_dighsb_clock_mode - non PC version  */

int enable_dighsb_clock_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_enable_dighsb_clock_mode *fp_enable_dighsb_clock_mode)
{
    int sts = EXTM_PASS;

    const FP_enable_dighsb_clock_mode& fp_data = *fp_enable_dighsb_clock_mode;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        stiStatus = dighsb->EnablePointClockDivider( slot, pin); //enable
        
        if(stiStatus == STISTATUS_ERROR)
            return DIGHSB_DRIVER_ERROR_STS;
    }

    return sts;
}
   
/*  Function for disable_dighsb_clock_mode - non PC version */

int disable_dighsb_clock_mode_s(const unsigned short *chan, const unsigned short cnt, const FP_disable_dighsb_clock_mode *fp_disable_dighsb_clock_mode)
{   
    int sts = EXTM_PASS;
    
    const FP_disable_dighsb_clock_mode& fp_data = *fp_disable_dighsb_clock_mode;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        stiStatus = dighsb->DisablePointClockDivider( slot,pin); //disable
        
        if(stiStatus == STISTATUS_ERROR)
            return DIGHSB_DRIVER_ERROR_STS;
    }
    
    return sts;
}

/*  Function for disable_dighsb_burst_read - non PC and non PS version  */
int disable_dighsb_burst_read_s(const unsigned short *chan, const unsigned short cnt, const FP_disable_dighsb_burst_read *fp_disable_dighsb_burst_read)
{
    int sts = EXTM_PASS;

    const FP_disable_dighsb_burst_read& fp_data = *fp_disable_dighsb_burst_read;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if(cnt == 0) //init all boards
    {
        //stiStatus = dighsb->AllBoardInit();
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (dighsb->IsThis(i))
            {
                if(dighsb->DisableBurstRead(i,DIGHSB_CHAN_DUAL) == STISTATUS_ERROR)
                    return DIGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        for (int i = 0 ; i < cnt ; i++)
        {
            UINT slot = SLOT (chan[i]);
            UINT pin = PIN (chan[i]);
            stiStatus = dighsb->DisableBurstRead(slot, pin); //enable
            
            if(stiStatus == STISTATUS_ERROR)
                return DIGHSB_DRIVER_ERROR_STS;
        }
    }
    return sts;
}

/*  Function for enable_dighsb_burst_read - non PC and non PS version   */
int enable_dighsb_burst_read_s(const unsigned short *chan, const unsigned short cnt, const FP_enable_dighsb_burst_read *fp_enable_dighsb_burst_read)
{
    int sts = EXTM_PASS;

    const FP_enable_dighsb_burst_read& fp_data = *fp_enable_dighsb_burst_read;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;
    if(cnt == 0) //init all boards
    {
        //stiStatus = dighsb->AllBoardInit();
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (dighsb->IsThis(i))
            {
                if(dighsb->EnableBurstRead(i,DIGHSB_CHAN_DUAL) == STISTATUS_ERROR)
                    return DIGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        for (int i = 0 ; i < cnt ; i++)
        {
            UINT slot = SLOT (chan[i]);
            UINT pin = PIN (chan[i]);
            stiStatus = dighsb->EnableBurstRead(slot, pin); //enable
            
            if(stiStatus == STISTATUS_ERROR)
                return DIGHSB_DRIVER_ERROR_STS;
        }
    }
    return sts;   
}

/*	Function for set_dighsb_ltx_reg - non PC version	*/

int set_dighsb_ltx_reg_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_ltx_reg *fp_set_dighsb_ltx_reg)
{
    const FP_set_dighsb_ltx_reg& fp_data = *fp_set_dighsb_ltx_reg;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
  
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        dighsb->WriteRegister(slot, fp_data.reg_s, fp_data.to_s);
    }
    return EXTM_PASS;
}

/*	Function for set_dighsb_ltx_debug - non PC version	*/

int set_dighsb_ltx_debug_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_ltx_debug *fp_set_dighsb_ltx_debug)
{
    const FP_set_dighsb_ltx_debug& fp_data = *fp_set_dighsb_ltx_debug;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
  
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        //Calling APIs that are not exposed to cadence - temporary code
        if(fp_data.flags & flag_set_dighsb_ltx_debug_debug_on)
        {
            if(fp_data.debug == 1)
            {
                dighsb->Connect(slot, pin, DIGHSB_CONN_CALBUS_SE_P, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE, FALSE);
                printf("dighsb->Connect(slot, pin, DIGHSB_CONN_CALBUS_SE_P, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE);\n");
            }
            else if(fp_data.debug == 2)
            {
                dighsb->Connect(slot, pin, DIGHSB_CONN_CALBUS_SE_N, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE, FALSE);
                printf("dighsb->Connect(slot, pin, DIGHSB_CONN_CALBUS_SE_N, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE);");
            }
            else if(fp_data.debug == 3)
            {
                dighsb->Connect(slot, pin, DIGHSB_CONN_CALBUS_DIFF, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE, FALSE);
                printf("dighsb->Connect(slot, pin, DIGHSB_CONN_CALBUS_DIFF, DIGHSB_RANGE_NO_CHANGE, DIGHSB_FILTER_NO_CHANGE);");
            }
            else if(fp_data.debug == 4)
            {
                DigHsbConnectCalBus(slot, pin,DIGHSB_CALBUS_OFFSET_DAC,false);
                printf("DigHsbConnectCalBus(slot, pin,DIGHSB_CALBUS_OFFSET_DAC, false));");
            }
            else if(fp_data.debug == 5)
            {
                DigHsbConnectDUTToGnd(slot, pin, DIGHSB_CONN_DUT_SE_P_A);
                printf("DigHsbConnectDUTToGnd(slot, pin, DIGHSB_CONN_DUT_SE_P_A);");
            }
            else if(fp_data.debug == 6)
            {
                DigHsbConnectDUTToGnd(slot, pin, DIGHSB_CONN_DUT_SE_N_A);
                printf("DigHsbConnectDUTToGnd(slot, pin, DIGHSB_CONN_DUT_SE_N_A);");
            }
            else if(fp_data.debug == 7)
            {
                DigHsbConnectDUTToGnd(slot, pin, DIGHSB_CONN_DUT_DIFF_A);
                printf("DigHsbConnectDUTToGnd(slot, pin, DIGHSB_CONN_DUT_DIFF_A);");
            }
            else if(fp_data.debug == 8)
            {
                DigHsbConnectCalBus(slot, pin,DIGHSB_CALBUS_NONE,false);
                printf("DigHsbConnectCalBus(slot, pin,DIGHSB_CALBUS_NONE,false);");
            }
            else if(fp_data.debug == 9)
            {
                DigHsbConnectOffsetDacABus(slot, pin);
                printf("DigHsbConnectOffsetDacABus(slot, pin);");
            }
            else if(fp_data.debug == 10)
            {
                DigHsbDisconnectOffsetDacABus(slot, pin);
                printf("DigHsbDisconnectOffsetDacABus(slot, pin);");
            }
            else if(fp_data.debug == 11)
            {
                DigHsbStartByAddress(slot, pin,0,2000, 1, 1, false, false,true);
                printf("DigHsbStartByAddress(slot, pin,0,2000, 1, 1, false, false);");
            }
        }       
    }
    return EXTM_PASS;          
}

/*	Function for set_dighsb_ltx_rly_debug - non PC version	*/

int set_dighsb_ltx_rly_debug_s(const unsigned short *chan, const unsigned short cnt, const FP_set_dighsb_ltx_rly_debug *fp_set_dighsb_ltx_rly_debug)
{
    const FP_set_dighsb_ltx_rly_debug& fp_data = *fp_set_dighsb_ltx_rly_debug;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
  
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    DigHsb_Debug = false;
    DigHsb_Debug_Chan_Num = 0;
    if(fp_data.flags & flag_set_dighsb_ltx_rly_debug_on)
    {
        DigHsb_Debug = true;
        for(DigHsb_Debug_Chan_Num; DigHsb_Debug_Chan_Num < cnt; DigHsb_Debug_Chan_Num++)
            DigHsb_Debug_List[DigHsb_Debug_Chan_Num] = chan[DigHsb_Debug_Chan_Num];
    }
    return EXTM_PASS;    
}

/*	Function for start_dighsb_capture - non PC version	*/

int start_dighsb_capture_s(const unsigned short *chan, const unsigned short cnt, const FP_start_dighsb_capture *fp_start_dighsb_capture)
{
#define MAX_SLOT 32 * 4 //32 slots * 4 cages

    STISTATUS status = STISTATUS_OK;
    USHORT slot_arr[MAX_SLOT];
    BOOL triggered = FALSE;
    BOOL singlestep = FALSE;
    USHORT utp_average = 1;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    const FP_start_dighsb_capture& fp_data = *fp_start_dighsb_capture;
 
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    memset(slot_arr, 0, sizeof(USHORT) * MAX_SLOT);
    if(fp_data.flags & flag_start_dighsb_capture_for__word)
        utp_average = fp_data.for__word;
    else if(fp_data.flags & flag_start_dighsb_capture_for__lword)
        utp_average = fp_data.for__lword;
    else if(fp_data.flags & flag_start_dighsb_capture_for__int)
        utp_average = fp_data.for__int;
    if(fp_data.flags & flag_start_dighsb_capture_triggered)
        triggered = TRUE;
    if(fp_data.flags & flag_start_dighsb_capture_singlestep)
        singlestep = TRUE;

    //	if(!triggered)		checks for dual trigger but also checks for dual sync now as well	SPR 127563
    {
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
    }
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        if(fp_data.flags & flag_start_dighsb_capture_triggered)
		{
            triggered = TRUE;
		}
		BOOL dualSync = FALSE;
        if ( slot_arr[slot] == 1 ) //dual trigger or dual sync
		{
			dualSync = TRUE;
		}
        if(triggered)
		{
            status = dighsb->Start( slot, pin, fp_data.capture, triggered, singlestep, utp_average, dualSync );
		}
        else
        {
            if(slot_arr[slot] == 1) //dual trigger
            {
                status = dighsb->Start( slot, DIGHSB_CHAN_DUAL, fp_data.capture, triggered, singlestep, utp_average, TRUE );
                slot_arr[slot] = 2; //done for this slot
            }
            else if(slot_arr[slot] != 2)
			{
                status = dighsb->Start( slot, pin, fp_data.capture, triggered,singlestep,utp_average, FALSE );
			}
        }
        if(status == STISTATUS_ERROR)
            return DIGHSB_DRIVER_ERROR_STS;
    }
	
    return EXTM_PASS;      
}

/*	Function for stop_dighsb_capture - non PC version	*/

int stop_dighsb_capture_s(const unsigned short *chan, const unsigned short cnt, const FP_stop_dighsb_capture *fp_stop_dighsb_capture)
{
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    const FP_stop_dighsb_capture& fp_data = *fp_stop_dighsb_capture;
    BOOL triggered = FALSE;

    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if(fp_data.flags & flag_stop_dighsb_capture_triggered)
        triggered = TRUE;
    if(cnt == 0) //disconnect all chans
    {
        for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        {
            if (dighsb->IsThis(i))
            {
                if(dighsb->Stop(i,DIGHSB_CHAN_DUAL,triggered) == STISTATUS_ERROR)
                    return DIGHSB_DRIVER_ERROR_STS;
            }
        }
    }
    else
    {
        for (int i = 0 ; i < cnt ; i++, chan++)
        {
            UINT slot = SLOT (*chan);
            UINT pin = PIN (*chan);
            if(dighsb->Stop( slot, pin,triggered) != STISTATUS_OK)
                return DIGHSB_DRIVER_ERROR_STS;
        }
    }

    return EXTM_PASS;
}

/*	Function for wait_dighsb_capture_done - non PC version	*/

int wait_dighsb_capture_done_s(const unsigned short *chan, const unsigned short cnt, const FP_wait_dighsb_capture_done *fp_wait_dighsb_capture_done)
{
    int sts = EXTM_PASS;
    const FP_wait_dighsb_capture_done& fp_data = *fp_wait_dighsb_capture_done;
    STISTATUS stiStatus = STISTATUS_OK;
    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
  
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;
 
    if ((sts = PUSH_START (cnt * sizeof(boolean))) != EXTM_PASS)
        return sts;

    BOOL timeoutFlag = FALSE;
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);

        float time_out = fp_data.timeout_float;
        if(fp_data.flags & flag_wait_dighsb_capture_done_timeout_double)
            time_out = (float)fp_data.timeout_double;
        dighsb->Wait( slot, pin, time_out);
        timeoutFlag =  dighsb->GetTimeOutFlag( slot, pin);
        PUSH_BOOL(timeoutFlag);
    }
    PUSH_END ();
    return sts;
}

/*  Function for wait_dighsb_pattern_done_s - non PC version    */

int wait_dighsb_capture_done_s_s(const unsigned short *chan, const unsigned short cnt, const FP_wait_dighsb_capture_done_s *fp_wait_dighsb_capture_done_s)
{
    const FP_wait_dighsb_capture_done_s& fp_data = *fp_wait_dighsb_capture_done_s;
    boolean status = FALSE;
    STISTATUS code;
    int sts = EXTM_PASS;

    StiDigHsb* dighsb = (StiDigHsb *) GetIDriverPointer (TH_SLOT_DIGHSB);
    
    if (dighsb == NULL)
        return DIGHSB_DRIVER_ERROR_STS;

    if ((sts = PUSH_START (sizeof(boolean))) != EXTM_PASS)
        return sts;

    BOOL timeoutFlag = FALSE;
    for (int i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        double time_out = fp_data.timeout_double;
	if(fp_data.flags & flag_wait_dighsb_capture_done_s_timeout_float)
            time_out = fp_data.timeout_float;
        dighsb->Wait( slot, pin, time_out);
        BOOL tmpFlag =  dighsb->GetTimeOutFlag( slot, pin);
        if(tmpFlag)
            timeoutFlag = tmpFlag; //Sticky TRUE
    }

    PUSH_BOOL(timeoutFlag);
    PUSH_END ();

    return EXTM_PASS;
}

