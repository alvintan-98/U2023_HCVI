/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFFBuildRepair_noBmp.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 03/23/12 09:11:58
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFFBuildRepair_noBmp.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                       ***/
/***                                                                       ***/
/***                    File Name:  TIFFBuildRepair_noBMP.hxx              ***/
/***                                                                       ***/
/***                                                                       ***/
/***      Revision History:                                                ***/
/***  law   1.1     03/01/12    First release - rewrite to work with       ***/
/***                            new objects created in TIMbistDataND_noBMP.***/
/***                            Changes needed to handle large memory      ***/
/***                            devices seen in C014.P ASICs               ***/
/*****************************************************************************/

// *********************************************************************
// * This program is developed by Lance Wilcox, TI Custom BU
// *
// * This routine is supported by enVision R15.4.X OS and later
// * Module : TIFFBuildRepair_noBMP.hxx
// * Purpose: Source file for TIFFBuildRepair_noBMP
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * L.Wilcox    02/13/12       initial version
//
// IMPORT LIBRARIES ****************************************************/

#if !defined(_TIFFBUILDREPAIR_HXX_)
#define _TIFFBUILDREPAIR_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.hxx>
#include <MFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************
class cifData 
{
  public:
    cifData();
    ~cifData();
    cifData *operator= ( const cifData* );
    void setBitmapName( char* a ) { strcpy( BitmapName, a ); }
    void setRepairType( char* a ) { RepairType = strstr( a, "ROW" )? true : false; }
    void setEnaPos( char* a )     { EnaPos = strstr( a, "MSB" )? false : true; }
    void setBitOrder( char* a )   { bitOrder = strstr( a, "DEC" )? false : true; }
    void setNumBits( int a )      { numBits = a; }
    void setSector( int a )       { sector = a; }
    void setIndexRef( int a )     { indexRef = a; }
    const int getNumBits() const     { return numBits; }
    const int getSector() const      { return sector; }
    const bool getBitOrder() const   { return bitOrder; }
    const bool getRepairType() const { return RepairType; }
    const bool getEnaPos() const     { return EnaPos; }
    const int getIndexRef() const      { return indexRef; }
    const char* getBitmapName() const { return BitmapName; }
    void getRepairStr( int, char* );    
  private:
    char* BitmapName;
    bool  RepairType;
    bool  EnaPos;
    bool  bitOrder;
    int   numBits;
    int   sector;
    int   indexRef;
        //need startBit???
};


class cif{
  public:
    cif();
    cif( const char*, const int );
    ~cif();
    cif *operator= ( const cif* );
    void setTimeStamp( int a )    { TimeStamp = a; }
    void setFullPath( const char* a )   { strcpy( FullPath, a ); }
    void setName( const char* a ) { strcpy( Name, a ); }
    const int getTimeStamp() const   { return TimeStamp; }
    const char* getFullPath() const  { return FullPath; }
//    const char* getSolnStr( int site ) { return solnString[ site ]; }
    const char* getName() { return Name; }
    const int getCifIndex() { return maxCifIndex; }
    bool checkForChange( ); //const char* );
    void makeFullPath( const char*, char* );
    int32 readCIFfile( const boolean );
        //get double free coruption error with this
        //better way???
    cifData getCifDataElem( int xx ) { return cifArr[xx]; }
    int getCifDataIdxRef( int arrIdx ) { return cifArr[ arrIdx ].getIndexRef(); }
    const int getCifDataSector( int arrIdx ) { return cifArr[ arrIdx ].getSector(); }
    const char* getCifDataBitmapName( int arrIdx ) { return cifArr[ arrIdx ].getBitmapName(); }
    void getCifDataRepairStr( int arrIdx, int soln, char *ret ) { cifArr[ arrIdx ].getRepairStr( soln, ret ); }
    void setCifDataIdxRef( int arrIdx, int val ) { cifArr[ arrIdx ].setIndexRef( val ); }
    const int getCifDataNumBits( int arrIdx ) { return cifArr[ arrIdx ].getNumBits(); }
    const bool getCifDataRepairType( int arrIdx ) { return cifArr[ arrIdx ].getRepairType(); }
    
  private:
    char* Name;
    char* FullPath;
    int32 TimeStamp;
    cifData* cifArr;
    int cifArrSize;
    int maxCifIndex;
    int BitsInChain;
    int numSites;

};

class TIFFBuildRepair_noBMP : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIFFBuildRepair_noBMP( void );
      ~TIFFBuildRepair_noBMP( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );

   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      ev_multi_int32                      NumBitsInChain;
      EV_String                           FuseChainConfigFile;
      ev_multi_int32                      RepairChainStartRow;
      ev_multi_int32                      RepStartCol;
      boolean                             Datalog;
      ev_multi_str                        ReturnString;
      ev_multi_int32                      ReturnStartRow;
}; // class TIFFBuildRepair_noBMP */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIFFBuildRepair_noBMP_ARGUMENT_ARRAYS \

#endif // _TIFFBUILDREPAIR_HXX_
