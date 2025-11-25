//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: MP_Plid.cpp
// Created: Jan 11, 2011
// Description: MP wrapper to UTLPatLabel.
//

#include "MP_Plid.h"

#include "MP_PatternLV.h"         // MP_PatternLV
#include "EV_Attr.hxx"            // EV_PatternType

#if !defined(STAND_ALONE)
//==========================================================================
// MP_Plid()
//==========================================================================

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
MP_Plid::
MP_Plid(const unsigned int code, UTLDigitalSlice slice) : m_utlpatlabel(code), m_slice(slice)
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
MP_Plid::
MP_Plid() : m_utlpatlabel(), m_slice()
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
MP_Plid::
MP_Plid(const UTLPatLabelSupport &ot, UTLDigitalSlice slice) : m_utlpatlabel(ot), m_slice(slice)
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
MP_Plid::
MP_Plid(const MP_Plid &ot) : m_utlpatlabel(ot.m_utlpatlabel), m_slice(ot.m_slice)
{
}

//-------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------
MP_Plid &MP_Plid::
operator = (const unsigned int code)
{
    m_utlpatlabel.SetID(code);
    return *this;
}

//-------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------
MP_Plid &MP_Plid::
operator = (const MP_Plid &ot)
{
    m_utlpatlabel = ot.m_utlpatlabel;
    m_slice = ot.m_slice;
    return *this;
}

//-------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------
MP_Plid &MP_Plid::
operator = (const UTLPatLabelSupport &ot)
{
    m_utlpatlabel = ot;
    return *this;
}

//-------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------
MP_Plid::
~MP_Plid()
{
}



int MP_Plid::
ConvertGenericOffset(int generic_offset) const
{
  int tester_offset = -1;
  int32_t pattern_pid = GetParallelPID();
  MP_PatternLV *patlv = MP_PatternLVManager::Instance()->GetParallelPatternPid(pattern_pid);
  if (patlv != NULL) {
    int tester_pat_pid = -1;
    int tester_pat_offset = -1;
    int tester_pat_offset_end  = -1;
    int status = patlv->GetGenericDestOffset(generic_offset, tester_pat_offset, tester_pat_offset_end);
    if (status != -1) 
      tester_offset = (tester_pat_offset * m_slice.GetDataRatio());
  }
  return tester_offset;
}


//-------------------------------------------------------------------
// Get number of destination (instrument) vectors between start of pattern and start of this label
//-------------------------------------------------------------------
int MP_Plid::
GetVectorOffset() const
{
  int generic_offset = m_utlpatlabel.GetStartVector(m_slice); 
  return ConvertGenericOffset(generic_offset);
}


//-------------------------------------------------------------------
// Get the Pid of the pattern containing the label
//-------------------------------------------------------------------
int MP_Plid::
GetParallelPID() const
{
    UTLPatternSupport utlpat =  m_utlpatlabel.GetPattern();
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    int segid = 0; // MSDI always uses 0
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType pattype = UTLPatternType(MP_PAT, digital_typeid, m_slice.GetDataRatio());
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(m_slice, pattype);
    MP_PatternLV *patlv = MP_PatternLVManager::Instance()->GetPatternLV(utlpatlv.GetID());
    if (patlv != NULL)
        return patlv->GetParallelPID();
    return -1;
}

#endif








