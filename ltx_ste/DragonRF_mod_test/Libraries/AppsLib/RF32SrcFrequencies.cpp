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
double * srcLimit[2];
int numFreqs;
double * srcFreq;

int ReadSrcFreqFile()
{
	FILE * fnum;
	int i,num, mode;


//const	char 		*fname[1]  = {"source_freqs.txt",};

        const	char 		*fname  = {"source_freqs.txt",};

        const	char 		*no_open = "Cannot Open Source Frequency File";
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
		if (srcFreq != NULL)
			{
			free(srcFreq);
			free(srcLimit[LOWLIM]);	   		
			free(srcLimit[HIGHLIM]);	   		
			}

		srcFreq = (double *)(malloc (numFreqs*sizeof(double)));

		srcLimit[LOWLIM] = (double *)(malloc (numFreqs*sizeof(double)));
		srcLimit[HIGHLIM] = (double *)(malloc (numFreqs*sizeof(double)));
		
		for ( i = 0 ; i < numFreqs; i++)
		{
		num = fscanf (fnum, "%lf %lf %lf", &srcFreq[i], 	&srcLimit[LOWLIM][i], &srcLimit[HIGHLIM][i]);
		}																											
		fclose (fnum);																								
	}
	return(0);
}
