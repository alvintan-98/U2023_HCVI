#pragma once
/*************************************************************************\
* (c) Copyright 2021, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  Ioctl definitions for calls from user space to the PhoenixItf kernel driver
 *    ****** IMPORTANT!!!, DO NOT MODIFY THIS FILE UNTIL YOU READ THE FOLLOWING ******
 *    This defines the interface for user mode programs to make IOCTL calls to
 *    the kernel driver. This file is include by both Phoenix TesterBus and the
 *    kernel driver (/vobs/embedded/kernel/phoenix). The structures must maintain size
 *    and alignment between user mode and kernel. Special care must be taken to ensure
 *    that 32 bit compiled code (user mode for Unison and TesterBus), and 64 bit (kernel
 *    on Centos 6.2) equate to the same size and alignment, for both the struct's and
 *    struct elements.
 *    Care must also be taken so that kernel code is strictly C code, not C++. The
 *    kernel cannot compile C++ directives.
 *    Use the macros __KERNEL__ and __LP64__ if necessary to segregate user/kernel
 *    mode and 32/64 bit differences respectively.
*/
#include <linux/ioctl.h>

#if defined(__KERNEL__) || !defined(__LP64__)
typedef struct _PHX_IOCTL_PARMS {
#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
  unsigned int buf;    // DMA data buffer (hydrant, scatter or access descriptor)
  unsigned int buf1;   // DMA access read result buffer
#else                  // For application compilation
  _PHX_IOCTL_PARMS(unsigned int offset = 0, void *buf = 0, int count = 0, void *buf1 = 0, int count1 = 0) : buf(buf), buf1(buf1), offset(offset), count(count), count1(count1) {}
  void *buf;           // DMA data buffer (hydrant, scatter or access descriptor)
  void *buf1;          // DMA access read result buffer
#endif
  unsigned int offset; // Offset in register space
  int count;           // size of data buffer
  int count1;          // number of read result entries
} PHX_IOCTL_PARMS;
#endif

#ifdef __LP64__
typedef struct _PHX_IOCTL_PARMS64 {
  void *buf;           // DMA data buffer (hydrant, scatter or access descriptor)
  void *buf1;          // DMA access read result buffer
  unsigned int offset; // Offset in register space
  int count;           // size of data buffer
  int count1;          // number of read result entries
#ifndef __KERNEL__
  _PHX_IOCTL_PARMS64(unsigned int offset = 0, void *buf = 0, int count = 0, void *buf1 = 0, int count1 = 0) : buf(buf), buf1(buf1), offset(offset), count(count), count1(count1) {}
#endif
} PHX_IOCTL_PARMS64;
#ifndef __KERNEL__
typedef  PHX_IOCTL_PARMS64  PHX_IOCTL_PARMS;
#endif
#endif

enum dataumSize {_byte, _word, _dword};

typedef struct _PHX_IOCTL_CFG {
  unsigned int offset;
  enum dataumSize size;
  union Value {
    unsigned char Byte;
    unsigned short Word;
    unsigned int Dword;
#ifndef __KERNEL__
    Value() : Dword(0) {}
#endif
  } value;
#ifndef __KERNEL__
  _PHX_IOCTL_CFG(unsigned int offset = 0, dataumSize size = _dword, Value value = Value()) : offset(offset), size(size), value(value) {}
#endif
} PHX_IOCTL_CFG;

typedef struct _PHX_ENUM_PARMS {
  unsigned int vendorID;
  unsigned int deviceID;
  unsigned int bus;
  unsigned int pbus;
  unsigned int sbus;
  unsigned int slot;
  unsigned int function;
  unsigned int numBars;
  unsigned int instrClaimed;
  unsigned int statusIndex[6];
  unsigned int barSize[6];
  char devName[6][64];
#ifndef __KERNEL__
  _PHX_ENUM_PARMS(unsigned int vendorID = 0, unsigned int deviceID = 0, unsigned int bus = 0, unsigned int pbus = 0, unsigned int sbus = 0, unsigned int slot = 0, unsigned int function = 0, unsigned int numBars = 0, unsigned int instrClaimed = 0) : vendorID(vendorID), deviceID(deviceID), bus(bus), pbus(pbus), sbus(sbus), slot(slot), function(function), numBars(numBars), instrClaimed(instrClaimed), statusIndex(), barSize(), devName() {}
#endif
} PHX_ENUM_PARMS;

typedef struct _PHX_ENUM_DMD_PARMS {
  unsigned int vendorID;
  unsigned int deviceID;
  unsigned int bus;
  unsigned int slot;
  unsigned int function;
#ifndef __KERNEL__
  _PHX_ENUM_DMD_PARMS(unsigned int vendorID = 0, unsigned int deviceID = 0, unsigned int bus = 0, unsigned int slot = 0, unsigned int function = 0) : vendorID(vendorID), deviceID(deviceID), bus(bus), slot(slot), function(function) {}
#endif
} PHX_ENUM_DMD_PARMS;

