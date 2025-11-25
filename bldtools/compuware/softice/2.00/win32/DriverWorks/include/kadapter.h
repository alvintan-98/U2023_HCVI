// kadapter.h - Include file for KDmaAdapter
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

#ifndef __KADAPTER__
#define __KADAPTER__

/////////////////////////////////////////////////////////////////////////////////////

class KCommonDmaBuffer;
///////////////////////////////////////////////////////////////////////////////////////

class KDmaAdapter
{

// Construction
public:
	SAFE_DESTRUCTORS
	KDmaAdapter(void);
#if !_WDM_
	KDmaAdapter(PDEVICE_DESCRIPTION pDesc);
	BOOLEAN Initialize(PDEVICE_DESCRIPTION pDesc);
	KDmaAdapter(PDEVICE_DESCRIPTION pDesc, ULONG nMaxScatterGatherPairs);
	BOOLEAN Initialize(PDEVICE_DESCRIPTION pDesc, ULONG nMaxScatterGatherPairs);
#else // WDM
	KDmaAdapter(PDEVICE_DESCRIPTION pDesc, PDEVICE_OBJECT pPdo);
	BOOLEAN Initialize(PDEVICE_DESCRIPTION pDesc, PDEVICE_OBJECT pPdo);
	KDmaAdapter(PDEVICE_DESCRIPTION pDesc, PDEVICE_OBJECT pPdo,
		ULONG nMaxScatterGatherPairs);
	BOOLEAN Initialize(PDEVICE_DESCRIPTION pDesc, PDEVICE_OBJECT pPdo,
		ULONG nMaxScatterGatherPairs);
#endif
	VOID Invalidate(void){ m_pAdapter = NULL; };
	BOOLEAN IsValid(void){ return (m_pAdapter != NULL); }

// Methods
	ULONG ReadCounter(void);
	NTSTATUS QueueSynchRequest(
		PDEVICE_OBJECT pDevice, 
		ULONG nMapRegisters,
		PDRIVER_CONTROL SynchRoutine,
		PVOID Context
		);
	VOID Release(void);
	VOID ReleaseRegisters(PVOID RegBase, ULONG RegCount);
	ULONG MaxRegisters(void);
#if _WDM_
	operator PDMA_ADAPTER();
#else
	operator PADAPTER_OBJECT();
#endif
	ULONG Channel(void);
	PDEVICE_DESCRIPTION Description(void);
		
// Data
protected:
#if _WDM_
	PDMA_ADAPTER m_pAdapter;
#else
	PADAPTER_OBJECT m_pAdapter;
#endif
	ULONG m_nMapRegisters;
	DEVICE_DESCRIPTION m_Description;

	friend KCommonDmaBuffer;
};

/////////////////////////////////////////////////////////////////////////////////////

class KCommonDmaBuffer
{

// Construction
public:
	SAFE_DESTRUCTORS
	KCommonDmaBuffer(void);
	KCommonDmaBuffer(KDmaAdapter* pAdapter, ULONG size, BOOLEAN CacheEnabled=FALSE);
	VOID Initialize(KDmaAdapter* pAdapter, ULONG size, BOOLEAN CacheEnabled=FALSE);
	~KCommonDmaBuffer(void){ if (IsValid()) Invalidate(); }
	VOID Invalidate(void);
	BOOLEAN IsValid(void){ return (m_pVirtualBase != NULL); }
protected:
	VOID _construct(void);
	VOID FreeCommonBuffer(
#if _WDM_
		PDMA_ADAPTER  DmaAdapter,
#else
		PADAPTER_OBJECT  DmaAdapter,
#endif
		ULONG  Length,
		PHYSICAL_ADDRESS  LogicalAddress,
		PVOID  VirtualAddress,
		BOOLEAN  CacheEnabled);

