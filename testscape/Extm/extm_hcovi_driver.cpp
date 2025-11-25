/************************************************************************************************
	extm_driver.c	-	Driver code to be implemented
	Copyright 2001-2010, LTX Corporation, Westwood, MA

	Driver code needs to be implemented for each function automatically created by Cadence Syntax Parser.
*************************************************************************************************/

#include "hcovi/extm_wrapper_auto.h"
#include "hcovi/extm_status_code_auto.h"
/*	add files to be included here if needed	*/

#include "IDrivers.h"
#include "InitTester.h"
#include "extm_hcovi.h"

#include "tester_resource.h"

#define SLOT(x)   ((UINT)(hcovi_map[x-1].slot))
#define PIN(x)    ((UINT)(hcovi_map[x-1].pin))
#define RESOURCE(x) ((HCOVI1 + /*chan_list[x]*/ x-1))
/*	Function for clear_hcovi_temp_ - non PC version	*/

//---------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//---------------------------------------------------------------------------------------------------------------------
extern CHANNEL_MAP  hcovi_map[HCOVI_MAX_CHANS];

static int hcovi_get_frange(UINT slot, UINT pin , HCOVI_CHANNEL_MODE fmode, HCOVI_RANGES *fRange)
{
    int sts = EXTM_FAULT;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 

    if(fRange == NULL || slot == 0 || pin > HCOVI_PINS)
        return sts;
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    board = hcovi->GetBoard(slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if(fmode == hs->channelStatus[pin-1].mode)
                *fRange = hs->channelStatus[pin-1].range;
            else
                *fRange = HCOVI_RANGE_AUTO;
            sts = EXTM_PASS;
        }
    }
    return sts;
}
static int hcovi_get_meas_range(UINT slot, UINT pin , HCOVI_CHANNEL_MODE mMode, HCOVI_RANGES *mRange)
{
    int sts = EXTM_FAULT;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 

    if(mRange == NULL || slot == 0 || pin > HCOVI_PINS)
        return sts;
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    board = hcovi->GetBoard(slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if((mMode == hs->channelStatus[pin-1].measureMode) || 
               ((mMode == HCOVI_MODE_DIFFERENTIAL || mMode == HCOVI_MODE_VOLTAGE) &&
                (hs->channelStatus[pin-1].measureMode == HCOVI_MODE_DIFFERENTIAL || 
                 hs->channelStatus[pin-1].measureMode == HCOVI_MODE_VOLTAGE)))
            {
                if(hs->channelStatus[pin-1].measureMode == HCOVI_MODE_CURRENT)
                    *mRange = hs->channelStatus[pin-1].currentMeasureRange;
                else
                    *mRange = hs->channelStatus[pin-1].voltageMeasureRange;
            }
            else
                *mRange = HCOVI_RANGE_AUTO;
            sts = EXTM_PASS;
        }
    }
    return sts;
}

static int hcovi_get_clamps(UINT slot, UINT pin, HCOVI_CHANNEL_MODE fmode, double *clamp_lo, double *clamp_hi, HCOVI_RANGES *clamp_range)
{
    int sts = EXTM_FAULT;
    HcoviHardwareStatus *hs = NULL;
    StiHcoviBoard       *board = NULL; 
    
    if(slot == 0 || pin > HCOVI_PINS || clamp_lo == NULL || clamp_hi == NULL || clamp_range == NULL)
        return sts;
    
    StiHcovi* hcovi = (StiHcovi *)GetIDriverPointer(TH_SLOT_HCOVI);
    if (!hcovi)
        return sts;
    board = hcovi->GetBoard(slot);
    if (board)
    {
        hs = board->GetHs();
        if(hs)
        {
            if(fmode == hs->channelStatus[pin-1].mode)
            {
                *clamp_hi = hs->channelStatus[pin-1].clampHiDacParallel;
                *clamp_lo = hs->channelStatus[pin-1].clampLoDacParallel; 
                *clamp_range = hs->channelStatus[pin-1].clampRange;                             
            }
            else if(fmode == HCOVI_MODE_VOLTAGE)
            {
                *clamp_hi =  0.1 * hcovi->ParallelChannels(slot, pin); //  100mA per channel
                *clamp_lo = -0.1 * hcovi->ParallelChannels(slot, pin); // -100mA per channel
                *clamp_range = HCOVI_RANGE_AUTO;
             }
             else
             {
                *clamp_hi =  2.0; //  2V
                *clamp_lo = -2.0; // -2V
                *clamp_range = HCOVI_RANGE_AUTO;
              }
              sts = EXTM_PASS;
        }
    }

    return sts;
}

