#ifndef NO_COMMUNICATION_WITH_INTERFACE
#define PSG
// File:	MAPMEM.CPP
// Revision:	Windows XP and Windows 2000
//
//
// Need to have defines to make calls to MAPMEM driver
// NOTE: Can't get #ifdef (MAPMEM_DRIVER || MAPMEM_API) to work sooooooo
// the following defines mean:
//
//		MAPMEM_DRIVER_OR_API=1, used by either driver or HwMapMemory(), HwUnmapMemory() 
//		MAPMEM_DRIVER_ONLY=1, used by driver only
//		MAPMEM_API_ONLY=1, used by HwMapMemory() and HwUnmapMemory()
////////////////////////////////////////////////////////////////////

//START PSG means just for testing standalone

#ifdef PSG
#define DEVELOP_CLASS
#endif

//PSG FIX 2/11/02	#define MAPMEM_INTERNAL 1
#define MAPMEM_DRIVER_OR_API 1
#define MAPMEM_API_ONLY 1

#ifdef PSG
// #include <stdafx.h>	//PSG
#include <cmos_curi_platform.h>
#else
#include "develop.h"
#include "PITypes.h"
#include "SysDefUtils.h"
#include "POS_Interface.h"
#endif // PSG

#include "mapmem.h"
#include <windows.h>
#include <winioctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <process.h>

//*********************************************************************
// PROCESS GLOBAL MEMORY - shared between all threads in a process.
// There are 2 types of process globals, exposed and not exposed.
//*********************************************************************

//*********************************************************************
// EXPOSED GLOBALS via declarations in the mapmem.h (visible to other files)
// These all have the "DEVELOP_CLASS" in front of them.
//*********************************************************************

DEVELOP_CLASS char g_hw_memory_mapped = FALSE;		// Board memory already mapped into process
DEVELOP_CLASS char g_np_memory_mapped = FALSE;		// Non-paged memory already mapped into process
DEVELOP_CLASS char g_hardware_present = FALSE;		// Interface card found
DEVELOP_CLASS BOOL g_isPCICard = FALSE;			

//*********************************************************************
// On a PCI system the handler region is completely separate from the test head
// area.  The TESTHEAD area is pointed to by g_pTestHead.  Users access
// this region via the inport() and outport() macros.  DO NOT use g_pTestHead
// to access this region.  USE THE MACROS!
//
// The handler and control region is pointed to by g_pHandler.  Users 
// access this region via the pci_inport() and pci_outport() macros.
// DO NOT use g_pHandler to access this region.  USE THE MACROS!
//*********************************************************************

DEVELOP_CLASS unsigned char *g_pTestHead = NULL;	// ptr to start of test head region \-DON'T ACCESS DIRECTLY!
DEVELOP_CLASS unsigned char *g_pHandlerArea = NULL;	// ptr to start of handler area-DON'T ACCESS DIRECTLY!

//*********************************************************************
// pVirtualMemAddr[] = Array of virtual addresses for accessing test head and handler areas
// It contains the start addresses of the hardware memory mapped regions returned
// by the Mapmem kernel mode driver.
// For PCI,
//		[0] = start addr. of test head area 
//		[1] = start addr. of handler area
//		[2] = start addr. of PLX local registers for Bill's Perl diagnostics
//*********************************************************************

DEVELOP_CLASS unsigned char	*pVirtualMemAddr[3] = {NULL, NULL, NULL};

//*********************************************************************
// NOT EXPOSED GLOBALS - they are not listed in MAPMEM.H
// They are intended only for use by MAPMEM.CPP i.e. LOCAL GLOBALS 
// thus the prefix gl_xxx
//*********************************************************************
// Keep separate handles so that we can close them cleanly for each pair of calls
// ..using one handle means if both sets of calls are used, determining when to
// ..close the handle would require more tracking information. Keep it simple.

static HANDLE			gl_hDriverIO = NULL;
static HANDLE			gl_hDriverNP = NULL;
static void				*gl_NPMem_pVAddr = NULL;	//PSG-XP
static int32_t				gl_NPMem_bytes = 0;			//PSG-XP
static bool				gl_display_offline_msg = FALSE;	//PSG-XP

typedef struct
{
	HANDLE hFileMap;			// handle of file mapping
	int32_t region_size;			// actual size of region in bytes
	void *pStartOfRegion;		// address of byte 0 of region
	BOOL isFirstProcess;		// was it first process to create region therefore it initializes it
	HANDLE hInitEvent;			// handle of initialization event for region
	char *pInitEventName;		// allocated buffer containing Initialization Event name (name built dynamically)
} Shared_Region_Info;

static Shared_Region_Info gl_testhead_offline_region = 
{ 
			NULL,	// hFileMap
			0,		// region_size
			NULL,	// pStartOfRegion
			FALSE,	// isFirstProcess
			NULL,	// hInitEvent
			NULL	// pInitEventName
};
static Shared_Region_Info gl_handler_offline_region = 
{ 
			NULL,	// hFileMap
			0,		// region_size
			NULL,	// pStartOfRegion
			FALSE,	// isFirstProcess
			NULL,	// hInitEvent
			NULL	// pInitEventName
};
static Shared_Region_Info gl_np_offline_region = 
{ 
			NULL,	// hFileMap
			0,		// region_size
			NULL,	// pStartOfRegion
			FALSE,	// isFirstProcess
			NULL,	// hInitEvent
			NULL	// pInitEventName
};

