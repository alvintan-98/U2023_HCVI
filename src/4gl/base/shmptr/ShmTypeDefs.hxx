//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: ShmTypeDefs.hxx
// Created: May 03, 2004
// Description:
//   Common typedefs for the shared memory management classes.
//

#ifndef SHMTYPEDEFS_HXX
#define SHMTYPEDEFS_HXX


#include <sys/types.h>
#include <mtplib/evx_typedefs.hxx>

typedef key_t ShmSysSegmentKey;

typedef unsigned32 ShmSegmentKey;
typedef unsigned32 ShmSegmentOffset;

typedef unsigned8 byte;

#include <shmptr_template.hxx>
class ShmFreeNode;
typedef ShmP<ShmFreeNode> ShmFreeNodePtr;

#endif

