/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMBistData.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 04/09/03 22:33:41
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMBistData.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMBistData.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/09/03    First release of TIMBistData to      ***/
/***                            standard program.                    ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIMBistData.hxx
//  Purpose: Header file for TIMBistData
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIMBistData_HXX_)
#define _TIMBistData_HXX_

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

class TIMBistData : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIMBistData( void );
      ~TIMBistData( void );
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
      ev_multi_evc_ArrayId            BistData;
      ev_multi_int32                  DataSize;
      int                             DataMask;
      BaseSymbol*                     Bitmap;
      BaseSymbol*                     Memory;
      char*                           Format;
      int                             MemoryNum;
      boolean                         Accumulate_results;
      boolean                         Print_results;
}; // class TIMBistData */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIMBistData_ARGUMENT_ARRAYS \

#endif // _TIMBistData_HXX_

