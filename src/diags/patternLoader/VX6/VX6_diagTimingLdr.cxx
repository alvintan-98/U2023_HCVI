// Diagnostic Timing Loader Module
// rrvt 7/17/01


#include "diagTimingLdr.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "vx6DiagTestObjectBase.hxx"
#include <etic/EVe_WriteFloat.hxx>          // Required for the write_float call, otherwise
#include "rtls_stubs.h"                     // the wrong write float is called from
#include "tester_struct.h"                  // rtls_stubs.
#include <TestProg_Stage3.hxx>


// Global Data

DiagTimingLoader* DiagTimingLoader::singleton = 0;


#define TGMinUnit 6.25e-12
#define ErrEvent 0x1
#define FascperMinUnit 19.53125e-12
#define FascperOverHead  2.5e-9
#define SyncClockPeriodMsk 0x0FFFFFFF
#define SyncClockPeriodW 0x20000000

// Map from parser event codes defined in .../PatterLoadParse/DiagParse.yxx to register for 
// each Timing Generator (see Farm Board Spec or TGENX/Y spec).  The row index of the table 
// entry is the event code from the parser.

static reg_names tmRegister[][8] = {
                           {FATG1_DNOA,  FATG1_RNOA,  FATG2_DNOA,   FATG2_RNOA,  FATG3_DNOA,   FATG3_RNOA,  FATG4_DNOA,  FATG4_RNOA },     // NOP 
                           {FATG1_L,     FIRST_REG,   FATG2_L,      FIRST_REG,   FATG3_L,      FIRST_REG,   FATG4_L,     FIRST_REG  },     // LOW 
                           {FATG1_H,     FIRST_REG,   FATG2_H,      FIRST_REG,   FATG3_H,      FIRST_REG,   FATG4_H,     FIRST_REG  },     // HI
                           {FATG1_H,     FIRST_REG,   FATG2_H,      FIRST_REG,   FATG3_H,      FIRST_REG,   FATG4_H,     FIRST_REG  },     // HIGH
                           {FATG1_OFF,   FIRST_REG,   FATG2_OFF,    FIRST_REG,   FATG3_OFF,    FIRST_REG,   FATG4_OFF,   FIRST_REG  },     // OFF 
                           {FATG1_ON,    FIRST_REG,   FATG2_ON,     FIRST_REG,   FATG3_ON,     FIRST_REG,   FATG4_ON,    FIRST_REG  },     // ON  
                           {FATG1_ON_L,  FIRST_REG,   FATG2_ON_L,   FIRST_REG,   FATG3_ON_L,   FIRST_REG,   FATG4_ON_L,  FIRST_REG  },     // ONL 
                           {FATG1_ON_H,  FIRST_REG,   FATG2_ON_H,   FIRST_REG,   FATG3_ON_H,   FIRST_REG,   FATG4_ON_H,  FIRST_REG  },     // ONH 
                           {FIRST_REG,   FATG1_ES1F,  FIRST_REG,    FATG2_ES2F,  FIRST_REG,    FATG3_ES1F,  FIRST_REG,   FATG4_ES2F },     // ESF 
                           {FIRST_REG,   FATG1_ES1L,  FIRST_REG,    FATG2_ES2L,  FIRST_REG,    FATG3_ES1L,  FIRST_REG,   FATG4_ES2L },     // ESL 
                           {FIRST_REG,   FATG1_ES1H,  FIRST_REG,    FATG2_ES2H,  FIRST_REG,    FATG3_ES1H,  FIRST_REG,   FATG4_ES2H },     // ESH 
                           {FIRST_REG,   FATG1_OW_V,  FIRST_REG,    FIRST_REG,   FIRST_REG,    FATG3_OW_V,  FIRST_REG,   FIRST_REG  },     // OWV 
                           {FIRST_REG,   FATG1_OW_F,  FIRST_REG,    FIRST_REG,   FIRST_REG,    FATG3_OW_F,  FIRST_REG,   FIRST_REG  },     // OWF 
                           {FIRST_REG,   FATG1_OW_L,  FIRST_REG,    FIRST_REG,   FIRST_REG,    FATG3_OW_L,  FIRST_REG,   FIRST_REG  },     // OWL 
                           {FIRST_REG,   FATG1_OW_H,  FIRST_REG,    FIRST_REG,   FIRST_REG,    FATG3_OW_H,  FIRST_REG,   FIRST_REG  },     // OWH 
                           {FIRST_REG,   FIRST_REG,   FIRST_REG,    FATG2_CW_V,  FIRST_REG,    FIRST_REG,   FIRST_REG,   FATG4_CW_V },     // CWV  
                           {FIRST_REG,   FIRST_REG,   FIRST_REG,    FATG2_CW_F,  FIRST_REG,    FIRST_REG,   FIRST_REG,   FATG4_CW_F },     // CWF 
                           {FIRST_REG,   FIRST_REG,   FIRST_REG,    FATG2_CW_L,  FIRST_REG,    FIRST_REG,   FIRST_REG,   FATG4_CW_L },     // CWL 
                           {FIRST_REG,   FIRST_REG,   FIRST_REG,    FATG2_CW_H,  FIRST_REG,    FIRST_REG,   FIRST_REG,   FATG4_CW_H },     // CWH 
                           {FIRST_REG,   FIRST_REG,   FIRST_REG,    FATG2_CW,    FIRST_REG,    FIRST_REG,   FIRST_REG,   FATG4_CW   }      // CW  
                           };
