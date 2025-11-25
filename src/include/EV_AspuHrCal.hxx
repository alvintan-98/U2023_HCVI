/*****************************************************************************************

  MoDule : EV_AspuHrCal.hxx
  Purpose: include file for EV_AspuHrCal


 *****************************************************************************************/
#ifndef EV_ASPUHRCAL_HXX 
#define EV_ASPUHRCAL_HXX
 

#define ASPUHR_PER_HEAD 64
#define ASPUHR_CHNLS_PER_BOARD 8
#define HR_LINEAR_EQ 0.01    // Use this to tell if approximately equal
#define HR_SOURCE_18DAC_FSR 10

//#include <tm_globals.h>
#include <EV_FlexFile.h>
#include <TestProg.hxx>
#include <tester_struct.h>
#include <tr_error_codes.h>
#include <tr_error_handler.h>
#include <evIterator.hxx>
#include <sys/types.h>
#include <sys/time.h>
#include <TMMid.hxx>
#include <std_cal.h>
#include <math.h>
#include <mtplib/ev_iostream.hxx>
#include <hp3458a.hxx>
//#include <TimeCal.hxx>


#ifndef __DATE__
#define __DATE__ "NoDate"
#endif
#ifndef __TIME__
#define __TIME__ "NoTime"
#endif


#define HP_ADDRESS 22

enum CycleIndex
{
    invalid_cycle = -1,
    default_cycle = 5000,
    cycle_1,
    cycle_2,
    cycle_3,
    cycle_4
};

//'side'used in AS_Stages
enum side
{
    UNDEFINED = 0,
    HR_SOURCE_SIDE,
    HR_MEASURE_SIDE
};

typedef struct hr_table_struct
{
  EVk_aspuhr_cal_t * caltable;
  int16 load_elements;
};

extern void
EVt_delay(const float  value,
          const char*  pgid,
          const char*  file,
          const int32  line);

void ConnectHP(int32 channel);

void DisconnectHP(int32 channel);

void init_aspuhr_array (void * cal_array);

void SelectHead(int h);

// Helper Class
class AS_Stages
{
  public:
    AS_Stages(side which, int32 tester_channel = -1, boolean write_flag = TRUE);        // vanilla stage
    ~AS_Stages();

    AS_Stages&  operator++(int);  
    AS_Stages& operator=(int32 v);
    operator int32() const;
    void GetStages(int* i1, int* i2, int * i3, int * i4);
    void GetIndices(int* i1, int* i2, int * i3, int * i4);
    tr_float_t GetDb();
    tr_float_t GetTimes();
    void SetStages(int i1, int i2, int i3, int i4);
    void SetStages(int32 bin_value);
    void Find();
    void print();
    void write();
    void read();
  private:
    side gain_type;
    CycleIndex cycle;
    boolean ok_write;
    int32 channel;
    int32 binary;
    tr_float_t dbs, times;
    int  s1, s2, s3, s4;

};

struct HPMeasurements
{

};

 typedef struct bd_info
 {
     int32 index;
     int32 select;
     int32 chnl;
 }bd_info;

class AspuHrCalMeasure : public EVf_Section
{
   public:
  AspuHrCalMeasure(EVf_FlexToc * Toc , FILE * dbg, int32 instance,  int32 hd, int32 test_channel, EVk_aspuhr_cal_t* ct, boolean is_default);
  AspuHrCalMeasure(): EVf_Section(EVf_ASPUHR_MEASURE_ID) {};
  ~AspuHrCalMeasure();

  boolean     HrCleanCal();
  int     HrCalibrate(hp3458a *);

    int         FlexWrite();
    int         FlexRead();
    bytes       FlexSizeof();
    void        DebugDump(FILE* fp = stderr,unsigned int indent = 0) const;
    const char* Id() const;
    void        GetCalEntries(struct EVk_aspuhr_cal_t * array);
    void        StuffMeasGain(EVk_aspuhr_cal_t * array);
    int Summary(void);
  private:
    tr_float_t meas_Off_Gn;
    tr_float_t meas_C_Shift, meas_F_Shift;
    
    tr_float_t meas_Gain[12];
    tr_float_t meas_Ratio[12];
    tr_float_t meas_Delta[12];
    tr_float_t meas_Off[12];
    //    int32 meas_C_Shift_Off;
    
    EVf_FlexToc * Toc;         // main toc for the respective head's flexfile.
    FILE * Dbg;                // the head's debug file pointer.
    int32 instance;
    int32 channel;
    int32 head;
    hp3458a * hp;
    int ReportSummary[14];   // Use this to save the results for each test.

    int CalMeasGain();
    int CalMeasOffset();
    int CalOffsetDACGain();
    int CalDC_C_Shift();
    int CalDC_F_Shift();
    boolean CheckGain();
    boolean CheckOffset();
    

}; // class AspuHrCalMeasure

class AspuHrCalSource : public EVf_Section
{
  public:
    AspuHrCalSource(EVf_FlexToc * Toc , FILE * dbg, int32 instance, int32 hd, int32
                    test_channel,  EVk_aspuhr_cal_t* ct,boolean is_default);

    AspuHrCalSource(): EVf_Section(EVf_ASPUHR_SOURCE_ID) {};
    ~AspuHrCalSource();

