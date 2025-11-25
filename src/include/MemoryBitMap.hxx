#if !defined(MEMORY_BITMAP_HXX)
#define MEMORY_BITMAP_HXX
 
#include <tr_typedefs.h>
#include <dev/VirtArray.h>
#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

#if !defined(TPA)
#include <symtab.hxx>
#include <FlatArray.hxx>
#include <sm_chrptr.hxx>
#include <MemoryDescriptor.hxx>
#endif
 
class EVf_FlexToc;

#define EV_BIT_MAP_CACHE_LIMIT (4096*1024)
#define EV_ROW_COL_THRESHOLD (2)
#define EV_NUM_CACHES	1024		/* Must be a power of 2 */

// May17,04 When increasing elements in enum please update corresponding bit-fields as well.

enum EV_MemoryFailType {
	EV_Unclassified,	// Unknown fail type.
	EV_HardFail,		// Consistent stuck-at fail.
	EV_SoftFail,		// Intermmitent fail.
	EV_OneFail,		// Stuck at 1.
	EV_ZeroFail		// Stuck at 0.
};
			
enum EV_FailHeader {
        EV_Sparse,
        EV_RowCol
};

enum EV_FailRecordStatus {
	EV_XAddress,
	EV_YAddress
};

enum EV_BitMapCollection {
	EVM_Reset,
	EVM_Accumulate,
	EVM_Mask,
	EVM_NoBitMap
};

enum EV_BitMapDataConfig {
	EVM_FullDataBit,
	EVM_XDataBit,
	EVM_YDataBit
};

enum EV_BitMapSortRule {
	EVM_MostFails,		/* sort by most failing on both row and column */
	EVM_RowOnly,		/* sort Row failures by most failing */
	EVM_ColOnly,		/* sort Column failures by most failing */
	EVM_RowThenCol,		/* sort Row failures then follow with Column failures */
	EVM_ColThenRow,		/* sort Column failures then follow with Row failures */
	EVM_NoSort		/* used to just get the fail data */
};

enum EV_MemoryResults {
 	EVM_PassingMem,		/* no memory failures detected */
	EVM_FailingMem,		/* some failures, no classification */
	EVM_RepairableMem,	/* some failures, but repair solution was found */
	EVM_NonRepariableMem,	/* some failures, but no repair solution was found */
	EVM_DeadMemory,		/* no passing cells in memory */
	EVM_MemNotSolved,	/* solution has not been executed yet */
	EVM_MaxMemoryResult
};

enum EV_BitMapFlipRule {	/* Used to define manipulation of bit map copying */
	EVM_NoFlipping,		/* default */
	EVM_FlipHorizontal,	/* Left to right flip */
	EVM_FlipVertical,	/* Top to bottom flip */
	EVM_FullFlip,		/* Flip both horizontal and vertical */
	EVM_MaxFlipRule
};

enum EV_BitMapRotateRule {	/* Used to define mainpulation of bit map copying */
	EVM_NoRotation,		/* default */
	EVM_Rotate90,		/* 90 degrees right */
	EVM_Rotate180,		/* 180 degrees, same as Full flip in operation */
	EVM_Rotate270,		/* 270 degrees right or 90 left */
	EVM_MaxRotateRule
};

enum evM_BitMapStat {
  	EVM_NoStatus 	= 0x0,
	EVM_IsGlobal	= 0x1,
	EVM_GlobalDirty	= 0x2
};

#if !defined(TPA)
const char *EV_BitMapFlipRuleToName (EV_BitMapFlipRule rule);
const char *EV_BitMapRotateRuleToName (EV_BitMapRotateRule rule);
#endif

/*
 * These are the structures that are stored into SparseFails and RowColFails FlatArrays.
 */
const unsigned32 MEM_NOT_USED = 0xFFFFFFFF;

/* ***************************************************************************** */

enum EVM_FlmyInfoConfig {
    EVM_LogSparse,
    EVM_LogSparseZ,
    EVM_Log16_16_16,
    EVM_Log16_10_10,
    EVM_Log10_16_16,
    EVM_PhySparse,
    EVM_Phy26_6_6,
    EVM_Phy24_8_8,
    EVM_Phy20_12_12,
    EVM_Phy16_16_16,
    EVM_Phy12_20_20,
    EVM_Phy8_24_24,
    EVM_Phy6_26_26
};

enum EVM_FailsSortSelection {
    EVM_FailSortDefault 	= 0,
    EVM_XDominantFailSort,
    EVM_YDominantFailSort
};

union EV_FlogFailData {
    unsigned32 Word[2];
    
// May17,04 When changing bit fields. Please make sure there are enough fields for all the elements in the enum.        

    struct {			/* Logical Sparse view */ 
      BITFIELD8 (
	unsigned32 XAddr	: 16,
	unsigned32 YAddr	: 16,
	unsigned32 ZAddr	: 8,
	unsigned32 Spare1	: 8,
	unsigned32 DAddr	: 10,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } p0;
    struct {			/* Logical Sparse view with Z */
      BITFIELD8(
	unsigned32 XAddr	: 16,
	unsigned32 YAddr	: 16,
	unsigned32 ZAddr	: 8,
	unsigned32 Spare1	: 8,
	unsigned32 DAddr	: 10,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } p0z;
    struct {			/* Logical Stuck view1 */
      BITFIELD7 (
	unsigned32 From		: 16,
	unsigned32 Ref		: 16,
	unsigned32 To		: 16,
	unsigned32 DAddr	: 10,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } p1;
    struct {			/* Logical Stuck view2 */
      BITFIELD9 (
	unsigned32 From		: 10,
	unsigned32 ZAddr	: 8,
	unsigned32 To		: 10,
	unsigned32 Spare2	: 4,
	unsigned32 Ref		: 16,
	unsigned32 DAddr	: 10,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } p2;
    struct {			/* Logical Stuck view3 */
      BITFIELD8 (
	unsigned32 From		: 16,
	unsigned32 Ref		: 10,
	unsigned32 ZAddr	: 6,
	unsigned32 To		: 16,
	unsigned32 DAddr	: 10,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } p3;
    struct {			/* Physical Sparse */
      BITFIELD6 (
	unsigned32 XAddr	: 26,
	unsigned32 Spare1	: 6,
	unsigned32 YAddr	: 26,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } t0;
    struct {			/* Physical Stuck view1 */
      BITFIELD7 (
	unsigned32 From		: 6,
	unsigned32 Ref		: 26,
	unsigned32 To		: 6,
	unsigned32 Spare1	: 20,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } t1;
    struct {			/* Physical Stuck view2 */
      BITFIELD7 (
	unsigned32 From		: 8,
	unsigned32 Ref		: 24,
	unsigned32 To		: 8,
	unsigned32 Spare1	: 18,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } t2;
    struct {			/* Physical Stuck view3 */
      BITFIELD7 (
	unsigned32 From		: 12,
	unsigned32 Ref		: 20,
	unsigned32 To		: 12,
	unsigned32 Spare1	: 14,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } t3;
    struct {			/* Physical Stuck view4 */
      BITFIELD7 (
	unsigned32 From		: 16,
	unsigned32 Ref		: 16,
	unsigned32 To		: 16,
	unsigned32 Spare1	: 10,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } t4;
    struct {			/* Physical Stuck view5 */
      BITFIELD7 (
	unsigned32 From		: 20,
	unsigned32 Ref		: 12,
	unsigned32 To		: 20,
	unsigned32 Spare1	: 6,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } t5;
    struct {			/* Physical Stuck view6 */
      BITFIELD7 (
	unsigned32 From		: 24,
	unsigned32 Ref		: 8,
	unsigned32 To		: 24,
	unsigned32 Spare1	: 2,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } t6;
    struct {			/* Physical Stuck view7 */
      BITFIELD6 (
	unsigned32 From		: 26,
	unsigned32 Ref		: 6,
	unsigned32 To		: 26,
	EV_FailRecordStatus St	: 1,
	EVM_FlmyInfoConfig Conf	: 4,
	unsigned int Valid		: 1
	)
    } t7;