static int32 tmEvent[][8] = {
                           {0x20,        0x20,        0x200000,     0x200000,     0x20,        0x20,        0x200000,    0x200000   },     // NOP 
                           {0x22,        ErrEvent,    0x220000,     ErrEvent,     0x22,        ErrEvent,    0x220000,    ErrEvent   },     // LOW 
                           {0x23,        ErrEvent,    0x230000,     ErrEvent,     0x23,        ErrEvent,    0x230000,    ErrEvent   },     // HI
                           {0x23,        ErrEvent,    0x230000,     ErrEvent,     0x23,        ErrEvent,    0x230000,    ErrEvent   },     // HIGH
                           {0x24,        ErrEvent,    0x240000,     ErrEvent,     0x24,        ErrEvent,    0x240000,    ErrEvent   },     // OFF 
                           {0x25,        ErrEvent,    0x250000,     ErrEvent,     0x25,        ErrEvent,    0x250000,    ErrEvent   },     // ON  
                           {0x26,        ErrEvent,    0x260000,     ErrEvent,     0x26,        ErrEvent,    0x260000,    ErrEvent   },     // ONL 
                           {0x27,        ErrEvent,    0x270000,     ErrEvent,     0x27,        ErrEvent,    0x270000,    ErrEvent   },     // ONH 
                           {ErrEvent,    0x31,        ErrEvent,     0x390000,     ErrEvent,    0x31,        ErrEvent,    0x390000   },     // ESF 
                           {ErrEvent,    0x32,        ErrEvent,     0x3a0000,     ErrEvent,    0x32,        ErrEvent,    0x3a0000   },     // ESL 
                           {ErrEvent,    0x33,        ErrEvent,     0x3b0000,     ErrEvent,    0x33,        ErrEvent,    0x3b0000   },     // ESH 
                           {ErrEvent,    0x34,        ErrEvent,     ErrEvent,     ErrEvent,    0x34,        ErrEvent,    ErrEvent   },     // OWV 
                           {ErrEvent,    0x35,        ErrEvent,     ErrEvent,     ErrEvent,    0x35,        ErrEvent,    ErrEvent   },     // OWF 
                           {ErrEvent,    0x36,        ErrEvent,     ErrEvent,     ErrEvent,    0x36,        ErrEvent,    ErrEvent   },     // OWL 
                           {ErrEvent,    0x37,        ErrEvent,     ErrEvent,     ErrEvent,    0x37,        ErrEvent,    ErrEvent   },     // OWH 
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CWV  
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CWF  
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CWL  
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CWH  
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   }      // CW  
                           };


// Local functions


static const double DCV_ERROR_TERM = 1e-15;
static const double DCV_ROUND_UP_FACTOR = 1e-09;

static double getBaseValue (double period);
static double getMostUsedPeriodFromList (double *period_list, int num_periods);
static double getBasePeriod (double *period_list, int num_periods);

static void   sendWarning(char* pinGroupName, const char* fileName);
static void   dspWrite(char* name, double v);

static void   Adddelay(int f);
static int evRound(float realnumber);

