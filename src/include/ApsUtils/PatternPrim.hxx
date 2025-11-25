//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: PatternPrim.hxx
// Created: Nov 13, 1995
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted classes to D50



#ifndef PATTERNPRIM_HXX
#define PATTERNPRIM_HXX

#include <./ApsUtils/ApsAddress.hxx>
#include <./ApsUtils/FileData.hxx>
#include <./ApsUtils/EnumsDgo.h>
#include <./ApsUtils/SystemMemory.hxx>
#include <./ApsUtils/InsDgo.hxx>
#include <./ApsUtils/DiagObject.hxx>




const TString       kZeroMemoryDataString( "H00000000" );
const TDataAddress  kNullDataAddress( -1 );



////////////////////////////////////////////////////////////////////
/////////////////////////////  Label  //////////////////////////////
////////////////////////////////////////////////////////////////////

class TLabel: public TString {
  private:
  public:
    TLabel( char *inputText = NULL );
    TLabel( TString& );
};



////////////////////////////////////////////////////////////////////
///////////////////////////  Label Table ///////////////////////////
////////////////////////////////////////////////////////////////////

class TLabelAddressPair {
    friend class       TLabelTable;
    
  private:
    // record information
    TLabel             label;
    TDataAddress       dataAddress;
    TLabelAddressPair  *nextPair;
    
    TLabelAddressPair( TLabel newLabel,
                       TDataAddress newDataAddress,
                       TLabelAddressPair *newNextPair = NULL );
  public:
};

class TLabelTable: public TDiagBase {
  private:
    TLabelAddressPair  *labelAddressPairList;
    TLabelAddressPair  *startOfList;
    TLabelAddressPair  *endOfList;
    int32               numberOfRecords;
    

    TLabelAddressPair  *GotoEndOfList( );
    TLabelAddressPair  *GotoStartOfList( );
    
  public:
    TLabelTable( );
    ~TLabelTable( );

    void          Display( void );

    boolean       Insert( TLabel&, TDataAddress& );
    boolean       Append( TLabel&, TDataAddress& );
    TDataAddress  GetDataAddress( TLabel& searchLabel );
    int32         GetNumberOfRecords( ) const;
    //    boolean       Remove( TLabel&, TDataAddress& );
    //    boolean       RemoveAll( );
    boolean       IsPresent( TLabel& );
    boolean       IsEmpty( );
};

////////////////////////////////////////////////////////////////
///////////////////////  Pattern Type  /////////////////////////
////////////////////////////////////////////////////////////////

class TPatternType: public TDiagBase {
  private:
    EPatternType  patternType;
    EPatternType  FindPatternTypeFromString( TString& );
  public:
    TPatternType( EPatternType );
    TPatternType( TString& );
    TPatternType( char * );
};


////////////////////////////////////////////////////////////////
/////////////////////////  Pin Def  ////////////////////////////
////////////////////////////////////////////////////////////////

// used in Pattern_dgo

class TPinDef {
  private:
    TString  pinDef;
  public:
    TPinDef( TString& );
    TPinDef( char * );

    TString GetPinDef( ) const;
};


///////////////////////////////////////////////////////////////////
/////////////////////  Pattern Info  //////////////////////////////
///////////////////////////////////////////////////////////////////


class TPatternInfo:  public TDiagBase {
  private:
    void  GetLoadAddressFromFile( );
  protected:
    TFileData           *fileData;
    const TPatternType  *patternType;  
    TLoadAddress        *loadAddress;  // local object
    TLabelTable         *labelTable;   // local object
  public:
    TPatternInfo( const TPatternType *, TFileData * );
    virtual ~TPatternInfo( );

    const TLoadAddress  GetLoadAddress( ) const;
    void SetLoadAddress( const TLoadAddress );

    virtual void SetPinDef( const TPinDef ) { };

    TLabelTable*  GetLabelTable( ) const { return labelTable; };
};

class TVectorPatternInfo: public TPatternInfo {
  private:
    TPinDef       *pinDef;   // local object
    void  GetPinDefFromFile( );
  protected:
  public:
    TVectorPatternInfo( const TPatternType *, TFileData * );
    ~TVectorPatternInfo( );
    void SetPinDef( const TPinDef );
};


// Local Variables:
// mode: c++
// End:
#endif
