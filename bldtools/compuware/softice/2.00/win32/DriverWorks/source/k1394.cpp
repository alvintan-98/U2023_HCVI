// k1394.cpp - functions for class K1394LowerDevice and related classes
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

////////////////////////////////////////////////////////////////////////
//K1394LowerDevice::SubmitIrb
//
// Asynchronously submits an IRB to the lower device using the provided
//  IRP
//
// Parameters:
//	pIrp - Irp to be passed to the lower device
//	pIrb - Irb to be passed to the lower device
//  CompletionRoutine - routine to be called when the IRP completes
//	Context - Context pointer to be passed to the completion routine
//
// Returns:
//	The status returned by the lower device
//
// Comments:
NTSTATUS K1394LowerDevice::SubmitIrb(
		PIRP					pIrp,
		PIRB					pIrb,
		PIO_COMPLETION_ROUTINE	CompletionRoutine,
		PVOID					Context
		)
{
	KIrp I(pIrp);
	//Fill in the IRP
	I.MajorFunction(NEXT) = IRP_MJ_INTERNAL_DEVICE_CONTROL;
	I.IoctlCode(NEXT) = IOCTL_1394_CLASS;
	I.Irb(NEXT) = pIrb;
	
	I.SetCompletionRoutine(CompletionRoutine, Context, TRUE, TRUE, TRUE);
	return Call(I);
}
/////////////////////////////////////////////////////////////////////////
//K1394LowerDevice::SubmitIrb
//
// Asynchronously submits an IRB to the lower device
//
// Parameters:
//	pIrb - IRB to be submitted
//	CompletionRoutine - CompletionRoutine to be called when the IRB completes
//	Context	- Context to be passed to the completion routine.
//
// Returns:
//	The status returned by the lower device, or STATUS_INSUFFICIENT_RESOURCES
//  if it could not allocate the necessary resources.
//
//  Note: The completion routine is called in all cases, even if the 
//   request fails.  (Unless the completion routine is NULL)
//

NTSTATUS K1394LowerDevice::SubmitIrb(
		PIRB					pIrb,
		PIO_COMPLETION_ROUTINE	CompletionRoutine,
		PVOID					Context
		)
{
	if(!CompletionRoutine)
		return STATUS_INVALID_PARAMETER;

	//Allocate an IRP
	KIrp I = KIrp::Allocate(StackRequirement());
	PASYNC_COMPLETE_IRB pContext = new ASYNC_COMPLETE_IRB;

	//We couldn't allocate resources.  Clean up and call
	// the user's completion routine
	if (I.IsNull() || !pContext)
	{
		if(pContext) delete pContext;
		if(!I.IsNull()) KIrp::Deallocate(I);
	
		IRP irp;
		memset(&irp, 0, sizeof(IRP));
		irp.IoStatus.Status = STATUS_INSUFFICIENT_RESOURCES;
		CompletionRoutine(PDO(), &irp, Context);
		return STATUS_INSUFFICIENT_RESOURCES;
	}

	//Fill in the IRP
	I.MajorFunction(NEXT) = IRP_MJ_INTERNAL_DEVICE_CONTROL;
	I.IoctlCode(NEXT) = IOCTL_1394_CLASS;
	I.Irb(NEXT) = pIrb;

	//Fill in the context
	pContext->pCompletionRoutine = CompletionRoutine;
	pContext->pContext = Context;
	
	//Set the completion routine
	I.SetCompletionRoutine(
		AsyncCompleteSubmitIrb,
		pContext,
		TRUE,
		TRUE,
		TRUE);
	
	// Pass the IRP/IRB to the lower device
	return Call(I);
}

