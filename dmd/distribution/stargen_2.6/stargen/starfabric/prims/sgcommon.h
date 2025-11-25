#ifndef __SGCOMMON_H__
#define __SGCOMMON_H__
/*
 * @STARGEN_COPYRIGHT@
 */
/*
 * @(#)$RCSfile: sgcommon.h,v $ $Revision: 1.18 $ (StarGen) $Date: 2004/07/14 19:33:33 $
 */

typedef unsigned char      U8;
typedef unsigned short     U16;
typedef unsigned int       U32;
typedef unsigned char*     PU8;
typedef unsigned short*    PU16;
typedef unsigned int*      PU32;
typedef signed char        S8;
typedef signed short       S16;
typedef signed int         S32;
typedef signed char*       PS8;
typedef signed short*      PS16;
typedef signed int*        PS32;

/* if using native 64-bit compiler, long == 64-bits */
#ifdef _arch64_
typedef unsigned long  U64;
typedef unsigned long* PU64;
typedef signed long    S64;
typedef signed long*    PS64;
#else   /* 32-bit, GNU-C accepts long-long as 64-bit variable */
#ifdef  _MSC_VER    /* MSVC compiler uses __int64, not long long */
typedef unsigned __int64 U64;
typedef unsigned __int64* PU64;
typedef signed __int64    S64;
typedef signed __int64*    PS64;
#else
typedef unsigned long long  U64;
typedef unsigned long long* PU64;
typedef signed long long    S64;
typedef signed long long*    PS64;
#endif
#endif

#define MAKE_TAG(b,d,f) (U32)(((U32)b<<16)|((U32)d<<11)|((U32)f<<8))
#define GET_BUS(t)      (U8)(((U32)t>>16) & 0xFF)
#define GET_DEVICE(t)   (U8) (((U32)t>>11) & 0x1F)
#define GET_FUNC(t)     (U8) (((U32)t>>8) & 0x7)
#define MSG_SUCCESS 0
#define MSG_FAILURE 1
#define xTRUE 1
#define xFALSE 0
#define SG_TRUE 1
#define SG_FALSE 0

      
/* Linux kernel specific includes and macros */
#undef MODE_FOUND 
#if (defined(_LINUX_) || defined(Linux) || defined(LINUX)) && defined(__KERNEL__)
#include <linux/kernel.h>       /* for printk */
#include <linux/slab.h>         /* for malloc, free */
#include <linux/types.h>
#include <linux/string.h>               /* for memset */
#include <linux/version.h>
#if (LINUX_VERSION_CODE < KERNEL_VERSION(3,0,0))
#include <asm/system.h>
#endif
#include <linux/delay.h>        /* for polling delay loops */
#include <asm/io.h>
#include <linux/version.h> 
#define SG_DELAY(Msec)     mdelay(Msec)
#define SG_PRINT           printk
#ifdef SHOW_MEMORY_USAGE
#define SG_MALLOC_INTERNAL(Size,Mtype) sg_watch_malloc(Size,Mtype)  
#define SG_FREE(Addr,Size) sg_watch_free(Addr,Size); SG_PRINT(",[f:%s,l:%d]\n",__FILE__,__LINE__);
#define SG_MALLOC_DEBUG(Size,Mtype) kmalloc(Size,GFP_KERNEL)  
#define SG_FREE_DEBUG(Addr,Size)  kfree(Addr)
#else
#define SG_MALLOC_INTERNAL(Size,Mtype)    kmalloc(Size,GFP_KERNEL)
#define SG_FREE(Addr,Size) kfree(Addr)
#endif
#define SG_MEMSET(Address,Value,Bytes) memset(Address,Value,Bytes)
#define SG_MEMCPY(To, From, Bytes) memcpy(To, From, Bytes)
/* note: make virtual mapping request a multiple of 4k pages to be safe */
#define SG_VA_PAGE_SIZE ((U64)0x1000)
#define SG_MAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)       \
         if (Size & (SG_VA_PAGE_SIZE -1)) Size = ((Size + SG_VA_PAGE_SIZE) & ~(SG_VA_PAGE_SIZE - 1)); \
         *VirtAddrp = (U64)(unsigned long)(ioremap_nocache(((unsigned long)(*(PhysAddrp))), Size)); \
         if (*VirtAddrp == 0L) { *VirtAddrp = -1L; } 