    void Init ();				/* Reset to all zeros, sparse logical, non valid */
    void SetConfig (EVM_FlmyInfoConfig conf);
    EVM_FlmyInfoConfig GetConfig () const;
    void SetValid (boolean valid);
    boolean Valid () const;
    boolean IsPhysical () const;
    EV_FailHeader GetHeader () const;
    void SetStatus (EV_FailRecordStatus);
    EV_FailRecordStatus GetStatus () const;
    boolean ZValid () const;

#if !defined(TPA)
    static EVM_FlmyInfoConfig CalcConfig (const evM_AddressPack &, EVM_FlmyInfoConfig &lconf, EVM_FlmyInfoConfig &pconf);
    static EVM_FlmyInfoConfig CalcLogConfig (int xsize, int ysize);
    static EVM_FlmyInfoConfig CalcLogConfig (int xsize, int ysize, int zsize);
    static EVM_FlmyInfoConfig CalcPhyConfig (int rsize, int csize);
#endif
};
inline void EV_FlogFailData::Init ()					{ Word[0] = Word[1] = 0; };
inline void EV_FlogFailData::SetConfig (EVM_FlmyInfoConfig conf)	{ p0.Conf = conf; p0.Valid = TRUE; };
inline EVM_FlmyInfoConfig EV_FlogFailData::GetConfig () const		{ return p0.Conf; };
inline void EV_FlogFailData::SetValid (boolean valid)			{ p0.Valid = valid; };
inline boolean EV_FlogFailData::Valid () const				{ return p0.Valid; };
inline boolean EV_FlogFailData::IsPhysical () const
	{ return (p0.Conf < EVM_PhySparse) ? FALSE : TRUE; };
inline void EV_FlogFailData::SetStatus (EV_FailRecordStatus st)		{ p0.St = st; };
inline EV_FailRecordStatus EV_FlogFailData::GetStatus () const		{ return p0.St; };

/* ***************************************************************************** */

class EV_SparseFail {
    public:
    	void Init ();				/* Reset to all zeros, sparse logical, non valid */
	void Reset ();				/* Reset to all zeros except keep the config */
    	void SetConfig (EVM_FlmyInfoConfig conf);	/* Storage configuration */
    	EVM_FlmyInfoConfig GetConfig () const;
    	unsigned32 GetData () const;

	/* Sparse failure support */

		/* Logical */
    	unsigned32 GetXAddr () const;
    	unsigned32 GetYAddr () const;
    	unsigned32 GetZAddr () const;
						/* Fast assignment methods */
    	void Set (int xaddr, int yaddr, int dnum);	
    	void Set (int xaddr, int yaddr, int zaddr, int dnum);
						/* won't force type */
    	void SetFields (int xaddr, int yaddr, int zaddr, int dnum);

		/* Physical */
    	unsigned32 GetRAddr () const;
    	unsigned32 GetCAddr () const;
						/* Fast assignment method */
    	void Set (int row, int col);

    	EV_FailHeader GetHeader () const;
    	void Print () const;
		/* String formatting routine. Will return one of the following:
		   Sparse:	X#:Y#:D# or
		   		X#:Y#:Z#:D# or
				R#:C#
		   Invalid:	??:??:??  */
    	const char *Id () const;
    	boolean Valid () const;
	int NumFails () const;
	boolean IsPhysical () const;
        boolean ZValid() const { return Data.ZValid(); }
    private:
	EV_FlogFailData Data;
};

class EV_RowColFail {
    public:
    	void SetConfig (EVM_FlmyInfoConfig conf);	/* Storage configuration */
    	EVM_FlmyInfoConfig GetConfig () const;
    	unsigned32 GetData () const;
    	EV_FailRecordStatus GetStatusA () const;
    	unsigned32 GetAAddr () const;
    	unsigned32 GetBAddrFrom () const;
    	unsigned32 GetBAddrTo () const;
    	unsigned32 GetZAddr () const;

						/* Fast assignment methods */
    	void Set (EV_FailRecordStatus stat, int aaddr, int bfrom, int bto, int zaddr, int dnum);
    	void Set (EV_FailRecordStatus stat, int aaddr, int bfrom, int bto, int dnum);
    	void Set (EV_FailRecordStatus stat, int aaddr, int bfrom, int bto);


    	EV_FailHeader GetHeader () const;
    	void Print () const;
		/* String formatting routine. Will return one of the following:
		   Stuck:	X#:Y#-Y#:D# or
				Y#:X#-X#:D# or
				X#:Y#-Y#:Z#:D# or
				Y#:X#-X#:Z#:D# or
				R#:C#-C# or
				C#:R#-R#
		   Invalid:	??:??:??  */
    	const char *Id () const;
    	boolean Valid () const;
	int NumFails () const;
	boolean IsPhysical () const;
        boolean ZValid() const { return Data.ZValid(); }
    private:
	EV_FlogFailData Data;
};

union EV_FlmyInfo {
	unsigned32 word[2];
	EV_SparseFail SparseFail;
	EV_RowColFail RowColFail;

	void Init ();
    	void SetConfig (EVM_FlmyInfoConfig conf);	/* Storage configuration */
    	EVM_FlmyInfoConfig GetConfig () const;
	void Print () const;
		/* String formatting routine. Will return one of the following:
		   Sparse:	X#:Y#:D# or
				R#:C#
		   Stuck:	X#:Y#-Y#:D# or
				Y#:X#-X#:D# or
				R#:C#-C# or
				C#:R#-R#
		   Invalid:	??:??:??  */
	const char *Id () const;
		/* String setting routine. Should follow Id formatting. Will return
		   TRUE if syntax if valid. */
	boolean Set (const char *str);
	boolean Valid () const;
	int NumFails () const;
	boolean IsPhysical () const;

	EV_FlmyInfo &operator = (const EV_FlmyInfo &other);
	boolean operator == (const EV_FlmyInfo &other) const;
	boolean operator != (const EV_FlmyInfo &other) const;
    	void SetFields (const EV_FlmyInfo &);
};
inline EV_FlmyInfo &EV_FlmyInfo::operator = (const EV_FlmyInfo &other)
{
    word[0] = other.word[0]; word[1] = other.word[1];
    return *this;
}

inline boolean EV_FlmyInfo::operator == (const EV_FlmyInfo &other) const
{
    return ((word[0] == other.word[0]) && (word[1] == other.word[1])) ? TRUE : FALSE;
}

inline boolean EV_FlmyInfo::operator != (const EV_FlmyInfo &other) const
{
    return ((word[0] != other.word[0]) || (word[1] != other.word[1])) ? TRUE : FALSE;
}

/* ***************************************************************************** */

class  EV_VMFlmyInfoArray {
    public:
	EV_VMFlmyInfoArray (int resize = 1);
	EV_VMFlmyInfoArray (const EV_FlmyInfo &def);
	EV_VMFlmyInfoArray (EVM_FlmyInfoConfig conf);
	EV_VMFlmyInfoArray (const EV_VMFlmyInfoArray &);
	~EV_VMFlmyInfoArray ();

	EV_VMFlmyInfoArray &operator = (const EV_VMFlmyInfoArray &);
	EV_FlmyInfo &operator[] (int which);
	const EV_FlmyInfo &operator[] (int which) const;

	int LargestDefined () const;
	int NumFails () const;
	int Find(const EV_FlmyInfo &) const;

	EV_FlmyInfo *GetArray ();
	void PreSize (int which);

	void SetDefault (const EV_FlmyInfo &);
	void SetDefault (EVM_FlmyInfoConfig conf);

