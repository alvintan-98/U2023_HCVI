/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh.h"

/**************************************************
 * RFNH_CONFIG::GetRcvDiplexer()
 ***************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF_PORT_DIPLEXER RFNH_CONFIG::GetRcvDiplexer(const double diplexer_frequency)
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
/*****************************************************
 * RFNH_CONFIG::GetRcvFilter()
 ******************************************************/
RF_PORT_FILTER RFNH_CONFIG::GetRcvFilter(const RF_FILTER_TYPE filter_type, const double filter_frequency)
{
  // select filter based on frequency
  RF_PORT_FILTER filter;
  if (filter_type == RF_FILTER_BAND_PASS)
    filter = RF_PORT_FILTER_BP_1MHZ;
  else
    {
      const double frequency[] = { 25e6, 50e6, 100e6, 1e15};
      for (filter = RF_PORT_FILTER_LP_25MHZ ; filter <= RF_PORT_FILTER_LP_200MHZ ; ++filter)
	if (filter_frequency <= frequency[filter-RF_PORT_FILTER_LP_25MHZ])
	  break;
    }
  
  // return filter enum value
  return filter;
}