////////////////////////////////////////////////////////////////////////
//K1394LowerDevice::SubmitIrb
//
// Synchronously submits an IRB to the lower device.  If an IRP is provided,
//  it is completed when the IRB completes.
//
// Parameters:
//	pIrb - IRB to be submitted to the lower device
//  pIrp - optional IRP to use to submit the IRB
//
// Returns:
//	STATUS_SUCCESS if the IRB was successful, or an appropriate error status
//
// Comments:
//	This routine blocks, so it must be called at PASSIVE_LEVEL IRQL.

NTSTATUS K1394LowerDevice::SubmitIrb(
		PIRB					pIrb,
		PIRP					pIrp)
{
	//Get the IRP
	KIrp I(pIrp);
	if(I.IsNull())
	{
		I = KIrp::Allocate(StackRequirement());
		if(I.IsNull())
			return STATUS_INSUFFICIENT_RESOURCES;
	}

	//Fill in the IRP
	I.MajorFunction(NEXT) = IRP_MJ_INTERNAL_DEVICE_CONTROL;
	I.IoctlCode(NEXT) = IOCTL_1394_CLASS;
	I.Irb(NEXT) = pIrb;

	//Declare an event to tell us when the IRP completes
	KEvent SyncEvent;
	SyncEvent.Initialize(NotificationEvent, FALSE);
	
	//Fill in the context
	SYNC_COMPLETE_IRB Context;
	Context.pEvent = &SyncEvent;

	//Set the completion routine
	I.SetCompletionRoutine(
			SyncCompleteSubmitIrb,
			&Context,
			TRUE,
			TRUE,
			TRUE);
	
	//Submit it to the lower device
	Call(I);
		
	//Wait for it to complete
	SyncEvent.Wait(KernelMode, FALSE, NULL);
	
	//Get the return status
	NTSTATUS status = Context.Status;

	if(!pIrp)
		KIrp::Deallocate(I);
	else
		I.Complete(status);

	return status;
}

////////////////////////////////////////////////////////////////////
// K1394LowerDevice::SyncCompleteSubmitIrb
//
//	This is the completion routine used by the synchronous version of 
//  SubmitIrb.  The context parameter is of type SYNC_COMPLETE_IRB.
//  It contains a pointer to an event to signal the waiting caller.
//
// Parameters
//	DeviceObject		pointer to device object
//	Irp					Irp that just completed
//	Context				Context structure for Irp to be completed
//
//

NTSTATUS K1394LowerDevice::SyncCompleteSubmitIrb(
												 PDEVICE_OBJECT		DeviceObject,
												 PIRP				Irp,
												 PVOID				Context
												 )
{
	KIrp I(Irp);
	
	//Get a pointer to the context
	PSYNC_COMPLETE_IRB pContext = (PSYNC_COMPLETE_IRB) Context;

	//Fill in the completion status
	pContext->Status = I.Status();
	
	//Signal the event
	(pContext->pEvent)->Set();
	
	return STATUS_MORE_PROCESSING_REQUIRED;
	UNREFERENCED_PARAMETER(DeviceObject);
}

////////////////////////////////////////////////////////////////////
// K1394LowerDevice::AsyncCompleteSubmitIrb
//
//	This is the completion routine used by the asynchronous version of 
//  SubmitIrb.  The context parameter is of type ASYNC_COMPLETE_IRB.
//	The routine deletes the IRP we allocated and calls the user's 
//  completion routine.
//
// Parameters
//	DeviceObject		pointer to device object
//	Irp					Irp that just completed
//	Context				Context structure for Irp to be completed
//
//

NTSTATUS K1394LowerDevice::AsyncCompleteSubmitIrb(
												 PDEVICE_OBJECT		DeviceObject,
												 PIRP				Irp,
												 PVOID				Context
												 )
{
	//Get a pointer to the context
	PASYNC_COMPLETE_IRB pContext = (PASYNC_COMPLETE_IRB) Context;
	
	//Call user's completion routine
	(pContext->pCompletionRoutine)(DeviceObject, Irp, pContext->pContext);

	//Delete Irp
	KIrp::Deallocate(Irp);
	
	//Delete our context
	delete pContext;

	//The IRP is gone, don't allow completion to continue
	return STATUS_MORE_PROCESSING_REQUIRED;
}

