// Diagnostic Context Base Class
// Provides useful functionality for all Diag Test Methods
// rrvt 7/9/01


#ifndef diagContextBase_hxx
#define diagContextBase_hxx


#include "newString.hxx"
#include <tester_config.h>

enum {MaxPEC = PINS_PER_TPA / PINS_PER_PE};


struct DiagContextBase {

NewString testObjectName;
NewString testMethodName;

int       column;                                       // Current column
NewString columnName;

  DiagContextBase(const char* TestMethodName);
 ~DiagContextBase() {}

  void setColumnName();


  };


#endif
