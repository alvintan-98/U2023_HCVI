// ****************************************************************************
// * LTX FUSION VX250 Memory Test Program - V1.0
// * Suported in enVision R10.8.3.1  - released in Kfab 1/30/2002
// *
// * TI PROPRIETARY - The code whithin this file is the property of 
// * Texas Instruments, Incorporated  - Sat Jan 19 12:05:03 CST 2002
// *
// * TESTER MODEL: LTX FUSION VX250 250 MHz
// * TESTER FILE: JALA35B4/PUTFILENAMEHERE.cxx
// *
// * Functions Declared:
// * Functions called:
// * Globals used:
// * Dependencies:
// * Comments:
// *
// *
// * PLEASE BE COURTEOUS TO YOUR COLLEAGUES, please log any changes here, 
// * and add the same comments when you check the file in.  There are
// * scripts running that use these comments.  Thanks.
// *
// * Revision History:
// * SivaP       1/19/2002      Created for TI By Siva Paramanandam. 
// * SivaP       3/02/2002 	Added input param to control method of execution IE create 
// *                  		Global Bitmap in memory, or Create and save to file.
//******************************************************************************
//
//  Module : OutputESDABitmap.hxx
//  Purpose: Header file for OutputESDABitmap
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_OUTPUTESDABITMAP_HXX_)
#define _OUTPUTESDABITMAP_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>
#include <MemoryDescriptor.hxx>
#include <MemoryBitMap.hxx>
extern ev_VMBitMapArray ev_MemDescBitMaps;  /* This gets us our VM_Bitmaps */
const int   BUFSIZE = 512;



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

class OutputESDABitmap : public evm_BaseMFMethod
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

      // Local Functions	
      char * 	              GetCurrentTime ();
      int32		      OutputESDAtoFile (int32 site, ev_MemCacheSite *Sitedata, FILE *fp);
      int32                   NewWafer();
	
      

      // The following functions are coded by the MethodTool in the mid file.
      OutputESDABitmap( void );
      ~OutputESDABitmap( void );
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


      MemInfoArray		      MemInfo;
      unsigned32 (*Func)(ev_MemCacheSite *, int, int &);
      int32 			      BId;
      char * 			      t1;
      boolean			      RowOrient;

      //Local Variables. 
      char DotMoveTouchStr[BUFSIZE];
      char ProgName[BUFSIZE];
      char *Fabcode; 
      char *LotNum; 
      char *Wafer; 
      char *Chksum;
      char WaferID[BUFSIZE];
      char CurWaferID[BUFSIZE];
      char ScribeLot[BUFSIZE];
      char SMSLotNum[BUFSIZE];
      char CurPathname[BUFSIZE];
      char WaferStr[3];

}; // class OutputESDABitmap */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define OutputESDABitmap_ARGUMENT_ARRAYS \

#endif // _OUTPUTESDABITMAP_HXX_
