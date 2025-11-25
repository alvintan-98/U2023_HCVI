#pragma once
#ifndef  _CSC_BASIC_TYPES_H_

// NOTE:  This file is for basic types ONLY shared across all componenets.
// Do not add #defines, enums, are anything else that is not the most
// basic type.  Add these to one of the other existing files if appropriate
// or create a new header file.  Changing this file will cause almost
// the entire system to recompile.  [GPZ 04/30/06]
#include <stdint.h>

namespace csc {

#if !defined(_MSC_VER)
typedef unsigned char           BYTE;
typedef unsigned short          WORD;
typedef unsigned int           DWORD; //TC
typedef unsigned int            UINT;
#endif
typedef unsigned char           UINT08;
typedef unsigned short          UINT16;
// 32_to_64_porting
typedef unsigned int            UINT32;
typedef uint64_t                UINT64;
typedef double                  TimingValue;

typedef UINT32                  InstrumentTypeID;
typedef UINT32                  InstrumentVersion;
typedef UINT32                  SignalID;
typedef UINT32                  ResID;
typedef UINT32                  Channel;
typedef UINT32                  Site;
typedef UINT32                  Slot;
typedef double                  PeriodValue;
typedef UINT64                  CycleCount;
typedef UINT64                  VecMemAddr;
typedef UINT64                  SeqMemAddr;
typedef UINT32                  FailMemAddr;
typedef UINT64                  VecMemSize;
typedef UINT32                  RouteID;

typedef double					CSCSiteBundle;

} // namespace csc

#define	 _CSC_BASIC_TYPES_H_
#endif //_CSC_BASIC_TYPES_H_
