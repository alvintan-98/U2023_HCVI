#include <Unison.h>
#include "Libfunctions.h"
#include "cadence_wo_ArrayDefine.h"

using namespace std;

#define MAXPINSTESTED 4000
#define MAXCYCLESALLOWED 2000
#define MAXPERIODSALLOWED 5000
#define MAXT0ALLOWED 150
#define MAXTESTS 27

// note for diamond we can only capture 32 pins at a time
// which is the conveniently  the number of bits of an UnsignedM
static IntM1D FailLogPin(MAXPINSTESTED);
static IntM1D FailLogPer(MAXPERIODSALLOWED);
static IntM1D FailLogT0(MAXT0ALLOWED);
static IntM2D FailLogTnumPer (MAXTESTS, MAXPERIODSALLOWED);
static UnsignedM1D FailLogType (MAXPINSTESTED);
static StringS1D TESTNAME (MAXTESTS);
static UnsignedS2D ref_fails; // main array for expected results, gets reset by compile

TMResultM ClearTermStateF(PinML ALLPINS)
{
	DIGITAL.SetDriveState(ALLPINS,DIGITAL_DRV_STATE_OFF);
    return TM_PASS;
}


TMResultM prompt_cal()
{
	if (RunTime.ConnectedToTester()) {
    ERR.ReportError (ERR_GENERIC_OK_DIALOG, "install Ch2Ch TDR/Cal board", UTL_VOID, NO_SITES, UTL_VOID);
    return TM_FAIL;
  }
    return TM_PASS;
}


TMResultM prompt_loopback()
{
	if (RunTime.ConnectedToTester()) {
    ERR.ReportError (ERR_GENERIC_OK_DIALOG, "install Ch2Ch Loopback board", UTL_VOID, NO_SITES, UTL_VOID);
    return TM_FAIL;
    }
    return TM_PASS;
}

BoolS ConnectedToTester()
{
   BoolS IS_SIM;
   if (RunTime.ConnectedToTester())
      IS_SIM = false;
   else 
      IS_SIM = true;
	return IS_SIM;
}


TMResultM UC_capt_verify_FBFA2 (StringS mythrd, IntS s_tart, IntS stb2chk, IntS passcyc,
                      StringS formats, PinML mypins, FloatS STROBE,
                      IntS testnum, TMResultM pretest, IntS ArrayInd) {
//-------------------------local
   BoolM SHOW_SKIPS;
   UnsignedS st1;
   IntS PER_STEPS, BUCKET, NumT0Steps;
   FloatS PER, T0;
   FloatM T0_percentM; // difficulty with percents!
   StringS DriveSTR;
   IntS T0i;
   UnsignedS2D generic_array (MAXCYCLESALLOWED);
   UnsignedS pkd_size;
   UnsignedM numcapcyc;
   IntM1D failcyc (10);
   UnsignedM1D faildata (MAXPINSTESTED);
   BoolM testisgood;
   BoolS GOOD_PER;
   FloatS PMM;
   UnsignedS1D Chans2Ignore(8000);
   UnsignedSL failchans;
   UnsignedS i, w, pack;
   IntS vec;
   PinM mytpin;
   IntM pinchnumM;
   UnsignedS pinchnumS;
   FloatS NPS, PerStart, PerEnd, ReqPer;
   SiteIter site;
   Sites active_sites;
   SITE this_site;
   TMResultM RETVAL;

//-------------------------end_local
//-------------------------body
   CadLib_GetExpr ("PER_COUNTER", PER_STEPS, st1);
   CadLib_GetExpr ("BUCKET", BUCKET, st1);
   CadLib_GetExpr ("NumT0Steps", NumT0Steps, st1);
   CadLib_GetExpr ("T0_COUNTER", T0i, st1);
   CadLib_GetExpr ("T0_percent", T0_percentM, st1);
   CadLib_GetExpr ("wPer", PER, st1);
   CadLib_GetExpr ("NumPerSteps", NPS, st1);
   CadLib_GetExpr ("StartPeriod", PerStart, st1);
   CadLib_GetExpr ("EndPeriod", PerEnd, st1);
   CadLib_GetExpr("GOOD_PER", GOOD_PER, st1);
   CadLib_GetExpr ("wT0", T0, st1);
   Chans2Ignore = "Chans2Ignore";
   PMM = PerEnd;
   if ((PMM < PerStart)) PMM = PerStart;

   ReqPer = (float) (PER_STEPS) * (float) (PerEnd - PerStart) / (float) (NPS) + (float) PMM;
   CadLib_GetExpr ("SHOW_SKIPS", SHOW_SKIPS, st1);
   if (!GOOD_PER) {
        IO.Print (IO.Stdout, " SKIP @ per = %fns %s \n", ReqPer*1e9, formats);
        testisgood = false;
        RETVAL = TM_PARAM_FAIL;
        return(RETVAL);
     }             //---------------end_if

   TESTNAME[testnum] = formats;
	 generic_array = ref_fails;
   BoolS GetAnyCaptures = false;
   RETVAL = TM_PASS;
// determine if any of the functional executions passed. Do capture if any site passed.
   for (site=ActiveSites.Begin(); !site.End(); ++site) {
      if ((pretest[*site] == TM_PASS)) {
         GetAnyCaptures = true;
         break;
      }
   }
   testisgood = true;
   if (GetAnyCaptures) {
      testisgood = UC_ReadAndCompare (mythrd, s_tart, stb2chk, mypins, formats, testnum, generic_array, DriveSTR, STROBE,ArrayInd);
      for (site = ActiveSites.Begin(); !site.End(); ++site) {
         if (!testisgood[*site]) RETVAL[*site] = TM_FAIL;
      }   
      return(RETVAL);
   }
   else { // pattern failed all sites
      DigitalPackedFailsStruct mfdo = DIGITAL.CaptureAllCycles (mypins, mythrd, 1, DIGITAL_PACK_BY_CYCLE, s_tart, passcyc);

      UnsignedM mfdoCC  = mfdo.CycleCount;
      UnsignedM1D myfdo   = mfdo.Data;
      UnsignedM mfdoDWS = mfdo.DataWordSize;
      UnsignedM1D mfdoFC  = mfdo.FailCycles;
      int shift;
      failchans.Erase();
      int LNumPins = mypins.GetNumPins();
      for (site=ActiveSites.Begin(); !site.End(); ++site) {
         this_site = *site;
         if ((FailLogPer[this_site][(int)BUCKET] == -1)) FailLogPer[this_site][(int)BUCKET] = 0;
         if ((FailLogTnumPer[this_site][testnum][BUCKET] == -1)) FailLogTnumPer[this_site][testnum][BUCKET] = 0;
         if (mfdoCC ==0) passcyc = 0;
         for (vec = 0; vec < passcyc; ++vec) {
            for (i = 0; i < LNumPins; ++i) {
               shift = 31 - i;
               w = 1 << shift;
               if (myfdo[this_site][vec] & w) {
                  mytpin = mypins[ (int) (i)];
                  pinchnumM = mytpin.GetResourceInstance ();
                  pinchnumS = pinchnumM[this_site];
                  IntS indFind; 
                  BoolS found = false;
                  for (indFind = 0; indFind<Chans2Ignore.GetSize(); ++indFind) if (pinchnumS == Chans2Ignore[indFind]) {found =true; break;}
                  if (!found) {
                     FailLogPin [this_site][pinchnumS]++;
                     FailLogType[this_site][pinchnumS] |= 4;
                     FailLogT0  [this_site][T0i]++;
                     FailLogPer [this_site][BUCKET]++;
                     FailLogTnumPer[this_site][testnum][BUCKET]++;
                     if (failchans.Find(pinchnumS) == -1) failchans += pinchnumS;
                     testisgood[this_site] = false;
                     RETVAL[this_site] = TM_FAIL;
                  }
               } // --- end if myfdo
            }   //---------------end_for LNumPins
         }   //---------------end_for vec
      } //-- end_for site         

      FailLogPer[this_site][(int)BUCKET] |= 4; // force the period to log as fail for the site.
      FailLogTnumPer[this_site][testnum][BUCKET]++;

      IO.Print (IO.Stdout, " ** Fail %2d P%05d T%03d PER = %7.3fns T0 = %6.2f%s STROBE = %7.3fns ",
         testnum, PER_STEPS, T0i, PER / 1ns, T0_percentM[this_site]*100.0,(StringS)"%", STROBE / 1ns);// SPR:percent is not printing so use $ for now.
      IO.Print (IO.Stdout, "           FUNCFAIL    %20s %15s\n", mythrd, formats);
      IO.Print (IO.Stdout, "FailChans = %4u\n", failchans);
   } //---------------end_if No Good Captures
   return (RETVAL);
}  //---------------end_body


BoolM UC_ReadAndCompare (StringS mythrd, IntS s_tart, IntS stb2chk, PinML mypins,
                   StringS formats, IntS testnum, UnsignedM2D generic_array,
                   StringS DriveSTR, FloatS STROBE, int ArrayInd) {
//----local
   FloatS PER;
   FloatM T0_percentM; // difficulty with percents!
   BoolS filter_fails, log_only_fails;
   BoolS ShowAllFPins;
   IntS cycle, pincard, fail_thresh;
   SiteIter site;
   IntS T0i;
   UnsignedS xorbits, failingbitsthatpass, passingbitsthatfail, testfield;
   UnsignedS w, wz1, wz2, wz;
   IntS i;
   BoolM testisgood;
   UnsignedM numcyccapt;
   UnsignedSL failchans;
   PinM mytpin;
   PinML cardpins;
   UnsignedS1D Chans2Ignore(8000); //1024
   SITE this_site;
   Sites active_sites;
   UnsignedS st1;
   IntS PER_STEPS, BUCKET, NumT0Steps;
   IntM pinchnumM;
   UnsignedS pinchnumS;
   IntS T0Steps, PerSteps;
   BoolS ONE_FAIL_FAIL;
//----end_local
//----body
   active_sites = ActiveSites;
   CadLib_GetExpr ("FAIL_THRESHOLD", fail_thresh, st1);
   CadLib_GetExpr ("FILTER_FAILS", filter_fails, st1);
   CadLib_GetExpr ("LOG_ONLY_FAILS", log_only_fails, st1);
   CadLib_GetExpr ("ShowAllFailPins", ShowAllFPins, st1);
   CadLib_GetExpr ("wPer", PER, st1);
   CadLib_GetExpr ("PER_COUNTER", PER_STEPS, st1);
   CadLib_GetExpr ("BUCKET", BUCKET, st1);
   CadLib_GetExpr ("T0_COUNTER", T0i, st1);
   CadLib_GetExpr ("T0_percent", T0_percentM, st1);
   CadLib_GetExpr ("NumT0Steps", T0Steps, st1);
   CadLib_GetExpr ("NumPerSteps", PerSteps, st1);
  
   Chans2Ignore = "Chans2Ignore";

   DigitalPackedFailsStruct mfdo = DIGITAL.CaptureAllCycles (mypins, mythrd, 1, DIGITAL_PACK_BY_CYCLE, s_tart, stb2chk);

   UnsignedM mfdoCC  = mfdo.CycleCount;
   UnsignedM1D myfdo   = mfdo.Data;
   UnsignedM mfdoDWS = mfdo.DataWordSize;
   UnsignedM1D mfdoFC  = mfdo.FailCycles;
   if (ref_fails.GetSize() < 2 ) {
      // compiles can clear the static arrays, so reload if empty.
      UC_assign_array1();
   }
   generic_array = ref_fails;
   site = ActiveSites.Begin(); // only get first sites value since all sites should be the same.
   IntS mfdoCCI = mfdoCC[*site];
   SiteIter site_iter;
   if (!RunTime.ConnectedToTester()) {
      myfdo.Resize(stb2chk);
      for (i = 0; i< stb2chk;++i) {
         for (site_iter=ActiveSites.Begin(); !site_iter.End();++site_iter) {
            myfdo[*site_iter][i] = 0;
         }
      }
   }
   else if (stb2chk > mfdoCCI) {
      ERR.ReportError (ERR_GENERIC_CRITICAL , "NOT ENOUGH DATA for CaptureAllCycles in UC_ReadAndCompare()" , i, NO_SITES, mypins);
   }
 BoolS DUMP_DATA=false; // defined this way so debugger can change!
   if (DUMP_DATA) {
      for (int i=0; i<stb2chk; i++) {
         std::cout << "myfdo[" << dec << i << "] = ";
         for(SiteIter site_iter=ActiveSites.Begin(); !site_iter.End();++site_iter) {
             std::cout << hex << myfdo[*site_iter][i] << ";\t";
         }
         std::cout << endl;
      }
   }
   ONE_FAIL_FAIL = false;
   testisgood = true;
   int shift;
   int LNumPins = mypins.GetNumPins();
   UnsignedS wd_extract;
   BoolS NO_FAILS = true;
   failchans.Erase();
   IntS RUNAT, MAXRUN;
   FloatS PCOMPLETE;
   MAXRUN = T0Steps * PerSteps;
   RUNAT = PER_STEPS + T0i * PerSteps;
   PCOMPLETE = (double)RUNAT / (double)MAXRUN * 100.0;
   for (site = ActiveSites.Begin (); !site.End (); ++site) {
      this_site = *site;
      if ((FailLogPer[this_site][(int)BUCKET] == -1)) FailLogPer[this_site][(int)BUCKET] = 0;
      if ((FailLogTnumPer[this_site][testnum][BUCKET] == -1)) FailLogTnumPer[this_site][testnum][BUCKET] = 0;
      for (cycle = 0; cycle < stb2chk; ++cycle) {
         pincard = (cycle) - (cycle);
         // note: DMDx capture can only capture 32 pins, so each element exactly one cycle!
         testfield = generic_array[this_site][ArrayInd][cycle];
         wd_extract = myfdo[this_site][cycle];
         if ((wd_extract != testfield)) {
            NO_FAILS = false;
            xorbits = myfdo[this_site][cycle] ^ testfield;
            failingbitsthatpass = xorbits & testfield;// bits passing that shouldn't
            passingbitsthatfail = xorbits & ~testfield; // bits failing that shouldn't
            cardpins.Erase ();
            for (i = 0; i < LNumPins; ++i) {
               shift = 31 - i;
               w = 1 << shift;
               if (((w & xorbits) == w)) {
                  wz1 = (failingbitsthatpass & w) >> shift;
                  wz2 = (passingbitsthatfail & w) >> shift;
                  wz = wz1 | (wz2 << 1);
                  mytpin = mypins[ (int) (i)];
                  pinchnumM = mytpin.GetResourceInstance ();
                  pinchnumS = pinchnumM[this_site];
                 UnsignedS indFind; 
                  BoolS found = false;
                  for (indFind = 0; indFind<Chans2Ignore.GetSize(); ++indFind) if (pinchnumS == Chans2Ignore[indFind]) {found =true; break;}
                  if (!found) {
                     FailLogPin[this_site][pinchnumS]++;
                     FailLogType[this_site][pinchnumS] |= wz;
                     FailLogT0[this_site][T0i]++;
                     FailLogPer[this_site][BUCKET]++;
                     FailLogTnumPer[this_site][testnum][BUCKET]++;
                     cardpins += (mytpin);
                     if (failchans.Find(pinchnumS)== -1) failchans += (UnsignedS)pinchnumS;
                     testisgood[this_site] = false;
                  } //---------------end_if
               }      //---------------end_if
            }   //---------------end_for
            if ((cardpins.GetNumPins () > 0)) {
               if (!ONE_FAIL_FAIL) {
                  IO.Print (IO.Stdout, " ** fail %5.1f%s %2d P%05d T%03d PER = %7.3fns T0 = %6.2f%s STROBE = %7.3fns ",
                      PCOMPLETE,(StringS)"%", testnum, PER_STEPS, T0i, PER / 1ns, T0_percentM[this_site]*100.0, (StringS)"%", STROBE / 1ns);// SPR:percent is not printing so use $ for now.
                  IO.Print (IO.Stdout, "cyc = %4d FailType=%2d %20s %15s firstfailch=%d\n",
                      cycle, IntS(FailLogType[this_site][pinchnumS]), mythrd, formats,pinchnumS);
                  ONE_FAIL_FAIL = true;
               } //---------------end_if cardpins
            }  //---------------end_if ONE FAIL
         }   //---------------end_for cycle
       }   //---------------end_for ActiveSites
   } // end for site
   if (NO_FAILS) {
      site = ActiveSites.Begin ();
      IO.Print (IO.Stdout, "    PASS %5.1f%s %2d P%05d T%03d PER = %7.3fns T0 = %6.2f%s STROBE = %7.3fns ",
         PCOMPLETE, (StringS)"%", testnum, PER_STEPS, T0i, PER / 1ns, T0_percentM[*site] * 100.0, (StringS)"%", STROBE / 1ns);
      IO.Print (IO.Stdout, "                       %20s %15s\n",
         mythrd, formats);
   }
   else if (ShowAllFPins) IO.Print(IO.Stdout,"FailChans = %u\n", failchans);
   return (testisgood);
}                  //---------------end_body

void clear_FailLogPin () {
   FailLogPin = 0;
   FailLogType = 0;
   FailLogPer = 0;
   FailLogTnumPer = 0;
   FailLogT0 = 0;
   }

