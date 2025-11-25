// Diagnostic Timing Loader Module
// rrvt 7/17/01


#include "diagTimingLdr.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "TestProg_Stage3.hxx"
#include "support_lib/include/xs/XS_Utilities.h"


// Global Data

DiagTimingLoader* DiagTimingLoader::singleton = 0;


#define TGMinUnit 19.53e-12
#define ErrEvent 0x1
#define FascperMinUnit 19.53125e-12
#define FascperOverHead  5.0e-9
#define SyncClockPeriodMsk 0x0FFFFFFF
#define SyncClockPeriodW 0x10000000
#define MaxPeriodTimeSet 64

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
                           {FIRST_REG,   FATG1_ES1V,  FIRST_REG,    FATG2_ES2V,  FIRST_REG,    FATG3_ES1V,  FIRST_REG,   FATG4_ES2V },     // ESV
                           {FIRST_REG,   FIRST_REG,   FIRST_REG,    FATG2_CW,    FIRST_REG,    FIRST_REG,   FIRST_REG,   FATG4_CW   },     // CW
                           {FIRST_REG,   FIRST_REG,   FIRST_REG,    FATG2_IES2H, FIRST_REG,    FIRST_REG,   FIRST_REG,   FATG4_IES2H },    // IES
                           {FIRST_REG,   FIRST_REG,   FIRST_REG,    FATG2_IES2L, FIRST_REG,    FIRST_REG,   FIRST_REG,   FATG4_IES2L }     // IES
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
                           {ErrEvent,    0x31,        ErrEvent,     0x310000,     ErrEvent,    0x31,        ErrEvent,    0x310000   },     // ESF
                           {ErrEvent,    0x32,        ErrEvent,     0x320000,     ErrEvent,    0x32,        ErrEvent,    0x320000   },     // ESL
                           {ErrEvent,    0x33,        ErrEvent,     0x330000,     ErrEvent,    0x33,        ErrEvent,    0x330000   },     // ESH
                           {ErrEvent,    0x34,        ErrEvent,     ErrEvent,     ErrEvent,    0x34,        ErrEvent,    ErrEvent   },     // OWV
                           {ErrEvent,    0x35,        ErrEvent,     ErrEvent,     ErrEvent,    0x35,        ErrEvent,    ErrEvent   },     // OWF
                           {ErrEvent,    0x36,        ErrEvent,     ErrEvent,     ErrEvent,    0x36,        ErrEvent,    ErrEvent   },     // OWL
                           {ErrEvent,    0x37,        ErrEvent,     ErrEvent,     ErrEvent,    0x37,        ErrEvent,    ErrEvent   },     // OWH
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CWV
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CWF
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CWL
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CWH
                           {ErrEvent,    0x38,        ErrEvent,     0x380000,     ErrEvent,    0x38,        ErrEvent,    0x380000   },     // ESV
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3c0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3c0000   },     // CW
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3e0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3e0000   },     // IES
                           {ErrEvent,    ErrEvent,    ErrEvent,     0x3f0000,     ErrEvent,    ErrEvent,    ErrEvent,    0x3f0000   }      // IES
                           };


// Local functions

static const double DCV_ERROR_TERM = 1e-15;
static const double DCV_ROUND_UP_FACTOR = 1e-09;

static double getBaseValue (double period);
static double getMostUsedPeriodFromList (double *period_list, int num_periods);
static double getBasePeriod (double *period_list, int num_periods);

static void   sendWarning(char* pinGroupName, const char* fileName);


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

  setBasePeriod(clksel, period);  // No need to set base period right now. Use PAV instead.

  for (parser->startLoop(); parser->nextBlock(); ) {

     while (parser->nextStatement()) {

        //calculate the ratio to scale timing  --mk
         if ( period != 1.0 ) Ratio = period / parser -> GetPeriod();
         else                 Ratio = period;

         if (!getPinGroupId(pinGroup)) continue;
         XS_VerifyPinGroup(pinGroup);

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
  boolean              Period_change    = FALSE;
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
          Period_change = TRUE;
      }
      if(Period_change)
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
          Period_change = TRUE;
      }
      if(Period_change)
      {
         printf("    \n Period %10.3G is out of range ( %10.3G ns - %10.3G ns )\n", MainPeriod, MinPer, MaxPer);
         BasePeriod = ev_VirtualBasePeriod(getBasePeriod(TesterPeriod, noPeriods),ExecMode);
         printf("    Using the default Base Period %10.3G\n", BasePeriod);
      }
  }
  else
  {
      if ( PeriodHolder != 1.0 )
          Ratio = PeriodHolder / MainPeriod;
      else
          Ratio = PeriodHolder;

      BasePeriod = ev_VirtualBasePeriod((double)(Ratio * MainPeriod),ExecMode);
  }

  if (clksel == Clk1) BasePeriod = 10e-9;