    boolean HrCleanCal();
    int HrCalibrate(hp3458a *);
    int CalLinearity(hp3458a *);
    void StuffLinearity(EVk_aspuhr_cal_t * array);
    void StuffSourGain(EVk_aspuhr_cal_t * array);
    int            FlexWrite();
    int            FlexRead();
    bytes          FlexSizeof();
    void            DebugDump(FILE* fp = stderr,unsigned int indent = 0) const;
    const char* Id() const;
    void GetCalEntries(struct EVk_aspuhr_cal_t * array);
    int Summary(void);
  private:

    EVf_FlexToc * Toc;         // main toc for the respective head's flexfile.
    FILE * Dbg;                // the head's debug file pointer.
    int32 instance;
    int32 channel;
    int32 head;
    hp3458a * hp;
    
    int32 Linearity[8];
    tr_float_t Sour_Gain[11];
    tr_float_t Sour_Off[11];
    tr_float_t Sour_Delta[11];
    tr_float_t Sour_Ratio[11];
    tr_float_t Sour_Off_Gn, Sour_Gn_Gn, Sour_C_Shift, Sour_F_Shift;
    int32 Diff_Gain, Diff_Off;
    //    int32 Sour_C_Shift_Off;
    int ReportSummary[14];   // Use this to save the results for each test.

    int CalDiffOffset();
    int CalOffsetDACGain();
    int CalGainDACGain();
    int CalDiffGain();
    int CalDC_C_Shift();
    int CalDC_F_Shift();
    int CalSourGain();
    int CalSourOffset();
    boolean CheckGain();
    boolean CheckOffset();
    
}; // class AspuHrCalSource

class AspuHrCalBoard : public EVf_Section
{

  public:
    AspuHrCalBoard(EVf_FlexToc * Toc, FILE * dbg, int instance, int32 hd, int32
                   tester_channel, EVk_aspuhr_cal_t* ct, boolean is_default);
    AspuHrCalBoard();
    ~AspuHrCalBoard();

    int CalLinearity(hp3458a * calibrator);
    int CalMeasure(hp3458a * calibrator);
    int CalSource(hp3458a * calibrator);
    void StuffLinearity(EVk_aspuhr_cal_t * array);
    void StuffMeasGain(EVk_aspuhr_cal_t * array);
    void StuffSourGain(EVk_aspuhr_cal_t * array);
    void StuffMeasure(EVk_aspuhr_cal_t * array);
    void StuffSource(EVk_aspuhr_cal_t * array);
    int            FlexWrite();
    int            FlexRead();
    bytes          FlexSizeof();
    void           DebugDump(FILE* fp = stderr,unsigned int indent = 0) const;
    const char*    Id() const;
    int32          GetInstance() { return Instance; };
    int32          GetChannel()  { return channel; };
    void           Summary(void);
  private:
    class AspuHrCalSource * HrCalSource;
    class AspuHrCalMeasure * HrCalMeasure;
    int32 Instance;
    int32 channel;
    int32 HeadNumber;
    cal_status board_status;
    time_t TimeStamp;
    int32 serial_number;
    EVf_FlexToc * Brd_Toc;         // main toc for the respective head's flexfile.
    FILE * Dbg;                // the head's debug file pointer.
    struct HPMeasurements hp_measurements;
}; // class AspuHrCalBoard


class AspuHrCalHead : public EVf_Section
{

  public:
      AspuHrCalHead( bd_info bd_instances[], int32 headnumber, int32 num_bds, boolean dbg_enable, boolean do_calibration);
  //      AspuHrCalHead( int32 headnumber, int32 num_bds );
      AspuHrCalHead();
      ~AspuHrCalHead();
      
      boolean HrCalInit();
      boolean HrCleanCal();
      int HrCalibrate(hp3458a *);
      void Read(EVf_FlexToc * Toc);

      int        FlexWrite();
      int         FlexRead();
      bytes           FlexSizeof();
      void             DebugDump(FILE* fp = stderr,unsigned int indent = 0) const;
      const char* Id() const;
      void Summary(void);
   private:
      class AspuHrCalBoard * HrCalboards[ASPUHR_PER_HEAD];
//      bd_info bd_instances[MAX_TEST_HEAD][ASPUHR_PER_HEAD];
      int32 NumBoards;
      int32 HeadNumber;
      time_t TimeStamp;
      tr_float_int32 Temp;
      int32 status;
      char calFilePath[512];
      
      EVf_FlexToc * Toc;         // main toc for the respective head's flexfile.
      EVf_FlexFile * FF;         // the head's flexfile.
      EVf_FlexFile * FFC;         
      FILE * Dbg;                // the head's debug file pointer.

}; // class AspuHrCalHead

inline const char* AspuHrCalBoard::Id() const { return "AspuHrCalBoard"; };
inline const char* AspuHrCalHead::Id() const { return "AspuHrCalHead"; };
inline const char* AspuHrCalMeasure::Id() const { return "AspuHrCalMeasure"; };
inline const char* AspuHrCalSource::Id() const { return "AspuHrCalSource"; };

//#define AspuHr_Cal_ARGUMENT_ARRAYS \


#endif //#ifndef EV_ASPUHR_HXX



