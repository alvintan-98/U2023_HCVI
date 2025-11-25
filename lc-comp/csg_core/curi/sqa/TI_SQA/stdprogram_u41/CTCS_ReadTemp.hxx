/***********************************************************************
                        SCCS    INFO

        MODULE          : CTCS_ReadTemp.hxx
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:43
        PREVIOUS DELTA  : 06/22/12 10:57:48
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.CTCS_ReadTemp.hxx
        copyright          Texas Instruments, Inc.

 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  CTCS_ReadTemp.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     06/18/12    First releae of CTCS_ReadTemp        ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : CTCS_ReadTemp.hxx
//  Purpose: Header file for CTCS_ReadTemp
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_CTCS_READTEMP_HXX_)
#define _CTCS_READTEMP_HXX_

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

class CTCS_ReadTemp : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      boolean                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      CTCS_ReadTemp( void );
      ~CTCS_ReadTemp( void );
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
      evc_ArrayId                         CurrentTemp;
      evc_ArrayId                         MinTemp;
      evc_ArrayId                         MaxTemp;
}; // class CTCS_ReadTemp */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define CTCS_ReadTemp_ARGUMENT_ARRAYS \

#endif // _CTCS_READTEMP_HXX_
