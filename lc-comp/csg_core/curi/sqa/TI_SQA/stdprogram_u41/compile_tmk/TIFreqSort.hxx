/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIFreqSort.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:32
        PREVIOUS DELTA  : 11/18/03 16:20:42
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIFreqSort.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIFreqSort.hxx                   ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     08/13/02    First release of TIFreqSort          ***/
/***        1.2     11/18/03    Change the Filename type from char*  ***/
/***                            to EV_String.                        ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//  Author : Mahesh Dua, 2002-06-05
//  Module : TIFreqSort.hxx
//  Purpose: Header file for TIFreqSort
//  Revision History:
//      06-25-2002   Ramana  Changed Acquision method of failing pins and pattern offsets
//                           by using ev_TestPatternControl and BaseEtic objects
//      03-26-2003   Mahesh  Add boolean parameter "Fail_log".
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIFREQSORT_HXX_)
#define _TIFREQSORT_HXX_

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

class TIFreqSort : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_float          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIFreqSort( void );
      ~TIFreqSort( void );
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
      BaseSymbol*                         Axis_setup;
      int                                 Start_patrow;
      int                                 End_patrow;
      int                                 Terminate_after;
      tr_float_t                          Multiplier;
      tr_float_t                          Voltage;
      tr_float_t                          Temperature;
      boolean                             Coarse_search;
      boolean                             Fail_log;
      EV_String                           Filename;
}; // class TIFreqSort */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIFreqSort_ARGUMENT_ARRAYS \

#endif // _TIFREQSORT_HXX_
