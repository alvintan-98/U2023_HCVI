//******************************************************************************
//
//  Module : diagTestUtils.hxx
//  Purpose: Header file for DCV utility functions
//
//******************************************************************************

#if !defined(_DIAGTESTUTILS_HXX_)
#define _DIAGTESTUTILS_HXX_

#include "diagCriteria.hxx"

// IMPORT LIBRARIES ************************************************************

// CONSTANT DECLARATION ********************************************************

//#if !defined(__DATE__)
//#define __DATE__ "NoDate"
//#endif

//#if !defined(__TIME__)
//#define __TIME__ "NoTime"
//#endif

// CLASS DECLARATION ***********************************************************

class diagTestUtils
{
   public:

      diagTestUtils( void );
      ~diagTestUtils( void );

      static const char* CompileDate( void );

   private:
      // Here are the 'parameters' to the TestMethod.  The TestMethod
      // programmer should use these.
      bool                             IsTesterSimulated;
      DCV::DiagCriteriaFlt                     dlogF;
      DCV::DiagCriteriaInt                     dlogI;


      // Here is the member function requested by the programmer.
   public:
      //int               GetOpVarInt(const char* opVarName);
      //double            GetOpVarFlt( const char* opVarName);
      //bool           GetOpVarBool( const char* opVarName);
      //const char*       GetOpVarStr(const char* opVarName);
      //TODO      bool           IsUserSelectedSlot( int slotNum);
      //TODO      bool           IsUserSelectedChannel( int chanNum);
      //TODO      bool           IsUserSelectedTest();
      //TODO      bool           IsUserSelectedRange( int rngNum );
}; // class diagTestUtils */

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#endif // _DIAGTESTUTILS_HXX_
