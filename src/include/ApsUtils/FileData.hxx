//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: FileData.hxx
// Created: Sep 28, 1995
// Description:
//
// History:
//
// 96/01/12  -jmd-  Added ablity to access the last line read from file in TFileData/TFileLine
// 05/07/96  -jmd-  Added TDiskFileDescription::IsPathIncludedWithFileName( void )
//  05/08/96  -jmd-  Added D50 compatibility.
//  07/29/96  -jmd-  Adapted all classes for D50


#ifndef FILEDATA_HXX
#define FILEDATA_HXX

#include <./ApsUtils/ApsAddress.hxx>


///////////////////////    File I/O classes   //////////////////////////

class TLineNumber {
  private:
    int32  lineNumber;
  protected:
  public:
    TLineNumber( const int32 = 0 );

    void SetLineNumber( const int32 );
    const int32 GetValue( ) const { return lineNumber; };

    void     operator++( );
    boolean  operator==( const TLineNumber& ) const;
    boolean  operator!=( const TLineNumber& ) const;
};

class TLineTerm: public TString {
  private:
  protected:
  public:
    TLineTerm( const char * );
};

class TFileName: public TString {
  private:
  protected:
  public:
    TFileName( const TString & );
    TFileName( const char * );
};

class TLineData: public TString {
  private:
  protected:
  public:
};

/////////////////////////////////////////////////////////////////////
///////////////////////  File Position  /////////////////////////////
/////////////////////////////////////////////////////////////////////

//
//  These two derived classes are forward declared to satisfy the
//  CastTo...( ) member functions.
//
class TDiskFilePosition;
class TArrayFilePosition;

class TFilePosition: public TDiagBase {
  private:
  protected:
    TLineNumber      currentLineNumber;
    
    //virtual int32   GetActualPosition( ) const = 0;
    
  public:
    TFilePosition( );
    TFilePosition( const TLineNumber );
    TFilePosition( const TFilePosition& );
    virtual ~TFilePosition( );     //  to guarantee an abstract base class

    const TLineNumber  GetLineNumber( ) const { return currentLineNumber; };

    //  these two functions are only applicable to thier respective derived
    //  classes.  If you try to GetDiskPosition( ) from a TArrayFilePosition*
    //  then you will get a -1, and vice versa for GetArrayPosition( )

    //  By setting the line number you also update the actualPosition thus it needs to be virtual
    virtual boolean SetLineNumber( const TLineNumber ) = 0;
    virtual boolean SetLineNumber( const int32 )       = 0;

    virtual TArrayFilePosition*  CastToTArrayFilePosition( ) { return NULL; };
    virtual TDiskFilePosition*   CastToTDiskFilePosition( )  { return NULL; };

    /*
    virtual void     Increment( )                          = 0;  // instead of ++
    virtual boolean  IsEqualTo( const TFilePosition * )    = 0;  //  ==
    virtual void     IsAssignedTo( const TFilePosition * ) = 0;  //  =
    */
    
    TFilePosition&  operator=( const TFilePosition& );
    virtual void            operator++( ) = 0;
    boolean         operator==( const TFilePosition& ) const;
    boolean         operator!=( const TFilePosition& ) const;

};

class TDiskFilePosition: public TFilePosition {
  private:
    FILE      *filePointer;
    int32     actualPosition;
    
    boolean  InitActualPosition( );    //  read the disk position via ftell( )
  protected:
  public:
    TDiskFilePosition( );
    TDiskFilePosition( const TLineNumber, FILE * );
    TDiskFilePosition( const TDiskFilePosition& );
    //~TDiskFilePosition( );
    
    void      SetFilePointer( FILE * );
    boolean   SetLineNumber( const TLineNumber );   //  this will also update the actual disk file position
    boolean   SetLineNumber( const int32 );
    int32     GetDiskPosition( ) const;             //  return the acutal disk file position
    boolean  SetActualPosition( );

    TDiskFilePosition*  CastToTDiskFilePosition( ) { return this; };
    
    /*
    void     Increment( );                           // instead of ++
    boolean  IsEqualTo( const TFilePosition * );     //  ==
    void     IsAssignedTo( const TFilePosition * );  //  =
    */
    
    TDiskFilePosition&  operator=( const TDiskFilePosition& );
    void                operator++( );
    boolean             operator==( const TDiskFilePosition& ) const;
    boolean             operator!=( const TDiskFilePosition& ) const; 


};

class TArrayFilePosition: public TFilePosition {
  private:
    char        *filePointer;
    char        *actualPosition;

  protected:
  public:
    TArrayFilePosition( );
    TArrayFilePosition( const TLineNumber, char *filePointerIn = NULL );
    TArrayFilePosition( const TArrayFilePosition& );
    //~ArrayFilePosition( );
    
    //void     SetFilePointer( char * );
    boolean  SetLineNumber( const TLineNumber );  //  also updates the actual array position
    boolean  SetLineNumber( const int32 );
    char     *GetArrayPosition( );                //  return a pointer to the current position in the static array
    void     SetArrayPosition( char *);
    void     SetArrayPosition( const int32 );     // an offset is given

    TArrayFilePosition*  CastToTArrayFilePosition( ) { return this; };
    
    /*
    void     Increment( );                           // instead of ++
    boolean  IsEqualTo( const TFilePosition * );     //  ==
    void     IsAssignedTo( const TFilePosition * );  //  =
    */
    
