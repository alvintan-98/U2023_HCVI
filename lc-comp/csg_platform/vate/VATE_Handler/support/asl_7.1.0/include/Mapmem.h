// File:		MAPMEM.H
// Revision:	Windows XP and Windows 2000
//
// Function:	Defines the interfaces between the memory mapping kernel driver
//				and the user mode application.
//
// Revision History:
// 07-May-04	psg	Convert to XP and Win2000; remove ISA support
// 03-Mar-05    gms Add Interface Firmware version support
// 16-May-08    Merge with Herakles
//				Added new virtual offline MapMemory support.
//				New functions "outport" and "inport"... are used now instead of macroses.
//				Remove global pointers g_pTestHead, g_pHandlerArea (they are local)


// NOTE:  PSG is for standalone utilities without access to Credence includes and libraries
#ifdef PSG
#define DEVELOP_CLASS
#define DEVELOP_API

#else
#ifdef DEVELOP_DLL
#define DEVELOP_CLASS	__declspec(dllexport)
#else
#ifndef MAPMEM_DRIVER_ONLY
#define DEVELOP_CLASS	__declspec(dllimport)
#else
#define DEVELOP_CLASS
#endif // MAPMEM_DRIVER_ONLY
#endif //DEVELOP_DLL
#endif //PSG

#ifndef MAPMEM_DRIVER_ONLY
#ifdef DEVELOP_DLL
#ifdef MAPMEM_INTERNAL
DEVELOP_CLASS char g_hw_memory_mapped = FALSE;		// Board memory already mapped into process
DEVELOP_CLASS char g_np_memory_mapped = FALSE;		// Non-paged memory mapped into process
DEVELOP_CLASS char g_hardware_present = FALSE;		// TMT hardware is connected
DEVELOP_CLASS BOOL g_isPCICard = FALSE;				// TRUE = PCI interface card
DEVELOP_CLASS unsigned char *g_pTestHead = NULL;	// pointer to start of test head region
DEVELOP_CLASS unsigned char *g_pHandlerArea = NULL;	// pointer to start of handler area
DEVELOP_CLASS unsigned char	*pVirtualMemAddr[3] = {NULL, NULL, NULL};	//PSG 10/2/02 for Bill
#else
extern "C" DEVELOP_CLASS char g_hw_memory_mapped;		// Board memory already mapped into process
extern "C" DEVELOP_CLASS char g_np_memory_mapped;		// Non-paged memory mapped into process space
extern "C" DEVELOP_CLASS char g_hardware_present;		// TMT hardware is connected
extern "C" DEVELOP_CLASS BOOL g_isPCICard;				// TRUE = PCI interface card
extern "C" DEVELOP_CLASS unsigned char *g_pTestHead;	// pointer to start of test head region
extern "C" DEVELOP_CLASS unsigned char *g_pHandlerArea;	// pointer to start of handler area
extern "C" DEVELOP_CLASS unsigned char	*pVirtualMemAddr[3];	//PSG 10/2/02 for Bill
#endif // MAPMEM_INTERNAL
#else
extern "C" DEVELOP_CLASS unsigned char *g_pTestHead;	// pointer to start of test head region
extern "C" DEVELOP_CLASS unsigned char *g_pHandlerArea;	// pointer to start of handler area
extern "C" DEVELOP_CLASS char g_hw_memory_mapped;		// Board memory already mapped into process
extern "C" DEVELOP_CLASS char g_np_memory_mapped;		// Non-paged memory mapped into process
extern "C" DEVELOP_CLASS char g_hardware_present;		// TMT hardware is connected
extern "C" DEVELOP_CLASS BOOL g_isPCICard;				// TRUE = PCI interface card
extern "C" DEVELOP_CLASS unsigned char	*pVirtualMemAddr[3];	//PSG 10/2/02 for Bill
#endif // DEVELOP_DLL
#endif // MAPMEM_DRIVER_ONLY

#ifndef INC_MAPMEM
#define INC_MAPMEM


//*********************************************************************
// IMPORTANT!!! Read this BEFORE making changes
//*********************************************************************
// NOTE: Can't get #ifdef (MAPMEM_DRIVER || MAPMEM_API) to work sooooooo
// the following defines mean:
//
//		MAPMEM_DRIVER_OR_API=1, used by either driver or HwMapMemory(), HwUnmapMemory() 
//		MAPMEM_DRIVER_ONLY=1, used by driver only
//		MAPMEM_API_ONLY=1, used by HwMapMemory() and HwUnmapMemory()