int clear_hcovi_temp__s(const unsigned short *chan, const unsigned short cnt, const FP_clear_hcovi_temp_ *fp_clear_hcovi_temp_)
{
    int i;
    const FP_clear_hcovi_temp_& fp_data = *fp_clear_hcovi_temp_;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    if(cnt == 0) //no channels are specified, clear all
    {
        if (fp_data.flags & flag_clear_hcovi_temp__temp_)
            stiStatus = hcovi->ClearTemperatureAlarms ();
        else if (fp_data.flags & flag_clear_hcovi_temp__clamp)
            stiStatus = hcovi->ClearClampAlarms ();
        else
        {
            if(hcovi->ClearTemperatureAlarms () == STISTATUS_ERROR)
                stiStatus = STISTATUS_ERROR;
            if(hcovi->ClearClampAlarms () == STISTATUS_ERROR)
                stiStatus = STISTATUS_ERROR;
        }
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }
    else
    {
        for (i = 0 ; i < cnt ; i++, chan++)
        {
            UINT slot = SLOT (*chan);
            if (fp_data.flags & flag_clear_hcovi_temp__temp_)
                stiStatus = hcovi->ClearTemperatureAlarms (slot);
            else if (fp_data.flags & flag_clear_hcovi_temp__clamp)
                stiStatus = hcovi->ClearClampAlarms (slot);
            else
            {
                if(hcovi->ClearTemperatureAlarms (slot) == STISTATUS_ERROR)
                    stiStatus = STISTATUS_ERROR;
                if(hcovi->ClearClampAlarms (slot) == STISTATUS_ERROR)
                    stiStatus = STISTATUS_ERROR;
            }
            if (stiStatus == STISTATUS_ERROR)
                return HCOVI_DRIVER_ERROR_STS;
        }
    }
    return EXTM_PASS;
}

/*	Function for connect_hcovi_con - non PC version	*/

int connect_hcovi_con_s(const unsigned short *chan, const unsigned short cnt, const FP_connect_hcovi_con *fp_connect_hcovi_con)
{
    int i;
    const FP_connect_hcovi_con& fp_data = *fp_connect_hcovi_con;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        HCOVI_CONNECTION_MODE mode;
        HCOVI_SWITCH_MODE gate = HCOVI_GATE_SWITCH;
        HCOVI_RELAY_COMMAND  gsCommand = HCOVI_RELAY_OPEN;
        HCOVI_RELAY_COMMAND calCommand = HCOVI_RELAY_OPEN;
        if (fp_data.flags & flag_connect_hcovi_con_hot_switch)
            gate = HCOVI_HOT_SWITCH;
        if (fp_data.flags & flag_connect_hcovi_con_remote)
        {
            mode = HCOVI_REMOTE;
            gsCommand = HCOVI_RELAY_CLOSE;
        }
        if (fp_data.flags & flag_connect_hcovi_con_local_)
            mode = HCOVI_LOCAL;
        if (fp_data.flags & flag_connect_hcovi_con_vm)
            mode = HCOVI_VM;
        if (fp_data.flags & flag_connect_hcovi_con_remotehiz)
            mode = HCOVI_REMOTE_HIZ;        
        if (fp_data.flags & flag_connect_hcovi_con_to_cal || fp_data.flags & flag_connect_hcovi_con_bus)
        {
            calCommand = HCOVI_RELAY_CLOSE;
            gsCommand  = HCOVI_RELAY_CLOSE;
        }
        if (fp_data.flags & flag_connect_hcovi_con_to_cal && fp_data.flags & flag_connect_hcovi_con_forcehi)
        {
            calCommand = HCOVI_RELAY_CLOSE;
            gsCommand  = HCOVI_RELAY_OPEN;
        }
        if (fp_data.flags & flag_connect_hcovi_con_to_cal && fp_data.flags & flag_connect_hcovi_con_forcelo)
        {
            calCommand = HCOVI_RELAY_OPEN;
            gsCommand  = HCOVI_RELAY_CLOSE;
        }
        
        if (fp_data.flags & flag_connect_hcovi_con_to_cal)
        {
            stiStatus = hcovi->SetRelays (slot, pin , calCommand, HCOVI_RELAY_CALIBRATION);
            stiStatus = hcovi->ConnectLocalGroundSense (slot, gsCommand);
        }
        else if (fp_data.flags & flag_connect_hcovi_con_board)
            stiStatus = hcovi->ConnectLocalGroundSense (slot, gsCommand);
        else if (fp_data.flags & flag_connect_hcovi_con_to_analog_bus)
            stiStatus = hcovi->ConnectAnalog (slot, pin, mode, gate);
        else
            stiStatus = hcovi->Connect (slot, pin, mode, gate);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }

	return EXTM_PASS;
}

/*	Function for disconnect_hcovi_disconnect - non PC version	*/

int disconnect_hcovi_disconnect_s(const unsigned short *chan, const unsigned short cnt, const FP_disconnect_hcovi_disconnect *fp_disconnect_hcovi_disconnect)
{
    int i;
    const FP_disconnect_hcovi_disconnect& fp_data = *fp_disconnect_hcovi_disconnect;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        if (fp_data.flags & flag_disconnect_hcovi_disconnect_from_cal)
        {
            stiStatus = hcovi->SetRelays (slot, pin, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
            stiStatus = hcovi->ConnectLocalGroundSense (slot, HCOVI_RELAY_OPEN);
        }
        else
            stiStatus = hcovi->Disconnect (slot, pin);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }

	return EXTM_PASS;
}

/*	Function for gate_hcovi_g - non PC version	*/

int gate_hcovi_g_s(const unsigned short *chan, const unsigned short cnt, const FP_gate_hcovi_g *fp_gate_hcovi_g)
{
    int i;
    const FP_gate_hcovi_g& fp_data = *fp_gate_hcovi_g;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        
        if (fp_data.flags & flag_gate_hcovi_g_on)
            stiStatus = hcovi->GateOn (slot, pin);
        else
            stiStatus = hcovi->GateOff (slot, pin);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }

	return EXTM_PASS;
}

