#ifndef XS_SEQUENCE_DATA_H
#define XS_SEQUENCE_DATA_H

#if !defined(UTL_COMMON_PAT_TYPES_h)
#endif

#if !defined(VFLATARRAY_HXX)
#include <VFlatArray.hxx>
#endif

#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include <vector>

enum XS_ExecPolicy {
    XS_EXEC_AS_BURST,
    XS_EXEC_HAS_STOP,
    XS_EXEC_COND_STOP
};

typedef int EVP_ExecutionMode;


// The following enum is used for boolean flags so we can add bits
// instead of ints to the program.
enum XS_TS_ExecFlags_t {
    XS_TS_NoAction              = 0x0,
    XS_TS_SequenceStartV        = 0x1,
    XS_TS_SequenceStopV         = 0x2,
    XS_TS_StopAddrV             = 0x4,
    XS_TS_IFailAddrV            = 0x8,
    XS_TS_TriggerAddrV          = 0x10,
    XS_TS_StopCntV              = 0x20,
    XS_TS_IFailCntV             = 0x40,
    XS_TS_TriggerCntV           = 0x200,
    XS_TS_ControlWordV          = 0x400,
    XS_TS_MinDpmLaunchHWLimit   = 0x800,
    XS_TS_MicroInst_LC          = 0x1000,
    XS_TS_MicroInst_LCR         = 0x2000,
    XS_TS_VXTriggerAddrV        = 0x4000,
    XS_TS_VXTriggerCntV         = 0x8000,
    XS_TS_NeedThreadPid         = 0x10000,
    XS_TS_NeedRestartPidOffset  = 0x20000,

    XS_TS_HasKeepAlive          = 0x80000,

    XS_TS_DVMMode               = 0x100000,
    XS_TS_DVM2Mode              = 0x200000,
    XS_TS_DVM3Mode              = 0x400000,
    XS_TS_DVM4Mode              = 0x800000,
    XS_TS_InAnyHFMMode          = (XS_TS_DVM2Mode | XS_TS_DVM3Mode | XS_TS_DVM4Mode),
    XS_TS_InAnyDVMMode          = (XS_TS_DVMMode | XS_TS_InAnyHFMMode),

    XS_TS_IgnoreVxTrigger       = 0x1000000,    /* Used by CCTest to identify when default VxTrigger (coincident with end-of-pattern execution) is to be ignored */
    XS_TS_HardwareMultisite     = 0x2000000      // Used by MSDI PatternBurst to identify HWMS execution
};

// The following enum is used for boolean flags so we can add bits
// instead of ints to the program.
enum XS_TS_BooleanBits_t {
    XS_TS_ClearAll                      = 0x0,
    XS_TS_HasDspSendIncStrobes          = 0x1,  // true if any strobes also do increments in the thread
    XS_TS_IsRefSegment                  = 0x2
};

class XS_AG_load_t;
class XS_FX_PatternExec;

// --------------------------------------------------------------------------
// Pattern label support
// --------------------------------------------------------------------------

enum XS_LabelType {
    XSL_NotDefined,
    XSL_LabelMode,
    XSL_CountMode
};

/* the ev_pattern_label_t struct should take 8 bytes (same as double) */
struct XS_pattern_label_t {
    public:
	
	void Copy (const XS_pattern_label_t *lab) {
	    if (lab != NULL) {
		Wrd[0] = lab->Wrd[0];
		Wrd[1] = lab->Wrd[1];
		Wrd[2] = lab->Wrd[2];
	    }
	}

	void Zap ()				{ Wrd[0] = Wrd[1] = Wrd[2] = 0; };
    void SetType (XS_LabelType type)	        { Lbl.Type = type & UTL_MAKE_MASK(2); };
	void SetPid  (int pid)			{ Lbl.Pid = pid; };
	void SetOffset (int offset) { 
		if (Lbl.Type == XSL_LabelMode) Lbl.Offset = offset;
		else if (Lbl.Type == XSL_CountMode) Cnt.Offset = offset & UTL_MAKE_MASK(15);
	};
	void SetCount (int count) {
		if (Lbl.Type == XSL_LabelMode) Lbl.Count = count & UTL_MAKE_MASK(15);
		else if (Lbl.Type == XSL_CountMode) Cnt.Count = count;
	};
	void SetShiftBits (int shift_bit) {
		if (Lbl.Type == XSL_LabelMode) Lbl.ShiftBit = shift_bit & UTL_MAKE_MASK(1);
		else if (Lbl.Type == XSL_CountMode) Cnt.ShiftBit = shift_bit & UTL_MAKE_MASK(1);
	};

