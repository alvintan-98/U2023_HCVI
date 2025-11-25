//******************************************************************************
//
//  Module : Check_Fails.hxx
//  Purpose: Header file for Check_Fails
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_CHECK_FAILS_HXX_)
#define _CHECK_FAILS_HXX_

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

class Check_Fails : public evm_BaseMFMethod
{
   public: 
      enum FailPattern { FullFail = 0,
                         CheckerFail = 1,
                         InvCheckerFail = 2,
                         NoFails = 3
      }; // enum FailPattern

      struct Fail_Struct {
        VIntArray x_data;
        VIntArray y_data;
        VIntArray z_data;
        VIntArray d_data;
	unsigned int failed_io;
   
        void SetSize (int i) {
           x_data.PreSize(i);
           y_data.PreSize(i);
           z_data.PreSize(i);
           d_data.PreSize(i);}
      } ;

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      ev_multi_int32          Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );

      // The following functions are coded by the MethodTool in the mid file.
      Check_Fails( void );
      ~Check_Fails( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );
      virtual boolean CadenceLoadFields( IPC_MSG& the_stack );
      virtual boolean CadenceUnLoadFields( IPC_MSG& the_stack );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void );
      int Check_FailsData(Fail_Struct &Fail_Loc, VIntArray &Xaddr, VIntArray &Yaddr, VIntArray &Zaddr, VIntArray &Data,int num_fails, int site);
      void Get_TesterCh(int32 pin_index, int site);
      
   private: 
      // Here are the 'parameters' to the MicroFlow.  The MicroFlow
      // programmer should use these.
      evc_Pgid                            TestPins;
      BaseSymbol*                         BitmapName;
      FailPattern                         PatternType;
      boolean                             DataLog;
}; // class Check_Fails */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define Check_Fails_ARGUMENT_ARRAYS \

#endif // _CHECK_FAILS_HXX_
