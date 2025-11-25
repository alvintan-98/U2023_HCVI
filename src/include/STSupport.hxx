#ifndef STSUPPORT_HXX
#define STSUPPORT_HXX


#ifndef VIRTARRAY_HXX
#include <dev/VirtArray.h>
#endif
#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif
#ifndef EV_ATTR_HXX
#include <EV_Attr.hxx>
#endif
#ifndef MTP_ENDIAN
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>
#endif

typedef int	ev_AWFId;		/* Analog WFCell Id */
typedef int	ev_ATRId;		/* Thread Reload Id */
typedef int 	ev_ActionHandle;	/* Pattern reload Id */

#define	ev_NullActionHandle	(ev_ActionHandle (-1))
#define EVs_FNCOLSET_SIZE	(256 / (sizeof (int) * 8))

enum evS_AnalogInstMode {
    evS_ModeUnknown,
    evS_AnalogSendMode,
    evS_AnalogReceiveMode
};

enum evS_DigOrientation {
    evS_MSBFirst,
    evS_LSBFirst,
    evS_Parallel
};

#define EVs_COMM_BUFF_SIZE              256
union EVs_AnalogComm_t {
    unsigned word;
    struct {
	BITFIELD2(
	    unsigned int Site   : 8,
	    unsigned int Bits   : 24
	)
    } bit;
    tr_float_t fvalue;
};

union EVs_ASendComm_t {
    unsigned word;
    float val;
};

struct EVs_SendDataCommT {
    int WPtr;
    int RPtr;
    EVs_ASendComm_t DataBuff[EVs_COMM_BUFF_SIZE];
};

/* ***************************************************************************** */
#if !defined(TPA)

#ifndef BSO_HXX
#include <BaseSharedObject.hxx>
#endif

#ifndef  SM_CHRPTR_HXX
#include <sm_chrptr.hxx>
#endif

class ev_CalcRef : public BaseSharedObject {
    public:
	ev_CalcRef (const char *calc_ref = NULL);
	ev_CalcRef (const ev_CalcRef &);
	~ev_CalcRef ();

	ev_CalcRef &operator = (const ev_CalcRef &);

	boolean operator == (const ev_CalcRef &) const;
	boolean operator != (const ev_CalcRef &) const;

	void SetCalcName (const char *);
	boolean CheckAndUpdate ();

	boolean IsDirty () const;
    private:
	sm_chrptr CalcName;
	boolean Dirty;
	boolean HasErrors;
};

#include <array_typedefs.hxx>

class ev_CalcRefArray : public ev_CalcRefSimpleArray {
    private:
        ev_CalcRefArray (const ev_CalcRefArray&); // not implemented
    public:
	ev_CalcRefArray (const ev_ShmDebugInfo &debugInfo, int inc = 1, int pre = 0);
        ev_CalcRefArray (const ev_CalcRefArray&,const ev_ShmDebugInfo &debugInfo);
	~ev_CalcRefArray ();

	boolean Dirty () const;
};

/* ***************************************************************************** */

class PatternLV;			/* forward references */


class ev_FileBuffer : public BaseSharedObject {
    public:
	ev_FileBuffer (const char *file = NULL);
	ev_FileBuffer (const ev_FileBuffer &);
	~ev_FileBuffer ();

	ev_FileBuffer &operator = (const ev_FileBuffer &);

	boolean operator == (const ev_FileBuffer &) const;
	boolean operator != (const ev_FileBuffer &) const;

	void SetFile (const char *file);
	boolean CheckForChange () const;
	boolean IsError() const;
	void Resync ();

	const char *GetFile () const;
	const char *GetFullPath () const;
	const char *GetBuffer () const;
	int GetSize () const;
    private:
	sm_chrptr File;			/* Just the file name */
	sm_chrptr FullPath;		/* Full path, including file name */
	sm_chrptr FileContent;		/* Manicured contents with only one null termination */
	int TimeStamp;			/* modify time according to stat */
	int FileSize;			/* size of file according to stat */
	boolean Dirty;			/* Arbitrary dirty flag, used by parent object */
	boolean ErrorFlag;		/* is set when the file cannot be open */
};

