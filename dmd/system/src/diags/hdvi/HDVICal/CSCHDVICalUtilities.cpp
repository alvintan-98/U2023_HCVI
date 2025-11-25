/***************************************************************************************
 **	 _    _ _______      _______    _____      _ _ _               _   _                
 **	| |  | |  __ \ \    / /_   _|  / ____|    | (_) |             | | (_)               
 **	| |__| | |  | \ \  / /  | |   | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __     
 **	|  __  | |  | |\ \/ /   | |   | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \    
 **	| |  | | |__| | \  /   _| |_  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |   
 **	|_|  |_|_____/   \/   |_____|  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|   
 **                                 
 **                                                                                      
 **	FILE:		CSCHDVICalUtilities.cpp
 **	DESCRIPTION:	Implementation of HDVI Calibration
 **	COPYRIGHTS:	(c)2007 www.salland.com
 **
 ***************************************************************************************/

/* Revision History
 * 
 * May 1st 2007, DJS: Created
 *
 * End revision history */


//////////////////////////////////////////////////////////////////////////////
//
// File: taskXXX.cpp
//
// Copy this file with another name (by replacing XXX with short task name)
// to add a new task to task (.so) library.
// Replace also all "XXX" below in this file.
// Do the same tith taskXXX.h.
// Change sample implenetation of RegisterTask() and RunTask() functions
// according to new task needs.
// Add this file to appropriate task library makefile.
// Do not forget to add AddTask(new taskYouTask); call to OnLoadLibrary()
// function in initYourLibrary.cpp file.
//
//////////////////////////////////////////////////////////////////////////////

#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVICalUtilities.h"
#include "system/include/diags/hdvi/CSCHDVITaskBase.h"

using namespace std;


/**
  *	calculates a MV hex correction value for gain and offset.
  *
  *	\param	dblGain:	Required Gain
  *	\param	dblOffset:	Required offset
  *	\param	eVrange:	Used Vrange
  *
  *	\return	double value
  */
unsigned int CSCHDVICalUtilities::ulCalculateMvCalFactor(double dblGain, double dblOffset, JupiterVRanges eVrange)
{
    signed int dblHexGain;
    signed int dblHexOffset;
    signed int ulHexValueToWrite;
    
	// calculate gain and offset value
	dblHexGain = ((signed int)(dblGain * 32768.0));

        switch(eVrange)
        {
            case VR0:
            case VIR:
                dblHexOffset = (signed int)((dblOffset * 4.0) * 52428.0); // multiplier is set to 4.0
                break;
            case VR1:
                dblHexOffset = (signed int)((dblOffset * 2.0) * 52428.0); // multiplier is set to 2.0
                break;
            case VR2:
            case VR3:
                dblHexOffset = (signed int)(dblOffset * 52428.0); // multiplier is set to 1
                break;
        }
                
        //printf("Offset: 0x%lx",dblHexOffset);
    
    // calculate hex value, gain is high value offset is low value    
	if (dblHexGain > 0xffff)	dblHexGain = 0xffff;
	if (dblHexGain < 0x0000)	dblHexGain = 0x0000;

	if (dblHexOffset > 0x7fff)	dblHexOffset = 0x7fff;
	if (dblHexOffset < -0x7fff)	dblHexOffset = -0x7fff;

    ulHexValueToWrite = dblHexGain << 16;

    ulHexValueToWrite = (ulHexValueToWrite & 0xFFFF0000) | (dblHexOffset & 0xFFFF);
    return(ulHexValueToWrite);
}

/**
  *	calculates a ADC hex correction value for gain and offset.
  *
  *	\param	dblGain:	Required Gain
  *	\param	dblOffset:	Required offset
  *	\param	eVrange:	Used Vrange
  *
  *	\return	unsogned long:  hexacdecimal value
  */
