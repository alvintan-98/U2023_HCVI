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


#ifndef SourceInfo_hxx
#define SourceInfo_hxx


#if !defined(PHASE_BUILD_PREP) && !defined(PHASE_SA_TOOLS)
#include <symtab.hxx>
#else
class BaseSymbol;  // Forward Reference
#endif


class SourceInfo {

  static const char* name;
  static BaseSymbol* object;

public:

  SourceInfo(const char* sourceName, BaseSymbol* objectToParse = 0)
  { name = sourceName; object = objectToParse; }
  
  ~SourceInfo() { name = 0; object = 0; }

  static BaseSymbol* getObject() { return object; }

  static const char* get()
  {
#if !defined(PHASE_BUILD_PREP) && !defined(PHASE_SA_TOOLS)
    return object ? EV_NS(object->GetAioLoadFromFile()) : name ? name : "";
#else
    return name ? name : "";
#endif
  }

  static int getObjLineNo()
  {
#if !defined(PHASE_BUILD_PREP) && !defined(PHASE_SA_TOOLS)
    return object ? object->GetEvaLineNumber() : -1;
#else
    return -1;
#endif
  }
};

// to ignore errors during the first loading of SubFlow/TestGroup
// for TranslateMethodArguments()
class PreTranslationError
{
public:
  PreTranslationError()  { ignoreErrs = true; hasIgnoredErrs = false; }
  ~PreTranslationError() { ignoreErrs = false; hasIgnoredErrs = false; }

  static bool ignoreErrors()                    { return ignoreErrs; }
  static bool hasIgnoredErrors()                { return hasIgnoredErrs; }
  static void setIgnoredErrors(bool set = true) { hasIgnoredErrs = set; }

private:
  static bool ignoreErrs;
  static bool hasIgnoredErrs;
};

#endif