	void Zap ();
	void Reset ();
    private:
	EV_FlmyInfo *Data;
	unsigned32 NData;
	EV_FlmyInfo Default;
	
	void Resize (int new_size);
};

union EV_SortFailRec {
    	unsigned32 words[2];
	struct {
	    BITFIELD3(
		unsigned int Valid			: 1,
		EV_FailRecordStatus Type	: 3,
		unsigned32 Elem			: 28
		)
	    BITFIELD1(
		unsigned32 NFails		: 32
	    )
	} F;
	struct {
	    BITFIELD2(
		unsigned int Valid			: 1,
		unsigned32 Sort			: 31
	    )
	    BITFIELD1(
		unsigned32 NFails		: 32
	    )
	} S;

	void Set (EV_FailRecordStatus type, unsigned32 elem, unsigned32 fails);
	void Init ();
};
inline void EV_SortFailRec::Set (EV_FailRecordStatus type, unsigned32 elem, unsigned32 fails)
{
    F.Type = type;
    F.Elem = elem;
    F.NFails = fails;
    F.Valid = TRUE;
}
inline void EV_SortFailRec::Init ()
{
    words[0] = words[1] = 0;
}

union EV_FailInfoRec {
	unsigned32 word;
	struct {
	    BITFIELD3(
		EV_FailRecordStatus Type	: 1,
		unsigned32 Elem			: 16,
		unsigned32 NFails		: 15
	    )
	} D;
	struct {
	    BITFIELD2(
		unsigned32 Sort			: 17,
		unsigned32 NFails		: 15
	    )
	} C;
};

#if !defined(TPA)

class ev_MemCacheData;		/* forward reference */
class ev_MemCacheAxis;		/* forward reference */

class ev_MemDNumber {
    public:
	ev_MemDNumber() : DNum(0), ZNum(0), ZV(FALSE), Dirty(FALSE)				{ };
	ev_MemDNumber(const ev_MemDNumber &fr) : DNum(fr.DNum), ZNum(fr.ZNum), ZV(fr.ZV)	{ };
	~ev_MemDNumber()									{ };

	ev_MemDNumber &operator = (const ev_MemDNumber &fr)
						{ DNum = fr.DNum; ZNum = fr.ZNum; ZV = fr.ZV; return *this; };

	int32 GetD() const			{ return DNum; };
	int32 GetZ() const			{ return (ZV) ? (int32)ZNum : -1; };
    	void Set(int dnum, int znum = -1)	
	{ 
	    DNum = dnum; 
	    if (znum < 0) {
		ZNum = 0;
		ZV = FALSE;
	    }
	    else {
		ZNum = znum;
		ZV = TRUE;
	    }
	};
    	boolean ZValid() const			{ return ZV; }

	boolean IsDirty() const			{ return Dirty; };
	void SetDirty()				{ Dirty = TRUE; };
	void SetClean()				{ Dirty = FALSE; };
    private:
	BITFIELD4(
    	    unsigned int DNum : 16,
    	    unsigned int ZNum : 14,
	    unsigned int ZV    : 1,
	    unsigned int Dirty : 1
	)
};

class ev_MemDConfig {
    public:
	ev_MemDConfig(int numd = 0, int numz = 0)		{ Config(numd, numz); };
	ev_MemDConfig(const ev_MemDConfig &fr)			{ Word = fr.Word; };
	~ev_MemDConfig()					{ Word = 0; };

	ev_MemDConfig &operator = (const ev_MemDConfig &fr)	{ Word = fr.Word; return *this; };
	operator int () const					{ return Bits.NumBits; };

	void Config(int numd, int numz = 0);

	unsigned32 GetBitNum(int dnum, int znum) const		{ return (dnum * (1 << Bits.NumZ)) + znum; };
	ev_MemDNumber GetDNumber (int bit_num) const;
	unsigned32 GetNumData() const				{ return Bits.NumD; };
	unsigned32 GetNumZ() const				{ return Bits.NumZ; };
	unsigned32 GetNumBits() const				{ return Bits.NumBits; };

	void Zap()						{ Word = 0; };
	struct _Bits_{
		BITFIELD3(
		    unsigned int NumD		: 11,
		    unsigned int NumZ		: 5,
		    unsigned int NumBits	: 16
		)
	};
    private:
	union {
	    int32 Word;
	    _Bits_ Bits;
	};
};

class ev_MemCacheElement {
    public:
	ev_MemCacheElement ();
	ev_MemCacheElement (const ev_MemCacheElement &);
	~ev_MemCacheElement ();

	ev_MemCacheElement &operator = (const ev_MemCacheElement &);

	int NumFails () const;
	unsigned32 GetWord (int) const;

	friend class ev_MemCacheAxis;
	friend class ev_MemCacheData;
    private:
	ev_MemCacheData *Data;
	EV_FailRecordStatus XY;
	int Elem;

	void Config(ev_MemCacheData *parent, EV_FailRecordStatus xy, int elem);
};

class ev_MemCacheAxis {
    public:
	ev_MemCacheAxis ();
	ev_MemCacheAxis (const ev_MemCacheAxis &);
	~ev_MemCacheAxis ();

	ev_MemCacheAxis &operator = (const ev_MemCacheAxis &);


	/* ***************************************************************************** */
	/* User support methods */
	/* ***************************************************************************** */
		/* Will return the specified Element data if valid or will return NULL. */
	ev_MemCacheElement *GetElem (int elem);

	friend class ev_MemCacheElement;
	friend class ev_MemCacheData;
    private:
	ev_MemCacheData *Data;
	EV_FailRecordStatus XY;

	void Config(ev_MemCacheData *parent, EV_FailRecordStatus xy);
};

/* ***************************************************************************** */
/* The ev_MemCacheBaseData absract class is the base class for:
	ev_MemCacheData  - Full size data class
	ev_MemCacheXData - Only X perspective version of the data
	ev_MemCacheYData - Only X perspective version of the data
There is a virtual method layer provided by the ev_MemCacheBaseData that provides
the main services. If the BitMap has any axis that is greater than 4096 addresses,
the logical versions of the data will be created with either the X or Y version.
This is done to preserve virtual memory. The Physical data bit and the Work data
bit will always be the full version. */

class ev_MemCacheBaseData {
    public:
	ev_MemCacheBaseData(EV_BitMapDataConfig cfg);
	virtual ~ev_MemCacheBaseData();

		/* Will return the total number of bit fails on this data bit */
	unsigned32 NumFails () const		{ return NFails; };

	boolean IsDirty() const			{ return DNum.IsDirty(); };
	void SetClean()				{ DNum.SetClean(); };
	EV_BitMapDataConfig GetConfig() const	{ return Cfg; };

	virtual int AccumFails(const ev_MemCacheBaseData &) = 0;
	virtual boolean AddFail (int Xloc, int Yloc) = 0;
	virtual void Reset () = 0;
	virtual void Config (int numx, int numy, int numd, ev_MemDNumber dnum) = 0;
	virtual void Config (int numx, int numy, int numd, int dnum) = 0;
	virtual int MemoryUsed () const = 0;
	virtual void Zap() = 0;
    	virtual int32 FetchFails (int32 start_index, int32 max_entries_to_fetch, VIntArray &XArr, VIntArray &YArr, 
				VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection SortSelection) const = 0;
    	virtual int32 FetchFails (int32 start_index, int32 max_entries_to_fetch, VIntArray &RowArr, 
				VIntArray &ColArr, EVM_FailsSortSelection SortSelection) const = 0;
	virtual boolean RemoveFail (int Xloc, int Yloc) = 0;
        virtual int NumXWords () const = 0;
        virtual unsigned32 GetXWord (int num) const = 0;
        virtual int NumYWords () const = 0;
        virtual unsigned32 GetYWord (int num) const = 0;