#define SG_UNMAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags) \
        iounmap((void*)((unsigned long)(*VirtAddrp)));
#define SG_MB mb()
/* Calsoft : EXPORT_SYMBOL_NOVERS deprecated in 2.6 kernel */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,0)
#define EXPORT_SYMBOL_NOVERS(sym) EXPORT_SYMBOL(sym)
#endif
#define MODE_FOUND 1
#endif

/* W2K kernel specific includes and macros */
#if defined(_MSC_VER) && defined(NTKERNEL)
#include <ntddk.h>
#include <stdio.h>
#define SG_DELAY(x) { \
            LARGE_INTEGER d; \
            d.QuadPart = -x * 10 * 1000; \
            KeDelayExecutionThread(KernelMode,FALSE,&d);\
            }
#define SG_MB
#define SG_PRINT           DbgPrint
#ifdef SHOW_MEMORY_USAGE
#define SG_MALLOC_INTERNAL(Size,Mtype) sg_watch_malloc(Size,Mtype)  
#define SG_FREE(Addr,Size) sg_watch_free(Addr,Size); SG_PRINT(",[f:%s,l:%d]\n",__FILE__,__LINE__);
#define SG_MALLOC_DEBUG(Size,Mtype) ExAllocatePool(NonPagedPool,Size)
#define SG_FREE_DEBUG(Addr,Size)  ExFreePool(Addr)
#else
#define SG_MALLOC_INTERNAL(Size,Mtype)    ExAllocatePool(NonPagedPool,Size)
#define SG_FREE(Addr,Size) if (Size == Size) ExFreePool(Addr)
#endif
#define SG_MEMSET(Address,Value,Bytes) memset(Address,Value,Bytes)
#define SG_MEMCPY(To, From, Bytes) memcpy(To, From, Bytes)
#define SG_MAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define SG_UNMAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define MODE_FOUND 1
#endif

/* DJGPP specific includes and macros */
#if defined (DJMODE)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dos.h>
#define SG_DELAY(Msec)     delay(Msec)
#define SG_PRINT           sg_print
#define SG_MB
#ifdef SHOW_MEMORY_USAGE
#define SG_MALLOC_INTERNAL(Size,Mtype) sg_watch_malloc(Size,Mtype)  
#define SG_FREE(Addr,Size) sg_watch_free(Addr,Size); SG_PRINT(",[f:%s,l:%d]\n",__FILE__,__LINE__);
#define SG_MALLOC_DEBUG(Size,Mtype) malloc(Size)  
#define SG_FREE_DEBUG(Addr,Size)  free(Addr)
#else
#define SG_MALLOC_INTERNAL(Size,Mtype) malloc(Size)  
#define SG_FREE(Addr,Size)  free(Addr)
#endif
#define SG_MEMSET(Address,Value,Bytes) memset(Address,Value,Bytes)
#define SG_MEMCPY(To, From, Bytes) memcpy(To, From, Bytes)
#define SG_MAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define SG_UNMAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define MODE_FOUND 1
#endif

/* VxWorks specific includes and macros */
#if defined(SF_VXWORKS)
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#ifdef SF_VXWORKS_AE
#include <memPartLib.h>
#endif

#define SG_DELAY(Msec)     \
{ \
     struct timespec rqtp; \
     rqtp.tv_sec = Msec / 1000; \
     rqtp.tv_nsec = (Msec % 1000) * 1000000; \
     nanosleep(&rqtp,0); \
}

#define SG_PRINT           sg_print
#define SG_MB