static char *mapmem_error_msg[] = 
{
	"MAPMEM_NO_ERROR",				// Success
	"MAPMEM_NP_MAPPING_FAILED",		// Unable to map locked pages - mapping failed
	"MAPMEM_NO_DRIVER",				// Cannot open handle to mapmem driver. Not loaded?
	"MAPMEM_REQUEST_TOO_BIG",		// Number of bytes requested exceeds actual size
	"MAPMEM_VA_POINTER_NOT_FOUND",	// Address to be unmapped is not valid
	"MAPMEM_WRONG_MEMORY_TYPE",		// Address to be unmapped doesn't match the call:
									// ..HWUnmapMemory() needs to be I/O memory ptr
									// ..HWUnmapNPMemory() needs to be NP memory ptr
	"MAPMEM_WRONG_PROCESS",			// Address to be unmapped belongs to another process
	"MAPMEM_NO_MORE_ROOM",			// Too many processes have memory mapped. The table
									// ..containing the active mappings is full.
	"MAPMEM_LAST_VALID_ERROR"		// Just a place holder and convention
};

//*********************************************************************
// END OF GLOBALS
//*********************************************************************

//*********************************************************************
// Forward References
//*********************************************************************

HINSTANCE hInstDLL = NULL;

// explicit link pointers for diplaying text box
#ifndef PSG
char (*display_yes_no)(char *errstr) = NULL;

FARPROC Ehandler_user_code;		//PSG FIX 2/11/02

//*********************************************************************
// START OF INTERNAL FUNCTIONS - used only by MAPMEM.CPP
//*********************************************************************
void (*display_errormsg)(char *errstr) = NULL;

void Ddisplay_errormsg(char *errstr)
{
	if (errstr)
		MessageBox(NULL,errstr,"Develop.dll", MB_OK|MB_SYSTEMMODAL|MB_TOPMOST);
}
#else
char Ddisplay_yes_no(char*errstr);
char (*display_yes_no)(char *errstr) = Ddisplay_yes_no;

void display_errormsg(char *errstr)
{
	if (errstr)
		MessageBox(NULL,errstr,"MMTest - Mapmem Test Utility", MB_OK|MB_SYSTEMMODAL|MB_TOPMOST);
}
#endif

char Ddisplay_yes_no(char *errstr)
{
	if (!errstr)
		return 'N';

	int nYesNo = MessageBox(NULL,errstr, "Develop.dll", MB_YESNO|MB_ICONQUESTION|MB_SYSTEMMODAL|MB_TOPMOST);
	if(IDYES == nYesNo)
		return 'Y';
	else
		return 'N';
}

#ifndef PSG
///////////////////////////////////////////////////////////////////////
// Function:   SetupExplicitLinktoDll()
// description: This routine sets up exlicit link ptrs to the Text_box
// routines in screen.dll. The purpose is to keep develop.dll as independent
// (implicit link-wise) from test.lib as possible, for HandlerBuilder application
// etc.
///////////////////////////////////////////////////////////////////////

void SetupExplicitLinktoDll()
{
	FARPROC pdisplay_errormsg;
	FARPROC pdisplay_yes_no;

	// link to the screen.dll routines
	char* VisualATEpath = NULL;//Hard coded path removal
	if ( !Get_VATE_Basepath((const char*&)VisualATEpath) ) {
		MessageBox(NULL,"Can't determine VisualATE location","Develop.dll", MB_OK|MB_SYSTEMMODAL|MB_TOPMOST);
		display_yes_no = NULL;
		display_errormsg = NULL;
		return;
	}
	char* temp = "\\system\\bin\\screen.dll";
	char* screenPath = new char[strlen(VisualATEpath) + strlen(temp) + 1];
	strcpy(screenPath, VisualATEpath);
	strcat(screenPath, temp);	
	hInstDLL = LoadLibrary(screenPath);
	if (hInstDLL)
	{
		if (!display_yes_no)
		{
			pdisplay_yes_no = GetProcAddress(hInstDLL, "display_yes_no");
			display_yes_no = (char (*)(char*)) pdisplay_yes_no;
			if (!display_yes_no)
			{
				display_yes_no = Ddisplay_yes_no;
				MessageBox(NULL,"display_yes_no ptr NULL","Develop.dll", MB_OK|MB_SYSTEMMODAL|MB_TOPMOST);
			}
		}
		if (!display_errormsg)
		{
			pdisplay_errormsg = GetProcAddress(hInstDLL, "display_errormsg");
			display_errormsg = (void (*)(char*)) pdisplay_errormsg;
			if (!display_errormsg)
			{
				display_errormsg = Ddisplay_errormsg;
				MessageBox(NULL,"display_errormsg ptr NULL","Develop.dll", MB_OK|MB_SYSTEMMODAL|MB_TOPMOST);
			}
		}
	
	}
	else
	{
		MessageBox(NULL,"Cannot load screen.dll functions","Develop.dll", MB_OK|MB_SYSTEMMODAL|MB_TOPMOST);
		display_yes_no = NULL;
		display_errormsg = NULL;
	}

	delete [] screenPath;
}

void	SetupExplicitLinkDefaults()
{
	// set up the default routines before they're actually set to the real routines
	// in other dlls
	display_yes_no = Ddisplay_yes_no;
	display_errormsg = Ddisplay_errormsg;
	Ehandler_user_code = NULL;
}
#else
//PSG FIX 2/11/02	add this function back in
// same as mem_error() in utilities.dll

void mapmem_error(void)
{
//	cprintf("Memory Error\r\n");
//	abort();
}
#endif //PSG

///////////////////////////////////////////////////////////////////////
// Function:   BuildEventName()
//
// Return values:
//		NULL, no event name was built
//		not NULL, pointer to string containing the rootEventName plus
//			"Event"
//
// IMPORTANT:  Caller has to delete the allocated character string.
//////////////////////////////////////////////////////////////////////

char *BuildEventName(char *rootEventName)
{
	int32_t sizeEventName;
	char *pEventName = NULL;

	// Create an event per process so we can prevent duplicate mapping attempts
	// The event name will have the process ID tacked onto the end of it.

	sizeEventName = strlen(rootEventName) + strlen("Event") + 1;
	pEventName = new char[sizeEventName];

	if (pEventName == NULL)
	{
		// Error occurred. Find out why and notify user.
		char msg[80];

		sprintf(msg, "BuildEventName() failed to allocate character array.\n");
		display_errormsg(msg);
		return NULL;
	}

	strcpy(pEventName, rootEventName);
	strcat(pEventName, "Event");

	return pEventName;	// IMPORTANT:  caller has to delete this!!
}

