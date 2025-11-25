//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_config.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-02-09 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "UnisonDriverDiag.h"
#include "rf32_data.h"
#include "rf/rf32/rf32_hardware.h"
#include "dev/UTLRFConnectionMap.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hardware object pointer
extern RF32_HARDWARE* RF32HW;

//	pointer to UTL_RESOURCE_MANAGER
extern UTL_RESOURCE_MANAGER *RF32RM;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VARIABLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
	// awg resources from unison_config file: RfConnectionMap
	int  awgResources [ 4 ][ 2 ] = { {  1,  5}, {  17,  21}, {  9, 13}, {  25,  29}};
	bool awgInstCoax  [ 4 ][ 2 ] = { { false, false}, { false, false}, { false, false}, { false, false}};
    void initAwgRsrcs() {
		static bool setAwgResources(true);
        if ( setAwgResources ) {
			for ( int idx = 0; idx < 4; idx++ ) {
				RF_GENERATOR  rfGen = (RF_GENERATOR)(RF_GENERATOR_1 + idx);
				awgResources[ idx ][ 0 ] = rfConnMap->GetAWGConnectionResource( rfGen, false, awgInstCoax[ idx ][ 0 ] );
				awgResources[ idx ][ 1 ] = rfConnMap->GetAWGConnectionResource( rfGen, true,  awgInstCoax[ idx ][ 1 ] );
			}
            setAwgResources = false;
        }
    }
}

unsigned short UTL::RF32_AWG_INDEXR(int resource) 
{ 
	//	this is repetitive with GetAWGInstance but can not be sure which will be called first
	//
	initAwgRsrcs();

	for ( int awg = 0, index = 0; awg < 4; awg++, index++ )
	{
		for ( int modulation = 0; modulation < 2; modulation++ )
		{
			if ( resource == awgResources[ awg ][ modulation ] )
			{
				return( index );	 //	a number from 0 to 7
			}
		}
	}
	return 0;				//	default but may not be correct thing to do 		===>>>> INVESTIGATE
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_CONFIG::GetAWGResource
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns awg resource based on the generator # (RF_GENERATOR_1..RF_GENERATOR_4) and the modulation mode (I/Q)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int RF32_CONFIG::GetAWGResource(const RF_GENERATOR generator, const RF_MODULATION_MODE modulation )
{
	//	kludge because phx thinks there could be more than 4 generators for modulation (2 RF32 subsystems)
	//	
	int gen = (int)(generator - RF_GENERATOR_1) % 4;

	//	this is repetitive with RF32_AWG_INDEX but can not be sure which will be called first
	initAwgRsrcs();

	//	printf( "\t#####  RF32_CONFIG::GetAWGResource : %d\n", awgResources[ gen ][ modulation  - RF_MODULATION_I ] );

	return awgResources[ gen ][ modulation  - RF_MODULATION_I ];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_CONFIG::GetDIGIndex()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns digitizer index (1-8, 0 if invalid) based on brick # (RF_BRICK_1..RF_BRICK_2), module # (RF_MODULE_1..RF_MODULE_4) and option # (1-6)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short RF32_CONFIG::GetDIGIndex(const RF_BRICK brick, const RF_MODULE module, const unsigned short option)
{
	// digitizer index
	unsigned short index[RF32_SYSTEM_BRICKS][RF32_PORT_MODULES][RF32_DIG_OPTIONS+1] = 
	{ 
		//   MODULE 1        MODULE 2        MODULE 3        MODULE 4
		//1 2 3 4 5 6     1 2 3 4 5 6     1 2 3 4 5 6     1 2 3 4 5 6      // OPTION
		{{1,3,0,0,0,0,0},{1,2,3,5,0,0,0},{1,2,3,4,5,7,0},{1,2,4,5,7,0,0}}, // BRICK 1
		{{2,4,0,0,0,0,0},{2,1,4,6,0,0,0},{2,1,4,3,6,8,0},{2,1,3,6,8,0,0}}	 // BRICK 2
	};

	// return index (1 based)
	return index[brick-RF_BRICK_1][module-RF_MODULE_1][option-1];
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_CONFIG::GetRcvDiplexer()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_PORT_DIPLEXER RF32_CONFIG::GetRcvDiplexer(const double diplexer_frequency)
{
	// select diplexer based on frequency
	const double frequency[] = { 7e6, 50e6, 1e15};
	RF_PORT_DIPLEXER diplexer;
	for (diplexer = RF_PORT_DIPLEXER_7MHZ ; diplexer <= RF_PORT_DIPLEXER_200MHZ ; ++diplexer)
		if (diplexer_frequency <= frequency[diplexer-RF_PORT_DIPLEXER_7MHZ])
			break;

	// return diplexer enum value
	return diplexer;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_CONFIG::GetRcvFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_PORT_FILTER RF32_CONFIG::GetRcvFilter(const RF_FILTER_TYPE filter_type, const double filter_frequency)
{
    // select filter based on frequency
    RF_PORT_FILTER filter;
    if (filter_type == RF_FILTER_BAND_PASS)
        filter = RF_PORT_FILTER_BP_1MHZ;
    else
    {
        constexpr double frequency[] = { 25e6, 50e6, 100e6, 1e15};
        for (filter = RF_PORT_FILTER_LP_25MHZ ; filter <= RF_PORT_FILTER_LP_200MHZ ; ++filter)
            if (filter_frequency <= frequency[filter-RF_PORT_FILTER_LP_25MHZ])
                break;
    }

    // return filter enum value
    return filter;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_CONFIG::GetGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the full path total gain based on frequency, gain stage and dsas
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RF32_CONFIG::GetGain(const double frequency, const RF32_SRC_FACTORS factors)
{
	// return total gain
	return -factors.mux_dsa_in + (factors.mux_gain ? 5.1 : -10.2) - (frequency / 6e9 * 12.0);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_CONFIG::GetGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the gain based on the given input and frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double RF32_CONFIG::GetGain(const double frequency, const RF_MUX_MODE mode)
{
	// calculate discrete components gain
	double PE42552  = frequency / 6e9 * -0.1 + -0.5;

	// in any case 1 switch is used
	double gain = PE42552;

	// next brick (another switch)
	if (mode == RF_MUX_OTHER_BRICK)
		gain += PE42552;

	// LO mux (another 2 switches)
	else if (mode == RF_MUX_OTHER_MUX)
		gain += (PE42552 + PE42552);

	// 2nd tone send (another 3 switches)
	else if (mode == RF_MUX_OTHER_MUX)
		gain += (PE42552 + PE42552 + PE42552);

	// invalid input
	return gain;
}
