#if !defined(PATTERN_LOAD_H)
#define PATTERN_LOAD_H
/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: pattern_load.h

    Created:  Mark Deome,  Date 1/18/91

    Purpose: Data structures to support pattern load RTTS routines.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
      06-17-97   vas   Revised for improved register R/W handling (SPR LTXtr11584)
      11-05-97   vas   Added tester channel array to ev_super/ev_sub (SPR LTXtr13916)
      03-09-98   vas   dtempnt cleanup (SPR LTXtr12096)
      07-16-98   vas   Added EVr_PT_ALL_REG_WRITE to write upper 256 pins (SPR LTXsj21968)
      08-27-98   vas   Revised EVr_PT_ALL_REG_WRITE for single TPAT on Fusion HF (SPR LTXsj22232)
      02-12-99   vas   Revised EVr_PT_ALL_REG_WRITE for 1024 pin Fusion HF (SPR LTXun02576)
      03-14-00   vas   Revised for MUX head split memory (SPR LTXun09930)
      05-01-00   vas   Revised for MUX VX500 (SPR LTXun10606)
      05-15-00   vas   Revised for MUX VX500 (SPR LTXun10606)
      05-22-00   vas   Revised declaration of ev_PT_get_VX500_cpm_vecs() and ev_PT_get_words() (SPR LTXun10606)
      12-01-00   jcp   Revised ev_PT_get_words() for VX500 (SPR LTXun14655)

   ***************************************************************************** */
#include <stdio.h>
#include <tr_typedefs.h>
#if defined(TPA)
#include <reg_arrays.h>
#endif /* TPA */
#include <stage_dependencies.h>
#include <Multisite.hxx>
#if defined(c_plusplus) || defined(__STDC__)
#include <dev/VirtArray.h>
#endif				/* #if defined c_plusplus */
#include <EV_Attr.hxx>
#include <ltxzip_obj.hxx>
#include <WSVectorDataGlobals.hxx>

#include <Multi_Int32.hxx>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#include <CCTSupport.hxx>

/* ***************************************************************************** */
/* Pattern load definitions */

#define EVr_PT_REALLOC_STEP 50			/* amount of elements added each realloc */
#define EVr_PT_INVALID_INDEX -1
#define EVr_PT_MULTI_SEGMENT_UPDATE -12		/* used for VX4 to send down information about whether current program is single segment or multi-segment */
#define EVr_PT_ALLOCATE_CONTIG_PATTERN_ID -11
#define EVr_PT_DPM_MEM_ADDR -10
#define EVr_PT_OVERLAY_PAT_LOAD -9
#define EVr_PT_CPM_MEM_ADDR -8
#define EVr_PT_APS_SHARE_WF -7
#define EVr_PT_APS_ALLOC_WF -6
#define EVr_PT_SHARE_WF -4
#define EVr_PT_ALLOC_WF -3
#define EVr_PT_SHARE_PAT -2
#define EVr_PT_NO_PMID -1			/* no pmid identifier */
#define EVr_PT_GET_PID -5			/* get pid value */
#define EVr_PT_FREE_BLOCK -2			/* free block identifier */
#define EVr_PT_END -3				/* end of pattern identifier */
#define EVr_DEAD_PAD 1				/* size of insignificant block */
#define EVr_PT_PMID_MASK 0x7FFF			/* positive bits of an int16 */
#define EVr_MAX_PATT_SECTOR 1024		/* maximum amount of vectors per vector pass */
#define EVr_LINK_ID (unsigned char)0xC1		/* link to another pin code */
#define EVr_CODE_MASK (unsigned char)0xC0	/* mask for function code within code word */
#define EVr_COUNT_MASK (unsigned char)0x3F	/* mask for count within code word */
#define EVr_CODE_ZEROS (unsigned char)0x00	/* code for zeros */
#define EVr_CODE_ONES (unsigned char)0x40	/* code for ones */
#define EVr_CODE_RAND (unsigned char)0x80	/* code for ones */
#define EVr_BITS_PER_WORD 16			/* amount of bits in each signal word */
#define EVr_BITS_PER_BYTE 8			/* amount of bits per byte */
#define EVr_INST_CODE 0xC000			/* mask for function code within uinst code word */
#define EVr_INST_COUNT 0x3FF			/* mask for count within uinst code word */
#define EVr_INST_REP 0x0000			/* uinst repeat */
#define EVr_INST_RAND 0x4000			/* uinst random */
#define EVr_INST_END 0xC000			/* uinst end */
						/* uinst codes */
#define EVr_UCODE_MASK 0x7FFF
#define EVr_JSR 0x2
#define EVr_JMP 0x4
#define EVr_INTL 0x8
#define EVr_MJSR 0x10
#define EVr_LDAU 0x80
#define EVr_LDAL 0x100


#define global_uncompressed_size max_decompressed_words * 2

/* DPM Only Scan constants used in pattern load */
const int EVp_DPMOS_INSTR = 0x7FFF;
const int EVp_DPMOS_SCAN_PIN = 0xFF;
const int EVp_DPMOS_CHAN  = 0x20;
const int EVp_DPMOS_CHAN_32CH  = 0x4;


/*
 * Defines for the bit fields for the action bus data from the compiler
 */
#define EVr_ACTION_BIT              0x80000000
#define EVr_ACTION_RESYNC_BIT       0x40000000
#define EVr_ACTION_MASK             0x0000FFFF

#define EVr_LDA_CODE	0x80000000
#define EVr_SDP_CODE	0x40000000
#define EVr_LLA_CODE	0x20000000
#define EVr_DCODE_MASK	0xE0000000
#define EVr_DCODE_DATA	0xFFFFFFF
#define EVr_SWCCPM	0x00
#define EVr_SWCDPM	0x40

#define EVr_RESTART_NUM_VECS		8		/* restart plus FastMarkerReload vectors */

#define EVr_DPM_PIPELINE		64
#define EVr_DPM_RESTART_PID		-10
#define EVr_DPM_PIPELINE_VECTORS	1

/* ***************************************************************************** */
/* Pattern load macros */

/*
 * The following scheme works only if the pids are exclusive on all configured TPA,
 * regardless of actual TPA usage by each pattern, see PSeq_loader.cxx
 */

#define EVr_SET_START_ADDR1(cxt, pid, offset, start_addr) if (pid != EVr_PT_NO_PMID) start_addr = PatternManagement::GetPidAddr(pid) + offset; else start_addr = offset;
#define EVr_SET_START_ADDR2(cxt, pid, offset, start_addr) if (EVr_VALID_PID (pid)) start_addr = PatternManagement::GetPidAddr(pid) + offset; else start_addr = offset;

