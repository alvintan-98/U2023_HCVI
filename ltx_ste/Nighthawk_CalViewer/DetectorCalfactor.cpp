#include "DetectorCalfactor.h"
#include <algorithm>
#include <math.h>
#include <stdio.h>

FILE * stdoutFD;
FILE * stderrFD;


#ifndef NO_DRIVER_CAL
#define DRIVER_CAL // replaced -DDRIVER_CAL in Makefile with this define because 3rd party Makefiles do not have CPPDEFS rule
#endif

#ifdef DRIVER_CAL

extern FILE * drvLogFD;
bool drvr=true;

#else

FILE * drvLogFD=NULL;
bool drvr=false;

#endif

Dsa3Caltable::Dsa3Caltable()
{
    freq_to_dsa_map.clear();



}
Dsa3Caltable::~Dsa3Caltable()
{
    freq_to_dsa_map.clear();



}

void Dsa3Caltable::Clear()
{
    freq_to_dsa_map.clear();


}

void Dsa3Caltable::AddCalfactor(double frequency, unsigned dsavalue, double dbmvalue)
{
    freq_to_dsa_map[frequency].resize(128); //make room for all DSA settings
    freq_to_dsa_map[frequency][dsavalue] = dbmvalue;



}
double Dsa3Caltable::GetDbValue(double frequency, unsigned dsavalue)
{
 
    //See if the map is empty. It shouldnt be...
    if(freq_to_dsa_map.empty())
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR: Freq to dsa map is empty\n"); 
        return(drvr?NH_BAD_CAL_FACTOR_U:0);
    }
    
    if(freq_to_dsa_map.count(frequency))
    {
			if(dsavalue>=freq_to_dsa_map[frequency].size())
			{
				fprintf(drvr?drvLogFD:stderr, "ERROR: Invalud dsa value\n"); 
				return(drvr?NH_BAD_CAL_FACTOR_U:0);
			}
			return(freq_to_dsa_map[frequency][dsavalue]);
		
	}else
	{
		 fprintf(drvr?drvLogFD:stderr, "ERROR: Freq %f not in DSA3 map\n", frequency); 
		 
	}
     return(drvr?NH_BAD_CAL_FACTOR_U:0);
	
}




double Dsa3Caltable::GetDsaError(double frequency, double dbmvalue)
{

 double freq_before, freq_after;
      
    if(freq_to_dsa_map.empty())
    {
        freq_before=0;
        freq_after=0;
        fprintf(drvr?drvLogFD:stderr, "ERROR: Freq to dsa map is empty\n");
        return(drvr?NH_BAD_CAL_FACTOR_D:0);
    }
     
    std::map<double, std::vector<double > >::iterator afterIt = freq_to_dsa_map.lower_bound(frequency);

    if(afterIt == freq_to_dsa_map.end()) 
    {

        std::map<double, std::vector<double > >::reverse_iterator lastOne = freq_to_dsa_map.rbegin();
        freq_before  = freq_after  = (*lastOne).first;

    } else {
       
        if((afterIt == freq_to_dsa_map.begin())||((*afterIt).first == frequency))
        {
            freq_before  = freq_after  = (*afterIt).first;

        } else {	//We are in the middle somewhere

            freq_after = (*afterIt).first;
            afterIt--;
            freq_before = (*afterIt).first;
        }
    }
 
    //Find closest dsa setting
    double distance_after = fabs(frequency-freq_after);
    double distance_before = fabs(frequency-freq_before);
    double errorz;
    double signedError=0;
    double min_error;
    unsigned retdsavalue = 0;
    if(distance_after<distance_before)
    {
        errorz = 0.0;
        min_error = 33.0;
        for(unsigned i = 0; i<freq_to_dsa_map[freq_after].size(); i++)
        {
            errorz  = fabs(freq_to_dsa_map[freq_after][i] - dbmvalue);
            // fprintf(drvr?drvLogFD:stdout,"Errorz = %f    map value = %f\n", errorz, freq_to_dsa_map[freq_before][i]);
            if(errorz < min_error)
            {
                signedError = freq_to_dsa_map[freq_after][i] - dbmvalue;
                min_error = errorz;
                retdsavalue = i;
            }

        }

    } else
    {
        errorz = 0.0;
        min_error = 33.0;
        for(unsigned i = 0; i<freq_to_dsa_map[freq_before].size(); i++)
        {
            errorz  = fabs(freq_to_dsa_map[freq_before][i] - dbmvalue);
            //  fprintf(drvr?drvLogFD:stdout,"Errorz = %f    map value = %f\n", errorz, freq_to_dsa_map[freq_before][i]);
            if(errorz < min_error)
            {
                signedError = freq_to_dsa_map[freq_after][i] - dbmvalue;
                min_error = errorz;
                retdsavalue = i;
            }

        }


    }


//printf("Retdsa = %f\n", 0.25*(double)retdsavalue);
    return(signedError);
}
unsigned Dsa3Caltable::GetDsaValue(double frequency, double dbmvalue, int &statusCode)
{
    double freq_before, freq_after;
    statusCode = NH_CAL_FACTOR_OK;

    //See if the map is empty. It shouldnt be...
    if(freq_to_dsa_map.empty())
    {
        freq_before=0;
        freq_after=0;
        fprintf(drvr?drvLogFD:stderr, "ERROR: Freq to dsa map is empty\n");
        statusCode = NH_BAD_CAL_FACTOR_I;
        return(drvr?NH_BAD_CAL_FACTOR_U:0);
    }
    
    //check to see if valid frequency
    //if(!ValidCalFrequency(frequency))statusCode = NH_INVALID_CAL_FACTOR_FREQ;
     
    //Map is stored sorted from lowest to highest
    std::map<double, std::vector<double > >::iterator afterIt = freq_to_dsa_map.lower_bound(frequency);

    if(afterIt == freq_to_dsa_map.end()) //Frequency requested is higher than max frequency in the list, return the max value...
    {

        std::map<double, std::vector<double > >::reverse_iterator lastOne = freq_to_dsa_map.rbegin();
        freq_before  = freq_after  = (*lastOne).first;

    } else {
        //We are the very last freq
        //We are the very first freq
        //or we have found the frequency exactly, return index_before and index_after as the same value
        //We will NOT attempt to extrapolate above and below the last frequency, just going to hold the last value}
        if((afterIt == freq_to_dsa_map.begin())||((*afterIt).first == frequency))
        {
            freq_before  = freq_after  = (*afterIt).first;

        } else {	//We are in the middle somewhere

            freq_after = (*afterIt).first;
            afterIt--;
            freq_before = (*afterIt).first;
        }
    }

    //BOB    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Freq before = %f  Freq After = %f\n", freq_before, freq_after);
 

    //Find closest dsa setting
    double distance_after = fabs(frequency-freq_after);
    double distance_before = fabs(frequency-freq_before);
    double errorz;
    double min_error;
    unsigned retdsavalue = 0;
    if(distance_after<distance_before)
    {
        errorz = 0.0;
        min_error = 33.0;
        for(unsigned i = 0; i<freq_to_dsa_map[freq_after].size(); i++)
        {
            errorz  = fabs(freq_to_dsa_map[freq_after][i] - dbmvalue);
            // fprintf(drvr?drvLogFD:stdout,"Errorz = %f    map value = %f\n", errorz, freq_to_dsa_map[freq_before][i]);
            if(errorz < min_error)
            {
                min_error = errorz;
                retdsavalue = i;
            }

        }

    } else
    {
        errorz = 0.0;
        min_error = 33.0;
        for(unsigned i = 0; i<freq_to_dsa_map[freq_before].size(); i++)
        {
            errorz  = fabs(freq_to_dsa_map[freq_before][i] - dbmvalue);
            //  fprintf(drvr?drvLogFD:stdout,"Errorz = %f    map value = %f\n", errorz, freq_to_dsa_map[freq_before][i]);
            if(errorz < min_error)
            {
                min_error = errorz;
                retdsavalue = i;
            }

        }


    }



    return(retdsavalue);





}
SourceCaltable::SourceCaltable()
{

    calfactor_map.clear();

    dsa3table.resize(5); //4 ports;
    
    
    maxPoutDsa1.clear();
    maxPoutDsa1StartFreq = 0.0;
    maxPoutDsa1StepFreq = 0.0;
    
    //Default validCalFrequencyLimits for V4 calibration
    validCalFrequencyLimits = defaultValidFreqPairs;
   


}
//bool CalSupport::ValidFreqCheck(std::vector<FrequencyPair>  &validCalFrequencyLimits)
//{
//    unsigned sz = validCalFrequencyLimits.size();
//    for(unsigned i = 0;i<sz;i++)
//    {
//        if(frequency>=validCalFrequencyLimits[i].freqLow && frequency<=validCalFrequencyLimits[i].freqHigh)
//            return(true);
//    }
//    return(false);
//
//
//}

SourceCaltable::~SourceCaltable()
{
    calfactor_map.clear();
    dsa3table.clear();
    
    maxPoutDsa1.clear();
    maxPoutDsa1StartFreq = 0.0;
    maxPoutDsa1StepFreq = 0.0;

}
bool SourceCaltable::IsValidCalFreq(const double &frequency)
{
    return(ValidFreqCheck(frequency,validCalFrequencyLimits));
}
void SourceCaltable::SetValidCalFreqLimits(const std::vector<FrequencyPair> &pairs)
{
    validCalFrequencyLimits.clear();
    validCalFrequencyLimits = pairs;
}


void SourceCaltable::AddFeDsaCalfactor(unsigned portnum, double freq, double dsaval, double calfactor)
{
    if(portnum>4 || portnum<1)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR: AddFeDsaCalfactor: Invalid portnum\n");
        return;
    }

    dsa3table[portnum].AddCalfactor(freq, (unsigned)(dsaval*4.0), calfactor);


}
unsigned SourceCaltable::GetFeDsaCalfactor(unsigned portnum, double freq, double dbmval, int &statusCode)
{

    if(portnum>4 || portnum<1)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR: GetFeDsaCalfactor: Invalid portnum\n");
        statusCode = NH_BAD_CAL_FACTOR_I;
        return(drvr?NH_BAD_CAL_FACTOR_U:0);
    }
    

    return(dsa3table[portnum].GetDsaValue(freq, dbmval, statusCode));


}

void SourceCaltable::AddCalfactor(double frequency, unsigned long range_key, double calfactor)
{

    calfactor_map[frequency][range_key] = calfactor;

}
int SourceCaltable::GetValue(const double frequency, unsigned long range_key,
                             double &value_before,
                             double &value_after,
                             double &freq_before,
                             double &freq_after)
{

    //See if the map is empty. It shouldnt be..
    if(calfactor_map.empty())
    {
        value_before=0;
        value_after=0;
        freq_before=0;
        freq_after=0;
        return(-1);
    }

    //Map is stored sorted from lowest to highest
    std::map<double, std::map<unsigned long , double> >::iterator afterIt = calfactor_map.lower_bound(frequency);

    if(afterIt == calfactor_map.end()) //Frequency requested is higher than max frequency in the list, return the max value...
    {

        std::map<double, std::map<unsigned long, double> >::reverse_iterator lastOne = calfactor_map.rbegin();
        if((*lastOne).second.count(range_key))
        {
            value_before=value_after = (*lastOne).second[range_key];
            freq_before = freq_after = (*lastOne).first;


        }
        else
        {

            //fprintf(drvr?drvLogFD:stderr, "ERROR::Calfactor for range %lu not found!\n", range_key);
            value_before=0;
            value_after=0;
            freq_before=0;
            freq_after=0;
            return(-1);

        }



    } else {
        //We are the very last freq
        //We are the very first freq
        //or we have found the frequency exactly, return index_before and index_after as the same value
        //We will NOT attempt to extrapolate above and below the last frequency, just going to hold the last value}
        if((afterIt == calfactor_map.begin())||((*afterIt).first == frequency))
        {

            if((*afterIt).second.count(range_key))
            {
                value_before=value_after = (*afterIt).second[range_key];
                freq_before = freq_after = (*afterIt).first;


            }
            else
            {

                //fprintf(drvr?drvLogFD:stderr, "ERROR::Calfactor for range %lu not found!\n", range_key);
                value_before=0;
                value_after=0;
                freq_before=0;
                freq_after=0;
                return(-1);

            }



        } else {	//We are in the middle somewhere

            //	index_after =(*afterIt).second;
            //	freq_after = (*afterIt).first;

            if((*afterIt).second.count(range_key))
            {
                value_after = (*afterIt).second[range_key];
                freq_after = (*afterIt).first;


            }
            else
            {

                //fprintf(drvr?drvLogFD:stderr, "ERROR::Calfactor for range %lu not found!\n", range_key);
                value_before=0;
                value_after=0;
                freq_before=0;
                freq_after=0;
                return(-1);

            }



            afterIt--;
            //	index_before = (*afterIt).second;
            //freq_before = (*afterIt).first;
            if((*afterIt).second.count(range_key))
            {
                value_before = (*afterIt).second[range_key];
                freq_before = (*afterIt).first;


            }
            else
            {

                //fprintf(drvr?drvLogFD:stderr, "ERROR::Calfactor for range %lu not found!\n", range_key);
                value_before=0;
                value_after=0;
                freq_before=0;
                freq_after=0;
                return(-1);

            }




        }
    }
    return(0);





}

double SourceCaltable::GetCalfactor(double frequency, unsigned long range_key, int &statusCode)
{
    double value_before, value_after, freq_before, freq_after;
    statusCode = NH_CAL_FACTOR_OK;
  //  if(!ValidCalFrequency(frequency))statusCode = NH_INVALID_CAL_FACTOR_FREQ;
    if(!IsValidCalFreq(frequency))statusCode = NH_INVALID_CAL_FACTOR_FREQ;
    
    

    int retval = GetValue(frequency, range_key,
                          value_before,
                          value_after,
                          freq_before,
                          freq_after);
                          
    unsigned pathBefore;   // = FreqToSrcPath(freq_before);
    unsigned pathAfter;  //  = FreqToSrcPath(freq_after);
// printf("Path OLD = %u \n", pathBefore);            
    //NEW
    pathBefore = FrequencyToPath(freq_before);
    pathAfter = FrequencyToPath(freq_after);
  // printf("Path NEW = %u \n", pathBefore);          
    
    // printf("***Vb %f   Va %f       Fb %f   Fa %f        \n", value_before, value_after, freq_before, freq_after);
         
        
    if((pathBefore!=pathAfter)&&(retval == 0))   //If we have a frequency that is between calpoints that cross a filter switchpoint, hold the value from the used path rather than interpolate
    {
      //  printf("SourceCalTable::GetCalfactor->Between Path Switch Points\n");
        unsigned pathActual;  // = FreqToSrcPath(frequency);
  //  printf("Path OLD = %u  ", pathActual);    
   
        //NEW
        pathActual = FrequencyToPath(frequency);
  //  printf("Path NEW = %u \n", pathActual);         
        //Jan 3, 2013. Extrapolate
        double extrapFreq = freq_after+1;
        if(pathActual == pathBefore)
        {
            extrapFreq = freq_before-1;
        //    printf("        Path Before\n");
        }
        else
        {  // printf("        Path After\n");
        
        
        }
      //  printf("ExtrapF = %f\n", extrapFreq);
        retval = GetValue(extrapFreq, range_key, value_before, value_after, freq_before, freq_after);
        double slop = (value_before - value_after)/(freq_before-freq_after);
        double v ;
        if(pathActual == pathBefore)
            v = (slop*(frequency-freq_after))+value_after;
        else
            v = value_before - (slop*(freq_before-frequency));
         
        
      //  printf(" Extrap Vb %f   Va %f       Fb %f   Fa %f       S %f    V %f\n", value_before, value_after, freq_before, freq_after, slop, v);
         
            
       
        return(v);
    
         if(pathActual == pathBefore)
             return(value_before);
        return(value_after);
    
    }


    if(retval == 0) //we have all the calfactors we need!
    {
double v = ScalarLinearInterpolate(frequency, freq_before, freq_after, value_before, value_after);
//printf("    **V = %f\n", v);
return(v);
        return(ScalarLinearInterpolate(frequency, freq_before, freq_after, value_before, value_after));

    }

    return(drvr?NH_BAD_CAL_FACTOR_D:0.0);
    

}
double SourceCaltable::GetMinDsa1Value(const double &frequency)
{
    if(maxPoutDsa1.empty())
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:SourceDsa1Table::GetMinDsa1Value -> Table is empty!\n");
        return(0.0);
    }
    
    if(maxPoutDsa1StepFreq == 0.0)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:SourceDsa1Table::GetMinDsa1Value -> Step Freq is Zero!\n");
        return(0.0);
    }
    
    unsigned size = maxPoutDsa1.size();
    int index = ((frequency<maxPoutDsa1StartFreq)?0:(frequency>(maxPoutDsa1StartFreq+maxPoutDsa1StepFreq*(size)-1))?(size)-1:(unsigned)round((frequency-maxPoutDsa1StartFreq)/maxPoutDsa1StepFreq));

    
    if(index<0 || index > size-1)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:SourceDsa1Table::GetMinDsa1Value -> Error in index calculation!\n");
        return(0.0);
    }
    
    return(maxPoutDsa1[index]);
}

void SourceCaltable::SetMinDsa1Table(const double &startFreq, const double &stepFreq, float *dataArray, const unsigned &nelements)
{
    ClearMinDsa1Table();
    maxPoutDsa1StartFreq = startFreq;
    maxPoutDsa1StepFreq = stepFreq;
 
    for(int i = 0;i<nelements;i++)
        maxPoutDsa1.push_back(dataArray[i]);
}
void SourceCaltable::ClearMinDsa1Table()
{
    maxPoutDsa1.clear();
    maxPoutDsa1StartFreq = 0.0;
    maxPoutDsa1StepFreq = 0.0;


}
void SourceCaltable::AddPathSwitchPoint(const double &switchFrequency)
{
    srcPathSwitchPoints.push_back(switchFrequency);
    std::sort(srcPathSwitchPoints.begin(), srcPathSwitchPoints.end());
    srcPathSwitchPoints.erase(std::unique(srcPathSwitchPoints.begin(), srcPathSwitchPoints.end()), srcPathSwitchPoints.end());


}
void SourceCaltable::ClearPathSwitchPoints()
{
    srcPathSwitchPoints.clear();
    
}
void SourceCaltable::ClearTable()
{
    calfactor_map.clear();
    
}
unsigned long SourceCaltable::WriteToFile(FILE *thefile)
{

    if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:SourceCaltable::WriteToFile -> File not open\n");
        return(0);
    }




    fpos_t  current_fpos, size_bytes_fpos;
    unsigned long byteswritten = 0;

    //Each frequency gets its own entry
    std::map<double, std::map<unsigned long, double> >::iterator it;

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Writing Src Cal To File\n");

    for(it = calfactor_map.begin(); it!=calfactor_map.end(); it++)
    {
        //Write a flag
        byteswritten+=WriteUChar(thefile, ENTRY_SRC);


        unsigned long entrysize = 0;


        fgetpos (thefile, &size_bytes_fpos);	//Store this locaiton for later, we want to go back here and write the entry size later

        WriteULong(thefile, 0);   	//Dummy entry size for now
        entrysize+=WriteDouble(thefile, (*it).first); //write the freq

        std::map<unsigned long, double>::iterator calit;
        for(calit=(*it).second.begin(); calit!=(*it).second.end(); calit++)
        {
            entrysize+=WriteULong(thefile, (*calit).first);    //write the key
            entrysize+=WriteDouble (thefile,(*calit).second);  //write the calfactor

            JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    F = %f  Key = %lu   Calf = %f\n", (*it).first, (*calit).first, (*calit).second);

        }

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Entry Size in bytes is = %lu\n", entrysize);
        //Go back up to the location for the Entry size, and fill in the blank spot.
        fgetpos (thefile, &current_fpos);
        fsetpos(thefile,  &size_bytes_fpos);
        byteswritten+=WriteULong(thefile, entrysize);    //Write entry size in bytes
        fsetpos (thefile, &current_fpos);	//Go back to the end

        byteswritten+=entrysize;


    }


    //Write the FE SRC DSA calfactors
    for(unsigned portnum = 1; portnum<5; portnum++)
    {


        std::map<double, std::vector<double> >::iterator it;
        //each frequency gets its own entry
        for(it = dsa3table[portnum].freq_to_dsa_map.begin(); it!=dsa3table[portnum].freq_to_dsa_map.end(); it++)
        {

            //Write a flag
            byteswritten+=WriteUChar(thefile, ENTRY_FE_SRC_DSA);


            unsigned long entrysize = 0;

            fgetpos (thefile, &size_bytes_fpos);	//Store this locaiton for later, we want to go back here and write the entry size later

            WriteULong(thefile, 0);   	//Dummy entry size for now

            //write the port
            entrysize+=WriteUChar(thefile, portnum);


            entrysize+=WriteDouble(thefile, (*it).first); //write the freq

            //write the calfactors
            for(unsigned i = 0; i<(*it).second.size(); i++)
            {
                entrysize+=WriteDouble (thefile,(*it).second[i]);  //write the calfactor

                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"   Port = %u F = %f   Calf = %f\n", portnum, (*it).first, (*it).second[i]);


            }

            JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Entry Size in bytes is = %lu\n", entrysize);
            //Go back up to the location for the Entry size, and fill in the blank spot.
            fgetpos (thefile, &current_fpos);
            fsetpos(thefile,  &size_bytes_fpos);
            byteswritten+=WriteULong(thefile, entrysize);    //Write entry size in bytes
            fsetpos (thefile, &current_fpos);	//Go back to the end

            byteswritten+=entrysize;

        }



    }


    //Write the filter Bypass calfactor
    byteswritten+=WriteUChar(thefile, ENTRY_SRC_FILT_BYPASS);
    byteswritten+=WriteULong(thefile, SIZE_BYTES_DOUBLE);
    byteswritten+=WriteDouble(thefile, filterBypassDelta);
    
    
    //Write the Min DSA1 Table
    unsigned size = maxPoutDsa1.size();
    unsigned long sizeBytes = (size+2)*SIZE_BYTES_DOUBLE; //Total bytes, Write start freq, step freq and then the array of values
    byteswritten+=WriteUChar(thefile, ENTRY_SRC_MAX_POUT_DSA);
    byteswritten+=WriteULong(thefile, sizeBytes);
    byteswritten+=WriteDouble(thefile, maxPoutDsa1StartFreq);
    byteswritten+=WriteDouble(thefile, maxPoutDsa1StepFreq);
    for(unsigned i = 0;i<size;i++)
        byteswritten+=WriteDouble(thefile, maxPoutDsa1[i]);
        
        
        
        
    ///////////////////////////
    // Need to write the Path Switch Points
    //  15 Jan 2014
    ///////////////////////////
    ////////////////////////////////////////////////
    //Unsigned Char     FLAG = ENTRY_MOD_PATH_POINTS
    //Unsigned Long     Entry SIze in bytes
    //-------------------------------------------
    //Double            Frequency
    //Double            Frequency
    //Double            Frequency...
    ////
    
    byteswritten+=WriteUChar(thefile, ENTRY_SRC_PATH_POINTS);
    unsigned long numSwitchPoints = srcPathSwitchPoints.size();
    sizeBytes = numSwitchPoints*SIZE_BYTES_DOUBLE;
    byteswritten+=WriteULong(thefile, sizeBytes);    //Write entry size in bytes
    
    for(unsigned long i = 0;i<numSwitchPoints;i++)
        byteswritten+=WriteDouble(thefile, srcPathSwitchPoints[i]);     

    JAMES_DEBUG printf("Total Byteswritten is = %lu\n", byteswritten);

    return(byteswritten);

}
long SourceCaltable::ReadMinDsa1FromFile(FILE *thefile, unsigned long entrySize)
{
    if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:SourceDsa1Table::ReadMinDsa1FromFile -> File not open\n");
        return(CAL_FILE_ERROR);
    }
    double tempDbl;
    long byte_read = 0;
    long result;

    ClearMinDsa1Table();
    
    result = ReadDouble(thefile, tempDbl);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    
    maxPoutDsa1StartFreq = tempDbl;
    

    result = ReadDouble(thefile, tempDbl);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    
    maxPoutDsa1StepFreq = tempDbl;
    
    unsigned long remaining = (entrySize-byte_read)/(SIZE_BYTES_DOUBLE);
    
    for(unsigned i = 0;i<remaining;i++)
    {
        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
    
        maxPoutDsa1.push_back(tempDbl);
    }
    return(byte_read);

}
long SourceCaltable::ReadPathSwitchPointsFromFile(FILE *thefile, const unsigned long &entrySize)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }
    
    ///////////////////////////
    // Need to write the Path Switch Points
    //  15 Jan 2014
    ///////////////////////////
    ////////////////////////////////////////////////
    //Unsigned Char     FLAG = ENTRY_MOD_PATH_POINTS
    //Unsigned Long     Entry SIze in bytes
    //-------------------------------------------
    //Double            Frequency
    //Double            Frequency
    //Double            Frequency...
    ////
    
    unsigned long byte_read = 0;
    long result;
    double          tempDbl;

    unsigned long numPoints = entrySize/SIZE_BYTES_DOUBLE;
    for(unsigned long i = 0;i<numPoints;i++)
    {
    
        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        AddPathSwitchPoint(tempDbl);
    
    }
    return(byte_read);
    
}