void UC_print_FailLogPin (PinML mypins, TMResultM& FailSite) {
//-------------------------local
   IntS PIN, PER, T0, i, testnum;
   FloatS PERF;
   IntS PER_STEPS, BUCKET, MAX_BUCKET, BUCKET_DIV, NumT0Steps;
   IntS PPV, PTCC, sc;
   IntS MAXCNT = 0;
   StringS CP;
   StringS ASCII = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz*#$%^&()";
   IntS1D FC (9 + 26 + 26 + 2);
   IntS MAXFC = 9 + 26 + 26 + 2;
   IntS maxFC, found, steps;
   PinM spinM;
   StringS NUM;
   StringS mydate;
   FloatS START_PER, END_PER, ACT_PER, StartT0, EndT0, dPER;
   UnsignedS st1;
   IntS pinnumS;
   IntM pinnumM;
   UnsignedSL ORDER;            //1024
   UnsignedS v1;
   IntS1D SLOT(60);
   IntM wslotM, subchM;
   IntS wslotS1, subchS, wslotS2;
   IntS fail_thresh, sumCF;
   UnsignedS1D TYPE (1024);
   FloatS v;
   IntS cnt;
   BoolS filter_fails, log_only_fails;
   SiteIter site;
   UnsignedS1D Chans2Ignore(8000);
   FloatM1D T0_ARRAY (MAXT0ALLOWED);
//-------------------------end_local
//-------------------------body
   st1 = 0;
   CadLib_GetExpr ("NumPerSteps", PER_STEPS, st1);
   CadLib_GetExpr ("BUCKET", BUCKET, st1);
   CadLib_GetExpr ("ACT_BUCKETS", MAX_BUCKET, st1);
   CadLib_GetExpr ("BUCKET_DIV", BUCKET_DIV, st1);
   CadLib_GetExpr ("FILTER_FAILS", filter_fails, st1);
   CadLib_GetExpr ("LOG_ONLY_FAILS", log_only_fails, st1);
   CadLib_GetExpr ("FAIL_THRESHOLD", fail_thresh, st1);
   CadLib_GetExpr ("NumT0Steps", NumT0Steps, st1);
   CadLib_GetExpr ("StartT0", StartT0, st1);
   CadLib_GetExpr ("EndT0", EndT0, st1);
   CadLib_GetExpr ("StartPeriod", START_PER, st1);
   CadLib_GetExpr ("EndPeriod", END_PER, st1);
   dPER = END_PER - START_PER;
   CadLib_GetExpr ("T0_ARRAY", T0_ARRAY, st1);
   if (st1 != 0) {
      IO.Print (IO.Stdout, "*** ERROR extracting values with CadLib_GetExpr ***\n");
   }        //---------------end_if

   IO.Print (IO.Stdout, "\n == == == == == == == == == == == == == == == == = \n");
   IO.Print (IO.Stdout, " n=NotInConfig or NotTested, F=PatFail, .=Pass, 2=ExpectedPASSgotFAIL, 1=ExpectedFAILgotPASS 3=GotBoth...\n");
   IO.Print (IO.Stdout, "                  DPIN          = Total_fails \n");
   IO.Print (IO.Stdout, "                  FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF\n");
   IO.Print (IO.Stdout, "                  AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAABBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBBB\n");
   IO.Print (IO.Stdout, "                            11111111112222222222333333333344444444          11111111112222222222333333333344444444\n");
   IO.Print (IO.Stdout, " site SLOT  SLOT  012345678901234567890123456789012345678901234567012345678901234567890123456789012345678901234567\n");
   IO.Print (IO.Stdout, "----- ----- ----- ------------------------------------------------------------------------------------------------\n");
   IntS MinCh,MaxCh;
   IntS sumtotal = 0;
   FailSite = TM_PASS;
   for (site = ActiveSites.Begin (); !site.End(); ++site) {
      sumCF = 0;
      StringS zstate = "";
      wslotS1 = -1;
      wslotS2 = -1;
      MinCh = 9999;
      MaxCh = 0;

      for (PIN = 0; PIN < mypins.GetNumPins(); ++PIN) {
         spinM = mypins[PIN];
         wslotM = spinM.GetSlotNumber();
         subchM = spinM.GetResourceInstance();
         if (wslotM[*site] != -1      && wslotS1 == -1) wslotS1 = wslotM[*site];
         else if (wslotM[*site] != -1 && wslotS1 != wslotM[*site]) wslotS2 = wslotM[*site];
			  if (wslotS2 == -1) wslotS2 = wslotS1;
         subchS = subchM[*site];
         if (subchS > MaxCh) MaxCh = subchS;
         if (subchS < MinCh) MinCh = subchS;
         if (subchS == -1) zstate += "n";
         else if (FailLogType[*site][subchS] == -1) zstate += "n";
         else if (FailLogType[*site][subchS] == 0) zstate += ".";
         else if ((FailLogType[*site][subchS]&0x04) == 4) {zstate += "F";sumCF += FailLogPin[*site][subchS];}
         else if (FailLogType[*site][subchS] == 1) {zstate += "1";sumCF += FailLogPin[*site][subchS];}
         else if (FailLogType[*site][subchS] == 2) {zstate += "2";sumCF += FailLogPin[*site][subchS];}
         else if (FailLogType[*site][subchS] == 3) {zstate += "3";sumCF += FailLogPin[*site][subchS];}
         else zstate += "?";
      }
     sumtotal += sumCF;
     IO.Print (IO.Stdout, " %3d %5d %5d  %96s fails(%7d) Chans=>%4d - %4d\n", IntS(site.GetValue()), wslotS1, wslotS2, zstate, sumCF, MinCh, MaxCh);
   } //---------------end_for
   IO.Print(IO.Stdout, " Total Fails = %9d\n\n", sumtotal);
   
   IO.Print (IO.Stdout, "\n == == == == == == \n");
   IO.Print (IO.Stdout, " T0(%)  NumFails \n");
   IO.Print (IO.Stdout, "------ -----------\n");
   steps = NumT0Steps;
   if ((steps < 1)) steps = 1;
   for (T0 = 0; T0 < NumT0Steps; ++T0) {
      cnt = 0;
      for (site = ActiveSites.Begin (); !site.End(); ++site) {
         v = T0_ARRAY[*site][T0] * 100.0;
         cnt += FailLogT0[*site][T0];
      }
      IO.Print (IO.Stdout, " %6.2f%s (of Per) %7d \n", v, (StringS)"%", cnt);
   } //---------------end_for
   IO.Print (IO.Stdout, "\n == == == == == == == == == == == == == == == == = \n");
   if ((MAX_BUCKET > PER_STEPS)) MAX_BUCKET = PER_STEPS;
   else MAX_BUCKET = (int) (PER_STEPS / BUCKET_DIV);
   IO.Print (IO.Stdout, " MAX_BUCKET = %d \n", MAX_BUCKET);
   IO.Print (IO.Stdout, " PER_STEPS = %d \n", PER_STEPS);
   IO.Print (IO.Stdout, " PER_STEPS / BUCKET = %d \n", BUCKET_DIV);
   IO.Print (IO.Stdout, " PERIOD RESOLUTION = %fps\n", MATH.Abs(dPER)/PER_STEPS*1.0e12);
   IO.Print (IO.Stdout, " Period \n");
   IO.Print (IO.Stdout, "------------------------------------------------------------\n");
   StringS digits;
   FloatS slowest_per = 0.0;
   IntS dot_pos, dot_max = 0;
   StringS PER_STR;
   for(PER = 0; PER < MAX_BUCKET; ++PER) {
      PERF = 1.00 * PER;
      ACT_PER = (dPER * PERF / MAX_BUCKET + START_PER)/1.0ns;
      if (ACT_PER > slowest_per) slowest_per = ACT_PER;
   }
   PER_STR = CONV.FloatToString(slowest_per);
   dot_max = PER_STR.Find(".");
   if (dot_max < 0) {PER_STR += "."; dot_max = PER_STR.Find(".");}
   for (i = 0; i < 8; ++i) {
      digits = "";
      for (PER = 0; PER < MAX_BUCKET; ++PER) {
         PERF = 1.00 * PER;
         ACT_PER = (dPER * PERF / MAX_BUCKET + START_PER) / 1.0ns;
         PER_STR = CONV.FloatToString(ACT_PER);
         while(1) {
            dot_pos = PER_STR.Find(".");
            if (dot_pos < 0) { PER_STR += "."; dot_pos = PER_STR.Find("."); }
            else if (dot_pos < dot_max) PER_STR.Insert(0, " ");
            else break;
         }
         if (PER_STR.Length() > i) digits += PER_STR.Substring(i,1);
         else digits += "0";
      }
      IO.Print(IO.Stdout, "%s\n",digits);
   }
   StringS NSN="",NSS="";
   for(PER = 0; PER < MAX_BUCKET; ++PER) {
      NSN += "n";
      NSS += "s";
   }
   IO.Print (IO.Stdout, "%s\n%s\n", NSN, NSS);

   StringS PERSTR;
   IntS MYSITE;
   for (site = ActiveSites.Begin (); !site.End(); ++site) {
      PERSTR = "";
      for (PER = 0; PER < MAX_BUCKET; ++PER) {
         if (     FailLogPer[*site][PER] > 0) {PERSTR += "X";FailSite[*site]=TM_FAIL;}
         else if (FailLogPer[*site][PER] == -1) PERSTR += "n";
         else PERSTR += ".";
      }
      MYSITE = *site;
      IO.Print(IO.Stdout, "%s cummulative[%d]\n", PERSTR, MYSITE);
   }

   IntS TestNum;
   BoolS ShowOnlyFails;
   for (site = ActiveSites.Begin (); !site.End(); ++site) {
      ShowOnlyFails = false;
//      IO.Print(IO.Stdout,"HELLO\n");
      for (TestNum = 0; TestNum < MAXTESTS; ++TestNum) {
      if (TESTNAME[TestNum].Length() < 2) continue;
         PERSTR = "";
         for (PER = 0; PER < MAX_BUCKET; ++PER) {
            if (     FailLogTnumPer[*site][TestNum][PER] > 0) {PERSTR += "X";ShowOnlyFails=true;FailSite[*site]=TM_FAIL;}
            else if (FailLogTnumPer[*site][TestNum][PER] == -1) {PERSTR += "n";}
            else PERSTR += ".";
         }
         MYSITE = *site;
         if (ShowOnlyFails) IO.Print(IO.Stdout, "%s tnum = %d %s[%d]\n", PERSTR,TestNum,TESTNAME[TestNum], MYSITE);
      }
   } //---------------end_for
   IO.Print(IO.Stdout,"\n\n");
   
   for(PER = 0; PER < MAX_BUCKET; ++PER) {
      PERF = 1.00 * PER;
      ACT_PER = (dPER * PERF / MAX_BUCKET + START_PER)/1.0ns;
      if (ACT_PER > slowest_per) slowest_per = ACT_PER;
   }
   PER_STR = CONV.FloatToString(slowest_per);
   dot_max = PER_STR.Find(".");
   if (dot_max < 0) {PER_STR += "."; dot_max = PER_STR.Find(".");}
   for (i = 0; i < 8; ++i) {
      digits = "";
      for (PER = 0; PER < MAX_BUCKET; ++PER) {
         PERF = 1.00 * PER;
         ACT_PER = (dPER * PERF / MAX_BUCKET + START_PER) / 1.0ns;
         PER_STR = CONV.FloatToString(ACT_PER);
         while(1) {
            dot_pos = PER_STR.Find(".");
            if (dot_pos < 0) { PER_STR += "."; dot_pos = PER_STR.Find("."); }
            else if (dot_pos < dot_max) PER_STR.Insert(0, " ");
            else break;
         }
         if (PER_STR.Length() > i) digits += PER_STR.Substring(i,1);
         else digits += "0";
      }
      IO.Print(IO.Stdout, "%s\n",digits);
   }
   NSN="";
   NSS="";
   for(PER = 0; PER < MAX_BUCKET; ++PER) {
      NSN += "n";
      NSS += "s";
   }
   IO.Print (IO.Stdout, "%s\n%s\n", NSN, NSS);

   PERSTR = "";
   for (PER = 0; PER < MAX_BUCKET; ++PER) {
      cnt = 0;
      for (site = ActiveSites.Begin (); !site.End(); ++site) {
         if (FailLogPer[*site][PER] > 0) ++cnt;
      }
      if ((cnt > 0)) PERSTR += "X";
      else PERSTR += ".";
   }
   IO.Print(IO.Stdout, "%s cummulative\n", PERSTR);


   for (TestNum = 0; TestNum < MAXTESTS; ++TestNum) { // currently there is no TestNum[0]
      PERSTR = "";
      ShowOnlyFails = false;
      for (PER = 0; PER < MAX_BUCKET; ++PER) {
         cnt = 0;
         for (site = ActiveSites.Begin (); !site.End(); ++site) {
            if (FailLogTnumPer[*site][TestNum][PER] > 0) ++cnt;
         }
         if ((cnt > 0)) {PERSTR += "X";ShowOnlyFails = true;}
         else PERSTR += ".";
      }
      if (ShowOnlyFails) IO.Print(IO.Stdout, "%s tnum = %d %s\n", PERSTR,TestNum,TESTNAME[TestNum]);
   } //---------------end_for
   
   IO.Print(IO.Stdout,"\nSites run:");
   for (site = ActiveSites.Begin (); !site.End(); ++site) {
      IO.Print(IO.Stdout,"%d,",(IntS)*site);
   }
   IO.Print(IO.Stdout,"\n");   
   
   IO.Print(IO.Stdout,"\nCNTRL_SPEC settings:\n");
   IO.Print(IO.Stdout," NumT0Steps= %d\n", NumT0Steps);
//   IO.Print(IO.Stdout," StartT0=%f\n", StartT0);
//   IO.Print(IO.Stdout," EndT0=%f\n", EndT0);
   IO.Print(IO.Stdout," NumPerSteps = %d\n", PER_STEPS);
   IO.Print(IO.Stdout," StartPeriod=%fns\n", START_PER*1e9);
   IO.Print(IO.Stdout," EndPeriod=%fns\n\n", END_PER*1e9);

   
   Chans2Ignore = "Chans2Ignore";
   int zcnt;
   if ((Chans2Ignore.GetSize() > 0)) {
      if (Chans2Ignore[0]<99999) {
         std::cout << "** Channels ignored ** :" << std::endl;
         zcnt = 0;
         for (i = 0; i < Chans2Ignore.GetSize();++i) {
            if (Chans2Ignore[i] <99999) std::cout << Chans2Ignore[i] << ",";
            zcnt++;
            if (zcnt >= 16) {
               zcnt = 0;
               std::cout << std::endl;
            }
         }
      }
      std::cout << endl;
   }
   UnsignedS Month, Day, Year, Hour, Minute, Second;
   FloatS Elapsed, EMin, EHr;
   TIME.GetDate (Month, Day, Year);
   TIME.GetTime (Hour, Minute, Second);
   Elapsed = TIME.GetTimer();
   EHr = MATH.Truncate(Elapsed/60.0/60.0);
   Elapsed -=  EHr*60.0*60.0;
   EMin = MATH.Truncate( Elapsed/60.0);
   Elapsed -= EMin*60;
   IO.Print (IO.Stdout, " RunTime:%2.0fHr %2.0fMin %2.0fSec\n",EHr, EMin, Elapsed);
   IO.Print (IO.Stdout, "Completed at %u/%u/%u %u:%u:%u\n", Month, Day, Year, Hour, Minute, Second);
}   //---------------end_body


TMResultM UC_loop_control (IntS NumPerSteps, IntS NumT0Steps, BoolS &DONE) {
//-------------------------local
   TMResultM RETVAL= TM_PASS;
   IntS T0_COUNTER,PER_COUNTER;
   UnsignedS st1 = 0;
//-------------------------end_local
//-------------------------body
   CadLib_GetExpr("PER_COUNTER",PER_COUNTER,st1);
   CadLib_GetExpr("T0_COUNTER",T0_COUNTER,st1);
   DONE = false;
   PER_COUNTER = PER_COUNTER + 1;
   if (PER_COUNTER > NumPerSteps) {
        PER_COUNTER = 0;
        T0_COUNTER = T0_COUNTER + 1;
        if (T0_COUNTER >= NumT0Steps) {
           DONE = true;
        } //---------------end_if
     } //---------------end_if
   Parameter P_785 = "PER_COUNTER";
   P_785.SetMeasureValue (PER_COUNTER);
   Parameter P_786 = "T0_COUNTER";
   P_786.SetMeasureValue (T0_COUNTER);
// Check Masks set right
   Mask mask1 = Mask::Find("CNTRL_MASK");
   int index;
   ParamMaskTypeS maskset;
   index = mask1.FindParameter("T0_COUNTER");
   if (index >= 0) {
      maskset = mask1.GetMask(index);
      if (maskset != PARAM_MEAS) RETVAL = TM_PARAM_FAIL;
   }
   index = mask1.FindParameter("PER_COUNTER");
   if (index >= 0) {
      maskset = mask1.GetMask(index);
      if (maskset != PARAM_MEAS) RETVAL = TM_PARAM_FAIL;
   }
   return (RETVAL);
}                  //---------------end_body