/* In order for block to trully be free, id field S/B EVr_PT_FREE_BLOCK and pmid field S/B EVr_PT_NO_PMID */
#define EVr_FREE_ENTRY(entry) ((entry->id == EVr_PT_FREE_BLOCK) && (entry->pmid == EVr_PT_NO_PMID))

/* In order to compress pmid free blocks, we must have 2 adjoining free blocks with the same pmid */
#define EVr_ADJ_FREE_BLOCKS(table,indexr) (table&&((table->pid[indexr]->id == EVr_PT_FREE_BLOCK) && (table->pid[indexr + 1]->id == EVr_PT_FREE_BLOCK) && (table->pid[indexr]->pmid == table->pid[indexr + 1]->pmid)))

/* table size is the difference between this entry and the next entry */
#define EVr_TABLE_SIZE(table,indexr) (table->pid[(indexr) + 1]->addr - table->pid[(indexr)]->addr)

/* check the valid range of a pid to insure crash doesn't occur */
#define EVr_VALID_PID(xpid) ((xpid >= 0) && (GlobalAllocator::ValidPid (xpid)))
#define EVr_ASSIGNED_PID(xpid) (GlobalAllocator::ValidPid (xpid))

#if defined(PHASE_TPA)
extern void EVr_PT_CALC_ADDR_HSIO(unsigned32 &xaddr, reg_names reg_name, int32 instance);
extern void  EVr_PT_WRITE   (reg_names xreg, int xoff, int32 xaddr, int32 xdata);
extern int32 EVr_PT_READ    (reg_names xreg, int xoff, int32 xaddr);
#define EVr_PT_CALC_ADDR(xaddr,xreg,xoff) (xaddr = reg_info[xreg].reg_base_addr + ((xoff & reg_info[xreg].addr_mask) << reg_info[xreg].addr_shift))
#endif

#if defined(PHASE_TPA)
extern void EVr_PT_ALL_REG_WRITE (reg_names xreg, int xoff, int32 xaddr, int32 xdata);
#endif  /* PHASE_TPA */

#if defined(TPA)
#define EVr_PT_WRITE_REG(xreg,xoff,xdata) evReg.Write(xreg,xoff,xdata)
#define EVr_PT_READ_REG(xreg,xoff) evReg.Read(xreg,xoff)
#endif

/* ***************************************************************************** */

/*
  This enum is changed to bit-field as it could have more than one bits set
  at a given time.
  e.g., MSD context with or without the Multisite context.
*/
enum evd_ChangeContext {
    EVD_NONE               = 0x0000,
    EVD_CONTEXT_VLSI       = 0x0001,
    EVD_CONTEXT_MSD        = 0x0002,
    EVD_HARDWARE_MULTISITE = 0x0010
};

/* ***************************************************************************** */
/* Pattern load enumerations */

/* Moved ev_PT_patt_types to stage_dependencies.h (DVO 9/23/93) */

/* This bit-field enum is used to identify the phase under which the pattern would be loaded. */
/* Moved from pattern_load.h */
enum ev_PT_patt_load_phases {
    EVr_LOAD_NONE	= 0x00,
    EVr_LOAD_PATTERNS	= 0x01,
    EVr_LOAD_AUTOGEN	= 0x02,
    EVr_LOAD_SEQTABLE	= 0x04,		/* Used for DPM SequenceTable pattern allocation, not actually used */
    EVr_LOAD_ALL_PHASES = 0x07,
    EVr_LOAD_ENSURE_THREAD_IN_MEMORY = 0x08,       /* used to ensure pattern is in memory before loading */
    EVr_LOAD_KA_TRANSITION = (EVr_LOAD_PATTERNS | EVr_LOAD_ENSURE_THREAD_IN_MEMORY)       /* used for loading keep alive transition vectors */
};


/* This enum should match the signal portions of the SECTION_TYPE enum in env_client.h */
enum  ev_PT_patt_type_ids {
  EVr_PT_FILE_HDR_SECTION,
  EVr_PT_NAME_POOL_SECTION,
  EVr_PT_SIGNAL_NAME_SECTION,
  EVr_PT_FILE_NAME_SECTION,
  EVr_PT_VECTOR_LABEL_SECTION,
  EVr_PT_REFERENCE_SECTION,
  EVr_PT_BLOCK_DATA_SECTION,
  EVr_PT_SIGNAL_DATA_SECTION,
  EVr_PT_APG_MICRO_INSTR_SECTION,
  EVr_PT_CPM_MICRO_INSTR_SECTION,
  EVr_PT_CPM_MICRO_DATA_SECTION,
  EVr_PT_DPM_MICRO_INSTR_SECTION,
  EVr_PT_WAVEFORM_PTR_SECTION,
  EVr_PT_WAVEFORM_VECTOR_HEADER,
  EVr_PT_WAVEFORM_VECTOR_SECTION,
  EVr_PT_WAVEFORM_REF_HEADER,
  EVr_PT_WAVEFORM_REF_SECTION,
  EVr_PT_WAVEFORM_STATIC_SECTION,
  EVr_PT_WAVEFORM_EXTERNAL_SECTION,
  EVr_PT_STATIC_SECTION,
  EVr_PT_COMMENTS_SECTION,
  EVr_PT_VECTOR_COMMENT_SECTION
};

enum EVw_WID_LDR_MODES {
    EVw_WLM_EXECUTE             = 0x0,
    EVw_WLM_RELOAD              = 0x1,			/* Just reload the data */
    EVw_WLM_GEN_REC             = 0x2,			/* Load data and create overlay if necessary */
    EVw_WLM_DELETE              = 0x3,			/* Delete data (SSIds) */
    EVw_WLM_NEED_OVERLAY        = 0x10,			/* Need overlay within this program */
    EVw_WLM_PER_SITE_DATA       = 0x20,			/* Are we loading information per site? */

    EVw_WLM_MODE_MASK           = (EVw_WLM_RELOAD | EVw_WLM_GEN_REC | EVw_WLM_DELETE),
    EVw_WLM_DIRTY               = EVw_WLM_GEN_REC
};

// defines the pec modes - FX1 and previous cards were 4CH while FX2 cards could be 8CH
// enum EV_PIN_PEC_MODE_DATA  moved to dev/UTLCommonPatTypes.h

// structure for communicating pec modes and site info through the pattern
// load etics
// struct ev_pin_pec_mode_data moved to dev/UTLCommonPatTypes.h

/* ***************************************************************************** */
/* PWT structure support */

			/* Though this is defined elsewhere, we need our own version
			   of it that is not tied to the register data bits. This enum
			   will need to extend over time but existing idents will probably
			   have to be maintained. If you update this enum, you need to update
			   the 'C' structs in /vobs/src/etic/EVe_PWTSupport.cxx. */
