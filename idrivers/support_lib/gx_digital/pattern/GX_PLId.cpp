//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: GX_PLId.cpp
// Created: Mar 21, 2013
// Description: GX wrapper to UTLPatLabel.
//

#include <GX_PLId.h>

#include <GX_PatternLV.h>
#include <EV_Attr.hxx>            // EV_PatternType
// #include <PatternLV.hxx>          // EVP_GenericPatCpmIndex FIXME causes massive include failures

//==========================================================================
// GX_PLId()
//==========================================================================

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
GX_PLId::GX_PLId(const UTLDigitalSlice& slice, const unsigned int code) : TS_Plid(slice, code)
{
}

//-------------------------------------------------------------------
// Get Label string
//-------------------------------------------------------------------
UTL::StringS GX_PLId::GetLabelName() const
{
    return m_utlpatlabel.GetName();
}


int GX_PLId::ConvertGenericOffset(int generic_offset) const
{
    int tester_offset = -1;
    int32_t pattern_pid = GetPid();
    GX_PatternLV *patlv = GX_PatternLVManager::Instance()->GetParallelPatternPid(pattern_pid);
    if ( patlv != NULL ) {
        int tester_pat_offset = -1;
        int tester_pat_offset_end  = -1;
        int status = patlv->GetGenericDestOffset(generic_offset, tester_pat_offset, tester_pat_offset_end);
        if ( status != -1 )
            tester_offset = tester_pat_offset;
    }
    return tester_offset;
}

//-------------------------------------------------------------------
// Get number of destination (instrument) vectors between start of pattern and start of this label
//-------------------------------------------------------------------
int GX_PLId::GetVectorOffset() const
{
    return m_utlpatlabel.GetStartVector(m_slice);
}
//-------------------------------------------------------------------
// Get the Pid of the pattern containing the label
//-------------------------------------------------------------------
int GX_PLId::GetPid() const
{
    UTLPatternSupport utlpat =  m_utlpatlabel.GetPattern();
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLPatternType pattype = UTLPatternType(GX_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(m_slice, pattype);
    GX_PatternLV *patlv = GX_PatternLVManager::Instance()->GetPatternLV(utlpatlv);
    if (patlv != NULL)
	return patlv->GetParallelPID();
    return -1;
}

//-------------------------------------------------------------------
// Get the GX_PatternLV pointer that pattern containing the label
//-------------------------------------------------------------------
GX_PatternLV *GX_PLId::GetPatternLV()
{
    UTLPatternSupport utlpat =  m_utlpatlabel.GetPattern();
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    int segid = 0; // MSDI always uses 0
    UTLDigitalSlice digSlice(0, 1);
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("GX");
    UTLPatternType pattype = UTLPatternType(GX_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, pattype);
    return GX_PatternLVManager::Instance()->GetPatternLV(utlpatlv);
}
