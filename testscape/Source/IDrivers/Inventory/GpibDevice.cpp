//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage Gpib board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "TestHeadBoard.h"
#include "GOemTester.h"
#include "GpibDevice.h"

#define GPIB_DEVICE_VERSION 1

//---------------------------------------------------------------------------

StiGpibDevice::StiGpibDevice ()
{
//---------------------------------------------------------------------------
// Categorize registers for shadowing.
//---------------------------------------------------------------------------
}

StiGpibDevice::StiGpibDevice (const StiGpibDevice& source)
{
    *this = source;
}

StiGpibDevice& StiGpibDevice::operator = (const StiGpibDevice& source)
{
    return *this;
}

StiGpibDevice::~StiGpibDevice ()
{
}


//IMPLEMENT_SERIAL (StiGpibDevice, CObject, 0x0001)
void StiGpibDevice::Serialize(CArchive& ar)
{
    StiBox::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + GPIB_DEVICE_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0xFFFF0000) > OEMTESTER_VERSION || (version & 0x0000FFFF) > GPIB_DEVICE_VERSION)
            MakeFileError ("Gpib Device", OEMTESTER_VERSION + GPIB_DEVICE_VERSION, version); 
	}
}