    protected:
	ev_MemDNumber DNum;			/* this data and Z address bit number */
	unsigned32 NFails;
	unsigned32 NWords;			/* number of 32 bit words in Data arrays */
    private:
	EV_BitMapDataConfig Cfg;

	ev_MemCacheBaseData();
	ev_MemCacheBaseData(const ev_MemCacheBaseData &);
	ev_MemCacheBaseData &operator = (const ev_MemCacheBaseData &);
};

/* ***************************************************************************** */

class ev_MemCacheXData : public ev_MemCacheBaseData {
    public:
	ev_MemCacheXData();
	virtual ~ev_MemCacheXData();

	virtual int AccumFails(const ev_MemCacheBaseData &);
	virtual boolean AddFail (int Xloc, int Yloc);
	virtual void Reset ();
	virtual void Config (int numx, int numy, int numd, ev_MemDNumber dnum);
	virtual void Config (int numx, int numy, int numd, int dnum);
	virtual int MemoryUsed () const;
	virtual void Zap();
    	virtual int32 FetchFails (int32 start_index, int32 max_entries_to_fetch, VIntArray &XArr, VIntArray &YArr, 
				VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection SortSelection) const;
    	virtual int32 FetchFails (int32 start_index, int32 max_entries_to_fetch, VIntArray &RowArr, 
				VIntArray &ColArr, EVM_FailsSortSelection SortSelection) const;
	virtual boolean RemoveFail (int Xloc, int Yloc);
        virtual int NumXWords () const 				{ return NWords; }
        virtual unsigned32 GetXWord (int num) const;
        virtual int NumYWords () const 				{ return 0; }
        virtual unsigned32 GetYWord (int) const 		{ return 0; }

	int AccumulateFails(const ev_MemCacheXData &);	/* used for accumulate function */

	friend class ev_MemCacheData;
    private:
		/* effective Axis and elements for X or row */
	unsigned32 NumX;			/* number of row or X values */
	unsigned32 NumY;			/* number of column or Y values */
	unsigned32 *XData;			/* Block of memory for the X perspective 2D array */
	unsigned32 *XCnt;			/* Fail counts for X */
	unsigned32 NXF;				/* number of X elements in XFList */
	unsigned32 *XFList;			/* X fail list */

	int32 FetchXFails(int32 start, int32 max, VIntArray &XArr, VIntArray &YArr) const;
	ev_MemCacheXData(const ev_MemCacheXData &);
	ev_MemCacheXData &operator = (const ev_MemCacheXData &);
};

/* ***************************************************************************** */

class ev_MemCacheYData : public ev_MemCacheBaseData {
    public:
	ev_MemCacheYData();
	virtual ~ev_MemCacheYData();

	virtual int AccumFails(const ev_MemCacheBaseData &);
	virtual boolean AddFail (int Xloc, int Yloc);
	virtual void Reset ();
	virtual void Config (int numx, int numy, int numd, ev_MemDNumber dnum);
	virtual void Config (int numx, int numy, int numd, int dnum);
	virtual int MemoryUsed () const;
	virtual void Zap();
    	virtual int32 FetchFails (int32 start_index, int32 max_entries_to_fetch, VIntArray &XArr, VIntArray &YArr, 
				VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection SortSelection) const;
    	virtual int32 FetchFails (int32 start_index, int32 max_entries_to_fetch, VIntArray &RowArr, 
				VIntArray &ColArr, EVM_FailsSortSelection SortSelection) const;
	virtual boolean RemoveFail (int Xloc, int Yloc);
        virtual int NumXWords () const 				{ return 0; }
        virtual unsigned32 GetXWord (int) const			{ return 0; }
        virtual int NumYWords () const				{ return NWords; }
        virtual unsigned32 GetYWord (int num) const;

	int AccumulateFails(const ev_MemCacheYData &);	/* used for accumulate function */

	friend class ev_MemCacheData;
    private:
		/* effective Axis and elements for Y or column */
	unsigned32 NumX;			/* number of row or X values */
	unsigned32 NumY;			/* number of column or Y values */
	unsigned32 *YData;			/* Block of memory for the Y perspective 2D array */
	unsigned32 *YCnt;			/* Fail counts for Y */
	unsigned32 NYF;				/* number of X elements in XFList */
	unsigned32 *YFList;			/* Y fail list */

	int32 FetchYFails(int32 start, int32 max, VIntArray &XArr, VIntArray &YArr) const;
	ev_MemCacheYData(const ev_MemCacheYData &);
	ev_MemCacheYData &operator = (const ev_MemCacheYData &);
};

/* ***************************************************************************** */

class ev_MemCacheData : public ev_MemCacheBaseData {
    public:
	ev_MemCacheData ();
	ev_MemCacheData (const ev_MemCacheData &);
	~ev_MemCacheData ();

	ev_MemCacheData &operator = (const ev_MemCacheData &);
	void CopyWorkingData(const ev_MemCacheBaseData &);

	virtual int AccumFails(const ev_MemCacheBaseData &);
	int AccumulateFails(const ev_MemCacheData &);	/* used for accumulate function */

	virtual boolean AddFail (int Xloc, int Yloc);		/* Returns TRUE if new fail */
	virtual void Reset ();

	int ProcessStuckFails (EV_VMFlmyInfoArray &RowCol, int num);
	int ProcessSparseFails (EV_VMFlmyInfoArray &Sparse, int num);
	virtual void Config (int numx, int numy, int numd, ev_MemDNumber dnum);
	virtual void Config (int numx, int numy, int numd, int dnum);

	virtual int MemoryUsed () const;
	virtual void Zap();						/* Will clear all the memory */

	boolean BuildOtherAxis()		{ return FALSE; }
        boolean CondenseOtherAxis()		{ return FALSE; }

    		/* Get the fails from one of the Axis objects based on SortSelection. */
    	virtual int32 FetchFails (int32 start_index, int32 max_entries_to_fetch, VIntArray &XArr, VIntArray &YArr, 
					VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection SortSelection) const;
    	virtual int32 FetchFails (int32 start_index, int32 max_entries_to_fetch, VIntArray &RowArr, 
					VIntArray &ColArr, EVM_FailsSortSelection SortSelection) const;

	/* ***************************************************************************** */
	/* User support methods */
	/* ***************************************************************************** */

		/* Will return the specified element within the axis defined by type. If
		   either the type or the elem are not valid, routine will return NULL. */
	ev_MemCacheElement *GetElement (EV_FailRecordStatus type, int elem);

		/* Will remove a specific failure. */
	virtual boolean RemoveFail (int Xloc, int Yloc);
		/* Will remove all failures in a specific row or column. */
	int RemoveFails (EV_FailRecordStatus type, int elem);

		/* Will return a specific Axis data structure */
	ev_MemCacheAxis *GetAxis (EV_FailRecordStatus type);

		/* Will return total number of 32 bit words from the X (row) axis perspective */
        virtual int NumXWords () const			{ return NWords; };
		/* Will get the 32 bit word for the specified index on the X axis */
        virtual unsigned32 GetXWord (int num) const;

		/* Will return total number of 32 bit words from the Y (column) axis perspective */
        virtual int NumYWords () const			{ return NWords; };
		/* Will get the 32 bit word for the specified index on the Y axis */
        virtual unsigned32 GetYWord (int num) const;