//*********************************************************************
// Definitions needed by everyone (Driver, API logic and user)
//*********************************************************************
// These are defined in BOARD.H but we don't want to include all that in DEVELOP.H
// TBD...One day it might make sense to move MAPMEM.CPP to the BOARD.DLL then this
// duplication could be eliminated. Could impact other projects
#define INTERFACE_CONFIGURED	0x5500

#define INTERFACE_ASLSYSTEM		0x0ab00


//*********************************************************************
// PCI Handler Area register definitions
//*********************************************************************
//PSG PCI FIX 2/23/02 - These two locations are the SAME on ISA but different on PCI - OUCH!
#define PCI_INTERFACE_SIGNATURE				0x0		// Equivalent to ISA location 0x330 INTERFACE_SIGNATURE
#define PCI_INTERFACE_RESET_ADDR			0x10	// Equivalent to ISA locaiton 0x330 SYSTEM_RESET or INTERFACE_RESET_ADDR
													// ..writing anything resets the testhead

#define PCI_HANDLER_IP						0x2		// Interface card handler input port
#define HANDLER_IP							0x2		//PSG 6-30-04

#define PCI_HANDLER_OP_1					0x2		// Interface card handler output port 1
#define HANDLER_OP_1						0x2		//PSG 6-30-04

#define PCI_HANDLER_OP_2					0x4		// Interface card handler output port 2
#define HANDLER_OP_2						0x4		//PSG 6-30-04

#define PCI_INTERFACE_CONTROL_REGISTER		0x6

// Counter counts up at 50nS per bit
// Therfore 1uS equals a count of 20
//
// Counter counts up and stops on roll-over to a count of zero
// Max Count of Counter approx 3.5 Mins
#define PCI_COUNTER_LOW						0x8
#define PCI_COUNTER_HIGH					0xA

#define PCI_COUNTER_RUNNING					0xC		// Returns TRUE if counter is still running
#define PCI_COUNTER_RUNNING_BIT				0x1		// Write 1 to bit starts count
													// Write 0 to bit stops count
													// Read of <COUNTER_RUNNING> bit tells status
#define PCI_RESET_COUNTER					0xE		// Any write resets counter

#define PCI_RESET_INDIVIDUAL_FLIP_FLOPS		0x12	// Individual F/F reset bits
#define PCI_RESET_FLIP_FLOP_1				0x01
#define PCI_RESET_FLIP_FLOP_2				0x02
#define PCI_RESET_FLIP_FLOP_3				0x04
#define PCI_RESET_FLIP_FLOP_4				0x08

// Interface Firmware version information
// Rev 3 = ISA only (no version or date code information available, firmware located in system\config\ntpci.rbf)
// Rev 4 = PCI only (no version or date code information available, firmware located in system\config\ntpci.rbf)
// Rev 5 = PCI only (2 version information registers were added, firmware located in windows\system32\aslpci.rbf)

#define PCI_REVISION                        0x14    // unsigned binary value, e.g. 0x05
#define PCI_DATE_CODE                       0x16    // firmware date code (y, m, dd) in hex

//*********************************************************************
// List of Interface Card types returned by MAPMEM.SYS via a call to HWGetInterfaceType()
//*********************************************************************
enum
{
	INTERFACE_TYPE_UNDEFINED,				// don't know what it is
	INTERFACE_TYPE_ISA_MANUAL_SWITCH,		// manual switch to go to memory mapping
	INTERFACE_TYPE_ISA_SOFTWARE_SWITCH,		// software switch to go to memory mapping
	INTERFACE_TYPE_PCI						// PCI interface card
};