enum EV_PWTMarkerEvent {
    EV_MKNoAction,		/* No action event */
    EV_MKDriveLow,
    EV_MKDriveHigh,
    EV_MKDriveOff,
    EV_MKDriveOn,
    EV_MKDriveOnLow,		/* On and low */
    EV_MKDriveOnHigh,		/* On and high */
    EV_MKCompEdgeFloat1,	/* CT1, followed by a CT2 */
    EV_MKCompEdgeLow1,
    EV_MKCompEdgeHigh1,
    EV_MKCompEdgeFloat2,	/* CT2, terminates fail cycle */
    EV_MKCompEdgeLow2,
    EV_MKCompEdgeHigh2,
    EV_MKCompEdgeFloat3,	/* CT1, terminates fail cycle */
    EV_MKCompEdgeLow3,
    EV_MKCompEdgeHigh3,
    EV_MKCompOpen,		/* VX250 digital only */
    EV_MKCompOpenFloat,		/* Open window for VX500 and beyond */
    EV_MKCompOpenLow,		/* Open window for VX500 and beyond */
    EV_MKCompOpenHigh,		/* Open window for VX500 and beyond */
    EV_MKCompOpenValid,		/* Open window for VX500 and beyond */
    EV_MKCompClose, 		/* Close window for VX500 and beyond */
    EV_MKCompCloseFloat,	/* VX250 digital only */
    EV_MKCompCloseLow,		/* VX250 digital only */
    EV_MKCompCloseHigh,		/* VX250 digital only */
    EV_MKCompCloseValid,	/* VX250 digital only */
    EV_MKCompEdgeHighInvert,	/* VX6/FX1 and beyond */
    EV_MKCompEdgeLowInvert,	/* VX6/FX1 and beyond */
    EV_MKNumMarkerEvents
};

/* ***************************************************************************** */
/* Edge identifier structure */
 
enum EVe_PWT_EdgeType {
    EVe_NoEdge,
    EVe_DriveEdge,
    EVe_CompareEdge,
    EVe_ExpectEdge
};
 
#define EVe_EdgeTypeMask        0x3
#define EVe_EdgeTypeShift	6
#define EVe_EdgeNumberMask      0x3F
 
struct EVe_EdgeId {
    unsigned8 EID;
 
    void Init ();
    void Set (EVe_PWT_EdgeType type, int edge_num);
    EVe_PWT_EdgeType GetEdgeType () const;
    int GetEdgeNumber () const;
};
inline void EVe_EdgeId::Init ()
{
    EID = 0;
}
inline void EVe_EdgeId::Set (EVe_PWT_EdgeType type, int edge_num)	
{ 
    EID = ((type & EVe_EdgeTypeMask) << EVe_EdgeTypeShift) | (edge_num & EVe_EdgeNumberMask); 
}
inline EVe_PWT_EdgeType EVe_EdgeId::GetEdgeType () const	
{ 
    return EVe_PWT_EdgeType ((EID >> EVe_EdgeTypeShift) & EVe_EdgeTypeMask);
}
inline int EVe_EdgeId::GetEdgeNumber () const
{ 
    return (EID & EVe_EdgeNumberMask);
}


// --------------------------------------------------------------------------
// Pattern label support
// --------------------------------------------------------------------------

enum evL_LabelType {
    EVL_NotDefined,
    EVL_LabelMode,
    EVL_CountMode
};

/* the ev_pattern_label_t struct should take 8 bytes (same as double) */
struct ev_pattern_label_t {
    public:
	
	void Copy (const ev_pattern_label_t *lab) {
	    if (lab != NULL) {
		Wrd[0] = lab->Wrd[0];
		Wrd[1] = lab->Wrd[1];
		Wrd[2] = lab->Wrd[2];
	    }
	}

	void Zap ()				{ Wrd[0] = Wrd[1] = Wrd[2] = 0; };
    void SetType (evL_LabelType type)	{ Lbl.Type = type & EV_MAKE_MASK(2); };
	void SetPid  (int pid)			{ Lbl.Pid = pid & EV_MAKE_MASK(16); };
	void SetOffset (int offset) { 
		if (Lbl.Type == EVL_LabelMode) Lbl.Offset = offset;
		else if (Lbl.Type == EVL_CountMode) Cnt.Offset = offset & EV_MAKE_MASK(15);
	};
	void SetCount (int count) {
		if (Lbl.Type == EVL_LabelMode) Lbl.Count = count & EV_MAKE_MASK(15);
		else if (Lbl.Type == EVL_CountMode) Cnt.Count = count;
	};
	void SetShiftBits (int shift_bit) {
		if (Lbl.Type == EVL_LabelMode) Lbl.ShiftBit = shift_bit & EV_MAKE_MASK(1);
		else if (Lbl.Type == EVL_CountMode) Cnt.ShiftBit = shift_bit & EV_MAKE_MASK(1);
	};

	evL_LabelType GetType ()		{ return (evL_LabelType) Lbl.Type; };
	int GetPid ()				{ return Lbl.Pid; };
	int GetOffset ()	
		{ return (Lbl.Type == EVL_LabelMode) ? Lbl.Offset : (Lbl.Type == EVL_CountMode) ? Cnt.Offset : 0; };
	int GetOffset (int start_label)	
		{ 
		    int offset = GetOffset() << Lbl.ShiftBit;
		    return (start_label || Lbl.ShiftBit == 0) ? offset : offset+1;
		}

	int GetCount ()	
		{ return (Lbl.Type == EVL_LabelMode) ? Lbl.Count : (Lbl.Type == EVL_CountMode) ? Cnt.Count : 0; };

        int GetShiftBit()
		{ return (Lbl.Type == EVL_LabelMode) ? Lbl.ShiftBit : (Lbl.Type == EVL_CountMode) ? Cnt.ShiftBit : 0; };
	void DebugDump (FILE *file)
		{
		    fprintf (file, "%s pid:%d cnt:%d offs:%d\n", 
			EV_NS(((Lbl.Type != EVL_NotDefined) ? ((Lbl.Type == EVL_LabelMode) ? "LABEL" : "COUNT") : "NA   ")),
			Lbl.Pid, GetCount(), GetOffset());
		}

	    struct _Cnt_{
		    unsigned int	Pid 	: 16;			/* Pattern Id reference */
		    unsigned int	Offset	: 15;			/* Offset in vectors */
		    unsigned int    	ShiftBit: 1;                    /* DVM shift bit, if TRUE Offset has been shifted */
									/* Keep on 32 bit boundries */
		    unsigned int	Spare	: 30;	         	/* Unused bits (old count bits) */ 	
		    unsigned int	Type	: 2;
    
