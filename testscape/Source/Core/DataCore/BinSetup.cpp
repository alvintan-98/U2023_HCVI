/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Bin Setup 
// 
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "DataCore.h"
#include "GDataCore.h"
#include "TraceMessage.h"
#include "BinSetup.h"

#define BINSETUP_OBJECT_VERSION 2
// Revision history.
// 1 = original.
// 2 = added flag for good/bad bin (semi backward compatible).

static UINT CreateStringKey (const char* string)
{
    UINT stringKey = 0;
    while (*string)
        stringKey += *string++;
    return stringKey;
}

const CString& StiBinSetup::GetBinName (UINT bin) const
{
    if (bin < MAXSOFTBINS)
        return m_binNames[bin];
    return m_badBinName;
}

void StiBinSetup::SetActiveBins (UINT in)
{
    if (in > MAXSOFTBINS)
        in = MAXSOFTBINS;
    m_activeBins = in;
}

void StiBinSetup::SetBinName (UINT bin, const char*    in) 
{
    if (bin < MAXSOFTBINS)
        m_binNames[bin] = in;
}

void StiBinSetup::SetBinName (UINT bin, const CString& in) 
{
    if (bin < MAXSOFTBINS)
        m_binNames[bin] = in;
}

int  StiBinSetup::GetHardBin (UINT bin) const 
{
    if (bin < MAXSOFTBINS)
        return m_hardBins[bin];
    return -1;
}

void StiBinSetup::SetHardBin (UINT bin, int in) 
{
    if (bin < MAXSOFTBINS)
        m_hardBins[bin] = in;
}

BOOL StiBinSetup::IsBinGood  (UINT bin) const 
{
    if (bin < MAXSOFTBINS)
        return m_goodBin[bin];
    return FALSE;
}

void StiBinSetup::SetBinGood (UINT bin, BOOL in) 
{
    if (bin < MAXSOFTBINS)
        m_goodBin[bin] = in;
}

StiBinSetup::StiBinSetup ()
{
    SetActiveBins(2);
    for (int i = 0 ; i < MAXSOFTBINS ; i++)
    {
        SetHardBin (i, i + 1);
        SetBinGood (i , FALSE);
    }
    SetBinGood (0, TRUE);
}

StiBinSetup::StiBinSetup (const StiBinSetup& source)
{
    *this = source;
}

StiBinSetup& StiBinSetup::operator = (const StiBinSetup& source)
{
    SetActiveBins (source.GetActiveBins());
    for (int i = 0 ; i < MAXSOFTBINS ; i++)
    {
        SetHardBin (i, source.GetHardBin(i));
        SetBinName (i, source.GetBinName(i));
        SetBinGood (i, source.IsBinGood (i));
    }
    return *this;
}

StiBinSetup::~StiBinSetup ()
{
}

//IMPLEMENT_SERIAL (StiBinSetup, CObject, 0x0001)
void StiBinSetup::Serialize(CArchive& ar)
{
	CObject::Serialize(ar);
    short tempHardBin;
    short tempGoodBin;

	if (ar.IsStoring())
	{	// Store
        ar << DATACORE_VERSION + BINSETUP_OBJECT_VERSION;
        ar << GetActiveBins();
        for (int i = 0 ; i < MAXSOFTBINS ; i++)
        {
            tempHardBin = GetHardBin(i);    // packing 2 numbers together.
            tempGoodBin = IsBinGood(i);
            ar << tempHardBin;
            ar << tempGoodBin;
//            ar << GetHardBin(i);
            ar << GetBinName(i);
        }
	}
	else
	{	// loading
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > DATACORE_VERSION || (version & 0x0000FFFF) > BINSETUP_OBJECT_VERSION)
            StiGDataCore::MakeFileError ("Bin Setup", DATACORE_VERSION + BINSETUP_OBJECT_VERSION, version); 
        ar >> m_activeBins;
        for (int i = 0 ; i < MAXSOFTBINS ; i++)
        {
            ar >> tempHardBin;              // Packing 2 numbers together.
            ar >> tempGoodBin;
            SetHardBin(i, (int)  tempHardBin);
            SetBinGood(i, (BOOL) tempGoodBin);
//            ar >> m_hardBins[i];
            ar >> m_binNames[i];
        }
        if ((version & 0x0000FFFF) == 1)
            SetBinGood(0, TRUE);
	}
}

int StiBinSetup::FindBin(const char* name) const
{
    int foundCount = 0;
    for (UINT i = 0 ; i < GetActiveBins() ; i++)
        if (GetBinName(i) == name)
            foundCount++;
    if (foundCount == 1)
        for (UINT i = 0 ; i < GetActiveBins() ; i++)
            if (GetBinName(i) == name)
                return i;
    return -1;
}

UINT StiBinSetup::CreateDutRecordKey()
{
    UINT dutRecordKey = 0;
    dutRecordKey += m_activeBins;
    for (int i = 0 ; i < MAXSOFTBINS ; i++)
    {
        dutRecordKey += CreateStringKey (m_binNames[i]);
        dutRecordKey += m_hardBins[i];
        dutRecordKey += m_goodBin [i];
    }
    return dutRecordKey;
}



