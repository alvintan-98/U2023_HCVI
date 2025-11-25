#ifndef CRCCALC_H_INCLUDED
#define CRCCALC_H_INCLUDED

//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: sbaghdas $
//
//****************************************************************************
//
//   $Workfile: CRCCalc.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          Dec, 12, 2003
//
//   Author:        Suren Baghdasaryan
//
//   Description:   CRC32 and CRC16 checksum calculation routines
//                  using PCI Express and POSIX algorythms
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//	 11/10/2005		1.0		Suren Baghdasaryan		Created
//
//=============================================================================

#include "CSCBasicTypes.h"

class CRCCalc
{
  public:
      static void initCRC(csc::UINT32& crc) { crc = 0xFFFFFFFF; }

      static void calcCRC32_pciex(csc::UINT32& crc, unsigned char* buf, csc::UINT32 bufSize);

      static void calcCRC16_pciex(csc::UINT32& crc, unsigned char* buf, csc::UINT32 bufSize);

      static void finilizeCRC32(csc::UINT32& crc);

      static void finilizeCRC16(csc::UINT32& crc);

};

#endif  //  CRCCALC_H_INCLUDED