	// Members
public:
	KMemory Mdl(void);
	ULONG Size(void);
	PVOID VirtualAddress(void);
	PHYSICAL_ADDRESS LogicalAddress(void);

// Data
protected:
	KDmaAdapter* m_pAdapter;
	ULONG m_Size;
	PVOID m_pVirtualBase;
	KMemory m_Mdl;
	PHYSICAL_ADDRESS m_LogicalAddress;
	BOOLEAN m_CacheEnabled;
};

/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
// KDmaAdapter Constructor
//

inline KDmaAdapter::KDmaAdapter(void) :
	m_pAdapter(NULL),
	m_nMapRegisters(0)
{
}

#if !_WDM_
inline KDmaAdapter::KDmaAdapter(PDEVICE_DESCRIPTION pDesc) :
	m_pAdapter(NULL),
	m_nMapRegisters(0)
{
	Initialize(pDesc);
}

inline KDmaAdapter::KDmaAdapter(PDEVICE_DESCRIPTION pDesc, ULONG nMaxScatterGatherPairs) :
	m_pAdapter(NULL),
	m_nMapRegisters(0)
{
	Initialize(pDesc, nMaxScatterGatherPairs);
}
#else // !_WDM_
inline KDmaAdapter::KDmaAdapter(PDEVICE_DESCRIPTION pDesc, PDEVICE_OBJECT pPdo) :
	m_pAdapter(NULL),
	m_nMapRegisters(0)
{
	Initialize(pDesc, pPdo);
}

inline KDmaAdapter::KDmaAdapter(
	PDEVICE_DESCRIPTION pDesc,
	PDEVICE_OBJECT pPdo,
	ULONG nMaxScatterGatherPairs) :
	m_pAdapter(NULL),
	m_nMapRegisters(0)
{
	Initialize(pDesc, pPdo, nMaxScatterGatherPairs);
}
#endif // !_WDM_

#if !_WDM_
inline BOOLEAN KDmaAdapter::Initialize(PDEVICE_DESCRIPTION pDesc)
{
	// NOTE: NT disregards any value set for m_nMapRegisters, and calculates
	// a value itself based on m_Description.MaximumLength, and the number
	// of available map registers.  The value may come back greater
	// than the passed in value.

	m_Description = *pDesc;
	m_nMapRegisters = m_Description.MaximumLength/PAGE_SIZE + 1;
	m_pAdapter = HalGetAdapter(&m_Description, &m_nMapRegisters);

	BOUNDS_CHECKER(CONSTRUCTED_DMA_ADAPTER, (this, pDesc, m_nMapRegisters ));

	return (m_pAdapter != NULL);
}

inline BOOLEAN KDmaAdapter::Initialize(PDEVICE_DESCRIPTION pDesc, ULONG nMaxScatterGatherPairs)
{
	m_Description = *pDesc;
	m_nMapRegisters = m_Description.MaximumLength/PAGE_SIZE + 1;
	m_pAdapter = HalGetAdapter(&m_Description, &m_nMapRegisters);

	// Regardless of how many registers NT returns, for scatter/gather we can
	// only use up to the max number the user's device supports so limit by
	// this value
	if ( m_Description.ScatterGather )
		m_nMapRegisters = ( m_nMapRegisters <= nMaxScatterGatherPairs ) ? 
			m_nMapRegisters:nMaxScatterGatherPairs;

	BOUNDS_CHECKER(CONSTRUCTED_DMA_ADAPTER, (this, pDesc, m_nMapRegisters ));

	return (m_pAdapter != NULL);
}
#else // WDM versions
inline BOOLEAN KDmaAdapter::Initialize(PDEVICE_DESCRIPTION pDesc, PDEVICE_OBJECT pPdo)
{
	m_Description = *pDesc;
	m_nMapRegisters = m_Description.MaximumLength/PAGE_SIZE + 1;
	m_pAdapter = IoGetDmaAdapter(pPdo, &m_Description, &m_nMapRegisters);

	BOUNDS_CHECKER(CONSTRUCTED_DMA_ADAPTER, (this, pDesc, m_nMapRegisters ));

	return (m_pAdapter != NULL);
}

