/*
 * W i n D r i v e r
 * =================
 *
 * Header file for Windows 95/98/ME/NT/NTE/Win2000/WinXP/WinCE/Linux/Solaris/VxWorks.
 * FOR DETAILS ON THE WinDriver FUNCTIONS, PLEASE SEE THE WinDriver MANUAL
 * OR INCLUDED HELP FILES.
 *
 * This file may not be distributed -- it may only be used for development
 * or evaluation purposes. (see \WinDriver\docs\license.txt for details).
 *
 * Web site: http://www.jungo.com
 * Email:    support@jungo.com
 *
 * (C) Jungo 1997 - 2003
 */
#ifndef _WINDRVR_H_
#define _WINDRVR_H_
#if defined(__cplusplus)
    extern "C" {
#endif

enum { // Imported from p9656_lib.h to reduce dependencies
    P9656_DMRR      = 0x1c,
    P9656_DMLBAM    = 0x20,
    P9656_DMLBAI    = 0x24,
    P9656_DMPBAM    = 0x28,
    P9656_MBOX6     = 0x58,
    P9656_INTCSR    = 0x68,
    P9656_CNTRL     = 0x6c,
    P9656_PCIHIDR   = 0x70,
    P9656_DMAMODE   = 0x80,
    P9656_DMAPADR   = 0x84,
    P9656_DMALADR   = 0x88,
    P9656_DMASIZ    = 0x8c,
    P9656_DMADPR    = 0x90,
    P9656_DMACSR    = 0xa8,
    P9656_DMATHR    = 0xb0
};
// these lines break standard VxWorks builds. remove the -asni flag from the
// compiler flags (from the makefile or the Tornado IDE) to compile WinDriver
// related source code.

#if !defined(UNIX) && (defined(LINUX) || defined(SOLARIS) || defined(VXWORKS))
    #define UNIX
#endif

#if !defined(x86) && ( defined(LINUX) || (defined(WIN32) && !defined(WINCE) && !defined(_ALPHA_) ))
    #define x86
#endif

#if defined(_KERNEL) && !defined(__KERNEL__)
    #define __KERNEL__
#endif

#if defined( __KERNEL__) && !defined(_KERNEL)
    #define _KERNEL
#endif

#if defined(UNIX)
    #if !defined(__P_TYPES__)
        #if !defined(VXWORKS)
            typedef void VOID;
            typedef unsigned char UCHAR;
            typedef unsigned short USHORT;
            typedef unsigned int UINT;
            typedef unsigned long ULONG;
            typedef ULONG BOOL;
        #endif
        typedef void *PVOID;
        typedef unsigned char *PBYTE;
        typedef char CHAR;
        typedef char *PCHAR;
        typedef unsigned short *PWORD;
        typedef unsigned int DWORD, *PDWORD;
        typedef PVOID HANDLE;
    #endif

    #if !defined(__KERNEL__)
        #include <string.h>
        #include <ctype.h>
        #include <stdlib.h>
    #endif
    #define TRUE 1
    #define FALSE 0
    #define __cdecl
    #define WINAPI

    #if defined(__KERNEL__)
        #if defined(LINUX)
            #include <linux/types.h>
            #include <linux/string.h>
        #endif
    #else
        #include <unistd.h>
        #if defined(LINUX)
                #include <sys/ioctl.h> /* for BSD ioctl() */
            #include <unistd.h>
        #else
            #include <unistd.h> /* for SVR4 ioctl()*/
        #endif
        #if defined(VXWORKS)
            #include <vxWorks.h>
            #undef SPARC /* defined in vxworks.h */
            #include <string.h>
            #include <memLib.h>
            #include <stdlib.h>
            #include <taskLib.h>
            #include <ioLib.h>
            #include <iosLib.h>
            #include <taskLib.h>
            #include <semLib.h>
            #include <timers.h>
        #endif
        #include <sys/types.h>
        #include <sys/stat.h>
        #include <fcntl.h>
    #endif
#endif

#if !defined(_WINDEF_)
    typedef unsigned char BYTE;
    typedef unsigned short int WORD;
#endif
#define KPTR DWORD

typedef enum
{
    CMD_NONE = 0,       // No command
    CMD_END = 1,        // End command

    RP_BYTE = 10,       // Read port byte
    RP_WORD = 11,       // Read port word
    RP_DWORD = 12,      // Read port dword
    WP_BYTE = 13,       // Write port byte
    WP_WORD = 14,       // Write port word
    WP_DWORD = 15,      // Write port dword

    RP_SBYTE = 20,      // Read port string byte
    RP_SWORD = 21,      // Read port string word
    RP_SDWORD = 22,     // Read port string dword
    WP_SBYTE = 23,      // Write port string byte
    WP_SWORD = 24,      // Write port string word
    WP_SDWORD = 25,     // Write port string dword

    RM_BYTE = 30,       // Read memory byte
    RM_WORD = 31,       // Read memory word
    RM_DWORD = 32,      // Read memory dword
    WM_BYTE = 33,       // Write memory byte
    WM_WORD = 34,       // Write memory word
    WM_DWORD = 35,      // Write memory dword

    RM_SBYTE = 40,      // Read memory string byte
    RM_SWORD = 41,      // Read memory string word
    RM_SDWORD = 42,     // Read memory string dword
    WM_SBYTE = 43,      // Write memory string byte
    WM_SWORD = 44,      // Write memory string word
    WM_SDWORD = 45,     // Write memory string dword
    RM_SQWORD = 46,     // Read memory string quad word
    WM_SQWORD = 47,     // Write memory string quad word
} WD_TRANSFER_CMD;

enum { WD_DMA_PAGES = 1 };

enum {
    DMA_KERNEL_BUFFER_ALLOC = 1, // The system allocates a contiguous buffer.
                          // The user does not need to supply linear_address.
    DMA_KBUF_BELOW_16M = 2, // If DMA_KERNEL_BUFFER_ALLOC if used,
                          // this will make sure it is under 16M.
    DMA_LARGE_BUFFER = 4, // If DMA_LARGE_BUFFER is used,
                          // the maximum number of pages are dwPages, and not
                          // WD_DMA_PAGES. If you lock a user buffer (not a kernel
                          // allocated buffer) that is larger than 1MB, then use this
                          // option and allocate memory for pages.
    DMA_ALLOW_CACHE = 8,  // allow caching of the memory for contiguous memory 
                          // allocation on Windows NT/2k/XP (not recommended!)
};

typedef struct
{
    DWORD pPhysicalAddr;   // Physical address of page.
    DWORD dwBytes;          // Size of page.
} WD_DMA_PAGE;

typedef struct
{
    DWORD hDma;             // Handle of dma buffer.
    PVOID pUserAddr;        // Beginning of user buffer.
    DWORD pKernelAddr;      // Kernel mapping of kernel allocated buffer. Can be 32 bit since we limit physical addresses due to DMD instrument limitations.
    DWORD dwBytes;          // Size of buffer.
    DWORD dwOptions;        // Allocation options:
                            // DMA_KERNEL_BUFFER_ALLOC, DMA_KBUF_BELOW_16M, DMA_LARGE_BUFFER.
    DWORD dwPages;          // Number of pages in buffer.
    DWORD dwPad1;           // Reserved for internal use
    WD_DMA_PAGE Page[WD_DMA_PAGES];
} WD_DMA;


#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
typedef struct
{
    DWORD hDma;             // Handle of dma buffer.
    DWORD pUserAddr;        // Beginning of user buffer. Defined as 32 bit for compatibility with 32 bit apps
    DWORD pKernelAddr;      // Kernel mapping of kernel allocated buffer. Can be 32 bit since we limit physical addresses due to DMD instrument limitations.
    DWORD dwBytes;          // Size of buffer.
    DWORD dwOptions;        // Allocation options:
                            // DMA_KERNEL_BUFFER_ALLOC, DMA_KBUF_BELOW_16M, DMA_LARGE_BUFFER.
    DWORD dwPages;          // Number of pages in buffer.
    DWORD dwPad1;           // Reserved for internal use
    WD_DMA_PAGE Page[WD_DMA_PAGES];
} WD_DMA_32;
#endif

typedef struct    	 	      // G. Linschi Multiwave BT
{
    DWORD blockValid;         // Flag if this is a valid allocated memory.
    DWORD pUserAddr;          // Beginning of buffer. (no longer used)
    DWORD pKernelAddr;        // Kernel mapping of kernel allocated buffer (no longer used)
    DWORD dwRequestBytes;     // Size of buffer requested by testprogram.
    DWORD pPhysicalAddr;      // Physical address of page.
    DWORD dwAllocatedBytes;   // Real size of buffer
    DWORD dwDisableBtxferAddr;// Address the driver has to write to before freeing the buffer to disable transfer
} PCI_ACCESS_BTXFER;

// dwStatus returned values:
typedef enum {
    WD_STATUS_SUCCESS = 0x0L,
    WD_FAILED_KERNEL_MAPPING = 0x20000018L
} WD_ERROR_CODES;
#ifndef BZERO
    #define BZERO(buf) memset(&(buf), 0, sizeof(buf))
#endif

#ifndef INVALID_HANDLE_VALUE
    #define INVALID_HANDLE_VALUE ((HANDLE)(-1))
#endif

#ifndef CTL_CODE
    #define CTL_CODE(DeviceType, Function, Method, Access) ( \
        ((DeviceType)<<16) | ((Access)<<14) | ((Function)<<2) | (Method) \
    )

    #define METHOD_BUFFERED   0
    #define METHOD_IN_DIRECT  1
    #define METHOD_OUT_DIRECT 2
    #define METHOD_NEITHER    3
    #define FILE_ANY_ACCESS   0
    #define FILE_READ_ACCESS  1    // file & pipe
    #define FILE_WRITE_ACCESS 2    // file & pipe
