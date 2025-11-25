/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIOutputRawESDABitmap.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:42
        PREVIOUS DELTA  : 03/30/12 15:14:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIOutputRawESDABitmap.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/
/***********************************************************************/
/***                    TI Standard Program Template                       ***/
/***                                                                       ***/
/***                    File Name:  TIOutputRawESDABitmap.hxx              ***/
/***                                                                       ***/
/***                                                                       ***/
/***      Revision History:                                                ***/
/***  law   1.1     03/01/12    First release - this method sends raw data ***/
/***                            to ESDA and allows ESDA software to process***/
/***                            This method was needed to free up the      ***/
/***                            virtual memory used by bitmaps and virtual ***/
/***                            bitmaps.  BMPs caused tester crashes in    ***/
/***                            C014.P ASICs                               ***/
/*****************************************************************************/
//******************************************************************************
//
//  Module : TIOutputRawESDABitmap.hxx
//  Purpose: Header file for TIOutputRawESDABitmap
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIOUTPUTRAWESDABITMAP_HXX_)
#define _TIOUTPUTRAWESDABITMAP_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>
#include <MemoryBitMap.hxx>
#include "TIOutputESDABitmap.hxx"


// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************
      
class myWaferdata : public waferdata
{
    public:
        //myWaferdata(); //constructor
      ~myWaferdata(); //destructor
};

class TIOutputRawESDABitmap : public evm_BaseMFMethod
{
   public: 
      enum unitorxy { Unit_Mode = 0,
                      XY_Mode = 1
      }; // enum unitorxy

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_boolean      Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIOutputRawESDABitmap( void );
      ~TIOutputRawESDABitmap( void );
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
      evc_ArrayId                         BistData;
      char*                               ESDADeviceName;
      int                                 RevisionNumber;
      int                                 WaferOrientation;
      unitorxy                            CountingMethod;
      char*                               Pathname;
      int                                 ctrlStart;
      int                                 numCtrlBits;
      int                                 algoStart;
      int                                 numAlgoBits;
      int                                 memStart;
      int                                 numMemBits;
      int                                 addrStart;
      int                                 numAddrBits;
      int                                 qstart;
      int                                 numQbits;
      int                                 dataNDLen;    

        //Every instance of this method needs its own copy of these. Otherwise wouldn't be here.
      myWaferdata		          WaferData;
}; // class TIOutputRawESDABitmap */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIOutputRawESDABitmap_ARGUMENT_ARRAYS \

#endif // _TIOUTPUTRAWESDABITMAP_HXX_
