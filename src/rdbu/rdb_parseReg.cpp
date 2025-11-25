// Parse Register information into structures
// rrvt 2/21/02


#include "rdb_parseReg.hxx"
#include "include/dcvStd.hxx"
#include <primitives.h>
#include <stdlib.h>




static char bord[]  = "+----------------------------------------------"
                                       "-------------------------------------------------+";
static char xbord[] = "+-----------+-----------+-----------+----------"
                                       "-+-----------+-----------+-----------+-----------+";
static char cent[]  = "|                                              "
                                       "                                                 |";
static char fmt0_upper[] = "|           Pin         |   Register   |ID|LS|  |"; // FMT1 
static char fmt1_upper[] = "|     Group       |  Register |     ID    |LS|  |"; // FMT4 
static char fmt2_upper[] = "|    Group     |   Register   |     ID    |LS|  |"; // FMT8 
static char fmt3_upper[] = "|   Group   |    Register     |     ID    |LS|  |"; // FMT16
static char fmt4_upper[] = "|  Group |      Register      |     ID    |LS|  |"; // FMT32
static char fmt5_upper[] = "|Group|        Register       |     ID    |LS|  |"; // FMT64
static char fmt6_upper[] = "|Crate|        Register       |     ID    |LS|  |"; // FMT0 
static char fmt7_upper[] = "|LT|         Register         |     ID    |LS|  |"; // LTX & TPA
static char fmt8_upper[] = "|Gr|         Register         |     ID    |LS|  |"; // FMT128
static char add_upper[]  = "|   Crate   |        Function       | I|      Pin/Item      |";
static char type_RW[]    = "RW";



const char* sep = " \t\n";
Error       err;


// Local functions

static char* getDesc(char* p, char* end);
static bool  getReadAttr(char* p, WrtAttr& wrtAttr, boolean& protect);
static bool  getClearAttr(char* p, char*& clrAttr);
static bool  optFloat(double& v, char** l);
static bool  getInt(int& val, char** l);
static bool  evalInt(char* tok, int& val);
static bool  optInt(int& val, char** l);
static bool  getFirstToken(char* p, char*& tok, char** l);
static bool  getToken(char*& tok, char** l);



CtrlDesc::CtrlDesc() {
desc = 0; left = right = count = 0;
};


TextDesc::TextDesc() {
  
  name = 0; desc = 0; left = 0; right = 0; wrtAttr = NilWrtAttr; protect = false; 
  
  clrAttr = 0; 
  }


TextDesc::TextDesc(TextDesc& d) {
  name = d.name; desc = d.desc; left = d.left; right = d.right;

  wrtAttr = d.wrtAttr; protect = d.protect;
  }


TextDesc::~TextDesc() {
  }


Node* CtrlDesc::clone() {return new CtrlDesc(*this);}


LsbDesc::LsbDesc() {name = 0; left = 0; right = 0; noScales = 0;}



void DataPos::removeAll() {for (int i = 0; i < no_elements(flds); i++) flds[i].removeAll();}



const char* DataPos::get(struct tc* pnt) {
int         i;
int         elem_size = size_left(pnt);             // get size and point to first element
char*       p;
int         j;
TextDesc     fld;

  for (i = 0; i < elem_size; i++) {                             /* level 1 */

    p = next_text(pnt);                                         /* get next line of text */

    while (*p == ' ' && *p) p++;              
    
    if (!*p) 
      continue;

    for (j = 0; j < DK_LAST && strncmp(p, data_codes[j].key_code, 4); j++);

    switch (data_codes[j].key_count) {

      case DK_CONTROL : get_cntl_key(p);    break;
        
      case DK_LSB     : get_lsb_key(p);     break;

      case DK_SECURE  : secure_reg_local = true; break;

      case DK_DATA    : for (p += 5; *p && *p <= ' '; p++) {}

                        return *p ? p : "Data fields";

      case DK_EXCEPT  : 
      case DK_2SCOMP  : 
      case DK_RANGE   : 
      case DK_RESET   : 
      case DK_CATCH   : break;

      case DK_LAST    : /* non key-word, normal text data */

      default         : get_fld_text(p); break;
      }
    }
  
  return 0;
  }






