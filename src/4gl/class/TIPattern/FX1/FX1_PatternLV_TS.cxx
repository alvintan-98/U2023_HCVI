//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: x.cxx
// Created: Oct 25, 2004
// Description:
//

#include <PatternLV.hxx>

#ifndef TIPATTERN_HXX
#endif

extern const int VX6_RPT_DPMPIPELINE = 64;
extern const int VX6_RPT_MATCHPIPELINE = 145;
extern int const EV_MIN_KAP_VECTORS = 1;
extern int const EV_MAX_KAP_VECTORS = 256;
static const int EV_MIN_KAP_COUNTS = 16;

/****************************************************************************/
/*                                                                        	*/ 
/****************************************************************************/
EVP_TesterType PatternLV::
GetTesterTypeBuild()
{
  return EVP_FX1;
}


/****************************************************************************/

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