long SourceCaltable::ReadFilterBypassDeltaFromFile(FILE *thefile)
{

    if(thefile == NULL)
    {
        fprintf(stderr, "ERROR:SourceCaltable::ReadFilterBypassDeltaFromFile -> File not open\n");
        return(CAL_FILE_ERROR);
    }
    double tempDbl;
    long byte_read=0;
    long result;
    result = ReadDouble(thefile, tempDbl);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    JAMES_DEBUG printf("    Filter Bypass Delta = %f\n", tempDbl);

    SetFilterBypassDelta( tempDbl);


    return(byte_read);

}

long SourceCaltable::ReadSourceFromFile(FILE *thefile, unsigned long entrySize)
{

    if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:SourceCaltable::ReadSourceFromFile -> File not open\n");
        return(CAL_FILE_ERROR);
    }

    unsigned long byte_read=0;
    long result;


    double   temp_freq,   temp_dbm;
    unsigned long temp_key;
    unsigned long remaining;

    //Read the frequency
    temp_freq = 0;
    result = fread(&temp_freq, 8, 1, thefile);
    if (result != 1)return (CAL_FILE_ERROR);
    byte_read+=8;

    remaining = (entrySize-byte_read)/(SIZE_BYTES_ULONG+SIZE_BYTES_DOUBLE); //remaining pairs of ulong and dbl

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Remaining = %lu   Byte Remaining = %lu\n", remaining, byte_read);
    for(unsigned long aindex=0; aindex<remaining; aindex++)
    {

        temp_key = 0;
        result = fread(&temp_key, SIZE_BYTES_ULONG, 1, thefile);
        if (result != 1)return (CAL_FILE_ERROR);
        byte_read+=SIZE_BYTES_ULONG;

        temp_dbm = 0;
        result = fread(&temp_dbm, 8, 1, thefile);
        if (result != 1)return (CAL_FILE_ERROR);
        byte_read+=8;



        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Freq = %f     Key = %lu     dBm = %f  \n", temp_freq, temp_key,  temp_dbm);
        AddCalfactor(temp_freq,temp_key, temp_dbm);
    }

    return(byte_read);



}
long SourceCaltable::ReadFeDsaFromFile(FILE *thefile, unsigned long entrySize)
{

    if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:SourceCaltable::ReadFeDsaFromFile -> File not open\n");
        return(CAL_FILE_ERROR);
    }

    unsigned long byte_read=0;
    long result;


    double   temp_freq,   temp_dbm;
    unsigned long remaining;

    //get the portnum
    unsigned portnum = 0;
    result = fread(&portnum, SIZE_BYTES_UCHAR, 1,thefile);
    if (result != 1)return (CAL_FILE_ERROR);
    byte_read+=SIZE_BYTES_UCHAR;


    //Read the frequency
    temp_freq = 0;
    result = fread(&temp_freq, 8, 1, thefile);
    if (result != 1)return (CAL_FILE_ERROR);
    byte_read+=8;

    remaining = (entrySize-byte_read)/(SIZE_BYTES_DOUBLE); //remaining dbls
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Reading Fe DSA Calfactor for Port %u  and frequency %f\n", portnum, temp_freq);
    for(unsigned long aindex=0; aindex<remaining; aindex++)
    {

        temp_dbm = 0;
        result = fread(&temp_dbm, 8, 1, thefile);
        if (result != 1)return (CAL_FILE_ERROR);
        byte_read+=8;

        AddFeDsaCalfactor(portnum, temp_freq, ((double)aindex)*0.25, temp_dbm);

        JAMES_DEBUG     fprintf(drvr?drvLogFD:stdout,"     %f %f\n", ((double)aindex)*0.25, temp_dbm);
    }

    return(byte_read);

}

unsigned SourceCaltable::FrequencyToPath(const double &frequency)
{

    unsigned path = 0;
    if(srcPathSwitchPoints.empty())             //Using old REV2 or REV3 caltable
    {
    
   // printf("PathSwithPoints are EMPTY!\n");
        if(frequency<=4.4e9)
            path = 1;
        
        if(frequency<=2600e6)     //v3
            path = 2;
    
        if(frequency<=930e6)       //V3
            path = 3;
       
        if(frequency<=440e6)
            path = 4;
    
        if(frequency<=110e6)
            path = 5;
    }else
    {
          
            unsigned pathcount = 1;
            int sz = srcPathSwitchPoints.size();
            for(int i = sz-1;i>=0;i--)
            {
              
                if(frequency<=srcPathSwitchPoints[i])
                    path = pathcount;
                pathcount++;
            }
    }
    return(path);

}


DetectorCaltable::DetectorCaltable()
{
    table.clear();
    freq_to_index_map.clear();

}
DetectorCaltable::~DetectorCaltable()
{
    table.clear();
    freq_to_index_map.clear();

}
void DetectorCaltable::AddCalfactor(  double frequency, DetectorCalfactor calf )
{

    table.resize(table.size()+1);

    table[table.size()-1] = calf;

    unsigned long size = table.size();
    freq_to_index_map.insert(std::pair<double, unsigned long>(frequency, size-1));



}

void DetectorCaltable::AddCalpoint(  double frequency,   double detectorVoltage,  double dBmValue, double delta)
{
    unsigned long ia, ib;   //, ix;
    double fb, fa;
    GetIndexValue(frequency, freq_to_index_map, ib, ia, fb, fa);

    if((fb == frequency))
    {

//fprintf(drvr?drvLogFD:stdout,"AddCalpoint:: Freq exists in table\n");
        table[ib].AddCalpoint(detectorVoltage, dBmValue, delta);
    }
    else
    {
        DetectorCalfactor tmp;
        // fprintf(drvr?drvLogFD:stdout,"AddCalpoint:: Freq doesnt exist in table, adding it!\n");
        tmp.AddCalpoint(detectorVoltage, dBmValue, delta);
        AddCalfactor(frequency, tmp);
    }



}
float DetectorCaltable::ScalarLinearInterpolate(const double &x,
        const double &x_before,
        const double &x_after,
        const float &y_before,
        const float &y_after)
{

    if(x_before == x_after) //Same X values, dont want to div by 0, no need to interpolate anyway
        return(y_before);

    double s = (y_after-y_before)/(x_after-x_before);
    return(((x-x_before)*s)+y_before);

}


int DetectorCaltable::GetIndexValue(const double frequency,
                                    std::map<double, unsigned long> &themap,
                                    unsigned long &index_before,
                                    unsigned long &index_after,
                                    double &freq_before,
                                    double &freq_after)
{

    //See if the map is empty. It shouldnt be...
    if(themap.empty())
    {

        fprintf(drvr?drvLogFD:stderr, "Detector Caltable map is empty\n");
        index_before=0;
        index_after=0;
        freq_before=0;
        freq_after=0;
        return(-1);
    }

    //Map is stored sorted from lowest to highest
    std::map<double, unsigned long>::iterator afterIt = themap.lower_bound(frequency);

    if(afterIt == themap.end()) //Frequency requested is higher than max frequency in the list, return the max value...
    {

        std::map<double, unsigned long>::reverse_iterator lastOne = themap.rbegin();
        index_before = index_after = (*lastOne).second;
        freq_before  = freq_after  = (*lastOne).first;

    } else {
        //We are the very last freq
        //We are the very first freq
        //or we have found the frequency exactly, return index_before and index_after as the same value
        //We will NOT attempt to extrapolate above and below the last frequency, just going to hold the last value}
        if((afterIt == themap.begin())||((*afterIt).first == frequency))
        {

            index_before = index_after = (*afterIt).second;
            freq_before  = freq_after  = (*afterIt).first;

        } else {	//We are in the middle somewhere

            index_after =(*afterIt).second;
            freq_after = (*afterIt).first;
            afterIt--;
            index_before = (*afterIt).second;
            freq_before = (*afterIt).first;
        }
    }

    return(0);

}


DetectorCalfactor::DetectorCalfactor()
{

    voltage_to_dbm_map.clear();
    slope = 0;
    intercept = 0;


}
DetectorCalfactor::~DetectorCalfactor()
{


    voltage_to_dbm_map.clear();


}
void DetectorCalfactor::AddCalpoint( double detectorVoltage,  double dBmValue, double delta)
{

    voltage_to_dbm_map.insert(std::pair<double, double>(detectorVoltage, dBmValue));
    UpdateSlopeIntercept();
    loopbackdelta = delta;
}
void DetectorCalfactor::UpdateSlopeIntercept()
{
    //dbm/detector
    double offsetGain[2];
    LeastSquaresFit(voltage_to_dbm_map, offsetGain);
    slope = offsetGain[1];
    intercept = offsetGain[0];


    // JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Slope = %f   Intercept = %f \n", slope, intercept);

}

int DetectorCalfactor::GetInterpolationPairs(const double voltage, double &dbm_before, double &dbm_after, double &voltage_before, double &voltage_after)
{

    //See if the map is empty. It shouldnt be...
    if(voltage_to_dbm_map.empty())
    {
        dbm_before=0;
        dbm_after=0;
        voltage_before=0;
        voltage_after=0;
        return(-1);
    }

    //Map is stored sorted from lowest to highest
    std::map<double, double>::iterator afterIt = voltage_to_dbm_map.lower_bound(voltage);

    if(afterIt == voltage_to_dbm_map.end()) //voltage requested is higher than max frequency in the list, return the max value...
    {

        std::map<double, double>::reverse_iterator lastOne = voltage_to_dbm_map.rbegin();
        dbm_before = dbm_after = (*lastOne).second;
        voltage_before  = voltage_after  = (*lastOne).first;
        return(NH_CAL_FACTOR_EXTRAPOLATING);

    } else {
        //We are the very last voltage
        //We are the very first voltage
        //or we have found the voltage exactly, return dbm_before and dbm_after as the same value
        //We will NOT attempt to extrapolate above and below the last voltage, just going to hold the last value}
        if((afterIt == voltage_to_dbm_map.begin())||((*afterIt).first == voltage))
        {

            dbm_before = dbm_after = (*afterIt).second;
            voltage_before  = voltage_after  = (*afterIt).first;

            if(voltage<voltage_before)
                return(NH_CAL_FACTOR_EXTRAPOLATING);

        } else {	//We are in the middle somewhere

            dbm_after =(*afterIt).second;
            voltage_after = (*afterIt).first;
            afterIt--;
            dbm_before = (*afterIt).second;
            voltage_before = (*afterIt).first;
        }
    }
    return(NH_CAL_FACTOR_OK);

}
void DetectorCalfactor::GetVoltageAndDbmAtIndex(unsigned long idx, double &voltage, double &dbm)
{
    std::map<double, double>::iterator it;

    it = voltage_to_dbm_map.begin();
    for(unsigned long i=0; i<idx; i++)it++;
    voltage = (*it).first;
    dbm = (*it).second;
}
double DetectorCalfactor::GetDbmValue(const double &detectorVoltage)
{

    double dbm_before, dbm_after, voltage_before, voltage_after;
    int ret =GetInterpolationPairs(detectorVoltage,dbm_before,dbm_after,voltage_before,voltage_after);

    if(ret == NH_CAL_FACTOR_EXTRAPOLATING)
    {
        fprintf(drvr?drvLogFD:stdout,"EXTRAPOLATING!!!\n");
        return( (detectorVoltage*slope + intercept));


    }

    if(ret == -1)
    {
        fprintf(drvr?drvLogFD:stderr, "Error: Detector Calfactor GetDbmValue\n");
        return(0.000001e-20);
    }


    return(ScalarLinearInterpolate(detectorVoltage, voltage_before, voltage_after, dbm_before, dbm_after));

}
unsigned long  DetectorCalfactor::WriteCalfactorToFile(FILE *thefile, const double freq)
{

    unsigned long entrysize = 0;


    entrysize+=WriteDouble(thefile, freq); //write the freq
    entrysize+= WriteDouble( thefile, loopbackdelta); //Write the loopback loss first


    double voltage, dbm;
    unsigned long numentries = GetNumVoltages();
    for(unsigned long entry=0; entry<numentries; entry++)
    {
        GetVoltageAndDbmAtIndex(entry,  voltage,  dbm);
        entrysize+=WriteDouble ( thefile, voltage);
        entrysize+=WriteDouble ( thefile, dbm);
    }

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Entry Size in bytes is = %lu\n", entrysize);


    return(entrysize);

}
int  DetectorCalfactor::WriteDebugToFile(FILE *thefile, const double freq)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR, unable to write debug info to file\n");
        return(CAL_FILE_ERROR);

    }


    fprintf(thefile, "\n\n");

    double voltage, dbm;
    unsigned long numentries = GetNumVoltages();
    for(unsigned long entry=0; entry<numentries; entry++)
    {
        GetVoltageAndDbmAtIndex(entry,  voltage,  dbm);
        fprintf(thefile ,"Freq = %f     Volt = %f     dBm = %f    Delta Volt = %f\n",freq, voltage, 10.0*log10(dbm),loopbackdelta);

    }

    return(0);
}
void CalSupport::PolyFit(const std::vector<double> &yValues, const std::vector<double> &xValues, const unsigned &numCoeffs, std::vector<double> &coefficients)
{

    unsigned numy, numx;
    unsigned size;
    numy = yValues.size();
    numx = xValues.size();
    
    if(numx!=numy)
    {
        fprintf(stderr, "Error:CalSupport::PolyFit -> xValues and yValues must have the same dimensions\n");
        return;
    }
    size = numx;
    if(numCoeffs > size-1)
    {
    
        fprintf(stderr, "Error:CalSupport::PolyFit ->numCoeffs must not exceed the number of elements in xValues -1 \n");
        return; 
    
    }
    
    std::vector<double> x(size, 0);
    std::vector<double> c(numCoeffs, 0);
    std::vector< std::vector<double> > o(numCoeffs, c);
    
    std::vector< std::vector<double> > a(size, c);
    std::vector< std::vector<double> > b (numCoeffs, x);
   
    std::fill(b[0].begin(), b[0].end(), 1.0);
    for(int i = 1;i<numCoeffs;i++)
    {
        for(int j = 0;j<xValues.size();j++)
            b[i][j] = b[i-1][j] * xValues[j];
    }
 
    for(int i=0;i<size;i++)
    {
        for(int j=0;j<numCoeffs;j++)
           a[i][j] = b[j][i];
           
    }
 
    for(int i = 0;i<numCoeffs;i++)
    {
        for(int j=0;j<numCoeffs;j++)
        {
            for(int k = 0;k<size;k++)
            {
                o[i][j] = b[i][k] * a[k][j] + o[i][j];
            }
        }
    }
     
    for(int i = 0;i<numCoeffs;i++)
    {
        for(int k = 0;k<size;k++)
            c[i] = b[i][k] * yValues[k] + c[i];
    }
    double q;
    for(int j = 0;j<numCoeffs-1;j++)
    {
        for (int i=j+1;i<numCoeffs;i++)
        {
            q = o[i][j]/o[j][j];
            for(int k = 0;k<numCoeffs;k++)
            {
                o[i][k] = o[i][k] - q*o[j][k];
            }
            c[i] = c[i] - q*c[j];
        }
    }
    if(coefficients.size()!=numCoeffs)
        coefficients.resize(numCoeffs);
         
    coefficients[numCoeffs-1] = c[numCoeffs-1]/o[numCoeffs-1][numCoeffs-1];
    
    for(int i = numCoeffs-2;i>=0;i--)
    {
        q=0.0;
        for(int j = numCoeffs-1;j >= i;j--)
            q=q+o[i][j]*coefficients[j];
        coefficients[i] = (c[i]-q)/o[i][i];
    }
 
  
}
double CalSupport::PolyValue(const std::vector<double> &coefficients, const double &xValue)
{
    double result = 0;
    
    if(coefficients.size()>0)
    {
        result+=coefficients[0];
        if(coefficients.size()>1)
        {
            for(int i = 0;i<coefficients.size()-1;i++)
            {
                result+=pow(xValue, (double)i+1)*coefficients[i+1];
            }
        }
    }else
    {
        fprintf(stderr, "Error:CalSupport::PolyValue -> coefficients array is empty!\n");
    }
    return(result);
    



}
bool CalSupport::ValidFreqCheck(const double &frequency, const std::vector<FrequencyPair>  &validCalFrequencyLimits)
{
    unsigned sz = validCalFrequencyLimits.size();
    for(unsigned i = 0;i<sz;i++)
    {
        if(frequency>=validCalFrequencyLimits[i].freqLow && frequency<=validCalFrequencyLimits[i].freqHigh)
            return(true);
    }
    return(false);


}
//   //NOTE::OUCH--> This needs to know if it is V3 or V4??? Need to move this into the source class         
//
//unsigned CalSupport::FreqToSrcPath(const double &freq)
//{
//    unsigned path = 0;
//
//    if(freq<=4.4e9)
//        path = 1;
//        
//  // if(freq<=2600e6)     //v3
//   if(freq<=2700e6)     //V4
//        path = 2;
//     
//    
//    //if(freq<=930e6)       //V3
//   // if(freq<=1000e6)
//    if(freq<=1050e6)
//        path = 3;
//       
//    if(freq<=440e6)
//        path = 4;
//    
//    if(freq<=110e6)
//        path = 5;
//     
//
//    return(path);
//}
//bool CalSupport::ValidCalFrequency(const double &freq)
//{
//
//   // if(((freq>=4.2e9)&&(freq<=6e9))||((freq>=2.1e9)&&(freq<=2.55e9))||((freq>=1.2e9)&&(freq<=1.6e9))||((freq>=300e6)&&(freq<=930e6))||((freq>=76e6)&&(freq<=110e6)))
//    if(((freq>=4.2e9)&&(freq<=6e9))||((freq>=2.1e9)&&(freq<=2.7e9))||((freq>=300e6)&&(freq<=2.1e9))||((freq>=3.4e9)&&(freq<=3.6e9))||((freq>=76e6)&&(freq<=110e6)))
//        return(true);
//    return(false);
//}
double CalSupport::ScalarLinearInterpolate(const double &x,
        const double &x_before,
        const double &x_after,
        const double &y_before,
        const double &y_after)
{

    if(x_before == x_after) //Same X values, dont want to div by 0, no need to interpolate anyway
        return(y_before);

    double s = (y_after-y_before)/(x_after-x_before);
    return(((x-x_before)*s)+y_before);

}