#ifdef SF_VXWORKS_AE
#define SG_MALLOC_INTERNAL(Size,Mtype)    KMEM_ALLOC(Size)
#define SG_FREE(Addr,Size)                KMEM_FREE((char *)Addr)
#else
#undef SHOW_MEMORY_USAGE
#ifdef SHOW_MEMORY_USAGE
#define SG_MALLOC_INTERNAL(Size,Mtype) sg_watch_malloc(Size,Mtype)  
#define SG_FREE(Addr,Size) sg_watch_free(Addr, Size); SG_PRINT(",[f:%s,l:%d]\n",__FILE__,__LINE__);
#define SG_MALLOC_DEBUG(Size,Mtype) malloc(Size)  
#define SG_FREE_DEBUG(Addr,Size)  free(Addr)
#else
#define SG_MALLOC_INTERNAL(Size,Mtype)    malloc(Size)
#define SG_FREE(Addr,Size)                free(Addr)
#endif
#endif

#define SG_MEMSET(Address,Value,Bytes) memset(Address,Value,Bytes)
#define SG_MEMCPY(To, From, Bytes) memcpy(To, From, Bytes)
#define SG_MAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define SG_UNMAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define MODE_FOUND 1
#endif
/* End VxWorks specific includes and macros */

/* Integrity specific includes and macros */
#if defined(SF_INTEGRITY)
#include <INTEGRITY.h>
#include <malloc_pool.h>
#include <memory_region.h>
#include "bsp.h"
#include "bus.h"
#include "interrupt.h"

extern MemoryRegionPool* __ghs_VirtualMemoryRegionPool;

#define SG_PRINT           printf
#define SG_MALLOC_INTERNAL(Size,Mtype)    malloc(Size)
#define SG_FREE(Addr,Size) free(Addr)
#define SG_MEMSET(Address,Value,Bytes) memset(Address,Value,Bytes)
#define SG_MEMCPY(To, From, Bytes) memcpy(To, From, Bytes)
#define SG_MAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags) \
     sfIntegrityMapMemory(PhysAddrp, Size, VirtAddrp, Flags)
#define SG_UNMAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags) \
     sfIntegrityUnmapMemory(PhysAddrp, Size, VirtAddrp, Flags)

#define SG_DELAY(Msec)     \
     { \
     int usec = Msec * 1000; \
     usleep(usec); \
     }

#define SG_MB __asm("sync")
#define MODE_FOUND 1
#endif
/* End Integrity specific includes and macros */


/* generic includes and macros if no mode selected */
#ifndef MODE_FOUND
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define SG_PRINT           printf
#define SG_MALLOC_INTERNAL(Size,Mtype)    malloc(Size)
#define SG_FREE(Addr,Size) free(Addr)
#define SG_MEMSET(Address,Value,Bytes) memset(Address,Value,Bytes)
#define SG_MEMCPY(To, From, Bytes) memcpy(To, From, Bytes)
#define SG_MAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define SG_UNMAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define SG_DELAY(x) 
#define SG_MB
#endif

#define ACCESS_TYPE_SHIFT 56
#ifdef  _MSC_VER    /* MSVC compiler uses __int64, not long long */
#define SG_CONST_64(x) x##i64
#else
#define SG_CONST_64(x) x##LL
#endif
#define ACCESS_TYPE_BITS  SG_CONST_64(0x0300000000000000)
#define ACCESS_TYPE_MEMORY      0
#define ACCESS_TYPE_IO          1
#define ACCESS_TYPE_CFG         2

extern void *sg_malloc(U32 Size, U32 Mtype, U32 Flags);
extern S32 sg_error_out(S32 status);

/*
 * Use more direct-mapping for kernel drivers
 * redefine the following mappings for more efficient
 * inlining of register accesses.
 *
 * For better optimizations, add new definitions 
 * (READ_MEM_D8, READ_IO_D8, READ_CFG_D8, etc.) if
 * conn-handle known to be *only* Config, Memory, or 
 * IO cycles for specific environments.
 * Then map (define) new macros to more specific
 * driver register access routines (drvr_reg_d8_mem_read,
 * drvr_reg_d8_io_read, drvr_reg_d8_cfg_read).
 *
 */
