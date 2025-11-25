/************************************************************************************************
	extm_status.c	-	Status code to be implemented
	Copyright 2001-2010, LTX Corporation, Westwood, MA

*************************************************************************************************/

#include "qfvi/extm_wrapper_auto.h"
#include "IDriver.h"
//#include <include/tc_sts.h>
#include <extm_qfvi.h>
#include <Qfvi/Qfvi.h>
#include "InitTester.h"
#include <math.h>

/*	add files to be included here if needed	*/


// Needed for proper initialization of CX simulator
extern void         IncrementTMCount (void);
extern CHANNEL_MAP  qfvi_map[QFVI_MAX_CHANS];

boolean Get_ConForceMeasureClamp = false;
boolean Get_Misc                 = false;
boolean Get_Relays               = false;

/*
char *get_mode_string(QFVI_CHANNEL_MODE mode)
{
    if(mode == QFVI_MODE_VOLTAGE)
        return "V";
    else if(mode == QFVI_MODE_CURRENT)
        return "I";
    return "N/A";
}
char *get_range_string(HCOVI_RANGES range)
{
    switch(range)
    {
    case HCOVI_RANGE_8V:
        return "8V";
    case HCOVI_RANGE_4V:
        return "4V";
    case HCOVI_RANGE_2V:
        return "2V";
    case HCOVI_RANGE_1V:
        return "1V";    
    case HCOVI_RANGE_1A:
        return "1A";
    case HCOVI_RANGE_50MA:
        return "50mA";
    case HCOVI_RANGE_5MA:
        return "5mA";
    case HCOVI_RANGE_500UA:
        return "500uA";
    case HCOVI_RANGE_50UA:
        return "50uA";
    case HCOVI_RANGE_5UA:
        return "5uA";
    default:
        return "N/A";
    }
}

char *get_connect_string(HCOVI_CONNECTION_MODE con)
{
    switch(con)
    {
    case HCOVI_LOCAL:
        return "Local";
    case HCOVI_REMOTE:
        return "Remote";
    case HCOVI_VM:
        return "VM";
    case HCOVI_REMOTE_HIZ:
        return "Remote_HiZ";
    case HCOVI_DISCONNECTED:
        return  "Disconnected";
    default:
        return "N/A";
    }
}
*/
void scale_status(char * buff, double value)
{
    if(value == INVALID_FLOAT)
        *buff = '\0';
    else if(fabs(value)<0.001)
        sprintf(buff,"%6.3lfu",value*1000000);
    else if(fabs(value)<1.0)
        sprintf(buff,"%6.3lfm",value*1000);
    else
        sprintf(buff,"%6.3lf",value);
}

/*	Initialize the status page	*/
int init_extm_status()
{
     int sts = EXTM_PASS;
	
     /* Implement the function here */
     // Alexei G.
     // install driver (if in simulator). Needed to make sure
     // user config is loaded before the CX simulator is started
     if (EXTM_SIM == 1)
         IncrementTMCount();

     return sts;
}
/*	Forward switch information for status page	*/

int extm_switches(char *ap)
{
    int sts = EXTM_PASS;
    Get_ConForceMeasureClamp = false;
    Get_Misc                 = false;
    if(strstr(ap, "-send_CFMC"))
       Get_ConForceMeasureClamp = true;
    if(strstr(ap, "-send_misc"))
       Get_Misc = true;
    if(strstr(ap, "-send_relays"))
       Get_Relays = true;
    return sts;
}

/*	Fill status page	*/

