#include <string>
#include "CWarningException.h"

//##ModelId=3F1DA36D017B
class UT_WarningException:public CSCWarningException {

public:
   //##ModelId=3F1DA36D02B1
    UT_WarningException(const std::string &message):CSCWarningException(message) {};
   //##ModelId=3F1DA36D02BB
    UT_WarningException(){};
   //##ModelId=3F1DA36D02BC
    ~UT_WarningException()throw() {};
    
   //##ModelId=3F1DA36D02BD
    virtual std::string getClassName() { return "UT_WarningException";}
};