boolean DiagTimingLoader::load(const char* FileName, dcv_Clksel clksel, boolean NoMarkerCalibration, float period) {
evc_Pgid  pinGroup;
NewString filePath;
boolean   filePresent;
double Ratio = 0.0;
 
  if (!DiagLoaders::present())
    tr_error_handler(ERR_EVERROR, LOAD_PATTERN, ERR_TR, "!ERROR_1_STR", 0, 
                     __FILE__, __LINE__, 
                     "Internal fatal error: DiagLoaders is not present when "
                     "timing loader is being executed!"
                     );

  if (( period == 1.0 ) && (fileName == FileName)) return success;

  FileName = removeLeadingWhiteSpace(FileName);

  success = TRUE; fileName = FileName; filePresent = FileName && *FileName;
  
  if (filePresent) DiagTimingParser::kill();       parser = DiagTimingParser::create();

  if (filePresent && (!diagFindFile(fileName, filePath) || !parser->ParseFile(filePath)))
                    {success = FALSE; DiagTimingParser::kill(); parser = 0; return success;}

  setBasePeriod(clksel, period);

  for (parser->startLoop(); parser->nextBlock(); ) {
     
     while (parser->nextStatement()) {
        
        //calculate the ratio to scale timing  --mk
         if ( period != 1.0 ) Ratio = period / parser -> GetPeriod();
         else                 Ratio = period;
        
         if (!getPinGroupId(pinGroup)) continue;

         setTimingRegisters(pinGroup, NoMarkerCalibration, Ratio);
     }
  }

  DiagTimingParser::kill(); parser = 0; return success;
 
}

// Get Pin Group Id, checking for anomalies
// Returns true and the pin group identifier if successful, otherwise
// set success (in object) to false and returns false.

boolean DiagTimingLoader::getPinGroupId(evc_Pgid& pinGroup) {
char      pinGroupName[128];
int       pinGroupId;

  sprintf(pinGroupName, "%s", parser->GetDest());
  
  if (ev_ts->UserConfig.GetTestHead() == 1) strcat(pinGroupName, "H2");
  
  pinGroupId = ev_PG_PinName_To_Pin(pinGroupName);  
  
  if (IS_PGID(pinGroupId) || IS_PIN(pinGroupId)) 
               {pinGroup = pinGroupId; EVe_VerifyPinGroup((EV_Pgid) pinGroup); return TRUE;}

  sendWarning(pinGroupName, fileName); success = FALSE; return FALSE;
  }

  // This is to get base period from the timing file
void DiagTimingLoader::setBasePeriod(dcv_Clksel clksel, float Period) {
  int                  Err              = 0;           
  double               BasePeriod       = 0.0;
  double               MainPeriod       = 0.0;
  float                Ratio            = 0.0;
  float                PeriodHolder     = 0.0; 
  int                  noTimesets       = parser->GetNumElements();        
  double*              TesterPeriod     = new double [noTimesets];
  double               MinPer           = 3.2e-9;
  double               MaxPer           = 3.3554432e-3;
  int                  noPeriods        = 0;
  EVP_ExecutionMode    ExecMode         = EVP_ExecuteNormal;

  // Check for execution mode.  This should be provided by the timing file.  It is not available at the moment
  
  if (((tr_read_int(TPA_0, PMDG, ~0, &Err) >> 6)&0x1) == 1) ExecMode = EVP_ExecuteDVM;

  PeriodHolder = Period;
  
  //Get system period provided by the timing file.

  MainPeriod   = parser->GetBasePeriod(0);
   
  // If main period is not defined,  compute the most used period.

  if (MainPeriod <= 0.0) {

      for (parser->startLoop(); parser->nextBlock(); ){
          while ( parser->nextStatement()){ 

              if ( PeriodHolder != 1.0 ) Ratio = PeriodHolder / parser -> GetPeriod();
              else                       Ratio = PeriodHolder;

              TesterPeriod[noPeriods] = (double)(Ratio * parser -> GetPeriod());
              noPeriods++;
          }
      }

      BasePeriod = ev_VirtualBasePeriod(getBasePeriod(TesterPeriod, noPeriods),ExecMode);
  }
  else if ((MainPeriod < MinPer )  || (MainPeriod > MaxPer ))
  { 
      for (parser->startLoop(); parser->nextBlock(); ){
          while ( parser->nextStatement()){ 

              if ( PeriodHolder != 1.0 ) Ratio = PeriodHolder / parser -> GetPeriod();
              else                       Ratio = PeriodHolder;

              TesterPeriod[noPeriods] = (double)(Ratio * parser -> GetPeriod());
              noPeriods++;
          }
      }

      printf("    \n Period %10.3G is out of range ( %10.3G ns - %10.3G ns )\n", MainPeriod, MinPer, MaxPer);
      BasePeriod = ev_VirtualBasePeriod(getBasePeriod(TesterPeriod, noPeriods),ExecMode);
      printf("    Using the default Base Period %10.3G\n", BasePeriod);
  }
  else 
  {
      if ( PeriodHolder != 1.0 ) 
          Ratio = PeriodHolder / MainPeriod;
      else                       
          Ratio = PeriodHolder;
        
      BasePeriod = ev_VirtualBasePeriod((double)(Ratio * MainPeriod),ExecMode);
  }

  if (clksel == Clk1) 
      write_float(BASE_PER_2, (float) BasePeriod);
  else
      write_float(BASE_PER, (float) BasePeriod);
  delete [] TesterPeriod;
 }



