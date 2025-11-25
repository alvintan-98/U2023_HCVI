/*
  Module : EV_AspuHrCal.cxx
  Purpose: Library File for AspuHr Calibration TestMethod and loading of calfiles.
  */  


#include <rtts_stubs.h>
#include <rtls_stubs.h>
#include <Diag_etics_stu.hxx>
#include <DiagDatalog.hxx>
#include <AspuHr_mappings.hxx>
#include <etic/EVe_VoltagePs.hxx>
#include <EV_AspuHrCal.hxx>
#include <stdlib.h>
#include <signal.h>

#if 0 || 0
#define LSB_18 0.0000381469
#define INDENT1 "    "
#define INDENT2 "         "
#define INDENT3 "              "
#define INDENT4 "                   "
#define S4START 2
#define S3START 1
#define S2START 1
#define MS1START 0
#define SS1START 1
#define DEFAULT_MEASURE 0x26
#define DEFAULT_SOURCE 0x27
#define STORED_STATE_OFF  if( EV_CURTP -> GetSSFlag( ) ) EV_CURTP -> SetSSFlag ( FALSE ) ;

int32  do_cal_break;
const float measurement_delay = 100E-3;
const float sample_float = 5.0;
const int sample_number = 5;

boolean F_log = TRUE;         

int32 HEX_QUAD_DAC[] = { 0x000,
                         0x400};
enum { S_DIFF_GAIN = 0x0,
       S_GAIN,
       S_DIFF_OFFSET,
       S_OFFSET,
       S_FINE,
       S_COARSE,
       M_GAIN = 0x8,
       M_COARSE,
       M_FINE,
       M_OFFSET
};

enum HrTestNamesIndex
{
   LINEARITY = 0,
   MOFFSET,
   MGAINC,
   MCOARSE,
   MFINE,
   MOFFDACGAIN,
   SOFFSET,
   SGAINC,
   SCOARSE,
   SFINE,
   SOFFDACGAIN,
   SGAINDACGAIN,
   DIFFOFF,
   DIFFGAIN,
   MAXSTRINGS
};

static char * HrTestNames[] =
{
   "Source Linearity Calibration",
   "Measure Offset Calibration",
   "Measure Gain Calibration",
   "Measure Coarse DC Shift Calibration",
   "Measure Fine DC Shift Calibration",
   "Measure Gain of Offset DAC Calibration",
   "Source Offset Calibration",
   "Source Gain Calibration",
   "Source Coarse DC Shift Calibration",
   "Source Fine DC Shift Calibration",
   "Source Gain of Offset DAC Calibration",
   "Source Gain of Gain DAC Calibration",
   "Differential Offset Calibration",
   "Differential Gain Calibration",
   NULL,
};

tr_float_int32 LinWeights[8];

/*= {   241389.266224/4 ,  // DAC 0_A
  248882.468914/4 ,  // DAC 0_B
  243386.897173/4 ,  // DAC 0_C
  224432.789285/4 ,
  //   42838.7114116/2 ,  // DAC 0_D
  232490.078144/4 ,  // DAC 1_A
  249859.148029/4 ,  // DAC 1_B
  224432.789285/4 ,  // DAC 1_C
  //     43489.5318138/2 ,  // DAC 1_D
  224432.789285/4 , 
  };*/

int hr_debug = 0;    // set this to 0 when no longer debugging.
char err_str[32];
//int32 dummy;

void ConnectHP(int32 channel)
{
   tr_write_int( PMCONN, TCH(channel), 0x0000, 0);     // Make sure the PMU is off.
   tr_write_int( ADBUS, TCH(channel) , 0xEABE, 0);     // connect Calibrator bus to cal_io bus
   tr_write_int( PMSECT, TCH(channel) , 0x001F, 0);       // connect to th
   tr_write_int( PMCALRLY, TCH(channel) , 0x001F, 0);    // connect to cpmu to adc
}
void DisconnectHP(int32 channel)
{
    tr_write_int( PMCONN, TCH(channel), 0x0000, 0);     // Make sure the PMU is off.
    tr_write_int( ADBUS, TCH(channel) , 0xAAAA, 0);     // disconnect Calibrator bus from cal_io bus
    tr_write_int( PMSECT, TCH(channel) , 0x0010, 0);       // disconnect from th
    tr_write_int( PMCALRLY, TCH(channel) , 0x0000, 0);    // disconnect to cpmu from adc
    tr_write_int( SCON, TCH(channel), 0x040, 0);     // Make sure the Card is not conncect  to the HP
}

typedef struct SBitTest
{
      int32 first;
      int32 second;
};

SBitTest dac_test_values[4];

// The following Calibration loading routines are placed here on a temporary
// basis.  This is related to the FlexFile/PowerTool semiphore struggle.
/* ***************************************************************************** */
//  Remember to only enter the non-empty calibration records.
/* ***************************************************************************** */

void DisconnectTHG(int32 channel)
{
   tr_write_int( MCON, TCH(channel), 0xC00, 0);     // Make sure the THG is off.
}


void print_ct(EVk_aspuhr_cal_t *ct)
{
   int i;
   
   if (ct)
   {
      
      for (i = 0; i < 8; i++)
         cout << "Caltable Linearity[" << i << "]  is " << ct->Linearity[i]
              << endl;
   }
}

/* ***************************************************************************** */
//  This is the aspuhr default loader.  It loads a previously allocated EVk_aspuhr_cal_t
// struct with default values.  These values allow the tpa and card to be set
// in such a state as to not interfer with the calibration.
/* ***************************************************************************** */

void init_aspuhr_array (void * cal_array)
{
   int i;
   EVk_aspuhr_cal_t * aspuhr = (EVk_aspuhr_cal_t *)cal_array;
   if (aspuhr == NULL)
      return;
   // printf("-------  Initialize the ASPUHR Cal_array ----------\n");
   //    aspuhr->instance;
   //    aspuhr->channel;
   aspuhr->Gain_Error = 1.0;
   for ( i = 0; i < 9; i++)
   {
      aspuhr->meas_Gain[i] = mgain_defaults[i];
      aspuhr->meas_Ratio[i] = aspuhr->meas_Gain[i]/aspuhr->meas_Gain[0] ;
      aspuhr->meas_Off[i] = 0.0;
      aspuhr->meas_Delta[i] = 0.0;
   }
   aspuhr->meas_Off_Gn = 1.0;
   aspuhr->meas_C_Shift = 0.0;
   aspuhr->meas_F_Shift = 0.0;
   
   for ( i = 0; i < 8; i++)
      aspuhr->Linearity[i] = 0x80;
   
   aspuhr->Diff_Gain = 0x800;
   aspuhr->Diff_Off = 0x800;
   
   for ( i = 0; i < 9; i++)
   {
      aspuhr->Source_Gain[i] = sgain_defaults[i];
      aspuhr->Source_Ratio[i] = aspuhr->Source_Gain[i]/aspuhr->Source_Gain[0];
      aspuhr->Source_Off[i] = 0.0;
      aspuhr->Source_Delta[i] = 0.0;
   }
   aspuhr->Source_Off_Gn = 1.0;
   aspuhr->Source_Gn_Gn = 0.0;
   aspuhr->Source_C_Shift = 0.0;
   aspuhr->Source_F_Shift = 0.0;
   
   // printf("-------  End Initialize the ASPUHR Cal_array ----------\n");
   
   
}

void SetUpTest( )
{
   dac_test_values[0].first  = 0x3BFFF;     // DAC A
   dac_test_values[0].second = 0x3C000;
   
   dac_test_values[1].first  = 0x37FFF;     // DAC B
   dac_test_values[1].second = 0x38000;
   
   dac_test_values[2].first  = 0x2FFFF;     // DAC C
   dac_test_values[2].second = 0x30000;
   
   dac_test_values[3].first  = 0x1FFFF;     // DAC D
   dac_test_values[3].second = 0x20000;
}

AS_Stages::AS_Stages(side which, int32 tester_channel, boolean write_flag) 
{
   gain_type = which;
   channel = tester_channel;
   if (gain_type == HR_MEASURE_SIDE)
   {
      s1 = MS1START;
      binary = DEFAULT_MEASURE;
   }
   else
   {
      s1 = SS1START;
      binary = DEFAULT_SOURCE;
   }
   s2 = S2START;
   s3 = S3START;
   s4 = S4START;
   cycle = default_cycle;
   ok_write = write_flag;
}
AS_Stages::~AS_Stages()
{
}

AS_Stages& AS_Stages::operator++(int)
{
   
   switch(cycle)
   {
      case default_cycle:
      cycle = cycle_1;
      s4++;
      break;
      case cycle_1:
      if (s4 == 3)
         s4 = 0;
      else if (s4 == 1)
      {
         s4 = S4START;
         cycle = cycle_2;
         s3++;
      }
      else
         s4++;
      break;
      case cycle_2:
      if (s3 == 3)
         s3 = 0;
      else if (s3 == 0)
      {
         s3 = S3START;
         cycle = cycle_3;
         s2 = 0;
      }
      else
         s3++;
      break;
      case cycle_3:
      cycle = cycle_3;
      s2 = S2START;
      if (gain_type == HR_MEASURE_SIDE)
         s1++;
      else
         s1 = 0;
      break;
      case cycle_4:
      cycle = default_cycle;
      if (gain_type == HR_MEASURE_SIDE)
         s1 = MS1START;
      else
         s1 = SS1START;
      break;
      case invalid_cycle:
      default:
      // do nothing if cycle is not properly set.
      return *this;
   }
   binary = (s4 << 4 );
   binary |= (s3 << 2);
   binary |= (s2 << 1);
   binary |= s1;
   return *this;
}
tr_float_t AS_Stages::GetTimes()
{
   Find();
   return times;
}
void AS_Stages::GetIndices(int* i1, int* i2, int * i3, int * i4)
{
   if (s4== 0)
      *i4 = 2;
   else if (s4 == 1)
      *i4 = 3;
   else if (s4 == 2)
      *i4 = 0;
   else
      *i4 = 1;
   
   if (s3 == 0)
      *i3 = 6;
   else if (s3 == 1)
      *i3 = 0;
   else if (s3 == 2)
      *i3 = 4;
   else
      *i3 = 5;
   
   if (s2 == 0)
      *i2 = 7;
   else
      *i2 = 0;
   
   if (gain_type == HR_MEASURE_SIDE)
   {
      if (s1 == 0)
         *i1 = 0;
      else
         *i1 = 8;
   }
   else
   {
      if (s1 == 1)
         *i1 = 0;
      else
         *i1 = 8;
   } 
}
void AS_Stages::write()
{
   if (hr_debug)
      cout << "writing gain value of: " << binary << "( 0x"<< hex << binary << ")"
           << dec << endl;
   if (gain_type == HR_SOURCE_SIDE)
   {
      tr_write_int(SGAIN, TCH(channel), binary, 0);
      sleep(1);
   }
   else
      tr_write_int(MGAIN, TCH(channel), binary, 0);
}
void AS_Stages::Find()
{
   int32 i = 0;
   
   if (gain_type == HR_SOURCE_SIDE)
    {
       
       // Necessary for the Source Gain Calibration because these are not a "supported" value.
       
        if (binary == 0x25)
        {
           dbs = -12 ;
           times = .251183 ;
           
           return;
        }
        if (binary == 0x26)
        {
           dbs = -6;
           times = 0.501169;
           
           return;
        }
        
        while ( i < MAX_SGAIN_SETTING)
        {
           if (binary == sgain_mappings[i].binary)
           {
              dbs =  sgain_mappings[i].dbs;
              times =  sgain_mappings[i].times;
            }
           i++;          
        }
    }
   else if (gain_type == HR_MEASURE_SIDE)
   {
      
      // Necessary for the Measure Gain Calibration because this is not a "supported" value.
      if (binary == 0x27)
        {
           dbs = 0;
           times = 1.00;
           
           return;
        }
      
      while( i < MAX_MGAIN_SETTING)
      {
         if (binary == mgain_mappings[i].binary)
         {
            dbs =  mgain_mappings[i].dbs;
            times =  mgain_mappings[i].times;
         }
         i++;
      }
   }
}

AS_Stages& AS_Stages::operator=(int32 v)
{
    binary = v;

    Find();
    s4 = (binary & 0x00000030) >> 4;
    s3 = (binary & 0x0000000C) >> 2;
    s2 = (binary & 0x00000002) >> 1;
    s1 = binary  &  0x00000001;
    if (ok_write)
        write();
    cycle = invalid_cycle;
    
    return *this;
}

void AS_Stages::SetStages(int i1, int i2, int i3, int  i4)
{
    s1 =i1;
    s2 =i2;
    s3 =i3;
    s4 =i4;

    binary = s4 << 4 ;
    binary |= s3 << 2;
    binary |= s2 << 1;
    binary |= s1;
    Find();
    cycle = invalid_cycle;
}

void AS_Stages::print()
{
    
    Find();
    cout << "cycle: " << cycle << "  Decimal Value: " ;
    cout << dec << binary << " (0x" << hex << binary << ") " ;
    cout << "s1: " << dec << s1 << " s2: " << s2 << " s3: " << s3 << " s4: " << s4 << endl;
    cout << "dbs is: " << dbs << "  and times is:  " << times << endl;
}


boolean MeasureADC(int32 channel,  tr_float_t * AvgValue, const short SampleSize ,
                tr_float_t VppLimit)
{
    tr_float_t sum = 0.0, min = 1000.0, max = -1000.0;
    tr_float_t tmpV = 0.0, Vpp = 0.0, SampleFloat = 0.0;
    boolean first = TRUE, result = (boolean)TRUE;
    int32 dummy = 0;    
    int i = 0;

    if (SampleSize <= 0)
    {
        if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
                cout << err_str << "Bad SampleSize value " << SampleSize <<
                    endl;
        return (boolean)FALSE;
    }
    SampleFloat = tr_float_t(SampleSize);
    unsigned int *meas_array = (unsigned int*) new int[SampleSize];

    if (meas_array == NULL)
    {
        if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
                cout << err_str << "Measure Array could not be allocated." <<
                    endl;
        return (boolean)FALSE;
    }
    for (  i = 0; i < SampleSize; i++)
        meas_array[i] = 0xBEEF;    
    EVt_delay (100e-3, "", __FILE__, __LINE__);
    dummy = read_int( PMCONN, TCH(channel), 0);

    Measure_ASPU_DC(channel, meas_array, SampleSize, 0.5E6);

    for ( i = 0; i < SampleSize; i++)
    {
        if ((meas_array[i] >= 0xFFFF ) || (meas_array[i] <= 0x0000))
        {
            if (((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log)) && (first))
            {
                cout << err_str << 
                    "ADC value measured is OUT-OF-RANGE." << endl;
                first = FALSE;
            }

            result = (boolean)FALSE;
            break;
        }
        tmpV = (meas_array[i]  * (10.0/65536.0) - 5);
        sum += tmpV;
        // This will help clean up the output
        if (hr_debug && !DiagDatalog::DatalogAll())
        {
            if (!(i % 10))
            {
                cout << endl;
                cout << "meas_array[" << i << "] is:" ;
            }
            cout << "\t " << dec << tmpV ;
        }
        if (tmpV < min)
            min = tmpV;
        if (tmpV> max)
            max = tmpV;            
    }
    Vpp = (max - min);
    if (Vpp > VppLimit)
    {
        result = (boolean)FALSE;
        if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
        {
            cout << err_str <<
                " Vp-p is too much to calibrate reliably! Vp-p is: "
                 <<Vpp << endl;
            cout << err_str << "Vpp Limit is: " << VppLimit << endl;
        }
    } 

    *AvgValue = sum/SampleFloat;    // This is the average value measured
    if (hr_debug)
    {
        cout << "Average Value Measured (Not adjusted for gain): " << dec << *AvgValue <<  endl;
        cout << "Vpp of this set of samples is:   " << Vpp << endl;
    }
    delete [] meas_array;
    return result;
}
boolean MeasureHP(int32 channel, tr_float_t * AvgValue,
                  const short SampleSize, tr_float_t VppLimit, hp3458a * hp )
{
    int i = 0;
    boolean result = (boolean) TRUE;

    if (hp)
        hp->setup_dcvoltage(autorange, 18.3E-3);

    if (SampleSize <= 0)
    {
        cout << err_str << "Bad SampleSize value " << SampleSize <<
                    endl;
        return (boolean)FALSE;
    }
    tr_float_t SampleFloat = tr_float_t(SampleSize);
    tr_float_t * meas_array = (tr_float_t *) new tr_float_t[SampleSize];
    if (meas_array == NULL)
    {
         cout << err_str << "Measure Array could not be allocated." <<
                endl;
        return (boolean)FALSE;
    }
    
    EVt_delay (100e-3, "", __FILE__, __LINE__);
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);
    tr_float_t min =100.0;
    tr_float_t max = -100.0;
    tr_float_t sum = 0.0;
    
    for (i = 0; i < SampleSize; i++)
    {
        if (hp)
            meas_array[i] =  hp->measure_dcvoltage();
        
        if (!EVt_CONNECTED_TO_TESTER)
            meas_array[i] = i * 10e-6;
        sum += meas_array [i];
        if (meas_array[i] < min)
            min = meas_array[i];
        if (meas_array[i] > max)
            max = meas_array[i];
    }

    *AvgValue = sum/SampleFloat;
    if (hr_debug)
    {
        cout << "min is " << dec << min << endl;
        cout << "max is " << max << endl;
        cout << "Vp-p is " << max - min << endl;
        cout << "HP Ave is " << *AvgValue << endl;
    }
    if ((max - min) > VppLimit)
    {
        result = (boolean)FALSE;
         cout << err_str << " Vp-p is " << max-min << ", too much to calibrate reliably! " <<
             endl;
    }
    delete [] meas_array;
    return result;
}

boolean Source(int32 channel, int32 SourceValue, boolean UseDac0)
{
    boolean result = (boolean)TRUE;
    
    if ((SourceValue > 0x3FFFF) || (SourceValue < 0))
        return (boolean) FALSE;
        
    Source_ASPU_DC (channel,SourceValue,UseDac0);   // Send 0 to 18 bit DAC0

    if (hr_debug)
    {
        if (UseDac0)
            cout << "Sourcing DAC0"  << endl;
        else
            cout << "Sourcing DAC1"  << endl;
    }
    
    EVt_delay(100e-3, NULL, __FILE__, __LINE__);  //Settling time for the measure
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);
    return result;
}
boolean SourceMeasureADC(int32 channel, int32 SourceValue, boolean UseDac0,
                      tr_float_t * AvgValue, const short SampleSize, tr_float_t VppLimit)
{
    boolean result = (boolean)FALSE;

    *AvgValue = 0;
    
    result = Source(channel, SourceValue, UseDac0);
    if (result == TRUE)
        result = MeasureADC(channel, AvgValue, SampleSize, VppLimit);
    return result;
}

boolean SourceMeasureHP(int32 channel, int32 SourceValue, boolean UseDac0,
                        tr_float_t * AvgValue, const short SampleSize,
                        tr_float_t VppLimit, hp3458a * hp)
{
    boolean result = (boolean)FALSE;

    *AvgValue = 0;
    
    result = Source(channel, SourceValue, UseDac0);
    if (result == TRUE)
        result = MeasureHP(channel, AvgValue, SampleSize, VppLimit, hp);
    return result;
}
/*******************************************
      AspuHrCalSource Stuff
 ********************************************/

