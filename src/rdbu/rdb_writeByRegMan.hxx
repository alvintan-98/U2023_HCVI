// Write Symbol Table for Diagnostic Read/Write Tool
// rrvt 2/7/02



#ifndef rdb_writeSym_hxx
#define rdb_writeSym_hxx


#include "reg_dat.h"
#include <stdio.h>


class ByRegManual {

char    border[MAX_WIDTH_SIZE];
char    xborder[MAX_WIDTH_SIZE];
char    center[MAX_WIDTH_SIZE];
char    vert_line;
char    cross_bar;
char    fill_in;
        
int     last_control_left;
int     top_control_display;

boolean firstUnderscore;

protected:

FILE* lu;

public:
  
  ByRegManual() {vert_line = cross_bar = fill_in = 0; lu = 0; firstUnderscore = FALSE;}
 ~ByRegManual() {if (lu) fclose(lu);}

  void writeManual();

private:

  void display_board_note(board_data* b);
  void dspAppendix(const char* title);
  };



inline void writeByRegMan() {ByRegManual registers; registers.writeManual();}


board_data* findBoardEntry(char* name);

#endif

