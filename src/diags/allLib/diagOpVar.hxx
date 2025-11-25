//  File:     diagOpVar.hxx
//  Author:   Todd Kemmerling & RR Van Tuyl
//  Date:     6/15/93, 6/11/01
//
//  Purpose:  To provide a generic class to do the following:
//
//            1. Provide standard interface to enVison Operator Variables (OpVars).
//
//            2. Provide a consistant mechanisim to accesing data that is contained in an
//               Operator Variable.
//
//            3. Provide a generic interface that allows for sanity checking of Operator
//               Variable, this is to insure proper run-time typing of parameters.
//
//  Description:
//
//            The DiagOpVar class is essentially two things, first it provides an easy way
//            to look-up Operator Variable symbols.
//
//  Status:
//            7-6-1993 The DiagOpVar class is fully functional. At this time there are no
//            known bugs. However a compressive set of test cases has not been developed.
//
//
//  Supported Type:
//
//              EXPR_REAL,        - a double value
//              EXPR_BOOLEAN,     - a boolean (TRUE, FALSE) value
//              EXPR_INTEGER,     - an integer stored as a double
//
//  Bugs:
//      7-14-1993 Because of a design constraint of the expression
//                processor all values are kept as reals.


#ifndef diagOpVar_hxx
#define diagOpVar_hxx


#include "evc_RunTime.hxx"          // for ExprFundementalType
#include <string>                   // for std::string
// #include <stdlib.h>		           // for ?
// #include <mtplib/ev_iostream.hxx>   // for ?
// #include <stdio.h>                  // for ?
// #include <string.h>                 // for ?
#include <Pgid.hxx>                 // for EV_Pgid


// The following definitions is for an opvar that is not to be output to the user.

#define SimulateErrorsName "SimulateErrors"
#define VerilogSimName     "VerilogSim"


class DiagOpVar {

private:

std::string name;
struct EVO_Option *opVar;

// Default values should the name not be defined at the time of construction.


ExprFundementalType type;
double              real;
EV_Pgid             pgid;

public:

  // Constructors.
  // To be of any use the object name must matches
  // something in the Operator Variable (OpVars) area of OperatorTool.
  // If the Name is not defined, default values will be returned.
  // The default values are given by the Type and value
  // argument in the constructors below.

  DiagOpVar(const char* Name, ExprFundementalType Type, int IntVal,   const char* file, int line);
  DiagOpVar(const char* Name, ExprFundementalType Type, double real,  const char* file, int line);
  DiagOpVar(const char* Name, ExprFundementalType Type, EV_Pgid Pgid, const char* file, int line);

 ~DiagOpVar() {}


  // Boolean() returns the bool value of the Operator Variable
  // if the Operator Variable exists and is of type EXPR_BOOLEAN.
  bool Boolean();
private:

  // init() should set the internal "opVar" pointer
  // to point to the operator variable.
  // This should allow opvar changes to take effect
  // while a diag is in progress (e.g. in breakpoint tool).
  bool    init(const char* Name);
};

#endif