/*	Function for initialize_hcovi_hardware - non PC version	*/

int initialize_hcovi_hardware_s(const unsigned short *chan, const unsigned short cnt, const FP_initialize_hcovi_hardware *fp_initialize_hcovi_hardware)
{
    int i;
    const FP_initialize_hcovi_hardware& fp_data = *fp_initialize_hcovi_hardware;
    STISTATUS stiStatus;
    int sts = EXTM_PASS;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    if(cnt == 0) //no chans are specified, init all boards
    {
        stiStatus = hcovi->AllBoardInit();
        if (stiStatus == STISTATUS_ERROR)
            sts = HCOVI_DRIVER_ERROR_STS;
    }
    else
        for (i = 0 ; i < cnt ; i++, chan++)
        {
            UINT slot = SLOT (*chan);
            stiStatus = hcovi->BoardInit (slot);
            if (stiStatus == STISTATUS_ERROR)
            {
                sts = HCOVI_DRIVER_ERROR_STS;
                break;
            }
        }
   return sts;
}

/*	Function for measure_hcovi_on_ - non PC version	*/

int measure_hcovi_on__s(const unsigned short *chan, const unsigned short cnt, const FP_measure_hcovi_on_ *fp_measure_hcovi_on_)
{
    int i, j, sts;
    const FP_measure_hcovi_on_& fp_data = *fp_measure_hcovi_on_;
    STISTATUS stiStatus = STISTATUS_OK;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;

    // Decode parameters
    HCOVI_MEASURE_MODE mode = HCOVI_INTERNAL;
    HCOVI_CHANNEL_MODE cmode;
    HCOVI_RANGES mRange;
    SYNCBUS_LINE line = SYNCBUS_LINE_1;
    int samples = 1;
    double period = 0.00000504;
    BOOL reset_fifo = ! (fp_data.flags & flag_measure_hcovi_on__keep_previous);
    if (fp_data.flags & flag_measure_hcovi_on__for_)
        samples = fp_data.for_;
    if (fp_data.flags & flag_measure_hcovi_on__samples_every)
        period = fp_data.samples_every;
    if (fp_data.flags & (flag_measure_hcovi_on__trigger | flag_measure_hcovi_on__sampled))
    {
        if (fp_data.flags & flag_measure_hcovi_on__num_sync)
            line = (SYNCBUS_LINE) (fp_data.num_sync - 1);
        else if (fp_data.flags & flag_measure_hcovi_on__ref_sync)    // string ref
        {
            line = SYNCBUS_LINE_1;                  // Temp setting, changed per site later. 
        }
        else
            line = (SYNCBUS_LINE) (fp_data.on_sync - 1);

        if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_8)
            return(HCOVI_INVALID_SYNC_BUS_NUMBER_STS);
    }
    if (fp_data.flags & flag_measure_hcovi_on__trigger)
        mode = HCOVI_ASYNC_TRIGGER;
    if (fp_data.flags & flag_measure_hcovi_on__sampled)
        mode = HCOVI_SYNC;
    
    if (fp_data.flags & flag_measure_hcovi_on__averaged_into)
        if ((sts = PUSH_START (cnt * sizeof(float))) |= EXTM_PASS)
            return sts;
    if ( (fp_data.flags & flag_measure_hcovi_on__into)
         || (fp_data.flags & flag_measure_hcovi_on__into_arr) )  // EPR125235 - added for 'reading into an array'
    {
        if ((sts = PUSH_START (cnt * samples * sizeof(float))) |= EXTM_PASS)
            return sts;
    }

    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);

        if (fp_data.flags & flag_measure_hcovi_on__ref_sync)    // string ref
        {
            line = SYNCBUS_LINE_1;  
            if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_8)
                return(HCOVI_INVALID_SYNC_BUS_REFERENCE_STS);
        }
        if(fp_data.flags & flag_measure_hcovi_on__v)
            cmode = HCOVI_MODE_VOLTAGE;
        else if(fp_data.flags & flag_measure_hcovi_on__i)
        {
            cmode = HCOVI_MODE_CURRENT;
            if (hcovi->ParallelChannels (slot, pin) > 1)
                cmode = HCOVI_MODE_PARALLEL_CURRENT;
        }
        else
            return EXTM_FAULT;
        if (fp_data.flags & flag_measure_hcovi_on__into_memory)
            stiStatus = hcovi->MeasureIntoFifo (slot);
        else if(fp_data.flags & flag_measure_hcovi_on__averaged_into)
        {
            double aValue;
            if(cmode == HCOVI_MODE_CURRENT)
                aValue = hcovi->MeasureAverageCurrent(slot, pin, samples, period);
            else if(cmode == HCOVI_MODE_PARALLEL_CURRENT)
                aValue = hcovi->MeasureAverageParallelCurrent(slot, pin, samples, period);
            else
            {
                HCOVI_RANGES mVrange;
                sts = hcovi_get_meas_range(slot, pin, HCOVI_MODE_VOLTAGE, &mVrange);
                if(sts != EXTM_PASS)
                    return sts;
                aValue = hcovi->MeasureAverageVoltage(slot, pin, mVrange, samples, period);
            }
	    if (aValue == TR_NO_FLOAT)
	    	return HCOVI_DRIVER_ERROR_STS;
            PUSH_FLOAT((float) aValue);
        }
        else if ( (fp_data.flags & flag_measure_hcovi_on__into)
                  || (fp_data.flags & flag_measure_hcovi_on__into_arr) )  // EPR125235 - added for 'reading into an array'
        {
            double* result = (double *) malloc (sizeof (double) * samples);
            memset (result, 0, sizeof (double) * samples);
            if(cmode == HCOVI_MODE_CURRENT)
                stiStatus = hcovi->MeasureCurrent (slot, pin, result, samples, period);
            else if(cmode == HCOVI_MODE_PARALLEL_CURRENT)
                stiStatus = hcovi->MeasureParallelCurrent(slot, pin, result, samples, period);
            else
            {
                HCOVI_RANGES mVrange;
                sts = hcovi_get_meas_range(slot, pin, HCOVI_MODE_VOLTAGE, &mVrange);
                if(sts != EXTM_PASS)
                    return sts;
                stiStatus = hcovi->MeasureVoltage (slot, pin, result, mVrange, samples, period);
            }
            if(stiStatus != STISTATUS_ERROR)
                for (j = 0 ; j < samples ; j++)
                    PUSH_FLOAT ((float) result[j]);
            free (result);
        }
        else
        {
            hcovi->SetMeasure(slot, pin, cmode, HCOVI_RANGE_NO_CHANGE);
            stiStatus = hcovi->MeasureSetup (slot, pin, mode, samples, period, line, reset_fifo);
        }
        
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }
    if ( (fp_data.flags & flag_measure_hcovi_on__averaged_into)
         || (fp_data.flags & flag_measure_hcovi_on__into)
         || (fp_data.flags & flag_measure_hcovi_on__into_arr) )   //EPR125236
    {
        if ((sts = PUSH_END ()) |= EXTM_PASS)
            return sts;
    }

        return EXTM_PASS;
}

