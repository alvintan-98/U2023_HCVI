/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIMergeString.hxx                
        VERSION NO.     : 1.2
        FILE CREATED    : 11/29/12 14:31:38
        PREVIOUS DELTA  : 09/11/09 15:48:32
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIMergeString.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
            
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIMergeString.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     01/18/08    First release of TIMergeString       ***/
/***  hho   1.2     09/11/09    Added Hex_Output_String & Datalog arg.**/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIMergeString.hxx
//  Purpose: Header file for TIMergeString
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIMERGESTRING_HXX_)
#define _TIMERGESTRING_HXX_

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

class TIMergeString : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIMergeString( void );
      ~TIMergeString( void );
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
      ev_multi_str                        Input_String;
      ev_multi_str                        Merge_String;
      ev_multi_int32                      Start_Bit;
      boolean                             Flip;
      boolean                             Datalog;
      ev_multi_str                        Output_String;
      ev_multi_str                        Hex_Output_String;
}; // class TIMergeString */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIMergeString_ARGUMENT_ARRAYS \

#endif // _TIMERGESTRING_HXX_
