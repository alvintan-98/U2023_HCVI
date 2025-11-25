//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: prog.cxx
// Created: Apr 03, 1997
// Description:
//


#include "diagPatternParser.hxx"
#include "diagSequence.hxx"


// Local Functions

static void dspTimingInfo();
static void dspCntPosition(char* name, CntPosition& p);
static void dspPosition(   char* name, Position&    p);
static void dspName(NewString* n);
static void dspName(char* n);
static void dspTitle(char* n);
static void dspType(UTLPatternContent t);
static void dspInt(int x);
static void dspHex(int x);
static void dspBool(int b);
static void dspDbl(double d);
static void dspEvent(int e);


// Main test program

int main(int argc, char* argv[]) {
DiagPatternParser*  parser  = DiagPatternParser::create();
SequenceList&       seqList = parser->seqList;
Sequence*           seq;
PatternDescList*    descList;
PatternDesc*        desc;
DiagPatternList&    patList = parser->patList;
DiagPattern*        pattern;
DiagPatternRowList* rowList;
DiagPatternRow*     row;
int                 i;
  
  if (argc < 2) {printf("USAGE: sa <filename>\n"); return 0;}
  
  if (!parser->ParseFile(argv[1])) {

    for (seq = seqList.startLoop(); seq; seq = seqList.nextNode()) {

      printf("\n\n");
      dspTitle("Sequence"); dspName(seq->name); printf("\n");
      dspTitle("LoadAddr"); dspInt(seq->loadAddress); printf("\n");
      
      dspTitle("StopMode"); dspHex(seq->stopMode); printf("\n");
      dspCntPosition("FctTrig",  seq->fctTrig);
      dspCntPosition("IfMode",   seq->ifMode);
      dspCntPosition("DspTrig",  seq->dpsTrig); printf("\n");
      
      descList = &seq->patternDescs;

      printf("\nDescriptors\n\n");

      for (desc = descList->startLoop(); desc; desc = descList->nextNode()) {
        
        dspTitle("PatternName"); dspName(desc->patternName); printf("\n"); 
        dspTitle("Type");        dspType(desc->type);        printf("\n");

        dspPosition("StartAddr", desc->startAddress);        printf("\n");
        dspPosition("StopAddr",  desc->stopAddress);         printf("\n");
        dspTitle("Count");       dspInt(desc->stopCount);    printf("\n");
        dspPosition("NextStart", desc->nextStartAddr);       printf("\n");
        dspPosition("NextStop",  desc->nextStopAddr);        printf("\n");
        }
      }

    // Now display patterns

    printf("\n\nPatterns\n");

    for (pattern = patList.startLoop(); pattern; pattern = patList.nextNode()) {
      printf("\nPattern Group\n\n");
      dspTitle("Name");     dspName(pattern->name);    printf("\n");
      dspTitle("Type");     dspType(pattern->type);    printf("\n");
      dspTitle("LoadAddr"); dspInt(pattern->loadAddr); printf("\n");
      dspTitle("dupPins");  dspBool(pattern->dupPins); printf("\n");

      rowList = &pattern->rowList;
      
      printf("\nRows   "); dspTitle("No of Rows"); dspInt(pattern->noRows); printf("\n");

      for (row = rowList->startLoop(); row; row = rowList->nextNode()) {
        printf("\n");
        dspTitle("Label Used");   dspBool(row->LabelUsed);        printf("\n");
        dspTitle("Offset");       dspInt(row->Offset);            printf("\n");
        dspTitle("Label");        dspName(row->Label);            printf("\n");
        dspTitle("Sync");         dspInt(row->Sync);              printf("\n");
        dspTitle("Period");       dspInt(row->Period);            printf("\n");
        dspTitle("Igins");        dspInt(row->Igins);             printf("\n");
        dspTitle("Igdat");        dspInt(row->Igdat);             printf("\n");
        dspTitle("Dpacm");        dspInt(row->Dpacm);             printf("\n");
        dspTitle("DpacmAddr");    dspInt(row->DpacmAddr);         printf("\n");
        dspTitle("Swc");          dspInt(row->Swc);               printf("\n");
        dspTitle("uInstruction"); dspName(row->MicroInstruction); printf("\n");

        for (i = 0; i < row->noTimeSetAddrEntries(); i++) 
                                      printf("%02x ", row->GetTimeSetAddr(i)); printf("\n");
        }
      }
    }

  dspTimingInfo();

  DiagPatternParser::kill();

  return 0;
  }