    TArrayFilePosition&  operator=( const TArrayFilePosition& );
    void                 operator++( );
    boolean              operator==( const TArrayFilePosition& ) const;
    boolean              operator!=( const TArrayFilePosition& ) const; 
    
};


/////////////////////////////////////////////////////////////////////////
/////////////////////////  File Description  ////////////////////////////
/////////////////////////////////////////////////////////////////////////

class TFileDescription: public TDiagBase {
  private:
  protected:
    const TFileName  fileName;
  public:
    TFileDescription( const TFileName& );

    virtual const char  *GetFullFilePathAndName( ) const = 0;    // used for fopen( )
    virtual char  *GetFilePointer(  ) const = 0;
};

class TDiskFileDescription: public TFileDescription {
  private:
    const TString  filePath;
    const TString  *fullPathAndName;
    const boolean  IsPathIncludedWithFileName( void );  // checks for a "/"
  protected:
  public:
    TDiskFileDescription( const TFileName& );    //  path omitted
    TDiskFileDescription( const TFileName&, const TString& );
    ~TDiskFileDescription( );
    const char  *GetFullFilePathAndName( ) const;    // used for fopen( )
};

class TArrayFileDescription: public TFileDescription {
  private:
    char  *filePath;
  protected:
  public:
    TArrayFileDescription( const TFileName&, char * );
          char  *GetFilePointer(  ) const;
};


/////////////////////////////////////////////////////////////////////////
/////////////////////////  File Line  ///////////////////////////////////
/////////////////////////////////////////////////////////////////////////


class TFileLine: public TDiagBase  {
  private:
  protected:
    TFilePosition  *endOfFile;             // to indcate EOF
    TFilePosition  *rawFilePosition;       // the current absolute file pointer position
    TFilePosition  *adjustedFilePosition;  // the position of the beginning of the valid line
    TString        *lineData;              //  storage for the last valid line read
    
    boolean  RemoveComments( );            //  remove comments from lineData object
    virtual  boolean  ReadRawLine( ) = 0;  //  read a raw line of data from the source file
  public:
             TFileLine( );
   virtual  ~TFileLine( );

    TLineNumber              GetLineNumber( );
    boolean                  EndOfFile( ) const;                      // to flag EOF
    virtual boolean          SetFilePosition( const TFilePosition* ) = 0;
    TFilePosition*           GetFilePosition( ) const; 

    //  get a line of modified data from the file.  The inputted TString pointer
    //  will be assigned to that line read from the file
    //    virtual boolean  GetLine( TString * ) = 0;
    virtual TString&  GetLine( ) = 0;

    
};

class TDiskFileLine: public TFileLine {
  private:
    FILE     *filePointer;     //  fgets( ) doesnt like const FILE *
    TString  *fileBuffer;      //  used to store a single line of file data
    
    boolean  ReadFile( );      //  used by ReadRawLine( ) to access file data
  protected:
    boolean  ReadRawLine( );
  public:
    TDiskFileLine( FILE * );
    ~TDiskFileLine( );

    boolean         SetFilePosition( const TFilePosition* );  // sets the adjusted file position
    //TFilePosition*  GetFilePosition( ) const;                // gets the adjusted file position
    TString&  GetLine( );
};

class TArrayFileLine: public TFileLine {
  private:
    char  *filePointer;
    char  *fileBuffer;            //  used to store a single line of file data

  protected:
    boolean  ReadRawLine( );
  public:
    TArrayFileLine( char * );
    ~TArrayFileLine( );

    boolean         SetFilePosition( const TFilePosition* );  // sets the adjusted file position
    //TFilePosition*  GetFilePosition( ) const;                // gets the adjusted file position
    TString&  GetLine( );
};



/////////////////////////////////////////////////////////////////////////
/////////////////////////  File Data  ///////////////////////////////////
/////////////////////////////////////////////////////////////////////////

class TFileData: public TDiagBase {
  private:
    //    TFilePosition     currentFilePosition;
    //    TLineTerm         lineTermination;
  protected:
    TFileDescription  *fileDescription;
    TFileLine         *fileLine;       //  local object
    virtual boolean   OpenFile( ) = 0;
    virtual boolean   CloseFile( ) { return TRUE; };
  public:
    TFileData( );
    virtual ~TFileData( );

    boolean        SetFilePosition( TFilePosition* );
    TFilePosition  *GetFilePosition( ) const;
    TLineNumber    GetLineNumber( );

    boolean         EndOfFile( ) const;     // to flag EOF
    TString&        GetValidLineFromFile( );
    const TString&  GetTheLastLineReadFromFile( ) const;
};

class TDiskFileData: public TFileData {
  private:
    FILE  *filePointer;     // pointer to a disk file
  protected:
  public:
    TDiskFileData( TDiskFileDescription * );
    ~TDiskFileData( );

    //boolean            SetFilePosition( const TDiskFilePosition& );
    //TDiskFilePosition  GetFilePosition( ) const;
    boolean OpenFile( );
    boolean CloseFile( );
};

class TArrayFileData: public TFileData {
  private:
    char  *filePointer;   // pointer to a static array
  protected:
  public:
    TArrayFileData( TArrayFileDescription * );
    ~TArrayFileData( );

    //boolean             SetFilePosition( const TArrayFilePosition& );
    //TArrayFilePosition  GetFilePosition( ) const;
    boolean OpenFile( );
};



// Local Variables:
// mode: c++
// End:
#endif

