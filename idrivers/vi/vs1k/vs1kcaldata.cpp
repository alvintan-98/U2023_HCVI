////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2012, Henry Benson
// VS1K calibration data interface
////////////////////////////////////////////////////////////////////////////////

#include <climits>
#include <stdint.h>
#include <cstdlib>
#include <cstdio>
#include <time.h>
#include "UnisonDriverDiag.h"
#include "vs1kcaldata.h"
#include <cmath>
#include <limits>

extern UINT VS1KDebug;

namespace UTL
{
const double epsilon = std::numeric_limits<double>::epsilon();

// Constructor
VS1K_CALDATA::VS1K_CALDATA ()
{
    // Initialize all the cal data to invalid
    for (int i = 0; i < OEM_TOTAL_SLOTS; i++) {
        caldata[i].validfv = false;
        caldata[i].validmv = false;
        caldata[i].validmi = false;
    }
}


void VS1K_CALDATA::SetFV(const UINT slot, const double* gains, const double* offsets)
{
    int size = VS1K_NUM_CHANNELS * VS1K_NUM_FV_RANGES * sizeof(double);
    memcpy(caldata[slot].fvgain, gains, size);
    memcpy(caldata[slot].fvoffset, offsets, size);
}

void VS1K_CALDATA::SetMV(const UINT slot, const double* gainsp, const double* offsetsp, const double* gainsm, const double* offsetsm)
{
    int size = VS1K_NUM_CHANNELS * VS1K_NUM_MV_RANGES * sizeof(double);
    memcpy(caldata[slot].mvgainp, gainsp, size);
    memcpy(caldata[slot].mvoffsetp, offsetsp, size);
    memcpy(caldata[slot].mvgainm, gainsm, size);
    memcpy(caldata[slot].mvoffsetm, offsetsm, size);
}

void VS1K_CALDATA::SetMI(const UINT slot, const double* gains, const double* offsets)
{
    int size = VS1K_NUM_CHANNELS * VS1K_NUM_MI_RANGES * sizeof(double);
    memcpy(caldata[slot].migain, gains, size);
    memcpy(caldata[slot].mioffset, offsets, size);
}

bool VS1K_CALDATA::GetValidFV(const UINT slot)
{
    return(caldata[slot].validfv);
}

bool VS1K_CALDATA::GetValidMV(const UINT slot)
{
    return(caldata[slot].validmv);
}

bool VS1K_CALDATA::GetValidMI(const UINT slot)
{
    return(caldata[slot].validmi);
}

void VS1K_CALDATA::SetValidFV(const UINT slot, const bool valid)
{
    caldata[slot].validfv = valid;
}

void VS1K_CALDATA::SetValidMV(const UINT slot, const bool valid)
{
    caldata[slot].validmv = valid;
}

void VS1K_CALDATA::SetValidMI(const UINT slot, const bool valid)
{
    caldata[slot].validmi = valid;
}

std::string VS1K_CALDATA::GetPartNumber(const UINT slot)
{
    return((std::string)caldata[slot].partNumber);
}
    
void VS1K_CALDATA::SetPartNumber(const UINT slot, std::string pn)
{
    strcpy(caldata[slot].partNumber, pn.c_str());
}

std::string VS1K_CALDATA::GetSerialNumber(const UINT slot)
{
    return((std::string)caldata[slot].serialNumber);
}

void VS1K_CALDATA::SetSerialNumber(const UINT slot, std::string pn)
{
    strcpy(caldata[slot].serialNumber, pn.c_str());
}

void VS1K_CALDATA::SetBoardTemperature(const UINT slot, const double temperature)
{
    caldata[slot].boardTemperature = temperature;
}

double VS1K_CALDATA::GetBoardTemperature(const UINT slot)
{
    return(caldata[slot].boardTemperature);
}

void VS1K_CALDATA::SetChannelTemperature(const UINT slot, const UINT channel, const double temperature)
{
    caldata[slot].channelTemperatures[channel-1] = temperature;
}

double VS1K_CALDATA::GetChannelTemperature(const UINT slot, const UINT channel)
{
    return(caldata[slot].channelTemperatures[channel-1]);
}

double VS1K_CALDATA::ApplyCalFactorsFV(const UINT slot, const UINT channel, const double voltage, const double range)
{
    if (!caldata[slot].validfv || (VS1KDebug & VS1K_DEBUG_CAL_BYPASS_FV))
        return(voltage);
    else {
        int ridx = (range <= (100 + epsilon)) ? 0 : 1;
        UINT ch = channel - 1;
        return((voltage - caldata[slot].fvoffset[ch][ridx])/caldata[slot].fvgain[ch][ridx]);
    }
}
    
double VS1K_CALDATA::ApplyCalFactorsMV(const UINT slot, const UINT channel, const bool sensep, const double voltage, const double range)
{
    if (!caldata[slot].validmv || (VS1KDebug & VS1K_DEBUG_CAL_BYPASS_MV))
        return(voltage);
    else {
        int ridx;
        if (range <= (100 + epsilon)) ridx = 0;
        else if (range <= (200 + epsilon)) ridx = 1;
        else if (range <= (500 + epsilon)) ridx = 2;
        else ridx = 3;
        UINT ch = channel - 1;
        if (sensep)
            return((voltage - caldata[slot].mvoffsetp[ch][ridx])/ caldata[slot].mvgainp[ch][ridx]);
        else // the sense_m offset is negative, so we add it...
            return((voltage + caldata[slot].mvoffsetm[ch][ridx])/ caldata[slot].mvgainm[ch][ridx]);
    }
}

double VS1K_CALDATA::ApplyCalFactorsMI(const UINT slot, const UINT channel, const double current, const double range)
{
    if (!caldata[slot].validmi || (VS1KDebug & VS1K_DEBUG_CAL_BYPASS_MI))
        return(current);
    else {
        int ridx;
        if (range <= (20.0e-6 + epsilon)) ridx = 0;
        else if (range <= (200.0e-6 + epsilon)) ridx = 1;
        else if (range <= (2.0e-3 + epsilon)) ridx = 2;
        else ridx = 3;
        UINT ch = channel - 1;
        return((current - caldata[slot].mioffset[ch][ridx])/caldata[slot].migain[ch][ridx]);
    }
}

bool VS1K_CALDATA::WriteCalFile (const UINT slot)
{ 
    char filename[255];

    char *customerdir = getenv("CUSTOMER_DIR");
    if ((customerdir == NULL) || (strlen(customerdir) == 0))
        return false;

    char *ltxtester = getenv("LTX_TESTER");
    if ((ltxtester == NULL) || (strlen(ltxtester) == 0))
        return false;

    snprintf(filename, 255, "%s/testers/%s/calfiles/vs1k-%d",
            customerdir, ltxtester, slot);

    // Open the file for writing, v1.0
    UTL_CALFILE* f = NULL;
    f = new UTL_CALFILE (filename, 1, 0, UTL_CALFILE_MODE_WRITE_WITH_BACKUP);
    if ( f == NULL )
    {
    	printf ( "Insufficient memory for writing\n" );
    	return false;
    }

    // Bail out if could not open it successfully:
    if (f->GetErrorFlag())
    {
    	delete f;
    	return false;
    }

    // Add the board information (PN/SN) in the main scope: 
    if (!f->AddRecord (UTL_CALFILE_STRING_REC("PartNumber", caldata[slot].partNumber))) 
    {
    	delete f;
    	return false;
    }
    
    if (!f->AddRecord (UTL_CALFILE_STRING_REC("SerialNumber", caldata[slot].serialNumber))) 
    {
    	delete f;
    	return false;
    }

    // Add the temperatures in the main scope
    if (!f->AddRecord (UTL_CALFILE_DOUBLE_REC("BoardTemperature", caldata[slot].boardTemperature))) 
    {
    	delete f;
    	return false;
    }

    if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("ChannelTemperatures",
                           VS1K_NUM_CHANNELS, caldata[slot].channelTemperatures)))
    {
    	delete f;
    	return false;
    }

    // Add a section for the force voltage gains and offsets:
    if (!f->AddRecord (UTL_CALFILE_SCOPE_REC("FV calfactors")))
    {
    	delete f;
    	return false;
    }
    
    // Add a section for each channel
    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {

        char chanstr[10];
        sprintf(chanstr, "Channel %1d", ch+1);

        if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(chanstr)))
        {
        	delete f;
        	return false;
        }

        // Add the array of gains (one gain per range):
        if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("Gains",
                           VS1K_NUM_FV_RANGES, caldata[slot].fvgain[ch])))
        {
        	delete f;
        	return false;
        }

        // Add the array of offsets (one offset per range):
        if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("Offsets", 
                           VS1K_NUM_FV_RANGES, caldata[slot].fvoffset[ch])))
        {
        	delete f;
        	return false;
        }

        // Add the end of channel cal factor scope:
        if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC (""))) 
        {
        	delete f;
        	return false;
        }
    }

    // Add the end of FV cal factor scope:
    if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC (""))) 
    {
    	delete f;
    	return false;
    }

    // Add a section for the measure voltage gains and offsets:
    if (!f->AddRecord (UTL_CALFILE_SCOPE_REC("MV calfactors")))
    {
    	delete f;
    	return false;
    }
    
    // Add a section for each channel
    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        
        char chanstr[10];
        sprintf(chanstr, "Channel %1d", ch+1);

        if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(chanstr)))
        {
        	delete f;
        	return false;
        }

        // Add the array of gains (one gain per range):
        if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("GainsP",
                           VS1K_NUM_MV_RANGES, caldata[slot].mvgainp[ch])))
        {
        	delete f;
        	return false;
        }

        // Add the array of offsets (one offset per range):
        if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("OffsetsP", 
                           VS1K_NUM_MV_RANGES, caldata[slot].mvoffsetp[ch])))
        {
        	delete f;
        	return false;
        }

        // Add the array of gains (one gain per range):
        if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("GainsM",
                           VS1K_NUM_MV_RANGES, caldata[slot].mvgainm[ch])))
        {
        	delete f;
        	return false;
        }

        // Add the array of offsets (one offset per range):
        if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("OffsetsM", 
                           VS1K_NUM_MV_RANGES, caldata[slot].mvoffsetm[ch])))
        {
        	delete f;
        	return false;
        }

        // Add the end of channel cal factor scope:
        if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC (""))) 
        {
        	delete f;
        	return false;
        }
    }

    // Add the end of MV cal factor scope:
    if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC (""))) 
    {
    	delete f;
    	return false;
    }

    // Add a section for the measure current gains and offsets:
    if (!f->AddRecord (UTL_CALFILE_SCOPE_REC("MI calfactors")))
    {
    	delete f;
    	return false;
    }

    // Add a section for each channel
    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {
        
        char chanstr[10];
        sprintf(chanstr, "Channel %1d", ch+1);

        if (!f->AddRecord (UTL_CALFILE_SCOPE_REC(chanstr)))
        {
        	delete f;
        	return false;
        }

        // Add the array of gains (one gain per range):
        if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("Gains",
                           VS1K_NUM_MI_RANGES, caldata[slot].migain[ch])))
        {
        	delete f;
        	return false;
        }

        // Add the array of offsets (one offset per range):
        if (!f->AddRecord (UTL_CALFILE_DOUBLE_ARRAY_REC ("Offsets", 

                           VS1K_NUM_MI_RANGES, caldata[slot].mioffset[ch])))
        {
        	delete f;
        	return false;
        }

        // Add the end of channel cal factor scope:
        if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC (""))) 
        {
        	delete f;
        	return false;
        }

    }

    // Add the end of MI cal factor scope:
    if (!f->AddRecord (UTL_CALFILE_SCOPE_END_REC (""))) 
    {
    	delete f;
    	return false;
    }
    
    // Flush the file buffer and close the file:
    delete f;
    return true;
}