// Get control key for counting field

void DataPos::get_cntl_key(char* p) {
char*     end = (char *)strchr(p, 0);
int       left, right;
char*     tok;
char*     endptr;
int       t;
CtrlDesc* ctrlNode;
char*     l;

  err.set(p); if (!getFirstToken(p, tok, &l)) return;

  if (strcmp(tok, "CONTROL:")) {err.dsp(); return;}

  if (!getInt(left, &l)) return;
     
  ctrlNode = new CtrlDesc; 
  if(left > sizeof(flds)/sizeof(*flds)) return;
  flds[left].ctrlList.append(ctrlNode);

  if (!getInt(right, &l)) return;

  if (left < right) {t = left; left = right; right = t;}

  ctrlNode->left = left; ctrlNode->right = right;

  if (!getToken(tok, &l)) return;
  
  ctrlNode->count = strtol(tok, &endptr, 16);  if (*endptr) {err.dsp(); return;}

  ctrlNode->desc = getDesc(tok, end); 
  }



/*
  n = sscanf(p, "LSB: %s %d %d %f %s %f %s %f %s", 
                      buf, &fld.left, &fld.right, &fld.val, fld.unit, 
                      &fld.val_1, fld.unit_1, &fld.val_2, fld.unit_2
                      );
  
  if (n <= 4) {err.dsp(); return;}
*/

void DataPos::get_lsb_key(char* p) {
char*    tok;
char*    name;
int      left;
LsbDesc* fld;
char*    l;

  err.set(p);

  if (!getFirstToken(p, tok, &l)) return;

  if (!getToken(name, &l)) return;

  if (!getInt(left, &l)) return;
  
  if(left > sizeof(flds)/sizeof(*flds)) return;
  
  fld = new LsbDesc; flds[left].lsbDesc = fld; fld->name = name; fld->left = left;
  
  if (!getInt(fld->right, &l)) return;
  
  if (!optFloat(fld->scale[0].val, &l))  {err.dsp(); return;}
  
  if (!getToken(fld->scale[0].unit, &l)) {err.dsp(); return;} fld->noScales++;
  
  if (!optFloat(fld->scale[1].val, &l))  return;

  if (!getToken(fld->scale[1].unit, &l)) {return;} fld->noScales++;

  if (!optFloat(fld->scale[2].val, &l))  return;

  if (!getToken(fld->scale[2].unit, &l)) {return;} fld->noScales++;
  }





// Get text description of field with the following syntax:
//
//   textDescription = [attribute] {clear} left [right] [name [description]];
//   attribute       = 'R' | 'r' | 'W' | 'w' | 'P' | 'p';
//   clear           = 'U' | 'u' | 'S' | 's' | 'I' | 'i' | 'B' | 'b' | '-';
//   left            = integer;
//   right           = integer;
//   name            = symbol;
//   description     = <remaining text on line>

void DataPos::get_fld_text(char* p) {
char*     end = (char *)strchr(p, 0);
WrtAttr   wrtAttr = NilWrtAttr;
boolean   protect = false;
char*     clrAttr = 0;
int       left, right;
TextDesc* textDesc;
int       t;
char*     tok;
char*     l;

  err.set(p); if (!getFirstToken(p, tok, &l)) return;

  if (getReadAttr(tok, wrtAttr, protect) && !getToken(tok, &l)) return;

  if (getClearAttr(tok, clrAttr) && !getToken(tok, &l)) return;

  if (!evalInt(tok, left)) return;
  
  if(left > sizeof(flds)/sizeof(*flds)) return;
  
  textDesc = new TextDesc; flds[left].textDesc = textDesc;

  textDesc->wrtAttr = wrtAttr; textDesc->protect = protect;

  if (optInt(right, &l)) {if (!getToken(textDesc->name, &l)) return;}
  else               {right = left; textDesc->name = tok;}

  if (left < right) {t = left; left = right; right = t;}

  textDesc->left = left; textDesc->right = right;

  textDesc->desc = getDesc(textDesc->name, end);
  }
  


