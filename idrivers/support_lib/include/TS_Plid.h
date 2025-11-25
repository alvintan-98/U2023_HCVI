//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: TS_Plid.h
// Created: Jan 11, 2011
// Description: XS wrapper to UTLPatLabel which wraps EV_Plid
//

#pragma once

#include <dev/UTLPatternSupport.h>

//==========================================================================
// TS_Plid()
//
// This class is an TS base class wrapper to UTLPatLabel which
// identifies a particular Pattern Label (EV_PatternLabelData). The
// actual data is accessed via the PatternLabelList member in EV_TestProg. This
// is to support PatternLabel Expressions. 
//==========================================================================

class TS_Plid
{
public:
    //-------------------------------------------------------------------
    // Constructors
    TS_Plid();
    TS_Plid(const UTLDigitalSlice& slice, const unsigned int code);
    TS_Plid(const TS_Plid &);
    TS_Plid(const UTLDigitalSlice& slice, const UTLPatLabelSupport &);

    //-------------------------------------------------------------------
    // operator =
    TS_Plid &operator = (const TS_Plid &);

    //-------------------------------------------------------------------
    // Destructor
    virtual ~TS_Plid ();

    //-------------------------------------------------------------------
    // Valid?
    virtual bool Valid() const;

    //-------------------------------------------------------------------
    // Get Label string
    virtual UTL::StringS GetLabelName() const;

    //-------------------------------------------------------------------
    // Get number of destination (instrument) vectors between start of pattern and this label
    virtual int GetVectorOffset() const;

    //-------------------------------------------------------------------
    // Get number of destination (instrument) vectors counts between start of pattern and this 
    // end of this label
    virtual int GetCount() const;

   //-------------------------------------------------------------------
    // Get the UTLPatternSupport object of the pattern containing the label
    virtual UTLPatternSupport GetPattern() const;

    //-------------------------------------------------------------------
    // Get the Pid of the pattern containing the label
    virtual int GetPid() const = 0;

protected:

    //-------------------------------------------------------------------
    // Convert the generic pattern offset to the tester specific pattern offset
    virtual int ConvertGenericOffset(int generic_offset) const = 0;

    UTLPatLabelSupport m_utlpatlabel;
    UTLDigitalSlice m_slice;

}; // class TS_Plid










