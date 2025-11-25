/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIEfuseProg.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:35
        PREVIOUS DELTA  : 01/27/05 13:19:31
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIEfuseProg.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIEfuseProg.hxx                  ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1       12/01/03  First release of TIEfuseProg to      ***/
/***                            standard program.                    ***/
/***  hho   1.2       12/01/03  Insert SCCS Info                     ***/
/***  hho   1.3       01/27/05  Add the multi-site capability.       ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIEfuseProg.hxx
//  Purpose: Header file for TIEfuseProg
//
// WARNING: IF YOU USE THE METHOD TOOL TO GENERATE OR UPDATE THIS SOURCE, A LARGE 
//	    PORTION OF THIS FILE WILL BE LOST.  SHOULD YOU NEED TO USE THE METHOD TOOL
//	    TO CHANGE SOMETHING ABOUT THIS CUSTOM METHOD (FOR EXAMPLE CHANGING THE 
//	    ARGUMENTS), MAKE A BACKUP OF THIS FILE, AND IMPORT CHANGES THAT METOHD TOOL
//	    MAKES INTO THIS FILE.  
//
//******************************************************************************

#if !defined(_TIEFUSEPROG_HXX_)
#define _TIEFUSEPROG_HXX_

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

class TIEfuseProg : public evm_BaseMFMethod
{
   public: 
      enum eFuseTech { C035_1 = 0,
                       C035_1Notch = 1,
                       C035_A = 2
      }; // enum eFuseTech

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEfuseProg( void );
      ~TIEfuseProg( void );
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
      eFuseTech                           Technology;
      int                                 Chain;
      ev_multi_int32                      NumBitsInChain;
      ev_multi_str                        InString;
      int                                 NReadThrd;
      int                                 MReadThrd;
      int                                 LoadThrd;
      int                                 ProgThrd;
      int                                 NReadStCycle;
      int                                 MReadStCycle;
      int                                 LoadStVec;
      evc_Pgid                            InPin;
      evc_Pgid                            OutPin;
      evc_Pgid                            VddPin;
      evc_Pgid                            VppPin;
      evc_ArrayId                         VddVoltages;
      evc_ArrayId                         VppVoltages;
      boolean                             ReadOnly;
      boolean                             ReProg;
      boolean                             Datalog;
      boolean                             TWDatalog;
}; // class TIEfuseProg */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEfuseProg_ARGUMENT_ARRAYS \

#endif // _TIEFUSEPROG_HXX_