#if ((defined (SF_VXWORKS)) || defined(SF_INTEGRITY) || ((defined(LINUX) || defined(_LINUX_) || defined(Linux)) && defined(__KERNEL__)))
extern S8 drvr_reg_d8_read(U64 handle, PU8 data);
extern S8 drvr_reg_d16_read(U64 handle, PU16 data);
extern S8 drvr_reg_d32_read(U64 handle, PU32 data);
extern S8 drvr_reg_d64_read(U64 handle, PU64 data);
extern S8 drvr_reg_d8_write(U64 handle, PU8 data);
extern S8 drvr_reg_d16_write(U64 handle, PU16 data);
extern S8 drvr_reg_d32_write(U64 handle, PU32 data);
extern S8 drvr_reg_d64_write(U64 handle, PU64 data);
#define READ_D8(Handle, Datap) \
        drvr_reg_d8_read((U64)Handle, (PU8)Datap)
#define READ_D16(Handle, Datap) \
        drvr_reg_d16_read((U64)Handle, (PU16) Datap)
#define READ_D32(Handle, Datap) \
        drvr_reg_d32_read((U64)Handle, (PU32) Datap)
#define READ_D64(Handle, Datap) \
        drvr_reg_d64_read((U64)Handle, (PU64) Datap)
#define WRITE_D8(Handle, Datap) \
        drvr_reg_d8_write((U64)Handle, (PU8) Datap)
#define WRITE_D16(Handle, Datap) \
        drvr_reg_d16_write((U64)Handle, (PU16) Datap)
#define WRITE_D32(Handle, Datap) \
        drvr_reg_d32_write((U64)Handle, (PU32) Datap)
#define WRITE_D64(Handle, Datap) \
        drvr_reg_d64_write((U64)Handle, (PU64) Datap)
#else
#define READ_D8(U64ADDR, PU8DATA)       reg_access(U64ADDR, PU8DATA, 1, 0)
#define READ_D16(U64ADDR, PU16DATA)     reg_access(U64ADDR, PU16DATA, 2, 0)
#define READ_D32(U64ADDR, PU32DATA)     reg_access(U64ADDR, PU32DATA, 4, 0)
#define READ_D64(U64ADDR, PU64DATA)     reg_access(U64ADDR, PU64DATA, 8, 0)
#define WRITE_D8(U64ADDR, PU8DATA)      reg_access(U64ADDR, PU8DATA, 1, 1)
#define WRITE_D16(U64ADDR, PU16DATA)    reg_access(U64ADDR, PU16DATA, 2, 1)
#define WRITE_D32(U64ADDR, PU32DATA)    reg_access(U64ADDR, PU32DATA, 4, 1)
#define WRITE_D64(U64ADDR, PU64DATA)    reg_access(U64ADDR, PU64DATA, 8, 1)
#endif

/*
 * type of subsystem making malloc calls
 */
#define SG_MTYPE_FABRIC         0x1
#define SG_MTYPE_CONN           0x2
#define SG_MTYPE_DEVICE         0x3
#define SG_MTYPE_GRAPH          0x4
#define SG_MTYPE_SGF            0x5
#define SG_MTYPE_EVENT          0x6
#define SG_MTYPE_BW             0x7
#define SG_MTYPE_SWITCH_DEV_SPECIFIC    0x8
#define SG_MTYPE_EDGE_SPECIFIC  0x9
#define SG_MTYPE_RESOURCE       0xA
#define SG_MTYPE_DRIVER         0xB
#define SG_MTYPE_MCAST          0xC


/* SG_MALLOC Flags values */
#define SG_MZERO        0x1

/*
 * working placeholder/area for now
 */
