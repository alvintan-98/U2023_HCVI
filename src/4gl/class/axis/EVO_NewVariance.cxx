//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVO_NewVariance.cxx
// Created: May 04, 1995
// Description:
//

#include <EVO_ParameterVariance.hxx>
#include <EVO_SpecVariance.hxx>
#include <EVO_ExprVariance.hxx>
#include <EVO_RelativeVariance.hxx>
#include "Axis.hxx"

EVO_Variance* EVO_Variance::
NewVariance(VarianceType type, const char* tag, BaseSymbol* parent,
	    const ev_ShmDebugInfo &debugInfo)
{
    switch(type)
    {
      case PARAMETER:
        return new(debugInfo) EVO_ParameterVariance(tag,parent);
      case SPEC:
        return new(debugInfo) EVO_SpecVariance(tag,parent);
      case EXPRESSION:
        return new(debugInfo) EVO_ExprVariance(tag,parent);
      case RELATIVE:
        return new(debugInfo) EVO_RelativeVariance(tag,parent);
//       case ABSOLUTE:
//         return NULL;
    }
    return NULL;
}


EVO_Variance* EVO_Variance::
NewVariance(const EVO_Variance* other, BaseSymbol* parent,
	    const ev_ShmDebugInfo &debugInfo)
{
    char tag[256];
    static_cast<EVO_Axis *>(parent)->BuildTag(tag);

    switch(other->Type)
    {
      case PARAMETER:
        return new(debugInfo) EVO_ParameterVariance(*(EVO_ParameterVariance*)other, parent, tag);
      //case SPEC:
      //  return new(debugInfo) EVO_SpecVariance(*(EVO_SpecVariance*)other, parent);
      case EXPRESSION:
        return new(debugInfo) EVO_ExprVariance(*(EVO_ExprVariance*)other, parent, tag);
      //case RELATIVE:
      //  return new(debugInfo) EVO_RelativeVariance(*(EVO_RelativeVariance*)other, parent);
//       case ABSOLUTE:
//         return NULL;
    }
    return NULL;
}



