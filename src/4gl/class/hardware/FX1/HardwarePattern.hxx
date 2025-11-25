
#ifndef HARDWARE_PATTERN_HXX
#define HARDWARE_PATTERN_HXX

#ifndef SYMTAB_HXX
#endif

#ifndef INT_STACK_HXX
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#endif

#ifndef WACO_HXX_
#include "Waco.hxx"
#endif

#ifndef ZIPPER_TABLE_HXX
#endif

#ifndef OINT_HXX
#endif

#include <HWT_Support.hxx>

class ExecutionContextSet;

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)

enum EVH_CPM_UINS_DATA {EVH_CPM_NULL, EVH_CPM_LABEL, EVH_CPM_VALUE, EVH_CPM_FLAG,
        EVH_CPM_MODE, EVH_CPM_COND, EVH_CPM_RPT};

enum EVH_APG_UINS_DATA {EVH_APG_NULL, EVH_APG_LABEL};

enum EVH_DISPLAY_MODE {EVH_DISPLAY_NORMAL, EVH_DISPLAY_HFM};

enum EVH_SOURCESYNC_ATTR {
    EVH_SS_NONE		= 0,
    EVH_MATE_IN_LIST	= 0x01,
    EVH_SS_DDR_MODE 	= 0x02,
    EVH_SS_INV_MODE 	= 0x04,
    EVH_XOR_MODE	= 0x08
};

struct  evh_hfm_pin_array {
  int Chan;
  int MateChan;
  char PinMode;
  unsigned32 SSFlags;
  char TG1_Data;
  char TG2_Data;
  char TG3_Data;
  char TG4_Data;
  char MateBit3;
  char MateBit4;
  char MateBit5;
};

class EvH_Pattern
{

/*
 *	This class is used by HardwareTool to display the data for patterns.  It is
 *  a temporary object, and only exists during the execution of the command.
 *
 */
public:
  EvH_Pattern();
  ~EvH_Pattern();

  void OutputPatternLabel(int loc, int X2mode = 0, ev_PT_patt_types mem_type = EVr_CPM, int OutputDivBy2Addr = 0);
  void OutputHfmPatternLabel(int loc, int X2mode = 0, ev_PT_patt_types mem_type = EVr_CPM, int OutputDivBy2Addr = 0);
  void DisplayVectorData(int vec_number);
  void GetHfmPinInfo (EV_Pgid &NewPGroup);
  void DisplayHfmTgLabel (int tg_num, int X2Cycle);
  void GetNaData (char pin_mode, char vec_data, unsigned32 na_data, char &tg4_data);
  void GetTGData (int pin_number, int tg_num, char vec_data);
  void ParseHfmVectorData (int vec_number);
  int FindMateHfmPin (int mate_chan);
  void DisplayHfmVectorData (int tg_num, char period_ts);
  boolean CreateSegmentPinLists ();
  boolean CreateSegmentPinGroup (EV_Pgid &NewPGroup, int segment);
  boolean IsMultiSegment ();
  int WriteVSegEn (int segment);
  void StoreSegEn ();
  void WriteSegEn ();
  void DisplayWidInfo(int32 wid_info);
  int GetX2present(int vec_number, ev_PT_patt_types mem_type, boolean reset_pid1 = TRUE);

  //void DisplayAPGCommand(int vec_number, int X2mode = 0);
  void GetStartStopLoc(evh_memory memory_display);
  void GetVectorData(ev_PT_patt_types pattern_memory, evh_memory memory_display, boolean GetPeriodMap);
  void GetHfmVectorData(ev_PT_patt_types pattern_memory, evh_memory memory_display, boolean GetPeriodMap);
  ev_tpa_num evH_get_fmt0_tpa();


  int dpm_start;		//value is saved and restored
  int cpm_start;		//value is saved and restored
  int segen_data;		//value is saved and restored
  int start_length;
  int ts_pin;
  int stop_length;
  int stop_loc_not_label;
  int start_loc_not_label;
  int number_of_vectors;
  int display_vectors;
  int pid1;
  int offset1;
  int pid2;
  int offset2;
  int *pin_list_array;
  int number_of_pins;

  int *hfm_pin_list_array;
  int number_of_hfm_pins;
  int evh_vectors_error;
  EV_Pgid Pin_Group;
  int vector_len;
  char *vectors;
  char *cpm_vectors;
  char *vectors1;
  char *vectors2;
  int label_field_length;
  int header_start_offset;
  int X2present;

  // need 1 copy of tsint_num to be used by all
  // instances of evH_Pattern.
  static int32 TSINT_NUM;
  static int32 VSEG_NUM;
  static int32 DOMAIN_NUM;

  static int32 DISPLAY_MODE;
  int domain_value;
  char *period_map;
  char *period_map_aux;
  char *StartLabel;
  char *StopLabel;
  EVO_TIPattern *LabelPattern;
  int OutputTPAUsed;
  int APGpresent;
  int32 *wid_memory;
  int32 *wid_memory_aux;
  int32 *vx_trigger;
  int32 wid_size; 

  evh_hfm_pin_array HfmPins[MAX_TESTER_PINS_ARRAYSIZE];
  int num_hfm_pins;
  ExecutionContextSet *context;
  int evh_GetStartLoc(char *token);
  int evh_GetStopLoc(char *token, int &loc_not_label);
  int GetNumDisplayVectors ();
  int GetOffset (int offset);


