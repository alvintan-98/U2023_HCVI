//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_ExecRecord.hxx
// Created: Mar 02, 1995
// Description:
//     This is mainly to support the microflow traceback facility. Each time an
//     etic is executed, it will be registered here. The exec frame is the same
//     as 
//

#ifndef EVE_EXECRECORD_HXX
#define EVE_EXECRECORD_HXX

#include <tr_typedefs.h>
#include <TMBaseMid.hxx>
#include <TMBaseMid_internal.hxx>
#include <include/ipc_msg.hxx>
#include "include/strm.hxx"
#include "include/ltx_std.h"
#include "include/strm.hxx"
#include <array_typedefs.hxx>
#include <ev_timer.hxx>
#include <TMBaseMid.hxx>
#include <TMBaseMid_internal.hxx>
#include <array_typedefs.hxx>
#include <PinGroupExpr.hxx>
#include <array_typedefs.hxx>

#if !TPA

class EVO_MicroFlow;	// forward declaration

class EVe_BaseEtic;	// Need the class declaration so that pointers to it can
			// be stored below

class EVe_ExecFrame
{
  public:
    enum ExecFrameConstants
    {
	FRAME_SIZE = 200
			// This number is arbitrary. This is the total number of
			// etics that can be recorded for one flownode.
    };
    
    EVe_ExecFrame();
    ~EVe_ExecFrame();
    
    void Init();
  private:
    EVe_BaseEtic* Etic[FRAME_SIZE];
    int First;		// Indicates where the beginning of the frame is.
    int Last;		// Indicates where the end of the frame is.
			// The reason for Start and Stop is that the frame size
			// is limited. If more than FRAME_SIZE etics register in
			// this frame, then they will loop around.
    
			// The following are not implemented
    EVe_ExecFrame(const EVe_ExecFrame&);
    const EVe_ExecFrame& operator=(const EVe_ExecFrame&);
};
    
class EVe_ExecRecord
{
  public:
    enum ExecRecordConstants
    {
	MAX_FRAMES = 5	// This is arbitrary, just needs to be big enought to
			// deal with the maximum depth of the breakpoint stack
			// (HELP: in the future this will only be 1)
    };
    
			// Reinitializes the frame for evR_nest_level;
    static void Register(EVe_BaseEtic*);

			// Some support routines



 private:
    static EVe_ExecFrame Frame[MAX_FRAMES];
			// The following are not implemented
    EVe_ExecRecord(const EVe_ExecRecord&);
    const EVe_ExecRecord& operator=(const EVe_ExecRecord&);
    EVe_ExecRecord();
    ~EVe_ExecRecord();
};

#endif
#endif