#if defined(__KERNEL__) || !defined(__LP64__)
typedef struct _PHX_ENUM_LIST {
  unsigned int numInst;
#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
  unsigned int instList;
#else                  // For application compilation
  PHX_ENUM_PARMS *instList;
  _PHX_ENUM_LIST(unsigned int numInst = 0, PHX_ENUM_PARMS *instList = 0) : numInst(numInst), instList(instList) {}
#endif
} PHX_ENUM_LIST;
#endif

#ifdef __LP64__
typedef struct _PHX_ENUM_LIST64 {
  unsigned int numInst;
  PHX_ENUM_PARMS *instList;
#ifndef __KERNEL__
  _PHX_ENUM_LIST64(unsigned int numInst = 0, PHX_ENUM_PARMS *instList = 0) : numInst(numInst), instList(instList) {}
#endif
} PHX_ENUM_LIST64;
#ifndef __KERNEL__
typedef PHX_ENUM_LIST64 PHX_ENUM_LIST;
#endif
#endif

#if defined(__KERNEL__) || !defined(__LP64__)
typedef struct _PHX_ENUM_DMD_LIST {
  unsigned int numInst;
#ifdef __KERNEL__      // For kernel compatibility with 32 bit apps
  unsigned int instList;
#else                  // For application compilation
  PHX_ENUM_DMD_PARMS *instList;
  _PHX_ENUM_DMD_LIST(unsigned int numInst = 0, PHX_ENUM_DMD_PARMS *instList = 0) : numInst(numInst), instList(instList) {}
#endif
} PHX_ENUM_DMD_LIST;
#endif

#ifdef __LP64__
typedef struct _PHX_ENUM_DMD_LIST64 {
  unsigned int numInst;
  PHX_ENUM_DMD_PARMS *instList;
#ifndef __KERNEL__
  _PHX_ENUM_DMD_LIST64(unsigned int numInst = 0, PHX_ENUM_DMD_PARMS *instList = 0) : numInst(numInst), instList(instList) {}
#endif
} PHX_ENUM_DMD_LIST64;
#ifndef __KERNEL__
typedef PHX_ENUM_DMD_LIST64 PHX_ENUM_DMD_LIST;
#endif
#endif

typedef struct _PHX_IOCTL_INTR {
  unsigned long long intrMask;
  unsigned long long intrPolarity;
  unsigned long long cmplMask;
  int usTimeout;
  int pad; // For compatibility with 64 bit kernel padding
#ifndef __KERNEL__
  _PHX_IOCTL_INTR(unsigned long long intrMask = 0ULL, unsigned long long intrPolarity = 0ULL, unsigned long long cmplMask = 0ULL, int usTimeout = 0) : intrMask(intrMask), intrPolarity(intrPolarity), cmplMask(cmplMask), usTimeout(usTimeout), pad(0) {}
#endif
} PHX_IOCTL_INTR;

#ifdef __KERNEL__
typedef struct _PHX_IOCTL_INTR_COMPAT { // Only for 64 bit kernel compatibility with 32 bit program prior to fix for SPR 154308
  unsigned int pad[6];
  int usTimeout;
} PHX_IOCTL_INTR_COMPAT;
#endif

typedef struct _PHX_DMA_COUNT {
    unsigned long long bytesTransferred;
    int usTimeout;
    int pad; // For compatibility with 64 bit kernel padding
#ifndef __KERNEL__
    _PHX_DMA_COUNT(int usTimeout = 0) : bytesTransferred(0ULL), usTimeout(usTimeout), pad(0) {}
#endif
} PHX_DMA_COUNT;

#define DMD_NEW_BURST_MODE 0x40000000

#define PHX_IOCTL_CODE_BASE 0
#define PHX_MAGIC 'L'
#define IOCTL_ENUM _IOWR(PHX_MAGIC, MSG_ENUMERATE_INST, PHX_ENUM_LIST)
#define IOCTL_MSG( code, PARMS ) _IOWR(PHX_MAGIC, code, PARMS)

typedef enum _PHX_IOCTL_MSGS {
  MSG_ENUMERATE_INST = PHX_IOCTL_CODE_BASE,
  MSG_ENUMERATE_DMD_INST,
  MSG_DMA_HYDRANT_WRITE,
  MSG_DMA_HYDRANT_READ,
  MSG_DMA_SCATTER_WRITE,
  MSG_DMA_ACCESS_BUFFER,
  MSG_DBG_TRIG_PUSH,
  MSG_SET_STATUS_MASK,
  MSG_RD_CONFIG,
  MSG_WR_CONFIG,
  MSG_WAITINTR,
  MSG_RD_ASSIST,
  MSG_DMA_MFIFO_END,
  MSG_DMD_BLK_SETUP,
  MSG_DMD_BLK_FINISH,
  MSG_SEG_INIT,
  MSG_MFIFO_DMA_READ,
  MSG_MFIFO_DMA_END,
  MSG_DMA_GPU_READ,
  MSG_DFA_HYDRANT_WRITE,
  MSG_DFA_HYDRANT_READ,
  MSG_DMA_COUNT
} PHX_IOCTL_MSGS;