// AspuHrCalSource Constructor:
// Initializes the object.  If directed to create a default object or no table
// of contents is provided, it initializes the object's internals to safe values.
// Otherwise, the values are read in from the CalFile.
AspuHrCalSource::AspuHrCalSource(EVf_FlexToc *subToc, FILE *dbg, int32 inst_num, int32 hd,
                                 int32 test_chnnl, EVk_aspuhr_cal_t *ct,boolean do_default):
  EVf_Section(EVf_ASPUHR_SOURCE_ID)
{
    Dbg = dbg;
    Toc = subToc;
    int i;
    instance = inst_num;
    channel = test_chnnl;
    head = hd;
    hp = NULL;

  
    if (do_default || !subToc)
    {
        for ( i = 0; i < 8; i++)
            Linearity[i] = 0x080;
        for (i = 0; i < 11; i++)
        {
            Sour_Gain[i] = sgain_defaults[i];
            Sour_Off[i] = 0.0;
            Sour_Delta[i] = 0.0;
            Sour_Ratio[i] =  Sour_Gain[i]/Sour_Gain[0];
        }
        Sour_Off_Gn = 1.0;
        Sour_Gn_Gn = 0.0;
        Sour_C_Shift = 0.0;
        Sour_F_Shift = 0.0;
        Diff_Gain = 0x800;
        Diff_Off = 0x800;
        //        Sour_C_Shift_Off = TR_NO_FLOAT;
        
        if (subToc)
            subToc->SubmitSection(this, ASPUHR_SOURCE_SECTION);
    }
    else
    {
        subToc->RetrieveSection(this, ASPUHR_SOURCE_SECTION);
    }
    GetCalEntries(ct);
    SetUpTest();
}

AspuHrCalSource::~AspuHrCalSource()
{
    
}
void   AspuHrCalSource::StuffSourGain(EVk_aspuhr_cal_t * array)
{
    if (array == NULL)
        return;
    for (int i=0; i < 9; i++)
    {
        array->Source_Gain[i] = Sour_Gain[i];
        array->Source_Ratio[i] = Sour_Ratio[i];
    }
}

int  AspuHrCalSource::Summary()
{
    int result = 5;
    int i = LINEARITY;
   
    if (ReportSummary[i] == 0)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll())
            cout << INDENT3 << "** FAILED ** " <<  HrTestNames[i] <<  endl;
    }
    else if (ReportSummary[i] == 1)
    {
        if (result != 0)
                result = 1;
        if (hr_debug || DiagDatalog::DatalogAll())
            cout << INDENT3 << "PASSED " <<    HrTestNames[i] << endl;
    }
    else
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll())
            cout << INDENT3 << "ASPUHR Channel " << channel << " " <<
                HrTestNames[i] << " was not run." << endl;
    }
    
    for ( i = SOFFSET; i < MAXSTRINGS; i++)
    {
        if (ReportSummary[i] == 0)
        {
            result = 0;
            if (hr_debug || DiagDatalog::DatalogAll())
                cout<< INDENT3 << "** FAILED ** " <<  HrTestNames[i] << endl;

        }
        else if (ReportSummary[i] == 1)
        {
            if (result != 0)
                result = 1;
            if (hr_debug || DiagDatalog::DatalogAll())
                cout << INDENT3<< "PASSED " <<  HrTestNames[i] << endl;

        }
        else
        {
            result = 0;
            if (hr_debug || DiagDatalog::DatalogAll())
                cout << INDENT3 << "ASPUHR Channel " << channel << " " <<
                    HrTestNames[i] << " was not run." << endl;
        }
    }

    return result;
}
void AspuHrCalSource::GetCalEntries (EVk_aspuhr_cal_t* array)
{
    int i = 0;
    if (array == NULL) return;
    for (i = 0; i < 8; i++)
        array->Linearity[i] = Linearity[i];
    for ( i = 0; i < 9; i++)
    {
        array->Source_Gain[i] = Sour_Gain[i];
        array->Source_Off[i] = Sour_Off[i];
        array->Source_Ratio[i] = Sour_Ratio[i];
        array->Source_Delta[i] = Sour_Delta[i];
    }
    array->Source_Off_Gn = Sour_Off_Gn;
    array->Source_Gn_Gn = Sour_Gn_Gn;
    array->Source_C_Shift = Sour_C_Shift;
    array->Source_F_Shift = Sour_F_Shift;
  
    array->Diff_Off = Diff_Off;
    array->Diff_Gain = Diff_Gain;
    //    array->Source_C_Shift_Off = Sour_C_Shift_Off;
}
void AspuHrCalSource::DebugDump (FILE * df, unsigned int indent) const
{
    TR_DEBUG2 (FLEX_FILE, BIT_13, FALSE, "\nAt    EV_AspuHrCalSource::DebugDump(%08x,%d)",
               df, indent);
    fprintf (df, "%s%s::DebugDump()\n", EV_NS(BaseSymbol::Indent (indent)), EV_NS(Id ()));
    int i = 0;
    for (i = 0; i < 8; i++)
        fprintf (df, "%s            Linearity[%d]: %d\n", EV_NS(BaseSymbol::Indent(indent)), i, Linearity[i]);    
    for (i = 0; i < 9; i++)
        fprintf (df, "%s            Sour_Gain[%d]: %f\n", EV_NS(BaseSymbol::Indent
                 (indent)), i, Sour_Gain[i]);
     for (i = 0; i < 9; i++)
        fprintf (df, "%s            Sour_Delta[%d]: %f\n", EV_NS(BaseSymbol::Indent
                 (indent)), i, Sour_Delta[i]);
    for (i = 0; i < 9; i++)
        fprintf (df, "%s            Sour_Off[%d]: %f\n", EV_NS(BaseSymbol::Indent
                 (indent)), i, Sour_Off[i]);
//    for (i = 0; i < 11; i++)
    for (i = 0; i < 9; i++)
        fprintf (df, "%s            Sour_Ratio[%d]: %f\n", EV_NS(BaseSymbol::Indent
                 (indent)), i, Sour_Ratio[i]);
           
    fprintf (df, "%s            Sour_Off_Gn: %f\n", 
             EV_NS(BaseSymbol::Indent(indent)),Sour_Off_Gn );
    fprintf (df, "%s            Sour_Gn_Gn:  %f\n", 
             EV_NS(BaseSymbol::Indent(indent)),Sour_Gn_Gn );
    fprintf (df, "%s           Sour_C_Shift:  %f\n", 
             EV_NS(BaseSymbol::Indent(indent)),Sour_C_Shift );
    fprintf (df, "%s            Sour_F_Shift:  %f\n", 
             EV_NS(BaseSymbol::Indent(indent)),Sour_F_Shift );

    fprintf (df, "%s          Diff_Off: %d\n", EV_NS(BaseSymbol::Indent(indent)),Diff_Off );
    fprintf (df, "%s          Diff_Gain: %d\n", EV_NS(BaseSymbol::Indent(indent)),Diff_Gain );

}

int AspuHrCalSource::FlexWrite()
{
    int at = ftell(file_ptr);
    int bytes_written = 0;
    int i = 0;
    TR_DEBUG2 (FLEX_FILE, BIT_2, FALSE, "Enter AspuHrCalSource::FlexWrite() %s at %08x",Id(),at);
    EVf_Section::FlexWrite();
    bytes_written += FLWriteInt32(Diff_Gain);
    for (i = 0; i < 8; i++)
        bytes_written += FLWriteInt32(Linearity[i]);
    for ( i = 0; i < 9; i++)
        bytes_written += FLWriteFloat(Sour_Gain[i]);
    for ( i = 0; i < 9; i++)
        bytes_written += FLWriteFloat(Sour_Off[i]);
    for ( i = 0; i < 9; i++)
        bytes_written += FLWriteFloat(Sour_Delta[i]);
    for ( i = 0; i < 9; i++)
        bytes_written += FLWriteFloat(Sour_Ratio[i]);               
    bytes_written += FLWriteFloat(Sour_Off_Gn);
    bytes_written += FLWriteFloat(Sour_Gn_Gn);
    bytes_written += FLWriteFloat(Sour_C_Shift);
    bytes_written += FLWriteFloat(Sour_F_Shift);
    bytes_written += FLWriteInt32(Diff_Off);
    //    bytes_written += FLWriteInt32(Sour_C_Shift_Off);
    
    TR_DEBUG0 (FLEX_FILE, BIT_2, FALSE, "Exit  AspuHrCalSource::FlexWrite()");
    return bytes_written;
}

int AspuHrCalSource::FlexRead()
{
    TR_DEBUG2(FLEX_FILE,BIT_3,FALSE,"Enter AspuHrCalSource::FlexRead() %s at %08x",Id(),ftell(file_ptr));
    int io_stat = 0;
    int i = 0;
    EVf_Section::FlexRead();
    io_stat += FLReadInt32(Diff_Gain);
    for (i = 0; i < 8; i++)
        io_stat += FLReadInt32(Linearity[i]);
    for ( i = 0; i < 9; i++)
        io_stat += FLReadFloat(Sour_Gain[i]);
    for ( i = 0; i < 9; i++)
            io_stat += FLReadFloat(Sour_Off[i]);
    for ( i = 0; i < 9; i++)
        io_stat += FLReadFloat(Sour_Delta[i]);
    for ( i = 0; i < 9; i++)
        io_stat += FLReadFloat(Sour_Ratio[i]);
    io_stat += FLReadFloat(Sour_Off_Gn);
    io_stat += FLReadFloat(Sour_Gn_Gn);
    io_stat += FLReadFloat(Sour_C_Shift);
    io_stat += FLReadFloat(Sour_F_Shift);
    io_stat += FLReadInt32(Diff_Off);
    //    io_stat += FLReadInt32(Sour_C_Shift_Off);
    
    TR_DEBUG1(FLEX_FILE, BIT_3, FALSE, "Exit  AspuHrCalSource::FlexRead(%08x)",file_ptr);
    return io_stat;
}

void     ConnectAspuHRRelays(reg_names reg, int32 channel, const int sh, const int sg, const
                             int sor, const int cmc, const int cs,const int cl, const int ch)
{
    int32 value = sh | sg | sor | cmc | cs | cl | ch;
    //    if (hr_debug)
    //        cout << "This is the value to be written in hex : 0x" << hex << value <<
    //            dec << endl;
    write_int (reg,TCH(channel), value); 
}


void init_all_hr_dacs(int32 channel)
{
    // Do not use the Measure Gain DAC as it is calibrated by software.
    tr_write_int( MDCTRIM, TCH(channel), 0X8008, 0);  // DAC A
    tr_write_int( MDCTRIM, TCH(channel), 0X8009, 0);  // DAC B
    tr_write_int( MDCTRIM, TCH(channel), 0X800A, 0);  // DAC C -- mm 3/14/96
    tr_write_int( MDCTRIM, TCH(channel), 0X800B, 0);  // DAC D

    tr_write_int( SDCTRIM, TCH(channel), 0X8000, 0);  // DAC A
    tr_write_int( SDCTRIM, TCH(channel), 0X8001, 0);  // DAC B
    tr_write_int( SDCTRIM, TCH(channel), 0X8002, 0);  // DAC C 
    tr_write_int( SDCTRIM, TCH(channel), 0X8003, 0);  // DAC D
    tr_write_int( SDCTRIM, TCH(channel), 0X8004, 0);  // DAC E -- mm 3/14/96
    tr_write_int( SDCTRIM, TCH(channel), 0X8005, 0);  // DAC F
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);  // Needed to sync up everything

}

void   AspuHrCalSource::StuffLinearity(EVk_aspuhr_cal_t * array)
{
    if (array == NULL)
        return;
    for (int i = 0; i < 8; i++)
    {
        array->Linearity[i] = Linearity[i];
    }
}
// Calibrate the 2 18 bit Source Linearity DACs
// See the ASPU_HR Calibration Requirements Doc pg 9 for details
int  AspuHrCalSource::CalLinearity(hp3458a * calibrator)
{
    int result = 5;
    int32 dac_value = 0;
    int32 i,reg_value,index = 0;
    tr_float_t V1, V2;
    boolean USE_DAC_0;
    hp = calibrator;
    
    if ((hr_debug) || (DiagDatalog::DatalogAll()))

        cout << " -------------- Calibrating Linearity ------------- " << endl;
    if (hp == NULL) return result;

    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-Pass the ASPUHR Filter.

    if (hp != NULL)
    {
       ConnectHP(channel);
       hp->setup_dcvoltage(autorange, 18.3E-3);
    }    

    AS_Stages source_stage(HR_SOURCE_SIDE, channel);   
    source_stage = sgain_pos_060db;
    tr_float_t stimes = source_stage.GetTimes();

    // Set Measure Gain stage to -6db
    AS_Stages measure_stage(HR_MEASURE_SIDE, channel);
    measure_stage = mgain_neg_060db;  // Set measure in a safe state.
    init_all_hr_dacs(channel);
    sleep(1);

    // 06/26/96 -mm-  New algorithm to determine each of the 8 Trim DACs effect upon the linearity.
    //                Start by placing all Trim dacs in the default state.
    //                Measure the effect of each Trim DAC at 75% of its +/- FS value.
    //                Perform the calculation and store in the appropriate position in the linweight array.
    //                Reset trim DAC to the default and perform the procedure on the next DAC.
    // Set Source Gain stage to 6db
    for ( i = 0; i < 4; i++)
    {      
       write_int(MTRIM, TCH(channel), i | 0x200, 0); 
       write_int(MTRIM, TCH(channel), i | 0x600, 0); 
    }

    if (hr_debug)
    {
       cout << INDENT1 << "Linearity Characterization: " << endl;
    }
    
    for ( i = 0; i < 8; i++)
    {
       if (i < 4)
       {
          // Measure the Trim DACs for DAC0
          reg_value = i;
          USE_DAC_0 = (boolean) TRUE;
       }
       else
       {
          // Measure the Trim DACs for DAC1
          reg_value = (i-4) | 0x400;
          USE_DAC_0 = (boolean)FALSE;
       }
       
       write_int(MTRIM, TCH(channel), reg_value | 0x300, 0);
       do_cal_break = 1;
       
       if (SourceMeasureHP( channel, 0x3000, USE_DAC_0, &V1, 5, 100E-6,  hp) ==
           (boolean)FALSE)
       {
          if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
             cout << err_str << "CalLinearity FAILED. " << endl;
          result = 0;
       }
       do_cal_break = 0;
       
       if (!EVt_CONNECTED_TO_TESTER)
          V1 = -250E-6;
       
       if (hr_debug)
       {
          cout << INDENT2 << "reg_value 0x" << hex << reg_value << " results in " << dec << V1 << "V" << endl;
       }
       
       write_int(MTRIM, TCH(channel), reg_value | 0x100, 0);
       if (SourceMeasureHP( channel, 0x3000, USE_DAC_0, &V2, 5, 100E-6,  hp) ==
           (boolean)FALSE)
       {
          if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
             cout << err_str << "CalLinearity FAILED. " << endl;
          result = 0;
       }
       if (hr_debug)
       {
          cout << INDENT2 << "reg_value 0x" << hex << reg_value << " results in " << dec << V2 << "V" << endl;
       }
       if (!EVt_CONNECTED_TO_TESTER)
          V2 = 250E-6;
       // Calculate the linearity weights and store into array
       
       LinWeights[i] = -128/(V1-V2);  
       
       // Reset trim DAC to the default
       write_int(MTRIM, TCH(channel), reg_value | 0x200, 0);
    }
    
    if (hr_debug)
    {
       cout << INDENT1 << "Characterized LinWeights: " << endl;
       
       for (int j = 0; j < 8; j++)
       {     
          if (j == 4)
             cout << endl;
          cout << LinWeights[j] << INDENT1;
       }
       cout << endl;
       
    }
    // Set both of the linearity DACs to initial values.
    for ( i = 0; i < 8; i++)
    {
        if ((Linearity[i] > 0xFF) || (Linearity[i] < 0x00))
        {
           if (hr_debug)
            {
                cout <<
                    "Linearity initialization value OUT-OF-RANGE. Using default."
                     << endl;
            }
            Linearity[i] = 0x0080;  
        }
        if (i < 4)
            dac_value = i | (Linearity[i] << 2);
        else
            dac_value = 0x400 | (i - 4)| (Linearity[i] << 2);
        if (hr_debug)
            cout << "Linearity[" << i << "] is: " << Linearity[i] << endl;
        write_int(MTRIM, TCH(channel), dac_value, 0);            // set the first quad 
    }

    USE_DAC_0 = (boolean)TRUE;

    for (int which_18b_dac = 0; which_18b_dac < 2; which_18b_dac++)
    {        
        for (int which_quad_dac = 0; which_quad_dac < 4;  which_quad_dac++, index++ )
        {
            int count = 0;
            boolean done = (boolean)FALSE;
            while (!done && (count < 10))
            {
                dac_value = dac_test_values[which_quad_dac].first;
                if (hr_debug)
                    cout << "writing dac_value of : 0x" << hex << dac_value <<
                        endl;
                if (SourceMeasureHP( channel, dac_value,USE_DAC_0, &V1, 5, 100E-6,  hp) ==
                    (boolean)FALSE)
                {
                    if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
                        cout << err_str << "CalLinearity FAILED. " << endl;
                    result = 0;
                }
                if (!EVt_CONNECTED_TO_TESTER)
                   V1 = LSB_18;
                dac_value = dac_test_values[which_quad_dac].second;
                if (hr_debug && !DiagDatalog::DatalogAll())
                    cout << "writing dac_value of : 0x" << hex << dac_value <<
                        endl;
                if ( SourceMeasureHP( channel, dac_value, USE_DAC_0, &V2, 5, 100E-6,  hp) ==
                     (boolean)FALSE)
                {
                    if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
                        cout << err_str << "CalLinearity FAILED. " << endl;
                    result = 0;
                }
                if (!EVt_CONNECTED_TO_TESTER)
                   V2 = -LSB_18;
                if (hr_debug && DiagDatalog::DatalogAll())
                {
                    cout << "Voltage is: " << dec << V2 << endl;
                    cout << "       V1 - V2 is " << V1-V2 << endl;
                }
             
                //                tr_float_int32 double_update = tr_float_int32((V1 - V2  - 2.0*LSB_18) * LinWeights[index]) ;
                //                int32 update = int32(rint(double_update));
                int32 update = int32((V1 - V2  - stimes*LSB_18) * LinWeights[index]);
                if (hr_debug)
                {
                    cout << "======       Prior to update   ======" << endl;
                    cout << "update is: " << update << endl;
                    cout << "Linearity is 0x" << hex << Linearity[index] << dec << endl;
                }
                if (update != 0 )
                {
                    Linearity[index] += update;
                    if ( Linearity[index] < 0 ||  Linearity[index] > 255)
                    {
                        if (hr_debug)
                        {
                            cout << "ERROR: Update is out of range! update is: "
                                 <<  Linearity[index] << endl;
                        }
                        if (Linearity[index] < 0)
                            Linearity[index] = 0;
                        else if (Linearity[index] > 0xFF)
                            Linearity[index] = 0xFF;
                        else
                            Linearity[index] = 0x0080;
                        if (hr_debug)
                            cout << "Linearity value will be reset to 0x" << hex
                                 << Linearity[index] << endl;
                        if (count == 9)
                        {
                             if ((DiagDatalog::DatalogAll()) || (F_log))
                                cout << err_str << " Not able to converge" << endl;
                            result = 0;
                        }
                 
                    }
                    dac_value = (Linearity[index] << 2) | which_quad_dac;
                    write_int(MTRIM, TCH(channel), HEX_QUAD_DAC[which_18b_dac] | dac_value, 0);                  
                }          

         
                if (hr_debug && !DiagDatalog::DatalogAll())
                {                    
                    cout << " ================" << endl;
                    cout << " Results: " << endl;
                    cout << "            Update is    : " << dec << update << endl;
                    cout << "            18 Bit Dac is: " << dec << which_18b_dac << endl;
                    cout << "            Quad Dac is  : " << which_quad_dac <<
                        endl;
                    int32 for_printing =  HEX_QUAD_DAC[which_18b_dac] | dac_value;
                    cout << "            Dac_value    : 0x" << hex << for_printing  << endl;                    
                    cout << "            Quad Select  : 0x" << hex <<  HEX_QUAD_DAC[which_18b_dac] << endl;
                    cout << "            Linearity is : " << hex << Linearity[index ] << endl;
                    cout << "            count is     : " << count << endl;
                    cout << " ================" << endl << endl;
                }
                // Stop when delta is withing +/- 3/4 lsb  Also, adjust for
                // the gain of 2.
                if (( (V1 - V2) <= (stimes * LSB_18) * 1.75)
                                   && (V1 - V2) >= (stimes * LSB_18)  * .25)
                {
                    done = (boolean) TRUE;
                    if (DiagDatalog::DatalogAll())
                        cout << "Delta Linearity Voltage DAC" << which_18b_dac  <<
                            " Bit " << which_quad_dac + 14 << " = " << int((((V1 - V2) / 2) -
                                                        LSB_18) * 1e6) << "uV, DAC value = " << Linearity[index] << endl;
                    if (hr_debug)
                    {
                        cout << "         ==================================" << endl;
                        cout << "        ||       Delta is within spec.    ||"
                             << endl;
                        cout << "         ==================================" <<
                            endl << endl;;
                    }
                }
                count++;
            }  // end of while loop            
            if (count == 10 )
            {
                if ((DiagDatalog::DatalogAll()) || (F_log) || (hr_debug))
                    cout << err_str << " Linearity DAC Calibration failed to converge in 10 attempts." << endl << "Linearity error DAC" << which_18b_dac << ", Bit " << which_quad_dac  <<
                        " = " << int((((V1 - V2) / 2) - LSB_18)
                                                      * 1e6) << "uV, DAC value = " << Linearity[index] <<endl;;
                result = 0;              
            }
        } // end of MSB for loop        
        USE_DAC_0 = (boolean)FALSE;
    }  // end of 18 Bit DAC for loop

    if (result != 0)
        result = 1;

    if (Toc)
        Toc->SubmitSection(this, ASPUHR_SOURCE_SECTION);
   
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                            M_TH_GND_ON, M_LOW_GND, M_NO_CONNECT, M_HIGH_POGO_OFF, M_LOW_POGO_OFF);

    if (hr_debug)
    {
        cout << " --------------- Leaving CalLinearity -----------------" <<
            endl << endl;
    }
    ReportSummary[LINEARITY]  = result;
    DisconnectHP(channel);
   return result;
}