class ev_FileBufferArray : public ev_FileBufferSimpleArray {
    public:
	ev_FileBufferArray (const ev_ShmDebugInfo &debugInfo, int inc = 1, int pre = 0);
	~ev_FileBufferArray ();

	ev_FileBuffer &operator[] (int);
	const ev_FileBuffer &operator[] (int) const;
	int StreamSize () const;
	int BuildStream (char *Storage, int MaxSize);

	void Destruct ();			/* remove all the objects as they were owned by me */
	boolean CheckAndUpdate ();
	int FindBuffer (const char *file) const;
};

class EVP_PatternExec;
class evs_digital_capture_cache;

/* The ev_DSPCalcSetup class is a container for Calc declarations that are
   independent of the setup. */

class ev_DSPCalcSetup : public BaseSharedObject {
    public:
	ev_DSPCalcSetup (int FNCol);
	~ev_DSPCalcSetup ();

	void AddCalc (const char *file);	/* Submit or re-submit Calc */
	boolean CheckCalc (const char *file);	/* Submit or re-submit Calc, check dirty status */
	int NumCalcs () const;
	int NumSetups () const;
	boolean IsLoaded();
	void    SetLoaded( boolean status = TRUE );
	char   *GetModuleName () const;
	void    SetModuleName (const char *);
	boolean ReportSetup (const evs_digital_capture_cache &setup);
    private:
	EVP_PatternExecPtr  Exec;			/* Master PatternExec object */
	int FNCol;				/* back pointer into the node - column array */
	sm_chrptr ModuleName;			/* Module name for setup - replaces DPROSetup<num> */
	ev_FileBufferArray Calcs;
	evs_digital_capture_cacheArray  Setups;			/* Array of setups defined against this column */ 
	boolean Loaded;				/* set TRUE after a successful load to DPRO */
 	EVP_PatternExecArray  ExecSet;			/* Set of compatible Execs that share this setup */
};
inline void ev_DSPCalcSetup::SetLoaded( boolean status ) { Loaded = status; }
inline boolean ev_DSPCalcSetup::IsLoaded() { return Loaded; }


/* The ev_DSPThreadSetup class is a container for DSP capture information that is needed for
   Thread support. This includes a list of CPM patterns, a list of Calcs local to the DSP capture
   setup definitions, and an interface into the FlowNode - Column specific user Calcs. */

class ev_DSPThreadSetup : public BaseSharedObject {
    public:
	ev_DSPThreadSetup (EVP_PatternExec &parent);
	ev_DSPThreadSetup (EVP_PatternExec &parent, const ev_DSPThreadSetup &);
	~ev_DSPThreadSetup ();

	ev_DSPThreadSetup &operator= (const ev_DSPThreadSetup &);

	void Resolve ();			/* Causes object to sync to patterns */

	//char   *GetModuleName () const;
	//void    SetModuleName (const char *);

	void DebugDump (FILE *fp, int indent) const;
    private:
	EVP_PatternExecPtr  Parent;			/* Backpointer to PatternExec object */
	PatternLVArray  Pats;			/* List of CPM pointers with DSP support in them */
	short NumPats;				/* Fast way to determine if Thread needs any support */
	short NumCPats;				/* Number of non-DPRO CPM patterns for pattern reload */
	ev_CalcRefArray SetupCalcs;		/* Array of CPM pattern's Calc references */
	//sm_chrptr ModuleName;			/* Module name for setup - replaces DPROSetup<num> */
	int FNCol;				/* Current context processed */
	boolean ResolveNeeded;			/* Local dirty flag */
	boolean LoadNeeded;			/* Is current data in TM? */
	sm_chrptr VarBuff;			/* Stored buffer of variable declarations for setups */
	boolean HasErrors;			/* If resolve fails, this will be TRUE */
	boolean VarsCreated;			/* TRUE if the capture variables has been created in DPRO */
	int ThreadHandle;			/* Unique number, used to identify pattern exec */