unsigned int CSCHDVICalUtilities::ulCalculateAdcCalFactor(double dblGain, double dblOffset, JupiterVRanges eVrange)
{
    signed int dblHexGain;
    signed int dblHexOffset;
    signed int ulHexValueToWrite;
    
	// calculate gain and offset value
	dblHexGain = ((signed int)(dblGain * 32768.0));

        switch(eVrange)
        {
            case VR0:
                dblHexOffset = (signed int)((dblOffset * 8.0) * 52428.0); // multiplier used
                break;
            case VR1:
            case VIR:
                dblHexOffset = (signed int)((dblOffset * 4.0) * 52428.0); // multiplier used
                break;
            case VR2:
                dblHexOffset = (signed int)((dblOffset * 2.0) * 52428.0); // multiplier used
                break;
            case VR3:
                dblHexOffset = (signed int)(dblOffset * 52428.0); // multiplier used
                break;
        }
    
    // calculate hex value, gain is high value offset is low value    
	if (dblHexGain > 0xffff)	dblHexGain = 0xffff;
	if (dblHexGain < 0x0000)	dblHexGain = 0x0000;

	if (dblHexOffset > 0x7fff)	dblHexOffset = 0x7fff;
	if (dblHexOffset < -0x7fff)	dblHexOffset = -0x7fff;

    ulHexValueToWrite = dblHexGain << 16;

    ulHexValueToWrite = (ulHexValueToWrite & 0xFFFF0000) | (dblHexOffset & 0xFFFF);
    return(ulHexValueToWrite);
}


/**
  *	calculates a MV hex correction value for gain and offset.
  *
  *	\param	dblGain:	Required Gain
  *	\param	dblOffset:	Required offset
  *	\param	eVrange:	Used Vrange
  *
  *	\return	double value
  */
unsigned int CSCHDVICalUtilities::ulCalculateMiCalFactor(double dblGain, double dblOffset, double dblIrange)
{
    signed int dblHexGain;
    signed int dblHexOffset;
    signed int ulHexValueToWrite;

    // calculate gain and offset value
    dblHexGain = ((signed int)(dblGain * 32768.0));

    //if ((eVrange == VR0))
    /*if(dblIrange == 0.2)
        dblHexOffset = (signed int)(((dblOffset/1.024) * 0.25) * 52428.0); // multiplier used
    else
        dblHexOffset = (signed int)(((dblOffset/(dblIrange*2.0)) * 0.25) * 52428.0); // multiplier used*/

    if(dblIrange == 0.256)
        dblHexOffset = (signed int)(((dblOffset/1.024)*16.0) * 52428.0);
    else
        dblHexOffset = (signed int)((dblOffset*8.0*52428.0)/dblIrange);

    // calculate hex value, gain is high value offset is low value    
	if (dblHexGain > 0xffff)	dblHexGain = 0xffff;
	if (dblHexGain < 0x0000)	dblHexGain = 0x0000;

	if (dblHexOffset > 0x7fff)	dblHexOffset = 0x7fff;
	if (dblHexOffset < -0x7fff)	dblHexOffset = -0x7fff;

    ulHexValueToWrite = dblHexGain << 16;
    ulHexValueToWrite = (ulHexValueToWrite & 0xFFFF0000) | (dblHexOffset & 0xFFFF);
    return(ulHexValueToWrite);    
}


/**
  *	calculates a FV hex correction value for gain and offset.  
  *
  *	\param	iChannel:	Channel which is used
  *	\param	dblGain:	Required Gain
  *	\param	dblOffset:	Required offset
  *	\param	eVrange:	Used Vrange.
  *
  *	\return	double value
  */