///////////////////////////////////////////////////////////////////////
// Function:  ReleaseSharedRegion()
//
// Return values:
//		TRUE, the shared memory region is unmapped and deleted
//		FALSE, error occurred releasing/unmapping region
//
// Description:
///////////////////////////////////////////////////////////////////////

BOOL ReleaseSharedRegion(Shared_Region_Info *pSharedRegionInfo)
{
	BOOL worked = TRUE;

	if (pSharedRegionInfo == NULL)
		return FALSE;	// bad param

	// Only release/close process specific objects and data
	if (pSharedRegionInfo->pStartOfRegion)
	{
		worked = UnmapViewOfFile (pSharedRegionInfo->pStartOfRegion);
		pSharedRegionInfo->pStartOfRegion = NULL;
	}
	if (pSharedRegionInfo->hFileMap)
	{
		CloseHandle (pSharedRegionInfo->hFileMap);
		pSharedRegionInfo->hFileMap = NULL;
	}
	if (pSharedRegionInfo->hInitEvent)
	{
		CloseHandle (pSharedRegionInfo->hInitEvent);
		pSharedRegionInfo->hInitEvent = NULL;
	}
	pSharedRegionInfo->region_size = 0;
	pSharedRegionInfo->isFirstProcess = FALSE;
	
	return worked;
}

///////////////////////////////////////////////////////////////////////
// FUNCTION:   GetSharedRegion()
//
// Return values:
//		TRUE, the shared memory region is acquired
//		FALSE, no region was available or created
//
// DESCRIPTION:  
// Used to allocate a chunk of shareable memory based on user specified 
// size and region name.  Size is rounded up to a multiple of the system 
// page size.  If the name already exists, a handle to the existing region
// is obtained.
//
// A view of this region is mapped into the calling process's address space.
// If the caller was the creator of the region, the caller initializes 
// the region to all 0xFF's to match PCI values.  If the caller is not the
// creator, then the caller waits for the region to be initialized before
// returning.
///////////////////////////////////////////////////////////////////////

