//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_read_calfactor.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-04-01 kgraham
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// math
#include <math.h>

// unison
#include "rf32_driver.h"
#include "rf/rf32/rf32_hardware.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// cal objects
extern UTL_RF_CAL_OBJECT* RF32CAL;

// setup manager object pointer
extern UTL_RF_SETUP_MANAGER* RF32SM;

// hardware object pointer
extern RF32_HARDWARE* RF32HW;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_CALFACTORS::Get
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
FACTOR_TYPE* UTL_RF32_PR_READ_CALFACTORS::Get(const RF_CALIBRATION_COEFFICIENT_TYPE factor, const int key1, const int key2, const int key3, const int key4, const int key5, const int key6, 
																							const int key7, const int key8, const double frequency, const bool interpolate, FACTOR_TYPE* offset, const bool error, int* num_factors)
{
	// get calfactor from cal object
	FACTOR_TYPE* factors = 0;
    
	if (factor < RF32_CALIBRATION_COEFFICIENT_NUM)
		factors = RF32CAL->Get(factor, key1, key2, key3, key4, key5, key6, key7, key8, frequency, interpolate, offset, num_factors);

	// check if valid
	if (!factors && error && !using_sim)
	{
		char key[100]; 
		sprintf(key,"%d:%d:%d:%d:%d:%d:%d:%d", key1, key2, key3, key4, key5, key6, key7, key8);
		switch(factor)
		{
			case RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source primary reference path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Mode", IntS(key2), "Generator", IntS(key3), 
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RF32_SCALAR_SOURCE_SECONDARY_REFERENCE_PATH_RELATIVE_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source secondary reference path relative gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Mode", IntS(key3), 
												"Generator", IntS(key4), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source output DSA relative gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "DSA", IntS(key2), 
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RF32_SCALAR_SOURCE_PA_INPUT_CIRCUIT_PATH_RELATIVE_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source PA input circuit path relative gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Mode", IntS(key3), 
												"Generator", IntS(key4), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RF32_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source internal DSA relative gain calfactor", UTL_VOID, NO_SITES, "Brick", IntS(key2), "Module", IntS(key1), "Mux", IntS(key3), 
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RF32_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source power amplifier relative gain calfactor", UTL_VOID, NO_SITES, "Brick", IntS(key2), "Module", IntS(key1), "Level", IntS(key3), 
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RF32_SCALAR_MEASURE_RF_PATH_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure RF path gain calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Path", IntS(key2), "Discriminator", IntS(key3),
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF path delta gain calfactor", UTL_VOID, NO_SITES, "Brick", IntS(key2), "Module", IntS(key1), "Diplexer", IntS(key3),
												"Filter", IntS(key5), __FILE__, __LINE__);
				break;

			case RF32_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF digitizer delta gain calfactor", UTL_VOID, NO_SITES, "Brick", IntS(key2), "Module", IntS(key1), "Amp", IntS(key3),
												"Digitizer", IntS(key4), __FILE__, __LINE__);
				break;

			case RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN:
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF frequency response delta gain calfactor", UTL_VOID, NO_SITES, "Key", StringS(key), "Frequency", FloatS(frequency), 
													__FILE__, __LINE__);
				break;

			case RF32_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF detector delta gain calfactor", UTL_VOID, NO_SITES, "Brick", IntS(key2), "Module", IntS(key1), __FILE__, __LINE__);
				break;

			case RF32_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar measure IF detector frequency response delta gain calfactor", UTL_VOID, NO_SITES, "Brick", IntS(key2), "Module", IntS(key1),
												"Offset", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RF32_NOISE_SOURCE:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise source calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RF32_NOISE_MEASURE:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid noise measure calfactors", UTL_VOID, NO_SITES, "Port", IntS(key1), "Digitizer", IntS(key2), "Frequency", FloatS(frequency), __FILE__, 
												__LINE__);
				break;
	
			case RF32_VECTOR_ONE_PORT_ERROR_TERM:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid vector 1 port calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Path", IntS(key2), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
	
			case RF32_VECTOR_TWO_PORT_ERROR_TERM:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid vector 2 port calfactors", UTL_VOID, NO_SITES, "Port 1", IntS(key1), "Port 2", IntS(key2), "Path", IntS(key3), 
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RF32_AWG_MODULATION:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid AWG modulation cal factor", UTL_VOID, NO_SITES, "Brick", IntS(key1), "Generator", IntS(key2), "Filter", IntS(key3), 
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RF32_SWEPT_ONE_PORT_ERROR_TERM:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid swept 1 port calfactor", UTL_VOID, NO_SITES, "Port", IntS(key1), "Path", IntS(key2), "Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;

			case RF32_SWEPT_TWO_PORT_ERROR_TERM:
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid swept 2 port calfactors", UTL_VOID, NO_SITES, "Port 1", IntS(key1), "Port 2", IntS(key2), "Path", IntS(key3), 
												"Frequency", FloatS(frequency), __FILE__, __LINE__);
				break;
		}
	}

	// return factor (or NULL if not found)
	return factors;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_CALFACTORS::ReadIFFrequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double* UTL_RF32_PR_READ_CALFACTORS::ReadIFFrequency(const RF_PORT port, const int instance, const double frequency, const int dig, int* num_factors)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "ReadIFFrequency(port=%d, instance=%d, frequency=%f, dig=%d)\n", port, instance, frequency, dig);

	// diplexer
	double diplexer_frequency = RF32DiplexerFrequency->GetCache(instance);
	RF_PORT_DIPLEXER diplexer = RF32_CONFIG::GetRcvDiplexer(diplexer_frequency);

	// filter
	double filter_frequency = RF32FilterFrequency->GetCache(instance);
	RF_PORT_FILTER filter = RF32_CONFIG::GetRcvFilter(RF32FilterType->GetCache(instance), filter_frequency);

	// digitizer filter
	double dig_filter_frequency = RF32DigFilterFrequency->GetCache(instance);
	int dig_filter = (RF32HW->IsDIGHSB() ? 0 : (dig_filter_frequency == 150e6 ? 1 : (dig_filter_frequency == 300e6 ? 2 : 0)));

	// adc
	bool dig_hi_adc = RF32ConverterRate->GetCache(instance) > 250e6;

	// factors
	double* p_factor = NULL;
	p_factor = Get(RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RF32_PORT_MOD_PORT(port), RF32_BRICK_PORT(port), diplexer, filter, RF32_DIG_GAIN_PATH(filter_frequency, diplexer_frequency), dig - 1, dig_filter, 0, frequency, false, NULL, false, num_factors);
	return p_factor;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_IF_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_READ_IF_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	// get pins
	utl_IPinML dig_pins =  UTL_GetInternalPinML(RF32SM->GetDIGPins());
  
	// check array size
	unsigned int elements = 0;
	elements = (RF32ReadCalFactors->m_if_frequencies == UTL_VOID ? 129 : RF32ReadCalFactors->m_if_frequencies.GetSize(1));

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
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());  
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();

		// get filter data
		double diplexer_frequency = RF32DiplexerFrequency->GetCache(instance);
		RF_PORT_DIPLEXER diplexer = RF32_CONFIG::GetRcvDiplexer(diplexer_frequency);
		double filter_frequency = RF32FilterFrequency->GetCache(instance);
		RF_PORT_FILTER filter = RF32_CONFIG::GetRcvFilter(RF32FilterType->GetCache(instance), filter_frequency);
		double dig_filter_frequency = RF32DigFilterFrequency->GetCache(instance);
		int dig_filter = (RF32HW->IsDIGHSB() ? 0 : (dig_filter_frequency == 150e6 ? 1 : (dig_filter_frequency == 150e6 ? 2 : 0)));
		bool dig_hi_adc = RF32ConverterRate->GetCache(instance) > 250e6;

		// get full list of calfactors
		double* factors =
                 RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RF32_PORT_MOD_PORT(port), RF32_BRICK_PORT(port)
                 , diplexer, filter, RF32_DIG_GAIN_PATH(filter_frequency, diplexer_frequency), dig-1, dig_filter, 0, -1.0);
		if (!factors)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to obtain IF calibration factors", UTL_VOID, NO_SITES, "Property", this->GetName(), "Port", IntS(port), "Digitizer", IntS(dig), __FILE__,  
											__LINE__);
			return;
		}

		// full list
		if (RF32ReadCalFactors->m_if_frequencies == UTL_VOID)
		{
			for (int i = 0 ; i < elements ; i++)
			{
				results[site][i*2] = -factors[i*3];
				results[site][i*2+1] = factors[i*3+(dig_hi_adc ? 2 : 1)];
			}
		}

		// frequency based
		else
		{
			// loop frequencies
			for (short f = 0 ; f < elements ; f++)
			{
				// frequency based
				if (RF32ReadCalFactors->m_bandwidths[site][f] == 0.0)
				{
				    double* factor(0);
				    factor = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RF32_PORT_MOD_PORT(port)
				     , RF32_BRICK_PORT(port), diplexer, filter, RF32_DIG_GAIN_PATH(filter_frequency, diplexer_frequency), dig-1
				     , dig_filter, 0, fabs(RF32ReadCalFactors->m_if_frequencies[site][f]));
					if (!factor)
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unable to obtain IF calibration factor", UTL_VOID, NO_SITES, "Frequency", FloatS(RF32ReadCalFactors->m_if_frequencies[site][f]), 
														"Port", IntS(port), "Digitizer", IntS(dig), __FILE__,	__LINE__);
						return;
					}
					results[site][f] = -factor[0];
				}

				// frequency/bandwidth based
				else
					for (short f = 0 ; f < elements ; f++)
					{
						double half_band = RF32ReadCalFactors->m_bandwidths[site][f] / 2.0;
						double f1 = fabs(RF32ReadCalFactors->m_if_frequencies[site][f]) - half_band;
						double f2 = fabs(RF32ReadCalFactors->m_if_frequencies[site][f]) + half_band;
						unsigned short i_f1, i_f2;
						for (i_f1 = 0 ; i_f1 < 384 ; i_f1 += 3)
							if (f1 < factors[i_f1])
								break;
						if (fabs(f1-factors[i_f1-3]) < fabs(f1-factors[i_f1]))
							i_f1-=3;
						for (i_f2 = i_f1 ; i_f2 < 384 ; i_f2 += 3)
							if (f2 < factors[i_f2])
								break;
						if (fabs(f2-factors[i_f2-3]) < fabs(f2-factors[i_f2]))
							i_f2-=3;
						results[site][f] = 0.0;
						for (short i = i_f1 ; i <= i_f2  ; i+=3)
							results[site][f] += pow(10, -factors[i+1] / 10);
						results[site][f] = 10.0 * log10(results[site][f] / ((i_f2 - i_f1) / 3 + 1) + 1e-21);
					}
			}
		}
	} 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_NOISE_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_READ_NOISE_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	// get additional pins
	utl_IPinML dig_pins =  UTL_GetInternalPinML(RF32SM->GetDIGPins());
	utl_IPinML src_pins = UTL_GetInternalPinML(RF32NoiseMeasureSetup->m_pins);

	// get frequency
	double myFreq =(RF32ReadCalFactors ? RF32ReadCalFactors->m_frequency : 0);

	// get noise calfactor type
	RF_NOISE_CALFACTOR_TYPE myNoiseFactorType =  RF32ReadCalFactors->m_noiseFactorType;

	// for all pins
	utl_IPinMLIter i_msr_pin, i_src_pin, i_dig_pin;
	utl_IRWFloatM1DIter i_results(results, i_msr_pin);
	for (i_msr_pin = pins.Begin(), i_src_pin = src_pins.Begin(), i_dig_pin = dig_pins.Begin() ; !i_msr_pin.End() ; i_msr_pin++, i_src_pin++, i_dig_pin++)
	{
		// get pin info
		RF_PORT msr_port = (RF_PORT)(*i_msr_pin).GetBoardChannel();
		RF_PORT src_port = (RF_PORT)(*i_src_pin).GetBoardChannel();
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());

		// read calfactors
		double* myFactors;
		switch (myNoiseFactorType)
		{	
			// noise source
			case RF_CALFACTOR_NOISE_ENR:
				if (myFactors = RF32ReadCalFactors->Get(RF32_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[0];
				break;          

			case RF_CALFACTOR_NOISE_PORT_DSA:
				if (myFactors = RF32ReadCalFactors->Get(RF32_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[1];
				break;          

			// noise measure
			case RF_CALFACTOR_NOISE_PCOLD:
				if (myFactors = RF32ReadCalFactors->Get(RF32_NOISE_MEASURE, msr_port, dig-1, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[0];
				break;          

			case RF_CALFACTOR_NOISE_GAIN_BANDWIDTH:
				if (myFactors = RF32ReadCalFactors->Get(RF32_NOISE_MEASURE, msr_port, dig-1, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[1];
				break;          

			case RF_CALFACTOR_NOISE_NFSYS:
				if (myFactors = RF32ReadCalFactors->Get(RF32_NOISE_MEASURE, msr_port, dig-1, 0, 0, 0, 0, 0, 0, myFreq, false))
					*i_results = myFactors[3];
				break;          
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_VECTOR_1PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_READ_VECTOR_1PORT_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	if (results.GetSize(1) < 6)
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be  6. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__,  __LINE__);

	utl_IPinML myDigPins =  UTL_GetInternalPinML(RF32SM->GetDIGPins());
	double myFreq = RF32ReadCalFactors->m_frequency;

	if (pins.Valid())
		if (myDigPins.Valid())
			for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = myDigPins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
			{
				RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
				int		instance = (*i_pin).GetInstance();
				SITE site = (*i_pin).GetSite();
				// get internal digitizer pins
			  unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());			
				// get data from cache
				RF_RCV_PATH path = RF32ReceivePath->GetCache(instance);
				double *myFactors = RF32ReadCalFactors->Get(RF32_VECTOR_ONE_PORT_ERROR_TERM, port, path - RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][i] =  (myFactors ? myFactors[i] : 0);
			}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_VECTOR_2PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_READ_VECTOR_2PORT_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	if (results.GetSize(1) < 12)
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be 24. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__,  __LINE__);

	utl_IPinML myDigPins =  UTL_GetInternalPinML(RF32SM->GetDIGPins());
	utl_IPinML secondary_pins = UTL_GetInternalPinML(RF32ReadCalFactors->m_vector2ndPort);

	double myFreq = RF32ReadCalFactors->m_frequency;

	if (pins.Valid())
		if (myDigPins.Valid())
			for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = myDigPins.Begin(), i_pin2 = secondary_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++, i_pin2++)
			{
				RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
				int		instance = (*i_pin).GetInstance();
				RF_PORT port2 = (RF_PORT)(*i_pin2).GetBoardChannel();

				SITE site = (*i_pin).GetSite();

				// get internal digitizer pins
				unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());			

				// get data from cache
				RF_RCV_PATH path = RF32ReceivePath->GetCache(instance);

				// get first 3 error terms from port 1
				double *my1pFactors = RF32ReadCalFactors->Get(RF32_VECTOR_ONE_PORT_ERROR_TERM, port, path - RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][i] =  (my1pFactors ? my1pFactors[i] : 0);

				// get second 3 error terms from port 2
				double *my1pFactors2 = RF32ReadCalFactors->Get(RF32_VECTOR_ONE_PORT_ERROR_TERM, port, path - RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][6 + i] =  (my1pFactors2 ? my1pFactors2[i] : 0);

				// get remaining 6 error terms for 2 port vector
				double *my2pFactors = RF32ReadCalFactors->Get(RF32_VECTOR_TWO_PORT_ERROR_TERM, port, port2, path - RF_RCV_PATH_3, dig-1, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 12; i++)
					results[site][12 + i] =  (my2pFactors ? my2pFactors[i] : 0);
			}
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_SWEPT_1PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_READ_SWEPT_1PORT_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	if (results.GetSize(1) < 6)
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be  6. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__,  __LINE__);

	utl_IPinML myDigPins =  UTL_GetInternalPinML(RF32SM->GetDIGPins());
	double myFreq = RF32ReadCalFactors->m_frequency;

	if (pins.Valid())
		if (myDigPins.Valid())
			for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = myDigPins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
			{
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
				int instance = (*i_pin).GetInstance();
				SITE site = (*i_pin).GetSite();
				// get internal digitizer pins
			  unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());			
				// get data from cache
				RF_RCV_PATH path = RF32ReceivePath->GetCache(instance);
				double *myFactors = RF32ReadCalFactors->Get(RF32_SWEPT_ONE_PORT_ERROR_TERM, port, path - RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][i] =  (myFactors ? myFactors[i] : 0);
			}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_SWEPT_2PORT_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_READ_SWEPT_2PORT_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	if (results.GetSize(1) < 12)
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "The size of the result data needs to be 24. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__,  __LINE__);

	utl_IPinML myDigPins =  UTL_GetInternalPinML(RF32SM->GetDIGPins());
	utl_IPinML secondary_pins = UTL_GetInternalPinML(RF32ReadCalFactors->m_vector2ndPort);

	double myFreq = RF32ReadCalFactors->m_frequency;

	if (pins.Valid())
		if (myDigPins.Valid())
			for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = myDigPins.Begin(), i_pin2 = secondary_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++, i_pin2++)
			{
				RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
				int instance = (*i_pin).GetInstance();
				RF_PORT port2 = (RF_PORT)(*i_pin2).GetInstance();

				SITE site = (*i_pin).GetSite();

				// get internal digitizer pins
				unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());			

				// get data from cache
				RF_RCV_PATH path = RF32ReceivePath->GetCache(instance);

				// get first 3 error terms from port 1
				double *my1pFactors = RF32ReadCalFactors->Get(RF32_SWEPT_ONE_PORT_ERROR_TERM, port, path - RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][i] =  (my1pFactors ? my1pFactors[i] : 0);

				// get second 3 error terms from port 2
				double *my1pFactors2 = RF32ReadCalFactors->Get(RF32_SWEPT_ONE_PORT_ERROR_TERM, port, path - RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 6; i++)
					results[site][6 + i] =  (my1pFactors2 ? my1pFactors2[i] : 0);

				// get remaining 6 error terms for 2 port vector
				double *my2pFactors = RF32ReadCalFactors->Get(RF32_SWEPT_TWO_PORT_ERROR_TERM, port, port2, path - RF_RCV_PATH_3, dig-1, 0, 0, 0, 0, myFreq);
				for (int i = 0; i < 12; i++)
					results[site][12 + i] =  (my2pFactors ? my2pFactors[i] : 0);
			}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_DRIVER::RegisterReadCalProperties
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_DRIVER::RegisterReadCalProperties(int	/* maxChannels */ )
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("RegisterReadCalProperties()");

	// register atomic properties
	RegisterProperty (new UTL_RF32_PR_READ_IF_CALFACTORS            (UTL_RF_PR_READ_IF_CALFACTORS,    (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
	RegisterProperty (new UTL_RF32_PR_READ_NOISE_CALFACTORS         (UTL_RF_PR_READ_NOISE_CALFACTORS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
	RegisterProperty (new UTL_RF32_PR_READ_VECTOR_1PORT_CALFACTORS  (UTL_RF_PR_READ_VECTOR_1PORT_CALFACTORS,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
	RegisterProperty (new UTL_RF32_PR_READ_VECTOR_2PORT_CALFACTORS  (UTL_RF_PR_READ_VECTOR_2PORT_CALFACTORS,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
	RegisterProperty (new UTL_RF32_PR_READ_SWEPT_1PORT_CALFACTORS   (UTL_RF_PR_READ_SWEPT_1PORT_CALFACTORS,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
	RegisterProperty (new UTL_RF32_PR_READ_SWEPT_2PORT_CALFACTORS   (UTL_RF_PR_READ_SWEPT_2PORT_CALFACTORS,(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_WRITE )));
}

