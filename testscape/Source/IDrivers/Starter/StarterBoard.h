//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Starter board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef StarterBoard_H
#define StarterBoard_H

#include "TestHeadBoard.h"

#define STARTER_HS_KEY 0x0F0F0F0F

#ifdef __cplusplus // Required for compatibility with CVI

struct StarterHardwareStatus
{
    int m_key;
    // Hardware Status data goes here.
};

class INVENTORY_API StiStarterShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
    StiStarterShadow ();
    StiStarterShadow (const StiStarterShadow&);
    StiStarterShadow& operator = (const StiStarterShadow&);
    virtual ~StiStarterShadow ();
    // Hardware status structure accessors go here.
    
    void SetupHardwareStatus (char* ptr, BOOL initialize);
    BOOL HardwareStatusValid (void);
    StarterHardwareStatus* GetHs (void);
private:
    StarterHardwareStatus* m_hs;        // Shared memory.
    StarterHardwareStatus m_altHs;
};

class INVENTORY_API StiStarterCalibration : public CObject
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    double GetForceGain (void) const    {return m_forceGain;}
    void SetForceGain   (double value)  {m_forceGain = value;}
    double GetForceOffset (void) const  {return m_forceOffset;}
    void SetForceOffset (double value)  {m_forceOffset = value;}

    StiStarterCalibration ();
    StiStarterCalibration (const StiStarterCalibration&);
    StiStarterCalibration& operator = (const StiStarterCalibration&);
    virtual ~StiStarterCalibration ();

	// Serialization support items
	void Serialize(CArchive& ar);
	void SerializeTextOut(CStdioFile& outFile);
	int SerializeTextIn(CStdioFile& inFile);
private:
    double m_forceGain;
    double m_forceOffset;
};

class INVENTORY_API StiStarterBoard : public StiTestHeadBoard
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    const StiStarterShadow& GetShadow (void) const {return m_shadow;}
    StiStarterBoard ();
    StiStarterBoard (const StiStarterBoard&);
    StiStarterBoard& operator = (const StiStarterBoard&);
    virtual ~StiStarterBoard ();

    void ResetRegisterShadow    (void);  
    BOOL IsRegisterIllegal      (UINT address);
    BOOL IsRegisterNoShadow     (UINT address);
    BOOL IsRegisterMustShadow   (UINT address);

	// Serialization support items
	void Serialize      (CArchive& ar);
    void SerializeCal   (CArchive& ar);     // Calibration factors.
    void SerializeCalTextOut(CStdioFile& outFile);
    int  SerializeCalTextIn (CStdioFile& inFile);
    void CopyCalFactors (StiTestHeadBoard* testHeadBoard);
    StiStarterCalibration* GetCalibration (void) {return &m_calibration;}
    StarterHardwareStatus* GetHs (void) {return m_shadow.GetHs();}
    void SetHardwareStatusAddress (char* in, BOOL initialize);
    BOOL HardwareStatusValid (void) {return m_shadow.HardwareStatusValid();}
private:
    StiStarterShadow m_shadow;
    StiStarterCalibration m_calibration;
};

#endif // __cplusplus

#endif