/*	Function for measure_hcovi_on_hi - non PC version	*/

int measure_hcovi_hi_s(const unsigned short *chan1, const unsigned short cnt1, const unsigned short *chan2, const unsigned short cnt2, const FP_measure_hcovi_hi *fp_measure_hcovi_hi)
{
    int i, j, sts;
    const FP_measure_hcovi_hi& fp_data = *fp_measure_hcovi_hi;
    HCOVI_RANGES mVrange;
    STISTATUS stiStatus = STISTATUS_OK;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    if(cnt1 != cnt2)
        return HCOVI_MISMATCH_CHAN_NUMS_STS;
    if(cnt1 > HCOVI_MAX_CHANS || cnt2 > HCOVI_MAX_CHANS)
        return HCOVI_INVALID_CHANNEL_STS;
    // Decode parameters
    HCOVI_MEASURE_MODE mode = HCOVI_INTERNAL;
    HCOVI_RANGES mRange;
    SYNCBUS_LINE line = SYNCBUS_LINE_1;
    int samples = 1;
    double period = 0.00000504;
    BOOL reset_fifo = ! (fp_data.flags & flag_measure_hcovi_hi_keep_previous);
    
    if (fp_data.flags & flag_measure_hcovi_hi_for_)
        samples = fp_data.for_;
    if (fp_data.flags & flag_measure_hcovi_hi_samples_every)
        period = fp_data.samples_every;
    if (fp_data.flags & (flag_measure_hcovi_hi_trigger | flag_measure_hcovi_hi_sampled))
    {
        if (fp_data.flags & flag_measure_hcovi_hi_num_sync)
            line = (SYNCBUS_LINE) (fp_data.num_sync - 1);
        else if (fp_data.flags & flag_measure_hcovi_hi_ref_sync)    // string ref
        {
            line = SYNCBUS_LINE_1;                  // Temp setting, changed per site later. 
        }
        else
            line = (SYNCBUS_LINE) (fp_data.on_sync - 1);

        if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_8)
            return(HCOVI_INVALID_SYNC_BUS_NUMBER_STS);
    }
    if (fp_data.flags & flag_measure_hcovi_hi_trigger)
    {
        mode = HCOVI_ASYNC_TRIGGER;
        line = (SYNCBUS_LINE) (fp_data.on_sync - 1);
        if (fp_data.flags & flag_measure_hcovi_hi_sampled)
            mode = HCOVI_SYNC;
    }
    
    if (fp_data.flags & flag_measure_hcovi_hi_averaged_into)
        if ((sts = PUSH_START (cnt1 * sizeof(float))) |= EXTM_PASS)
            return sts;

    for (i = 0 ; i < cnt1 ; i++)
    {
        UINT slot_lo = SLOT (chan1[i]);
        UINT pin_lo = PIN (chan1[i]);
        UINT slot_hi = SLOT (chan2[i]);
        UINT pin_hi = SLOT (chan2[i]);

        if (fp_data.flags & flag_measure_hcovi_hi_ref_sync)    // string ref
        {
            line = SYNCBUS_LINE_1;
            if (line < SYNCBUS_LINE_1 || line > SYNCBUS_LINE_8)             
                return(HCOVI_INVALID_SYNC_BUS_REFERENCE_STS);
        }
        if(slot_lo != slot_hi)
            return HCOVI_INVALID_DIFF_SLOT_STS;

        if(!fp_data.flags & flag_measure_hcovi_hi_into_memory)
        {
            sts = hcovi_get_meas_range(slot_hi, pin_hi, HCOVI_MODE_VOLTAGE, &mVrange);
            if(sts != EXTM_PASS)
                return sts;
        }
        if (fp_data.flags & flag_measure_hcovi_hi_into_memory)
            stiStatus = hcovi->MeasureIntoFifo (slot_hi);
        else if(fp_data.flags & flag_measure_hcovi_hi_averaged_into)
        {
            double aValue = hcovi->MeasureAverageDifferential(slot_hi, pin_hi, pin_lo, mVrange, samples, period);
            PUSH_FLOAT((float) aValue);
        }
        else if(fp_data.flags & flag_measure_hcovi_hi_into)
        {
            double* result = (double *) malloc (sizeof (double) * samples);
            memset (result, 0, sizeof (double) * samples);
                stiStatus = hcovi->MeasureDifferential(slot_hi, pin_hi, pin_lo, result, mVrange, samples, period);
            if(stiStatus != STISTATUS_ERROR)
                for (j = 0 ; j < samples ; j++)
                    PUSH_FLOAT ((float) result[j]);
            free (result);
        }
        else
        {
            hcovi->SetMeasure(slot_hi, pin_hi, HCOVI_MODE_DIFFERENTIAL, mVrange);
            stiStatus = hcovi->MeasureSetup (slot_hi, pin_hi, pin_lo, mode, samples, period, line, reset_fifo);
        }
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }
    if (fp_data.flags & flag_measure_hcovi_hi_averaged_into ||
        fp_data.flags & flag_measure_hcovi_hi_into)
        if ((sts = PUSH_END ()) |= EXTM_PASS)
            return sts;

	return EXTM_PASS;   
}