int  AspuHrCalSource::CalSourGain()
{
    int result = 5;
    int32 dac_value, coarse, fine;
    const short meas_array_size = 5;
    tr_float_t default_gain, Vout1, Vout2, Vin1, Vin2, times;
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);
    
   if (hp == NULL) return result;
   
   result = 1;
   
   ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON,
                       S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
   
   ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                       M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH, M_HIGH_POGO_OFF,
                       M_LOW_POGO_OFF);
   if ((hr_debug) || (DiagDatalog::DatalogAll()))
    {
        cout << " --------------- Calibrating Source Gain -----------------" <<
            endl;
    }
   tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-pass the ASPUHR Filter.

   if (hp != NULL)
   {
      ConnectHP(channel);
      hp->setup_dcvoltage(autorange, 18.3E-3);  
   }
   coarse = (0x800 - int32(Sour_C_Shift*4095/20.2) << 4) | 5; 
   fine = (0x800 - int32(Sour_F_Shift*4095/.214) << 4) | 4;
   
   tr_write_int( SDCTRIM, TCH(channel), 0x8001, 0);
   sleep(1); // delay for Ref Gain
   
   int index = 0;
   for (index  = 0; (index < 9) && (result != 0); index++)
   {
       source_stages.write();
       tr_write_int( SDCTRIM, TCH(channel), coarse, 0);  // DAC F Coarse
       tr_write_int( SDCTRIM, TCH(channel), fine, 0);  // DAC E fine
       tr_write_int( SDCTRIM, TCH(channel), (Diff_Off << 4) | 2, 0); 
       tr_write_int( SDCTRIM, TCH(channel), (Diff_Gain << 4) | 0, 0); 
       times = source_stages.GetTimes();

       // begin normal gain calibration here...
       Vin1 = tr_float_t(3.75);
       dac_value = 0x20000 - int32(Vin1/LSB_18);
     
       if (SourceMeasureHP(channel, dac_value, TRUE, &Vout1, meas_array_size,
                           15E-3*times, hp) == (boolean)FALSE)
       {
           if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
               cout << err_str <<
                   "Source Gain calibration first measurement FAILED at gain:  " << times << endl;
           result = 0;
       }
       // write the -0.75*FSR to the DAC1
       Vin2 = -Vin1;
       dac_value = 0x20000 - int32(Vin2/LSB_18); // Note it's really 0x20000+ Vin1
       if (SourceMeasureHP(channel, dac_value, TRUE, &Vout2, meas_array_size,
                           15E-3*times, hp) == (boolean)FALSE)
       {
           if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
               cout << err_str <<
                   "Source Gain calibration second measurement FAILED at gain:  " << times << endl;
           result = 0;
       }
       
       if (!EVt_CONNECTED_TO_TESTER)
           Vout2 = Vin2 * times;
       
       // Watch out for divide by zero!
       if (Vin1 == Vin2)
       {
           if (hr_debug)
               cout << err_str << "Divide by zero error" << endl;
           result = 0;
           Sour_Gain[index] = TR_NO_FLOAT;
       }
       else
       {
           Sour_Gain[index] = (Vout1 - Vout2) / (Vin1 - Vin2);
       }
       source_stages++;
   }
   ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
   ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_ON, M_LOW_GND, M_NO_CONNECT, M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
    

   default_gain = Sour_Gain[0];
   if ((default_gain == 0) || (default_gain == TR_NO_FLOAT))
   {
       if (hr_debug)
           cout << err_str << "Gain Bad" << endl;
       result = 0;
   }
   else
   {
       if ((hr_debug) || (DiagDatalog::DatalogAll()))
           cout << "Sour_Ratios are:           Sour_Gains are:   "<< endl;
       for (index = 0; index < 9; index++)
       {
           Sour_Ratio[index] = Sour_Gain[index] / default_gain;
     
           if ((hr_debug) || (DiagDatalog::DatalogAll()))
               cout << index << "\t" << Sour_Ratio[index] << "\t\t" << Sour_Gain[index] << endl;
       }
   }
   if (result != 0)
       result = 1;
    if (hr_debug)
       cout << "------  Leaving CalSourGain --------" << endl;
    DisconnectHP(channel);
   return result;
}

/* Differential Offset begins by characterizing the effect of the Differential   */
/* Offset on both of the 18 bit dacs.  The routine uses this relationship as the */
/* dac_lsb to determine what to write to the Differential Offset DAC.  This is   */
/* necessary since the hardware tolerance is too large to guarantee the accuracy */
/* desired at this level.*/
int AspuHrCalSource::CalDiffOffset()
{
    int result = 5;
    int32 source_in = 0x3FFFF;  // -5 Volts
    const short meas_array_size = 20;   // Number of samples to take
    tr_float_t  Vout0[3], Vout1[3], DiffDelta[3];  // 18 bit at 0, 0x800, 0xFFF
    tr_float_t dac_lsb;
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);
//    etic_debug = 0;
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << "------  Calibrating Differential Offset --------" << endl;

    measure_stages = mgain_neg_060db;  // Set measure in a safe state.
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON ,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);

    if (hp != NULL)
       ConnectHP(channel);
    
    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-pass the ASPUHR Filter.
    tr_write_int( SDCTRIM, TCH(channel), 0X8000, 0);  // DAC A
    tr_write_int( SDCTRIM, TCH(channel), 0X8001, 0);  // DAC A
    tr_write_int( SDCTRIM, TCH(channel), 0X0002, 0);  // DAC C
    tr_write_int( SDCTRIM, TCH(channel), 0X8003, 0);  // DAC A

    source_stages = sgain_pos_000db;  // automatically writes the SGAIN to
    // 0db.and writes over the coarse, fine and offset dacs.

    tr_write_int( SDCTRIM, TCH(channel), 0x8004, 0);  // DAC E Fine
    tr_write_int( SDCTRIM, TCH(channel), 0x8005, 0);  // DAC F Coarse

   if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[0], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffOffset FAILED DAC1 at 0x000. " << endl;
        result = 0;
    }
    if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[0], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffOffset FAILED DAC0 at 0x000. " << endl;
        result = 0;
    }
    DiffDelta[0] = Vout1[0] - Vout0[0];
    
    // Characterize Diff Offset DAC at 0x800
    tr_write_int( SDCTRIM, TCH(channel), 0X8002, 0);  // DAC C DiffOffset
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);   // Required for larget time constant on the board
    
    if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[1], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffOffset FAILED DAC1 at 0x800. " << endl;
        result = 0;
    }
    if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[1], meas_array_size,
                        15E-3, hp)
        ==  (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffOffset FAILED DAC0 at 0x800. " << endl;
        result = 0;
    }
    DiffDelta[1] = Vout1[1] - Vout0[1];
    
    // Characterize Diff Offset DAC at 0xFFF
    tr_write_int( SDCTRIM, TCH(channel), 0XFFF2, 0);  // DAC C DiffOffset
    old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);   // Required for larget time constant on the board
    
    if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[2], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffOffset FAILED DAC1 at 0xFFF. " << endl;
        result = 0;
    }
    if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[2], meas_array_size,
                        15E-3, hp)
        ==  (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffOffset FAILED DAC0 at 0xFFF. " << endl;
        result = 0;
    }
    DiffDelta[2] = Vout1[2] - Vout0[2];

    // dac_lsb is determined by the delta at 0 and the delta at FFF
    dac_lsb = (DiffDelta[2] - DiffDelta[0])/(0xFFF - 0x000);
    if (!EVt_CONNECTED_TO_TESTER)
       dac_lsb = 1;
    
    // Calculate Offset base on the runtime dac_lsb to the delta measured
    // at Differential DAC value 0x800
    if (dac_lsb == 0)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffOffset FAILED divide by zero. " << endl;
        result = 0;
        Diff_Off = 0x800;
    }
    else
        Diff_Off = 0x800 - int32(DiffDelta[1]/dac_lsb);

    if (hr_debug) 
    {
        cout << "First Approximation Data" << endl;
        cout << INDENT1 << "DAC 0 Vout is: " << Vout0[0] << INDENT1 << Vout0[1]
             << INDENT1 << Vout0[2] << endl;
        cout << INDENT1 << "DAC 1 Vout is: " << Vout1[0] << INDENT1 << Vout1[1]
             << INDENT1 << Vout1[2] << endl;
        cout << INDENT1 << "Deltas are:    " << DiffDelta[0] << INDENT1 << DiffDelta[1]
             << INDENT1 << DiffDelta[2] << endl;
        cout << INDENT2 << "Runtime Differential Offset DAC lsb is:    " << dac_lsb
             << endl;
        cout << INDENT2 << "Differential Offset First Approximation: 0x" << hex <<
            Diff_Off <<  endl;
    }

    if (( Diff_Off > 0xFFF )
        || (Diff_Off < 0x000))
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
        {
            cout << err_str <<
                " Value calculated was OUT-OF-RANGE. CalDiffOffset FAILED. " <<
                endl;
        }
        Diff_Off = 0x800;
        result = 0;
    }
    
    // Apply the first approximation Diff_Off
    tr_write_int( SDCTRIM, TCH(channel), ((Diff_Off) << 4) | 2, 0);
    
    // Measure Delta Prime
    old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);   // Required for larget time constant on the board
        
    if (result != 0)
    {
        if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[1], meas_array_size,
                            15E-3, hp)
            == (boolean)FALSE)
        {
            if ((hr_debug)
                || (DiagDatalog::DatalogAll())
                || (F_log))
                cout << err_str << "Second Approximation CalDiffOffset FAILED DAC1 at 0x800. " << endl;
            result = 0;
        }
        if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[1], meas_array_size,
                            15E-3, hp)
            == (boolean)FALSE)
        {
            if ((hr_debug)
                || (DiagDatalog::DatalogAll())
                || (F_log))
                cout << err_str << "Second Approximation CalDiffOffset FAILED DAC0 at 0x800. " << endl;
            result = 0;
        }
        DiffDelta[1] = Vout1[1] - Vout0[1];
        
        if (hr_debug) 
        {
            cout << "Second Approximation Data" << endl;
            cout << INDENT1 << "DAC 0 Vout is: " << Vout0[1] << endl;
            cout << INDENT1 << "DAC 1 Vout is: " << Vout1[1]  << endl;
            cout << INDENT1 << "Delta is:      " << DiffDelta[1]  << endl;
            cout << INDENT1 << "Diff_Off is: 0x" << hex << Diff_Off << endl;
        }
        
        // If the new Differential delta is greater than 1 lsb, then we have to try
        // and get smaller.
        if ((((DiffDelta[1]/dac_lsb) > 1.0)
            || ((DiffDelta[1]/dac_lsb) < -1.0))
            && (result != 0))
        {
            Diff_Off -= int32(DiffDelta[1]/dac_lsb);
            if (( Diff_Off> 0xFFF )
                || (Diff_Off < 0x000))
            {
                if ((hr_debug)
                    || (DiagDatalog::DatalogAll())
                    || (F_log))
                {
                    cout << err_str <<
                        " Value calculated was OUT-OF-RANGE.  Final Approximation CalDiffOffset FAILED. 0x" <<
                        hex << Diff_Off << endl;
                }
                Diff_Off = 0x800;
                result = 0;
            }
        }
        // Apply the Final approximateion Diff_Offset
        tr_write_int( SDCTRIM, TCH(channel), ((Diff_Off) << 4) | 2, 0);
        // Measure Final Delta
        old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
        sleep(1);   // Required for larget time constant on the board
        
        if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[1], meas_array_size,
                            15E-3, hp)
            == (boolean)FALSE)
        {
            if ((hr_debug)
                || (DiagDatalog::DatalogAll())
                || (F_log))
                cout << err_str << "Corrected CalDiffOffset FAILED DAC1 at 0x800. " << endl;
            result = 0;
        }
        if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[1], meas_array_size,
                            15E-3, hp)
            == (boolean)FALSE)
        {
            if ((hr_debug)
                || (DiagDatalog::DatalogAll())
                || (F_log))
                cout << err_str << "Corrected CalDiffOffst FAILED DAC0 at 0x800. " << endl;
            result = 0;
        }
        DiffDelta[1] = Vout1[1] - Vout0[1];
        
        if ((hr_debug)
            && (result != 0)) 
        {
            cout << "Final Correction" << endl;
            cout << INDENT1 << "DAC 0 Vout is: " << Vout0[1] << endl;
            cout << INDENT1 << "DAC 1 Vout is: " << Vout1[1]  << endl;
            cout << INDENT1 << "Delta is:      " << DiffDelta[1]  << endl;
            cout << INDENT1 << "Diff_Off     0x" << hex <<Diff_Off << endl;
            cout << endl;
        }
    }  // if result != 0 

    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_OFF, M_LOW_GND, M_NO_CONNECT, M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);

    if (result != 0)
        result = 1;
    if (hr_debug)
        cout << "------  Leaving CalDiffOffset --------" << endl;
    DisconnectHP(channel);
    return result;
}
/* Differential Gain begins by characterizing the effect of the Differential   */
/* Gain on both of the 18 bit dacs.  The routine uses this relationship as the */
/* dac_lsb to determine what to write to the Differential Gain DAC.  This is   */
/* necessary since the hardware tolerance is too large to guarantee the accuracy */
/* desired at this level.*/
int AspuHrCalSource::CalDiffGain()
{
    int result = 5;
    const short meas_array_size = 20;  // Number of samples to take.
    int32 source_in = 0;
    tr_float_t Vout1[3], Vout0[3], DiffDelta[3];  // 18 bit at 0, 0x800, 0xFFF
    tr_float_t dac_lsb;
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);
//    etic_debug = 0;

    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << "------  Calibrating Differential Gain --------" << endl;

    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON ,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
    if (hp != NULL)
       ConnectHP(channel);
    
    source_stages = sgain_pos_000db;  // automatically writes the SGAIN to 0db.
    measure_stages = mgain_neg_060db;  // Set measure in a safe state.
    
    tr_write_int( SDCTRIM, TCH(channel), 0x8004, 0);  // DAC B Coarse
    tr_write_int( SDCTRIM, TCH(channel), 0x8005, 0);  // DAC C fine
    tr_write_int( SDCTRIM, TCH(channel), (Diff_Off << 4) | 2, 0);  // DAC C fine
    tr_write_int( SDCTRIM, TCH(channel), 0X0000, 0);  // DAC A
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);
    sleep(1);
  // Characterize Diff Gain DAC at 0x000
    tr_write_int( SDCTRIM, TCH(channel), 0X0000, 0);  // DAC A DiffGainold_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);   // Required for larget time constant on the board

    if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[0], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffGain FAILED DAC1 at 0x000. " << endl;
        result = 0;
    }
    if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[0], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffGain FAILED DAC0 at 0x000. " << endl;
        result = 0;
    }
    DiffDelta[0] = Vout1[0] - Vout0[0];
    
    // Characterize Diff Gain DAC at 0x800
    tr_write_int( SDCTRIM, TCH(channel), 0X8000, 0);  // DAC A DiffGain
    old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);   // Required for larget time constant on the board

    if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[1], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffGain FAILED DAC1 at 0x800. " << endl;
        result = 0;
    }
    if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[1], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffGain FAILED DAC0 at 0x800. " << endl;
        result = 0;
    }
    DiffDelta[1] = Vout1[1] - Vout0[1];
    
    // Characterize Diff Gain DAC at 0xFFF
    tr_write_int( SDCTRIM, TCH(channel), 0XFFF0, 0);  // DAC A DiffGain
    old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);   // Required for larget time constant on the board

    if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[2], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffGain FAILED DAC1 at 0xFFF. " << endl;
        result = 0;
    }
    if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[2], meas_array_size,
                        15E-3, hp)
        == (boolean)FALSE)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffGain FAILED DAC0 at 0xFFF. " << endl;
        result = 0;
    }
    DiffDelta[2] = Vout1[2] - Vout0[2];

    // dac_lsb is determined by the delta at 0 and the delta at FFF
    dac_lsb = (DiffDelta[2] - DiffDelta[0])/(0xFFF - 0x000);
    if (!EVt_CONNECTED_TO_TESTER)
       dac_lsb = 1;
    if (dac_lsb == 0)
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
            cout << err_str << "CalDiffGain FAILED divide by zero. " << endl;
        result = 0;
        Diff_Gain = 0x800; 
    }
    else
    {
        // Calculate Diff_Gain base on the runtime dac_lsb to the delta measured
        // at Differential DAC value 0x800
        Diff_Gain =  0x800 - int32(DiffDelta[1]/dac_lsb);
    }
    if (hr_debug) 
    {
        cout << "First Approximation Data" << endl;
        cout << INDENT1 << "DAC 0 Vout is: " << Vout0[0] << INDENT1 << Vout0[1]
             << INDENT1 << Vout0[2] << endl;
        cout << INDENT1 << "DAC 1 Vout is: " << Vout1[0] << INDENT1 << Vout1[1]
             << INDENT1 << Vout1[2] << endl;
        cout << INDENT1 << "Deltas are:    " << DiffDelta[0] << INDENT1 << DiffDelta[1]
             << INDENT1 << DiffDelta[2] << endl;
        cout << INDENT2 << "Runtime Differential Gain DAC lsb is:    " << dac_lsb
             << endl;
        cout << INDENT2 << "Differential Gain First Approximation: 0x" << hex <<
            Diff_Gain <<  endl;
    }

    if (( Diff_Gain> 0xFFF )
        || (Diff_Gain < 0x000))
    {
        if ((hr_debug)
            || (DiagDatalog::DatalogAll())
            || (F_log))
        {
            cout << err_str <<
                " Value calculated was OUT-OF-RANGE. CalDiffGain FAILED. 0x" <<
                hex << Diff_Gain << endl;
        }
        Diff_Off = 0x800;
        result = 0;
    }
 
    // Apply the first approximateion Diff_Gain
    tr_write_int( SDCTRIM, TCH(channel), ((Diff_Gain) << 4) | 0, 0);
    
    // Measure Delta Prime
    old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);   // Required for larget time constant on the board

    if (result != 0)
    {
        if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[1], meas_array_size,
                            15E-3, hp)
            == (boolean)FALSE)
        {
            if ((hr_debug)
                || (DiagDatalog::DatalogAll())
                || (F_log))
                cout << err_str << "Second Approximation CalDiffGain FAILED DAC1 at 0x800. " << endl;
            result = 0;
        }
        if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[1], meas_array_size,
                            15E-3, hp)
            == (boolean)FALSE)
        {
            if ((hr_debug)
                || (DiagDatalog::DatalogAll())
                || (F_log))
                cout << err_str << "Second Approximation CalDiffGain FAILED DAC0 at 0x800. " << endl;
            result = 0;
        }
        DiffDelta[1] = Vout1[1] - Vout0[1];
        
        if (hr_debug) 
        {
            cout << "Second Approximation Data" << endl;
            cout << INDENT1 << "DAC 0 Vout is: " << Vout0[1] << endl;
            cout << INDENT1 << "DAC 1 Vout is: " << Vout1[1]  << endl;
            cout << INDENT1 << "Delta is:      " << DiffDelta[1]  << endl;
        }
        
        // If the new Differential delta is greater than 1 lsb, then we have to try
        // and get smaller.
        if ((((DiffDelta[1]/dac_lsb) > 1.0)
            || ((DiffDelta[1]/dac_lsb) < -1.0))
            && (result != 0))
        {
            Diff_Gain -= int32(DiffDelta[1]/dac_lsb);
            
            if (( Diff_Gain> 0xFFF )
                || (Diff_Gain < 0x000))
            {
                if ((hr_debug)
                    || (DiagDatalog::DatalogAll())
                    || (F_log))
                {
                    cout << err_str <<
                        " Value calculated was OUT-OF-RANGE.  Final Approximation CalDiffGain FAILED. 0x" <<
                        hex << Diff_Gain << endl;
                }
                Diff_Off = 0x800;
                result = 0;
            }
  
            // Apply the Final approximateion Diff_Gain
            tr_write_int( SDCTRIM, TCH(channel), ((Diff_Gain) << 4) | 0, 0);
            // Measure Final Delta
            old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
            sleep(1);   // Required for larget time constant on the board
            
            if (SourceMeasureHP(channel, source_in, FALSE, &Vout1[1], meas_array_size,
                                15E-3, hp)
                == (boolean)FALSE)
            {
                if ((hr_debug)
                    || (DiagDatalog::DatalogAll())
                    || (F_log))
                    cout << err_str << "Corrected CalDiffGain FAILED DAC1 at 0x800. " << endl;
                result = 0;
            }
            if (SourceMeasureHP(channel, source_in, TRUE, &Vout0[1], meas_array_size,
                                15E-3, hp)
                == (boolean)FALSE)
            {
                if ((hr_debug)
                    || (DiagDatalog::DatalogAll())
                    || (F_log))
                    cout << err_str << "Corrected CalDiffGain FAILED DAC0 at 0x800. " << endl;
                result = 0;
            }
            DiffDelta[1] = Vout1[1] - Vout0[1];       
        }

        if (hr_debug && (result != 0)) 
        {
            cout << "Final Correction" << endl;
            cout << INDENT1 << "DAC 0 Vout is:   " << Vout0[1] << endl;
            cout << INDENT1 << "DAC 1 Vout is:   " << Vout1[1]  << endl;
            cout << INDENT1 << "Delta is:        " << DiffDelta[1]  << endl;
            cout << INDENT1 << "Diff_Gain is:  0x" << hex << Diff_Gain  << endl;            
            cout << endl;
        }        
    } // if result != 0
    
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_OFF, M_LOW_GND, M_NO_CONNECT, M_HIGH_POGO_OFF,  M_LOW_POGO_OFF);
    
    if (result != 0)
        result = 1;
    if (hr_debug)
        cout << "------  Leaving CalDiffGain --------" << endl;
    DisconnectHP(channel);
    return result;
}
int AspuHrCalSource::CalSourOffset()
{
    int result = 5;
    const short meas_array_size = 100;
    unsigned32 fine, coarse;
    int32 sync_var;     // Used to sync the tc up with the tpa
    tr_float_t default_offset, Vout, times;
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);
    AS_Stages thumbnail_stages(HR_SOURCE_SIDE,channel);
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);    
    measure_stages = mgain_neg_060db;  // Set measure in a safe state.
    thumbnail_stages = sgain_pos_000db;
    
    if (hp == NULL)
        return 0;
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << "------  Calibrating Source Offset --------" << endl;
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON ,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);

    if (hp != NULL)
       ConnectHP(channel);

    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-pass the ASPUHR Filter.
    coarse = (0x800 - int32(Sour_C_Shift*4095/20.2) << 4) | 5;    
    fine = (0x800 - int32(Sour_F_Shift*4095/.214) << 4) | 4;    
 
    if (hr_debug )
    {
        tr_write_int( SDCTRIM, TCH(channel), (Diff_Off << 4) | 2, 0); 
        tr_write_int( SDCTRIM, TCH(channel), (Diff_Gain << 4) | 0, 0); 
        tr_write_int( SDCTRIM, TCH(channel), coarse, 0);  // DAC B Coarse
        tr_write_int( SDCTRIM, TCH(channel), fine, 0);  // DAC B Coarse
        sync_var = read_int(SGAIN, TCH(channel), __FILE__, __LINE__, FALSE);
        sleep(1);
        SourceMeasureHP(channel, 0x20000,TRUE, &Vout, 5, 15E-3, hp);
        cout << "Vout is is: " << Vout << endl;
    }

    int index = 0;
    for (index  = 0; (index < 9) ; index++ )
    {
        source_stages.write();       // Write the current source gain settings.
        tr_write_int( SDCTRIM, TCH(channel), coarse, 0);  // DAC B Coarse
        tr_write_int( SDCTRIM, TCH(channel), fine, 0);  // DAC B Coarse
        tr_write_int( SDCTRIM, TCH(channel), (Diff_Off << 4) | 2, 0); 
        tr_write_int( SDCTRIM, TCH(channel), (Diff_Gain << 4) | 0, 0);
        sync_var = read_int(SGAIN, TCH(channel), __FILE__, __LINE__, FALSE);
        sleep(1);
        if (hr_debug)
        {            
            source_stages.print();
        }
        times = source_stages.GetTimes();
        SourceMeasureHP(channel, 0x20000,TRUE, &Vout, 5, 15E-3*times, hp);
        
        Sour_Off[index] = Vout;
        if ((hr_debug) || (DiagDatalog::DatalogAll()))
        {
            cout << "Source Offset[" << index << "] is " << Sour_Off[index]
                 << endl;
        }
        source_stages++;
    }
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_OFF, M_LOW_GND, M_NO_CONNECT, M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
 
    default_offset = Sour_Off[0];
    if (hr_debug)
        cout << "Sour_Deltas are:          Sour_Offs are: "<< endl;
    for (index = 0; index < 9; index++)
    {
        Sour_Delta[index] = Sour_Off[index] - default_offset;
        if (hr_debug)
        {
            cout << index << "\t" << Sour_Delta[index] << "\t\t" <<
                Sour_Off[index] << endl;
        }
    }
    if (result != 0)
        result = 1;
    if (hr_debug)
        cout << "------  Leaving CalSourOffset --------" << endl;
    DisconnectHP(channel);
    return result;  
}


