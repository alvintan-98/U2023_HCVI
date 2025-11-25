//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hb_ppmu_constraints.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-13 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "hb_ppmu_properties.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONFIG_I
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_CONFIG_I::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_CURRENT;
	maxi = HB_PPMU_MAX_CURRENT;
}

void UTL_HB_PPMU_PR_CONFIG_I::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_CURRENT;
	maxi = HB_PPMU_MAX_CURRENT;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_CONFIG_V
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_CONFIG_V::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VOLTAGE;
	maxi = HB_PPMU_MAX_VOLTAGE;
}

void UTL_HB_PPMU_PR_CONFIG_V::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VOLTAGE;
	maxi = HB_PPMU_MAX_VOLTAGE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_ICLAMP_MAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_ICLAMP_MAX::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_DEFAULT_CURRENT;
	maxi = HB_PPMU_MAX_ICLAMP;
}

void UTL_HB_PPMU_PR_ICLAMP_MAX::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_DEFAULT_CURRENT;
	maxi = HB_PPMU_MAX_ICLAMP;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_ICLAMP_MIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_ICLAMP_MIN::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_ICLAMP;
	maxi = HB_PPMU_DEFAULT_CURRENT;
}

void UTL_HB_PPMU_PR_ICLAMP_MIN::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_ICLAMP;
	maxi = HB_PPMU_DEFAULT_CURRENT;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_IFORCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_IFORCE::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_CURRENT;
	maxi = HB_PPMU_MAX_CURRENT;
}

void UTL_HB_PPMU_PR_IFORCE::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_CURRENT;
	maxi = HB_PPMU_MAX_CURRENT;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_IFORCE_RANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_IFORCE_RANGE::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_IRANGE;
	maxi = HB_PPMU_MAX_IRANGE;
}

void UTL_HB_PPMU_PR_IFORCE_RANGE::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_IRANGE;
	maxi = HB_PPMU_MAX_IRANGE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_DELAY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_MEASURE_DELAY::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MEASURE_DELAY;
	maxi = HB_PPMU_MEASURE_DELAY;
}

void UTL_HB_PPMU_PR_MEASURE_DELAY::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MEASURE_DELAY;
	maxi = HB_PPMU_MEASURE_DELAY;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_IRANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_MEASURE_IRANGE::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_IRANGE;
	maxi = HB_PPMU_MAX_IRANGE;
}

void UTL_HB_PPMU_PR_MEASURE_IRANGE::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_IRANGE;
	maxi = HB_PPMU_MAX_IRANGE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_SAMPLES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_MEASURE_SAMPLES::GetConstraints(unsigned int& mini, unsigned int& maxi) const
{
	mini = HB_PPMU_MIN_MEASURE_SAMPLES;
	maxi = HB_PPMU_MAX_MEASURE_SAMPLES;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_MEASURE_VRANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_MEASURE_VRANGE::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VRANGE;
	maxi = HB_PPMU_MAX_VRANGE;
}

void UTL_HB_PPMU_PR_MEASURE_VRANGE::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VRANGE;
	maxi = HB_PPMU_MAX_VRANGE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_TIMEOUT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_TIMEOUT::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_TIMEOUT;
	maxi = HB_PPMU_MAX_TIMEOUT;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VCLAMP_MAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_VCLAMP_MAX::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VCLAMP_POS;
	maxi = HB_PPMU_MAX_VCLAMP_POS;
}

void UTL_HB_PPMU_PR_VCLAMP_MAX::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VCLAMP_POS;
	maxi = HB_PPMU_MAX_VCLAMP_POS;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VCLAMP_MIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_VCLAMP_MIN::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VCLAMP_NEG;
	maxi = HB_PPMU_MAX_VCLAMP_NEG;
}

void UTL_HB_PPMU_PR_VCLAMP_MIN::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VCLAMP_NEG;
	maxi = HB_PPMU_MAX_VCLAMP_NEG;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VFORCE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_VFORCE::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VRANGE;
	maxi = HB_PPMU_MAX_VRANGE;
}

void UTL_HB_PPMU_PR_VFORCE::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VRANGE;
	maxi = HB_PPMU_MAX_VRANGE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VFORCE_RANGE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_VFORCE_RANGE::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VOLTAGE;
	maxi = HB_PPMU_MAX_VOLTAGE;
}

void UTL_HB_PPMU_PR_VFORCE_RANGE::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VOLTAGE;
	maxi = HB_PPMU_MAX_VOLTAGE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_HB_PPMU_PR_VRAIL_MAX
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_VRAIL_MAX::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VRANGE;
	maxi = HB_PPMU_MAX_VRANGE;
}
void UTL_HB_PPMU_PR_VRAIL_MAX::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VRANGE;
	maxi = HB_PPMU_MAX_VRANGE;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GUTL_HB_PPMU_PR_VRAIL_MIN
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_HB_PPMU_PR_VRAIL_MIN::GetConstraints(double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VRANGE;
	maxi = HB_PPMU_MAX_VRANGE;
}
void UTL_HB_PPMU_PR_VRAIL_MIN::GetConstraints(int hw_type, double& mini, double& maxi) const
{
	mini = HB_PPMU_MIN_VRANGE;
	maxi = HB_PPMU_MAX_VRANGE;
}