	XS_LabelType GetType ()		{ return (XS_LabelType) Lbl.Type; };
	int GetPid ()				{ return Lbl.Pid; };
	int GetOffset ()	
		{ return (Lbl.Type == XSL_LabelMode) ? Lbl.Offset : (Lbl.Type == XSL_CountMode) ? Cnt.Offset : 0; };
	int GetOffset (int start_label)	
		{ 
		    int offset = GetOffset() << Lbl.ShiftBit;
		    return (start_label || Lbl.ShiftBit == 0) ? offset : offset+1;
		}

	int GetCount ()	
		{ return (Lbl.Type == XSL_LabelMode) ? Lbl.Count : (Lbl.Type == XSL_CountMode) ? Cnt.Count : 0; };

        int GetShiftBit()
		{ return (Lbl.Type == XSL_LabelMode) ? Lbl.ShiftBit : (Lbl.Type == XSL_CountMode) ? Cnt.ShiftBit : 0; };
	void DebugDump (FILE *file)
		{
		    fprintf (file, "%s pid:%d cnt:%d offs:%d\n", 
			EV_NS(((Lbl.Type != XSL_NotDefined) ? ((Lbl.Type == XSL_LabelMode) ? "LABEL" : "COUNT") : "NA   ")),
			Lbl.Pid, GetCount(), GetOffset());
		}

	    struct _Cnt_{
		    unsigned int	Pid 	: 32;			/* Pattern Id reference */
		    unsigned int	Offset	: 15;			/* Offset in vectors */
		    unsigned int    	ShiftBit: 1;                    /* DVM shift bit, if TRUE Offset has been shifted */
									/* Keep on 32 bit boundries */
		    unsigned int	Spare	: 14;	         	/* Unused bits (old count bits) */ 	
		    unsigned int	Type	: 2;
    
		    unsigned int    	Count   : 32;                   /* Number of counts */
	    } ;
	    struct _Lbl_{
		    unsigned int 	Pid 	: 32;			/* Pattern Id reference */
		    unsigned int	Count	: 15;			/* Number of counts */
		    unsigned int    	ShiftBit: 1;                    /* DVM shift bit, if TRUE Offset has been shifted */
									/* Keep on 32 bit boundries */
		    unsigned int	Spare   : 14;           	/* Unused bits (old offset bits) */ 	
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




class XS_FX_PatExec_t {
private:
    XS_pattern_label_t SequenceStart;
    XS_pattern_label_t SequenceStop;
    XS_pattern_label_t IFailInfo;
    XS_pattern_label_t StopInfo;

    int	ControlWord;
    XS_TS_ExecFlags_t	ValidFlags;
    XS_TS_BooleanBits_t BooleanBits;
    int32 DSPPins;
    int	ThreadReloadId;

public:
    XS_FX_PatExec_t ();
    ~XS_FX_PatExec_t ();

    XS_pattern_label_t *GetSequenceStart();
    XS_pattern_label_t *GetSequenceStop();
    XS_pattern_label_t *GetFailInfo();
    XS_pattern_label_t *GetStopInfo();
      int *GetControlWord ();
    void SetStatus (XS_TS_ExecFlags_t bits);
    void ResetStatus (XS_TS_ExecFlags_t bits);
    XS_TS_ExecFlags_t GetStatus () const;
    void SetExecMode (EVP_ExecutionMode mode);
    void SetBooleanBits (XS_TS_BooleanBits_t bits);
    void ResetBooleanBits (XS_TS_BooleanBits_t bits);
    XS_TS_BooleanBits_t GetBooleanBits () const;

    void SetDSPPins (int pins);
    void SetHasDspSendStrIncr ( boolean incr );
    int GetThreadReloadId () const;
    void DebugDump (FILE* file = stdout, int indent = 1);

