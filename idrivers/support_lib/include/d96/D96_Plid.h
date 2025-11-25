//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: D96_Plid.h
// Created: Apr 13, 2011
// Description: D96 wrapper to UTLPatLabelSupport which wraps EV_Plid
//
#pragma once
#include <TS_Plid.h>


//==========================================================================
// D96_Plid()
//
// This class is an D96 specific wrapper to UTLPatLabel which
// identifies a particular Pattern Label (EV_PatternLabelData). The
// actual data is accessed via the PatternLabelList member in EV_TestProg. This
// is to support PatternLabel Expressions. 
//==========================================================================

class D96_Plid : public TS_Plid
{
public:
    //-------------------------------------------------------------------
    // Constructors
    D96_Plid();
    D96_Plid(const UTLDigitalSlice& slice, const unsigned int code);
    D96_Plid(const D96_Plid &);
    D96_Plid(const UTLDigitalSlice& slice, const UTLPatLabelSupport &);

    //-------------------------------------------------------------------
    // operator =
    D96_Plid &operator = (const D96_Plid &);

    //-------------------------------------------------------------------
    // Destructor
    virtual ~D96_Plid ();


    //-------------------------------------------------------------------
    // Get number of destination (instrument) vectors between start of pattern and start of this label
    int GetStartVector() const;

    // Get number of destination (instrument) vectors between start of pattern and end of this label
    int GetEndVector() const;

    //-------------------------------------------------------------------
    // Get the PID of the pattern containing the label
    virtual int GetPid() const;

private:

    //-------------------------------------------------------------------
    // Convert the generic pattern offset to the tester specific pattern offset
    virtual int ConvertGenericOffset(int generic_offset) const;


}; // class D96_Plid