		    unsigned int    	Count   : 32;                   /* Number of counts */
	    } ;
	    struct _Lbl_{
		    unsigned int 	Pid 	: 16;			/* Pattern Id reference */
		    unsigned int	Count	: 15;			/* Number of counts */
		    unsigned int    	ShiftBit: 1;                    /* DVM shift bit, if TRUE Offset has been shifted */
									/* Keep on 32 bit boundries */
		    unsigned int	Spare   : 30;           	/* Unused bits (old offset bits) */ 	
		    unsigned int	Type	: 2;
    
		    unsigned int    	Offset  : 32;            	/* Offset in vectors */
	    } ;

    private:
    	union {
	    _Cnt_ Cnt;
	    _Lbl_ Lbl;
	    unsigned int Wrd[3];
    	};
};


/* number of vectors per block - must be mod 4 */

static const int32 OVERLAY_BLOCK_SIZE  = 64;
/* number of vectors of CPM memory reserved for other uses (i.e. test methods) */
#define RESERVED_CPM_SIZE 64

/* address where sequence entries for finite automatic CPM pattern is created */
#define EVr_SQCPM_RESERVED_ADDR 8

/* Compute the cpm overlay block number */
#define EVr_BLOCK_NUM(addr) ((addr) / OVERLAY_BLOCK_SIZE)


#if defined(TPA)
/* ***************************************************************************** */
/* Pattern load structures */

#include <GlobalAllocator.hxx>

struct ev_pattern_pntr_t {
  char *vecs;					/* pointer to vectors */
  int32 size;					/* size of vectors */
  int32* tchan;					/* pointer to tester channel list */
};

struct ev_pattern_load_t {
  int32 pin_count;				/* amount of pins used */
  reg_names reg;				/* reg id */
  int32 *addr;					/* base address */
  boolean inited;				/* has this structure been loaded */
  boolean HasAnalogPins;
  struct ev_pattern_pntr_t *pga[PINS_PER_TPA];	/* array of signal pointers per pin */
  struct ev_pattern_pntr_t sigs[PINS_PER_TPA];	/* array of positions */
  int32 tester_channels[MAX_TESTER_PINS_ARRAYSIZE*4];	/* array of tester channel lists per pin.  4x for scan */
  int8 site_list[ev_MaxSite];                   /* list of sites being loaded -- needed for mixed card modes */
};

/*	The following struct should match the BLOCK_DATA_RECORD structure defined in 
	env_client.h except that CodeLength is an array instead of a pointer. */
struct ev_pattern_signal_t {
  int32 StartAddr;
  int16 NumVecsInBlk;
  int32 NextBlk;
  char CodeLength[1];
};

struct ev_pattern_rpc_t {			/* used by the TC to TPA RPCs */
  boolean super_pins;				/* using super pattern pins or sub pattern pins */
  int32 pid;					/* pid to load */
  int32 offset;					/* offset into pattern to start load */
  int32 base_depth;				/* amount of vectors per base insertion */
  int32 size;					/* byte size of following packet */
  struct ev_pattern_signal_t rec;		/* actual block record */
};
#endif /* TPA */

#define evP_TSSA_SHORT		0
#define evP_WCMA_SHORT		1

union ev_union_itc_t {
  char chars[4];
  unsigned8 uint8[4];
  short shorts[2];
  signed int word;
};

/* ***************************************************************************** */

#define evP_VECTOR_DATA_PACKET          0
#define evP_UINST_DATA_PACKET           1

#define evP_FORCE_SOFT_DECOMP		1
#define evP_SOFT_DECOMP_NAME		"evPatIO"

const int32 evP_ScanBlock = 1;
const int32 evP_InScanChain = 2;
const int32 evP_InHfmKap = 4;

struct ev_pattern_levels_rpc {
    int32 data_type;                            /* 0 = vectors, 1 = uinst */
    int32 pid;                                  /* pattern id */
    int32 offset;                               /* vector offset in pattern to start load */
    int32 num_vecs;                             /* number of vectors being loaded */
    int32 size;                                 /* byte size of vector info */
    int32 num_pins;                             /* number of pin records */
    int32 VSegmentId;				/* which virtual segment it needs to load (VX4) */
    int32 flags;
    int32 p_type;                               /* pattern type use for diagnostic */
    int32 exec_mode;				/* execution mode of pattern */
    int32 tr_resource;				/* channel id for tr trigger (FX1 and later) */
    int32 x_Pgid;				/* APGs 'X' field Pgid */
    int32 y_Pgid;				/* APGs 'Y' field Pgid */
    int32 z_Pgid;				/* APGs 'Z' field Pgid */
    int32 d_Pgid;				/* APGs 'D' field Pgid */
    int32 e_Pgid;				/* APGs 'E' field Pgid */
    int32 f_Pgid;				/* APGs 'F' field Pgid */
    int32 g_Pgid;				/* APGs 'G' field Pgid */
};

#if defined(TPA)
/* ***************************************************************************** */
/* external declarations */


#if defined(c_plusplus) || defined(__STDC__)
extern int32 CpmOverlayMemoryMap[EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE][MAX_CPM_BOARDS];
#endif				/* #if defined c_plusplus */

extern int32 pmid_counter;					/* contiguous pattern id counter */


/* pmid used for overlays - all overlays will have the same pmid */
extern int32 overlay_pmid;
extern int32 inside_tp_rec_t_destructor;	/* flag to indicate that we are inside destructor of tp_rec_t class before calling ev_PT_dealloc() */


class HFMLookupManagement;			   /* forward declaration */
extern HFMLookupManagement hfm_lookup_management;  /* global to manage HFM lookup tables */
class GpidUsageInfo;				   /* forward declaration */

class evP_DpmosPidArray;			   /* forward declaration */
extern evP_DpmosPidArray Global_DpmosArray;	   /* global to manage DPM only scan stuff */

	/* pattern load definitions */
extern struct ev_pattern_load_t ev_super;				/* super pattern load description */
extern struct ev_pattern_load_t ev_sub;				/* sub pattern load description */

extern int32 NumContinuousPatterns;
#endif /* TPA */

/* ***************************************************************************** */
/* utility function prototypes */

void ev_reset_cached_pseq_ss_ids ();
int32 ev_PT_alloc_internal (int32 vsegid, int32 patt_type, int32 patt_size, boolean from_top, int modulo, ev_PT_patt_load_phases loadPhase, int32 exec_mode);