	friend class ev_MemCacheElement;
	friend class ev_MemCacheAxis;
    private:
		/* effective Axis and elements for X or row */
	unsigned32 NumX;			/* number of row or X values */
	unsigned32 *XData;			/* Block of memory for the X perspective 2D array */
	unsigned32 *XCnt;			/* Fail counts for X */
	unsigned32 NXF;				/* number of X elements in XFList */
	unsigned32 *XFList;			/* X fail list */
		/* effective Axis and elements for Y or column */
	unsigned32 NumY;			/* number of column or Y values */
	unsigned32 *YData;			/* Block of memory for the Y perspective 2D array */
	unsigned32 *YCnt;			/* Fail counts for Y */
	unsigned32 NYF;				/* number of X elements in XFList */
	unsigned32 *YFList;			/* Y fail list */

	void CopyWork(const ev_MemCacheData &);
	void CopyWork(const ev_MemCacheXData &);
	void CopyWork(const ev_MemCacheYData &);
	int BuildXFails (EV_SortFailRec *data, int data_size, unsigned32 threshold = 1, int start_at = 0) const;
	int BuildYFails (EV_SortFailRec *data, int data_size, unsigned32 threshold = 1, int start_at = 0) const;
	boolean BuildStuckFailure(EV_FailRecordStatus type, EV_VMFlmyInfoArray &RowCol, int &NStuck, int elem, int zloc, int dnum);
	int ProcessStuckFails(EV_SortFailRec *FData, int nfailing, EV_VMFlmyInfoArray &RowCol, int num);
	int32 FetchXFails(int32 start, int32 max, VIntArray &XArr, VIntArray &YArr) const;
	int32 FetchYFails(int32 start, int32 max, VIntArray &XArr, VIntArray &YArr) const;
	

	static int NextElement;
	static ev_MemCacheElement *ElemCache[EV_NUM_CACHES];
	static ev_MemCacheElement &GetNextElement();
	static int NextAxis;
	static ev_MemCacheAxis *AxisCache[EV_NUM_CACHES];
	static ev_MemCacheAxis &GetNextAxis();
};

/* ***************************************************************************** */

class ev_MemCacheSite {
    public:
	ev_MemCacheSite ();
	ev_MemCacheSite (const ev_MemCacheSite &);
	~ev_MemCacheSite ();

	ev_MemCacheSite &operator = (const ev_MemCacheSite &);

        int AccumulateFails(const ev_MemCacheSite &);   /* used for accumulate function */

	int AddFail (int dnum, int Xloc, int Yloc, const EV_MemoryDescriptor *mdesc = NULL);
	int RemoveFail (int dnum, int Xloc, int Yloc, const EV_MemoryDescriptor *mdesc = NULL);
	int AddFail (int dnum, int Xloc, int Yloc, int Zloc, const EV_MemoryDescriptor *mdesc = NULL);
	void Reset ();

	int NumberFails () const;
        int NumberFails( EV_BitMapViewType view ) const;

        int NumberOfSparseFails() const;
        int NumberOfSparseFails( EV_BitMapViewType view ) const;

        int NumberOfStuckFails() const;
        int NumberOfStuckFails( EV_BitMapViewType view ) const;

	void ProcessFails ();
	void Config (const evM_AddressPack &pack, int numd = 0);
	void Config (const evM_RowColPack &pack);

	int GetNumData () const;

	ev_MemCacheSite *GetPhysicalData ();
	const ev_MemCacheSite *GetPhysicalData () const;
	
	int MemoryUsed () const;
	EVMD_EarlyTermination GetTermStatus () const;

	EV_VMFlmyInfoArray &GetSparseFails () const;
	EV_VMFlmyInfoArray &GetRowColFails () const;

	/* ***************************************************************************** */
	/* User support methods */
	/* ***************************************************************************** */
		/* If dnum is valid, will transfer the results of that data bit to the
		   working data bit (which can be modified by the user) and return a
		   pointer to it. If dnum is invalid, will return NULL. */
	ev_MemCacheData *GetWorkingData (int dnum);

		/* Will return total number of 32 bit words from the X (row) axis perspective */
        int NumXWords (int dnum) const;
		/* Will get the 32 bit word for the specified index on the X axis */
        unsigned32 GetXWord (int dnum, int num) const;

		/* Will return total number of 32 bit words from the Y (column) axis perspective */
        int NumYWords (int dnum) const;
		/* Will get the 32 bit word for the specified index on the Y axis */
        unsigned32 GetYWord (int dnum, int num) const;
    		/* Returns the number of fails stuffed into the arrays to be returned to the user */
    	int32 FetchFails (int32 max_entries_to_fetch, VIntArray &XArr, VIntArray &YArr, VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection SortSelection) const;
    	int32 FetchFails (int32 max_entries_to_fetch, VIntArray &RowArr, VIntArray &ColArr, EVM_FailsSortSelection SortSelection) const;

    private:
	ev_MemCacheBaseData **Data;
	evM_AddressPack Conf;
	EV_VMFlmyInfoArray SparseFails;
	EV_VMFlmyInfoArray RowColFails;
	ev_MemCacheData Work;
	int NumFails;
	ev_MemCacheSite *PhyData;	/* If configured for physical bitmap */
	ev_MemDConfig NumD;
	EVMD_EarlyTermination TermStatus;

	boolean SomeDataDirty() const;
	void LazyProcessFails() const;
	void GenData(EV_BitMapDataConfig, int xb, int yb, int old_nd);
};

class EV_BitMapContainer;

class ev_VMBitMap {
    public:
	ev_VMBitMap ();
	ev_VMBitMap (const ev_VMBitMap &);
	~ev_VMBitMap ();

	ev_VMBitMap &operator = (const ev_VMBitMap &);

        int AccumulateFails(int site, const ev_VMBitMap &);   /* used for accumulate function */
	int AddFail (int site, int dnum, int Xloc, int Yloc);
	int AddFail (int site, int dnum, int Xloc, int Yloc, int Zloc);
	void Reset ();
	int NumberOfFails (int site) const;
        int NumberOfFails( EV_BitMapViewType view, int site ) const;
        int NumberOfSparseFails( EV_BitMapViewType view, int site ) const;
        int NumberOfStuckFails( EV_BitMapViewType view, int site ) const;

    	int32 FetchFails(int site, int32 max_entries_to_fetch, VIntArray &XArr, VIntArray &YArr, VIntArray &ZArr, VIntArray &DArr, EVM_FailsSortSelection SortSelection = EVM_FailSortDefault) const;
    	int32 FetchFails(int site, int32 max_entries_to_fetch, VIntArray &RowArr, VIntArray &ColArr, EVM_FailsSortSelection SortSelection = EVM_FailSortDefault) const;
	void GetConfig (int &nsites, int &dnum, int &numx, int &numy, int &numz) const;

	ev_MemCacheSite *GetSiteData (int site) const;
        ev_MemCacheSite* GetSiteData( EV_BitMapViewType view, int site ) const;

	void ProcessFails ();
	void Config (int nsites, int numx, int numy, int numd, int numz = 0);
	void Config (int nsites, const evM_AddressPack &conf, int numd = 0);
	void Config (int nsites, const EV_BitMapContainer &BM, int numd = 0);
	void Config (int nsites, const evM_RowColPack &pack);

	const EV_MemoryDescriptor *GetDescriptor () const;
	void SetDescriptor (const EV_MemoryDescriptor *md);

	int GetNumData () const;


    private:
	ev_MemCacheSite *Data;
	int NSites;
	evM_AddressPack Conf;		/* contains parameters of number data, address, etc. */
	const EV_MemoryDescriptor *MD;	/* Used to do logical to physical translations */
};

class ev_VMBitMapArray {
    public:
	ev_VMBitMapArray ();
	ev_VMBitMapArray (const ev_VMBitMapArray &);
	~ev_VMBitMapArray ();

	ev_VMBitMapArray &operator = (const ev_VMBitMapArray &);

	ev_VMBitMap &operator [] (int);

