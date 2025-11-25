#ifndef EV_STORED_STATE_H
#define EV_STORED_STATE_H


#include <stdio.h>
#include <tpa.h>
#include <tr_magic.h>
#include <d_list.h>
#include <ev_id.h>
#include "include/debug_statement.h"
#include <StoredState.hxx>
#include <ev_stored_block.h>
#include "include/Multisite.hxx"
#include "include/debug_statement.h"

enum  ev_ss_stat {
	EV_SS_STAT_OPEN,	/* in the process of filling it up */
	EV_SS_STAT_CLOSE,	/* closed, not changing */
	EV_SS_STAT_EXEC 	/* In Execution */
};

class ev_SS_Owner : public d_list {	 /* link list of Stored state owners */
    public:
	enum OwnerType {	/* type of the Owner other than TCID */
		SubStateUsage	= 1,	/* used as an substored state */
		StoredArcNode	,	/* used as a node of an arc */
		TestContext,		/* used in another test context */
		Illegal		
	};
    private:
	const OwnerType	Type;
	const unsigned32 TCID;
	const unsigned32 TC_SS_ID;
	
	void Dump();    /* Don't call this!! This is a bodyless function. Added to remove compiler warning. */
    public:
	ev_SS_Owner(OwnerType type, int tcid, int tc_ss_id); 
	~ev_SS_Owner()
	{
	}

	void AddOwner(OwnerType type, int tcid, int id);	/* add owner tcid */

	void DeleteOwner(OwnerType type, int tcid, int id); /* delete the owner specified */

	void ClearOwner();	/* clear changes with all the owners */

	int32 Tcid() const { return TCID; }

	unsigned32 SSID() const { return TC_SS_ID; } 

	OwnerType GetType() const { return Type; }
	
	/* usage will return 0, if tcid && ss_id pair is not found */
	/* 1, if the pair is the last thing in the list and > 1 if */
	/* other owners also exists */
	int Usage(OwnerType type, int tcid, int ss_id, int count=0, boolean found=(boolean) FALSE) const;

	void Dump(void *Stream = NULL , int count = 1) const;
	
};

class ev_StoredStateArray;
class ev_Digital_SS;

class ev_StoredState {
	friend class ev_StoredStateArray;	/* only this thing can construct and destruct */
	protected:
		unsigned32 	magic;		/* If valid stored state header then */
						/* magic==(EV_SS_HEAD_MAGIC) */
		const int32	ss_id;		/* Stored state ID assigned to this stored state */
		ev_ss_type 	ss_type; 	/* type of this stored state */

		ev_ss_stat	status;		/* stored state can either be */
						/* new==(EV_SS_STAT_CLOSE),  */
						/* open==(EV_SS_STAT_OPEN) */
						/* closed==(EV_SS_STAT_CLOSE) */
						/* executing = (EV_SS_STAT_EXEC */
		boolean		un_map;		/* TRUE if the stored block have resource mappings removed */
		boolean		un_cal;		/* TRUE if the stored block have calibration factors removed */
		unsigned32	block_cnt;	/* Number of stored blocks in the stored state */
		ev_sb_blk 	*head;		/* points to the first stored block */
		ev_sb_blk	*tail;		/* points to the last stored block */
		
		ev_SS_Owner	Owner;		/* list of stored state owners */

		int		CalID;		/* Calibration BFT associated with this stored state */
		int		FlowNodeID;	/* Unique ID passed down by flow. Used to group common StoredStates
						   in Fast Marker Reload. */
		ev_Digital_SS   *DigSS;		/* Manager of hardware stored states */

		ev_StoredState(int Tcid, int tc_ss_id, ev_ss_type Type, int32 Ss_id);


		virtual ~ev_StoredState();

	public:
			
			
		/* see Usage() for owners */
		int Usage(ev_SS_Owner::OwnerType type, int tcid, int tc_ss_id) const 	
		{
			EV_ASSERT2 (magic == (unsigned32) EV_SS_HEAD_MAGIC, 
				"Not a Stored state %08x != %08x", 
				magic, (unsigned32) EV_SS_HEAD_MAGIC);
			return(Owner.Usage(type, tcid, tc_ss_id));
		}

		ev_ss_type Type() const	/* return the type of stored state */
		{
			EV_ASSERT2 (magic == (unsigned32) EV_SS_HEAD_MAGIC, 
				"Not a Stored state %08x != %08x", 
				magic, (unsigned32) EV_SS_HEAD_MAGIC);
			return(ss_type);
		}