unsigned int CSCHDVICalUtilities::ulCalculateFvCalFactor(HDVICalDataset *pHDVICalDataset, int iChannel, double dblGain, double dblOffset, JupiterVRanges eVrange)
{
    double dblHexGain;
    double dblHexOffset;
    unsigned int ulHexValueToWrite;
	double dblVFullScale;
	double dblOffsetRange;
	double dblSetGain, dblSetOffset;
	//double dblSetGainGap, dblSetOffsetGap;
    
        
	// first get DAC correction factors for gain and offset.
	switch(eVrange)
	{
		case VR0:
			dblVFullScale = 4.0;
			// Get DAC corrected value	
		        dblSetGain = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_VR0, dblGain);
		        //dblSetGainGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_VR0_GAP, dblGain);
		        dblSetOffset  = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_VR0, dblOffset);
		        //dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_VR0_GAP, dblOffset);                        
			break;
		case VR1:
			dblVFullScale = 8.0;
			// Get DAC corrected value
		        dblSetGain = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_VR1, dblGain);
		        //dblSetGainGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_VR1_GAP, dblGain);
		        dblSetOffset  = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_VR1, dblOffset);
		        //dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_VR1_GAP, dblOffset);                        
			break;
		case VR2:
			dblVFullScale = 16.0;
			// Get DAC corrected value
		        dblSetGain = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_VR2, dblGain);
		        //dblSetGainGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_VR2_GAP, dblGain);
		        dblSetOffset  = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_VR2, dblOffset);
		        //dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_VR2_GAP, dblOffset);                        
			break;
		case VR3:
			dblVFullScale = 32.0;
			// Get DAC corrected value
		        dblSetGain = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_VR3, dblGain);
		        //dblSetGainGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_VR3_GAP, dblGain);
		        dblSetOffset  = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_VR3, dblOffset);
		        //dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_VR3_GAP, dblOffset);                        
			break;
		case VIR:
			dblVFullScale = 2.0;
			// Get DAC corrected value
		        dblSetGain = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_I, dblGain);
		        //dblSetGainGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_I_GAP, dblGain);
		        dblSetOffset  = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_I, dblOffset);
		        //dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_I_GAP, dblOffset);
			break;
	}
		
	// now calculate gain and offset value
        dblOffsetRange = dblVFullScale * 0.054;
    
	// debug purposes
        //printf("gain %g corrected to %g\r\n",dblGain,dblSetGain);
        //printf("offset %g corrected to %g\r\n",dblOffset,dblSetOffset);

        // verify offset limits and calculate hex value
        if (dblSetOffset > dblOffsetRange ) 
                    dblSetOffset = dblOffsetRange;    
        if (dblSetOffset < -dblOffsetRange ) 
                    dblSetOffset = -dblOffsetRange;

        dblHexOffset = (((dblSetOffset + dblOffsetRange) / (dblOffsetRange * 2)) * 65535.0)-1;

    	if (dblHexOffset <0.0)
		dblHexOffset  = dblHexOffset - 0.50;
	else
		dblHexOffset  = dblHexOffset + 0.50;
		
        // verify gain limits and calculate hex value
        if (dblSetGain > 1.125 ) 
                    dblSetGain = 1.125;
        if (dblSetGain < 0.875 ) 
                    dblSetGain = 0.875;
        	
        // within reach, calculate which value is needed.
        dblHexGain = (((dblSetGain - 0.875) / (1.125 - 0.875)) * 65535.0)-1;

        if (dblHexGain <0.0)
                    dblHexGain  = dblHexGain  -0.50;
        else
                    dblHexGain  = dblHexGain  +0.50;

        ulHexValueToWrite = (int)(dblHexGain);
        ulHexValueToWrite = ((ulHexValueToWrite & 0xFFFF) << 16);

        ulHexValueToWrite = ulHexValueToWrite + (int)(dblHexOffset);    

        return(ulHexValueToWrite);
}



/**
  *	calculates a Fi hex correction value for gain and offset.  
  *
  *	\param	iChannel:	Channel which is used
  *	\param	dblGain:	Required Gain
  *	\param	dblOffset:	Required offset
  *	\param	eVrange:	Used Vrange.
  *
  *	\return	double value
  */
