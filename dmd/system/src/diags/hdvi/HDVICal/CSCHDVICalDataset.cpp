/***************************************************************************************
 **	 _    _ _______      _______    _____      _ _ _               _   _                
 **	| |  | |  __ \ \    / /_   _|  / ____|    | (_) |             | | (_)               
 **	| |__| | |  | \ \  / /  | |   | |     __ _| |_| |__  _ __ __ _| |_ _  ___  _ __     
 **	|  __  | |  | |\ \/ /   | |   | |    / _` | | | '_ \| '__/ _` | __| |/ _ \| '_ \    
 **	| |  | | |__| | \  /   _| |_  | |___| (_| | | | |_) | | | (_| | |_| | (_) | | | |   
 **	|_|  |_|_____/   \/   |_____|  \_____\__,_|_|_|_.__/|_|  \__,_|\__|_|\___/|_| |_|   
 **                                 
 **                                                                                      
 **	FILE:		CSHDVICalDataset.cpp                                                   
 **	DESCRIPTION:	Implementation of HDVI Calibration Dataset
 **	COPYRIGHTS:	(c)2007 www.salland.com                                               
 **
 ***************************************************************************************/

/* Revision History
 * 
 * May 1st 2007, DJS: Created
 *
 * End revision history */



#ifdef WIN32
#include <windows.h>
#define  strcasecmp  stricmp
#else
#include <unistd.h>
#endif

#include <string>
#include "CSCHDVICalDataset.h"
#include "system/include/diags/hdvi/CSCHDVITaskBase.h"

using namespace std;

/******************
 * HDVICalDataset *
 ******************/

/**
  *	load caldata from disk into memory
  */
bool HDVICalDataset::LoadData(char * FileName)
{
	
	FILE *calfile;
	int start_factor,end_factor,current_factor, current_channel;
	char chLine[0x1000],chTempString[0x20];
	int iLineIndex;
	bool bReadSucceeded=true;
	unsigned int uiLinePointer,t;
	calfile = fopen(FileName,"r+t");
	
	if(!calfile)
	{
		bReadSucceeded=false;
		return bReadSucceeded;	// error!
	}
	// else
	
	start_factor = HDVI_CF_ADC_G;	// first calfactor
	end_factor = HDVI_MAX_CALFACTORS-1;	// last calfactor

	current_channel=0;
	iLineIndex=0;

	// read until end of file
	//while( !feof( calfile ) ) {
        // NC. BUG FIX : temp (or permanent?) bug fix. code was loading data from line 74 (which should not exist) 
        // to channel 72 (which does not exist) and write it out of bounds of cal_factors[72]
        while( !feof( calfile ) && iLineIndex < 74 && current_channel < HDVI_NUM_CHANNELS) { 
		// read line -> contains all factors of one channel.
		fscanf(calfile,"%4095s",chLine); 

		if(iLineIndex>0) // handle form 2nd line
		{
			// here we want to determine all separate factors
			uiLinePointer=0;
			for(current_factor = start_factor;current_factor <= end_factor;current_factor++)
			{
				t=0;
				while((chLine[uiLinePointer]!=',')&&(chLine[uiLinePointer]!='\r')&&(chLine[uiLinePointer]!='\n')&&(uiLinePointer < strlen(chLine)))
				{
					chTempString[t] = chLine[uiLinePointer];
					uiLinePointer++;
					t++;
				}
				if(uiLinePointer<strlen(chLine))
				{
					chTempString[t] = '\0';
					cal_factors[current_channel][current_factor] = atof(chTempString);
					if(chLine[uiLinePointer]==',')
						uiLinePointer++;	// skip ','
				}
				else
					break;	// we reached the end of this line, no more factors available.
			}
			// grab the last two numbers, they are timestamps in stead of float numbers.
			for(current_factor = 0 ;current_factor < HDVI_MAX_ADDITIONALDATA;current_factor++)
			{
				t=0;
				while((chLine[uiLinePointer]!=',')&&(chLine[uiLinePointer]!='\r')&&(chLine[uiLinePointer]!='\n')&&(uiLinePointer < strlen(chLine)))
				{
					chTempString[t] = chLine[uiLinePointer];
					uiLinePointer++;
					t++;
				}
				if(uiLinePointer<strlen(chLine))
				{
					chTempString[t] = '\0';
					additional_caldata[current_channel][current_factor] = atol(chTempString);
					if(chLine[uiLinePointer]==',')
						uiLinePointer++;	// skip ','
				}
				else
					break;	// we reached the end of this line, no more factors available.
			}
			current_channel++;
		}
		iLineIndex++;
	}

	fclose(calfile);	
	return bReadSucceeded;
}


