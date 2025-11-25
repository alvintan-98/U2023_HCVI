//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: PatternIns.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50
//  07/30/96  -jmd-  Removed patternInsMemory from TVectorPatternIns



#ifndef PATTERNINS_HXX
#define PATTERNINS_HXX

#include <./ApsUtils/InsPrim.hxx>


///////////////////////////////////////////////////////////////////////
//////////////////////  Pattern Instructions  /////////////////////////
///////////////////////////////////////////////////////////////////////


class TPatternIns: public TDiagBase {
  protected:
    TString          instruction;
    int32            insCode;
    TDataAddress     insAddress;
    boolean          instructionNotFound;
    
    virtual boolean  FindAndSetCode( ) = 0;
    virtual boolean  CreatePatternInsMemory( ) =0;
    
  public:
    TPatternIns(  const TString&, const TDataAddress );

    virtual boolean  ClearPrevious( ) = 0;
    virtual boolean  WasInstructionFound( ) = 0;
    virtual boolean  Write( ) = 0;
};

class TVectorPatternIns: public TPatternIns {
  private:
  protected:
    //TMemoryDgo       *patternInsMemory;
  public:
    TVectorPatternIns(  const TString&, const TDataAddress );
};


class TDpmPatternIns: public TVectorPatternIns {
  private:
    TDpmPatternInsMemory  *patternInsMemory;
    
    boolean          FindAndSetCode( );
    boolean          CreatePatternInsMemory( );
  public:
    TDpmPatternIns( const TString&, const TDataAddress );

    boolean  ClearPrevious( );
    boolean  WasInstructionFound( );
    boolean  Write( );
};

// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
