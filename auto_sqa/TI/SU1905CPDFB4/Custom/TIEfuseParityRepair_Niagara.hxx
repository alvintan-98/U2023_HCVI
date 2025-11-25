//******************************************************************************
//
//  Module : TIEfuseParityRepair_Niagara.hxx
//  Purpose: Header file for TIEfuseParityRepair_Niagara
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIEFUSEPARITYREPAIR_NIAGARA_HXX_)
#define _TIEFUSEPARITYREPAIR_NIAGARA_HXX_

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

class TIEfuseParityRepair_Niagara : public evm_BaseMFMethod
{
   public: 
      enum Caches_parity { Parity_fix = 0
      }; // enum Caches_parity

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEfuseParityRepair_Niagara( void );
      ~TIEfuseParityRepair_Niagara( void );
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
      BaseSymbol*                         Memory_Bitmap;
      boolean                             TIEFAsoft_FLAG;
      Caches_parity                       Cache_type_parity;
      boolean                             Data_log;
      evc_Pgid                            EnablePin;
      int                                 EFA_RowToFix;
      evc_Pgid                            Row_Address;
      evc_Pgid                            OutPin;
      int                                 PROG_START_VEC;
      int                                 Read_START_VEC;
      int                                 MaxNumAttempts;
      int                                 Read_Start_CYCLE;
      boolean                             SimulateRead;
      int                                 ProgramPatternIndex;
      int                                 ReadPatternIndex;
}; // class TIEfuseParityRepair_Niagara */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEfuseParityRepair_Niagara_ARGUMENT_ARRAYS \

#endif // _TIEFUSEPARITYREPAIR_NIAGARA_HXX_
