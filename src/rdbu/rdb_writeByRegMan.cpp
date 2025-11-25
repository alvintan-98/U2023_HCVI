// Write Symbol Table for Diagnostic Read/Write Tool
// rrvt 2/7/02



#include "rdb_writeByRegMan.hxx"
#include "rdb_parseReg.hxx"
#include "include/dcvStd.hxx"
#include <ctype.h>
#include <stdio.h>


// External declarations not declared anywhere else

extern FILE* rp;
extern FILE* fp1;


class SummaryLine {

protected:

dir_entry* p;
int        ngm_board;
FILE*      lu;

public:

  static SummaryLine* create(dir_entry* p, FILE* lu);
  static void         Kill(SummaryLine* s);

           SummaryLine(dir_entry* reg, FILE* Lu);
  virtual ~SummaryLine() = 0;

  virtual void heading() = 0;
  virtual void display() = 0;
  };


inline SummaryLine::~SummaryLine() {}

struct SummaryLineB : public SummaryLine {

  SummaryLineB(dir_entry* reg, FILE* Lu) : SummaryLine(reg, Lu) {}
 ~SummaryLineB() {}
  void heading();
  void display();
  };


struct SummaryLineA : public SummaryLine {
  
  SummaryLineA(dir_entry* reg, FILE* Lu) : SummaryLine(reg, Lu) {}
 ~SummaryLineA() {}

  void heading();
  void display();
  };


static const char* name_str    = "Register:";
static const char* arw_string1 = "  When writing this register, all instances are written with "
                           "a single write.";
static const char* arw_string2 = "  To write a single instance, prefix the register name with "
                           "'_' (underscore).";



// Local Functions

static bool blankLine(char* p);


void ByRegManual::writeManual() {
board_data*  b;
dir_entry*   p;
char         curBrd[BOARD_NAME_SIZE] = {0};
                
  load_boards(CN_NORMAL); load_directory(); select_all_boards();

  lu = fopen("ByRegManual.txt", "w"); if (!lu) return;     file_open = TRUE; pad[0] = 0; 

  ll_sort(boards, 0, 0, 0); ll_sort(reg_dir, 0, 0, 7); 

  for (b = ll_top(boards); b; b = ll_next(boards)) {

    if (rp) { fclose(rp); rp = 0; }

    load_board(b->name, CN_NORMAL); display_board_note(b); free_board_note();

    fprintf(lu, "\f\n");
    }

  ll_sort(reg_dir, 0, 0, 1); 
  
  for (p = ll_top(reg_dir); p; p = ll_next(reg_dir)) {

    if (strcmp(p->board, curBrd) || !rp) {

      findBoardEntry(p->board);         if (rp) fclose(rp); rp = 0;

      load_board(p->board, CN_NORMAL); strcpy(curBrd, p->board);
      }

    rewind(rp); fseek(rp, p->file_position, SEEK_SET); load_line(rp); 
    
    load_register(CN_NORMAL); 
    
    if (!firstUnderscore && *p->symbol == '_') 
                                              {firstUnderscore = TRUE; fprintf(lu, "\f\n");}
    p->display(lu); free_register();
    }

  fclose(rp); rp = 0;

  ll_sort(reg_dir, 0, 0, 1); dspAppendix("Appendix A -- Summary Line Sorted by Name");
  ll_sort(reg_dir, 0, 0, 8); dspAppendix("Appendix B -- Summary Line Sorted by Format");
  ll_sort(reg_dir, 0, 0, 9); dspAppendix("Appendix C -- Summary Line Sorted by Address");
  }


void ByRegManual::dspAppendix(const char* title) {
dir_entry*    p;
SummaryLine*  s;
char          curBrd[BOARD_NAME_SIZE] = {0};
boolean       heading = FALSE;

  fprintf(lu, "\f\n%s\n\n", title);

  for (p = ll_top(reg_dir); p; p = ll_next(reg_dir)) {

    s = SummaryLine::create(p, lu);
    
    if (!heading) {s->heading(); heading = TRUE;}

    if (strcmp(p->board, curBrd) || !rp) {

      findBoardEntry(p->board);         if (rp) fclose(rp); rp = 0;

      load_board(p->board, CN_NORMAL); strcpy(curBrd, p->board);
      }
    
    rewind(rp); fseek(rp, p->file_position, SEEK_SET); load_line(rp); 
    
    load_register(CN_NORMAL); s->display(); free_register(); 
    
    SummaryLine::Kill(s);
    }

  fprintf(lu, "\n\n"); fclose(rp); rp = 0;
  }