long DetectorCaltable::ReadFromFile(FILE *thefile, unsigned long entrySize)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }



    unsigned long byte_read = 0;
    long result;

    double temp_freq, temp_loss, temp_volt, temp_pow;


    //Read the frequency
    temp_freq = 0;
    result = fread(&temp_freq, 8, 1, thefile);
    if (result != 1)return (CAL_FILE_ERROR);
    byte_read+=8;

    //Read the loopback delta
    temp_loss = 0;
    result = fread(&temp_loss, 8, 1, thefile);
    if (result != 1)return (CAL_FILE_ERROR);
    byte_read+=8;


    long remaining = (entrySize-byte_read)/SIZE_BYTES_DOUBLE; //remaining double values


    for(long aindex=0; aindex<remaining/2; aindex++)
    {

        temp_volt = 0;
        result = fread(&temp_volt, 8, 1, thefile);
        if (result != 1)return (CAL_FILE_ERROR);
        byte_read+=8;

        temp_pow = 0;
        result = fread(&temp_pow, 8, 1, thefile);
        if (result != 1)return (CAL_FILE_ERROR);
        byte_read+=8;



        JAMES_DEBUG      fprintf(drvr?drvLogFD:stdout,"Freq = %f     Volt = %f     dBm = %f    Delta Volt = %f\n", temp_freq, temp_volt, 10.0*log10(temp_pow), temp_loss);

        AddCalpoint( temp_freq,  temp_volt, temp_pow, temp_loss);

    }

    return(byte_read);
}

int DetectorCaltable::WriteDebugToFile(FILE *thefile)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }



    //Each frequency gets its own entry of voltages to power
    for(unsigned long idx=0; idx<table.size(); idx++)
    {

        //Find the freq
        std::map<double, unsigned long>::iterator it;
        it = freq_to_index_map.begin();
        for(unsigned long i=0; i<idx; i++)it++;

        //Write the calfactors for this freq
        table[idx].WriteDebugToFile(thefile,(*it).first );


    }

    return(0);
}
unsigned long DetectorCaltable::WriteToFile(FILE *thefile)
{


    if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:NhBoardInfo::WriteToFile -> File not open\n");
        return(0);
    }

    unsigned long byteswritten=0;
    unsigned long entrysize = 0;
    fpos_t  current_fpos, size_fpos;


    //Each frequency gets its own entry of voltages to power
    for(unsigned long idx=0; idx<table.size(); idx++)
    {

        ///////////////////////////////////////////////////////////////////
        //Unsigned Long     FLAG = ENTRY_RMS
        //Unsigned Long     Entry SIze in bytes
        ///////////////////////////////////////////////////////////////////
        //Unsigned Char     Port
        ///////////////////////////////////////////////////////////////////
        //Double            freq
        //double            loopback loss
        /////////////////////////////////////////////////////////////////////
        //double            voltage
        //double            power
        //...

        entrysize = 0;

        //Write a flag
        byteswritten+=WriteUChar(thefile, ENTRY_RMS);

        fgetpos (thefile, &size_fpos);
        WriteULong(thefile, 0);         //Dummy entrysize

        entrysize+=WriteUChar(thefile, port);

        //Find the freq
        std::map<double, unsigned long>::iterator it;
        it = freq_to_index_map.begin();
        for(unsigned long i=0; i<idx; i++)it++;

        //Write the calfactors for this freq
        entrysize+=table[idx].WriteCalfactorToFile(thefile,(*it).first );

        fgetpos (thefile, &current_fpos);
        fsetpos(thefile,  &size_fpos);
        WriteULong(thefile, entrysize);    //Write entry size in bytes
        fsetpos (thefile, &current_fpos);	//Go back to the end

        byteswritten+=entrysize;

    }

    return(byteswritten);

}



///////////////////////
CalSupport::CalSupport()
{

    //Default calibrated freq limits for V4 of the calibration. 
    FrequencyPair thePair;
    thePair.freqLow = 4.2e9;
    thePair.freqHigh = 6e9;
    defaultValidFreqPairs.push_back(thePair);
    
    thePair.freqLow = 2.1e9;
    thePair.freqHigh = 2.7e9;
    defaultValidFreqPairs.push_back(thePair);
    
    thePair.freqLow = 300e6;
    thePair.freqHigh = 2.1e9;
    defaultValidFreqPairs.push_back(thePair);
    
    thePair.freqLow = 3.4e9;
    thePair.freqHigh = 3.6e9;
    defaultValidFreqPairs.push_back(thePair);
    
    thePair.freqLow = 76e6;
    thePair.freqHigh = 110e6;
    defaultValidFreqPairs.push_back(thePair);
    

}
CalSupport::~CalSupport()
{



}


long CalSupport::ReadString(FILE *thefile, unsigned numchars,  std::string &value)
{

    char *data = new char[numchars];

    int result = fread(data, numchars, 1, thefile);
    if(result != 1)return (CAL_FILE_ERROR);

    value = data;


    delete [] data;
    return(numchars);
}

long CalSupport::ReadUChar(FILE *thefile, unsigned char &value)
{
    unsigned char temp;
    value = 0;
    int result = fread(&temp, SIZE_BYTES_UCHAR, 1, thefile);
    if (result != 1)return (CAL_FILE_ERROR);
    value = temp;
    return(SIZE_BYTES_UCHAR);

}
long CalSupport::ReadULong(FILE *thefile, unsigned long &value)
{
    unsigned long temp = 0;
    value = 0;
    int result = fread(&temp, SIZE_BYTES_ULONG, 1, thefile);
    if (result != 1)return (CAL_FILE_ERROR);
    value = temp;
    return(SIZE_BYTES_ULONG);

}
long CalSupport::ReadDouble(FILE *thefile, double &value)
{
    double temp = 0.0;
    value = 0.0;
    int result = fread(&temp,SIZE_BYTES_DOUBLE, 1, thefile);
    if (result != 1)return (CAL_FILE_ERROR);
    value = temp;
    return(SIZE_BYTES_DOUBLE);
}


unsigned long CalSupport::WriteUChar(FILE *thefile, const unsigned char  value)
{
    unsigned long byteswritten;
    byteswritten = fwrite(&value, 1, 1, thefile) ;
    return(byteswritten);
}
unsigned long CalSupport::WriteDouble(FILE *thefile, const double  value)
{
    unsigned long byteswritten;
    byteswritten = fwrite(&value, SIZE_BYTES_DOUBLE, 1, thefile)*SIZE_BYTES_DOUBLE;
    return(byteswritten);
}
unsigned long CalSupport::WriteULong(FILE *thefile, const unsigned long  value)
{
    unsigned long byteswritten;
    // fprintf(drvr?drvLogFD:stdout,"Ulong written = %lu\n", value);
    byteswritten = fwrite(&value, 4, 1, thefile) *4;
    return(byteswritten);
}
unsigned long CalSupport::WriteString(FILE *thefile, const std::string value)
{
    unsigned long byteswritten;
    unsigned stringsz = value.size();
    unsigned long retval = 0;
    char *data = new char[stringsz+1];

    for(unsigned i =0; i<stringsz; i++)
        data[i] = value.at(i);

    data[stringsz] = '\0';

    retval = fwrite(data, sizeof(char), stringsz+1, thefile);
    byteswritten = retval*sizeof(char);

    delete [] data;
    return(byteswritten);
}
unsigned long CalSupport::WriteFloatVector(FILE *thefile, const std::vector<float> &value)
{
    unsigned long byteswritten;
    unsigned long thesize=value.size();
    unsigned long idx;
    unsigned long retval = 0;
    for(idx=0; idx<thesize; idx++)
    {
        retval+=fwrite(&value[idx], SIZE_BYTES_FLOAT, 1, thefile);
    }
    byteswritten = retval*SIZE_BYTES_FLOAT;
    return(byteswritten);
}
void CalSupport::LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double * res )
{

    unsigned long i, nelm;
    double  sum_x=0;
    double  sum_x_squared=0;
    double  sum_xy=0;
    double  sum_y=0;

    double  D;
    nelm = y_values.size();
    for(i=0; i<nelm; i++)
    {
        sum_x += (double)x_values[i];
        sum_y  += (double)y_values[i];
        sum_xy += (double)(x_values[i]*y_values[i]);
        sum_x_squared += (double)(x_values[i]*x_values[i]);
    }


    D   =  (double)(nelm)*sum_x_squared - sum_x * sum_x;

    res[1]  = ((double)(nelm)*sum_xy - sum_x * sum_y ) /D;
    res[0] = (sum_y * sum_x_squared - sum_x * sum_xy) /D;

}
void CalSupport::LeastSquaresFit (const std::vector<double> &y_values, const std::vector<double> &x_values, double &slope, double &intercept )
{
    unsigned long i, nelm;
    double  sum_x=0;
    double  sum_x_squared=0;
    double  sum_xy=0;
    double  sum_y=0;

    double  D;
    nelm = y_values.size();
    for(i=0; i<nelm; i++)
    {
        sum_x += (double)x_values[i];
        sum_y  += (double)y_values[i];
        sum_xy += (double)(x_values[i]*y_values[i]);
        sum_x_squared += (double)(x_values[i]*x_values[i]);
    }


    D   =  (double)(nelm)*sum_x_squared - sum_x * sum_x;

    slope  = ((double)(nelm)*sum_xy - sum_x * sum_y ) /D;
    intercept = (sum_y * sum_x_squared - sum_x * sum_xy) /D;



}
void CalSupport::LeastSquaresFit (std::map<double, double> &map_values, double * res )
{

    unsigned long  nelm;
    double  sum_x=0;
    double  sum_x_squared=0;
    double  sum_xy=0;
    double  sum_y=0;

    double  D;
    nelm = 0; // map_values.size();
    std::map<double, double>::iterator it;

    for(it=map_values.begin(); it!=map_values.end(); it++)
    {

        sum_x += (*it).first;           //(double)x_values[i];               //first
        sum_y  += (*it).second;         //(double)y_values[i];
        sum_xy += (*it).first*(*it).second;     //(double)(x_values[i]*y_values[i]);
        sum_x_squared += (*it).first*(*it).first;     //(double)(x_values[i]*x_values[i]);
        nelm++;
    }


    D   =  (double)(nelm)*sum_x_squared - sum_x * sum_x;

    res[1]  = ((double)(nelm)*sum_xy - sum_x * sum_y ) /D;
    res[0] = (sum_y * sum_x_squared - sum_x * sum_xy) /D;

}

///////////////////////////////////////////////////////
/////////////////////////////////////////////////////////
//Receive
////////////////////////////////////////////////////////

ReceiveCalTable::ReceiveCalTable()
{
    calfactor_map.clear();
    if_calfactor_map.clear();

    ifResponse65MHz.clear();
    ifResponse200MHz.clear();
    ifResponse65MHz.resize(NH_NUM_BANDS);
    ifResponse200MHz.resize(NH_NUM_BANDS);
    
    
    //Default validCalFrequencyLimits for V4 calibration
    validCalFrequencyLimits = defaultValidFreqPairs;
   

    
}
ReceiveCalTable::~ReceiveCalTable()
{
    calfactor_map.clear();
    if_calfactor_map.clear();
    ifResponse65MHz.clear();
    ifResponse200MHz.clear();
}
bool ReceiveCalTable::IsValidCalFreq(const double &frequency)
{
    return(ValidFreqCheck(frequency, validCalFrequencyLimits));
  
}
void ReceiveCalTable::SetValidCalFreqLimits(const std::vector<FrequencyPair> &pairs)
{
    validCalFrequencyLimits.clear();
    validCalFrequencyLimits = pairs;
}

void ReceiveCalTable::AddCalfactor(double frequency, unsigned long key, double calfactor)
{
    calfactor_map[frequency][key] = calfactor;
}
//void ReceiveCalTable::AddIfCalfactor(double frequency, unsigned long key, double calfactor)
void ReceiveCalTable::AddIfCalfactor(  unsigned long key, double calfactor)
{
    // if_calfactor_map[frequency][key] = calfactor;
    if_calfactor_map[key] = calfactor;
}
double ReceiveCalTable::GetCalfactor(double frequency, unsigned long key, int &statusCode)
{
 

    double value_before, value_after, freq_before, freq_after;
    statusCode = NH_CAL_FACTOR_OK;
 //   if(!ValidCalFrequency(frequency))statusCode = NH_INVALID_CAL_FACTOR_FREQ;
    if(!IsValidCalFreq(frequency))statusCode = NH_INVALID_CAL_FACTOR_FREQ;
 
 
 //   int retval = GetValue(calfactor_map, frequency,  key,
    int retval = GetValue( frequency,  key,
                          value_before,
                          value_after,
                          freq_before,
                          freq_after);
 
    if(retval == 0) //we have all the calfactors we need!
    {

        return(ScalarLinearInterpolate(frequency, freq_before, freq_after, value_before, value_after));

    }

    return(drvr?NH_BAD_CAL_FACTOR_D:0.0);



}
//bool ReceiveCalTable::ValidCalFrequency(const double &frequency)
//{
//
//  //  CalSupport::
//return(true);
//
//}

double ReceiveCalTable::GetIfCalfactor( unsigned long key)
{

    if(if_calfactor_map.empty())
    {
        // fprintf(drvr?drvLogFD:stderr, "IF Calfactor Error. No IF Calfactors\n");
        return(drvr?NH_BAD_CAL_FACTOR_D:0.0);
    }

    if(if_calfactor_map.count(key))
    {
        return(if_calfactor_map[key]);

    }
    fprintf(drvr?drvLogFD:stderr, "IF Calfactor Error. No IF Calfactor\n");

    return(drvr?NH_BAD_CAL_FACTOR_D:0.0);



}


//int ReceiveCalTable::GetValue(std::map<double, std::map<unsigned long, double> > c_map, const double frequency, unsigned long range_key,
//                              double &value_before,
//                              double &value_after,
//                              double &freq_before,
//                              double &freq_after)
                              
int ReceiveCalTable::GetValue( const double frequency, unsigned long range_key,
                              double &value_before,
                              double &value_after,
                              double &freq_before,
                              double &freq_after)
{
    //See if the map is empty. It shouldnt be..
    if(calfactor_map.empty())
    {
        value_before=0;
        value_after=0;
        freq_before=0;
        freq_after=0;
        return(-1);
    }

    //Map is stored sorted from lowest to highest
    std::map<double, std::map<unsigned long , double> >::iterator afterIt = calfactor_map.lower_bound(frequency);

    if(afterIt == calfactor_map.end()) //Frequency requested is higher than max frequency in the list, return the max value...
    {

        std::map<double, std::map<unsigned long, double> >::reverse_iterator lastOne = calfactor_map.rbegin();
        if((*lastOne).second.count(range_key))
        {
            value_before=value_after = (*lastOne).second[range_key];
            freq_before = freq_after = (*lastOne).first;


        }
        else
        {

            //fprintf(drvr?drvLogFD:stderr, "ERROR::Calfactor for range %lu not found!\n", range_key);
            value_before=0;
            value_after=0;
            freq_before=0;
            freq_after=0;
            return(-1);

        }



    } else {
        //We are the very last freq
        //We are the very first freq
        //or we have found the frequency exactly, return index_before and index_after as the same value
        //We will NOT attempt to extrapolate above and below the last frequency, just going to hold the last value}
        if((afterIt == calfactor_map.begin())||((*afterIt).first == frequency))
        {

            if((*afterIt).second.count(range_key))
            {
                value_before=value_after = (*afterIt).second[range_key];
                freq_before = freq_after = (*afterIt).first;


            }
            else
            {

                //fprintf(drvr?drvLogFD:stderr, "ERROR::Calfactor for range %lu not found!\n", range_key);
                value_before=0;
                value_after=0;
                freq_before=0;
                freq_after=0;
                return(-1);

            }



        } else {	//We are in the middle somewhere

            //	index_after =(*afterIt).second;
            //	freq_after = (*afterIt).first;

            if((*afterIt).second.count(range_key))
            {
                value_after = (*afterIt).second[range_key];
                freq_after = (*afterIt).first;


            }
            else
            {

                //fprintf(drvr?drvLogFD:stderr, "ERROR::Calfactor for range %lu not found!\n", range_key);
                value_before=0;
                value_after=0;
                freq_before=0;
                freq_after=0;
                return(-1);

            }



            afterIt--;
            //	index_before = (*afterIt).second;
            //freq_before = (*afterIt).first;
            if((*afterIt).second.count(range_key))
            {
                value_before = (*afterIt).second[range_key];
                freq_before = (*afterIt).first;


            }
            else
            {

                //fprintf(drvr?drvLogFD:stderr, "ERROR::Calfactor for range %lu not found!\n", range_key);
                value_before=0;
                value_after=0;
                freq_before=0;
                freq_after=0;
                return(-1);

            }




        }
    }
    return(0);

}
int ReceiveCalTable::WriteToFile(FILE *calfile)
{

    int sts = CAL_OK;

    long int 		m_current_position;
    fpos_t  current_fpos, size_bytes_fpos;
    long	file_size;
    unsigned long byteswritten = 0;

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Writing Receiver Calfactors To File\n");

    m_current_position = ftell(calfile);

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Current position is = %li\n", m_current_position);

    /*Find the current size of the file and go to the end to append */
    sts = fgetpos (calfile, &current_fpos);
    fseek(calfile, 0, SEEK_END);
    file_size = ftell (calfile);



    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Current file size (bytes) is = %li\n\n\n", file_size);

///////////////////////////////////
//Write the RX Calfactors
///////////////////////////////////
    //Each frequency gets its own entry
    std::map<double, std::map<unsigned long, double> >::iterator it;

    for(it = calfactor_map.begin(); it!=calfactor_map.end(); it++)
    {
        //Write a flag
        byteswritten+=WriteUChar(calfile, ENTRY_RX);


        unsigned long entrysize = 0;


        fgetpos (calfile, &size_bytes_fpos);	//Store this locaiton for later, we want to go back here and write the entry size later

        WriteULong(calfile, 0);   	//Dummy entry size for now

        entrysize+=WriteUChar(calfile, portNumber); //Write the port
        entrysize+=WriteDouble(calfile, (*it).first); //write the freq

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Port Num %u   Frequency %f\n", portNumber, (*it).first);

        std::map<unsigned long, double>::iterator calit;
        for(calit=(*it).second.begin(); calit!=(*it).second.end(); calit++)
        {
            entrysize+=WriteULong( calfile, (*calit).first);    //write the key
            entrysize+=WriteDouble (calfile,(*calit).second);  //write the calfactor
            JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        Key %lu   calfactor %f\n", (*calit).first, (*calit).second);

        }

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Entry Size in bytes is = %lu\n", entrysize);
        //Go back up to the location for the Entry size, and fill in the blank spot.
        fgetpos (calfile, &current_fpos);
        fsetpos(calfile,  &size_bytes_fpos);
        byteswritten+=WriteULong(calfile, entrysize);    //Write entry size in bytes
        fsetpos (calfile, &current_fpos);	//Go back to the end

        byteswritten+=entrysize;


    }

///////////////////////////////////
//Write the IF DSA Calfactors
///////////////////////////////////
    //Write a flag
    byteswritten+=WriteUChar(calfile, ENTRY_IF);
    unsigned long entrysize = 0;
    fgetpos (calfile, &size_bytes_fpos);	//Store this locaiton for later, we want to go back here and write the entry size later
    WriteULong(calfile, 0);   	//Dummy entry size for now
    entrysize+=WriteUChar(calfile, portNumber); //Write the port


    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Writing IF DSA Values for port %u\n", portNumber);

    std::map<unsigned long, double>::iterator if_it;
    for(if_it = if_calfactor_map.begin(); if_it!=if_calfactor_map.end(); if_it++)
    {



        entrysize+=WriteULong( calfile, (*if_it).first);    //write the key
        entrysize+=WriteDouble (calfile,(*if_it).second);  //write the calfactor

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        Key %lu   calfactor %f\n", (*if_it).first, (*if_it).second);

    }

    //Go back up to the location for the Entry size, and fill in the blank spot.
    fgetpos (calfile, &current_fpos);
    fsetpos(calfile,  &size_bytes_fpos);
    byteswritten+=WriteULong(calfile, entrysize);    //Write entry size in bytes
    fsetpos (calfile, &current_fpos);	//Go back to the end

    byteswritten+=entrysize;



//////////////
//Write 65MHz IF FIlter for each of the bands
//////////////
    for(unsigned char band = 0; band<ifResponse65MHz.size(); band++)
    {
        //write fStart, fstop, fstep
        double fstart = ifResponse65MHz[band].GetFreqStart();
        double fstop = ifResponse65MHz[band].GetFreqStop();
        double fstep = ifResponse65MHz[band].GetFreqStep();

        if(fstep!=0)
        {

            //Write a flag
            byteswritten+=WriteUChar(calfile, ENTRY_IF_FLAT_65MHZ);
            entrysize = 0;
            fgetpos (calfile, &size_bytes_fpos);	//Store this locaiton for later, we want to go back here and write the entry size later
            WriteULong(calfile, 0);   	//Dummy entry size for now
            entrysize+=WriteUChar(calfile, portNumber); //Write the port
            entrysize+=WriteUChar(calfile, band); //Write the band

            JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"\n");
            JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"    Writing IF Flatness Values for 65MHz filter for port %u  band %u\n", portNumber, band);



            JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"        Fstep = %f  Fstart = %f  Fstop = %f\n", fstep, fstart, fstop);
            entrysize+=WriteDouble(calfile, fstart);
            entrysize+=WriteDouble(calfile, fstop);
            entrysize+=WriteDouble(calfile, fstep);
            double calf;
            if(fstep!=0.0)
            {



                for(double frq=fstart; frq<=fstop; frq+=fstep)
                {
                    if(ifResponse65MHz[band].GetCalfactor(frq, calf)==0)
                    {

                        entrysize+=WriteDouble(calfile, calf);
                        JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"        Frequency %f Calfactor %f\n", frq, calf);

                    } else
                    {
                        JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"    %f ****\n", frq );
                        fprintf(drvr?drvLogFD:stderr, "Error Writing IF flatness calfactors. Invalid frequency\n");
                    }




                }
            } else
            {
                fprintf(drvr?drvLogFD:stderr, "ERROR Writing IF flatness calfactors. Fstep is ZERO!\n");


            }

            //Go back up to the location for the Entry size, and fill in the blank spot.
            fgetpos (calfile, &current_fpos);
            fsetpos(calfile,  &size_bytes_fpos);
            byteswritten+=WriteULong(calfile, entrysize);    //Write entry size in bytes
            fsetpos (calfile, &current_fpos);	//Go back to the end


            byteswritten+=entrysize;
        }
        else
        {
            fprintf(drvr?drvLogFD:stderr, "Warning:: Not Writing 65MHz IF Flatness Calfactors for Band %u. Fstep is ZERO!\n", band);


        }
    }
