#ifndef DPRO_PATTERN_HXX
#define DPRO_PATTERN_HXX

//**************************************************************************
//
//             Copyright (C) LTX Corp. 1998.  All Rights Reserved 
//
//**************************************************************************
//
//  Author:      Eric von Bayer
//  Description: DPRO Pattern routines for CPMEXT
//  History:     
//    12/4/98 EvB Created
//
//**************************************************************************

#include <tms/DPRO_FunctionPackets.hxx>
#include "DPRO_lite.hxx"

// Define macros to set and extract various portions of CPM Memory.
#define CPM_DATA(hi,lo)      ( hi & 0x0001FFFF ) 
#define CPM_CTRL(hi,lo)      ( ( ( hi & 0x00020000 ) << 1 ) | ( lo & 0x0003FFFF ) )

#define HI_CPM(ctrl,data) 	 ( ( ( ctrl & 0x00040000 ) >> 1 ) | ( data & 0x0001FFFF ) )
#define LO_CPM(ctrl,data) 	 ( ctrl & 0x0003FFFF )

// ReadCPMData & ReadCPMControl:
//   Basic routines for reading CPM Control and Data

int ReadCPMData(unsigned long addr);
ev_DPRO_CPMControl ReadCPMControl(unsigned long addr);

// WriteCPM:
//   Routine for writing a single location of CPM memory.
//   (If control or data are -1, they will use the previous data for that part.)

void WriteCPM(unsigned long addr, ev_DPRO_CPMControl control, int data);

// MergeCPM:
//   Routine for merging a single location of CPM memory (only merges the control portion).
//   (If control or data are -1, they will use the previous data for that part.)

void MergeCPM(unsigned long addr, ev_DPRO_CPMControl control, int data);
void MergeCPMAndData(unsigned long addr, ev_DPRO_CPMControl control, int data);

// FillPattern:
//   Routine to fill a consecutive block of memory with given CPM Control and Data.
//   (If control or data are -1, they will use the previous data for that part.)

void FillPattern(unsigned long start, unsigned long len, ev_DPRO_CPMControl control, int data);

// StuffPattern:
//   Routine for stuffing CPM Control and Data into a designated array of locations.
//   (If control or data are -1, they will use the previous data for that part.)

void StuffPattern(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data);

// MergePattern:
//   Routine for stuffing CPM Control and Data into a designated array of locations.
//   (only merges the control portion)
//   (If control or data are -1, they will use the previous data for that part.)

void MergePattern(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data);
void MergePatternAndData(unsigned long *locs, unsigned long len, ev_DPRO_CPMControl *control, int *data);

// ReadPattern:
//   Routine for reading a contiguous block of CPM Data or control back from CPM.
//   Block is the pointer to a block of memory, which you must allocate, to which
//   the Data or control are to be read.  (If is_control is TRUE, it will read CPM
//   Control, otherwise CPM Data.)

int* ReadPattern(int *block, unsigned long start, unsigned long len, boolean is_control);

// Pattern reload support
void evt_CreatePatternReload(int reload_id, int start_loc, int num_vecs, boolean internal_logic);
void evt_DeletePatternReload(int reload_id);
void evt_UpdatePatternReload(int reload_id);
void evt_ActivatePatternReload(int reload_id);

void evt_ForcePatternUpdate(int address, int num_vecs);

// Interrupt structure:

#define DPRO_MAX_DOWNLOADS 16

class DPROCPMTable;
class DPRODownload;
class DPROVariable;

class DPROCPMTable {
	private:
		unsigned long      *cpmexd_values;
		DPRODownload      **cpmexd_downloads;
		int                 table_len;
	public:
		DPROCPMTable();
		~DPROCPMTable();

		// Find the length of the table
		int TableLength(void);

		// Get value from table
		unsigned long DownloadValue(int offset);

		// Get an entry in the table (NULL = No entry)
		DPRODownload* Download(int offset, int download_num);

		// Find an entry in the table (NULL = No entry)
		DPRODownload* FindDownload(unsigned long value, int download_num);

		// Find an entry in the table (NULL = No table)
		DPRODownload* FindDownloadArray(unsigned long value);

		// Get the table (NULL = No table)
		DPRODownload* DownloadArray(int offset);
};

class DPROVariable {
	private:
		unsigned long   cpmexd_value;
		int             write_tcount;
		int             read_tcount;
		int             read_size;
		void           *data_ptr;
	public:
		DPROVariable();
		~DPROVariable();
		inline void SetCPMEXDValue(unsigned long val) { cpmexd_value = val; }
		inline int ReadTransCount(void) { return read_tcount; }

		inline int Size(void) { return read_size; }
		inline void SetSize(int size) { read_size = size; }
		inline void SetDataPointer(void *ptr) { data_ptr = ptr; }
};

class DPRODownload {
	private:
		unsigned long   site_map;
		unsigned long   memory_address;
		int             download_length;
		DPROVariable    dpro_variable; 

	public:
		DPRODownload();
		~DPRODownload();

		// Site map
		inline unsigned long SiteMap(void) { return site_map; }

		// Memory Address
		inline unsigned long MemoryAddress(void) { return memory_address; }
};

enum DPROReloadType {
	SlaveToTPA,
	InternalMaster,
	InternalSlave,
	InvalidReloadSetup
};

class DPROReload {
	private:
		int ReloadId;
		int Address;
		int NumVecs;
		short AllZeros;
		short RType;
		unsigned long *LowerData;
		unsigned long *UpperData;

		void ZapInternal ();
		void ZapData ();
		void UploadBlock ();
		void DownloadBlock ();
	public:
                static DPROReload NIL;        		//Added for Insure++
	 	DPROReload (int reload = 0);
		~DPROReload ();

		void SetInfo (int address, int num_vecs, DPROReloadType rtype);
		boolean Update ();
		boolean Load ();
		int GetAddress () const		{ return Address; };
		int GetNumVecs () const		{ return NumVecs; };
		DPROReloadType GetType () const	{ return (DPROReloadType) RType; };
		boolean IsAllZeros () const	{ return (boolean) AllZeros; }
};

class DPROReloadArray {
	private:
		DPROReload **Arr;
		int Length;
	public:
		DPROReloadArray ();
		~DPROReloadArray ();

		DPROReload &ObtainReload (int reload_id);	/* will allocate if it isn't there yet */
		DPROReload *GetReload (int reload_id);

		void Zap (int reload_id);
		int FindEmpty (int start_at = 0) const;

		int GetSize () const		{ return Length; };
};

extern DPROReloadArray DPRO_ReloadInfo; 		/* global storage information */

#endif /* DPRO_PATTERN_HXX */
