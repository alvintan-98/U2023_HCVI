//
// Copyright (c) 2002 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Box Support information.
// This module is used to manage the SME box configuration, calibration, and 
// status information.
// 
// Box classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "SmeBox.h"

// Shadow support
StiSmeShadow::StiSmeShadow ()
{
    m_hs = NULL;
    m_altHs.m_key = SME_HS_KEY;
    // Initialize hardware status stucture in m_altHs.
}

StiSmeShadow::StiSmeShadow (const StiSmeShadow& source)
{
    *this = source;
}

StiSmeShadow& StiSmeShadow::operator = (const StiSmeShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiSmeShadow::~StiSmeShadow ()
{
}



// Shadow SET member functions
void StiSmeShadow::SetFreq(double freq)
{
    SmeHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->frequency = freq;
}

void StiSmeShadow::SetLevel (float level)
{
    SmeHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->level = level;
}

void StiSmeShadow::SetGateState	(BOOL gateOn)
{
    SmeHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->gateOn = gateOn;
}

void StiSmeShadow::SetModState	(BOOL modOn)
{
    SmeHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->modulationOn = modOn;
}

void StiSmeShadow::SetReference	(SME_REFERENCE reference)
{
    SmeHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->reference= reference;
}


void StiSmeShadow::SetGpibAddress (UINT address)
{
    SmeHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->address = address;
}




StiSmeBox::StiSmeBox()
{
	ShadowFreq(0.0);
	ShadowLevel(-100.0);
	ShadowGateState(FALSE);
	ShadowModState(FALSE);
	ShadowReference(SME_REF_INTERNAL);
	ShadowGpibAddress(0xffffffff);
}

StiSmeBox::StiSmeBox(const StiSmeBox &source)
{
	*this = source;
}

StiSmeBox& StiSmeBox::operator = (const StiSmeBox &source)
{
	return *this;
}

StiSmeBox::~StiSmeBox()
{
}