BOOL GetSharedRegion (char *desiredName, DWORD desiredSize, void *desiredStartAddr,
				Shared_Region_Info *pSharedRegionInfo)
{
	// When the memory mapped file is backed by the paging file, 
	// you are guaranteed that when it is created, it is initialized to zeros.

	SYSTEM_INFO sys_info;
	BOOL worked = TRUE;
	Shared_Region_Info tempSRInfo;

	// Validate parameters first

	if ((desiredName == NULL) ||
		(desiredSize < 1) ||
		(pSharedRegionInfo == NULL))
	{
		return FALSE;
	}

	//*********************************************************************
	// Set up security descriptor.
	// The following chunk of code is necessary to set up the security 
	// descriptor to NULL to allow the System Monitor, a Window NT service,
	// to start shared memory and allow other processes to modify it.
	//*********************************************************************

	PSECURITY_DESCRIPTOR pSD;
	SECURITY_ATTRIBUTES sa;

	// Set up the security descriptor
	pSD = (PSECURITY_DESCRIPTOR) LocalAlloc( LPTR, SECURITY_DESCRIPTOR_MIN_LENGTH);

	if(pSD == NULL)
	{
		return FALSE;
	}
	
	//Initialize the security descriptor, pSD

	if(!InitializeSecurityDescriptor(pSD, SECURITY_DESCRIPTOR_REVISION))
	{
		return FALSE;
	}
	
	// Set the discretionary access control list (DACL) in the security descriptor, pSD
	// Basically, adding a NULL DACL to the pSD

	if(!SetSecurityDescriptorDacl(pSD, TRUE, (PACL)NULL, FALSE))
	{
		return FALSE;
	}
	
	// Set up the security attribute

	sa.nLength = sizeof(sa);
	sa.lpSecurityDescriptor = pSD;
	sa.bInheritHandle = TRUE;

	//*******************************************************************
	// Initialize structures/data
	// Zero out the temporary structure we'll use until everything is set
	//*******************************************************************

	memset(&tempSRInfo, 0, sizeof(Shared_Region_Info));
	tempSRInfo.isFirstProcess = FALSE;	// Default to not first process...safer

	// Calculate the desired size.  Make sure it's a multiple of the page size.
	GetSystemInfo (&sys_info);
	tempSRInfo.region_size = ((desiredSize + sys_info.dwPageSize - 1) / sys_info.dwPageSize) * sys_info.dwPageSize;

	//*******************************************************************
	// Create a named file mapping
	//*******************************************************************

	tempSRInfo.hFileMap = CreateFileMapping(
							(HANDLE)INVALID_HANDLE_VALUE,	// use paging file to back it up
//ays/02/07/03
// For system monitor compatibility, just changing the NULL to a NULL security attribute
//							NULL,					// no security attributes
							&sa,					// use a NULL security attributes
//ays/02/07/03
							PAGE_READWRITE,			// read/write access
							0,						// size: high 32-bits
							tempSRInfo.region_size,				// size: low 32-bits
							desiredName);			// name of map object; used to look it up

	if (tempSRInfo.hFileMap == NULL)
	{
		// Error occurred. Find out why and notify user.
		char msg[80];

		sprintf(msg, "GetSharedRegion() failed to create file mapping for %s region.\nOS error = x%x\n", 
					desiredName,GetLastError());
		display_errormsg(msg);

	//	_ASSERT(FALSE);	// Catch this during debugging
		return FALSE;
	}

	// Find out if we're the first process.  If so, we have to init shared memory.
	// Have to call GetLastError() now because this information disappears with the next call

	if (GetLastError() == ERROR_ALREADY_EXISTS)
	{
		tempSRInfo.isFirstProcess = FALSE;
	}
	else 
	{
		tempSRInfo.isFirstProcess = TRUE;	// means this thread will init the region
	}

	//***********************************************************************
	// Map it into our address space at the specified address.
	//***********************************************************************

	tempSRInfo.pStartOfRegion = (char *)MapViewOfFileEx( 
						tempSRInfo.hFileMap,				// object to map view of
						FILE_MAP_ALL_ACCESS,		// read/write access
						0,							// high offset:  map from
						0,							// low offset:   beginning
						0,							// map it all
						(void *)desiredStartAddr);	// default: map entire file

	if (tempSRInfo.pStartOfRegion == NULL) 
	{
		worked = FALSE;
		// Error occurred. Find out why and notify user.
		char msg[80];

		sprintf(msg, "GetSharedRegion() failed to map region %s.\nOS error = x%x\n", 
				desiredName, GetLastError());
		display_errormsg(msg);
		CloseHandle(tempSRInfo.hFileMap);
		return FALSE;
	}

	//*****************************************************************
	// Get a handle to the shared memory initialization event.  
	// Only one thread can init this region.  The initializer will
	// be the one to set the event as signalled when the init is
	// complete.
	//*****************************************************************

	tempSRInfo.pInitEventName = BuildEventName(desiredName);

	if (tempSRInfo.pInitEventName == NULL)
	{
		CloseHandle(tempSRInfo.hFileMap);
		return FALSE;
	}

	// Get or Create the initialization event (only one thread can init region)

	tempSRInfo.hInitEvent = CreateEvent (NULL,
										FALSE,	// autoreset
										FALSE,	// initial state not signaled
										tempSRInfo.pInitEventName);

	if (tempSRInfo.hInitEvent == NULL)
	{
		// Error occurred. Find out why and notify user.
		char msg[80];
		sprintf(msg, "GetSharedRegion() failed creating Event %s.\nOS error = x%x\n", 
				tempSRInfo.pInitEventName, GetLastError());
		display_errormsg(msg);
		delete [] tempSRInfo.pInitEventName;
		CloseHandle(tempSRInfo.hFileMap);
		return FALSE;
	}

	// Don't need the name once we've got the event handle

	delete [] tempSRInfo.pInitEventName;
	tempSRInfo.pInitEventName = NULL;

	// Initialize the entire region to 0xFF's if we're the creator

	if(tempSRInfo.isFirstProcess)
	{
		memset(tempSRInfo.pStartOfRegion, 0xFF, tempSRInfo.region_size);
		SetEvent(tempSRInfo.hInitEvent);  // set it to indicate init is done
	}
	else
	{
		// The event for this region exists so it's already been initialized OR
		// we're in the process of initializing it in another thread.  WAIT!
		// Wait for the initialization to be completed and the event to be signaled.
		int32_t waitTime = 1000;
		DWORD ret;
		ret = WaitForSingleObject (tempSRInfo.hInitEvent, waitTime);
		if (ret != WAIT_OBJECT_0)
		{
			// Error occurred. Find out why and notify user.
			char msg[80];

			sprintf(msg, "GetSharedRegion() failed waiting on Event for region %s.\nOS error = x%x\n", 
				desiredName, GetLastError());
			display_errormsg(msg);
			CloseHandle(tempSRInfo.hInitEvent);
			CloseHandle(tempSRInfo.hFileMap);
			return FALSE;
		}
		SetEvent(tempSRInfo.hInitEvent);	// set it for next process who needs it
	}

	pSharedRegionInfo->hFileMap = tempSRInfo.hFileMap;
	pSharedRegionInfo->hInitEvent = tempSRInfo.hInitEvent;
	pSharedRegionInfo->isFirstProcess = tempSRInfo.isFirstProcess;
	pSharedRegionInfo->pStartOfRegion = tempSRInfo.pStartOfRegion;
	pSharedRegionInfo->region_size = tempSRInfo.region_size;
	
	return TRUE;
}	// End GetSharedRegion()

///////////////////////////////////////////////////////////////////////
// Function:	AllocateOfflineHWBuffers()
//
// Description:	Allocates the dummy buffers for the testhead, 
//				handler/control memory areas.
//
// THIS IS ONLY CALLED FROM WITHIN MAPMEM.CPP.  IT SHOULD NOT BE CALLED
// BY OUTSIDE BECAUSE THERE IS NO LOGIC RIGHT NOW TO TRANSITION FROM
// ONLINE TO OFFLINE AND VICE VERSA.  IT ONLY GOES OFFLINE IF:
// - driver isn't loaded
// - driver didn't find a PCI card
// - driver encountered an error loading
///////////////////////////////////////////////////////////////////////

#define MAPMEM_BYTES_TESTHEAD_REGION	(128*1024)
#define MAPMEM_BYTES_HANDLER_REGION		(512)
#define MAPMEM_BYTES_NPMEMORY_REGION	(0x40000)
#define MAPMEM_NAME_TESTHEAD_REGION		"CredenceTestheadRegion"
#define MAPMEM_NAME_HANDLER_REGION		"CredenceHandlerRegion"
#define MAPMEM_NAME_NPMEMORY_REGION		"CredenceNPMemoryRegion"

