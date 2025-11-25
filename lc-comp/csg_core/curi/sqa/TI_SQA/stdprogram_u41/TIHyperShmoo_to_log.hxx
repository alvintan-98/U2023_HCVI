/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIHyperShmoo_to_log.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 08/13/02 19:02:36
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIHyperShmoo_to_log.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHyperShmoo_to_log.hxx          ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     08/13/02    First release of TIHyperShmoo_to_log ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//  Author : Mahesh Dua, 2002-06-05
//  Module : TIHyperShmoo_to_log.hxx
//  Purpose: Header file for TIHyperShmoo_to_log
//  Revision History:
//      06-25-2002   Ramana  Changed Acquision method of failing pins and pattern offsets
//                           by using ev_TestPatternControl and BaseEtic objects
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIHYPERSHMOO_TO_LOG_HXX_)
#define _TIHYPERSHMOO_TO_LOG_HXX_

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

class TIHyperShmoo_to_log : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_boolean        Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIHyperShmoo_to_log( void );
      ~TIHyperShmoo_to_log( void );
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
      BaseSymbol*                     X_axis_setup;
      BaseSymbol*                     Y_axis_setup;
      int                             Start_patrow;
      int                             End_patrow;
      char*                           Filename;
}; // class TIHyperShmoo_to_log */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIHyperShmoo_to_log_ARGUMENT_ARRAYS \

#endif // _TIHYPERSHMOO_TO_LOG_HXX_