    private:
	VIntPtrArray Arr;
};

#if defined(PHASE_EXEC_LIB)
extern ev_VMBitMapArray ev_MemDescBitMaps;	/* global array of VMBitMaps by MemDesciptorId */
#endif


class  EV_FlmyInfoArray : public BaseSharedObject {
    public:
	EV_FlmyInfoArray ();
	EV_FlmyInfoArray (const EV_FlmyInfo &def);
	EV_FlmyInfoArray (EVM_FlmyInfoConfig conf);
	EV_FlmyInfoArray (const EV_FlmyInfoArray &);
	~EV_FlmyInfoArray ();

	EV_FlmyInfoArray &operator = (const EV_FlmyInfoArray &);
	EV_FlmyInfo &operator[] (int which);
	const EV_FlmyInfo &operator[] (int which) const;

	int LargestDefined () const;		/* largest index with non default data in it */
	int GetSize () const;			/* number of eight byte chucks that are allocated */
	int NumArrays () const;			/* number of arrays it takes to store the data */

	void PreSize (int which);

	int StuffArray (EV_FlmyInfo *vmem, int array_size, int start = 0) const;

	int AddFail (const EV_FlmyInfo &Rec);
	void StuffFails (const EV_FlmyInfo *fails, int nfails);

	void SetDefault (const EV_FlmyInfo &);
	void SetDefault (EVM_FlmyInfoConfig conf);
	const EV_FlmyInfo &GetDefault () const;

	void Zap ();
	void Reset ();

	static int BSize ();
	static int BMask ();
	static int BShift ();
    private:
			/* The EV_FlmyInfo class is eight bytes big. So a typical shared memory
			   configuration of 4Mbyte blocks can store about 500K fails. But the
			   extreme sizes of embedded memories goes beyond this number. So this
			   class is designed to break the data into multiple arrays once the
			   data grows too big. */
	shmptr Data;		/* either an array of data or an array of EV_FlmyInfoArray */
	int32 NData;			/* number of local datas or number of EV_FlmyInfoArrays (negative) */
	EV_FlmyInfo Default;

	static int BlockSel;

	void Resize (int new_size);
	EV_FlmyInfoArray *GetArr (int which) const;
};

/* ***************************************************************************** */

enum EVm_FailInfoCacheTypes {
    EVm_FICSparseLog,
    EVm_FICRowColLog,
    EVm_FICSparsePhy,
    EVm_FICRowColPhy,
    EVm_FICNumCacheTypes
};

class EV_FailInfoArray {
    public:
	EV_FailInfoArray ();
	EV_FailInfoArray (const EV_FailInfoArray &);
	~EV_FailInfoArray ();

	EV_FailInfoArray &operator = (const EV_FailInfoArray &);

	EV_FlmyInfo &operator [] (int which);
	const EV_FlmyInfo &operator [] (int which) const;

	void SetConfig (EVM_FlmyInfoConfig lconf, EVM_FlmyInfoConfig pconf);

	int GetNumFails () const;

	int AddFail (const EV_FlmyInfo &Rec);	/* return TRUE if it's unique */
	void StuffFails (const EV_FlmyInfo *fails, int nfails);

	void TranslateFails (const EV_FlmyInfo *logfails, int nfails);


	const EV_FlmyInfo &GetFail (int loc) const;

	const EV_FlmyInfo *GetAllFails () const;

	boolean SetViewMode (EV_BitMapViewType view);
	void Reset ();
    private:
	int LNumFails;			/* Number of Logical fails */
	int PNumFails;			/* Number of Physical fails */
	EV_FlmyInfoArray LData;		/* Logical fails */
	EV_FlmyInfoArray PData;		/* Physical fails */
	EV_BitMapViewType View;		/* Do they want the logical or physical information? */

	static EV_FlmyInfo *GetCache (EV_BitMapViewType view, EV_FailHeader hdr, int size);
	static EV_FlmyInfo *Cache[EVm_FICNumCacheTypes];	/* Cache to support GetAllFails method */
	static int CacheSize[EVm_FICNumCacheTypes];
};

/*
 * Header information for each BitMap object.
 */
class EV_MemoryBitMapHeader {
	private:
		int32		WaferNum;
		int32		SerialNum;
		int32		DieXOrdinate;
		int32		DieYOrdinate;
		int32		XMAX;
		int32		YMAX;
		int32		DMAX;
		int32		ZMAX;

        friend class EV_MemoryBitMapFileData;
	public:
		EV_MemoryBitMapHeader ();
		EV_MemoryBitMapHeader (int32 wafer, int32 serial, int32 xordinate, int32 yordinate, 
					int32 xmax, int32 ymax, int32 dmax, int zmax = 0);
		EV_MemoryBitMapHeader (const EV_MemoryBitMapHeader &other);
		~EV_MemoryBitMapHeader ();

		EV_MemoryBitMapHeader &operator = (const EV_MemoryBitMapHeader &);

		void SetMemoryInfo (int32 xmax, int32 ymax, int32 dmax, int zmax);
		void SetWaferInfo (int32 wafer, int32 serial, int32 xord, int32 yord);
		void HeaderInfo (int32 &wafer, int32 &serial, int32 &xordinate, int32 &yordinate, 
					int32 &xmax, int32 &ymax, int32 &zmax, int32 &dmax);
		void DieCoordinates (int32 &xordinate, int32 &yordinate);
		void MemoryOrganization (int32 &xmax, int32 &ymax, int32 &dmax) const;
		void MemoryOrganization (int32 &xmax, int32 &ymax, int32 &zmax, int32 &dmax) const;
};

/* ***************************************************************************** */

class EV_MemoryBitMap : public BaseSharedObject {
friend class EV_BitMapContainer;
    private:
	EV_MemoryBitMapHeader	Hdr;
	evM_AddressPack		PackInfo;	/* contains sizes of X, Y, Z, DA, Row, and Column */
	EV_BitMapViewType	View;		/* Logical or Physical view */
	EV_FailInfoArray	SparseFails;
	EV_FailInfoArray	RowColFails;
	shmptr		MemDescriptor;
	int32                   NumFails;
	EVM_SolutionArray	Solutions;
	EV_MemoryResults	SolutionRes;
	EVMD_EarlyTermination	TermStatus;

	int 			SaveToCache (EVf_FlexToc* bitmap_toc);
	int 			LoadFromCache (EVf_FlexToc* bitmap_toc);

	void			CheckPackInfo () const;
	void 			ConfigGlobalBitMap (int num_rows, int num_cols);

    public:
	EV_MemoryBitMap ();
// 	EV_MemoryBitMap (const char *f_name, const char *f_path);
	EV_MemoryBitMap (const EV_MemoryBitMapHeader &header);
	EV_MemoryBitMap (const EV_MemoryBitMap &other);
	~EV_MemoryBitMap ();

	EV_MemoryBitMapHeader &Header ();
	const EV_MemoryBitMapHeader &Header () const;
	void Header (const EV_MemoryBitMapHeader &hdr);

	const EV_MemoryDescriptor * const MemoryDescriptor () const;
	void MemoryDescriptor (const EV_MemoryDescriptor *mem_descr);

		/*
		 * To use the following access routine, it is up to the users to control which record to view.
		 */
	int32 NumberOfSparseFails () const;
	int32 NumberOfSparseFails (int data_num) const;
	int32 NumberOfRowColFails () const;
	int32 NumberOfRowColFails (int data_num) const;
	const EV_FlmyInfo * const AllSparseFails () const;
	const EV_FlmyInfo * const AllSparseFails (int data_num) const;
	const EV_FlmyInfo * const AllRowColFails () const;
	const EV_FlmyInfo * const AllRowColFails (int data_num) const;

		/*
		 * Clear ALL fails content of the object keeping the header info.
		 */
	void Reset ();

		/*
		 * Registering failures.
		 */
	void AddSparseFailRecord (EV_FlmyInfo *fail_info, int32 num_records, boolean remove_duplicate=FALSE);

