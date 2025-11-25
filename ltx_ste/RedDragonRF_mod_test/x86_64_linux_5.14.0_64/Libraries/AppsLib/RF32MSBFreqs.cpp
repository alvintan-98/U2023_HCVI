#include <UnisonDiag.h>
#include <Unison.h>
#include <UnisonBIFs.h>
#include "IDriver.h"
#include "GpibIDriver.h"
#include "RF32.h"

#include "AwgHsbIDriver.h"
#include "DigHsbIDriver.h"
#include "mathConstants.h"
#include <iostream>
#include <iomanip>
using namespace std;

int ReadMSBFreqFile()
{
	FILE * fnum;
	int i,num, mode;

        const	char 		*fname  = {"msb_freqs.txt",};

        const	char 		*no_open = "Cannot Open MSB Frequency File";
    	 char		buffer[512], buffer1[512];

	
StringS  path = SYS.GetProgramPath();
path += fname;
//path.Print();
	     //strcpy(buffer,GetFilePath(fname[filter], buffer));
                
        //strcpy(buffer1, path);
       // buffer = buffer1 += fname[filter];
    
	if( (fnum = fopen(path,"r")) == NULL)
	{
		//TraceMessage(no_open);
        cout<<no_open;
		return -1;
	}
	else
	{
		fscanf (fnum, "%d", &numFreqs);
		if (msbFreq != NULL)
			{
			free(msbFreq);
			free(msbLimit[LOWLIM]);	   		
			free(msbLimit[HIGHLIM]);	   		
			}

		msbFreq = (double *)(malloc (numFreqs*sizeof(double)));

		msbLimit[LOWLIM] = (double *)(malloc (numFreqs*sizeof(double)));
		msbLimit[HIGHLIM] = (double *)(malloc (numFreqs*sizeof(double)));
		
		for ( i = 0 ; i < numFreqs; i++)
		{
		num = fscanf (fnum, "%lf %lf %lf", &msbFreq[i], 	&msbLimit[LOWLIM][i], &msbLimit[HIGHLIM][i]);
		}																											
		fclose (fnum);																								
	}
	return(0);
}

