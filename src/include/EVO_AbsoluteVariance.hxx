//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_AbsoluteVariance.hxx
// Created: Sep 18, 1995
// Description:
//

#ifndef EVO_ABSOLUTEVARIANCE_HXX
#define EVO_ABSOLUTEVARIANCE_HXX

#include <EVO_Variance.hxx>

class EVO_AbsoluteVariance
  : public EVO_Variance
{
  public:
	  EVO_AbsoluteVariance(const char* tag, BaseSymbol *parent)
		  : EVO_Variance( EVO_Variance::ABSOLUTE, tag, parent) {}
  private:
};

// Local Variables:
// mode: c++
// End:
#endif