// Set the Timing Registers:  TSPER, FASCPER (TSPERIOD), The four Timing Generator count 
// registers and the four Timing Generator Event Registers.

void DiagTimingLoader::setTimingRegisters(evc_Pgid pinGroup, boolean NoMarkerCalibration, float Ratio) {
int i, v;
  
    tr_write_int(  TSPERIOD_PTR, pinGroup,            parser->GetLTSA(),   0);
    tr_write_float(TSPERIOD,     ~0,          Ratio*parser->GetPeriod(),   0);  
    v = evRound(((float) parser->GetSyncClock() - FascperOverHead) / FascperMinUnit);
    tr_write_int(FASCPER, pinGroup, (v & SyncClockPeriodMsk) | SyncClockPeriodW, 0);
    tr_write_int(FATSPTR, pinGroup,  0x80 | parser->GetLTSA(),                   0);
 
    if (NoMarkerCalibration)
    {
        tr_write_int(TGD1,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(1))) / TGMinUnit), 0);
        tr_write_int(TGR1,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(2))) / TGMinUnit), 0);
        tr_write_int(TGD2,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(3))) / TGMinUnit), 0);
        tr_write_int(TGR2,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(4))) / TGMinUnit), 0);
        tr_write_int(TGD3,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(5))) / TGMinUnit), 0);
        tr_write_int(TGR3,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(6))) / TGMinUnit), 0);
        tr_write_int(TGD4,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(7))) / TGMinUnit), 0);
        tr_write_int(TGD4,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(8))) / TGMinUnit), 0);
        tr_write_int(TGD12EV, pinGroup, getEvent(1)| getEvent(2),                          0);
        tr_write_int(TGR12EV, pinGroup, getEvent(3)| getEvent(4),                          0);
        tr_write_int(TGD34EV, pinGroup, getEvent(5)| getEvent(6),                          0);
        tr_write_int(TGR34EV, pinGroup, getEvent(7)| getEvent(8),                          0);
    }
    else
    {
        for (i = 1; i <= 8; i++) 
        {         
            tr_write_float(getReg(i), pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
        }

    }
        
}


// Return the register to use to set the timeset value
// In the event that something when wrong, tell the user, fail the timing load and pickup
// an NOP register to return (keeps the write from failing).

reg_names DiagTimingLoader::getReg(int eventX) {
long      v = parser->GetEvent(eventX) - 1;
reg_names r;

  r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][eventX-1] : FIRST_REG;

  if (r == FIRST_REG) 
     {printf("Illegal event code %i\n", r); success = FALSE; r = tmRegister[0][eventX-1];}

  return r ;
  }

// Return the event to use to set the timeset event
// In the event that something when wrong, tell the user, fail the timing load and pickup
// an NOP event to return (keeps the write from failing).

int32 DiagTimingLoader::getEvent(int eventX) {
long      v = parser->GetEvent(eventX) - 1;
int32     r;

  r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][eventX-1] : ErrEvent;

  if (r == ErrEvent ) 
     {printf("Illegal event code %i\n", r); success = FALSE; r = tmEvent[0][eventX-1];}

  return r ;
  }

//  Struct to determine the users most used base period
struct basePeriodData
{     double BasePer;
      int Matches;
}; 

  // This is to get base period from timing file
  //  Calculate base period value
static double getBaseValue (double period)
{   //  Obtain the whole number portion of period.
   double BaseVal = MIN_BASE_PERIOD;
   if (period != TR_NO_FLOAT){
	if (period >= (NUM_BASE_TICKS * MIN_BASE_PERIOD)) { 
	    //period is greater than 3.2ns, change it to a value between 800ps & 1ns
	    BaseVal = period / floor (period * 1.25e9 + 1e-15);
	}
	else if ((period <= MAX_BASE_PERIOD) && (period >= MIN_BASE_PERIOD)) {
	    //period is between 800ps & 1ns
	    BaseVal = period;
	}
	else if (period >= (NUM_BASE_TICKS * MIN_BASE_PERIOD)/2) {
	    //period is greater than 1.6ns, change it to a value between 800ps & 1ns
	    double pp = period * 2;
	    BaseVal = pp / floor (pp * 1.25e9 + 1e-15);
	}

     }
 return BaseVal;
}  

 //  Calculate the most used base period - calulated from the user period list
 //  If all base periods are unique the first base period calculated from the list is used 