int  AspuHrCalSource::CalOffsetDACGain()
{
  
    //    tr_float_t meas_array[sample_number];
    int32 dac_value, coarse, fine;
    tr_float_t Vout1, Vout2;
    tr_float_t dac_lsb = 0.0;
    
//    etic_debug = 0;    
    int result = 5;
    if (hp== NULL)
        return result;
    result = 1;
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << "------  Calibrating Source Cal Offset DAC Gain --------" << endl;
    
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);

    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);

    if (hp != NULL)
       ConnectHP(channel);

    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-Pass the ASPUHR Filter.
    measure_stages = mgain_neg_060db;  // Set measure in a safe state.
    source_stages = sgain_pos_000db;
    
    coarse = ((0x800 - int32(Sour_C_Shift/(20.2/4095))) << 4) | 5;
    fine = ((0x800 - int32(Sour_F_Shift/(.214/4095))) << 4) | 4;
    
    tr_write_int( SDCTRIM, TCH(channel), (Diff_Gain << 4) | 0, 0);  
    tr_write_int( SDCTRIM, TCH(channel), (Diff_Off << 4) | 2, 0); 
    tr_write_int( SDCTRIM, TCH(channel), coarse, 0);  // DAC B Coarse
    tr_write_int( SDCTRIM, TCH(channel), fine, 0);  // DAC B Coarse
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);
    // Vin1 is +.75 * the DAC's FSR
    if (hr_debug)
    {
        if ( SourceMeasureHP(channel, 0x20000,TRUE, &Vout1, 5, 15E-3, hp) ==
             FALSE)
        {
            result = 0;
            if (hr_debug || DiagDatalog::DatalogAll() || F_log)
                cout << err_str << " Source Offset Calibration FAILED." << endl;
        }
        if (!EVt_CONNECTED_TO_TESTER)
            Vout1 = 100e-3;
        cout << "Vout before the write is: " << Vout1 << " from 0x800" << endl;
    }
    tr_write_int( SDCTRIM, TCH(channel), 0x0003, 0);  // DAC D
    if (SourceMeasureHP(channel, 0x20000,TRUE, &Vout1, 5, 15E-3, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Offset Calibration FAILED." << endl;
    }
    if (!EVt_CONNECTED_TO_TESTER)
            Vout1 = 100e-3;
    if (hr_debug)
        cout << "Vout before the write is: " << Vout1 << " from 0x000" << endl;

    tr_write_int( SDCTRIM, TCH(channel), 0xFFF3, 0);  // DAC D
    if (SourceMeasureHP(channel, 0x20000,TRUE, &Vout2, 5, 15E-3, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Offset Calibration FAILED." << endl;
    }
    if (!EVt_CONNECTED_TO_TESTER)
        Vout2 = 100e-3;
    dac_lsb = (Vout2-Vout1)/4095;
    if (hr_debug)
    {
        cout << "Vout before the write is: " << Vout2 << " from 0xFFF" << endl; 
        cout << "Offset DAC's lsb is: " << dac_lsb<< endl;
    }
    
    dac_value = 512;   // 0x200
    tr_write_int( SDCTRIM, TCH(channel), (dac_value << 4) | 3, 0);  // DAC D
    if (SourceMeasureHP(channel, 0x20000,TRUE, &Vout1, 5, 15E-3, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Offset Calibration FAILED." << endl;
    }
    if (!EVt_CONNECTED_TO_TESTER)
        Vout1 = 100e-3;
                        
    // Vin2 is -.75 * the DAC's FSR
   dac_value = 3584;   // 0xE00
   tr_write_int( SDCTRIM, TCH(channel), (dac_value << 4) | 3, 0);  // DAC D
   if ( SourceMeasureHP(channel, 0x20000,TRUE, &Vout2, 5, 15E-3, hp)==FALSE)
   {
       result = 0;
       if (hr_debug || DiagDatalog::DatalogAll() || F_log)
           cout << err_str << " Source Offset Calibration FAILED." << endl;
   }       
   
    if (!EVt_CONNECTED_TO_TESTER)
        Vout2 = -100e-3;

    // .75 * 0x800 = 0x600  where 0x800 is 0V and 0x0 is +0.0675
    // .75 * 0.0675 = .050625V
    tr_float_t Vin1 = 512 * dac_lsb;  
    tr_float_t Vin2 = 3584 * dac_lsb; 
    Sour_Off_Gn = -(dac_lsb * (Vout2 - Vout1) / (Vin2 - Vin1));  
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
    {
        cout << "Vout1: " << Vout1  << " Vout2: " << Vout2 << endl;
        cout << "Vin1: " << Vin1 << " Vin2: " << Vin2 << endl;
        cout << "Sour_Off_Gn: " << Sour_Off_Gn << endl;
    }
    if (hr_debug)
        cout << " ---------Leaving Source CalOffsetDACGain  ----------------  "
             << endl;
    
    tr_write_int( SDCTRIM, TCH(channel), 0x8003, 0);  // DAC D
    DisconnectHP(channel);
    return result;   
}

int  AspuHrCalSource::CalGainDACGain()
{
    tr_float_t  Vout0, Vout1, Vout2, Voutf;
    unsigned32 dac_value, coarse, fine;
    
//    etic_debug = 0;    
    int result = 5;
    if (hp== NULL)
        return result;
    result = 1;
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << "------  Calibrating Source Cal Gain DAC Gain --------" << endl;
    
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);    
    measure_stages = mgain_neg_060db;  // Set measure in a safe state.

    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);     
    if (hp != NULL)
           ConnectHP(channel);

    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-Pass the ASPUHR Filter. 
    source_stages = sgain_pos_000db;
    // Vin1 is +.75 * the DAC's FSR
    
    coarse = ((0x800 - int32(Sour_C_Shift/(20.2/4095))) << 4) | 5;
    fine = ((0x800 - int32(Sour_F_Shift/(.214/4095))) << 4) | 4;

    tr_write_int( SDCTRIM, TCH(channel), (Diff_Gain << 4 ) | 0, 0);  
    tr_write_int( SDCTRIM, TCH(channel), (Diff_Off << 4) | 2, 0); 
    tr_write_int( SDCTRIM, TCH(channel), coarse, 0);  // DAC C Coarse
    tr_write_int( SDCTRIM, TCH(channel), fine, 0);  // DAC B fine
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);
    
    dac_value = 0x20000 - int32(3.75/LSB_18);
    if (Source(channel, dac_value, TRUE) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Gain Calibration FAILED." << endl;
    }        

    tr_write_int( SDCTRIM, TCH(channel), 0X0001, 0);  // DAC D
    sleep(1);
    if (MeasureHP(channel, &Vout0, sample_number, 15E-3, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Gain Calibration FAILED." << endl;
    }
    if (!EVt_CONNECTED_TO_TESTER)
        Vout0 = 100e-3;
    
    if (hr_debug)
    {
        tr_write_int( SDCTRIM, TCH(channel), 0X8001, 0);  // DAC D
        sleep(1);
        if (MeasureHP(channel, &Vout1, sample_number, 15E-3, hp) == FALSE)
        {
            result = 0;
            if (hr_debug || DiagDatalog::DatalogAll() || F_log)
                cout << err_str << " Source Gain Calibration FAILED." << endl;
        }            
        cout << "Vout is: " << Vout1 << " vin is: 0x800" << endl;
    }
    tr_write_int( SDCTRIM, TCH(channel), 0XFFF1, 0);  // DAC D
    sleep(1);
    if (MeasureHP(channel, &Voutf, sample_number, 15E-3, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Gain Calibration FAILED." << endl;
    }
    //      cout << "Vout is: " << Vout1 << " vin is: 0xFFF" << endl;
    
        //    }
    
    tr_write_int( SDCTRIM, TCH(channel), 0X2001, 0);  // DAC B
    sleep(1);
    if ( MeasureHP(channel, &Vout1, sample_number, 15E-3, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Gain Calibration FAILED." << endl;
    }
    if (!EVt_CONNECTED_TO_TESTER)
        Vout1 = 100e-3;
    
    // Vin2 is -.75 * the DAC's FSR
    tr_write_int( SDCTRIM, TCH(channel), 0Xe001, 0);  // DAC D
    sleep(1);
    if (MeasureHP(channel, &Vout2, sample_number, 15E-3, hp) == FALSE)    
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Gain Calibration FAILED." << endl;
    }
    if (!EVt_CONNECTED_TO_TESTER)
        Vout2 = -100e-3;
    
    tr_float_t Vin1 = 12.45* (0x200)/4095;
    tr_float_t Vin2 = 12.45* (0xE00)/4095;
    Sour_Gn_Gn = -(((Vout2 - Vout1)/((Vout2+Vout1)/2)) / (0xE00 - 0x200));  // Assumming that the measure's
    // gain is set to 1
    tr_write_int( SDCTRIM, TCH(channel), 0X8001, 0);  // DAC D
    sleep(1);
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
    {
        cout << "Vout0: " << Vout0 << " Vin0: 0" << endl;
        cout << "Vout1: " << Vout1 << " Vin1: " << Vin1 << endl;
        cout << "Vout2: " << Vout2  << " Vin2: " << Vin2 << endl;
        cout << "Voutf: " << Voutf << " Vinf: 0xFFF " << endl;
        cout << "Gain Dac's lsb: " << (Voutf - Vout0)/ 4095 << endl;
        cout << "Sour_Gn__Gn: " << Sour_Gn_Gn << endl<< endl;
    }
    if (hr_debug || DiagDatalog::DatalogAll())
        cout << " ---------Leaving Source CalGainDACGain  ----------------  "
         << endl;
    DisconnectHP(channel);
    return result;   
}

int  AspuHrCalSource::CalDC_C_Shift()
{
    int result = 5;
    tr_float_t dac_lsb = 20.2/4095, times = 1.0;
    tr_float_t Vout1 = 0.0, Vout2 = 0.0, Vout3 = 0.0;    
    const short SampleSize = 100;
    tr_float_t Sour_C_Shift_Off = 0.0, Sour_C_Shift_Gain = 1.0;
    int32 dac_value = 0x800;
    
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);    
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);    
    measure_stages = mgain_neg_060db;  // Set measure in a safe state.
   
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
   
    if (hr_debug || DiagDatalog::DatalogAll())
        cout << endl << "---------  Begin Source CalDC_C_Shift ---------" << endl; 

    if (hp != NULL)
           ConnectHP(channel);
    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-Pass the ASPUHR Filter.
    
    source_stages = sgain_pos_000db;
    times = source_stages.GetTimes();
    tr_write_int( SDCTRIM, TCH(channel), (Diff_Gain << 4) | 0, 0);  // DAC A
    tr_write_int( SDCTRIM, TCH(channel), 0X8001, 0);  // DAC B
    tr_write_int( SDCTRIM, TCH(channel), (Diff_Off << 4) | 2, 0); 
    tr_write_int( SDCTRIM, TCH(channel), 0X8003, 0);  // DAC D
    tr_write_int( SDCTRIM, TCH(channel), 0X8004, 0);  // DAC E
    tr_write_int( SDCTRIM, TCH(channel), 0x8005, 0);  // DAC F
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);
    if (TR_DEBUG(STD_CAL, BIT_16, FALSE))
    {
       char msg_local[80];
       sprintf(msg_local, "Source BreakPoint right before SourceMeasure.\n");
       EV_BreakPoint(msg_local);
       do_cal_break = 1;
       
    }
    if (SourceMeasureHP( channel, 0x20000, TRUE, &Vout1, SampleSize, 15E-3*times, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Source Coarse DC Shift Calibration FAILED first measurement." << endl;
    }

    Sour_C_Shift_Off = Vout1;
    do_cal_break = 0;
    tr_write_int( SDCTRIM, TCH(channel), (0x200 << 4) | 5, 0);  // DAC F
    if (SourceMeasureHP( channel, 0x20000, TRUE, &Vout2, SampleSize, 15E-3*times, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Source Coarse DC Shift Calibration FAILED second measurement." << endl;
    }

    tr_write_int( SDCTRIM, TCH(channel), (0xE00 << 4) | 5, 0);  // DAC F
    if (SourceMeasureHP( channel, 0x20000, TRUE, &Vout3, SampleSize, 15E-3*times, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Source Coarse DC Shift Calibration FAILED third measurement." << endl;
    }

    Sour_C_Shift_Gain = (Vout3 - Vout2)/((0xE00 - 0x200)*dac_lsb * times);
    Sour_C_Shift = -Sour_C_Shift_Off;
 
    dac_value = 0x800 - int32(Sour_C_Shift/(20.2/4095));
    
    if ((dac_value >= 0x000) && (dac_value <= 0xFFF) && (result != 0))
    {
        tr_write_int( SDCTRIM, TCH(channel), (dac_value << 4) | 5, 0);  // DAC F
        
        if (hr_debug)
        {
            tr_write_int( SDCTRIM, TCH(channel), (0x800 << 4) | 4, 0);  // DAC E
            //      times = source_stages.GetTimes();
            cout << "Sour_C_Shift_Gain is: " << Sour_C_Shift_Gain << endl;
            cout << "Sour_C_Shift_Off is: " << Sour_C_Shift_Off << endl;
            cout << "dac_value is: 0x" << hex << dac_value << endl;
            cout << "dac_lsb is: " << dec << dac_lsb << endl;
            cout << "times setting is: " << dec << times << endl;
            cout << "Checking Source Coarse Setting...." << endl;
            SourceMeasureHP( channel, 0x20000, TRUE, &Vout1, SampleSize, 15E-3*times, hp);
            for (int j=0; j< 5; j++)
            {
               MeasureHP( channel, &Vout1, SampleSize, 15E-3*times, hp);
               cout << "Voltage measured (adjusted by gain): " << Vout1/times <<
                   endl;
            }

            cout << " ---------Leaving Source CalDC_C_Shift  ----------------  " <<
                endl;
        }
    }
    else if (result == 0)
        Sour_C_Shift = 0.0;
    else
    {
        result = 0;
        if (hr_debug  || DiagDatalog::DatalogAll() || F_log)
        {
            cout << err_str << "Source Coarse DC Shift Calibration FAILED. " << endl;
            cout << "        DAC Value is out of range. " << endl;
        }
    }

    
    if (result != 0)
       result = 1;
    DisconnectHP(channel);
    return result;        
}

int  AspuHrCalSource::CalDC_F_Shift()
{
    int result = 5;
    tr_float_t dac_lsb = .214/4095, times = 1.0;
    tr_float_t Vout1 = 0.0, Vout2 = 0.0, Vout3 = 0.0;    
    const short SampleSize = 100;
    tr_float_t Sour_F_Shift_Off = 0.0, Sour_F_Shift_Gain = 1.0;
    int32 dac_value = 0x800;
    
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);    
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);    
    measure_stages = mgain_neg_060db;  // Set measure in a safe state.
    
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
    
    if (hp != NULL)
           ConnectHP(channel);

    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-Pass the ASPUHR Filter.
    source_stages = sgain_pos_000db;
 
    dac_value = 0x800 - int32(Sour_C_Shift/(20.2/4095));
    tr_write_int( SDCTRIM, TCH(channel), (dac_value << 4) | 5, 0);  // DAC F
    tr_write_int( SDCTRIM, TCH(channel), (Diff_Off << 4) | 2, 0); 
    tr_write_int( SDCTRIM, TCH(channel), (Diff_Gain << 4) | 0, 0);
    int32 old_pmconn = read_int( PMCONN, TCH(channel), 0);  // sync the tpa and tc
    sleep(1);
    times = source_stages.GetTimes();
 
    if (hr_debug)
        cout << endl << "---------  Begin Source CalDC_F_Shift ---------" << endl;
    
    tr_write_int( SDCTRIM, TCH(channel), (0x800 << 4) | 4, 0);  // DAC E

    if (SourceMeasureHP( channel,  0x20000, TRUE,&Vout1, SampleSize, 15E-3*times, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Fine DC Shift Calibration FAILED first measurement." << endl;
    }
    Sour_F_Shift_Off = Vout1/times;

    tr_write_int( SDCTRIM, TCH(channel), (0x200 << 4) | 4, 0);  // DAC E
    if (SourceMeasureHP( channel,  0x20000, TRUE, &Vout2, SampleSize, 15E-3*times, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Fine DC Shift Calibration FAILED second measurement." << endl;
    }

    tr_write_int( SDCTRIM, TCH(channel), (0xE00 << 4) | 4, 0);  // DAC E

    if ( SourceMeasureHP( channel,  0x20000, TRUE,&Vout3, SampleSize, 15E-3*times, hp) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << " Source Fine DC Shift Calibration FAILED third measurement." << endl;
    }
    Sour_F_Shift_Gain = (Vout3 - Vout2)/((0xE00 - 0x200)*dac_lsb * times);
    Sour_F_Shift = Sour_F_Shift_Off;

    dac_value = 0x800 - int32(Sour_F_Shift/(.214/4095));  // 11-21-96 -mm- added pars.

    if ((dac_value > 0x000) && (dac_value < 0xFFF) && (result != 0))
    {
        tr_write_int( SDCTRIM, TCH(channel), (dac_value << 4) | 4, 0);  // DAC E

        if (hr_debug)
        {
           
            cout << "Sour_F_Shift_Gain is: " << Sour_F_Shift_Gain << endl;
            cout << "Sour_F_Shift_Off is: " << Sour_F_Shift_Off << endl;
            cout << "dac_value is: 0x" << hex << dac_value << endl;
            cout << "dac_lsb is: " << dec << dac_lsb << endl;
            cout << "Checking Source Fine Setting...." << endl;
            SourceMeasureHP( channel,  0x20000, TRUE, &Vout1, SampleSize,
                             15E-3*times, hp);
            for (int j=0; j< 5; j++)
            {
               MeasureHP( channel, &Vout1, SampleSize, 15E-3*times, hp);
               cout << "Voltage measured (adjusted by gain): " << Vout1/times <<
                   endl;
            }
            cout << " ---------Leaving Source CalDC_F_Shift  ----------------  " <<
                endl;
        }
    }
    else if (result == 0)
        Sour_F_Shift = 0.0;
    else
    {
        result = 0;
        Sour_F_Shift = 0.0;
        if (hr_debug  || DiagDatalog::DatalogAll() || F_log)
        {
            cout << err_str << " Sour_F_Shift_Gain is: " << Sour_F_Shift_Gain << endl;
            cout << "Sour_F_Shift_Off is: " << Sour_F_Shift_Off << endl;
            cout << "dac_value is: 0x" << hex << dac_value << endl;
            cout << "dac_lsb is: " << dec << dac_lsb << endl;
            cout << "Source Fine DC Shift Calibration FAILED. " << endl;
            cout << "DAC Value is out of range. " << endl;
            cout << " ---------Leaving Source CalDC_F_Shift  ----------------  "
                 << endl;

        }
    }
    if (result != 0)
        result = 1;
    DisconnectHP(channel);
    return result;     
}

boolean  AspuHrCalSource::CheckGain()
{
    boolean result = (boolean)TRUE;
    int32 j, k, m, n; // j = s1, k = s2 , m = s3, n = s4
    tr_float_t CalculatedGain, times, gain_error, gain_value;
    unsigned32 CalDAC;
    AS_Stages source_stages(HR_SOURCE_SIDE,channel, FALSE);
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << endl << "---------  Check Source Gain Calibration ---------" << endl;
    
    for (int i = 0 ; (i < 36); i++)
    {
        source_stages = sgain_mappings[i].binary;
        //    source_stages.GetStages(&j, &k, &m, &n);
        source_stages.GetIndices(&j, &k, &m, &n);
        //      if (m == 0)
        //          m =-3;
        
        CalculatedGain = (Sour_Ratio[j]*Sour_Ratio[k]*Sour_Ratio[m]
                          *Sour_Ratio[n]*Sour_Gain[0]);
        times = source_stages.GetTimes();
        gain_error =  CalculatedGain/times;
        gain_value = 1 - gain_error;
        //    gain_adjust = gain_value * 0x800;
        CalDAC = 0x800 - int32(gain_value/Sour_Gn_Gn);

        if ((!(( CalculatedGain<= times * 1.5)
               && ( CalculatedGain>= times* 0.5)))
            || ((CalDAC > 0xFFF) || (CalDAC < 0x000)))
        {
            if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
                cout << "Source Gain OUT-OF-RANGE." << endl;
            result = (boolean)FALSE;
        }
        if ((hr_debug) || (DiagDatalog::DatalogAll()))
        {
            cout << "Sour_Gain is: " << CalculatedGain << " it should be: " <<
              times << " Gain Error: " << gain_error<< " and dac is: " <<
                CalDAC << " and gain_value is: " << gain_value << endl;
        }
        //       source_stages++;
    }

    if (hr_debug)
        cout << "--------- End Source CheckGain -----------" << endl << endl;;
    return result;
}
boolean  AspuHrCalSource::CheckOffset()
{
    boolean result = (boolean)TRUE;
    AS_Stages source_stage(HR_SOURCE_SIDE, channel,FALSE);
    unsigned32 CalDAC;
    tr_float_t CalculatedOffset, times;
    tr_float_int32 dac_lsb = .066/4095           ;  // .03V / 4095
    int32 j, k, m, n; // j = s1, k = s2 , m = s3, n = s4
    
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << endl << "---------  Check Source Offset Calibration ---------" << endl;
    // Check down to .5 gain so only look at indices 0 to 9.  Fix this so that
    // it will look all the way to 36.
    for (int i = 0 ; i < 36; i++)
    {
        source_stage = sgain_mappings[i].binary;
        //    source_stage.GetStages(&j, &k, &m, &n);
        source_stage.GetIndices(&j, &k, &m, &n);
        //     if (m == 0)
        //        m =-3;
       

        CalculatedOffset = Sour_Ratio[n] *
                           ( Sour_Ratio[m] *
                             (Sour_Ratio[k] * Sour_Delta[j] + Sour_Delta[k])
                              + Sour_Delta[m])
                           + Sour_Delta[n] + Sour_Off[0];
        
        times = Sour_Ratio[j]*Sour_Ratio[k]*Sour_Ratio[m]
                         *Sour_Ratio[n]*Sour_Gain[0];
        //        CalDAC =((1/dac_lsb) * (1/Sour_Off_Gn)
        //        *CalculatedOffset/times);
        CalDAC = 0x800 + int32(CalculatedOffset/Sour_Off_Gn);
        if ((hr_debug) || (DiagDatalog::DatalogAll()))
        {
            cout << "At Gain of " << times  << ", Offset DAC will be 0x" << hex
                 << CalDAC << ".  Calculated Source Offset is " <<
                CalculatedOffset  << "V" << endl;
        }

        if ((CalDAC > 0xFFF) || (CalDAC < 0x000))
        {
            result = (boolean)FALSE;
            if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
                cout << err_str << "  Source Offset Value is OUT-OF-RANGE." << endl;
        }
    }

    if (hr_debug)
        cout << "--------- End Source CheckOffset -----------" << endl << endl;   
    return result;
}

int  AspuHrCalSource::HrCalibrate(hp3458a * calibrator)
{
    int tmp_result[10];
    int result = 5;
    
    int i;
    
    if (hr_debug)
    {
        cout << "***************** Begin Source HrCalibrate ***********" << endl
             << endl;
    }
    hp = calibrator;
   tmp_result[0] = CalDiffOffset();
   ReportSummary[DIFFOFF] = tmp_result[0];
   
   tmp_result[7] = CalDiffGain();
   ReportSummary[DIFFGAIN] = tmp_result[7];
       
    tmp_result[8] = CalDC_C_Shift();
    ReportSummary[SCOARSE] = tmp_result[8];
    
    tmp_result[9] = CalDC_F_Shift();
    ReportSummary[SFINE] = tmp_result[9];

    tmp_result[1] = CalSourOffset();
 
    tmp_result[3] = CalOffsetDACGain();
    ReportSummary[SOFFDACGAIN] = tmp_result[3];

    tmp_result[4] = CalGainDACGain();
    ReportSummary[SGAINDACGAIN] = tmp_result[4];

    tmp_result[5] = CalSourGain();
    
    if (CheckOffset())
        tmp_result[2] = 1;
    else
        tmp_result[2] = 0;
    if ((tmp_result[2]== 1) && (tmp_result[1] == 1))
        ReportSummary[SOFFSET] = 1;
    else
        ReportSummary[SOFFSET] = 0;
    
    if (CheckGain())
        tmp_result[6] = 1;
    else
        tmp_result[6] = 0;
    if ((tmp_result[5] == 1) && (tmp_result[6] == 1))
        ReportSummary[SGAINC] = 1;
    else
        ReportSummary[SGAINC] = 0;


    // In order for the calibration to pass, all tests must pass.
    for (  i = 0; i < 10 ; i++)
    {
     
        if (result != 0)
        {
            if ((result == 1) && (tmp_result[i] == 5))  
                result = 0;
            else
                result = tmp_result[i];
        }   
        if (hr_debug && !DiagDatalog::DatalogAll())
        {
            cout << "Source Calibration " << i << " result is: " <<
                tmp_result[i] << endl;
        }
    }  
    if (Toc)
        Toc->SubmitSection(this, ASPUHR_SOURCE_SECTION);

    if (hr_debug)
    {
        cout << "***************** End Source HrCalibrate ***********" << endl
             << endl;
    }
    
    return result;
}

AspuHrCalMeasure::AspuHrCalMeasure(EVf_FlexToc *subToc, FILE *dbg, int32
                                   inst_num, int32 hd, int32 test_chnnl,EVk_aspuhr_cal_t *ct, boolean do_default):
  EVf_Section(EVf_ASPUHR_MEASURE_ID)
{
    Dbg = dbg;
    Toc = subToc;
    instance = inst_num;
    channel = test_chnnl;
    head = hd;
    hp = NULL;
    int i = 0;
    
    if (do_default || !subToc)
    {
        for (i = 0; i < 9; i++)
        {
            meas_Gain[i] = mgain_defaults[i];
            meas_Off[i] = 0.0;
            meas_Delta[i] = 0.0;
            meas_Ratio[i] = meas_Gain[i]/meas_Gain[0];
        }
        for (; i < 12; i++)
        {
            meas_Gain[i] = 1.0;
            meas_Off[i] = 0.0;
            meas_Delta[i] = 0.0;
            meas_Ratio[i] = 1.0;
        }
        meas_Off_Gn = 1.0;
        meas_C_Shift = 0.0;
        meas_F_Shift = 0.0;
        //        meas_C_Shift_Off = TR_NO_FLOAT;
        if (subToc)
            subToc->SubmitSection(this, ASPUHR_MEASURE_SECTION);
    }
    else
        subToc->RetrieveSection(this, ASPUHR_MEASURE_SECTION);
    GetCalEntries(ct);
}
    
AspuHrCalMeasure::~AspuHrCalMeasure()
{

}
void   AspuHrCalMeasure::StuffMeasGain(EVk_aspuhr_cal_t * array)
{
    if (array == NULL)
        return;
    for (int i= 0; i < 9; i++)
    {
        array->meas_Gain[i] = meas_Gain[i];
        array->meas_Ratio[i] = meas_Ratio[i];
    }
}

void AspuHrCalMeasure::GetCalEntries (EVk_aspuhr_cal_t* array)
{
    if (array == NULL) return;
    
    for (int i = 0; i < 9; i++)
    {
        array->meas_Gain[i] = meas_Gain[i];
        array->meas_Off[i] = meas_Off[i];
        array->meas_Ratio[i] = meas_Ratio[i];
        array->meas_Delta[i] = meas_Delta[i];
    }
    array->meas_Off_Gn = meas_Off_Gn;
    array->meas_C_Shift = meas_C_Shift;
    array->meas_F_Shift = meas_F_Shift;
    //    array->meas_C_Shift_Off = meas_C_Shift_Off;
}

int  AspuHrCalMeasure::CalMeasGain()
{
    int result = 5;
    const short meas_array_size = 100, SampleSize = 5;
    tr_float_t tmpV, times;
    int32 dac_value, adj, fine, coarse;
    tr_float_t default_gain, Vout1 = 0.0, Vout2 = 0.0, Vin1 = 0.0, Vin2 =0.0;

    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);

    if (hp == NULL) return result;
    result = 1;
    
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
    {
        cout << endl << " ------------------  Calibrating Measure Gain --------------- " <<
            endl;
    }
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_HIGH_CAL_ON,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_ON,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_S_HIGH , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
    
    if (hp != NULL)
       ConnectHP(channel);

    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-pass the ASPUHR Filter.

    fine = (0x800 - int32(meas_C_Shift/(20.2/4095)) << 4) | 9;
    coarse = (0x800 - int32(meas_F_Shift/(.214/4095)) << 4) | 0xA;

    source_stages = sgain_pos_000db;  // automatically writes the SGAIN to 0db.

    if (hp)
        hp->setup_dcvoltage(autorange, 18.3E-3);

    int index = 0;
    for (index  = 0; (index < 9) ; index++ )
    {
        measure_stages.write();       // Write the current measure gain
        // settings.
        tr_write_int( MDCTRIM, TCH(channel), fine, 0);  // DAC B
        tr_write_int( MDCTRIM, TCH(channel), coarse, 0);  // DAC C
        if (hr_debug)
        {
            cout << endl;
            cout << " -------------------------  " << endl;
            measure_stages.print();
        }
        times =  measure_stages.GetTimes();   // This is the expected Gain

        // Determine and set thumbnail offset.  This could be done a lot
        // smarter, but I want to make the code simple and functional for now.
        // This thumbnail is necessary to prevent out of ranges being sent to
        // the ADC.
        if (!EVt_CONNECTED_TO_TESTER)
            tmpV = 0.0;
        else if (SourceMeasureADC(channel, 0x20000, TRUE, &tmpV, meas_array_size,
                            15E-3*times) == FALSE)
        {
            tmpV = 0.0;
            cout << err_str <<
                "Measure Gain Calibration **FAILED** thumbnail setting" << endl;
            result = 0;
        }
        else
        {
            if (hr_debug)
                cout << "Thumbnail is: " << tmpV/times << endl;
        }
        // This is the value in volts - pre-gain
        tmpV = tmpV/times;
        adj = int32(tmpV/LSB_18);    // This should be the value of  what
        // was measured in 18bit dac units.
        if (hr_debug)
            cout << "Adjustment is: " << adj << endl;
        // begin normal gain calibration here...
        tr_float_t tmp_dac = 3.75;
        if (times > 1.0)
            tmp_dac = (3.75/times);
        
        dac_value = int32(0x20000 - (tmp_dac)/LSB_18 + adj);

        if ((dac_value > 0x3FFFF) || ( dac_value < 0x00000))
        {
            result = 0;
            cout << err_str << "Sourcing value is too large to source: 0x" << hex
                 << dac_value << endl;
            dac_value = 0x20000;            
        }
        if (!EVt_CONNECTED_TO_TESTER)
            Vin1 = tmp_dac;
        else if (SourceMeasureHP(channel, dac_value,TRUE, &Vin1,
                                 SampleSize, 15E-3*times, hp) == FALSE)
        {
            cout << err_str << "CalMeasGain **FAILED** first measurement. " << endl;
            result = 0;
        }
        
        // Now that the input into the measure side has been measured, find out
        // what the meausre side's ADC measured.

        if (!EVt_CONNECTED_TO_TESTER)
            Vout1 = tmp_dac * times;
        else if (MeasureADC( channel, &Vout1, meas_array_size, 15E-3*times)== FALSE)
        {
            result = 0;
            cout << err_str <<
                "Measure Gain Calibration **FAILED** first ADC measurement." << endl;

        }
        
        dac_value = int32(0x20000 + (tmp_dac)/LSB_18 + adj);
        if ((dac_value > 0x3FFFF) || ( dac_value < 0x00000))
        {
            if ((hr_debug) || (F_log) || (DiagDatalog::DatalogAll()))
               cout << err_str << " Value 0x" << dac_value << " is too large to source."<< endl;

            result = 0;
            dac_value = 0x20000;
        }
        if (!EVt_CONNECTED_TO_TESTER)
            Vin2 = -tmp_dac;
        else if (SourceMeasureHP(channel, dac_value,TRUE, &Vin2,
                                 SampleSize, 15E-3*times, hp) == FALSE)
        {
            cout << err_str << "CalMeasGain **FAILED** second measurement. " << endl;
            result = 0;
        }
        
        // Now that the input into the measure side has been measured, find out
        // what the meausre side's ADC measured.
        
        if (!EVt_CONNECTED_TO_TESTER)
            Vout2 = -tmp_dac * times;
        else if (MeasureADC( channel, &Vout2, meas_array_size, 15E-3*times)== FALSE)
        {
            result = 0;
            cout << err_str <<
                "Measure Gain Calibration **FAILED** second ADC measurement." << endl;

        }
        
        // Watch out for divide by zero!
        
        if (Vin1 == Vin2)
        {
            result = 0;
            meas_Gain[index] = TR_NO_FLOAT;
            if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
                cout << err_str <<
                    " Vin1 == Vin2.  This will cause a divide by zero!" <<
                    endl;
        }
        else
        {
           meas_Gain[index] = (Vout1 - Vout2) / (Vin1 - Vin2);
           if (!EVt_CONNECTED_TO_TESTER)
              meas_Gain[index] = 1.0;
           
            if (hr_debug && !DiagDatalog::DatalogAll())
            {
                cout << "Meas_Gain[" << index << "] = " << meas_Gain[index]
                     << endl;
            }
            measure_stages++;
        }
    }
    
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_OFF, M_LOW_GND, M_NO_CONNECT, M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
    
   default_gain = meas_Gain[0];
   if ((default_gain == 0 ) || (default_gain == TR_NO_FLOAT))
   {
       if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
           cout << err_str << " default gain error" << endl;
       result = 0;
   }
   else
   {
       if ((hr_debug) || (DiagDatalog::DatalogAll()))
           cout << "meas_Ratios are:           meas_Gains are:   "<< endl;
       for (index = 0; index < 9; index++)
       {
           meas_Ratio[index] = meas_Gain[index] / default_gain;
           if ((hr_debug) || (DiagDatalog::DatalogAll()))
               cout << index << INDENT1 << meas_Ratio[index] << INDENT2 << meas_Gain[index] << endl;
       }

   }


   if (result != 0)
       result = 1;
    if (hr_debug)
        cout << "------  Leaving CalMeasGain --------" << endl;
    DisconnectHP(channel);
   return result;
}


int  AspuHrCalMeasure::CalMeasOffset()
{
    int result = 5;
    const short meas_array_size = 1000;
    unsigned int i;
    unsigned32 fine, coarse;
    tr_float_t default_offset, Vadc, sum, tmpV, times;
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);
    AS_Stages thumbnail_stages(HR_MEASURE_SIDE,channel);
    AS_Stages source_stages(HR_SOURCE_SIDE,channel);
//    etic_debug = 0;
    boolean first = (boolean)TRUE;
    
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << endl << "------  Calibrating Measure Offset --------" << endl;
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_GND , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);     

    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-pass the ASPUHR Filter.

    coarse = (0x800 - int32(meas_C_Shift/(20.2/4095)) << 4) | 9;
    fine = (0x800 - int32(meas_F_Shift/(.214/4095)) << 4) | 0xA;
    
    source_stages = sgain_pos_000db;  // automatically writes the SGAIN to 0db.

    if (hr_debug)
    {
        thumbnail_stages = mgain_pos_000db; // Set the measure gain stages to 0d
        tr_write_int( MDCTRIM, TCH(channel), fine, 0);  // DAC B
        tr_write_int( MDCTRIM, TCH(channel), coarse, 0);  // DAC C
        for (int j = 0; j < 5; j++)
        {
            MeasureADC( channel, &tmpV ,meas_array_size,15E-3);
            cout << "    0dB setting offset is: " << tmpV << endl;
        }
    }

    int index = 0; 
    for (index  = 0; (index < 9) ; index++ )
    {
        measure_stages.write();       // Write the current measure gain

        tr_write_int( MDCTRIM, TCH(channel), fine, 0);  // DAC B
        tr_write_int( MDCTRIM, TCH(channel), coarse, 0);  // DAC C

        if (hr_debug)
            measure_stages.print();
        times = measure_stages.GetTimes();

        if (!EVt_CONNECTED_TO_TESTER)
        {
            tmpV = 0.0;
            sum = 0.0;
            for (i = 0; i < meas_array_size; i++)
            {
                if (i % 2)
                    tmpV = 0 + (index * 1e-6) + (i * ((1/meas_array_size) * 1e-3));
                else
                    tmpV = 0 + (index * 1e-6) - (i * ((1/meas_array_size) *
                                                      1e-3));
                sum += tmpV;
            }
            Vadc = sum/meas_array_size;
        }       
        else if ( MeasureADC( channel, &Vadc, meas_array_size, 15E-3*times) == FALSE)
        {
            if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log)) 
            {
                cout << err_str << "CalMeasGain FAILED." << endl;
            }
            result = 0;
        }
    
             
        if (hr_debug)
        {
            cout << "Average offset (Not adjust for gain): " << dec << Vadc <<  endl;
        }        
        
        meas_Off[index] = Vadc;
   
        measure_stages++;
    }
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_OFF, M_LOW_GND, M_NO_CONNECT, M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);
    
    default_offset = meas_Off[0];
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << "meas_Deltas are:          meas_Offs are: "<< endl;
    for (index = 0; index < 9; index++)
    {
        meas_Delta[index] = meas_Off[index] - default_offset;
        if ((hr_debug) || (DiagDatalog::DatalogAll()))
        {
            cout << index << "\t" << meas_Delta[index] << "\t\t" <<
                meas_Off[index] << endl;
        }
    }
    if (result != 0)
        result = 1;
    if (hr_debug)
        cout << "------  Leaving CalMeasOffset --------" << endl;

    return result;
}