//////////////
//Write 200MHz IF FIlter for each of the bands
//////////////

    for(unsigned char band = 0; band<ifResponse200MHz.size(); band++) //NOTE, NOT WRITING THE FM BAND AT THE MOMENT
    {

        //write fStart, fstop, fstep
        double fstart = ifResponse200MHz[band].GetFreqStart();
        double fstop = ifResponse200MHz[band].GetFreqStop();
        double fstep = ifResponse200MHz[band].GetFreqStep();

        if(fstep!=0)
        {

            //Write a flag
            byteswritten+=WriteUChar(calfile, ENTRY_IF_FLAT_200MHZ);
            entrysize = 0;
            fgetpos (calfile, &size_bytes_fpos);	//Store this locaiton for later, we want to go back here and write the entry size later
            WriteULong(calfile, 0);   	//Dummy entry size for now
            entrysize+=WriteUChar(calfile, portNumber); //Write the port
            entrysize+=WriteUChar(calfile, band); //Write the band

            JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"\n");
            JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"    Writing IF Flatness Values for 200MHz filter for port %u band %u\n", portNumber, band);




            JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"        Fstep = %f  Fstart = %f  Fstop = %f\n", fstep, fstart, fstop);

            entrysize+=WriteDouble(calfile, fstart);
            entrysize+=WriteDouble(calfile, fstop);
            entrysize+=WriteDouble(calfile, fstep);
            double calf;
            if(fstep != 0.0)
            {



                for(double frq=fstart; frq<=fstop; frq+=fstep)
                {
                    if(ifResponse200MHz[band].GetCalfactor(frq, calf)==0)
                    {

                        entrysize+=WriteDouble(calfile, calf);
                        //JAMES_DEBUG printf("    %f %f\n", frq, calf);
                        JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"        Frequency %f Calfactor %f\n", frq, calf);


                    } else
                    {
                        JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"    %f ****\n", frq );
                        fprintf(drvr?drvLogFD:stderr, "Error Writing IF flatness calfactors. Invalid frequency\n");
                    }




                }
            } else
            {
                fprintf(drvr?drvLogFD:stderr, "Warning:: Writing IF flatness calfactors. Fstep is ZERO!\n");


            }


            //Go back up to the location for the Entry size, and fill in the blank spot.
            fgetpos (calfile, &current_fpos);
            fsetpos(calfile,  &size_bytes_fpos);
            byteswritten+=WriteULong(calfile, entrysize);    //Write entry size in bytes
            fsetpos (calfile, &current_fpos);	//Go back to the end

            byteswritten+=entrysize;
        }
        else
        {
            fprintf(drvr?drvLogFD:stderr, "Warning:: Not Writing 200MHz IF Flatness Calfactors for Band %u. Fstep is ZERO!\n", band);


        }
    }

    JAMES_DEBUG fprintf(drvr?drvLogFD:stderr,"Total Byteswritten is = %lu\n", byteswritten);
    fflush(calfile);

    return(0);
}
long ReceiveCalTable::ReadIfFlatnessEntryFromFile(FILE *thefile, unsigned long entryLength, bool MHZ65FILTER)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }

    unsigned long byte_read = 0;
    unsigned long remaining;
    long result;



    //Get the band number
    unsigned char bandn;
    result =  ReadUChar(thefile, bandn);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    JAMES_DEBUG {
        fprintf(drvr?drvLogFD:stdout,"    Band Number = %u\n", bandn);
        fprintf(drvr?drvLogFD:stdout,"    Entry Length = %lu\n", entryLength);
    }



    IfResponse *ifr;

    if(MHZ65FILTER)
    {
        if(ifResponse65MHz.size()<=bandn)
        {
            JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        If Response Vector Too Small, Resizing to %u\n", bandn+1);
            ifResponse65MHz.resize(bandn+1);
        }

        ifr = ifResponse65MHz[bandn].GetPtr();
    }
    else
    {

        if(ifResponse200MHz.size()<=bandn)
        {
            JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        If Response Vector Too Small, Resizing to %u\n", bandn+1);
            ifResponse200MHz.resize(bandn+1);
        }
        ifr = ifResponse200MHz[bandn].GetPtr();

    }


    double fStart, fStop, fStep;

    fStart = 0.0;
    result = ReadDouble(thefile, fStart);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    fStop = 0.0;
    result = ReadDouble(thefile, fStop);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    fStep = 0.0;
    result = ReadDouble(thefile, fStep);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;


    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"MHz65 IF Response: Fstart %f   Fstop %f  Fstep %f\n", fStart, fStop, fStep);



    //Setup The table
    ifr->SetTableParameters( fStart,  fStop,  fStep);

    double temp_calf;
    double temp_freq = fStart;

    JAMES_DEBUG {
        fprintf(drvr?drvLogFD:stdout,"    Band Number = %u\n", bandn);
        fprintf(drvr?drvLogFD:stdout,"    Entry Length = %lu\n", entryLength);
    }

    remaining = (entryLength-byte_read)/( SIZE_BYTES_DOUBLE);
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"If flatness calfactor remaining= %lu\n", remaining);
    for(unsigned long aindex=0; aindex<remaining; aindex++)
    {
        temp_calf = 0;

        result = ReadDouble(thefile, temp_calf);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;

        ifr->AddCalfactor(temp_freq, temp_calf);

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    %f  %f\n", temp_freq, temp_calf);

        temp_freq+=fStep;
    }
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"\n");


    return(byte_read);

}
long ReceiveCalTable::ReadIfDsaEntryFromFile(FILE *thefile, unsigned long entryLength)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }

    unsigned long byte_read = 0;
    unsigned long remaining;
    unsigned long temp_key;
    double temp_db;
    long result;

    remaining = (entryLength-byte_read)/(SIZE_BYTES_ULONG+SIZE_BYTES_DOUBLE); //remaining pairs of ulong and dbl

//JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"If calfactor remaining= %u\n", remaining);
    for(unsigned long aindex=0; aindex<remaining; aindex++)
    {

        result = ReadULong(thefile, temp_key);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;

        temp_db = 0.0;
        result = ReadDouble(thefile, temp_db);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        If calfactor    Key = %lu     dB = %f  \n",   temp_key,  temp_db);
        //fprintf(drvr?drvLogFD:stdout,"        If calfactor    Key = %lu     dB = %f  \n",   temp_key,  temp_db);

        AddIfCalfactor(temp_key, temp_db);



    }


    return(byte_read);


}
long ReceiveCalTable::ReadRxEntryFromFile(FILE *thefile,   unsigned long entryLength)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }

    unsigned long byte_read = 0;
    unsigned long remaining;
    unsigned long temp_key;


    double temp_freq;
    double temp_dbm;

    long result = ReadDouble(thefile, temp_freq);
    if(result <0) return(CAL_FILE_ERROR);
    byte_read+=result;


    remaining = (entryLength-byte_read)/(SIZE_BYTES_ULONG+SIZE_BYTES_DOUBLE); //remaining pairs of ulong and dbl

    for(unsigned long aindex=0; aindex<remaining; aindex++)
    {

        result = ReadULong(thefile, temp_key);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;



        temp_dbm = 0.0;
        result = ReadDouble(thefile, temp_dbm);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;


        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Freq = %f     Key = %lu     dB = %f  \n", temp_freq, temp_key,  temp_dbm);
        AddCalfactor(temp_freq,temp_key, temp_dbm);

    }

    return(byte_read);

}
NH_FREQUENCY_CAL_BANDS ReceiveCalTable::GetCalibrationBand(const double frequency)
{

    NH_FREQUENCY_CAL_BANDS band = NH_4p2_6_BAND;
    if(frequency<4.2e9)
        band =  NH_2p1_2p5_BAND;
    if(frequency<2.1e9)
        band = NH_1p2_1p6_BAND;
    if(frequency<1.2e9)
        band = NH_470_920_BAND;
    if(frequency<470e6)
        band = NH_300_440_BAND;
   // if(frequency<300e6)			//Not going to calibrate the FM band.....
   //     band = NH_FM_BAND;

    return(band);


}
IfResponse* ReceiveCalTable::GetIf65MHzResponsePointer(const NH_FREQUENCY_CAL_BANDS &band)
{


    // if(ifResponse65MHz.size()<=band)
    //     ifResponse65MHz.resize(band+1);

    return(ifResponse65MHz[band].GetPtr());

}
IfResponse* ReceiveCalTable::GetIf65MHzResponsePointer(const double frequency)
{

    return(GetIf65MHzResponsePointer(GetCalibrationBand(frequency)));

}
IfResponse* ReceiveCalTable::GetIf200MHzResponsePointer(const NH_FREQUENCY_CAL_BANDS &band)
{

//if(ifResponse200MHz.size()<=band)
    //      ifResponse200MHz.resize(band+1);

    return(ifResponse200MHz[band].GetPtr());


}
IfResponse* ReceiveCalTable::GetIf200MHzResponsePointer(const double frequency)
{
    return(GetIf200MHzResponsePointer(GetCalibrationBand(frequency)));

}

IfResponse::IfResponse()
{
    ClearTable();

}
IfResponse::~IfResponse()
{
    ClearTable();


}
void IfResponse::ClearTable()
{
    freqResponse.clear();
    freqStart = 0.0;
    freqStop = 0.0;
    freqStepSz = 0.0;


}
IfResponse* IfResponse::GetPtr()
{
    return(this);


}
void IfResponse::AddCalfactor(const double &frequency, const double &calfactor)
{
    int idxBef, idxAft;

    if(freqResponse.size() == 0)
    {
        fprintf(drvr?drvLogFD:stderr, "Error:;IfResponse -> Table Parameters Not Set!\n");
        return;
    }

    GetTableIndex(frequency, idxBef, idxAft);

    if(idxBef!=idxAft)
    {
        fprintf(drvr?drvLogFD:stderr, "Error::IfResponse -> Frequency %f is not an integer multiple of the step size %f\n", frequency, freqStepSz);
        return;

    }
    freqResponse[idxBef] = calfactor;


}
int IfResponse::GetCalfactor(const double &frequency,  double &calfactor)
{
    int idxBef, idxAft, retVal = 0;

    if(freqResponse.size() == 0)
    {
        fprintf(drvr?drvLogFD:stderr, "Error:;IfResponse -> Table Parameters Not Set!\n");
        calfactor = 0.0;
        return(drvr?NH_BAD_CAL_FACTOR_I:-1);
    }

    GetTableIndex(frequency, idxBef, idxAft);
    if(idxBef!=idxAft)
    {
        retVal = NH_CAL_FACTOR_INTERPOLATING;

        double fbefore, fafter;
        fbefore = (idxBef*freqStepSz) + freqStart;
        fafter  = (idxAft*freqStepSz) + freqStart;

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Fbefore = %f  Fafter = %f\n", fbefore, fafter);

        calfactor=ScalarLinearInterpolate(frequency,fbefore, fafter, freqResponse[idxBef], freqResponse[idxAft]);

    }
    else
    {
        calfactor = freqResponse[idxBef];

    }
    return(retVal);


}
void IfResponse::GetTableIndex(const double &freq, int &idxBefore, int &idxAfter)
{
    idxBefore = 0;
    idxAfter = 0;
    if(freqStepSz == 0.0)
    {
        fprintf(drvr?drvLogFD:stderr, "Error::IfResponse -> Frequency Step Not Set!\n");
        return;
    }
    if(freq<freqStart)
    {
        fprintf(drvr?drvLogFD:stderr, "Error::IfResponse -> Frequency %f is below table minimum %f\n", freq, freqStart);
        return;
    }
    if(freq>freqStop)
    {
        fprintf(drvr?drvLogFD:stderr, "Error::IfResponse -> Frequency %f is above table maximum %f\n", freq, freqStop);
        return;
    }


    idxBefore = (int)floor((freq-freqStart)/freqStepSz);
    idxAfter = (int)ceil((freq-freqStart)/freqStepSz);


}

void IfResponse::SetTableParameters(const double &fStart, const double &fStop, const double &fStep)
{

    if(fStep!=0.0)
    {

        int nFactors = (int)(fabs(fStart-fStop)/fStep) + 1;

        freqStart = fStart;
        freqStop = fStop;
        if(freqStart>freqStop)
        {
            fprintf(drvr?drvLogFD:stderr, "Error::IfResponse -> Freq start must be less than Freq stop. Going to flipp them around\n");
            freqStart = fStop;
            freqStop = fStart;
        }

        freqStepSz = fStep;
        freqResponse.resize(nFactors, 0);
    }
    else
    {
        fprintf(drvr?drvLogFD:stderr, "Error::IfResponse -> Freq Step Must Not Be Zero\n");
        freqResponse.clear();
        freqStart = 0.0;
        freqStop = 0.0;
        freqStepSz = 0.0;


    }


}

//////////////////////////////////////////////////////////////////////////

NhBoardInfo::NhBoardInfo()
{
}

unsigned long NhBoardInfo::WriteToFile(FILE *thefile)
{
    if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:NhBoardInfo::WriteToFile -> File not open\n");
        return(0);
    }
    ///////////////////////////////////////////////////////////////////
    //Unsigned Long     FLAG = ENTRY_BOARD_INFO
    //Unsigned Long     Entry SIze in bytes
    //------------------------------------------
    //Unsigned Long     Number of characters in Part Number +1 for termination character
    //char[]            String of part number
    //----------------------------------------
    //Unsigned Long     Number of characters in Serial Number +1 for termination
    //char[]            String of serial number
    //----------------------------------------
    //Unsigned Long     Number of characters in Revision +1 for termination
    //char[]            String of revision
    //////////////////////////////////////////////////////////////

    unsigned long byteswritten=0;
    fpos_t  current_fpos, size_bytes_fpos;
    unsigned long entrysize = 0;

    byteswritten+=WriteUChar(thefile, ENTRY_BOARD_INFO);

    fgetpos (thefile, &size_bytes_fpos);	  //Store this locaiton for later, we want to go back here and write the entry size later
    WriteULong(thefile, 0);   	            //Dummy entry size for now

    JAMES_DEBUG {
        fprintf(drvr?drvLogFD:stdout,"\n");
        fprintf(drvr?drvLogFD:stdout,"    Writing Board Info For Type %u\n", (unsigned)bType);
        fprintf(drvr?drvLogFD:stdout,"        PN %s\n", PartNum.c_str());
        fprintf(drvr?drvLogFD:stdout,"        SN %s\n", SerialNum.c_str());
        fprintf(drvr?drvLogFD:stdout,"        RV %s\n", Revision.c_str());
    }

    entrysize+=WriteULong(thefile, (unsigned long)bType);

    unsigned long strsize = PartNum.size()+1;
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        PN Size = %lu\n", strsize);
    entrysize+=WriteULong(thefile, strsize);
    entrysize+=WriteString(thefile, PartNum);

    strsize = SerialNum.size()+1;
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        SN Size = %lu\n", strsize);
    entrysize+=WriteULong(thefile, strsize);
    entrysize+=WriteString(thefile, SerialNum);

    strsize = Revision.size()+1;
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        RV Size = %lu\n", strsize);
    entrysize+=WriteULong(thefile, strsize);
    entrysize+=WriteString(thefile, Revision);


    //Go back up to the location for the Entry size, and fill in the blank spot.
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"        ENTRY Size = %lu\n", entrysize);
    fgetpos (thefile, &current_fpos);
    fsetpos(thefile,  &size_bytes_fpos);
    byteswritten+=WriteULong(thefile, entrysize);    //Write entry size in bytes
    fsetpos (thefile, &current_fpos);	//Go back to the end

    byteswritten+=entrysize;

    return(byteswritten);

}

long NhBoardInfo::ReadFromFile(FILE *thefile)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }

    unsigned long byte_read = 0;
    long result;

    //Board type
    unsigned long boardTypeNum;
    result = ReadULong(thefile, boardTypeNum);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    bType = (NH_BOARD_TYPE)boardTypeNum;

    unsigned long numchars;

    result = ReadULong(thefile, numchars);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    result = ReadString( thefile,   numchars, PartNum);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;


    result = ReadULong(thefile, numchars);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    result = ReadString( thefile,   numchars, SerialNum);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    result = ReadULong(thefile, numchars);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    result = ReadString( thefile,   numchars, Revision);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;


    return(byte_read);
}
///////////////////////////////////////////////////////////////////////////
//Night Hawk Cal Table stuff
///////////////////////////////////////////////////////////////////////////
NightHawkCalTable::NightHawkCalTable()
{

    Receiver.clear();
    Source.ClearTable();
    Detectors.clear();


    Receiver.resize(4);
    Detectors.resize(4);

    for(int i =0; i<4; i++)
    {
        Receiver[i].SetPortNumber(i+1);
        Detectors[i].SetPortNumber(i+1);

    }


    BaseboardInfo.bType = NH_BASEBOARD;
    SynthesizerInfo.bType = NH_SYNTHESIZER;
    SourceInfo.bType = NH_SOURCE;
    ReceiveInfo.bType = NH_FEM;
    DigitizerInfo.bType = NH_DIG;
    AwgInfo.bType = NH_AWG;
    UnitInfo.bType = NH_UNIT;
    LedInfo.bType = NH_LED;

    TemperatureC = NH_DEFAULT_CAL_TEMP;//-99.9; //really cold
    TableVersion = CALVERSION;
    FileVersion = 0;

}
NightHawkCalTable::~NightHawkCalTable()
{

    Receiver.clear();
    Source.ClearTable();
    Detectors.clear();

}