TMResultM UC_assign_array1 () {
   TMResultM RETVAL = TM_PASS;
   FailLogPin = 0;
   FailLogPer = -1;
   FailLogT0 = 0;
   FailLogTnumPer = -1;
   FailLogType = 0;
   UnsignedS1D Chans2Ignore(8000);
   int zcnt;
   int i;
   Chans2Ignore = "Chans2Ignore";
   if ((Chans2Ignore.GetSize() > 0)) {
      if (Chans2Ignore[0]<99999) {
         std::cout << "** Pins ignored ** :" << std::endl;
         zcnt = 0;
         for (i = 0; i < Chans2Ignore.GetSize();i++) {
            if (Chans2Ignore[i]<99999) std::cout << Chans2Ignore[i] << ",";
            zcnt++;
            if (zcnt >= 16) {
               zcnt = 0;
               std::cout << std::endl;
            }
         }
      }
      std::cout << endl;
   }
   for (int i=0;i< MAXTESTS; i++ ) TESTNAME[i] = " ";
   UnsignedS Month, Day, Year, Hour, Minute, Second;
   TIME.GetDate (Month, Day, Year);
   TIME.GetTime (Hour, Minute, Second);
   UnsignedS st1;
   IntS NumT0Steps, NumPerSteps;
   CadLib_GetExpr ("NumT0Steps", NumT0Steps, st1);
   CadLib_GetExpr ("NumPerSteps", NumPerSteps, st1);
   float tempT;
   FloatS Elapsed, EMin, EHr;
//   tempT = (float) NumPerSteps * (float) NumT0Steps / (117.0 - 10.0) * 34.5 * 60.0;// estimate 34.5min for 117 loops minus a fudge factor
   tempT = (float) NumPerSteps * (float) NumT0Steps / (1493.0 - 10.0) * 14.13 * 60 * 60;// estimate 14.13hr for 511*3 loops minus a fudge factor
   Elapsed = (FloatS) tempT;
   EHr = MATH.Truncate(Elapsed/60.0/60.0);
   Elapsed -=  EHr*60.0*60.0;
   EMin = MATH.Truncate( Elapsed/60.0);
   Elapsed -= EMin*60;
   IO.Print (IO.Stdout, "** Estimated ** RunTime:%2.0fHr %2.0fMin %2.0fSec\n",EHr, EMin, Elapsed);
   IO.Print (IO.Stdout, "StartTime: %u/%u/%u %u:%u:%u\n", Month, Day, Year, Hour, Minute, Second);

   IO.Print (IO.Stdout, " Assigning Capture Arrays!\n");
   IO.Print (IO.Stdout, "    P/F   PCOMP TN PER    T0        PERIOD       T0(percent)   FIRST STROBE     failcycle    FailType       Thread           TestName        firstfailch\n");

   ref_fails.Resize(5, MAXCYCLESALLOWED);
// Note: Since DPIN96 hardware can only 32 pins at a time, we split the FA(48pins) & FB(48 pins) captures into two 24 executions.
//       The combined thread executes 16 FA pins and 16 FB pins together (32 pins) and runs for the 3 sets of 48 pin-pairs
//       The processing iterates the sites which are equivalent.
// First 24 pins                  second 24 pins                  COMBINED_PASS_FAIL	(32 pins @ a time, execute 3X)
ref_fails[0][0] = 0x0;           ref_fails[1][0] = 0x0;           ref_fails[2][0] = 0x0;   ref_fails[3][0] = 0x0; ref_fails[4][0] = 0x0; 
ref_fails[0][1] = 0x0;					 ref_fails[1][1] = 0x0; 				  ref_fails[2][1] = 0x0;						ref_fails[4][1] = 0x0; 
ref_fails[0][2] = 0x0;					 ref_fails[1][2] = 0x0; 				  ref_fails[2][2] = 0x0;						ref_fails[4][2] = 0x0; 
ref_fails[0][3] = 0x0;					 ref_fails[1][3] = 0x0; 				  ref_fails[2][3] = 0x0;						ref_fails[4][3] = 0x0; 
ref_fails[0][4] = 0x0;					 ref_fails[1][4] = 0x0; 				  ref_fails[2][4] = 0x0;						ref_fails[4][4] = 0x0; 
ref_fails[0][5] = 0x0;					 ref_fails[1][5] = 0x0; 				  ref_fails[2][5] = 0x0;						ref_fails[4][5] = 0x0; 
ref_fails[0][6] = 0x0;					 ref_fails[1][6] = 0x0; 				  ref_fails[2][6] = 0x0;						ref_fails[4][6] = 0xffffff00;	
ref_fails[0][7] = 0x0;					 ref_fails[1][7] = 0x0; 				  ref_fails[2][7] = 0x0;						ref_fails[4][7] = 0xffffff00;	
ref_fails[0][8] = 0x0;					 ref_fails[1][8] = 0x0; 				  ref_fails[2][8] = 0x0;						ref_fails[4][8] = 0xffffff00;	
ref_fails[0][9] = 0x0;					 ref_fails[1][9] = 0x0; 				  ref_fails[2][9] = 0x0;						ref_fails[4][9] = 0xffffff00;	
ref_fails[0][10] = 0x0; 				 ref_fails[1][10] = 0x0;				  ref_fails[2][10] = 0x0;						ref_fails[4][10] = 0xffffff00;
ref_fails[0][11] = 0x0; 				 ref_fails[1][11] = 0x0;				  ref_fails[2][11] = 0x0;						ref_fails[4][11] = 0xffffff00;
ref_fails[0][12] = 0x0; 				 ref_fails[1][12] = 0x0;				  ref_fails[2][12] = 0x0;						ref_fails[4][12] = 0xffffff00;
ref_fails[0][13] = 0x0; 				 ref_fails[1][13] = 0x0;				  ref_fails[2][13] = 0x0;						ref_fails[4][13] = 0xffffff00;
ref_fails[0][14] = 0x0; 				 ref_fails[1][14] = 0x0;				  ref_fails[2][14] = 0x0;						ref_fails[4][14] = 0xffffff00;
ref_fails[0][15] = 0x0; 				 ref_fails[1][15] = 0x0;				  ref_fails[2][15] = 0x0;						ref_fails[4][15] = 0xffffff00;
ref_fails[0][16] = 0x0; 				 ref_fails[1][16] = 0x0;				  ref_fails[2][16] = 0x0;						ref_fails[4][16] = 0xffffff00;
ref_fails[0][17] = 0x0; 				 ref_fails[1][17] = 0x0;				  ref_fails[2][17] = 0x0;						ref_fails[4][17] = 0xffffff00;
ref_fails[0][18] = 0x0; 				 ref_fails[1][18] = 0x0;				  ref_fails[2][18] = 0x0;						ref_fails[4][18] = 0xffffff00;
ref_fails[0][19] = 0x0; 				 ref_fails[1][19] = 0x0;				  ref_fails[2][19] = 0x0;						ref_fails[4][19] = 0xffffff00;
ref_fails[0][20] = 0x0; 				 ref_fails[1][20] = 0x0;				  ref_fails[2][20] = 0x0;						ref_fails[4][20] = 0xffffff00;
ref_fails[0][21] = 0x0; 				 ref_fails[1][21] = 0x0;				  ref_fails[2][21] = 0x0;						ref_fails[4][21] = 0xffffff00;
ref_fails[0][22] = 0x0; 				 ref_fails[1][22] = 0x0;				  ref_fails[2][22] = 0x0;						ref_fails[4][22] = 0xffffff00;
ref_fails[0][23] = 0x0; 				 ref_fails[1][23] = 0x0;				  ref_fails[2][23] = 0x0;						ref_fails[4][23] = 0xffffff00;
ref_fails[0][24] = 0x0; 				 ref_fails[1][24] = 0x0;				  ref_fails[2][24] = 0x0;						ref_fails[4][24] = 0xffffff00;
ref_fails[0][25] = 0x0; 				 ref_fails[1][25] = 0x0;				  ref_fails[2][25] = 0x0;						ref_fails[4][25] = 0xffffff00;
ref_fails[0][26] = 0x0; 				 ref_fails[1][26] = 0x0;				  ref_fails[2][26] = 0x0;						ref_fails[4][26] = 0xffffff00;
ref_fails[0][27] = 0x0; 				 ref_fails[1][27] = 0x0;				  ref_fails[2][27] = 0x0;						ref_fails[4][27] = 0xffffff00;
ref_fails[0][28] = 0x0; 				 ref_fails[1][28] = 0x0;				  ref_fails[2][28] = 0x0;						ref_fails[4][28] = 0xffffff00;
ref_fails[0][29] = 0x0; 				 ref_fails[1][29] = 0x0;				  ref_fails[2][29] = 0x0;						ref_fails[4][29] = 0xffffff00;
ref_fails[0][30] = 0x0; 				 ref_fails[1][30] = 0x0;				  ref_fails[2][30] = 0x0;						ref_fails[4][30] = 0xffffff00;
ref_fails[0][31] = 0x0; 				 ref_fails[1][31] = 0x0;				  ref_fails[2][31] = 0x0;						ref_fails[4][31] = 0xffffff00;
ref_fails[0][32] = 0x0; 				 ref_fails[1][32] = 0x0;				  ref_fails[2][32] = 0x0;						ref_fails[4][32] = 0xffffff00;
ref_fails[0][33] = 0x0; 				 ref_fails[1][33] = 0x0;				  ref_fails[2][33] = 0x0;						ref_fails[4][33] = 0xffffff00;
ref_fails[0][34] = 0x0; 				 ref_fails[1][34] = 0x0;				  ref_fails[2][34] = 0x0;						ref_fails[4][34] = 0xffffff00;
ref_fails[0][35] = 0x0; 				 ref_fails[1][35] = 0x0;				  ref_fails[2][35] = 0x0;						ref_fails[4][35] = 0xffffff00;
ref_fails[0][36] = 0x0; 				 ref_fails[1][36] = 0x0;				  ref_fails[2][36] = 0x0;						ref_fails[4][36] = 0xffffff00;
ref_fails[0][37] = 0x0; 				 ref_fails[1][37] = 0x0;				  ref_fails[2][37] = 0x0;						ref_fails[4][37] = 0xffffff00;
ref_fails[0][38] = 0x0; 				 ref_fails[1][38] = 0x0;				  ref_fails[2][38] = 0x0;						ref_fails[4][38] = 0xffffff00;
ref_fails[0][39] = 0x0; 				 ref_fails[1][39] = 0x0;				  ref_fails[2][39] = 0x0;						ref_fails[4][39] = 0xffffff00;
ref_fails[0][40] = 0x0; 				 ref_fails[1][40] = 0x0;				  ref_fails[2][40] = 0x0;						ref_fails[4][40] = 0xffffff00;
ref_fails[0][41] = 0x0; 				 ref_fails[1][41] = 0x0;				  ref_fails[2][41] = 0x0;						ref_fails[4][41] = 0xffffff00;
ref_fails[0][42] = 0x0; 				 ref_fails[1][42] = 0x0;				  ref_fails[2][42] = 0x0;						ref_fails[4][42] = 0xffffff00;
ref_fails[0][43] = 0x0; 				 ref_fails[1][43] = 0x0;				  ref_fails[2][43] = 0x0;						ref_fails[4][43] = 0xffffff00;
ref_fails[0][44] = 0x0; 				 ref_fails[1][44] = 0x0;				  ref_fails[2][44] = 0x0;						ref_fails[4][44] = 0xffffff00;
ref_fails[0][45] = 0x0; 				 ref_fails[1][45] = 0x0;				  ref_fails[2][45] = 0x0;						ref_fails[4][45] = 0xffffff00;
ref_fails[0][46] = 0x0; 				 ref_fails[1][46] = 0x0;				  ref_fails[2][46] = 0x0;						ref_fails[4][46] = 0xffffff00;
ref_fails[0][47] = 0x0; 				 ref_fails[1][47] = 0x0;				  ref_fails[2][47] = 0x0;						ref_fails[4][47] = 0xffffff00;
ref_fails[0][48] = 0x0; 				 ref_fails[1][48] = 0x0;				  ref_fails[2][48] = 0x0;						ref_fails[4][48] = 0xffffff00;
ref_fails[0][49] = 0x0; 				 ref_fails[1][49] = 0x0;				  ref_fails[2][49] = 0x0;						ref_fails[4][49] = 0xffffff00;
ref_fails[0][50] = 0x0; 				 ref_fails[1][50] = 0x0;				  ref_fails[2][50] = 0x0;						ref_fails[4][50] = 0xffffff00;
ref_fails[0][51] = 0x0; 				 ref_fails[1][51] = 0x0;				  ref_fails[2][51] = 0x0;						ref_fails[4][51] = 0xffffff00;
ref_fails[0][52] = 0x0; 				 ref_fails[1][52] = 0x0;				  ref_fails[2][52] = 0x0;						ref_fails[4][52] = 0xffffff00;
ref_fails[0][53] = 0x0; 				 ref_fails[1][53] = 0x0;				  ref_fails[2][53] = 0x0;						ref_fails[4][53] = 0xffffff00;
ref_fails[0][54] = 0x0; 				 ref_fails[1][54] = 0x0;				  ref_fails[2][54] = 0x0;						ref_fails[4][54] = 0x0;
ref_fails[0][55] = 0x0; 				 ref_fails[1][55] = 0x0;				  ref_fails[2][55] = 0x0;						ref_fails[4][55] = 0x0;
ref_fails[0][56] = 0x0; 				 ref_fails[1][56] = 0x0;				  ref_fails[2][56] = 0x0;						ref_fails[4][56] = 0x0;
ref_fails[0][57] = 0x0; 				 ref_fails[1][57] = 0x0;				  ref_fails[2][57] = 0x0;						ref_fails[4][57] = 0x0;
ref_fails[0][58] = 0x0; 				 ref_fails[1][58] = 0x0;				  ref_fails[2][58] = 0x0;						ref_fails[4][58] = 0x0;
ref_fails[0][59] = 0x0; 				 ref_fails[1][59] = 0x0;				  ref_fails[2][59] = 0x0;						ref_fails[4][59] = 0x0;
ref_fails[0][60] = 0x0; 				 ref_fails[1][60] = 0x0;				  ref_fails[2][60] = 0x0;						ref_fails[4][60] = 0xffffff00;
ref_fails[0][61] = 0x0; 				 ref_fails[1][61] = 0x0;				  ref_fails[2][61] = 0x0;						ref_fails[4][61] = 0xffffff00;
ref_fails[0][62] = 0x0; 				 ref_fails[1][62] = 0x0;				  ref_fails[2][62] = 0x0;						ref_fails[4][62] = 0xffffff00;
ref_fails[0][63] = 0x0; 				 ref_fails[1][63] = 0x0;				  ref_fails[2][63] = 0x0;						ref_fails[4][63] = 0xffffff00;
ref_fails[0][64] = 0x0; 				 ref_fails[1][64] = 0x0;				  ref_fails[2][64] = 0x0;						ref_fails[4][64] = 0xffffff00;
ref_fails[0][65] = 0x0; 				 ref_fails[1][65] = 0x0;				  ref_fails[2][65] = 0x0;						ref_fails[4][65] = 0xffffff00;
ref_fails[0][66] = 0x0; 				 ref_fails[1][66] = 0x0;				  ref_fails[2][66] = 0x0;						ref_fails[4][66] = 0xffffff00;
ref_fails[0][67] = 0x0; 				 ref_fails[1][67] = 0x0;				  ref_fails[2][67] = 0x0;						ref_fails[4][67] = 0xffffff00;
ref_fails[0][68] = 0x0; 				 ref_fails[1][68] = 0x0;				  ref_fails[2][68] = 0x0;						ref_fails[4][68] = 0xffffff00;
ref_fails[0][69] = 0x0; 				 ref_fails[1][69] = 0x0;				  ref_fails[2][69] = 0x0;						ref_fails[4][69] = 0xffffff00;
ref_fails[0][70] = 0x0; 				 ref_fails[1][70] = 0x0;				  ref_fails[2][70] = 0x0;						ref_fails[4][70] = 0xffffff00;
ref_fails[0][71] = 0x0; 				 ref_fails[1][71] = 0x0;				  ref_fails[2][71] = 0x0;						ref_fails[4][71] = 0xffffff00;
ref_fails[0][72] = 0x0; 				 ref_fails[1][72] = 0x0;				  ref_fails[2][72] = 0x0;						ref_fails[4][72] = 0xffffff00;
ref_fails[0][73] = 0x0; 				 ref_fails[1][73] = 0x0;				  ref_fails[2][73] = 0x0;						ref_fails[4][73] = 0xffffff00;
ref_fails[0][74] = 0x0; 				 ref_fails[1][74] = 0x0;				  ref_fails[2][74] = 0x0;						ref_fails[4][74] = 0xffffff00;
ref_fails[0][75] = 0x0; 				 ref_fails[1][75] = 0x0;				  ref_fails[2][75] = 0x0;						ref_fails[4][75] = 0xffffff00;
ref_fails[0][76] = 0x0; 				 ref_fails[1][76] = 0x0;				  ref_fails[2][76] = 0x0;						ref_fails[4][76] = 0xffffff00;
ref_fails[0][77] = 0x0; 				 ref_fails[1][77] = 0x0;				  ref_fails[2][77] = 0x0;						ref_fails[4][77] = 0xffffff00;
ref_fails[0][78] = 0x0; 				 ref_fails[1][78] = 0x0;				  ref_fails[2][78] = 0x0;						ref_fails[4][78] = 0xffffff00;
ref_fails[0][79] = 0x0; 				 ref_fails[1][79] = 0x0;				  ref_fails[2][79] = 0x0;						ref_fails[4][79] = 0xffffff00;
ref_fails[0][80] = 0x0; 				 ref_fails[1][80] = 0x0;				  ref_fails[2][80] = 0x0;						ref_fails[4][80] = 0xffffff00;
ref_fails[0][81] = 0x0; 				 ref_fails[1][81] = 0x0;				  ref_fails[2][81] = 0x0;						ref_fails[4][81] = 0xffffff00;
ref_fails[0][82] = 0x0; 				 ref_fails[1][82] = 0x0;				  ref_fails[2][82] = 0x0;						ref_fails[4][82] = 0xffffff00;
ref_fails[0][83] = 0x0; 				 ref_fails[1][83] = 0x0;				  ref_fails[2][83] = 0x0;						ref_fails[4][83] = 0xffffff00;
ref_fails[0][84] = 0x0; 				 ref_fails[1][84] = 0x0;				  ref_fails[2][84] = 0x0;						ref_fails[4][84] = 0xffffff00;
ref_fails[0][85] = 0x0; 				 ref_fails[1][85] = 0x0;				  ref_fails[2][85] = 0x0;						ref_fails[4][85] = 0xffffff00;
ref_fails[0][86] = 0x0; 				 ref_fails[1][86] = 0x0;				  ref_fails[2][86] = 0x0;						ref_fails[4][86] = 0xffffff00;
ref_fails[0][87] = 0x0; 				 ref_fails[1][87] = 0x0;				  ref_fails[2][87] = 0x0;						ref_fails[4][87] = 0xffffff00;
ref_fails[0][88] = 0x0; 				 ref_fails[1][88] = 0x0;				  ref_fails[2][88] = 0x0;						ref_fails[4][88] = 0xffffff00;
ref_fails[0][89] = 0x0; 				 ref_fails[1][89] = 0x0;				  ref_fails[2][89] = 0x0;						ref_fails[4][89] = 0xffffff00;
ref_fails[0][90] = 0x0; 				 ref_fails[1][90] = 0x0;				  ref_fails[2][90] = 0x0;						ref_fails[4][90] = 0xffffff00;
ref_fails[0][91] = 0x0; 				 ref_fails[1][91] = 0x0;				  ref_fails[2][91] = 0x0;						ref_fails[4][91] = 0xffffff00;
ref_fails[0][92] = 0x0; 				 ref_fails[1][92] = 0x0;				  ref_fails[2][92] = 0x0;						ref_fails[4][92] = 0xffffff00;
ref_fails[0][93] = 0x0; 				 ref_fails[1][93] = 0x0;				  ref_fails[2][93] = 0x0;						ref_fails[4][93] = 0xffffff00;
ref_fails[0][94] = 0x0; 				 ref_fails[1][94] = 0x0;				  ref_fails[2][94] = 0x0;						ref_fails[4][94] = 0xffffff00;
ref_fails[0][95] = 0x0; 				 ref_fails[1][95] = 0x0;				  ref_fails[2][95] = 0x80000000; 			ref_fails[4][95] = 0xffffff00;
ref_fails[0][96] = 0x0; 				 ref_fails[1][96] = 0x0;				  ref_fails[2][96] = 0x40000000; 			ref_fails[4][96] = 0xffffff00;
ref_fails[0][97] = 0x0; 				 ref_fails[1][97] = 0x0;				  ref_fails[2][97] = 0x20000000; 			ref_fails[4][97] = 0xffffff00;
ref_fails[0][98] = 0x0; 				 ref_fails[1][98] = 0x0;				  ref_fails[2][98] = 0x10000000; 			ref_fails[4][98] = 0xffffff00;
ref_fails[0][99] = 0x0; 				 ref_fails[1][99] = 0x0;				  ref_fails[2][99] = 0x8000000;				ref_fails[4][99] = 0xffffff00;
ref_fails[0][100] = 0x0;				 ref_fails[1][100] = 0x0;				  ref_fails[2][100] = 0x4000000; 			ref_fails[4][100] = 0xffffff00;
ref_fails[0][101] = 0x0;				 ref_fails[1][101] = 0x0;				  ref_fails[2][101] = 0x2000000; 			ref_fails[4][101] = 0xffffff00;
ref_fails[0][102] = 0x0;				 ref_fails[1][102] = 0x0;				  ref_fails[2][102] = 0x1000000; 			ref_fails[4][102] = 0xffffff00;
ref_fails[0][103] = 0x0;				 ref_fails[1][103] = 0x0;				  ref_fails[2][103] = 0x800000;				ref_fails[4][103] = 0xffffff00;
ref_fails[0][104] = 0x0;				 ref_fails[1][104] = 0x0;				  ref_fails[2][104] = 0x400000;				ref_fails[4][104] = 0xffffff00;
ref_fails[0][105] = 0x0;				 ref_fails[1][105] = 0x0;				  ref_fails[2][105] = 0x200000;				ref_fails[4][105] = 0xffffff00;
ref_fails[0][106] = 0x0;				 ref_fails[1][106] = 0x0;				  ref_fails[2][106] = 0x100000;				ref_fails[4][106] = 0xffffff00;
ref_fails[0][107] = 0x0;				 ref_fails[1][107] = 0x0;				  ref_fails[2][107] = 0x80000;				ref_fails[4][107] = 0xffffff00;
ref_fails[0][108] = 0x0;				 ref_fails[1][108] = 0x0;				  ref_fails[2][108] = 0x40000;				ref_fails[4][108] = 0x0;
ref_fails[0][109] = 0x0;				 ref_fails[1][109] = 0x0;				  ref_fails[2][109] = 0x20000;				ref_fails[4][109] = 0x0;
ref_fails[0][110] = 0x0;				 ref_fails[1][110] = 0x0;				  ref_fails[2][110] = 0x10000;				ref_fails[4][110] = 0x0;
ref_fails[0][111] = 0x0;				 ref_fails[1][111] = 0x0;				  ref_fails[2][111] = 0x0; 					ref_fails[4][111] = 0x0;
ref_fails[0][112] = 0x0;				 ref_fails[1][112] = 0x0;				  ref_fails[2][112] = 0x0; 					ref_fails[4][112] = 0x0;
ref_fails[0][113] = 0x0;				 ref_fails[1][113] = 0x0;				  ref_fails[2][113] = 0x0; 					ref_fails[4][113] = 0x0;
ref_fails[0][114] = 0x0;				 ref_fails[1][114] = 0x0;				  ref_fails[2][114] = 0x0; 					ref_fails[4][114] = 0xffffff00;
ref_fails[0][115] = 0x0;				 ref_fails[1][115] = 0x0;				  ref_fails[2][115] = 0x0; 					ref_fails[4][115] = 0xffffff00;
ref_fails[0][116] = 0x0;				 ref_fails[1][116] = 0x0;				  ref_fails[2][116] = 0x0; 					ref_fails[4][116] = 0xffffff00;
ref_fails[0][117] = 0x0;				 ref_fails[1][117] = 0x0;				  ref_fails[2][117] = 0x80000000;			ref_fails[4][117] = 0xffffff00;
ref_fails[0][118] = 0x0;				 ref_fails[1][118] = 0x0;				  ref_fails[2][118] = 0x40000000;			ref_fails[4][118] = 0xffffff00;
ref_fails[0][119] = 0x0;				 ref_fails[1][119] = 0x0;				  ref_fails[2][119] = 0x20000000;			ref_fails[4][119] = 0xffffff00;
ref_fails[0][120] = 0x0;				 ref_fails[1][120] = 0x0;				  ref_fails[2][120] = 0x10000000;			ref_fails[4][120] = 0xffffff00;
ref_fails[0][121] = 0x0;				 ref_fails[1][121] = 0x0;				  ref_fails[2][121] = 0x8000000; 			ref_fails[4][121] = 0xffffff00;
ref_fails[0][122] = 0x0;				 ref_fails[1][122] = 0x0;				  ref_fails[2][122] = 0x4000000; 			ref_fails[4][122] = 0xffffff00;
ref_fails[0][123] = 0x0;				 ref_fails[1][123] = 0x0;				  ref_fails[2][123] = 0x2000000; 			ref_fails[4][123] = 0xffffff00;
ref_fails[0][124] = 0x0;				 ref_fails[1][124] = 0x0;				  ref_fails[2][124] = 0x1000000; 			ref_fails[4][124] = 0xffffff00;
ref_fails[0][125] = 0x0;				 ref_fails[1][125] = 0x0;				  ref_fails[2][125] = 0x800000;				ref_fails[4][125] = 0xffffff00;
ref_fails[0][126] = 0x0;				 ref_fails[1][126] = 0x0;				  ref_fails[2][126] = 0x400000;				ref_fails[4][126] = 0xffffff00;
ref_fails[0][127] = 0x0;				 ref_fails[1][127] = 0x0;				  ref_fails[2][127] = 0x200000;				ref_fails[4][127] = 0xffffff00;
ref_fails[0][128] = 0x0;				 ref_fails[1][128] = 0x0;				  ref_fails[2][128] = 0x100000;				ref_fails[4][128] = 0xffffff00;
ref_fails[0][129] = 0x0;				 ref_fails[1][129] = 0x0;				  ref_fails[2][129] = 0x80000;				ref_fails[4][129] = 0xffffff00;
ref_fails[0][130] = 0x0;				 ref_fails[1][130] = 0x0;				  ref_fails[2][130] = 0x40000;				ref_fails[4][130] = 0xffffff00;
ref_fails[0][131] = 0x0;				 ref_fails[1][131] = 0x0;				  ref_fails[2][131] = 0x20000;				ref_fails[4][131] = 0xffffff00;
ref_fails[0][132] = 0x0;				 ref_fails[1][132] = 0x0;				  ref_fails[2][132] = 0x10000;				ref_fails[4][132] = 0xffffff00;
ref_fails[0][133] = 0x0;				 ref_fails[1][133] = 0x0;				  ref_fails[2][133] = 0x0; 					ref_fails[4][133] = 0xffffff00;
ref_fails[0][134] = 0x0;				 ref_fails[1][134] = 0x0;				  ref_fails[2][134] = 0x0; 					ref_fails[4][134] = 0xffffff00;
ref_fails[0][135] = 0x0;				 ref_fails[1][135] = 0x0;				  ref_fails[2][135] = 0x0; 					ref_fails[4][135] = 0xffffff00;
ref_fails[0][136] = 0x0;				 ref_fails[1][136] = 0x0;				  ref_fails[2][136] = 0x0; 					ref_fails[4][136] = 0xffffff00;
ref_fails[0][137] = 0x0;				 ref_fails[1][137] = 0x0;				  ref_fails[2][137] = 0x0; 					ref_fails[4][137] = 0xffffff00;
ref_fails[0][138] = 0x0;				 ref_fails[1][138] = 0x0;				  ref_fails[2][138] = 0x0; 					ref_fails[4][138] = 0xffffff00;
ref_fails[0][139] = 0x0;				 ref_fails[1][139] = 0x0;				  ref_fails[2][139] = 0x10000;				ref_fails[4][139] = 0xffffff00;
ref_fails[0][140] = 0x0;				 ref_fails[1][140] = 0x0;				  ref_fails[2][140] = 0x20000;				ref_fails[4][140] = 0xffffff00;
ref_fails[0][141] = 0x0;				 ref_fails[1][141] = 0x0;				  ref_fails[2][141] = 0x40000;				ref_fails[4][141] = 0xffffff00;
ref_fails[0][142] = 0x0;				 ref_fails[1][142] = 0x0;				  ref_fails[2][142] = 0x80000;				ref_fails[4][142] = 0xffffff00;
ref_fails[0][143] = 0x0;				 ref_fails[1][143] = 0x0;				  ref_fails[2][143] = 0x100000;				ref_fails[4][143] = 0xffffff00;
ref_fails[0][144] = 0x0;				 ref_fails[1][144] = 0x0;				  ref_fails[2][144] = 0x200000;				ref_fails[4][144] = 0xffffff00;
ref_fails[0][145] = 0x0;				 ref_fails[1][145] = 0x0;				  ref_fails[2][145] = 0x400000;				ref_fails[4][145] = 0xffffff00;
ref_fails[0][146] = 0x0;				 ref_fails[1][146] = 0x0;				  ref_fails[2][146] = 0x800000;				ref_fails[4][146] = 0xffffff00;
ref_fails[0][147] = 0x0;				 ref_fails[1][147] = 0x0;				  ref_fails[2][147] = 0x1000000; 			ref_fails[4][147] = 0xffffff00;
ref_fails[0][148] = 0x0;				 ref_fails[1][148] = 0x0;				  ref_fails[2][148] = 0x2000000; 			ref_fails[4][148] = 0xffffff00;
ref_fails[0][149] = 0x0;				 ref_fails[1][149] = 0x0;				  ref_fails[2][149] = 0x4000000; 			ref_fails[4][149] = 0xffffff00;
ref_fails[0][150] = 0x0;				 ref_fails[1][150] = 0x0;				  ref_fails[2][150] = 0x8000000; 			ref_fails[4][150] = 0xffffff00;
ref_fails[0][151] = 0x0;				 ref_fails[1][151] = 0x0;				  ref_fails[2][151] = 0x10000000;			ref_fails[4][151] = 0xffffff00;
ref_fails[0][152] = 0x0;				 ref_fails[1][152] = 0x0;				  ref_fails[2][152] = 0x20000000;			ref_fails[4][152] = 0xffffff00;
ref_fails[0][153] = 0x0;				 ref_fails[1][153] = 0x0;				  ref_fails[2][153] = 0x40000000;			ref_fails[4][153] = 0xffffff00;
ref_fails[0][154] = 0x0;				 ref_fails[1][154] = 0x0;				  ref_fails[2][154] = 0x80000000;			ref_fails[4][154] = 0xffffff00;
ref_fails[0][155] = 0x0;				 ref_fails[1][155] = 0x0;				  ref_fails[2][155] = 0x0; 					ref_fails[4][155] = 0xffffff00;
ref_fails[0][156] = 0x0;				 ref_fails[1][156] = 0x0;				  ref_fails[2][156] = 0x0; 					ref_fails[4][156] = 0xffffff00;
ref_fails[0][157] = 0x0;				 ref_fails[1][157] = 0x0;				  ref_fails[2][157] = 0x0; 					ref_fails[4][157] = 0xffffff00;
ref_fails[0][158] = 0x0;				 ref_fails[1][158] = 0x0;				  ref_fails[2][158] = 0x0; 					ref_fails[4][158] = 0xffffff00;
ref_fails[0][159] = 0x0;				 ref_fails[1][159] = 0x0;				  ref_fails[2][159] = 0x0; 					ref_fails[4][159] = 0xffffff00;
ref_fails[0][160] = 0x0;				 ref_fails[1][160] = 0x0;				  ref_fails[2][160] = 0x0; 					ref_fails[4][160] = 0xffffff00;
ref_fails[0][161] = 0x0;				 ref_fails[1][161] = 0x0;				  ref_fails[2][161] = 0x10000;				ref_fails[4][161] = 0xffffff00;
ref_fails[0][162] = 0x0;				 ref_fails[1][162] = 0x0;				  ref_fails[2][162] = 0x20000;				ref_fails[4][162] = 0x0;
ref_fails[0][163] = 0x0;				 ref_fails[1][163] = 0x0;				  ref_fails[2][163] = 0x40000;				ref_fails[4][163] = 0x0;
ref_fails[0][164] = 0x0;				 ref_fails[1][164] = 0x0;				  ref_fails[2][164] = 0x80000;				ref_fails[4][164] = 0x0;
ref_fails[0][165] = 0x0;				 ref_fails[1][165] = 0x0;				  ref_fails[2][165] = 0x100000;				ref_fails[4][165] = 0x0;
ref_fails[0][166] = 0x0;				 ref_fails[1][166] = 0x0;				  ref_fails[2][166] = 0x200000;				ref_fails[4][166] = 0x0;
ref_fails[0][167] = 0x0;				 ref_fails[1][167] = 0x0;				  ref_fails[2][167] = 0x400000;				ref_fails[4][167] = 0x0;
ref_fails[0][168] = 0x0;				 ref_fails[1][168] = 0x0;				  ref_fails[2][168] = 0x800000;				ref_fails[4][168] = 0xffffff00;
ref_fails[0][169] = 0x0;				 ref_fails[1][169] = 0x0;				  ref_fails[2][169] = 0x1000000; 			ref_fails[4][169] = 0xffffff00;
ref_fails[0][170] = 0x0;				 ref_fails[1][170] = 0x0;				  ref_fails[2][170] = 0x2000000; 			ref_fails[4][170] = 0xffffff00;
ref_fails[0][171] = 0x0;				 ref_fails[1][171] = 0x0;				  ref_fails[2][171] = 0x4000000; 			ref_fails[4][171] = 0xffffff00;
ref_fails[0][172] = 0x0;				 ref_fails[1][172] = 0x0;				  ref_fails[2][172] = 0x8000000; 			ref_fails[4][172] = 0xffffff00;
ref_fails[0][173] = 0x0;				 ref_fails[1][173] = 0x0;				  ref_fails[2][173] = 0x10000000;			ref_fails[4][173] = 0xffffff00;
ref_fails[0][174] = 0x0;				 ref_fails[1][174] = 0x0;				  ref_fails[2][174] = 0x20000000;			ref_fails[4][174] = 0xffffff00;
ref_fails[0][175] = 0x0;				 ref_fails[1][175] = 0x0;				  ref_fails[2][175] = 0x40000000;			ref_fails[4][175] = 0xffffff00;
ref_fails[0][176] = 0x0;				 ref_fails[1][176] = 0x0;				  ref_fails[2][176] = 0x80000000;			ref_fails[4][176] = 0xffffff00;
ref_fails[0][177] = 0x0;				 ref_fails[1][177] = 0x0;				  ref_fails[2][177] = 0x0; 					ref_fails[4][177] = 0xffffff00;
ref_fails[0][178] = 0x0;				 ref_fails[1][178] = 0x0;				  ref_fails[2][178] = 0x0; 					ref_fails[4][178] = 0xffffff00;
ref_fails[0][179] = 0x0;				 ref_fails[1][179] = 0x0;				  ref_fails[2][179] = 0x0; 					ref_fails[4][179] = 0xffffff00;
ref_fails[0][180] = 0x0;				 ref_fails[1][180] = 0x0;				  ref_fails[2][180] = 0x0; 					ref_fails[4][180] = 0xffffff00;
ref_fails[0][181] = 0x0;				 ref_fails[1][181] = 0x0;				  ref_fails[2][181] = 0x0; 					ref_fails[4][181] = 0xffffff00;
ref_fails[0][182] = 0x0;				 ref_fails[1][182] = 0x0;				  ref_fails[2][182] = 0x0; 					ref_fails[4][182] = 0xffffff00;
ref_fails[0][183] = 0x0;				 ref_fails[1][183] = 0x0;				  ref_fails[2][183] = 0x0; 					ref_fails[4][183] = 0xffffff00;
ref_fails[0][184] = 0x0;				 ref_fails[1][184] = 0x0;				  ref_fails[2][184] = 0x0; 					ref_fails[4][184] = 0xffffff00;
ref_fails[0][185] = 0x0;				 ref_fails[1][185] = 0x0;				  ref_fails[2][185] = 0x0; 					ref_fails[4][185] = 0xffffff00;
ref_fails[0][186] = 0x0;				 ref_fails[1][186] = 0x0;				  ref_fails[2][186] = 0x0; 					ref_fails[4][186] = 0xffffff00;
ref_fails[0][187] = 0x0;				 ref_fails[1][187] = 0x0;				  ref_fails[2][187] = 0x0; 					ref_fails[4][187] = 0xffffff00;
ref_fails[0][188] = 0x0;				 ref_fails[1][188] = 0x0;				  ref_fails[2][188] = 0x0; 					ref_fails[4][188] = 0xffffff00;
ref_fails[0][189] = 0x0;				 ref_fails[1][189] = 0x0;				  ref_fails[2][189] = 0x0; 					ref_fails[4][189] = 0xffffff00;
ref_fails[0][190] = 0x0;				 ref_fails[1][190] = 0x0;				  ref_fails[2][190] = 0x0; 					ref_fails[4][190] = 0xffffff00;
ref_fails[0][191] = 0x0;				 ref_fails[1][191] = 0x0;				  ref_fails[2][191] = 0x0; 					ref_fails[4][191] = 0xffffff00;
ref_fails[0][192] = 0x0;				 ref_fails[1][192] = 0x0;				  ref_fails[2][192] = 0x0; 					ref_fails[4][192] = 0xffffff00;
ref_fails[0][193] = 0x0;				 ref_fails[1][193] = 0x0;				  ref_fails[2][193] = 0x0; 					ref_fails[4][193] = 0xffffff00;
ref_fails[0][194] = 0x0;				 ref_fails[1][194] = 0x0;				  ref_fails[2][194] = 0x0; 					ref_fails[4][194] = 0xffffff00;
ref_fails[0][195] = 0x0;				 ref_fails[1][195] = 0x0;				  ref_fails[2][195] = 0x0; 					ref_fails[4][195] = 0xffffff00;
ref_fails[0][196] = 0x0;				 ref_fails[1][196] = 0x0;				  ref_fails[2][196] = 0x0; 					ref_fails[4][196] = 0xffffff00;
ref_fails[0][197] = 0x0;				 ref_fails[1][197] = 0x0;				  ref_fails[2][197] = 0x0; 					ref_fails[4][197] = 0xffffff00;
ref_fails[0][198] = 0x0;				 ref_fails[1][198] = 0x0;				  ref_fails[2][198] = 0x0; 					ref_fails[4][198] = 0xffffff00;
ref_fails[0][199] = 0x0;				 ref_fails[1][199] = 0x0;				  ref_fails[2][199] = 0x0; 					ref_fails[4][199] = 0xffffff00;
ref_fails[0][200] = 0x0;				 ref_fails[1][200] = 0x0;				  ref_fails[2][200] = 0x0; 					ref_fails[4][200] = 0xffffff00;
ref_fails[0][201] = 0x0;				 ref_fails[1][201] = 0x0;				  ref_fails[2][201] = 0x0; 					ref_fails[4][201] = 0xffffff00;
ref_fails[0][202] = 0x0;				 ref_fails[1][202] = 0x0;				  ref_fails[2][202] = 0x0; 					ref_fails[4][202] = 0xffffff00;
ref_fails[0][203] = 0x0;				 ref_fails[1][203] = 0x0;				  ref_fails[2][203] = 0x0; 					ref_fails[4][203] = 0xffffff00;
ref_fails[0][204] = 0x0;				 ref_fails[1][204] = 0x0;				  ref_fails[2][204] = 0x0; 					ref_fails[4][204] = 0xffffff00;
ref_fails[0][205] = 0x0;				 ref_fails[1][205] = 0x0;				  ref_fails[2][205] = 0x0; 					ref_fails[4][205] = 0xffffff00;
ref_fails[0][206] = 0x0;				 ref_fails[1][206] = 0x0;				  ref_fails[2][206] = 0x0; 					ref_fails[4][206] = 0xffffff00;
ref_fails[0][207] = 0x0;				 ref_fails[1][207] = 0x0;				  ref_fails[2][207] = 0x0; 					ref_fails[4][207] = 0xffffff00;
ref_fails[0][208] = 0x0;				 ref_fails[1][208] = 0x0;				  ref_fails[2][208] = 0x0; 					ref_fails[4][208] = 0xffffff00;
ref_fails[0][209] = 0x0;				 ref_fails[1][209] = 0x0;				  ref_fails[2][209] = 0x0; 					ref_fails[4][209] = 0xffffff00;
ref_fails[0][210] = 0x0;				 ref_fails[1][210] = 0x0;				  ref_fails[2][210] = 0x0; 					ref_fails[4][210] = 0xffffff00;
ref_fails[0][211] = 0x0;				 ref_fails[1][211] = 0x0;				  ref_fails[2][211] = 0x0; 					ref_fails[4][211] = 0xffffff00;
ref_fails[0][212] = 0x0;				 ref_fails[1][212] = 0x0;				  ref_fails[2][212] = 0x0; 					ref_fails[4][212] = 0xffffff00;
ref_fails[0][213] = 0x0;				 ref_fails[1][213] = 0x0;				  ref_fails[2][213] = 0x0; 					ref_fails[4][213] = 0xffffff00;
ref_fails[0][214] = 0x0;				 ref_fails[1][214] = 0x0;				  ref_fails[2][214] = 0x0; 					ref_fails[4][214] = 0xffffff00;
ref_fails[0][215] = 0x0;				 ref_fails[1][215] = 0x0;				  ref_fails[2][215] = 0x0; 					ref_fails[4][215] = 0xffffff00;
ref_fails[0][216] = 0x0;				 ref_fails[1][216] = 0x0;				  ref_fails[2][216] = 0x0; 					ref_fails[4][216] = 0x0;
ref_fails[0][217] = 0x0;				 ref_fails[1][217] = 0x0;				  ref_fails[2][217] = 0x0; 					ref_fails[4][217] = 0x0;
ref_fails[0][218] = 0x0;				 ref_fails[1][218] = 0x0;				  ref_fails[2][218] = 0x0; 					ref_fails[4][218] = 0x0;
ref_fails[0][219] = 0x0;				 ref_fails[1][219] = 0x0;				  ref_fails[2][219] = 0x0; 					ref_fails[4][219] = 0x0;
ref_fails[0][220] = 0x0;				 ref_fails[1][220] = 0x0;				  ref_fails[2][220] = 0x0; 					ref_fails[4][220] = 0x0;
ref_fails[0][221] = 0x0;				 ref_fails[1][221] = 0x0;				  ref_fails[2][221] = 0x0; 					ref_fails[4][221] = 0x0;
ref_fails[0][222] = 0x0;				 ref_fails[1][222] = 0x0;				  ref_fails[2][222] = 0x0; 					ref_fails[4][222] = 0x0;
ref_fails[0][223] = 0x0;				 ref_fails[1][223] = 0x0;				  ref_fails[2][223] = 0x0;
ref_fails[0][224] = 0x0;				 ref_fails[1][224] = 0x0;				  ref_fails[2][224] = 0x0;
ref_fails[0][225] = 0x0;				 ref_fails[1][225] = 0x0;				  ref_fails[2][225] = 0x0;
ref_fails[0][226] = 0x0;				 ref_fails[1][226] = 0x0;				  ref_fails[2][226] = 0x0;
ref_fails[0][227] = 0x0;				 ref_fails[1][227] = 0x0;				  ref_fails[2][227] = 0x0;
ref_fails[0][228] = 0x0;				 ref_fails[1][228] = 0x0;				  ref_fails[2][228] = 0x0;
ref_fails[0][229] = 0x0;				 ref_fails[1][229] = 0x0;				  ref_fails[2][229] = 0x0;
ref_fails[0][230] = 0x0;				 ref_fails[1][230] = 0x0;				  ref_fails[2][230] = 0x0;
ref_fails[0][231] = 0x0;				 ref_fails[1][231] = 0x0;				  ref_fails[2][231] = 0x0;
ref_fails[0][232] = 0x0;				 ref_fails[1][232] = 0x0;				  ref_fails[2][232] = 0x0;
ref_fails[0][233] = 0x0;				 ref_fails[1][233] = 0x0;				  ref_fails[2][233] = 0x0;
ref_fails[0][234] = 0x0;				 ref_fails[1][234] = 0x0;				  ref_fails[2][234] = 0x0;
ref_fails[0][235] = 0x0;				 ref_fails[1][235] = 0x0;				  ref_fails[2][235] = 0x0;
ref_fails[0][236] = 0x0;				 ref_fails[1][236] = 0x0;				  ref_fails[2][236] = 0x0;
ref_fails[0][237] = 0x0;				 ref_fails[1][237] = 0x0;				  ref_fails[2][237] = 0x0;
ref_fails[0][238] = 0x0;				 ref_fails[1][238] = 0x0;				  ref_fails[2][238] = 0x0;
ref_fails[0][239] = 0x0;				 ref_fails[1][239] = 0x0;				  ref_fails[2][239] = 0x0;
ref_fails[0][240] = 0x0;				 ref_fails[1][240] = 0x0;				  ref_fails[2][240] = 0x0;
ref_fails[0][241] = 0x0;				 ref_fails[1][241] = 0x0;				  ref_fails[2][241] = 0x0;
ref_fails[0][242] = 0x0;				 ref_fails[1][242] = 0x0;				  ref_fails[2][242] = 0x0;
ref_fails[0][243] = 0x0;				 ref_fails[1][243] = 0x0;				  ref_fails[2][243] = 0x0;
ref_fails[0][244] = 0x0;				 ref_fails[1][244] = 0x0;				  ref_fails[2][244] = 0x0;
ref_fails[0][245] = 0x0;				 ref_fails[1][245] = 0x0;				  ref_fails[2][245] = 0x0;
ref_fails[0][246] = 0x0;				 ref_fails[1][246] = 0x0;				  ref_fails[2][246] = 0x0;
ref_fails[0][247] = 0x0;				 ref_fails[1][247] = 0x0;				  ref_fails[2][247] = 0x0;
ref_fails[0][248] = 0x0;				 ref_fails[1][248] = 0x0;				  ref_fails[2][248] = 0x0;
ref_fails[0][249] = 0x0;				 ref_fails[1][249] = 0x0;				  ref_fails[2][249] = 0x0;
ref_fails[0][250] = 0x0;				 ref_fails[1][250] = 0x0;				  ref_fails[2][250] = 0x0;
ref_fails[0][251] = 0x0;				 ref_fails[1][251] = 0x0;				  ref_fails[2][251] = 0x0;
ref_fails[0][252] = 0x0;				 ref_fails[1][252] = 0x0;				  ref_fails[2][252] = 0x0;
ref_fails[0][253] = 0x0;				 ref_fails[1][253] = 0x0;				  ref_fails[2][253] = 0x0;
ref_fails[0][254] = 0x0;				 ref_fails[1][254] = 0x0;				  ref_fails[2][254] = 0x0;
ref_fails[0][255] = 0x0;				 ref_fails[1][255] = 0x0;				  ref_fails[2][255] = 0x0;
ref_fails[0][256] = 0x0;				 ref_fails[1][256] = 0x0;				  ref_fails[2][256] = 0x0;
ref_fails[0][257] = 0x0;				 ref_fails[1][257] = 0x0;				  ref_fails[2][257] = 0x0;
ref_fails[0][258] = 0x0;				 ref_fails[1][258] = 0x0;				  ref_fails[2][258] = 0x0;
ref_fails[0][259] = 0x0;				 ref_fails[1][259] = 0x0;				  ref_fails[2][259] = 0x0;
ref_fails[0][260] = 0x0;				 ref_fails[1][260] = 0x0;				  ref_fails[2][260] = 0x0;
ref_fails[0][261] = 0x0;				 ref_fails[1][261] = 0x0;				  ref_fails[2][261] = 0x0;
ref_fails[0][262] = 0x0;				 ref_fails[1][262] = 0x0;				  ref_fails[2][262] = 0x0;
ref_fails[0][263] = 0x0;				 ref_fails[1][263] = 0x0;				  ref_fails[2][263] = 0x0;
ref_fails[0][264] = 0x0;				 ref_fails[1][264] = 0x0;				  ref_fails[2][264] = 0x0;
ref_fails[0][265] = 0x0;				 ref_fails[1][265] = 0x0;				  ref_fails[2][265] = 0x0;
ref_fails[0][266] = 0x0;				 ref_fails[1][266] = 0x0;				  ref_fails[2][266] = 0x0;
ref_fails[0][267] = 0x0;				 ref_fails[1][267] = 0x0;				  ref_fails[2][267] = 0x0;
ref_fails[0][268] = 0x0;				 ref_fails[1][268] = 0x0;				  ref_fails[2][268] = 0x0;
ref_fails[0][269] = 0x0;				 ref_fails[1][269] = 0x0;				  ref_fails[2][269] = 0x0;
ref_fails[0][270] = 0x0;				 ref_fails[1][270] = 0x0;				  ref_fails[2][270] = 0x0;
ref_fails[0][271] = 0x0;				 ref_fails[1][271] = 0x0;				  ref_fails[2][271] = 0x0;
ref_fails[0][272] = 0x0;				 ref_fails[1][272] = 0x0;				  ref_fails[2][272] = 0x0;
ref_fails[0][273] = 0x0;				 ref_fails[1][273] = 0x0;				  ref_fails[2][273] = 0x0;
ref_fails[0][274] = 0x0;				 ref_fails[1][274] = 0x0;				  ref_fails[2][274] = 0x0;
ref_fails[0][275] = 0x0;				 ref_fails[1][275] = 0x0;				  ref_fails[2][275] = 0x0;
ref_fails[0][276] = 0x0;				 ref_fails[1][276] = 0x0;				  ref_fails[2][276] = 0x0;
ref_fails[0][277] = 0x0;				 ref_fails[1][277] = 0x0;				  ref_fails[2][277] = 0x0;
ref_fails[0][278] = 0x0;				 ref_fails[1][278] = 0x0;				  ref_fails[2][278] = 0x0;
ref_fails[0][279] = 0x0;				 ref_fails[1][279] = 0x0;				  ref_fails[2][279] = 0x0;
ref_fails[0][280] = 0x0;				 ref_fails[1][280] = 0x0;				  ref_fails[2][280] = 0x0;
ref_fails[0][281] = 0x0;				 ref_fails[1][281] = 0x0;				  ref_fails[2][281] = 0x0;
ref_fails[0][282] = 0x0;				 ref_fails[1][282] = 0x0;				  ref_fails[2][282] = 0x0;
ref_fails[0][283] = 0x0;				 ref_fails[1][283] = 0x0;				  ref_fails[2][283] = 0x0;
ref_fails[0][284] = 0x0;				 ref_fails[1][284] = 0x0;				  ref_fails[2][284] = 0x0;
ref_fails[0][285] = 0x0;				 ref_fails[1][285] = 0x0;				  ref_fails[2][285] = 0x0;
ref_fails[0][286] = 0x0;				 ref_fails[1][286] = 0x0;				  ref_fails[2][286] = 0x0;
ref_fails[0][287] = 0x0;				 ref_fails[1][287] = 0x0;				  ref_fails[2][287] = 0x0;
ref_fails[0][288] = 0x0;				 ref_fails[1][288] = 0x0;				  ref_fails[2][288] = 0x0;
ref_fails[0][289] = 0x0;				 ref_fails[1][289] = 0x0;				  ref_fails[2][289] = 0x0;
ref_fails[0][290] = 0x0;				 ref_fails[1][290] = 0x0;				  ref_fails[2][290] = 0x0;
ref_fails[0][291] = 0x0;				 ref_fails[1][291] = 0x0;				  ref_fails[2][291] = 0x0;
ref_fails[0][292] = 0x0;				 ref_fails[1][292] = 0x0;				  ref_fails[2][292] = 0x0;
ref_fails[0][293] = 0x0;				 ref_fails[1][293] = 0x0;				  ref_fails[2][293] = 0x0;
ref_fails[0][294] = 0x0;				 ref_fails[1][294] = 0x0;				  ref_fails[2][294] = 0x0;
ref_fails[0][295] = 0x0;				 ref_fails[1][295] = 0x0;				  ref_fails[2][295] = 0x0;
ref_fails[0][296] = 0x0;				 ref_fails[1][296] = 0x0;				  ref_fails[2][296] = 0x0;
ref_fails[0][297] = 0x0;				 ref_fails[1][297] = 0x0;				  ref_fails[2][297] = 0x0;
ref_fails[0][298] = 0x0;				 ref_fails[1][298] = 0x0;				  ref_fails[2][298] = 0x0;
ref_fails[0][299] = 0x0;				 ref_fails[1][299] = 0x0;				  ref_fails[2][299] = 0x0;
ref_fails[0][300] = 0x0;				 ref_fails[1][300] = 0x0;				  ref_fails[2][300] = 0x0;
ref_fails[0][301] = 0x0;				 ref_fails[1][301] = 0x0;				  ref_fails[2][301] = 0x0;
ref_fails[0][302] = 0x0;				 ref_fails[1][302] = 0x0;				  ref_fails[2][302] = 0x0;
ref_fails[0][303] = 0x0;				 ref_fails[1][303] = 0x0;				  ref_fails[2][303] = 0x0;
ref_fails[0][304] = 0x0;				 ref_fails[1][304] = 0x0;				  ref_fails[2][304] = 0x0;
ref_fails[0][305] = 0x0;				 ref_fails[1][305] = 0x0;				  ref_fails[2][305] = 0x0;
ref_fails[0][306] = 0x0;				 ref_fails[1][306] = 0x0;				  ref_fails[2][306] = 0x0;
ref_fails[0][307] = 0x0;				 ref_fails[1][307] = 0x0;				  ref_fails[2][307] = 0x0;
ref_fails[0][308] = 0x0;				 ref_fails[1][308] = 0x0;				  ref_fails[2][308] = 0x0;
ref_fails[0][309] = 0x0;				 ref_fails[1][309] = 0x0;				  ref_fails[2][309] = 0x0;
ref_fails[0][310] = 0x0;				 ref_fails[1][310] = 0x0;				  ref_fails[2][310] = 0x0;
ref_fails[0][311] = 0x0;				 ref_fails[1][311] = 0x0;				  ref_fails[2][311] = 0x0;
ref_fails[0][312] = 0x0;				 ref_fails[1][312] = 0x0;				  ref_fails[2][312] = 0x0;
ref_fails[0][313] = 0x0;				 ref_fails[1][313] = 0x0;				  ref_fails[2][313] = 0x0;
ref_fails[0][314] = 0x0;				 ref_fails[1][314] = 0x0;				  ref_fails[2][314] = 0x0;
ref_fails[0][315] = 0x0;				 ref_fails[1][315] = 0x0;				  ref_fails[2][315] = 0x0;
ref_fails[0][316] = 0x0;				 ref_fails[1][316] = 0x0;				  ref_fails[2][316] = 0x0;
ref_fails[0][317] = 0x0;				 ref_fails[1][317] = 0x0;				  ref_fails[2][317] = 0x0;
ref_fails[0][318] = 0x0;				 ref_fails[1][318] = 0x0;				  ref_fails[2][318] = 0x0;
ref_fails[0][319] = 0x0;				 ref_fails[1][319] = 0x0;				  ref_fails[2][319] = 0x0;
ref_fails[0][320] = 0x0;				 ref_fails[1][320] = 0x0;				  ref_fails[2][320] = 0x0;
ref_fails[0][321] = 0x0;				 ref_fails[1][321] = 0x0;				  ref_fails[2][321] = 0x0;
ref_fails[0][322] = 0x0;				 ref_fails[1][322] = 0x0;				  ref_fails[2][322] = 0x0;
ref_fails[0][323] = 0x0;				 ref_fails[1][323] = 0x0;				  ref_fails[2][323] = 0x0;
ref_fails[0][324] = 0x0;				 ref_fails[1][324] = 0x0;				  ref_fails[2][324] = 0x0;
ref_fails[0][325] = 0x0;				 ref_fails[1][325] = 0x0;				  ref_fails[2][325] = 0x0;
ref_fails[0][326] = 0x0;				 ref_fails[1][326] = 0x0;				  ref_fails[2][326] = 0x0;
ref_fails[0][327] = 0x0;				 ref_fails[1][327] = 0x0;				  ref_fails[2][327] = 0x0;
ref_fails[0][328] = 0x0;				 ref_fails[1][328] = 0x0;				  ref_fails[2][328] = 0x0;
ref_fails[0][329] = 0x0;				 ref_fails[1][329] = 0x0;				  ref_fails[2][329] = 0x0;
ref_fails[0][330] = 0x0;				 ref_fails[1][330] = 0x0;				  ref_fails[2][330] = 0x0;
ref_fails[0][331] = 0x0;				 ref_fails[1][331] = 0x0;				  ref_fails[2][331] = 0x0;
ref_fails[0][332] = 0x0;				 ref_fails[1][332] = 0x0;				  ref_fails[2][332] = 0x0;
ref_fails[0][333] = 0x0;				 ref_fails[1][333] = 0x0;				  ref_fails[2][333] = 0x0;
ref_fails[0][334] = 0x0;				 ref_fails[1][334] = 0x0;				  ref_fails[2][334] = 0x0;
ref_fails[0][335] = 0x0;				 ref_fails[1][335] = 0x0;				  ref_fails[2][335] = 0x0;
ref_fails[0][336] = 0x0;				 ref_fails[1][336] = 0x0;				  ref_fails[2][336] = 0x0;
ref_fails[0][337] = 0x0;				 ref_fails[1][337] = 0x0;				  ref_fails[2][337] = 0x0;
ref_fails[0][338] = 0x0;				 ref_fails[1][338] = 0x0;				  ref_fails[2][338] = 0x0;
ref_fails[0][339] = 0x0;				 ref_fails[1][339] = 0x0;				  ref_fails[2][339] = 0x0;
ref_fails[0][340] = 0x0;				 ref_fails[1][340] = 0x0;				  ref_fails[2][340] = 0x0;
ref_fails[0][341] = 0x0;				 ref_fails[1][341] = 0x0;				  ref_fails[2][341] = 0x0;
ref_fails[0][342] = 0x0;				 ref_fails[1][342] = 0x0;				  ref_fails[2][342] = 0x0;
ref_fails[0][343] = 0x0;				 ref_fails[1][343] = 0x0;				  ref_fails[2][343] = 0x0;
ref_fails[0][344] = 0x0;				 ref_fails[1][344] = 0x0;				  ref_fails[2][344] = 0x0;
ref_fails[0][345] = 0x0;				 ref_fails[1][345] = 0x0;				  ref_fails[2][345] = 0x0;
ref_fails[0][346] = 0x0;				 ref_fails[1][346] = 0x0;				  ref_fails[2][346] = 0x0;
ref_fails[0][347] = 0x0;				 ref_fails[1][347] = 0x0;				  ref_fails[2][347] = 0x0;
ref_fails[0][348] = 0x0;				 ref_fails[1][348] = 0x0;				  ref_fails[2][348] = 0x0;
ref_fails[0][349] = 0x0;				 ref_fails[1][349] = 0x0;				  ref_fails[2][349] = 0x0;
ref_fails[0][350] = 0x0;				 ref_fails[1][350] = 0x0;				  ref_fails[2][350] = 0x0;
ref_fails[0][351] = 0x0;				 ref_fails[1][351] = 0x0;				  ref_fails[2][351] = 0x0;
ref_fails[0][352] = 0x0;				 ref_fails[1][352] = 0x0;				  ref_fails[2][352] = 0x0;
ref_fails[0][353] = 0x0;				 ref_fails[1][353] = 0x0;				  ref_fails[2][353] = 0x0;
ref_fails[0][354] = 0x0;				 ref_fails[1][354] = 0x0;				  ref_fails[2][354] = 0x0;
ref_fails[0][355] = 0x0;				 ref_fails[1][355] = 0x0;				  ref_fails[2][355] = 0x0;
ref_fails[0][356] = 0x0;				 ref_fails[1][356] = 0x0;				  ref_fails[2][356] = 0x0;
ref_fails[0][357] = 0x0;				 ref_fails[1][357] = 0x0;				  ref_fails[2][357] = 0x0;
ref_fails[0][358] = 0x0;				 ref_fails[1][358] = 0x0;				  ref_fails[2][358] = 0x0;
ref_fails[0][359] = 0x0;				 ref_fails[1][359] = 0x0;				  ref_fails[2][359] = 0x0;
ref_fails[0][360] = 0x0;				 ref_fails[1][360] = 0x0;				  ref_fails[2][360] = 0x0;
ref_fails[0][361] = 0x0;				 ref_fails[1][361] = 0x0;				  ref_fails[2][361] = 0x0;
ref_fails[0][362] = 0x0;				 ref_fails[1][362] = 0x0;				  ref_fails[2][362] = 0x0;
ref_fails[0][363] = 0x0;				 ref_fails[1][363] = 0x0;				  ref_fails[2][363] = 0x0;
ref_fails[0][364] = 0x0;				 ref_fails[1][364] = 0x0;				  ref_fails[2][364] = 0x0;
ref_fails[0][365] = 0x0;				 ref_fails[1][365] = 0x0;				  ref_fails[2][365] = 0x0;
ref_fails[0][366] = 0x0;				 ref_fails[1][366] = 0x0;				  ref_fails[2][366] = 0x8000;
ref_fails[0][367] = 0x0;				 ref_fails[1][367] = 0x0;				  ref_fails[2][367] = 0x4000;
ref_fails[0][368] = 0x0;				 ref_fails[1][368] = 0x0;				  ref_fails[2][368] = 0x2000;
ref_fails[0][369] = 0x0;				 ref_fails[1][369] = 0x0;				  ref_fails[2][369] = 0x1000;
ref_fails[0][370] = 0x0;				 ref_fails[1][370] = 0x0;				  ref_fails[2][370] = 0x800;
ref_fails[0][371] = 0x0;				 ref_fails[1][371] = 0x0;				  ref_fails[2][371] = 0x400;
ref_fails[0][372] = 0x0;				 ref_fails[1][372] = 0x0;				  ref_fails[2][372] = 0x200;
ref_fails[0][373] = 0x0;				 ref_fails[1][373] = 0x0;				  ref_fails[2][373] = 0x100;
ref_fails[0][374] = 0x0;				 ref_fails[1][374] = 0x0;				  ref_fails[2][374] = 0x80;
ref_fails[0][375] = 0x0;				 ref_fails[1][375] = 0x0;				  ref_fails[2][375] = 0x40;
ref_fails[0][376] = 0x0;				 ref_fails[1][376] = 0x0;				  ref_fails[2][376] = 0x20;
ref_fails[0][377] = 0x0;				 ref_fails[1][377] = 0x0;				  ref_fails[2][377] = 0x10;
ref_fails[0][378] = 0x0;				 ref_fails[1][378] = 0x0;				  ref_fails[2][378] = 0x8;
ref_fails[0][379] = 0x0;				 ref_fails[1][379] = 0x0;				  ref_fails[2][379] = 0x4;
ref_fails[0][380] = 0x0;				 ref_fails[1][380] = 0x0;				  ref_fails[2][380] = 0x2;
ref_fails[0][381] = 0x0;				 ref_fails[1][381] = 0x0;				  ref_fails[2][381] = 0x1;
ref_fails[0][382] = 0x0;				 ref_fails[1][382] = 0x0;				  ref_fails[2][382] = 0x0;
ref_fails[0][383] = 0x0;				 ref_fails[1][383] = 0x0;				  ref_fails[2][383] = 0x0;
ref_fails[0][384] = 0x0;				 ref_fails[1][384] = 0x0;				  ref_fails[2][384] = 0x0;
ref_fails[0][385] = 0x0;				 ref_fails[1][385] = 0x0;				  ref_fails[2][385] = 0x0;
ref_fails[0][386] = 0x0;				 ref_fails[1][386] = 0x0;				  ref_fails[2][386] = 0x0;
ref_fails[0][387] = 0x0;				 ref_fails[1][387] = 0x0;				  ref_fails[2][387] = 0x0;
ref_fails[0][388] = 0x0;				 ref_fails[1][388] = 0x0;				  ref_fails[2][388] = 0x8000;
ref_fails[0][389] = 0x0;				 ref_fails[1][389] = 0x0;				  ref_fails[2][389] = 0x4000;
ref_fails[0][390] = 0x0;				 ref_fails[1][390] = 0x0;				  ref_fails[2][390] = 0x2000;
ref_fails[0][391] = 0x0;				 ref_fails[1][391] = 0x0;				  ref_fails[2][391] = 0x1000;
ref_fails[0][392] = 0x0;				 ref_fails[1][392] = 0x0;				  ref_fails[2][392] = 0x800;
ref_fails[0][393] = 0x0;				 ref_fails[1][393] = 0x0;				  ref_fails[2][393] = 0x400;
ref_fails[0][394] = 0x0;				 ref_fails[1][394] = 0x0;				  ref_fails[2][394] = 0x200;
ref_fails[0][395] = 0x0;				 ref_fails[1][395] = 0x0;				  ref_fails[2][395] = 0x100;
ref_fails[0][396] = 0x0;				 ref_fails[1][396] = 0x0;				  ref_fails[2][396] = 0x80;
ref_fails[0][397] = 0x0;				 ref_fails[1][397] = 0x0;				  ref_fails[2][397] = 0x40;
ref_fails[0][398] = 0x0;				 ref_fails[1][398] = 0x0;				  ref_fails[2][398] = 0x20;
ref_fails[0][399] = 0x0;				 ref_fails[1][399] = 0x0;				  ref_fails[2][399] = 0x10;
ref_fails[0][400] = 0x0;				 ref_fails[1][400] = 0x0;				  ref_fails[2][400] = 0x8;
ref_fails[0][401] = 0x0;				 ref_fails[1][401] = 0x0;				  ref_fails[2][401] = 0x4;
ref_fails[0][402] = 0x0;				 ref_fails[1][402] = 0x0;				  ref_fails[2][402] = 0x2;
ref_fails[0][403] = 0x0;				 ref_fails[1][403] = 0x0;				  ref_fails[2][403] = 0x1;
ref_fails[0][404] = 0x0;				 ref_fails[1][404] = 0x0;				  ref_fails[2][404] = 0x0;
ref_fails[0][405] = 0x0;				 ref_fails[1][405] = 0x0;				  ref_fails[2][405] = 0x0;
ref_fails[0][406] = 0x0;				 ref_fails[1][406] = 0x0;				  ref_fails[2][406] = 0x0;
ref_fails[0][407] = 0x0;				 ref_fails[1][407] = 0x0;				  ref_fails[2][407] = 0x0;
ref_fails[0][408] = 0x0;				 ref_fails[1][408] = 0x0;				  ref_fails[2][408] = 0x0;
ref_fails[0][409] = 0x0;				 ref_fails[1][409] = 0x0;				  ref_fails[2][409] = 0x0;
ref_fails[0][410] = 0x0;				 ref_fails[1][410] = 0x0;				  ref_fails[2][410] = 0x1;
ref_fails[0][411] = 0x0;				 ref_fails[1][411] = 0x0;				  ref_fails[2][411] = 0x2;
ref_fails[0][412] = 0x0;				 ref_fails[1][412] = 0x0;				  ref_fails[2][412] = 0x4;
ref_fails[0][413] = 0x0;				 ref_fails[1][413] = 0x0;				  ref_fails[2][413] = 0x8;
ref_fails[0][414] = 0x0;				 ref_fails[1][414] = 0x0;				  ref_fails[2][414] = 0x10;
ref_fails[0][415] = 0x0;				 ref_fails[1][415] = 0x0;				  ref_fails[2][415] = 0x20;
ref_fails[0][416] = 0x0;				 ref_fails[1][416] = 0x0;				  ref_fails[2][416] = 0x40;
ref_fails[0][417] = 0x0;				 ref_fails[1][417] = 0x0;				  ref_fails[2][417] = 0x80;
ref_fails[0][418] = 0x0;				 ref_fails[1][418] = 0x0;				  ref_fails[2][418] = 0x100;
ref_fails[0][419] = 0x0;				 ref_fails[1][419] = 0x0;				  ref_fails[2][419] = 0x200;
ref_fails[0][420] = 0x0;				 ref_fails[1][420] = 0x0;				  ref_fails[2][420] = 0x400;
ref_fails[0][421] = 0x0;				 ref_fails[1][421] = 0x0;				  ref_fails[2][421] = 0x800;
ref_fails[0][422] = 0x0;				 ref_fails[1][422] = 0x0;				  ref_fails[2][422] = 0x1000;
ref_fails[0][423] = 0x0;				 ref_fails[1][423] = 0x0;				  ref_fails[2][423] = 0x2000;
ref_fails[0][424] = 0x0;				 ref_fails[1][424] = 0x0;				  ref_fails[2][424] = 0x4000;
ref_fails[0][425] = 0x0;				 ref_fails[1][425] = 0x0;				  ref_fails[2][425] = 0x8000;
ref_fails[0][426] = 0x0;				 ref_fails[1][426] = 0x0;				  ref_fails[2][426] = 0x0;
ref_fails[0][427] = 0x0;				 ref_fails[1][427] = 0x0;				  ref_fails[2][427] = 0x0;
ref_fails[0][428] = 0x0;				 ref_fails[1][428] = 0x0;				  ref_fails[2][428] = 0x0;
ref_fails[0][429] = 0x0;				 ref_fails[1][429] = 0x0;				  ref_fails[2][429] = 0x0;
ref_fails[0][430] = 0x0;				 ref_fails[1][430] = 0x0;				  ref_fails[2][430] = 0x0;
ref_fails[0][431] = 0x0;				 ref_fails[1][431] = 0x0;				  ref_fails[2][431] = 0x0;
ref_fails[0][432] = 0x0;				 ref_fails[1][432] = 0x0;				  ref_fails[2][432] = 0x1;
ref_fails[0][433] = 0x0;				 ref_fails[1][433] = 0x0;				  ref_fails[2][433] = 0x2;
ref_fails[0][434] = 0x0;				 ref_fails[1][434] = 0x0;				  ref_fails[2][434] = 0x4;
ref_fails[0][435] = 0x0;				 ref_fails[1][435] = 0x0;				  ref_fails[2][435] = 0x8;
ref_fails[0][436] = 0x0;				 ref_fails[1][436] = 0x0;				  ref_fails[2][436] = 0x10;
ref_fails[0][437] = 0x0;				 ref_fails[1][437] = 0x0;				  ref_fails[2][437] = 0x20;
ref_fails[0][438] = 0x0;				 ref_fails[1][438] = 0x0;				  ref_fails[2][438] = 0x40;
ref_fails[0][439] = 0x0;				 ref_fails[1][439] = 0x0;				  ref_fails[2][439] = 0x80;
ref_fails[0][440] = 0x0;				 ref_fails[1][440] = 0x0;				  ref_fails[2][440] = 0x100;
ref_fails[0][441] = 0x0;				 ref_fails[1][441] = 0x0;				  ref_fails[2][441] = 0x200;
ref_fails[0][442] = 0x0;				 ref_fails[1][442] = 0x0;				  ref_fails[2][442] = 0x400;
ref_fails[0][443] = 0x0;				 ref_fails[1][443] = 0x0;				  ref_fails[2][443] = 0x800;
ref_fails[0][444] = 0x80000000;		 ref_fails[1][444] = 0x0;				  ref_fails[2][444] = 0x1000;
ref_fails[0][445] = 0x40000000;		 ref_fails[1][445] = 0x0;				  ref_fails[2][445] = 0x2000;
ref_fails[0][446] = 0x20000000;		 ref_fails[1][446] = 0x0;				  ref_fails[2][446] = 0x4000;
ref_fails[0][447] = 0x10000000;		 ref_fails[1][447] = 0x0;				  ref_fails[2][447] = 0x8000;
ref_fails[0][448] = 0x8000000;		 ref_fails[1][448] = 0x0;				  ref_fails[2][448] = 0x0;
ref_fails[0][449] = 0x4000000;		 ref_fails[1][449] = 0x0;				  ref_fails[2][449] = 0x0;
ref_fails[0][450] = 0x2000000;		 ref_fails[1][450] = 0x0;				  ref_fails[2][450] = 0x0;
ref_fails[0][451] = 0x1000000;		 ref_fails[1][451] = 0x0;				  ref_fails[2][451] = 0x0;
ref_fails[0][452] = 0x800000; 		 ref_fails[1][452] = 0x0;				  ref_fails[2][452] = 0x0;
ref_fails[0][453] = 0x400000; 		 ref_fails[1][453] = 0x0;				  ref_fails[2][453] = 0x0;
ref_fails[0][454] = 0x200000; 		 ref_fails[1][454] = 0x0;				  ref_fails[2][454] = 0x0;
ref_fails[0][455] = 0x100000; 		 ref_fails[1][455] = 0x0;				  ref_fails[2][455] = 0x0;
ref_fails[0][456] = 0x80000;			 ref_fails[1][456] = 0x0;				  ref_fails[2][456] = 0x0;
ref_fails[0][457] = 0x40000;			 ref_fails[1][457] = 0x0;				  ref_fails[2][457] = 0x0;
ref_fails[0][458] = 0x20000;			 ref_fails[1][458] = 0x0;				  ref_fails[2][458] = 0x0;
ref_fails[0][459] = 0x10000;			 ref_fails[1][459] = 0x0;				  ref_fails[2][459] = 0x0;
ref_fails[0][460] = 0x8000;			 ref_fails[1][460] = 0x0;				  ref_fails[2][460] = 0x0;
ref_fails[0][461] = 0x4000;			 ref_fails[1][461] = 0x0;				  ref_fails[2][461] = 0x0;
ref_fails[0][462] = 0x2000;			 ref_fails[1][462] = 0x0;				  ref_fails[2][462] = 0x0;
ref_fails[0][463] = 0x1000;			 ref_fails[1][463] = 0x0;				  ref_fails[2][463] = 0x0;
ref_fails[0][464] = 0x800; 			 ref_fails[1][464] = 0x0;				  ref_fails[2][464] = 0x0;
ref_fails[0][465] = 0x400; 			 ref_fails[1][465] = 0x0;				  ref_fails[2][465] = 0x0;
ref_fails[0][466] = 0x200; 			 ref_fails[1][466] = 0x0;				  ref_fails[2][466] = 0x0;
ref_fails[0][467] = 0x100; 			 ref_fails[1][467] = 0x0;				  ref_fails[2][467] = 0x0;
ref_fails[0][468] = 0x0;				 ref_fails[1][468] = 0x80000000; 	  ref_fails[2][468] = 0x0;
ref_fails[0][469] = 0x0;				 ref_fails[1][469] = 0x40000000; 	  ref_fails[2][469] = 0x0;
ref_fails[0][470] = 0x0;				 ref_fails[1][470] = 0x20000000; 	  ref_fails[2][470] = 0x0;
ref_fails[0][471] = 0x0;				 ref_fails[1][471] = 0x10000000; 	  ref_fails[2][471] = 0x0;
ref_fails[0][472] = 0x0;				 ref_fails[1][472] = 0x8000000;		  ref_fails[2][472] = 0x0;
ref_fails[0][473] = 0x0;				 ref_fails[1][473] = 0x4000000;		  ref_fails[2][473] = 0x0;
ref_fails[0][474] = 0x0;				 ref_fails[1][474] = 0x2000000;		  ref_fails[2][474] = 0x0;
ref_fails[0][475] = 0x0;				 ref_fails[1][475] = 0x1000000;		  ref_fails[2][475] = 0x0;
ref_fails[0][476] = 0x0;				 ref_fails[1][476] = 0x800000;		  ref_fails[2][476] = 0x0;
ref_fails[0][477] = 0x0;				 ref_fails[1][477] = 0x400000;		  ref_fails[2][477] = 0x0;
ref_fails[0][478] = 0x0;				 ref_fails[1][478] = 0x200000;		  ref_fails[2][478] = 0x0;
ref_fails[0][479] = 0x0;				 ref_fails[1][479] = 0x100000;		  ref_fails[2][479] = 0x0;
ref_fails[0][480] = 0x0;				 ref_fails[1][480] = 0x80000; 		  ref_fails[2][480] = 0x0;
ref_fails[0][481] = 0x0;				 ref_fails[1][481] = 0x40000; 		  ref_fails[2][481] = 0x0;
ref_fails[0][482] = 0x0;				 ref_fails[1][482] = 0x20000; 		  ref_fails[2][482] = 0x0;
ref_fails[0][483] = 0x0;				 ref_fails[1][483] = 0x10000; 		  ref_fails[2][483] = 0x0;
ref_fails[0][484] = 0x0;				 ref_fails[1][484] = 0x8000;			  ref_fails[2][484] = 0x0;
ref_fails[0][485] = 0x0;				 ref_fails[1][485] = 0x4000;			  ref_fails[2][485] = 0x0;
ref_fails[0][486] = 0x0;				 ref_fails[1][486] = 0x2000;			  ref_fails[2][486] = 0x0;
ref_fails[0][487] = 0x0;				 ref_fails[1][487] = 0x1000;			  ref_fails[2][487] = 0x0;
ref_fails[0][488] = 0x0;				 ref_fails[1][488] = 0x800;			  ref_fails[2][488] = 0x0;
ref_fails[0][489] = 0x0;				 ref_fails[1][489] = 0x400;			  ref_fails[2][489] = 0x0;
ref_fails[0][490] = 0x0;				 ref_fails[1][490] = 0x200;			  ref_fails[2][490] = 0x0;
ref_fails[0][491] = 0x0;				 ref_fails[1][491] = 0x100;			  ref_fails[2][491] = 0x0;
ref_fails[0][492] = 0x0;				 ref_fails[1][492] = 0x0;				  ref_fails[2][492] = 0x0;
ref_fails[0][493] = 0x0;				 ref_fails[1][493] = 0x0;				  ref_fails[2][493] = 0x0;
ref_fails[0][494] = 0x0;				 ref_fails[1][494] = 0x0;				  ref_fails[2][494] = 0x0;
ref_fails[0][495] = 0x0;				 ref_fails[1][495] = 0x0;				  ref_fails[2][495] = 0x0;
ref_fails[0][496] = 0x0;				 ref_fails[1][496] = 0x0;				  ref_fails[2][496] = 0x0;
ref_fails[0][497] = 0x0;				 ref_fails[1][497] = 0x0;				  ref_fails[2][497] = 0x0;
ref_fails[0][498] = 0x80000000;		 ref_fails[1][498] = 0x0;				  ref_fails[2][498] = 0x0;
ref_fails[0][499] = 0x40000000;		 ref_fails[1][499] = 0x0;				  ref_fails[2][499] = 0x0;
ref_fails[0][500] = 0x20000000;		 ref_fails[1][500] = 0x0;				  ref_fails[2][500] = 0x0;
ref_fails[0][501] = 0x10000000;		 ref_fails[1][501] = 0x0;				  ref_fails[2][501] = 0x0;
ref_fails[0][502] = 0x8000000;		 ref_fails[1][502] = 0x0;				  ref_fails[2][502] = 0x0;
ref_fails[0][503] = 0x4000000;		 ref_fails[1][503] = 0x0;				  ref_fails[2][503] = 0x0;
ref_fails[0][504] = 0x2000000;		 ref_fails[1][504] = 0x0;				  ref_fails[2][504] = 0x0;
ref_fails[0][505] = 0x1000000;		 ref_fails[1][505] = 0x0;				  ref_fails[2][505] = 0x0;
ref_fails[0][506] = 0x800000; 		 ref_fails[1][506] = 0x0;				  ref_fails[2][506] = 0x0;
ref_fails[0][507] = 0x400000; 		 ref_fails[1][507] = 0x0;				  ref_fails[2][507] = 0x0;
ref_fails[0][508] = 0x200000; 		 ref_fails[1][508] = 0x0;				  ref_fails[2][508] = 0x0;
ref_fails[0][509] = 0x100000; 		 ref_fails[1][509] = 0x0;				  ref_fails[2][509] = 0x0;
ref_fails[0][510] = 0x80000;			 ref_fails[1][510] = 0x0;				  ref_fails[2][510] = 0x0;
ref_fails[0][511] = 0x40000;			 ref_fails[1][511] = 0x0;				  ref_fails[2][511] = 0x0;
ref_fails[0][512] = 0x20000;			 ref_fails[1][512] = 0x0;				  ref_fails[2][512] = 0x0;
ref_fails[0][513] = 0x10000;			 ref_fails[1][513] = 0x0;				  ref_fails[2][513] = 0x0;
ref_fails[0][514] = 0x8000;			 ref_fails[1][514] = 0x0;				  ref_fails[2][514] = 0x0;
ref_fails[0][515] = 0x4000;			 ref_fails[1][515] = 0x0;				  ref_fails[2][515] = 0x0;
ref_fails[0][516] = 0x2000;			 ref_fails[1][516] = 0x0;				  ref_fails[2][516] = 0x0;
ref_fails[0][517] = 0x1000;			 ref_fails[1][517] = 0x0;				  ref_fails[2][517] = 0x0;
ref_fails[0][518] = 0x800; 			 ref_fails[1][518] = 0x0;				  ref_fails[2][518] = 0x0;
ref_fails[0][519] = 0x400; 			 ref_fails[1][519] = 0x0;				  ref_fails[2][519] = 0x0;
ref_fails[0][520] = 0x200; 			 ref_fails[1][520] = 0x0;				  ref_fails[2][520] = 0x0;
ref_fails[0][521] = 0x100; 			 ref_fails[1][521] = 0x0;				  ref_fails[2][521] = 0x0;
ref_fails[0][522] = 0x0;				 ref_fails[1][522] = 0x80000000; 	  ref_fails[2][522] = 0x0;
ref_fails[0][523] = 0x0;				 ref_fails[1][523] = 0x40000000; 	  ref_fails[2][523] = 0x0;
ref_fails[0][524] = 0x0;				 ref_fails[1][524] = 0x20000000; 	  ref_fails[2][524] = 0x0;
ref_fails[0][525] = 0x0;				 ref_fails[1][525] = 0x10000000; 	  ref_fails[2][525] = 0x0;
ref_fails[0][526] = 0x0;				 ref_fails[1][526] = 0x8000000;		  ref_fails[2][526] = 0x0;
ref_fails[0][527] = 0x0;				 ref_fails[1][527] = 0x4000000;		  ref_fails[2][527] = 0x0;
ref_fails[0][528] = 0x0;				 ref_fails[1][528] = 0x2000000;		  ref_fails[2][528] = 0x0;
ref_fails[0][529] = 0x0;				 ref_fails[1][529] = 0x1000000;		  ref_fails[2][529] = 0x0;
ref_fails[0][530] = 0x0;				 ref_fails[1][530] = 0x800000;		  ref_fails[2][530] = 0x0;
ref_fails[0][531] = 0x0;				 ref_fails[1][531] = 0x400000;		  ref_fails[2][531] = 0x0;
ref_fails[0][532] = 0x0;				 ref_fails[1][532] = 0x200000;		  ref_fails[2][532] = 0x0;
ref_fails[0][533] = 0x0;				 ref_fails[1][533] = 0x100000;		  ref_fails[2][533] = 0x0;
ref_fails[0][534] = 0x0;				 ref_fails[1][534] = 0x80000; 		  ref_fails[2][534] = 0x0;
ref_fails[0][535] = 0x0;				 ref_fails[1][535] = 0x40000; 		  ref_fails[2][535] = 0x0;
ref_fails[0][536] = 0x0;				 ref_fails[1][536] = 0x20000; 		  ref_fails[2][536] = 0x0;
ref_fails[0][537] = 0x0;				 ref_fails[1][537] = 0x10000; 		  ref_fails[2][537] = 0x0;
ref_fails[0][538] = 0x0;				 ref_fails[1][538] = 0x8000;			  ref_fails[2][538] = 0x0;
ref_fails[0][539] = 0x0;				 ref_fails[1][539] = 0x4000;			  ref_fails[2][539] = 0x0;
ref_fails[0][540] = 0x0;				 ref_fails[1][540] = 0x2000;			  ref_fails[2][540] = 0x0;
ref_fails[0][541] = 0x0;				 ref_fails[1][541] = 0x1000;			  ref_fails[2][541] = 0x0;
ref_fails[0][542] = 0x0;				 ref_fails[1][542] = 0x800;		       ref_fails[2][542] = 0x0;
ref_fails[0][543] = 0x0;				 ref_fails[1][543] = 0x400;		
ref_fails[0][544] = 0x0;				 ref_fails[1][544] = 0x200;
ref_fails[0][545] = 0x0;				 ref_fails[1][545] = 0x100;
ref_fails[0][546] = 0x0;				 ref_fails[1][546] = 0x0;
ref_fails[0][547] = 0x0;				 ref_fails[1][547] = 0x0;
ref_fails[0][548] = 0x0;				 ref_fails[1][548] = 0x0;
ref_fails[0][549] = 0x0;				 ref_fails[1][549] = 0x0;
ref_fails[0][550] = 0x0;				 ref_fails[1][550] = 0x0;
ref_fails[0][551] = 0x0;				 ref_fails[1][551] = 0x0;
ref_fails[0][552] = 0x80000000;		 ref_fails[1][552] = 0x0;
ref_fails[0][553] = 0x40000000;		 ref_fails[1][553] = 0x0;
ref_fails[0][554] = 0x20000000;		 ref_fails[1][554] = 0x0;
ref_fails[0][555] = 0x10000000;		 ref_fails[1][555] = 0x0;
ref_fails[0][556] = 0x8000000;		 ref_fails[1][556] = 0x0;
ref_fails[0][557] = 0x4000000;		 ref_fails[1][557] = 0x0;
ref_fails[0][558] = 0x2000000;		 ref_fails[1][558] = 0x0;
ref_fails[0][559] = 0x1000000;		 ref_fails[1][559] = 0x0;
ref_fails[0][560] = 0x800000; 		 ref_fails[1][560] = 0x0;
ref_fails[0][561] = 0x400000; 		 ref_fails[1][561] = 0x0;
ref_fails[0][562] = 0x200000; 		 ref_fails[1][562] = 0x0;
ref_fails[0][563] = 0x100000; 		 ref_fails[1][563] = 0x0;
ref_fails[0][564] = 0x80000;			 ref_fails[1][564] = 0x0;
ref_fails[0][565] = 0x40000;			 ref_fails[1][565] = 0x0;
ref_fails[0][566] = 0x20000;			 ref_fails[1][566] = 0x0;
ref_fails[0][567] = 0x10000;			 ref_fails[1][567] = 0x0;
ref_fails[0][568] = 0x8000;			 ref_fails[1][568] = 0x0;
ref_fails[0][569] = 0x4000;			 ref_fails[1][569] = 0x0;
ref_fails[0][570] = 0x2000;			 ref_fails[1][570] = 0x0;
ref_fails[0][571] = 0x1000;			 ref_fails[1][571] = 0x0;
ref_fails[0][572] = 0x800; 			 ref_fails[1][572] = 0x0;
ref_fails[0][573] = 0x400; 			 ref_fails[1][573] = 0x0;
ref_fails[0][574] = 0x200; 			 ref_fails[1][574] = 0x0;
ref_fails[0][575] = 0x100; 			 ref_fails[1][575] = 0x0;
ref_fails[0][576] = 0x0;				 ref_fails[1][576] = 0x80000000;
ref_fails[0][577] = 0x0;				 ref_fails[1][577] = 0x40000000;
ref_fails[0][578] = 0x0;				 ref_fails[1][578] = 0x20000000;
ref_fails[0][579] = 0x0;				 ref_fails[1][579] = 0x10000000;
ref_fails[0][580] = 0x0;				 ref_fails[1][580] = 0x8000000;
ref_fails[0][581] = 0x0;				 ref_fails[1][581] = 0x4000000;
ref_fails[0][582] = 0x0;				 ref_fails[1][582] = 0x2000000;
ref_fails[0][583] = 0x0;				 ref_fails[1][583] = 0x1000000;
ref_fails[0][584] = 0x0;				 ref_fails[1][584] = 0x800000;
ref_fails[0][585] = 0x0;				 ref_fails[1][585] = 0x400000;
ref_fails[0][586] = 0x0;				 ref_fails[1][586] = 0x200000;
ref_fails[0][587] = 0x0;				 ref_fails[1][587] = 0x100000;
ref_fails[0][588] = 0x0;				 ref_fails[1][588] = 0x80000;
ref_fails[0][589] = 0x0;				 ref_fails[1][589] = 0x40000;
ref_fails[0][590] = 0x0;				 ref_fails[1][590] = 0x20000;
ref_fails[0][591] = 0x0;				 ref_fails[1][591] = 0x10000;
ref_fails[0][592] = 0x0;				 ref_fails[1][592] = 0x8000;
ref_fails[0][593] = 0x0;				 ref_fails[1][593] = 0x4000;
ref_fails[0][594] = 0x0;				 ref_fails[1][594] = 0x2000;
ref_fails[0][595] = 0x0;				 ref_fails[1][595] = 0x1000;
ref_fails[0][596] = 0x0;				 ref_fails[1][596] = 0x800;
ref_fails[0][597] = 0x0;				 ref_fails[1][597] = 0x400;
ref_fails[0][598] = 0x0;				 ref_fails[1][598] = 0x200;
ref_fails[0][599] = 0x0;				 ref_fails[1][599] = 0x100;
ref_fails[0][600] = 0x0;				 ref_fails[1][600] = 0x0;
ref_fails[0][601] = 0x0;				 ref_fails[1][601] = 0x0;
ref_fails[0][602] = 0x0;				 ref_fails[1][602] = 0x0;
ref_fails[0][603] = 0x0;				 ref_fails[1][603] = 0x0;
ref_fails[0][604] = 0x0;				 ref_fails[1][604] = 0x0;
ref_fails[0][605] = 0x0;				 ref_fails[1][605] = 0x0;
ref_fails[0][606] = 0x80000000;		 ref_fails[1][606] = 0x0;
ref_fails[0][607] = 0x40000000;		 ref_fails[1][607] = 0x0;
ref_fails[0][608] = 0x20000000;		 ref_fails[1][608] = 0x0;
ref_fails[0][609] = 0x10000000;		 ref_fails[1][609] = 0x0;
ref_fails[0][610] = 0x8000000;		 ref_fails[1][610] = 0x0;
ref_fails[0][611] = 0x4000000;		 ref_fails[1][611] = 0x0;
ref_fails[0][612] = 0x2000000;		 ref_fails[1][612] = 0x0;
ref_fails[0][613] = 0x1000000;		 ref_fails[1][613] = 0x0;
ref_fails[0][614] = 0x800000; 		 ref_fails[1][614] = 0x0;
ref_fails[0][615] = 0x400000; 		 ref_fails[1][615] = 0x0;
ref_fails[0][616] = 0x200000; 		 ref_fails[1][616] = 0x0;
ref_fails[0][617] = 0x100000; 		 ref_fails[1][617] = 0x0;
ref_fails[0][618] = 0x80000;			 ref_fails[1][618] = 0x0;
ref_fails[0][619] = 0x40000;			 ref_fails[1][619] = 0x0;
ref_fails[0][620] = 0x20000;			 ref_fails[1][620] = 0x0;
ref_fails[0][621] = 0x10000;			 ref_fails[1][621] = 0x0;
ref_fails[0][622] = 0x8000;			 ref_fails[1][622] = 0x0;
ref_fails[0][623] = 0x4000;			 ref_fails[1][623] = 0x0;
ref_fails[0][624] = 0x2000;			 ref_fails[1][624] = 0x0;
ref_fails[0][625] = 0x1000;			 ref_fails[1][625] = 0x0;
ref_fails[0][626] = 0x800; 			 ref_fails[1][626] = 0x0;
ref_fails[0][627] = 0x400; 			 ref_fails[1][627] = 0x0;
ref_fails[0][628] = 0x200; 			 ref_fails[1][628] = 0x0;
ref_fails[0][629] = 0x100; 			 ref_fails[1][629] = 0x0;
ref_fails[0][630] = 0x0;				 ref_fails[1][630] = 0x80000000;
ref_fails[0][631] = 0x0;				 ref_fails[1][631] = 0x40000000;
ref_fails[0][632] = 0x0;				 ref_fails[1][632] = 0x20000000;
ref_fails[0][633] = 0x0;				 ref_fails[1][633] = 0x10000000;
ref_fails[0][634] = 0x0;				 ref_fails[1][634] = 0x8000000;
ref_fails[0][635] = 0x0;				 ref_fails[1][635] = 0x4000000;
ref_fails[0][636] = 0x0;				 ref_fails[1][636] = 0x2000000;
ref_fails[0][637] = 0x0;				 ref_fails[1][637] = 0x1000000;
ref_fails[0][638] = 0x0;				 ref_fails[1][638] = 0x800000;
ref_fails[0][639] = 0x0;				 ref_fails[1][639] = 0x400000;
ref_fails[0][640] = 0x0;				 ref_fails[1][640] = 0x200000;
ref_fails[0][641] = 0x0;				 ref_fails[1][641] = 0x100000;
ref_fails[0][642] = 0x0;				 ref_fails[1][642] = 0x80000;
ref_fails[0][643] = 0x0;				 ref_fails[1][643] = 0x40000;
ref_fails[0][644] = 0x0;				 ref_fails[1][644] = 0x20000;
ref_fails[0][645] = 0x0;				 ref_fails[1][645] = 0x10000;
ref_fails[0][646] = 0x0;				 ref_fails[1][646] = 0x8000;
ref_fails[0][647] = 0x0;				 ref_fails[1][647] = 0x4000;
ref_fails[0][648] = 0x0;				 ref_fails[1][648] = 0x2000;
ref_fails[0][649] = 0x0;				 ref_fails[1][649] = 0x1000;
ref_fails[0][650] = 0x0;				 ref_fails[1][650] = 0x800;
ref_fails[0][651] = 0x0;				 ref_fails[1][651] = 0x400;
ref_fails[0][652] = 0x0;				 ref_fails[1][652] = 0x200;
ref_fails[0][653] = 0x0;				 ref_fails[1][653] = 0x100;
ref_fails[0][654] = 0x0;				 ref_fails[1][654] = 0x0;
ref_fails[0][655] = 0x0;				 ref_fails[1][655] = 0x0;
ref_fails[0][656] = 0x0;				 ref_fails[1][656] = 0x0;
ref_fails[0][657] = 0x0;				 ref_fails[1][657] = 0x0;
ref_fails[0][658] = 0x0;				 ref_fails[1][658] = 0x0;
ref_fails[0][659] = 0x0;				 ref_fails[1][659] = 0x0;
ref_fails[0][660] = 0x80000000;		 ref_fails[1][660] = 0x0;
ref_fails[0][661] = 0x40000000;		 ref_fails[1][661] = 0x0;
ref_fails[0][662] = 0x20000000;		 ref_fails[1][662] = 0x0;
ref_fails[0][663] = 0x10000000;		 ref_fails[1][663] = 0x0;
ref_fails[0][664] = 0x8000000;		 ref_fails[1][664] = 0x0;
ref_fails[0][665] = 0x4000000;		 ref_fails[1][665] = 0x0;
ref_fails[0][666] = 0x2000000;		 ref_fails[1][666] = 0x0;
ref_fails[0][667] = 0x1000000;		 ref_fails[1][667] = 0x0;
ref_fails[0][668] = 0x800000; 		 ref_fails[1][668] = 0x0;
ref_fails[0][669] = 0x400000; 		 ref_fails[1][669] = 0x0;
ref_fails[0][670] = 0x200000; 		 ref_fails[1][670] = 0x0;
ref_fails[0][671] = 0x100000; 		 ref_fails[1][671] = 0x0;
ref_fails[0][672] = 0x80000;			 ref_fails[1][672] = 0x0;
ref_fails[0][673] = 0x40000;			 ref_fails[1][673] = 0x0;
ref_fails[0][674] = 0x20000;			 ref_fails[1][674] = 0x0;
ref_fails[0][675] = 0x10000;			 ref_fails[1][675] = 0x0;
ref_fails[0][676] = 0x8000;			 ref_fails[1][676] = 0x0;
ref_fails[0][677] = 0x4000;			 ref_fails[1][677] = 0x0;
ref_fails[0][678] = 0x2000;			 ref_fails[1][678] = 0x0;
ref_fails[0][679] = 0x1000;			 ref_fails[1][679] = 0x0;
ref_fails[0][680] = 0x800; 			 ref_fails[1][680] = 0x0;
ref_fails[0][681] = 0x400; 			 ref_fails[1][681] = 0x0;
ref_fails[0][682] = 0x200; 			 ref_fails[1][682] = 0x0;
ref_fails[0][683] = 0x100; 			 ref_fails[1][683] = 0x0;
ref_fails[0][684] = 0x0;				 ref_fails[1][684] = 0x80000000;
ref_fails[0][685] = 0x0;				 ref_fails[1][685] = 0x40000000;
ref_fails[0][686] = 0x0;				 ref_fails[1][686] = 0x20000000;
ref_fails[0][687] = 0x0;				 ref_fails[1][687] = 0x10000000;
ref_fails[0][688] = 0x0;				 ref_fails[1][688] = 0x8000000;
ref_fails[0][689] = 0x0;				 ref_fails[1][689] = 0x4000000;
ref_fails[0][690] = 0x0;				 ref_fails[1][690] = 0x2000000;
ref_fails[0][691] = 0x0;				 ref_fails[1][691] = 0x1000000;
ref_fails[0][692] = 0x0;				 ref_fails[1][692] = 0x800000;
ref_fails[0][693] = 0x0;				 ref_fails[1][693] = 0x400000;
ref_fails[0][694] = 0x0;				 ref_fails[1][694] = 0x200000;
ref_fails[0][695] = 0x0;				 ref_fails[1][695] = 0x100000;
ref_fails[0][696] = 0x0;				 ref_fails[1][696] = 0x80000;
ref_fails[0][697] = 0x0;				 ref_fails[1][697] = 0x40000;
ref_fails[0][698] = 0x0;				 ref_fails[1][698] = 0x20000;
ref_fails[0][699] = 0x0;				 ref_fails[1][699] = 0x10000;
ref_fails[0][700] = 0x0;				 ref_fails[1][700] = 0x8000;
ref_fails[0][701] = 0x0;				 ref_fails[1][701] = 0x4000;
ref_fails[0][702] = 0x0;				 ref_fails[1][702] = 0x2000;
ref_fails[0][703] = 0x0;				 ref_fails[1][703] = 0x1000;
ref_fails[0][704] = 0x0;				 ref_fails[1][704] = 0x800;
ref_fails[0][705] = 0x0;				 ref_fails[1][705] = 0x400;
ref_fails[0][706] = 0x0;				 ref_fails[1][706] = 0x200;
ref_fails[0][707] = 0x0;				 ref_fails[1][707] = 0x100;
ref_fails[0][708] = 0x0;				 ref_fails[1][708] = 0x0;
ref_fails[0][709] = 0x0;				 ref_fails[1][709] = 0x0;
ref_fails[0][710] = 0x0;				 ref_fails[1][710] = 0x0;
ref_fails[0][711] = 0x0;				 ref_fails[1][711] = 0x0;
ref_fails[0][712] = 0x0;				 ref_fails[1][712] = 0x0;
ref_fails[0][713] = 0x0;				 ref_fails[1][713] = 0x0;
ref_fails[0][714] = 0x80000000;		 ref_fails[1][714] = 0x0;
ref_fails[0][715] = 0x40000000;		 ref_fails[1][715] = 0x0;
ref_fails[0][716] = 0x20000000;		 ref_fails[1][716] = 0x0;
ref_fails[0][717] = 0x10000000;		 ref_fails[1][717] = 0x0;
ref_fails[0][718] = 0x8000000;		 ref_fails[1][718] = 0x0;
ref_fails[0][719] = 0x4000000;		 ref_fails[1][719] = 0x0;
ref_fails[0][720] = 0x2000000;		 ref_fails[1][720] = 0x0;
ref_fails[0][721] = 0x1000000;		 ref_fails[1][721] = 0x0;
ref_fails[0][722] = 0x800000; 		 ref_fails[1][722] = 0x0;
ref_fails[0][723] = 0x400000; 		 ref_fails[1][723] = 0x0;
ref_fails[0][724] = 0x200000; 		 ref_fails[1][724] = 0x0;
ref_fails[0][725] = 0x100000; 		 ref_fails[1][725] = 0x0;
ref_fails[0][726] = 0x80000;			 ref_fails[1][726] = 0x0;
ref_fails[0][727] = 0x40000;			 ref_fails[1][727] = 0x0;
ref_fails[0][728] = 0x20000;			 ref_fails[1][728] = 0x0;
ref_fails[0][729] = 0x10000;			 ref_fails[1][729] = 0x0;
ref_fails[0][730] = 0x8000;			 ref_fails[1][730] = 0x0;
ref_fails[0][731] = 0x4000;			 ref_fails[1][731] = 0x0;
ref_fails[0][732] = 0x2000;			 ref_fails[1][732] = 0x0;
ref_fails[0][733] = 0x1000;			 ref_fails[1][733] = 0x0;
ref_fails[0][734] = 0x800; 			 ref_fails[1][734] = 0x0;
ref_fails[0][735] = 0x400; 			 ref_fails[1][735] = 0x0;
ref_fails[0][736] = 0x200; 			 ref_fails[1][736] = 0x0;
ref_fails[0][737] = 0x100; 			 ref_fails[1][737] = 0x0;
ref_fails[0][738] = 0x0;				 ref_fails[1][738] = 0x80000000;
ref_fails[0][739] = 0x0;				 ref_fails[1][739] = 0x40000000;
ref_fails[0][740] = 0x0;				 ref_fails[1][740] = 0x20000000;
ref_fails[0][741] = 0x0;				 ref_fails[1][741] = 0x10000000;
ref_fails[0][742] = 0x0;				 ref_fails[1][742] = 0x8000000;
ref_fails[0][743] = 0x0;				 ref_fails[1][743] = 0x4000000;
ref_fails[0][744] = 0x0;				 ref_fails[1][744] = 0x2000000;
ref_fails[0][745] = 0x0;				 ref_fails[1][745] = 0x1000000;
ref_fails[0][746] = 0x0;				 ref_fails[1][746] = 0x800000;
ref_fails[0][747] = 0x0;				 ref_fails[1][747] = 0x400000;
ref_fails[0][748] = 0x0;				 ref_fails[1][748] = 0x200000;
ref_fails[0][749] = 0x0;				 ref_fails[1][749] = 0x100000;
ref_fails[0][750] = 0x0;				 ref_fails[1][750] = 0x80000;
ref_fails[0][751] = 0x0;				 ref_fails[1][751] = 0x40000;
ref_fails[0][752] = 0x0;				 ref_fails[1][752] = 0x20000;
ref_fails[0][753] = 0x0;				 ref_fails[1][753] = 0x10000;
ref_fails[0][754] = 0x0;				 ref_fails[1][754] = 0x8000;
ref_fails[0][755] = 0x0;				 ref_fails[1][755] = 0x4000;
ref_fails[0][756] = 0x0;				 ref_fails[1][756] = 0x2000;
ref_fails[0][757] = 0x0;				 ref_fails[1][757] = 0x1000;
ref_fails[0][758] = 0x0;				 ref_fails[1][758] = 0x800;
ref_fails[0][759] = 0x0;				 ref_fails[1][759] = 0x400;
ref_fails[0][760] = 0x0;				 ref_fails[1][760] = 0x200;
ref_fails[0][761] = 0x0;				 ref_fails[1][761] = 0x100;
ref_fails[0][762] = 0x0;				 ref_fails[1][762] = 0x0;
ref_fails[0][763] = 0x0;				 ref_fails[1][763] = 0x0;
ref_fails[0][764] = 0x0;				 ref_fails[1][764] = 0x0;
ref_fails[0][765] = 0x0;				 ref_fails[1][765] = 0x0;
ref_fails[0][766] = 0x0;				 ref_fails[1][766] = 0x0;
ref_fails[0][767] = 0x0;				 ref_fails[1][767] = 0x0;
ref_fails[0][768] = 0x0;				 ref_fails[1][768] = 0x100;
ref_fails[0][769] = 0x0;				 ref_fails[1][769] = 0x200;
ref_fails[0][770] = 0x0;				 ref_fails[1][770] = 0x400;
ref_fails[0][771] = 0x0;				 ref_fails[1][771] = 0x800;
ref_fails[0][772] = 0x0;				 ref_fails[1][772] = 0x1000;
ref_fails[0][773] = 0x0;				 ref_fails[1][773] = 0x2000;
ref_fails[0][774] = 0x0;				 ref_fails[1][774] = 0x4000;
ref_fails[0][775] = 0x0;				 ref_fails[1][775] = 0x8000;
ref_fails[0][776] = 0x0;				 ref_fails[1][776] = 0x10000;
ref_fails[0][777] = 0x0;				 ref_fails[1][777] = 0x20000;
ref_fails[0][778] = 0x0;				 ref_fails[1][778] = 0x40000;
ref_fails[0][779] = 0x0;				 ref_fails[1][779] = 0x80000;
ref_fails[0][780] = 0x0;				 ref_fails[1][780] = 0x100000;
ref_fails[0][781] = 0x0;				 ref_fails[1][781] = 0x200000;
ref_fails[0][782] = 0x0;				 ref_fails[1][782] = 0x400000;
ref_fails[0][783] = 0x0;				 ref_fails[1][783] = 0x800000;
ref_fails[0][784] = 0x0;				 ref_fails[1][784] = 0x1000000;
ref_fails[0][785] = 0x0;				 ref_fails[1][785] = 0x2000000;
ref_fails[0][786] = 0x0;				 ref_fails[1][786] = 0x4000000;
ref_fails[0][787] = 0x0;				 ref_fails[1][787] = 0x8000000;
ref_fails[0][788] = 0x0;				 ref_fails[1][788] = 0x10000000;
ref_fails[0][789] = 0x0;				 ref_fails[1][789] = 0x20000000;
ref_fails[0][790] = 0x0;				 ref_fails[1][790] = 0x40000000;
ref_fails[0][791] = 0x0;				 ref_fails[1][791] = 0x80000000;
ref_fails[0][792] = 0x100; 			 ref_fails[1][792] = 0x0;
ref_fails[0][793] = 0x200; 			 ref_fails[1][793] = 0x0;
ref_fails[0][794] = 0x400; 			 ref_fails[1][794] = 0x0;
ref_fails[0][795] = 0x800; 			 ref_fails[1][795] = 0x0;
ref_fails[0][796] = 0x1000;			 ref_fails[1][796] = 0x0;
ref_fails[0][797] = 0x2000;			 ref_fails[1][797] = 0x0;
ref_fails[0][798] = 0x4000;			 ref_fails[1][798] = 0x0;
ref_fails[0][799] = 0x8000;			 ref_fails[1][799] = 0x0;
ref_fails[0][800] = 0x10000;			 ref_fails[1][800] = 0x0;
ref_fails[0][801] = 0x20000;			 ref_fails[1][801] = 0x0;
ref_fails[0][802] = 0x40000;			 ref_fails[1][802] = 0x0;
ref_fails[0][803] = 0x80000;			 ref_fails[1][803] = 0x0;
ref_fails[0][804] = 0x100000; 		 ref_fails[1][804] = 0x0;
ref_fails[0][805] = 0x200000; 		 ref_fails[1][805] = 0x0;
ref_fails[0][806] = 0x400000; 		 ref_fails[1][806] = 0x0;
ref_fails[0][807] = 0x800000; 		 ref_fails[1][807] = 0x0;
ref_fails[0][808] = 0x1000000;		 ref_fails[1][808] = 0x0;
ref_fails[0][809] = 0x2000000;		 ref_fails[1][809] = 0x0;
ref_fails[0][810] = 0x4000000;		 ref_fails[1][810] = 0x0;
ref_fails[0][811] = 0x8000000;		 ref_fails[1][811] = 0x0;
ref_fails[0][812] = 0x10000000;		 ref_fails[1][812] = 0x0;
ref_fails[0][813] = 0x20000000;		 ref_fails[1][813] = 0x0;
ref_fails[0][814] = 0x40000000;		 ref_fails[1][814] = 0x0;
ref_fails[0][815] = 0x80000000;		 ref_fails[1][815] = 0x0;
ref_fails[0][816] = 0x0;				 ref_fails[1][816] = 0x0;
ref_fails[0][817] = 0x0;				 ref_fails[1][817] = 0x0;
ref_fails[0][818] = 0x0;				 ref_fails[1][818] = 0x0;
ref_fails[0][819] = 0x0;				 ref_fails[1][819] = 0x0;
ref_fails[0][820] = 0x0;				 ref_fails[1][820] = 0x0;
ref_fails[0][821] = 0x0;				 ref_fails[1][821] = 0x0;
ref_fails[0][822] = 0x0;				 ref_fails[1][822] = 0x100;
ref_fails[0][823] = 0x0;				 ref_fails[1][823] = 0x200;
ref_fails[0][824] = 0x0;				 ref_fails[1][824] = 0x400;
ref_fails[0][825] = 0x0;				 ref_fails[1][825] = 0x800;
ref_fails[0][826] = 0x0;				 ref_fails[1][826] = 0x1000;
ref_fails[0][827] = 0x0;				 ref_fails[1][827] = 0x2000;
ref_fails[0][828] = 0x0;				 ref_fails[1][828] = 0x4000;
ref_fails[0][829] = 0x0;				 ref_fails[1][829] = 0x8000;
ref_fails[0][830] = 0x0;				 ref_fails[1][830] = 0x10000;
ref_fails[0][831] = 0x0;				 ref_fails[1][831] = 0x20000;
ref_fails[0][832] = 0x0;				 ref_fails[1][832] = 0x40000;
ref_fails[0][833] = 0x0;				 ref_fails[1][833] = 0x80000;
ref_fails[0][834] = 0x0;				 ref_fails[1][834] = 0x100000;
ref_fails[0][835] = 0x0;				 ref_fails[1][835] = 0x200000;
ref_fails[0][836] = 0x0;				 ref_fails[1][836] = 0x400000;
ref_fails[0][837] = 0x0;				 ref_fails[1][837] = 0x800000;
ref_fails[0][838] = 0x0;				 ref_fails[1][838] = 0x1000000;
ref_fails[0][839] = 0x0;				 ref_fails[1][839] = 0x2000000;
ref_fails[0][840] = 0x0;				 ref_fails[1][840] = 0x4000000;
ref_fails[0][841] = 0x0;				 ref_fails[1][841] = 0x8000000;
ref_fails[0][842] = 0x0;				 ref_fails[1][842] = 0x10000000;
ref_fails[0][843] = 0x0;				 ref_fails[1][843] = 0x20000000;
ref_fails[0][844] = 0x0;				 ref_fails[1][844] = 0x40000000;
ref_fails[0][845] = 0x0;				 ref_fails[1][845] = 0x80000000;
ref_fails[0][846] = 0x100; 			 ref_fails[1][846] = 0x0;
ref_fails[0][847] = 0x200; 			 ref_fails[1][847] = 0x0;
ref_fails[0][848] = 0x400; 			 ref_fails[1][848] = 0x0;
ref_fails[0][849] = 0x800; 			 ref_fails[1][849] = 0x0;
ref_fails[0][850] = 0x1000;			 ref_fails[1][850] = 0x0;
ref_fails[0][851] = 0x2000;			 ref_fails[1][851] = 0x0;
ref_fails[0][852] = 0x4000;			 ref_fails[1][852] = 0x0;
ref_fails[0][853] = 0x8000;			 ref_fails[1][853] = 0x0;
ref_fails[0][854] = 0x10000;			 ref_fails[1][854] = 0x0;
ref_fails[0][855] = 0x20000;			 ref_fails[1][855] = 0x0;
ref_fails[0][856] = 0x40000;			 ref_fails[1][856] = 0x0;
ref_fails[0][857] = 0x80000;			 ref_fails[1][857] = 0x0;
ref_fails[0][858] = 0x100000; 		 ref_fails[1][858] = 0x0;
ref_fails[0][859] = 0x200000; 		 ref_fails[1][859] = 0x0;
ref_fails[0][860] = 0x400000; 		 ref_fails[1][860] = 0x0;
ref_fails[0][861] = 0x800000; 		 ref_fails[1][861] = 0x0;
ref_fails[0][862] = 0x1000000;		 ref_fails[1][862] = 0x0;
ref_fails[0][863] = 0x2000000;		 ref_fails[1][863] = 0x0;
ref_fails[0][864] = 0x4000000;		 ref_fails[1][864] = 0x0;
ref_fails[0][865] = 0x8000000;		 ref_fails[1][865] = 0x0;
ref_fails[0][866] = 0x10000000;		 ref_fails[1][866] = 0x0;
ref_fails[0][867] = 0x20000000;		 ref_fails[1][867] = 0x0;
ref_fails[0][868] = 0x40000000;		 ref_fails[1][868] = 0x0;
ref_fails[0][869] = 0x80000000;		 ref_fails[1][869] = 0x0;
ref_fails[0][870] = 0x0;				 ref_fails[1][870] = 0x0;
ref_fails[0][871] = 0x0;				 ref_fails[1][871] = 0x0;
ref_fails[0][872] = 0x0;				 ref_fails[1][872] = 0x0;
ref_fails[0][873] = 0x0;				 ref_fails[1][873] = 0x0;
ref_fails[0][874] = 0x0;				 ref_fails[1][874] = 0x0;
ref_fails[0][875] = 0x0;				 ref_fails[1][875] = 0x0;
ref_fails[0][876] = 0x0;				 ref_fails[1][876] = 0x100;
ref_fails[0][877] = 0x0;				 ref_fails[1][877] = 0x200;
ref_fails[0][878] = 0x0;				 ref_fails[1][878] = 0x400;
ref_fails[0][879] = 0x0;				 ref_fails[1][879] = 0x800;
ref_fails[0][880] = 0x0;				 ref_fails[1][880] = 0x1000;
ref_fails[0][881] = 0x0;				 ref_fails[1][881] = 0x2000;
ref_fails[0][882] = 0x0;				 ref_fails[1][882] = 0x4000;
ref_fails[0][883] = 0x0;				 ref_fails[1][883] = 0x8000;
ref_fails[0][884] = 0x0;				 ref_fails[1][884] = 0x10000;
ref_fails[0][885] = 0x0;				 ref_fails[1][885] = 0x20000;
ref_fails[0][886] = 0x0;				 ref_fails[1][886] = 0x40000;
ref_fails[0][887] = 0x0;				 ref_fails[1][887] = 0x80000;
ref_fails[0][888] = 0x0;				 ref_fails[1][888] = 0x100000;
ref_fails[0][889] = 0x0;				 ref_fails[1][889] = 0x200000;
ref_fails[0][890] = 0x0;				 ref_fails[1][890] = 0x400000;
ref_fails[0][891] = 0x0;				 ref_fails[1][891] = 0x800000;
ref_fails[0][892] = 0x0;				 ref_fails[1][892] = 0x1000000;
ref_fails[0][893] = 0x0;				 ref_fails[1][893] = 0x2000000;
ref_fails[0][894] = 0x0;				 ref_fails[1][894] = 0x4000000;
ref_fails[0][895] = 0x0;				 ref_fails[1][895] = 0x8000000;
ref_fails[0][896] = 0x0;				 ref_fails[1][896] = 0x10000000;
ref_fails[0][897] = 0x0;				 ref_fails[1][897] = 0x20000000;
ref_fails[0][898] = 0x0;				 ref_fails[1][898] = 0x40000000;
ref_fails[0][899] = 0x0;				 ref_fails[1][899] = 0x80000000;
ref_fails[0][900] = 0x100; 			 ref_fails[1][900] = 0x0;
ref_fails[0][901] = 0x200; 			 ref_fails[1][901] = 0x0;
ref_fails[0][902] = 0x400; 			 ref_fails[1][902] = 0x0;
ref_fails[0][903] = 0x800; 			 ref_fails[1][903] = 0x0;
ref_fails[0][904] = 0x1000;			 ref_fails[1][904] = 0x0;
ref_fails[0][905] = 0x2000;			 ref_fails[1][905] = 0x0;
ref_fails[0][906] = 0x4000;			 ref_fails[1][906] = 0x0;
ref_fails[0][907] = 0x8000;			 ref_fails[1][907] = 0x0;
ref_fails[0][908] = 0x10000;			 ref_fails[1][908] = 0x0;
ref_fails[0][909] = 0x20000;			 ref_fails[1][909] = 0x0;
ref_fails[0][910] = 0x40000;			 ref_fails[1][910] = 0x0;
ref_fails[0][911] = 0x80000;			 ref_fails[1][911] = 0x0;
ref_fails[0][912] = 0x100000; 		 ref_fails[1][912] = 0x0;
ref_fails[0][913] = 0x200000; 		 ref_fails[1][913] = 0x0;
ref_fails[0][914] = 0x400000; 		 ref_fails[1][914] = 0x0;
ref_fails[0][915] = 0x800000; 		 ref_fails[1][915] = 0x0;
ref_fails[0][916] = 0x1000000;		 ref_fails[1][916] = 0x0;
ref_fails[0][917] = 0x2000000;		 ref_fails[1][917] = 0x0;
ref_fails[0][918] = 0x4000000;		 ref_fails[1][918] = 0x0;
ref_fails[0][919] = 0x8000000;		 ref_fails[1][919] = 0x0;
ref_fails[0][920] = 0x10000000;		 ref_fails[1][920] = 0x0;
ref_fails[0][921] = 0x20000000;		 ref_fails[1][921] = 0x0;
ref_fails[0][922] = 0x40000000;		 ref_fails[1][922] = 0x0;
ref_fails[0][923] = 0x80000000;		 ref_fails[1][923] = 0x0;
ref_fails[0][924] = 0x0;				 ref_fails[1][924] = 0x0;
ref_fails[0][925] = 0x0;				 ref_fails[1][925] = 0x0;
ref_fails[0][926] = 0x0;				 ref_fails[1][926] = 0x0;
ref_fails[0][927] = 0x0;				 ref_fails[1][927] = 0x0;
ref_fails[0][928] = 0x0;				 ref_fails[1][928] = 0x0;
ref_fails[0][929] = 0x0;				 ref_fails[1][929] = 0x0;
ref_fails[0][930] = 0x0;				 ref_fails[1][930] = 0x100;
ref_fails[0][931] = 0x0;				 ref_fails[1][931] = 0x200;
ref_fails[0][932] = 0x0;				 ref_fails[1][932] = 0x400;
ref_fails[0][933] = 0x0;				 ref_fails[1][933] = 0x800;
ref_fails[0][934] = 0x0;				 ref_fails[1][934] = 0x1000;
ref_fails[0][935] = 0x0;				 ref_fails[1][935] = 0x2000;
ref_fails[0][936] = 0x0;				 ref_fails[1][936] = 0x4000;
ref_fails[0][937] = 0x0;				 ref_fails[1][937] = 0x8000;
ref_fails[0][938] = 0x0;				 ref_fails[1][938] = 0x10000;
ref_fails[0][939] = 0x0;				 ref_fails[1][939] = 0x20000;
ref_fails[0][940] = 0x0;				 ref_fails[1][940] = 0x40000;
ref_fails[0][941] = 0x0;				 ref_fails[1][941] = 0x80000;
ref_fails[0][942] = 0x0;				 ref_fails[1][942] = 0x100000;
ref_fails[0][943] = 0x0;				 ref_fails[1][943] = 0x200000;
ref_fails[0][944] = 0x0;				 ref_fails[1][944] = 0x400000;
ref_fails[0][945] = 0x0;				 ref_fails[1][945] = 0x800000;
ref_fails[0][946] = 0x0;				 ref_fails[1][946] = 0x1000000;
ref_fails[0][947] = 0x0;				 ref_fails[1][947] = 0x2000000;
ref_fails[0][948] = 0x0;				 ref_fails[1][948] = 0x4000000;
ref_fails[0][949] = 0x0;				 ref_fails[1][949] = 0x8000000;
ref_fails[0][950] = 0x0;				 ref_fails[1][950] = 0x10000000;
ref_fails[0][951] = 0x0;				 ref_fails[1][951] = 0x20000000;
ref_fails[0][952] = 0x0;				 ref_fails[1][952] = 0x40000000;
ref_fails[0][953] = 0x0;				 ref_fails[1][953] = 0x80000000;
ref_fails[0][954] = 0x100; 			 ref_fails[1][954] = 0x0;
ref_fails[0][955] = 0x200; 			 ref_fails[1][955] = 0x0;
ref_fails[0][956] = 0x400; 			 ref_fails[1][956] = 0x0;
ref_fails[0][957] = 0x800; 			 ref_fails[1][957] = 0x0;
ref_fails[0][958] = 0x1000;			 ref_fails[1][958] = 0x0;
ref_fails[0][959] = 0x2000;			 ref_fails[1][959] = 0x0;
ref_fails[0][960] = 0x4000;			 ref_fails[1][960] = 0x0;
ref_fails[0][961] = 0x8000;			 ref_fails[1][961] = 0x0;
ref_fails[0][962] = 0x10000;			 ref_fails[1][962] = 0x0;
ref_fails[0][963] = 0x20000;			 ref_fails[1][963] = 0x0;
ref_fails[0][964] = 0x40000;			 ref_fails[1][964] = 0x0;
ref_fails[0][965] = 0x80000;			 ref_fails[1][965] = 0x0;
ref_fails[0][966] = 0x100000; 		 ref_fails[1][966] = 0x0;
ref_fails[0][967] = 0x200000; 		 ref_fails[1][967] = 0x0;
ref_fails[0][968] = 0x400000; 		 ref_fails[1][968] = 0x0;
ref_fails[0][969] = 0x800000; 		 ref_fails[1][969] = 0x0;
ref_fails[0][970] = 0x1000000;		 ref_fails[1][970] = 0x0;
ref_fails[0][971] = 0x2000000;		 ref_fails[1][971] = 0x0;
ref_fails[0][972] = 0x4000000;		 ref_fails[1][972] = 0x0;
ref_fails[0][973] = 0x8000000;		 ref_fails[1][973] = 0x0;
ref_fails[0][974] = 0x10000000;		 ref_fails[1][974] = 0x0;
ref_fails[0][975] = 0x20000000;		 ref_fails[1][975] = 0x0;
ref_fails[0][976] = 0x40000000;		 ref_fails[1][976] = 0x0;
ref_fails[0][977] = 0x80000000;		 ref_fails[1][977] = 0x0;
ref_fails[0][978] = 0x0;				 ref_fails[1][978] = 0x0;
ref_fails[0][979] = 0x0;				 ref_fails[1][979] = 0x0;
ref_fails[0][980] = 0x0;				 ref_fails[1][980] = 0x0;
ref_fails[0][981] = 0x0;				 ref_fails[1][981] = 0x0;
ref_fails[0][982] = 0x0;				 ref_fails[1][982] = 0x0;
ref_fails[0][983] = 0x0;				 ref_fails[1][983] = 0x0;
ref_fails[0][984] = 0x0;				 ref_fails[1][984] = 0x100;
ref_fails[0][985] = 0x0;				 ref_fails[1][985] = 0x200;
ref_fails[0][986] = 0x0;				 ref_fails[1][986] = 0x400;
ref_fails[0][987] = 0x0;				 ref_fails[1][987] = 0x800;
ref_fails[0][988] = 0x0;				 ref_fails[1][988] = 0x1000;
ref_fails[0][989] = 0x0;				 ref_fails[1][989] = 0x2000;
ref_fails[0][990] = 0x0;				 ref_fails[1][990] = 0x4000;
ref_fails[0][991] = 0x0;				 ref_fails[1][991] = 0x8000;
ref_fails[0][992] = 0x0;				 ref_fails[1][992] = 0x10000;
ref_fails[0][993] = 0x0;				 ref_fails[1][993] = 0x20000;
ref_fails[0][994] = 0x0;				 ref_fails[1][994] = 0x40000;
ref_fails[0][995] = 0x0;				 ref_fails[1][995] = 0x80000;
ref_fails[0][996] = 0x0;				 ref_fails[1][996] = 0x100000;
ref_fails[0][997] = 0x0;				 ref_fails[1][997] = 0x200000;
ref_fails[0][998] = 0x0;				 ref_fails[1][998] = 0x400000;
ref_fails[0][999] = 0x0;				 ref_fails[1][999] = 0x800000;
ref_fails[0][1000] = 0x0;				 ref_fails[1][1000] = 0x1000000;
ref_fails[0][1001] = 0x0;				 ref_fails[1][1001] = 0x2000000;
ref_fails[0][1002] = 0x0;				 ref_fails[1][1002] = 0x4000000;
ref_fails[0][1003] = 0x0;				 ref_fails[1][1003] = 0x8000000;
ref_fails[0][1004] = 0x0;				 ref_fails[1][1004] = 0x10000000;
ref_fails[0][1005] = 0x0;				 ref_fails[1][1005] = 0x20000000;
ref_fails[0][1006] = 0x0;				 ref_fails[1][1006] = 0x40000000;
ref_fails[0][1007] = 0x0;				 ref_fails[1][1007] = 0x80000000;
ref_fails[0][1008] = 0x100;			 ref_fails[1][1008] = 0x0;
ref_fails[0][1009] = 0x200;			 ref_fails[1][1009] = 0x0;
ref_fails[0][1010] = 0x400;			 ref_fails[1][1010] = 0x0;
ref_fails[0][1011] = 0x800;			 ref_fails[1][1011] = 0x0;
ref_fails[0][1012] = 0x1000;			 ref_fails[1][1012] = 0x0;
ref_fails[0][1013] = 0x2000;			 ref_fails[1][1013] = 0x0;
ref_fails[0][1014] = 0x4000;			 ref_fails[1][1014] = 0x0;
ref_fails[0][1015] = 0x8000;			 ref_fails[1][1015] = 0x0;
ref_fails[0][1016] = 0x10000; 		 ref_fails[1][1016] = 0x0;
ref_fails[0][1017] = 0x20000; 		 ref_fails[1][1017] = 0x0;
ref_fails[0][1018] = 0x40000; 		 ref_fails[1][1018] = 0x0;
ref_fails[0][1019] = 0x80000; 		 ref_fails[1][1019] = 0x0;
ref_fails[0][1020] = 0x100000;		 ref_fails[1][1020] = 0x0;
ref_fails[0][1021] = 0x200000;		 ref_fails[1][1021] = 0x0;
ref_fails[0][1022] = 0x400000;		 ref_fails[1][1022] = 0x0;
ref_fails[0][1023] = 0x800000;		 ref_fails[1][1023] = 0x0;
ref_fails[0][1024] = 0x1000000;		 ref_fails[1][1024] = 0x0;
ref_fails[0][1025] = 0x2000000;		 ref_fails[1][1025] = 0x0;
ref_fails[0][1026] = 0x4000000;		 ref_fails[1][1026] = 0x0;
ref_fails[0][1027] = 0x8000000;		 ref_fails[1][1027] = 0x0;
ref_fails[0][1028] = 0x10000000; 	 ref_fails[1][1028] = 0x0;
ref_fails[0][1029] = 0x20000000; 	 ref_fails[1][1029] = 0x0;
ref_fails[0][1030] = 0x40000000; 	 ref_fails[1][1030] = 0x0;
ref_fails[0][1031] = 0x80000000; 	 ref_fails[1][1031] = 0x0;
ref_fails[0][1032] = 0x0;				 ref_fails[1][1032] = 0x0;
ref_fails[0][1033] = 0x0;				 ref_fails[1][1033] = 0x0;
ref_fails[0][1034] = 0x0;				 ref_fails[1][1034] = 0x0;
ref_fails[0][1035] = 0x0;				 ref_fails[1][1035] = 0x0;
ref_fails[0][1036] = 0x0;				 ref_fails[1][1036] = 0x0;
ref_fails[0][1037] = 0x0;				 ref_fails[1][1037] = 0x0;
ref_fails[0][1038] = 0x0;				 ref_fails[1][1038] = 0x100;
ref_fails[0][1039] = 0x0;				 ref_fails[1][1039] = 0x200;
ref_fails[0][1040] = 0x0;				 ref_fails[1][1040] = 0x400;
ref_fails[0][1041] = 0x0;				 ref_fails[1][1041] = 0x800;
ref_fails[0][1042] = 0x0;				 ref_fails[1][1042] = 0x1000;
ref_fails[0][1043] = 0x0;				 ref_fails[1][1043] = 0x2000;
ref_fails[0][1044] = 0x0;				 ref_fails[1][1044] = 0x4000;
ref_fails[0][1045] = 0x0;				 ref_fails[1][1045] = 0x8000;
ref_fails[0][1046] = 0x0;				 ref_fails[1][1046] = 0x10000;
ref_fails[0][1047] = 0x0;				 ref_fails[1][1047] = 0x20000;
ref_fails[0][1048] = 0x0;				 ref_fails[1][1048] = 0x40000;
ref_fails[0][1049] = 0x0;				 ref_fails[1][1049] = 0x80000;
ref_fails[0][1050] = 0x0;				 ref_fails[1][1050] = 0x100000;
ref_fails[0][1051] = 0x0;				 ref_fails[1][1051] = 0x200000;
ref_fails[0][1052] = 0x0;				 ref_fails[1][1052] = 0x400000;
ref_fails[0][1053] = 0x0;				 ref_fails[1][1053] = 0x800000;
ref_fails[0][1054] = 0x0;				 ref_fails[1][1054] = 0x1000000;
ref_fails[0][1055] = 0x0;				 ref_fails[1][1055] = 0x2000000;
ref_fails[0][1056] = 0x0;				 ref_fails[1][1056] = 0x4000000;
ref_fails[0][1057] = 0x0;				 ref_fails[1][1057] = 0x8000000;
ref_fails[0][1058] = 0x0;				 ref_fails[1][1058] = 0x10000000;
ref_fails[0][1059] = 0x0;				 ref_fails[1][1059] = 0x20000000;
ref_fails[0][1060] = 0x0;				 ref_fails[1][1060] = 0x40000000;
ref_fails[0][1061] = 0x0;				 ref_fails[1][1061] = 0x80000000;
ref_fails[0][1062] = 0x100;			 ref_fails[1][1062] = 0x0;
ref_fails[0][1063] = 0x200;			 ref_fails[1][1063] = 0x0;
ref_fails[0][1064] = 0x400;			 ref_fails[1][1064] = 0x0;
ref_fails[0][1065] = 0x800;			 ref_fails[1][1065] = 0x0;
ref_fails[0][1066] = 0x1000;			 ref_fails[1][1066] = 0x0;
ref_fails[0][1067] = 0x2000;			 ref_fails[1][1067] = 0x0;
ref_fails[0][1068] = 0x4000;			 ref_fails[1][1068] = 0x0;
ref_fails[0][1069] = 0x8000;			 ref_fails[1][1069] = 0x0;
ref_fails[0][1070] = 0x10000; 		 ref_fails[1][1070] = 0x0;
ref_fails[0][1071] = 0x20000; 		 ref_fails[1][1071] = 0x0;
ref_fails[0][1072] = 0x40000; 		 ref_fails[1][1072] = 0x0;
ref_fails[0][1073] = 0x80000; 		 ref_fails[1][1073] = 0x0;
ref_fails[0][1074] = 0x100000;		 ref_fails[1][1074] = 0x0;
ref_fails[0][1075] = 0x200000;		 ref_fails[1][1075] = 0x0;
ref_fails[0][1076] = 0x400000;		 ref_fails[1][1076] = 0x0;
ref_fails[0][1077] = 0x800000;		 ref_fails[1][1077] = 0x0;
ref_fails[0][1078] = 0x1000000;		 ref_fails[1][1078] = 0x0;
ref_fails[0][1079] = 0x2000000;		 ref_fails[1][1079] = 0x0;
ref_fails[0][1080] = 0x4000000;		 ref_fails[1][1080] = 0x0;
ref_fails[0][1081] = 0x8000000;		 ref_fails[1][1081] = 0x0;
ref_fails[0][1082] = 0x10000000; 	 ref_fails[1][1082] = 0x0;
ref_fails[0][1083] = 0x20000000; 	 ref_fails[1][1083] = 0x0;
ref_fails[0][1084] = 0x40000000; 	 ref_fails[1][1084] = 0x0;
ref_fails[0][1085] = 0x80000000; 	 ref_fails[1][1085] = 0x0;
ref_fails[0][1086] = 0x0;				 ref_fails[1][1086] = 0x0;
ref_fails[0][1087] = 0x0;				 ref_fails[1][1087] = 0x0;
ref_fails[0][1088] = 0x0;				 ref_fails[1][1088] = 0x0;
ref_fails[0][1089] = 0x0;				 ref_fails[1][1089] = 0x0;
ref_fails[0][1090] = 0x0;				 ref_fails[1][1090] = 0x0;

TIME.StartTimer();
return (RETVAL);
}                  //---------------end_body
