//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: InsMemory.hxx
// Created: Aug 12, 1994
// Description:
//
//  8/31/94          added DPM instructions to enum list, mods for D50
//  9/7              added ModeIns, Write( )'s
//  02/14/95         Added Load() and Save() member functions
//  05/13/96  -jmd-  Added THardwareObjectBase as base class
//  09/23/96  -jmd-  Changed include dir from ApsUtils to DiagLib
//  12/03/96  -jmd-  Port to NT
// 07/29/97 -jmd- Removed rtls_stubs include file, added tm_globals.hxx




#ifndef InsMemory_HXX
#define InsMemory_HXX

#ifndef TM_GLOBALS_HXX
#include <tm_globals.hxx>
#endif


#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

#ifndef MEMORYCLASS_HXX
#include <MemoryClass.hxx>
#endif
#include "DiagBase.hxx"
#include "HardwareBase.hxx"

//  The first few locations of instruction memory are loaded by enVision with some code to
//  setup the system to run CPM and DPM patterns.  The two member functions Save( ) and Load( )
//  were written so that the diagnostics can save and restore these instructions.  The following
//  ifdef's define the defaults from where these instructions are located.

#define INIT_CODE_START_ADDR  0x0   
#define INIT_CODE_END_ADDR    0x8


enum IgenIns {
        NOP    = 0x00000000,
	COND   = 0x00000001,
	JSR    = 0x00800006,
	CJSR   = 0x00000006,
	JMP    = 0x00800004,
	CJMP   = 0x00000004,
	RET    = 0x00C00000,
	CRET   = 0x00400000,
	JSRI   = 0x00C00006,
	CJSRI  = 0x00400006,
	RPT    = 0x00000020,
	RPTP   = 0x00000040, 
	XLABEL = 0x00000080, 
	TSM    = 0x00000800, 
	WCM    = 0x00001000, 
	FLAG   = 0x00002000, 
	MODE   = 0x00004000, 
	LC1    = 0x00018000, 
	LC2    = 0x00028000, 
	LC3    = 0x00048000, 
	LC4    = 0x00088000, 
	DC1    = 0x00010000, 
	DC2    = 0x00020000, 
	DC3    = 0x00040000, 
	LDA    = 0x10000000,
	SDP    = 0x20000000,
	SHD    = 0x40000000,
	DC4    = 0x00080000
	};

enum ModeIns {
    STOP  = 0x8000,
    STOPF = 0x4000,
    IFAIL = 0x300,
    SWC	  = 0xC0
};



struct uInstr {
    int32 CpmIns;
    int32 Data;
    int32 DpmIns;
};



class InsMemory: public THardwareObjectBase {

  private:
    MemoryClass  Igins;
    MemoryClass  Igdat;
    MemoryClass  Dpacm;

    // a static copy of the tester's initialization instruction memory
    static uInstr *InitCode;          
    
  public:
    InsMemory( );

    const boolean  SetTpaNumber( const ev_tpa_num );
    const boolean  SetInstance( const int32 );

    const boolean  EnableWriteAllInstances( void );
    const boolean  DisableWriteAllInstances( void );
    

void Write( const int32 Address, const IgenIns Instr, const int32 Idata );
void Write( const int32 Address, const IgenIns Instr, const int32 Idata, const int32 DpmIns );
void Write( const int32 Address, const int32 Instr, const int32 Idata );
void Write( const int32 Address, const IgenIns Instr, const ModeIns Idata );

void Clear( void );

void Clear( const int32 Address );

void Clear( const int32 Address, const int32 NumberOfLocations );
    
int32 Save( int32 StartAddress = INIT_CODE_START_ADDR, int32 EndAddress = INIT_CODE_END_ADDR ); 

int32 Load( int32 StartAddress = INIT_CODE_START_ADDR, int32 EndAddress = INIT_CODE_END_ADDR ); 
};

#endif