	void StuffSparseFails (const EV_FlmyInfo *fails, int nfails);
	void StuffRowColFails (const EV_FlmyInfo *fails, int nfails);

					/* Program fails into bitmaps in simulate mode. */
					/* Add a single fail record using string form */
	void AddBitMapFail (const char *str);
					/* Load a list of failures from a file */
	void AddBitMapFails (const char *file_name);
					/* Get string representation of fails */
					/* Get a large formatted buffer with all fails for site */
	const char *GetBitMapFails () const;
					/* Get the number of fail records, both sparse and stuck */
	int GetNumBitMapFails () const;
					/* Get the nth fail record in string form */
	const char *GetBitMapFail (int which) const;
					/* Output the list of fails to file */
	boolean OutputBitMapFails (const char *file_name) const;


	void GenBitMap (const ev_MemCacheSite &BM);

       	boolean SetViewMode (EV_BitMapViewType view);
       	EV_BitMapViewType GetViewMode () const;


	const evM_AddressPack &GetPackInfo () const;
	void SetPackInfo (const evM_AddressPack &info);

	void DebugDump1 (FILE *fout=stderr, unsigned int indent=0) const;
};

/* ***************************************************************************** */
/* ***************************************************************************** */
/* EVM_GlobalCoords */
/* This class is used to store a translation from local physical coordinates to
   coordinates within a global BitMap object. The global object will be used to
   spacially arrange a set of BitMaps together, as a BitMap representing a complete
   device or a sub-set of a complete device. */

class EVM_GlobalCoords : public BaseSharedObject {
    public:
	EVM_GlobalCoords ();
	EVM_GlobalCoords (const EVM_GlobalCoords &);
	~EVM_GlobalCoords ();

	EVM_GlobalCoords &operator = (const EVM_GlobalCoords &);
	boolean operator == (const EVM_GlobalCoords &);
	boolean operator != (const EVM_GlobalCoords &);

				/* Class is composed of a reference to a source BitMap object
				   and four coordinates, source top-left, source bottom-right, 
				   destination top-left, and destination bottom-right. */
	void SetSourceBM (const EV_BitMapContainer &source);
	const EV_BitMapContainer *GetSourceBM () const;

	void SetSourceTopLeft (EVM_Coord &coord);
        const EVM_Coord GetSourceTopLeft () const;
        EVM_Coord &GetSourceTopLeft ();

	void SetSourceBotRight (EVM_Coord &coord);
        const EVM_Coord GetSourceBotRight () const;
        EVM_Coord &GetSourceBotRight ();

	void SetDestTopLeft (EVM_Coord &coord);
        const EVM_Coord GetDestTopLeft () const;
        EVM_Coord &GetDestTopLeft ();

	void SetFlipRule (EV_BitMapFlipRule rule);
	EV_BitMapFlipRule GetFlipRule () const;

	void SetRotateRule (EV_BitMapRotateRule rule);
	EV_BitMapRotateRule GetRotateRule () const;

	boolean Complete () const;

	void SetParent (const EV_BitMapContainer *parent);
	const EV_BitMapContainer *GetParent () const;
    private:
	shmptr SourceBM;
	EVM_Coord SourceTL;
	EVM_Coord SourceBR;
	EVM_Coord DestTL;
	EV_BitMapFlipRule FlipRule;
	EV_BitMapRotateRule RotateRule;
	shmptr Parent;

	void SetStatus (int bits);
};

/* ***************************************************************************** */

#define	EV_BITMAP_ID_NAME	"Id"
#define EV_NUMFAILS_NAME	"NumFails"

class EV_BitMapContainer : public BaseSymbol {
public:
	EV_BitMapContainer(const char *name=NULL);
	EV_BitMapContainer(EV_BitMapContainer &other);
	EV_BitMapContainer(const char *name, const char *f_name, const char *f_path);

	~EV_BitMapContainer ();

	EV_MemoryBitMap *operator[](int);
	void Zap ();                                    /* Clear array out */

	const EV_MemoryBitMap *GetBitMap (int) const;

							/* Access using site number */
	EV_MemoryBitMap *GetSiteBitMap (int);
	const EV_MemoryBitMap *GetSiteBitMap (int) const;

	void GenBitMap (const ev_VMBitMap &);
	int MemoryId () const;

	int LargestDefined () const;

	int SaveToCache (const char *file, const char *path);
	int LoadFromCache (const char *file, const char *path);
	int LoadFromCache ();
					/* Program fails into bitmaps in simulate mode. */
					/* Reset back to zero fail records */
	void ResetBitMapFails (int site);

					/* Gets the address pack for the first valid bitmap */
	const evM_AddressPack &GetPackInfo () const;
	void SetDescriptor (const EV_MemoryDescriptor *mdesc);
	const EV_MemoryDescriptor *GetDescriptor () const;

	int GetNumRows () const;
	void SetNumRows (int nrows);
	int GetNumCols () const;
	void SetNumCols (int ncols);

        int NumGlobalCoords () const;
        EVM_GlobalCoords &ObtainGlobalCoords (int which);
        EVM_GlobalCoords &InsertGlobalCoords (int which);
        const EVM_GlobalCoords *GetGlobalCoords (int which) const;
        void DeleteGlobalCoords (int which);
	boolean IsGlobalBitMap () const;
				/* The following services return the rectangle top-left and
				   bottom-right of a Global BitMap representing what was
				   actually executed. */
	int NumGlobalRecords () const;
	EVM_Coord GetGlobalTopLeft (int which) const;
	EVM_Coord GetGlobalBotRight (int which) const;

				/* The following is used to format a file path string using a string
				   that contains both path information and formatting keywords for
				   generating a file name. The following is the keywords supported:
					#BMN#	- BitMap object Name
					#MDN#	- Memory Decriptor Name
					#SN#	- Serial Number
					#TPN#	- Test Program Name
					#WID#	- Wafer ID
					#LID#	- Lot ID
				*/
	
	evM_BitMapStat GetStatus () const;


	friend class EVM_GlobalCoords;
private:
	ShmptrArray 		MemBitMapPtrs;
	sm_chrptr               file_path;
	sm_chrptr               file_name;
	int32			BMId;		/* Unique ID per BitMap */
	ExprPtr			BMIdExpr;	/* Export the Id to the users */
	ExprPtr			NumFailsExpr;	/* Export number of fails to users */
	shmptr		CachedMemDesc;	/* Memory Descriptor being used */
	unsigned32		NumRows;	/* Global BitMap sizes */
	unsigned32		NumCols;
	ShmptrArray		GlobalCoords;	/* Global BitMap source BitMap objects */
	IntArray		GlobalData;	/* Cached setup used for global bitmap generation */
	evM_BitMapStat		StatusWord;

	EV_MemoryBitMapPtr *GetArray ();
	void ProcessBMId ();
	void UpdateNumFails (int nfails, int site = 1);

	void SetStat (int bits);
	void ResetStat (int bits);

	virtual void DebugDump__vtl (FILE *fout=stderr, unsigned int indent=0, const char* selector=NULL) const;
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
	virtual boolean Execute__vtl();
	virtual boolean ExecPrep__vtl();
#endif

};

inline int EV_BitMapContainer::MemoryId () const
{
    return BMId;
}

inline int EV_BitMapContainer::LargestDefined () const
{
	return MemBitMapPtrs.LargestDefined ();
}

/* ***************************************************************************** */

#define EVm_NOT_PART_OF_MEMORY	-1

class ev_BitMapDataInfo {
    public:
	ev_BitMapDataInfo();
	ev_BitMapDataInfo(const ev_BitMapDataInfo &);
	~ev_BitMapDataInfo();

	ev_BitMapDataInfo &operator = (const ev_BitMapDataInfo &);
	void Config(int numd, int numz = 0);
	void Zap();

