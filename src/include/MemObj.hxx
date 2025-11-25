//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: MemObj.hxx
// Created: Feb 22, 1995
// Description:
//
// 07/29/97 -jmd- Removed rtls_stubs include file, added tm_globals.hxx


#ifndef MEMOBJ_HXX
#define MEMOBJ_HXX

#ifndef TM_GLOBALS_HXX
#include <tm_globals.hxx>
#endif

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif
   
#ifndef USER_CONFIG_H
#include <user_config.h>
#endif
   
#ifndef TESTER_STRUCT_H
#include <tester_struct.h>
#endif

#ifndef DIAGDATALOG_HXX
#include <DiagDatalog.hxx>
#endif
#ifndef MEMORYCLASS_HXX
#include <MemoryClass.hxx>
#endif
#ifndef CONFIG_HXX
#include <Config.hxx>
#endif

#define MAX_MEM_INSTANCES  512        //  we cant have more Mems than tester pins

class MemObj {
  private:

    MemoryClass  *Mem[ MAX_MEM_INSTANCES ];
    reg_names    MemPtrReg;
    reg_names    MemReadReg;
    int32        ReadMask;
    int32        MemSize;

    int32        MemInstances;
    int32        MemFormat;
    int32        MaxMemInsts;

    char         PinExpr[80];     // to hold the pin numbers being tested for datalogger string output
    boolean      DisplayPinExpr;

    boolean      DisplayPinInst;

    int32        NumberOfFails;
    int32        TotalFails;

    DiagDatalog  *Logger;
    boolean      UseDataLogger;

  public:
    MemObj( reg_names PtrReg, reg_names ReadReg, int32 RdMask, int32 MemSize, DiagDatalog *DLog = NULL );
    MemObj( reg_names PtrReg, reg_names ReadReg, int32 MemSize, DiagDatalog *DLog = NULL );
    ~MemObj( );
    
    int32    Config( );                    // fill the Mem[] array with INSTALLED Memory instances
    boolean  Test( int32 *ExpData, char *DlogText = NULL );       // compare all elements of ExpData array with the log memory
    boolean  Test( int32 ExpData, char *DlogText = NULL );        // compare ExpData with the  memory
    boolean  Test( int32 *ExpData, int32 StartAddr, int32 EndAddr, char *DlogText = NULL );     // compare a range of addresses
    boolean  Test( int32 ExpData, int32 StartAddr, int32 EndAddr, char *DlogText = NULL );

    boolean  Test( int32 Head, int32 *ExpData, char *DlogText = NULL );      
    boolean  Test( int32 Head, int32 ExpData, char *DlogText = NULL );    
    boolean  Test( int32 Head, int32 *ExpData, int32 StartAddr, int32 EndAddr, char *DlogText = NULL );  
    boolean  Test( int32 Head, int32 ExpData, int32 StartAddr, int32 EndAddr, char *DlogText = NULL );

				  // test only the memory associated with the given PinGroup
    boolean  Test( int32  ExpData, int32 StartAddr, int32 EndAddr, evc_Pgid PinGroup, char *DlogText = NULL );
    boolean  Test( int32 *ExpData, int32 StartAddr, int32 EndAddr, evc_Pgid PinGroup, char *DlogText = NULL );
    
    int32    GetMemInsts( );
    
    void     EnableDisplayPinExpr( boolean Flag = TRUE );      // adds pins-being-tested text to Datalogger text field
    boolean  GetDisplayPinExpr( );
    
    void     EnableDisplayPinInst( boolean Flag = TRUE );      // enables display of pin instances in Datalogger Inst field, 
    boolean  GetDisplayPinInst( );                              // default is  memory instances displayed

    void     Clear( );

    int32    GetNumberOfFails( );
    int32    GetTotalFails( );
    void     ResetTotalFails( );
    
    void     SetUseDataLogger( boolean );              // use datalog object for displaying any comparisons
    boolean  GetUseDataLogger( );
    
    boolean  operator==( MemObj& );
    boolean  operator==( MemoryClass& );
    boolean  operator==( int32 );

    MemoryClass* GetMemory( int32 );
};

#endif
