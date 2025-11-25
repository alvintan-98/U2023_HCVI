//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: InsList.hxx
// Created: Jan 31, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50


#ifndef INSLIST_HXX
#define INSLIST_HXX

#include <./ApsUtils/ControlIns.hxx>
#include <./ApsUtils/PatternIns.hxx>
#include <./ApsUtils/InsGroup.hxx>



#define MAX_INSTRUCTIONS_PER_VECTOR  16

////////////////////////////////////////////////////////////////////////////////
/////////////////////  Control Instruction List  ///////////////////////////////
////////////////////////////////////////////////////////////////////////////////

class TControlInsList: public TDiagBase {
  private:
    const TDataAddress    dataAddress;
    int32                 currentIndex;
    TCpmControlInsGroup*  listOfCpmInsGroups[ MAX_INSTRUCTIONS_PER_VECTOR ];
    TDpmControlInsGroup*  listOfDpmInsGroups[ MAX_INSTRUCTIONS_PER_VECTOR ];
    boolean  NullOutInstructionGroupPointers( );

    //  before we write the instructions we need to clear the control ins memories
    boolean  ClearPreviousInstructions( );
    
  public:
    TControlInsList( const TDataAddress );
    ~TControlInsList( );

    boolean  Write( ); 
    boolean  Append( const TString& );   // add a ins group to the list
};


////////////////////////////////////////////////////////////////////////////////
/////////////////////  Pattern Instruction List  ///////////////////////////////
////////////////////////////////////////////////////////////////////////////////


class TPatternInsList: public TDiagBase {
  private:
    //  before we write the instructions we need to clear the control ins memories
    boolean          NullOutInstructionGroupPointers( );
    virtual boolean  ClearPreviousInstructions( );
  protected:
    TDataAddress  dataAddress;
    int32         currentIndex;

    TPatternInsGroup  *instructionGroup[ MAX_INSTRUCTIONS_PER_VECTOR ];

  public:
    TPatternInsList( const TDataAddress  );
    virtual ~TPatternInsList( );

    virtual boolean Append( const TString& ) = 0;
    virtual boolean Write( );
};

class TDpmPatternInsList: public TPatternInsList {
  private:
  public:
    TDpmPatternInsList( const TDataAddress );
    ~TDpmPatternInsList( );

    boolean Append( const TString& );
    //boolean Write( );
};

// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