		int ID() const		
		{
			EV_ASSERT2 (magic == (unsigned32) EV_SS_HEAD_MAGIC, 
				"Not a Stored state %08x != %08x", 
				magic, (unsigned32) EV_SS_HEAD_MAGIC);
			return(ss_id);
		}

		ev_ss_stat Status() const
		{
			EV_ASSERT2 (magic == (unsigned32) EV_SS_HEAD_MAGIC, 
				"Not a Stored state %08x != %08x", 
				magic, (unsigned32) EV_SS_HEAD_MAGIC);
			return(status);
		}


		boolean MapStatus() const	/* return TRUE if it is not mapped */
		{
			EV_ASSERT2 (magic == (unsigned32) EV_SS_HEAD_MAGIC, 
				"Not a Stored state %08x != %08x", 
				magic, (unsigned32) EV_SS_HEAD_MAGIC);
			return(un_map);
		}
			
			
		boolean CalStatus() const	/* return TRUE if is it not Cal'ed */
		{
			EV_ASSERT2 (magic == (unsigned32) EV_SS_HEAD_MAGIC, 
				"Not a Stored state %08x != %08x", 
				magic, (unsigned32) EV_SS_HEAD_MAGIC);
			return(un_cal);
		}

		/* register a user other than the original creator */
		void Reg(ev_SS_Owner::OwnerType type, int tcid, int tc_ss_id) 
		{
			TR_DEBUG1 ( EV_STORED_STATE, BIT_0, 0, "Reg(%d)", tcid);
			Owner.AddOwner(type, tcid, tc_ss_id);
		}

		void UnReg(ev_SS_Owner::OwnerType type, int tcid, int tc_ss_id)	/* remove a user registration */
		{
			TR_DEBUG1 ( EV_STORED_STATE, BIT_0, 0, "UnReg(%d)", tcid);
			Owner.DeleteOwner(type, tcid, tc_ss_id);
		}

		void Dump( void *Stream = NULL ) const;	/* dump out the content of the object */
			
		boolean Execute();	/* send to tester */

		ev_sb_blk *NewBlk(ev_sb_blk::ev_sb_type Type);	/* create a new stored block of type Type */

		void ClearStoredBlock();	/* clean off the stored blocks */

		void ClearOwner() { Owner.ClearOwner(); }	/* inform the owners a change has occured */

		void SetCal(int Cal) { CalID = Cal; }
		int GetCal() const { return CalID; }

		void SetFlowNodeID (int id)	{ FlowNodeID = id; }
		int GetFlowNodeID () const	{ return FlowNodeID; }
		virtual void Close() = 0;
		virtual void Open() = 0;

		virtual void Write(ev_sb_blk::ev_sb_type Type, uintptr_t Addr, unsigned32 Value) = 0;
		virtual void Write(ev_sb_blk::ev_sb_type Type, int IType, unsigned32 *Addrs, int NumAddr, unsigned32 *Datas, int NumData) = 0;
		virtual void WriteDigSS (reg_names reg, int32 instance, unsigned32 data);
		virtual void Write(ev_sb_blk::ev_sb_type Type, int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range) = 0;


};


class ev_SS_Sequential : public ev_StoredState {
	friend class ev_StoredStateArray;	/* only this thing can construct and destruct */
		ev_sb_blk *current;	/* currently openned block */
		ev_sb_blk::ev_sb_type current_type;/* current block type */

		ev_SS_Sequential( int Tcid, int tc_ss_id, ev_ss_type Type, int32 Ss_id );
		~ev_SS_Sequential();

		void Close();	/* close the stored state */
		void Open();	/* open the stored state */

		void Write(ev_sb_blk::ev_sb_type Type, uintptr_t Addr, unsigned32 Value);
		void Write(ev_sb_blk::ev_sb_type Type, int IType, unsigned32 *Addrs, int NumAddr, unsigned32 *Datas, int NumData);
		void Write(ev_sb_blk::ev_sb_type Type, int32 param, int32 instance, tr_float_t fvalue, float64 dvalue, int32 range);
		
};



class ev_SS_NonSequential : public ev_StoredState {
	friend class ev_StoredStateArray;	/* only this thing can construct and destruct */
		ev_sb_blk *current[ev_sb_blk::Illegal];	/* currently openned block */

		ev_SS_NonSequential( int Tcid, int tc_ss_id, ev_ss_type Type, int32 Ss_id );
		~ev_SS_NonSequential();

		void Close() {}	/* close the stored state */
		void Open() {}	/* open the stored state */

