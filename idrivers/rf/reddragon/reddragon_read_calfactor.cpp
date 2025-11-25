/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_read_calfactor.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// math
#include <math.h>
#include <memory>

// /vobs/idrivers
#include "rf/reddragon/reddragon.h"
#include "rf/reddragon/reddragon_properties.h"

#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"

#include "support_lib/rf/rf_overlay_callback.h" // for insertion loss

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace REDDRAGON;
using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_CALFACTORS::Get
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FACTOR_TYPE* UTL_REDDRAGON_PR_READ_CALFACTORS::Get(const REDDRAGON_CAL_FACTOR factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6,
                                                   const int key7, const int key8, const double frequency, const bool interpolationAllowed, FACTOR_TYPE* offset, const bool error, 
                                                   int* num_factors, int pinResource, int pinResource2, BoolS& CheckForInterpolation)
{
    // get calfactor from cal object
    FACTOR_TYPE* factors(NULL);


    // overlay callback mechanism to get overlay calfactors
    // if no calfactor found in the overlay driver then fetch the base driver calfactor
    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    if (insertionLookup != 0)
    { 
        if (pinResource != -1 && pinResource2 == -1)
        {    
            std::unique_ptr<double[]> calFactor = insertionLookup->getOverlayCalFactor(factor, pinResource, key2, key3, key4, key5, key6, key7, key8, frequency);
            if(calFactor.get())
            {
                factors = calFactor.release();
                return factors;
            }
        }
        else if (pinResource != -1 && pinResource2 != -1) // 2port vector calfactor read
        {
            std::unique_ptr<double[]> calFactor = insertionLookup->getOverlayCalFactor(factor, pinResource/*port1*/, pinResource2/*port2*/, key3, key4, key5, key6, key7, key8, frequency);
            if(calFactor.get())
            {
                factors = calFactor.release();
                return factors;
            }
        }
    }

    // if a real BoolS was passed for checkForInterpolation, set it to true if interpolation will be used
    if (CheckForInterpolation != UTL_VOID && interpolationAllowed && !REDDRAGONCAL->HasFactors((RFFactorTypeS)factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency))
        CheckForInterpolation = true;

//std::cout<<"Factor: " << factor << "\tKey 1: " << key1 << "\tKey 2: " << key2 <<  "\tKey 3: " << key3 << "\tKey 4: " << key4 << "\tKey 5: " << key5 << "\tKey 6: " << key6 << "\tKey 7: " << key7 << "\tKey 8: " << key8 << std::endl;

//std::cout<<"Factor: " << factor << "\tREDDRAGONCAL: " <<  REDDRAGONCAL <<std::endl;

    if (factor < REDDRAGON_COEFFICIENT_NUM && REDDRAGONCAL != NULL)
    {

        factors = REDDRAGONCAL->Get((RFFactorTypeS)factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency, interpolationAllowed, offset, num_factors);
        if (factors && REDDRAGONDebugActive)
        {
            const char* name[] = {"SRC REF  ", "SRC DSA  ", "SRC PA ", "SRC GEN ", "MSR ABS  ", "MSR RFDSA", "MSR IFDSA", "MSR IFFRQ", "NOI MSR  ", "NOI SR/MR", "NOI SRC  ", "VEC 1P   ", "VEC 2P   ", "SWEPT 1P ", "SWEPT 2P ", "AWG MOD  ", "NOI SRCGA", "NOI MSRGA", "MOD CW   ", "MOD CWMSR"};
            switch (REDDRAGONCAL->Keys(factor))
            {
            case 1: REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t CALFACTOR: %s=%.9f KEYS=[%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, frequency, interpolationAllowed); break;
            case 2: REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t CALFACTOR: %s=%.9f KEYS=[%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, frequency, interpolationAllowed); break;
            case 3: REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t CALFACTOR: %s=%.9f KEYS=[%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, frequency, interpolationAllowed); break;
            case 4: REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t CALFACTOR: %s=%.9f KEYS=[%d:%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, key4, frequency, interpolationAllowed); break;
            case 5: REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t CALFACTOR: %s=%.9f KEYS=[%d:%d:%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, key4, key5, frequency, interpolationAllowed); break;
            case 6: REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t CALFACTOR: %s=%.9f KEYS=[%d:%d:%d:%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, key4, key5, key6, frequency, interpolationAllowed); break;
            case 7: REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t CALFACTOR: %s=%.9f KEYS=[%d:%d:%d:%d:%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, key4, key5, key6, key7, frequency, interpolationAllowed); break;
            case 8: REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t CALFACTOR: %s=%.9f KEYS=[%d:%d:%d:%d:%d:%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, key4, key5, key6, key7, key8, frequency, interpolationAllowed); break;
            default: break;
            }
        }
    }
    
    //make sure swept measurements error when there are no calfactors. the Get function only errors when a key is not found,
    //not if frequency isn't found, but swept needs to error in this case.
    bool noSweptFactors = ((factor == REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM || factor == REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM) && 
        !REDDRAGONCAL->HasFactors((RFFactorTypeS)factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency));
    
    // check if valid
    if ((!factors || noSweptFactors) && error && !using_sim)
    {
        char key[100];
        sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", key1, key2, key3, key4, key5, key6, key7, key8);  
        switch(factor)
        {
        case REDDRAGON_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source primary reference path gain calfactor", UTL_VOID, NO_SITES, "Port:Path:Tone:GenOpt:Level:Adjacent", StringS(key), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source delta DSA path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_SCALAR_SOURCE_DELTA_RF_PA_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source delta PA path gain calfactor", UTL_VOID, NO_SITES, "GenOpt", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_SCALAR_SOURCE_DELTA_RF_GEN_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source delta Gen level path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;



        case REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure RF path absolute gain calfactor", UTL_VOID, NO_SITES, "Port:RcvRFPath:Discriminator:PortIFDiplexer:PortIFFilter:MSBIFFilter:DIGIFFilter:DIGConverter", StringS(key), __FILE__, __LINE__);
            break;

        case REDDRAGON_SCALAR_MEASURE_RF_DSA_DELTA_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure RF DSA delta gain calfactor", UTL_VOID, NO_SITES, "Port:RcvRFPath:Discriminator:RFDSA:0:0:0:0", StringS(key), __FILE__, __LINE__);
            break;

        case REDDRAGON_SCALAR_MEASURE_IF_DSA_DELTA_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF DSA delta gain calfactor", UTL_VOID, NO_SITES, "Module:IFDSA:0:PortIFDiplexer:PortIFFilter:MSBIFFilter:DIGIFFilter:DIGConverter", StringS(key), __FILE__, __LINE__);
            break;

        case REDDRAGON_SCALAR_MEASURE_IF_FREQ_DELTA_GAIN:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF frequency response delta gain calfactor", UTL_VOID, NO_SITES, "Module:IFDSA:PortIFDiplexer:PortIFFilter:MSBIFFilter:DIGIFFilter:DIGConverter", StringS(key), __FILE__, __LINE__);
            break;

        case REDDRAGON_NOISE_SOURCE:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise source calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_NOISE_MEASURE:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise measure calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "LOMode", IntS(key2), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid vector 1 port calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Path", IntS(key2), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid vector 2 port calfactors", UTL_VOID, NO_SITES, "Port1:Port2:Path1:Path2:0:0:0:0", StringS(key), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid swept 1 port calfactor", UTL_VOID, NO_SITES, "Port:Path:MSBIndex:LSBIndex:0:0:0:0", StringS(key), "Center Frequency", FloatS(frequency), "RF Frequency", FloatS(frequency + (((key3 << 8) | key4)-380)*250000), __FILE__, __LINE__);
            break;

        case REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid swept 2 port calfactors", UTL_VOID, NO_SITES, "Port1:Port2:Path1:Path2:MSBIndex:LSBIndex:0:0", StringS(key), "Center Frequency", FloatS(frequency), "RF Frequency", FloatS(frequency + (((key3 << 8) | key4)-380)*250000), __FILE__, __LINE__);
            break;

        case REDDRAGON_AWG_MODULATION:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid AWG modulation cal factor", UTL_VOID, NO_SITES,"Port", IntS(key1), "Generator ID" , IntS(key2), "Filter", IntS(key3), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_NOISE_SOURCE_GAMMA:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise source gamma calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_NOISE_MEASURE_GAMMA:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise measure gamma calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_MODULATION_CW_CORRECTION:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid modulation CW correction calfactor", UTL_VOID, NO_SITES, "Port ", IntS(key1), "Source Path", IntS(key2), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_MODULATION_CW_MSR_CORRECTION:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid modulation Measure correction calfactor", UTL_VOID, NO_SITES, "Generator ID", IntS(key1), "Port", IntS(key2), "Source Path", IntS(key3),"Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        case REDDRAGON_EXTERNAL_SOURCE:
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid external source calfactor", UTL_VOID, NO_SITES, "Level", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
            break;

        default: break;
        }
    }

    // return factor (or NULL if not found)
    return factors;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_CALFACTORS::ReadIFFrequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double* UTL_REDDRAGON_PR_READ_CALFACTORS::ReadIFFrequency(const int instance, const RF_PORT port,  int *num_factors)
{
   if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "ReadIFFrequency(instance=%d, port=%d)\n", instance, port);

//TODO need to declare this some place
   int numCalFactors = (REDDRAGONCAL != NULL) ? REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_IF_FREQ_DELTA_GAIN) / 2 : 0;

   //TODO need new SetCache and GetCache for these
   int if_dsa_code_to_program = 0; //This is the if dsa setting in IFF cal
   int msb_dsa_code_to_program = 0;

   //TODO Fix this for all IFF Paths