BOOL AllocateOfflineHWBuffers (void)
{
	BOOL worked = TRUE;

	pVirtualMemAddr[0] = NULL;
	pVirtualMemAddr[1] = NULL;
	pVirtualMemAddr[2] = NULL;	//PSG 10/2/02 for Bill

	// Allocate a big buffer and pretend the hardware is there - testhead region

	worked = GetSharedRegion (MAPMEM_NAME_TESTHEAD_REGION, MAPMEM_BYTES_TESTHEAD_REGION, NULL, &gl_testhead_offline_region);
	pVirtualMemAddr[0] = (unsigned char*) gl_testhead_offline_region.pStartOfRegion;
	g_pTestHead = pVirtualMemAddr[0];

	// Allocate a big buffer and pretend the handler region is there

	worked = GetSharedRegion (MAPMEM_NAME_HANDLER_REGION, MAPMEM_BYTES_HANDLER_REGION, NULL, &gl_handler_offline_region);
	pVirtualMemAddr[1] = (unsigned char*) gl_handler_offline_region.pStartOfRegion;
	g_pHandlerArea = pVirtualMemAddr[1];

	// No dummy buffer for Bill's Perl scripts - they deal with hardware; doesn't make sense

	if(!pVirtualMemAddr[0] || !pVirtualMemAddr[1])
	{	
		// An error occurred in one of the above calls
#ifdef PSG
		mapmem_error();		// PSG FIX 2/11/02
#endif
		worked = FALSE;
	}
	else
	{
		// Make it look like the PCI Interface Card is configured
		pci_outport(PCI_INTERFACE_RESET_ADDR, INTERFACE_CONFIGURED);

		unsigned short systemType = 0xFFFF;  // default value that causes ASL 1K

#ifndef PSG
		// Determine the system type based on info present/not present in the SysDef

		pSysDefRecordInfo pSDRI = new SysDefInfo;

		if ( NULL != pSDRI ) {
			bool sysdef_info_found = GetInstrumentInfo(PITYPE_ASL3000, "", pSDRI, false);
			if ( sysdef_info_found ) {
				systemType = PITYPE_ASL3000;
			}
			delete pSDRI;
		}
#endif

		// Tell the memory mapping the system type
		outport(INTERFACE_ASLSYSTEM, systemType);
		
		// Pretend everything is mapped now...
		g_hw_memory_mapped = TRUE;
		g_isPCICard = TRUE;		// Set up dummy buffer as if it was PCI
		g_hardware_present = FALSE;

		worked = TRUE;
	}

	return(worked);
}	// END AllocateOfflineHWBuffers()

///////////////////////////////////////////////////////////////////////
// Function:	ReleaseOfflineHWBuffers()
//
// Description:	Releases all buffers allocated for testhead, handler/control
//				regions for offline mode.
///////////////////////////////////////////////////////////////////////

BOOL ReleaseOfflineHWBuffers(void)
{
	ReleaseSharedRegion(&gl_testhead_offline_region);

	ReleaseSharedRegion(&gl_handler_offline_region);

	g_pTestHead = NULL;
	g_pHandlerArea = NULL;
	
	g_hw_memory_mapped = FALSE;
	g_isPCICard = FALSE;
	g_hardware_present = FALSE;

	return (TRUE);
}

///////////////////////////////////////////////////////////////////////
// Function: AllocateOfflineNPBuffers()
//
// Description: Allocates the dummy buffers used for non-paged memory
//				in OFFLINE MODE.
///////////////////////////////////////////////////////////////////////

BOOL AllocateOfflineNPBuffers(LONG num_desired_bytes)
{
	BOOL worked = TRUE;

	// Allocate the offline non-paged memory region - it's not NON-PAGED - just a shared region!
//PSG-XP 7-16-04	worked = GetSharedRegion (MAPMEM_NAME_NPMEMORY_REGION, MAPMEM_BYTES_NPMEMORY_REGION, NULL, &gl_np_offline_region);
	worked = GetSharedRegion (MAPMEM_NAME_NPMEMORY_REGION, num_desired_bytes, NULL, &gl_np_offline_region);

	if (worked)
	{
		g_np_memory_mapped = TRUE;
	}

	return worked;
}

///////////////////////////////////////////////////////////////////////
// Function: ReleaseOfflineNPBuffers()
//
///////////////////////////////////////////////////////////////////////

BOOL ReleaseOfflineNPBuffers(void)
{
	// Unmap and release the memory
	ReleaseSharedRegion(&gl_np_offline_region);

	g_np_memory_mapped = FALSE;
	return TRUE;
}
//*********************************************************************
// END OF INTERNAL FUNCTIONS
//*********************************************************************

//*********************************************************************
// START OF EXPORTED FUNCTIONS - user callable
//*********************************************************************

///////////////////////////////////////////////////////////////////////
// Function:   HWMapMemory()
//
// Description:   Issues a device I/O request to the kernel mode driver
//                to map the memory. If successful, it will keep the
//                handle to the device open until the memory is unmapped.
//                The handle must be kept open or the driver will perform
//                clean up on the resources.
//
//                If not successful, it will go OFFLINE by allocating
//                dummy buffers so inport()/outport() and pci_inport()/
//                pci_outport() macros don't bomb out.
//
///////////////////////////////////////////////////////////////////////

int HWMapMemory()
{
	DWORD cbReturned;

#ifndef PSG
	// set up explicit link ptrs for displaying error box
	SetupExplicitLinktoDll();
#endif // PSG

	// See if MicroDelay mapped the hardware registers already when BOARD.DLL 
	// was loaded (as a result of executing the constructor for a global variable).
	if(HWIsMemoryMapped())
	{	// Memory has already been mapped - don't do it again!
		return((int)TRUE);
	}
	else
	{	// Memory hasn't been mapped yet - Initialize the globals to a known state
		g_hardware_present = FALSE;
		g_isPCICard = FALSE;
		pVirtualMemAddr[0] = NULL;
		pVirtualMemAddr[1] = NULL;
		pVirtualMemAddr[2] = NULL;	//PSG 10/2/02 for Bill

		// Open a connection to the Memory mapping driver
		gl_hDriverIO = CreateFile("\\\\.\\MAPMEM",
							GENERIC_READ | GENERIC_WRITE,
							0,
							NULL,
							OPEN_EXISTING,
							FILE_ATTRIBUTE_NORMAL,
							NULL
							);
		if(INVALID_HANDLE_VALUE == gl_hDriverIO)
		{	// Mapmem driver isn't loaded - go to OFFLINE MODE
			if(gl_display_offline_msg)
			{
				char msg[80];
				sprintf(msg, "HWMapMemory() - Using OFFLINE buffers.\nMAPMEM.SYS driver not loaded.\n");
				display_errormsg(msg);
			}

			gl_hDriverIO = NULL;	// make it NULL again for later IF statements
			AllocateOfflineHWBuffers();
			return ((int)FALSE);	// PSG XP - FALSE to indicate OFFLINE for now
		}
		else
		{	// Mapmem driver is loaded - go to ONLINE MODE
			// Ask the kernel mode driver to map physical hardware into our
			// virtual address space
			if( DeviceIoControl(gl_hDriverIO,
								(DWORD) IOCTL_MAPMEM_MAP_IO_PORTS,
								NULL,
								0,
								&pVirtualMemAddr,
								sizeof(PVOID)*3,
								&cbReturned,
								0
								) )
			{
				g_pTestHead = pVirtualMemAddr[0];
				g_pHandlerArea = pVirtualMemAddr[1];

				g_isPCICard = TRUE;
				g_hw_memory_mapped = TRUE;
				g_hardware_present = TRUE;

				return((int)TRUE);
			}
			else
			{
				// Hardware memory mapping failed

				if(gl_display_offline_msg)
				{
					char msg[80];
					sprintf(msg, "HWMapMemory() - Using OFFLINE buffers.\nHWMapMemory() failed, OS error = x%x\n",
						GetLastError());
					display_errormsg(msg);
				}

				CloseHandle(gl_hDriverIO);
				gl_hDriverIO = NULL;
				AllocateOfflineHWBuffers();
				return((int)FALSE);		// PSG XP - return FALSE to indicate offline for now
			}	// End of mapping request
		}	// End of driver is loaded
	}	// end of hardware memory not mapped yet
}