#define PHX_IOCTL_ENUMERATE_INST IOCTL_MSG( MSG_ENUMERATE_INST, PHX_ENUM_PARMS )
#define PHX_IOCTL_ENUMERATE_DMD_INST IOCTL_MSG( MSG_ENUMERATE_DMD_INST, PHX_ENUM_DMD_PARMS )
#define PHX_IOCTL_DMA_HYDRANT_WRITE IOCTL_MSG( MSG_DMA_HYDRANT_WRITE, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DMA_HYDRANT_READ IOCTL_MSG( MSG_DMA_HYDRANT_READ, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DMA_SCATTER_WRITE IOCTL_MSG( MSG_DMA_SCATTER_WRITE, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DMA_ACCESS_BUFFER IOCTL_MSG( MSG_DMA_ACCESS_BUFFER, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DBG_TRIG_PUSH IOCTL_MSG( MSG_DBG_TRIG_PUSH, int )
#define PHX_IOCTL_SET_STATUS_MASK IOCTL_MSG( MSG_SET_STATUS_MASK, unsigned long long )
#define PHX_IOCTL_RD_CONFIG IOCTL_MSG( MSG_RD_CONFIG, PHX_IOCTL_CFG )
#define PHX_IOCTL_WR_CONFIG IOCTL_MSG( MSG_WR_CONFIG, PHX_IOCTL_CFG )
#define PHX_IOCTL_WAITINTR IOCTL_MSG( MSG_WAITINTR, PHX_IOCTL_INTR )
#define PHX_IOCTL_WAITINTR_COMPAT IOCTL_MSG( MSG_WAITINTR, PHX_IOCTL_INTR_COMPAT )
#define PHX_IOCTL_RD_ASSIST IOCTL_MSG( MSG_RD_ASSIST, unsigned int * )
#define PHX_IOCTL_DMA_MFIFO_END IOCTL_MSG( MSG_DMA_MFIFO_END, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DMD_BLK_SETUP IOCTL_MSG( MSG_DMD_BLK_SETUP, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DMD_BLK_FINISH IOCTL_MSG( MSG_DMD_BLK_FINISH, PHX_IOCTL_PARMS )
#define PHX_IOCTL_SEG_INIT IOCTL_MSG( MSG_SEG_INIT, PHX_IOCTL_PARMS )
#define PHX_IOCTL_MFIFO_DMA_READ IOCTL_MSG( MSG_MFIFO_DMA_READ, PHX_IOCTL_PARMS )
#define PHX_IOCTL_MFIFO_DMA_END IOCTL_MSG( MSG_MFIFO_DMA_END, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DMA_GPU_READ IOCTL_MSG( MSG_DMA_GPU_READ, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DFA_HYDRANT_WRITE IOCTL_MSG( MSG_DFA_HYDRANT_WRITE, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DFA_HYDRANT_READ IOCTL_MSG( MSG_DFA_HYDRANT_READ, PHX_IOCTL_PARMS )
#define PHX_IOCTL_DMA_COUNT IOCTL_MSG( MSG_DMA_COUNT, PHX_DMA_COUNT )

#if defined(__KERNEL__) && defined(__LP64__)
#define PHX_IOCTL_DMA_HYDRANT_WRITE64 IOCTL_MSG( MSG_DMA_HYDRANT_WRITE, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DMA_HYDRANT_READ64 IOCTL_MSG( MSG_DMA_HYDRANT_READ, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DMA_SCATTER_WRITE64 IOCTL_MSG( MSG_DMA_SCATTER_WRITE, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DMA_ACCESS_BUFFER64 IOCTL_MSG( MSG_DMA_ACCESS_BUFFER, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DMA_MFIFO_END64 IOCTL_MSG( MSG_DMA_MFIFO_END, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DMD_BLK_SETUP64 IOCTL_MSG( MSG_DMD_BLK_SETUP, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DMD_BLK_FINISH64 IOCTL_MSG( MSG_DMD_BLK_FINISH, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_SEG_INIT64 IOCTL_MSG( MSG_SEG_INIT, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DMA_GPU_READ64 IOCTL_MSG( MSG_DMA_GPU_READ, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DFA_HYDRANT_WRITE64 IOCTL_MSG( MSG_DFA_HYDRANT_WRITE, PHX_IOCTL_PARMS64 )
#define PHX_IOCTL_DFA_HYDRANT_READ64 IOCTL_MSG( MSG_DFA_HYDRANT_READ, PHX_IOCTL_PARMS64 )
#endif