//   if(Period_change){
//      write_float(BASE_PER_2, (float) BasePeriod);
//  else
//      write_float(BASE_PER, (float) BasePeriod);
//   }
  delete [] TesterPeriod;
 }



// Set the Timing Registers:  TSPER, FASCPER (TSPERIOD), The four Timing Generator count
// registers and the four Timing Generator Event Registers.

void DiagTimingLoader::setTimingRegisters(evc_Pgid pinGroup, boolean NoMarkerCalibration, float Ratio) {
   int i, v, ii;
   int msdLTSA;
   int32 reg_name;
   int32 msdmask = 0;
   int32 DnRn = 0;
   int32 DnRnMask = 0xc000000;
   int32 EventDrv12Mask = 0xef00ef;
   int32 EventDrv34Mask = 0xef00ef;
   int32 EventCmp12Mask = 0xef00ef;
   int32 EventCmp34Mask = 0xef00ef;
   int32 DnRnWrPtBit = 0x10000000;
   DiagPinInfo pinInfo(0, pinGroup);                  //set up valid pin group
   EV_Pgid FX2pinGroup  = pinInfo.GetValidPinsFX2();

   DnRn = (parser->GetDnRn() > -1 )? (((parser->GetDnRn()<<26)&DnRnMask) | DnRnWrPtBit) : (0x0 | DnRnWrPtBit);
   write_int(SETUP, FX2pinGroup, DnRn);  // need to setup for the CT PATGEN ?

   switch (parser->GetDnRn()){
      case 0:
         EventDrv12Mask = 0xef00ef;
         EventDrv34Mask = 0x0;
         EventCmp12Mask = 0xef00ef;
         EventCmp34Mask = 0x0;
         break;
      case 1:
         EventDrv12Mask = 0xef00ef;
         EventDrv34Mask = 0xef;
         EventCmp12Mask = 0xef0000;
         EventCmp34Mask = 0x0;
         break;
      case 2:
         EventDrv12Mask = 0xef00ef;
         EventDrv34Mask = 0xef00ef;
         EventCmp12Mask = 0x0;
         EventCmp34Mask = 0x0;
         break;
      case 3:
         EventDrv12Mask = 0xef00ef;
         EventDrv34Mask = 0xef0000;
         EventCmp12Mask = 0xef;
         EventCmp34Mask = 0x0;
         break;
      default:
         EventDrv12Mask = 0xef00ef;
         EventDrv34Mask = 0xef00ef;
         EventCmp12Mask = 0xef00ef;
         EventCmp34Mask = 0xef00ef;
         break;
   }

   if (parser-> GetMSDMode() != TRUE)
   {
       if(parser->GetLTSA() < MaxPeriodTimeSet)
       {
          tr_write_int(  TSPERIOD_PTR, pinGroup,    parser->GetLTSA(),           0);
          tr_write_float(TSPERIOD,     ~0,          Ratio*parser->GetPeriod(),   0);
          v = evRound(((float) parser->GetSyncClock() - FascperOverHead) / FascperMinUnit);
          tr_write_int(FASCPER, pinGroup, (v & SyncClockPeriodMsk) | SyncClockPeriodW, 0);
       }
       tr_write_int(FATSPTR, pinGroup,  0x80 | parser->GetLTSA(),                   0);

       if (NoMarkerCalibration)
       {
          if(parser->GetLoadMode() == 1){//DRV
             tr_write_int(TGD1,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(1))) / TGMinUnit), 0);
             tr_write_int(TGD2,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(2))) / TGMinUnit), 0);
             tr_write_int(TGD3,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(3))) / TGMinUnit), 0);
             tr_write_int(TGD4,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(4))) / TGMinUnit), 0);
             tr_write_int(TGD12EV, pinGroup, (getEvent(1) | getEvent(2)) & EventDrv12Mask,               0);
             tr_write_int(TGD34EV, pinGroup, (getEvent(3) | getEvent(4)) & EventDrv34Mask,               0);
          }
          else{
             tr_write_int(TGR1,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(1))) / TGMinUnit), 0);
             tr_write_int(TGR2,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(2))) / TGMinUnit), 0);
             tr_write_int(TGR3,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(3))) / TGMinUnit), 0);
             tr_write_int(TGR4,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(4))) / TGMinUnit), 0);
             tr_write_int(TGR12EV, pinGroup, (getEvent(1) | getEvent(2)) & EventCmp12Mask,               0);
             tr_write_int(TGR34EV, pinGroup, (getEvent(3) | getEvent(4)) & EventCmp34Mask,               0);
          }
       }
       else
       {
          for (i = 1; i <= 4; i++)
          {
             reg_name = getReg(i);
             switch (parser->GetDnRn()){
                case 0:
                {
                   switch (reg_name){
                      case FATG1_DNOA:
                      case FATG1_L:
                      case FATG1_H:
                      case FATG1_OFF:
                      case FATG1_ON:
                      case FATG1_ON_L:
                      case FATG1_ON_H:
                      case FATG1_OW_V:
                      case FATG1_OW_L:
                      case FATG1_OW_F:
                      case FATG1_OW_H:
                      case FATG1_ES1L:
                      case FATG1_ES1H:
                      case FATG1_ES1F:
                      case FATG1_ES1V:
                      case FATG2_DNOA:
                      case FATG2_L:
                      case FATG2_H:
                      case FATG2_OFF:
                      case FATG2_ON:
                      case FATG2_ON_L:
                      case FATG2_ON_H:
                      case FATG2_CW_L:
                      case FATG2_CW_F:
                      case FATG2_CW_H:
                      case FATG2_CW_V:
                      case FATG2_CW:
                      case FATG2_ES2L:
                      case FATG2_ES2H:
                      case FATG2_ES2F:
                      case FATG2_ES2V:
                      case FATG2_IES2L:
                      case FATG2_IES2H:
                         tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                         break;
                      default: break;
                   }
                }
                case 1:
                {
                   switch (reg_name){
                      case FATG1_DNOA:
                      case FATG1_L:
                      case FATG1_H:
                      case FATG1_OFF:
                      case FATG1_ON:
                      case FATG1_ON_L:
                      case FATG1_ON_H:
                      case FATG2_DNOA:
                      case FATG2_L:
                      case FATG2_H:
                      case FATG2_OFF:
                      case FATG2_ON:
                      case FATG2_ON_L:
                      case FATG2_ON_H:
                      case FATG2_CW_L:
                      case FATG2_CW_F:
                      case FATG2_CW_H:
                      case FATG2_CW_V:
                      case FATG2_CW:
                      case FATG2_ES2L:
                      case FATG2_ES2H:
                      case FATG2_ES2F:
                      case FATG2_ES2V:
                      case FATG2_IES2L:
                      case FATG2_IES2H:
                      case FATG3_DNOA:
                      case FATG3_L:
                      case FATG3_H:
                      case FATG3_OFF:
                      case FATG3_ON:
                      case FATG3_ON_L:
                      case FATG3_ON_H:
                         tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                         break;
                      default: break;
                   }
                }
                case 2:
                {
                   switch (reg_name){
                      case FATG1_DNOA:
                      case FATG1_L:
                      case FATG1_H:
                      case FATG1_OFF:
                      case FATG1_ON:
                      case FATG1_ON_L:
                      case FATG1_ON_H:
                      case FATG2_DNOA:
                      case FATG2_L:
                      case FATG2_H:
                      case FATG2_OFF:
                      case FATG2_ON:
                      case FATG2_ON_L:
                      case FATG2_ON_H:
                      case FATG3_DNOA:
                      case FATG3_L:
                      case FATG3_H:
                      case FATG3_OFF:
                      case FATG3_ON:
                      case FATG3_ON_L:
                      case FATG3_ON_H:
                      case FATG4_DNOA:
                      case FATG4_L:
                      case FATG4_H:
                      case FATG4_OFF:
                      case FATG4_ON:
                      case FATG4_ON_L:
                      case FATG4_ON_H:
                         tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                         break;
                      default: break;
                   }
                }
                case 3:
                {
                   switch (reg_name){
                      case FATG1_DNOA:
                      case FATG1_L:
                      case FATG1_H:
                      case FATG1_OFF:
                      case FATG1_ON:
                      case FATG1_ON_L:
                      case FATG1_ON_H:
                      case FATG1_OW_L:
                      case FATG1_OW_F:
                      case FATG1_OW_H:
                      case FATG1_OW_V:
                      case FATG1_ES1L:
                      case FATG1_ES1H:
                      case FATG1_ES1F:
                      case FATG1_ES1V:
                      case FATG2_DNOA:
                      case FATG2_L:
                      case FATG2_H:
                      case FATG2_OFF:
                      case FATG2_ON:
                      case FATG2_ON_L:
                      case FATG2_ON_H:
                      case FATG4_DNOA:
                      case FATG4_L:
                      case FATG4_H:
                      case FATG4_OFF:
                      case FATG4_ON:
                      case FATG4_ON_L:
                      case FATG4_ON_H:
                        tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                         break;
                      default: break;
                   }
                }
                default:
                   tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                   break;
             }
          }
       }
   }
   else
   {
//******************************************************************************************************
// defined EVr_MSFMM_ALWAYS_DRIVE_OFF       0x37c7f0f7
// defined EVr_MSFMM_FRIVER_OFF_AT_RECEIVE  0x37c7f8f7
// x = fire
// . = mask
// +---------------------------------------------------------------------------------------------------+
// |   VD[2:1] = 11         |     VD[2:1] = 10       |     VD[2:1] = 01       |        VD[2:1] = 00    |
// +---------------------------------------------------------------------------------------------------+
// |C4 C3 C2 C1 D4 D3 D2 D1 |C4 C3 C2 C1 D4 D3 D2 D1 |C4 C3 C2 C1 D4 D3 D2 D1 |C4 C3 C2 C1 D4 D3 D2 D1 |
// +---------------------------------------------------------------------------------------------------+
// |x  x  .  .  x  .  .  .  |.  .  x  x  x  .  .  .  |.  .  .  .  x  x  x  x  |.  .  .  .  x  .  .  .  |
// +---------------------------------------------------------------------------------------------------+
// |x  x  .  .  x  .  .  .  |.  .  x  x  x  .  .  .  |.  .  .  .  .  x  x  x  |.  .  .  .  x  .  .  .  |
// +---------------------------------------------------------------------------------------------------+
// The event ram for one global timeset";
//                          +-----------------------------------------------+
//                          |D1   |D2   |D3   |D4   |C1   |C2   |C3   |C4   |
//                          +-----------------------------------------------+
//   Even Waveset           |Don  |Dlow |Dlow |Doff |Clow |Clow |Cmid |Cmid |  --> Data low
//                          +-----------------------------------------------+
//   Odd Waveset            |Don  |Dhigh|Dhigh|Doff |Chigh|Chigh|Cval |Cval |  --> Data high
//                          +-----------------------------------------------+
// Low speed masking (software control)
//                          +------------------------+
// Alias    Pattern         |D1 D2 D3 D4 C1 C2 C3 C4 |
// -----    -------         +------------------------+
//   x        00 1          |.  .  .  x  .  .  .  .  |  --> don't care
//   -        00 0          |.  .  .  x  .  .  .  .  |  --> hold
//                          +------------------------+
//   0        01 0          |x  x  x  .  .  .  .  .  |
//   1        01 1          |x  x  x  .  .  .  .  .  |
//                          +------------------------+
//   L        10 0          |.  .  .  x  x  x  .  .  |
//   H        10 1          |.  .  .  x  x  x  .  .  |
//                          +------------------------+
//   M        11 0          |.  .  .  x  .  .  x  x  |
//   V        11 1          |.  .  .  x  .  .  x  x  |
//                          +------------------------+
//*******************************************************************************************************
// check for MSD mask here msdmask = (MSDMask > -1 )? MSDMask : 0x37c7f8f7;
      msdmask = (parser->GetMSDMask() > -1 )? parser->GetMSDMask() : 0x37c7f8f7;
      tr_write_int(MSFMM, pinGroup, msdmask, 0);  // need to setup for the CT PATGEN ?
      for ( ii = 0; ii < 2; ii++)
      {
         msdLTSA = (parser->GetLTSA())*2 + ii;
         if(parser->GetLTSA() < MaxPeriodTimeSet)
         {
            tr_write_int(  TSPERIOD_PTR, pinGroup,    parser->GetLTSA(),           0);
            tr_write_float(TSPERIOD,     ~0,          Ratio*parser->GetPeriod(),   0);
            v = evRound(((float) parser->GetSyncClock() - FascperOverHead) / FascperMinUnit);
            tr_write_int(FASCPER, pinGroup, (v & SyncClockPeriodMsk) | SyncClockPeriodW, 0);
         }
         tr_write_int(FATSPTR, pinGroup,  0x80 | msdLTSA,                   0);

         if (NoMarkerCalibration)
         {
            if(parser->GetLoadMode() == 1){//DRV
               tr_write_int(TGD1,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(1))) / TGMinUnit), 0);
               tr_write_int(TGD2,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(2))) / TGMinUnit), 0);
               tr_write_int(TGD3,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(3))) / TGMinUnit), 0);
               tr_write_int(TGD4,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(4))) / TGMinUnit), 0);
               tr_write_int(TGD12EV, pinGroup, (getMSDEvent(1,ii)| getMSDEvent(2,ii)) & EventDrv12Mask,    0);
               tr_write_int(TGD34EV, pinGroup, (getMSDEvent(3,ii)| getMSDEvent(4,ii)) & EventDrv34Mask,    0);
            }
            else{
               tr_write_int(TGR1,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(1))) / TGMinUnit), 0);
               tr_write_int(TGR2,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(2))) / TGMinUnit), 0);
               tr_write_int(TGR3,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(3))) / TGMinUnit), 0);
               tr_write_int(TGR4,    pinGroup, (int32)(((double) Ratio*(parser->GetTime(4))) / TGMinUnit), 0);
               tr_write_int(TGR12EV, pinGroup, (getMSDEvent(1,ii)| getMSDEvent(2,ii)) & EventCmp12Mask,    0);
               tr_write_int(TGR34EV, pinGroup, (getMSDEvent(3,ii)| getMSDEvent(4,ii)) & EventCmp34Mask,    0);
            }
         }
         else
         {
            for (i = 1; i <= 4; i++)
            {
               reg_name = getMSDReg(i,ii);
               switch (parser->GetDnRn()){
                  case 0:
                  {
                     switch (reg_name){
                        case FATG1_DNOA:
                        case FATG1_L:
                        case FATG1_H:
                        case FATG1_OFF:
                        case FATG1_ON:
                        case FATG1_ON_L:
                        case FATG1_ON_H:
                        case FATG1_OW_L:
                        case FATG1_OW_F:
                        case FATG1_OW_H:
                        case FATG1_OW_V:
                        case FATG1_ES1L:
                        case FATG1_ES1H:
                        case FATG1_ES1F:
                        case FATG1_ES1V:
                        case FATG2_DNOA:
                        case FATG2_L:
                        case FATG2_H:
                        case FATG2_OFF:
                        case FATG2_ON:
                        case FATG2_ON_L:
                        case FATG2_ON_H:
                        case FATG2_CW_L:
                        case FATG2_CW_F:
                        case FATG2_CW_H:
                        case FATG2_CW_V:
                        case FATG2_CW:
                        case FATG2_ES2L:
                        case FATG2_ES2H:
                        case FATG2_ES2F:
                        case FATG2_ES2V:
                        case FATG2_IES2L:
                        case FATG2_IES2H:
                           tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                           break;
                        default: break;
                     }
                  }
                  case 1:
                  {
                     switch (reg_name){
                        case FATG1_DNOA:
                        case FATG1_L:
                        case FATG1_H:
                        case FATG1_OFF:
                        case FATG1_ON:
                        case FATG1_ON_L:
                        case FATG1_ON_H:
                        case FATG2_DNOA:
                        case FATG2_L:
                        case FATG2_H:
                        case FATG2_OFF:
                        case FATG2_ON:
                        case FATG2_ON_L:
                        case FATG2_ON_H:
                        case FATG2_CW_L:
                        case FATG2_CW_F:
                        case FATG2_CW_H:
                        case FATG2_CW_V:
                        case FATG2_CW:
                        case FATG2_ES2L:
                        case FATG2_ES2H:
                        case FATG2_ES2F:
                        case FATG2_ES2V:
                        case FATG2_IES2L:
                        case FATG2_IES2H:
                        case FATG3_DNOA:
                        case FATG3_L:
                        case FATG3_H:
                        case FATG3_OFF:
                        case FATG3_ON:
                        case FATG3_ON_L:
                        case FATG3_ON_H:
                           tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                           break;
                        default: break;
                     }
                  }
                  case 2:
                  {
                     switch (reg_name){
                        case FATG1_DNOA:
                        case FATG1_L:
                        case FATG1_H:
                        case FATG1_OFF:
                        case FATG1_ON:
                        case FATG1_ON_L:
                        case FATG1_ON_H:
                        case FATG2_DNOA:
                        case FATG2_L:
                        case FATG2_H:
                        case FATG2_OFF:
                        case FATG2_ON:
                        case FATG2_ON_L:
                        case FATG2_ON_H:
                        case FATG3_DNOA:
                        case FATG3_L:
                        case FATG3_H:
                        case FATG3_OFF:
                        case FATG3_ON:
                        case FATG3_ON_L:
                        case FATG3_ON_H:
                        case FATG4_DNOA:
                        case FATG4_L:
                        case FATG4_H:
                        case FATG4_OFF:
                        case FATG4_ON:
                        case FATG4_ON_L:
                        case FATG4_ON_H:
                           tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                           break;
                        default: break;
                     }
                  }
                  case 3:
                  {
                     switch (reg_name){
                        case FATG1_DNOA:
                        case FATG1_L:
                        case FATG1_H:
                        case FATG1_OFF:
                        case FATG1_ON:
                        case FATG1_ON_L:
                        case FATG1_ON_H:
                        case FATG1_OW_L:
                        case FATG1_OW_F:
                        case FATG1_OW_H:
                        case FATG1_OW_V:
                        case FATG1_ES1L:
                        case FATG1_ES1H:
                        case FATG1_ES1F:
                        case FATG1_ES1V:
                        case FATG2_DNOA:
                        case FATG2_L:
                        case FATG2_H:
                        case FATG2_OFF:
                        case FATG2_ON:
                        case FATG2_ON_L:
                        case FATG2_ON_H:
                        case FATG4_DNOA:
                        case FATG4_L:
                        case FATG4_H:
                        case FATG4_OFF:
                        case FATG4_ON:
                        case FATG4_ON_L:
                        case FATG4_ON_H:
                           tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                           break;
                        default: break;
                     }
                  }
                  default:
                     tr_write_float(reg_name, pinGroup, (float) Ratio*(parser->GetTime(i)), 0);
                     break;
               }
            }
         }
      }
   }
}


