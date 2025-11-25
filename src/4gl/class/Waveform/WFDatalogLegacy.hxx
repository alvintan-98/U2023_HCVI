//
// Copyright (C) Trillium A Division of LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: WFDatalogLegacy.hxx
// Created: Jul 08, 2003
// Description:
//

#ifndef WFDATALOGLEGACY_HXX
#define WFDATALOGLEGACY_HXX


#ifndef WFDATALOG_FILE_HXX
#include <WFDataLogFile.hxx>
#endif


// These are legacy WFDataLog structures for version 4.0, 4.1 flex files
// DO NOT CHANGE THESE DATA STRUCTURES (or else).
// r10.5/2 == v4.0               (base capture flex)
// r10.5.3 == v4.1               (analog waveforms added)
// stauffer_LTXun23045/4 == v4.2 (multisegmentadded)

// v4.0 and v4.1 pattern type
enum EVW_LPatternType
{
  EVW_L_ACTIVE_PATTERN = 0,
  EVW_L_APG,
  EVW_L_DPM,
  EVW_L_CPM,
  EVW_L_KINDS_OF_PATTERN
};

union EVW_v4xEventStateNPass {
  int32 data;
  struct StateNPass {
    BITFIELD2(
	      unsigned int	state_type:31,
	      unsigned int	pass:1
	      )
      } parts;
};

// v4.0 event structure 
class EVW_v40EventData {
   private:
      double	time;
      EVW_v4xEventStateNPass my_state_pass;
      int dscp_index; // the index to ShmptrNamePool
      int file_index; // the index to ShmptrNamePool
      int linenumber; // the linenumber for dscp & file

  friend class EVW_v40StreamFileData;
//______________________________________________________________________________
      
   public:
      EVW_v40EventData();
      EVW_v40EventData(short s, double t);
      EVW_v40EventData(const EVW_v40EventData &data);
      ~EVW_v40EventData() {}
      void SetTime(double new_time); //inline
      void SetStateType(short new_state_type); //inline
      void SetFail(); //inline
      void SetPass(); //inline
      double GetTime() const; //inline
      short GetStateType() const; //inline
      int IsFail() const; //inline
      EVW_v40EventData &operator=(const EVW_v40EventData &data);
      int Valid() const; //inline
      void DebugDump(FILE *file, int indent) const;
      void set_dscp( int index );   // setting the index for description
      void set_file( int index );   // setting the index for filename
      void set_line( int line );    // setting the linenumber
      int get_dscp( void ) const;   // getting the index for description
      int get_file( void ) const;   // getting the index for filename
      int get_line( void ) const;   // getting the linenumber
};

inline void EVW_v40EventData::SetTime(double t) { time = t; }
inline void EVW_v40EventData::SetStateType(short s) { my_state_pass.parts.state_type = s; }
inline void EVW_v40EventData::SetFail() { my_state_pass.parts.pass = 0; }
inline void EVW_v40EventData::SetPass() { my_state_pass.parts.pass = 1; }
inline double EVW_v40EventData::GetTime() const { return time; }
inline short EVW_v40EventData::GetStateType() const { return my_state_pass.parts.state_type; }
inline int EVW_v40EventData::IsFail() const { return (my_state_pass.parts.pass != 1); }
inline int EVW_v40EventData::Valid() const { return (my_state_pass.parts.state_type != 0x7FFFFFFF); }
inline void EVW_v40EventData::set_dscp( int index ) { dscp_index = index; }
inline void EVW_v40EventData::set_file( int index ) { file_index = index; } 
inline void EVW_v40EventData::set_line( int line ) { linenumber = line; } 
inline int EVW_v40EventData::get_dscp( void ) const { return dscp_index; }
inline int EVW_v40EventData::get_file( void ) const { return file_index; }
inline int EVW_v40EventData::get_line( void ) const { return linenumber; }

// v4.1 event structure 
class EVW_v41EventData
{
private:
  double time;
  union 
  {
    EVW_v4xEventStateNPass my_state_pass;
    float level;
  } Level_or_State;  
  int dscp_index; // the index to ShmptrNamePool
  int file_index; // the index to ShmptrNamePool
  int linenumber; // the linenumber for dscp & file
  
