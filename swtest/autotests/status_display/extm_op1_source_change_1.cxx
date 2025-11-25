/************************************************************************************/
/* Copyright 2001-2010 LTX Corporation, Westwood, MA USA                            */
/*                                                                                  */
/* extm_extm_op1_status.c                                                           */
/*                                                                                  */
/* This file implements the Status Page functions needed for the EXTM "extm_op1"    */
/*                                                                                  */
/* Revision history:                                                                */
/*                                                                                  */
/* 2001-12-02 Shah Alam Created                                                     */
/************************************************************************************/
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "extm_wrapper_auto.h"
#include "extm_extm_op1_driver.h"

EXTM_OP1_STATUS extm_op1_status[EXTM_OP1_MAX_CHANS];

int extm_switches(char *ap)
    {
    int sts = EXTM_PASS;
    
    return sts;

    }

int init_extm_status()
{
    int i,j;
    int sts = EXTM_PASS;


    for(i=0; i<EXTM_OP1_MAX_CHANS; i++)
    {

        extm_op1_status[i].modulation_flag = 0;
        extm_op1_status[i].modulation = 0;
        extm_op1_status[i].gate                = FALSE;
        extm_op1_status[i].mode                = 0;
        extm_op1_status[i].mode_flag           = 0;
        extm_op1_status[i].force               = 0.0;
        extm_op1_status[i].force_max           = 0.0;
        extm_op1_status[i].connection      = EXTM_OP1_DISCONN_OUTPUT;
        extm_op1_status[i].connection_flag = 0;
        extm_op1_status[i].meas_type = 0;
        extm_op1_status[i].last_average     = 1;
        extm_op1_status[i].last_sample      = 0.0;
        extm_op1_status[i].clamp_max        = 0.0;
        extm_op1_status[i].clamp_min        = 0.0;
    }

    return sts;
}


void scale_status(char * buff, float value)
{
    double ab;
    double ab1 = (double)value;
    ab = fabs(ab1);

    if(fabs(ab1)<0.001)
        sprintf(buff,"%6.3fu",ab1*1000000);
    else if(fabs(ab1)<1.0)
        sprintf(buff,"%6.3fm",ab1*1000);
    else
        sprintf(buff,"%6.3f",ab1);
}