int  AspuHrCalMeasure::CalOffsetDACGain()
{   
    const short meas_array_size = 100;
    int32 dac_value;
    tr_float_t Vadc1, Vadc2;    
    
    int result = 5;

    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << endl << "------  Calibrating Measure Offset DAC Gain --------" << endl;
  
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);

    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_GND , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);     


    measure_stages = mgain_pos_000db;
    // Both Measure High and Measure Low are connected to ground
    if (hr_debug)    // Vadc1 is the value from the ADC
    {
        dac_value = (0x800 - int32(meas_C_Shift/(20.2/4095)) << 4) | 9;
        tr_write_int( MDCTRIM, TCH(channel), dac_value, 0);  // DAC B

        dac_value = (0x800 - int32(meas_F_Shift/(.214/4095)) << 4) | 0xA;
        tr_write_int( MDCTRIM, TCH(channel), dac_value, 0);  // DAC C

        tr_write_int( MDCTRIM, TCH(channel), 0X800B, 0);  // DAC D
        MeasureADC(channel, &Vadc1, meas_array_size, 15E-3);
        if (!EVt_CONNECTED_TO_TESTER)
            Vadc1 = 100e-3;
        cout << "Vadc before the write is: " << Vadc1 << endl;
    }
        // Vin1 is +.75 * the DAC's FSR
    dac_value = 512;    
    tr_write_int( MDCTRIM, TCH(channel), (dac_value << 4) | 0xB, 0);  // DAC D
    MeasureADC(channel, &Vadc1, meas_array_size, 15E-3);

    if (!EVt_CONNECTED_TO_TESTER)
        Vadc1 = 100e-3;
                        
    // Vin2 is -.75 * the DAC's FSR
    dac_value = 3584;    
    tr_write_int( MDCTRIM, TCH(channel), (dac_value << 4) | 0xB, 0);  // DAC D
    // Vadc2 is the value from the ADC
    MeasureADC(channel, &Vadc2, meas_array_size, 15E-3);

    if (!EVt_CONNECTED_TO_TESTER)
        Vadc2 = -100e-3;

    tr_float_t dac_lsb =  0.03/4095;
    tr_float_t Vin1 = (2048-512) *dac_lsb;  
    tr_float_t Vin2 = (2048-3584) * dac_lsb;
    meas_Off_Gn = (Vadc2 - Vadc1) / (Vin2 - Vin1);
    if (!EVt_CONNECTED_TO_TESTER)
       meas_Off_Gn =1.0;
    
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
    {
        cout << "Vout1: " << Vadc1  << " Vout2: " << Vadc2 << endl;
        cout << "Vin1: " << Vin1 << " Vin2: " << Vin2 << endl;
        cout << "Measure Offset DAC's lsb is: " << dac_lsb << endl;
        cout << "meas_Off_Gn: " << meas_Off_Gn << endl;
    }
    //    meas_Off_Gn = (Vadc2 - Vadc1) / ((0xe00 - 0x200)* (.03/4095));  // Assumming that the measure's
    // gain is set to 1
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
    {
        cout << "Measure Cal Offset DAC Gain is: " << meas_Off_Gn << endl;
        //        cout << " ---------Leaving Measure CalOffsetDACGain  ----------------  " << endl;
    }
    if (result != 0)
        result = 1;

    return result;   
}

