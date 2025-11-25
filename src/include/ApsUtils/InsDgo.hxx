//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: InsDgo.hxx
// Created: Oct 02, 1995
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50


#ifndef INSDGO_HXX
#define INSDGO_HXX

#include <./ApsUtils/InsPrim.hxx>
#include <./ApsUtils/ControlIns.hxx>
#include <./ApsUtils/PatternIns.hxx>
#include <./ApsUtils/InsData.hxx>
#include <./ApsUtils/InsGroup.hxx>
#include <./ApsUtils/InsList.hxx>



#define MAX_LENGTH_OF_INS_GROUP_STRING  256


///////////////////////////////////////////////////////////////////////
/////////////////////  Instructions Class  ////////////////////////////
///////////////////////////////////////////////////////////////////////

//
//  TInstructions Class
//
//  This class accepts a string containing all of the instructions of
//  a single vector
//
class TInstructions: public TDiagBase {
  protected:
    TString                instructionString;
    TDataAddress           dataAddress;
    TInstructionGroupList  *insGroupList;    // holds all of the instruction groups     
    int32                  numberOfInsGroups;
   
  public:
    TInstructions( const TString&, const TDataAddress );
    ~TInstructions( );

    virtual boolean Write( ) = 0;
};

class TCpmInstructions: public TInstructions {
  private:
    TControlInsList  *insList;
  public:
    TCpmInstructions( const TString&, const TDataAddress );
    ~TCpmInstructions( );
    boolean Write( ); 
};

class TDpmInstructions: public TInstructions {
  private:
    TDpmPatternInsList  *insList;
  public:
    TDpmInstructions( const TString&, const TDataAddress );
    ~TDpmInstructions( );
    boolean Write( );
};

// Local Variables:
// mode: c++
// End:
#endif