int gen_extm_status()
{
    int i;
    char value[15], max[15], cmax[15],cmin[15];
    char last_type[15],last_meas[15],last_average[15],last_sample[15];
    int sts = EXTM_PASS;
 
    sd_printf("<caption>Table Caption Change</caption>");

    sd_printf("<chan_header>");

    sd_printf("<th COLSPAN=3 bgcolor=""#33FF33"" align=center></th>");
    sd_printf("<th COLSPAN=3 bgcolor=""#33FF33"" align=center>Change</th>");
    sd_printf("<th COLSPAN=4 bgcolor=""#33FF33"" align=center>Change2</th>");
    sd_printf("<th COLSPAN=2 bgcolor=""#33FF33"" align=center>Change3</th>");
    sd_printf("</chan_header>\n");

    sd_printf("<chan_header>\n");
    sd_printf("<th align=center>Test</th>");
    sd_printf("<th align=center>was</th>");
    sd_printf("<th align=center>a</th>");
    sd_printf("<th align=center>success</th>");
    sd_printf("<th align=center>Value</th>");
    sd_printf("<th align=center>Max</th>");
    sd_printf("<th align=center>Type</th>");
    sd_printf("<th align=center>Value</th>");
    sd_printf("<th align=center>Average</th>");
    sd_printf("<th align=center>Sample Period</th>");
    sd_printf("<th align=center>max</th>");
    sd_printf("<th align=center>min</th>");
    sd_printf("</chan_header>");

    for(i=0; i<EXTM_OP1_MAX_CHANS; i++)
    {
        sd_printf("<chan id=%d>",i+1);

        /****** get present*****/
        sd_printf("<td><center>");

	/***now no extm_op1_map, always FALSE */
        sd_printf("N</center></td>");

        /****** Get connection *****/
        sd_printf("<td><center>");
        if (extm_op1_status[i].connection!=EXTM_OP1_DISCONN_OUTPUT)
        {
            if(extm_op1_status[i].connection ==EXTM_OP1_CONN_LOCAL)
                sd_printf("LOCAL");
            else if(extm_op1_status[i].connection==EXTM_OP1_CONN_REMOTE)
                sd_printf("REMOTE");
            else
                sd_printf("VM");
            if(extm_op1_status[i].connection_flag>0)
            {
                sd_printf(":");
                if(extm_op1_status[i].connection_flag&EXTM_OP1_CONN_ANALOG_BUS)
                    sd_printf("<font color=""#FF0000"">ABUS:</font>");
                if(extm_op1_status[i].connection_flag&EXTM_OP1_CONN_HOTSWITCH)
                    sd_printf("<font color=""#FF0000"">HOTSW</font>");
            }
        }
        else if (extm_op1_status[i].modulation==EXTM_OP1_CONN_MODULATION)
        {
            sd_printf("RIPPLE BUS");
            if(extm_op1_status[i].modulation_flag&EXTM_OP1_CONN_INVERT)
                sd_printf(":<font color=""#FF0000"">INVERT</font>");
        }
	else
	{
	    sd_printf("NO");
	}
        sd_printf("</center></td>");

        /****** get gate *****/
        sd_printf("<td><center>");
        if(extm_op1_status[i].gate)
            sd_printf("ON");
        else
            sd_printf("OFF");
        sd_printf("</center></td>");

        /******  get mode *****/
        sd_printf("<td><center>");
        strcpy(value,"");
        strcpy(max,"");
        strcpy(cmax,"");
        strcpy(cmin,"");
        if(extm_op1_status[i].mode)
        {
            scale_status(value,extm_op1_status[i].force);
            scale_status(max,extm_op1_status[i].force_max);
            scale_status(cmax,extm_op1_status[i].clamp_max);
            scale_status(cmin,extm_op1_status[i].clamp_min);
            if(extm_op1_status[i].mode==EXTM_OP1_SETV)
            {
                sd_printf("FV");
                strcat(value,"V");
                strcat(max,"A");
                strcat(cmax,"A");
                strcat(cmin,"A");
            }
            else if(extm_op1_status[i].mode==EXTM_OP1_SETI)
            {
                sd_printf("FI");
                strcat(value,"A");
                strcat(max,"V");
                strcat(cmax,"V");
                strcat(cmin,"V");
            }
            else if(extm_op1_status[i].mode==EXTM_OP1_SETCBITS)
            {
                sd_printf("CBITS");
	    }
            if(extm_op1_status[i].mode_flag & EXTM_OP1_SET_LARGECAP)
                sd_printf("<font color=""#FF0000"">:LARGECAP</font>");
        }
        sd_printf("</center></td>");

        /******get force value *****/
        sd_printf("<td><center>");
        sd_printf("%s",value);
        sd_printf("</center></td>");

        /******get force_max value *****/
        sd_printf("<td><center>");
        sd_printf("%s",max);
        sd_printf("</center></td>");

        /****** get last measurement data *****/
        strcpy(last_type,"");
        strcpy(last_meas,"");
        strcpy(last_average,"");
        strcpy(last_sample,"");
        if(extm_op1_status[i].meas_type)
        {
            scale_status(last_meas,extm_op1_status[i].last_meas);
            scale_status(last_sample,extm_op1_status[i].last_sample);
            strcat(last_sample,"S");
            switch(extm_op1_status[i].meas_type)
            {
              case EXTM_OP1_MEASV:
                strcpy(last_type,"Meas V");
                strcat(last_meas,"V");
                break;
              case EXTM_OP1_MEASV_DIFF:
                strcpy(last_type,"Meas DIFF");
                strcat(last_meas,"V");
                break;
              case EXTM_OP1_MEASI:
                strcpy(last_type,"Meas I");
                strcat(last_meas,"A");
                break;
              default:
                break;
            }
            sprintf(last_average,"%d",extm_op1_status[i].last_average);
        }
        sd_printf("<td><center>%s</center></td>",last_type);
        sd_printf("<td><center>%s</center></td>",last_meas);
        sd_printf("<td><center>%s</center></td>",last_average);
        sd_printf("<td><center>%s</center></td>",last_sample);
        sd_printf("<td><center>%s</center></td>",cmax);
        sd_printf("<td><center>%s</center></td></chan>",cmin);
    }

    return sts;
}