void ev_PT_flat_vecs (boolean super, int32 pid, int32 mem_type, int32 offset, int32 vec_count, char *vectors, int32 v_size, int32 exec_mode, boolean hdcard = FALSE);
void ev_PT_flat_words (int32 pid, int32 mem_type, int32 offset, int32 vec_count, void *vectors, int32 v_size, int32 exec_mode, int32 super, boolean write_local_regs = FALSE);
boolean ev_pt_valid_ucode (int32 u_code);
boolean ev_pt_reverse_lookup (ev_PT_patt_types p_type, int32 addr, int32 *pid, int32 *offset, int32 vsegment_id = EVr_PT_INVALID_VSEGID);
boolean ev_pt_reverse_lookup_execmode (int32 vsegment_id, ev_PT_patt_types p_type, int32 addr, int32 *pid, int32 *offset, int32 *exec_mode);
void ev_PT_config_update ();
void ev_PT_get_vecs (boolean super, int32 pid, int32 mem_type, int32 offset, int32 vec_count, char *vecs, int32 b_size);
void ev_PT_get_words (int32 pid, int32 mem_type, int32 offset, int32 vec_count, void *vecs, int32 b_size, int32 exec_mode, int32 tsint_num);

/* CPM overlay support for MSD applications */
int32 ev_MSD_AllocCPMOverlayId();
void ev_MSD_DeallocCPMOverlayId(int32 CPMOverlayId);
boolean ev_MSD_CreateCPMOverlay(int32 CPMOverlayId, int32 FirstAddr, int32 LastAddr, EVP_ExecutionMode exec_mode);

#if defined(TPA)

#if defined(c_plusplus) || defined(__STDC__)

struct ev_PT_map_load_data_t {
    ev_union_itc_t Addr;
    int32 Pos1;
    int32 Pos2;
};

struct ev_PT_addr_data {
    ev_union_itc_t Addr;
    int32 Data;
};

/* ***************************************************************************** */

class ev_PT_map_loader {
    public:
        ev_PT_map_loader ();
        ~ev_PT_map_loader ();
	void DebugDump ();

    private:
        int NumPairs;
        int NumAlloc;
        ev_PT_map_load_data_t *Rec;
};

class ev_PT_analog_mode {
    public:
        ev_PT_analog_mode ();
        ~ev_PT_analog_mode ();
 
        void Load (int SNumPins, int *Spins, int RNumPins, int *Rpins);
        void DebugDump ();
    private:
        int SNumPairs;
        int SNumAlloc;
        ev_PT_addr_data *SRec;          /* Send record */
        int RNumPairs;
        int RNumAlloc;
        ev_PT_addr_data *RRec;          /* Receive record */
};

class ev_PT_map_holder {
    public:
        ev_PT_map_holder ();
        ~ev_PT_map_holder ();

        void SetWFCNum (int num);
        void SetNumSites (int num_sites);
        void LoadAnalog (int site, int SNumPins, int *Spins, int RNumPins, int *Rpins);
        int GetNumSites () const;
        int GetNumWFCs () const;
        ev_PT_map_loader *GetMap (int site) const;
	ev_PT_analog_mode *GetAnalog (int site) const;
    private:
        int WFCNum;
        int NumSites;
        int NumWFCs;
  	int NumAlloc;
        ev_PT_map_loader **Recs;
        int AnalogExecCount;
        ev_PT_analog_mode **ARecs;

	void Reset ();
	void PreSize (int num);
};

/*
** Static class to envelop all of pattern loader related methods from
** Directory : $ms/rtts/pattern/management
*/
class PatternManagement {
public:
    /* static methods */
    static int32 GetPidAddr (int32 pid);
    static int32 GetPidSize (int32 pid);
    static ev_PT_patt_types GetPidType (int32 pid);
    static int32 GetPidPmid (int32 pid);
    static int32 StartOfPatternLoad (int32 threadReloadId, ev_PT_patt_load_phases loadPhase);
    static int32 EndOfPatternLoad (int32 threadReloadId, ev_PT_patt_load_phases loadPhase);
    static int32 EnsureThreadInMemory (int32 threadReloadId, int32 stopAddr = -1);
    static int32 EnsurePatternInMemory (int32 pid);
    static int32 AllocateCpmMemory (int32 size);
    static int32 RestoreOrigCpmInstr ();
    static int32 CaptureOrigCpmInstr (int32 stopAddr);
    static int32 CacheDSPSendSelect (int32 vsegid, int32 pgid, int32 cpmPid, int32 cpmOffset, int32 dpmPid);
    static int32 LoadDSPSendSelect ();
    static int32 ForceCpmReload (int32 startAddr = 0, int32 endAddr = EV_MAX_CPM_SIZE - 1);
    static int32 CacheReservedCpm ();
    static int32 EnsureReservedCpmInMemory ();
    static int32 GetCurrentLoadedThreadReloadId () { return CurrentLoadedThreadReloadId; }
    static void  SetCurrentLoadedThreadReloadId (int32 currentID) { CurrentLoadedThreadReloadId = currentID; }
    static int32 GetCurrentExecuteThreadReloadId () { return CurrentExecuteThreadReloadId; }
    static void  SetCurrentExecuteThreadReloadId (int32 currentID) { CurrentExecuteThreadReloadId = currentID; }
    static int32 GetLastEnsurePid () { return LastEnsurePid; }
    static void  SetLastEnsurePid (int32 pid) { LastEnsurePid = pid; }
    static int32 GetLastEnsureThreadId () { return LastEnsureThreadId; }
    static void  SetLastEnsureThreadId (int32 threadid) { LastEnsureThreadId = threadid; }
    static boolean ContextChangeCleanup ();
    static void  ReportDefaultDlogMode (int32 thread_id, int32 setting, int32 vsegid = 0);
    static boolean SetUpDproLogModes (int32 pmdg_default = 0);
    static int32 GetExecMode (int32 pid);
    static boolean IsThreadDVM (int32 threadReloadId);
    static void UpdateDspPatSelect(int32 cpmPid, int32 pgid, std::vector<int32> dspSelectLocs);

    // public static members
    static ev_SegmentConfig init_dcl_SegmentConfig;
    static int32 NumAdditionalBoardsToCheck;
    static int32 AdditionalBoardsToCheck[MAX_CPM_BOARDS];
    static void UpdateCpmOverlayMemoryMap (int map_index, GpidUsageInfo &GUInfo, ev_SegmentConfig *updated_segment_config_ptr);
private:

