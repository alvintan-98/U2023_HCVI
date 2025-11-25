/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : TIEfuseRepair.hxx                
        VERSION NO.     : 1.3
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 08/06/03 15:52:51
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIEfuseRepair.hxx
        copyright         Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIEfuseRepair.hxx                ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***  hho   1.1     04/09/03    First release of TIEfuseRepair to    ***/
/***                            standard program.                    ***/
/***  hho   1.2     05/30/03    Change the input argument variable   ***/
/***                            names:                               ***/
/***                              From                To             ***/
/***                        NumberOfBitsInChain       NumBitsInChain ***/
/***                        FuseChainConfigFile       ChainInfoFile  ***/
/***                        PatternForRead            NReadThrd      ***/
/***                        StartVectorForRead        NReadStCycle   ***/
/***                        PatternForMarginRead      MReadThrd      ***/
/***                        StartVectorForMarginRead  MReadStCycle   ***/
/***                        PatternForLoad            LoadThrd       ***/
/***                        StartVectorForLoad        LoadStVec      ***/
/***                        PatternForProg            ProgThrd       ***/
/***                        InPin                     InPin          ***/
/***                        OutPin                    OutPin         ***/
/***                        VddPin                    VddPin         ***/
/***                        VppPin                    VppPin         ***/
/***                        MReadVdd                  MReadV         ***/
/***                        MReadVpp                  NReadV         ***/
/***                        ReadVdd                   LoadVdd        ***/
/***                        ReadVpp                   LoadVpp        ***/
/***                        LoadVdd                   ProgVdd        ***/
/***                        LoadVpp                   ProgVpp        ***/
/***                        ProgVdd                   ReadOnly       ***/
/***                        ProgVpp                   Datalog        ***/
/***                        Read_Only                                ***/
/***                        Data_Log                                 ***/
/***  hho   1.3     08/06/03    Added Chain and TWDatalog parameters ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIEfuseRepair.hxx
//  Purpose: Header file for TIEfuseRepair
//
// WARNING: IF YOU USE THE METHOD TOOL TO GENERATE OR UPDATE THIS SOURCE, A LARGE 
//	    PORTION OF THIS FILE WILL BE LOST.  SHOULD YOU NEED TO USE THE METHOD TOOL
//	    TO CHANGE SOMETHING ABOUT THIS CUSTOM METHOD (FOR EXAMPLE CHANGING THE 
//	    ARGUMENTS), MAKE A BACKUP OF THIS FILE, AND IMPORT CHANGES THAT METOHD TOOL
//	    MAKES INTO THIS FILE.  
//
//******************************************************************************

#if !defined(_TIEFUSEREPAIR_HXX_)
#define _TIEFUSEREPAIR_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>
#include "TIRedundancySupport.hxx"

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************


class TIEfuseRepair : public evm_BaseMFMethod
{
   public: 

      enum eFuseTech { C035_1 = 0,
                       C035_1Notch = 1,
                       C035_A = 2
      }; // enum eFuseTech

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEfuseRepair( void );
      ~TIEfuseRepair( void );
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
      eFuseTech                       Technology;
      int                             Chain;
      int                             NumBitsInChain;
      char*                           ChainInfoFile;
      int                             NReadThrd;
      int                             NReadStCycle;
      int                             MReadThrd;
      int                             MReadStCycle;
      int                             LoadThrd;
      int                             LoadStVec;
      int                             ProgThrd;
      evc_Pgid                        InPin;
      evc_Pgid                        OutPin;
      evc_Pgid                        VddPin;
      evc_Pgid                        VppPin;
      tr_float_t                      MReadV;
      tr_float_t                      NReadV;
      tr_float_t                      LoadVdd;
      tr_float_t                      LoadVpp;
      tr_float_t                      ProgVdd;
      tr_float_t                      ProgVpp;
      boolean                         ReadOnly;
      boolean                         Datalog;
      boolean                         TWDatalog;

}; // class TIEfuseRepair */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEfuseRepair_ARGUMENT_ARRAYS \

#endif // _TIEFUSEREPAIR_HXX_