int  AspuHrCalMeasure::CalDC_C_Shift()
{
    int result = 5;
    tr_float_t dac_lsb = 20.2/4095, times = 1.0;
    tr_float_t Vout1 = 0.0, Vout2 = 0.0, Vout3 = 0.0;    
    const short SampleSize = 1000;
    tr_float_t meas_C_Shift_Off = 0.0, meas_C_Shift_Gain = 1.0;
    int32 dac_value = 0x800;
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);

    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_GND , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);     

    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-Pass the ASPUHR Filter.
    measure_stages = mgain_pos_000db;
    times = measure_stages.GetTimes();
    // Both Measure High and Measure Low are connected to ground
    if (hr_debug)
        cout << endl << "---------  Begin Measure CalDC_C_Shift ---------" <<
            endl;

    tr_write_int( MDCTRIM, TCH(channel), (0x800 << 4) | 9, 0);  // DAC B

    if (MeasureADC( channel, &Vout1, SampleSize, 15E-3*times) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Measure Coarse DC Shift Calibration FAILED first measurement." << endl;
    }

    meas_C_Shift_Off = Vout1/times;
    measure_stages = mgain_neg_060db;
    times = measure_stages.GetTimes();

    tr_write_int( MDCTRIM, TCH(channel), (0x200 << 4) | 9, 0);  // DAC B
    if (MeasureADC( channel, &Vout2, SampleSize, 15E-3*times) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Measure Coarse DC Shift Calibration FAILED second measurement." << endl;
    }
    tr_write_int( MDCTRIM, TCH(channel), (0xE00 << 4) | 9, 0);  // DAC B

    if (MeasureADC( channel, &Vout3, SampleSize, 15E-3*times) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Measure Coarse DC Shift Calibration FAILED third measurement." << endl;
    }

    meas_C_Shift_Gain = (Vout3 - Vout2)/((0xE00 - 0x200)*dac_lsb * times);
    meas_C_Shift = meas_C_Shift_Off;
    dac_value = 0x800 - int32(meas_C_Shift/dac_lsb);

    if ((dac_value >= 0x000) && (dac_value <= 0xFFF) && (result != 0))
    {
        tr_write_int( MDCTRIM, TCH(channel), (dac_value << 4) | 9, 0);  // DAC B

        if (hr_debug)
        {
            measure_stages = mgain_pos_000db;
            tr_write_int( MDCTRIM, TCH(channel), (dac_value << 4) | 9, 0);
            // DAC B

            times = measure_stages.GetTimes();
            cout << "meas_C_Shift_Gain is: " << meas_C_Shift_Gain << endl;
            cout << "meas_C_Shift_Off is: " << meas_C_Shift_Off << endl;
            cout << "dac_value is: 0x" << hex << dac_value << endl;
            cout << "dac_lsb is: " << dec << dac_lsb << endl;
            cout << "Checking Measure Coarse Setting...." << endl;
            for (int j = 0; j < 5; j++)
            {
                MeasureADC( channel, &Vout1, SampleSize, 15E-3*times);
                cout << "Voltage measured (adjusted by gain): " << Vout1/times
                     << endl;
            }
            cout << " ---------Leaving Measure CalDC_C_Shift  ----------------  " <<
                endl;
        }
    }
    else if (result == 0)
        meas_C_Shift = 0.0;
    else
    {
        result = 0;
        if (hr_debug  || DiagDatalog::DatalogAll() || F_log)
        {
            cout << "Measure Coarse DC Shift Calibration FAILED. " << endl;
            cout << "DAC Value is out of range. " << endl;
        }
    }
    if (result != 0)
        result = 1;
    return result;    
}

int  AspuHrCalMeasure::CalDC_F_Shift()
{
    int result = 5;
    tr_float_t dac_lsb = .214/4095;
    tr_float_t Vout1 = 0.0, Vout2 = 0.0, Vout3 = 0.0;    
    const short SampleSize = 1000;
    tr_float_t meas_F_Shift_Off = 0.0, meas_F_Shift_Gain = 1.0;
    int32 dac_value = 0x800, coarse;
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel);
    
    ConnectAspuHRRelays(SCON, channel, S_SH_OFF, S_TH_GND, S_RANGE_2, S_CAL_OFF,
                        S_SENSE_OFF, S_LOW_OFF, S_HIGH_OFF );
    
    ConnectAspuHRRelays(MCON, channel, M_OFFSET_S_HIGH_OFF, M_TH_REF_GND_OFF,
                        M_TH_GND_ON, M_LOW_GND, M_HIGH_GND , M_HIGH_POGO_OFF,
                        M_LOW_POGO_OFF);     
    tr_write_int( FPROG, TCH(channel), FPROG_BYPASS , 0);  // By-Pass the ASPUHR Filter.
 
    measure_stages = mgain_pos_000db;

    tr_float_t times = measure_stages.GetTimes();
    // Both Measure High and Measure Low are connected to ground
    if (hr_debug)
        cout << endl << "---------  Begin Measure CalDC_F_Shift ---------" <<
            endl;
    coarse = 0x800 - int32(meas_C_Shift/(20.2/4095));
    tr_write_int( MDCTRIM, TCH(channel), (coarse << 4) | 9, 0);  // DAC B

    tr_write_int( MDCTRIM, TCH(channel), (0x800 << 4) |  0xA, 0);  // DAC C

    if (MeasureADC( channel, &Vout1, SampleSize, 15E-3) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Measure Fine DC Shift Calibration FAILED first measurement." << endl;
    }
    meas_F_Shift_Off = Vout1;

    tr_write_int( MDCTRIM, TCH(channel), (0x200 << 4) | 0xA, 0);  // DAC C

    if (MeasureADC( channel, &Vout2, SampleSize, 15E-3) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Measure Fine DC Shift Calibration FAILED second measurement." << endl;
    }
    tr_write_int( MDCTRIM, TCH(channel), (0xE00 << 4) |  0xA, 0);  // DAC C

    if (MeasureADC( channel, &Vout3, SampleSize, 15E-3) == FALSE)
    {
        result = 0;
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << "Measure Fine DC Shift Calibration FAILED third measurement." << endl;
    }
    // Yes, this looks weird, but...
    // Vin1 = (0x200 - 0x800) * dac_lsb because 0x200 is negative
    // Vin2 = (0xE00 - 0x800) * dac_lsb and 0xE00 is positive
    // (0xE00 - 0x800) * dac_lsb - (0x200 - 0x800) * dac_lsb
    meas_F_Shift_Gain = (Vout3 - Vout2)/((0xE00 - 0x200)*dac_lsb);
    meas_F_Shift = -meas_F_Shift_Off;
    dac_value = 0x800 - int32(meas_F_Shift/dac_lsb);

    if ((dac_value >= 0x000) && (dac_value <= 0xFFF) && (result !=0))
    {
        tr_write_int( MDCTRIM, TCH(channel), (dac_value << 4) | 0xA, 0);  // DAC C

        if (hr_debug)
        {
            cout << "meas_F_Shift_Gain is: " << meas_F_Shift_Gain << endl;
            cout << "meas_F_Shift_Off is: " << meas_F_Shift_Off << endl;
            cout << "dac_value is: 0x" << hex << dac_value << endl;
            cout << "dac_lsb is: " << dec << dac_lsb << endl;
            cout << "Checking Measure Fine Setting...." << endl;
            for (int j = 0; j < 5; j++)
            {
                MeasureADC( channel, &Vout1, SampleSize, 15E-3);
                cout << "Voltage measured: " << Vout1 << endl;
            }
            cout << " ---------Leaving Measure CalDC_F_Shift  ----------------  " <<
                endl;
        }
    }
    else if (result == 0)
        meas_F_Shift = 0.0;
    else
    {
        result = 0;
        if (hr_debug  || DiagDatalog::DatalogAll() || F_log)
        {
            cout << "Measure Coarse DC Shift Calibration FAILED. " << endl;
            cout << "DAC Value is out of range. " << endl;
        }
    }
    if (result != 0)
        result = 1;
    return result;    
}
// The purpose of this function is to verify that the collected gains are close 
// to what is expected.  
boolean  AspuHrCalMeasure::CheckGain()
{
    boolean result = TRUE;
    int32 j, k, m, n; // j = s1, k = s2 , m = s3, n = s4
    tr_float_t CalculatedGain;
    boolean print_data;
    
    AS_Stages measure_stages(HR_MEASURE_SIDE,channel, FALSE);
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << endl << "---------  Check Measure Gain ---------" << endl;
    
    for (int i = 0 ; (i < 36); i++)
    {
        measure_stages = mgain_mappings[i].binary;
        //        measure_stages.GetStages(&j, &k, &m, &n);
        measure_stages.GetIndices(&j, &k, &m, &n);
        
        CalculatedGain = meas_Ratio[j]*meas_Ratio[k]*meas_Ratio[m]
                         *meas_Ratio[n]*meas_Gain[0];
        if (!EVt_CONNECTED_TO_TESTER)
           CalculatedGain = measure_stages.GetTimes();
        
        print_data = FALSE;
        if (!(( CalculatedGain<= measure_stages.GetTimes() * 1.5)
              && ( CalculatedGain>= measure_stages.GetTimes()* 0.5)))
        {
            if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log)) {
                cout << err_str << " Measure Gain OUT-OF-RANGE." << endl;
            }
            result = FALSE;
        }
        if ((hr_debug) || (DiagDatalog::DatalogAll()) || (print_data))
        {
            cout << "meas_Gain is: " << CalculatedGain << " it should be: " <<
                measure_stages.GetTimes() << " Error is: " <<
                CalculatedGain/measure_stages.GetTimes() <<  endl;
        }
    }

    if (hr_debug)
        cout << "--------- End Measure CheckGain -----------" << endl << endl;

    return result;
}

