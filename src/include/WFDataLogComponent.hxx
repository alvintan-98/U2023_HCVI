//******************************************************************************
// History:     Date        Comments
//              --------    ----------------------------------------------------
//  Shirley T.  12/10/96    Add three more variables, dscp_index, file_index,
//                          and linenumber to the class EVW_WFCEventData for
//                          the autopofiler.
//                          Add member functions necessary to acessing and
//                          setting those three variables.
//                          Implement those member functions as an inline.
//
//  Shirley T.  04/25/97    Increase resolution by changing from "float" to
//                          "double".
//
//  Kanzaki     12/21/99    Support Analog Waveform Stream
//
//******************************************************************************

#ifndef WFDATA_LOG_COMPONENT_HXX
#define WFDATA_LOG_COMPONENT_HXX

#include <stdio.h>
#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif
#include <mtplib/mtp_endian.hxx>

/* ***************************************************************************** */

/* 
 * 
 */
#define WF_NULL_EVENT_HDL -1
#define WF_NULL_STREAM_HDL -1
typedef int EVW_WFEventHdl;
typedef int EVW_WFStreamHdl;

enum EVW_WFPatternType {
	EVW_WF_DPM = 0,
	EVW_WF_CPM,
        EVW_WF_GENERIC, // for MSDI generic patterns
	EVW_WF_KINDS_OF_PATTERN,
	EVW_WF_ACTIVE_PATTERN
};
enum EVW_WFSearchDir {
	EVW_WF_FORWARD = 0,
	EVW_WF_BACKWARD
};

/* ***************************************************************************** */

union EVW_WFCEventStateNPass {
  int32 data;
  struct {
    BITFIELD2(
	      unsigned int	state_type:31,
	      unsigned 		pass:1
	      )
    } parts;
};

union EVW_WFCEventHeaderUnion {
  int32 data;
  struct {
    BITFIELD6(
	      unsigned action_wire:8,
	      unsigned action_init:1,
	      unsigned scan_bit:19,         // if this changes size update the GetScanBit () function
	      unsigned active_pattern:2,
	      unsigned pass:1,
	      unsigned not_a_trigger:1
	      )
      } parts;
};

// warning, by modifying this class you are changing the WFDataLog cache file format.
// be sure to check EVW_WFStreamFileData::FlexWrite() and EVW_WFStreamFileData::FlexRead()
class EVW_WFCEventData {
    private:
	double	time;
	union {
	  struct {
                EVW_WFCEventStateNPass event_data;
		int      dscp_index;          // the index to ShmptrNamePool
		int      file_index;          // the index to ShmptrNamePool
		int      linenumber;          // the linenumber for dscp & file
	    } my_state_pass;
	    float level;
	    struct {
	        EVW_WFCEventHeaderUnion hdr_data;
		unsigned cycle_count;
		float    period;
		int16    lv_nameid[EVW_WF_KINDS_OF_PATTERN];
                int16    _dummy; // put the offset field on an even 32 bit boundary
		int      offset[EVW_WF_KINDS_OF_PATTERN];
	    } head;
	    unsigned word[8];
	} data;

    friend class EVW_WFStreamFileData;

	// PROFILER VARIABLE -----------------------------------------------------------
	// Index for both description and filename are referred to the start of
	// the string in the class ShmptrNamePool.  The instance of ShmptrNamePool
	// is not keeped here for the purpose of the size of this class.  That
	// instance is keeped in the class EVW_WFDataLog for easy access.
	//      int       dscp_index;          // the index to ShmptrNamePool
	//      int       file_index;          // the index to ShmptrNamePool
	//      int       linenumber;          // the linenumber for dscp & file
	//______________________________________________________________________________

    public:
	EVW_WFCEventData();
	EVW_WFCEventData(short s, double t);
	EVW_WFCEventData(const EVW_WFCEventData &data);
	EVW_WFCEventData(double per, boolean pass_mode, boolean start_trigger, EVW_WFPatternType active,
	                 int cpm_lvid, int cpm_offset, int dpm_lvid, int dpm_offset);

	~EVW_WFCEventData() {}

	void   SetTime(double new_time); //inline
	double GetTime() const;          //inline

	// Methods for manipulating the my_state_pass struct in the union
	void  SetStateType(short new_state_type); //inline
	short GetStateType() const;               //inline
	void  SetFail();                          //inline
	void  SetPass();                          //inline
	int   IsFail() const;                     //inline

	// Methods for manipulating the level float in the union
	void   SetLevel(double l);  //inline
	double GetLevel() const;    //inline