int NightHawkCalTable::ReadFromFile(std::string filepathname)
{

    int sts = CAL_OK;


    long int 		m_current_position;
    fpos_t  current_fpos;
    long	file_size;

    fprintf(drvr?drvLogFD:stderr,"Opening Calibration File: %s\n", filepathname.c_str());

    /*0pen the file for reading bytes*/
    FILE *calfile = NULL;
    calfile = fopen (filepathname.c_str(), "rb");
    if (calfile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "Error opening calfile!!\n");
        return(CAL_FILE_ERROR);
    }

    m_current_position = ftell(calfile);


    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"********NightHawkCalTable::ReadFromFile***********\n");
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Current position is = %li\n", m_current_position);

    /*Find the current size of the file */
    sts = fgetpos (calfile, &current_fpos);
    fseek(calfile, 0, SEEK_END);
    file_size = ftell (calfile);
    sts = fsetpos(calfile, &current_fpos);

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"File size (bytes) is = %li\n\n\n", file_size);

    bool got_header_data = false;
    unsigned long ENTRY_LEN, entry_len = 0;
    unsigned char ENTRY_TYPE, entry_type = ENTRY_NONE;
    unsigned long byte_read;
    long result;
    int retval;
    long int record_offset;


    while(!feof(calfile))		//loop over entire file for each entry, discover the entries
    {
        ENTRY_LEN  = entry_len;
        ENTRY_TYPE = entry_type;

        byte_read = 0;

        m_current_position = ftell(calfile);

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"\n********************************************\n");

        //Make sure there's enough data to read the entry type
        if((m_current_position+1)>=file_size)
        {
            break;

        }

        //Get the entry type
        result = fread(&ENTRY_TYPE, 1,1,calfile);
        if(result != 1)
        {
            fprintf(drvr?drvLogFD:stderr, "ERROR reading\n");
            return(CAL_FILE_ERROR);
        }

        ENTRY_LEN = 0;
        result = fread(&ENTRY_LEN, 4,1,calfile);
        if(result != 1)
        {
            fprintf(drvr?drvLogFD:stderr, "ERROR reading\n");
            return(CAL_FILE_ERROR);
        }

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"\n");
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Rec Len at check %lu\n", ENTRY_LEN);
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Current Position %li\n", m_current_position);
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"file_size %lu\n\n", file_size);

        /* Make sure the file is long enough for a full record */
        if ((m_current_position + ENTRY_LEN) > file_size)
        {
            JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"File is not long enough for the current record...\n");
            JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    *********BREAK**\n");
            break;
        }

        if(ENTRY_LEN != 0)
        {


            if(ENTRY_TYPE == ENTRY_RX)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"RX ENTRY FOUND\n");
                //ENTRY_RX is...
                //ENTRY_type
                //ENTRY_LEN in Bytes
                //Port Number (uchar)
                //Frequency (double);
                //Key (Ulong)
                //Calfactor (double)
                //key, calfactor, key, calfactor..etc etc

                //Get the port number
                unsigned char portn;
                retval =  ReadUChar(calfile, portn);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading RX Entry\n");
                    break;
                }
                byte_read+=retval;

                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Port Number = %u\n", portn);

                retval = Receiver[portn-1].ReadRxEntryFromFile(calfile, ENTRY_LEN-byte_read);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading RX Entry for port %u\n", portn);
                    break;
                }
                byte_read+=retval;


            }
            if(ENTRY_TYPE == ENTRY_IF)      //IF DSA
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"IF DSA ENTRY FOUND\n");
                //ENTRY_IF is...
                //ENTRY_type
                //ENTRY_LEN in Bytes
                //Port Number (uchar)
                //Key (Ulong)
                //Calfactor (double)
                //key, calfactor, key, calfactor..etc etc

                //Get the port number
                unsigned char portn;
                retval =  ReadUChar(calfile, portn);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading IF DSA Entry\n");
                    break;
                }
                byte_read+=retval;

                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Port Number = %u\n", portn);

                retval = Receiver[portn-1].ReadIfDsaEntryFromFile(calfile, ENTRY_LEN-byte_read);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading IF DSA Entry for port %u\n", portn);
                    break;
                }
                byte_read+=retval;




            }
            if(ENTRY_TYPE == ENTRY_IF_FLAT_65MHZ)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"IF FLATNESS ENTRY FOUND. 65MHz Filter\n");

                //ENTRY_IF_FLAT_65MHz is...
                //ENTRY_type
                //ENTRY_LEN in Bytes
                //Port Number (uchar)
                //Band Number (uchar)
                //Key (Ulong)
                //Calfactor (double)
                //key, calfactor, key, calfactor..etc etc

                //Get the port number
                unsigned char portn;
                retval =  ReadUChar(calfile, portn);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading IF FLATNESS Entry\n");
                    break;
                }
                byte_read+=retval;

                JAMES_DEBUG {
                    fprintf(drvr?drvLogFD:stdout,"    Port Number = %u\n", portn);
                    fprintf(drvr?drvLogFD:stdout,"    Entry Len = %lu\n", ENTRY_LEN);
                    fprintf(drvr?drvLogFD:stdout,"    Byte Readd = %lu\n", byte_read);
                }




                retval = Receiver[portn-1].ReadIfFlatnessEntryFromFile(calfile, ENTRY_LEN-byte_read, true);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading IF Flatness Entry for port %u\n", portn);
                    break;
                }
                byte_read+=retval;


            }
            if(ENTRY_TYPE == ENTRY_IF_FLAT_200MHZ)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"IF FLATNESS ENTRY FOUND. 200MHz Filter\n");
                //ENTRY_IF_FLAT_200MHz is...
                //ENTRY_type
                //ENTRY_LEN in Bytes
                //Port Number (uchar)
                //Band number (uchar)
                //Key (Ulong)
                //Calfactor (double)
                //key, calfactor, key, calfactor..etc etc

                //Get the port number
                unsigned char portn;
                retval =  ReadUChar(calfile, portn);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading IF FLATNESS Entry\n");
                    break;
                }
                byte_read+=retval;

                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Port Number = %u\n", portn);

                retval = Receiver[portn-1].ReadIfFlatnessEntryFromFile(calfile, ENTRY_LEN-byte_read, false);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading IF Flatness Entry for port %u\n", portn);
                    break;
                }
                byte_read+=retval;



            }
            if(ENTRY_TYPE == ENTRY_GENERATOR_ID)
            {
                JAMES_DEBUG {
                    fprintf(drvr?drvLogFD:stdout,"CAL GEN ID ENTRY FOUND\n");
                    fprintf(drvr?drvLogFD:stdout,"    Num characters = %lu\n", ENTRY_LEN);
                }

                std::string temps;
                retval = ReadString(calfile, ENTRY_LEN, temps);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading Generator Id\n");
                    break;
                }

                calGeneratorIdString = temps;
                byte_read+=retval;
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Generator ID String = %s\n", calGeneratorIdString.c_str());

            }
            if(ENTRY_TYPE == ENTRY_DMM_ID)
            {
                JAMES_DEBUG {
                    fprintf(drvr?drvLogFD:stdout,"CAL DMM ID ENTRY FOUND\n");
                    fprintf(drvr?drvLogFD:stdout,"    Num characters = %lu\n", ENTRY_LEN);
                }

                std::string temps;
                retval = ReadString(calfile, ENTRY_LEN, temps);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading DMM Id\n");
                    break;
                }

                calDmmIdString = temps;
                byte_read+=retval;
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    DMM ID String = %s\n", calDmmIdString.c_str());

            }
            if(ENTRY_TYPE == ENTRY_BOARD_INFO)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"NH BOARD INFO BLOCK FOUND\n");

                NhBoardInfo tempBoardInfo;
                retval = tempBoardInfo.ReadFromFile(calfile);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading Board Info Block\n");
                    break;
                }
                byte_read+=retval;

                NH_BOARD_TYPE bType = tempBoardInfo.bType;

                switch(bType)
                {
                case(NH_BASEBOARD):
                    BaseboardInfo = tempBoardInfo;
                    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Baseboard\n");
                    break;
                case(NH_SYNTHESIZER):
                    SynthesizerInfo = tempBoardInfo;
                    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Synth\n");
                    break;
                case(NH_SOURCE):
                    SourceInfo = tempBoardInfo;
                    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Source\n");
                    break;
                case(NH_FEM):
                    ReceiveInfo = tempBoardInfo;
                    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    FEM\n");
                    break;
                case(NH_DIG):
                    DigitizerInfo = tempBoardInfo;
                    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    DIG\n");
                    break;
                case(NH_AWG):
                    AwgInfo = tempBoardInfo;
                    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    AWG\n");
                    break;
                case(NH_UNIT):
                    UnitInfo = tempBoardInfo;
                    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    UNIT\n");
                    break;
                case(NH_LED):
                    LedInfo = tempBoardInfo;
                    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    LED\n");
                    break;
                default:
                    fprintf(drvr?drvLogFD:stdout,"Unknown Board Info\n");
                    break;
                }

                JAMES_DEBUG {
                    fprintf(drvr?drvLogFD:stdout,"        PN %s\n", tempBoardInfo.PartNum.c_str());
                    fprintf(drvr?drvLogFD:stdout,"        SN %s\n", tempBoardInfo.SerialNum.c_str());
                    fprintf(drvr?drvLogFD:stdout,"        RV %s\n", tempBoardInfo.Revision.c_str());
                }


            }
            if(ENTRY_TYPE == ENTRY_START_TIME)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"START TIME ENTRY FOUND\n");
                time_t thetime;
                retval = ReadTimeFromFile(calfile, thetime);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading time info\n");
                    break;
                }
                byte_read+=retval;
                startTime = thetime;


            }
            if(ENTRY_TYPE == ENTRY_STOP_TIME)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"STOP TIME ENTRY FOUND\n");
                time_t thetime;
                retval = ReadTimeFromFile(calfile, thetime);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading time info\n");
                    break;
                }
                byte_read+=retval;
                stopTime = thetime;


            }
            if(ENTRY_TYPE == ENTRY_DIG_DC_IF)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"DIGITIZER IF PATH DC NULL ENTRY FOUND\n");
                retval = Digitizer.ReadIfDcNullFromFile(calfile);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading Digitizer DC null\n");
                    break;
                }
                byte_read+=retval;

            }
            if(ENTRY_TYPE == ENTRY_AWG_ADC)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"AWG ADC ENTRY FOUND\n");
                retval = Awg.ReadCalAdcFromFile(calfile);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading AWG ADC Calfactors\n");
                    break;
                }
                byte_read+=retval;
            }
            if(ENTRY_TYPE == ENTRY_AWG_DAC_CAL)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"ENTRY AWG DAC CAL FOUND\n");
                if(ENTRY_LEN!=(24*SIZE_BYTES_DOUBLE))
                {
                    fprintf(drvr?drvLogFD:stderr, "Error Reading AWG Calfactors, Entry is incorrect length\n");
                    break;
                }

                retval = Awg.ReadCalDacFactorsFromFile(calfile);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error Reading AWG Calfactors\n");
                    break;
                }
                byte_read+=retval;

            }
            if(ENTRY_TYPE == ENTRY_AWG_GAIN_POLY)
            {
            
                //JAMES_DEBUG 
                fprintf(drvr?drvLogFD:stdout,"ENTRY AWG DAC CURRENT CALFACTORS FOUND\n");
                if(ENTRY_LEN!=(12*SIZE_BYTES_DOUBLE))
                {
                    fprintf(drvr?drvLogFD:stderr, "Error Reading AWG Current Calfactors, Entry is incorrect length\n");
                    break;
                }
            
                retval = Awg.ReadDacCurrentFactorsFromFile(calfile);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error Reading AWG Calfactors\n");
                    break;
                }
                byte_read+=retval;
            
            
            }
            if(ENTRY_TYPE == ENTRY_MOD_DC_NULL)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"ENTRY MOD DC NULL FOUND\n");
                retval = Mod.ReadDcNullFromFile(calfile,ENTRY_LEN );
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading DC Null Calfactors\n");
                    break;
                }
                byte_read+=retval;
            }
            if(ENTRY_TYPE == ENTRY_MOD_FACTORS)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"ENTRY MOD FACTORS FOUND\n");
                retval = Mod.ReadModFactorsFromFile(calfile,ENTRY_LEN );
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading MOD Calfactors\n");
                    break;
                }
                byte_read+=retval;
                Mod.ComputeAverageIqSkew();
            }


            if(ENTRY_TYPE == ENTRY_SRC)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"SOURCE ENTRY FOUND\n");


                retval = Source.ReadSourceFromFile(calfile, ENTRY_LEN);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading Source Entry\n");
                    break;
                }
                byte_read+=retval;

            }
            if(ENTRY_TYPE == ENTRY_RMS)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"REFERENCE DETECTOR ENTRY FOUND\n");

                //Get the port number
                unsigned char portn;
                retval =  ReadUChar(calfile, portn);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading RMS Entry\n");
                    break;
                }
                byte_read+=retval;

                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Port Number = %u\n", portn);

                retval = Detectors[portn-1].ReadFromFile(calfile, ENTRY_LEN-byte_read);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading RMS Entry for port %u\n", portn);
                    break;
                }
                byte_read+=retval;

            }
            if(ENTRY_TYPE == ENTRY_FE_SRC_DSA)
            {
                JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"SOURCE DSA3 ENTRY FOUND\n");
                retval = Source.ReadFeDsaFromFile(calfile, ENTRY_LEN);
                if(retval<0)
                {
                    fprintf(drvr?drvLogFD:stderr, "Error reading DSA3 Entry\n");
                    break;
                }
                byte_read+=retval;
            }

            if(ENTRY_TYPE == ENTRY_VERSION)
            {

                JAMES_DEBUG printf("VERSION ENTRY FOUND\n");
                if(ENTRY_LEN!=SIZE_BYTES_UCHAR)
                {
                    fprintf(stderr, "Error reading Version Info \n");
                    break;

                }
                retval = ReadUChar(calfile, FileVersion);
                if(retval<0)
                {
                    fprintf(stderr, "Error reading Version Info \n");
                    FileVersion = 0;
                    break;
                }
                JAMES_DEBUG printf("Version is = %u\n", FileVersion);
                byte_read+=retval;
            }
            if(ENTRY_TYPE == ENTRY_TEMPERATURE)
            {

                JAMES_DEBUG printf("TEMPERATURE ENTRY FOUND\n");
                if(ENTRY_LEN!=SIZE_BYTES_DOUBLE)
                {
                    fprintf(stderr, "Error reading Temperature Info \n");
                    break;

                }
                retval = ReadDouble(calfile, TemperatureC);
                if(retval<0)
                {
                    fprintf(stderr, "Error reading Temperature Info \n");
                    TemperatureC = -99.9;
                    break;
                }
                JAMES_DEBUG printf("Temperature is = %f\n", TemperatureC);
                byte_read+=retval;
            }

            if(ENTRY_TYPE == ENTRY_LJC)
            {
                JAMES_DEBUG printf("LJC ENTRY FOUND\n");


                retval = ReadLjcFromFile(calfile, ENTRY_LEN);
                if(retval<0)
                {
                    fprintf(stderr, "Error reading LJC Entry\n");
                    break;
                }
                byte_read+=retval;

            }
            if(ENTRY_TYPE == ENTRY_DIG_BB)
            {
                JAMES_DEBUG printf("Digitizer Baseband Entry Found\n");


                retval = Digitizer.ReadBBFromFile(calfile,ENTRY_LEN);
                if(retval<0)
                {
                    fprintf(stderr, "Error reading Digitizer BB Entry\n");
                    break;
                }
                byte_read+=retval;

            }
            if(ENTRY_TYPE == ENTRY_SRC_FILT_BYPASS )
            {
                JAMES_DEBUG printf("Source Filter Bypass Offset Factor Entry Found\n");


                retval = Source.ReadFilterBypassDeltaFromFile(calfile);
                if(retval<0)
                {
                    fprintf(stderr, "Error reading Source Filter bypass offset factor\n");
                    break;
                }
                byte_read+=retval;
            }
            
             if(ENTRY_TYPE == ENTRY_SRC_MAX_POUT_DSA)
            {
                JAMES_DEBUG printf("ENTRY SOURCE MAX POUT DSA FOUND!\n"); 
                retval = Source.ReadMinDsa1FromFile(calfile, ENTRY_LEN);
                byte_read+=retval;
            }
            
            if(ENTRY_TYPE == ENTRY_MOD_PATH_POINTS )
            {
                JAMES_DEBUG printf("ENTRY MODULATOR PATH SWITCH POINT FOUND!\n"); 
                retval = Mod.ReadPathSwitchPointsFromFile(calfile, ENTRY_LEN);
                byte_read+=retval;
            }
            if(ENTRY_TYPE == ENTRY_SRC_PATH_POINTS )
            {
                JAMES_DEBUG printf("ENTRY SRC PATH SWITCH POINT FOUND!\n"); 
                retval = Source.ReadPathSwitchPointsFromFile(calfile, ENTRY_LEN);
                byte_read+=retval;
            }


        }   //if ENTRY_LEN != 0
        else
            printf("Entry Length is ZERO!!!\n");
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Byte Read %li\n", byte_read);
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Rec Len %lu\n", ENTRY_LEN);
        record_offset = ENTRY_LEN - byte_read;
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Record Offset = %li\n", record_offset);
        sts = fseek(calfile, record_offset, SEEK_CUR);
        got_header_data 	= false;
    }


    fclose(calfile);
    calfile = NULL;
    
    
    //If the version of the calfile is less than the version of the table, setup the proper 
    //valid frequency limits if required. 
    SetFrequencyLimitsBasedOnVersion();

    return(0);

}
unsigned long NightHawkCalTable::WriteDmmIdToFile(FILE *thefile)
{
    unsigned long byteswritten=0;

    byteswritten+=WriteUChar(thefile, ENTRY_DMM_ID );
    byteswritten+=WriteIdString(thefile, calDmmIdString);

    return(byteswritten);

}
unsigned long NightHawkCalTable::WriteVersionToFile(FILE *thefile)
{
    unsigned long byteswritten=0;

    byteswritten+=WriteUChar(thefile, ENTRY_VERSION );
    byteswritten+=WriteULong(thefile, SIZE_BYTES_UCHAR);
    byteswritten+=WriteUChar(thefile, TableVersion);

    return(byteswritten);

}
unsigned long NightHawkCalTable::WriteTemperatureToFile(FILE *thefile)
{
    unsigned long byteswritten=0;

    byteswritten+=WriteUChar(thefile, ENTRY_TEMPERATURE );
    byteswritten+=WriteULong(thefile, SIZE_BYTES_DOUBLE);
    byteswritten+=WriteDouble(thefile, TemperatureC);

    return(byteswritten);

}

unsigned long NightHawkCalTable::WriteGenIdToFile(FILE *thefile)
{
    unsigned long byteswritten=0;
    fprintf(drvr?drvLogFD:stdout,"Writing Generator id %s\n", calGeneratorIdString.c_str());
    //fpos_t  current_fpos, size_bytes_fpos;
    byteswritten+=WriteUChar(thefile, ENTRY_GENERATOR_ID );
    byteswritten+=WriteIdString(thefile, calGeneratorIdString);
//    unsigned long entrysize = 0;
//    fgetpos (thefile, &size_bytes_fpos);	//Store this locaiton for later, we want to go back here and write the entry size later
//    WriteULong(thefile, 0);   	//Dummy entry size for now
//
//    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"\n");
//    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Writing Generator ID: %s\n", calGeneratorIdString.c_str());
//
//
//    entrysize+=WriteString(thefile, calGeneratorIdString);
//
//
//     //Go back up to the location for the Entry size, and fill in the blank spot.
//     fgetpos (thefile, &current_fpos);
//     int ret = fsetpos(thefile,  &size_bytes_fpos);
//     byteswritten+=WriteULong(thefile, entrysize);    //Write entry size in bytes
//     fsetpos (thefile, &current_fpos);	//Go back to the end
//
//    byteswritten+=entrysize;

    return(byteswritten);
}
unsigned long NightHawkCalTable::WriteIdString(FILE *thefile, const std::string &id)
{
    fpos_t  current_fpos, size_bytes_fpos;
    unsigned long byteswritten = 0;
    unsigned long entrysize = 0;
    fgetpos (thefile, &size_bytes_fpos);	//Store this locaiton for later, we want to go back here and write the entry size later
    WriteULong(thefile, 0);   	//Dummy entry size for now

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"\n");
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Writing ID: %s\n", id.c_str());


    entrysize+=WriteString(thefile, id);


    //Go back up to the location for the Entry size, and fill in the blank spot.
    fgetpos (thefile, &current_fpos);
    fsetpos(thefile,  &size_bytes_fpos);
    byteswritten+=WriteULong(thefile, entrysize);    //Write entry size in bytes
    fsetpos (thefile, &current_fpos);	//Go back to the end

    byteswritten+=entrysize;

    return(byteswritten);


}
unsigned long NightHawkCalTable::WriteStartTimeToFile(FILE *thefile)
{
    unsigned long byteswritten=0;

    byteswritten+=WriteUChar(thefile, ENTRY_START_TIME );
    unsigned long entrysize = 0;

    byteswritten+=WriteULong(thefile, SIZE_BYTES_ULONG);
    entrysize+=WriteULong(thefile, (unsigned long)startTime);

    byteswritten+=entrysize;

    return(byteswritten);
}
unsigned long NightHawkCalTable::WriteStopTimeToFile(FILE *thefile)
{
    unsigned long byteswritten=0;

    byteswritten+=WriteUChar(thefile, ENTRY_STOP_TIME );
    unsigned long entrysize = 0;

    byteswritten+=WriteULong(thefile, SIZE_BYTES_ULONG);
    entrysize+=WriteULong(thefile, (unsigned long)stopTime);

    byteswritten+=entrysize;

    return(byteswritten);
}
long NightHawkCalTable::ReadTimeFromFile(FILE *thefile, time_t &theTime)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }

    unsigned long byte_read = 0;
    long result;
    unsigned long tempVal=0;

    result = ReadULong(thefile, tempVal);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;


    theTime = (time_t)tempVal;

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"     Time: %s\n", asctime(localtime(&theTime)));


    return(byte_read);


}

int  NightHawkCalTable::WriteToFile(std::string filepathname)
{
    std::string newname = filepathname+"_backup";
    rename(filepathname.c_str(), newname.c_str());

    /*0pen the file for writing bytes*/
    FILE *calfile = NULL;
    calfile = fopen (filepathname.c_str(), "wb");	//Open for writing
    if (calfile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "Error opening calfile!!\n");
        return(CAL_FILE_ERROR);
    }
    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Writing NightHawkCalTable To file: %s\n", filepathname.c_str());


    //Write the start time
    WriteStartTimeToFile(calfile);
    WriteStopTimeToFile(calfile);


    //Write the generator ID string, DMM Id String and Power Meter ID String
    WriteGenIdToFile(calfile);
    WriteDmmIdToFile(calfile);
    //WritePowerMeterIdToFile(calfile);


    //Write the baseboard Information
    BaseboardInfo.WriteToFile(calfile);
    SynthesizerInfo.WriteToFile(calfile);
    SourceInfo.WriteToFile(calfile);
    ReceiveInfo.WriteToFile(calfile);
    DigitizerInfo.WriteToFile(calfile);
    AwgInfo.WriteToFile(calfile);
    UnitInfo.WriteToFile(calfile); //21 Oct 2013
    LedInfo.WriteToFile(calfile); //21 Oct 2013

    //Write the Temperature and Version Information
    WriteVersionToFile(calfile);
    WriteTemperatureToFile(calfile);

    //Write the digitizer calfactors
    Digitizer.WriteToFile(calfile);


    //Write the AWG Calfactors
    Awg.WriteToFile(calfile);


    int numPorts = Receiver.size();
    for(int i = 0; i<numPorts; i++)
    {
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Writing Port Num %i\n", i+1);

        Receiver[i].WriteToFile(calfile);


    }


    //Write the modulation calfactors
    Mod.WriteToFile(calfile);

    numPorts = Detectors.size();
    for(int i = 0; i<numPorts; i++)
    {
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Writing RMS Det For Port Num %i\n", i+1);

        Detectors[i].WriteToFile(calfile);


    }


    Source.WriteToFile(calfile);
    WriteLjcToFile(calfile);

    fflush(calfile);
    fclose(calfile);

    return(0);
}