static bool getReadAttr(char* p, WrtAttr& wrtAttr, boolean& protect) {
char ch;

  for (ch = *p; ch; ch = *++p) {
  
    switch (ch) {
  
      case 'R': 
      case 'r': wrtAttr = wrtAttr == WriteOnly ? ReadWrite : ReadOnly; break;
      
      case 'W': 
      case 'w': wrtAttr = wrtAttr == ReadOnly ? ReadWrite : WriteOnly; break;
      
      case 'P': /* write protect, no default R/W directive on write protect bit */
      case 'p': protect = true; break;
      
      default : wrtAttr = ReadWrite; return false;
      }
    }

  return true;
  }
  



static bool getClearAttr(char* p, char*& clrAttr) {

  switch (*p) {
    case 'U':                                             /* cleared by Power Up Reset */
    case 'u':                                             
    case 'S':                                             /* cleared by System Reset */
    case 's':                                             
    case 'I':                                             /* cleared by Initialize */
    case 'i':                                             
    case 'B':                                             /* cleared by Busy */
    case 'b':
    case 'c':   /* PC Pin Electronics Clear (PCLR) */
    case 'C': 
    case '-': clrAttr = p; return true;              /* not cleared */

    default : return false;
    }
  }
  

static char* getDesc(char* p, char* end) {
char* q;
char* r;

  if (!p) return p;

  for (q = strchr(p, 0) + 1; q < end && *q <= ' '; q++) ;

  r = strchr(q, 0);

  if (r) {                                                    // Remove trailing whitespace
    do
    {
        --r;
    }
    while ((r > q) && (*r <= ' '));
    *++r = 0;
    }

  return q;
  }


static bool optFloat(double& val, char** l) {
char* tok;
char* endptr;

  tok = strtok_r(0, sep, l);          if (!tok)    return false;

  val = strtod(tok, &endptr);      if (*endptr) err.dsp(); 
  
  return true;
  }



static bool getInt(int& val, char** l) {
char* tok;
char* endptr;

  tok = strtok_r(0, sep, l);            if (!tok)    {err.dsp(); return false;}

  val = strtol(tok, &endptr, 10);  if (*endptr) {err.dsp(); return false;}

  return true;
  }


static bool evalInt(char* tok, int& val) {
char* endptr;

  val = strtol(tok, &endptr, 10);  if (*endptr) {err.dsp(); return false;}

  return true;
  }


static bool optInt(int& val, char** l) {
char* tok;
char* endptr;

  tok = strtok_r(0, sep, l); if (!tok) return false;

  val = strtol(tok, &endptr, 10);  if (*endptr) return false;

  return true;
  }


static bool getToken(char*& tok, char** l) {
  
  tok = strtok_r(0, sep, l); if (!tok) err.dsp(); return tok != 0;
  }


static bool getFirstToken(char* p, char*& tok, char** l) {
  
  tok = strtok_r(p, sep, l); if (!tok) err.dsp(); return tok != 0;

  }





