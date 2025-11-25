/***********************************************************************   
                        SCCS    INFO                                    
    
        MODULE          : TIOutputESDABitmap.hxx                   
        VERSION NO.     : 1.1   
        FILE CREATED    : 04/05/04 19:03:41   
        PREVIOUS DELTA  : 04/09/03 22:35:08   
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIOutputESDABitmap.hxx   
        copyright         Texas Instruments, Inc.   
    
 ***********************************************************************/   
   
   
/***********************************************************************/   
/***                    TI Standard Program Template                 ***/   
/***                                                                 ***/   
/***                    File Name:  TIOutputESDABitmap.hxx           ***/   
/***                                                                 ***/   
/***                                                                 ***/   
/***      Revision History:                                          ***/   
/***  hho   1.1     04/09/03    First release of TIOutputESDABitmap  ***/   
/***                            to standard program.                 ***/   
/***********************************************************************/   
   
//******************************************************************************   
//   
//  Module : TIOutputESDABitmap.hxx   
//  Purpose: Header file for TIOutputESDABitmap   
//   
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE   
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.   
//   
//******************************************************************************   
   
#if !defined(_TIOutputESDABitmap_HXX_)   
#define _TIOutputESDABitmap_HXX_   
   
// IMPORT LIBRARIES ************************************************************   
   
#include <tm_globals.h>   
#include <MFMid.hxx>   
#include <MemoryBitMap.hxx>   
   
   
   
// CONSTANT DECLARATION ********************************************************   
   
#if !defined(__DATE__)   
#define __DATE__ "NoDate"   
#endif   
   
#if !defined(__TIME__)   
#define __TIME__ "NoTime"   
#endif   
   
// CLASS DECLARATION ***********************************************************   
   
   
struct MemInfoArray {   
    char BitMapName[128];   
    int MemId;   
    int RStart;   
    int CStart;   
    int REnd;   
    int CEnd;   
    int RWords;                 /* number of 32 bit words on row axis */   
    int RWordsToCpy;            /* number of words on row axis that we want to copy*/   
    int RRem;                   /* remainder over the number of 32 bit words */   
    int CWords;                 /* number of 32 bit words on column axis */   
    int CWordsToCpy;            /* number of words on column axis that we want to copy*/   
    int CRem;                   /* remainder over the number of 32 bit words */   
    int RSize;   
    int CSize;   
};   
   
class waferdata    
{   
    public:   
        
      waferdata(); //constructor   
      ~waferdata(); //destructor   
   
      //Services   
      char *                  GetCurrentTime ();   
      int32                   OutputESDAtoFile (int32 site, ev_MemCacheSite *Sitedata, FILE *fp, MemInfoArray MemInfo);   
      int32                   NewWafer(char *Pathname);   
   
      //Data   
      unsigned32 (*Func)(ev_MemCacheSite *, int, int &);   
      int32   BId;   
      boolean RowOrient;   
      char t1[512];   
      char DotMoveTouchStr[512];   
      char ProgName[512];   
      char WaferID[512];   
      char CurWaferID[512];   
      char ScribeLot[512];   
      char SMSLotNum[512];   
      char CurPathname[512];   
      char WaferStr[3];   
      char *Fabcode;   
      char *LotNum;   
      char *Wafer;   
      char *Chksum;   
};   
   
class TIOutputESDABitmap : public evm_BaseMFMethod   
{   
   public:    
      enum unitorxy { Unit_Mode = 0,   
                      XY_Mode = 1   
      }; // enum unitorxy   
      enum execmode { CreateGlobalBitmap = 0,   
                      SaveGlobalBitmap = 1,   
                      CreateAndSaveGlobalBM = 2   
      }; // enum execmode   
   
      // The following functions are to be coded by the MicroFlow programmer.   
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); }    
      ev_multi_boolean        Execute( void );   
      virtual void            StartUp( void );   
      virtual boolean         ParamCheck( void );   
      virtual void            Reset( void );   
   
   
      // The following functions are coded by the MethodTool in the mid file.   
      TIOutputESDABitmap( void );   
      ~TIOutputESDABitmap( void );   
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
      BaseSymbol*                     Memory_bitmap;   
      execmode                        ExecutionMode;   
      char*                           ESDADeviceName;   
      int                             RevisionNumber;   
      unitorxy                        CountingMethod;   
      char*                           Pathname;   
   
      //Every instance of this method needs its own copy of these. Otherwise wouldn't be here.   
      MemInfoArray		      MemInfo;   
      waferdata			      WaferData;   
   
}; // class TIOutputESDABitmap */   
   
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~   
   
#define TIOutputESDABitmap_ARGUMENT_ARRAYS \   
   
#endif // _TIOutputESDABitmap_HXX_   
   
