// Diagnostic Pattern Loader Module
// rrvt 7/17/01

/*  The Pattern Loader class creates a single object when "create" is called the first time
    and all subsequent calls a pointer to the object is merely retrieved and returned.  It
    is intended that this single object exist from the very first call until the flow, 
    subflow or test has completed.  The OnPowerDown flow contains on DiagController flow 
    node that will call kill to delete the single object.
    
    The "load" function then does all the work.  It accepts a filename, the value 0
    for the filename pointer, or a zero length string.  If a filename is passed to 
    load, the file is opened and parsed for pattern information (and any left over 
    pattern information from parsing a timing file is discarded).  If the filename pointer 
    is zero or the string is zero length the program assumes that the timing loader was 
    called and timing information was in the file that it parsed.
    
    The second argument of load is the pin group to which the pattern information
    will be sent.
    
    The third argument specifies whether the load is to be performed in single vector mode
    or double vector mode.
    
    The load process may include both timing and pattern loading, but all of the information
    may be in one file.  Therefore, the symbol table must be retained for both parts of the
    load.  However, when the set of one pattern and one timing file is loaded the symbol
    table must be deleted.  This may be done by using the DiagLoaders class (see 
    diagLoaders.hxx) which automatically deletes the symbol table when the object is 
    deleted.
*/


#ifndef diagPatternLdr_hxx
#define diagPatternLdr_hxx


#include "diagPatternParser.hxx"
#include "diagPinInfo.hxx"


class DiagPatternLoader {

static DiagPatternLoader* singleton;

NewString fileName;
boolean   success;
int       BdType;
DiagPatternParser*    parser;                 // Parser object

DiagPinInfo*          pinInfo;                // Pin Group and derived information
List*                 seqList;                // List of sequence tables

  DiagPatternLoader();                        // Constructor is private to disallow
                                              // more than one object.
public:

  static DiagPatternLoader* create() 
                   {if (!singleton) singleton = new DiagPatternLoader;    return singleton;}

  static void kill() {if (singleton) {delete singleton; singleton = 0;}}

 ~DiagPatternLoader() {DiagPatternParser::kill(); delete seqList;}

  void    reset() {fileName = 0;}

private:

  boolean load(const char* FileName, DiagPinInfo* PinInfo, int bd = 0);
  boolean setSequence(const char* name);
  void    loadData();
  void    loadPatternGroup(DiagPattern& pattern);
  void    loadSequenceTable(Sequence& seq);
  void    loadSequenceGlobals(Sequence& seq);  
  
  friend class DiagLoaders;
  };

#endif

