//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Box Configuration, Calibration, and Emulation information.
// 
//---------------------------------------------------------------------------

#include "Box.h"

#define BOX_VERSION 1

StiTestHead::StiTestHead ()
{
}

StiTestHead::StiTestHead (const StiTestHead& source)
{
    *this = source;
}

StiTestHead& StiTestHead::operator = (const StiTestHead& source)
{
    m_flash = source.m_flash;
    return *this;
}

StiTestHead::~StiTestHead ()
{
}

//IMPLEMENT_SERIAL (StiTestHead, CObject, 0x0001)
void StiTestHead::Serialize(CArchive& ar)
{
}

//---------------------------------------------------------------------------

StiBox::StiBox ()
{
    m_lastCheckState  = CCV_NOT_RUN;
    m_lastCalState    = CCV_NOT_RUN;
    m_lastVerifyState = CCV_NOT_RUN;
    m_lastCheckTime   = 0; //NULL;
    m_lastCalTime     = 0; //NULL;
    m_lastVerifyTime  = 0; //NULL;
}

StiBox::StiBox (const StiBox& source)
{
    *this = source;
}

StiBox& StiBox::operator = (const StiBox& source)
{
    m_flash = source.m_flash;
    m_lastCheckTime = source.GetLastCheckTime();
    m_lastCalTime = source.GetLastCalTime();
    m_lastVerifyTime = source.GetLastVerifyTime();
    m_lastCheckState = source.GetChecked();
    m_lastCalState = source.GetCalibrated();
    m_lastVerifyState = source.GetVerified();
    return *this;
}

StiBox::~StiBox ()
{
}

//IMPLEMENT_SERIAL (StiBox, CObject, 0x0001)
void StiBox::Serialize(CArchive& ar)
{
//	if (ar.IsStoring())
//	{
//		ar << OEMTESTER_VERSION + BOX_VERSION;
//	}
//	else
//	{
//        int version;
//        ar >> version;
//        if ((version & 0xFFFF0000) > OEMTESTER_VERSION || (version & 0x0000FFFF) > BOX_VERSION)
//            StiGOemTester::MakeFileError ("Rack Box", OEMTESTER_VERSION + BOX_VERSION, version); 
//	}
    m_flash.Serialize(ar);
//	if (ar.IsStoring())
//	{
//        ar << GetLastCheckTime();
//        ar << GetLastCalTime();
//        ar << GetLastVerifyTime();
//        ar << GetChecked();
//        ar << GetCalibrated();
//        ar << GetVerified();
//	}
//	else
//	{
//        ar >> m_lastCheckTime;
//        ar >> m_lastCalTime;
//        ar >> m_lastVerifyTime;
//        ar >> (int&) m_lastCheckState;
//        ar >> (int&) m_lastCalState;
//        ar >> (int&) m_lastVerifyState;
//	}
}