#endif

#if defined(UNIX)
    #define WD_CTL_CODE(wFuncNum) wFuncNum
#else
    // Device type
    #define WD_TYPE 38200
    #define WD_CTL_CODE(wFuncNum) ((DWORD) CTL_CODE( WD_TYPE, wFuncNum, METHOD_NEITHER, FILE_ANY_ACCESS))
#endif
// WinDriver function IOCTL calls.  For details on the WinDriver functions,
// see the WinDriver manual or included help files.

#define IOCTL_WD_DMA_LOCK                 WD_CTL_CODE(0x901)
#define IOCTL_WD_DMA_UNLOCK               WD_CTL_CODE(0x902)
#define IOCTL_WD_TRANSFER                 WD_CTL_CODE(0x903)
#define IOCTL_WD_MULTI_TRANSFER           WD_CTL_CODE(0x904)

#define IOCTL_PCI_ACCESS_BTXFER_ALLOC     WD_CTL_CODE(0x906)   
#define IOCTL_PCI_ACCESS_GET_VERSION      WD_CTL_CODE(0x907)   
#define IOCTL_PCI_ACCESS_BTXFER_CPUTOK    WD_CTL_CODE(0x908)   
#define IOCTL_PCI_ACCESS_BTXFER_CPKTOU    WD_CTL_CODE(0x909)   