	// Methods for manipulating the head struct in the union
	void              SetHeaderFail();                               //inline
	void              SetHeaderPass();                               //inline
	int               IsHeaderFail() const;                          //inline
	void              SetTrigger();                                  //inline
	void              SetTrigger(boolean value);                     //inline
	int               IsTrigger() const;                             //inline
	void              SetCycleCount(unsigned actual_cycle);          //inline
	unsigned          GetCycleCount() const;                         //inline
	void              SetPeriod(float per);                          //inline
	float             GetPeriod() const;                             //inline
	void              SetActivePattern(EVW_WFPatternType type);      //inline
	EVW_WFPatternType GetActivePattern() const;                      //inline
	void              SetLVId(int lv_id, EVW_WFPatternType type);    //inline
	int               GetLVId(EVW_WFPatternType type) const;         //inline
	void              SetOffset(int offset, EVW_WFPatternType type); //inline
	int               GetOffset(EVW_WFPatternType type) const;       //inline
	void              SetScanBit (int bit);                          //inline
	int               GetScanBit() const;                            //inline
    	void 		  SetAction_Wire (int wire);			 //inline
    	void		  SetAction_Init (int init);			 //inline
    	int		  GetAction_Wire() const;			 //inline
    	int		  GetAction_Init() const;			 //inline

	EVW_WFCEventData &operator=(const EVW_WFCEventData &data);
	int Valid() const; //inline

	void DebugDump(FILE *file, int indent) const;

	// PROFILER STUFF --------------------------------------------------------------
	// Methods for manipulating the prof struct in the union
	void set_dscp( int index );   // setting the index for description
	int  get_dscp( void ) const;  // getting the index for description
	void set_file( int index );   // setting the index for filename
	int  get_file( void ) const;  // getting the index for filename
	void set_line( int line );    // setting the linenumber
	int  get_line( void ) const;  // getting the linenumber
	//______________________________________________________________________________
};

inline void   EVW_WFCEventData::SetTime(double t) { time = t; }
inline double EVW_WFCEventData::GetTime() const { return time; }

inline void  EVW_WFCEventData::SetStateType(short s) { data.my_state_pass.event_data.parts.state_type = s; }
inline short EVW_WFCEventData::GetStateType() const { return data.my_state_pass.event_data.parts.state_type; }

inline void EVW_WFCEventData::SetFail() { data.my_state_pass.event_data.parts.pass = 0; }
inline void EVW_WFCEventData::SetPass() { data.my_state_pass.event_data.parts.pass = 1; }
inline int  EVW_WFCEventData::IsFail() const { return (data.my_state_pass.event_data.parts.pass != 1); }

inline int EVW_WFCEventData::Valid() const { return (data.my_state_pass.event_data.parts.state_type != 0x7FFFFFFF); }

inline double EVW_WFCEventData::GetLevel() const { return (double)(data.level); }
inline void EVW_WFCEventData::SetLevel(double l) { data.level = (float)l; }

inline void EVW_WFCEventData::set_dscp( int index )  { data.my_state_pass.dscp_index = index; } // EVW_WFCEventData::set_dscp
inline int  EVW_WFCEventData::get_dscp( void ) const { return data.my_state_pass.dscp_index;  } // EVW_WFCEventData::get_dscp

inline void EVW_WFCEventData::set_file( int index )  { data.my_state_pass.file_index = index; } // EVW_WFCEventData::set_file
inline int  EVW_WFCEventData::get_file( void ) const { return data.my_state_pass.file_index;  } // EVW_WFCEventData::get_file

inline void EVW_WFCEventData::set_line( int line )   { data.my_state_pass.linenumber = line;  } // EVW_WFCEventData::set_line
inline int  EVW_WFCEventData::get_line( void ) const { return data.my_state_pass.linenumber;  } // EVW_WFCEventData::get_file

inline void EVW_WFCEventData::SetHeaderFail() { data.head.hdr_data.parts.pass = 0; }
inline void EVW_WFCEventData::SetHeaderPass() { data.head.hdr_data.parts.pass = 1; }
inline int  EVW_WFCEventData::IsHeaderFail() const { return (data.head.hdr_data.parts.pass != 1); }

inline void EVW_WFCEventData::SetTrigger() { data.head.hdr_data.parts.not_a_trigger = 0; }
inline void EVW_WFCEventData::SetTrigger(boolean value) { data.head.hdr_data.parts.not_a_trigger = (boolean)(!value); }
inline int  EVW_WFCEventData::IsTrigger() const { return (data.head.hdr_data.parts.not_a_trigger == 0); }

inline void     EVW_WFCEventData::SetCycleCount(unsigned actual_cycle) { data.head.cycle_count = actual_cycle; }
inline unsigned EVW_WFCEventData::GetCycleCount() const { return data.head.cycle_count; }

inline void  EVW_WFCEventData::SetPeriod(float per) { data.head.period = per; }
inline float EVW_WFCEventData::GetPeriod() const { return data.head.period; }

