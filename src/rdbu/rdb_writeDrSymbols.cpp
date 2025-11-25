// Write dr Symbol Table File
// rrvt 2/11/02



#include "rdb_writeDrSymbols.hxx"
#include "rdb_writeByRegMan.hxx"
#include <ctype.h>


static const DrSymbol nilFld(DrSymbol::FldSymbol);


// Local functions

static RegFormat getRegFormat(dir_entry* p);



void DrSymbols::write() {
dir_entry* p;
char       curBrd[BOARD_NAME_SIZE] = {0};
                
  load_boards(CN_NORMAL); load_directory(); select_all_boards();

  if (!table.create("dr.symbols")) return;

  ll_sort(reg_dir, 0, 0, 1); 
  
  for (p = ll_top(reg_dir); p; p = ll_next(reg_dir)) {

    if (strcmp(p->board, curBrd) || !rp) {

      findBoardEntry(p->board);         if (rp) fclose(rp); rp = 0;

      load_board(p->board, CN_NORMAL); strcpy(curBrd, p->board);
      }
    
    rewind(rp); fseek(rp, p->file_position, SEEK_SET); load_line(rp); 
    
    load_register(CN_NORMAL); writeOneSymbol(p); free_register();
    }

  fclose(rp); rp = 0;
  }




void DrSymbols::writeOneSymbol(dir_entry* p) {
char*     display_code = p->disp_comm;
DrSymbol  sym(DrSymbol::RegSymbol);
int       noData;
DataPos   data[20];                                              // array of data pointers
const char*     title;
int       i;

  sym.name(p->symbol); 
  
  if (!p->getBaseAddress(sym.u.reg.address)) return;

  sym.u.reg.allPinWrite = p->all_reg_wr;
  sym.u.reg.regFormat   = getRegFormat(p);

  for (i = 0; i < noMemoryReg && i < no_elements(sym.u.reg.addressFld); i++) 
    strncpy(sym.u.reg.addressFld[i], memoryReg[i], sizeof(sym.u.reg.addressFld[0]));

  if (noMemoryReg > no_elements(sym.u.reg.addressFld))
    printf("Number of memory registers for %s exceeds symbol table allotment\n", p->symbol);

  for (i = 0; i < noAltDataReg && i < no_elements(sym.u.reg.altDataReg); i++) 
    strncpy(sym.u.reg.altDataReg[i], altDataReg[i], sizeof(sym.u.reg.altDataReg[0]));

  if (noAltDataReg > no_elements(sym.u.reg.altDataReg))
    printf("Number of alternative data registers for %s exceeds symbol table allotment\n", 
                                                                                 p->symbol);
  sym.u.reg.noAddressFld  = noMemoryReg;
  sym.u.reg.autoIncrement = autoIncrement;
  sym.u.reg.increment     = increment ? increment : 1;

  if (*dupReg) 
    sym.firstField(dupReg);

  else if (strchr(display_code, 'D')) {

    data[0].title = "Data fields";

    for (noData = 0; size_left(data_text); hold_text(data_text)) {
      
      title = data[noData].get(data_text); 
      
      if (noData >= no_elements(data)) {err.dsp(); return;}
      
      noData++; data[noData].title = title ? title : "Data fields";
      }

    outputFlds(sym, data, noData);
    }

  table.write(sym);
  }


/* Fusion Digital Bus registers */

static RegFormat getRegFormat(dir_entry* p) {

  if (p->bd_sys_bus_type != 7) return NilRegFormat;
  
  switch (p->pin_type) {
    case FMT0   : return Format_0;
    case FMT1   : return Format_1;
    case FMT2   : return Format_2;
    case FMT4   : return Format_4;
    case FMT8   : return Format_8;
    case FMT16  : return Format_16;
    case FMT32  : return Format_32;
    case FMT64  : return Format_64; 
    case FMT128 : return Format_128;
    case FMT256 : return Format_256; 
    case FMT512 : return Format_512;
    case FMT1024: return Format_1024;
    case FMT2048: return Format_2048; 
    default     : return NilRegFormat; 
    }
  }


void DrSymbols::outputFlds(DrSymbol& sym, DataPos* data, int noData) {
int       i, j, k;
DataPos*  reg;
FldDesc*  fldDesc;
TextDesc* text {NULL};
LsbDesc*  lsb;
char      name[SymbolNameLng];
int       writeProtect = -1;                        // Default no write protect.
int       protectLast {0};
DrSymbol  fld(DrSymbol::FldSymbol);

  for (i = 0; i < noData; i++) {

    reg = &data[i];

    for (j = no_elements(reg->flds) - 1; j >= 0 ; j--) {

      fldDesc = &reg->flds[j];

      if (fldDesc->textDesc) {

        text = fldDesc->textDesc;

        if (text->protect) {

          writeProtect = text->left; 
          
          for (k = j - 1; k >= 0; k--) {
            
            fldDesc = &reg->flds[k];  
            
            if (fldDesc->textDesc && fldDesc->textDesc->protect) break;
            }

          protectLast = 1 << k + 1; continue;
          }

        fixName(text->name, sym.name(), name);

        if (*fld.name()) {fld.nextField(name); fnFld(fld, sym);}

        fld = nilFld; fld.name(name); fld.reg(sym.name());

        fld.u.fld.wrtAttr = text->wrtAttr;
        fld.u.fld.left    = text->left;
        fld.u.fld.right   = text->right;

        if (text->left < writeProtect) {
          
          fld.u.fld.writeProtected = 1 << writeProtect;
          
          fld.u.fld.protectMask = fld.u.fld.writeProtected - protectLast;
          }

        if (fldDesc->lsbDesc) {

          lsb = fldDesc->lsbDesc;

          if (fld.u.fld.left != lsb->left || fld.u.fld.right != lsb->right)
            printf("%s::%s text and floating point descriptions differ in field bounds\n", 
                   sym.name(), fld.name()
                   );

          fld.u.fld.noScales = lsb->noScales;

          for (k = 0; k < lsb->noScales; k++) {
            fld.u.fld.scale[k].val  = lsb->scale[k].val;
            fld.u.fld.scale[k].unit = *lsb->scale[k].unit;
            }
          }
        }

      else if (fldDesc->lsbDesc) {

        lsb = fldDesc->lsbDesc; fixName(lsb->name, sym.name(), name);

        if (*fld.name()) {fld.nextField(name); fnFld(fld, sym);}

        fld = nilFld; fld.name(name); fld.reg(sym.name());

        fld.u.fld.left = lsb->left; fld.u.fld.right = lsb->right;

        if (text != NULL && text->left < writeProtect) {fld.u.fld.writeProtected = 1 << writeProtect;}

        for (k = 0; k < lsb->noScales; k++) {
          fld.u.fld.scale[k].val  = lsb->scale[k].val;
          fld.u.fld.scale[k].unit = *lsb->scale[k].unit;
          }
        }
      }

    reg->removeAll();
    }

  fnFld(fld, sym);
  }


void DrSymbols::fnFld(DrSymbol& fld, DrSymbol& sym) {

  if (*fld.name()) {

    table.write(fld); 
    
    if (!*sym.firstField()) sym.firstField(fld.name());

    sym.u.reg.noDataFields++;
    }
  }



void DrSymbols::fixName(const char* name, const char* reg, char* nm) {
const DrSymbol* p;
int             x;
char            ch = '1';

  cpLower(EV_NS(name), nm);  x = strlen(nm);   if (x >= SymbolNameLng-1) x--;

  while (table.find(nm, reg, p)) {nm[x] = ch; nm[x+1] = 0; ch = ch == '9' ? 'a' : ch + 1;}
  }
