//---------------------------------------------------------------------------
#ifndef ParamsH
#define ParamsH
//---------------------------------------------------------------------------

#include <string>
#include <map>
#include <fstream> // For printf, scanf definitions, many files are dependent on

typedef std::map < std::string, std::string > CParamMap;

//------------------------------------------------------------------------------
class CParams
{
public:
   virtual ~CParams();


protected:
   CParamMap ParamMap;
   bool f_executed;
//   bool f_passed;
   bool f_pretest;
   bool f_cal;
   bool f_verify;
   void add(const std::string param_name, const std::string value);
};


#endif

