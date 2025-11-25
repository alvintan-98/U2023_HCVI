#ifndef DIAGTESTOPT_HXX
#define DIAGTESTOPT_HXX
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <TestProg.hxx>

//
//
//  File:     DiagTestOpt.hxx
//  Author:   Todd Kemmerling
//  Date:     6/15/93
//
//  Purpose:  To provide a generic class to do the following:
//
//            1. Provide standard interface to enVison Test Options.
//
//            2. Provide a consistant mechanisim to accesing data that
//            is contained in a Test Option.
//
//            3. Provide a generic interface that allows for sanity
//            checking of Test Option Data, this is to insure proper
//            run-time typing of options.
//
//            4. Provide an additional mechinism to keep in-house
//            Test Options Private.
//
//
//  Description:
//
//            The DiagTestOpt class is essentially two things, first
//            it provides an easy way to look-up test option symbols,
//            second it puts a wrapper around the EVO_Option class.
//            This class is derived from the BaseSharedObject class.
//
//  Status:
//            7-6-1993 The DiagTestOpt class is fully functional. At
//            this time there are no known bugs. However a compressive
//            set of test cases has not been developed.
//
//
//  Supported Type:
//
//              boolean, int32, double( This means any real type
// 					 Volt, Seconds, Amps, etc.)
//  Bugs:
//            7-14-1993 Because of a design constraint of the
//            expression processor reals can evaluate to an integer
//            type. This is done by essentially taking a floor value
//            of the real and casting it to an integer. According to
//            DVO this will not ever change unless the expression
//            processor is rewritten. This should cause no problems,
//            but the user should be aware of this behavior.
//
//  Closely Related Files:
//                   $ms/diags/datalogger/DiagTextDisplay.cxx


class dcvTestOpt
{
  private:
    Expr *Option;
    char *OptName;
  public:

    dcvTestOpt( const char *Name = NULL );
    // To be of any use this object must be constructed with a name
    // that matches something in ths Test Option area of OperatorTool,
    // it has been design such that if incremental look-up or dynamic
    // creation of test options is required. It can be written in at
    // that time. An Example of this type of usage would be forward
    // referencing, A Test Method creates at Test Option that some
    // Test Method in the future will reference.

    ~dcvTestOpt();
    // A Standard distructor nothing special.

    boolean Exist();
    // This member returns TRUE if your Test Option is really a Test
    // Option. It is possible to construct a DiagTestOpt when no such
    // Test Option exists ( The symbol lookup failed ), and it is also
    // possible to reference symbols that are not Test Options but
    // actually something else, a Levels Object for instance.

    // The next member all behave similarly in that if the type check
    // fails an non-fatal is asserted in ErrorTool. Each has a
    // specific default behavior that is described below.

    boolean Boolean( const char* file = "__FILE__" , const int line =
		    __LINE__ );
    // Returns the boolean value of the Test Option, if the type check
    // fails Boolean returns TRUE

};

#endif


