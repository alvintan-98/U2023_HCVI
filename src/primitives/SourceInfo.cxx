/* Source Info Module
// rrvt 4/6/04

   Description:
   
    SourceInfo is a class that makes either a string (i.e. the Source File Name) of an 
    BaseSymbol object available to any function after an object of SourceInfo is created.  
    The purpose is to provide a uniform way to refer to the source.  An BaseSymbol object 
    has the information or it might be provided by the constructor.
    
    This module is not used in the Yacc++ Library due to the complexity of compilation.  
    There is one ordinary function, GetEnvisionParsingSource, that call get.  This function
    is declared in ErrorMgmt's header file since that file may be included in the Yacc++ 
    Library.  The definition of GetEnvisionParsingSource is in this module.
*/


#include <SourceInfo.hxx>


/*************************************************************************
	LOCALS
*************************************************************************/


const char*        SourceInfo::name            = 0;
BaseSymbol*        SourceInfo::object          = 0;


const char* GetEnvisionParsingSource()
{
  return SourceInfo::get();
}

