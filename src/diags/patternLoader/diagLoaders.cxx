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


#include "diagLoaders.hxx"
#include "diagDspError.hxx"
#include "diagPatternLdr.hxx"
#include "diagTimingLdr.hxx"


int DiagLoaders::n = 0;


DiagLoaders::DiagLoaders() {

  if (n > 0)
    dspError(ERR_EVERROR, __FILE__, __LINE__,
                              "Internal fatal error: DiagLoaders cannot be created twice!");
  n++;
  }


DiagLoaders::~DiagLoaders() {SymbolTable::kill(); n--;}

// Set sequence table to run given name -- returns true if name found

boolean DiagLoaders::setSequence(const char* name)
                                    {return DiagPatternLoader::create()->setSequence(name);}

// Load one or both files in either order -- returns true if loads were successful

boolean DiagLoaders::both(const char* patternFileName, DiagPinInfo* pinInfo,
                          const char* timingFileName, boolean NoMarkerCalibration,
                          dcv_Clksel clksel, int Bd) {
boolean loaded = FALSE;

  if (patternFileName && *patternFileName) {
     loaded = pattern(patternFileName, pinInfo, Bd) &&
              timing(timingFileName, clksel, NoMarkerCalibration);
    }

  else if (timingFileName && *timingFileName) {
    loaded = timing(timingFileName, clksel, NoMarkerCalibration) &&
             pattern(patternFileName, pinInfo, Bd);
    }

  return loaded;
  }


void DiagLoaders::resetPatternName() {DiagPatternLoader::create()->reset();}

// Load pattern into tester
// fileName - file containing pattern or zero.  Zero indicates parser has already run.
// pinInfo  - Pin Information

boolean DiagLoaders::pattern(const char* fileName, DiagPinInfo* pinInfo, int Bdtyp)
                      {return DiagPatternLoader::create()->load(fileName, pinInfo, Bdtyp);}

// Step the timing load

boolean DiagLoaders::step(const char* fileName, dcv_Clksel clksel,
                                               boolean NoMarkerCalibration, double period) {
    return DiagTimingLoader::create()->load(fileName, clksel, NoMarkerCalibration, period);
    }

// Load Timing into tester
// filename - file containing timing or zero.  Zero indicates parser has already run.

boolean DiagLoaders::timing(const char* fileName, dcv_Clksel clksel,
                            boolean NoMarkerCalibration)
   {return DiagTimingLoader::create()->load(fileName, clksel, NoMarkerCalibration);}




 //Clear pattern and timing file name to be reloaded in the next node.
 //Reset clear pattern vector data and timing events..

void clearPatternTimingfileNames()
               {DiagPatternLoader::create()->reset();  DiagTimingLoader::create()->reset();}


