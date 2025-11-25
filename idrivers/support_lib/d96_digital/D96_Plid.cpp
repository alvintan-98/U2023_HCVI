//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: D96_Plid.cpp
// Created: Jan 11, 2011
// Description: D96 wrapper to UTLPatLabel.
//

#include <D96_Plid.h>

#include <DMD_PatternLV.h>         // DMD_PatternLV

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
D96_Plid::
D96_Plid(const UTLDigitalSlice& slice, const unsigned int code):
    TS_Plid(slice, code)
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
D96_Plid::
D96_Plid():
    TS_Plid()
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
D96_Plid::
D96_Plid(const UTLDigitalSlice& slice, const UTLPatLabelSupport &label):
    TS_Plid(slice, label)
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
D96_Plid::
D96_Plid(const D96_Plid &ot):
    TS_Plid(ot)
{
}


//-------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------
D96_Plid &D96_Plid::
operator = (const D96_Plid &ot)
{
    TS_Plid::operator=(ot);
    return *this;
}


//-------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------
D96_Plid::
~D96_Plid()
{
}



int D96_Plid::
ConvertGenericOffset(int generic_offset) const
{
  int tester_offset = -1;
  int32_t pattern_pid = GetPid();
  DMD_PatternLV *patlv = DMD_PatternLVManager::Instance()->GetPatternLV(pattern_pid);
  if (patlv != NULL) {
    int tester_pat_pid = -1;
    int tester_pat_offset = -1;
    int tester_pat_offset_end  = -1;
    int status = patlv->GetGenericDestOffset(generic_offset, tester_pat_offset, tester_pat_offset_end);
    if (status != -1)
      tester_offset = tester_pat_offset;
  }
  return tester_offset;
}


//-------------------------------------------------------------------
// Get number of dest pattern vectors between start of pattern and start of this label
//-------------------------------------------------------------------
int D96_Plid::
GetStartVector() const
{
    int src_start_offset = m_utlpatlabel.GetStartVector(m_slice);
    return ConvertGenericOffset(src_start_offset);
}

//-------------------------------------------------------------------
// Get number of dest pattern vectors between start of pattern and end of this label
//-------------------------------------------------------------------
int D96_Plid::
GetEndVector() const
{
    int src_end_offset = m_utlpatlabel.GetEndVector(m_slice);
    return ConvertGenericOffset(src_end_offset);
}


//-------------------------------------------------------------------
// Get the Pid of the pattern containing the label
//-------------------------------------------------------------------
int D96_Plid::
GetPid() const
{
    UTLPatternSupport utlpat =  m_utlpatlabel.GetPattern();
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("D96");
    UTLPatternType pattype = UTLPatternType(D96_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(m_slice, pattype);
    DMD_PatternLV *patlv = DMD_PatternLVManager::Instance()->GetPatternLV(utlpatlv.GetID());
    if (patlv != NULL)
	return patlv->GetPID();
    return -1;
}