unsigned int CSCHDVICalUtilities::ulCalculateFiCalFactor(HDVICalDataset *pHDVICalDataset, int iChannel, double dblGain, double dblOffset, double dblIrange)
{
    double dblHexGain;
    double dblHexOffset;
    double dblNormalizedOffset;
    unsigned int ulHexValueToWrite;
	double dblVFullScale;
	double dblOffsetRange;
	double dblSetGain, dblSetOffset;
	//double dblSetGainGap, dblSetOffsetGap;
    
        // first normalize gain and offset regarding the default gain and offset settings
        if(dblIrange == 0.256)
            dblNormalizedOffset = dblOffset / 0.512;
        else
            dblNormalizedOffset = dblOffset / dblIrange;
	
        // now get DAC correction factors for gain and offset.
        dblVFullScale = 2.0;    // -1..+1V
        // Get DAC correted value	
        dblSetGain = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_I, dblGain);
        //dblSetGainGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_GAIN_I_GAP, dblGain);
        dblSetOffset  = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_I, dblNormalizedOffset);
        //dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, iChannel, HDVI_DAC_CAL_OFFSET_I_GAP, dblNormalizedOffset);
		
	// now calculate gain and offset value
        
        dblOffsetRange = dblVFullScale * 0.054;
    
	// Debug purposes 
        //printf("dblGain: %g Corrected to %g\r\n",dblGain, dblSetGain);
        //printf("dblOffset: %g Normalized to %g (range %g) Corrected to %g\r\n",dblOffset, dblNormalizedOffset, dblIrange, dblSetOffset);
        
    // verify offset limits and calculate hex value
    if (dblSetOffset > dblOffsetRange ) 
		dblSetOffset = dblOffsetRange;    
    if (dblSetOffset < -dblOffsetRange ) 
		dblSetOffset = -dblOffsetRange;
        
    dblHexOffset = (((dblSetOffset + dblOffsetRange) / (dblOffsetRange * 2)) * 65535.0)-1;
        
    	if (dblHexOffset <0.0)
		dblHexOffset  = dblHexOffset - 0.50;
	else
		dblHexOffset  = dblHexOffset + 0.50;           
    
    // verify gain limits and calculate hex value
    if (dblSetGain > 1.125 ) 
		dblSetGain = 1.125;
    if (dblSetGain < 0.875 ) 
		dblSetGain = 0.875;
        	
    // within reach, calculate which value is needed.
    dblHexGain = (((dblSetGain - 0.875) / (1.125 - 0.875)) * 65535.0)-1;
	
    if (dblHexGain <0.0)
		dblHexGain  = dblHexGain  -0.50;
    else
		dblHexGain  = dblHexGain  +0.50;
    
    ulHexValueToWrite = (int)(dblHexGain);
    ulHexValueToWrite = ((ulHexValueToWrite & 0xFFFF) << 16);
        
    ulHexValueToWrite = ulHexValueToWrite + (int)(dblHexOffset);    
    
    return(ulHexValueToWrite);
}


/* *************************************
 * DAC segment selection functionality *
 ***************************************/

/**
  *	This function gives a corrected value based on the given uncorrected value
  *	The correction is done for the 4 segment dac.
  *
  *	\param  HDVICalDataset *pHDVICalDataset pointer to the calibration dataset.  
  *	\param  int Channel
  *	\param  HDVICalDataset *pHDVICalDataset pointer to the calibration dataset.
  *	\param  HDVIDACCALTYPE FactorType
  *	\param  double uncorrect_value
  *  
  *	\return	double 
  */
