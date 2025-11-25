#pragma once
    
//
// Copyright (C) LTX-Credence 2013
//               ALL RIGHTS RESERVED
//
// Module: GX_PLId.h
// Created: Jan 10, 2013
// Description: GX (Stinger) wrapper to UTLPatLabel which wraps EV_Plid
//
#include <TS_Plid.h>

//==========================================================================
// GX_PLId()
//
// This class is a GX specific wrapper to UTLPatLabel which
// identifies a particular Pattern Label (EV_PatternLabelData). The
// actual data is accessed via the PatternLabelList member in EV_TestProg. This
// is to support PatternLabel Expressions. 
//==========================================================================

// forward declaration
class GX_PatternLV;
class GX_PLId  : public TS_Plid
{
public:
    //-------------------------------------------------------------------
    // Constructors
    //GX_PLId();
    GX_PLId(const UTLDigitalSlice& slice, const unsigned int code);
    //GX_PLId(const GX_PLId &);
    //GX_PLId(const UTLDigitalSlice& slice, const UTLPatLabelSupport &);

    //-------------------------------------------------------------------
    // operator =
    //GX_PLId &operator = (const unsigned int code);
    //GX_PLId &operator = (const GX_PLId &);
    //GX_PLId &operator = (const UTLPatLabelSupport &);

    //-------------------------------------------------------------------
    // Valid?
    //bool Valid() const;

    //-------------------------------------------------------------------
    // Get Label string
    UTL::StringS GetLabelName() const;

    //-------------------------------------------------------------------
    // Get number of destination (instrument) vectors between start of pattern and start of this label
    int GetVectorOffset() const;

    //-------------------------------------------------------------------
    // Get the Pid of the pattern containing the label
    //UTLPatternSupport GetPattern() const;

    // Get PatternLV object
    GX_PatternLV *GetPatternLV();

    //-------------------------------------------------------------------
    // Get the PID of the pattern containing the label
    //int GetParallelPID() const;

    //-------------------------------------------------------------------
    // Get the PID of the pattern containing the label
    virtual int GetPid() const;

private:

    //-------------------------------------------------------------------
    // Convert the generic pattern offset to the tester specific pattern offset
    virtual int ConvertGenericOffset(int generic_offset) const;
}; // class GX_PLId