board_data* findBoardEntry(char* name) {
board_data* p;

  for (p = ll_top(boards); p && strcmp(p->name, name); p = ll_next(boards)) continue;

  a_board = p; return p;
  }



/* *****************************************************************************
   Routine: display_board_note
   Purpose: Main coversheet display routine.
   ***************************************************************************** */

void ByRegManual::display_board_note(board_data* b) {
int          arw_reg_found = 0;             // non-zero if 'all_reg_write' register is found
int          offset        = PageWidth - strlen(b->name) - strlen(b->description) - 7;
char*        name          = b->name;
dir_entry*   p;
SummaryLine* s;
boolean      heading = FALSE;

  fprintf(lu, "Board: %s%*s%s\n\n", b->name, offset, "", b->description);

  for (p = ll_top(reg_dir); p && strcmp(p->board, name); p = ll_next(reg_dir)) continue;

  for (; p && !strcmp(p->board, name); p = ll_next(reg_dir)) {
    
    s = SummaryLine::create(p, lu);

    if (!heading) {s->heading(); heading = TRUE;}

    /* ignore display of reg alias if no board specified */
    
    if (p->pin_type == REG_DEF && !p->display_def) continue;

    if (p->all_reg_wr) arw_reg_found = 1;      // found an 'all-reg-write' register
    
    s->display();

    SummaryLine::Kill(s);
    }

  if (size_text((struct tc*) board_note_text)) 
                                 {fprintf(lu,"\nNotes:\n\n"); board_note_text->display(lu);}

  /* output additional notes about bit field clear */
  
  if (bitclear) {  
    fprintf(lu, "The data bit field column 'Reset' for this board indicates reset "
                                                                                "signals.");
    fprintf(lu, "\n");
    fprintf(lu, "Symbols used are:");
    fprintf(lu, "\n");
    fprintf(lu, "   U = PowerUp, S = System Reset, I = Initialize, B = Busy and "
                                                                              "'-' = none");
    fprintf(lu, "\n\n");
    }

  /* output additional notes about 'all-reg-write' FMT */
  
  if (arw_reg_found) {
    fprintf(lu, "This board contains registers that will have all instances "
                                                                         "of the register");
    fprintf(lu, "\n");
    fprintf(lu, "written with a single write. The register format code for "
                                                                      "these registers is");
    fprintf(lu, "\n");
    fprintf(lu, "FMT0/XXX-XXX. A single instance of the register may be "
                                                                    "written by prefixing");
    fprintf(lu, "\n");
    fprintf(lu, "the register name with an '_' (underscore character)");
    fprintf(lu, "\n\n");
    }

  fprintf(lu, "\n\n");
  }




SummaryLine* SummaryLine::create(dir_entry* p, FILE* lu) {

  if (p->bd_sys_bus_type > 1) return new SummaryLineB(p, lu); 
  
  return new SummaryLineA(p, lu);
  }



void SummaryLine::Kill(SummaryLine* s) {delete s;}


SummaryLine::SummaryLine(dir_entry* reg, FILE* Lu) {

  p = reg; lu = Lu;

  if      (p->bd_sys_bus_type > 1)      ngm_board = 2;
  else if (p->pin_type        < MM_PIN) ngm_board = 1;        /* NGM register */
  else                                  ngm_board = 0;
  }



static const char* NGM_head  = " REGISTER    FORMAT     ADDR    DESCRIPTION";
static const char* NGM_block = "----------- -------- ---------- ---------------------------"
                                                                           "--------------";
static const char* MM_head   = "REGISTER  FORMAT  LS    ADDR    DESCRIPTION";
static const char* MM_block  = "-------- -------- -- ---------- ---------------------------"
                                                                           "--------------";