double CSCHDVICalUtilities::get_corrected_dac_value(HDVICalDataset *pHDVICalDataset, int Channel, HDVIDACCALTYPE FactorType, double uncorrected_value)
{
	// determine which section must be used.
	int MinUsableSegment = 0, MaxUsableSegment = 3, hex_max, hex_min;
	double gap_lo, gap_hi, gap_error, corrected_value;

	hex_max = 0xC000;	
        
	// find max possible segment which is usable
        if (uncorrected_value <= dac_convert_hex_to_value(pHDVICalDataset, Channel,0xbfff,FactorType))
        {
            MaxUsableSegment = 2;
            hex_max = 0x8000;
        }
        if (uncorrected_value <= dac_convert_hex_to_value(pHDVICalDataset, Channel,0x7fff,FactorType))
        {
            MaxUsableSegment = 1;
            hex_max = 0x4000;
        }
        if (uncorrected_value <= dac_convert_hex_to_value(pHDVICalDataset, Channel,0x3fff,FactorType))
        {
            MaxUsableSegment = 0;
            hex_max = 0x0000;
        }

        hex_min= 0x3FFF;

	// find minimum possible segment which is usable
        if (uncorrected_value >= dac_convert_hex_to_value(pHDVICalDataset, Channel,0x4000,FactorType))
	{
            MinUsableSegment = 1;
            hex_min = 0x7FFF;
	}
	if (uncorrected_value >= dac_convert_hex_to_value(pHDVICalDataset, Channel,0x8000,FactorType))
	{
            MinUsableSegment = 2;
            hex_min = 0xBFFF;
	}
	if (uncorrected_value >= dac_convert_hex_to_value(pHDVICalDataset, Channel,0xc000,FactorType))
	{
            MinUsableSegment = 3;
            hex_min = 0xFFFF;
	}


        // debug purpose printf("Max segment = %d Min Segment = %d\r\n",MaxUsableSegment,MinUsableSegment);
        
        if(MinUsableSegment >= MaxUsableSegment)
	{
      // value between a fixed segment or an overlap section. Calculate the correction with the given segment
	  corrected_value=dac_convert_value_to_cal(pHDVICalDataset, Channel,uncorrected_value,FactorType,MaxUsableSegment);
      //corrected_value = (uncorrected_value - o_dac_offset_segment(MinUsableSegment)) / o_dac_gain_segment(MinUsableSegment) ' this is the corrected offset
      //hex_val = ((corrected_value + offset_range) / (offset_range * 2)) * 65535#
	  gap_error = 0.0;
          // debug purpose printf("Use segment = %d: %g -> %g\r\n",MaxUsableSegment,uncorrected_value,corrected_value);

	}
	else
	{
		// we do have a gap. determine which value is the nearest one
		//PrintError("Dac Gap between %d and %d",MinUsableSegment,MaxUsableSegment);
		gap_lo = dac_convert_hex_to_value(pHDVICalDataset, Channel,hex_min,FactorType);
		gap_hi = dac_convert_hex_to_value(pHDVICalDataset, Channel,hex_max,FactorType);

		if(fabs(gap_lo-uncorrected_value) < fabs(gap_hi-uncorrected_value))
		{
			// gap_lo is nearer -> use it
			corrected_value=dac_convert_value_to_cal(pHDVICalDataset, Channel,gap_lo,FactorType,MinUsableSegment);
			gap_error = uncorrected_value - gap_lo;	// negative gap value
		}
		else
		{
			// gap_hi is nearer -> use it
			corrected_value=dac_convert_value_to_cal(pHDVICalDataset, Channel,gap_hi,FactorType,MaxUsableSegment);
			gap_error = gap_hi - uncorrected_value;	// positive gap_value
		}
	}


	if(FactorType >= HDVI_DAC_CAL_GAIN_VR0_GAP)	// caller wants gap value
		return gap_error;
	else	// caller wants corrected value.
		return corrected_value;
}


/**
  *	calculate dac value based on given hex value
  *
  *	\param  HDVICalDataset *pHDVICalDataset pointer to the calibration dataset.  
  *	\param  int Channel
  *	\param  int hex_value
  *	\param  HDVIDACCALTYPE FactorType
  *  
  *	\return	double value
  */
