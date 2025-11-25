/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIRead_Efuse_Chain.hxx                
        VERSION NO.     : 1.4
        FILE CREATED    : 11/29/12 14:31:33
        PREVIOUS DELTA  : 07/06/06 13:33:38
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIRead_Efuse_Chain.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIRead_Efuse_Chain.hxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     07/23/02    First release of TIRead_Efuse_Chain  ***/
/***  hho   1.2     05/08/03    Update types of input/output         ***/
/***                            variables to make them compatible    ***/
/***                            with VX4 OS.                         ***/
/***  hho   1.3     11/05/03    Added the multi-site capability.     ***/
/***  hho   1.4     07/06/06    Add the Hex string output register.  ***/
/***********************************************************************/


//******************************************************************************
//
//  Author : Hong Ho and Ramana Rao, Date 07-23-02 
//  Module : TIRead_Efuse_Chain.hxx
//  Purpose: Header file for TIRead_Efuse_Chain
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//  History:
//  07-23-02  -HH-	First release of TIRead_Efuse_Chain.
//  05-08-03  -HH-  Update types of input/output variables to make them 
//                  compatible with VX4 OS.
//  11-05-03  -HH-  Mahesh added the multi-site capability.
//  07-06-06  -HH-  Add the Hex string output register.
//******************************************************************************

#if !defined(_TIREAD_EFUSE_CHAIN_HXX_)
#define _TIREAD_EFUSE_CHAIN_HXX_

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

class TIRead_Efuse_Chain : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual boolean         ParamCheck( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIRead_Efuse_Chain( void );
      ~TIRead_Efuse_Chain( void );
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
      evc_Pgid                            Readback_pins;
      int                                 Max_bit;
      int                                 First_word_index;
      int                                 Second_word_index_or_Start_cycle;
      int                                 Third_word_index;
      int                                 Fourth_word_index;
      boolean                             Datalog;
      EV_String                           filename;
      ev_multi_str                        Efuse_Chain;
      ev_multi_str                        HexReg;
}; // class TIRead_Efuse_Chain */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIRead_Efuse_Chain_ARGUMENT_ARRAYS \

#endif // _TIREAD_EFUSE_CHAIN_HXX_