		void Write(ev_sb_blk::ev_sb_type , uintptr_t , unsigned32 ) {}
		void Write(ev_sb_blk::ev_sb_type /*Type*/, int /*IType*/, unsigned32 */*Addrs*/, int /*NumAddr*/, unsigned32 */*Datas*/, int /*NumData*/) {};
		void Write(ev_sb_blk::ev_sb_type /*Type*/, int32 /*param*/, int32 /*instance*/, tr_float_t /*fvalue*/, float64 /*dvalue*/, int32 /*range*/) {  /* Intentionally kept blank */ };
		
};	

/********************************************************************************
		Array controlling the stored states
 ********************************************************************************/

#define EV_SS_ID_BLK	20			/* block size allocated if more ID is needed */
#define EV_SS_ID_INIT	(EV_SS_ID_BLK * 2)	/* initial stored state ID size */


class ev_StoredStateArray : public ev_id {
		ev_StoredState **List;	/* array of pointers to stored states */
	public:
		ev_StoredStateArray() : ev_id(EV_SS_ID_INIT, EV_SS_ID_BLK) 
		{
			/* associate the list with the variable size array */
			OwnArray((uintptr_t **) &(List));
		}
		~ev_StoredStateArray();

		/* allocate a new stored state  */
		ev_StoredState *Allocate(int tcid, int tc_ss_id, ev_ss_type type); 

		ev_StoredState *GetSS(int Id)	/* get the stored state of Id */
		{
			if (Id < Size() && Id > 0) {	/* if within the Id range */
				ev_StoredState *tmp = List[Id];	/* get the value */
				return((tmp != (ev_StoredState *) UNOCCUPIED ?
					tmp : (ev_StoredState *) NULL));
			} else return((ev_StoredState *) NULL);
		}


		/* deallocate the stored state */
		void DeAllocate(ev_SS_Owner::OwnerType type, int tcid, int tc_ss_id, int Id); 

		/* Dump out contents of the object */
		void Dump( void *Stream = NULL ) const;
};

#define EV_MAX_CBIFGL2_BOARDS MAX_TESTER_PINS_ARRAYSIZE/PINS_PER_CBIF
extern ev_StoredState *Current_SS_Open;
extern ev_StoredStateArray *Global_SS_Array;

struct ev_AddrDataFlags {
    uintptr_t Addr;     /* register name or address for VX4 */
    unsigned32 Data;
    unsigned32 Flags;
};

enum ev_DigSS_Quad {
    ev_Quad_0   = 0,
    ev_Quad_1   = 1,
    ev_Quad_2   = 2,
    ev_Quad_3   = 3,
    ev_Quad_All = 4
};

#define EV_DIGSS_ALLPIN   0x80000000
typedef void (*ev_SS_MemMove)(int, int, int);

class ev_DigSS_Cache;
class ev_SS_Manage;

class ev_Digital_SS {
    public:

	ev_Digital_SS ();
	virtual ~ev_Digital_SS ();

	virtual boolean Write (reg_names reg, int32 t_pin, unsigned32 data) = 0;
	

	virtual void Open () = 0;
	virtual boolean Close () = 0;
	virtual void Execute () = 0;
	virtual void Dump (FILE *fp = stderr) = 0;

    private:

	int32 SSId;

	ev_Digital_SS (const ev_Digital_SS &);                /* Not supported */
	ev_Digital_SS &operator = (const ev_Digital_SS &);    /* Not supported */

};

class ev_TPAT_SS : public ev_Digital_SS {
    public:

	ev_TPAT_SS ();
	virtual ~ev_TPAT_SS ();

	virtual boolean Write (reg_names reg, int32 t_pin, unsigned32 data);

	virtual void Open ();
	virtual boolean Close ();
	virtual void Execute ();
	virtual void Dump (FILE *fp = stderr);

	boolean Verify (); /* Verify what's been written into SS with Cache */

	void LoadHW (ev_AddrDataFlags *ptr, int array_size, int num_entries, boolean use_softwaress = FALSE);

	boolean ValidCache () const;                 /* Check Cache for NULL */
	boolean ValidCache (boolean create = FALSE); /* Check Cache for NULL - new Cache if NULL and create == TRUE */
	boolean ValidMemId () const;
	static boolean ValidMem ();               /* Check MemoryManager for NULL */
	static boolean ValidMem (boolean create); /* Check MemoryManager for NULL - new Cache if NULL and create == TRUE */

	static void DumpId (int id, FILE *fp = stderr);

    private:

	int MemId;

	unsigned32 *SoftwareSS;
	int         NumSoftwarePairs;

	int CalcEntries (ev_AddrDataFlags *ptr, int array_size);

