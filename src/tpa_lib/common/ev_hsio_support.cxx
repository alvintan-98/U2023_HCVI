#include "hwp.h"
#include <math.h>

const float EQUAL_RNG_0 = 0.25;
const float EQUAL_RNG_1 = 0.50;
const float EQUAL_RNG_2 = 0.75;
const float EQUAL_RNG_3 = 1.0 ;
const float EMPHA_RSL   = 1.0 / 32;


int32 compute_equalizer_bit( float percent )
{
    int32 ret_data = 0x0;   
    if ( percent <  EQUAL_RNG_0 ) {
	ret_data = 0x0;
    } 
    else if((percent >= EQUAL_RNG_0) && (percent < EQUAL_RNG_1)) {
	ret_data = 0x1;
    }
    else if((percent >= EQUAL_RNG_1) && (percent < EQUAL_RNG_2)) {
	ret_data = 0x2;
    }
    else if(percent >= EQUAL_RNG_2) {
	ret_data = 0x3;
    }

    return (ret_data & 0x3);
}

float compute_equalizer_percent( int32 equal )
{
    float ret_data = 0.0;
    equal         = equal & 0x3;
    switch( equal ) {
    case 0x0:
	ret_data  = 0.25;
	break;
    case 0x1:
	ret_data  = 0.50;
	break;
    case 0x2:
	ret_data  = 0.75;
	break;
    case 0x3:
	ret_data  = 1.00;
	break;
    default:
	break;
    }
    
    return ret_data;
}


int32 computePeakSettingFromPercentage( float pcnt  )
{
    int32 ret_data = (int32) ((pcnt /  EMPHA_RSL) - 0.5);

    return ret_data;
}

float computePercentageFromPeakSetting( int32 reg_val )
{
    reg_val    = reg_val & 0x1f;
    float pcnt = (reg_val+ 1) * EMPHA_RSL;
    return pcnt;
}

