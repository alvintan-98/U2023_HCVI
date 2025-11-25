 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TICaptureFails.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:41
        PREVIOUS DELTA  : 05/14/10 11:56:09
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TICaptureFails.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/


/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TICaptureFails.cxx               ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     05/14/10    First release of TICaptureFails      ***/
/***                            support serial data capture only.    ***/
/***********************************************************************/

//******************************************************************************
//  Author : Hong Ho 
//
//  Module : TICaptureFails.hxx
//  Purpose: Header file for TICaptureFails
//           Custom Method to capture the responselog data 
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TICAPTUREFAILS_HXX_)
#define _TICAPTUREFAILS_HXX_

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

class TICaptureFails : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TICaptureFails( void );
      ~TICaptureFails( void );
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
      evc_Pgid                            ReadPins;
      int                                 NumCycles;
      int                                 FirstThrd;
      int                                 StartCycle_SecondThrd;
      int                                 ThirdThrd;
      int                                 FourthThrd;
      boolean                             Datalog;
      EV_String                           Filename;
      ev_multi_evc_ArrayId                IntArrayReg;
      ev_multi_str                        StringReg;
      ev_multi_str                        HexReg;
}; // class TICaptureFails */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TICaptureFails_ARGUMENT_ARRAYS \

#endif // _TICAPTUREFAILS_HXX_
