//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: DiagObjSrc.hxx
// Created: Sep 26, 1995
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50
//  08/02/96  -jmd-  Added WriteDiagObjToBuffer( ), GetPinDataArray( )
//  08/07/96  -jmd-  Adding TDiagObjAttr class to TDiagObjSource class





#ifndef DIAGOBJSRC_HXX
#define DIAGOBJSRC_HXX

#include <./ApsUtils/ApsAddress.hxx>
#include <./ApsUtils/DiagObjAttr.hxx>
#include <./ApsUtils/FileData.hxx>
#include <./ApsUtils/EnumsDgo.h>
#include <./ApsUtils/PatternDgo.hxx>





////////////////////////////////////////////////////////////////
//////////////////////  DiagObjSource  /////////////////////////
////////////////////////////////////////////////////////////////

//
//  The TDiabObjSource will be passed a TFileDescription when constructed.
//  The TFileData object will then be created and the first valid line of
//  the file will be read.  This line should be a reference to a diag object.
//
class TDiagObjSource: public TDiagBase {
  private:
  protected:
    TDiagObj          *diagObj;
    TFileDescription  *fileDesc;     
    TFileData         *fileData;    // local object
    TDiagObjList      *diagObjList; // local object
    TDiagObjAttr      *diagObjAttr; // local object

    //  The diagObjType is to be used to determine which TDiagObj derived class
    //  is to be constructed
    TDiagObjType      *diagObjType; // local object
    TDiagObjName      *diagObjName; // local object
    
    // The patternType is a local object to be used to identify which TPattern_dgo derived class
    // is to be constructed.
    TPatternType      *patternType; 

    virtual boolean  GetDiagObjTypeAndName( TString& );
    virtual boolean  LoadPatternDiagObj( )             = 0;
    void             CreateDiagObjAttr( );
  public:
    TDiagObjSource( );
    virtual ~TDiagObjSource( );

    virtual boolean  LoadDiagObj( )  = 0;
    virtual boolean  WriteDiagObj( );
    
    virtual const boolean  WriteDiagObjToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
    virtual const int32    *GetPinDataArray( const int32 pinNumberIn = ~0 );  // pin in tilda format

    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distint read buffer
    //  routines.
    virtual const int32  *GetPinEnableDataArray( const int32 pinNumberIn = ~0 );
    virtual const int32  *GetPinMaskDataArray( const int32 pinNumberIn = ~0 );

    TDiagObjAttr           *GetDiagObjAttr( ) const;
};


//////////////////////////////////////////////////////////////////////////
///////////////////  Disk File Diag Object Source  ///////////////////////
//////////////////////////////////////////////////////////////////////////


class TDiskFileDiagObjSrc: public TDiagObjSource {
  private:
  protected:
    boolean  LoadPatternDiagObj( );
  public:
    TDiskFileDiagObjSrc( const char * );     // file name
    TDiskFileDiagObjSrc( TDiskFileDescription * );
    ~TDiskFileDiagObjSrc( );
    
    boolean  LoadDiagObj( );
    boolean  WriteDiagObj( );
    
    //virtual const boolean  WriteDiagObjToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
};


//////////////////////////////////////////////////////////////////////////
///////////////////////  Array Diag Object Source  ///////////////////////
//////////////////////////////////////////////////////////////////////////

class TArrayDiagObjSrc: public TDiagObjSource {
  private:
  protected:
    boolean  LoadPatternDiagObj( );
  public:
    TArrayDiagObjSrc( const int32 * );         //  pointer to static array
    TArrayDiagObjSrc( TArrayFileDescription * );
    ~TArrayDiagObjSrc( );

    boolean  LoadDiagObj( );
    boolean  WriteDiagObj( );
    
    //virtual const boolean  WriteDiagObjToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );
};




// Local Variables:
// mode: c++
// End:
#endif
