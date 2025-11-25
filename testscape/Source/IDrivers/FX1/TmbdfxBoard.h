//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Tmbdfx board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef TmbdfxBoard_H
#define TmbdfxBoard_H

#include "TestHeadBoard.h"

#define TMBDFX_HS_KEY 0x1F1F1F1F


typedef enum
{
    TMBD_RIDER_FAC = 0,
    TMBD_RIDER_REFCLK,
    TMBD_RIDER_TMU
}   TMBD_RIDER;

#ifdef __cplusplus // Required for compatibility with CVI

struct TmbdfxHardwareStatus
{
    int m_key;
    // Hardware Status data goes here.
};

class INVENTORY_API StiTmbdfxShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiTmbdfxShadow ();
    StiTmbdfxShadow (const StiTmbdfxShadow&);
    StiTmbdfxShadow& operator = (const StiTmbdfxShadow&);
    virtual ~StiTmbdfxShadow ();
    // Hardware status structure accessors go here.
    
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
private:
    TmbdfxHardwareStatus* m_hs;        // Shared memory.
    TmbdfxHardwareStatus m_altHs;
};

class INVENTORY_API StiTmbdfxBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    BOOL IsFacPresent  (void) const {return m_riderPresent[TMBD_RIDER_FAC];}
    void SetFacPresent (BOOL in) {m_riderPresent[TMBD_RIDER_FAC] = in;}
    UINT GetFacFPGARev (void) const {return m_riderFPGARev[TMBD_RIDER_FAC];}
    void SetFacFPGARev (UINT in) {m_riderFPGARev[TMBD_RIDER_FAC] = in;}
          StiFlashHeader& ModFacEEProm (void)       {return m_riderEEProm[TMBD_RIDER_FAC];}
    const StiFlashHeader& GetFacEEProm (void) const {return m_riderEEProm[TMBD_RIDER_FAC];}
    void SetFacEEProm (const StiFlashHeader& in) {m_riderEEProm[TMBD_RIDER_FAC] = in;}

    BOOL IsRefClkPresent  (void) const {return m_riderPresent[TMBD_RIDER_REFCLK];}
    void SetRefClkPresent (BOOL in) {m_riderPresent[TMBD_RIDER_REFCLK] = in;}
    UINT GetRefClkFPGARev (void) const {return m_riderFPGARev[TMBD_RIDER_REFCLK];}
    void SetRefClkFPGARev (UINT in) {m_riderFPGARev[TMBD_RIDER_REFCLK] = in;}
          StiFlashHeader& ModRefClkEEProm (void)       {return m_riderEEProm[TMBD_RIDER_REFCLK];}
    const StiFlashHeader& GetRefClkEEProm (void) const {return m_riderEEProm[TMBD_RIDER_REFCLK];}
    void SetRefClkEEProm (const StiFlashHeader& in) {m_riderEEProm[TMBD_RIDER_REFCLK] = in;}

    BOOL IsTmuPresent  (void) const {return m_riderPresent[TMBD_RIDER_TMU];}
    void SetTmuPresent (BOOL in) {m_riderPresent[TMBD_RIDER_TMU] = in;}
    UINT GetTmuFPGARev (void) const {return m_riderFPGARev[TMBD_RIDER_TMU];}
    void SetTmuFPGARev (UINT in) {m_riderFPGARev[TMBD_RIDER_TMU] = in;}
          StiFlashHeader& ModTmuEEProm (void)       {return m_riderEEProm[TMBD_RIDER_TMU];}
    const StiFlashHeader& GetTmuEEProm (void) const {return m_riderEEProm[TMBD_RIDER_TMU];}
    void SetTmuEEProm (const StiFlashHeader& in) {m_riderEEProm[TMBD_RIDER_TMU] = in;}

    BOOL IsRiderPresent  (TMBD_RIDER rider) const {return m_riderPresent[rider];}
    void SetRiderPresent (TMBD_RIDER rider, BOOL in) {m_riderPresent[rider] = in;}
    UINT GetRiderFPGARev (TMBD_RIDER rider) const {return m_riderFPGARev[rider];}
    void SetRiderFPGARev (TMBD_RIDER rider, UINT in) {m_riderFPGARev[rider] = in;}
          StiFlashHeader& ModRiderEEProm (TMBD_RIDER rider)       {return m_riderEEProm[rider];}
    const StiFlashHeader& GetRiderEEProm (TMBD_RIDER rider) const {return m_riderEEProm[rider];}
    void SetRiderEEProm (TMBD_RIDER rider, const StiFlashHeader& in) {m_riderEEProm[rider] = in;}

    const StiTmbdfxShadow& GetShadow (void) const {return m_shadow;}
    StiTmbdfxBoard ();
    StiTmbdfxBoard (const StiTmbdfxBoard&);
    StiTmbdfxBoard& operator = (const StiTmbdfxBoard&);
    virtual ~StiTmbdfxBoard ();

    void ResetRegisterShadow    (void);  
    BOOL IsRegisterIllegal      (UINT address);
    BOOL IsRegisterNoShadow     (UINT address);
    BOOL IsRegisterMustShadow   (UINT address);

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}

	BOOL IsHugeBoxEnabled() {return m_enabled;}
	void SetHugeBoxEnabled (BOOL in) {m_enabled = in;}

private:
    StiTmbdfxShadow m_shadow;
    BOOL m_riderPresent[3];
    UINT m_riderFPGARev[3];
    StiFlashHeader m_riderEEProm[3];
	BOOL m_enabled;
};

#endif // __cplusplus

#endif