    /* static variables */
    static int32 CurrentLoadedThreadReloadId;
    static int32 CurrentExecuteThreadReloadId;
    static int32 LastEnsurePid;
    static int32 LastEnsureThreadId;
    static VIntArray DproLogModes;  /* Holds DPRO4 Log modes for setting PMDG register */
    static VIntArray DSPSendSelectLocs;  /* Holds 3GL DPSSend CPM Select Locations for LLA. */
    static ltxzip ltx_zip;
};


#define DEFAULT_OVERLAY_ID -1

class OverlayDataBlock;



class UIReferences {
private:
    VIntArray PatternOffsets;
    VIntArray TargetPids;
    VIntArray TargetOffsets;
    int NumUIRefs;
    VIntArray UniqueTargetPidsArray;
    VIntArray UniqueTargetPidsAddressArray;
    int NumUniqueTargetPids;

    UIReferences (UIReferences &other);			/* Not implemented */
    UIReferences &operator= (UIReferences &other);	/* Not implemented */
public:
    UIReferences ();
    ~UIReferences ();
    void Zap ();
    int AddReferences (int32 f_offset, int32 t_pid, int32 t_offset);
    void UpdateUIRefs (int32 vsegid, int32 pid) const;
    void RemoveUIRefs (int32 other_pid);
    bool HasAnyPidAddressChanged () const;
    void SetCachedPidAddress (int32 pid, int32 address);
    void DebugDump (int32 indent) const;
};


class GpidObject {
    private:
	int StartAddr;
	int BlockSize;
	int ContigBlockSize;
	ev_PT_patt_load_phases LoadPhase;
	int32 tcid;
	int32 pid;
	int32 gpid;
	int32 ExecMode;
	VIntArray OverlayIds;
	int32 VSegmentId;
	UIReferences UIRefs;

	GpidObject (GpidObject &other);			/* Not implemented */
	GpidObject &operator= (GpidObject &other);	/* Not implemented */
    public:
	GpidObject (int32 vsegid, int32 new_tcid, int32 new_pid, int new_gpid, int start_addr, int size, ev_PT_patt_load_phases loadPhase, int32 exec_mode);
	~GpidObject ();

	int GetStartAddr () const;
	void SetStartAddr (int addr);
	int GetSize () const;
	void SetSize (int size);
	int GetContigSize () const;
	int32 GetTcid () const;
	int32 GetPid () const;
	int32 GetExecMode () const;
	boolean IsValidAddress (int32 addr) const;
	boolean IsValidLoadPhase (ev_PT_patt_load_phases loadPhase) const;
	int GetNumOverlayIds () const;
	int AddOverlayId (int32 start_addr, boolean lCacheNow, int block_vecs = OVERLAY_BLOCK_SIZE);
	int GetOverlayId (int index) const;
        void RemoveOverlayId (int32 oid);
	
	// returns 0 if all overlays were OK, if overlays could not be created, returns
	// the number of vectors that could not be overlayed.
	int CheckAndCreateOverlayIds ();
	void EnsureInMemory () const;
	void RemoveFromMemory ();
	void DebugDump (int32 indent, int level = 0) const;
	void UpdateStartAddr (int32 addr);
	void ZapUIReferences ();
	int AddUIReference (int32 f_offset, int32 t_pid, int32 t_offset);
        void RemoveUIRefs (int32 other_pid);
	int32 GetVSegmentId () const;

	/* Static global array to store all the GpidObject pointers */
	static VIntPtrArray &GpidPtrArray();	/* Indexed by Gpid (global pattern id) */
	static int AllocateNewGpid (int32 vsegid, int32 Tcid, int Pid, int Addr, int Size, ev_PT_patt_load_phases loadPhase, int32 ExecMode);
	static void CacheOidForPostProcess (int32 start_addr, int32 size, int32 pid = -1, int32 vsegid = EVr_PT_INVALID_VSEGID);
};

#define RELOAD_BLOCK_SIZE 32

enum  ev_PT_overlay_data {
  EVr_CpmInstructionMemoryInstruction,
  EVr_CpmInstructionMemoryData,
  EVr_DpmControlMemory,
  EVr_CpmLtsaMemoryData,
  EVr_CpmAPGInstruction,
  EVr_CpmVectorData,
  EVr_CpmAPGXAddress,
  EVr_ScopeSyncMemory,
  EVr_ActionBusLSBMemory,
  EVr_ActionBusMidSBMemory,
  EVr_ActionBusMSBMemory,
  EVr_OverlayDataLast
};

class tp_rec_t;

class OverlayDataBlock {
    private:
	int LoadAddress;
	int CpmMemMapIndex;
	int ParentGpid;
	int BlockVecs;
	int BlockStorage;
	int OverlayPid;
	int OverlayPidAddress;
    public:
	OverlayDataBlock (int gpid, int start_addr, int block_vecs, int32 vsegid = EVr_PT_INVALID_VSEGID, EVP_ExecutionMode GpidExecMode = EVP_ExecuteNormal);
	~OverlayDataBlock ();
	void UpdateAllCache (boolean lSetAutoIncr = TRUE);		/* Read various memory and store data in local memory */
	void RestoreAllMemory (boolean lSetAutoIncr = TRUE);		/* Write various memory from local stored data */
	int GetBlockVecs () const { return BlockVecs; }

	int GetOverlayBlockStorage () const { return BlockStorage; }
	void UpdateLoadAddress (int32 diff);
        int GetLoadAddress() const { return LoadAddress; }
	int GetOverlayPid() const { return OverlayPid; }
	int GetOverlayPidAddress() const { return OverlayPidAddress; }

	void DebugDump (int32 indent) const;	/* Display cached data */
	/* Returns the Cpm Memory Map index based on the */
	/* load address of the current overlay block */
	int GetOverlayMemMapIndex () const;
	int GetNumTchCached () const;
	int GetParentGpid () const;
	GpidObject *GetParentGpidPtr () const;

	/* Static global array to store all the OverlayDataBlock pointers */
	static VIntPtrArray &OverlayPtrArray();	/* Indexed by Oid (overlay id) */
	static VIntArray PostProcessOverlayIds;	/* Store OverlayIds which needs to be processed after load */
	static void PostProcessReloading ();
	static int ComputeOverlayBlockStorage (int block_vecs, EVP_ExecutionMode GpidExecMode);
	static int32 VectorStorageLookup[4][EV_MAX_CPM_SIZE / 4];	/* DPM Storage lookup [1st index = Mode (0 - SVM MD4CH, 1 - DVM MD4CH, 2 - SVM MD8CH, 3 - DVM MD8CH)][2st index = NumVecs / 4] */
};