static const char* DS_head   = "REGISTER   FORMAT       RW ADDR     BBA DESCRIPTION";
static const char* DS_block  = "---------- ------------ -- -------- --- -------------------"
                                                                      "-------------------";




void SummaryLineB::heading() {
    
  fprintf(lu, "%s\n", EV_NS(DS_head)); 
  
  fprintf(lu, "%s\n", EV_NS(DS_block));
  }


void SummaryLineB::display() {
char* type = 0;
char* format   = 0;

  fprintf(lu,"%-10.10s ", EV_NS(p->symbol)); fprintf(lu, "%s", p->getFormat());

  if (p->pin_type == REG_DEF)
    fprintf(lu, "                 - same as %s on board %s -", 
                                                  EV_NS(p->base_reg), EV_NS(p->board_name));
  else {
    switch (p->rd_wr) {
      case 'R': fprintf(lu," R  "); break;
      case 'W': fprintf(lu,"  W "); break;
      default : fprintf(lu," RW "); break;
      }

    fprintf(lu, "%08x", getBaseAddr(p));

    /* append "R" to address for reserved register address */

    if (p->reserved) fprintf(lu,"R");
    else             fprintf(lu," ");
    }

  /* display the Bytebus address */

  if (p->bba_reg_def) fprintf(lu,"%03x ", p->bytebus_addr & 0xFFF);
  else                fprintf(lu,"    ");

  fprintf(lu,"%s\n", EV_NS(p->title));
  }


void SummaryLineA::heading() {

  if (ngm_board == 1) {

    fprintf(lu,"%s", EV_NS(NGM_head)); fprintf(lu, "\n");

    fprintf(lu,"%s", EV_NS(NGM_block));
    }

  else if (ngm_board == 0) {

    fprintf(lu,"%s", EV_NS(MM_head)); fprintf(lu, "\n");

    fprintf(lu,"%s", EV_NS(MM_block));
    }

  fprintf(lu, "\n");
  }


void SummaryLineA::display() {
char type[4] = {0};

  fprintf(lu,"%-10.10s ", EV_NS(p->symbol)); fprintf(lu, "%s", p->getFormat());

  if (p->pin_type >= MM_PIN) {

    if (p->base_add & 2) fprintf(lu," S ");
    else                 fprintf(lu," L ");

    if (((p->base_add & PSEUDO_ADDR) == PSEUDO_ADDR) || 
        ((p->base_add & 0xFF000000) == DS_PSEUDO_ADDR) ||
	 ((p->base_add & 0xFF000000) == HF_PSEUDO_ADDR))	    fprintf(lu,"     xxxx ");
    else if (p->base_add & ABSOLUTE_ADDR_MASK)        fprintf(lu," %08X",      p->base_add);
    else                                              fprintf(lu,"     %04X ", p->base_add);
    }

  /* display the Bytebus address */

  if (p->bba_reg_def) fprintf(lu,"%03x", p->bytebus_addr & 0xFFF);
  else                fprintf(lu,"    ");

  fprintf(lu,"%s\n", EV_NS(p->title));
  }





