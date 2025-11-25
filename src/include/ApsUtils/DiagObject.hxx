//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: DiagObject.hxx
// Created: Nov 02, 1995
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/30/96  -jmd-  Adapting all classes to D50
//  08/02/96  -jmd-  Added WriteToBuffer( )
//  08/07/96  -jmd-  Adding TDiagObjAttr class




#ifndef DIAGOBJECT_HXX
#define DIAGOBJECT_HXX

#include <./ApsUtils/ApsAddress.hxx>
#include <./ApsUtils/EnumsDgo.h>
#include <./ApsUtils/FileData.hxx>
#include <./ApsUtils/DiagObjAttr.hxx>


//////////////////////////////////////////////////////////////////////
//////////////////////////  DiagObj Type /////////////////////////////
//////////////////////////////////////////////////////////////////////



class TDiagObjType: public TDiagBase {
  private:
    boolean       Initialize( );
    EDiagObjType  diagObjType;
    boolean       MatchTypeFromString( TString& );
  public:
    TDiagObjType( char * );
    TDiagObjType( TString& );
    TDiagObjType( EDiagObjType );
    char *GetDiagObjTypeName( );

    boolean operator==( TDiagObjType& );
    boolean operator!=( TDiagObjType& );
    
};


//////////////////////////////////////////////////////////////////////
//////////////////////////  DiagObj Name /////////////////////////////
//////////////////////////////////////////////////////////////////////

class TDiagObjName:public TString {
  private:
  public:
    TDiagObjName( TString& );
    TDiagObjName( char * );
};


//////////////////////////////////////////////////////////////////////
//////////////////////////    DiagObj    /////////////////////////////
//////////////////////////////////////////////////////////////////////

//  All TDiabObj derived objects will receive a TDiagObjType name reference.  If
//  that name equates to the name assigned to a class derived from TDiagObj
//  then that class will be "fully" constructed.
//
//  Essentially all derived classes of TDiagObj will be constructed up to the
//  point where the objects found in the source file do not match those objects
//  in the TDiagObj derived classes.
//
//  When the TDiagObj is constructed the TFileData object will be pointing to the
//  line after:
//              "DiagObjType  DiagObjName = {"
//
//  The TDiagObjType and the TDiagObjName objects will be passed to the TDiagObj
//  constructor.
//
class TDiagObj: public TDiagBase {
  private:
    TDiagObjType  diagObjType;
    TDiagObjName  diagObjName;  //  local object
  protected:
    TFileData     *fileData;     //  reference
    TDiagObjAttr  *diagObjAttr;  //  reference

    //  This will look at the last valid line read from the source file
    //  and check to see if it is the last line of the diag object.  Essentially
    //  it will look to see if the line contains a "}" char with no ";"
    boolean  IsItTheLastLineOfTheDiagObject( );
  public:
    TDiagObj( TFileData *,
              TDiagObjType&,
              TDiagObjName&,
              TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TDiagObj( );

    //  Write the DiagObj to the system resources
    virtual boolean Write( ) = 0;

    virtual const boolean  WriteToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32    *GetPinDataArray( const int32 pinNumberIn = ~0 );  // pin in tilda format

    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distinct read buffer
    //  routines.
    virtual const int32  *GetPinEnableDataArray( const int32 pinNumberIn = ~0 );
    virtual const int32  *GetPinMaskDataArray( const int32 pinNumberIn = ~0 );
    
};

//////////////////////////////////////////////////////////////////////
//////////////////////////  DiagObj List /////////////////////////////
//////////////////////////////////////////////////////////////////////


class TDiagObjRecord {
    friend class TDiagObjList;
  private:
    TDiagObj        *currentDiagObj;
    TDiagObjRecord  *nextDiagObjRecord;
    
    TDiagObjRecord( TDiagObj * );
  public:
};

class TDiagObjList {
  private:
    TDiagObjRecord  *firstDiagObjRecord;
    TDiagObjRecord  *lastDiagObjRecord;
    //    TDiagObjRecord  *Find( const TDiagObj * );
  public:
    TDiagObjList( );
    ~TDiagObjList( );

    boolean  Append( TDiagObj *newDiagObj = NULL );
    int      GetPositionInList( const TDiagObj *diagObjToFind );
    TDiagObj *GetDiagObj( int positionInList = 0 );
    boolean  Remove( TDiagObj *diagObjToRemove );
};








// Local Variables:
// mode: c++
// End:
#endif