		/* Will return the bit number index given data and Z values. If one
		   of the values is not used, it will be ignored. */
	int32 GetBitNumber(int data_bit, int z_addr) const;
		/* Will return the total number of bits which will be data time zaddress */
	int32 GetNumBits() const;
		/* Will return the Z address at the given index or -1 if index is out of range */
	int32 GetZAddr(int index) const;
    /* Will return a number representing flattened IO or -1 if index is out of range
        Both D and Z defined:	IO % D
        Only D defined:		    index
        Only Z defined:		    0	*/
    int32 GetIo(int index) const;

		/* Will return a limited persistance string (EV_Buffer) representing the given 
		   index or an empty string if index is out of range:
			Both D and Z defined:	IO # Z#
			Only D defined:		IO #
			Only Z defined:		Z#	*/
	const char *GetLabel(int index) const;
    private:
	int32 NumD;
	int32 NumZ;
	int32 NumB;
};

class ev_BitMapDataCache {
    public:
	ev_BitMapDataCache ();
	ev_BitMapDataCache (const ev_BitMapDataCache &);
	~ev_BitMapDataCache ();

	ev_BitMapDataCache &operator = (const ev_BitMapDataCache &);

	void SetDensity (int density);
	void SetDensity (int density, int num_bm);
	int GetDensity () const;

	void SetRowSize (int num);
	int GetRowSize () const;
	int GetFullRowSize () const;			/* number in terms of 1 to 1 coordinates */

	void SetColSize (int num);
	int GetColSize () const;
	int GetFullColSize () const;			/* number in terms of 1 to 1 coordinates */

	void ReadyCache (int zoom, int row_size, int col_size);
	void ReadyCache (int zoom, int density, int row_size, int col_size);
	void AddSparseFail (const EV_SparseFail &);
	void AddRowColFail (const EV_RowColFail &);
	void SetSparseFail (const EV_SparseFail &);
	void SetRowColFail (const EV_RowColFail &);

	void BuildDataCache (int zoom, const ev_BitMapDataCache &);

	int NumFails (int row, int col) const;	/* Return number of failing cells in choord,
						   will return -1 if choord is not within
						   the cache. The choord will be adjusted for
						   cell density.  */
	int NumFullFails (int row, int col) const;	/* same as NumFails but works on 1 to 1 coordinates */
	unsigned32 GetMaxNumFails () const;

	void Zap ();				/* Clean everything up */

    private:
	int Density;			/* Number of address cells per choord */
	int Shift;			/* Number to shift address by for lookup */
	int DMask;			/* D0 justified data mask */
	int BitsPerCell;		/* Number of counter bits per choord */
	int NumRows;			/* Row size */
	int NumCols;			/* Column size */
	int CellsPerWord;		/* Number of cells stored in each 32 bit word */
	int WordsPerRow;		/* Number of 32 bit words per row */
	unsigned32 *PassRow;		/* Row representing pass condition */
	unsigned32 **Rows;		/* Data storage */
	unsigned32 *AllocFlags;		/* Array of bits identifying owners of allocated memory */
	unsigned32 MaxNumFails;			/* Maximum number of fails in any cell */

	void GenPassRow ();
	void MakeLocal (unsigned32);
	void IncFail (int row, int col);
	void AddFails (int row, int col, int nfails);
};

class ev_BitMapLevelCache {
    public:
	ev_BitMapLevelCache ();
	ev_BitMapLevelCache (const ev_BitMapLevelCache &);
	~ev_BitMapLevelCache ();

	ev_BitMapLevelCache &operator = (const ev_BitMapLevelCache &);

	void BuildDataCache (int zoomlevel, const ev_BitMapLevelCache &);
	int BuildDataCache (EV_BitMapViewType View, const EV_BitMapContainer &);
	int BuildDataCache (EV_BitMapViewType View, const EV_BitMapContainer **, int num_bitmaps);

	int NumDataBits () const;
	const char *GetLabel(int bit_number) const;		/* valid only in logical view */
    int GetZAddr (int bit_number) const;
    int GetIo (int bit_number) const;

	ev_BitMapDataCache *GetDataCache (int bit_number);

	unsigned32 GetMaxNumFails () const;

	void Zap ();
    private:
	int ZoomLevel;
	int NumData;
	ev_BitMapDataCache **Cache;
	ev_BitMapDataInfo DataInfo;
};

class ev_BitMapCache {
    public:
	ev_BitMapCache (EV_BitMapContainer *bitmap = NULL);
	ev_BitMapCache (const EV_BitMapContainer **bitmaps, int nbitmaps);
	ev_BitMapCache (const ev_BitMapCache &);

				/* The following affect the active view, either logical or physical */
        int GetZoomLevel();                     /* returns the zoom level for the current view 6-12-01 VG */
	boolean SetZoomLevel (int zoom);	/* Return TRUE if this results in a change */
	boolean IncZoomLevel ();		/* Return TRUE if this results in a change */
	boolean DecZoomLevel ();		/* Return TRUE if this results in a change */

				/* The following reflect the active view, either logical or physical */
	ev_BitMapDataCache *GetDataCache (int zoom_level, int bit_number) const;
	ev_BitMapDataCache *GetDataCache (int bit_number) const;

	int NumDataBits () const;
	const char *GetLabel(int bit_number) const;		/* valid only in logical view */
    int GetZAddr( int bit_number) const;
    int GetIo (int bit_number) const;

				/* Will reconfigure interface to either logical (XYZD) or physical
				   as selected. Will return TRUE if it causes the mode to change */
	boolean SetViewMode (EV_BitMapViewType view);
	EV_BitMapViewType GetViewMode () const;

				/* Will trash previous info and build it up again */
	void SetBitMap (const EV_BitMapContainer &);
	void SetBitMap (const EV_BitMapContainer **bitmaps, int nmaps);

				/* The following services are used to add or delete BitMap objects
				   from a composite BitMap and then regenerate the Cache as needed.
				   It can also be used to generate the Cache in the first place. */
				/* Will return TRUE if it's a new BitMap to the set */
	boolean AddBitMap (const EV_BitMapContainer &);
				/* Will return TRUE if it causes a BitMap to be removed */
	boolean DeleteBitMap (const EV_BitMapContainer &);
				/* Present number of composite maps */
	int NumBitMaps () const;
				/* Will rebuild the Cache and set the ZoomLevel to max */	
	void RegenCache ();

				/* Will compare cache to BitMapContainer and site, will return
				   FALSE is there is no need to rebuild the cache. */
	boolean CacheDirty () const;

				/* Will return FALSE if Physical BitMap is not used */
	boolean PhysicalAvailable () const;


	int GetAddrPerCell () const;		/* Identifies the number of addresses on each
						   axis per coord */
	int GetDensity () const;		/* Identifies number of addresses per coord at
						   present Zoom level */
	unsigned32 GetMaxNumFails () const; 	/* Identifies max number of fails in any 
						   cell of present Zoom level */

	void Zap ();
    private:
	int16 ZoomLevel[EVM_NumBitMapViews];			
	VIntPtrArray BitMaps;			/* array of pointers to BitMap objects */
	int16 NumCaches[EVM_NumBitMapViews];
	ev_BitMapLevelCache *ActiveCache;
	ev_BitMapLevelCache **LevelCaches[EVM_NumBitMapViews];
	EV_BitMapViewType ViewIndex;		/* either logical or physical */
	const EV_MemoryDescriptor *MemDesc;	/* reference memory descriptor */
	VIntArray BMTransactions;		/* Transaction counts of BitMap objects */
	int Site;				/* Which site data represents */

	void PickViewSetting ();
};

#endif		/* #if !defined(TPA) */
#endif		/* #if !defined(MEMORY_BITMAP_HXX) */
