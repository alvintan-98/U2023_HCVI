//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: TS_Plid.cpp
// Created: Jan 11, 2011
// Description: DMD wrapper to UTLPatLabel.
//

#include <TS_Plid.h>

// #include <PatternLV.hxx>          // EVP_GenericPatCpmIndex FIXME causes massive include failures

//==========================================================================
// TS_Plid()
//==========================================================================

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
TS_Plid::
TS_Plid(const UTLDigitalSlice& slice, const unsigned int code): 
    m_utlpatlabel(code),
    m_slice(slice)
      
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
TS_Plid::
TS_Plid(): 
    m_utlpatlabel(),
    m_slice()
      
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
TS_Plid::
TS_Plid(const UTLDigitalSlice& slice, const UTLPatLabelSupport &ot) : 
    m_utlpatlabel(ot),
    m_slice(slice)
{
}

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
TS_Plid::
TS_Plid(const TS_Plid &ot): 
    m_utlpatlabel(ot.m_utlpatlabel),
    m_slice(ot.m_slice)
{
}


//-------------------------------------------------------------------
// operator =
//-------------------------------------------------------------------
TS_Plid &TS_Plid::
operator = (const TS_Plid &ot)
{
    m_utlpatlabel = ot.m_utlpatlabel;
    m_slice = ot.m_slice;
    return *this;
}


//-------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------
TS_Plid::
~TS_Plid()
{
}

//-------------------------------------------------------------------
// Valid
//-------------------------------------------------------------------
bool TS_Plid::
Valid() const
{
    return m_utlpatlabel.Valid();
}

//-------------------------------------------------------------------
// Get Label string
//-------------------------------------------------------------------
UTL::StringS TS_Plid::
GetLabelName() const
{
    return m_utlpatlabel.GetName();
}

//-------------------------------------------------------------------
// Get the UTLPatternSupport object of the pattern containing the label
UTLPatternSupport TS_Plid::
GetPattern() const
{
    return  m_utlpatlabel.GetPattern();
}


//-------------------------------------------------------------------
// Get number of destination (instrument) vectors between start of pattern and start of this label
//-------------------------------------------------------------------
int TS_Plid::
GetVectorOffset() const
{
  int generic_offset = m_utlpatlabel.GetStartVector(m_slice); 
  return ConvertGenericOffset(generic_offset);
}

//-------------------------------------------------------------------
// Get number of destination (instrument) vectors counts between start of pattern and this 
// end of this label
//-------------------------------------------------------------------
int TS_Plid::
GetCount() const
{
    return  m_utlpatlabel.GetEndCount(m_slice)*m_slice.GetDataRatio();
}








