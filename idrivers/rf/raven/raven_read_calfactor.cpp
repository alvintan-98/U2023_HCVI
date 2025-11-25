//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_read_calfactor.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-04-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// math
#include <math.h>

// /vobs/idrivers
#include "rf/raven/raven.h"
#include "rf/raven/raven_debug.h"
#include "rf/raven/raven_properties.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_READ_CALFACTORS::Get
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FACTOR_TYPE* UTL_RAVEN_PR_READ_CALFACTORS::Get(const RAVEN_CAL_FACTOR factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, 
																							const int key7, const int key8, const double frequency, const bool interpolate, FACTOR_TYPE* offset, const bool error, int* num_factors)
{
	// get calfactor from cal object
	FACTOR_TYPE* factors;
    
	if (factor < RAVEN_COEFFICIENT_NUM && RAVENCAL != NULL)
	{
		factors = RAVENCAL->Get((RFFactorTypeS)factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency, interpolate, offset, num_factors);
		if (factors && RAVENDebugActive)
		{
		  const char* name[] = {"SRC REF  ", "SRC DSA  ", "MSR RF   ", "MSR IFDSA", "MSR IFDIG", "MSR IFFRQ", "MSR DET  ", "MSR DETFR", "MSR INC  ", "NOI MSR  ", "NOI SR/MR", "NOI SRC  ", "VEC 1P   ", "VEC 2P   ", "AWG MOD  ", "NOI SRCGA", "NOI MSRGA"};
		  switch (RAVENCAL->Keys(factor)) 
		  {
		    case 1: RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR: %s=%.9f KEYS=[%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, frequency, interpolate); break;
		    case 2: RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR: %s=%.9f KEYS=[%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, frequency, interpolate); break;
		    case 3: RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR: %s=%.9f KEYS=[%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, frequency, interpolate); break;
		    case 4: RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR: %s=%.9f KEYS=[%d:%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, key4, frequency, interpolate); break;
		    case 5: RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR: %s=%.9f KEYS=[%d:%d:%d:%d:%d] FREQ=%f INT=%d\n", name[factor], factors[0], key1, key2, key3, key4, key5, frequency, interpolate); break;
		  }
      
    }
  }

	// check if valid
	if (!factors && error && !using_sim)
	{
		char key[100]; 
		sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", key1, key2, key3, key4, key5, key6, key7, key8);
		switch(factor)
		{
			case RAVEN_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source primary reference path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, 
				                __LINE__);
				break;
	
            case RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source DSA delta gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, 
				                __LINE__);
				break;
			case RAVEN_SCALAR_MEASURE_RF_PATH_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure RF path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Path", IntS(key2), __FILE__, __LINE__);
				break;

			case RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF path delta gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Filter", IntS(key2), "DSA", IntS(key3),	__FILE__, 
				                __LINE__);
				break;

			case RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF digitizer delta gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Digitizer", IntS(key2), "ADC", IntS(key3),
												"Dig Filter", IntS(key4), __FILE__, __LINE__);
				break;

			case RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF frequency response delta gain calfactor", UTL_VOID, NO_SITES, "Key", StringS(key), "Frequency", FloatS(frequency), 
													__FILE__, __LINE__);
				break;

			case RAVEN_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF detector delta gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), __FILE__, __LINE__);
				break;

			case RAVEN_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF detector frequency response delta gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "DSA", IntS(key2),
												"Filter", IntS(key3), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RAVEN_NOISE_SOURCE:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise source calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RAVEN_NOISE_MEASURE:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise measure calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Digitizer", IntS(key2), "Frequency", FloatS(frequency), __FILE__, 
												__LINE__);
				break;
	
			case RAVEN_VECTOR_ONE_PORT_ERROR_TERM:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid vector 1 port calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Path", IntS(key2), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RAVEN_VECTOR_TWO_PORT_ERROR_TERM:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid vector 2 port calfactors", UTL_VOID, NO_SITES, "Port 1", IntS(key1), "Port 2", IntS(key2), "Path", IntS(key3), 
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RAVEN_AWG_MODULATION:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid AWG modulation cal factor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Filter", IntS(key2),  
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RAVEN_NOISE_SOURCE_GAMMA:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise source gamma calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RAVEN_NOISE_MEASURE_GAMMA:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise measure gamma calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
		}
	}

	// return factor (or NULL if not found)
	return factors;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_READ_CALFACTORS::ReadIFFrequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double* UTL_RAVEN_PR_READ_CALFACTORS::ReadIFFrequency(const int instance, const RF_PORT port, const double frequency, const int dig, int* num_factors)
{
	// debug
	if (RAVENDebugActive) 
	  RAVEN_DEBUG(RF_DEBUG_INFO, "ReadIFFrequency(instance=%d, port=%d, frequency=%f, dig=%d)\n", instance, port, frequency, dig);

	// get keys
	double filter_frequency = RAVENFilterFrequency->GetCache(instance);
	RF_PORT_FILTER filter = RAVEN_DATA::GetRcvFilter(filter_frequency);
	double dig_filter_frequency = RAVENDigFilterFrequency->GetCache(instance);
	int dig_filter = (dig_filter_frequency == 150e6 ? 2 : (dig_filter_frequency == 300e6 ? 3 : 1));
	int dig_adc = (RAVENConverterRate->GetCache(instance) > 250e6 ? 2 : 1);
	if (RAVENDebugActive) 
	  RAVEN_DEBUG(RF_DEBUG_INFO, "  FIL=%d (%f) DIG: FIL=%d (%f) ADC=%d\n", filter, filter_frequency, dig_filter, dig_filter_frequency, dig_adc);

	// read factors
	double* p_factor = NULL;


//std::cout<<"Get Calfactors IFF Freq. Port: " << port  << "\tFilter: " << filter << "\tdig: " <<  dig << "\tdig Filter: "<< dig_filter << "\tdig adc: " << dig_adc  << "\tFrequency: "<< frequency <<std::endl;

	p_factor = Get(RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, dig, dig_filter, dig_adc, 0, 0, 0, frequency, false, NULL, false, num_factors);
	return p_factor;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_READ_IF_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_READ_IF_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	// get pins
	utl_IPinML dig_pins =  UTL_GetInternalPinML(RAVENSM->GetDIGPins());
  
	// check array size
	unsigned long elements = 0;
	elements = (RAVENReadCalFactors->m_if_frequencies == UTL_VOID ? 129 : RAVENReadCalFactors->m_if_frequencies.GetSize(1));

	if (results.GetSize() < elements)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough.", UTL_VOID, NO_SITES, "Property", this->GetName(), "Actual", IntS(results.GetSize()), "Required", IntS(elements), 
										__FILE__,  __LINE__);
		return;
	}
    
	// loop pins
 	utl_IPinMLIter i_pin, i_dig_pin;
	for (i_pin = pins.Begin(), i_dig_pin = dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get pin data
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex(); 
		int instance = (*i_pin).GetInstance();
		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int dig =  RAVENHW->GetDIGIndexFromDIGOption(port, 1);

		// get filter data
		double filter_frequency = RAVENFilterFrequency->GetCache(instance);
		RF_PORT_FILTER filter = RAVEN_DATA::GetRcvFilter(filter_frequency);
		double dig_filter_frequency = RAVENDigFilterFrequency->GetCache(instance);
		int dig_filter = (dig_filter_frequency == 150e6 ? 2 : (dig_filter_frequency == 300e6 ? 3 : 1));
		int dig_adc = (RAVENConverterRate->GetCache(instance) > 250e6 ? 2 :1);

		// get full list of calfactors
		double* factors = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, dig, dig_filter, dig_adc , 0, 0, 0, -1.0);
		if (!factors)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to obtain IF calibration factors", UTL_VOID, NO_SITES, "Property", this->GetName(), "Port", IntS(port), "Digitizer", IntS(dig), __FILE__,  
											__LINE__);
			return;
		}
		
		// if sim
		if (using_sim)
		  continue;

		// full list
		if (RAVENReadCalFactors->m_if_frequencies == UTL_VOID)
		{
			for (int i = 0 ; i < elements ; i++)
			{
				results[site][i*2] = factors[i*2];
				results[site][i*2+1] = -factors[i*2+1];
			}
		}

		// frequency based
		else
		{
			// loop frequencies
			for (short f = 0 ; f < elements ; f++)
			{
				// frequency based
				if (RAVENReadCalFactors->m_bandwidths[site][f] == 0.0)
				{
					double* factor;
					factor = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, dig, dig_filter, dig_adc, 0, 0, 0, fabs(RAVENReadCalFactors->m_if_frequencies[site][f]));
					if (!factor)
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to obtain IF calibration factor", UTL_VOID, NO_SITES, "Frequency", FloatS(RAVENReadCalFactors->m_if_frequencies[site][f]), 
														"Port", IntS(port), "Digitizer", IntS(dig), __FILE__,	__LINE__);
						return;
					}
					results[site][f] = -factor[0];
				}

				// frequency/bandwidth based
				else
					for (short f = 0 ; f < elements ; f++)
					{
						double half_band = RAVENReadCalFactors->m_bandwidths[site][f] / 2.0;
						double f1 = fabs(RAVENReadCalFactors->m_if_frequencies[site][f]) - half_band;
						double f2 = fabs(RAVENReadCalFactors->m_if_frequencies[site][f]) + half_band;
						unsigned short i_f1, i_f2;
						for (i_f1 = 0 ; i_f1 < 258 ; i_f1 += 2)
							if (f1 < factors[i_f1])
								break;
						if (fabs(f1-factors[i_f1-2]) < fabs(f1-factors[i_f1]))
							i_f1 -= 2;
						for (i_f2 = i_f1 ; i_f2 < 258 ; i_f2 += 2)
							if (f2 < factors[i_f2])
								break;
						if (fabs(f2-factors[i_f2-2]) < fabs(f2-factors[i_f2]))
							i_f2 -= 2;
						results[site][f] = 0.0;
						for (short i = i_f1 ; i <= i_f2  ; i += 2)
							results[site][f] += pow(10, -factors[i+1] / 10);
						results[site][f] = 10.0 * log10(results[site][f] / ((i_f2 - i_f1) / 2 + 1) + 1e-21);
					}
			}
		}
	} 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_READ_NOISE_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_READ_NOISE_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	// get additional pins
	utl_IPinML dig_pins =  UTL_GetInternalPinML(RAVENSM->GetDIGPins());
	utl_IPinML src_pins = UTL_GetInternalPinML(RAVENNoiseMeasureSetup->m_pins);

	// get noise calfactor type
	RF_NOISE_CALFACTOR_TYPE myNoiseFactorType =  RAVENReadCalFactors->m_noiseFactorType;

	// get frequency
	double myFreq =(RAVENReadCalFactors ? RAVENReadCalFactors->m_frequency : 0);

	// for all pins
	utl_IPinMLIter i_msr_pin, i_src_pin, i_dig_pin;
	utl_IRWFloatM1DIter i_results(results, i_msr_pin);
	for (i_msr_pin = pins.Begin(), i_src_pin = src_pins.Begin(), i_dig_pin = dig_pins.Begin() ; !i_msr_pin.End() ; i_msr_pin++, i_src_pin++, i_dig_pin++)
	{
		// get pin info
		RF_PORT msr_port = (RF_PORT)(*i_msr_pin).GetBoardChannel();
		RF_PORT src_port = (RF_PORT)(*i_src_pin).GetBoardChannel();
		unsigned short dig = RAVENHW->GetDIGIndexR(i_dig_pin->GetResource());

		// read calfactors
		double* myFactors;
		switch (myNoiseFactorType)
		{	
			// noise source
			case RF_CALFACTOR_NOISE_ENR:
				if (myFactors = RAVENReadCalFactors->Get(RAVEN_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[0];
				break;          

			case RF_CALFACTOR_NOISE_PORT_DSA:
				if (myFactors = RAVENReadCalFactors->Get(RAVEN_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[1];
				break;          

			// noise measure
			case RF_CALFACTOR_NOISE_PCOLD:
				if (myFactors = RAVENReadCalFactors->Get(RAVEN_NOISE_MEASURE, msr_port, dig-1, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[0];
				break;          

			case RF_CALFACTOR_NOISE_GAIN_BANDWIDTH:
				if (myFactors = RAVENReadCalFactors->Get(RAVEN_NOISE_MEASURE, msr_port, dig-1, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[1];
				break;          

			case RF_CALFACTOR_NOISE_NFSYS:
				if (myFactors = RAVENReadCalFactors->Get(RAVEN_NOISE_MEASURE, msr_port, dig-1, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[3];
				break;          
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_READ_VECTOR_1PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_READ_VECTOR_1PORT_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	if (results.GetSize(1) < 6)
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be  6. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__,  __LINE__);

	utl_IPinML myDigPins =  UTL_GetInternalPinML(RAVENSM->GetDIGPins());
	double myFreq = RAVENReadCalFactors->m_frequency;

	if (pins.Valid())
		if (myDigPins.Valid())
			for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = myDigPins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
			{
				int instance = (*i_pin).GetInstance();
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
				SITE site = (*i_pin).GetSite();
				// get internal digitizer pins
				unsigned short dig = RAVENHW->GetDIGIndexR(i_dig_pin->GetResource());			
                   
				// get data from cache
                RFRcvPathS rfMeasurePath = RFRcvPathS(RAVENReceivePath->GetCache(instance) - RF_RCV_PATH_10);
                int path = rfMeasurePath % 4 + RF_RCV_PATH_10;
                
                double *myFactors = RAVENReadCalFactors->Get(RAVEN_VECTOR_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][i] =  (myFactors ? myFactors[i] : 0);
			}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_READ_VECTOR_2PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_READ_VECTOR_2PORT_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	if (results.GetSize(1) < 12)
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be 24. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__,  __LINE__);

	utl_IPinML myDigPins =  UTL_GetInternalPinML(RAVENSM->GetDIGPins());
	utl_IPinML secondary_pins = UTL_GetInternalPinML(RAVENReadCalFactors->m_vector2ndPort);

	double myFreq = RAVENReadCalFactors->m_frequency;

	if (pins.Valid())
		if (myDigPins.Valid())
			for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = myDigPins.Begin(), i_pin2 = secondary_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++, i_pin2++)
			{
				int instance = (*i_pin).GetInstance();
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
				RF_PORT port2 = (RF_PORT)(*i_pin2).GetBoardChannel();

				SITE site = (*i_pin).GetSite();

				// get internal digitizer pins
				unsigned short dig = RAVENHW->GetDIGIndex((*i_dig_pin).GetBoardChannel());			

				// get data from cache
                RFRcvPathS rfMeasurePath = RFRcvPathS(RAVENReceivePath->GetCache(instance) - RF_RCV_PATH_10);
                int path = rfMeasurePath % 4 + RF_RCV_PATH_10;

				// get first 3 error terms from port 1
				double *my1pFactors = RAVENReadCalFactors->Get(RAVEN_VECTOR_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][i] =  (my1pFactors ? my1pFactors[i] : 0);

				// get second 3 error terms from port 2
				double *my1pFactors2 = RAVENReadCalFactors->Get(RAVEN_VECTOR_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][6 + i] =  (my1pFactors2 ? my1pFactors2[i] : 0);

				// get remaining 6 error terms for 2 port vector
				double *my2pFactors = RAVENReadCalFactors->Get(RAVEN_VECTOR_TWO_PORT_ERROR_TERM, port, port2, path, dig-1, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 12; i++)
					results[site][12 + i] =  (my2pFactors ? my2pFactors[i] : 0);
			}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RAVEN_DRIVER::RegisterReadCalProperties
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_DRIVER::RegisterReadCalProperties(int	channels)
{
	// register atomic properties
	RegisterProperty (new UTL_RAVEN_PR_READ_IF_CALFACTORS            (UTL_RF_PR_READ_IF_CALFACTORS,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE)));
	RegisterProperty (new UTL_RAVEN_PR_READ_NOISE_CALFACTORS         (UTL_RF_PR_READ_NOISE_CALFACTORS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
	RegisterProperty (new UTL_RAVEN_PR_READ_VECTOR_1PORT_CALFACTORS  (UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
	RegisterProperty (new UTL_RAVEN_PR_READ_VECTOR_2PORT_CALFACTORS  (UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
}