static void dspTimingInfo() {
DiagTimingParser* timing = DiagTimingParser::create();
int               i;

  printf("\n\nTiming Info\n");

  for (i = 0, timing->startLoop(); timing->nextBlock(); ) {
    printf("\n");

    dspTitle("Base Period"); dspDbl(timing->GetBasePeriod(i)); printf("\n");
     
    while (timing->nextStatement()) {
      dspTitle("Pin Group");  dspName(timing->GetDest());      printf("\n");
      dspTitle("Ltsa");       dspInt(timing->GetLTSA());       printf("\n");
      dspTitle("Period");     dspDbl(timing->GetPeriod());     printf("\n");
      dspTitle("Sync Clock"); dspDbl(timing->GetSyncClock());  printf("\n");

      dspTitle("Time Sets");

      for (i = 0; i < 4; i++) {
        dspDbl(timing->GetTime(i+1)); printf(" "); 
        dspEvent(timing->GetEvent(i+1)); printf("  ");
        }
      printf("\n");
      }
    }
  }



static void dspCntPosition(char* name, CntPosition& p) {
  
  dspTitle(name);

  dspInt(p.count); printf(", "); dspPosition(0, p.p); printf("\n");
  }


static void dspPosition(char* name, Position& p) {

  if (name) dspTitle(name);

  printf("%8s, ", *p.label ? *p.label : ""); dspInt(p.address);
  }


static void dspName(NewString* n) {if (n) dspName(*n); else printf("%12s", "");}


static void dspName(char* n) {
int lng;
int offset;

  if (n) {lng = strlen(n); offset = lng < 12 ? 12 - lng : 1; printf("%s%*s", n, offset,"");}
  
  else printf("%12s", "");
  }



static void dspTitle(char* n) {
int lng;
int offset;

  if (n) {lng = strlen(n); offset = lng < 12 ? 12 - lng : 1; printf("%s:%*s", n,offset,"");}
  
  else printf("%12s", "");
  }


static char* typeNames[] = {"EV_DPM_PAT",  "EV_CPM_PAT", "EV_APG_PAT", "EV_BASE_PAT", 
                            "UTL_KAP_PAT", "UTL_END_PATTERN_CONTENT_TYPES"
                             };


static void dspType(UTLPatternContent t) {printf("%s", typeNames[t]);}


static void dspInt(int x) {if (x >= 0) printf("%8i", x); else printf("%8s", "");}

static void dspHex(int x) {printf("0x%08x", x);}


static void dspBool(int b) {printf("%s", b ? "True " : "False");}


static void dspDbl(double d) {printf("%10.5g", d);}


static void dspEvent(int e) {printf("%2i", e);}


int nerrs = 0;


void InitParseErrorProcessing() {nerrs = 0;} 


void IncYxxMessage () {nerrs++;} 


void StoreMessageStr(const char* str) {printf("%s\n", str);}


void VStoreMessage(const char *fmt, const va_list args) {vprintf(fmt, args);}


int ReportParseErrors(char *phase) 
                      {if (nerrs) printf("%s # errors = %i\n", phase, nerrs); return nerrs;}


char source[128];


const char* GetEnvisionParsingSource() {return source;}


void SetDiagErr() {
  
extern void YaccReportEnvisionErrorOn();      // added to yy_err.cxx in YACC++ lib
  
  YaccReportEnvisionErrorOn();
  
  strcpy(source, "DiagPattern");              // removed "Error" -- let yacc insert severity
  }



void ResetDiagErr() {

extern void YaccReportEnvisionErrorOff(); // added to yy_err.cxx in YACC++ lib

  YaccReportEnvisionErrorOff(); strcpy(source, "Expression Processor");
  }





// MicroInstruction parsing stuff -- stubed

void FreeRefTable(EVi_RefTable* ref_tbl, int cnt) {

  if (ref_tbl == NULL) return;

  for (int ii=0; ii < cnt; ii++) 
                    {if (ref_tbl[ii].label) free(ref_tbl[ii].label); ref_tbl[ii].label = 0;}

  free((char*) ref_tbl);
  }