#ifdef SHOW_MEMORY_USAGE                                       
#define SG_OUTPUT_MEMORY_STATS SG_PRINT(",[f:%s,l:%d]\n",__FILE__,__LINE__);
#else
#define SG_OUTPUT_MEMORY_STATS
#endif
#define SG_MALLOC(Ptr_var, Type, Mtype, Flags, Error_msg)       \
        Ptr_var = (Type*)sg_malloc(sizeof(Type), Mtype, Flags); \
        SG_OUTPUT_MEMORY_STATS                                  \
        if (Ptr_var == 0L) {                                    \
            SG_PRINT(Error_msg); SG_PRINT("\n");                \
        }

#define SG_MALLOC_SPECIFIC(Ptr_var, Cast, Size, Mtype, Flags, Error_msg)        \
        Ptr_var = (Cast)sg_malloc(Size, Mtype, Flags);          \
        SG_OUTPUT_MEMORY_STATS                                  \
        if (Ptr_var == 0L) {                                    \
            SG_PRINT(Error_msg); SG_PRINT("\n");                \
        }

/* Helpful FID printing macros */
#define SGSTRFID(Fid) SG_int2fid(Fid)

/* 
 * defines for debug printing. this allows the user to tune the output 
 * by selecting the level. There is a define for each fpl object. 
 */
#define SG_FABRIC_DEBUG         0
#define SG_GRAPH_DEBUG          1
#define SG_CONN_DEBUG           2
#define SG_DEVGEN_DEBUG         3
#define SG_DEVDEP_DEBUG         4
#define SG_EVENT_DEBUG          5
#define SG_SGF_DEBUG            6
#define SG_SGT_DEBUG            7
#define SG_SEMAPHORE_DEBUG      8
#define SG_MCAST_DEBUG          9
#define SG_BANDWIDTH_DEBUG      10
#define SG_UTILS_DEBUG          11
#define SG_ARUBA_DEBUG          12
#define SG_BAHAMA_DEBUG         13
#define SG_RMAP_DEBUG           14
#define SG_COMMAND_DEBUG        15
#define SG_PVX_DEBUG            16
#define SG_DRIVER_DEBUG         17
/* 
 * if more objects are added, make sure this MAX number 
 * is incremented to 1 more than the largest DEBUG value
 */
#define SG_MAX_DEBUG_FLAG       18
extern U32 sg_debug_flags[SG_MAX_DEBUG_FLAG];

#define SG_DBG_ERROR       (0x01)
#define SG_DBG_WARNING     (0x02)
#define SG_DBG_PROGRESS    (0x04)
#define SG_DBG_INFO        (0x08)
#define SG_DBG_FUNC        (0x10)
#define SG_DBG_MISC        (0x20)


