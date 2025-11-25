#pragma once
    
//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: XS_Plid.h
// Created: Jan 11, 2011
// Description: XS wrapper to UTLPatLabel which wraps EV_Plid
//

#include <dev/UTLPatternSupport.h>

//==========================================================================
// MP_Plid()
//
// This class is an MP specific wrapper to UTLPatLabel which
// identifies a particular Pattern Label (EV_PatternLabelData). The
// actual data is accessed via the PatternLabelList member in EV_TestProg. This
// is to support PatternLabel Expressions. 
//==========================================================================

#if !defined(STAND_ALONE)
class MP_Plid
{
public:
    //-------------------------------------------------------------------
    // Constructors
    MP_Plid();
    MP_Plid(const unsigned int code, UTLDigitalSlice slice);
    MP_Plid(const MP_Plid &);
    MP_Plid(const UTLPatLabelSupport &, UTLDigitalSlice slice);

    //-------------------------------------------------------------------
    // operator =
    MP_Plid &operator = (const unsigned int code);
    MP_Plid &operator = (const MP_Plid &);
    MP_Plid &operator = (const UTLPatLabelSupport &);

    //-------------------------------------------------------------------
    // Destructor
    ~MP_Plid ();


    //-------------------------------------------------------------------
    // Get number of destination (instrument) vectors between start of pattern and start of this label
    int GetVectorOffset() const;

    //-------------------------------------------------------------------
    // Get the Pid of the pattern containing the label
    UTLPatternSupport GetPattern() const;


    //-------------------------------------------------------------------
    // Get the PID of the pattern containing the label
    int GetParallelPID() const;

private:

    //-------------------------------------------------------------------
    // Convert the generic pattern offset to the tester specific pattern offset
    int ConvertGenericOffset(int generic_offset) const;

    UTLPatLabelSupport m_utlpatlabel;
    UTLDigitalSlice m_slice;

}; // class MP_Plid
#endif