	ev_DSPThreadSetup ();				/* Just to remove it */
	ev_DSPThreadSetup (const ev_DSPThreadSetup &);	/* Just to remove it */
};

#endif

/* ***************************************************************************** */

#include <ArrayId.hxx>
#include <Pgid.hxx>

class EVe_DigitalSend;			/* forward reference to ETIC class */

class evs_digital_send_cache {
    public:
    	evs_digital_send_cache ();
#if !defined(TPA)
    	evs_digital_send_cache (const EV_Pgid &pgid, int cpm_pid, int vseg);
    	evs_digital_send_cache (const evs_digital_send_cache &);
    	evs_digital_send_cache (int pgid, int word_size, int cpm_loc, ev_ArrayId &cpm_locs, int wf_loc, 
				int rate, evS_DigOrientation dir, int spacing, ev_ArrayId &data, 
				float lsb, float offset, ev_ArrayId &strobes, EVP_ExecutionMode exec_mode, int vseg);
	void* operator new(size_t, void *my_pointer) { return my_pointer; }
	void* operator new(size_t size) { return ::operator new(size); }
#endif
	~evs_digital_send_cache ();
#if !defined(TPA)
	int NumVecs () const;			/* How many vectors does this array use? */
	int DSPType () const;			/* Is this a clock or strobe type? */
        int GetPgid();
  	void SetStrobePatternPgid(int pgid);
	void SetClockPatternPgid(int pgid);
	evs_digital_send_cache &operator = (const evs_digital_send_cache &);
	boolean operator == (const evs_digital_send_cache & other) const;
	boolean operator != (const evs_digital_send_cache & other) const;
	boolean DataClean (const evs_digital_send_cache & other) const;
	void DebugDump (FILE *fp = stdout, int indent = 0) const;
#endif

#if defined(PHASE_EXEC_LIB)
	void Execute (int pid, boolean data_only = FALSE);	/* re-execute ETIC to service object */
#endif

	friend class EVe_DigitalSend;		/* we're going to make it easy for the ETIC */
    private:
    	int Pgid;				/* Pins to program data to */
  	int StrobePatternPgid;			/* Pins to program strobes in pattern to */
	int ClockPatternPgid;			/* Pins to program clocks in pattern to (auto mode) */
	int WordSize;				/* Amount of valid bits in word */
	int Spacing;				/* amount of locations between is set of serial data */
	evS_DigOrientation Dir;			/* direction of orientation */
    	int CpmLoc;				/* Location to attach LAA to */
 	ev_ArrayId CpmLocArray;			/* Array of locations to attach LAA's to */
    	int WFLoc;				/* Location to use as a source for timing */
    	int RateRatio;				/* Ratio between logic pattern and send pattern */
    	ev_ArrayId Data;			/* Array of information */
    	float LSB;				/* LSB to use to convert Array to binary */
    	float Offset;
    	ev_ArrayId Strobes;			/* Optional array of locations to put strobes into  */
	EVP_ExecutionMode ExecMode;
        unsigned32 TransCount;                  /* Count that increments when the pins change */
  	int Vsegid;				/* vsegid for this cache */
};

class EVe_DigitalSendData;

class evs_digital_send_data {

    public:
    	evs_digital_send_data ();
#if !defined(TPA)
        void Cleanup(void);
    	evs_digital_send_data (const evs_digital_send_data &data);
    	evs_digital_send_data ( ev_ArrayId &chan, const unsigned short actSites, ev_ArrayId &data, 
				int word_size, int rate, int mux_mode, evS_DigOrientation dir, int vsegid, int *tsData = NULL );
	void* operator new(size_t, void *my_pointer) { return my_pointer; }
	void* operator new(size_t size) { return ::operator new(size); }
#endif
	~evs_digital_send_data ();