///////////////////////////////////////////////////////////////////////
// Function:   HWUnmapMemory()
//            
// Description:   Issues a device I/O request to the kernel mode driver 
//                to unmap the memory previously mapped. Regardless of
//                the outcome, it'll close the handle to the device.
//
///////////////////////////////////////////////////////////////////////

int HWUnmapMemory()
{
	DWORD cbReturned;

	// Unmap the hardware memory only if it's been mapped
	if(g_hw_memory_mapped)
	{
		if(gl_hDriverIO == NULL)
		{
			ReleaseOfflineHWBuffers();
		}
		else
		{
			// Remove the hardware memory from our virtual address space
			// which will remove the access to this memory
			DeviceIoControl(gl_hDriverIO,
							(DWORD) IOCTL_MAPMEM_UNMAP_IO_PORTS,
							&pVirtualMemAddr,
							sizeof(PVOID)*3,
							NULL,
							0,
							&cbReturned,
							0
							);
   
			// Prevent access to inport/outport macros
			g_pTestHead = NULL;
			g_pHandlerArea = NULL;
			pVirtualMemAddr[0] = NULL;
			pVirtualMemAddr[1] = NULL;
			pVirtualMemAddr[2] = NULL;	//PSG 10/2/02

			// Hardware memory no longer mapped into process address space
			g_hw_memory_mapped = FALSE;
			g_hardware_present = FALSE;
			g_isPCICard = FALSE;

			//Close the handle to the driver
			CloseHandle(gl_hDriverIO);
			gl_hDriverIO = NULL;
		}
	}

#ifndef PSG
	if ( hInstDLL ) {
		FreeLibrary(hInstDLL);
	}
#endif //PSG

	return TRUE;
}

///////////////////////////////////////////////////////////////////////
// Function:   HWGetInterfaceType()
//            
// Description:   This really isn't very useful now...There's only one
//                Interface Card supported (PCI) but one day you may
//                have several different ones again.
//
///////////////////////////////////////////////////////////////////////

int HWGetInterfaceType(uint32_t *pInterfaceType)
{
	if(g_hw_memory_mapped)
	{
		// If memory is mapped (online or offline) then it's PCI because
		// that's all we support!
		*pInterfaceType = INTERFACE_TYPE_PCI;
	}
	else
	{	// If memory isn't mapped yet, then we have no clue!
		*pInterfaceType = INTERFACE_TYPE_UNDEFINED;
	}
	
	return TRUE;
}

///////////////////////////////////////////////////////////////////////
// NOTE: This note applies to HWMapNPMemory() and HWUnmapNPMemory()
// 
// The NT 4.0 SP3 I/O Manager does not transfer data from the 
// SystemBuffer back to the user buffer when an error is returned from
// the driver. To get around this, MAPMEM will always return a good NT
// status for an IOCTL call and the caller must check the sub_error_code
// to determine if an error occurred. The reason behind this is that I 
// want to return a more specific error code than the NT errors available
// to me. If returning a generic NT error code would tell the caller what
// was wrong, I wouldn't have to do this. (psg)
///////////////////////////////////////////////////////////////////////


///////////////////////////////////////////////////////////////////////
// Function:   HWMapNPMemory()
//
// Arguments:
//		void ** pVAddr	-	pointer to a location where the virtual address
//							is stored (return value)
//
//		LONG num_desired_bytes	- number of bytes the user wants
//
//		LONG *num_actual_bytes	- number of bytes the user got
//							This is the actual size of the non-paged memory
//							block.
//
// Return value:
//		MAPMEM_STATUS values defined in MAPMEM.H
//
// Description:   Issues a device I/O request to the kernel mode driver
//                to unmap the memory previously mapped. Regardless of
//                the outcome, it'll close the handle to the device.
//
///////////////////////////////////////////////////////////////////////

