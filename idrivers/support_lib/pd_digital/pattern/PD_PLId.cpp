//
// Copyright (C) LTX-Credence 2011
//               ALL RIGHTS RESERVED
//
// Module: PD_PLId.cpp
// Created: Feb 14, 2020
// Description: PD wrapper to UTLPatLabel.
//

#include <PD_PLId.h>

#include <PD_PatternLV.h>
#include <EV_Attr.hxx>            // EV_PatternType
// #include <PatternLV.hxx>          // EVP_GenericPatCpmIndex FIXME causes massive include failures

//==========================================================================
// PD_PLId()
//==========================================================================

//-------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------
PD_PLId::PD_PLId(const UTLDigitalSlice& slice, const unsigned int code) : TS_Plid(slice, code)
{
}

//-------------------------------------------------------------------
// Get Label string
//-------------------------------------------------------------------
UTL::StringS PD_PLId::GetLabelName() const
{
    return m_utlpatlabel.GetName();
}


int PD_PLId::ConvertGenericOffset(int generic_offset) const
{
    int tester_offset = -1;
    int32_t pattern_pid = GetPid();
    PD_PatternLV *patlv = PD_PatternLVManager::Instance()->GetParallelPatternPid(pattern_pid);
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
// Get the Pid of the pattern containing the label
//-------------------------------------------------------------------
int PD_PLId::GetPid() const
{
    UTLPatternSupport utlpat =  m_utlpatlabel.GetPattern();
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("PD");
    UTLPatternType pattype = UTLPatternType(PD_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(m_slice, pattype);
    PD_PatternLV *patlv = PD_PatternLVManager::Instance()->GetPatternLV(utlpatlv);
    if (patlv != NULL)
	return patlv->GetParallelPID();
    return -1;
}

//-------------------------------------------------------------------
// Get the PD_PatternLV pointer that pattern containing the label
//-------------------------------------------------------------------
PD_PatternLV *PD_PLId::GetPatternLV()
{
    UTLPatternSupport utlpat =  m_utlpatlabel.GetPattern();
    EVP_ExecutionMode execmode = EVP_ExecuteNormal;
    int segid = 0; // MSDI always uses 0
    UTLDigitalSlice digSlice(0, 1);
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("PD");
    UTLPatternType pattype = UTLPatternType(PD_PAT, digital_typeid, 1);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, pattype);
    return PD_PatternLVManager::Instance()->GetPatternLV(utlpatlv);
}