// Error codes returned from MAPMEM driver as sub_error_code values
typedef enum _MAPMEM_STATUS
{
	MAPMEM_NO_ERROR,				// Success
	MAPMEM_NP_MAPPING_FAILED,		// Unable to map locked pages - mapping failed
	MAPMEM_NO_DRIVER,				// Cannot open handle to mapmem driver. Not loaded?
	MAPMEM_REQUEST_TOO_BIG,			// Number of bytes requested exceeds actual size
	MAPMEM_VA_POINTER_NOT_FOUND,	// Address to be unmapped is not valid
	MAPMEM_WRONG_MEMORY_TYPE,		// Address to be unmapped doesn't match the call:
									// ..HWUnmapMemory() needs to be I/O memory ptr
									// ..HWUnmapNPMemory() needs to be NP memory ptr
	MAPMEM_WRONG_PROCESS,			// Address to be unmapped belongs to another process
	MAPMEM_NO_MORE_ROOM,			// Too many processes have memory mapped. The table
									// ..containing the active mappings is full.
	MAPMEM_LAST_VALID_ERROR			// Just a place holder and convention
} MAPMEM_STATUS, *PMAPMEM_STATUS;


#ifdef PSG
// Just to resolve links
void mem_error();
#endif  //PSG
// END PSG

// Parameters to/from the MAPMEM driver
typedef struct
{
	LONG			num_desired_bytes;		// number of bytes wanted
	LONG			num_actual_bytes;		// number of bytes received
	void			*pVAddr;				// virt. address of start of memory
	MAPMEM_STATUS	error_code;				// used to expand on NT error returned
} MAPMEM_PARAMS, *PMAPMEM_PARAMS;

/*Interlock status. The newly added member should be equal to
the corresponding member of the same enum in ..\Asl_maint\System\Include\Mapmem.h,
..\Asl_nt\System\Include2\Mapmem_XP.h and ..\Asl_nt\System\Include2\USER_VATE.h files.*/
typedef enum {
	HV_IS_UNKNOWN,   // can't determine if High Voltage is enabled or disabled
	HV_IS_DISABLED,  // high voltage to LB/DUT is disabled
	HV_IS_ENABLED    // high voltage to LB/DUT is enabled
} HV_INTERLOCK_STATUS_e;
//

#ifndef MAPMEM_DRIVER_ONLY
// important externals imported to other dlls...

extern DEVELOP_CLASS BOOL  DetectPowerOnASLX(void);
extern DEVELOP_CLASS USHORT ReadRegister(UINT address, BOOL doPreRead);
extern DEVELOP_CLASS unsigned char ReadRegisterByte(UINT address, BOOL doPreRead);
extern DEVELOP_CLASS void WriteRegister(UINT address, USHORT data);
extern DEVELOP_CLASS void WriteRegisterByte(UINT address, unsigned char data);
extern DEVELOP_CLASS BOOL LoadIDriver();
extern DEVELOP_CLASS void PassiveConnectToDX(BOOL bOffLine);
extern DEVELOP_CLASS void SetXSubsystemOffline(void);
extern DEVELOP_CLASS BOOL IsHighVoltageEnabled(HV_INTERLOCK_STATUS_e& status);

// Functions to map/unmap testhead and handler IO ports
extern DEVELOP_CLASS int HWMapMemory();
extern DEVELOP_CLASS int X_HWMapMemory();
extern DEVELOP_CLASS int HWUnmapMemory();

// Function to determine type of interface card present
extern DEVELOP_CLASS int HWGetInterfaceType(unsigned long *interface_type);

// Functions to map/unmap non-paged pool to process virtual address space
extern DEVELOP_CLASS MAPMEM_STATUS HWMapNPMemory(void **pVAddr, LONG num_desired_bytes, LONG *num_actual_bytes);
extern DEVELOP_CLASS MAPMEM_STATUS HWUnmapNPMemory(void *pVAddr);

extern DEVELOP_CLASS int HWConfigureInterfaceCard(BOOL *isConfigured);
extern DEVELOP_CLASS int HWIsPCIInterfaceCard(BOOL *isPCICard);

extern DEVELOP_CLASS BOOL HWIsMemoryMapped(void);			//PSG 1-29-03 PCI port
extern DEVELOP_CLASS BOOL HWIsNPMemoryMapped(void);			//PSG XP
extern DEVELOP_CLASS BOOL HWIsInterfaceCardPresent(void);	//PSG 1-30-03 PCI port

extern DEVELOP_CLASS BOOL HWGetFirmwareVersion(unsigned short& rev, unsigned short& timestamp);