void dir_entry::display(FILE* lu) {
int      i;
int      noData = 0;
DataPos  data[20];
const char*    ttl;
DataPos* reg {NULL};
int      offst;
const char*    s;

  if (!*symbol) return;
  
  dspHeading(lu);

  data[0].title = "Data fields";

  for (; size_left(data_text); hold_text(data_text)) {
    
    ttl = data[noData].get(data_text); 
    
    if (noData >= no_elements(data)) {err.dsp(); return;}

    noData++; data[noData].title = ttl ? ttl : "Data fields";
    }
  
  if (strchr(disp_comm, 'A') && bd_sys_bus_type < 2) {

    for (i = 0; i < noData; i++) {

      reg = &data[i];

      clone_index = i; fprintf(lu, "\nAddress fields:\n");;
        
      reg->draw_box(size_data_bus, ' ', 'A', lu);
    
      list_address(lu,addr_text);
      }
    }

  else if (strchr(disp_comm, 'D')) {

    for (i = 0; i < noData; i++) {

      reg = &data[i]; fprintf(lu, "\n%s:\n", reg->title); 
        
      reg->draw_box(size_data_bus, '/', 'D', lu);

      reg->listCtrl(lu); reg->listLsb(lu); reg->list_text(lu);
      }
    
    fprintf(lu, "\n");
    }

  else fprintf(lu, "\n");

  if (noMemoryReg) {

    offst = noAltDataReg == 0 ? 19 : noAltDataReg == 1 ? 27 : 28;

    s = noMemoryReg > 1 ? "s" : "";

    fprintf(lu, "Memory Data Register\n  Address Register%s:%*s", 
                                                             s, (int)(offst - 18 - strlen(s)), ""); // 32_to_64_porting
    
    for (i = 0; i < noMemoryReg; i++) fprintf(lu, "  %s", memoryReg[i]);

    if (noAltDataReg) {
  
      fprintf(lu, "\n  Alternative Data Register%s:", noAltDataReg > 1 ? "s" : "");
      
      for (i = 0; i < noAltDataReg; i++) fprintf(lu, "  %s", altDataReg[i]);
      }

    if (autoIncrement)  fprintf(lu, "\n  Auto Increment by%*s%i", 
                                                             offst - 16, "", autoIncrement);
    else if (increment) fprintf(lu, "\n  Increment by%*s%i", offst - 11, "", increment);
    else                fprintf(lu, "\n  Increment by%*s1",  offst - 11, "");
    fprintf(lu, "\n\n");
    }

  if (strchr(disp_comm,'N')) 
                      {fprintf(lu,"Notes:\n\n"); note_text->display(lu); fprintf(lu, "\n");}

  if (strchr(disp_comm,'H') && size_text((struct tc*) hist_text) > 0) 
                    {fprintf(lu,"History:\n\n"); hist_text->display(lu); fprintf(lu, "\n");}

  /* display register note for 'all-register-write' registers */
  
  if (all_reg_wr) 
         {fprintf(lu,"%s\n", EV_NS(arw_string1)); fprintf(lu,"%s\n\n", EV_NS(arw_string2));}

  fprintf(lu, "\n");

  if (reg != NULL)
    for (i = 0; i < noData; i++) reg->removeAll();
  }


void dir_entry::dspHeading(FILE* lu) {
int     ln2;
int     lnReg;
int     lnRegTtl;
char*   fmt;
char    field[128];
int     offst;

  lnReg = dspRegisterName(lu); 
  
  ln2 = strlen(title);

  if (ln2) {fprintf(lu," -- %s", EV_NS(title)); lnRegTtl = lnReg + ln2 + 4;}
  else                                             lnRegTtl = lnReg;
  
  getAddress(field); ln2 = strlen(field);

  offst = PageWidth/2 - lnRegTtl - ln2/2;    if (offst <= 3) offst = 3;

  fprintf(lu, "%*s%s", offst, "", field);

  offst = PageWidth - lnRegTtl - offst - ln2 - lnReg;

  fprintf(lu, "%*s", offst, ""); dspRegisterName(lu);

  fprintf(lu, "\n\nBoard: %s", EV_NS(board)); lnReg = strlen(EV_NS(board)) + 7;

  fmt = getFormat(); ln2 = strlen(fmt); offst = PageWidth/2 - lnReg - ln2/2;

  fprintf(lu, "%*s%s", offst, "", fmt); lnReg += offst + ln2;

  ln2 = strlen(EV_NS(rev_date));

  if (ln2) {

    offst = PageWidth - lnReg - ln2 - 10;

    fprintf(lu,"%*sRev Date: %s", offst, "", EV_NS(rev_date));
    }
  
  fprintf(lu, "\n");

  if (strchr(disp_comm, 'I') && bba_reg_def) {      // Bytebus register address was defined

    offst = PageWidth/2 - (21 + strlen(EV_NS(bb_reg_name)))/2;
      
    fprintf(lu, "%*sBytebus Address: %04X  %s\n", offst, "",
                                                    bytebus_addr, EV_NS(bb_reg_name));
    }
  }