// Return the register to use to set the timeset value
// In the event that something when wrong, tell the user, fail the timing load and pickup
// an NOP register to return (keeps the write from failing).

reg_names DiagTimingLoader::getReg(int eventX) {
signed int      v = parser->GetEvent(eventX) - 1;
reg_names r;

  if(parser->GetLoadMode() == 1)       r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][(eventX-1)*2] : FIRST_REG;
  else if(parser->GetLoadMode() == 2)  r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][(eventX*2)-1] : FIRST_REG;
  else{
     if(v < 8)  r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][(eventX-1)*2] : FIRST_REG;
     else       r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][(eventX*2)-1] : FIRST_REG;
  }

  if (r == FIRST_REG)
     {printf("Illegal event code %i\n", r); success = FALSE; r = tmRegister[0][eventX-1];}

  return r ;
  }

reg_names DiagTimingLoader::getMSDReg(int eventX, int waveset) {
   signed int      v = parser->GetEvent(eventX) - 1;
reg_names r;
signed int      msdEvent = v;

     switch (msdEvent){
     case 23:
        if ( !waveset ) {v = 1;}
        else {v = 2;}
     break;
     case 24:
        if ( !waveset ) {v = 2;}
        else {v = 1;}
     break;
     case 25:
        if ( !waveset ) {v = 6;}
        else {v = 7;}
     break;
     case 26:
        if ( !waveset ) {v = 7;}
        else {v = 6;}
     break;
     case 27:
        if ( !waveset ) {v = 9;}
        else {v = 10;}
     break;
     case 28:
        if ( !waveset ) {v = (eventX%2 == 0) ? 17 : 13;}
        else {v =  (eventX%2 == 0) ? 18 : 14;}
     break;
     default:
     break;
     }

  if(parser->GetLoadMode() == 1)       r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][(eventX-1)*2] : FIRST_REG;
  else if(parser->GetLoadMode() == 2)  r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][(eventX*2)-1] : FIRST_REG;
  else{
     if(v < 8)  r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][(eventX-1)*2] : FIRST_REG;
     else       r = 0 <= v && v < (sizeof(tmRegister)/sizeof(tmRegister[0])) ? tmRegister[v][(eventX*2)-1] : FIRST_REG;
  }

  if (r == FIRST_REG)
     {printf("Illegal event code %i\n", r); success = FALSE; r = tmRegister[0][eventX-1];}

  return r ;
  }