  friend class EVW_v41StreamFileData;

public:
  EVW_v41EventData();
  EVW_v41EventData(short s, double t);
  EVW_v41EventData(const EVW_v41EventData &data);
  ~EVW_v41EventData() {}
  void SetTime(double new_time); //inline
  void SetStateType(short new_state_type); //inline
  void SetFail(); //inline
  void SetPass(); //inline
  double GetTime() const; //inline
  short GetStateType() const; //inline
  int IsFail() const; //inline
  double GetLevel() const; //inline
  void SetLevel(double l); //inline
  EVW_v41EventData &operator=(const EVW_v41EventData &data);
  int Valid() const; //inline
  void DebugDump(FILE *file, int indent) const;
  void set_dscp( int index );   // setting the index for description
  void set_file( int index );   // setting the index for filename
  void set_line( int line );    // setting the linenumber
  int get_dscp( void ) const;   // getting the index for description
  int get_file( void ) const;   // getting the index for filename
  int get_line( void ) const;   // getting the linenumber

};

inline void EVW_v41EventData::SetTime(double t) { time = t; }
inline void EVW_v41EventData::SetStateType(short s) { Level_or_State.my_state_pass.parts.state_type = s; }
inline void EVW_v41EventData::SetFail() { Level_or_State.my_state_pass.parts.pass = 0; }
inline void EVW_v41EventData::SetPass() { Level_or_State.my_state_pass.parts.pass = 1; }
inline double EVW_v41EventData::GetTime() const { return time; }
inline short EVW_v41EventData::GetStateType() const { return Level_or_State.my_state_pass.parts.state_type; }
inline int EVW_v41EventData::IsFail() const { return (Level_or_State.my_state_pass.parts.pass != 1); }
inline int EVW_v41EventData::Valid() const { return (Level_or_State.my_state_pass.parts.state_type != 0x7FFFFFFF); }
inline double EVW_v41EventData::GetLevel() const { return (double)(Level_or_State.level); }
inline void EVW_v41EventData::SetLevel(double l) { Level_or_State.level = (float)l; }
inline void EVW_v41EventData::set_dscp( int index ) { dscp_index = index; }
inline void EVW_v41EventData::set_file( int index ) { file_index = index; }
inline void EVW_v41EventData::set_line( int line ) { linenumber = line; }
inline int EVW_v41EventData::get_dscp( void ) const { return dscp_index; }
inline int EVW_v41EventData::get_file( void ) const { return file_index; }
inline int EVW_v41EventData::get_line( void ) const { return linenumber; }

class EVW_v42EventData {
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
		int16    lv_nameid[2];
		int      offset[2];
	    } head;
	    unsigned word[6];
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
	EVW_v42EventData();
	~EVW_v42EventData() {}

         double GetTime() const;          //inline

         // Methods for manipulating the my_state_pass struct in the union
         short GetStateType() const;               //inline
         int   IsFail() const;                     //inline

         // Methods for manipulating the level float in the union
         double GetLevel() const;    //inline

         // Methods for manipulating the head struct in the union
         void              SetHeaderPass();                               //inline
         int               IsHeaderFail() const;                          //inline
         void              SetTrigger(boolean value);                     //inline
         int               IsTrigger() const;                             //inline
         unsigned          GetCycleCount() const;                         //inline
         float             GetPeriod() const;                             //inline
         EVW_WFPatternType GetActivePattern() const;                      //inline
         int               GetLVId(EVW_WFPatternType type) const;         //inline
         int               GetOffset(EVW_WFPatternType type) const;       //inline
         int               GetScanBit() const;                            //inline
         void              SetAction_Init (int init);                     //inline
         int               GetAction_Wire() const;                        //inline
         int               GetAction_Init() const;                        //inline
         EVW_v42EventData &operator=(const EVW_v42EventData &data);
         int Valid() const; //inline

         void DebugDump(FILE *file, int indent) const;

         // PROFILER STUFF --------------------------------------------------------------
         // Methods for manipulating the prof struct in the union
         int  get_dscp( void ) const;  // getting the index for description
         int  get_file( void ) const;  // getting the index for filename
         int  get_line( void ) const;  // getting the linenumber
	//______________________________________________________________________________
};

 inline double EVW_v42EventData::GetTime() const { return time; }
 inline short EVW_v42EventData::GetStateType() const { return data.my_state_pass.event_data.parts.state_type; }
 inline int  EVW_v42EventData::IsFail() const { return (data.my_state_pass.event_data.parts.pass != 1); }
 inline int EVW_v42EventData::Valid() const { return (data.my_state_pass.event_data.parts.state_type != 0x7FFFFFFF); }
 inline double EVW_v42EventData::GetLevel() const { return (double)(data.level); }
 inline int  EVW_v42EventData::get_dscp( void ) const { return data.my_state_pass.dscp_index;  } // EVW_v42EventData::get_dscp
 inline int  EVW_v42EventData::get_file( void ) const { return data.my_state_pass.file_index;  } // EVW_v42EventData::get_file
 inline int  EVW_v42EventData::get_line( void ) const { return data.my_state_pass.linenumber;  } // EVW_v42EventData::get_file
 inline int  EVW_v42EventData::IsHeaderFail() const { return (data.head.hdr_data.parts.pass != 1); }
 inline int  EVW_v42EventData::IsTrigger() const { return (data.head.hdr_data.parts.not_a_trigger == 0); }
 inline unsigned EVW_v42EventData::GetCycleCount() const { return data.head.cycle_count; }
 inline float EVW_v42EventData::GetPeriod() const { return data.head.period; }
 inline EVW_WFPatternType EVW_v42EventData::GetActivePattern() const  { return (EVW_WFPatternType)data.head.hdr_data.parts.active_pattern; }
 inline int  EVW_v42EventData::GetLVId(EVW_WFPatternType type) const { if (type == EVW_WF_ACTIVE_PATTERN) type = (EVW_WFPatternType)data.head.hdr_data.parts.active_pattern; return data.head.lv_nameid[(int)type]; }
 inline int  EVW_v42EventData::GetOffset(EVW_WFPatternType type) const { if (type == EVW_WF_ACTIVE_PATTERN) type = (EVW_WFPatternType)data.head.hdr_data.parts.active_pattern; return data.head.offset[(int)type]; }

 /* SetScanBit will add 1 to the incoming bit so we can store -1 in an unsigned.
    GetScanBit will subtract 1 from the stored data so we can get -1 back out from an unsigned.
    Now the largest count we can store is 2^19 - 2 (512K - 2). */
 inline int  EVW_v42EventData::GetScanBit() const { return (data.head.hdr_data.parts.scan_bit - 1); } // Subtract 1 so we get -1 back.
 inline int EVW_v42EventData::GetAction_Wire() const { return data.head.hdr_data.parts.action_wire; }
 inline int EVW_v42EventData::GetAction_Init() const { return data.head.hdr_data.parts.action_init; }