static double getMostUsedPeriodFromList (double *period_list, int num_periods)
{     
   basePeriodData *BasePeriodData = new basePeriodData[num_periods];
   int LpCntr = 0, LpCntr1 = 0;
   double ChosenBasePeriod = 1.0;
   
   //  Calculate the base period values from the user period list and initialize Matches count
  for (LpCntr = 0; LpCntr < num_periods; LpCntr++)
   {        BasePeriodData[LpCntr].BasePer = getBaseValue(period_list[LpCntr]);
      BasePeriodData[LpCntr].Matches = 0;
   }  
   
  //  Find matching base periods and count number of matches
  for (LpCntr = 0; LpCntr < num_periods; LpCntr++)
    for (LpCntr1 = 0; LpCntr1 < num_periods; LpCntr1++)
      if ((BasePeriodData[LpCntr].BasePer >= BasePeriodData[LpCntr1].BasePer - DCV_ERROR_TERM) && 
          (BasePeriodData[LpCntr].BasePer <= BasePeriodData[LpCntr1].BasePer + DCV_ERROR_TERM))
	    BasePeriodData[LpCntr].Matches++;

   int MaxMatchCount = 0; 
   //  Find the largest match count
   for (LpCntr = 0; LpCntr < num_periods; LpCntr++)  
       if (BasePeriodData[LpCntr].Matches > MaxMatchCount)
           MaxMatchCount = BasePeriodData[LpCntr].Matches;
       //  Indentify most used base period value
       for (LpCntr = 0; LpCntr < num_periods; LpCntr++)        
           if (BasePeriodData[LpCntr].Matches == MaxMatchCount)
               break;

 //  ChosenBasePeriod = BasePeriodData[LpCntr].BasePer;
   ChosenBasePeriod = period_list[LpCntr];   // Return the most used period to calculate for virtual base period.

   delete [] BasePeriodData;
   return ChosenBasePeriod;
}  

static double getBasePeriod (double *period_list, int num_periods)
{  //  return the users calculated most used base period
   return (double)(getMostUsedPeriodFromList(period_list, num_periods));
}  



// Node for undefined pin group list, see comment below

class UndefPinGrpNode {
UndefPinGrpNode* link;
char*            name;

public:

  UndefPinGrpNode(UndefPinGrpNode* Link, const char* Name);
 ~UndefPinGrpNode() {delete [] name;}

  friend class UndefPinGroups;
  };


// Class to hold undefined pin groups during flow run with the purpose of preventing more
// than one output during the run.

class UndefPinGroups {
UndefPinGrpNode* list;

public:

  void    clear();                      // clear list of all names

  UndefPinGroups() {list = 0;};         // Constructor
 ~UndefPinGroups() {clear();}           // Destructor

  boolean isIn(const char* name);       // returns true when name is in list, otherwise adds
  };                                    // name to list and returns false



static void sendWarning(char* pinGroupName, const char* fileName) {
static UndefPinGroups undefPinGroups;
char                  stg[512];

  if (undefPinGroups.isIn(pinGroupName)) return;

  sprintf(stg, "Pin Group: %s in %s is undefined", pinGroupName, fileName);

  tr_error_handler(ERR_ADVISORY, LOAD_PATTERN, ERR_TR, 
                                                "!ERROR_1_STR", 0, __FILE__, __LINE__, stg);
  }


// Create an undefined pin group node with a name.  Note: the null case is exactly like a
// normal case for all other functions.

UndefPinGrpNode::UndefPinGrpNode(UndefPinGrpNode* Link, const char* Name) {
  link = Link; 
  
  if (Name) {name = new char[strlen(Name) + 1]; strcpy(name, Name);}
  else      {name = new char[1];                name[0] = 0;}
  }


// clear list of all names

void UndefPinGroups::clear() {
UndefPinGrpNode* node;

  while (list) {node = list; list = list->link; delete node;}
  }


// returns true when name is in list, otherwise adds name to list and returns false

boolean UndefPinGroups::isIn(const char* name) {
UndefPinGrpNode* node = list;

  while (node) {
    if (strcmp(node->name, name) == 0) return TRUE;

    node = node->link;
    }

  list = new UndefPinGrpNode(list, name); return FALSE;
  }


static int junk;

static void Adddelay(int f) {junk = f;}


static void dspWrite(char* name, double v) {printf("w %12s, %11.5g\n", name, v);}

static int evRound(float realnumber) {

   int temp       = int(10 * (realnumber - int(realnumber)));
   int number_mod = (int)(realnumber - (realnumber - int(realnumber)));

   if ( temp >= 5) return number_mod + 1;
   else            return number_mod;
}

