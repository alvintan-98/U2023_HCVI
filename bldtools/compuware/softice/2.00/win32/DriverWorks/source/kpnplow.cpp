// kpnplow.cpp - functions for class KUsbObject and related classes
//=============================================================================
//
// Compuware Corporation
// NuMega Lab
// 9 Townsend West
// Nashua, NH 03060  USA
//
// Copyright (c) 1998 Compuware Corporation. All Rights Reserved.
// Unpublished - rights reserved under the Copyright laws of the
// United States.
//
// U.S. GOVERNMENT RIGHTS-Use, duplication, or disclosure by the
// U.S. Government is subject to restrictions as set forth in 
// Compuware Corporation license agreement and as provided in 
// DFARS 227.7202-1(a) and 227.7202-3(a) (1995), 
// DFARS 252.227-7013(c)(1)(ii)(OCT 1988), FAR 12.212(a) (1995), 
// FAR 52.227-19, or FAR 52.227-14 (ALT III), as applicable.  
// Compuware Corporation.
// 
// This product contains confidential information and trade secrets 
// of Compuware Corporation. Use, disclosure, or reproduction is 
// prohibited without the prior express written permission of Compuware 
// Corporation.
//
//=============================================================================

#include <vdw.h>
#if _WDM_

///////////////////////////////////////////////////////////////////////////
// Constructors for KPnpLowerDevice

#ifndef KNDIS_WDM_LIBBLD
KPnpLowerDevice::KPnpLowerDevice(
	KDevice* AttachingDevice,
	PDEVICE_OBJECT PhysicalDeviceObject,
	NTSTATUS* pStatus
	) :
	KLowerDevice(
		IoAttachDeviceToDeviceStack(
			*AttachingDevice, 
			PhysicalDeviceObject
			)
		)
{
	if (m_pDeviceObject != NULL)
	{
		m_PhysicalDeviceObject = PhysicalDeviceObject;
	}
	else
	{
		m_PhysicalDeviceObject = NULL;
		m_ConstructorStatus = STATUS_NO_SUCH_DEVICE;
	}

	*pStatus = ConstructorStatus();

	BOUNDS_CHECKER(CONSTRUCTED_PNP_LOWER_DEVICE, (this, *pStatus));
}

NTSTATUS KPnpLowerDevice::Initialize(
	KDevice* AttachingDevice,
	PDEVICE_OBJECT PhysicalDeviceObject
	)
{
	// The device should not already be initialized
	ASSERT(m_pDeviceObject == NULL);

	m_pDeviceObject =
		IoAttachDeviceToDeviceStack(
			*AttachingDevice, 
			PhysicalDeviceObject
			);
	m_pFileObject = NULL;
	if (m_pDeviceObject != NULL)
	{
		m_PhysicalDeviceObject = PhysicalDeviceObject;
	}
	else
	{
		m_PhysicalDeviceObject = NULL;
		m_ConstructorStatus = STATUS_NO_SUCH_DEVICE;
	}

	BOUNDS_CHECKER(CONSTRUCTED_PNP_LOWER_DEVICE, (this, m_ConstructorStatus));

	return m_ConstructorStatus;
}
#endif // KNDIS_WDM_LIBBLD

KPnpLowerDevice::KPnpLowerDevice(
	PDEVICE_OBJECT TopOfStackDeviceObject,
	PDEVICE_OBJECT PhysicalDeviceObject,
	NTSTATUS* pStatus
	) :	
	KLowerDevice(TopOfStackDeviceObject)
{
	if (m_pDeviceObject != NULL)
	{
		m_PhysicalDeviceObject = PhysicalDeviceObject;
	}
	else
	{
		m_PhysicalDeviceObject = NULL;
		m_ConstructorStatus = STATUS_NO_SUCH_DEVICE;
	}

	*pStatus = ConstructorStatus();

	BOUNDS_CHECKER(CONSTRUCTED_PNP_LOWER_DEVICE, (this, *pStatus));
}

///////////////////////////////////////////////////////////////////////////

KPnpLowerDevice::KPnpLowerDevice(void) :
	KLowerDevice(),
	m_PhysicalDeviceObject(NULL)
{
}

///////////////////////////////////////////////////////////////////////////
// Initialization (when degenerate constructor used to create object)

NTSTATUS KPnpLowerDevice::Initialize(
	PDEVICE_OBJECT TopOfStackDeviceObject,
	PDEVICE_OBJECT PhysicalDeviceObject
	)
{
	// The device should not already be initialized
	ASSERT (m_pDeviceObject == NULL);

	m_pDeviceObject = TopOfStackDeviceObject;
	m_pFileObject = NULL;
	if (m_pDeviceObject != NULL)
	{
		m_PhysicalDeviceObject = PhysicalDeviceObject;
	}
	else
	{
		m_PhysicalDeviceObject = NULL;
		m_ConstructorStatus = STATUS_NO_SUCH_DEVICE;
	}

	BOUNDS_CHECKER(CONSTRUCTED_PNP_LOWER_DEVICE, (this, m_ConstructorStatus));

	return m_ConstructorStatus;
}

////////////////////////////////////////////////////////////////
// Call device, wait for completion
NTSTATUS KPnpLowerDevice::PowerCallWaitComplete(KIrp I, BOOLEAN bKeepIrp, ULONG_PTR* pInformation)
{
	ASSERT (KeGetCurrentIrql() < DISPATCH_LEVEL);

	SynchCallCompletionContext_t Ctx;
	KEvent e(NotificationEvent);
	PIO_STACK_LOCATION nextStack = IoGetNextIrpStackLocation(I.m_Irp);

	// Initialize context structure

	Ctx.m_pEvent = &e;	
	Ctx.m_Completion = nextStack->CompletionRoutine;
	Ctx.m_CompletionContext = nextStack->Context;
	Ctx.m_KeepIrp = bKeepIrp;

	// Set completion handler, context is addr of context struct

	I.SetCompletionRoutine(
		SynchCallCompletionRoutine, // static member of KPnpLowerDevice
		&Ctx,
		TRUE,
		TRUE,
		TRUE
		);

	// Call the lower device

	BOUNDS_CHECKER(POWER_CALL_LOWER_DEVICE, (this, I.m_Irp));

	PoCallDriver(m_pDeviceObject, I.m_Irp);

	// Wait for completion

	e.Wait();

	// extract information from context structure

	if (pInformation)
		*pInformation = Ctx.m_Information;

	BOUNDS_CHECKER(COMPLETED_CALLDOWN, (this, Ctx.m_Status, Ctx.m_Information));

	return Ctx.m_Status;
}
#endif