	ev_ArrayId  &GetChannels ()  const;
	ev_ArrayId  &GetData ()      const;
        int   GetMuxMode ()          const;
	int   GetVsegid ()           const;
	char  GetAlias ()            const;

#if !defined(TPA)
	int  GetNumVecs () const;			/* How many vectors does this array use? */
	int  DSPType () const;			/* Is this a clock, strobe type or Dsp Send 3GL+? */

	evs_digital_send_data &operator = (const evs_digital_send_data &);
	boolean operator == (const evs_digital_send_data & other) const;
	boolean operator != (const evs_digital_send_data & other) const;
	void DebugDump (FILE *fp = stdout, int indent = 0) const;
#endif

#if defined(PHASE_EXEC_LIB)
	void Execute ( int &pid, int &dpmAddr, int &dpmLgth );	/* re-execute ETIC to service object */
#endif

	friend class EVe_DigitalSendData;	/* we're going to make it easy for the ETIC */

    private:
    	ev_ArrayId Channels;		/* channels to program pattern to */
	int     NumChannels;		/*   how many channels are there */
	int     NumSites;		/*   how many sites are there */
    	ev_ArrayId Data;		/* Array of data */
	int     NumDataPoints;      	/*   how many data points are there */

    	int     RateRatio;		/* Ratio between logic pattern and send pattern */
        int     MuxMode;                /* x1, x2, or x4 mux mode */
	int     WordSize;		/* Amount of valid bits in word */
	int    *TimeSetData;		/* pointer to time set data (VX125/VX250 only) */
	evS_DigOrientation Dir;		/* direction of orientation */
	EVP_ExecutionMode ExecMode;
	int Vsegid;			/* vsegid for this cache */
};

#if !defined(TPA)

class ev_DPROConfig;
class ev_DPROIntf;

class evs_digital_capture_cache : public BaseSharedObject {
    public:
    	evs_digital_capture_cache ();
    	evs_digital_capture_cache (const evs_digital_capture_cache &);
	// for standard capture
    	evs_digital_capture_cache (int pgid, int word_size, int samples, const char *name, int cpm_loc, 
		evS_DigOrientation dir, ev_ArrayId &strobes, const char *calc, EVP_ExecutionMode exec_mode);
	// for histogram
    	evs_digital_capture_cache (int pgid, int word_size, int samples, const char *name, int cpm_loc, 
		evS_DigOrientation dir, ev_ArrayId &strobes, ev_ArrayId &bankSws, const char *calc, EVP_ExecutionMode exec_mode);
	~evs_digital_capture_cache ();
	int GetPgid () const;
	const char *GetName () const;
	int GetCpmLoc () const;
	int GetWordSize () const;

	void SetConfig (int site, int instr, int chan);
	int GetConfig (int site, int &inst) const;

	evs_digital_capture_cache &operator = (const evs_digital_capture_cache &);
	boolean operator == (const evs_digital_capture_cache & other) const;
	boolean operator != (const evs_digital_capture_cache & other) const;
	void DebugDump (FILE *fp = stdout, int indent = 0) const;

	boolean ReportCache ();

#if defined(PHASE_EXEC_LIB)
	void Execute ();			/* re-execute ETIC to service object */
#endif
	friend class ev_DPROConfig;
	friend class ev_DPROIntf;
    private:
    	int Pgid;				/* Pins to program pattern to */
	int WordSize;				/* Amount of valid bits in word */
	int Samples;				/* Amount of points to capture */
	char Name[64];				/* Capture name */
	evS_DigOrientation Dir;			/* direction of orientation */
    	int CpmLoc;				/* Location to start download at */
    	ev_ArrayId Strobes;			/* Optional array of locations to put strobes into  */
	boolean Histogram;			/* this is a histogram if TRUE, else just a capture */
    	ev_ArrayId BankSws;			/* Optional array of locations to put bank switches into  */
	EVP_ExecutionMode ExecMode;		/* VX125 or VX250 */
	ev_CalcRef CalcRef;			/* Storage for optional Calc reference */
	
	char InstNums[ev_MaxSite];		/* Configured channel info, by site */
	char InstChan[ev_MaxSite];		/* And on board instance */
};

