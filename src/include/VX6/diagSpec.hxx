//
//
//  This Object is the interface to the Diagnostic Spec Sheet,
//  Its only job is to use expressions in the spec sheet to 
//  Diagnostic Limits.  All Guardbanding is handled in the 
//  Spec Sheet.
//  
#ifndef DiagSpec_hxx
#define DiagSpec_hxx


#include "EVO_Parameter.hxx"
#include "EVO_Spec.hxx"
#include "newString.hxx"
#include <string.h>
#include <stdlib.h>
    


// List of limits produced by the DiagSpec Class

enum LimitTypes {NilLimitType, DiagExact, DiagUpper, DiagLower, DiagBetween};



class DiagSpec {

NewString       Parameter;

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

  const char* UpperString();
  const char* LowerString();
  
  const char* GetUnit();
  
public:

  DiagSpec(const char* parameter = 0);
  DiagSpec(BaseSymbol* SpecParm);
  
 ~DiagSpec() {}
  
 
  LimitTypes  Type() {return LimitType;}

  int32*      IntUpperLimit(int32  Target);
  int32*      IntLowerLimit(int32  Target);
  
  double*     UpperLimit(double Target);
  double*     LowerLimit(double Target);
  
  int         GetMinInt() {return Min ? Min->GetIntValue() : 0;}
  int         GetMaxInt() {return Max ? Max->GetIntValue() : 0;}
  
  void        SetUnit(char* Unit) {unit = Unit;}

private:

  void InitVars();
  };

#endif