void NightHawkCalTable::ClearReceiverCalfactors()
{
    int numports = Receiver.size();
    for(int i = 0; i<numports; i++)
    {
        Receiver[i].ClearTable();
    }

    Receiver.resize(4);
    for(int i = 0; i<4; i++)
    {
        Receiver[i].SetPortNumber(i+1);
    }

}

void NightHawkCalTable::SetFrequencyLimitsBasedOnVersion()
{

    if(FileVersion<CALVERSION)
    {
        Source.ClearValidCalFreqLimit();
        for(int i = 0;i<Receiver.size();i++)
            Receiver[i].ClearValidCalFreqLimit();
    
          
        FrequencyPair thePair;
        std::vector<FrequencyPair> pairs;
        thePair.freqLow = 4.2e9;
        thePair.freqHigh = 6e9;
        pairs.push_back(thePair);
      
        
    
        thePair.freqLow = 2.1e9;
        thePair.freqHigh = 2.55e9;
        pairs.push_back(thePair);
        
        
        thePair.freqLow = 1.2e9;
        thePair.freqHigh = 1.6e9;
        pairs.push_back(thePair);

    
        thePair.freqLow = 300e6;
        thePair.freqHigh = 930e6;
        pairs.push_back(thePair);
     
    
        thePair.freqLow = 76e6;
        thePair.freqHigh = 110e6;
        pairs.push_back(thePair);
        
        Source.SetValidCalFreqLimits(pairs); 
        for(int i = 0;i<Receiver.size();i++)
            Receiver[i].SetValidCalFreqLimits(pairs);
       
    }

}
std::vector<double> NightHawkCalTable::BuildFreqList(bool BandFM, bool Band300_440, bool Band470_920, bool Band1p2_1p6, bool Band2p1_2p5, bool Band4p2_6 , bool reducedlistfordebug, bool cellularlist)
{
    std::vector<double> freqs;
    double freq;


    if(reducedlistfordebug)
    {
        freqs.push_back(7.60E+07);
        freqs.push_back(8.20E+07);
        freqs.push_back(8.30E+07);
        freqs.push_back(9.60E+07);
        freqs.push_back(9.70E+07);
        freqs.push_back(1.03E+08);
        freqs.push_back(1.04E+08);
        freqs.push_back(1.10E+08);
        freqs.push_back(3.00E+08);
        freqs.push_back(3.20E+08);
        freqs.push_back(3.30E+08);
        freqs.push_back(3.80E+08);
        freqs.push_back(3.90E+08);
        freqs.push_back(4.10E+08);
        freqs.push_back(4.20E+08);
        freqs.push_back(4.40E+08);
        freqs.push_back(4.70E+08);
        freqs.push_back(5.60E+08);
        freqs.push_back(5.70E+08);
        freqs.push_back(6.50E+08);
        freqs.push_back(6.60E+08);
        freqs.push_back(7.40E+08);
        freqs.push_back(7.50E+08);
        freqs.push_back(8.30E+08);
        freqs.push_back(8.40E+08);
        freqs.push_back(9.30E+08);
        freqs.push_back(1.26E+09);
        freqs.push_back(1.34E+09);
        freqs.push_back(1.42E+09);
        freqs.push_back(1.50E+09);
        freqs.push_back(1.58E+09);
        freqs.push_back(1.66E+09);
        freqs.push_back(2.16E+09);
        freqs.push_back(2.22E+09);
        freqs.push_back(2.23E+09);
        freqs.push_back(2.29E+09);
        freqs.push_back(2.30E+09);
        freqs.push_back(2.36E+09);
        freqs.push_back(2.37E+09);
        freqs.push_back(2.43E+09);
        freqs.push_back(2.44E+09);
        freqs.push_back(2.50E+09);
        freqs.push_back(4.26E+09);
        freqs.push_back(4.60E+09);
        freqs.push_back(4.61E+09);
        freqs.push_back(4.95E+09);
        freqs.push_back(4.96E+09);
        freqs.push_back(5.30E+09);
        freqs.push_back(5.31E+09);
        freqs.push_back(5.65E+09);
        freqs.push_back(5.66E+09);
        freqs.push_back(6.00E+09);


    } else
    {

        if(BandFM)
        {
            for(freq=76e6; freq<=110e6; freq+=1e6)
                freqs.push_back(freq);
        }
        if(Band300_440)
        {
            for(freq=300e6; freq<=460e6; freq+=10e6)
                freqs.push_back(freq);
        }

        if(Band470_920)
        {
            for(freq=470e6; freq<=930e6; freq+=10e6)
                freqs.push_back(freq);
                
            if(cellularlist)
            {
                for(freq=940e6;freq<=960e6;freq+=10e6)
                    freqs.push_back(freq);
                    
                //MOCA
                freqs.push_back(975e6);
                freqs.push_back(1000e6);
                freqs.push_back(1040e6);
                
                freqs.push_back(1074e6); //for MFRing
                freqs.push_back(1150e6);
                    
                    
            }   
        }

        if(Band1p2_1p6)
        {
            for(freq=1.2e9; freq<=1.6e9; freq+=10e6)
                freqs.push_back(freq);
                
            if(cellularlist)
            {
                for(freq=1.7e9; freq<=2.09e9; freq+=10e6)
                    freqs.push_back(freq);
            }
        }

        if(Band2p1_2p5)
        {
            double stopfreq = 2.55e9;
            if(cellularlist)stopfreq = 2.7e9;
            for(freq=2.1e9; freq<=stopfreq; freq+=10e6)
                freqs.push_back(freq);
                
            if(cellularlist)
            {
                for(freq=3.4e9; freq<=3.6e9; freq+=10e6)
                freqs.push_back(freq);
            
            }

        }

        if(Band4p2_6)
        {
            for(freq=4.2e9; freq<=6e9; freq+=10e6)
                freqs.push_back(freq);
        }

    }

    std::sort(freqs.begin(), freqs.end());



    return(freqs);

}
std::vector<double> NightHawkCalTable::BuildFreqList()
{
    std::vector<double> freqs;

//80-110
//300-440
//470-920
//1.2-1.6
//2.1-2.5
//4.2-6

    freqs = BuildFreqList(true, true, true, true, true, true);



    return(freqs);
}

void NightHawkCalTable::SetBaseboardInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision)
{
    BaseboardInfo.PartNum = partNum;
    BaseboardInfo.SerialNum = serialNum;
    BaseboardInfo.Revision = revision;

}
void NightHawkCalTable::SetSourceInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision)
{
    SourceInfo.PartNum = partNum;
    SourceInfo.SerialNum = serialNum;
    SourceInfo.Revision = revision;

}
void NightHawkCalTable::SetReceiveInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision)
{
    ReceiveInfo.PartNum = partNum;
    ReceiveInfo.SerialNum = serialNum;
    ReceiveInfo.Revision = revision;

}
void NightHawkCalTable::SetSynthesizerInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision)
{
    SynthesizerInfo.PartNum = partNum;
    SynthesizerInfo.SerialNum = serialNum;
    SynthesizerInfo.Revision = revision;

}
void NightHawkCalTable::SetDigitizerInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision)
{
    DigitizerInfo.PartNum = partNum;
    DigitizerInfo.SerialNum = serialNum;
    DigitizerInfo.Revision = revision;

}
void NightHawkCalTable::SetUnitInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision)
{
    UnitInfo.PartNum = partNum;
    UnitInfo.SerialNum = serialNum;
    UnitInfo.Revision = revision;

}
void NightHawkCalTable::SetLedInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision)
{
    LedInfo.PartNum = partNum;
    LedInfo.SerialNum = serialNum;
    LedInfo.Revision = revision;

}
void NightHawkCalTable::SetAwgInfo(const std::string &partNum, const std::string &serialNum, const std::string &revision)
{
    AwgInfo.PartNum = partNum;
    AwgInfo.SerialNum = serialNum;
    AwgInfo.Revision = revision;

}
void NightHawkCalTable::GetAwgInfo( std::string &partNum, std::string &serialNum, std::string &revision)
{
    partNum = AwgInfo.PartNum;
    serialNum = AwgInfo.SerialNum;
    revision = AwgInfo.Revision;

}
void NightHawkCalTable::GetUnitInfo( std::string &partNum, std::string &serialNum, std::string &revision)
{
    partNum = UnitInfo.PartNum;
    serialNum = UnitInfo.SerialNum;
    revision = UnitInfo.Revision;

}
void NightHawkCalTable::GetLedInfo( std::string &partNum, std::string &serialNum, std::string &revision)
{
    partNum = LedInfo.PartNum;
    serialNum = LedInfo.SerialNum;
    revision = LedInfo.Revision;   
  
}

void NightHawkCalTable::GetBaseboardInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision)
{
    partNum = BaseboardInfo.PartNum;
    serialNum = BaseboardInfo.SerialNum;
    revision = BaseboardInfo.Revision;
}
void NightHawkCalTable::GetSourceInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision)
{
    partNum = SourceInfo.PartNum;
    serialNum = SourceInfo.SerialNum;
    revision = SourceInfo.Revision;
}
void NightHawkCalTable::GetReceiveInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision)
{
    partNum = ReceiveInfo.PartNum;
    serialNum = ReceiveInfo.SerialNum;
    revision = ReceiveInfo.Revision;
}
void NightHawkCalTable::GetSynthesizerInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision)
{
    partNum = SynthesizerInfo.PartNum;
    serialNum = SynthesizerInfo.SerialNum;
    revision = SynthesizerInfo.Revision;
}
void NightHawkCalTable::GetDigitizerInfo(  std::string &partNum,   std::string &serialNum,   std::string &revision)
{
    partNum = DigitizerInfo.PartNum;
    serialNum = DigitizerInfo.SerialNum;
    revision = DigitizerInfo.Revision;
}
void NightHawkCalTable::SetStartTime()
{
    time(&startTime);
}
time_t NightHawkCalTable::GetStartTime()
{
    return(startTime);
}
std::string NightHawkCalTable::GetStartDateTime()
{
    return(asctime(localtime(&startTime)));

}
///
void NightHawkCalTable::SetStopTime()
{
    time(&stopTime);
}
time_t NightHawkCalTable::GetStopTime()
{
    return(stopTime);
}
std::string NightHawkCalTable::GetStopDateTime()
{
    return(asctime(localtime(&stopTime)));

}

long NightHawkCalTable::ReadLjcFromFile(FILE *thefile, const   long &entrySizeBytes)
{
    if(!thefile)
    {
        fprintf(stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }


    unsigned long byte_read = 0;
    long result;
    double tempVal;

    result = ReadDouble(thefile, tempVal);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    ljcStartFreq = tempVal;

    result = ReadDouble(thefile, tempVal);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    ljcStopFreq = tempVal;

    result = ReadDouble(thefile, tempVal);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    ljcStepFreq = tempVal;

    long bytesRemaining = entrySizeBytes-byte_read;
    long numCalfactors = bytesRemaining/SIZE_BYTES_DOUBLE;
    numCalfactors/=2;

    ljcCalfactors.resize(numCalfactors);

    JAMES_DEBUG
    {   printf("***Reading LJC Calfactors***\n");
        printf("Fstep = %f\n", ljcStepFreq);
        printf("Fstop = %f\n", ljcStopFreq);
        printf("Fstart = %f\n", ljcStartFreq);
        printf("Num Calfactors = %li\n", numCalfactors);
    }



    for(long i = 0; i<numCalfactors; i++)
    {
        result = ReadDouble(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        ljcCalfactors[i].slope = tempVal;

        result = ReadDouble(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        ljcCalfactors[i].intercept = tempVal;


        JAMES_DEBUG printf("    LJC Slope %f    Intercept %f\n", ljcCalfactors[i].slope,ljcCalfactors[i].intercept );
    }





    return(byte_read);

}
unsigned long NightHawkCalTable::WriteLjcToFile(FILE *thefile)
{
    unsigned long byteswritten=0;

    if(thefile)
    {
        int numFactors =ljcCalfactors.size();

        byteswritten+=WriteUChar(thefile, ENTRY_LJC);
        byteswritten+=WriteULong(thefile, SIZE_BYTES_DOUBLE*((numFactors*2)+3)); //Entry size

        byteswritten+=WriteDouble(thefile, ljcStartFreq);
        byteswritten+=WriteDouble(thefile, ljcStopFreq);
        byteswritten+=WriteDouble(thefile, ljcStepFreq);

        for(int i=0; i<numFactors; i++)
        {
            byteswritten+=WriteDouble(thefile, ljcCalfactors[i].slope);
            byteswritten+=WriteDouble(thefile, ljcCalfactors[i].intercept);
        }
    } else
        fprintf(stderr, "ERROR::WriteLjcToFile -> File not open\n");

    return(byteswritten);
}
void NightHawkCalTable::ClearLjcTable()
{
    ljcStartFreq = 0.0;
    ljcStopFreq = 0.0;
    ljcStepFreq = 0.0;
    ljcCalfactors.clear();


}
void NightHawkCalTable::SetLjcTableParameters(const double &startFreq, const double &stopFreq, const double &stepFreq)
{
    if(stepFreq!=0.0)
    {

        int nFactors = (int)(fabs(startFreq-stopFreq)/stepFreq) + 1;

        ljcStartFreq = startFreq;
        ljcStopFreq = stopFreq;
        ljcStepFreq = stepFreq;
        if(ljcStartFreq>ljcStopFreq)
        {
            fprintf(stderr, "Error::SetLjcTableParameters -> Freq start must be less than Freq stop. Going to flipp them around\n");
            ljcStartFreq = stopFreq;
            ljcStopFreq = startFreq;
        }


        ljcCalfactors.resize(nFactors);
    }
    else
    {
        fprintf(stderr, "Error::SetLjcTableParameters -> Freq Step Must Not Be Zero\n");
        ljcCalfactors.clear();
        ljcStartFreq = 0;
        ljcStopFreq = 0;
        ljcStepFreq = 0;
    }



}
int NightHawkCalTable::GetLjcCalfactor(const double &freq, LjcCalfactor &calf)
{
    int idxBef, idxAft;
    int retVal = 0;
    GetLjcTableIndex(freq, idxBef, idxAft);

    if(ljcCalfactors.size() == 0)
    {
        fprintf(stderr, "Error::GetLjcCalfactor-> Table Parameters Not Set!\n");
        calf.intercept = 0.0;
        calf.slope = 0.0;
        return(-1);
    }

    GetLjcTableIndex(freq, idxBef, idxAft);
    if(idxBef!=idxAft)
    {
        retVal = NH_CAL_FACTOR_INTERPOLATING;
        double fbefore, fafter;
        fbefore = (idxBef*ljcStepFreq) + ljcStartFreq;
        fafter  = (idxAft*ljcStepFreq) + ljcStartFreq;

        JAMES_DEBUG printf("Fbefore = %f  Fafter = %f\n", fbefore, fafter);

        calf.slope=ScalarLinearInterpolate(freq,fbefore, fafter, ljcCalfactors[idxBef].slope, ljcCalfactors[idxAft].slope);
        calf.intercept=ScalarLinearInterpolate(freq,fbefore, fafter, ljcCalfactors[idxBef].intercept, ljcCalfactors[idxAft].intercept);


    }
    else
    {
        calf = ljcCalfactors[idxBef];

    }
    return(retVal);



}
void NightHawkCalTable::SetLjcCalfactor(const double &freq, const double &slope, const double &intercept)
{
    LjcCalfactor calf;
    calf.slope = slope;
    calf.intercept = intercept;

    int idxBef, idxAft;

    if(ljcCalfactors.size() == 0)
    {
        fprintf(stderr, "Error::SetLjcCalfactor -> Table Parameters Not Set!\n");
        return;
    }

    GetLjcTableIndex( freq,idxBef, idxAft);
    printf("Idx Bef %i Idx Aft %i\n", idxBef, idxAft);
    if(idxBef!=idxAft)
    {
        fprintf(stderr, "Error::SetLjcCalfactor -> Frequency %f is not an integer multiple of the step size %f\n", freq, ljcStepFreq);
        return;

    }
    ljcCalfactors[idxBef] = calf;





}
void NightHawkCalTable::GetLjcTableIndex(const double &freq, int &idxBefore, int &idxAfter)
{
    idxBefore = 0;
    idxAfter = 0;
    if(ljcStepFreq == 0.0)
    {
        fprintf(stderr, "Error::GetLjcTableIndex -> Frequency Step Not Set!\n");
        return;
    }
    if(freq<ljcStartFreq)
    {
        fprintf(stderr, "Error::GetLjcTableIndex -> Frequency %f is below table minimum %f\n", freq, ljcStartFreq);
        return;
    }
    if(freq>ljcStopFreq)
    {
        fprintf(stderr, "Error::GetLjcTableIndex -> Frequency %f is above table maximum %f\n", freq, ljcStopFreq);
        return;
    }


    idxBefore = (int)floor((freq-ljcStartFreq)/ljcStepFreq);
    idxAfter = (int)ceil((freq-ljcStartFreq)/ljcStepFreq);


}

//////////////////////////////////////////
//AWG Stuff
//////////////////////////////////////////
AwgCalTable::AwgCalTable()
{
    calAdcSlope = 0;
    calAdcIntercept = 0;

}
AwgCalTable::~AwgCalTable()
{



}
unsigned long AwgCalTable::WriteToFile(FILE* thefile)
{

    unsigned long byteswritten = 0;
    byteswritten+=WriteCalAdcToFile(thefile);
    byteswritten+=WriteCalDacFactorsToFile(thefile);
    byteswritten+=WriteDacCurrentFactorsToFile(thefile);


    return(byteswritten);
}
unsigned long AwgCalTable::WriteDacCurrentFactorsToFile(FILE *thefile)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(0);
    } 
    //Format is:
    //ENTRY_AWG_GAIN_POLY (uchar)
    //Entry size in bytes (ulong)
    //dc term  DAC_I (double)
    //x term   DAC_I (double)
    //x^2 term DAC_I (double)
    //dc term  DAC_Q (double)
    //x term   DAC_Q (double)
    //x^2 term DAC_Q (double)
    //dc term  DAC_I_CORR (double)
    //x term   DAC_I_CORR (double)
    //x^2 term DAC_I_CORR (double)    
    //dc term  DAC_Q_CORR (double)
    //x term   DAC_Q_CORR (double)
    //x^2 term DAC_Q_CORR (double) 
    
    
    unsigned long byteswritten=0;

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Writing AWG DAC Current Calfactors to file\n");

    byteswritten+=WriteUChar(thefile, ENTRY_AWG_GAIN_POLY );
    unsigned long entrysize = 0;
    
    unsigned long entriez = 0;
    
    for(unsigned i = 0; i<4; i++)       //Channels  
    {
        for(int j =0;j< currentDacCoefficients[i].size();j++)   //Calfactorss
        {
             entriez++;
        }
    }

    //byteswritten+=WriteULong(thefile, SIZE_BYTES_DOUBLE*12); //Entry size
    byteswritten+=WriteULong(thefile, SIZE_BYTES_DOUBLE*entriez); //Entry size

    for(unsigned i = 0; i<4; i++)       //Channels  
    {
        for(int j =0;j< currentDacCoefficients[i].size();j++)   //Calfactorss
        {
             entrysize+=WriteDouble(thefile, currentDacCoefficients[i][j]);
        }
    }
     
    byteswritten+=entrysize;

    return(byteswritten);
    
}

unsigned long AwgCalTable::WriteCalDacFactorsToFile(FILE *thefile)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(0);
    }




    //Format is this:
    //ENTRY_AWG_DAC_CAL (uchar)
    //Entry size in bytes (ulong)
    //mDacOffsetFactorSlope DAC_I (double)
    //mDacOffsetFactorSlope DAC_Q (double)
    //mDacOffsetFactorSlope DAC_I_CORR (double)
    //mDacOffsetFactorSlope DAC_Q_CORR (double)
    //mDacOffsetFactorIntercept DAC_I (double)
    //mDacOffsetFactorIntercept DAC_Q (double)
    //mDacOffsetFactorIntercept DAC_I_CORR (double)
    //mDacOffsetFactorIntercept DAC_Q_CORR (double)
    //mDacAmplitudeFactorSlope DAC_I (double)
    //mDacAmplitudeFactorSlope DAC_Q (double)
    //mDacAmplitudeFactorSlope DAC_I_CORR (double)
    //mDacAmplitudeFactorSlope DAC_Q_CORR (double)
    //mDacAmplitudeFactorIntercept DAC_I (double)
    //mDacAmplitudeFactorIntercept DAC_Q (double)
    //mDacAmplitudeFactorIntercept DAC_I_CORR (double)
    //mDacAmplitudeFactorIntercept DAC_Q_CORR (double)
    //oDacSlope DAC_I (double)
    //oDacSlope DAC_Q (double)
    //oDacSlope DAC_I_CORR (double)
    //oDacSlope DAC_Q_CORR (double)
    //oDacIntercept  DAC_I (double)
    //oDacIntercept  DAC_Q (double)
    //oDacIntercept  DAC_I_CORR (double)
    //oDacIntercept  DAC_Q_CORR (double)


    unsigned long byteswritten=0;

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Writing AWG Calfactors to file\n");

    byteswritten+=WriteUChar(thefile, ENTRY_AWG_DAC_CAL );
    unsigned long entrysize = 0;

    byteswritten+=WriteULong(thefile, SIZE_BYTES_DOUBLE*24); //Entry size

    for(unsigned i = 0; i<4; i++)
    {
        entrysize+=WriteDouble(thefile, mDacOffsetFactorSlope[i]);
    }
    for(unsigned i = 0; i<4; i++)
    {
        entrysize+=WriteDouble(thefile, mDacOffsetFactorIntercept[i]);
    }
    for(unsigned i = 0; i<4; i++)
    {
        entrysize+=WriteDouble(thefile, mDacAmplitudeFactorSlope[i]);
    }
    for(unsigned i = 0; i<4; i++)
    {
        entrysize+=WriteDouble(thefile, mDacAmplitudeFactorIntercept[i]);
    }
    for(unsigned i = 0; i<4; i++)
    {
        entrysize+=WriteDouble(thefile, oDacSlope[i]);
    }
    for(unsigned i = 0; i<4; i++)
    {
        entrysize+=WriteDouble(thefile, oDacIntercept[i]);
    }



    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    EntrySize = %lu\n", entrysize);
    byteswritten+=entrysize;

    return(byteswritten);

}
long AwgCalTable::ReadDacCurrentFactorsFromFile(FILE *thefile)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }
    unsigned long byte_read = 0;
    long result;
    double tempVal;
    
    
    
    
    for(unsigned i = 0; i<4; i++)       //Channels  
    {
        currentDacCoefficients[i].clear();
    
        for(int j =0;j< 3;j++)   //Calfactorss
        {
             result = ReadDouble(thefile, tempVal);
             if(result<0)return(CAL_FILE_ERROR);
             byte_read+=result;
             
             fprintf(stderr, "Dac Current Factor Channel[%i] coef %i  Value = %f\n", i, j, tempVal);
             currentDacCoefficients[i].push_back(tempVal);
        }
    }

 

    return(byte_read);

}
long AwgCalTable::ReadCalDacFactorsFromFile(FILE *thefile)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }


    unsigned long byte_read = 0;
    long result;
    double tempVal;


    for(unsigned i = 0; i<4; i++)
    {
        result = ReadDouble(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        mDacOffsetFactorSlope[i] = tempVal;

    }
    for(unsigned i = 0; i<4; i++)
    {
        result = ReadDouble(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        mDacOffsetFactorIntercept[i] = tempVal;
    }
    for(unsigned i = 0; i<4; i++)
    {
        result = ReadDouble(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        mDacAmplitudeFactorSlope[i] = tempVal;
    }
    for(unsigned i = 0; i<4; i++)
    {
        result = ReadDouble(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        mDacAmplitudeFactorIntercept[i] = tempVal;
    }
    for(unsigned i = 0; i<4; i++)
    {
        result = ReadDouble(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        oDacSlope[i] = tempVal;
    }
    for(unsigned i = 0; i<4; i++)
    {

        result = ReadDouble(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        oDacIntercept[i] = tempVal;
    }



    return(byte_read);




}
unsigned long AwgCalTable::WriteCalAdcToFile(FILE *thefile)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(0);
    }

    //Format is this:
    //ENTRY_AWG_ADC (uchar)
    //Entry size in bytes (ulong)
    //Adc Slope (double)
    //Adc Intercept (double)

    unsigned long byteswritten=0;

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Writing AWG ADC Calfactors to file\n");

    byteswritten+=WriteUChar(thefile, ENTRY_AWG_ADC );
    unsigned long entrysize = 0;

    byteswritten+=WriteULong(thefile, SIZE_BYTES_DOUBLE*2); //Entry size
    entrysize+=WriteDouble(thefile, calAdcSlope);
    entrysize+=WriteDouble(thefile, calAdcIntercept);

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Adc Slope %f   Adc Intercept %f\n", calAdcSlope, calAdcIntercept);


    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    EntrySize = %lu\n", entrysize);
    byteswritten+=entrysize;

    return(byteswritten);

}
long AwgCalTable::ReadCalAdcFromFile(FILE *thefile)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }

    //Format is this:
    //ENTRY_AWG_ADC (uchar)
    //Entry size in bytes (ulong)
    //Adc Slope (double)
    //Adc Intercept (double)

    unsigned long byte_read = 0;
    long result;
    double tempVal;

    result = ReadDouble(thefile, tempVal);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    calAdcSlope = tempVal;

    result = ReadDouble(thefile, tempVal);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    calAdcIntercept = tempVal;

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Adc Slope %f   Adc Intercept %f\n", calAdcSlope, calAdcIntercept);



    return(byte_read);


}
void AwgCalTable::SetCurrentDacCoefficients(unsigned chan, const std::vector<double> &coefficients)
{
    if(chan > 3)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR::Invalid DAC Channel\n");
        return;
    }

    currentDacCoefficients[chan] = coefficients;


}
void AwgCalTable::GetCurrentDacCoefficients(unsigned chan, std::vector<double> &coefficients)
{
    if(chan > 3)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR::Invalid DAC Channel\n");
        return;
    }

    coefficients = currentDacCoefficients[chan];


}

