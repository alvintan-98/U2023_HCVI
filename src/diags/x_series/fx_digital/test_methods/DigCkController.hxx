//******************************************************************************
//
//  Module : DigCkController.hxx
//  Purpose: Header file for DigCkController
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_DIAGCONTROLLER_HXX_)
#define _DIAGCONTROLLER_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <TMMid.hxx>

// CONSTANT DECLARATION ********************************************************

#if !defined(__DATE__)
#define __DATE__ "NoDate"
#endif

#if !defined(__TIME__)
#define __TIME__ "NoTime"
#endif

// CLASS DECLARATION ***********************************************************

class DigCkController : public evm_BaseTestMethod
{
   public: 

      // The following functions are to be coded by the TestMethod programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      tm_rslt                 Execute( void );
      virtual void            StartUp(void)        {};
      virtual boolean         ParamCheck(void)     {return ev_True;};
      virtual void            Reset(void)          {};
      virtual void            Release(void)        {};
      virtual void            Help(void)           {};
      static  void            ProgramLoad(void)    {};
      static  void            ProgramUnLoad(void)  {};
      static  void            ProcessStart(void)   {};
      static  void            ProcessEnd(void)     {};
      static  void            ResetRecover(void)   {};

      // The following functions are coded by the MethodTool in the mid file.
      DigCkController( void );
      ~DigCkController( void );
      virtual void  DebugDump( FILE* the_file = stderr, int the_indent = 0 );
      virtual void  LoadFields( Shmptr1dArray& the_lp );
      virtual void  UnLoadFields( Shmptr1dArray& the_lp );

      // The following functions are initially coded by the MethodTool in the cxx file.
      static const char* CompileDate( void ) {return __DATE__ " " __TIME__;}

   private: 
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      boolean                         PrintItemsTested;
      boolean                         CheckJPEC;
      int                             Baseline;
}; // class DigCkController */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define DigCkController_ARGUMENT_ARRAYS \

#endif // _DIAGCONTROLER_HXX_
