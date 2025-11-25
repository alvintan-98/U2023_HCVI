//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Pci Device Support information.
// This module is used to manage Gpib device configuration and 
// status information.
// 
// Board classes bridge driver supported functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#ifndef GpibDevice_H
#define GpibDevice_H

#include "Box.h"

#define GPIB_HS_KEY 0x0F0F0F0F

#ifdef __cplusplus // Required for compatibility with CVI


class INVENTORY_API StiGpibDevice : public StiBox
{
public:										
    //-------------------- 'get' or 'set' functions--------------
    StiGpibDevice ();
    StiGpibDevice (const StiGpibDevice&);
    StiGpibDevice& operator = (const StiGpibDevice&);
    virtual ~StiGpibDevice ();

	// Serialization support items
	void Serialize      (CArchive& ar);
};

#endif // __cplusplus

#endif