/////////////////////////////////////////////////////////////////////
//K1394LowerDevice::ConfigRom
//
// Parameters:
//	 ConfigRom - A buffer to receive the config rom.
//	 Length    - The length of ConfigRom
//
// Returns:
//	 STATUS_SUCCESS or an appropriate error status
//
// Comments:
//	If the length of the config rom is unknown, the length field will receive the
//	length of the config rom if ConfigRom == NULL and *Length == 0
//

NTSTATUS K1394LowerDevice::ConfigRom(PVOID ConfigRom, PULONG Length)
{
	GET_LOCAL_HOST_INFO5 ConfigRomInfo;
	ConfigRomInfo.ConfigRom = ConfigRom; 
	ConfigRomInfo.ConfigRomLength = *Length;

	KIrb<REQUEST_GET_LOCAL_HOST_INFO> Irb;

	Irb.Initialize(GET_HOST_CONFIG_ROM,
		&ConfigRomInfo);

	NTSTATUS status = SubmitIrb(&Irb);

	if(status == STATUS_INVALID_BUFFER_SIZE)
		*Length = ConfigRomInfo.ConfigRomLength;
	return status;
}

/////////////////////////////////////////////////////////////////////
//K1394LowerDevice::HostUniqueID
//
// Parameters:
//	None
//
// Returns:
//	 The unique ID, or zero if the call failed.
//
// Comments:
//	Must be called at PASSIVE_LEVEL IRQL
//

LARGE_INTEGER K1394LowerDevice::HostUniqueID()
{
	GET_LOCAL_HOST_INFO1 HostIDInfo;
	KIrb<REQUEST_GET_LOCAL_HOST_INFO> Irb;
	
	Irb.Initialize(GET_HOST_UNIQUE_ID,
		&HostIDInfo);

	NTSTATUS status = SubmitIrb(Irb);
	if(NT_SUCCESS(status))
		return HostIDInfo.UniqueId;
	else
	{
		LARGE_INTEGER temp;
		RtlZeroMemory(&temp, sizeof(temp));
		return temp;
	}
}

/////////////////////////////////////////////////////////////////////
//K1394LowerDevice::PowerInformation
//
// Parameters:
//	Watts - a pointer to receive the wattage used by the
//		device in tenths of Watts (deciWatts).
//	Voltage - a pointer to receive the voltage used by the device
//		in tenths of Volts.
// Returns:
//	 The status of the request. If the request failed, the values 
//		in Watts and Voltage are undefined.
//
// Comments:
//

NTSTATUS K1394LowerDevice::PowerInformation(PULONG Watts, PULONG Voltage)
{
	if(!Watts || !Voltage)
		return STATUS_INVALID_PARAMETER;
	
	GET_LOCAL_HOST_INFO3 PowerInfo;
	KIrb<REQUEST_GET_LOCAL_HOST_INFO> Irb;

	Irb.Initialize(GET_POWER_SUPPLIED, &PowerInfo);

	NTSTATUS status = SubmitIrb(Irb);
	if(NT_SUCCESS(status))
	{
		*Watts = PowerInfo.deciWattsSupplied;
		*Voltage = PowerInfo.Voltage;
	}
	return status;
}