/*
 * HISTORY
 * $Log: sgcommon.h,v $
 * Revision 1.18  2004/07/14 19:33:33  mcmaster
 * Fixed null reference warnings on build (SG_DELAY -> SG_DELAY())
 *
 * Revision 1.17  2004/07/01 22:42:20  miano
 * Updated from sdk-1-2-fpl-patches w/out merge
 * Includes all bug fixes through SDK 1.2.3
 *
 * Revision 1.12.2.2.2.7  2004/04/27 23:17:59  dutile
 * add page sizing to Linux VA mapping macro
 *
 * Revision 1.12.2.2.2.6  2004/04/13 22:12:58  miano
 * Untabify and indent
 *
 * Revision 1.12.2.2.2.5  2004/04/13 19:06:18  dutile
 * Add check for failure in Linux's ioremap; rtn -1L if fail
 *
 * Revision 1.12.2.2.2.4  2004/04/13 18:03:31  miano
 * Integrity definitions
 *
 * Revision 1.16  2004/02/26 19:14:15  mcmaster
 * Merged with 1.2.2 release into head
 *
 * Revision 1.12.2.2.2.3  2004/01/08 17:03:09  dutile
 *
 * Revision 1.12.2.2.2.3  2004/01/08 17:03:09  dutile
 * Revert dbg print back to level-checking print, not bit-masking
 *
 * Revision 1.12.2.2.2.2  2004/01/07 18:25:44  dutile
 * Change SG_DBG_xxx to be inclusive or previous bit-level,
 * to maintain backward compatibility for customers, Windows driver;
 * Add new SG_DBG_xxx_ONLY defines to be single, bit-level,
 *   error-matching flags.
 *
 * Revision 1.12.2.2.2.1  2003/12/04 00:07:20  mcmaster
 * Using new SG_int2fid routine. No longer need FID_STR
 *
 * Revision 1.12.2.2  2003/06/24 23:46:36  miano
 * Add SHOW_MEMORY_USAGE support for VxWorks
 *
 * Revision 1.12.2.1  2003/06/17 15:31:50  mcmaster
 * minor lint updates
 *
 * Revision 1.12  2002/10/01 00:34:02  mcmaster
 * Added NT to the SHOW_MEMORY_USAGE macros
 *
 * Revision 1.11  2002/09/25 19:45:11  miano
 * fix definition of SG_DELAY() for VxWorks
 *
 * Revision 1.10  2002/09/13 20:03:51  mcmaster
 * Added SG_DELAY macro for Windows
 *
 * Revision 1.9  2002/08/12 19:27:06  miano
 * update VxWorks SG_DELAY
 *
 * Revision 1.8  2002/08/01 22:12:48  mcmaster
 * Added Win2K specific delay macro for SG_DELAY
 *
 * Revision 1.7  2002/07/08 15:40:07  woo
 * Added SG_MB and SG_DELAY macs
 *
 * Revision 1.6  2002/02/25 23:23:24  dutile
 * Added SG_DRIVER_DEBUG to SG_DBG_PRINT debug flags
 *
 * Revision 1.5  2002/01/21 22:49:36  dutile
 * Fix SG_MB define for Linux, once parens removed in sgdeva
 *
 * Revision 1.4  2002/01/21 22:02:04  dutile
 * (1) changed malloc.h to slab.h for linux include
 * (2) added SG_MB macro to all environments; Linux only env. to define it to
 *     anything meaningful.
 *
 * Revision 1.3  2002/01/08 17:07:58  mcmaster
 * indented according to k&r style, removed tabs, remove todo's, readying for release 1.0
 *
 * Revision 1.2  2001/11/20 22:25:23  dutile
 * Moved all of common.h into this file
 *
 *
 * Rev. info copied from common.h:
 *
 * Revision 1.38  2001/11/20 21:25:36  dutile
 * Updated Linux MALLOC defs to be able to do MEMORY_USAGE calcs
 *
 * Revision 1.37  2001/11/19 16:06:27  miano
 * no message
 *
 * Revision 1.36  2001/11/10 00:25:46  mcmaster
 * only run watch memory code if SHOW_MEMORY_USAGE is defined
 * defined new debug malloc and free macros to use in watch code. This
 * makes it simpler to use for other OS's
 *
 * Revision 1.35  2001/11/06 16:57:14  miano
 * update SG_VXWORKS
 *
 * Revision 1.34  2001/11/06 16:52:33  miano
 * no message
 *
 * Revision 1.33  2001/11/06 00:19:41  mcmaster
 * Added conditional memory usage code. conditional based on SHOW_MEMORY_USAGE
 *
 * Revision 1.32  2001/10/19 23:07:43  dutile
 * Added MAP/UNMAP macros for phys<->virt addr/conn-handle translations
 *
 * Revision 1.31  2001/10/11 19:46:50  miano
 * defs for VxWorks
 *
 * Revision 1.30  2001/10/10 20:37:11  mcmaster
 * Moved conditional includes/macros into one section. Now separately defined
 *
 * Revision 1.29  2001/10/09 13:22:57  evers
 * - SG_MULTICAST_DEBUG -> SG_MCAST_DEBUG
 * - defined SG_MTYPE_MCAST
 *
 * Revision 1.28  2001/09/28 17:40:12  woo
 * added delay macro for linux and djmode
 *
 * Revision 1.27  2001/09/25 15:39:28  woo
 * fix delay macro
 *
 * Revision 1.26  2001/09/25 15:12:29  woo
 * delay macro in djgp section
 *
 * Revision 1.25  2001/09/25 14:14:31  woo
 * added the include of dos.h and macro of SG_DELAY
 *
 * Revision 1.24  2001/09/07 00:44:03  dutile
 * Remove unused macro that converted reg-fid format to graph-fid format,
 * now that code has been modified such that graph-fid format == reg-fid format.
 *
 * Revision 1.23  2001/07/18 19:33:21  dutile
 * Added SG_MEMCPY() macros.
 *
 * Revision 1.22  2001/04/02 22:59:02  mcmaster
 * Added stdio.h include for MSVC
 *
 * Revision 1.21  2001/03/09 21:52:09  dutile
 * mods for Linux driver integration
 *
 * Revision 1.20  2001/02/19 23:51:27  dutile
 * Added new define's to re-map reg-access routines to more direct Linux
 * driver routines.
 * Align SG_MALLOC xxx_TYPE numbers; added DRIVER_TYPE
 *
 * Revision 1.19  2001/01/31 21:01:30  mcmaster
 * defined SG_CONST_64 for multi platform support
 *
 * Revision 1.18  2001/01/26 23:32:50  dutile
 * Expand #if defined()'s for proper inclusion under various Linux build env.'s
 *
 * Revision 1.17  2001/01/25 21:28:53  dutile
 * Fixed conditional inclusions for Linux
 *
 * Revision 1.16  2001/01/08 20:45:34  mcmaster
 * Added PVX debug flag
 *
 * Revision 1.15  2001/01/05 15:21:01  mcmaster
 * Added SG_DBG_PRINT defines and support
 *
 * Revision 1.14  2000/12/27 22:59:11  dutile
 * Increased FID string array from 12 to 16 bytes
 *
 * Revision 1.13  2000/12/23 00:28:00  dutile
 * Update FID printing; add graph-fid-to-reg-fid macro
 *
 * Revision 1.12  2000/12/21 03:46:13  dutile
 * Added defines for FID string printing
 *
 * Revision 1.11  2000/12/14 20:37:35  mcmaster
 * access_type_shift now equals 56 (not 57)
 * Added NT condtional
 *
 * Revision 1.10  2000/11/30 21:54:47  mcmaster
 * Added MSC defines for 64 bit definitions
 *
 * Revision 1.9  2000/11/20 20:40:48  mcmaster
 * fixed PS64 for both 32 bit and 64 bit machines
 *
 * Revision 1.8  2000/10/30 16:07:35  mcmaster
 * Added sg_error_out declaration
 *
 * Revision 1.7  2000/10/20 22:59:13  mcmaster
 * Many changes for initial build
 *
 * Revision 1.6  2000/09/28 20:46:12  dutile
 * fixed last commit's comments
 *
 * Revision 1.5  2000/09/28 20:45:17  dutile
 * Added *64 typdefs
 *
 * Revision 1.4  2000/09/27 22:32:10  mcmaster
 * Added DJMODE and LINUX specific output macros
 *
 * Revision 1.3  2000/09/19 14:46:48  mcmaster
 * Changed NOMODE to DJMODE
 *
 * Revision 1.2  2000/09/15 19:08:42  mcmaster
 * Added linux environment build capability, added MODE selection
 *
 * Revision 1.1  2000/09/14 21:33:41  mcmaster
 * Moved from main
 *
 * Revision 1.1.1.1  2000/09/07 15:53:35  mcmaster
 * Imported sources
 *
 * Revision 1.1  2001/09/10 19:36:41  dutile
 * Moving prims/common.h to this file;
 * first rev -- just include common.h until all inclusions moved
 *              from common.h to sgcommon.h
 *
 *
 * $EndLog$
 */
#endif /* __SGCOMMON__ */
