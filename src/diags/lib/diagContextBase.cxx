// Diagnostic Context Base Class
// Provides useful functionality for all Diag Test Methods
// rrvt 7/9/01


#include "diagContextBase.hxx"
#include "include/RunTimeData.hxx"


DiagContextBase::DiagContextBase(const char* TestMethodName) :
        testObjectName(EV_NS(evc_RunTime::GetTestObjectName())),
        testMethodName(EV_NS(TestMethodName)) {

  column = -1; columnName = 0;
  }


void DiagContextBase::setColumnName()
                                 {columnName = EV_NS(evc_RunTime::GetTestColTitle(column));}


