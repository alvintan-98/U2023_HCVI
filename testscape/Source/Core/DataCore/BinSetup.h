/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// Bin setup 
// 
//---------------------------------------------------------------------------

#ifndef BinSetup_H
#define BinSetup_H

#include "CoreEntry.h"

class DATACORE_API StiBinSetup : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    UINT GetActiveBins (void) const {return m_activeBins;}
    void SetActiveBins (UINT in);
    const CString& GetBinName (UINT bin) const;
    void SetBinName (UINT bin, const char*    in);
    void SetBinName (UINT bin, const CString& in);
    int  GetHardBin (UINT bin) const;
    void SetHardBin (UINT bin, int in);
    BOOL IsBinGood  (UINT bin) const;
    void SetBinGood (UINT bin, BOOL in);

    int FindBin (const char* name) const;

    StiBinSetup ();
    StiBinSetup (const StiBinSetup&);
    StiBinSetup& operator = (const StiBinSetup&);
    virtual ~StiBinSetup ();

	// Serialization support items
//	DECLARE_SERIAL(StiBinSetup)
	void Serialize(CArchive& ar);
    UINT CreateDutRecordKey (void);

    private:
    UINT    m_activeBins;
    CString m_binNames[MAXSOFTBINS];
    int     m_hardBins[MAXSOFTBINS];
    BOOL    m_goodBin [MAXSOFTBINS];
    CString m_badBinName;
};
 
#endif