void DataPos::draw_box(int width, char fill_c, char DA_flag, FILE* lu) {
int       ix, middle, zz;
int       left, right, lx, rx;
char*     name;
int       lngName;
int       full_data_bus;                              /* is the data bus equal to 32 bits */
int       i;
TextDesc* text;
LsbDesc*  lsb;
int       fldWidth;

  /* calculate the index of buffer where box will beginning to draw (ie. the beginning 
     of MSB. */

  ix = (FULL_BUS_SIZE * CHARS_PER_ROW) - (width * CHARS_PER_ROW);       
                                 
  strcpy (border, bord); strcpy (center, cent); strcpy (xborder, xbord);

  vert_line = '|'; cross_bar = '+'; fill_in = fill_c;

  center[ix] = vert_line; border[ix] = cross_bar; xborder[ix] = cross_bar;

  if (DA_flag == 'D') {                                                 /* data box call */

    if (width == FULL_BUS_SIZE && file_open) full_data_bus = 1;         // 32 bit data bus

    for (i = ix + 1; i < FULL_BUS_SIZE * CHARS_PER_ROW; i++)
                                                     {center[i] = fill_in; border[i] = '-';}
    } 

  else addressBox(width, lu);

  for (i = 0; i < 32; i++) {

    text = flds[i].textDesc;

    if (text) {name = text->name; left = text->left; right = text->right;}

    else {
      lsb = flds[i].lsbDesc;

      if (lsb) {name = lsb->name; left = lsb->left; right = lsb->right;}

      else continue;
      }

    lngName = strlen(name);       // get the length of name in order to put into drawing box

    lx = ((FULL_BUS_SIZE-1) * CHARS_PER_ROW) - (left * CHARS_PER_ROW);    
    if ( lx < 0 ) lx = 0;                       /* calculate the index of upper boundary */

    rx = (FULL_BUS_SIZE * CHARS_PER_ROW) - (right * CHARS_PER_ROW);     
    if ( rx < 0 ) rx = 0;                       /* calculate the index of lower boundary */

    for (zz = lx; zz < rx; zz++) center[zz] = ' ';

    fldWidth = (left - right) * CHARS_PER_ROW + 2;

    if (lngName > fldWidth) lngName = fldWidth;

    /* if the length of string bigger than the space of display field, truncate the 
       display string */

    middle = (fldWidth - lngName) / 2 + 1;    /* calculate the center pointer of display */

    strncpy(&center[lx + middle], name, lngName);

    center[lx] = vert_line; border[lx] = cross_bar; center[rx] = vert_line; 
    border[rx] = cross_bar;
    }
  
  fprintf(lu, "%s", EV_NS(&border[ix])); fprintf(lu, "\n");

  fprintf(lu, "%s", EV_NS(&center[ix])); fprintf(lu, "\n");

  fprintf(lu, "%s", EV_NS(&xborder[ix])); fprintf(lu, "\n");

  for (i = width - 1; i >= 0; i--) fprintf(lu, " %2d", i);

  fprintf(lu, "\n");
  }



/* address call */

void DataPos::addressBox(int width, FILE* lu) {
int       absolute;                                   /* address is an absolute number */
int       i, ix, xx, zz;
int       line_pos[4];                                /* address line position array */

  /* Output the field name of the addressing format above the addressing box */

  if (width > 16) {

    width = 16; absolute = 1; 
    
    ix = (FULL_BUS_SIZE * CHARS_PER_ROW) - (width * CHARS_PER_ROW);
    }

  line_pos[0] = 1; line_pos[1] = 2; line_pos[2] = 6;

  switch (reg_array[clone_index].addr_type) {

    case MM_PIN     : fprintf(lu,"%s", EV_NS(fmt0_upper)); 
                      line_pos[2] = 3; line_pos[3] = 8; break;

    case FMT4       : fprintf(lu,"%s", EV_NS(fmt1_upper)); line_pos[3] = 10; break;
    case FMT8       : fprintf(lu,"%s", EV_NS(fmt2_upper)); line_pos[3] = 11; break;
    case FMT16      : fprintf(lu,"%s", EV_NS(fmt3_upper)); line_pos[3] = 12; break;
    case FMT32      : fprintf(lu,"%s", EV_NS(fmt4_upper)); line_pos[3] = 13; break;
    case FMT64      : fprintf(lu,"%s", EV_NS(fmt5_upper)); line_pos[3] = 14; break;
    case FMT0       : fprintf(lu,"%s", EV_NS(fmt6_upper)); line_pos[3] = 14; break;
    case MM_PPMU    :
    case MM_PER_HEAD: 
    case MM_DPS     :
    case MM_PMU     :
    case LTX_BUS    : fprintf(lu,"%s", EV_NS(fmt7_upper)); line_pos[3] = 15; break;
    case FMT128     : fprintf(lu,"%s", EV_NS(fmt8_upper)); line_pos[3] = 15; break;
    default         : fprintf(lu,"%s", EV_NS(add_upper));  line_pos[0] = 7; 
                      line_pos[1] = 8; line_pos[2] = 16; line_pos[3] = 16;   break;
    }

  fprintf(lu, "\n");

  /* Calculation the binary number and put into addressing box */

  xx = 1;                                     /* set the LSB to be 1 */
  xx = xx << width - 1;                       /* shift (width-1) bits to the MSB */
  zz = 2;                                     /* offset to fill binary number */

  /* the page cannot handle anything > 16 bits, so leave the upper half off */

  absolute = reg_array[clone_index].reg_number & ~ABSOLUTE_ADDR_MASK;

  for (i = ix + 1; i < FULL_BUS_SIZE * CHARS_PER_ROW; i++) {

    if (zz == CHARS_PER_ROW)  {                               /* 3 space for 1 bit */

      zz = 0;

      /* find out the address bit to be 0 or 1 */
      if (xx & absolute) center[i] = '1';
      else               center[i] = '0';

      xx = xx >> 1;
      } 
    
    else center[i] = ' ';

    zz++; border[i] = '-'; display_type();
    }

  for (i = 0; i < 4; i++) {

    center[ix + (width - line_pos[i]) * CHARS_PER_ROW] = vert_line;
                                                                  /* fill "|" on center */
    border[ix + (width - line_pos[i]) * CHARS_PER_ROW] = cross_bar;
    }                                                             /* fill "+" on border */

  border[ix + (width - HALF_BUS) * CHARS_PER_ROW] = cross_bar;        
                                                  /* fill "+" on border for "function" */
  center[ix + (width - HALF_BUS) * CHARS_PER_ROW] = vert_line;        
  }                                               /* fill "|" on center for "function" */