void AwgCalTable::SetCalFactors(unsigned chan, const double &mDacOffsetSlope, const double &mDacOffsetIntercept,
                                const double &mDacAmpSlope   , const double &mDacAmpIntercept,
                                const double &oDacSlopez,        const double &oDacInterceptz)
{
    if(chan > 3)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR::Invalid DAC Channel\n");
        return;
    }

    mDacOffsetFactorSlope[chan] = mDacOffsetSlope;
    mDacOffsetFactorIntercept[chan] = mDacOffsetIntercept;

    mDacAmplitudeFactorSlope[chan] = mDacAmpSlope;
    mDacAmplitudeFactorIntercept[chan] = mDacAmpIntercept;

    oDacSlope[chan] = oDacSlopez;
    oDacIntercept[chan] = oDacInterceptz;



}
void AwgCalTable::GetCalFactors(unsigned chan,  double &mDacOffsetSlope,   double &mDacOffsetIntercept,
                                double &mDacAmpSlope   ,  double &mDacAmpIntercept,
                                double &oDacSlopez,         double &oDacInterceptz)
{

    if(chan > 3)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR::Invalud DAC Channel\n");
        return;
    }

    mDacOffsetSlope =  mDacOffsetFactorSlope[chan];
    mDacOffsetIntercept = mDacOffsetFactorIntercept[chan];

    mDacAmpSlope = mDacAmplitudeFactorSlope[chan];
    mDacAmpIntercept = mDacAmplitudeFactorIntercept[chan];

    oDacSlopez = oDacSlope[chan];
    oDacInterceptz=oDacIntercept[chan];



}
 



//////////////////////////////////////////
//Digitizer Stuff
//////////////////////////////////////////
DigCalTable::DigCalTable()
{
    IfPathDcNullCode.resize(4);
    BBCalfactorMap.clear();
}
DigCalTable::~DigCalTable()
{
    IfPathDcNullCode.clear();
    BBCalfactorMap.clear();
}
void DigCalTable::SetBBCalfactor(const unsigned digChannel, const unsigned gainPath, const unsigned impedance, const DigBBCalfactors calfactors)
{
    if(impedance > 1 || gainPath > 2 || digChannel > 3)
    {
        fprintf(stderr, "ERROR: DigCaltable--> Invalid impedance, path or channel\n");
        return;

    }
    if(BBCalfactorMap.count(digChannel) == 0)
        BBCalfactorMap[digChannel].resize(3);

    BBCalfactorMap[digChannel][gainPath].calfs[impedance] = calfactors;

}
int DigCalTable::GetBBCalfactor(const unsigned digChannel, const unsigned gainPath, const unsigned impedance, DigBBCalfactors &calf)
{
    if(impedance > 1 || gainPath > 2 || digChannel > 3)
    {
        fprintf(stderr, "ERROR: DigCaltable--> Invalid impedance, path or channel\n");
        return(CAL_FILE_ERROR);

    }

    if(BBCalfactorMap.count(digChannel))
    {
        calf = BBCalfactorMap[digChannel][gainPath].calfs[impedance];
        return(CAL_OK);

    } else
    {
        fprintf(stderr, "ERROR: DigCaltable --> BB Calfactor missing for channel %u and path %u\n", digChannel, gainPath);
        return(CAL_FILE_ERROR);
    }
}

void DigCalTable::SetIfPathDcNull(const unsigned digChannel, const unsigned dcNullCode)
{
    if(digChannel > 3)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR: DigCaltable --> Invalid channel\n");
        return;
    }
    IfPathDcNullCode[digChannel] = dcNullCode;
}

unsigned DigCalTable::GetIfPathDcNull(const unsigned digChannel)
{

    if(digChannel > 3)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR: DigCaltable --> Invalid channel\n");
        return(drvr?NH_BAD_CAL_FACTOR_U:0);
    }
    return(IfPathDcNullCode[digChannel]);

}
long DigCalTable::ReadIfDcNullFromFile(FILE* thefile)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }

    //Format is this:
    //ENTRY_DIG_DC_IF (uchar)
    //Entry size in bytes (ulong)
    //Channel1 null code (ulong)
    //Channel2 null code (ulong)
    //Channel3 null code (ulong)
    //Channel4 null code (ulong)

    unsigned long byte_read = 0;
    long result;
    unsigned long  tempVal;

    for(unsigned chan=0; chan<4; chan++)
    {
        result = ReadULong(thefile, tempVal);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;

        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    IF DC NULL CHANNEL %u = %lx\n", chan, tempVal);
        IfPathDcNullCode[chan] = (unsigned)tempVal;

    }



    return(byte_read);
}

long DigCalTable::ReadBBFromFile(FILE *thefile, unsigned long ENTRY_SIZE)
{
    if(!thefile)
    {
        fprintf(stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }
    //Format is:
    //ENTRY_DIG_BB (uchar)
    //entry size in bytes (ulong)
    //digitizer channel (uchar)
    //lo-z (0) or Hi-z (1) (uchar)

    // double oDacGain; (x1p5)
    // double oDacIntercept;
    // double oDacGainCodePerVolt;
    // double oDacNullCode
    // double pathGain;
    // double pathOffset;
    // double oDacGain; (x4)
    // double oDacIntercept;
    // double oDacGainCodePerVolt;
    // double oDacNullCode
    // double pathGain;
    // double pathOffset;
    // double oDacGain; (x16)
    // double oDacIntercept;
    // double oDacGainCodePerVolt;
    // double oDacNullCode
    // double pathGain;
    // double pathOffset;


    unsigned long byte_read = 0;
    long result;
    unsigned char channel, impedance;


    result = ReadUChar(thefile, channel);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    result = ReadUChar(thefile, impedance);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;

    JAMES_DEBUG printf("    Dig Channel %u  Impedance %u\n", channel, impedance);

    //Data is stored 1.55 gain, 4 gain and 16 gain, block size is 6*sizeof(double)
    for(unsigned path=0; path<3; path++)
    {
        if((byte_read + 6*SIZE_BYTES_DOUBLE) <=ENTRY_SIZE)
        {


            DigBBCalfactors calfactors;

            result = ReadDouble(thefile, calfactors.oDacGain);
            if(result<0)return(CAL_FILE_ERROR);
            byte_read+=result;

            result = ReadDouble(thefile, calfactors.oDacIntercept);
            if(result<0)return(CAL_FILE_ERROR);
            byte_read+=result;


            result = ReadDouble(thefile, calfactors.oDacGainCodePerVolt);
            if(result<0)return(CAL_FILE_ERROR);
            byte_read+=result;


            result = ReadDouble(thefile, calfactors.oDacNullCode);
            if(result<0)return(CAL_FILE_ERROR);
            byte_read+=result;


            result = ReadDouble(thefile, calfactors.pathGain);
            if(result<0)return(CAL_FILE_ERROR);
            byte_read+=result;


            result = ReadDouble(thefile, calfactors.pathOffset);
            if(result<0)return(CAL_FILE_ERROR);
            byte_read+=result;

            SetBBCalfactor(channel, path, impedance,  calfactors);



            double oDacGain         = calfactors.oDacGain;
            double oDacIntercept    = calfactors.oDacIntercept;
            double oDacNullCode     = calfactors.oDacNullCode;
            double oDacGainCodePerVolt =calfactors.oDacGainCodePerVolt;
            double pathGain = calfactors.pathGain;
            double pathOffset = calfactors.pathOffset;

            JAMES_DEBUG
                printf("  Path %u  oDacGain %f     oDacIntercept %f    oDacNullCode %f oDacGainCodePerVolt %f  PathGain %f pathOffset %f\n",path, oDacGain, oDacIntercept, oDacNullCode, oDacGainCodePerVolt, pathGain, pathOffset);


        }
    }


    return(byte_read);

}
unsigned long DigCalTable::WriteBBToFile(FILE *thefile)
{
    if(!thefile)
    {
        fprintf(stderr, "Error, Cal file not open!\n");
        return(0);
    }
    //Format is:
    //ENTRY_DIG_BB (uchar)
    //entry size in bytes (ulong)
    //digitizer channel (uchar)
    //lo-z (0) or Hi-z (1) (uchar)

    // double oDacGain; (x1p5)
    // double oDacIntercept;
    // double oDacGainCodePerVolt;
    // double oDacNullCode
    // double pathGain;
    // double pathOffset;
    // double oDacGain; (x4)
    // double oDacIntercept;
    // double oDacGainCodePerVolt;
    // double oDacNullCode
    // double pathGain;
    // double pathOffset;
    // double oDacGain; (x16)
    // double oDacIntercept;
    // double oDacGainCodePerVolt;
    // double oDacNullCode
    // double pathGain;
    // double pathOffset;


    unsigned long byteswritten=0;
    JAMES_DEBUG printf("Writing DIG BB to file\n");

    // std::map<unsigned, std::vector< DigBBCalfactorsLoHiz > > BBCalfactorMap;

    std::map<unsigned, std::vector< DigBBCalfactorsLoHiz > >::iterator it;
    for(it = BBCalfactorMap.begin(); it!=BBCalfactorMap.end(); it++)
    {
        std::vector< DigBBCalfactorsLoHiz > calfactor = (*it).second;
        unsigned channel = (*it).first;

        for(unsigned imp = 0; imp<2; imp++) //Impedance
        {

            byteswritten+=WriteUChar(thefile, ENTRY_DIG_BB);

            unsigned numGainPaths = calfactor.size();
            //All calfactors,           channel                 loz/hiz
            unsigned long entrysize = sizeof(DigBBCalfactors)*numGainPaths+SIZE_BYTES_UCHAR + SIZE_BYTES_UCHAR;  //TODO: Sizeof DigBBCalfactors...
            byteswritten+=WriteULong(thefile, entrysize);
            byteswritten += WriteUChar(thefile, channel); //channel
            byteswritten += WriteUChar(thefile, imp); //impedance
            for(unsigned path = 0; path<numGainPaths; path++)
            {

                JAMES_DEBUG printf("Writing Channel %u  Impedance %u    Path %u   Bytes = %lu\n", channel, imp, path, entrysize);

                double oDacGain         = calfactor[path].calfs[imp].oDacGain;
                double oDacIntercept    = calfactor[path].calfs[imp].oDacIntercept;
                double oDacNullCode     = calfactor[path].calfs[imp].oDacNullCode;
                double oDacGainCodePerVolt = calfactor[path].calfs[imp].oDacGainCodePerVolt;
                double pathGain = calfactor[path].calfs[imp].pathGain;
                double pathOffset = calfactor[path].calfs[imp].pathOffset;

             
                JAMES_DEBUG   printf("    oDacGain %f     oDacIntercept %f    oDacNullCode %f oDacGainCodePerVolt %f  PathGain %f pathOffset %f\n", oDacGain, oDacIntercept, oDacNullCode, oDacGainCodePerVolt, pathGain, pathOffset);
                byteswritten += WriteDouble(thefile, oDacGain);
                byteswritten += WriteDouble(thefile, oDacIntercept);
                byteswritten += WriteDouble(thefile, oDacGainCodePerVolt);
                byteswritten += WriteDouble(thefile, oDacNullCode);
                byteswritten += WriteDouble(thefile, pathGain);
                byteswritten += WriteDouble(thefile, pathOffset);


            }
        }
    }

    return(byteswritten);
}

unsigned long DigCalTable::WriteIfDcNullToFile(FILE* thefile)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(0);
    }

    //Format is this:
    //ENTRY_DIG_DC_IF (uchar)
    //Entry size in bytes (ulong)
    //Channel1 null code (ulong)
    //Channel2 null code (ulong)
    //Channel3 null code (ulong)
    //Channel4 null code (ulong)
    unsigned long byteswritten=0;

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"Writing DIG IF DC Null to file\n");

    byteswritten+=WriteUChar(thefile, ENTRY_DIG_DC_IF );
    unsigned long entrysize = 0;

    byteswritten+=WriteULong(thefile, SIZE_BYTES_ULONG*4); //Entry size
    for(unsigned chan=0; chan<4; chan++)
    {
        entrysize+=WriteULong(thefile, (unsigned long)IfPathDcNullCode[chan]);
        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Chan %u = %x\n", chan, IfPathDcNullCode[chan]);
    }

    JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    EntrySize = %lu\n", entrysize);
    byteswritten+=entrysize;

    return(byteswritten);

}
unsigned long DigCalTable::WriteToFile(FILE* thefile)
{
    unsigned long byteswritten = 0;
    byteswritten+=WriteIfDcNullToFile(thefile);
    byteswritten+=WriteBBToFile(thefile);

    return(byteswritten);
}

//////////////////////////////////////////////////////
//
//Modulation Calfactors
//
//////////////////////////////////////////////////////

ModulationCalTable::ModulationCalTable()
{
    ClearDcNull();
    modulationCalFactors.clear();
    averageIqSkew[0] = 0.0;
    averageIqSkew[1] = 0.0;
    
    pathSwitchPoints.clear();
}
ModulationCalTable::~ModulationCalTable()
{
    ClearDcNull();
    modulationCalFactors.clear();
    pathSwitchPoints.clear();
}
void ModulationCalTable::AddPathSwitchPoint(const double &switchFrequency)
{
    pathSwitchPoints.push_back(switchFrequency);
    std::sort(pathSwitchPoints.begin(), pathSwitchPoints.end());
    pathSwitchPoints.erase(std::unique(pathSwitchPoints.begin(), pathSwitchPoints.end()), pathSwitchPoints.end());

   // std::reverse(pathSwitchPoints.begin(), pathSwitchPoints.end()); //need to sort in descending
}
void ModulationCalTable::ClearPathSwitchPoints()
{
    pathSwitchPoints.clear();
}
unsigned ModulationCalTable::FrequencyToPath(const double &frequency)
{
    unsigned path = 0;
    if(pathSwitchPoints.empty())             //Using old REV2 or REV3 caltable
    {
    
   //  printf("PathSwithPoints are EMPTY!\n");
//        if(frequency<=4.4e9)
//            path = 1;
//        
//        if(frequency<=2600e6)     //v3
//            path = 2;
//    
//        if(frequency<=930e6)       //V3
//            path = 3;
//       
//        if(frequency<=440e6)
//            path = 4;
//    
//        if(frequency<=110e6)
//            path = 5;

        path = 1;
        if(frequency>=625e6)
            path = 2;
        if(frequency>=1e9)
            path = 3;
        if(frequency>=1850e6)
            path = 4;
        if(frequency>=3000e6)
            path = 5;
        if(frequency>=4.4e9)
            path = 6;


    }else
    {
        
            unsigned pathcount = 1;
            path = pathcount;
          
            int sz = pathSwitchPoints.size();
            for(int i = 0;i<sz;i++)
            {
                  pathcount++;
              
                if(frequency>=pathSwitchPoints[i])
                {
                    path = pathcount;
                   
                }
               
            }
    }
    return(path);

}

void ModulationCalTable::ComputeAverageIqSkew()
{

    std::map<double, ModCalfactor >::iterator it;
    ModCalfactor calf;
    double skewAccumulate=0;
    double skewBypassAccumulate=0;
    long counter = 0;
    for(it = modulationCalFactors.begin(); it!=modulationCalFactors.end(); it++)
    {
        calf = (*it).second;
        skewAccumulate+=calf.iqSkew;
        skewBypassAccumulate+=calf.iqSkewBypass;
        counter++;
    }
    skewAccumulate/=(double)counter;
    skewBypassAccumulate/=(double)counter;

    SetAvgIqSkew(skewAccumulate, false);
    SetAvgIqSkew(skewBypassAccumulate, true);

}
void ModulationCalTable::SetAvgIqSkew(const double &skewSeconds, const bool &filterBypass)
{
    if(filterBypass)
        averageIqSkew[1] = skewSeconds;
    else
        averageIqSkew[0] = skewSeconds;
}
double ModulationCalTable::GetAvgIqSkew(const bool &filterBypass)
{
    unsigned idx = (unsigned)filterBypass;
    return(averageIqSkew[idx]);
}