#define IOCTL_WD_PCI_SCAN_CARDS           WD_CTL_CODE(0x90e)
#define IOCTL_WD_PCI_GET_CARD_INFO        WD_CTL_CODE(0x90f)
#define IOCTL_WD_VERSION                  WD_CTL_CODE(0x910)
#define IOCTL_WD_PCI_CONFIG_DUMP          WD_CTL_CODE(0x91a)
#define IOCTL_WD_KERNEL_PLUGIN_OPEN       WD_CTL_CODE(0x91b)
#define IOCTL_WD_KERNEL_PLUGIN_CLOSE      WD_CTL_CODE(0x91c)
#define IOCTL_WD_KERNEL_PLUGIN_CALL       WD_CTL_CODE(0x91d)
#define IOCTL_WD_INT_ENABLE               WD_CTL_CODE(0x91e)
#define IOCTL_WD_INT_DISABLE              WD_CTL_CODE(0x91f)
#define IOCTL_WD_INT_COUNT                WD_CTL_CODE(0x920)
#define IOCTL_WD_ISAPNP_SCAN_CARDS        WD_CTL_CODE(0x924)
#define IOCTL_WD_ISAPNP_CONFIG_DUMP       WD_CTL_CODE(0x926)
#define IOCTL_WD_SLEEP                    WD_CTL_CODE(0x927)
#define IOCTL_WD_DEBUG                    WD_CTL_CODE(0x928)
#define IOCTL_WD_DEBUG_DUMP               WD_CTL_CODE(0x929)
#define IOCTL_WD_CARD_UNREGISTER          WD_CTL_CODE(0x92b)
#define IOCTL_WD_ISAPNP_GET_CARD_INFO     WD_CTL_CODE(0x92d)
#define IOCTL_WD_PCMCIA_SCAN_CARDS        WD_CTL_CODE(0x92f)
#define IOCTL_WD_PCMCIA_GET_CARD_INFO     WD_CTL_CODE(0x930)
#define IOCTL_WD_PCMCIA_CONFIG_DUMP       WD_CTL_CODE(0x931)
#define IOCTL_WD_CARD_REGISTER            WD_CTL_CODE(0x97d)
#define IOCTL_WD_INT_WAIT                 WD_CTL_CODE(0x94b)
#define IOCTL_WD_LICENSE                  WD_CTL_CODE(0x952)
#define IOCTL_WD_USB_RESET_PIPE           WD_CTL_CODE(0x971)
#define IOCTL_WD_USB_RESET_DEVICE         WD_CTL_CODE(0x93f)
#define IOCTL_WD_USB_SCAN_DEVICES         WD_CTL_CODE(0x969)
#define IOCTL_WD_USB_TRANSFER             WD_CTL_CODE(0x967)
#define IOCTL_WD_USB_DEVICE_REGISTER      WD_CTL_CODE(0x968)
#define IOCTL_WD_USB_DEVICE_UNREGISTER    WD_CTL_CODE(0x970)
#define IOCTL_WD_USB_GET_CONFIGURATION    WD_CTL_CODE(0x974)
#define IOCTL_WD_EVENT_REGISTER           WD_CTL_CODE(0x986)
#define IOCTL_WD_EVENT_UNREGISTER         WD_CTL_CODE(0x987)
#define IOCTL_WD_EVENT_PULL               WD_CTL_CODE(0x988)
#define IOCTL_WD_EVENT_SEND               WD_CTL_CODE(0x989)
#define IOCTL_WD_DEBUG_ADD                WD_CTL_CODE(0x964)
#define IOCTL_WD_USB_RESET_DEVICEEX       WD_CTL_CODE(0x973)
#define IOCTL_WD_USAGE                    WD_CTL_CODE(0x976)
#define IOCTL_WDU_GET_DEVICE_DATA         WD_CTL_CODE(0x980)
#define IOCTL_WDU_SET_INTERFACE           WD_CTL_CODE(0x981)
#define IOCTL_WDU_RESET_PIPE              WD_CTL_CODE(0x982)
#define IOCTL_WDU_TRANSFER                WD_CTL_CODE(0x983)
#define IOCTL_WDU_HALT_TRANSFER           WD_CTL_CODE(0x985)

#if defined(UNIX)
    typedef struct
    {
        DWORD dwHeader;
        void *pData;
        DWORD dwSize;
    } WD_IOCTL_HEADER;

#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
    typedef struct
    {
        DWORD dwHeader;
        DWORD pData;
        DWORD dwSize;
    } WD_IOCTL_HEADER_32;
#endif

    enum { WD_IOCTL_HEADER_CODE = 0xa410b413 };
#endif

#ifdef __cplusplus
}
#endif

#endif