double CSCHDVICalUtilities::dac_convert_hex_to_value(HDVICalDataset *pHDVICalDataset, int Channel,int hex_value, HDVIDACCALTYPE FactorType)
{
	signed int section_to_use;
	//long calculated_value;
	double gain = 1.0, offset = 0.0, range = 0.0, middle = 0.0;
	double raw_value = 0.0, corrected_value = 0.0;

	// determine which section is used.
	if(hex_value <= 0x3fff)	section_to_use = 0;
	if((hex_value <= 0x7fff)&&(hex_value > 0x3fff)) section_to_use = 1;
	if((hex_value <= 0xBfff)&&(hex_value > 0x7fff)) section_to_use = 2;
	if(hex_value > 0xBfff) section_to_use = 3;

	// calculate dac value based on given gain and offset 
	switch(FactorType)
	{
		case HDVI_DAC_CAL_GAIN_VR0:
		case HDVI_DAC_CAL_GAIN_VR1:
		case HDVI_DAC_CAL_GAIN_VR2:
		case HDVI_DAC_CAL_GAIN_VR3:
		case HDVI_DAC_CAL_GAIN_I:
		case HDVI_DAC_CAL_GAIN_VR0_GAP:
		case HDVI_DAC_CAL_GAIN_VR1_GAP:
		case HDVI_DAC_CAL_GAIN_VR2_GAP:
		case HDVI_DAC_CAL_GAIN_VR3_GAP:
		case HDVI_DAC_CAL_GAIN_I_GAP:
			//range = 0.125;
			range = 0.250;
			//multiply_factor = 1.0;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_GAIN_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_GAIN_S1_VR1_O + section_to_use), offset);			
			middle = 1.0;
			break;
		case HDVI_DAC_CAL_OFFSET_VR0:
		case HDVI_DAC_CAL_OFFSET_VR0_GAP:
			range = 4.0 * 0.054;	// -0.5 to + 3.5 V
			//multiply_factor = 0.5;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			offset = offset * 0.5;			
			middle = 0.0;
			break;
		case HDVI_DAC_CAL_OFFSET_VR1:
		case HDVI_DAC_CAL_OFFSET_VR1_GAP:
			range = 8.0 * 0.054;	// -1.0 to + 7.0 V
			//multiply_factor = 1.0;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			middle = 0.0;
			break;
		case HDVI_DAC_CAL_OFFSET_VR2:
		case HDVI_DAC_CAL_OFFSET_VR2_GAP:
			range = 16.0 * 0.054;	// -2.0 to + 14.0 V
			//multiply_factor = 2.0;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			offset = offset * 2.0;
			middle = 0.0;
			break;
		case HDVI_DAC_CAL_OFFSET_VR3:
		case HDVI_DAC_CAL_OFFSET_VR3_GAP:
			range = 32.0 * 0.054;	// -2.0 to + 14.0 V
			//multiply_factor = 2.0;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			offset = offset * 4.0;
			middle = 0.0;
			break;
		case HDVI_DAC_CAL_OFFSET_I:
		case HDVI_DAC_CAL_OFFSET_I_GAP:
			range = 2.0 * 0.054;	// -1.0 to + 1.0 V
			//multiply_factor = 0.25;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			offset = offset * 0.25;
			middle = 0.0;
			break;
	}

	if(gain==0.0) gain = 1.0;

	raw_value = ((2 * range * hex_value) / 65536.0) - range; // goes from - range to+ range.
	raw_value = ((range * hex_value) / 65536.0) - (range/2.0); // goes from - range to+ range.

	corrected_value = ((raw_value) * gain) + middle + offset;

	return corrected_value;
}

/**
  *	This function calculates a dac value based on the fiven gain and offset and the used section.
  *	The correction is done for the 4 segment dac.
  *
  *	\param  HDVICalDataset *pHDVICalDataset pointer to the calibration dataset.  
  *	\param  int Channel  
  *	\param  double uncorrect_value
  *	\param  HDVIDACCALTYPE FactorType
  *	\param  int section_to_use
  *  
  *	\return	double 
  */
