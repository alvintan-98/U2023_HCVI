/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIUpdateVectors.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:37
        PREVIOUS DELTA  : 10/16/06 17:55:59
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIUpdateVectors.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/
  
/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIUpdateVectors.hxx              ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     10/16/06    First release of TIUpdateVectors     ***/
/***********************************************************************/

//******************************************************************************
// * This file is developed by Hong Ho, TTC Test Engineer
// *
// * This routine is supported by enVision R14.x OS and later
// *
//  Module : TIUpdateVectors.hxx
//  Purpose: Header file for TIUpdateVectors
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
// * TESTER MODEL: LTX FUSION VX250 / VX3 / VX4 / EX
// *   
// * Revision History:
// * HongHo     10/16/06       First release of TIUpdateVectors
//******************************************************************************

#if !defined(_TIUPDATEVECTORS_HXX_)
#define _TIUPDATEVECTORS_HXX_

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

class TIUpdateVectors : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIUpdateVectors( void );
      ~TIUpdateVectors( void );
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
      ev_multi_str                        InString;
      int                                 LoadThrd;
      EV_String                           StartLabel;
      evc_Pgid                            InPin;
      boolean                             Datalog;
}; // class TIUpdateVectors */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIUpdateVectors_ARGUMENT_ARRAYS \

#endif // _TIUPDATEVECTORS_HXX_
