#pragma once
    
//
// Copyright (C) LTX-Credence 2013
//               ALL RIGHTS RESERVED
//
// Module: PD_PLId.h
// Created: Feb 14, 2020
// Description: PD (PD3x/PD2x wrapper to UTLPatLabel which wraps EV_Plid
//
#include <TS_Plid.h>

//==========================================================================
// PD_PLId()
//
// This class is a PD specific wrapper to UTLPatLabel which
// identifies a particular Pattern Label (EV_PatternLabelData). The
// actual data is accessed via the PatternLabelList member in EV_TestProg. This
// is to support PatternLabel Expressions. 
//==========================================================================

// forward declaration
class PD_PatternLV;
class PD_PLId  : public TS_Plid
{
public:
    //-------------------------------------------------------------------
    // Constructors
    //PD_PLId();
    PD_PLId(const UTLDigitalSlice& slice, const unsigned int code);

    //-------------------------------------------------------------------
    // Get Label string
    UTL::StringS GetLabelName() const;

    //-------------------------------------------------------------------
    // Get the Pid of the pattern containing the label
    //UTLPatternSupport GetPattern() const;

    // Get PatternLV object
    PD_PatternLV *GetPatternLV();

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
}; // class PD_PLId