/* *****************************************************************************
   Routine: display_type
   Purpose: Add the address type display to the drawn box.
   ***************************************************************************** */

void DataPos::display_type() {
  int temp = 0,lx = 0,rx = 0,ii = 0,middle = 0,zz = 0,lefty = 0;
  int left = 0;
  int right = 0;

  switch (reg_array[clone_index].addr_type) {
    case NGM_PIN    : left = 6; break;
    case NGM_PMU    : break;
    case NGM_DPS    : left = 1; break;
    case NGM_SLOT   : left = twos_root(reg_array[clone_index].slots_per_tpa) - 1; break;
    case MM_PIN     : left = 15; right =  8; break;
    case FMT4       : left = 15; right = 10; break;
    case FMT8       : left = 15; right = 11; break;
    case FMT16      : left = 15; right = 12; break;
    case FMT32      : left = 15; right = 13; break;
    case FMT64      : left = 15; right = 14; break;
    case FMT128     : left = 15; right = 15; break;
    case MM_DPS     : left = 11; right =  9; break;
    case MM_PPMU    :
    case MM_PMU     : left = 10; right =  9; break;
    case MM_PER_HEAD: left =  9; right =  9; break;
    case FMT0       :
    default         : return;
    }
  
  lx = ((FULL_BUS_SIZE-1) * CHARS_PER_ROW) - (left * CHARS_PER_ROW);
                                                  /* caculate the index of upper boundary */
  rx = (FULL_BUS_SIZE * CHARS_PER_ROW) - (right * CHARS_PER_ROW);
                                                  /* caculate the index of lower boundary */
  
  for (zz = lx; zz < rx; zz++) center[zz] = ' ';
  
  ii = strlen(reg_array[clone_index].addr_field);

  temp = (left - right) * CHARS_PER_ROW + 2;      /* get the space of display field */

  if (ii > temp) ii = temp;                       /* ii:the length of strings, temp:the 
                                                     space of display field */
  /* if the length of string bigger than the space of display field,
   * truncate the display string */
  
  middle = (temp - ii) / 2 + 1;                   // calculate the center pointer of display
  
  //strncpy(&center[lx + middle], reg_array[clone_index].addr_field, ii);
  memcpy(&center[lx + middle], reg_array[clone_index].addr_field, ii);

  center[lx] = vert_line; border[lx] = cross_bar; center[rx] = vert_line;
  border[rx] = cross_bar;
  }



/* *****************************************************************************
   Routine: list_text
   Purpose: Routine to list text field descriptions.
   ***************************************************************************** */