/////////////////////////////////////////////////////////////////////
//K1394LowerDevice::HostCapabilities
//
// Parameters:
//	CapabilityFlags - will receive a set of flags representing various 
//		capabilities of the device.
//	MaxAsyncReadSize - will receive the maximum size of an asychronous
//		read packet the device can handle
//	MaxAsyncWriteSize - will receive the maximum size of an asychronous
//		write packet the device can handle
//
// Returns:
//	 The status of the request. If the request failed, the values 
//		in CapabilityFlags, MaxAsyncReadSize, and MazAsyncWriteSize
//		are undefined.
//
// Comments:
//	Any of the parameters may be NULL if the driver is not interested
//	 in that value.
//
NTSTATUS K1394LowerDevice::HostCapabilities(PULONG CapabilityFlags,
											   PULONG MaxAsyncReadSize,
											   PULONG MaxAsyncWriteSize)
{
	if(!CapabilityFlags && !MaxAsyncReadSize && !MaxAsyncWriteSize)
		//The caller doesn't want any of the values.
		return STATUS_INVALID_PARAMETER;

	GET_LOCAL_HOST_INFO2 CapabilityInfo;
	KIrb<REQUEST_GET_LOCAL_HOST_INFO> Irb;

	Irb.Initialize(GET_HOST_CAPABILITIES, &CapabilityInfo);
	
	NTSTATUS status =  SubmitIrb(&Irb);
	
	if(NT_SUCCESS(status))
	{
		if(CapabilityFlags)
			*CapabilityFlags = CapabilityInfo.HostCapabilities;
		if(MaxAsyncReadSize)
			*MaxAsyncReadSize = CapabilityInfo.MaxAsyncReadRequest;
		if(MaxAsyncWriteSize)
			*MaxAsyncWriteSize = CapabilityInfo.MaxAsyncWriteRequest;
	}
	return status;
}

////////////////////////////////////////////////////////////////////
// K1394LowerDevice::SetGapCount
//
// This routine sets the gap count used by the host controller
//
// Parameters
//		GapCountLowerBound - The new gap count
//
// Comments:
//		The gap is the idle time between sending packets.  The default
//		gap value after a bus reset is 63.  This waiting time can be 
//		shortened to speed up transmissions.  
//
//		When the gap count is set, it effects all nodes on the bus.
//

NTSTATUS K1394LowerDevice::SetGapCount(ULONG GapCountLowerBound)
{
	SET_LOCAL_HOST_PROPS2 HostProperties;
	HostProperties.GapCountLowerBound = GapCountLowerBound;
	
	KIrb<REQUEST_SET_LOCAL_HOST_PROPERTIES> Irb;
	
	Irb.Initialize(SET_LOCAL_HOST_PROPERTIES_GAP_COUNT, &HostProperties);
	return SubmitIrb(Irb);
}

////////////////////////////////////////////////////////////////////////////////////////
//K1394Configuration::K1394Configuration
//
// constructor for K1394Configuration
//
// Parameters:
//	 None
//
// Returns:
//	None
//

K1394Configuration::K1394Configuration():
m_IsInitialized(FALSE)
{
	RtlZeroMemory(&m_UnitDirectory, sizeof(UNIT_DIRECTORY));
	RtlZeroMemory(&m_UnitDependentDirectory, sizeof(UNIT_DIRECTORY));
	RtlZeroMemory(&m_ConfigRom, sizeof(CONFIG_ROM));
}

////////////////////////////////////////////////////////////////////////////////////////
//K1394Configuration::~K1394Configuration
//
// destructor for K1394Configuration
//
// Parameters:
//	 None
//
// Returns:
//	None
//

K1394Configuration::~K1394Configuration()
{
	if(IsAllocated())
	{
		delete m_UnitDirectory.pDirectory; 
		delete m_UnitDependentDirectory.pDirectory; 
		m_IsInitialized = FALSE;
	}
	
}

////////////////////////////////////////////////////////////////////////
//K1394COnfiguration::Initialize
//
// Initializes the informational member variables in K1394Configuration
//
// Parameters:
//	pLowerDevice - A pointer to the lower device object to use in 
//    retrieving the information to put into the fields.
//
// Returns:
//		STATUS_SUCCESS if the call was successful
//
// Comments:
//   This function must be called at PASSIVE_LEVEL IRQL.
//

