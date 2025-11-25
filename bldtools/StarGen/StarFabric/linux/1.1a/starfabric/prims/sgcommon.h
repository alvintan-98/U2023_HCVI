#ifndef __SGCOMMON_H__
#define __SGCOMMON_H__
/*
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License
 *  as published by the Free Software Foundation; either version 2
 *  of the License, or (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  
 *  02111-1307, USA.
 */
/*
 * @(#)$RCSfile: sgcommon.h,v $ $Revision: 1.12 $ (StarGen) $Date: 2002/10/01 00:34:02 $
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
#include <linux/slab.h>		/* for malloc, free */
#include <linux/types.h>
#include <linux/string.h>               /* for memset */
#include <asm/system.h>
#include <linux/delay.h>        /* for polling delay loops */
#include <asm/io.h>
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
#define SG_MAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)       \
         *VirtAddrp = (U64)(unsigned long)(ioremap_nocache(((unsigned long)(*(PhysAddrp))), Size));
#define SG_UNMAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags) \
        iounmap((void*)((unsigned long)(*VirtAddrp)));
#define SG_MB mb()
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
#define SG_FREE(Addr,Size) ExFreePool(Addr)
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
#define SG_MALLOC_INTERNAL(Size,Mtype)    malloc(Size)
#define SG_FREE(Addr,Size)                free(Addr)
#endif
#define SG_MEMSET(Address,Value,Bytes) memset(Address,Value,Bytes)
#define SG_MEMCPY(To, From, Bytes) memcpy(To, From, Bytes)
#define SG_MAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define SG_UNMAP_VIRTUAL(PhysAddrp, Size, VirtAddrp, Flags)
#define MODE_FOUND 1
#endif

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
#define SG_DELAY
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
#if ((defined (SF_VXWORKS)) || ((defined(LINUX) || defined(_LINUX_) || defined(Linux)) && defined(__KERNEL__)))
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
#define FID_STR         char fid_str[16]
#define SGSTRFID(Fid)   SG_fid_string(Fid, fid_str)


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
#define SG_DRIVER_DEBUG		17
/* 
 * if more objects are added, make sure this MAX number 
 * is incremented to 1 more than the largest DEBUG value
 */
#define SG_MAX_DEBUG_FLAG       18
extern U32 sg_debug_flags[SG_MAX_DEBUG_FLAG];

#define SG_DBG_ERROR            0x01
#define SG_DBG_WARNING          0x02
#define SG_DBG_PROGRESS         0x04
#define SG_DBG_INFO             0x08
#define SG_DBG_FUNC             0x10
#define SG_DBG_MISC             0x20


/*
 */
#endif /* __SGCOMMON__ */