int gen_extm_status()
{
    int sts = EXTM_PASS;

    unsigned short  pin, slot, last_slot;
    char buff[20];
    StiQfviBoard *QfviBoard = NULL;
    QfviHardwareStatus *QfviHs = NULL;
    
    StiQfvi* qfvi = (StiQfvi*) GetIDriverPointer (TH_SLOT_QFVI);
    if(!qfvi)
        return EXTM_FAULT;

	sd_printf("<caption>QFVI status page is done in GDT</caption>");

	/*
    if(Get_ConForceMeasureClamp)
    {
        sd_printf("<caption>HCOVI Connection/Force/Measure/Clamps</caption>");
        sd_printf("<chan_header>");
        sd_printf("<th COLSPAN=3 bgcolor=""#33FF33"" align=center>Connection</th>");
        sd_printf("<th COLSPAN=3 bgcolor=""#33FF33"" align=center>Force</th>");
        sd_printf("<th COLSPAN=2 bgcolor=""#33FF33"" align=center>Measure</th>");
        sd_printf("<th COLSPAN=4 bgcolor=""#33FF33"" align=center>Last Measurement</th>");
        sd_printf("<th COLSPAN=3 bgcolor=""#33FF33"" align=center>Clamps</th>");
        sd_printf("</chan_header>");

        sd_printf("<chan_header>");
        sd_printf("<th align=center>DUT</th>");
        sd_printf("<th align=center>AnalogBus</th>");
        sd_printf("<th align=center>Gate</th>");

        //force header
        sd_printf("<th align=center>Mode</th>");
        sd_printf("<th align=center>Value</th>");
        sd_printf("<th align=center>Range</th>");
        //measure header
        sd_printf("<th align=center>Mode</th>");
        sd_printf("<th align=center>Range</th>");
        //last measurement header
        sd_printf("<th align=center>Type</th>");
        sd_printf("<th align=center>Samples</th>");
        sd_printf("<th align=center>Measured</th>");
        sd_printf("<th align=center>Range</th>");
        //clamps header
        sd_printf("<th align=center>ClampMin</th>");
        sd_printf("<th align=center>ClampMax</th>");
        sd_printf("<th align=center>ClampRange</th>");
        sd_printf("<th></th>");
        sd_printf("</chan_header>");
        
        last_slot = 0;
        char lastMeasMode[12];
        char lastMeas[5];
        for(int chan = 1; chan <= HCOVI_MAX_CHANS; chan++)
            if(hcovi_map[chan-1].slot > 0)
            {
                slot = hcovi_map[chan-1].slot;
                pin  = hcovi_map[chan-1].pin;
                if(slot != last_slot)
                {
                    HcoviBoard = hcovi->GetBoard(slot);
                    if(HcoviBoard)
                    {
                        HcoviHs = HcoviBoard->GetHs();   
                        if(!HcoviHs)
                            continue;
                        last_slot = slot;
                    }
                }
                if(HcoviHs)
                {
                    // channel number
                    sd_printf("<chan id=%d>", chan);
                    //connection
                    HcoviChannelState& chanState = HcoviHs->channelStatus[pin-1];
                    sd_printf("<td><center>%s</center></td>", get_connect_string(chanState.connection));
                    sd_printf("<td><center>%s</center></td>",(pin > 2)? "N/A":get_connect_string(chanState.analogConnection));
                    sd_printf("<td><center>%s</center></td>", chanState.gated?"Off":"On");
                    //force 
                    sd_printf("<td><center>%s</center></td>", get_mode_string(chanState.mode));
                    scale_status(buff,chanState.forceDacParallel);
                    sd_printf("<td><center>%s%s</center></td>",buff ,
                              chanState.mode == HCOVI_MODE_VOLTAGE ? "V": 
                              chanState.mode == HCOVI_MODE_CURRENT ? "A": "N/A");
                    sd_printf("<td><center>%s</center></td>", get_range_string(chanState.range));
                    //measure
                    sd_printf("<td><center>%s</center></td>", 
                              chanState.measureMode == HCOVI_MODE_VOLTAGE ? "V": 
                              chanState.measureMode == HCOVI_MODE_CURRENT ? "I": "N/A");
                    sd_printf("<td><center>%s</center></td>", 
                              chanState.measureMode == HCOVI_MODE_VOLTAGE ?get_range_string(chanState.voltageMeasureRange):
                              chanState.measureMode == HCOVI_MODE_CURRENT ?get_range_string(chanState.currentMeasureRange):"N/A");
                    //last measurement
                    strcpy(lastMeasMode,"N/A");
                    strcpy(lastMeas,"N/A");
                    if(chanState.lastMeasureMode == HCOVI_MODE_VOLTAGE)
                    {
                        strcpy(lastMeasMode,"Meas V");
                        strcpy(lastMeas,"V");
                    }
                    else if(chanState.lastMeasureMode == HCOVI_MODE_CURRENT)
                    {
                        strcpy(lastMeasMode,"Meas I");
                        strcpy(lastMeas,"A");
                    }
                    else if(chanState.lastMeasureMode == HCOVI_MODE_DIFFERENTIAL)
                    {
                        strcpy(lastMeasMode,"Meas Diff");
                        strcpy(lastMeas,"V");
                    }
                    else if(chanState.lastMeasureMode == HCOVI_MODE_PARALLEL_CURRENT)
                    {
                        strcpy(lastMeasMode,"Para Meas I");
                        strcpy(lastMeas,"A");
                    }
                    sd_printf("<td><center>%s</center></td>", lastMeasMode);
                    sd_printf("<td><center>%d</center></td>", chanState.averageCount);
                    scale_status(buff,chanState.lastMeasure);
                    sd_printf("<td><center>%s%s</center></td>",buff, lastMeas);
                    sd_printf("<td><center>%s</center></td>", get_range_string(chanState.lastMeasureRange));
                    //clamps
                    scale_status(buff,chanState.clampLoDacParallel);
                    sd_printf("<td><center>%s%s</center></td>",buff,
                              chanState.mode == HCOVI_MODE_VOLTAGE ? "A": 
                              chanState.mode == HCOVI_MODE_CURRENT ? "V":"N/A");
                    scale_status(buff,chanState.clampHiDacParallel);
                    sd_printf("<td><center>%s%s</center></td>",buff,
                              chanState.mode == HCOVI_MODE_VOLTAGE ? "A": 
                              chanState.mode == HCOVI_MODE_CURRENT ? "V": "N/A");
                    sd_printf("<td><center>%s</center></td>", get_range_string(chanState.clampRange));
                    sd_printf("</chan>");
                }
            }
    }
    
    if(Get_Misc)
    {
        sd_printf("<caption>HCOVI Miscellaneous</caption>");
        sd_printf("<chan_header>");
        sd_printf("<th COLSPAN=3 bgcolor=""#33FF33"" align=center>Compensation</th>");
        sd_printf("<th COLSPAN=2 bgcolor=""#33FF33"" align=center>Parallel Status</th>");
        sd_printf("</chan_header>");
        // table header
        sd_printf("<chan_header>");
        sd_printf("<th align=center>CapValue</th>");
        sd_printf("<th align=center>LoopGain</th>");
        sd_printf("<th align=center>IntegratorTime</th>");
        sd_printf("<th align=center>ParallelState</th>");
        sd_printf("<th align=center>SlaveTo</th>");
        sd_printf("</chan_header>");
        char parallel_state[25];
        char slave_to[25];
        last_slot = 0;

        for(int chan = 1; chan <= HCOVI_MAX_CHANS; chan++)
            if(hcovi_map[chan-1].slot > 0)
            {
                slot = hcovi_map[chan-1].slot;
                pin  = hcovi_map[chan-1].pin;
                if(slot != last_slot)
                {
                    HcoviBoard = hcovi->GetBoard(slot);
                    if(HcoviBoard)
                    {
                        HcoviHs = HcoviBoard->GetHs();   
                        if(!HcoviHs)
                            continue;
                        last_slot = slot;
                    }
                }
                if(HcoviHs)
                {
                    // channel number
                    HcoviChannelState& chanState = HcoviHs->channelStatus[pin-1];
                    sd_printf("<chan id=%d>", chan);
                    scale_status(buff,chanState.compensationCap);
                    sd_printf("<td><center>%sF</center></td>", buff);
                    scale_status(buff,chanState.compensationCapGain);
                    sd_printf("<td><center>%s</center></td>", buff);
                    scale_status(buff,chanState.compensationCapTime);
                    sd_printf("<td><center>%ss</center></td>", buff);
                    strcpy(parallel_state,"");
                    strcpy(slave_to,"N/A");
                    if(chanState.parallelState == HCOVI_INDEPENDENT)
                        strcpy(parallel_state,"Independent");
                    else if(chanState.parallelState == HCOVI_MASTER)
                        strcpy(parallel_state,"Master");
                    else if(chanState.parallelState == HCOVI_SLAVE_TO_1)
                    {
                        strcpy(parallel_state,"Slave");
                        strcpy(slave_to,"1");
                    }
                    else if(chanState.parallelState == HCOVI_SLAVE_TO_3)
                    {
                        strcpy(parallel_state,"Slave");
                        strcpy(slave_to,"3");;
                    }
                    else if(chanState.parallelState == HCOVI_SLAVE_TO_5)
                    {
                        strcpy(parallel_state,"Slave");
                        strcpy(slave_to,"5");;
                    }
                    else if(chanState.parallelState == HCOVI_SLAVE_TO_7)
                    {
                        strcpy(parallel_state,"Slave");
                        strcpy(slave_to,"7");;
                    }
                    sd_printf("<td><center>%s</center></td>", parallel_state);
                    sd_printf("<td><center>%s</center></td>", slave_to);
                    sd_printf("</chan>");
                }
            }
    }
    if(Get_Relays)
    {
        sd_printf("<caption>HCOVI Relays</caption>");
        sd_printf("<chan_header>");
        sd_printf("<th COLSPAN=6 bgcolor=""#33FF33"" align=center>Per Board</th>");
        sd_printf("<th COLSPAN=7 bgcolor=""#33FF33"" align=center>Per Channel</th>");
        sd_printf("</chan_header>");
        // table header 
        sd_printf("<chan_header>");
        sd_printf("<th align=center>Abus1</th>");
        sd_printf("<th align=center>Abus2</th>");
        sd_printf("<th align=center>Abus3</th>");
        sd_printf("<th align=center>Abus4</th>");
        
        sd_printf("<th align=center>GS-GND</th>");
        sd_printf("<th align=center>CAL-GND</th>");
        
        sd_printf("<th align=center>Force</th>");
        sd_printf("<th align=center>Sense</th>");
        sd_printf("<th align=center>Cal</th>");
        sd_printf("<th align=center>Diff</th>");
        sd_printf("<th align=center>Cbit</th>");
        sd_printf("<th align=center>ISense</th>");
        sd_printf("<th align=center>Output</th>");
        sd_printf("</chan_header>");
        char parallel_state[25];
        char slave_to[25];
        last_slot = 0;

        for(int chan = 1; chan <= HCOVI_MAX_CHANS; chan++)
            if(hcovi_map[chan-1].slot > 0)
            {
                slot = hcovi_map[chan-1].slot;
                pin  = hcovi_map[chan-1].pin;
                if(slot != last_slot)
                {
                    HcoviBoard = hcovi->GetBoard(slot);
                    if(HcoviBoard)
                    {
                        HcoviHs = HcoviBoard->GetHs();   
                        if(!HcoviHs)
                            continue;
                        last_slot = slot;
                    }
                }
                if(HcoviHs)
                {
                    // channel number
                    HcoviChannelState& chanState = HcoviHs->channelStatus[pin-1];
                    sd_printf("<chan id=%d>", chan);
                    //per board relays - abus relays
                    sd_printf("<td><center>%s</center></td>", HcoviHs->abRelays[HCOVI_RELAY_ABUS1]   == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", HcoviHs->abRelays[HCOVI_RELAY_ABUS2]   == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", HcoviHs->abRelays[HCOVI_RELAY_ABUS3]   == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", HcoviHs->abRelays[HCOVI_RELAY_ABUS4]   == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    //Ground sense relays
                    sd_printf("<td><center>%s</center></td>", HcoviHs->gsRelays[HCOVI_RELAY_GS_GND]  == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", HcoviHs->gsRelays[HCOVI_RELAY_CAL_GND] == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    //per channel relays
                    sd_printf("<td><center>%s</center></td>", chanState.relays[HCOVI_RELAY_FORCE]       == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", chanState.relays[HCOVI_RELAY_SENSE]       == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", chanState.relays[HCOVI_RELAY_CALIBRATION] == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", chanState.relays[HCOVI_RELAY_DIFF]        == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", chanState.relays[HCOVI_RELAY_CBIT]        == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", chanState.relays[HCOVI_RELAY_ISENSE]      == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("<td><center>%s</center></td>", chanState.relays[HCOVI_RELAY_OUTPUT]      == HCOVI_RELAY_CLOSE?"Closed":"Open");
                    sd_printf("</chan>");
                }
            }
    }
	*/
return sts;     
}