// Return the event to use to set the timeset event
// In the event that something when wrong, tell the user, fail the timing load and pickup
// an NOP event to return (keeps the write from failing).

int32 DiagTimingLoader::getEvent(int eventX) {
signed int      v = parser->GetEvent(eventX) - 1;
int32     r;
signed int      eventY = (eventX == 1) ? 1 : ((eventX == 2) ? 3 : ((eventX == 3) ? 5 : ((eventX == 4) ? 7 : eventX)));

  if(parser->GetLoadMode() == 1)  r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][eventY-1] : ErrEvent;
  else if(parser->GetLoadMode() == 2)  r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][eventY] : ErrEvent;
  else{
     if(v < 8)  r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][(eventY-1)*2] : ErrEvent;
     else       r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][(eventY*2)-1] : ErrEvent;
  }
  if (r == ErrEvent )
     {printf("Illegal event code %i\n", r); success = FALSE; r = tmEvent[0][eventY-1];}

  return r ;
  }

int32 DiagTimingLoader::getMSDEvent(int eventX, int waveset) {
signed int      v = parser->GetEvent(eventX) - 1;
int32     r;
signed int      msdEvent = v;
signed int      eventY = (eventX == 1) ? 1 : ((eventX == 2) ? 3 : ((eventX == 3) ? 5 : ((eventX == 4) ? 7 : eventX)));

     switch (msdEvent){
     case 23:
        if ( !waveset ) {v = 1;}
        else {v = 2;}
     break;
     case 24:
        if ( !waveset ) {v = 2;}
        else {v = 1;}
     break;
     case 25:
        if ( !waveset ) {v = 6;}
        else {v = 7;}
     break;
     case 26:
        if ( !waveset ) {v = 7;}
        else {v = 6;}
     break;
     case 27:
        if ( !waveset ) {v = 9;}
        else {v = 10;}
     break;
     case 28:
        if ( !waveset ) {v = (eventX%2 == 0) ? 17 : 13;}
        else {v = (eventX%2 == 0) ? 18 : 14;}
     break;
     default:
     break;
     }
  if(parser->GetLoadMode() == 1) r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][eventY-1] : ErrEvent;
  else if(parser->GetLoadMode() == 2)  r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][eventY] : ErrEvent;
  else{
     if(v < 8)  r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][(eventY-1)*2] : ErrEvent;
     else       r = 0 <= v && v < (sizeof(tmEvent)/sizeof(tmEvent[0])) ? tmEvent[v][(eventY*2)-1] : ErrEvent;
  }

  if (r == ErrEvent )
     {printf("Illegal event code %i\n", r); success = FALSE; r = tmEvent[0][eventY-1];}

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


static int evRound(float realnumber) {

   int temp       = int(10 * (realnumber - int(realnumber)));
   int number_mod = (int)(realnumber - (realnumber - int(realnumber)));

   if ( temp >= 5) return number_mod + 1;
   else            return number_mod;
}

