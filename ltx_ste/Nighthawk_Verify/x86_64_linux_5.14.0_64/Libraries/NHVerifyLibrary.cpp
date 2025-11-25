#include "NHVerifyLibrary.h"


namespace UTL
{
RF_DEBUG RF32Debug = RF_DEBUG_OFF;
bool RF32DebugActive = false;
unsigned int RF32Spaces = 0;
}

FloatS1D NHReadFrequencyFile(StringS Filename)
{

StringS svalue;
FloatS1D returnarray(1000); //max 1000 frequencies. change this if more cal frequencies are required
returnarray = -1;
IntS val;
UnsignedS n =0;
IntS file = IO.Open(Filename, "r");
 IntS status;  
   
   if (file !=0)
   {
        std::cout<<"Loading Frequency File from " << Filename  <<std::endl;
        do
           {
              val = IO.ReadLine(file, svalue);
              if (val != -1)
              {
                 //cout << "Read String " << svalue <<endl;
                 returnarray[n] = FloatS (svalue);
                 n=n+1;
              }
           }
        while (val != -1);
        returnarray.Resize (n,SV_CONTENT_KEEP);
        IO.Close(file);
        return (returnarray);
   }
   else
   {
        std::cout<<"Error: Cannot Find Frequency File: "<< Filename << std::endl; 
        return (UTL_VOID);
   }             
}


//Read Binary Calibration file
FloatS2D NHReadCalFile(StringS Filename)
{

    FloatS2D Calfactor(2,1000);
    FILE *calfile = NULL;
    std::string filename = "../DataFiles/ReceiverFactory_CableGenCal.dat";
    calfile = fopen (filename.c_str(), "rb");
    if (calfile == NULL)
    {
        fprintf(stderr, "Error opening calfile!!\n");
        return(Calfactor);
    }
    fpos_t  current_fpos;
    long	file_size;
    int sts = 0;
    unsigned result;
    /*Find the current size of the file */
    sts = fgetpos (calfile, &current_fpos);
    fseek(calfile, 0, SEEK_END);
    file_size = ftell (calfile);
    Calfactor.Resize(2,file_size/16);
    sts = fsetpos(calfile, &current_fpos);
    unsigned long bytes_read = 0;
    unsigned long index = 0;

    while(!feof(calfile))
    {
        if(bytes_read+sizeof(double)*2  > file_size)
        {
           // printf("BREAK1\n");
            break;
        }

        double freq, calfactor;
        //Get the entry type
        result = fread(&freq, 1,sizeof(freq),calfile);
        if(result != sizeof(freq))
        {
            fprintf(stderr, "ERROR reading\n");
            return(Calfactor);
        }

        Calfactor[0][index] = freq;

        result = fread(&calfactor, 1,sizeof(calfactor),calfile);
        if(result != sizeof(calfactor))
        {
            fprintf(stderr, "ERROR reading\n");
            return(Calfactor);
        }
        bytes_read += (sizeof(double)*2);
        
        Calfactor[1][index]  = calfactor;
        ++index;
    }

    fclose(calfile);
    calfile = NULL;
return (Calfactor);
}


//--------------------------------------------------------------------------------------------------------
BoolS NHGetBoolOpVar( StringS& opVarName )  
{
	BoolS rtnBool = false;

	// Find OpVar, get Expression, check that it is Boolean and return value
	OpVar BoolOpVar = OpVar::Find( opVarName );
	if( BoolOpVar.Valid() )
	{
		Expression BoolExpr = BoolOpVar.GetContent();
		VarTypeS BoolVarTye = BoolExpr.GetType();
		if( BoolVarTye == SV_BOOL )
		{
			rtnBool = (BoolExpr.GetBoolValue())[SITE_1];
		}
		else
		{
			rtnBool = false; 
		}
	}
    return( rtnBool );
}

//--------------------------------------------------------------------------------------------------------
FloatS NHGetFloatOpVar( StringS& opVarName )  
{
	FloatS rtnFloat = 0.0;

	// Find OpVar, get Expression, check that it is Float and return value
	OpVar FloatOpVar = OpVar::Find( opVarName );
	if( FloatOpVar.Valid() )
	{
		Expression FLoatExpr = FloatOpVar.GetContent();
		VarTypeS FloatVarTye = FLoatExpr.GetType();
		if( FloatVarTye == SV_FLOAT )
		{
			rtnFloat = (FLoatExpr.GetFloatValue())[SITE_1];
		}
		else
		{
			rtnFloat = 0.0; 
		}
	}
    return( rtnFloat );
}


