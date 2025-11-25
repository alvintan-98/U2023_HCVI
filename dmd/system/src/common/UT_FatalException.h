#include <string>
#include "CFatalException.h"

//##ModelId=3F1DA36D0153
class UT_FatalException:public CSCFatalException {

public:
   //##ModelId=3F1DA36D028A
    UT_FatalException(const std::string &message):CSCFatalException(message) {};
    

   //##ModelId=3F1DA36D0293
    virtual std::string getClassName() { return "UT_FatalException";}
};