MAPMEM_STATUS HWMapNPMemory(void **pVAddr, LONG num_desired_bytes, LONG *num_actual_bytes)
{
	MAPMEM_PARAMS params;
	DWORD		  byte_count_returned;
	MAPMEM_STATUS status = MAPMEM_NO_ERROR;
	int			  error_return;

#ifndef PSG
	// set up explicit link ptrs for displaying error box
	SetupExplicitLinktoDll();
#endif //PSG

	*pVAddr = NULL;
	*num_actual_bytes = 0;

	// Make sure we have access to the driver first - if not, get it!
	if(HWIsNPMemoryMapped())
	{
		// Already mapped, return what you got on original call
		*pVAddr = gl_NPMem_pVAddr;
		*num_actual_bytes = gl_NPMem_bytes;

		return status;
	}
	else
	{
		// Open a connection to the Memory mapping driver
		gl_hDriverNP = CreateFile("\\\\.\\MAPMEM",
							GENERIC_READ | GENERIC_WRITE,
							0,
							NULL,
							OPEN_EXISTING,
							FILE_ATTRIBUTE_NORMAL,
							NULL
							);
		if(INVALID_HANDLE_VALUE == gl_hDriverNP)
		{
			if(gl_display_offline_msg)
			{
				char msg[80];
				sprintf(msg, "HWMapNPMemory() - Using OFFLINE buffer.\nMAPMEM.SYS driver not loaded.");
				display_errormsg(msg);
			}

			gl_hDriverNP = NULL;	// make it NULL again for later IF statements
			AllocateOfflineNPBuffers(num_desired_bytes);
			*num_actual_bytes = gl_np_offline_region.region_size;
			*pVAddr = gl_np_offline_region.pStartOfRegion; 
			status = MAPMEM_NO_ERROR;
		}
		else
		{	// Request a chunk of nonpaged memory
			memset(&params, 0, sizeof(MAPMEM_PARAMS));
			params.num_desired_bytes = num_desired_bytes;

			error_return = DeviceIoControl(gl_hDriverNP,
							(DWORD) IOCTL_MAPMEM_MAP_NONPAGED_MEMORY,
							&params,
							sizeof(params),
							&params,			
							sizeof(params),
							&byte_count_returned,
							0);
			if( (error_return != 0) && (params.error_code == MAPMEM_NO_ERROR))
			{
				// Good return - successful. Get returned values
				status = params.error_code;
				*pVAddr = params.pVAddr;
				*num_actual_bytes = params.num_actual_bytes;
				g_np_memory_mapped = TRUE;
			}
			else
			{
				// Error occurred. Find out why and notify user.
				if(gl_display_offline_msg)
				{
					char msg[80];
					sprintf(msg, "HWMapNPMemory() - Using OFFLINE buffer.\nHWMapNPMemory() failed, OS error = x%x\nMAPMEM_STATUS error = x%x %s\n",
						GetLastError(), params.error_code, mapmem_error_msg[params.error_code]);
					display_errormsg(msg);
				}
				status = params.error_code;
				CloseHandle(gl_hDriverNP);

				gl_hDriverNP = NULL;
				AllocateOfflineNPBuffers(num_desired_bytes);
				*num_actual_bytes = gl_np_offline_region.region_size;
				*pVAddr = gl_np_offline_region.pStartOfRegion; 
			}
		}
		gl_NPMem_pVAddr = *pVAddr;
		gl_NPMem_bytes = *num_actual_bytes;

	}	// end of NP memory mapped
	return status;
}

///////////////////////////////////////////////////////////////////////
// Function:   HWUnmapNPMemory()
//
// Arguments:
//		void *pVAddr - virtual address that was previously mapped and
//					   returned to the user via a call to HWMapNPMemory().
//
// Return values:
//		MAPMEM_STATUS values defined in MAPMEM.H
//
// Description:   Issues a device I/O request to the kernel mode driver
//                to unmap the memory previously mapped. The pointer 
//				  passed to this function must be a valid nonpaged memory
//				  pointer that was obtained by calling HWMapNPMemory().
//
///////////////////////////////////////////////////////////////////////

MAPMEM_STATUS HWUnmapNPMemory(void *pVAddr)
{
	MAPMEM_STATUS status = MAPMEM_NO_ERROR;
	DWORD		  byte_count_returned;
	MAPMEM_PARAMS params;
	int			  error_return;

	// Don't unmap if we don't have it
	if(!HWIsNPMemoryMapped())
		return status;

	// Verify the VA address
	if(pVAddr != gl_NPMem_pVAddr)
	{
		MessageBox(NULL,"INVALID NP MEM VA ADDRESS!",NULL,MB_OK|MB_TOPMOST);
		return MAPMEM_VA_POINTER_NOT_FOUND;
	}

	// It's mapped but which way (offline or online)?  If the driver
	// handle is NULL then it's offline mode.  Otherwise, it's via the driver.
	if(gl_hDriverNP == NULL)
	{
		ReleaseOfflineNPBuffers();
	}
	else
	{
		// Remove the nonpaged memory from our virtual address space
		memset(&params, 0, sizeof(params));
		params.pVAddr = pVAddr;

		error_return = DeviceIoControl(gl_hDriverNP,
						(DWORD) IOCTL_MAPMEM_UNMAP_NONPAGED_MEMORY,
						&params,
						sizeof(params),
						&params,		
						sizeof(params),
						&byte_count_returned,
						0);
		if( (error_return != 0) && (params.error_code == MAPMEM_NO_ERROR))
		{
			// Good return - successful.
			status = MAPMEM_NO_ERROR;

			//Close the handle to the driver
			CloseHandle(gl_hDriverNP);
			gl_hDriverNP = NULL;
			g_np_memory_mapped = FALSE;
		}
		else
		{
			// Error occurred. Find out why and notify user.
//			Text_box box;
			char msg[80];

			sprintf(msg, "HWUnmapNPMemory() failed.\nNT error = x%x\nMAPMEM_STATUS error = x%x %s\n",
				GetLastError(), params.error_code, mapmem_error_msg[params.error_code]);
			display_errormsg(msg);

			status = params.error_code;
			CloseHandle(gl_hDriverNP);
			gl_hDriverNP = NULL;
			g_np_memory_mapped = FALSE;
		}
		gl_NPMem_pVAddr = NULL;
		gl_NPMem_bytes = 0;
	}

#ifndef PSG
	if ( hInstDLL ) {
		FreeLibrary(hInstDLL);
	}
#endif //PSG

	return status;
}