#endif			/* #if !defined(TPA) */

#if TPA
/* ***************************************************************************** */
/* General support routines for ASPU-HR */
/* ***************************************************************************** */

/* Primitive that uses the set_pins support of the FARM to write data into ASPU-HR via the parallel port */
void evS_LSWriteHR (int32 pgid, int address, int data, boolean DoClock = TRUE);

void evS_LSWriteIndex (int32 pgid, int index_value);	/* Use evS_LSWriteHR to setup index offset to HR RAM */
void evS_LSWriteMode (int32 pgid, int mode_value);	/* Use evS_LSWriteHR to setup mode of HR */

/* ***************************************************************************** */
/* ev_AWFId support data structures */
/* ***************************************************************************** */

enum evS_AWF_dirty_bits {
    evS_AWF_UpToDate = 		0x0,
    evS_AWF_PIdDirty = 		0x1,
    evS_AWF_WidDirty = 		0x2,
    evS_AWF_PgidDirty = 	0x4,

    evS_AWF_IsOverlayed = 	0x100,
    evS_AWF_PatternGened = 	0x200,
    evS_AWF_WidGened = 		0x400,
    evS_AWF_PgidDefined = 	0x800,

    evS_AWF_NewUseMode =	0x1000		/* New single pin use model used */
};

class ev_AWF_manage {
    public:
	ev_AWF_manage ();
	~ev_AWF_manage ();
        int GetWtmAddr () const;
    private:
	evS_AWF_dirty_bits Status;
	evS_AnalogInstMode Mode;
	int Pgid;					/* Pins of instruments that are handled with this Id */
	int WtmAddr;					/* Allocated WTM address for pattern */
	int PId;					/* Pattern Id for send or collection patterns */
	int Offset;					/* Offset into instrument memory */
	int Size;					/* Number of words in instrument memory */
	int NumVecs;					/* Number of pattern vectors */

	ev_AWF_manage (const ev_AWF_manage &);
	ev_AWF_manage &operator = (const ev_AWF_manage &);
};

/* ***************************************************************************** */

class ev_AWF_array {
    public:
	ev_AWF_array (int step = 1, int start = 0);
	ev_AWF_array (const ev_AWF_array &other);
	~ev_AWF_array ();

	ev_AWF_manage &operator[] (int);
	const ev_AWF_manage &operator[] (int) const;
	ev_AWF_manage **GetArray () const;

        int operator == (const ev_AWF_array &) const;
        int operator != (const ev_AWF_array &) const;
        ev_AWF_array& operator = (const ev_AWF_array &);
        int GetSize () const;
        void Skootch (int ind);
        void Squeeze (int ind);

        int FindPtr (ev_AWF_manage *ptr, int which_instance = 1) const;
        int FindEmpty (int start = 0);
        int LargestDefined () const;

        void Zap (int ind);
        void Zap ();
        void PreSize (int ind);

	void MarkWtmDirty ();
private:
	VIntPtrArray List;
};
inline ev_AWF_manage **ev_AWF_array::GetArray () const				{ return (ev_AWF_manage **) List.GetArray (); };
inline int ev_AWF_array::operator == (const ev_AWF_array &other) const		{ return List == other.List; };
inline int ev_AWF_array::operator != (const ev_AWF_array &other) const		{ return List != other.List; };
inline ev_AWF_array& ev_AWF_array::operator = (const ev_AWF_array &other)	{ List = other.List; return *this; };
inline int ev_AWF_array::GetSize () const					{ return List.GetSize (); };
inline void ev_AWF_array::Skootch (int ind)					{ List.Skootch (ind); };
inline void ev_AWF_array::Squeeze (int ind)					{ List.Squeeze (ind); };
inline int ev_AWF_array::FindEmpty (int start) 					{ return List.FindEmpty (start); };
inline int ev_AWF_array::LargestDefined () const				{ return List.LargestDefined (); };
inline void ev_AWF_array::Zap (int ind)						{ List.Zap (ind); };
inline void ev_AWF_array::Zap ()						{ List.Zap (); };
inline void ev_AWF_array::PreSize (int ind) 					{ List.PreSize (ind); };

