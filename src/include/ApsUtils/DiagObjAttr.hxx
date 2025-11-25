//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: DiagObjAttr.hxx
// Created: Aug 07, 1996
// Description:
//
//  09/20/96  -jmd-  Replaced ApsBase.hxx include file file to HardwareBase.hxx
//                   and DiagBase.hxx files


#ifndef DIAGOBJATTR_HXX
#define DIAGOBJATTR_HXX

#include "DiagBase.hxx"
#include "HardwareBase.hxx"


//
//  TDiagObjAttr Class
//
//  This class is used to store and maintain the attributes of the diag objects
//
class TDiagObjAttr {
  private:
    boolean  loadEmmToCpm;
    boolean  loadEmmToDpm;
    boolean  loadEmmToSpg;
    boolean  loadEmmToApg;

    boolean  readEmmFromCpm;
    boolean  readEmmFromDpm;
    boolean  readEmmFromSpg;

    boolean  readEnableMemory;
    
  protected:
  public:
    TDiagObjAttr( );

    const boolean  LoadEmmPatternsToCpm( ) const;
    const boolean  LoadEmmPatternsToDpm( ) const;
    const boolean  LoadEmmPatternsToSpg( ) const;
    const boolean  LoadEmmPatternsToApg( ) const;

    void  EnableLoadEmmPatternsToCpm( );
    void  DisableLoadEmmPatternsToCpm( );

    void  EnableLoadEmmPatternsToDpm( );
    void  DisableLoadEmmPatternsToDpm( );

    void  EnableLoadEmmPatternsToSpg( );
    void  DisableLoadEmmPatternsToSpg( );

    void  EnableLoadEmmPatternsToApg( );
    void  DisableLoadEmmPatternsToApg( );

    //  you can only read from one source, these are all
    //  mutually exclusive
    const boolean  ReadEmmPatternsFromCpm( ) const;
    const boolean  ReadEmmPatternsFromDpm( ) const;
    const boolean  ReadEmmPatternsFromSpg( ) const;

    void EnableReadEmmPatternsFromCpm( );
    void DisableReadEmmPatternsFromCpm( );

    void EnableReadEmmPatternsFromDpm( );
    void DisableReadEmmPatternsFromDpm( );

    void EnableReadEmmPatternsFromSpg( );
    void DisableReadEmmPatternsFromSpg( );

    //  Selects either the enable or mask portion of EMM
    const boolean  ReadEnableMemory( ) const;
    const boolean  ReadMaskMemory( ) const;

    void EnableReadEnableMemory( );
    void DisableReadEnableMemory( );
    
};

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

