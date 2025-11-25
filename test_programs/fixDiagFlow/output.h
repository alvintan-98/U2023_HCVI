// Output to file or list of text


#ifndef output_h
#define output_h


#include "listStgs.h"
#include "listFlowNodes.h"
#include "lex.h"
#include <stdio.h>


// An output object allows the output to go to a file or a list of flow nodes, switching
// upon user request.
//
// The two opens connect to the respective output destinations
// The appends append the entities to the current output destination

class Output {
FILE*          lu;                      // File descriptor
ListFlowNodes* list;                    // Flow Node List descriptor

bool           toFile;                  // When true output to file, otherwise to current
                                        // list of strings.
public:

  Output() {lu = 0; toFile = true;}
 ~Output() {close();}

  // Open file and set output to file

  void open(char* name);
  
  // Open flow node (i.e. save pointer for later use and set output to flow node

  void open(ListFlowNodes* flowNodes) {list = flowNodes; toFile = false;}

  void setToFile() {toFile = true;}

  void close() {if (toFile && lu) fclose(lu);}

  void append(char* s);

  void append(Tokens& tok);

  void append(char* fmt, int v);
  };
      
      
#endif