union EVW_LGlobalCycleDataUnion {
  int32 data;
  struct {
    BITFIELD4 (
	       unsigned int unused:28,
	       unsigned int active_pattern:2,
	       unsigned int pass:1,
	       unsigned int not_a_trigger:1
	       )
  } parts;
};

// v4.0, V4.1 global cycle data, retired in v4.2
// and was replaced with header streams
class EVW_LGlobalCycleData 
{
private:
  double period;
  EVW_LGlobalCycleDataUnion cycle_data;
  unsigned cycle_count;
  int lv_nameid[EVW_L_KINDS_OF_PATTERN];
  int offset[EVW_L_KINDS_OF_PATTERN];
  int x_address;
  int y_address;
  int scan_bit;
  

  friend class EVW_LGlobalCycleFileData;

public:
  // EVW_LGlobalCycleData();
  EVW_LGlobalCycleData(double per=0.0, 
		       boolean pass_mode=(boolean)TRUE, 
		       boolean start_trigger=(boolean)FALSE, 
		       EVW_LPatternType active=EVW_L_CPM, 
		       int cpm_lvid = 0, 
		       int cpm_offset = 0,
		       int dpm_lvid = 0,
		       int dpm_offset = 0, 
		       int apg_lvid = 0,
		       int apg_offset = 0,
		       int x_address = 0,
		       int y_address = 0);
  EVW_LGlobalCycleData(const EVW_LGlobalCycleData &data);
  ~EVW_LGlobalCycleData() {}
  void SetPeriod(double per); //inline
  void SetFail(); //inline
  void SetPass(); //inline
  void SetTrigger(); //inline
  void SetCycleCount(unsigned actual_cycle); //inline
  void SetActivePattern(EVW_LPatternType type); //inline
  void SetLVId(int lv_id, EVW_LPatternType type); //inline
  void SetOffset(int offset, EVW_LPatternType type); //inline
  void SetXAddress(int x_address); //inline
  void SetYAddress(int y_address); //inline
  void SetScanBit (int bit);       // inline
  double GetPeriod() const; //inline
  int IsFail() const; //inline
  int IsTrigger() const; //inline
  unsigned GetCycleCount() const; //inline
  EVW_LPatternType GetActivePattern() const; //inline
  int GetLVId(EVW_LPatternType type) const; //inline
  int GetOffset(EVW_LPatternType type) const; //inline
  int GetXAddress() const; //inline
  int GetYAddress() const; //inline
  int GetNewFormat() const; //inline
  int GetScanBit() const;   //inline
  EVW_LGlobalCycleData &operator=(const EVW_LGlobalCycleData &data);
  void DebugDump(FILE *file, int indent) const;
};

