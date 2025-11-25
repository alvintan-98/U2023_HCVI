/***********************************************************************

        MODULE          : TIHyperShmootalog.hxx                
        VERSION NO.     : 1.1
        FILE CREATED    : 11/29/12 14:31:34
        PREVIOUS DELTA  : 04/01/03 14:56:48
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.TIHyperShmootalog.hxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  TIHyperShmootalog.hxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     04/02/03    First release of TIHyperShmootalog   ***/
/***                                                                 ***/
/***********************************************************************/

//******************************************************************************
//
//  Module : TIHyperShmootalog.hxx
//  Purpose: Header file for TIHyperShmootalog
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_TIHYPERSHMOOTALOG_HXX_)
#define _TIHYPERSHMOOTALOG_HXX_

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

class TIHyperShmootalog : public evm_BaseMFMethod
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
      TIHyperShmootalog( void );
      ~TIHyperShmootalog( void );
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
      BaseSymbol*                     X_axis_setup;
      BaseSymbol*                     Y_axis_setup;
      int                             Start_patrow;
      int                             End_patrow;
      tr_float_t                      Multiplier;
      Shmoo_mode                      Shmoomode;
      Output_format                   Outputformat;
      char*                           Filename;
}; // class TIHyperShmootalog */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define TIHyperShmootalog_ARGUMENT_ARRAYS \

#endif // _TIHYPERSHMOOTALOG_HXX_
