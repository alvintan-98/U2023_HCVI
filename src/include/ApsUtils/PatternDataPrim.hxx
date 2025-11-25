//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: PatternDataPrim.hxx
// Created: Feb 03, 1996
// Description:
//
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted classes to D50
//  08/02/96  -jmd-  Added TPatternData::LoadPatternToBuffer( )
//  08/07/96  -jmd-  Added TDiagObjAttr class




#ifndef PATTERNDATAPRIM_HXX
#define PATTERNDATAPRIM_HXX

#include <./ApsUtils/ApsAddress.hxx>
#include <./ApsUtils/FileData.hxx>
#include <./ApsUtils/EnumsDgo.h>
#include <./ApsUtils/SystemMemory.hxx>
#include <./ApsUtils/InsDgo.hxx>
#include <./ApsUtils/DiagObject.hxx>

#include <./ApsUtils/PatternPrim.hxx>
#include <./ApsUtils/PatternDataLine.hxx>


////////////////////////////////////////////////////////////////////
////////////////////  Pattern Data Class  //////////////////////////
////////////////////////////////////////////////////////////////////

class TPatternData: public TDiagBase {
  private:
  protected:
    TFilePosition  *patternDataFilePosition;   // the start of the pattern data
    TLoadAddress   *loadAddress;
    TLabelTable    *labelTable;
    TPatternInfo   *patternInfo;
    TDiagObjAttr   *diagObjAttr;  // reference to TDiagObjSource's diagObjAttr

    virtual void  ConfirmFilePosition( );      // make sure file position is "Data = {"
    virtual void  SaveFilePosition( ) = 0;
    void          ResetFilePosition( );
    boolean       BuildLabelTable( );

    TFileData      *fileData;
    TDataAddress   *currentPatternDataAddress;
    TDataAddress   lastPatternDataAddress;  // address of the last pattern line
    TString        *patternDataLineString;
    TLabel         *currentLabel;
    TDataLine      *dataLine;

    TDataLine      **dataLineArray;
    int32          bufferSize;            // max pattern lines stored into dataLineArray
    int32          numberOfPatternLines;  // number of pattern lines stored into dataLineArray
    
    //  The pinDataArray will hold the pin data that was loaded into the pattern buffer
    //  by the LoadPatternToBuffer( ) member function.  The pinDataArray will point to
    //  an array of int32 that represent one tester pin's pin hi/low data in a per pin
    //  format.  The number of vectors available is determined by the bufferSize member.
    //  The data in the pinDataArray is updated by the GetPinDataArray( ) member.
    int32           *pinDataArray;   // used for D50 Enable memory in TEmmPatternData class

    void         CreateDataLineArray( );  
    void         CreatePinDataArray( );    // D50 TEmmPatternData creates Enable memory pinDataArray

    boolean      IsItLabelOnlyLine( );       // ex: "$Label;"
    boolean      SubstituteDataAddressForLabel( );
    boolean      ExtractLabel( char * );
    boolean      ReplaceLabels( );
    boolean      RemoveLineTermination( );   // removes ";" from patternDataLineString
  public:
    //  TPatternData class is constructed with a TFileData pointer that currently
    //  has the file position pointing at the line just after "Data = {".  
    TPatternData( TFileData *, TPatternInfo *, TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TPatternData( );

            boolean  ReadPatternDataLineFromFile( );
    virtual boolean  LoadPatternToMemory( ) = 0;

    virtual const boolean  LoadPatternToBuffer( const int32 bufferSizeIn = kDefaultDiagObjBufferSize );

    const int32  GetNumberOfPatternLines( ) const;

    //  updates the pinDataArray with one pins' pin hi/low data.
    virtual const int32  *GetPinDataArray( const int32 pinNumberIn = ~0 );  // pin in tilda format

    //  Since on the D50 the enable and the mask memories are separate yet
    //  the EMM text pattern file contains both we need distint read buffer
    //  routines.
    virtual const int32  *GetPinEnableDataArray( const int32 pinNumberIn = ~0 );
    virtual const int32  *GetPinMaskDataArray( const int32 pinNumberIn = ~0 );
};

class TDiskPatternData: public TPatternData {
  private:
  protected:
    void  SaveFilePosition( );
  public:
    TDiskPatternData( TFileData *, TPatternInfo *, TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TDiskPatternData( );

     //  updates the pinDataArray with one pins' pin hi/low data.
    virtual const int32  *GetPinDataArray( const int32 pinNumberIn = ~0 );  // pin in tilda format

};

class TArrayPatternData: public TPatternData {
  private:
  protected:
    void  SaveFilePosition( );
  public:
    TArrayPatternData( TFileData *, TPatternInfo*, TDiagObjAttr *diagObjAttrIn = NULL );
    virtual ~TArrayPatternData( );
};


///////////////////////////////////


class TDiskVectorPatternData: public TDiskPatternData {
  private:
  protected:
    TDataAddress tmpDataAddress;
  public:
    TDiskVectorPatternData( TFileData *, TPatternInfo*, TDiagObjAttr *diagObjAttrIn = NULL );
};

class TArrayVectorPatternData: public TArrayPatternData {
  private:
  protected:
  public:
    TArrayVectorPatternData( TFileData *, TPatternInfo*, TDiagObjAttr *diagObjAttrIn = NULL );
};



// Local Variables:
// mode: c++
// c-file-style: "enVision"
// End:
#endif
