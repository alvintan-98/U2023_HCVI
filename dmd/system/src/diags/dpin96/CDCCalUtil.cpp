//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDCCalUtil.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//


#include <cmath>
#include "CDCCalUtil.h"
#include "dcTaskBase.h"                 // LogMessage()
#include "UtilImpl.h"

#include "DPIN96CardImp.h"

#include "PateDiag.h"       //PATE_DR_MODE_0_1
#include "CDiagControl.h"


using namespace std;
using namespace csc;
using namespace CSC::Diag;
using namespace CSC::DMD;

// The following is a static, not a member function.
#if 0
static char myToUpper(char c)
{
   // re-cast the type, and call the system
   // version of toupper().
   int n = toupper((int) c);
   return ((char ) n);
}
#endif


//----------------------------------------------------------------------------
// xtor
CSCDCCalUtil::CSCDCCalUtil(void)
{
   m_useCalValues = false;

   // If the Cal point == 0.0A, then don't force I=0 from an adjacent
   // channel; disconnect the ext force / sense and measure internally.
   // That should give a more accurate zero-current reading.
   //      BJW, 2006-04-17.
   m_use_ppmu_mi_cp1_equ_zero = true;

   m_dut_gnd = new double[NUM_CH_D96];
   f_passed_per_channel = new bool[NUM_CH_D96];

   for (int ch=0; ch<NUM_CH_D96; ch++)  {
      m_dut_gnd[ch] = 0.0;
      f_passed_per_channel[ch] = false;
   }
}

