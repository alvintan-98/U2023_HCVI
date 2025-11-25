#ifndef XS_PLID_H
#define XS_PLID_H
    
//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: XS_Plid.h
// Created: Jan 11, 2011
// Description: XS wrapper to UTLPatLabel which wraps EV_Plid
//

#include <TS_Plid.h>

//==========================================================================
// XS_Plid()
//
// This class is an XS specific wrapper to UTLPatLabel which
// identifies a particular Pattern Label (EV_PatternLabelData). The
// actual data is accessed via the PatternLabelList member in EV_TestProg. This
// is to support PatternLabel Expressions. 
//==========================================================================

class XS_Plid : public TS_Plid
{
public:
    //-------------------------------------------------------------------
    // Constructors
    XS_Plid();
    XS_Plid(const UTLDigitalSlice& slice, const unsigned int code);
    XS_Plid(const XS_Plid &);
    XS_Plid(const UTLDigitalSlice& slice, const UTLPatLabelSupport &);

    //-------------------------------------------------------------------
    // operator =
    XS_Plid &operator = (const XS_Plid &);

    //-------------------------------------------------------------------
    // Destructor
    ~XS_Plid ();

    //-------------------------------------------------------------------
    // Get the Pid of the pattern containing the label
    virtual int GetPid() const;

private:

    //-------------------------------------------------------------------
    // Convert the generic pattern offset to the tester specific pattern offset
    virtual int ConvertGenericOffset(int generic_offset) const;

}; // class XS_Plid



#endif // XS_PLID_H




