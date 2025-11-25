//################################################################################
//
//   Copyright  (C) LTX San Jose Digital Division 2001. All rights reserved.
//
//   Module :   diagLoaders
//   Created:   RR Van Tuyl
//
//   Purpose:   DiagLoaders contains both loaders such that the required cleanup is
//              performed automatically when this object closes.  This property requires
//              that the object be created only once.  References or pointers to the object
//              can be passed to subordinate functions for their use, so this should not be
//              too much of a burden.  Some logic has been placed in the module to insure
//              that the rules are followed.
//
//              The parser is run for one or both of the loader calls.  If a filename is
//              passed in as a zero, the loader assumes the timing information has already
//              been retrieved from a file that was loaded with the other parser.
//
//   History:
//
//   10/19/01  rrvt - Create
//
//################################################################################


#ifndef diagLoaders_hxx
#define diagLoaders_hxx


#include "diagPinInfo.hxx"


class DiagLoaders {

static int n;
static int ExecMode;

public:

  DiagLoaders();

 ~DiagLoaders();


  // Load one or both files in either order -- returns true if loads were successful

  boolean both(const char* patternFileName, DiagPinInfo* pinInfo,
               const char*  timingFileName, boolean NoMarkerCalibration = FALSE,
               dcv_Clksel clksel = Clk0, int Bd = 0);

  boolean step(const char* fileName, dcv_Clksel clksel,
               boolean NoMarkerCalibration, double period);

  // Set Sequence Table to run given sequence table name

  boolean setSequence(const char* name);
  void    resetPatternName();
  // Return true if function in which this call is placed is called when an DiagLoaders
  // object is present.

  static boolean present() {return n == 1;}

private:

  // Load pattern into tester
  // fileName - file containing pattern or zero.  Zero indicates parser has already run.
  // pinInfo  - Pin Information

      boolean pattern(const char* fileName, DiagPinInfo* pinInfo, int Bdtype = 0);


  // Load Timing into tester
  // filename - file containing timing or zero.  Zero indicates parser has already run.

  boolean timing(const char* fileName, dcv_Clksel clksel,
                 boolean NoMarkerCalibration = FALSE);
  };

void clearPatternTimingfileNames();

#endif