boolean  AspuHrCalMeasure::CheckOffset()
{
    boolean result = TRUE;
    AS_Stages measure_stage(HR_MEASURE_SIDE, channel,FALSE);
    unsigned32 CalDAC = 0;
    tr_float_t CalculatedOffset = 0, times = 0;
    tr_float_int32 dac_lsb = .00000732601;  // .03V / 4095
    int32 j, k, m, n; // j = s1, k = s2 , m = s3, n = s4
    
    if ((hr_debug) || (DiagDatalog::DatalogAll()))
        cout << endl << "---------  Checking Measure Offset ---------" << endl;
    
    for (int i = 0 ; i < 36; i++)
    {
        measure_stage = mgain_mappings[i].binary;
        //    measure_stage.GetStages(&j, &k, &m, &n);
       measure_stage.GetIndices(&j, &k, &m, &n);
        //     if (m == 0)
        //       m =-3;
 
        CalculatedOffset = meas_Ratio[n] *
                           ( meas_Ratio[m] *
                             (meas_Ratio[k] * meas_Delta[j] + meas_Delta[k])
                              + meas_Delta[m])
                           + meas_Delta[n] + meas_Off[0];
        times = meas_Ratio[j]*meas_Ratio[k]*meas_Ratio[m]
           *meas_Ratio[n]*meas_Gain[0];
        if (!EVt_CONNECTED_TO_TESTER)
           times = measure_stage.GetTimes();
        
        // This is another weird thing...
        // The value 0x000 in the Measure Offset DAC is positive whereas the
        // value 0xFFF is negative.  If you have a negative offset, you must
        // write a lower number to the offset DAC thus causing it to put out a
        // more positive voltage (i.e., you get the corrected offset. Therefore
        // the proper operation is to add 0x800.
        CalDAC = 0x800 + int32(((1/dac_lsb) * (1/meas_Off_Gn) *CalculatedOffset/times));
        if ((hr_debug) || (DiagDatalog::DatalogAll()))
        {
            cout << "At Gain of " << times  << ", Offset DAC will be 0x" << hex
                 << CalDAC << ".  Calculated Offset at ADC is " << dec <<
                CalculatedOffset << "V, Calculated Offset at Measure input is " <<
                (1/meas_Off_Gn) *CalculatedOffset/times  << "V" << endl;
        }

        if (CalDAC > 0xFFF)
        {
            result = FALSE;
            if ((hr_debug) || (DiagDatalog::DatalogAll()) || (F_log))
                cout << err_str << "  Measure Offset Value is OUT-OF-RANGE." << endl;
        }
    }

    if (hr_debug)
        cout << "--------- End Measure CheckOffset -----------" << endl <<
            endl;


    return result;
}

int  AspuHrCalMeasure::HrCalibrate(hp3458a * calibrator)
{
    int result = 5;
    int tmp_result[7];

    if (hr_debug)
    {
        cout << "***************** Begin Measure HrCalibrate for Channel " <<
            dec << channel << " ***********" << endl << endl;
    }
    hp = calibrator;
    int i = 0;
    for (i = 0 ; i < 7 ; i ++)
        tmp_result[i] = 5;

    tmp_result[5] = CalDC_C_Shift();
    ReportSummary[MCOARSE] = tmp_result[5];
    
    tmp_result[6] = CalDC_F_Shift();
    ReportSummary[MFINE] = tmp_result[5];

    tmp_result[2] = CalMeasOffset();

    tmp_result[0] = CalMeasGain();
    if (CheckGain())
        tmp_result[1] = 1;
    else
        tmp_result[1] = 0;
    if ((tmp_result[0] == 1) && (tmp_result[1] == 1))
        ReportSummary[MGAINC] = 1;
    else
        ReportSummary[MGAINC] = 0;
    tmp_result[4] = CalOffsetDACGain();

    if ( CheckOffset())
        tmp_result[3] = 1;
    else
        tmp_result[3] = 0;
    
    if ((tmp_result[2] == 1) && (tmp_result[3] == 1))
        ReportSummary[MOFFSET] = 1;
    else
        ReportSummary[MOFFSET] = 0;

    // In order for the calibration to pass, all tests must pass.
    for (  i = 0; i < 7 ; i++)
    {
        if (result != 0)
        {
            if ((result == 1) && (tmp_result[i] == 5))  
                result = 0;
            else
                result = tmp_result[i];
        }   
        if (hr_debug)
        {
            cout << "Measure Calibration " << i << " result is: " <<
                tmp_result[i] << endl;
        }
    }  
    if (Toc)
        Toc->SubmitSection(this, ASPUHR_MEASURE_SECTION);
    if (hr_debug)
    {
        cout << "***************** End of Measure HrCalibrate for Channel " <<
            channel << " ***********" << endl << endl;
    }

    return result;
}

int  AspuHrCalMeasure::Summary()
{
    int result = 5;
    
    for (int i = MOFFSET; i < MOFFDACGAIN; i++)
    {
        if (ReportSummary[i] == 0)
        {
            result = 0;
            if (hr_debug || DiagDatalog::DatalogAll())
                cout << INDENT3 << " ** FAILED ** " <<   HrTestNames[i] << endl;
        }
        else if (ReportSummary[i] == 1)
        {
            if (result != 0)
                result = 1;
            if (hr_debug || DiagDatalog::DatalogAll())
                cout << INDENT3<< "PASSED " <<  HrTestNames[i] << endl;
        }
        else
        {
            result = 0;
            if (hr_debug || DiagDatalog::DatalogAll())
                cout << INDENT3 <<   HrTestNames[i] << " was not run." << endl;
        }
    }

    return result;
}
void AspuHrCalMeasure::DebugDump (FILE * df, unsigned int indent) const
{
    TR_DEBUG2 (FLEX_FILE, BIT_13, FALSE, "\nAt    AspuHrCalMeasure::DebugDump(%08x,%d)",
               df, indent);
    fprintf (df, "%s%s::DebugDump()\n", BaseSymbol::Indent (indent), Id ());
    int i = 0;
    for (i = 0; i < 9; i++)
        fprintf (df, "%s            meas_Gain[%d]: %f\n", BaseSymbol::Indent
                 (indent), i, meas_Gain[i]);
     for (i = 0; i < 9; i++)
        fprintf (df, "%s            meas_Delta[%d]: %f\n", BaseSymbol::Indent
                 (indent), i, meas_Delta[i]);
    for (i = 0; i < 9; i++)
        fprintf (df, "%s            meas_Off[%d]: %f\n", BaseSymbol::Indent
                 (indent), i, meas_Off[i]);
    for (i = 0; i < 9; i++)
        fprintf (df, "%s            meas_Ratio[%d]: %f\n", BaseSymbol::Indent
                 (indent), i, meas_Ratio[i]);
           
    fprintf (df, "%s            meas_Off_Gn: %f\n",
             BaseSymbol::Indent(indent),meas_Off_Gn );
    fprintf (df, "%s           meas_C_Shift:  %f\n",
             BaseSymbol::Indent(indent),meas_C_Shift );
    fprintf (df, "%s            meas_F_Shift:  %f\n",
             BaseSymbol::Indent(indent),meas_F_Shift );
    //    fprintf (df, "%s            meas_C_Shift_Off:  %f\n",
    //             BaseSymbol::Indent(indent),meas_C_Shift_Off );
}

int AspuHrCalMeasure::FlexWrite()
{
    int at = ftell(file_ptr);
    int bytes_written = 0;
    TR_DEBUG2 (FLEX_FILE, BIT_2, FALSE, "Enter AspuHrCalMeasure::FlexWrite() %s at %08x",Id(),at);
    EVf_Section::FlexWrite();
    bytes_written += FLWriteFloat(meas_Off_Gn);
    int i = 0;
    for (i = 0; i < 9; i++)
        bytes_written += FLWriteFloat(meas_Gain[i]);
    for ( i = 0; i < 9; i++)
        bytes_written += FLWriteFloat(meas_Off[i]);
    for ( i = 0; i < 9; i++)
        bytes_written += FLWriteFloat(meas_Delta[i]);
    for ( i = 0; i < 9; i++)
        bytes_written += FLWriteFloat(meas_Ratio[i]);               
    bytes_written += FLWriteFloat(meas_C_Shift);
    bytes_written += FLWriteFloat(meas_F_Shift);
    //    bytes_written += FLWriteInt32(meas_C_Shift_Off);
    TR_DEBUG0 (FLEX_FILE, BIT_2, FALSE, "Exit  AspuHrCalMeasure::FlexWrite()");
    return bytes_written;
}

int AspuHrCalMeasure::FlexRead()
{
    TR_DEBUG2(FLEX_FILE,BIT_3,FALSE,"Enter AspuHrCalMeasure::FlexRead() %s at %08x",Id(),ftell(file_ptr));
    int io_stat = 0;
    EVf_Section::FlexRead();
    io_stat += FLReadFloat(meas_Off_Gn);
    io_stat += FLReadFloatArray(meas_Gain,9);
    io_stat += FLReadFloatArray(meas_Off,9);
    io_stat += FLReadFloatArray(meas_Delta,9);
    io_stat += FLReadFloatArray(meas_Ratio,9);
    io_stat += FLReadFloat(meas_C_Shift);
    io_stat += FLReadFloat(meas_F_Shift);
    //    io_stat += FLRead((char*)&meas_C_Shift_Off,sizeof(int));
    TR_DEBUG1(FLEX_FILE, BIT_3, FALSE, "Exit  AspuHrCalMeasure::FlexRead(%08x)",file_ptr);
    return io_stat;
} 

AspuHrCalBoard::AspuHrCalBoard():EVf_Section (EVf_ASPUHR_BOARD_ID)
{

    Instance = 0;
    channel = 0;
    board_status = EMPTY;
    TimeStamp =0;
    serial_number = 0;
    Brd_Toc = NULL;        
    Dbg = 0;
    HrCalSource = NULL;
    HrCalMeasure = NULL;

}

AspuHrCalBoard::AspuHrCalBoard(EVf_FlexToc *subToc, FILE *dbg, int instance,
                               int32 hd, int test_channel,
                               EVk_aspuhr_cal_t * ct, boolean do_default):EVf_Section (EVf_ASPUHR_BOARD_ID)
{
    Instance = instance;
    HeadNumber = hd;
    channel = test_channel;
    board_status = EMPTY;
    TimeStamp = time(0);
    serial_number = instance;
    Brd_Toc = subToc;        
    Dbg = dbg;

    
    if (ct)
    {
        ct->instance = Instance;
        ct->channel = channel;
    }
    if (do_default && subToc)
    {
        
        HrCalSource = new AspuHrCalSource(subToc, Dbg, instance, hd, test_channel,ct,  do_default);
        HrCalMeasure = new AspuHrCalMeasure(subToc, Dbg, instance, hd, test_channel, ct, do_default);
        subToc->SubmitSection(this, ASPUHR_BOARD_SECTION);
    }
    else if (subToc)
    {
        subToc->RetrieveSection(this, ASPUHR_BOARD_SECTION);
        HrCalSource = new AspuHrCalSource(subToc, Dbg, instance, hd, test_channel, ct, do_default);
        HrCalMeasure = new AspuHrCalMeasure(subToc, Dbg, instance, hd, test_channel, ct, do_default);
    }
    else
    {
        HrCalSource = NULL;
        HrCalMeasure = NULL;
    }
}

void AspuHrCalBoard::Summary(void)
{
    int source_result = 5;
    int measure_result = 5;

    cout << INDENT2 << "ASPUHR Channel " << dec << channel << endl;
    if (HrCalSource != NULL)
        source_result = HrCalSource->Summary();
    if (HrCalMeasure != NULL)
        measure_result = HrCalMeasure->Summary();
    
    if ((source_result == 0) || (measure_result == 0))
    {
        cout << INDENT3 << "FAILED Calibration." <<
            endl;
    }
    else if ((source_result == 1) && (measure_result == 1))
    {
        cout << INDENT3 << "PASSED Calibration." <<
            endl;
    }
    else
        cout << INDENT3 << "Unknown status on ASPUHR Channel " << channel << endl;
}

void AspuHrCalBoard::DebugDump (FILE * df, unsigned int indent) const
{
    long tmp_TimeStamp = TimeStamp;
    char tb[32];
    
    TR_DEBUG2 (FLEX_FILE, BIT_13, FALSE, "\nAt    AspuHrCalBoard::DebugDump(%08x,%d)",
               df, indent);
    fprintf (df, "%s%s::DebugDump()\n", BaseSymbol::Indent (indent), Id ());
    fprintf (df, "%s            TimeStamp: %s\n", BaseSymbol::Indent (indent),
             ctime_r((long *)&tmp_TimeStamp, tb));
    fprintf (df, "%s            Instance: %d\n", BaseSymbol::Indent (indent), Instance);
    fprintf (df, "%s            serial_number: %d\n", BaseSymbol::Indent (indent), serial_number);
    fprintf (df, "%s            status:  %d\n", BaseSymbol::Indent(indent), board_status);
    if (HrCalSource)
        HrCalSource->DebugDump();
    if (HrCalMeasure)
        HrCalMeasure->DebugDump();
}

int AspuHrCalBoard::FlexWrite()
{
    int at = ftell(file_ptr);
    int bytes_written = 0;
    TR_DEBUG2 (FLEX_FILE, BIT_2, FALSE, "Enter AspuHrCalBoard::FlexWrite() %s at %08x",Id(),at);
    EVf_Section::FlexWrite();
    bytes_written += FLWriteInt32(TimeStamp);
    bytes_written += FLWriteInt32(Instance);
    bytes_written += FLWriteInt32(channel);
    bytes_written += FLWriteInt32(serial_number);
    bytes_written += FLWriteInt32(board_status);
    TR_DEBUG0 (FLEX_FILE, BIT_2, FALSE, "Exit  AspuHrCalBoard::FlexWrite()");
    return bytes_written;
}

int AspuHrCalBoard::FlexRead()
{
    TR_DEBUG2(FLEX_FILE,BIT_3,FALSE,"Enter AspuHrCalBoard::FlexRead() %s at %08x",Id(),ftell(file_ptr));
    int io_stat = 0;
    EVf_Section::FlexRead();
    io_stat += FLReadInt32(TimeStamp);
    io_stat += FLReadInt32(Instance);
    io_stat += FLReadInt32(channel);
    io_stat += FLReadInt32(serial_number);
    io_stat += FLReadInt32(board_status);
    TR_DEBUG1(FLEX_FILE, BIT_3, FALSE, "Exit  AspuHrCalBoard::FlexRead(%08x)",file_ptr);
    return io_stat;
}

AspuHrCalBoard::~AspuHrCalBoard( )
{
    if (HrCalSource)
        delete HrCalSource;
    if (HrCalMeasure)
        delete HrCalMeasure;
 
}
void AspuHrCalBoard::StuffLinearity(EVk_aspuhr_cal_t * array)
{
    if (array == NULL)
        return;
    if (HrCalSource)
        HrCalSource->StuffLinearity(array);
}
void AspuHrCalBoard::StuffSourGain(EVk_aspuhr_cal_t * array)
{
    if (array == NULL)
        return;
    if (HrCalSource)
        HrCalSource->StuffSourGain(array);
}
void AspuHrCalBoard::StuffMeasure(EVk_aspuhr_cal_t * array)
{
    if (array == NULL)
        return;
    if (HrCalMeasure)
       HrCalMeasure->GetCalEntries(array);
}
void AspuHrCalBoard::StuffSource(EVk_aspuhr_cal_t * array)
{
    if (array == NULL)
        return;
    if (HrCalSource)
       HrCalSource->GetCalEntries(array);
}
void AspuHrCalBoard::StuffMeasGain(EVk_aspuhr_cal_t * array)
{
    if (array == NULL)
        return;
    if (HrCalMeasure)
       HrCalMeasure->StuffMeasGain(array);
}
int AspuHrCalBoard::CalLinearity(hp3458a * calibrator)
{
    int result =  HrCalSource->CalLinearity(calibrator);
    if (result != 5)
    {
        board_status = INVALID;  // The status changes since we calibrated the
                                 // Linearity DACS.  Therefore, the board's data is
                                // is not complete.
        if (Brd_Toc)
            Brd_Toc->SubmitSection(this, ASPUHR_BOARD_SECTION);
    }

    return result;
}

int AspuHrCalBoard::CalMeasure(hp3458a * calibrator)
{
    int result =  HrCalMeasure->HrCalibrate(calibrator);
    if (result != 5)
    {
        board_status = INVALID;    // The status changes since we calibrated the
                                  // Linearity DACS.  Therefore, the board's data is
                                 // is not complete.
        if (Brd_Toc)
            Brd_Toc->SubmitSection(this, ASPUHR_BOARD_SECTION);
    }
    return result;
}
int AspuHrCalBoard::CalSource(hp3458a * calibrator)
{
    int result =  HrCalSource->HrCalibrate(calibrator);
    if (result != 1)
        board_status = INVALID;
    else
        board_status = VALID;
    
    if (Brd_Toc)
        Brd_Toc->SubmitSection(this, ASPUHR_BOARD_SECTION);
    
    return result;
}   