double CSCHDVICalUtilities::dac_convert_value_to_cal(HDVICalDataset *pHDVICalDataset, int Channel, double uncorrected_value, HDVIDACCALTYPE FactorType, int section_to_use)
{
	double gain = 1.0, offset = 0.0, /*range = 0.0,*/ middle = 0.0;
	double corrected_value = 0.0;

	// calculate dac value based on given gain and offset 
	switch(FactorType)
	{
		case HDVI_DAC_CAL_GAIN_VR0:
		case HDVI_DAC_CAL_GAIN_VR1:
		case HDVI_DAC_CAL_GAIN_VR2:
		case HDVI_DAC_CAL_GAIN_VR3:
		case HDVI_DAC_CAL_GAIN_I:
		case HDVI_DAC_CAL_GAIN_VR0_GAP:
		case HDVI_DAC_CAL_GAIN_VR1_GAP:
		case HDVI_DAC_CAL_GAIN_VR2_GAP:
		case HDVI_DAC_CAL_GAIN_VR3_GAP:
		case HDVI_DAC_CAL_GAIN_I_GAP:
			//range = 0.125;
			//multiply_factor = 1.0;
                        
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_GAIN_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_GAIN_S1_VR1_O + section_to_use), offset);
			//gain = cal_factors[Channel][TL_HDPMU_CAL_FACTOR_GAIN_DAC_S1_VR1_G + section_to_use];
			//offset = cal_factors[Channel][TL_HDPMU_CAL_FACTOR_GAIN_DAC_S1_VR1_O + section_to_use];
			middle = 1.0;
			break;
		case HDVI_DAC_CAL_OFFSET_VR0:
		case HDVI_DAC_CAL_OFFSET_VR0_GAP:

			//range = 4.0 * 0.054;	// -0.5 to + 3.5 V
			//multiply_factor = 0.5;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			offset = offset * 0.5;
			middle = 0.0;
			break;
		case HDVI_DAC_CAL_OFFSET_VR1:
		case HDVI_DAC_CAL_OFFSET_VR1_GAP:

			//range = 8.0 * 0.054;	// -1.0 to + 7.0 V
			//multiply_factor = 1.0;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);			
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			middle = 0.0;
			break;
		case HDVI_DAC_CAL_OFFSET_VR2:
		case HDVI_DAC_CAL_OFFSET_VR2_GAP:
			//range = 16.0 * 0.054;	// -2.0 to + 14.0 V
			//multiply_factor = 2.0;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			offset = offset * 2.0;
			middle = 0.0;
			break;
		case HDVI_DAC_CAL_OFFSET_VR3:
		case HDVI_DAC_CAL_OFFSET_VR3_GAP:
			//range = 32.0 * 0.054;	// -2.0 to + 14.0 V
			//multiply_factor = 2.0;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			offset = offset * 4.0;
			middle = 0.0;
			break;
		case HDVI_DAC_CAL_OFFSET_I:
		case HDVI_DAC_CAL_OFFSET_I_GAP:
			//range = 2.0 * 0.054;	// -1.0 to + 1.0 V
			//multiply_factor = 0.25;
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_G + section_to_use), gain);
			pHDVICalDataset->GetCalValue(Channel, (HDVICalFactors)(HDVI_CF_RTDAC_OFFSET_S1_VR1_O + section_to_use), offset);
			offset = offset * 0.25;			
			middle = 0.0;
			break;
	}

	if(gain)
		corrected_value = middle + ((uncorrected_value - middle - offset) / gain);
	else
		corrected_value = middle + ((uncorrected_value - middle - offset) / 1.0);

	return corrected_value;
}


/**
  *	This function gives a corrected value based on the given uncorrected value
  *	The correction is done for the 4 segment dac.
  *
  *	\param  int Channel
  *	\param  HDVICalDataset *pHDVICalDataset pointer to the calibration dataset.
  *	\param  HDVIDACCALTYPE FactorType
  *	\param  double uncorrect_value
  *  
  *	\return	double 
  */
double CSCHDVICalUtilities::GetDacCalFactor(HDVICalDataset *pHDVICalDataset, int iChannel, HDVIDACCALTYPE FactorType, double uncorrect_value)
{
	static double ReturnValue;

        if(pHDVICalDataset==0)
        {            
            return 0.0;
        }
        
	if((iChannel>=0)&&(iChannel<=HDVI_NUM_CHANNELS)&&(FactorType>=0)&&(FactorType<=HDVI_DAC_CAL_OFFSET_I_GAP))
	{
		ReturnValue= get_corrected_dac_value(pHDVICalDataset, iChannel,FactorType,uncorrect_value);
		return ReturnValue;	
	} 
	else
                return 0.0;	// invalid factor or channel		
}

/**
  *	This function gives a corrected offset value based on the given uncorrected value
  *	The correction is done for the 4 segment dac.
  *
  *	\param  int Channel  
  *	\param  double dblOffsetDacValue Uncorrected value
  *	\param  JupiterVRanges eVrange Used Voltage range
  *  
  *	\return	unsigned int corrected value.
  */