int dir_entry::dspRegisterName(FILE* lu) {
int lng = strlen(symbol);

  fprintf(lu, "%s", EV_NS(symbol));
  
  if (secure_reg) {fprintf(lu," **"); lng += 3;}               /* flag secure register */

  return lng;
  }


// format base address and return in field

void dir_entry::getAddress(char* field) {
const char* caption;

  caption = pin_type == FMTA32 || pin_type == SWFA32 ? "Bd Addr: " : "Base Address: ";

  if (((base_add & PSEUDO_ADDR) == PSEUDO_ADDR) || 
      ((base_add & 0xFF000000)  == DS_PSEUDO_ADDR) || 
       ((base_add & 0xFF000000)  == HF_PSEUDO_ADDR)) sprintf(field, "%s    xxxx", caption);
  
  else if ((base_add & ABSOLUTE_ADDR_MASK) && bd_sys_bus_type < 2) 
                                               sprintf(field, "%s%08X", caption, base_add);
  
  else if (pin_type == FMTA32) 
                   sprintf(field, "%s%08X  Offset: %08X", caption, bd_base_add, offset);

  else if (pin_type == SWFA32) sprintf(field, "%s    xxxx", caption);

  else if (bd_sys_bus_type == 1) sprintf(field, "%s%04X", caption, base_add & 0x0000FFFF);

  else sprintf(field, "%s%08X", caption, base_add);
  }




// Get Base Address
//  Returns true if hardware address else returns false
//  baseAddress - reference to return value
//  offset      - reference to offset value returned for FMTA32 pin type

boolean dir_entry::getBaseAddress(unsigned& baseAddress) {

  if (((base_add & PSEUDO_ADDR) == PSEUDO_ADDR) || 
      ((base_add & 0xFF000000)  == DS_PSEUDO_ADDR) ||
      ((base_add & 0xFF000000)  == HF_PSEUDO_ADDR))    return false;
  
  if (pin_type == SWFA32) return false;

  if (bd_sys_bus_type == 1) {baseAddress = base_add & 0x0000FFFF; return baseAddress != 0;}

  if (bd_sys_bus_type < 2 && (base_add & ABSOLUTE_ADDR_MASK)) 
                                          {baseAddress = base_add; return baseAddress != 0;}
  
  if (pin_type == FMTA32) {baseAddress = bd_base_add + offset; return baseAddress != 0;}

  baseAddress = base_add; return baseAddress != 0;
  }



char* dir_entry::getFormat() {
static char buf[50];
const char*       fmt;
const char*       type = 0;

  buf[0] = 0;

  type = (((base_add & PSEUDO_ADDR) == PSEUDO_ADDR) || 
                             ((base_add & 0xFF000000) == DS_PSEUDO_ADDR) || ((base_add & 0xFF000000) == HF_PSEUDO_ADDR)) ? "SWF" : "FMT";

  if (bd_sys_bus_type == 7) {                 /* Fusion Digital Bus registers */

    switch (pin_type) {
      
      case SWF0   :
      case FMT0   : fmt = "0000"; goto dsp_A;
      case SWF1   :                                                   
      case MM_PIN : fmt = "0001"; goto dsp_A;
      case SWF2   :                                                   
      case FMT2   : fmt = "0002"; goto dsp_A;
      case SWF4   :                                                   
      case FMT4   : fmt = "0004"; goto dsp_A;
      case SWF8   :                                                   
      case FMT8   : fmt = "0008"; goto dsp_A;
      case SWF16  :                                                   
      case FMT16  : fmt = "0016"; goto dsp_A;
      case SWF32  :                                                   
      case FMT32  : fmt = "0032"; goto dsp_A;
      case SWF64  :                                                   
      case FMT64  : fmt = "0064"; goto dsp_A;
      case SWF128 :                                                   
      case FMT128 : fmt = "0128"; goto dsp_A;
      case SWF256 :                                                   
      case FMT256 : fmt = "0256"; goto dsp_A;
      case SWF512 :                                                   
      case FMT512 : fmt = "0512"; goto dsp_A;
      case SWF1024:                                                   
      case FMT1024: fmt = "1024"; goto dsp_A;
      case SWF2048:                                                   
      case FMT2048: fmt = "2048"; goto dsp_A;
dsp_A:              sprintf(buf, "%3s%s-%03u ", EV_NS(type), fmt, 
                                                          (base_add & 0xFF8000) >> 15);
                    break;

      case SWFA32 : sprintf(buf,"SWFA32      "); break;
      case FMTA32 : sprintf(buf,"FMTA32      "); break;
      case REG_DEF: sprintf(buf,"            "); break;
      default     : sprintf(buf,"          ");   break;
      }

    return buf;
    } 

  if (bd_sys_bus_type > 1) return getFormat_B(type);
  return getFormat_A(type);
}



