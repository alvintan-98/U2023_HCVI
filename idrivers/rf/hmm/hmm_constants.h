#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

namespace mmWave_HMM
{

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // TYPE Definitions
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

  typedef std::set<double, std::less<double> > DoubleSet;

  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // CONSTANTS
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LO GENERATOR
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // LO frequency step
  constexpr double HMM_LO_FREQUENCY_STEP(50e6);

  // # of LO levels
  constexpr unsigned short HMM_LO_LEVELS(101);  //HMM has a 10GHz measure range with an LO doubler.

  // HMM LO Freq Start
  constexpr double HMM_LO_FREQ_START(4e9);

  // # of Filter samples
  constexpr int HMM_FILTER_SAMPLES(192);

  // # of frequencies for scalar measure
  constexpr unsigned short HMM_SCALAR_MEASURE_FREQUENCIES(6);

  // # of levels for scalar measure
  constexpr unsigned short HMM_SCALAR_MEASURE_LEVELS(8);
  
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // VECTOR MEASURE
  //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
  // # of levels for vector measure
  constexpr unsigned short HMM_VECTOR_MEASURE_LEVELS(3);
  
  constexpr unsigned short HMM_MODULE_DSAS(8);
  
  inline constexpr uint16_t BIT(const uint16_t bit) { return 1 << bit; };
  
  inline constexpr uint16_t SET(const uint16_t bit) { return (BIT(bit + 1) | BIT(bit)); };
  
  inline constexpr uint16_t CLEAR(const uint16_t bit) { return (BIT(bit + 1)); };

  inline constexpr uint16_t HMM_BIT_DSA(const uint16_t dsa) { return BIT(dsa + 7); };

  constexpr unsigned short HMM_MODULE_ADDRESS_INCREMENT(0x0020);
  
  constexpr unsigned short HMM_REG_BIT_ADC_SETUP(0x3C49);
  
  constexpr double HMM_DSA_MAX_ATTENUATION(31.75);
  
  constexpr unsigned short HMM_LO_AMP_DIG_POT_RESET_CODE(185);
 
}