class GpidUsageInfo {
public:
    GpidUsageInfo (int32 coded) : UsageGpid (coded) { }
    GpidUsageInfo (int gpid, int usage) { GPID.Reload = 0; GPID.Gpid = gpid; GPID.Usage = usage; }
    int GetUsage () const { return GPID.Usage; }
    int GetGpid () const { return GPID.Gpid; }
    int GetOid () const { return OID.Oid; }
    int GetReload () const { return GPID.Reload;}
    void IncUsage () { GPID.Usage++; }
    void DecUsage () { if (GPID.Usage > 0) GPID.Usage--; }
    void SetUsage (int usage) { GPID.Usage = usage; }
    void SetGpid (int gpid) { GPID.Gpid = gpid; }
    void SetOid (int oid) { OID.Oid = oid; }
    void SetReload (int reload) { GPID.Reload = reload; }
    boolean IsUsed () const { return (GPID.Usage > 0); }
    boolean IsFree () const { return !(IsUsed ()); }
    operator int() { return (UsageGpid); }

	struct _GPID_{
	    BITFIELD3(
		unsigned int Reload:  1,
		unsigned int Usage : 11,
		unsigned int Gpid  : 20
	    )
	} ;
	struct _OID_{
	    BITFIELD3(
		unsigned int Reload:  1,
		unsigned int Usage : 11,
		unsigned int Oid   : 20
	    )
	} ;
private:
    union {
	unsigned32 UsageGpid;
	_GPID_ GPID;
	_OID_ OID;
    };
};


#endif /* c_plusplus || __STDC__ */

#endif /* TPA */

void	ev_PT_add_pmid (int32 pmid);
void	ev_PT_remove_pmid (int32 pmid);

#if defined(TPA)

class evW_ReloadId {
private:
    int RId;				/* My ID */
    char *Name;				/* Pattern Sequence name */
    int Users;				/* number of users */
protected:
    void *Data;				/* Pointer to Tester Specific information */
    int DataSize;			/* Size of that data in bytes */

private:
    evW_ReloadId (const evW_ReloadId &);
    void operator = (const evW_ReloadId &);

    static evW_ReloadId **Arr;
    static int ArrSize;
    static int NumIds;
public:
	evW_ReloadId (int id = -1, const char *name = NULL);
	~evW_ReloadId ();

	int GetId () const;
	const char *GetName () const;
	int NumUsers () const;

	void IncUsers ();
	boolean DecUsers ();
	int GetUsers () const;

	static int AllocateId (const char *name);
	static int AllocateId (int);			/* used to allocate Id same as another TPA */
	static int FindId (const char *name, boolean BumpUsage = TRUE);
	static evW_ReloadId *GetIdRec (int id);
	static evW_ReloadId *CreateIdRec (int id, const char *name);
	static void ClearUsage (int tcid);		/* clear out usage on this test program */

	static int SSCreate ();
	static void SSExecute (int ssid);
	static void SSClose ();
	static void SSAttach (int ssid);
	static void SSDetach (int ssid);
	static void SSDelete (int ssid);

	virtual void Execute ();			/* load out all deltas */
	virtual void Reset ();				/* release all resources (incremental) */
	virtual void ReadyForDelete ();			/* get it ready to delete */
	virtual boolean TcidUsed (int tcid) const;	/* determine if this record belongs to my tcid */
	virtual void Attach ();				/* attach to existing reload id */
	virtual void Detach ();				/* detach from existing reload id */
};

void ev_PT_mark_mem_dirty (int vec, int mem_num);
void ev_PT_UserMask_reset ();
void ev_PT_UserMask_dump ();
void ev_PT_UserMask_add (reg_names reg, int t_pin, int32 data);
void ev_PT_PinModeMask_reset ();
void ev_PT_PinModeMask_add (reg_names reg, int t_pin, int32 data, boolean cache_active_sites = FALSE);
boolean ev_PT_UserMask_Dirty ();
void ev_PT_DproPinMask_add(int pgid);
void ev_PT_DproPinMask_reset();
void ev_PT_DproPinMask_reset_all();
boolean ev_PT_DproPinMask_changed();
void ev_PT_DproPinMask_update();
boolean ev_PT_Dpro_3glp_mode();
void ev_PT_Dpro_3glp_mode(boolean);
void ev_PT_load_analog (int32 start_addr, int32 num_vecs, reg_names dest_reg, reg_names pntr_reg, boolean UseSuper = TRUE, boolean FlatVecs = FALSE);
void ev_PT_load_uinst (int32 start_addr, struct ev_pattern_levels_rpc *ptr, unsigned char *Data);

//VX4 DPRo specific stuff load
boolean ev_PT_Dpro_vx4_changed();
void ev_PT_Dpro_vx4_update();
void ev_PT_Dpro_vx4_add(int pgid, int submode, int* captures, char *masks, int c_size, int* ends, int e_size);




#endif /* TPA */

	/* routine for collecting fail log at one vector */
struct EVe_TPResultInfo;       /* defined in pattern_exec.hxx */

void evR_collect_func_data (int32 count, int32 *channels, int32 num_channels, ev_SiteNumber site, int32 *fails, int32 *fails_b,
	boolean *pec_failed, unsigned32 *last_fail_count, unsigned32 *last_resp_log_ptr, int fail_cpm_addr, int fail_dpm_addr,
	ev_multi_int32 &remaining_datalog_cnt, ev_multi_int32 &fail_ab);
void evR_collect_func_data_fom (int32 pgid, int32 count, EVe_TPResultInfo &info, int32 *pins, int32 *fails, int32 *fails_b,
	ev_multi_int32 &fail_ab);
void evR_collect_func_data (int32 pgid,	int32 count, EVe_TPResultInfo &info, int32 *pin, int32 * ct1, int32 * ct2, ev_multi_int32 &fail_ab);

	/* enum for APG commands */

enum ev_PT_APG_command {
    EVr_APG_NOP,
    EVr_APG_BGD,
    EVr_APG_INV,
    EVr_APG_PUT,
    EVr_APG_LOAD,
    EVr_APG_INC,
    EVr_APG_DEC,
    EVr_APG_SWAP,
    EVr_APG_LD,
    EVr_APG_LDV,
    EVr_APG_ADV,
    EVr_APG_LSH1,	// data instructions are 16 bigger.
    EVr_APG_LSH0,
    EVr_APG_FLOG,
    EVr_APG_LROT,
    EVr_APG_NOSEL
};

/* const value used as default for btsl register */
const int EV_DFLT_APG_BTSL = 0x2F2F2F2F;


