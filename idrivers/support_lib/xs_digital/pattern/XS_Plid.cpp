//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: XS_Plid.cpp
// Created: Jan 11, 2011
// Description: XS wrapper to UTLPatLabel.
//

#include <XS_Plid.h>

#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"

//==========================================================================
// XS_Plid()
//==========================================================================

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
XS_Plid::
XS_Plid(const UTLDigitalSlice& slice, const unsigned int code):
    TS_Plid(slice, code)
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
XS_Plid::
XS_Plid():
    TS_Plid()
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
XS_Plid::
XS_Plid(const UTLDigitalSlice& slice, const UTLPatLabelSupport &label):
    TS_Plid(slice, label)
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
XS_Plid::
XS_Plid(const XS_Plid &ot):
    TS_Plid(ot)
{
}


//-------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------
XS_Plid &XS_Plid::
operator = (const XS_Plid &ot)
{
    TS_Plid::operator= (ot);
    return *this;
}


//-------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------
XS_Plid::
~XS_Plid()
{
}


int XS_Plid::
ConvertGenericOffset(int generic_offset) const
{
  int tester_offset = -1;
  int32_t pattern_pid = GetPid();
  XS_PatternLV *xspatlv = XS_PatternLVManager::Instance()->GetPatternPid(pattern_pid);
  if (xspatlv != NULL) {
    int tester_pat_pid = -1;
    int tester_pat_offset = -1;
    int status = xspatlv->ConvertGenericOffset(generic_offset, tester_pat_pid, tester_pat_offset);
    if (status != -1)
      tester_offset = tester_pat_offset;
  }
  return tester_offset;
}



//-------------------------------------------------------------------
// Get the Pid of the pattern containing the label
//-------------------------------------------------------------------
int XS_Plid::
GetPid() const
{
    UTLPatternSupport utlpat =  m_utlpatlabel.GetPattern();
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("FX");
    UTLPatternType pattype = UTLPatternType(XS_CPM_PAT, digital_typeid, m_slice.GetDataRatio());
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(m_slice, pattype);
    XS_PatternLV *patlv = XS_PatternLVManager::Instance()->GetPatternLV(utlpatlv.GetID());
    if (patlv != NULL)
	return patlv->GetPID();
    return -1;
}

