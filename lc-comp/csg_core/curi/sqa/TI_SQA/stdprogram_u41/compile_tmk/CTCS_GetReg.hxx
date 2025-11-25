/***********************************************************************
                        SCCS    INFO

        MODULE          : CTCS_GetReg.hxx
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:43
        PREVIOUS DELTA  : 06/22/12 10:58:30
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CTCS_GetReg.hxx
        copyright          Texas Instruments, Inc.

 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CTCS_GetReg.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     06/18/12    First releae of CTCS_GetReg          ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : CTCS_GetReg.hxx
//  Purpose: Header file for CTCS_GetReg
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_CTCS_GETREG_HXX_)
#define _CTCS_GETREG_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class CTCS_GetReg : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      CTCS_GetReg( void );
      ~CTCS_GetReg( void );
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
      EV_String                           Site;
      EV_String                           Register;
      int                                 Count;
      evc_ArrayId                         RegValue;
}; // class CTCS_GetReg */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define CTCS_GetReg_ARGUMENT_ARRAYS \

#endif // _CTCS_GETREG_HXX_