    boolean ExecPrep ();
    static int GetCPMDivisor (boolean InX2Mode);    // Not used to VX6, provided to avoid compilation error
    static int GetDPMDivisor (boolean InX2Mode);    // Not used to VX6, provided to avoid compilation error
    int32 GetPMDGSetting () const;
};

class XS_SequenceData
{
    private:
        VFlatArray SeqData;	            			/* array of autogen and seqdata instructions */
        int       NumData;                                     /* number of elements in SeqData array */
        int       NumSeqVecs;                                  /* number of required sequence vectors in SeqData - used by pattern allocation/load */
        int       Offset;                                      /* start offset from the beginning of the SerialSid pattern */
        int       SeqPid;                           //UDIG+
        VFlatArray  ExecSetups;                     //UDIG+  will contain only one element
        int       KAPRow;			    // Index with KAP information
        unsigned int ActiveKAP;			    // ID of KAP pattern
        int       StopKATransVec;                   // Location of Stop KA trans vector
        int       EndRowType;                       // cached type for end row
        XS_ExecPolicy ExecPolicy;                   // Stop control
        int       StopPid[XS_STOP_NONE];
        int       StopLocation[XS_STOP_NONE];
        

    public:
        XS_SequenceData ();
        ~XS_SequenceData ();
        
        int m_SingleRowExecution;
        
        XS_AG_load_t *GetSeqData (int index);
        XS_AG_load_t *GetSeqData ();

        void SetNumData (int num);
        void SetNumSeqVecs (int num);
        void AddNumSeqVecs (int num);
        void SetOffset (int offset);
        int GetNumData ();                                     /* returns the number of elements in the array, should equal to largestdefined */
        int GetNumSeqVecs ();                                  /* number of sequence vectors required in this sequence table */
        int GetOffset ();

        void SetKAPRow(int index, int trans_vec = -1);
        int GetKAPRow() const;
        bool UpdateKAP(unsigned int kap_pat, const UTLDigitalSlice &slice);
        unsigned int GetActiveKAP() const;
        
        int GetSid ();          //UDIG+ 
        void SetSid (int sid);  //UDIG+
        
        XS_FX_PatExec_t*  GetExecSetup () {return (XS_FX_PatExec_t *) &ExecSetups[0];}

        void Zap ();
        void DebugDump (FILE *file = stderr, int indent = 0);
        friend class XS_FX_PatternExec;
};

inline void XS_SequenceData::SetNumData (int num)               { NumData = num; }
inline void XS_SequenceData::SetNumSeqVecs (int num)            { NumSeqVecs = num; }
inline void XS_SequenceData::AddNumSeqVecs (int num)            { NumSeqVecs += num; }
inline void XS_SequenceData::SetOffset (int offset)             { Offset = offset; }
inline int XS_SequenceData::GetKAPRow() const                   { return KAPRow; }
inline unsigned int XS_SequenceData::GetActiveKAP() const       { return ActiveKAP; }

inline XS_AG_load_t *XS_SequenceData::GetSeqData (int index)    { return (XS_AG_load_t*)&SeqData[index]; }
inline XS_AG_load_t *XS_SequenceData::GetSeqData ()             { return (XS_AG_load_t*)SeqData.GetArray(); }
inline int XS_SequenceData::GetNumData ()                       { return NumData; }
inline int XS_SequenceData::GetNumSeqVecs ()                    { return NumSeqVecs; }
inline int XS_SequenceData::GetOffset ()                        { return Offset; }

inline int XS_SequenceData::GetSid ()                           { return SeqPid; }  //UDIG+
inline void XS_SequenceData::SetSid (int sid)                   { SeqPid = sid; }   //UDIG+
								 
enum XS_AG_launch_type {
    XS_NullLaunch	= 0x0,			/* basically a NOP - leave in zero position */