unsigned int CSCHDVICalUtilities::ulGetDacOffsetRegValue4Segment(HDVICalDataset *pHDVICalDataset, int Channel, double dblUncorrectedValue, JupiterVRanges eVrange)
{
	double dblOffsetRange;
	double dblFullScale;
	double dblCorrectedValue;
	//double dblSetOffsetGap;
	double dblHexCorrectionFactor;
	
	switch(eVrange)
	{
		case VR0:
			dblFullScale = 4.0;
			dblOffsetRange = dblFullScale * 0.054;
			dblCorrectedValue = GetDacCalFactor(pHDVICalDataset, Channel,HDVI_DAC_CAL_OFFSET_VR0, dblUncorrectedValue);
			//dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_VR0_GAP, dblUncorrectedValue);
			break;
		case VR1:
			dblFullScale = 8.0;
			dblOffsetRange = dblFullScale * 0.054;
			dblCorrectedValue = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_VR1, dblUncorrectedValue);
			//dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_VR1_GAP, dblUncorrectedValue);
			break;
		case VR2:
			dblFullScale = 16.0;
			dblOffsetRange = dblFullScale * 0.054;
			dblCorrectedValue = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_VR2, dblUncorrectedValue);
			//dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_VR2_GAP, dblUncorrectedValue);
			break;
		case VR3:
			dblFullScale = 32.0;
			dblOffsetRange = dblFullScale * 0.054;
			dblCorrectedValue = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_VR3, dblUncorrectedValue);
			//dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_VR3_GAP, dblUncorrectedValue);
			break;
		case VIR:
			dblFullScale = 2.0;
			dblOffsetRange = dblFullScale * 0.054;
			dblCorrectedValue = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_I, dblUncorrectedValue);
			//dblSetOffsetGap = GetDacCalFactor(pHDVICalDataset, Channel, HDVI_DAC_CAL_OFFSET_I_GAP, dblUncorrectedValue);
			break;
	}

	// set offset correction to the hex value we need.
	dblHexCorrectionFactor = (((dblCorrectedValue + dblOffsetRange)/(dblOffsetRange * 2.0)) * 65536.0) - 1;
	
	if(dblHexCorrectionFactor<0.0)
	{
		return 0xFFFF;
	}
	if(dblHexCorrectionFactor>65535.0)
	{
		return 0x0000;
	}
	
	if(dblHexCorrectionFactor < 0.0)
	{
		return (int)(dblHexCorrectionFactor + 0.50);
	}
	else
	{
		return (int)(dblHexCorrectionFactor - 0.50);
	}
}

/**
  *	This function gives a hexadecimal value based on the given gain and offset values of the pas
  *  
  *	\param  dblGain
  *	\param  dblOffset
  *	\param  iPasRange
  *  
  *	\return	unsigned int corrected value.
  */
unsigned int CSCHDVICalUtilities::ulCalculateJupiterPasCalFactor(double dblGain, double dblSetOffset, double gainLSB, double offsetLSB)
{
    unsigned int ulHexCalFactor = 0;
    double dblHexOffset;
    unsigned int hexGain;
    double dblOffsetRange = (65535 * offsetLSB)/2;
    
    hexGain = (unsigned int)((fabs(1 - dblGain) / gainLSB)+0.5);
    if (hexGain > 0x7F) hexGain=0x7F;
    else hexGain &= 0x7F;
    
    if(dblGain > 1)
        hexGain |= 0x80;

    ulHexCalFactor = hexGain << 16;            
    
    if (dblSetOffset > dblOffsetRange ) 
                dblSetOffset = dblOffsetRange;    
    if (dblSetOffset < -dblOffsetRange ) 
                dblSetOffset = -dblOffsetRange;

    dblHexOffset = (((dblSetOffset + dblOffsetRange)) / offsetLSB) + 0.5;
         
    ulHexCalFactor = ulHexCalFactor | ((int)(dblHexOffset)&0xFFFF);
    return ulHexCalFactor;
}