inline void EVW_LGlobalCycleData::SetPeriod(double per) { period = per; }
inline void EVW_LGlobalCycleData::SetFail() { cycle_data.parts.pass = 0; }
inline void EVW_LGlobalCycleData::SetPass() { cycle_data.parts.pass = 1; }
inline void EVW_LGlobalCycleData::SetTrigger() { cycle_data.parts.not_a_trigger = 0; }
inline void EVW_LGlobalCycleData::SetCycleCount(unsigned actual_cycle) { cycle_count = actual_cycle; }
inline void EVW_LGlobalCycleData::SetActivePattern(EVW_LPatternType type) { cycle_data.parts.active_pattern = type; }
inline void EVW_LGlobalCycleData::SetLVId(int lv_id, EVW_LPatternType type) { if (type == EVW_L_ACTIVE_PATTERN) type = (EVW_LPatternType)cycle_data.parts.active_pattern; lv_nameid[(int)type] = lv_id; }
inline void EVW_LGlobalCycleData::SetOffset(int set_offset, EVW_LPatternType type) { if (type == EVW_L_ACTIVE_PATTERN) type = (EVW_LPatternType)cycle_data.parts.active_pattern; offset[(int)type] = set_offset; }
inline void EVW_LGlobalCycleData::SetXAddress(int x) { x_address = x;}
inline void EVW_LGlobalCycleData::SetYAddress(int y) { y_address = y;}
inline void EVW_LGlobalCycleData::SetScanBit(int bit) { scan_bit = bit;}

inline double EVW_LGlobalCycleData::GetPeriod() const { return period; }
inline int EVW_LGlobalCycleData::IsFail() const { return (cycle_data.parts.pass != 1); }
inline int EVW_LGlobalCycleData::IsTrigger() const { return (cycle_data.parts.not_a_trigger == 0); }
inline unsigned EVW_LGlobalCycleData::GetCycleCount() const { return cycle_count; }
inline EVW_LPatternType EVW_LGlobalCycleData::GetActivePattern() const  { return (EVW_LPatternType)cycle_data.parts.active_pattern; }
inline int EVW_LGlobalCycleData::GetLVId(EVW_LPatternType type) const { if (type == EVW_L_ACTIVE_PATTERN) type = (EVW_LPatternType)cycle_data.parts.active_pattern; return lv_nameid[(int)type]; }
inline int EVW_LGlobalCycleData::GetOffset(EVW_LPatternType type) const { if (type == EVW_L_ACTIVE_PATTERN) type = (EVW_LPatternType)cycle_data.parts.active_pattern; return offset[(int)type]; }
inline int EVW_LGlobalCycleData::GetXAddress() const { return x_address; }
inline int EVW_LGlobalCycleData::GetYAddress() const { return y_address; }
inline int EVW_LGlobalCycleData::GetNewFormat() const { return lv_nameid[EVW_L_ACTIVE_PATTERN]; }
inline int EVW_LGlobalCycleData::GetScanBit() const { return scan_bit; }


//75723 for converting v4.0 to v4.2 capture flex files
class EVW_v40StreamFileData : public EVW_WFStreamFileData 
{
public:
  EVW_v40StreamFileData(EVW_WFCStreamTbl* tbl);
  ~EVW_v40StreamFileData ();  
  virtual int FlexRead();
};

//75723 for converting v4.1 to v4.2 capture flex files
class EVW_v41StreamFileData : public EVW_WFStreamFileData 
{
public:
  EVW_v41StreamFileData(EVW_WFCStreamTbl* tbl);
  ~EVW_v41StreamFileData ();  
  virtual int FlexRead();
};

class EVW_v42StreamFileData : public EVW_WFStreamFileData 
{
public:
  EVW_v42StreamFileData(EVW_WFCStreamTbl* tbl);
  ~EVW_v42StreamFileData ();  
  virtual int FlexRead();
};

//75723 We need to bring this back to convert  
// v4.0 and v4.1 to v4.2 flex files
class EVW_LGlobalCycleFileData : public EVf_Section 
{
private:
  EVW_WFCStreamTbl *stream_tbl; // persistance
public:
  EVW_LGlobalCycleFileData( EVW_WFCStreamTbl* tbl);
  ~EVW_LGlobalCycleFileData ();
  int FlexRead();
  void DebugDump(FILE *file=stderr, unsigned int indent=0) const;
  const char* Id() const;
};


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