/*	Function for read_hcovi_for_ - non PC version	*/

int read_hcovi_for__s(const unsigned short *chan, const unsigned short cnt, const FP_read_hcovi_for_ *fp_read_hcovi_for_)
{
    int i, j, sts;
    double value;
    const FP_read_hcovi_for_& fp_data = *fp_read_hcovi_for_;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    // Decode parameters
    int samples = 1;
    if (fp_data.flags & flag_read_hcovi_for__for_)
        samples = fp_data.for_;
    else
        samples = hcovi->GetProgramedSamples (SLOT (*chan), PIN (*chan));

    int dataSize = cnt * samples;
    if (fp_data.flags & flag_read_hcovi_for__average)
        dataSize = cnt;
    if ((sts = PUSH_START (dataSize * sizeof(float))) |= EXTM_PASS)
        return sts;

    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        if (fp_data.flags & flag_read_hcovi_for__average)
        {
            value = hcovi->ReadMeasuredAverage (slot, samples);
            PUSH_FLOAT((float) value);
        }
        else
        {
            double* result = (double *) malloc (sizeof (double) * samples);
            memset (result, 0, sizeof (double) * samples);
            stiStatus = hcovi->ReadMeasured (slot, result, samples);
            for (j = 0 ; j < samples ; j++)
                PUSH_FLOAT ((float) result[j]);
            free (result);
        }
    }
    if ((sts = PUSH_END ()) |= EXTM_PASS)
        return sts;

	return EXTM_PASS;
}

/*	Function for read_hcovi_temp_ - non PC version	*/

int read_hcovi_temp__s(const unsigned short *chan, const unsigned short cnt, const FP_read_hcovi_temp_ *fp_read_hcovi_temp_)
{
    int i, sts;
    BOOL alarm = FALSE;
    BOOL tempAlarm = FALSE;
    BOOL clampAlarm = FALSE;
    const FP_read_hcovi_temp_& fp_data = *fp_read_hcovi_temp_;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    /* boolean has been unified as int for dpro work, extm_boolean (unsigned short) should be used for PUSH_START */
    if ((sts = PUSH_START (cnt * sizeof(extm_boolean))) |= EXTM_PASS)
        return sts;
    if (cnt == 0)
    {
        if ( ( sts = PUSH_START(sizeof(extm_boolean)) ) != EXTM_PASS)
            return sts;
        alarm  = hcovi->TemperatureAlarms();
        alarm |= hcovi->ClampAlarms();
        PUSH_BOOL(alarm);
    }
    else for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);

        tempAlarm = hcovi->TemperatureAlarms (slot, pin);

        HCOVI_CLAMP_ALARM_STATE cAlarm = hcovi->ClampAlarms (slot, pin);
        if (fp_data.flags & flag_read_hcovi_temp__pos)
            clampAlarm = (cAlarm == HCOVI_ALARM_POSITIVE || cAlarm == HCOVI_ALARM_BOTH);
        else if (fp_data.flags & flag_read_hcovi_temp__neg)
            clampAlarm = (cAlarm == HCOVI_ALARM_NEGATIVE || cAlarm == HCOVI_ALARM_BOTH);
        else
            clampAlarm = ! (cAlarm == HCOVI_ALARM_NONE);

        if (fp_data.flags & flag_read_hcovi_temp__temp_)  //return temperature alarm
            alarm = tempAlarm;
        else if (fp_data.flags & flag_read_hcovi_temp__clamp) // return clamp alarm
            alarm = clampAlarm;
        else 
            alarm =  tempAlarm | clampAlarm;   // return "any" alarm
            
        PUSH_BOOL(alarm);
