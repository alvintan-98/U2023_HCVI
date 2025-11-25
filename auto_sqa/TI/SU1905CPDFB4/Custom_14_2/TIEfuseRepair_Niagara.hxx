//******************************************************************************
//
//  Module : TIEfuseRepair_Niagara.hxx
//  Purpose: Header file for TIEfuseRepair_Niagara
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIEFUSEREPAIR_NIAGARA_HXX_)
#define _TIEFUSEREPAIR_NIAGARA_HXX_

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

class TIEfuseRepair_Niagara : public evm_BaseMFMethod
{
   public: 
      enum Caches { Sparc0_Icache = 0,
                    Sparc0_Dcache = 1,
                    Sparc1_Icache = 2,
                    Sparc1_Dcache = 3,
                    Sparc2_Icache = 4,
                    Sparc2_Dcache = 5,
                    Sparc3_Icache = 6,
                    Sparc3_Dcache = 7,
                    Sparc4_Icache = 8,
                    Sparc4_Dcache = 9,
                    Sparc5_Icache = 10,
                    Sparc5_Dcache = 11,
                    Sparc6_Icache = 12,
                    Sparc6_Dcache = 13,
                    Sparc7_Icache = 14,
                    Sparc7_Dcache = 15,
                    Sctag0 = 16,
                    Sctag1 = 17,
                    Sctag2 = 18,
                    Sctag3 = 19,
                    Scdata0 = 20,
                    Scdata1 = 21,
                    Scdata2 = 22,
                    Scdata3 = 23,
                    Core_Available = 24,
                    Serial_Row0 = 32,
                    Serial_Row1 = 33,
                    Serial_Row2 = 34
      }; // enum Caches

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIEfuseRepair_Niagara( void );
      ~TIEfuseRepair_Niagara( void );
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
      Caches                              Cache_type;
      boolean                             Data_log;
      evc_Pgid                            EnablePin;
      evc_Pgid                            Row_Address;
      evc_Pgid                            OutPin;
      int                                 PROG_START_VEC;
      int                                 Read_START_VEC;
      int                                 MaxNumAttempts;
      int                                 Read_Start_CYCLE;
      boolean                             SimulateRead;
}; // class TIEfuseRepair_Niagara */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIEfuseRepair_Niagara_ARGUMENT_ARRAYS \

#endif // _TIEFUSEREPAIR_NIAGARA_HXX_
