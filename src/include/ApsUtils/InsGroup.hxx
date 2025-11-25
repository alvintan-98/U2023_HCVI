//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: InsGroup.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/30/96  -jmd-  Adapting all classes to D50



#ifndef INSGROUP_HXX
#define INSGROUP_HXX

#include <./ApsUtils/ControlIns.hxx>
#include <./ApsUtils/PatternIns.hxx>
#include <./ApsUtils/InsData.hxx>



////////////////////////////////////////////////////////////////////////////////
/////////////////////  Control Instruction Group  //////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class TControlInsGroup: public TDiagBase {
  protected:
    TString            insGroupString;
    TWordList          *insGroupElementsList;
    TDataAddress       dataAddress;

    TControlIns        *instruction;
    TInsData           *insData;

    virtual boolean CreateTheInstructionObjects( ) = 0;   // build the ins objects
  public:
    TControlInsGroup( const TString&, const TDataAddress );
    virtual ~TControlInsGroup( );

    virtual boolean  ClearPreviousInstructions( );
    virtual boolean  WasInstructionFound( ) = 0;
    virtual boolean  Write( ) = 0;
};

class TCpmControlInsGroup: public TControlInsGroup {
  private:
    boolean CreateTheInstructionObjects( );   // build the ins objects, called by constructor
  public:
    TCpmControlInsGroup( const TString&, const TDataAddress );
    ~TCpmControlInsGroup( );

    boolean WasInstructionFound( );
    boolean Write( );
};

class TDpmControlInsGroup: public TControlInsGroup {
  private:
    boolean CreateTheInstructionObjects( );   // build the ins objects, called by constructor
  public:
    TDpmControlInsGroup( const TString&, const TDataAddress );
    ~TDpmControlInsGroup( );

    boolean WasInstructionFound( );
    boolean Write( );
};

////////////////////////////////////////////////////////////////////////////////
/////////////////////  Pattern Instruction Group  //////////////////////////////
////////////////////////////////////////////////////////////////////////////////


class TPatternInsGroup: public TDiagBase {
  protected:
    TString            insGroupString;
    TWordList          *insGroupElementsList;
    TDataAddress       dataAddress;

    TInsData           *insData;
    TPatternIns        *instruction;

    virtual boolean CreateTheInstructionObjects( ) = 0;   // build the ins objects
  public:
    TPatternInsGroup( const TString&, const TDataAddress );
    virtual ~TPatternInsGroup( );

    virtual boolean  ClearPreviousInstructions( );
    virtual boolean  WasInstructionFound( );
    virtual boolean  Write( );
};

class TDpmPatternInsGroup: public TPatternInsGroup {
  private:
    boolean  CreateTheInstructionObjects( );
  public:
    TDpmPatternInsGroup( const TString&, const TDataAddress  );
    ~TDpmPatternInsGroup( );

    //boolean WasInstructionFound( );
    //boolean Write( );
};

// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
