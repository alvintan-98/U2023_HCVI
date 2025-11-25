// ****************************************************************************
// * LTX FUSION VX250 Memory Test Program - V1.0
// * Suported in enVision R10.8.3.1  - released in Kfab 1/30/2002
// *
// * TI PROPRIETARY - The code whithin this file is the property of 
// * Texas Instruments, Incorporated  - Sat Jan 19 12:05:03 CST 2002
// *
// * TESTER MODEL: LTX FUSION VX250 250 MHz
// * TESTER FILE: JALA35B4/PUTFILENAMEHERE.cxx
// *
// * Functions Declared:
// * Functions called:
// * Globals used:
// * Dependencies:
// * Comments:
// *
// *
// * PLEASE BE COURTEOUS TO YOUR COLLEAGUES, please log any changes here, 
// * and add the same comments when you check the file in.  There are
// * scripts running that use these comments.  Thanks.
// *
// * Revision History:
// * SivaP       1/19/2002       Created for TI By Siva Paramanandam. 
//******************************************************************************
//
//  Module : SetFlags.hxx
//  Purpose: Header file for SetFlags
//
// NOTE: DO NOT MODIFY THIS FILE.  THIS FILE IS MACHINE GENERATED AND WILL BE
//       AUTOMATICALLY RECREATED.  ANY CHANGES MADE WILL BE LOST.
//
//******************************************************************************

#if !defined(_SETFLAGS_HXX_)
#define _SETFLAGS_HXX_

// IMPORT LIBRARIES ************************************************************

#include <tm_globals.h>
#include <MFMid.hxx>

// CONSTANT DECLARATION ********************************************************


#ifdef  ASSERT_SETFLAGS
#       undef  ASSERT_SETFLAGS
#endif
#define ASSERT_SETFLAGS(exp, file, line, errmsg)           _AssertFlags_((exp), file , line, errmsg)

inline void _AssertFlags_(boolean /* exp */, const char* /* file */, int /* line */, const char* /* errmsg */)
{
        // EV_ASSERT3(exp, "BinTable::ERROR - Reading BinTable File: %s Line: %d \nERROR - %s", file, line, errmsg);
}

#define BUFSIZE 1024

const int32 EV_BinTableSize = 4;
const int32 EV_BinTableWidth = (EV_BinTableSize * 32);

// CLASS DECLARATION ***********************************************************

class SetFlags : public evm_BaseMFMethod
{
   public: 

      // The following functions are to be coded by the MicroFlow programmer.
      virtual evm_ReturnValue ExecuteWrapper( void ) { return (Execute()); } 
      int                     Execute( void );
      virtual void            StartUp( void );
      virtual boolean         ParamCheck( void );
      virtual void            Reset( void );
      int 		      ReadSetFlagsFile( int32 line );

      // The following functions are coded by the MethodTool in the mid file.
      SetFlags( void );
      ~SetFlags( void );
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
      char*                           SetFlagsFile;
      int                             LineVal;
      int                             NumFlags;
      int                             NumLines;
      char                            FlagArray[EV_BinTableWidth][BUFSIZE];

}; // class SetFlags */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#define SetFlags_ARGUMENT_ARRAYS \

#endif // _SETFLAGS_HXX_