///////////////////////////////////////////////////////////////////////
// Function:   HWConfigureInterfaceCard()
//
// Arguments:	None
//
// Return values:
//		MAPMEM_STATUS values defined in MAPMEM.H
//
// Description:   Resets the Interface card and downloads the Altera chip.
//				  Only supported for PCI.
//
///////////////////////////////////////////////////////////////////////

int HWConfigureInterfaceCard(BOOL *isConfigured)
{
	BOOL		isSuccessful=FALSE;
	HANDLE		hTempDriver = NULL;
	DWORD		byte_count_returned;

	*isConfigured = FALSE;

	// HWMapMemory() should have been called before this function was called
	// and it would have setup the linkages to any other needed DLL's

	BOOL isPCICard = FALSE;

	if ( FALSE == HWIsPCIInterfaceCard(&isPCICard) ) {
		return(FALSE);
	} else if ( FALSE == isPCICard ) {
		return(TRUE);
	}

#ifndef PSG
	ASSERT(NULL != hInstDLL);
#endif

	// Open a connection to the Memory mapping driver
	hTempDriver = CreateFile("\\\\.\\MAPMEM",
						GENERIC_READ | GENERIC_WRITE,
						0,
						NULL,
						OPEN_EXISTING,
						FILE_ATTRIBUTE_NORMAL,
						NULL
						);

	if(INVALID_HANDLE_VALUE == hTempDriver)
	{
		// Error occurred. Find out why and notify user.
		char msg[80];

		hTempDriver = NULL;	// make it NULL again
		sprintf(msg, "HWConfigureInterfaceCard() failed.\nMAPMEM.SYS driver not loaded.\n");
		display_errormsg(msg);
		return(FALSE);
	}	// end if INVALID_HANDLE_VALUE

	if(hTempDriver != NULL)
	{
		// Request that the Interface Card be reset
		*isConfigured = DeviceIoControl(hTempDriver,
						(DWORD) IOCTL_MAPMEM_CONFIGURE_INTERFACE_CARD,
						NULL,
						0,
						NULL,			
						0,
						&byte_count_returned,
						0);
		if(*isConfigured)
		{
			// Good return - successful. Get returned values
			CloseHandle(hTempDriver);
			return(TRUE);
		}
		else
		{
			// Error occurred. Find out why and notify user.
			char msg[80];

			sprintf(msg, "HWConfigureInterfaceCard() failed.\nOS error = x%x\n",
				GetLastError());
			display_errormsg(msg);
			CloseHandle(hTempDriver);
			return(FALSE);
		}
	}

	return(FALSE);
}

///////////////////////////////////////////////////////////////////////
// Function:   HWIsPCIInterfaceCard()
//
// Arguments:
//		isPCICard	- pointer to a boolean value that will contain
//					  TRUE=PCI and FALSE=ISA
//
// Return values:
//		MAPMEM_STATUS values defined in MAPMEM.H
//
// Description:   Determines if the current interface card is PCI or not.
//
///////////////////////////////////////////////////////////////////////

int HWIsPCIInterfaceCard(BOOL *isPCICard)
{
	if ( HWIsMemoryMapped() )
	{	// If memory is already mapped then we can tell
		*isPCICard = g_isPCICard;
		return (TRUE);	//PSG PCI FIX 2/23/02
	}
	else
	{
		return (FALSE);	//PSG XP - if not mapped, then we don't know!
	}
}

//START PSG 1-29-03  
//		MDI fix, add way to find out if memory is mapped without
//		directly accessing pointers.
///////////////////////////////////////////////////////////////////////
// Function:   HWIsMemoryMapped()
//
// Return values:
//		TRUE the hardware registers are mapped OR a fake chunk of memory
//			has been allocated.
//		FALSE, no memory is available for hardware register access.
//
// Description:   Use this in place of directly accessing the 
//		pVirtualMemAddr[] values.  If it returns TRUE, then the 
//		inport()/outport() macros can be used without causing
//		an access violation.
//
///////////////////////////////////////////////////////////////////////

BOOL HWIsMemoryMapped(void)
{
	return g_hw_memory_mapped;
}

///////////////////////////////////////////////////////////////////////
// Function:   HWIsNPMemoryMapped()
//
// Return values:
//		TRUE NP memory is mapped OR a fake chunk of memory
//			has been allocated.
//		FALSE, no memory is available for access.
//
// Description:   Use this in place of directly accessing the 
//		g_np_memory_mapped flag.
//
///////////////////////////////////////////////////////////////////////

BOOL HWIsNPMemoryMapped(void)
{
	return g_np_memory_mapped;
}

///////////////////////////////////////////////////////////////////////
// Function:   HWIsInterfaceCardPresent()
//
// Return values:
//		TRUE the TMT/Credence Interface Card is in the PC and working.
//		FALSE, no Interface Card is available.
//
// Description:  This can be used to determine if emulation mode is
//		running.  If the memory is mapped i.e. HWIsMemoryMapped() returns
//		a TRUE and HWIsInterfaceCardPresent() returns a FALSE then 
//		a chunk of memory has been allocated for the hardware registers
//		but no actual hardware is present.
//
///////////////////////////////////////////////////////////////////////

BOOL HWIsInterfaceCardPresent(void)
{
	return g_hardware_present;
}

///////////////////////////////////////////////////////////////////////
// Function:   HWGetFirmwareVersion()
//
// Return values:
//		TRUE, version info is available.
//		FALSE, version info not available.
//
// Description:  This can be used to determine the revision and timestamp
//		(datecode) of the PCI Interface Card Firmware.
//
///////////////////////////////////////////////////////////////////////

BOOL HWGetFirmwareVersion(unsigned short& rev, unsigned short& timestamp)
{
	BOOL status = FALSE;

	if ( g_hw_memory_mapped ) {
		rev = pci_inport(PCI_REVISION);
		timestamp = pci_inport(PCI_DATE_CODE);
		status = TRUE;
	} else {
		rev = 0;
		timestamp = 0;
	}

	return(status);
}
//END

#endif