/*
        alarm = FALSE;
        if (fp_data.flags & flag_read_hcovi_temp__temp_)
            alarm = hcovi->TemperatureAlarms (slot, pin);
        else if (fp_data.flags & flag_read_hcovi_temp__clamp)
        {
            HCOVI_CLAMP_ALARM_STATE cAlarm = hcovi->ClampAlarms (slot, pin);
            if (fp_data.flags & flag_read_hcovi_temp__pos)
                alarm = (cAlarm == HCOVI_ALARM_POSITIVE || cAlarm == HCOVI_ALARM_BOTH);
            else if (fp_data.flags & flag_read_hcovi_temp__neg)
                alarm = (cAlarm == HCOVI_ALARM_NEGATIVE || cAlarm == HCOVI_ALARM_BOTH);
            else
                alarm = ! (cAlarm == HCOVI_ALARM_NONE);
        }
        PUSH_BOOL(alarm);
*/
    }
    if ((sts = PUSH_END ()) |= EXTM_PASS)
        return sts;

	return EXTM_PASS;
}

/*  Function for read_hcovi_read_gain_time - non PC version */

int read_hcovi_read_gain_time_s(const unsigned short *chan, const unsigned short cnt, const FP_read_hcovi_read_gain_time *fp_read_hcovi_read_gain_time)
{
    int i, sts;
    unsigned short last_slot = 0;
    StiHcoviBoard *board = NULL;
    HcoviHardwareStatus *hs = NULL;
    const FP_read_hcovi_read_gain_time& fp_data = *fp_read_hcovi_read_gain_time;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    unsigned long res_size = cnt * sizeof(float);
    float *res = (float*)malloc(2 * res_size);
    if(res == NULL)
    {
        perror("malloc");
        exit(1);
    } 
    for (i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        if(slot != last_slot)
        {
            board = hcovi->GetBoard(slot);
            if(board)
            {
                hs = board->GetHs();   
                if(!hs)
                    continue;
                last_slot = slot;
            }
        }
        if(hs)
        {
            res[i]       = hs->channelStatus[pin-1].compensationCapGain;
            res[cnt + i] = hs->channelStatus[pin-1].compensationCapTime;
        }
    }
    PUSH_START (res_size);
    PUSH_BLOCK(res, res_size);
    PUSH_END ();
    PUSH_START (res_size);
    PUSH_BLOCK(&res[cnt], res_size);
    PUSH_END (); 
    free(res);
    return EXTM_PASS;   
}


/*	Function for open_hcovi_opencbits - non PC version	*/

int open_hcovi_cbits_s(const unsigned short *chan, const unsigned short cnt, const FP_open_hcovi_cbits *fp_open_hcovi_cbits)
{
    int i;
    const FP_open_hcovi_cbits& fp_data = *fp_open_hcovi_cbits;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;

    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        stiStatus = hcovi->SetCBits (slot, pin, HCOVI_RELAY_OPEN);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;
}

/*	Function for close_hcovi_closecbits - non PC version	*/

int close_hcovi_cbits_s(const unsigned short *chan, const unsigned short cnt, const FP_close_hcovi_cbits *fp_close_hcovi_cbits)
{
    int i;
    const FP_close_hcovi_cbits& fp_data = *fp_close_hcovi_cbits;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;

    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        stiStatus = hcovi->SetCBits (slot, pin, HCOVI_RELAY_CLOSE);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }
    return EXTM_PASS;
}

/*	Function for set_hcovi_cbits - non PC version	*/
int set_hcovi_cbits_s(const unsigned short *chan1, const unsigned short cnt1, const unsigned short *chan2, const unsigned short cnt2, const FP_set_hcovi_cbits *fp_set_hcovi_cbits)
{
    int sts = EXTM_PASS;
    STISTATUS stiStatus;
    int closed_list[HCOVI_MAX_CHANS];

    const FP_set_hcovi_cbits& fp_data = *fp_set_hcovi_cbits;
    memset(closed_list, 0, sizeof(int) * HCOVI_MAX_CHANS);
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for(int i = 0; i < cnt2; i++) {
        for( int k =0; k < cnt1; k++){ 
	  if( chan2[i] == (k+1)) {
	     if(chan1[k] < HCOVI_MAX_CHANS){
	      closed_list[chan1[k]] = 1;
	      UINT slot = SLOT (chan1[k]);
	      UINT pin = PIN (chan1[k]);
	      stiStatus = hcovi->SetCBits (slot, pin, HCOVI_RELAY_CLOSE);
	         if(stiStatus == STISTATUS_ERROR)
		 {
		  sts = HCOVI_DRIVER_ERROR_STS;
	          break;
		  }
	      }
	     else
	      {
		    sts = HCOVI_INVALID_CHANNEL_STS;
		        break;
	      }
           }
       }
   }
    if(sts != EXTM_PASS)
        return sts;
    for (int i = 0 ; i < cnt1 ; i++)
    {
        if(chan1[i] < HCOVI_MAX_CHANS)
        {
        	if(!closed_list[chan1[i]])
        	{
                    UINT slot = SLOT (chan1[i]);
                    UINT pin = PIN (chan1[i]);
                    stiStatus = hcovi->SetCBits (slot, pin, HCOVI_RELAY_OPEN);
                    if(stiStatus == STISTATUS_ERROR)
                    {
                	sts = HCOVI_DRIVER_ERROR_STS;
                	break;
                    }
                }
        }
        else
        {
            sts = HCOVI_INVALID_CHANNEL_STS;
            break;
        }
    }

    return sts;
}