/////////////////////////////////////////////////////////////////////////////////////
// GENERAL INTERFACE CARD/TESTHEAD MACRO NOTES
//
// NOTE:  I added () around ALL arguments i.e. addr and val because if a user doesn't
// use them when passing the macro arguments, precedence rules may give the user unwanted
// values.  For example,
//
// pci_outport(PCI_COUNTER_HIGH, counter>>16)
//		was causing the counter to be masked with 0xFFFF THEN shifted 16 bits
//		which caused the high 16-bits of the counter to be set to zero instead
//		of the high 16-bit value.
/////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////
// HANDLER AND CONTROL REGISTER MACROS
//
// Use these PCI-only macros to access any of the following PCI registers because they
// are located in the handler region of the PCI Interface card.
//  PCI_INTERFACE_SIGNATURE				0x0		// Equivalent to ISA location 0x330 INTERFACE_SIGNATURE
//  PCI_INTERFACE_RESET_ADDR			0x10	// Equivalent to ISA location 0x330 SYSTEM_RESET or INTERFACE_RESET_ADDR
//
//  PCI_HANDLER_IP						0x2		// Interface card handler input port
//  PCI_HANDLER_OP_1					0x2		// Interface card handler output port 1
//  PCI_HANDLER_OP_2					0x4		// Interface card handler output port 2
//  PCI_INTERFACE_CONTROL_REGISTER		0x6
//
//  PCI_COUNTER_LOW						0x8
//  PCI_COUNTER_HIGH					0xA
//  PCI_COUNTER_RUNNING					0xC		 
//  PCI_COUNTER_RUNNING_BIT				0x1	 
//  PCI_RESET_COUNTER					0xE		
//  PCI_RESET_INDIVIDUAL_FLIP_FLOPS		0x12
//  PCI_RESET_FLIP_FLOP_1				0x01
//  PCI_RESET_FLIP_FLOP_2				0x02
//  PCI_RESET_FLIP_FLOP_3				0x04
//  PCI_RESET_FLIP_FLOP_4				0x08
//
// IMPORTANT!!!  Only 16-bit reads and writes should be used in this region..

extern DEVELOP_CLASS unsigned short pci_inport(unsigned short addr);
extern DEVELOP_CLASS void pci_outport(unsigned short addr, unsigned short val_16);
extern DEVELOP_CLASS unsigned short pci_inport_virt(unsigned short addr);
extern DEVELOP_CLASS void pci_outport_virt(unsigned short addr, unsigned short val_16);

/////////////////////////////////////////////////////////////////////////////////////
// TESTHEAD access functions
//
// These functions are used to access the Testhead region.  They expect 'addr' to be 
// a TESTHEAD address with the lower address byte in the range of 0x00-0x1F.  If
// the lower byte address is not in that range, it will still write/read whatever
// is out there.  No access violation will occur.

extern DEVELOP_CLASS unsigned short inport(unsigned short addr);
extern DEVELOP_CLASS unsigned char inportb(unsigned short addr);
extern DEVELOP_CLASS void outport(unsigned short addr, unsigned short val_16);
extern DEVELOP_CLASS void outportb(unsigned short addr, unsigned char val_8);
extern DEVELOP_CLASS unsigned short inport_virt(unsigned short addr);
extern DEVELOP_CLASS unsigned char inportb_virt(unsigned short addr);
extern DEVELOP_CLASS void outport_virt(unsigned short addr, unsigned short val_16);
extern DEVELOP_CLASS void outportb_virt(unsigned short addr, unsigned char val_8);

// These functions are used to access the boards' address space only.
extern DEVELOP_CLASS unsigned short board_inport(UINT addr);
extern DEVELOP_CLASS unsigned char board_inportb(UINT addr);
extern DEVELOP_CLASS void board_outport(UINT addr, unsigned short val_16);
extern DEVELOP_CLASS void board_outportb(UINT addr, unsigned char val_8);
extern DEVELOP_CLASS unsigned short board_inport_virt(UINT addr);
extern DEVELOP_CLASS unsigned char board_inportb_virt(UINT addr);
extern DEVELOP_CLASS void board_outport_virt(UINT addr, unsigned short val_16);
extern DEVELOP_CLASS void board_outportb_virt(UINT addr, unsigned char val_8);

// VATE must use this function to avoid crashes  
extern DEVELOP_CLASS BOOL IsVirtualMemoryInitialized();