	static ev_SS_Manage *MemoryManager;
	static ev_DigSS_Cache *Cache;
	static boolean dumpit;
	static void MemMove (int memid, int newoffset, int index);

	ev_TPAT_SS (const ev_TPAT_SS &);                /* Not supported */
	ev_TPAT_SS &operator = (const ev_TPAT_SS &);    /* Not supported */

};

class ev_CBIFGL2_SS : public ev_Digital_SS {
    public:

	ev_CBIFGL2_SS ();
	virtual ~ev_CBIFGL2_SS ();

	virtual boolean Write (reg_names reg, int32 t_pin, unsigned32 data);

	virtual void Open ();
	virtual boolean Close ();
	virtual void Execute ();
	virtual void Dump (FILE *fp = stderr);

	boolean Verify (); /* Verify what's been written into SS with Cache */

	void LoadHW (ev_DigSS_Quad which, ev_AddrDataFlags *ptr, int array_size, int num_entries, boolean use_softwaress = FALSE);

	boolean ValidCache () const; /* Check Cache for NULL */
	boolean ValidCache (boolean create = FALSE); /* Check Cache for NULL - new Cache if NULL and create == TRUE */
	boolean ValidMemId (int which) const;
	static boolean ValidMem (int which);                         /* Check MemoryManager for NULL */
	static boolean ValidMem (int which, boolean create);         /* Check MemoryManager for NULL - new Cache if NULL and create == TRUE */

    private:

	int *MemId;

	unsigned32 **SoftwareSS;
	int        *NumSoftwarePairs;

	int CalcEntries (ev_AddrDataFlags *ptr, int array_size);
	int CalcSoftwareUsage (ev_AddrDataFlags *ptr, int array_size);

	static ev_SS_Manage **MemoryManager;
	static ev_DigSS_Cache *Cache;
	static const int Max;
	static void MemMove (int memid, int newoffset, int index);

	boolean WaitForSSDump () const;

	ev_CBIFGL2_SS (const ev_CBIFGL2_SS &);                /* Not supported */
	ev_CBIFGL2_SS &operator = (const ev_CBIFGL2_SS &);    /* Not supported */

};

const int TOTAL_CHAN_GROUPS = 4;  /* maximum number of timeset pin groups */
const int MAX_TS_GRP = TOTAL_WAVEFORM_SETS * TOTAL_CHAN_GROUPS;  /* maximum size of TS_Grp array */

struct TS_Grp_t {
    int TS;    /* time set number (0 - 63) */
    int Grp;   /* channel group number: 4 groups of 256 channels each (VX4 stored state hardware design) */
               /*   group 0 => channels 0, 4,  8, 12, ...1020                                            */
               /*   group 1 => channels 1, 5,  9, 13, ...1021                                            */
	       /*   group 2 => channels 2, 6, 10, 14, ...1022                                            */
               /*   group 3 => channels 3, 7, 11, 15, ...1023                                            */
};

enum ev_DPM_SS_Load {
    DPM_SS_LOAD_FROM_CACHE,  /* load Stored State HW Memory from cache */
    DPM_SS_LOAD_FROM_HW,     /* load Stored State HW Memory directly from HW */
    DPM_SS_USE_SW_SS         /* use Software Stored State memory */
};

class ev_DPM_SS : public ev_Digital_SS {
    public:

	ev_DPM_SS ();
	virtual ~ev_DPM_SS ();

	virtual boolean Write (reg_names reg, int32 t_pin, unsigned32 data);

	virtual void Open ();
	virtual boolean Close ();
	virtual void Execute ();
	boolean Verify (); /* Verify what's been written into DPM with Cache */
	virtual void Dump (FILE *fp = stderr);

	int GetSize () const { return Size; }
	boolean TimeSetChanGroup[TOTAL_WAVEFORM_SETS][TOTAL_CHAN_GROUPS];
	int FindSetIndex (int ts, int channel);
	void LoadHW (ev_AddrDataFlags *ptr, int array_size, int num_entries, ev_DPM_SS_Load hw_load_mode); 
	int GetTGRegIndex (reg_names reg);
	int CalcDPMSize(ev_AddrDataFlags *parse_array, int array_size);

	boolean ValidCache (boolean create = FALSE); /* Check Cache for NULL - new Cache if NULL and create == TRUE */

    private:

	int DPM_Pid;
	int DPMLoadAddr;
	TS_Grp_t TS_Grp[MAX_TS_GRP];  /* list of timesets and associated chan/group in SS DPM memory */

