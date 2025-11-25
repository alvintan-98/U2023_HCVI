#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "config/icpi_nighthawk/NightHawkGlobals.h"
#include "../diag/UTLRFCommon.h"
#include "../diag/RFDiag.h"

const unsigned short RFNH_BRICKS = LTXC::MAX_NH_BRICK_PER_BUCKET;

const unsigned short RFNH_MAX_BRICK_PORTS = LTXC::MAX_NH_RESOURCES_PER_BRICK;     

const unsigned short RFNH_MAX_PORTS = RFNH_BRICKS*RFNH_MAX_BRICK_PORTS;
// # of awg channels
const unsigned short RFNH_AWG_CHANNELS = 4;

// # of dig channels
const unsigned short RFNH_DIG_CHANNELS = 8;

// digitizer index # (0-7) based on instance
unsigned short RFNH_DIG_INDEX(const int instance);

/***************************************************************
 * class RFNH_CONFIG
 **************************************************************/
  class RFNH_CONFIG
  {
    public:
  
      // constructor
      RFNH_CONFIG() {};

      // returns awg instance based on generator # (RF_GENERATOR_1..RF_GENERATOR_4) and the option modulation mode (I/Q)
      static unsigned int GetAWGInstance(const UTL::RF_GENERATOR generator, const UTL::RF_MODULATION_MODE modulation );

      // returns digitizer index (1-8, 0 if invalid) based on brick # (RF_BRICK_1..RF_BRICK_2), module # (RF_MODULE_1..RF_MODULE_4) and option # (1-6)
      static unsigned short GetDIGIndex(const UTL::RF_BRICK brick, const UTL::RF_MODULE module, const unsigned short option);

      // returns digitizer instance based on index # (0-7)
      static unsigned short GetDIGInstance(const unsigned short dig);

      // return diplexer based on frequency
      static UTL::RF_PORT_DIPLEXER GetRcvDiplexer(const double diplexer_frequency);

      // return filter based on frequency and filter type
      static UTL::RF_PORT_FILTER GetRcvFilter(const UTL::RF_FILTER_TYPE filter_type, const double filter_frequency);

      // returns the full path total gain based on frequency, gain stage and dsas
    //BOB Not Implmented yet:      static double GetGain(const double frequency, const RF32_SRC_FACTORS factors);

      // returns the gain based on the given input and frequency
      static double GetGain(const double frequency, const UTL::RF_MUX_MODE mode);
  };
