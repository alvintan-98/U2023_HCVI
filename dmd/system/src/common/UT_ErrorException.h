#include <string>
#include "CErrorException.h"

//##ModelId=3F1DA36D0130
class UT_ErrorException:public CSCErrorException {

public:
   //##ModelId=3F1DA36D0275
    UT_ErrorException(const std::string &message):CSCErrorException(message) {};
    

   //##ModelId=3F1DA36D0277
    virtual std::string getClassName() { return "UT_ErrorException";}
};