inline BOOLEAN KDmaAdapter::Initialize(PDEVICE_DESCRIPTION pDesc, PDEVICE_OBJECT pPdo,
	ULONG nMaxScatterGatherPairs)
{
	m_Description = *pDesc;
	m_nMapRegisters = m_Description.MaximumLength/PAGE_SIZE + 1;
	m_pAdapter = IoGetDmaAdapter(pPdo, &m_Description, &m_nMapRegisters);

	// Regardless of how many registers NT returns, for scatter/gather we can
	// only use up to the max number the user's device supports so limit by
	// this value
	if ( m_Description.ScatterGather )
		m_nMapRegisters = ( m_nMapRegisters <= nMaxScatterGatherPairs ) ? 
			m_nMapRegisters:nMaxScatterGatherPairs;

	BOUNDS_CHECKER(CONSTRUCTED_DMA_ADAPTER, (this, pDesc, m_nMapRegisters ));

	return (m_pAdapter != NULL);
}
#endif // !_WDM_

inline ULONG KDmaAdapter::ReadCounter(void) 
{
	ASSERT (m_pAdapter);
#if _WDM_
	return m_pAdapter->DmaOperations->ReadDmaCounter(m_pAdapter);
#else
	return HalReadDmaCounter(m_pAdapter);
#endif
}

inline ULONG KDmaAdapter::MaxRegisters(void)  
{
	ASSERT (m_pAdapter);
	return m_nMapRegisters;
}

#if _WDM_
inline KDmaAdapter::operator PDMA_ADAPTER()   
#else
inline KDmaAdapter::operator PADAPTER_OBJECT()   
#endif
{
	return m_pAdapter;
}


inline ULONG KDmaAdapter::Channel(void) 
{
	ASSERT (m_pAdapter);
	return m_Description.DmaChannel;
}

inline PDEVICE_DESCRIPTION KDmaAdapter::Description(void)
{
	ASSERT (m_pAdapter);
	return &m_Description;
}

inline VOID KDmaAdapter::ReleaseRegisters(PVOID RegBase, ULONG RegCount)
{
#if _WDM_
	m_pAdapter->DmaOperations->FreeMapRegisters(m_pAdapter, RegBase, RegCount);
#else
	IoFreeMapRegisters(m_pAdapter, RegBase, RegCount);
#endif

	BOUNDS_CHECKER(RELEASED_MAP_REGISTERS, (this, RegBase, RegCount));
}

inline KMemory KCommonDmaBuffer::Mdl(void)
{
	return m_Mdl;
}

inline PVOID KCommonDmaBuffer::VirtualAddress(void)
{
	return m_pVirtualBase;
}

inline ULONG KCommonDmaBuffer::Size(void)
{
	return m_Size;
}

inline PHYSICAL_ADDRESS KCommonDmaBuffer::LogicalAddress(void)
{
	return m_LogicalAddress;
}

#if _WDM_
inline VOID KCommonDmaBuffer::FreeCommonBuffer(
		PDMA_ADAPTER  DmaAdapter,
		ULONG  Length,
		PHYSICAL_ADDRESS  LogicalAddress,
		PVOID  VirtualAddress,
		BOOLEAN  CacheEnabled)
{
	PDMA_ADAPTER(*m_pAdapter)->DmaOperations->FreeCommonBuffer(
		DmaAdapter,
		Length, 
		LogicalAddress, 
		VirtualAddress, 
		CacheEnabled);
}
#else
inline VOID KCommonDmaBuffer::FreeCommonBuffer(
		PADAPTER_OBJECT  DmaAdapter,
		ULONG  Length,
		PHYSICAL_ADDRESS  LogicalAddress,
		PVOID  VirtualAddress,
		BOOLEAN  CacheEnabled)
{
	HalFreeCommonBuffer(
		DmaAdapter,
		Length, 
		LogicalAddress, 
		VirtualAddress, 
		CacheEnabled);
}

#endif

#endif