AspuHrCalHead::AspuHrCalHead(bd_info bd_instances[],  int32 headnumber, int32
                             num_bds, boolean dbg_enable, boolean do_calibration): EVf_Section (EVf_ASPUHR_HEAD_ID)
{
    AspuHrCalBoard board;
    AspuHrCalMeasure measure;
    AspuHrCalSource source;
    EVk_aspuhr_cal_t * caltable = NULL;
    int16 load_elements = 0;
    HeadNumber = headnumber;
    NumBoards = num_bds;

    int i;

    TimeStamp = time(0);
    Temp = 0.0;
    Toc = NULL;
    FF = NULL;
    FFC = NULL;
    Dbg = NULL;
    status = 0;
    
    for ( i = 0; i <ASPUHR_PER_HEAD; i++)
         HrCalboards[i] = NULL;
    if (hr_debug)
        cout << "Cal Init passed " << NumBoards << " boards" << endl;
    if (dbg_enable)
    {
        char dbgname[32];

        sprintf(dbgname,"%s%d", "ASPU_HR_CHAR_db_th", headnumber+1);
        //       Dbg = fopen(dbgname, "w+");
        Dbg = NULL;
    }
    
    char fname[32];
    char temp_fname[32];
    char lock_fname[32];
    char old_lock_fname[32];
    
    sprintf (fname, "%s%d", EVk_cal_aspuhr_name , headnumber+1 );
    sprintf (temp_fname, "%s%d.sav", EVk_cal_aspuhr_name , headnumber+1 );
    sprintf (lock_fname, "%s%d.sav.LOCK", EVk_cal_aspuhr_name , headnumber+1 );
    sprintf (old_lock_fname, "%s%d.LOCK", EVk_cal_aspuhr_name , headnumber+1 );

    if ((getenv(EVk_cal_path)) && (EVt_CONNECTED_TO_TESTER))
    {
       strcpy(calFilePath, getenv(EVk_cal_path));
    }
    else
       strcpy(calFilePath, "./");
    if (hr_debug)
       cout << "FlexFile path is: " << calFilePath << endl;
    FF = new EVf_FlexFile;
    FFC = new EVf_FlexFile;
    if (!FF | !FFC)
    {
       cout << err_str << " Could not create a FlexFile object" << endl;
       for (int j = 0; j <ASPUHR_PER_HEAD ; j++)
          HrCalboards[j] = NULL;
       status = -1;
       return;
    }
    
    // get the resolved path, this expands relative paths, environment vars etc.
//    char* resolved_path = ResolveObjectFile("", calFilePath, FALSE, GetAIODefaultPath());
    if (hr_debug)
       cout << "Cal path set to: " << calFilePath << endl;
    
    FF->SetDirName(calFilePath);
    FFC->SetDirName(calFilePath);

    int sys_result ;
    
    if ( tr_find_file(calFilePath, lock_fname) )
    {  
//       cout<<"removed lock file"<<endl;  
       char * cmmd = new char[(strlen(calFilePath) + strlen(lock_fname) + 7) + 32];
       sprintf(cmmd, "rm -f %s/%s", calFilePath, lock_fname);

       sys_result = system( cmmd ); // run command
       if( sys_result )
          cout<<"file problem occurred"<<endl;               
       delete(cmmd);
    }
    if ( tr_find_file(calFilePath, old_lock_fname) )
    {
//       cout<<"removed old lock file"<<endl;
       char * cmmd = new char[(strlen(calFilePath) + strlen(old_lock_fname) + 7) +32];
       sprintf(cmmd, "rm -f %s/%s", calFilePath, old_lock_fname);

       sys_result = system( cmmd ); // run command
       if( sys_result )
          cout<<"file problem occurred"<<endl;               
       delete(cmmd);
    }
    if ( tr_find_file(calFilePath, temp_fname) )
    {
//       cout<<"removed *.sav file"<<endl;
       char * cmmd = new char[(strlen(calFilePath) + strlen(temp_fname) + 7) +32];
       sprintf(cmmd, "rm -f %s/%s", calFilePath, temp_fname);

       sys_result = system( cmmd ); // run command
       if( sys_result )
          cout<<"file problem occurred"<<endl;               
       delete(cmmd);
    }
    
    if (tr_find_file( calFilePath, fname))
    {
//       cout<<"found original calfile"<<endl;
       
       char * cmmd_outer = new char[((strlen(calFilePath) * 2) + strlen(fname) + strlen(temp_fname) + 6) + 32];
       sprintf(cmmd_outer, "cp %s/%s %s/%s", calFilePath, fname, calFilePath, temp_fname);

       sys_result = system( cmmd_outer ); // run command
       if( sys_result )
          cout<<"file problem occurred"<<endl;               
       delete(cmmd_outer);
       
       if (hr_debug)
          cout << "Found " << calFilePath << "/" << fname << endl;
       
       if( FFC->OpenFile(EVf_ReadOnly, temp_fname, "") == NULL)
       { //Calfile is wrong revision
          char * cmmd = new char[ 3 * strlen(calFilePath) + strlen(temp_fname) + 2 * strlen(fname) + 27 + 32];
          sprintf(cmmd, "mv %s/%s %s/%s.old; chmod 666 %s/%s.old", calFilePath, temp_fname, calFilePath, fname, calFilePath, fname);

          sys_result = system( cmmd ); // run command
          if( sys_result )
             cout<<"file problem occurred"<<endl;               
          delete(cmmd);

          if (hr_debug)
             cout <<calFilePath << "HR CalFile is wrong rev. It will be renamed to "<<fname<<".old "<< endl;
          
          Toc = FF->OpenFile(EVf_Create, temp_fname, "");          
          //  do not load anything.
          if (Toc)
          {
             char * cmmd_inner = new char[strlen(calFilePath) + strlen(temp_fname) + 11 + 32];
             Toc->SubmitSection(this,0);
             if (cmmd_inner != NULL)
             {
                if ((calFilePath != NULL) && (EVt_CONNECTED_TO_TESTER))
                   sprintf(cmmd_inner, "chmod 666 %s/%s", calFilePath, temp_fname);
                else
                   sprintf(cmmd_inner, "chmod 666 ./%s",  temp_fname);

                sys_result = system( cmmd_inner ); // run command
                if( sys_result )
                   cout<<"file problem occurred"<<endl;               
                delete(cmmd_inner);
             }
          }
       }
       else
       {
          FFC->CloseFile(FALSE);
          Toc = FF->OpenFile(EVf_Update, temp_fname, "");
          
          if (Toc)
          {             
             char * cmmd = new char[strlen(calFilePath) + strlen(temp_fname) + 11 + 32];
             Toc->SubmitSection(this,0);
             
             if (cmmd != NULL)
             {
                if ((calFilePath != NULL) && (EVt_CONNECTED_TO_TESTER))
                   sprintf(cmmd, "chmod 666 %s/%s", calFilePath, temp_fname);
                else
                   sprintf(cmmd, "chmod 666 ./%s",  temp_fname);
                sys_result = system( cmmd ); // run command
                if( sys_result )
                    cout<<"file problem occurred"<<endl;               
                delete(cmmd);
             }
          }
       }   
       if (Toc)
       {         
          Toc->RetrieveSection(this,0);
       }
    }//end if(tr_find_file)
    else //no calfile found
    {
       if (hr_debug)
          cout <<calFilePath << "/" << fname << " is not found " << endl;
       Toc = FF->OpenFile(EVf_Create, temp_fname, "");
       //  do not load anything.
       
       if (Toc)
       {
          char * cmmd = new char[ strlen(calFilePath) + strlen(temp_fname) + 11 + 32];
          Toc->SubmitSection(this,0);
          
          if (cmmd != NULL)
          {
             if ((calFilePath != NULL) && (EVt_CONNECTED_TO_TESTER))
                sprintf(cmmd, "chmod 666 %s/%s", calFilePath, temp_fname);
             else
                sprintf(cmmd, "chmod 666 ./%s",  temp_fname);
             sys_result = system( cmmd ); // run command
             if( sys_result )
                 cout<<"file problem occurred"<<endl;               
             delete(cmmd);
          }
       }
    }
    if (!Toc)
    {
       cout << err_str << " No boards will be calibrated because of file problems" << endl;
       for ( i = 0; i < ASPUHR_PER_HEAD ; i++)
          HrCalboards[i] = NULL;
       status = -1;
       return;
    }
    
    // File exists. Now for each entry in the file, check to see if the
    // board is to be calibrated.  If it is, then keep the record, otherwise
    // release the record and set the head's reference to NULL.
    
    for  ( i = 0; i < ASPUHR_PER_HEAD ; i++)
    {
       EVf_FlexToc *subToc = Toc->RetrieveSubToc(i);
       if (subToc)
       {
          
          // If you're doing calibration and the board is selected, then do it
          // Or, if you're not doing calibration and the board is installed
          // then do it.
          if (((bd_instances[i].select != -1) && do_calibration)
              || (!do_calibration && (bd_instances[i].index != -1)))
          {
             EVk_aspuhr_cal_t ct;
             HrCalboards[i] = new AspuHrCalBoard(subToc, Dbg,  i, headnumber,bd_instances[i].chnl,
                                                 &ct, FALSE );
                // if this board already existed in the file, load the cal
             // factors not to the TPA
                
             if (hr_debug)
                cout << "Loading instance: "<< i << " on headnumber: " <<
                   headnumber + 1 << endl;
             evK_load_std_cal(EVk_ASPUHR_KEY, i, &ct, sizeof (EVk_aspuhr_cal_t),  headnumber);
             
             //               evK_load_caltable( EVk_ASPUHR_KEY, &ct, sizeof (EVk_aspuhr_cal_t), 1, headnumber+1 );
             if (hr_debug)
                print_ct(&ct);
          }
          else
          {             
             HrCalboards[i] = NULL;
          }
       }
       else
       {
          EVf_FlexToc *subToc_inner = Toc->CreateSubToc();
          if (subToc_inner)
          {
             EVk_aspuhr_cal_t ct;
             HrCalboards[i] = new  AspuHrCalBoard(subToc_inner, Dbg, i, headnumber,
                                                  bd_instances[i].chnl, &ct, TRUE);
             // If you're doing calibration and the board is selected, then do it
             // Or, if you're not doing calibration and the board is installed
             // then do it.
             if (((bd_instances[i].select != -1) && do_calibration)
                 || (!do_calibration && (bd_instances[i].index != -1)))
                {
                   // Load the defaults into the tpa.
                   if (hr_debug)
                      cout << "Loading empty instance: "<< i << " on headnumber: " <<  headnumber + 1 << endl;
                   evK_load_std_cal(EVk_ASPUHR_KEY, i, &ct, sizeof (EVk_aspuhr_cal_t),  headnumber);
                   // evK_load_caltable( EVk_ASPUHR_KEY, &ct, sizeof (EVk_aspuhr_cal_t), 1, headnumber+1 ); 
                }
             else
             {
                delete HrCalboards[i] ;
                HrCalboards[i] = NULL;
             }
          }
          else
            {
               cout << err_str << " No boards will be calibrated because of file problems" << endl;
               for ( i = 0; i < ASPUHR_PER_HEAD ; i++)                
                  HrCalboards[i] = NULL;                    
               status = -1;
               return;
            }
       }
    }
} 

AspuHrCalHead::~AspuHrCalHead()
{
    char temp_fname[32];

   for (int i = 0; i <ASPUHR_PER_HEAD; i++)
   {
      if (HrCalboards[i] != NULL)
         delete HrCalboards[i];
      if (FF)
      {
         if (hr_debug)
            cout << "Calling delete on FF" << endl;
         FF->CloseFile(TRUE);
         delete FF;
      }
      if (FFC)
      {
         if (hr_debug)
            cout << "Calling delete on FFC" << endl;
         FFC->CloseFile(TRUE);
         delete FFC;
      }
      FF = FFC = NULL;
   }

    int sys_result ;
   
   sprintf(temp_fname, "%s%d.sav", EVk_cal_aspuhr_name, HeadNumber+1);
   if (tr_find_file(calFilePath, temp_fname))
   {
      char * cmmd = new char[ (2 * strlen(calFilePath) + 2 * strlen(temp_fname) + 7) + 32];
      sprintf(cmmd, "mv %s/%s %s/%s%d", calFilePath, temp_fname, calFilePath, EVk_cal_aspuhr_name, HeadNumber+1);
      sys_result = system( cmmd ); // run command
      if( sys_result )
            cout<<"file problem occurred"<<endl;               
      delete(cmmd);
   }         
//    for(int ii = 0; ii < MAX_TEST_HEAD; ii++)
//    {
//       sprintf(temp_fname, "%s%d.sav", EVk_cal_aspuhr_name, ii+1);
//       if (tr_find_file(calFilePath, temp_fname))
//       {
//          char * cmmd = new char[ (2 * strlen(file_path) + 2 * strlen(temp_fname) + 7) + 32];
//          sprintf(cmmd, "mv %s/%s %s/%s%d", file_path, temp_fname, file_path, EVk_cal_aspuhr_name, ii+1);
//          if( system(cmmd) )
//             cout<<"file problem occurred"<<endl;
//          delete cmmd;
//       }
//    }              
}

AspuHrCalHead::AspuHrCalHead(): EVf_Section (EVf_ASPUHR_HEAD_ID)
{
   for (int i = 0; i <ASPUHR_PER_HEAD; i++)
      HrCalboards[i] = NULL;
   NumBoards = 0;
   HeadNumber = 0;
   TimeStamp = 0;
   Temp = 0.0;
   Toc = NULL;         // main toc for the respective head's flexfile.
   FF = NULL;         // the head's flexfile.
   Dbg = NULL;
   
   if ((getenv(EVk_cal_path)) && (EVt_CONNECTED_TO_TESTER))
    {
       strcpy(calFilePath, getenv(EVk_cal_path));
    }
    else
       strcpy(calFilePath, "./");
}

void AspuHrCalHead::Summary(void)
{
   cout << endl;
   cout << INDENT1 << "Summary of ASPUHR Results for Head " << HeadNumber+1 << endl;
    
    for  ( int i = 0; i < ASPUHR_PER_HEAD ; i++)
    {
        if (HrCalboards[i] != NULL)
        {
            HrCalboards[i]->Summary();
            cout << endl;
        }
    }
}
void AspuHrCalHead::Read(EVf_FlexToc * open_toc)
{
    Toc = open_toc;
    if (Toc)
        Toc->RetrieveSection(this, 0);
}
int AspuHrCalHead::HrCalibrate(hp3458a *calibrator)
{
    EVk_aspuhr_cal_t ct;
    int calresult[ASPUHR_PER_HEAD];
    int tmp_result = 5, Lin_result = 5, Meas_result = 5, Sour_result = 5, Final_result = 5, File_result = 5;
    int32 chnl;
    
    if (calibrator == NULL)
        return tmp_result;

    if (hr_debug || DiagDatalog::DatalogAll())
        cout << "    Calibrating Linearity" << endl;
    int i = 0;
    for (i = 0; i < ASPUHR_PER_HEAD; i++)
    {
        if (HrCalboards[i] != NULL)
        {
            chnl = (i*8) - (7*(i%2));
            if (hr_debug )
                cout << "      Channel " << chnl << endl;
            
            tmp_result = HrCalboards[i]->CalLinearity(calibrator);
            init_aspuhr_array((void *)&ct);
            ct.instance = i;
            if (hr_debug )
                cout << "Loading the channel" << endl;
            ct.channel = HrCalboards[i]->GetChannel();
            DisconnectTHG(ct.channel);
            HrCalboards[i]->StuffLinearity(&ct);
            if (hr_debug)
                cout << "Loading empty instance: "<< i << " on headnumber: " <<  HeadNumber + 1 << endl;
            evK_load_std_cal(EVk_ASPUHR_KEY, i, &ct, sizeof (EVk_aspuhr_cal_t),  HeadNumber);
            if (tmp_result == 0)
                Lin_result = 0;
            else if ((tmp_result == 1) && (Lin_result != 0))
                Lin_result = 1;
        }
        else
            calresult[i] = 5;
    }
    if ((Lin_result == 1) && (hr_debug || DiagDatalog::DatalogAll()))
        cout << "    Linearity Calibration PASSED" << endl;
    if ((Lin_result == 0) && (hr_debug || DiagDatalog::DatalogAll() || F_log))
        cout << "    " << err_str << "Linearity Calibration FAILED" << endl;
    if ((Lin_result == 5)  && (hr_debug || DiagDatalog::DatalogAll()))
        cout << "    Linearity not Calibrated" << endl;

    if (hr_debug || DiagDatalog::DatalogAll())
        cout << "    Calibrating Measure" << endl;
    for (i = 0; i < ASPUHR_PER_HEAD; i++)
    {
        if (HrCalboards[i] != NULL)
        {
            chnl = (i*8) - (7*(i%2));
            if (hr_debug)
                cout << "      Channel " << dec << chnl << endl;

            tmp_result = HrCalboards[i]->CalMeasure(calibrator);
            init_aspuhr_array((void *)&ct);
            ct.instance = i;
            ct.channel = HrCalboards[i]->GetChannel();
            DisconnectTHG(ct.channel);
            HrCalboards[i]->StuffLinearity(&ct);
            HrCalboards[i]->StuffMeasure(&ct);
            if (hr_debug)
                cout << "Loading  instance: "<< i << " on headnumber: " <<  HeadNumber + 1 << endl;
            evK_load_std_cal(EVk_ASPUHR_KEY, i, &ct, sizeof (EVk_aspuhr_cal_t),  HeadNumber);
            // evK_load_caltable( EVk_ASPUHR_KEY, &ct, sizeof (EVk_aspuhr_cal_t), 1, HeadNumber );
            if (tmp_result == 0)
                Meas_result = 0;
            else if ((tmp_result == 1) && (Meas_result != 0))
                Meas_result = 1;
        }
        else
            calresult[i] = 5;
    }
    if ((Meas_result == 1) && (hr_debug || DiagDatalog::DatalogAll()))
        cout << "    Measure Calibration PASSED" << endl;
    if ((Meas_result == 0) && (hr_debug || DiagDatalog::DatalogAll() || F_log))
        cout << "    " << err_str << "Measure Calibration FAILED" << endl;
    if ((Meas_result == 5) && (hr_debug || DiagDatalog::DatalogAll()))
        cout << "    Measure not Calibrated" << endl;

    if (hr_debug || DiagDatalog::DatalogAll())
        cout << "    Calibrating Source" << endl;
    for ( i = 0; i < ASPUHR_PER_HEAD; i++)
    {
        if (HrCalboards[i] != NULL)
        {
            chnl = (i*8) - (7*(i%2));
            if (hr_debug || DiagDatalog::DatalogAll())
                cout << "      Channel " << chnl << endl;
        
            tmp_result = HrCalboards[i]->CalSource(calibrator);
            
            init_aspuhr_array((void *)&ct);
            ct.instance = i;
            ct.channel = HrCalboards[i]->GetChannel();
            DisconnectTHG(ct.channel);
            HrCalboards[i]->StuffLinearity(&ct);
            HrCalboards[i]->StuffMeasure(&ct);
            HrCalboards[i]->StuffSource(&ct);
            if (hr_debug)
                cout << "Loading  instance: "<< i << " on headnumber: " <<  HeadNumber + 1 << endl;
            evK_load_std_cal(EVk_ASPUHR_KEY, i, &ct, sizeof (EVk_aspuhr_cal_t),  HeadNumber);
            if (tmp_result == 0)
                Sour_result = 0;
            else if ((tmp_result == 1) && (Sour_result != 0))
                Sour_result = 1;
        }
        else
            calresult[i] = 5;
    }

    
    if ((Sour_result == 1) && (hr_debug || DiagDatalog::DatalogAll()))
        cout << "    Source Calibration PASSED" << endl;
    if ((Sour_result == 0) && (hr_debug || DiagDatalog::DatalogAll() || F_log))
        cout << "    " << err_str << "Source Calibration FAILED" << endl;
    if ((Sour_result == 5) && (hr_debug || DiagDatalog::DatalogAll()))
        cout << "    Source not Calibrated" << endl;
    if (hr_debug || DiagDatalog::DatalogAll())
        cout << "    Saving Data" << endl;
    if (Toc)
    {
        Toc->SubmitSection(this, 0);
        File_result = 1;
    }
    else
        File_result = 0;
    
    if ((File_result == 1)&& (hr_debug || DiagDatalog::DatalogAll()))
        cout << "    File Save PASSED" << endl;
    if ((File_result == 0) && (hr_debug || DiagDatalog::DatalogAll() || F_log))
        cout << "    " << err_str << "File Save FAILED" << endl;
    
    if ((Lin_result == 1) && (Meas_result == 1) && (Sour_result == 1) && (Meas_result == 1))
    {
        if (hr_debug || DiagDatalog::DatalogAll() )
            cout << "ASPU-HR CALIBRATION PASSED" << endl;
        Final_result = 1;
    }
    else if ((Lin_result == 5) && (Meas_result == 5) && (Sour_result == 5) && (Meas_result == 5))
    {
        if (hr_debug || DiagDatalog::DatalogAll() )
            cout << "Calibration Not Run" << endl;
        Final_result = 5;
    }
    else
    {
        if (hr_debug || DiagDatalog::DatalogAll() || F_log)
            cout << err_str << "ASPU-HR CALIBRATION FAILED" << endl;
        Final_result = 0;
    }
    
    return (Final_result);
}

void AspuHrCalHead::DebugDump (FILE * df, unsigned int indent) const
{
    long  tmp_TimeStamp = TimeStamp;  // Shuts up compiler
    char tb[32];
    TR_DEBUG2 (FLEX_FILE, BIT_13, FALSE,
               "\nAt    AspuHrCalHead::DebugDump(%08x,%d)", df, indent);
    fprintf (df, "%s%s::DebugDump()\n", BaseSymbol::Indent (indent), Id ());
    fprintf (df, "%s            TimeStamp: %s\n", BaseSymbol::Indent (indent), ctime_r((long*)&tmp_TimeStamp, tb));
    fprintf (df, "%s            NumBoards: %d\n", BaseSymbol::Indent (indent), NumBoards);
    fprintf (df, "%s            Temp: %3f\n", BaseSymbol::Indent (indent), Temp);
    fprintf (df, "%s            HeadNumber: %d\n",
             BaseSymbol::Indent (indent), HeadNumber);
 
}

int AspuHrCalHead::FlexWrite()
{
    int at = ftell(file_ptr);
    int bytes_written = 0;
    TR_DEBUG2 (FLEX_FILE, BIT_2, FALSE, "Enter AspuHrCalHead::FlexWrite() %s at %08x",Id(),at);
    EVf_Section::FlexWrite();
    bytes_written += FLWriteInt32(TimeStamp);
    bytes_written += FLWriteInt32(NumBoards);
    bytes_written += FLWriteDouble(Temp);
    bytes_written += FLWriteInt32(HeadNumber);
    TR_DEBUG0 (FLEX_FILE, BIT_2, FALSE, "Exit  AspuHrCalHead::FlexWrite()");
    return bytes_written;
}

int AspuHrCalHead::FlexRead()
{
    TR_DEBUG2(FLEX_FILE,BIT_3,FALSE,"Enter AspuHrCalHead::FlexRead() %s at %08x",Id(),ftell(file_ptr));
    int io_stat = 0;
    EVf_Section::FlexRead();
    io_stat += FLReadInt32(TimeStamp);
    io_stat += FLReadInt32(NumBoards);
    io_stat += FLReadDouble(Temp);
    io_stat += FLReadInt32(HeadNumber);
    TR_DEBUG1(FLEX_FILE, BIT_3, FALSE, "Exit  AspuHrCalHead::FlexRead(%08x)",file_ptr);
    return io_stat;
}

#endif

