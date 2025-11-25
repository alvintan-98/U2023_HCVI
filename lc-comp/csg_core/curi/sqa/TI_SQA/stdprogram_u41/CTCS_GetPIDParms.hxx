/***********************************************************************
                        SCCS    INFO

        MODULE          : CTCS_GetPIDParms.hxx
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:43
        PREVIOUS DELTA  : 06/22/12 10:59:22
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CTCS_GetPIDParms.hxx
        copyright          Texas Instruments, Inc.

 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CTCS_GetPIDParms.hxx             ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     06/18/12    First releae of CTCS_GetPIDParms     ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : CTCS_GetPIDParms.hxx
//  Purpose: Header file for CTCS_GetPIDParms
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_CTCS_GETPIDPARMS_HXX_)
#define _CTCS_GETPIDPARMS_HXX_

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

class CTCS_GetPIDParms : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      CTCS_GetPIDParms( void );
      ~CTCS_GetPIDParms( void );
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
      int                                 Count;
      evc_ArrayId                         PB;
      evc_ArrayId                         TI;
      evc_ArrayId                         TD;
}; // class CTCS_GetPIDParms */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define CTCS_GetPIDParms_ARGUMENT_ARRAYS \

#endif // _CTCS_GETPIDPARMS_HXX_