// dtor
CSCDCCalUtil::~CSCDCCalUtil(void)
{
   delete [] m_dut_gnd;
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
// Not a CSCDCCalUtil member function!
void TIME_DELAY_us (const unsigned t)
{
   double t1 = t * 1.0E-06;
   CSCUtilImpl::DMD_wait(t1);

}

void CSCDCCalUtil::set_dpin(TDpinCard *dpin)
{
    m_dpin = dpin;
}

/*-----------------------------------------------------------------------*/
std::string& CSCDCCalUtil::set_name(const char * _name)
{
    m_name = (std::string) _name;
    return m_name;
}

/*-----------------------------------------------------------------------*/
std::string& CSCDCCalUtil::set_desc(const char * _desc)
{
    m_desc = _desc;
    return m_desc;
}

/*-----------------------------------------------------------------------*/
std::string& CSCDCCalUtil::set_details(const char * _details)
{
    m_details = _details;
    return m_details;
}

/*-----------------------------------------------------------------------*/
std::string& CSCDCCalUtil::add_details(const char * _details)
{
    m_details += (string(", ") + string(_details));
    return m_details;
}

/*-----------------------------------------------------------------------*/
void CSCDCCalUtil::set_test_mode(TTestMode mode)
{
    m_test_mode = mode;
}

/*-----------------------------------------------------------------------*/
TTestMode CSCDCCalUtil::get_test_mode()
{
    return m_test_mode;
}

/*-----------------------------------------------------------------------*/
void CSCDCCalUtil::setPass(bool f)
{
    f_passed = f;
}

//---------------------------------------------------------------------------
bool CSCDCCalUtil::getPass()
{
    return f_passed;
}

//---------------------------------------------------------------------------
double CSCDCCalUtil::getHalfdata()
{
    return m_halfdata;
}

//---------------------------------------------------------------------------
double CSCDCCalUtil::getCenter()
{
    return m_center;
}

//---------------------------------------------------------------------------
double CSCDCCalUtil::getError()
{
    return m_error;
}
double CSCDCCalUtil::getEdge()
{
    return m_edge;
}
// The get/setPass per-channel functions added 2005-09-14 by BJW,
// to correct an oversight in the original software design:  many cal
// utilities report fail data on a per-channel basis
// (via "dumpcal o mod slot"), but many of the cal / verify routines
// track fail data only on a per-board basis.
void CSCDCCalUtil::setPass(unsigned int channel, bool f)
{
   if (channel == ALL_CHAN) {
      // Set the pass/fail flag for all 96 channels.
      for (unsigned int ch=0; ch<NUM_CH_D96; ch++) {
         f_passed_per_channel[ch] = f;
      }
   }
   else {
      // Set the pass/fail flag for the one selected channel.
      assert(channel < NUM_CH_D96);
      f_passed_per_channel[channel] = f;
   }
}

bool CSCDCCalUtil::getPass(unsigned int channel)
{
   if (channel == ALL_CHAN) {
      // For "getPass", the meaning of "all channels" is not so obvious.
      // We define it now to mean FAIL if any one of 96 channels has failed,
      // and PASS only if all 96 channels have the value PASS.
      // In other words, ALL_CHAN is synonymous with "any channel" in
      // this context.
      for (unsigned int ch=0; ch<NUM_CH_D96; ch++) {
         if (f_passed_per_channel[ch] == false)  {
            return( false );
         }
      }
      // If we get this far, then no channels have status==false (fail).
      return( true );
   }
   else {
      assert(channel < NUM_CH_D96);
      return(f_passed_per_channel[channel]);
   }
}

void CSCDCCalUtil::setDUT_GND(const unsigned int channel, double value)
{
   // TODO:  Store the value in the NVM class, in a file, or in EEPROM.
   // We can't do it today, because, Gnd Level Cal values are not stored
   // in EEPROM, nor in the CSCSDPIN96Nvm class.

   assert(channel < NUM_CH_D96);
   m_dut_gnd[channel] = value;
   return;
}

double CSCDCCalUtil::getDUT_GND(const unsigned int channel)
{
   // TODO:  Return an actual value from DC Gnd Level Cal.
   // We can't do it today, because, Gnd Level Cal values are not stored
   // in EEPROM, nor in the CSCSDPIN96Nvm class.

   assert(channel < NUM_CH_D96);
   return( m_dut_gnd[channel] );
}

//---------------------------------------------------------------------------
// Return a value indicating whether the DC Cal pretest (diag) should be run.
// True = enabled, False = not enabled.
bool CSCDCCalUtil::runPretest(CTaskBase *DCInterface)
{
   if (get_test_mode() == DIAG)  {
      return true;
   }
   else  {
      return false;
   }
#if 0
   string str;
   DCInterface->GetStringParameter("DC_CAL/PRETEST_ENABLED", str);
   // Convert string value to upper case letters.
   transform(str.begin(), str.end(), str.begin(), &myToUpper);

   if (str.substr(0,1) == "Y")  {
      return true;
   }
   else  {
      return false;
   }
#endif
}

// This returns the value of a DC Cal parameter.  Eventually, all the
// parameters will be read from the dcParams.xml file.
bool CSCDCCalUtil::use_ppmu_mi_cp1_equ_zero()
{
   return m_use_ppmu_mi_cp1_equ_zero;
}

void CSCDCCalUtil::chartLevel(const char *title,
      const double *y_data, const double *x_data,
      const int size, const double step, bool f_disp,
      CTaskBase *DCInterface)
{
    char buf1[256];
    char s[21];
    double vv, avg, stddev, _min, _max, /*range,*/ x_range, s1=0, s2=0;
    int i, j, v, x_min=0, x_max=size-1;
	int hit[size];
    // calc statistic (avg, stddev, min, max, range)
    _min = _max = y_data[0];
    for (j=0; j<size; j++) {
        vv = y_data[j];
        if (_min > vv)  _min = vv;
        if (_max < vv)  _max = vv;
        s1 += vv;
        s2 += (vv*vv);
        if (vv == 0)    x_min = j;
        if (vv < 1.0)   x_max = j;
    }
    x_range  = fabs(x_data[x_max] - x_data[x_min]);
    m_center = (x_data[x_max] + x_data[x_min]) / 2;
    m_halfdata = x_data[size/2];
    m_error = m_center - m_halfdata;
    if (((s1 + 1) < size)&& s1 > 0)
    {
        double fx = *y_data < 0.5 ? size - s1 : s1;
        int ix = static_cast <int> (floor(fx));
        double frac = fx - ix;

        m_edge = (1 - frac) * x_data[ix] + frac * x_data [ix + 1];
    }
    else
        m_edge = 2 * x_data[0] - x_data[size - 1];
    if (f_disp){
    avg = s1/size;
    stddev = sqrt((size*s2-s1*s1)/size/(size-1));
    //range = _max - _min;

    for (j=0; j<size; j++) hit[j] = (int)(y_data[j]/step +.5);
    for (i=10; i>=0; i--) {
//    for (i=_max/step; i>=_min/step; i--) {  // }
        s[0] = 0;
        for (j=0; j<size; j++) {
            v = hit[j];
            s[j] = (v==i) ? '*' : (i==10 && v>9) ? '+' : (i==0) ? '-' : ' ';
        }
        s[j] = 0;
        sprintf (buf1, "\n%4.2f |%s     ", _min + i*step, s);
        DCInterface->LogMessage(buf1, keDCLOG_PASS);
        switch(i) {
            case 10:sprintf(buf1, "<< %s >>", title); break;
            case 8: sprintf(buf1, "'left'   = %5.3f", x_data[0]); break;
            case 7: sprintf(buf1, "'right'  = %5.3f", x_data[size-1]); break;
            case 6: sprintf(buf1, "'center/error' = %5.3f/%5.3f", m_center, m_error); break;
            case 5: sprintf(buf1, " range = %5.3f", x_range); break;
            case 4: sprintf(buf1, "-- Y_data statistic --"); break;
            case 3: sprintf(buf1, " min   = %5.3f", _min); break;
            case 2: sprintf(buf1, " max   = %5.3f", _max); break;
            case 1: sprintf(buf1, " avg   = %5.3f", avg); break;
            case 0: sprintf(buf1, " stdev = %5.3f", stddev); break;
        }
        DCInterface->LogMessage(buf1, keDCLOG_PASS);
    }
    DCInterface->LogMessage("\n", keDCLOG_PASS);
    }//if (f_disp
}


//---------------------------------------------------------------------------
int CSCDCCalUtil::check_correction_value(int id_inc, const char* name, const pate::Level_Type volt_type,
      const unsigned ch, const int val,
      CTaskBase *DCInterface, bool fullscale)
{
    char ss[200];
    int res = val;
    unsigned int  MIN_VAL, MAX_VAL;
    if (fullscale){
	//In DC Clamp Cal we use full scale because the limits in DC Verify are loose.
	//We use a wider range to pass Clamp Cal and let the Clamp Verify catch the channels failing the spec.
	MIN_VAL = 0x0;
	MAX_VAL = 0xFFFF;
    }else{
    // CSC00165573: Wider the limits.
    // MIN_VAL is changed from 0x0FFF to 0x0500.
    // MAX_VAL is changed from 0xEFFF to 0xFA00.
       if( DiagSupportLib::GetFactoryMode() ){//tighter limits in factory mode
	  MIN_VAL = 0x0500;
	  MAX_VAL = 0xFA00;
       }else{
	  MIN_VAL = 0x0000;
	  MAX_VAL = 0xFFFF;
       }
    }
         if ( ! DCInterface->m_dlog->DLog(id_inc,
                                     DiagSupportLib::GetSlotNumber(),
                                     ch,
                                     val,
                                     TR_NO_FLOAT /* Not to show target value*/,
                                     MIN_VAL,
                                     MAX_VAL,
                                     DLOG_SCALE_AUTO,
                                     DLOG_UNIT_HEX16,
                                     name,
                                     0 /* numDigits */))
	{
		res = (val > (int) MAX_VAL) ? MAX_VAL : MIN_VAL;
        setPass( false );
        // Add per-channel status tracking.   BJW, 2005-09-14.
        setPass( ch, false );
	}

    return res;
}

//---------------------------------------------------------------------------
bool CSCDCCalUtil::checkCommit(bool calResult, CTaskBase *DCInterface)
{
   // Return false == do not commit, true == commit
   bool decision = false;

   // For most cal operations, we will automatically commit cal values
   // in the event that it passed.  We only query the user if cal failed.
   // 2005-09-22:  At the request of Greg Kopp and Trinh Nguyen, we will
   // always commit, i.e. never prompt the operator.
   int commit = keCommit_COMMIT;
#if 0
   int commit;
   if (calResult == true)  {
      commit = keCommit_COMMIT;
   }
   else  {
      commit = DCInterface->AskCommit("Commit Cal Values to EEPROM?");
   }
#endif

   switch (commit)
   {
       case keCommit_CANCEL:
               // We're at the end of cal anyway, so cancel behavior is
               // just the same as "do not commit".
       case keCommit_NOTCOMMIT:
            DCInterface->Trace("Cal data NOT committed\n",
               keDCTRACE_TERSE);
            break;
       case keCommit_COMMIT_ON_PASS:
            if (calResult != true)  {
               DCInterface->LogMessage(
                  "Cal data NOT committed\n", keDCLOG_ALL);
               break;
            }
            // else drop through to COMMIT
       case keCommit_COMMIT:
            // store corrections
            decision = CAL == get_test_mode();
            break;
       default:
               // Theoretically impossible:
           DCInterface->LogMessage(
              "Unknown commit command received\n", keDCLOG_ALL);
           break;
   }

   return(decision);
}

//---------------------------------------------------------------------------
// setter
void CSCDCCalUtil::useCalValues(bool choice)
{
   m_useCalValues = choice;
}

// getter
bool CSCDCCalUtil::useCalValues(void)
{
   return m_useCalValues;
}

//---------------------------------------------------------------------------

// This wrapper function calls the "real" set relay function in the services
// library, and also sets a private member flag to remember the relay state.
// LIMITATIONS:  It only works correctly for one relay at a time, but
bool CSCDCCalUtil::setPPmuBankRelays(const bool state, csc::UINT32 whichRelays)
{
   for (unsigned int bank=0; bank < NUM_CHAN_GROUPS; bank++) {
      if ((1 << bank) & whichRelays) {
         m_bankRelayClosed[bank] = state;
        // m_DCInterface->Trace(sout, keDCTRACE_TERSE);//???????????????
      }
   }

   return ( m_dpin->setPPmuBankRelays(state, whichRelays) );
}

// Return the open/close state for 1 of 4 PMU bank relays.
bool CSCDCCalUtil::PpmuBankRelayClosed(unsigned int channel)
{
   // Note this is integer division; it yields a result 0 <= N <= 3 .
   unsigned int chanGroup = channel / numPEGrpCh;
   assert(chanGroup >= 0);
   assert(chanGroup <= 3);

   return (m_bankRelayClosed[chanGroup]);
}


void CSCDCCalUtil::initPPmuBankRelays(TDpinCard *dpin)
{

   for (unsigned int i=0; i < NUM_CHAN_GROUPS; i++) {
      // We assume the initial state of the PMU bank relays is all open.
      m_bankRelayClosed[i] = false;
   }

   set_dpin(dpin);
   numPEGrpCh = m_dpin->getNumPEGrpCh();//??
}

// Enable Venus driver outputs, and drive 0.0V via VTT.  We need to leave the
// drivers in this state when diags & cal exit, to help protect against ESD.
void CSCDCCalUtil::enableDrivers(TDpinCard *dpin)
{
    double voltage = 0;
    double range   = 4.0;

   dpin->getpPate ( )->setAllDriversToSafeMode ( voltage, range );
}

int CSCDCCalUtil::compareVerData2( int id_inc,
                                   int ch,
                                   std::string regName,
                                   STI_UNITS unit,
                                   double expectData,
                                   double actualData,
                                   double highGB,
                                   double lowGB,
                                   double minlimit,
				   double maxlimit,
                                   int    &hdrflag,
				   unsigned gbflag,
				   CTaskBase* DCInterface)
{

   int cResult = CSC::Diag::keCalDiagPass;
   double   vHiLimit  = 0;
   double   vLoLimit  = 0;

   vHiLimit =  expectData  + ( ( highGB/100.0 ) * maxlimit );
   vLoLimit =  expectData  + ( ( lowGB/100.0  ) * minlimit );
   cResult = DCInterface->m_dlog->DLog(id_inc, regName, actualData, vLoLimit,  vHiLimit, unit, "", DiagSupportLib::GetSlotNumber(), ch)
	  ?  keCalDiagPass : keCalDiagFail;

  return cResult;
}

int CSCDCCalUtil::compareIVerData2(int id_inc,
									int ch,
									 std::string regName,
                                    STI_UNITS unit,
                                    double expectData,
                                    double actualData,
                                    double highGB,
                                    double lowGB,
                                    double minlimit,
                                    double maxlimit,
                                    int    &hdrflag,
                                    unsigned gbflag,
                                    CTaskBase* DCInterface)
{

   int cResult = CSC::Diag::keCalDiagPass;
   double iHiLimit        = 0.0;
   double iLoLimit        = 0.0;
   double mFactor         = 1.0;  //amps or volts


   iHiLimit =  expectData  + ( ( highGB/100.0 ) * fabs( maxlimit - expectData ) );
   iLoLimit =  expectData  - ( ( lowGB/100.0  ) * fabs( minlimit - expectData ) );

   if( unit == U_uA){
      mFactor = 1e6;  //multiplication factor for display resolution
   }else if( unit == U_mA){
      mFactor = 1e3;
   }

   actualData = actualData * mFactor;  //change for display
   expectData = expectData * mFactor;  //change for display
   iHiLimit   = iHiLimit   * mFactor;  //change for display
   iLoLimit   = iLoLimit   * mFactor;  //change for display



   cResult = DCInterface->m_dlog->DLog(id_inc, regName, actualData, iLoLimit,  iHiLimit, unit, "", DiagSupportLib::GetSlotNumber(), ch)
     ? keCalDiagPass : keCalDiagFail;
   return cResult;
}