#if defined (ENVISION_TC)
#elif defined (TPA)
const int EV_MAX_HFM_ALIAS = 8;  /* 8 aliases max for the id. */
const int EvQMMPatVerifyMateFlag = 0x10000000;  /* Flag to say this is a mating pin for pattern verify */
const int EVP_MAX_LOOKUP_TABLE_SIZE = 4096;	/* Max size of lookup tables */
const int EVP_MAX_PAT_LOAD_SIZE =  (EV_VECTOR_BLOCK_SIZE * EPF_BLOCK_MULT / 4) + 4; /* Max vector size divide by 4 vectors per word */
const int EVP_MAX_NUM_LOOKUP_TABLES = 32;	/* Can cache this many lookup tables. power of 32 size*/
const int EVP_MAX_NUM_LOOKUP_MOD = EVP_MAX_NUM_LOOKUP_TABLES - 1;	/* Can cache this many lookup tables.*/

enum EVP_HFM_ALIAS_TABLE_STATUS {
    EVP_NO_ALIAS_TABLE,		/* No Table created or returned */
    EVP_STATIC_ALIAS_TABLE,	/* static table returned. */
    EVP_DYNAMIC_ALIAS_TABLE	/* dynamic table returned (must be deleted) */
};
extern boolean ev_IsSourceSyncPair (int channel, unsigned32 *SourceSyncBuff, int SSBuffSize);

/*
** Class to manage HFM Lookup Tables for Pattern Load.
** File : $ms/tpa_lib/common/ev_hfm_support.cxx
*/
class QMMLookupManagement {
public:
    QMMLookupManagement ();
    ~QMMLookupManagement();
    void DebugDump ();

private:
    unsigned32 LUTableAliasEvenChan[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned32 LUTableAliasOddChan[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned8 *LUTablePtrEvenChan[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned8 *LUTablePtrOddChan[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned32 NumLUTablesEvenChan;
    unsigned32 NumLUTablesOddChan;
    unsigned32 LastUsedEvenTable;
    unsigned32 LastUsedOddTable;
};


class QMM8BitLookupManagement {
public:
    QMM8BitLookupManagement ();
    ~QMM8BitLookupManagement ();
    void DebugDump ();

private:
    unsigned32 LUAliasTable[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned8 *LUPtrTable[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned32 NumLUTables;
    unsigned32 LastUsedTable;
};


class TMMLookupManagement {
public:
    TMMLookupManagement ();
    ~TMMLookupManagement ();
    void DebugDump ();

private:
    unsigned32 LUAliasTable[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned8 *LUPtrTable[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned32 NumLUTables;
    unsigned32 LastUsedTable;
};


class DMMLookupManagement {
public:
    DMMLookupManagement ();
    ~DMMLookupManagement ();
    void DebugDump ();

private:
    unsigned32 LUAliasTable[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned8 *LUPtrTable[EVP_MAX_NUM_LOOKUP_TABLES]; 
    unsigned32 NumLUTables;
    unsigned32 LastUsedTable;
};



class HFMLookupManagement {
public:
    HFMLookupManagement ();
    ~HFMLookupManagement ();
    void DebugDump ();


private:
    QMMLookupManagement qmm_lookup;
    QMM8BitLookupManagement qmm_8bit_lookup;
    TMMLookupManagement tmm_lookup;
    DMMLookupManagement dmm_lookup;
};

#endif   	/* elif defined (TPA) for HFM stuff */


enum  ev_PT_patt_control {
  EVr_PID,
  EVr_FREE_SPACE,
  EVr_LARGEST_CONTIG,
  EVr_BASE_ADDRESS,
  EVr_CPM_REV_LOOKUP,
  EVr_DPM_REV_LOOKUP,
  EVr_APG_REV_LOOKUP
};




#if defined (TPA)
/*  This is for DPM Only Scan Support to find the background vector and scan pins */
#define DEFAULT_DPMOS_PTR 0
#define DEFAULT_DPMOS_ADDR -1
#define DEFAULT_DPMOS_CHAN 0


struct DPMOS_RepeatLookupT {
    unsigned16  RandomValue;                            /* Psuedo random value - forward lookup */
    unsigned16  ActualRepeat;                           /* User repeat value - reverse lookup */
};



class evP_DpmosPidArray {
public:
    evP_DpmosPidArray ();
    ~evP_DpmosPidArray ();
    void StuffBkgndVectorAddress (int32 pid, int32 addr);
    void StuffScanChainData (int32 pid, int32 addr, int32 start_cnt);
    void RemoveBkgndVectorAddress (int32 pid, int32 start_addr, int32 end_addr);
    void RemoveScanChainData (int32 pid, int32 start_addr, int32 end_addr);
    void RemoveLastScanChainData (int32 pid, int addr);
    unsigned16 GetUsrRepeatCount (unsigned16 random_repeat);
    int32 GetScanBlockStartCount (int32 pid, int32 start_addr);
   

private:
    VIntPtrArray DPMOSAddrPidArray;		/* Array of pointers to arrays of vector addresses */
    VIntPtrArray DPMOSChanPidArray;		/* Array of pointers to arrays of tester channels */
    VIntPtrArray DPMOSSeqTablePidArray;		/* Array of SeqenceTablePattern indexes indexed by Sequence table pids */
    VIntPtrArray DPMOSPSeqPatternStartCntArray; 	/* Array of pointers to arrays of DPM start counts */
    VIntPtrArray DPMOSPSeqPatternPidArray; 	/* Array of pointers to arrays of DPM PatternIds */
    VIntPtrArray DPMOSScanChainStartCntPidArray;	/* Array of pointers to arrays of start addresses for scan chains */ 
    VIntPtrArray DPMOSScanChainAddrPidArray;	/* Array of pointers to arrays of start counts for scan chains */ 
    DPMOS_RepeatLookupT *RptLookup;		/* Array of DPM Repeat Lookups */
    int32 DpmCyclesForPatSeq;			/* Holds number of dpm cycles accumulated for this PSeq */
    int32 SeqTableId;				/* Holds PSeq Id */
    static const int NUM_CHAN_WORDS;
    static const unsigned16 MAX_DPM_REPEATS;

    void RemoveAddrPidArrays ();
    void RemoveChanPidArrays ();
    void RemoveScanChainAddrPidArray ();
    void RemoveScanChainCntPidArray ();
    void RemoveRptLookup ();
    VIntArray *GetAddrArray (int32 pid, boolean create_array = FALSE);
    VIntArray *GetScanChainAddrArray (int32 pid, boolean create_array = FALSE);
    VIntArray *GetScanChainCntArray (int32 pid, boolean create_array = FALSE);
    int search_array (int Array[], int32 val, int32 start_index, int32 end_index);
    void GenerateDpmRepeats ();
    
};

#endif		/* #if defined (TPA) */

#endif				/* ifndef PATTERN_LOAD_H */
