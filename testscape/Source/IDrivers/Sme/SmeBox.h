//
// Copyright (c) 2002 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Box Support information.
// This module is used to manage SME Box configuration, calibration, and 
// status information.
// 
// Box classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef SMEBOX_H
#define SMEBOX_H

#include "Box.h"
#include "../../IDrivers/Sme/GSme.h"

#define SME_HS_KEY 0x0C0FFEE0

#ifdef __cplusplus // Required for compatibility with CVI

struct SmeHardwareStatus
{
    int m_key;
    // Hardware Status data goes here.
	double			frequency;
	float			level;
	BOOL			gateOn;
	BOOL			modulationOn;
	SME_REFERENCE	reference;
	SME_ATTEN_MODE	attenuationMode;
	UINT			address;
};

class INVENTORY_API StiSmeShadow : public CObject
{
    public:										
    //-------------------- 'get' or 'set' functions--------------
	StiSmeShadow ();
	StiSmeShadow	(const StiSmeShadow&);
	StiSmeShadow& operator = (const StiSmeShadow&);
    virtual	~StiSmeShadow ();
    
	// "SET" shadow functions
    void SetFreq		(double freq);
    void SetLevel		(float level);
    void SetGateState	(BOOL gateOn);
    void SetModState	(BOOL modOn);
	void SetReference   (SME_REFERENCE reference);
	void SetGpibAddress	(UINT address);

private:
    SmeHardwareStatus *m_hs;        // Shared memory.
    SmeHardwareStatus  m_altHs;
};


class INVENTORY_API StiSmeBox : public StiBox
{
public:
	StiSmeBox();
	StiSmeBox(const StiSmeBox&);
	StiSmeBox& operator = (const StiSmeBox&);
	virtual ~StiSmeBox();

// store frequency setting in shadow memory
	void ShadowFreq(double freq) {m_shadow.SetFreq(freq);};
// store level setting in shadow memory
	void ShadowLevel (float level) {m_shadow.SetLevel (level);};
// store gate state in shadow memory
	void ShadowGateState (BOOL gateOn) {m_shadow.SetGateState (gateOn);};
// store modulation state in shadow memory
	void ShadowModState (BOOL modOn) {m_shadow.SetModState (modOn);};
// store clock reference setting in shadow memory
	void ShadowReference (SME_REFERENCE reference) {m_shadow.SetReference(reference);};
// store GPIB address setting in shadow memory
	void ShadowGpibAddress (UINT address) {m_shadow.SetGpibAddress(address);};
// store attenuation mode setting in shadow memory
private:
	StiSmeShadow m_shadow;
};

#endif // __cplusplus
#endif
