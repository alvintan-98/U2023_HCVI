/* Mark Error Line for display
// rrvt 11/6/03

    Description:
    
      This module is responsible for accepting pointers to the begining and ending of a line
      and a pointer to a character within the line and from that information creating two
      strings.  The first string is a copy of the original line.  The second string contains
      a single visible character, '^' positioned with white space characters to a position 
      just below the character given by the third argument of msgStgs, tokenStart.
      
      Work to be done:  Work out a scheme to display stg and mrk such that they are wrapped
      in such a way that the '^' is in the display line directly below the character to 
      which tokenStart points.
*/


#ifndef MarkErrorLine_hxx
#define MarkErrorLine_hxx


class MarkErrorLine {
  char  stg[8192];
  char  mrk[8192];

public:

  MarkErrorLine() { stg[0] = 0; mrk[0] = 0; }
 ~MarkErrorLine() {}

  // Sets stg and mrk

  void msgStgs(const char* line, const char* endLine, const char* tokenStart); 
  
  const char* line() const { return stg; }
  const char* mark() const { return mrk; }
};


#endif
       
