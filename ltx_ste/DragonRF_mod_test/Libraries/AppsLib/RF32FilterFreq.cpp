#include <UnisonDiag.h>
#include <Unison.h>
#include <UnisonBIFs.h>
#include "Rf16IDriver.h"
#include "IDriver.h"
#include "GpibIDriver.h"
#include "RF32.h"

#include "AwgHsbIDriver.h"
#include "DigHsbIDriver.h"
#include "mathConstants.h"
#include <iostream>
#include <iomanip>

int readFilterFrequencies(RF32_IF_FILTER filter)
{
	FILE * fnum;
	int i,num;


	const char *fname[9] =	{	"7MHz_freqs.txt",
								"50MHz_freqs.txt",
								"200MHz_freqs.txt",
								"Bypass_freqs.txt",
								"1MHz_BPF_freqs.txt",
								"25MHz_LPF_freqs.txt",
								"50MHz_LPF_freqs.txt", 
								"100MHz_LPF_freqs.txt",
								"200MHz_LPF_freqs.txt"	};

	const char *no_open = "Cannot Open QuadPort Filter Frequency File";
    char buffer[512], buffer1[512];

	StringS cantOpen = "Cannot Open QuadPort Filter Frequency File-> ";
	cantOpen += fname[filter];
	
	StringS  path = SYS.GetProgramPath();
	path += fname[filter];

	//path.Print();
	//strcpy(buffer,GetFilePath(fname[filter], buffer));
                
	//strcpy(buffer1, path);
	// buffer = buffer1 += fname[filter];
    
	if( (fnum = fopen(path,"r")) == NULL)
	{
		//TraceMessage(no_open);
        //cout<<no_open;
        cout<< cantOpen;
		return (-1);
	}
	else
	{
		fscanf (fnum, "%d", &numFreqs);
		if (filterFreq != NULL)
		{
			free(filterFreq);
			free(filterLimit[LOWLIM]);	   		
			free(filterLimit[HIGHLIM]);	   		
		}

		filterFreq = (double *)(malloc (numFreqs*sizeof(double)));

		filterLimit[LOWLIM] = (double *)(malloc (numFreqs*sizeof(double)));
		filterLimit[HIGHLIM] = (double *)(malloc (numFreqs*sizeof(double)));
		
		for ( i = 0 ; i < numFreqs; i++)
		{
			num = fscanf (fnum, "%lf %lf %lf", &filterFreq[i], 	&filterLimit[LOWLIM][i], &filterLimit[HIGHLIM][i]);
		}																											
		fclose (fnum);																								
	}
	return(0);
}