bool VS1K_CALDATA::ReadCalFile (const UINT slot)
{ 
    char filename[255];

    char *customerdir = getenv("CUSTOMER_DIR");
    if ((customerdir == NULL) || (strlen(customerdir) == 0))
        return false;

    char *ltxtester = getenv("LTX_TESTER");
    if ((ltxtester == NULL) || (strlen(ltxtester) == 0))
        return false;

    snprintf(filename, 255, "%s/testers/%s/calfiles/vs1k-%d",
            customerdir, ltxtester, slot);

    // Invalidate the cal data for this slot
    caldata[slot].validfv = false;
    caldata[slot].validmv = false;
    caldata[slot].validmi = false;

    // Will need these record pointers:
    const UTL_CALFILE_REC* rec;
    const UTL_CALFILE_STRING_REC* str_rec;
    const UTL_CALFILE_DOUBLE_REC* dbl_rec;
    const UTL_CALFILE_DOUBLE_ARRAY_REC* arr_rec;
    uint16_t arr_size;

    // UTL_CALFILE reports a critical error if it can't read, so we test
    // the file's existence first.  FROG ask Todor about fixing that.
    FILE *tmpfile  = fopen (filename, "r");
    if (!tmpfile) return false;

    // Now open the file for reading, v1.0
    UTL_CALFILE* f = NULL;
    f = new UTL_CALFILE (filename, 1, 0, UTL_CALFILE_MODE_READ);
    if ( f == NULL )
    {
    	printf ( "Insufficient memory for reading\n" );
    	return false;
    }

    // Bail out if could not open it successfully:
    if (f->GetErrorFlag())
    {
    	delete f;
    	return false;
    }

    // Find the board Part Number:
    rec = f->FindRecord ("PartNumber");
    if (!rec)
    {
    	delete f;
    	return false;
    }
    str_rec = (const UTL_CALFILE_STRING_REC*)rec;
    strcpy (caldata[slot].partNumber, str_rec->GetValue());

    // Find the board Serial Number:
    rec = f->FindRecord ("SerialNumber");
    if (!rec)
    {
    	delete f;
    	return false;
    }
    str_rec = (const UTL_CALFILE_STRING_REC*)rec;
    strcpy (caldata[slot].serialNumber, str_rec->GetValue());

    // Some calfiles created during development may not have temperature data, so
    // don't error if we don't find any.  Note, this is as of 3/21/2013 before
    // shipment of U4.1.0, and there are none in the field, so this can be removed
    // at some point in the near future.

    // Find the board temperature
    rec = f->FindRecord ("BoardTemperature");
    if (!rec) 
        caldata[slot].boardTemperature = 0.0;
    else {
        dbl_rec = (const UTL_CALFILE_DOUBLE_REC*)rec;
        caldata[slot].boardTemperature = dbl_rec->GetValue();
    }

    // Find the channel temperatures
    rec = f->FindRecord ("ChannelTemperatures");
    if (!rec) {
        for (int c = 0; c < VS1K_NUM_CHANNELS; c++)
            caldata[slot].channelTemperatures[c] = 0.0;
    }
    else {
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].channelTemperatures, arr_rec->GetArray(arr_size), 
                VS1K_NUM_CHANNELS * sizeof(double));
    }

    // Find the section for force voltage
    rec = f->FindScope ("FV calfactors");
    if (!rec)
    {
    	delete f;
    	return false;
    }

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {

        char chanstr[10];
        sprintf(chanstr, "Channel %1d", ch+1);
        
        // Find the section for the channel
        rec = f->FindScope (chanstr);
        if (!rec)
        {
        	delete f;
        	return false;
        }

        // Find the gain array:
        rec = f->FindRecord ("Gains");
        if (!rec)
        {
        	delete f;
        	return false;
        }
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].fvgain[ch], arr_rec->GetArray(arr_size), 
                VS1K_NUM_FV_RANGES * sizeof(double));

        // Find the offset array:
        rec = f->FindRecord ("Offsets");
        if (!rec)
        {
        	delete f;
        	return false;
        }
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].fvoffset[ch], arr_rec->GetArray(arr_size), 
                VS1K_NUM_FV_RANGES * sizeof(double));

        // Find the end of scope for the channel
        rec = f->FindEndOfScope ();
        if (!rec)
        {
        	delete f;
        	return false;
        }
        
    }

    // Find the end of scope for the FV calfactors:
    rec = f->FindEndOfScope ();
    if (!rec)
    {
    	delete f;
    	return false;
    }

    // Found the caldata, so mark it valid.
    caldata[slot].validfv = true;

    // Find the section for measure voltage
    rec = f->FindScope ("MV calfactors");
    if (!rec)
    {
    	delete f;
    	return false;
    }

    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {

        char chanstr[10];
        sprintf(chanstr, "Channel %1d", ch+1);
        
        // Find the section for the channel
        rec = f->FindScope (chanstr);
        if (!rec)
        {
        	delete f;
        	return false;
        }

         // Find the gain array:
        rec = f->FindRecord ("GainsP");
        if (!rec)
        {
        	delete f;
        	return false;
        }
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].mvgainp[ch], arr_rec->GetArray(arr_size), 
                VS1K_NUM_MV_RANGES * sizeof(double));

        // Find the offset array:
        rec = f->FindRecord ("OffsetsP");
        if (!rec)
        {
        	delete f;
        	return false;
        }
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].mvoffsetp[ch], arr_rec->GetArray(arr_size), 
                VS1K_NUM_MV_RANGES * sizeof(double));

        // Find the gain array:
        rec = f->FindRecord ("GainsM");
        if (!rec)
        {
        	delete f;
        	return false;
        }
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].mvgainm[ch], arr_rec->GetArray(arr_size), 
                VS1K_NUM_MV_RANGES * sizeof(double));

        // Find the offset array:
        rec = f->FindRecord ("OffsetsM");
        if (!rec)
        {
        	delete f;
        	return false;
        }
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].mvoffsetm[ch], arr_rec->GetArray(arr_size), 
                VS1K_NUM_MV_RANGES * sizeof(double));

        // Find the end of scope for the channel
        rec = f->FindEndOfScope ();
        if (!rec)
        {
        	delete f;
        	return false;
        }
        
    }

    // Find the end of scope for the MV calfactors:
    rec = f->FindEndOfScope ();
    if (!rec)
    {
    	delete f;
    	return false;
    }

    // Found the caldata, so mark it valid.
    caldata[slot].validmv = true;
    
    // Find the section for measure current
    rec = f->FindScope ("MI calfactors");
    if (!rec)
    {
    	delete f;
    	return false;
    }
    
    for (int ch = 0; ch < VS1K_NUM_CHANNELS; ch++) {

        char chanstr[10];
        sprintf(chanstr, "Channel %1d", ch+1);

       // Find the section for the channel
        rec = f->FindScope (chanstr);
        if (!rec)
        {
        	delete f;
        	return false;
        }

         // Find the gain array:
        rec = f->FindRecord ("Gains");
        if (!rec)
        {
        	delete f;
        	return false;
        }
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].migain[ch], arr_rec->GetArray(arr_size), 
                VS1K_NUM_MI_RANGES * sizeof(double));

        // Find the offset array:
        rec = f->FindRecord ("Offsets");
        if (!rec)
        {
        	delete f;
        	return false;
        }
        arr_rec = (const UTL_CALFILE_DOUBLE_ARRAY_REC*)rec;
        memcpy (caldata[slot].mioffset[ch], arr_rec->GetArray(arr_size), 
                VS1K_NUM_MI_RANGES * sizeof(double));

        // Find the end of scope for the channel
        rec = f->FindEndOfScope ();
        if (!rec)
        {
        	delete f;
        	return false;
        }

    }

    // Find the end of scope for the MI calfactors:
    rec = f->FindEndOfScope ();
    if (!rec)
    {
    	delete f;
    	return false;
    }

    // Found the caldata, so mark it valid.
    caldata[slot].validmi = true;
    
    // Free the buffer and close the file:
    delete f;
    return true;
}

VS1K_CALDATA* VS1K_CALDATA::pInstance = NULL;
VS1K_CALDATA* VS1K_CALDATA::GetVS1KCalObject (void)
{
    if ( pInstance == NULL )
    {
        pInstance = new VS1K_CALDATA();
    }
    return pInstance;
}
}



