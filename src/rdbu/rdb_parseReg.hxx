// Parse Register information into structures
// rrvt 2/21/02


#ifndef rdb_parseReg_hxx
#define rdb_parseReg_hxx


#include "list.hxx"
#include "drSymbolTable.hxx"
#include "reg_dat.h"
#include <string.h>


enum {PageWidth = 100};


// Extend Linked List classes

class NodeExt : public Node {

public:
  
  virtual Node* clone()                           = 0;

  virtual void  display(FILE* lu, int maxDescLng) = 0;

  virtual int   descLng()                         = 0;
  };



struct ListExtIterator : public ListIterator {
  
  ListExtIterator(List& l) : ListIterator(l) {}

  NodeExt* startLoop(){return (NodeExt*) ListIterator::startLoop();}

  NodeExt* nextNode() {return (NodeExt*) ListIterator::nextNode();}
  };


struct CtrlDesc : public NodeExt {
char*         desc;                             // pointer to description in line
int           left;                             // Left position of field in register
int           right;                            // Right position of field in register
int           count;                            // count needed in field

  CtrlDesc();
 ~CtrlDesc() {}

  Node* clone();

  int         descLng() {return desc ? strlen(desc) : 0;}

  void        display(FILE* lu, int maxDescLng);

private:

  void dspOnLeft( FILE* lu, int maxDescLng);
  void dspOnRight(FILE* lu, int maxDescLng);
  void dspBits(FILE* lu);
  };


struct Scale {
double        val;
char*         unit;

  Scale() {val = 0; unit = 0;}
 ~Scale() {}
  };


struct LsbDesc {
char*         name;                             // Field name
int           left;                             // Left position of field in register
int           right;                            // Right position of field in register

int           noScales;
Scale         scale[3];

  LsbDesc();
 ~LsbDesc() {}

  void display(FILE* lu);
  };


struct TextDesc {
char*         name;                             // Field name
char*         desc;                             // pointer to description in line
int           left;                             // Left position of field in register
int           right;                            // Right position of field in register

WrtAttr       wrtAttr;                          // Read/Write attribute of field
bool          protect;                          // Protected attribute of field

char*         clrAttr;                          // Clear attribute string.

  TextDesc();
  TextDesc(TextDesc& d);
 ~TextDesc();
  
  void listStdFld(FILE* lu);
  };


// One or more types of information can be associated with a single field in a register.

struct FldDesc {

TextDesc* textDesc;                             // Text Descriptor

List      ctrlList;                             // Linked list of control values

LsbDesc*  lsbDesc;                              // Floating point Descriptor

  FldDesc() {textDesc = 0; lsbDesc = 0;}
 ~FldDesc() {removeAll();}

  void removeAll() 
         {delete textDesc; textDesc = 0; delete lsbDesc; lsbDesc = 0; ctrlList.removeAll();}
  };





class DataPos {

char border[MAX_WIDTH_SIZE];
char xborder[MAX_WIDTH_SIZE];
char center[MAX_WIDTH_SIZE];
char vert_line;
char cross_bar;
char fill_in;

public:

const char*   title;                                              // Data Title instead of default

FldDesc flds[FULL_BUS_SIZE];
bool    secure_reg_local;

  DataPos() {secure_reg_local = false; title = 0;}
 ~DataPos() {removeAll();}

  void removeAll();

  const char* get(struct tc* pnt);
  void  get_cntl_key(char* p);
  void  get_lsb_key(char* p);
  void  get_fld_text(char* p);
  
  void  list_text(FILE* lu);
  void  listCtrl(FILE* lu);
  void  listLsb(FILE* lu);

  void  draw_box(int width, char fill_c, char DA_flag, FILE* lu);

private:

  void display_type();
  void addressBox(int width, FILE* lu);

  };
  


class Error {
char line[256];

public:

  Error() {*line = 0;}

  void set(const char* stg) {strncpy(line, stg, sizeof(line));}

  void dsp();
  };


extern Error err;

#endif