void DataPos::list_text(FILE* lu) {
int         i;
bool        firstSeen = false;
char        clrAttr[SMALL_BUFF] = {0};
TextDesc*   fld;

  // Output data in right to left order

  for (i = 31; i >= 0; i--) {

    fld = flds[i].textDesc;   if (!fld) continue;

    if (!firstSeen) {

      fprintf(lu, "\n");

      if (bitclear) fprintf(lu, "  I/O Field      Reset  Description");
      else          fprintf(lu, "  I/O Field             Description");

      fprintf(lu, "\n"); fprintf(lu, "\n"); firstSeen = true;
      }

    fld->listStdFld(lu);
    }

  if (secure_reg_local) 
          fprintf(lu,"\n%s\n", "** THIS REGISTER CAN BE WRITTEN BY A PRIVILEGED USER ONLY");

  if ((reg_array[clone_index].reg_number & PSEUDO_ADDR) == PSEUDO_ADDR)
                    fprintf(lu, "\n%s\n", EV_NS("** enVision software PSEUDO register **"));
  }



void TextDesc::listStdFld(FILE* lu) {
const char* rw;
char* p;
char* q;

  if (!protect) {               // if not write protect bit, then output the data field name

    switch (wrtAttr) {
      case ReadOnly : rw = "  R   "; break;
      case WriteOnly: rw = "   W  "; break;
      case ReadWrite: 
      default       : rw = "  RW  "; break;
      }

    fprintf(lu, rw);
  
    for (q = p = name; *p > ' ';) *q++ = text_toupper(*p++);

    fprintf(lu,"%-10.10s", EV_NS(name));

    if (!bitclear) fprintf(lu, "        ");
    else {                                      // board requires the bit field clear info

      if (!clrAttr) fprintf(lu, "   ?    ");    /* it was not supplied */
      else {

        if (clrAttr[0] == '-') fprintf(lu, "   -    ");   // no reset signal for this field
        else                   fprintf(lu, " %-4s   ", clrAttr); 
        }                                                       // output the signal(s) list
      } 
    
    fprintf(lu, "%s\n", desc ? desc : "");
    }
  }




void DataPos::listCtrl(FILE* lu) {
int         i;
NodeExt* node;
int         descLng;
int         maxDescLng;

  for (i = 31; i >= 0; i--) {
    
    ListExtIterator iter(flds[i].ctrlList);

    maxDescLng = 0;

    for (node = iter.startLoop(); node; node = iter.nextNode()) 
            {descLng = node->descLng();     if (descLng > maxDescLng) maxDescLng = descLng;}
    
    for (node = iter.startLoop(); node; node = iter.nextNode()) 
                                                              node->display(lu, maxDescLng);
    }
  }


void CtrlDesc::display(FILE* lu, int maxDescLng) {
int  lPos    = size_data_bus - left  - 1;           // Index of left and right bit positions
int  rPos    = size_data_bus - right - 1;           // from left edge of word
int  leftDescWidth;
int  rightDescWidth;

  rightDescWidth = PageWidth - (rPos + 2) * 3;

  leftDescWidth = lPos * 3 - 1;

  if (     maxDescLng    <= leftDescWidth) dspOnLeft( lu, maxDescLng);
  else if (leftDescWidth < rightDescWidth) dspOnRight(lu, maxDescLng);
  else                                     dspOnLeft( lu, maxDescLng);

  }



void CtrlDesc::dspOnLeft( FILE* lu, int maxDescLng) {
int  descLng   = desc ? strlen(desc) : 0;
int  noBitsWht = size_data_bus - left - 1;
int  whtLng    = noBitsWht * 3 + 1;
int  localMax  = whtLng < maxDescLng ? whtLng : maxDescLng;
int  prefixWht = whtLng - localMax - 1;
    
  fprintf(lu, "%*s%s", prefixWht, "", EV_NS(desc));
  
  fprintf(lu, "%*s", whtLng - descLng - prefixWht, ""); dspBits(lu); fprintf(lu, "\n");
  }