NTSTATUS K1394Configuration::Initialize(K1394LowerDevice *pLowerDevice)
{
	//First get the sizes of the various configuration information stuctures
	NTSTATUS status;
	
	//Submit a configuration IRB with NULL buffers to get the sizes 
		// needed for the information
	KIrb<REQUEST_GET_CONFIGURATION_INFO> Irb;
	Irb.Initialize(&m_ConfigRom,
		0, NULL, 0, NULL, 0, NULL, 0, NULL);

	status = pLowerDevice->SubmitIrb(Irb);
	if(!NT_SUCCESS(status))
		return status;
	
	//Now allocate buffers of the right sizes
	m_UnitDirectory.pDirectory = 
		(PVOID) (new (NonPagedPool) CHAR[Irb.u.GetConfigurationInformation.UnitDirectoryBufferSize]); 
	m_UnitDependentDirectory.pDirectory = 
		(PVOID) (new (NonPagedPool) CHAR[Irb.u.GetConfigurationInformation.UnitDependentDirectoryBufferSize]); 	
	PTEXTUAL_LEAF pVenderLeaf = 
		(PTEXTUAL_LEAF) (new (NonPagedPool) CHAR[Irb.u.GetConfigurationInformation.VendorLeafBufferSize]); 	
	PTEXTUAL_LEAF pModelLeaf = 
		(PTEXTUAL_LEAF) (new (NonPagedPool) CHAR[Irb.u.GetConfigurationInformation.ModelLeafBufferSize]); 	
	
	//Setup and submit the buffers											  
	Irb.u.GetConfigurationInformation.UnitDirectory = m_UnitDirectory.pDirectory;
	Irb.u.GetConfigurationInformation.UnitDependentDirectory = m_UnitDependentDirectory.pDirectory;
	Irb.u.GetConfigurationInformation.VendorLeaf = pVenderLeaf;
	Irb.u.GetConfigurationInformation.ModelLeaf = pModelLeaf;
	
	status = pLowerDevice->SubmitIrb(Irb);
	
	//If the request failed, clean up and return
	if(!NT_SUCCESS(status))
	{
		delete pVenderLeaf;
		delete pModelLeaf;
		delete m_UnitDependentDirectory.pDirectory;
		delete m_UnitDirectory.pDirectory;
		return status;
	}
	
	// Fill in our member variables with the information retreived

	// From Intel PC 99 Bus Design Guidelines 8.21
	// http://developer.intel.com/design/desguide/pc99v1/08iee_99.pdf
	// Text string_info must be in ASCII for any language_id in the range 0-7fffffff or
	// in Unicode for any language_id in the range 0x80000000-0xffffffff.
	if (pVenderLeaf->TL_Language_Id <= 0x7fffffff)
		m_VendorName.Initialize((PSZ)&pVenderLeaf->TL_Data, NonPagedPool);
	else
		m_VendorName.Initialize((PWSTR)&pVenderLeaf->TL_Data, NonPagedPool);

	if (pModelLeaf->TL_Language_Id <= 0x7fffffff)
		m_ModelName.Initialize((PSZ)&pModelLeaf->TL_Data, NonPagedPool);
	else
		m_ModelName.Initialize((PWSTR)&pModelLeaf->TL_Data, NonPagedPool);	

	m_UnitDirectory.DirectoryLength = Irb.u.GetConfigurationInformation.UnitDirectoryBufferSize;
	m_UnitDirectory.PhysicalAddress = Irb.u.GetConfigurationInformation.UnitDirectoryLocation;
	
	m_UnitDependentDirectory.DirectoryLength = Irb.u.GetConfigurationInformation.UnitDependentDirectoryBufferSize;
	m_UnitDependentDirectory.PhysicalAddress = Irb.u.GetConfigurationInformation.UnitDependentDirectoryLocation;
	
	
	delete pVenderLeaf;
	delete pModelLeaf;
	
	m_IsInitialized = TRUE;
	return status;
}

#endif // _WDM_				   