// Return a string containing the format of the register

char* dir_entry::getFormat_B(const char* type) {
static char buf[50];
//char*       fmt   = 0;

  buf[0] = 0;

  switch (pin_type) {
    case ONE_OF     : sprintf(buf,"         $%05X",base_add); break;
    case NGM_PIN    : sprintf(buf,"  PIN    $%05X",base_add); break;
    case NGM_PMU    : sprintf(buf,"  PMU    $%05X",base_add); break;
    case NGM_DPS    : sprintf(buf,"  DPS    $%05X",base_add); break;
    case NGM_SLOT   : sprintf(buf,"  REP    $%05X",base_add); break;
    case SWF1       :
    case MM_PIN     : sprintf(buf,"%3s0001-%03u ", EV_NS(type),
                                                               (base_add & 0xF8) >> 3);
                      break;
    case SWF4       :
    case FMT4       : sprintf(buf,"%3s0004-%03u ", EV_NS(type),
                                                              (base_add & 0x3C0) >> 6);
                      break;
    case SWF8       :
    case FMT8       : sprintf(buf,"%3s0008-%03u ", EV_NS(type),
                                                              (base_add & 0x7C0) >> 6);
                      break;
    case SWF16      :
    case FMT16      : sprintf(buf,"%3s0016-%03u ", EV_NS(type),
                                                              (base_add & 0xFC0) >> 6);
                      break;
    case SWF32      :
    case FMT32      : sprintf(buf,"%3s0032-%03u ", EV_NS(type),
                                                             (base_add & 0x1FC0) >> 6);
                      break;
    case SWF64      :
    case FMT64      : sprintf(buf,"%3s0064-%03u ", EV_NS(type),
                                                             (base_add & 0x3FC0) >> 6);
                      break;
    case SWF128     :
    case FMT128     : sprintf(buf,"%3s0128-%03u ", EV_NS(type),
                                                             (base_add & 0x7FC0) >> 6); 
                      break;
    case SWF256     :
    case FMT256     : if (all_reg_wr) 
                        sprintf(buf,"%3s0/256-%03u ", EV_NS(type),
                                                         (base_add >> 6) & 0x00000FFF);
                      else 
                        sprintf(buf,"%3s256-%03u  ", EV_NS(type),
                                                         (base_add >> 6) & 0x00000FFF); 
                      break;
    case SWF0       :
                       sprintf(buf,"%3s0000-%03u ", EV_NS(type),
                                                             (base_add & 0xFFC0) >> 6);
                      break;

    case TPA        : sprintf(buf,"TPA-%03u     ", (base_add & 0x7FC0) >> 6); break;
    case SWT        : sprintf(buf,"SWT-%03u     ", (base_add & 0x7FC0) >> 6); break;
    case MM_PPMU:
    case MM_PER_HEAD:
    case MM_PMU     :		/* MM_VI */
    case MM_DPS     :		/* MM_DPS */
    case LTX_BUS    : if (base_add & 0x8000)
                        sprintf(buf,"TPA-%03u   ", (base_add & 0x7FC0) >> 6);
                      else
                        sprintf(buf,"LTX-%03u   ", (base_add & 0x3FC0) >> 6); 
                      break;
    case SWFA32     : sprintf(buf,"SWFA32      "); break;
    case FMTA32     : sprintf(buf,"FMTA32      "); break;
    case REG_DEF    : sprintf(buf,"            "); break;
    default         : sprintf(buf,"          ");   break;
    }

  return buf;
  }