		/* Launch fields */
    XS_AG_JSR		= 0x1,			/* Launch a CPM thread */
    XS_AG_JSR_EF	= 0x2,			/* Launch a CPM thread - enable fails */
    XS_AG_JSR_DF	= 0x3,			/* Launch a CPM thread - disable fails */
    XS_AG_LDA		= 0x4,			/* Launch a DPM thread */
    XS_AG_LDA_EF	= 0x5,			/* Launch a DPM thread - enable fails */
    XS_AG_LDA_DF	= 0x6,			/* Launch a DPM thread - disable fails */
    XS_AG_RET_JSR	= 0x7,			/* Used to simulate JSR from DPM */
    XS_AG_LDA_SEAM	= 0x8,			/* Do LDA with SDP active */
    XS_AG_LDA_EF_SEAM	= 0x9,			/* Do LDA, Enable Fails, SDP active */
    XS_AG_LDA_DF_SEAM	= 0xA,			/* Do LDA, Disable Fails, SDP active */
    XS_AG_EF_SEAM	= 0xB,			/* Enable Fails, SDP active */
    XS_AG_DF_SEAM	= 0xC,			/* Disable Fails, SDP active */
    XS_AG_JMP_TO_SELF	= 0xD,			/* Do JMP ., SWCDPM, SDP active */
    XS_LAUNCH_MASK	= 0xF,

		/* Repeat fields */
    XS_AG_RPT_EF 	= 0x10,			/* Background repeat - Enable Fails */
    XS_AG_RPT_DF 	= 0x20,			/* Background repeat - Disable Fails */
    XS_AG_RPT_ED 	= 0x30,			/* Background repeat with Enable fails to Disable Fails transition */
    XS_AG_RPT_DE 	= 0x40,			/* Background repeat with Disable fails to Enable Fails transition */
    XS_AG_RPT 		= 0x50,			/* Background repeat, no mode actions */
    XS_AG_RPT_NA 	= 0x60,			/* Background repeat, no mode actions and no DPM step */
    XS_AG_REPEAT_MASK	= 0xF0,

		/* End fields */
    XS_AG_LDA_RET	= 0x100,		/* Return from DPM thread */
    XS_AG_LDA_RET_EF	= 0x200,		/* Return from DPM - enable fails */
    XS_AG_LDA_RET_DF	= 0x300,		/* Return from DPM - disable fails */
    XS_AG_CPM_END	= 0x400,		/* End after return from CPM */
    XS_AG_LDA_RET_END	= 0x500,		/* End after return frm DPM */
    XS_AG_END_MASK	= 0xF00,

		/* Scan Autogen fields */
    XS_AG_LC1_DPM        = 0x010000,
    XS_AG_LC1_CPM        = 0x020000,
    XS_AG_LC2_DPM        = 0x030000,
    XS_AG_LC2_CPM        = 0x040000,
    XS_AG_LC3_DPM        = 0x050000,
    XS_AG_LC3_CPM        = 0x060000,
    XS_AG_COND_NZC1      = 0x070000,
    XS_AG_COND_NZC2      = 0x080000,
    XS_AG_COND_NZC3      = 0x090000,
    XS_AG_COND_NZC2_SCAN = 0x0A0000,
    XS_AG_COND_NZC3_SCAN = 0x0B0000,
    XS_AG_RPT_SCAN       = 0x0C0000,
    XS_AG_SWCDPM         = 0x0D0000,
    XS_AG_SDP_DPM        = 0x0E0000,
    XS_AG_RET_SCAN       = 0x0F0000,
    XS_AG_RET_CPM        = 0x100000,
    XS_AG_CJMP_DC1_CPM   = 0x110000,
    XS_AG_CJMP_DC1_DPM   = 0x120000,
    XS_AG_CJMP_DC2_CPM   = 0x130000,
    XS_AG_CJMP_DC2_DPM   = 0x140000,
    XS_AG_CJMP_DC3_CPM   = 0x150000,
    XS_AG_CJMP_DC3_DPM   = 0x160000,
    XS_AG_JSR_DPM        = 0x170000,

    XS_AG_SCANJMP_MASK   = 0x100000,
    XS_AG_SCAN_MASK      = 0x1F0000,

    XS_AG_MASK         = (XS_LAUNCH_MASK | XS_AG_REPEAT_MASK | XS_AG_END_MASK | XS_AG_SCAN_MASK),