#endif	// if not MAPMEM_DRIVER_ONLY

//*********************************************************************
// end of EVERYONES definitions
//*********************************************************************

//MAPMEM_STATUS DEVELOP_CLASS HWMapNPMemory(void **pVAddr, LONG num_desired_bytes, LONG *num_actual_bytes);
//MAPMEM_STATUS DEVELOP_CLASS HWUnmapNPMemory(void *pVAddr);

//*********************************************************************
// MAPMEM_DRIVER_OR_API Definitions
//		definitions needed by MAPMEM.C (kernel mode driver) or 
//		the API functions in MAPMEM.CPP
//*********************************************************************
#ifdef MAPMEM_DRIVER_OR_API
// Definitions and declarations used by the kernel mode driver and the interface
// routines that communicate with the driver

// Memory Mapped driver device name and symbolic link name
// used to create device and make available to the user
#define MAPMEM_DEVICE_NAME			(L"\\Device\\MapMem")
#define MAPMEM_SYMBOLIC_LINK_NAME	(L"\\DosDevices\\MAPMEM")	


// Define the various device type values.  Note that values used by Microsoft
// Corporation are in the range 0-32767, and 32768-65535 are reserved for use
// by customers.
#define FILE_DEVICE_MAPMEM  0x08888000

// Macro definition for defining IOCTL and FSCTL function control codes.  Note
// that function codes 0-2047 are reserved for Microsoft Corporation, and
// 2048-4095 are reserved for customers.
#define MAPMEM_IOCTL_INDEX  0x800

// Define our own private IOCTLs
#define IOCTL_MAPMEM_MAP_IO_PORTS				CTL_CODE(FILE_DEVICE_MAPMEM , \
                                                         MAPMEM_IOCTL_INDEX,  \
                                                         METHOD_BUFFERED,     \
                                                         FILE_ANY_ACCESS)

#define IOCTL_MAPMEM_UNMAP_IO_PORTS				CTL_CODE(FILE_DEVICE_MAPMEM,  \
                                                         MAPMEM_IOCTL_INDEX+1,\
                                                         METHOD_BUFFERED,     \
                                                         FILE_ANY_ACCESS)
// TRUE=PCI, FALSE=NO CARD, OFFLINE MODE
#define IOCTL_MAPMEM_IS_PCI_CARD				CTL_CODE(FILE_DEVICE_MAPMEM,  \
                                                         MAPMEM_IOCTL_INDEX+2,\
                                                         METHOD_BUFFERED,     \
                                                         FILE_ANY_ACCESS)

#define IOCTL_MAPMEM_MAP_NONPAGED_MEMORY		CTL_CODE(FILE_DEVICE_MAPMEM,  \
                                                         MAPMEM_IOCTL_INDEX+3,\
                                                         METHOD_BUFFERED,     \
                                                         FILE_ANY_ACCESS)

#define IOCTL_MAPMEM_UNMAP_NONPAGED_MEMORY		CTL_CODE(FILE_DEVICE_MAPMEM,  \
                                                         MAPMEM_IOCTL_INDEX+4,\
                                                         METHOD_BUFFERED,     \
                                                         FILE_ANY_ACCESS)

#define IOCTL_MAPMEM_RESET_INTERFACE_CARD		CTL_CODE(FILE_DEVICE_MAPMEM, \
                                                         MAPMEM_IOCTL_INDEX+5,\
                                                         METHOD_BUFFERED,     \
                                                         FILE_ANY_ACCESS)

#define IOCTL_MAPMEM_CONFIGURE_INTERFACE_CARD	CTL_CODE(FILE_DEVICE_MAPMEM, \
                                                         MAPMEM_IOCTL_INDEX+6,\
                                                         METHOD_BUFFERED,     \
                                                         FILE_ANY_ACCESS)

#define IOCTL_MAPMEM_DUMP_PCI_DATA				CTL_CODE(FILE_DEVICE_MAPMEM, \
                                                         MAPMEM_IOCTL_INDEX+7,\
                                                         METHOD_BUFFERED,     \
                                                         FILE_ANY_ACCESS)


#endif	// MAPMEM_DRIVER_OR_API
//*********************************************************************
// end of MAPMEM_DRIVER_OR_API definitions
//*********************************************************************


#endif INC_MAPMEM