/* ***************************************************************************** */
#else				/* #if TPA */
/* ***************************************************************************** */

#include <BaseSharedObject.hxx>

class evs_DSArray;
class evs_DCArray;
class evs_DSSegArray;

enum EVs_DPROCacheStatus {
    EVs_DPROCacheClean,
    EVs_DPROCacheDataOnly,
    EVs_DPROCacheNewPins,
    EVs_DPROCacheDirty
};

enum EVs_DPROType {
    EVs_DPRO_SEND,
    EVs_DPRO_CAPTURE,
    EVs_DPRO_ALL,
    EVs_DSP_SEND_DATA,
    EVs_DPRO_UNKNOWN
};

class evs_DPROSupport : public BaseSharedObject {
    public:
	evs_DPROSupport (EVs_DPROType);
	~evs_DPROSupport ();

	EVs_DPROType GetType () const;
	evs_DSArray *GetSendObj ();
	const evs_DSArray *GetSendObj () const;
	evs_DSSegArray *GetDSSegObj ();
	const evs_DSSegArray *GetDSSegObj () const;
	evs_DCArray *GetCaptureObj ();
	const evs_DCArray *GetCaptureObj () const;
    private:
	EVs_DPROType Type;

	evs_DPROSupport ();
	evs_DPROSupport (const evs_DPROSupport &);
	evs_DPROSupport &operator=(const evs_DPROSupport &);
};

/* ***************************************************************************** */

class evs_DSArray : public evs_DPROSupport {
    public:
	evs_DSArray (BaseSharedObject &cpm_pat, int loc, ev_ActionHandle handle);
	~evs_DSArray ();

	int NumActions () const;

	int AddAction (const evs_digital_send_cache &action);
	EVs_DPROCacheStatus CheckAction (const evs_digital_send_cache &action) const;

	evs_digital_send_cache *operator[](int ii);
	const evs_digital_send_cache *operator[](int ii) const;

	int GetCpmOffset () const;
#if defined(PHASE_EXEC_LIB)
	void Execute (int StrobePatternPgid, int ClockPatternPgid);
#endif
	boolean Execute (evs_digital_send_cache &);
	int NumVecs () const;
	int RecalcVecs ();
	void ReleasePattern ();

	boolean CheckSendPinUsage () const;		/* Check that even odd pin usage is valid */

	void DebugDump (FILE *fp = stdout, int indent = 0) const;
	friend class EVe_DigitalSend;		/* we're going to make it easy for the ETIC */
    private:
	int Pid;		/* Pattern Id of the send pattern only */
	int VecSize;		/* Should be the largest amount of locations needed for the set */
	PatternLVPtr  CpmPat;	/* Pointer back to PatternLV */
	int CpmOffset;		/* Offset into CPM pattern */
	ev_ActionHandle Id;	/* Back pointer to lookup array */
	evs_digital_send_cacheArray Arr;	/* Array of cached evs_digital_send_cache classes */
};

/* ***************************************************************************** */

class evs_DCArray : public evs_DPROSupport {
    public:
        evs_DCArray (BaseSharedObject &cpm_pat, int loc, ev_ActionHandle handle);
        ~evs_DCArray ();
 
        int NumActions () const;
 
        boolean AddAction (const evs_digital_capture_cache &action);
        EVs_DPROCacheStatus CheckAction (const evs_digital_capture_cache &action) const;


        evs_digital_capture_cache *operator[](int ii);
        const evs_digital_capture_cache *operator[](int ii) const;
        int GetCpmOffset () const;

#if defined(PHASE_EXEC_LIB)
        void Execute ();
#endif
 
        void DebugDump (FILE *fp = stdout, int indent = 0) const;
    private:
        PatternLVPtr CpmPat;      /* Pointer back to PatternLV */
        int CpmOffset;          /* Offset into CPM pattern */
        ev_ActionHandle Id;     /* Back pointer to lookup array */
        evs_digital_capture_cacheArray Arr;       /* Array of cached evs_digital_send_cache classes */
};