                /* Sequence Table fields */
    XS_SQ_CPM          = 0x1000,               /* CPM pattern                            	*/
    XS_SQ_CPM_END      = 0x2000,               /* CPM pattern, last pattern in execution 	*/
    XS_SQ_CPMK         = 0x3000,               /* CPM pattern, followed by a KAP pattern 	*/
    XS_SQ_DPM          = 0x4000,               /* DPM pattern                            	*/
    XS_SQ_DPM_END      = 0x5000,               /* DPM pattern, last pattern in execution 	*/
    XS_SQ_KAP          = 0x6000,               /* KAP pattern                            	*/
    XS_SQ_ILDA         = 0x7000,               /* ILDA pattern flag                      	*/
    XS_SQ_PKAP		= 0x8000,		/* Protect KAP pattern (No END on next entry)	*/
    XS_SQ_DPMOS        = 0x9000,               /* DPMOS pattern                            	*/
    XS_SQ_DPMOS_END    = 0xA000,               /* DPMOS pattern, last pattern in execution 	*/
    XS_SQ_MASK         = 0xF000,

    XS_SQ_PATSEL_APG   = 0x000000,
    XS_SQ_PATSEL_DSP   = 0x400000,
    XS_SQ_PATSEL_DXS   = 0x800000,
    XS_SQ_PATSEL_MASK  = 0xC00000
};

class XS_AG_load_t {		/* AutoGen loader data; used for Autogen Vectors and Sequence Table Data */

    public:
	XS_AG_load_t ();
	~XS_AG_load_t ();

        void Zap();
	boolean Valid ();
	XS_AG_launch_type GetType ()		{ return LType; }
	void SetType (XS_AG_launch_type type)	{ LType = type; };

        /* AutoGen methods */
        int GetRefVec ()                        { return (int) AutoGen.RefVec; };
        int GetNumVecs ()                       { return (int) AutoGen.NumVecs; };
        XS_pattern_label_t *GetOperand1 ()      { return &AutoGen.Operand1; };
        int GetRepCount1 ()                     { return AutoGen.RepCount1; };
        int GetRepCount2 ()                     { return AutoGen.RepCount2; };

        void SetRefVec (int vec)                { AutoGen.RefVec = (short) vec; };
        void SetNumVecs (int num_vecs)          { AutoGen.NumVecs = (short) num_vecs; };
        void SetRepCount1 (int count)           { AutoGen.RepCount1 = (count > 0) ? count : 0; };
        void SetRepCount2 (int count)           { AutoGen.RepCount2 = (count > 0) ? count : 0; };

        /* Sequence Table methods */
        int GetDPMCount ()                      { return SeqTable.DPMCount;  }
        void SetDPMCount (int count)            { SeqTable.DPMCount = count; }

        XS_pattern_label_t *GetCPMStart ()      { return (this != NULL) ? &SeqTable.CPMStart : NULL; }
        XS_pattern_label_t *GetCPMStop ()       { return (this != NULL) ? &SeqTable.CPMStop : NULL; }
        XS_pattern_label_t *GetDPMStart ()      { return (this != NULL) ? &SeqTable.DPMStart : NULL; }
        XS_pattern_label_t *GetDPMStop ()       { return (this != NULL) ? &SeqTable.DPMStop : NULL; }

        void DebugDump (FILE* file = stdout, int indent = 1);

	// the following two were in the legacy TPA library only
        void Load (int vsegid, int cpm_address, int &num_cpm_vecs, int dpm_address, int &num_dpm_vecs);
	static int LoadArray (int vsegid, int cpm_address, int dpm_address, void *Data, int DataSize);

	    /* Autogen */
	    struct _AutoGen_{
		XS_pattern_label_t Operand1;    /* operand 1 - Label and / or count */
		short RefVec;                   /* base reference vector */
		short NumVecs;                  /* number of vectors needed by launch */
		int RepCount1;                  /* repeat count 1 */
		int RepCount2;                  /* repeat count 2 */
	    } ;
	    /* Sequence Table */
	    struct _SeqTable_{
		unsigned int DPMCount;
		XS_pattern_label_t CPMStart;
		XS_pattern_label_t CPMStop;
		XS_pattern_label_t DPMStart;
		XS_pattern_label_t DPMStop;
	    } ;

    private:
    	XS_AG_launch_type LType;		/* Launch type */
        union {
	    /* Autogen */
	    _AutoGen_ AutoGen;
	    /* Sequence Table */
	    _SeqTable_ SeqTable;
	};
};

void xs_update_sot(int segid, XS_AG_load_t *data, int pid, int row_offset, int num_rows);
#endif /* if !defined(XS_SEQUENCE_DATA_H) */
