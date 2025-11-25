// Diagnostic Timing Loader Module
// rrvt 7/17/01

/*  The Timing Loader class creates a single object when "create" is called the first time
    and all subsequent calls a pointer to the object is merely retrieved and returned.  It
    is intended that this single object exist from the very first call until the flow, 
    subflow or test has completed.  The OnPowerDown flow contains on DiagController flow 
    node that will call kill to delete the single object.
    
    The "load" function then does all the work.  It accepts a filename, the value 0 or
    a zero length string for the filename pointer.  If a filename is passed to load, 
    the file is opened and parsed for timing information (and any left over timing 
    information from parsing a pattern file is discarded).  If the filename pointer is zero 
    or the length is zero the program assumes that the pattern loader was called and timing 
    information was in the file that it parsed.
    
    The load process may include both timing and pattern loading, but all of the information
    may be in one file.  Therefore, the symbol table must be retained for both parts of the
    load.  However, when the set of one pattern and one timing file is loaded the symbol
    table must be deleted.  This may be done by using the DiagLoaders class (see 
    diagLoaders.hxx) which automatically deletes the symbol table when the object is 
    deleted.
    
    The load function has been made private to force use of the DiagLoaders class.
*/


#ifndef diagTimingLdr_hxx
#define diagTimingLdr_hxx

#include <ExprEnums.1>
#include "diagPatternParser.hxx"


class DiagTimingLoader {

static DiagTimingLoader* singleton;

NewString            fileName;                        // File last loaded
boolean              success;                         // The result of the last load

DiagTimingParser*    parser;                          // Parser object

  
  // Constructor is private to disallow more than one object.

  DiagTimingLoader() : parser(0) {success = FALSE;}   

public:

  static DiagTimingLoader* create() 
                    {if (!singleton) singleton = new DiagTimingLoader;    return singleton;}

  static void kill() {if (singleton) {delete singleton; singleton = 0;}}

 ~DiagTimingLoader() {}
      
  void    reset() {fileName = 0;}
      
private:

  // Make load private to force use of DiagLoaders to load both files in either order

  boolean     load(const char* fileName, dcv_Clksel clksel, 
                   boolean NoMarkerCalibration = FALSE, float period = 1.0);
  boolean     getPinGroupId(     evc_Pgid& pinGroup);
  void        setTimingRegisters(evc_Pgid  pinGroup,boolean NoMarkerCalibration, 
                                                                        float Ratio = 1.0);    
  reg_names   getReg(int eventX);
  reg_names   getMSDReg(int eventX, int waveset);
  int32       getEvent(int eventX);
  int32       getMSDEvent(int eventX, int waveset);
  void        setBasePeriod(dcv_Clksel clksel, float Period = 1.0);
  
  friend class DiagLoaders;
  };

#endif