/* ***************************************************************************** */

class evs_DSSegArray : public evs_DPROSupport {

    public:
	evs_DSSegArray ( const char *segName, int vsegid );
	~evs_DSSegArray ();

	int NumDataSets () const;

	int AddDataSet (const evs_digital_send_data  &dataSet);
	int CheckDataSet (const evs_digital_send_data  &dataSet, boolean checkDups = TRUE ) const;

	evs_digital_send_data  *operator[](int ii);
	const evs_digital_send_data  *operator[](int ii) const;

	void SetPid ( int pid ) { Pid = pid; }
	int GetPid () const;
	const char *GetName () const;
	PatternLV *GetCpmPat () const;
	boolean Execute ( evs_digital_send_data  &, int &pid, int&dpmAddr, int&dpmLgth );
	void SetDpmAddr( int dpmAddr ) { DpmAddr = dpmAddr; }
	void SetDpmLgth( int dpmLgth ) { DpmLgth = dpmLgth; }
	void SetVsegid ( int vsegid  ) { Vsegid  = vsegid; }
	int GetDpmAddr() const  { return  DpmAddr; }
	int GetDpmLgth() const  { return  DpmLgth; }
	int GetVsegid()  const  { return  Vsegid;  }
	void ReleasePattern ();


	void DebugDump (FILE *fp = stdout, int indent = 0) const;
	friend class EVe_DigitalSendData;		/* we're going to make it easy for the ETIC */

    private:
	int Vsegid;		/* vsegid for this cache */
	char *Name;		/* name of the data segment */
	int Pid;		/* Pattern Id of the send pattern only */
	int DpmAddr;		/* starting location in DPM for the set */
	int DpmLgth;		/* Should be the largest amount of locations needed for the set */
	ev_ActionHandle Id;	/* Back pointer to lookup array */
	evs_digital_send_dataArray DataList;	/* Array of evs_digital_send_data classes */
};

/* ***************************************************************************** */

boolean ev_Submit_DigitalSend (PatternLV &pat, int offset, evs_digital_send_cache &cache);
boolean ev_Submit_DigitalCapture (PatternLV &pat, int offset, evs_digital_capture_cache &cache);
boolean ev_Submit_UserCalc (const EV_Pgid &pins, const char *calc);
boolean ev_Submit_DigitalSendData (const char *segmentName, evs_digital_send_data &data );

evs_DSArray    *ev_FindDigitalSend     (PatternLV &pat, int offset);
evs_DSSegArray *ev_FindDigitalSendData ( char *segmentName );
evs_DCArray    *ev_FindDigitalCapture  (PatternLV &pat, int offset);

void    ev_DeleteDigitalSend (ev_ActionHandle);
void    ev_DeleteDigitalCapture (ev_ActionHandle);
void    ev_ClearDSPMem (PatternLV &pat, int cpgid_index);
void    ev_ExecDSPLoad (PatternLV &pat, int cpgid_index, EVs_DPROType LType = EVs_DPRO_ALL);
void    ev_DeleteDSP (ev_ActionHandle);

int ev_AllocThreadHandle (EVP_PatternExec &exec);
void ev_DeallocThreadHandle (EVP_PatternExec &exec);

#endif				/* #if TPA */

#include <PinAttr.hxx>

class evRegSupport {
public:
 static int *reg_range_lookup_table;
 static int GetRegisterRangeStart (reg_names, int);
 static int GetRegisterRangeStart (reg_names, evAttrFlags);
  evRegSupport ();
  ~evRegSupport ();
};

//extern int GetRegisterRangeStart (reg_names, int);

struct struct_range_bounds {
    int begin;
    int end;
};

struct struct_reg_range_bounds_array {
    struct_range_bounds range_bounds[evAttr_PECAttr_Last+1];
};

#endif				/* #ifndef STSUPPORT_HXX */

