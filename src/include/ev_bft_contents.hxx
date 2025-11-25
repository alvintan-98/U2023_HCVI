#if !defined(__EV_BFT_CONTENTS_H__)
#define __EV_BFT_CONTENTS_H__

#include <string.h>
#include <ev_bft.h>
#include <evc_Pgid.hxx>

#define DS_markers 6    // number of markers per pin used by DeltaSeries.

class ev_bft_contents
{
   private:
      ev_cal_type FocCalVals[TOTAL_TIMING_SETS][PINS_PER_TPA][DS_markers];

      ev_cal_type  MinDriveVal;
      ev_cal_type  RTDVal;
      int          CalID;
      char         CalTabName[32];                    // name given to the cal table.

   public:
      ev_bft_contents() {}		   	               // constructor.
      ev_bft_contents(const int id) : CalID(id) {}   // constructor, must give the bft cal id.
      ~ev_bft_contents() {}                          // 
      void Copy(ev_bft &From);                       // copy the bft contents from the cal id given into this 3d temp bft.
      void Load(ev_bft &To);                         // load the bft for the cal id given from this 3d temp bft. 
      void SaveCalTableName(char *ctn, int size);
      char *RetrieveCalTableName() { return CalTabName; }
};

//Cal File Save/Restore/ReCalibrate  declarations for the TC side.
//They are currently defined in focus_cal/tc_code/ev_calfile_SavRes.cxx

boolean CalFileSave(char *calfile_path);
boolean CalFileRestore(char *calfile_name);
void FocReCalibrate ();
void UserDefaultLink();
void DumpTimingCal (evc_Pgid pins, int bft_num, int tss_from, int tss_to);

#endif   // __EV_BFT_CONTENTS_H__

