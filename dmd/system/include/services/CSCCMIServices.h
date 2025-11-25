#ifndef CSCCMIServices_h_included
#define CSCCMIServices_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       CSCCMIServices.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        03/03/2008 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Package of functions for getting Diamond tester 
//                  information.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           03/03/2008
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//  Date:           05/05/2008
//  Author:         Armen Margaryan
//  Comment:        Added the following functions to retrieve arrays of present 
//                  chassis and slots:
//                  csc_cmiGetChassisNumMax
//                  csc_cmiGetSlotsNumMax
//                  csc_cmiGetChassis
//                  csc_cmiGetSlots
//
//  Date:           05/19/2008
//  Author:         Lisa Wang
//  Comment:        Added the following function
//                  csc_cmiIsBPMStar
//
//  Date:           05/20/2008
//  Author:         Armen Margaryan
//  Comment:        Added the following functions to retrieve BPM/THMB info:
//                  csc_cmiGetOddBoardPartNumber
//                  csc_cmiGetOddBoardSerialNumber
//                  csc_cmiGetOddBoardVersionNumber
//                  csc_cmiGetOddBoardRevisionNumber
//                  csc_cmiGetOddBoardType
//-----------------------------------------------------------------------------

#ifdef __cplusplus
extern "C"
{
#endif

/**
* Deallocates a string previously allocated by functions of this library.
*
* @param    pszString pointer to string, previously allocated by functions of 
*           this library, see the note below.
*
* @note     All functions of this library that return char*, internally 
*           allocate a memory buffer using malloc() function, therefore this  
*           memory should be deallocated using this function to avoid memory 
*           leaks.
*/
void csc_cmiFreeString(char* pszString);

/**
* Gets the name of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the host computer name, or
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetHostName();

/**
* Gets the OS kernel version of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the OS kernel version, or
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetKernelVersion();

/**
* Gets the OS version of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the OS version, or
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetOSVersion();

/**
* Gets the Diamond software version.
*
* @return   Pointer to the string, representing the Diamond software version, 
*           or NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetDMDVersion();

/**
* Gets the CPU speed of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the CPU speed, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetCPUSpeed();

/**
* Gets the CPU cache size of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the CPU cache size, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetCacheSize();

/**
* Gets the RAM total size of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the RAM total size, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetMemorySizeTotal();

/**
* Gets the RAM free size of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the RAM free size, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetMemorySizeFree();

/**
* Gets the Swap file total size of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the Swap file total size, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetSwapSizeTotal();

/**
* Gets the Swap file free size of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the Swap file free size, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetSwapSizeFree();

/**
* Gets the Disk total size of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the Disk total size, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetDiskSizeTotal();

/**
* Gets the Disk free size of the Diamond tester host computer.
*
* @return   Pointer to the string, representing the Disk free size, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetDiskSizeFree();

/**
* Sets the board information.
*
* @note     This function should be used before any "getting" any tester 
*           information.
*/
void csc_cmiSetBoardInfo();

/**
* Gets the Tester mode.
*
* @return   Pointer to the string, representing the current tester mode
*/
const char* csc_cmiGetTesterMode();

/**
* Gets the THMB Version of the Diamond tester.
*
* @return   Pointer to the string, representing the THMB Version, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetTHMBVersion();

/**
* Gets the DMC Version of the Diamond tester.
*
* @return   Pointer to the string, representing the DMC Version, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetDMCVersion();

/**
* Gets the number of chassis of the Diamond tester.
*
* @return   number of chassis of the Diamond tester.
*/
unsigned int csc_cmiGetChassisNum();

/**
* Gets the chassis BPM Version of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @return   Pointer to the string, representing the BPM Version of chassis, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetBPMVersion(unsigned int chassis);

/**
* Gets the chassis's slots number of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @return   number of chassis's slots.
*/
unsigned int csc_cmiGetSlotsNum(unsigned int chassis);

/**
* Gets the board id of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   the board id.
*/
unsigned int csc_cmiGetBoardID(unsigned int chassis, unsigned int slot);

/**
* Gets the board name of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   Pointer to the string, representing the board name, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetBoardName(unsigned int chassis, unsigned int slot);

/**
* Gets the board version of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   the board version.
*/
unsigned int csc_cmiGetBoardVersion(unsigned int chassis, unsigned int slot);

/**
* Gets the board revision number of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   the board revision number.
*/
unsigned int csc_cmiGetBoardRevision(unsigned int chassis, unsigned int slot);

/**
* Gets the board device id of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   the board device id.
*/
unsigned int csc_cmiGetBoardDeviceID(unsigned int chassis, unsigned int slot);

/**
* Gets the board part number of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   Pointer to the string, representing the board part number, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetBoardPartNumber(unsigned int chassis, unsigned int slot);

/**
* Gets the board vendor id of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   the board vendor id.
*/
unsigned int csc_cmiGetBoardVendorID(unsigned int chassis, unsigned int slot);

/**
* Gets the board serial number of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   Pointer to the string, representing the board serial number, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetBoardSerialNumber(unsigned int chassis, unsigned int slot);

/**
* Gets the number of FPGAs per a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @return   the number of FPGAs.
*/
unsigned int csc_cmiGetBoardFPGAsNum(unsigned int chassis, unsigned int slot);

/**
* Gets the board FPGA name of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @param    fpga the fpga number.
*
* @return   Pointer to the string, representing the board FPGA name, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetBoardFPGAName(unsigned int chassis, unsigned int slot, 
    unsigned int fpga);

/**
* Gets the board FPGA revision of a chassis's slot of the Diamond tester.
*
* @param    chassis the chassis number.
*
* @param    slot the slot number.
*
* @param    fpga the fpga number.
*
* @return   Pointer to the string, representing the board FPGA revision, or 
*           NULL if there is insufficient memory available.
*
* @note     Use the csc_cmiFreeString() to deallocate a string, allocated 
*           internally by this function when the string is not needed anymore.
*/
char* csc_cmiGetBoardFPGARevision(unsigned int chassis, unsigned int slot, 
    unsigned int fpga);

/**
* Gets the maximum number of chassis of the Diamond tester.
*
* @return   maximum number of chassis of the Diamond tester.
*/
const unsigned int csc_cmiGetChassisNumMax();

/**
* Gets the maximum number of chassis's slots of the Diamond tester.
*
* @return   maximum number of chassis's slots.
*/
const unsigned int csc_cmiGetSlotsNumMax();
    
/**
* Gets the array of present and absent chassis of Diamond tester. 
* If a chassis is present, the appropriate n-th element of array 
* is set.
*
* @return   array of booleans representing the presence/absence of chassis 
*           of Diamond tester. 
*
* @note     Call of this function simultaneously from multiple threads should 
*           properly synchronized because this function uses a static buffer 
*           internally. 
*           The size of array returned by this function is constant and can 
*           be determined through csc_cmiGetChassisNumMax(). 
*/
const bool* csc_cmiGetChassis();

/**
* Gets the array of present and absent slots of chassis of Diamond tester. 
* If a slot is present, the appropriate n-th element of array is set.
*
* @return   array of booleans representing the presence/absence of slots. 
*
* @note     Call of this function simultaneously from multiple threads should 
*           properly synchronized because this function uses a static buffer 
*           internally. 
*           The size of array returned by this function is constant and can 
*           be determined through csc_cmiGetSlotsNumMax(). 
*/
const bool* csc_cmiGetSlots(unsigned int chassis);

/**
* Checks if BPM is star
*
* @return   true if BPM is star, false otherwise
*/
bool csc_cmiIsBPMStar();

/**
* Gets the part number of BPM/THMB.
*
* @param    instId a number that is used to identify the read/write instrument.
* 		    instId  =  0	Module 0 BPM
* 		    instId  =  1	Module 1 BPM
* 		    instId  =  2	Module 2 BPM
* 		    instId  =  3	Module 3 BPM
*
* @param    partNumber pointer to zero terminated string containing the part
*           number. The caller of this function should allocate a buffer of 
*           max 17 characters long (including space for terminating 0 char). 
*           If function returns false, then the string is empty.
*
* @return   true if part number has been successfully retrieved, 
*           false otherwise.
*/
bool csc_cmiGetOddBoardPartNumber(unsigned int instNum,  char* partNumber);

/**
* Gets the serial number of BPM/THMB.
*
* @param    instId a number that is used to identify the read/write instrument.
* 		    instId  =  0	Module 0 BPM
* 		    instId  =  1	Module 1 BPM
* 		    instId  =  2	Module 2 BPM
* 		    instId  =  3	Module 3 BPM
*
* @param    serialNumber pointer to zero terminated string containing the serial 
*           number. The caller of this function should allocate a buffer of 
*           max 17 characters long (including space for terminating 0 char). 
*           If function returns false, then the string is empty.
*
* @return   true if serial number has been successfully retrieved, 
*           false otherwise.
*/
bool csc_cmiGetOddBoardSerialNumber(unsigned int instId,  char* serialNumber);

/**
* Gets the version number of BPM/THMB.
*
* @param    instId a number that is used to identify the read/write instrument.
* 		    instId  =  0	Module 0 BPM
* 		    instId  =  1	Module 1 BPM
* 		    instId  =  2	Module 2 BPM
* 		    instId  =  3	Module 3 BPM
*
* @param    ver a reference to unsigend int containing the version number.
*
* @return   true if version number has been successfully retrieved, 
*           false otherwise.
*/
bool csc_cmiGetOddBoardVersionNumber(unsigned int instId,  unsigned int& ver);

/**
* Gets the revision number of BPM/THMB.
*
* @param    instId a number that is used to identify the read/write instrument.
* 		    instId  =  0	Module 0 BPM
* 		    instId  =  1	Module 1 BPM
* 		    instId  =  2	Module 2 BPM
* 		    instId  =  3	Module 3 BPM
*
* @param    rev a reference to unsigend int containing the revision number.
*
* @return   true if revision number has been successfully retrieved, 
*           false otherwise.
*/
bool csc_cmiGetOddBoardRevisionNumber(unsigned int instId,  unsigned int& rev);

/**
* Gets the board type of BPM/THMB.
*
* @param    instId a number that is used to identify the read/write instrument.
* 		    instId  =  0	Module 0 BPM
* 		    instId  =  1	Module 1 BPM
* 		    instId  =  2	Module 2 BPM
* 		    instId  =  3	Module 3 BPM
*
* @param    type a reference to unsigend int containing the board type.
*
* @return   true if board type has been successfully retrieved, 
*           false otherwise.
*/
bool csc_cmiGetOddBoardType(unsigned int instId,  unsigned int& type);

/**
* close device drivers
*/
void csc_cmiCloseDeviceDrivers();

#ifdef __cplusplus
}; //extern "C"
#endif

#endif // #ifndef CSCCMIServices_h_included