// For action_instrument_fp: read_hcovi_read_fifo_count ... SPR114552_DROTH
int read_hcovi_read_fifo_count_s(const unsigned short *chan, const unsigned short cnt, const FP_read_hcovi_read_fifo_count *fp_read_hcovi_read_fifo_count)
{
    int i, sts;
    unsigned short last_slot = 0;
    StiHcoviBoard *board = NULL;
    const FP_read_hcovi_read_fifo_count& fp_data = *fp_read_hcovi_read_fifo_count;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
        
    unsigned long fifoCount_size = cnt * sizeof(int);
    int *fifoCount = (int*)malloc(fifoCount_size);
    if(fifoCount == NULL)
    {
        perror("malloc");
        exit(1);
    } 

    for (i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        fifoCount[i] = hcovi->GetFIFOCount( slot, pin );
    }
    
    PUSH_START (fifoCount_size);
    PUSH_BLOCK(fifoCount, fifoCount_size);
    PUSH_END ();
    free(fifoCount);

    return EXTM_PASS;
}

/*	Function for set_hcovi_fv - non PC version	*/

int set_hcovi_fv_s(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_fv *fp_set_hcovi_fv)
{
    int i;
    const FP_set_hcovi_fv& fp_data = *fp_set_hcovi_fv;
    int sts = EXTM_FAULT;
    STISTATUS stiStatus;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for (i = 0 ; i < cnt ; i++)
    {
        UINT slot = SLOT (chan[i]);
        UINT pin = PIN (chan[i]);
        HCOVI_RANGES iClampRange = HCOVI_RANGE_1A;
        HCOVI_RANGES iMeasureRange = HCOVI_RANGE_NO_CHANGE;
        HCOVI_RANGES vRange;
        double clamp_imax;
        double clamp_imin;
        if (fp_data.flags & flag_set_hcovi_fv_vmax)
            vRange = hcovi->GetVoltageRange (fp_data.vmax);
        else
        {
            sts = hcovi_get_frange(slot, pin, HCOVI_MODE_VOLTAGE, &vRange);
            if(sts != EXTM_PASS)
                return sts;
        }
        if ((fp_data.flags & flag_set_hcovi_fv_imax) && (fp_data.flags & flag_set_hcovi_fv_imin))
        {
            clamp_imax = fp_data.imax;
            clamp_imin = fp_data.imin;
        }
        else
        {
            sts = hcovi_get_clamps(slot, pin, HCOVI_MODE_VOLTAGE, &clamp_imin, &clamp_imax, &iClampRange);
            if(sts != EXTM_PASS)
                return sts;
        }
        if (fp_data.flags & flag_set_hcovi_fv_meas_imax)
        {
            iMeasureRange = hcovi->GetCurrentRange (slot, pin, fp_data.meas_imax);
            stiStatus = hcovi->SetMeasure (slot, pin, HCOVI_MODE_CURRENT, iMeasureRange);
            if (stiStatus == STISTATUS_ERROR)
                return HCOVI_DRIVER_ERROR_STS;
        }
	
        stiStatus = hcovi->SetVoltage (slot, pin, fp_data.to_fv, clamp_imax, clamp_imin, iMeasureRange, vRange);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }

    return EXTM_PASS;
}

int set_hcovi_fv_m(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_fv fp_set_hcovi_fv[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_hcovi_fv_s(chan, 1, &fp_set_hcovi_fv[i]);
        if(sts != EXTM_PASS)
            break;
    }
    return sts;  
}

/*	Function for set_hcovi_fi - non PC version	*/

int set_hcovi_fi_s(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_fi *fp_set_hcovi_fi)
{
    int i;
    const FP_set_hcovi_fi& fp_data = *fp_set_hcovi_fi;
    STISTATUS stiStatus;
    int sts = EXTM_FAULT;
    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        HCOVI_RANGES iRange,vClampRange;
        double clamp_vmax, clamp_vmin;
        if (fp_data.flags & flag_set_hcovi_fi_imax)
            iRange = hcovi->GetCurrentRange(slot, pin, fp_data.imax);
        else
        {
            sts = hcovi_get_frange(slot, pin, HCOVI_MODE_CURRENT, &iRange);
            if(sts != EXTM_PASS)
                return sts;
        }
        if ((fp_data.flags & flag_set_hcovi_fi_vmax) && (fp_data.flags & flag_set_hcovi_fi_vmin))
        {
            clamp_vmax = fp_data.vmax;
            clamp_vmin = fp_data.vmin;
        }
        else
        {
            sts = hcovi_get_clamps(slot, pin, HCOVI_MODE_CURRENT, &clamp_vmin, &clamp_vmax, &vClampRange);
            if(sts != EXTM_PASS)
                return sts;
        }
        stiStatus = hcovi->SetCurrent (slot, pin, 
                                      fp_data.to_fi,
                                      clamp_vmax, 
                                      clamp_vmin, iRange);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
        if(iRange == HCOVI_RANGE_1A || iRange == HCOVI_RANGE_50MA || iRange == HCOVI_RANGE_5MA)
            hcovi->SetCompensation(slot, pin, 0, 5.0e-6); //gain = 0, time_constant = 5uS;
        else if(iRange == HCOVI_RANGE_500UA || iRange == HCOVI_RANGE_50UA || iRange == HCOVI_RANGE_5UA)
            hcovi->SetCompensation(slot, pin, 0, 50.0e-6); //gain = 0, time_constant = 50uS;
        if (fp_data.flags & flag_set_hcovi_fi_meas_vmax)
        {
             HCOVI_RANGES mVRange = hcovi->GetMeasureVoltageRange(fp_data.meas_vmax);
             stiStatus = hcovi->SetMeasure (slot, pin, HCOVI_MODE_VOLTAGE, mVRange);
             if (stiStatus == STISTATUS_ERROR)
                 return HCOVI_DRIVER_ERROR_STS;
        }
    }

    return EXTM_PASS;
}