void ModulationCalTable::SetModCalfactor(const double &freq,  const ModCalfactor &calf)
{

    JAMES_DEBUG {

        fprintf(drvr?drvLogFD:stdout,"    Setting Modulation Calfactor F=%f   %f %f  %e  %f  %f  %e\n", freq,calf.gainImbalance, calf.quadPhaseError,calf.iqSkew ,calf.gainImbalanceBypass, calf.quadPhaseErrorBypass,calf.iqSkewBypass );

    } 


    modulationCalFactors[freq] = calf;
}
ModCalfactor ModulationCalTable::GetModCalfactor(const double &freq, int &statusCode)
{

    statusCode = NH_CAL_FACTOR_OK;
//    if(!ValidCalFrequency(freq))statusCode = NH_INVALID_CAL_FACTOR_FREQ;


    ModCalfactor now;
#ifdef DRIVER_CAL
    now.gainImbalance        = NH_BAD_CAL_FACTOR_D;
    now.quadPhaseError       = NH_BAD_CAL_FACTOR_D;
    now.iqSkew               = NH_BAD_CAL_FACTOR_D;
    now.gainImbalanceBypass  = NH_BAD_CAL_FACTOR_D;
    now.quadPhaseErrorBypass = NH_BAD_CAL_FACTOR_D;
    now.iqSkewBypass         = NH_BAD_CAL_FACTOR_D;
#else
    now.gainImbalance = 0.0;
    now.quadPhaseError = 0.0;
    now.iqSkew = 0.0;
    now.gainImbalanceBypass = 0.0;
    now.quadPhaseErrorBypass = 0.0;
    now.iqSkewBypass = 0.0;
#endif

    //See if the map is empty. It shouldnt be...
    if(modulationCalFactors.empty())
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR: modulation calfactors are empty!\n");
        return(now);
    }

    std::map<double, ModCalfactor>::iterator afterIt = modulationCalFactors.lower_bound(freq);

    if(afterIt == modulationCalFactors.end())
    {

        std::map<double, ModCalfactor>::reverse_iterator lastOne = modulationCalFactors.rbegin();
        now = (*lastOne).second;

        return(now);

    } else {
        if((afterIt == modulationCalFactors.begin())||((*afterIt).first == freq))
        {
            now = (*afterIt).second;
//printf("G %f        QP %f\n", now.gainImbalance, now.quadPhaseError);
            return(now);
        }
    }


    ModCalfactor before, after;


    double fbefore, fafter;
    before =(*afterIt).second;
    fbefore = (*afterIt).first;

    afterIt--;
    after = (*afterIt).second;
    fafter = (*afterIt).first; 

    unsigned pathBefore;  // = FreqToSrcPath(fbefore);
    unsigned pathAfter;  //  = FreqToSrcPath(fafter);
    
 // printf("ModBeforrrrrre = %u\n", pathBefore);
    pathBefore = FrequencyToPath(fbefore);
    pathAfter = FrequencyToPath(fafter);
    
   //   printf("ModBefore NEW = %u\n", pathBefore);

    if((pathBefore!=pathAfter))   //If we have a frequency that is between calpoints that cross a filter switchpoint, hold the value from the used path rather than interpolate
    {
        printf("ModulationCalTable::GetModCalfactor->Between Path Switch Points  %u    %u\n", pathBefore, pathAfter);
        unsigned pathActual;  // = FreqToSrcPath(freq);
        pathActual = FrequencyToPath(freq);
    
    
        if(pathActual == pathBefore)
            now=before;
        else
            now=after;
    
    }else
    {

        now.gainImbalance = 0.0;
        now.quadPhaseError = 0.0;
        now.iqSkew = 0.0;
        now.gainImbalanceBypass = 0.0;
        now.quadPhaseErrorBypass = 0.0;
        now.iqSkewBypass = 0.0;

        now.gainImbalance = ScalarLinearInterpolate(freq, fbefore, fafter, before.gainImbalance, after.gainImbalance);
        now.quadPhaseError = ScalarLinearInterpolate(freq, fbefore, fafter, before.quadPhaseError, after.quadPhaseError);
        now.iqSkew = ScalarLinearInterpolate(freq, fbefore, fafter, before.iqSkew, after.iqSkew);

        now.gainImbalanceBypass = ScalarLinearInterpolate(freq, fbefore, fafter, before.gainImbalanceBypass, after.gainImbalanceBypass);
        now.quadPhaseErrorBypass = ScalarLinearInterpolate(freq, fbefore, fafter, before.quadPhaseErrorBypass, after.quadPhaseErrorBypass);
        now.iqSkewBypass = ScalarLinearInterpolate(freq, fbefore, fafter, before.iqSkewBypass, after.iqSkewBypass);

    }
//printf("G %f        QP %f\n", now.gainImbalance, now.quadPhaseError);
    return(now);



}


void ModulationCalTable::SetDcNull(const double &freq, const DcNull &dcNullParams)
{
    dcNullFactors[freq] = dcNullParams;
}
void ModulationCalTable::SetDcNullFiltBypassOffset(const DcNull &dcNullOffset)
{
    filterBypassNullOffset = dcNullOffset;
}
void ModulationCalTable::ClearDcNull()
{
    filterBypassNullOffset.inull = 0.0;
    filterBypassNullOffset.qnull = 0.0;
    dcNullFactors.clear();


}

long ModulationCalTable::ReadPathSwitchPointsFromFile(FILE *thefile, const unsigned long &entrySize)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }
    
    ///////////////////////////
    // Need to write the Path Switch Points
    //  15 Jan 2014
    ///////////////////////////
    ////////////////////////////////////////////////
    //Unsigned Char     FLAG = ENTRY_MOD_PATH_POINTS
    //Unsigned Long     Entry SIze in bytes
    //-------------------------------------------
    //Double            Frequency
    //Double            Frequency
    //Double            Frequency...
    ////
    
    unsigned long byte_read = 0;
    long result;
    double          tempDbl;

    unsigned long numPoints = entrySize/SIZE_BYTES_DOUBLE;
    for(unsigned long i = 0;i<numPoints;i++)
    {
    
        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        AddPathSwitchPoint(tempDbl);
    
    }
    return(byte_read);
    
}
long ModulationCalTable::ReadModFactorsFromFile(FILE *thefile, const unsigned long &entrySize)
{
    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }


    ////////////////////////////////////////////////
    //Unsigned Char     FLAG = ENTRY_MOD_FACTORS
    //Unsigned Long     Entry SIze in bytes
    //-------------------------------------------
    //Double            Frequency
    //Double            gainImbalance
    //Double            quadPhaseError
    //Double            iqSkew
    //Double            gainImbalanceBypass
    //Double            quadPhaseErrorBypass
    //Double            iqSkewBypass
    //------------------------------------------
    //Double            Frequency
    //Double            gainImbalance
    //Double            quadPhaseError
    //Double            iqSkew
    //Double            gainImbalanceBypass
    //Double            quadPhaseErrorBypass
    //Double            iqSkewBypass
    //------------------------------------------
    //etc....

    unsigned long byte_read = 0;
    long result;
    double          tempDbl;


    long bytesRemaining = entrySize - byte_read;
    long entriesLeft = bytesRemaining/SIZE_BYTES_DOUBLE/7;   //freq,

    if(fmod(bytesRemaining/SIZE_BYTES_DOUBLE, 7)!=0)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Mod calfactor entries must be multiple of 7\n");
        return(byte_read);
    }

    double freq;
    ModCalfactor zFactorz;
    for(long e=0; e<entriesLeft; e++)
    {

        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        freq  = tempDbl;


        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        zFactorz.gainImbalance  = tempDbl;


        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        zFactorz.quadPhaseError  = tempDbl;

        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        zFactorz.iqSkew  = tempDbl;



        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        zFactorz.gainImbalanceBypass  = tempDbl;


        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        zFactorz.quadPhaseErrorBypass = tempDbl;

        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        zFactorz.iqSkewBypass  = tempDbl;

        SetModCalfactor( freq, zFactorz);



        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Setting Mod Calfactor F=%f   %f %f  %e  %f  %f  %e\n", freq,zFactorz.gainImbalance, zFactorz.quadPhaseError,zFactorz.iqSkew ,zFactorz.gainImbalanceBypass, zFactorz.quadPhaseErrorBypass,zFactorz.iqSkewBypass );
    }



    return(byte_read);



}
long ModulationCalTable::ReadDcNullFromFile(FILE *thefile, const unsigned long &entrySize)
{

    if(!thefile)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, Cal file not open!\n");
        return(CAL_FILE_ERROR);
    }

    ///////////////////////////////////////////////////////////////////
    //Unsigned Char     FLAG = ENTRY_BOARD_INFO
    //Unsigned Long     Entry SIze in bytes
    //------------------------------------------
    //Double            Filter bypass null offset I
    //Double            Filter bypass null offset q
    //-------------------------------------------
    //Double            Frequency
    //Double            inull
    //Double            qnull
    //------------------------------------------
    //Double            Frequency
    //Double            inull
    //Double            qnull
    //------------------------------------------
    //etc....


    unsigned long byte_read = 0;
    long result;
    double          tempDbl;

    result = ReadDouble(thefile, tempDbl);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    filterBypassNullOffset.inull = tempDbl;

    result = ReadDouble(thefile, tempDbl);
    if(result<0)return(CAL_FILE_ERROR);
    byte_read+=result;
    filterBypassNullOffset.qnull = tempDbl;

    JAMES_DEBUG {
        fprintf(drvr?drvLogFD:stdout,"  If Null\n");
        fprintf(drvr?drvLogFD:stdout,"  Bypass Filter Offset I=%f Q=%f\n", filterBypassNullOffset.inull,  filterBypassNullOffset.qnull) ;
    }

    long bytesRemaining = entrySize - byte_read;
    long entriesLeft = bytesRemaining/SIZE_BYTES_DOUBLE/3;   //freq, inull, qnull

    if(fmod(bytesRemaining/SIZE_BYTES_DOUBLE, 3)!=0)
    {
        fprintf(drvr?drvLogFD:stderr, "Error, DC Null calfactor entries must be multiple of 3\n");
        return(byte_read);
    }

    double freq;
    DcNull zNull;
    for(long e=0; e<entriesLeft; e++)
    {

        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        freq  = tempDbl;


        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        zNull.inull  = tempDbl;


        result = ReadDouble(thefile, tempDbl);
        if(result<0)return(CAL_FILE_ERROR);
        byte_read+=result;
        zNull.qnull  = tempDbl;

        SetDcNull( freq, zNull);



        JAMES_DEBUG fprintf(drvr?drvLogFD:stdout,"    Setting Null Calfactor F=%f   I=%f  Q=%f\n", freq, zNull.inull, zNull.qnull);
    }



    return(byte_read);



}

unsigned long ModulationCalTable::WritePathSwitchPointsToFile(FILE *thefile)
{ 
     if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:ModulationCalTable:WritePathSwitchPointsToFile  -> File not open\n");
        return(0);
    }


    ///////////////////////////
    // Need to write the Path Switch Points
    //  15 Jan 2014
    ///////////////////////////
    ////////////////////////////////////////////////
    //Unsigned Char     FLAG = ENTRY_MOD_PATH_POINTS
    //Unsigned Long     Entry SIze in bytes
    //-------------------------------------------
    //Double            Frequency
    //Double            Frequency
    //Double            Frequency...
    ////
    unsigned long byteswritten=0;
    byteswritten+=WriteUChar(thefile, ENTRY_MOD_PATH_POINTS);
    unsigned long numSwitchPoints = pathSwitchPoints.size();
    unsigned long sizeBytes = numSwitchPoints*SIZE_BYTES_DOUBLE;
    byteswritten+=WriteULong(thefile, sizeBytes);    //Write entry size in bytes
    
    for(unsigned long i = 0;i<numSwitchPoints;i++)
        byteswritten+=WriteDouble(thefile, pathSwitchPoints[i]);
    
    return(byteswritten);
}

unsigned long ModulationCalTable::WriteModFactorsToFile(FILE *thefile)
{
    if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:ModulationCalTable:WriteModFactorsToFile -> File not open\n");
        return(0);
    }




    ////////////////////////////////////////////////
    //Unsigned Char     FLAG = ENTRY_MOD_FACTORS
    //Unsigned Long     Entry SIze in bytes
    //-------------------------------------------
    //Double            Frequency
    //Double            gainImbalance
    //Double            quadPhaseError
    //Double            iqSkew
    //Double            gainImbalanceBypass
    //Double            quadPhaseErrorBypass
    //Double            iqSkewBypass
    //------------------------------------------
    //Double            Frequency
    //Double            gainImbalance
    //Double            quadPhaseError
    //Double            iqSkew
    //Double            gainImbalanceBypass
    //Double            quadPhaseErrorBypass
    //Double            iqSkewBypass
    //------------------------------------------
    //etc....

    unsigned long byteswritten=0;
    fpos_t  current_fpos, size_bytes_fpos;
    unsigned long entrysize = 0;

    byteswritten+=WriteUChar(thefile, ENTRY_MOD_FACTORS);

    fgetpos (thefile, &size_bytes_fpos);	  //Store this locaiton for later, we want to go back here and write the entry size later
    WriteULong(thefile, 0);   	            //Dummy entry size for now

    JAMES_DEBUG {
        fprintf(drvr?drvLogFD:stdout,"\n");
        fprintf(drvr?drvLogFD:stdout,"    Writing Modulation Calfactors\n");
    }




    //Each frequency gets its own
    std::map<double, ModCalfactor >::iterator it;
    for(it = modulationCalFactors.begin(); it!=modulationCalFactors.end(); it++)
    {
        entrysize+=WriteDouble(thefile, (*it).first);       //freq
        entrysize+=WriteDouble(thefile, (*it).second.gainImbalance );
        entrysize+=WriteDouble(thefile, (*it).second.quadPhaseError);
        entrysize+=WriteDouble(thefile, (*it).second.iqSkew);
        entrysize+=WriteDouble(thefile, (*it).second.gainImbalanceBypass );
        entrysize+=WriteDouble(thefile, (*it).second.quadPhaseErrorBypass);
        entrysize+=WriteDouble(thefile, (*it).second.iqSkewBypass);

    }

    //Go back up to the location for the Entry size, and fill in the blank spot.
    fgetpos (thefile, &current_fpos);
    fsetpos(thefile,  &size_bytes_fpos);
    byteswritten+=WriteULong(thefile, entrysize);    //Write entry size in bytes
    fsetpos (thefile, &current_fpos);	//Go back to the end


    byteswritten+=entrysize;
    
    
    return(byteswritten);

}
unsigned long ModulationCalTable::WriteDcNullFactorsToFile(FILE *thefile)
{

    if(thefile == NULL)
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR:ModulationCalTable:WriteDcNullFactorsToFile -> File not open\n");
        return(0);
    }
    ////////////////////////////////////////////////
    //Unsigned Char     FLAG = ENTRY_BOARD_INFO
    //Unsigned Long     Entry SIze in bytes
    //------------------------------------------
    //Double            Filter bypass null offset I
    //Double            Filter bypass null offset q
    //-------------------------------------------
    //Double            Frequency
    //Double            inull
    //Double            qnull
    //------------------------------------------
    //Double            Frequency
    //Double            inull
    //Double            qnull
    //------------------------------------------
    //etc....


    unsigned long byteswritten=0;
    fpos_t  current_fpos, size_bytes_fpos;
    unsigned long entrysize = 0;

    byteswritten+=WriteUChar(thefile, ENTRY_MOD_DC_NULL);

    fgetpos (thefile, &size_bytes_fpos);	  //Store this locaiton for later, we want to go back here and write the entry size later
    WriteULong(thefile, 0);   	            //Dummy entry size for now

    JAMES_DEBUG {
        fprintf(drvr?drvLogFD:stdout,"\n");
        fprintf(drvr?drvLogFD:stdout,"    Writing DC Null Calfactors\n");
    }


    entrysize+=WriteDouble(thefile, filterBypassNullOffset.inull);
    entrysize+=WriteDouble(thefile, filterBypassNullOffset.qnull);



    //Each frequency gets its own
    std::map<double, DcNull >::iterator it;
    for(it = dcNullFactors.begin(); it!=dcNullFactors.end(); it++)
    {
        entrysize+=WriteDouble(thefile, (*it).first);
        entrysize+=WriteDouble(thefile, (*it).second.inull);
        entrysize+=WriteDouble(thefile, (*it).second.qnull);

    }


    //Go back up to the location for the Entry size, and fill in the blank spot.
    fgetpos (thefile, &current_fpos);
    fsetpos(thefile,  &size_bytes_fpos);
    byteswritten+=WriteULong(thefile, entrysize);    //Write entry size in bytes
    fsetpos (thefile, &current_fpos);	//Go back to the end


    byteswritten+=entrysize;

    return(byteswritten);
}

unsigned long ModulationCalTable::WriteToFile(FILE *thefile)
{
    unsigned long byteswritten=0;

    byteswritten+=WriteDcNullFactorsToFile(thefile);
    byteswritten+=WriteModFactorsToFile(thefile);
    byteswritten+=WritePathSwitchPointsToFile(thefile);

    return(byteswritten);
}
 
DcNull ModulationCalTable::GetDcNull(const double &freq, const bool &filterBypass, int &statusCode)
{
    DcNull now;
#ifdef DRIVER_CAL
    now.inull = NH_BAD_CAL_FACTOR_D;
    now.qnull = NH_BAD_CAL_FACTOR_D;
#else
    now.inull = 0.0;
    now.qnull = 0.0;
#endif

    statusCode = NH_CAL_FACTOR_OK;
  //  if(!ValidCalFrequency(freq))statusCode = NH_INVALID_CAL_FACTOR_FREQ;



    //See if the map is empty. It shouldnt be...
    if(dcNullFactors.empty())
    {
        fprintf(drvr?drvLogFD:stderr, "ERROR: DC Null calfactors are empty!\n");
        return(now);
    }

    //Map is stored sorted from lowest to highest
    std::map<double, DcNull>::iterator afterIt = dcNullFactors.lower_bound(freq);

    if(afterIt == dcNullFactors.end()) //voltage requested is higher than max frequency in the list, return the max value...
    {

        std::map<double, DcNull>::reverse_iterator lastOne = dcNullFactors.rbegin();
        now = (*lastOne).second;
        if(filterBypass)
        {
            // fprintf(drvr?drvLogFD:stdout,"filterbypass\n");
            // fprintf(drvr?drvLogFD:stdout,"    i = %f q = %f  \n", now.inull, now.qnull);

            now.inull+=filterBypassNullOffset.inull;
            now.qnull+=filterBypassNullOffset.qnull;
        }

        return(now);

    } else {
        if((afterIt == dcNullFactors.begin())||((*afterIt).first == freq))
        {
            now = (*afterIt).second;
            if(filterBypass)
            {
                //fprintf(drvr?drvLogFD:stdout,"filterbypass\n");
                //fprintf(drvr?drvLogFD:stdout,"    i = %f q = %f  \n", now.inull, now.qnull);

                now.inull+=filterBypassNullOffset.inull;
                now.qnull+=filterBypassNullOffset.qnull;
            }
//      printf("Null %f       %f\n", now.inull, now.qnull);
            return(now);
        }
    }


    DcNull before, after;

    double fbefore, fafter;
    before =(*afterIt).second;
    fbefore = (*afterIt).first;

    afterIt--;
    after = (*afterIt).second;
    fafter = (*afterIt).first;
    
    
    unsigned pathBefore;  // = FreqToSrcPath(fbefore);
    unsigned pathAfter;  //  = FreqToSrcPath(fafter);
    
    pathBefore = FrequencyToPath(fbefore);
    pathAfter= FrequencyToPath(fafter);
    if((pathBefore!=pathAfter))   //If we have a frequency that is between calpoints that cross a filter switchpoint, hold the value from the used path rather than interpolate
    {
        printf("ModulationCalTable::GetDcNull->Between Path Switch Points\n");
        unsigned pathActual;  // = FreqToSrcPath(freq);
        pathActual = FrequencyToPath(freq);
    
        if(pathActual == pathBefore)
            now=before;
        else
            now=after;
    
    }else
    {

        now.inull = ScalarLinearInterpolate(freq, fbefore, fafter, before.inull, after.inull);
        now.qnull = ScalarLinearInterpolate(freq, fbefore, fafter, before.qnull, after.qnull);
    }

    if(filterBypass)
    {
        //  fprintf(drvr?drvLogFD:stdout,"filterbypass\n");
        //  fprintf(drvr?drvLogFD:stdout,"    i = %f q = %f  \n", now.inull, now.qnull);

        now.inull+=filterBypassNullOffset.inull;
        now.qnull+=filterBypassNullOffset.qnull;
    }
// printf("Null %f       %f\n", now.inull, now.qnull);
    return(now);


}

//#ifdef DRIVER_CAL
/**********************************
 * Following functions only compiled in the driver
 ************************************************/
unsigned long ReceiveCalTable::MakeRxKey(GainPath path, double rxdsavalue)
{

    return(MakeKey( path, rxdsavalue, false));


}
unsigned long ReceiveCalTable::MakeIfKey(  double ifdsavalue)
{
    //THRU THRU is dummy value
    return(MakeKey( NH_THRU_THRU, ifdsavalue, true));


}
unsigned long ReceiveCalTable::MakeKey(GainPath path, double  dsavalue, bool ifcalfactor)
{

    unsigned long key = 0;
    unsigned long ds1=0,  range=0;
    range = path << 14;
    ds1 = (unsigned long) ( dsavalue/0.25);
    ds1 <<= 7;

    if(!ifcalfactor)
        key = range |  ds1;
    else
        key = (unsigned long)(dsavalue/0.25);

    //fprintf(drvr?drvLogFD:stdout,"Key = %lu\n", key);

    return(key);




}
unsigned long SourceCaltable::MakeRangeKey( GainPath path,double dsa1value, double dsa2value)
{
    unsigned long key = 0;
    unsigned long ds1=0, ds2 = 0, range=0;
    range = path << 14;
    ds1 = (unsigned long) (dsa1value/0.25);

    ds2 = (unsigned long) (dsa2value/0.25);
    ds1 <<= 7;

    key = range | ds2 | ds1;


    // fprintf(drvr?drvLogFD:stdout,"Key = %lu\n", key);

    return(key);


}
//#endif