bool HDVICalDataset::SaveData(char * FileName)
{
	// save the collected data in to the calfactorfile.
	FILE *calfile;	
	int t,t2,start_factor,end_factor;
	bool bWriteError=false;
	

	calfile = fopen(FileName,"w+t");

	if(!calfile) // check if opened
	{
		bWriteError = true;
		return bWriteError;	// error!
	}
	// else
	
	start_factor = HDVI_CF_ADC_G;	// first calfactor
	end_factor = HDVI_MAX_CALFACTORS-1;	// last calfactor

	// first write header with numbering.
	for(t=start_factor;t<=end_factor;t++)
	{		
		fprintf(calfile,"F%d,",t);		
	}

	fprintf(calfile,"CALTIME,CALIBRATORTIME,\r\n");

	// write calfactors.
	for(t=0;t<HDVI_NUM_CHANNELS;t++)
	{
		// write of calibration correction data
		for(t2=start_factor;t2<=end_factor;t2++)
			fprintf(calfile,"%g,",cal_factors[t][t2]);

		// write additional calibration data
		for(t2=0;t2<HDVI_MAX_ADDITIONALDATA;t2++)
			fprintf(calfile,"%d,",additional_caldata[t][t2]);		
			
		// write eol
		fprintf(calfile,"\r\n");		
	}

	fclose(calfile); 
	return bWriteError;
}


bool HDVICalDataset::GetCalValue(int iChannel, HDVICalFactors eCalFactorType, double &dValue)
{   
    static double sdblGetValue;
	if((iChannel >= 0)&&(iChannel < HDVI_NUM_CHANNELS))
	{            
		// check factor type
		if((eCalFactorType>=0)&&(eCalFactorType<HDVI_MAX_CALFACTORS))
		{
                        sdblGetValue = cal_factors[iChannel][eCalFactorType];
			dValue = sdblGetValue;
                        // Debug purpose  printf("Getcalvalue ch %d type %d to %g\r\n",iChannel,eCalFactorType, cal_factors[iChannel][eCalFactorType]);
			return false;
		}
	}
	return true;	
}

bool HDVICalDataset::SetCalValue(int iChannel, HDVICalFactors eCalFactorType,  double dValue)
{   
	if((iChannel >= 0)&&(iChannel < HDVI_NUM_CHANNELS))
	{
		// check factor type
		if((eCalFactorType>=0)&&(eCalFactorType<HDVI_MAX_CALFACTORS))
		{
			cal_factors[iChannel][eCalFactorType]=dValue;
                        // Debug purpose printf("Setcalvalue to %g\r\n", dValue);
			return false;
		}
	}
	return true;
}

bool HDVICalDataset::SetAdditionalCalData(int iChannel, int eCalFactorType,signed int dValue)
{
	if((iChannel >= 0)&&(iChannel < HDVI_NUM_CHANNELS))
	{
		// check factor type
		if((eCalFactorType>=0)&&(eCalFactorType<HDVI_MAX_ADDITIONALDATA))
		{
			additional_caldata[iChannel][eCalFactorType]=dValue;
			return false;
		}
	}
	return true;
}