//   RF_MSB_FILTER msb_filter = RF_MSB_FILTER_LP_900MHZ; // REDDRAGON_DATA::GetRcvMSBFilter(msb_filter_type, msb_filter_frequency); (Filter Combo 8)

   RF_MODULE iff_delta_gain_module = REDDRAGON_PORT_MOD_IFF_DELTA_GAIN(port);
   double diplexer_frequency = REDDRAGONDiplexerFrequency->GetCache(instance), hw_diplexer_frequency = 0;
   RF_PORT_DIPLEXER if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(diplexer_frequency, hw_diplexer_frequency);

   RF_FILTER_TYPE filter_type = REDDRAGONFilterType->GetCache(instance);
   double filter_frequency = REDDRAGONFilterFrequency->GetCache(instance), hw_filter_frequency = 0;
   RF_PORT_FILTER if_filter = REDDRAGON_DATA::GetRcvPortFilter(filter_type, filter_frequency, hw_filter_frequency);

   double dig_filter_frequency = REDDRAGONDigFilterFrequency->GetCache(instance);
   int dig_filter = REDDRAGONHW->IsDigWDSP() ? 3 : (dig_filter_frequency == 150e6 ? 2 : (dig_filter_frequency == 300e6 ? 1 : 3));
   
   RF_MSB_FILTER msb_filter = REDDRAGON_DATA::GetRcvMSBFilter(RF_FILTER_LOW_PASS, dig_filter_frequency);

   double msr_rf_frequency = REDDRAGONMeasureFrequency->GetCache(instance);
   int dig_converter = 1; //HB_CONVERTER_400MHZ; only 400MHz converter for REDDRAGON

   int key1 = (int)iff_delta_gain_module; int  key2 = if_dsa_code_to_program + 1; int key3 = (int)if_diplexer + 1; int key4 = if_filter + 1; int key5 = msb_dsa_code_to_program + 1; int key6 = (int)msb_filter + 1; int key7 = dig_filter; int key8 = dig_converter;
   if (REDDRAGONDebugActive) std::cout << "IFF Cal Factor Keys. Module: " <<  key1 << "\tIF DSA: " << if_dsa_code_to_program + 1 << "\tIF Diplexer: " << if_diplexer + 1 << "\tMSB DSA: " << msb_dsa_code_to_program + 1 << "\tMSB Filter: "  << msb_filter + 1  << "\tDig Filter: " << dig_filter << "\tDig Converter: " << dig_converter << "\tRF Freq : " << msr_rf_frequency << std::endl;

   double *p_factor = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_MEASURE_IF_FREQ_DELTA_GAIN, key1, key2, key3, key4, key5, key6, key7, key8, msr_rf_frequency, false);

   if (!p_factor && !using_sim) 
   {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid IFF path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(msr_rf_frequency), __FILE__, __LINE__);
      return (p_factor);
   }

   *num_factors = numCalFactors;
   return p_factor;

}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_CALFACTORS::ReadRFFrequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_REDDRAGON_PR_READ_CALFACTORS::ReadRFFrequency(const int instance, const RF_PORT port, double rf_frequency, int pinResource)
{
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "ReadRFFrequency(instance=%d, port=%d)\n", instance, port);

    int rcv_path = REDDRAGONReceivePath->GetCache(instance);
    
    double diplexer_frequency = REDDRAGONDiplexerFrequency->GetCache(instance), hw_diplexer_frequency = 0;
    int if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(diplexer_frequency, hw_diplexer_frequency);

    RF_FILTER_TYPE filter_type = REDDRAGONFilterType->GetCache(instance);
    double filter_frequency = REDDRAGONFilterFrequency->GetCache(instance), hw_filter_frequency = 0;
    RF_PORT_FILTER if_filter = REDDRAGON_DATA::GetRcvPortFilter(filter_type, filter_frequency, hw_filter_frequency);

    double dig_filter_frequency = REDDRAGONDigFilterFrequency->GetCache(instance);
    RF_MSB_FILTER msb_filter = REDDRAGON_DATA::GetRcvMSBFilter(RF_FILTER_LOW_PASS, dig_filter_frequency);
    
    int dig_filter = REDDRAGONHW->IsDigWDSP() ? 3 : (dig_filter_frequency == 150e6 ? 2 : (dig_filter_frequency == 300e6 ? 1 : 3));    
    int dig_converter = 1; //HB_CONVERTER_400MHZ; only 400MHz converter for REDDRAGON
    
    auto high_linearity = (REDDRAGONMeasurePerformance->GetCache() == RF_PERFORMANCE_HIGH_LINEARITY) ? true : false;
    
    auto level = REDDRAGONMeasureLevel->GetCache(instance) + REDDRAGONMeasureLevelOffset->GetCache(instance);
    
    auto ifFrequency = REDDRAGONIFFrequency->GetCache(instance); //not used for rf calfactor but doesn't hurt to set correctly
    
    auto ref_rf_frequency = REDDRAGONMeasureFrequency->GetCache(instance);
    int rcv_rf_discriminator = REDDRAGON_SUPPORT::GetRcvPortDiscriminator(ref_rf_frequency, 1); //harmonic is 1

    double rf_gain = 0.0, if_gain = 0.0, if_response = 0.0, if_dsa_gain_cache = 0.0, dummy_if_gain = 0.0, dummy_rf_gain = 0.0;

    // hardware DSA code/values to program
    int port_dsa_code_to_program = 0 /* nominal */, if_dsa_code_to_program = 0 /* nominal */, msb_dsa_code_to_program = 0 /* nominal */;
    double port_dsa_attn_value = 0 /* nominal */, if_dsa_attn_value = 0 /* nominal */, msb_dsa_attn_value = 0 /* nominal */;

    
    // overlay callback mechanism to get insertion loss
    static LTXC::RFSystem::OverlayInsertionLossLookup *insertionLookup(LTXC::RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
  
    // add overlay path gain to level in ApplyScalarMeasureCal and RetrieveScalarMeasureCal below, 
    // then add it to final rf_gain (same application of overlay as in Prepare())
    double overlay_rf_gain = 0.0;
    if (insertionLookup != 0)
        overlay_rf_gain = insertionLookup->getOverlayCalFactorDelta(REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN, pinResource, rcv_path, rcv_rf_discriminator + 1, if_diplexer + 1, if_filter + 1, msb_filter + 1,  dig_filter, 1, rf_frequency);

    //read using the current measure frequency to get the correct dsa values
    REDDRAGON_DATA::ApplyScalarMeasureCalibration(/* input  params */ port, rcv_rf_discriminator, if_diplexer, if_filter, msb_filter, dig_filter, dig_converter, rcv_path, high_linearity, level + overlay_rf_gain, ref_rf_frequency, ifFrequency,
                                                  /* output params */ dummy_rf_gain, dummy_if_gain, if_response, if_dsa_gain_cache, port_dsa_code_to_program, port_dsa_attn_value, if_dsa_code_to_program, if_dsa_attn_value, msb_dsa_code_to_program, msb_dsa_attn_value);
    
    //actual read using the requested rf frequency                                              
    REDDRAGON_DATA::RetrieveScalarMeasureCalibration(/* input  params */ port, rcv_rf_discriminator, if_diplexer, if_filter, msb_filter, dig_filter, dig_converter, rcv_path, high_linearity, level + overlay_rf_gain, rf_frequency, 
                                                   rf_gain, if_gain, port_dsa_code_to_program, if_dsa_code_to_program, msb_dsa_code_to_program);

    rf_gain += overlay_rf_gain;

    double calfactor = -(rf_gain + if_gain);
       
    return calfactor;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_IF_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_IF_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
   //loop pins (single pin, multiple sites)
   utl_IPinMLIter i_pin;
   for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
   {
      // get pin data
      SITE site = (*i_pin).GetSite();
      int instance = (*i_pin).GetInstance();
      RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();

      //get full list of calfactors
      int num_factors = 0;
      double *factors = UTL_REDDRAGON_PR_READ_CALFACTORS::ReadIFFrequency(instance, port, &num_factors);


      if (using_sim) continue;
      if (!factors)
      {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to obtain IF calibration factor", UTL_VOID, NO_SITES, "Port", IntS(port), __FILE__, __LINE__);
         return;
      }

      //Full list. Frequency and calfactor interleved
      if (REDDRAGONReadCalFactors->m_if_frequencies == UTL_VOID)
      {
         //results is resized in the rf.cpp driver to 3*128. This is too small. The rf.cpp needs to be fixed
         results.Resize(num_factors * 2);
         results[site] = 0;
         for (int i = 0; i < num_factors * 2; i=i+2)
         {
             results[site][i] = factors[i];
             results[site][i+1] = -factors[i+1];
         }

      } //Full List. Interleved with frequency. [Freq1,CalFact1,Freq2,CalFact2.... ]
      else //frequency list based
      {
         int numFreqs = REDDRAGONReadCalFactors->m_if_frequencies.GetSize(1);
         int resultsSize = results.GetSize();

         if (resultsSize < numFreqs)
         {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough.", UTL_VOID, NO_SITES, "Property", this->GetName(), "Actual", IntS(resultsSize), "Required", IntS(numFreqs), __FILE__,  __LINE__);
            return;
         }
         results[site] = 0;
         
         //this interleaved calfactor array is padded with 0.0's at the end, need to find last frequency to check for max freq boundary below
         //find it using binary search
         int startIndex = 0;
         int endIndex = num_factors * 2 - 2;
         int midIndex = -1;
         int numLoops = 0;
         
         //result of search
         int lastFreqIndex = -1;
         
         //first, check corner cases where no search is required:        
         //only 1 calfactor
         if (num_factors == 1)
            lastFreqIndex = 0;            
         //entire array is filled with real freqs
         else if (factors[endIndex] != 0.0)
            lastFreqIndex = endIndex;

         //the search: loop until last freq index is found, defensive break and error at 200 loops (should never happen)
         while (lastFreqIndex == -1 && numLoops < 200)
         {
            midIndex = (startIndex + endIndex) / 2;
            
            //all freqs are in the even indeces, so move one up if dividing by 2 gives odd number
            if (midIndex % 2 == 1)
                ++midIndex;
            
            //if middle freq is 0.0, make that the new endpoint of binary search
            if (factors[midIndex] == 0.0)
                endIndex = midIndex;
            else //if middle freq is real freq, make that new starting point of binary search
                startIndex = midIndex;
            
            //loop ends when start and stop are next to each other
            if(startIndex == endIndex - 2)
                lastFreqIndex = startIndex;
                
            numLoops++;        
         }        
         if (numLoops >= 200)
         {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Critical error when parsing IF Freq calfactors to get Max IF Frequency", UTL_VOID, NO_SITES, "Num Factors", IntS(num_factors), "Port", IntS(port), "StartIndex", IntS(startIndex), "EndIndex", IntS(endIndex), __FILE__, __LINE__);
            return;
         }

         // loop frequencies
         for (int fIndex = 0; fIndex < numFreqs; ++fIndex)
         {
            //check outside calfactor range
            if ((REDDRAGONReadCalFactors->m_if_frequencies[site][fIndex] < factors[0]) || (REDDRAGONReadCalFactors->m_if_frequencies[site][fIndex] > factors[lastFreqIndex]))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "IF Frequency Outside of Calibration Range", UTL_VOID, NO_SITES, "Frequency", FloatS(REDDRAGONReadCalFactors->m_if_frequencies[site][fIndex]), "Port", IntS(port), "Min IF Frequency", FloatS(factors[0]), "Max IF Frequency", FloatS(factors[lastFreqIndex]), __FILE__, __LINE__);
                return;
            }

            // frequency based. Returns calfactors for frequency list provided bandwidths = 0;
            if (REDDRAGONReadCalFactors->m_bandwidths[site][fIndex] == 0.0)
            {
               int i_f1 = 0, i_f2 = 0;
               FloatS if_frequency = FloatS(REDDRAGONReadCalFactors->m_if_frequencies[site][fIndex]);

               for (i_f2 = 0; i_f2 <= (num_factors * 2 - 2); i_f2 += 2)
                   if (if_frequency <= factors[i_f2]) break;

               if ((i_f2 == 0 ) || (i_f2 == num_factors * 2 - 2))
               {
                   results[site][fIndex] = -factors[i_f2 + 1];
                   if (REDDRAGONDebugActive)  
                      std::cout<<"NO Interpolating Factors. F1: " << factors[i_f1] <<"\tC1: " << factors[i_f1 + 1]  << "\tResult: "<< results[site][fIndex]  <<std::endl;
               }
               else
               {
                   i_f1 = i_f2 - 2;
                   results[site][fIndex] = -((REDDRAGONReadCalFactors->m_if_frequencies[site][fIndex] - factors[i_f1]) / (factors[i_f2] - factors[i_f1]) * (factors[i_f2 + 1] - factors[i_f1 + 1])   +  factors[i_f1 + 1]);
                   if (REDDRAGONDebugActive) 
                      std::cout<<"Interpolating Factors. F1: " << factors[i_f1] <<"\tC1: " << factors[i_f1 + 1] << "\tF2: " << factors[i_f2]  << "\tCF2: " <<  factors[i_f2 + 1] <<"\tResult: "<< results[site][fIndex]  <<std::endl;
               }

            } //bandwidths =0;

            //frequency/bandwidth != 0;
            //Returns average of IFF calfactors over bandwidth of center Freq m_if_frequencies[site][fIndex]
            else
            {
               double half_band = REDDRAGONReadCalFactors->m_bandwidths[site][fIndex] / 2.0;
               double f1 = REDDRAGONReadCalFactors->m_if_frequencies[site][fIndex] - half_band;
               double f2 = REDDRAGONReadCalFactors->m_if_frequencies[site][fIndex] + half_band;
               int i_f1 = 0, i_f2 = 0;
               for (i_f1 = 0; i_f1 < (num_factors * 2);  i_f1 += 2)
                   if (f1 < factors[i_f1]) break;
               if (fabs(f1 - factors[i_f1 - 2]) < fabs(f1 - factors[i_f1])) i_f1 -= 2;
               for (i_f2 = i_f1; i_f2 < (num_factors * 2); i_f2 += 2) 
                   if (f2 < factors[i_f2]) break;
               if (fabs(f2 - factors[i_f2 - 2]) < fabs(f2 - factors[i_f2])) i_f2 -= 2;
               for (int i = i_f1; i <= i_f2; i += 2)
               {
                   results[site][fIndex] += pow(10, factors[i + 1] / 10);
               }
               results[site][fIndex] = -(10.0 * log10(results[site][fIndex] / ((i_f2 - i_f1) / 2 + 1) + 1e-21));
            } //else bandwidths !=0
         } //for fIndex
      } //if Frequency based
   } //for pins
} //Read


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_NOISE_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_NOISE_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
    // get additional pins
    utl_IPinML src_pins = UTL_GetInternalPinML(REDDRAGONNoiseMeasureSetup->m_pins);

    // get noise calfactor type
    RF_NOISE_CALFACTOR_TYPE myNoiseFactorType = REDDRAGONReadCalFactors->m_noiseFactorType;

    // get frequency
    double myFreq = REDDRAGONReadCalFactors->m_frequency;

    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

    bool firstPinLoop = true;
    bool usingOverlayPinSrc = false;
    bool usingOverlayPinMsr = false;

    // for all pins
    utl_IPinMLIter i_msr_pin, i_src_pin;
    utl_IRWFloatM1DIter i_results(results, i_msr_pin);
    for (i_msr_pin = pins.Begin(), i_src_pin = src_pins.Begin(); !i_msr_pin.End(); ++i_msr_pin, ++i_src_pin)
    {
        // get pin info
        RF_PORT msr_port = (RF_PORT)(*i_msr_pin).GetBoardChannel();
        RF_PORT src_port = (RF_PORT)(*i_src_pin).GetBoardChannel();
        int msrResourceNum = (*i_msr_pin).GetResource();  
        int srcResourceNum = (*i_src_pin).GetResource();
        
        if (firstPinLoop)
        {
            // setup manager wont resolve overlay + non-overlay in same setup, so checking one port, one time is enough
            usingOverlayPinSrc =  src_port >= REDDRAGON_FIRST_REF_PORT &&
                                insertionLookup && 
                                insertionLookup->supportsOverlayPortExp() && 
                                insertionLookup->getOverlayPortNumberFromPinResource(srcResourceNum) != -1;
                                
            usingOverlayPinMsr =  msr_port >= REDDRAGON_FIRST_REF_PORT &&
                                  insertionLookup && 
                                  insertionLookup->supportsOverlayPortExp() && 
                                  insertionLookup->getOverlayPortNumberFromPinResource(msrResourceNum) != -1;
             
            firstPinLoop = false;
        }

        if (!usingOverlayPinSrc && !usingOverlayPinMsr)
        {
            msrResourceNum = -1;
            srcResourceNum = -1;
        }

        int LOKey =  0;
        if (REDDRAGONLOOffset->GetCache((*i_msr_pin).GetInstance()) < 0)
          LOKey = 1;
        RF_NOISE_BW  noiseMode = REDDRAGONNoiseMode->GetCache();
        int modeKey = noiseMode * 2 + LOKey + 1;
        // read calfactors
        double* myFactors;
        switch (myNoiseFactorType)
        {       
        case RF_CALFACTOR_NOISE_ENR: // noise source
            if ((myFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, myFreq, false,NULL, true, NULL, srcResourceNum)))
                *i_results = myFactors[0];
            break;          

        case RF_CALFACTOR_NOISE_PORT_DSA: // noise source
            if ((myFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, myFreq, false, NULL, true, NULL, srcResourceNum)))
                *i_results = myFactors[1];
            break;          

        case RF_CALFACTOR_NOISE_PCOLD: // noise measure
            if ((myFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_MEASURE, msr_port, modeKey, 0, 0, 0, 0, 0, 0, myFreq, false, NULL, true, NULL, msrResourceNum)))
                *i_results = myFactors[0];
            break;          

        case RF_CALFACTOR_NOISE_GAIN_BANDWIDTH: // noise measure
            if ((myFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_MEASURE, msr_port, modeKey, 0, 0, 0, 0, 0, 0, myFreq, false, NULL, true, NULL, msrResourceNum)))
                *i_results = myFactors[1];
            break;          

        case RF_CALFACTOR_NOISE_NFSYS: // noise measure
            if ((myFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_MEASURE, msr_port, modeKey, 0, 0, 0, 0, 0, 0, myFreq, false, NULL, true, NULL, msrResourceNum)))
                *i_results = myFactors[3];
            break;          

        default: break;
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_VECTOR_1PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_VECTOR_1PORT_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	if (results.GetSize(1) < 6) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be  6. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__,  __LINE__);
		return;
	}

    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

	utl_IPinML myDigPins =  UTL_GetInternalPinML(REDDRAGONSM->GetDIGPins());

	double myFreq = REDDRAGONReadCalFactors->m_frequency;
	
    bool firstPinLoop = true;
    bool usingOverlayPins = false;

    if (myDigPins.Valid())
        for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = myDigPins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
        {
            RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
            SITE site = (*i_pin).GetSite();
            int resource = (*i_pin).GetResource();
            
            if (firstPinLoop)
            {
                // setup manager wont resolve overlay + non-overlay in same setup, so checking one port, one time is enough
                usingOverlayPins =  port  >= REDDRAGON_FIRST_REF_PORT &&
                                    insertionLookup && 
                                    insertionLookup->supportsOverlayPortExp() && 
                                    insertionLookup->getOverlayPortNumberFromPinResource(resource) != -1;
                firstPinLoop = false;
            }
            
            if (!usingOverlayPins)
                resource = -1;
            
            float level = REDDRAGONMeasureLevel->GetCache((*i_pin).GetInstance());
            
            // apply overlay to path lookup just like in USER_MEASURE_SETUP
            double overlay_rf_gain_nominal = 0.0;
            if (insertionLookup)
            {
                overlay_rf_gain_nominal = insertionLookup->getInsertionLoss(i_pin->GetResource(), myFreq) * -1;
            }                
            RF_RCV_PATH path = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, myFreq, true, level + overlay_rf_gain_nominal, false, RF_PERFORMANCE_HIGH_LINEARITY);
            
            double *myFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, myFreq, true, NULL, true, NULL, resource);
            for (int i = 0; i < 6; i++)
                results[site][i] =  (myFactors ? myFactors[i] : 0);
        }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_VECTOR_2PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_VECTOR_2PORT_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	if (results.GetSize(1) < 24) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be 24. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__,  __LINE__);
		return;
	}

    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

	utl_IPinML myDigPins =  UTL_GetInternalPinML(REDDRAGONSM->GetDIGPins());
	utl_IPinML secondary_pins = UTL_GetInternalPinML(REDDRAGONReadCalFactors->m_vector2ndPort);

	double myFreq = REDDRAGONReadCalFactors->m_frequency;
	bool firstPinLoop = true;
	bool usingOverlayPins = false;

    if (myDigPins.Valid())
        for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = myDigPins.Begin(), i_pin2 = secondary_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++, i_pin2++)
        {
            RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
            RF_PORT port2 = (RF_PORT)(*i_pin2).GetBoardChannel();
            int resource = (*i_pin).GetResource();;
            int resource2 = (*i_pin2).GetResource();

            if (firstPinLoop)
            {
                // setup manager wont resolve overlay + non-overlay in same setup, so checking one port, one time is enough
                usingOverlayPins =  port  >= REDDRAGON_FIRST_REF_PORT &&
                                    insertionLookup && 
                                    insertionLookup->supportsOverlayPortExp() && 
                                    insertionLookup->getOverlayPortNumberFromPinResource(resource) != -1;
                firstPinLoop = false;
            }

            if (!usingOverlayPins)
            {
                resource = -1;
                resource2 = -1;
            }

            SITE site = (*i_pin).GetSite();

            // get overlay nominals to apply to path lookup just like in USER_MEASURE_SETUP
            double overlay_rf_gain_nominal1 = 0.0, overlay_rf_gain_nominal2 = 0.0;
            if (insertionLookup)
            {
                overlay_rf_gain_nominal1 = insertionLookup->getInsertionLoss(i_pin->GetResource(), myFreq) * -1;

                overlay_rf_gain_nominal2 = insertionLookup->getInsertionLoss(i_pin2->GetResource(), myFreq) * -1;
            }

            //get path data for each port based on level
            float level1 = REDDRAGONMeasureLevel->GetCache((*i_pin).GetInstance());   
            RF_RCV_PATH path1 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, myFreq, true, level1 + overlay_rf_gain_nominal1, false, RF_PERFORMANCE_HIGH_LINEARITY);
            
            //port 2 is output so we add dut gain to it
            float level2 = REDDRAGONMeasureLevel->GetCache((*i_pin2).GetInstance()) + REDDRAGONVector2PortMeasureSetup->m_dut_gain;                                   
            RF_RCV_PATH path2 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, myFreq, true, level2 + overlay_rf_gain_nominal2, false, RF_PERFORMANCE_HIGH_LINEARITY);

            // get first 3 error terms from port 1
            double *my1pFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM, port, path1, 0, 0, 0, 0, 0, 0, myFreq, true, NULL, true, NULL, resource);
            for (int i = 0; i < 6; i++)
                results[site][i] =  (my1pFactors ? my1pFactors[i] : 0);

            // get second 3 error terms from port 2
            double *my1pFactors2 = REDDRAGONReadCalFactors->Get(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM, port2, path2, 0, 0, 0, 0, 0, 0, myFreq, true, NULL, true, NULL, resource2);
            for (int i = 0; i < 6; i++)
                results[site][6 + i] =  (my1pFactors2 ? my1pFactors2[i] : 0);

            // get remaining 6 error terms for 2 port vector
            double *my2pFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM, port, port2, path1, path2, 0, 0, 0, 0, myFreq, true, NULL, true, NULL, resource, resource2);
            for (int i = 0; i < 12; i++)
                results[site][12 + i] =  (my2pFactors ? my2pFactors[i] : 0);
        }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_SWEPT_1PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_SWEPT_1PORT_CALFACTORS::Read(utl_IPinML const &pins, FloatM1D &results)
{
	if (results.GetSize(1) < 6 && REDDRAGONReadCalFactors->m_frequency != -1) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be  6.", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__,  __LINE__);
		return;
	}

    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

	utl_IPinML myDigPins(UTL_GetInternalPinML(REDDRAGONSM->GetDIGPins()));
	
    std::vector<double> listOfFreqs;
    bool fullFreqList;
	
    //if no frequency passed in, return calfactors for entire frequency plan
    if (REDDRAGONReadCalFactors->m_frequency == -1)
    {
        for (int i = 0; i < REDDRAGONSweptFrequencies->m_frequencies.GetSize(); i++)
        {
            listOfFreqs.push_back(REDDRAGONSweptFrequencies->m_frequencies[i]);
        }
        fullFreqList = true;
        
        //resize result array to 7 * freqs, [freq measured, calfactor1, ..., calfactor6] for each freq
        results.Resize(REDDRAGONSweptFrequencies->m_frequencies.GetSize() * 7);
    }
    else //return calfactors just for the requested frequency
    {
        listOfFreqs.push_back(REDDRAGONReadCalFactors->m_frequency);
        fullFreqList = false;
    }

	bool firstPinLoop = true;
	bool usingOverlayPins = false;

	if (myDigPins.Valid()) 
	{
		for (utl_IPinMLIter i_pin(pins.Begin()), i_dig_pin(myDigPins.Begin()); !i_pin.End(); ++i_pin, ++i_dig_pin) 
		{
        
            RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

            int  bandIndex, stepIndex, sweepNum;
            double myFreq;
            double *destPtr, *destEndPtr;
            int resource = (*i_pin).GetResource();  
            
            if (firstPinLoop)
            {
                // setup manager wont resolve overlay + non-overlay in same setup, so checking one port, one time is enough
                usingOverlayPins =  port  >= REDDRAGON_FIRST_REF_PORT &&
                                    insertionLookup && 
                                    insertionLookup->supportsOverlayPortExp() && 
                                    insertionLookup->getOverlayPortNumberFromPinResource(resource) != -1;
                firstPinLoop = false;
            }
            
            if (!usingOverlayPins)
                resource = -1;

            //If no measure frequency plan setup in the driver, return error
            if (REDDRAGONSweptMeasureReadData->m_numCenterFreqs == 0)
            {
               UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "This API requires a Swept-S measurement plan to be setup with SetMeasure1PortSwept() before use.", UTL_VOID, NO_SITES, "Property", GetName(),
                                                                         __FILE__,  __LINE__);
                return;
            }        

            //set destPtr to point to result M1D
            results[i_pin->GetSite()].GetPointers(destPtr, destEndPtr);

            for (unsigned int i = 0; i < listOfFreqs.size(); i++)
            {

                myFreq = listOfFreqs[i];

                // if frequency was not part of the measure plan, return error
                if (REDDRAGONSweptMeasureReadData->frequencyInfo.count(myFreq) == 0)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested frequency is not part of the current measure frequency plan set up with RF.SetMeasure1PortSwept(). If using DEFAULT grid mode, the list of frequencies measured can be retrieved with RF.GetSweptMeasureFrequencies()", UTL_VOID, NO_SITES, "Property", GetName(),
                                                                            "Port", (IntS)port, "Frequency Requested", (FloatS)myFreq, __FILE__,  __LINE__);
                    return;
                }

                //add actual frequency as pair if getting the full list
                if (fullFreqList)
                {
                    *destPtr = myFreq;
                    destPtr++;
                }

                std::tuple<int, int, int> curFrequencyInfo = REDDRAGONSweptMeasureReadData->frequencyInfo[myFreq];
                //get indices of measure plan used to measure this frequency
                bandIndex = std::get<0>(curFrequencyInfo);
                stepIndex = std::get<1>(curFrequencyInfo);
                sweepNum = std::get<2>(curFrequencyInfo);

                double sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
                double centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;

                float level = REDDRAGONMeasureLevel->GetCache((*i_pin).GetInstance());
                
                double overlay_rf_gain_nominal = 0.0;
                if (insertionLookup)
                {
                    overlay_rf_gain_nominal = insertionLookup->getInsertionLoss(i_pin->GetResource(), centerFreq) * -1;
                }
                RF_RCV_PATH path = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, centerFreq, true, level + overlay_rf_gain_nominal, false, RF_PERFORMANCE_HIGH_LINEARITY);

                unsigned int ddcIndex = 0;
                int bandPos = REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex];

                //is the signal on the left or right of the center freq? ddcIndex [0-379] = left band, 380 center freq, [381-760] = right band
                if (bandPos == SWEPT_BAND_LEFT || (bandPos == SWEPT_BAND_DUAL && myFreq <= centerFreq))
                {
                    ddcIndex = 380 - REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];
                }
                else if (bandPos == SWEPT_BAND_RIGHT || (bandPos == SWEPT_BAND_DUAL && myFreq > centerFreq))
                {
                    ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] + 380;
                }      

                //each key can only hold 8 bits, but since our ddcIndex goes up to decimal 760, we need 10 bits to
                //store the entire key, so shift the most significant 2 bits into the first key, and the least
                //significant 8 bits into the second key.
                unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                unsigned short LSBIndex = ddcIndex & 0xFF;

                double* myFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, port, (int)path, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false, NULL, true, NULL, resource);
                for (int idx(0); idx < 6; ++idx, ++destPtr)
                    *destPtr = (myFactors) ? myFactors[idx] : 0;
    
            } //end listOfFreqs
		} //end pin loop
	} //end if pin.Valid()
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_SWEPT_2PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_SWEPT_2PORT_CALFACTORS::Read(utl_IPinML const &pins, FloatM1D &results)
{
	if (results.GetSize(1) < 24 && REDDRAGONReadCalFactors->m_frequency != -1) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be 24.", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__,  __LINE__);
		return;
	}
	
	static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

	utl_IPinML myDigPins(UTL_GetInternalPinML(REDDRAGONSM->GetDIGPins()));
	utl_IPinML secondary_pins(UTL_GetInternalPinML(REDDRAGONReadCalFactors->m_vector2ndPort));
	
	std::vector<double> listOfFreqs;
	bool fullFreqList;
	
	//if no frequency passed in, return calfactors for entire frequency plan
	if (REDDRAGONReadCalFactors->m_frequency == -1)
	{
        for (int i = 0; i < REDDRAGONSweptFrequencies->m_frequencies.GetSize(); i++)
        {
            listOfFreqs.push_back(REDDRAGONSweptFrequencies->m_frequencies[i]);
        }
        fullFreqList = true;
        
        //resize result array to 25 * freqs, [freq measured, calfactor1, ..., calfactor24] for each freq
        results.Resize(REDDRAGONSweptFrequencies->m_frequencies.GetSize() * 25);
	}
	else //return calfactors just for the requested frequency
	{
        listOfFreqs.push_back(REDDRAGONReadCalFactors->m_frequency);
        fullFreqList = false;
	}

	bool firstPinLoop = true;
	bool usingOverlayPins = false;

	if (myDigPins.Valid()) 
	{

		for (utl_IPinMLIter i_pin(pins.Begin()), i_dig_pin(myDigPins.Begin()), i_pin2(secondary_pins.Begin()); !i_pin.End(); ++i_pin, ++i_dig_pin, ++i_pin2) 
		{

			RF_PORT port1((RF_PORT)i_pin->GetBoardChannel());
			RF_PORT port2((RF_PORT)i_pin2->GetBoardChannel());
            int resource = (*i_pin).GetResource();  
            int resource2 = (*i_pin2).GetResource();
            
            if (firstPinLoop)
            {
                // setup manager wont resolve overlay + non-overlay in same setup, so checking one port, one time is enough
                usingOverlayPins =  port1  >= REDDRAGON_FIRST_REF_PORT &&
                                    insertionLookup && 
                                    insertionLookup->supportsOverlayPortExp() && 
                                    insertionLookup->getOverlayPortNumberFromPinResource(resource) != -1;
                firstPinLoop = false;
            }

            if (!usingOverlayPins)
            {
                resource = -1;
                resource2 = -1;
            }

            int bandIndex, stepIndex, sweepNum;
            double myFreq;
            double *destPtr, *destEndPtr;

            //If no measure frequency plan setup in the driver, return error
            if (REDDRAGONSweptMeasureReadData->m_numCenterFreqs == 0)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "This API requires a Swept-S measurement plan to be setup with SetMeasure2PortSwept() before use.", UTL_VOID, NO_SITES, "Property", GetName(),
                                                                         __FILE__,  __LINE__);
                return;
            }

            //assign destPtr to point to results variable
            results[i_pin->GetSite()].GetPointers(destPtr, destEndPtr);
            
            for (unsigned int i = 0; i < listOfFreqs.size(); i++)
            {

                myFreq = listOfFreqs[i];
                
                // get overlay nominals to apply to path lookup just like in USER_MEASURE_SETUP
                double overlay_rf_gain_nominal1 = 0.0, overlay_rf_gain_nominal2 = 0.0;
                if (insertionLookup)
                {
                    overlay_rf_gain_nominal1 = insertionLookup->getInsertionLoss((*i_pin).GetResource(), myFreq) * -1;
                    overlay_rf_gain_nominal2 = insertionLookup->getInsertionLoss((*i_pin2).GetResource(), myFreq) * -1;
                }

                // if frequency was not part of the measure plan, return error
                if (REDDRAGONSweptMeasureReadData->frequencyInfo.count(myFreq) == 0)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested frequency is not part of the current measure frequency plan set up by RF.SetMeasure2PortSwept(). If using DEFAULT grid mode, the list of frequencies measured can be retrieved with RF.GetSweptMeasureFrequencies()", UTL_VOID, NO_SITES, "Property", GetName(),
                                                                            "Port1", (IntS)port1, "Port2", (IntS)port2, "Frequency Requested", (FloatS)myFreq, __FILE__,  __LINE__);
                    return;
                }

                //add actual frequency as pair if getting the full list
                if (fullFreqList)
                {
                    *destPtr = myFreq;
                    destPtr++;
                }

                std::tuple<int, int, int> curFrequencyInfo = REDDRAGONSweptMeasureReadData->frequencyInfo[myFreq];
                //get indices of measure plan used to measure this frequency
                bandIndex = std::get<0>(curFrequencyInfo);
                stepIndex = std::get<1>(curFrequencyInfo);
                sweepNum = std::get<2>(curFrequencyInfo);
    
                double sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
                double centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;
                
                 //get path data for each port based on level
                float level1 = REDDRAGONMeasureLevel->GetCache((*i_pin).GetInstance());                    
                RF_RCV_PATH path1 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, centerFreq, true, level1 + overlay_rf_gain_nominal1, false, RF_PERFORMANCE_HIGH_LINEARITY);
                    
                //port 2 is output so we add dut gain to it
                float level2 = REDDRAGONMeasureLevel->GetCache((*i_pin2).GetInstance()) + REDDRAGONSwept2PortMeasureSetup->m_dut_gain;                    
                RF_RCV_PATH path2 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, centerFreq, true, level2 + overlay_rf_gain_nominal2, false, RF_PERFORMANCE_HIGH_LINEARITY);
                
                unsigned int ddcIndex = 0;
                int bandPos = REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex];
    
                //is the signal on the left or right of the center freq? ddcIndex [0-379] = left band, 380 center freq, [381-760] = right band
                if (bandPos == SWEPT_BAND_LEFT || (bandPos == SWEPT_BAND_DUAL && myFreq <= centerFreq))
                {
                    ddcIndex = 380 - REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];
                }
                else if (bandPos == SWEPT_BAND_RIGHT || (bandPos == SWEPT_BAND_DUAL && myFreq > centerFreq))
                {
                    ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] + 380;
                }

                //each key can only hold 8 bits, but since our ddcIndex goes up to decimal 760, we need 10 bits to
                //store the entire key, so shift the most significant 2 bits into the first key, and the least
                //significant 8 bits into the second key.
                unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                unsigned short LSBIndex = ddcIndex & 0xFF;

                // get data from cache
                // get first 3 complex error terms from port 1
                //double *my1pFactors(REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, port1, path1, 0, 0, 0, 0, 0, 0, myFreq));
                double* my1pFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, port1, (int)path1, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false, NULL, true, NULL, resource);
                for (int idx(0); idx < 6; ++idx, ++destPtr)
                    *destPtr = (my1pFactors) ? my1pFactors[idx] : 0;

                // get second 3 complex error terms from port 2
                //double *my1pFactors2(REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, port2, path2, 0, 0, 0, 0, 0, 0, myFreq));
                double* my1pFactors2 = REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, port2, (int)path2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false, NULL, true, NULL, resource2);
                for (int idx(0); idx < 6; ++idx, ++destPtr)
                    *destPtr = (my1pFactors2) ? my1pFactors2[idx] : 0;

                // get remaining 6 complex error terms for 2 port vector
                double* my2pFactors = REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM, port1, port2, path1, path2, MSBIndex, LSBIndex, 0, 0, centerFreq, false, NULL, true, NULL, resource, resource2);
                for (int idx(0); idx < 12; ++idx, ++destPtr)
                    *destPtr = (my2pFactors) ? my2pFactors[idx] : 0;

            } //end listOfFreqs loop
		} //end pin loop
	} // end if pins.Valid()
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_RF_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_RF_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
   //loop pins (single pin, multiple sites)
   utl_IPinMLIter i_pin;
   for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
   {
        // get pin data
        SITE site = (*i_pin).GetSite();
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int resource = (*i_pin).GetResource();

        double frequency = REDDRAGONReadCalFactors->m_rf_frequencies[site][0];

        double factor = UTL_REDDRAGON_PR_READ_CALFACTORS::ReadRFFrequency(instance, port, frequency, resource);
      


        if (using_sim) continue;
        
//        if (!factors)
//        {
//           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to obtain RF calibration factor", UTL_VOID, NO_SITES, "Port", IntS(port), __FILE__, __LINE__);
//           return;
//        }
        
        results[site][0] = factor;
   }
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REDDRAGON_DRIVER::RegisterReadCalProperties
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGON_DRIVER::RegisterReadCalProperties(int /* maxChannels */)
{
    // register atomic properties
    RegisterProperty (new UTL_REDDRAGON_PR_READ_IF_CALFACTORS           (UTL_RF_PR_READ_IF_CALFACTORS,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new UTL_REDDRAGON_PR_READ_NOISE_CALFACTORS        (UTL_RF_PR_READ_NOISE_CALFACTORS,        (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new UTL_REDDRAGON_PR_READ_VECTOR_1PORT_CALFACTORS (UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new UTL_REDDRAGON_PR_READ_VECTOR_2PORT_CALFACTORS (UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new UTL_REDDRAGON_PR_READ_SWEPT_1PORT_CALFACTORS  (UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new UTL_REDDRAGON_PR_READ_SWEPT_2PORT_CALFACTORS  (UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS,  (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
    RegisterProperty (new UTL_REDDRAGON_PR_READ_RF_CALFACTORS           (UTL_RF_PR_READ_RF_CALFACTORS,           (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
}

