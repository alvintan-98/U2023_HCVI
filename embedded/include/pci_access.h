/*
 * Macros to help debugging
 */
#ifndef _PCI_ACCESS_H_
#define _PCI_ACCESS_H_
typedef unsigned long DWORD, *PDWORD;
typedef void *PVOID;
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

enum { WD_DMA_PAGES = 256 };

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

// dwStatus returned values:
typedef enum {
    WD_STATUS_SUCCESS = 0x0L,
    WD_FAILED_KERNEL_MAPPING = 0x20000018L,
} WD_ERROR_CODES;

typedef struct
{
    KPTR pPhysicalAddr;   // Physical address of page.
    DWORD dwBytes;          // Size of page.
} WD_DMA_PAGE, WD_DMA_PAGE_V30;

typedef struct
{
    DWORD hDma;             // Handle of dma buffer.
    PVOID pUserAddr;        // Beginning of buffer.
    KPTR  pKernelAddr;      // Kernel mapping of kernel allocated buffer
    DWORD dwBytes;          // Size of buffer.
    DWORD dwOptions;        // Allocation options:
                            // DMA_KERNEL_BUFFER_ALLOC, DMA_KBUF_BELOW_16M, DMA_LARGE_BUFFER.
    DWORD dwPages;          // Number of pages in buffer.
    DWORD dwPad1;           // Reserved for internal use
    WD_DMA_PAGE Page[WD_DMA_PAGES];
} WD_DMA, WD_DMA_V30;

typedef struct    	 	      // G. Linschi Multiwave BT
{
    DWORD blockValid;         // Flag if this is a valid allocated memory.
    PVOID pUserAddr;          // Beginning of buffer.
    KPTR  pKernelAddr;        // Kernel mapping of kernel allocated buffer
    DWORD dwRequestBytes;     // Size of buffer requested by testprogram.
    KPTR  pPhysicalAddr;      // Physical address of page.
    DWORD dwAllocatedBytes;   // Real size of buffer
	DWORD dwDisableBtxferAddr;// Address the driver has to write to before freeing the buffer to disable transfer
} PCI_ACCESS_BTXFER;

typedef unsigned char BYTE;
typedef unsigned short int WORD;

typedef struct
{
    KPTR dwPort;       // IO port for transfer or kernel memory address.
    DWORD cmdTrans;    // Transfer command WD_TRANSFER_CMD.

    // Parameters used for string transfers:
    DWORD dwBytes;     // For string transfer.
    DWORD fAutoinc;    // Transfer from one port/address
                       // or use incremental range of addresses.
    DWORD dwOptions;   // Must be 0.
    union
    {
        BYTE Byte;     // Use for 8 bit transfer.
        WORD Word;     // Use for 16 bit transfer.
        DWORD Dword;   // Use for 32 bit transfer.
        BYTE Reserved[8];   //  Reserved do not use
        PVOID pBuffer; // Use for string transfer.
    } Data;
} WD_TRANSFER, WD_TRANSFER_V30;

typedef struct
{
  DWORD dwHeader;
  PVOID pData;
  DWORD dwSize;
} WD_IOCTL_HEADER;

#define WD_CTL_CODE(wFuncNum) wFuncNum
#define IOCTL_PCI_ACCESS_BTXFER_ALLOC     WD_CTL_CODE(0x906)   
#define IOCTL_WD_DMA_LOCK                 WD_CTL_CODE(0x901)
#define IOCTL_WD_DMA_UNLOCK               WD_CTL_CODE(0x902)
#define IOCTL_WD_TRANSFER                 WD_CTL_CODE(0x903)
#define IOCTL_PCI_ACCESS_GET_VERSION      WD_CTL_CODE(0x907)   

#undef PDEBUG             /* undef it, just in case */
#ifdef PCI_ACCESS_DEBUG
#  ifdef __KERNEL__
     /* This one if debugging is on, and kernel space */
#    define PDEBUG(fmt, args...) printk( KERN_INFO "PCI_ACCESS: " fmt, ## args)
#  else
     /* This one for user space */
#    define PDEBUG(fmt, args...) fprintf(stderr, fmt, ## args)
#  endif
#else
#  define PDEBUG(fmt, args...) /* not debugging: nothing */
#endif

#undef PDEBUGG
#define PDEBUGG(fmt, args...) /* nothing: it's a placeholder */

struct allocNode {
	unsigned int exist; /* indicator for pid existence */
	unsigned int pid;  /* process ID */
	unsigned int tgid;  /* process ID */
	unsigned char name[50];
	DWORD dwBytes; /* the size of the allocation */
	KPTR pKernelAddr; /* allocate kernel memory pointer */
	KPTR pPhysicalAddr;
	struct allocNode *next;
}addrNode;

#endif /*_PCI_ACCESS_H_*/
