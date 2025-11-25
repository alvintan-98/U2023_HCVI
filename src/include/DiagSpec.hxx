// DiagSpec -- Specification Interface for Diagnostics
//
//  This Object is the interface to the Diagnostic Spec Sheet,
//  Its only job is to use expressions in the spec sheet to 
//  Diagnostic Limits.  All Guardbanding is handled in the 
//  Spec Sheet.
//  
#ifndef DIAGSPEC_HXX
#define DIAGSPEC_HXX


#include <EVO_Spec.hxx>
#include <EVO_Parameter.hxx>
#include <expr.hxx>
#include <newString.hxx>
#include <tr_typedefs.h>
#include <stdlib.h>
#include <string.h>
    


class DiagSpec {

protected:

  enum LimitTypes {DiagExact, DiagUpper, DiagLower, DiagBetween, DiagNoSpec, DiagSpecError};

private:

char*           Parameter;

EVO_Parameter*  Parm;
Expr*           Typ;
Expr*           Min;
Expr*           Max;
                
LimitTypes      LimitType;
                
int32           LastTargetInt;
int32           RetUpperInt;
int32           RetLowerInt;

double          LastTarget;
double          RetLower;
double          RetUpper;

NewString       unit;

protected:
    
  int32*      IntUpperLimit(int32  Target);
  int32*      IntLowerLimit(int32  Target);
  double*     UpperLimit(double Target);
  double*     LowerLimit(double Target);

  const char* UpperString();
  const char* LowerString();
  
  const char* GetUnit();
  
  LimitTypes  Type() {return LimitType;}
  
public:

  DiagSpec(const char* parameter = NULL);
  DiagSpec(BaseSymbol* SpecParm);
  
 ~DiagSpec();
  
  void SetUnit(const char* Unit) {unit = Unit;}
  
  int  GetMinInt() {return Min ? Min->GetIntValue() : 0;}
  int  GetMaxInt() {return Max ? Max->GetIntValue() : 0;}

private:

  void InitVars();
  };

#endif