	unsigned32 *SoftwareSS;
	int         Size;       /* number of timeset/channel groups */
	int         NumSoftwarePairs;

	int CalcEntries (ev_AddrDataFlags *ptr, int array_size);
	int CalcSoftwareUsage (ev_AddrDataFlags *ptr, int array_size);
	int GetTGInitData (int SS_reg_index);

	static ev_DigSS_Cache *Cache;

	ev_DPM_SS (const ev_DPM_SS &);                /* Not supported */
	ev_DPM_SS &operator = (const ev_DPM_SS &);    /* Not supported */

};

class ev_DigSS_Cache {
    public:
	ev_DigSS_Cache ();

	virtual boolean Write (reg_names reg, int32 t_pin, unsigned32 data) = 0;
	virtual ev_AddrDataFlags *Parse (int &num_entries, ev_DigSS_Quad quad = ev_Quad_All) = 0;
	virtual int GetNumEntries (int ts, ev_DigSS_Quad quad = ev_Quad_All) = 0;
	virtual void Init () = 0;
	virtual void Dump (FILE *fp = stderr) = 0;

    private:
	ev_DigSS_Cache (const ev_DigSS_Cache &);                    /* Not supported */
	ev_DigSS_Cache &operator = (const ev_DigSS_Cache &);        /* Not supported */
};


#define EV_DIGSS_NUM_TG_REG 8
#define EV_DIGSS_NUM_EV_REG 4
    
class ev_VX6_DigSS_Cache : public ev_DigSS_Cache {
public:
    ev_VX6_DigSS_Cache ();
    
    virtual boolean Write (reg_names reg, int32 t_pin, unsigned32 data);
    virtual ev_AddrDataFlags *Parse (int &num_entries, ev_DigSS_Quad quad = ev_Quad_All);
    virtual int GetNumEntries (int ts, ev_DigSS_Quad quad = ev_Quad_All);
    virtual void Init ();
    virtual void Dump (FILE *fp = stderr);
    boolean IsTGTChUsed (int32 t_pin) const;
    unsigned32 GetTGData (int32 t_pin, int32 ts, reg_names tg_reg, boolean return_valid_value) const;
    boolean IsEMRUsed () const { return UsesEMR; }
    
private:
    void SetMarker  (int32 t_pin, int marker, unsigned32 value);
    void SetEvent   (int32 t_pin, int event, unsigned32 value);
    void SetPointer (int32 t_pin, unsigned32 value);
    void AddOther   (reg_names reg, int32 t_pin, unsigned32 data);
    void SetTGTChUsed (int32 t_pin);
    
    unsigned32 GetEventValue (int event, int currentval, unsigned32 changeval, int *inc_if_default = NULL);
    unsigned32 GetMarker (int32 t_pin, int marker, int32 ts, boolean return_valid_value) const;
    unsigned32 GetEvent (int32 t_pin, int event, int32 ts, boolean return_valid_value) const;

    boolean ValidChan (int32 t_pin) const;
    boolean ValidMarker (int marker) const;
    boolean ValidEvent (int event) const;
    boolean ValidTimeset (unsigned32 timeset) const;
    
    reg_names GetTGName (int tg);
    reg_names GetEVName (int ev);
    
    boolean AllPin;
    
    unsigned32 Fatsptr[MAX_TESTER_PINS_ARRAYSIZE];
    unsigned32 Fatg[EV_DIGSS_NUM_TG_REG][TOTAL_WAVEFORM_SETS][MAX_TESTER_PINS_ARRAYSIZE];
    unsigned32 Fatgev[EV_DIGSS_NUM_EV_REG][TOTAL_WAVEFORM_SETS][MAX_TESTER_PINS_ARRAYSIZE];
    unsigned32 TGTChUsed[MAX_TESTER_PINS_ARRAYSIZE / 32];
    int NumEntries[TOTAL_WAVEFORM_SETS]; 
    boolean    TimesetsUsed;
    boolean    UsesEMR;                                       /* flag used to identify that EMR is used within this stored state */

    int       OtherIndex;
    VIntArray OtherRegs;
    VIntArray OtherChans;
    VIntArray OtherVals;
    VIntArray OtherFlags;
    
    std::vector<ev_AddrDataFlags> ParseArray;
    
    ev_VX6_DigSS_Cache (const ev_VX6_DigSS_Cache &);		/* Not supported */
    ev_VX6_DigSS_Cache &operator = (const ev_VX6_DigSS_Cache &);	/* Not supported */
};


#include <dev/VirtArray.h>
#include <primitives.h>

#endif	/* !EV_STORED_STATE_H */