inline void              EVW_WFCEventData::SetActivePattern(EVW_WFPatternType type) { data.head.hdr_data.parts.active_pattern = type; }
inline EVW_WFPatternType EVW_WFCEventData::GetActivePattern() const  { return (EVW_WFPatternType)data.head.hdr_data.parts.active_pattern; }

inline void EVW_WFCEventData::SetLVId(int lv_id, EVW_WFPatternType type) { if (type == EVW_WF_ACTIVE_PATTERN) type = (EVW_WFPatternType)data.head.hdr_data.parts.active_pattern; data.head.lv_nameid[(int)type] = lv_id; }
inline int  EVW_WFCEventData::GetLVId(EVW_WFPatternType type) const { if (type == EVW_WF_ACTIVE_PATTERN) type = (EVW_WFPatternType)data.head.hdr_data.parts.active_pattern; return data.head.lv_nameid[(int)type]; }

inline void EVW_WFCEventData::SetOffset(int set_offset, EVW_WFPatternType type) { if (type == EVW_WF_ACTIVE_PATTERN) type = (EVW_WFPatternType)data.head.hdr_data.parts.active_pattern; data.head.offset[(int)type] = set_offset; }
inline int  EVW_WFCEventData::GetOffset(EVW_WFPatternType type) const { if (type == EVW_WF_ACTIVE_PATTERN) type = (EVW_WFPatternType)data.head.hdr_data.parts.active_pattern; return data.head.offset[(int)type]; }

/* SetScanBit will add 1 to the incoming bit so we can store -1 in an unsigned.
   GetScanBit will subtract 1 from the stored data so we can get -1 back out from an unsigned.
   Now the largest count we can store is 2^19 - 2 (512K - 2). */
inline void EVW_WFCEventData::SetScanBit(int bit) { data.head.hdr_data.parts.scan_bit = bit + 1; }  // Add 1 so a -1 stores as 0
inline int  EVW_WFCEventData::GetScanBit() const { return (data.head.hdr_data.parts.scan_bit - 1); } // Subtract 1 so we get -1 back.

inline void EVW_WFCEventData::SetAction_Wire(int wire) { data.head.hdr_data.parts.action_wire = wire; }
inline int EVW_WFCEventData::GetAction_Wire() const { return data.head.hdr_data.parts.action_wire; }

inline void EVW_WFCEventData::SetAction_Init(int init) { data.head.hdr_data.parts.action_init = init; }
inline int EVW_WFCEventData::GetAction_Init() const { return data.head.hdr_data.parts.action_init; }

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

extern EVW_WFCEventData WF_null_event;

/* ***************************************************************************** */


union  EVW_WFCStartCycleDataUnion{
  int32 data;
  struct {
    BITFIELD2 (
	       unsigned int	event_handle:31,
	       unsigned pass:1
	      )
      } parts;    
};


class EVW_WFCStartCycleData {
private:
	double	time;
        EVW_WFCStartCycleDataUnion start_data;

friend class EVW_WFStartCycleFileData;
public:
	EVW_WFCStartCycleData() : time(0.0)  {start_data.parts.event_handle = 0x7FFFFFFF;  start_data.parts.pass = 1;}
	EVW_WFCStartCycleData(EVW_WFEventHdl evt_hdl, double t) : time(t) { start_data.parts.event_handle = evt_hdl; start_data.parts.pass = 1;}
	EVW_WFCStartCycleData(const EVW_WFCStartCycleData &data) :time(data.time) { start_data.parts.event_handle = data.start_data.parts.event_handle; start_data.parts.pass = data.start_data.parts.pass; }
	~EVW_WFCStartCycleData() {}

	void SetHandle(int evt_hdl); //inline
	void SetTime(double t); //inline
	void SetFail(); //inline
	void SetPass(); //inline
	int GetHandle() const; //inline
	double GetTime() const; //inline
	int IsFail() const; //inline

	EVW_WFCStartCycleData &operator=(const EVW_WFCStartCycleData &data);
	void DebugDump(FILE *file, int indent) const;
};

inline void EVW_WFCStartCycleData::SetHandle(int evt_hdl) { start_data.parts.event_handle = evt_hdl; }
inline void EVW_WFCStartCycleData::SetTime(double t) { time = t; }
inline void EVW_WFCStartCycleData::SetFail() { start_data.parts.pass = 0; }
inline void EVW_WFCStartCycleData::SetPass() { start_data.parts.pass = 1; }
inline int EVW_WFCStartCycleData::GetHandle() const { return start_data.parts.event_handle; }
inline double EVW_WFCStartCycleData::GetTime() const { return time; }
inline int EVW_WFCStartCycleData::IsFail() const { return (start_data.parts.pass != 1); }

/* ***************************************************************************** */

#endif
