#pragma once

#include <iostream>

#include <Unison.h>
#include <UTL_ModDemod.h>

#include "DlogMod.h"
#include "unit_test/LtxSutMacros.h"

enum class Impairment 
{ 
    ideal, 
    frequency, 
    carrierPhase,
    noise,
    magnitude
};

enum class WaveType
{
    beta1_mu1_mcs_0,
    beta1_mu1_mcs_1,
    beta1_mu1_mcs_4,
    
    beta1_mu1_mcs_0_StfCoverageSequenceEnabled,
    beta1_mu1_mcs_1_StfCoverageSequenceEnabled,
    beta1_mu1_mcs_4_StfCoverageSequenceEnabled,

    beta1_mu1_mcs_4_fromCustomerStfCoverageSequenceEnabled,
    beta1_mu1_mcs_3_fromCustomerStfCoverageSequenceEnabled,
    beta1_mu1_mcs_2_fromCustomerStfCoverageSequenceEnabled,
    beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceEnabled, 

    multiBurst_beta1_mu1_mcs_1_FREERUN_StfCoverageSequenceEnabled,

    DECTnoiseOnly,

    beta1_mu1_mcs_1_fromCustomerStfCoverageSequenceDisabled
};