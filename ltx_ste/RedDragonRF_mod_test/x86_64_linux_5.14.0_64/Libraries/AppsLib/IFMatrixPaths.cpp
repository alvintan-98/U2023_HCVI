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

int ReadIFMatrixPaths()
{
	FILE * fnum;
	int i,num, mode;

       char                    tStr[200];
        const	char 		*fname  = {"IFMatrixPath.txt",};

        const	char 		*no_open = "Cannot Open IFMatrixPath File";
    		
	StringS  path = SYS.GetProgramPath();
	path += fname;
    
	if( (fnum = fopen(path,"r")) == NULL)
	{
		//TraceMessage(no_open);
        cout<<no_open;

		return -1;
	}
	else
	{
		fscanf (fnum, "%d", &numIFPaths);
		//if (inPath != NULL)
			//{
			free(brickNum);   // int
			free(inPath);  //int
			free(outPath); //int
			free(boolType);   //boolean
			free(portNum);	  //int 		
			//}

		brickNum = (int *)(malloc (numIFPaths*sizeof(int)));
		inPath = (int *)(malloc (numIFPaths*sizeof(int)));
		outPath = (int *)(malloc (numIFPaths*sizeof(int)));
		boolType =(bool *) (malloc (numIFPaths*sizeof(bool)));
        //boolType =(int *) (malloc (numIFPaths*sizeof(int)));
		portNum = (int *)(malloc (numIFPaths*sizeof(int)));
				
		for ( i = 0 ; i < numIFPaths; i++)
       {
		num = fscanf (fnum, "%i %i %i %i %i", &brickNum[i], &inPath[i], &outPath[i], &boolType[i], &portNum[i]);
       //num = fscanf (fnum, "%i %i %i %s", &brickNum[i], &inPath[i], &outPath[i], &boolType[i]); //, portNum[i]);
       //cout<<brickNum[i]<<" "<<inPath[i]<<" "<<outPath[i]<<" "<<boolType[i]<<" "<<portNum[i]<<endl;
       }																											
		fclose (fnum);																								
	}
	return(0);
}