  int *ts_pin_domain;  
  int GetTsPin();
  int **segment_pin_list_array;    	// pin lists per segment
  int *segment_number_of_pins ;		// number of pins per segment
  int number_of_segments;
  int segen2_data;
};

class EvH_CPM : public EvH_Pattern
{
/*
 *	This class is used by HardwareTool to display the data for patterns.  It is
 *  a temporary object, and only exists during the execution of the command.
 *
 */

 public:

   EvH_CPM();
   ~EvH_CPM();

   boolean HfmDisplayData();
   boolean ModeDisplayData();
   boolean DisplayData();

 protected:
   int32 *cpm_instruction;
   int16 *cpm_instruction_data;
   int32 *cpm_instruction_action;
   int32 *cpm_instruction_dpm_data; 
   int32 *cpm_instruction_aux;
   int16 *cpm_instruction_data_aux;
   int32 *cpm_instruction_dpm_data_aux;
   char  *cpm_instruction_apg_data;
   int16 *cpm_instruction_apg_data_aux;
   int   max_ntabs;
   int   max_type_one_len;
   int   max_type_three_len;
   char *DecodeCPMTypeOne(int32 cpm_inst, EVH_CPM_UINS_DATA &uins_data);
   char *DecodeCPMTypeTwo(int32 cpm_inst);

  void DisplayCPMInstruction(int, int, int, int, int16, int, boolean from_apg = FALSE, boolean write_to_file = TRUE);
   void GetInstructionData();
   char *DecodeCPMTypeFour( int16 cpm_inst );
};

class EvH_DPM : public EvH_Pattern
{
/*
 *	This class is used by HardwareTool to display the data for patterns.  It is
 *  a temporary object, and only exists during the execution of the command.
 *
 */

 public:

   EvH_DPM();
   ~EvH_DPM();

   boolean HfmDisplayData();
   boolean ModeDisplayData();
   boolean DisplayData();

 private:
   char *dpm_instruction_aux;
 protected:
   int16 *dpm_instruction;

};
  

class EvH_PAT_LOG : public EvH_Pattern
{
/*
 *	This class is used by HardwareTool to display the pattern logs.  It is
 *  a temporary object, and only exists during the execution of the command.
 */
 public:

   EvH_PAT_LOG();
   ~EvH_PAT_LOG();
   boolean DisplayData();
   boolean DisplaySegmentData();
};

class EvH_ACTION_LOG : public EvH_Pattern
{
/*
 *	This class is used by HardwareTool to display the pattern logs.  It is
 *  a temporary object, and only exists during the execution of the command.
 */
 public:

   EvH_ACTION_LOG();
   ~EvH_ACTION_LOG();
   boolean DisplayData();
   boolean DisplaySegmentData();
};

class EvH_MARKERS : public EvH_Pattern
{
/*
 *	This class is used by HardwareTool to display the data for timing values.  It is
 *  a temporary object, and only exists during the execution of the command.
 */
 public:

   EvH_MARKERS();
   ~EvH_MARKERS();
   boolean DisplayData();
   boolean DisplaySegmentData();
   void EvH_Display_marker_pins(int &pin, int &max_pin_name_len, int &X2cycle);
};

class EvH_SS_MARKERS : public EvH_Pattern
{
/*
 *	This class is used by HardwareTool to display the data for Scope Synce timing values.  It is
 *  a temporary object, and only exists during the execution of the command.
 */
 public:

   EvH_SS_MARKERS();
   ~EvH_SS_MARKERS();
   boolean DisplayData();
};


class EvH_PATTERN_SELECT : public EvH_Pattern
{
/*
 *	This class is used by HardwareTool to display the data for Pattern Select memory.  It is
 *  a temporary object, and only exists during the execution of the command.
 */
 public:

   EvH_PATTERN_SELECT();
   ~EvH_PATTERN_SELECT();
   boolean DisplayData();
   boolean DisplaySegmentData();
};


class EvH_FLOG : public EvH_Pattern
{
/*
 *  This class is used by HardwareTool to display the data for fail log memory.  It is
 *  a temporary object, and only exists during the execution of the command.
 */
 public:

   EvH_FLOG();
   ~EvH_FLOG();
   boolean DisplayData();
   boolean DisplaySegmentData ();
};


class EvH_APG : public EvH_CPM
{
/*
 *	This class is used by HardwareTool to display the data for APG commands.  It is
 *  a temporary object, and only exists during the execution of the command.
 *
 */

 public:

   EvH_APG();
   ~EvH_APG();
   boolean DisplayData();
   boolean DisplaySegmentData ();
   void GetAPGCommands();
   void DisplayAPGCommand(int vec_number, int X2mode = 0);
   

 protected:

   int16 *apg_command;

};

class EvH_SEQ : public EvH_Pattern
{
/*
 *	This class is used by HardwareTool to display the data for sequence tables.  It is
 *  a temporary object, and only exists during the execution of the command.
 *
 */

 public:

   EvH_SEQ();
   ~EvH_SEQ();
   boolean DisplayData();
   boolean DisplaySegmentData();

};

#endif				  /* if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS || PHASE_TM */
#endif				  /* ifndef HARDWARE_PATTERN_HXX */

