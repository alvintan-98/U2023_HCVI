//******************************************************************************
//
//  Module : TIHyperShmootalogAP.hxx
//  Purpose: Header file for TIHyperShmootalogAP
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIHYPERSHMOOTALOGAP_HXX_)
#define _TIHYPERSHMOOTALOGAP_HXX_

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

class TIHyperShmootalogAP : public evm_BaseMFMethod
{
   public: 
      enum Shmoo_mode { Shmoo = 0,
                        Shmootalog = 1,
                        HyperShmoo = 2,
                        HyperShmootalog = 3
      }; // enum Shmoo_mode
      enum Output_format { Default = 0,
                           Pins_only = 1,
                           Offset_only = 2
      }; // enum Output_format

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_boolean        Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      TIHyperShmootalogAP( void );
      ~TIHyperShmootalogAP( void );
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
      BaseSymbol*                         Microflow_setup;
      BaseSymbol*                         X_axis_setup;
      BaseSymbol*                         Y_axis_setup;
      int                                 Start_patrow;
      int                                 End_patrow;
      tr_float_t                          Multiplier;
      Shmoo_mode                          Shmoomode;
      Output_format                       Outputformat;
      EV_String                           Filename;
}; // class TIHyperShmootalogAP */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIHyperShmootalogAP_ARGUMENT_ARRAYS \

#endif // _TIHYPERSHMOOTALOGAP_HXX_