/*  Function for set_hcovi_fi - PC version  */

int set_hcovi_fi_m(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_fi fp_set_hcovi_fi[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_hcovi_fi_s(chan, 1, &fp_set_hcovi_fi[i]);
        if(sts != EXTM_PASS)
            break;
    }
    return sts; 
}
/*  Function for set_hcovi_loop_cap - non PC version    */

int set_hcovi_loop_cap_s(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_loop_cap *fp_set_hcovi_loop_cap)
{
    int i;
    const FP_set_hcovi_loop_cap& fp_data = *fp_set_hcovi_loop_cap;
    STISTATUS stiStatus;

    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        stiStatus = hcovi->SetCompensation (slot, pin, fp_data.loop_cap_load);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }

    return EXTM_PASS;
}

/*  Function for set_hcovi_loop_cap - PC version    */

int set_hcovi_loop_cap_m(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_loop_cap fp_set_hcovi_loop_cap[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_hcovi_loop_cap_s(chan, 1, &fp_set_hcovi_loop_cap[i]);
        if(sts != EXTM_PASS)
            break;
    }
    return sts;    
}

/*	Function for set_hcovi_loop - non PC version	*/

int set_hcovi_loop_s(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_loop *fp_set_hcovi_loop)
{
    int i;
    const FP_set_hcovi_loop& fp_data = *fp_set_hcovi_loop;
    STISTATUS stiStatus;

    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        stiStatus = hcovi->SetCompensation (slot, pin, fp_data.loop_gain_to, fp_data.integrator_time_constant_to);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }

	return EXTM_PASS;
}

/*  Function for set_hcovi_loop - PC version    */

int set_hcovi_loop_m(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_loop fp_set_hcovi_loop[])
{
    int sts = EXTM_PASS;

    for(int i = 0; i < cnt; i++, chan++)
    {
        sts = set_hcovi_loop_s(chan, 1, &fp_set_hcovi_loop[i]);
        if(sts != EXTM_PASS)
            break;
    }
    return sts;    
}

/*	Function for set_hcovi_measure - non PC version	*/
/*
int set_hcovi_measure_s(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_measure *fp_set_hcovi_measure)
{
    int i;
    const FP_set_hcovi_measure& fp_data = *fp_set_hcovi_measure;
    STISTATUS stiStatus;

    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;
    for (i = 0 ; i < cnt ; i++, chan++)
    {
        UINT slot = SLOT (*chan);
        UINT pin = PIN (*chan);
        HCOVI_CHANNEL_MODE mode = HCOVI_MODE_VOLTAGE;
        if (fp_data.flags & flag_set_hcovi_measure_i)
            mode = HCOVI_MODE_CURRENT;
        if (fp_data.flags & flag_set_hcovi_measure_diff)
            mode = HCOVI_MODE_DIFFERENTIAL;
        HCOVI_RANGES range = hcovi->GetVoltageRange (fp_data.max);
        stiStatus = hcovi->SetMeasure (slot, pin, mode, range);
        if (stiStatus == STISTATUS_ERROR)
            return HCOVI_DRIVER_ERROR_STS;
    }

	return EXTM_PASS;
}
*/
/*	Function for set_hcovi_parallel - non PC version	*/
extern bool extm_is_pin;
int set_hcovi_parallel_s(const unsigned short *chan, const unsigned short cnt, const FP_set_hcovi_parallel *fp_set_hcovi_parallel)
{
    int i;
    const FP_set_hcovi_parallel& fp_data = *fp_set_hcovi_parallel;
    STISTATUS stiStatus;
    UINT slavePins[8];

    StiHcovi* hcovi = (StiHcovi *) GetIDriverPointer (TH_SLOT_HCOVI);
    if (hcovi == NULL)
        return HCOVI_DRIVER_PTR_ERROR_STS;

    extern unsigned short num_active_sites;	
    if(num_active_sites > 1 && extm_is_pin)
        return HCOVI_INVALID_NUM_SITES_STS;
    if (cnt < 2 || cnt > 8)
        return HCOVI_INVALID_NUMBER_CHANNEL_STS;
    UINT slot = SLOT (*chan);
    for (i = 1 ; i < cnt ; i++)
         if (slot != SLOT (chan[i]))
            return HCOVI_INVALID_PARALLEL_SLOT_STS;
    for (i = 1 ; i < cnt ; i++)
         slavePins[i - 1] = PIN (chan[i]);
    
    BOOL parallel = TRUE;
    if (fp_data.flags & flag_set_hcovi_parallel_independent)
        parallel = FALSE;
    stiStatus = hcovi->SetParallel (slot, PIN(*chan), slavePins, cnt - 1, parallel);
    if (stiStatus == STISTATUS_ERROR)
        return HCOVI_DRIVER_ERROR_STS;
   

    return EXTM_PASS;
}