void CtrlDesc::dspOnRight(FILE* lu, int /*maxDescLng*/) {
int  descLng = desc ? strlen(desc) : 0;
int  noBitsWht;
    
  noBitsWht = size_data_bus - left - 1; fprintf(lu, "%*s", noBitsWht * 3 + 1, ""); 
  
  dspBits(lu); fprintf(lu, " - %s\n", EV_NS(desc));
  }


void CtrlDesc::dspBits(FILE* lu) {
int  bit;
int  i;

  for (i = right, bit = 1 << (left - right); i <= left; i++, bit = bit >> 1) {

    if (bit & count) fprintf(lu, " 1");
    else             fprintf(lu, " 0");

    if (i < left) fprintf(lu, " ");
    }
}

void DataPos::listLsb(FILE* lu) {
int         i;
LsbDesc*    fld;

  for (i = 0; i < 32; i++) {fld = flds[i].lsbDesc; if (fld) fld->display(lu);}
  }


void LsbDesc::display(FILE* lu) {
char buf[60];
char scl[60];
int  sclLng;
int  lPos = size_data_bus - left  - 1;        // Index of left and right bit positions from 
int  rPos = size_data_bus - right - 1;        // left edge of word
int  sclWidth;
int  curBit;
int  noBits;
int  pos;
int  noDashes;
int  k;
int  noBitPos;
int  noBitsWht;

  if (!name) return;

  if (left >= size_data_bus) 
                   printf("warning: the size of data bus smaller than LSB: specified.\n\n");

  for (noBits = left - right + 1, curBit = left; noBits > 0; noBits--, curBit++) {
    
    for (k = 0, *scl = 0; k < noScales; k++) {

      if (k) strcat(scl, " / ");

      sprintf(buf, "%7s%s", EV_NS(feng(scale[k].val, 4)), EV_NS(scale[k].unit)); 
      
      strcat(scl, buf); scale[k].val *= 2; 
      }

    sclLng = strlen(scl); sclWidth = PageWidth - (rPos + 1) * 3;

    noBitsWht = size_data_bus - left - 1;

    if (sclLng < sclWidth) {                            // Enough room for scale om right

      fprintf(lu, "%*s", noBitsWht*3, "");
  
      for (pos = 0; pos < noBits; pos++) fprintf(lu,"  |");
  
      fprintf(lu, "_");
  
      for (noDashes = curBit - left; noDashes > 0; noDashes--) fprintf(lu,"___");
  
      fprintf(lu, "%s", scl);
      }

    else {

      sclWidth = lPos * 3 - 1;
  
      if (sclLng < sclWidth) {                            // Enough room for scale on left
  
        fprintf(lu, "%*s", sclWidth, scl); fprintf(lu, "_");
    
        for (pos = 0; pos < noBits; pos++) fprintf(lu,"__|");
        }

      else {                                              // Squeeze scale on left if bit is
                                                          // to the right of scale text
        sclWidth = sclLng / 3;  noBitPos = sclWidth + 1; sclWidth = noBitPos * 3 - 1;

        if (noBitPos < noBitsWht + noBits) {

          fprintf(lu, "%*s", sclWidth, scl); fprintf(lu, " ");
  
          if (noBitsWht >= noBitPos) {noBitsWht -= noBitPos;  noBitPos  = 0;}
          else                       {noBitPos  -= noBitsWht; noBitsWht = 0;}
  
          fprintf(lu, "%*s", noBitsWht*3, "");
  
          for (pos = noBitPos; pos < noBits; pos++) fprintf(lu,"__|");
          }

        else {                                            // Place scale on the right of
                                                          // the remaining bits that need
          fprintf(lu, "%*s", noBitsWht*3, "");            // descriptions.
    
          for (pos = 0; pos < noBits; pos++) fprintf(lu,"  |");
        
          for (noDashes = noBitPos - noBits; noDashes > 0; noDashes--) fprintf(lu,"___");
      
          fprintf(lu, "_%s", scl);
          }
        }
      }
    
    fprintf(lu, "\n");
    }
  }


void Error::dsp() {printf("Error in line: `%s'\n", line);}