char* dir_entry::getFormat_A(const char* type) {
static char buf[50];
//char*       fmt   = 0;

  switch (pin_type) {
    case ONE_OF     : sprintf(buf,"         $%05X",base_add); break;
    case NGM_PIN    : sprintf(buf,"  PIN    $%05X",base_add); break;
    case NGM_PMU    : sprintf(buf,"  PMU    $%05X",base_add); break;
    case NGM_DPS    : sprintf(buf,"  DPS    $%05X",base_add); break;
    case NGM_SLOT   : sprintf(buf,"  REP    $%05X",base_add); break;
    case SWF1       : sprintf(buf,"%3s01-%02d  ", EV_NS(type), (base_add & 0xF8) >> 3); 
                      break;
    case SWF4       : sprintf(buf,"%3s04-%02d  ", 
                                                 EV_NS(type), (base_add & 0x3C0) >> 6); 
                      break;
    case SWF8       : sprintf(buf,"%3s08-%02d  ", 
                                                 EV_NS(type), (base_add & 0x7C0) >> 6); 
                      break;
    case SWF16      :
    case FMT16      : sprintf(buf,"%3s16-%02d  ",
                                                 EV_NS(type), (base_add & 0xFC0) >> 6); 
                      break;
    case SWF32      :
    case FMT32      : sprintf(buf,"%3s32-%02d  ",
                                                EV_NS(type), (base_add & 0x1FC0) >> 6); 
                      break;
    case SWF64      :
    case FMT64      : sprintf(buf,"%3s64-%02d  ",
                                                EV_NS(type), (base_add & 0x3FC0) >> 6); 
                      break;
    case SWF128     :
    case FMT128     : sprintf(buf,"%3s128-%03d  ",
                                                 EV_NS(type),(base_add & 0x7FC0) >> 6); 
                      break;
    case SWF256     :
    case FMT256     : if (all_reg_wr) 
                        sprintf(buf,"%3s0/256-%03d", EV_NS(type),
                                                         (base_add >> 6) & 0x00000FFF);
                      else 
                        sprintf(buf,"%3s256-%03d  ", EV_NS(type),
                                                         (base_add >> 6) & 0x00000FFF); 
                      break;
    case SWF0       :
    case FMT0       : sprintf(buf,"%3s0-%03d  ", EV_NS(type), 
                                                             (base_add & 0x3FC0) >> 6); 
                      break;
    
    case TPA        : sprintf(buf,"TPA-%03d  ", (base_add & 0x7FC0) >> 6); break;
    case SWT        : sprintf(buf,"SWT-%03d  ", (base_add & 0x7FC0) >> 6); break;
    case MM_PPMU:
    case MM_PER_HEAD:
    case MM_PMU     :		/* MM_VI */
    case MM_DPS     :		/* MM_DPS */
    case LTX_BUS    : if (base_add & 0x8000)
                        sprintf(buf,"TPA-%03d   ", (base_add & 0x7FC0) >> 6);
                      else
                        sprintf(buf,"LTX-%03o   ", (base_add & 0x3FC0) >> 6); 
                      break;
    case SWFA32     : sprintf(buf,"SWFA32      "); break;
    case FMTA32     : sprintf(buf,"FMTA32      "); break;
    case REG_DEF    : sprintf(buf,"            "); break;
    default         : sprintf(buf,"          ");   break;
    }

  return buf;
  }



/* *****************************************************************************
   Routine: text_list
   Purpose: Display all text in block pointed to.
   ***************************************************************************** */

void tc::display(FILE* lu) {
int   i, n;
char* p;
int   noBlankLines = 0;
  
  n = size_text();

  for (i = 1; i <= n; i++)  {

    p = next_text();            if (!p) continue;

    if (blankLine(p)) {noBlankLines++; continue;}
    
    if (noBlankLines) {fprintf(lu, "\n"); noBlankLines = 0;}

    fprintf(lu,"  %s\n", p);
    }
  }


static bool blankLine(char* p) {
char ch;  

  for (ch = *p; ch; ch = *++p) if (ch > ' ') return false;

  return true;
  }

