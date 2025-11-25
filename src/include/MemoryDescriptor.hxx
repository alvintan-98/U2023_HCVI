#if !defined(MEMORY_DESCRIPTOR_HXX)
#define MEMORY_DESCRIPTOR_HXX
/* *****************************************************************************
   * File: MemoryDescriptor.hxx                                                *
   *          intent of memory test setups. The class is used to describe      *          
   *          busses for both drive (APG) and compare (FLM). The memory test   *
   *          concept uses some typical prefix characters that are called      *
   *          Field Attributes in the code. At present, there is a set of      *
   *          pre-defined characters:                                          *
   *          X and Y       : Memory address fields.                           *
   *          Z             : Memory address for bank selection.               *
   *          D, E, F, & G  : Data generators (not usually used).              *
   *          Q             : FLM outputs (data).                              *
   *          The MemoryDescriptor is also used to define a translation from   *
   *          Logical perspective (XYZD) to Physical perspective (Row and      *
   *          Column). The AddressTransform classes are used to do this.       *
   *          The MemoryDescriptor is also used to describe the region mapping *
   *          and algorithms for calculating redundancy repair.                *
   ***************************************************************************** */

#define EVMD_BASE_FIELD_ATTR    	'A'
#define EVMD_LAST_FIELD_ATTR    	'Z'

#define EVMD_ADDRESS_FIELD_ATTR		'X'
#define EVMD_SADDRESS_FIELD_ATTR	'Y'
#define EVMD_BANK_FIELD_ATTR		'Z'
#define EVMD_DATA_FIELD_ATTR		'D'
#define EVMD_EDATA_FIELD_ATTR		'E'
#define EVMD_FDATA_FIELD_ATTR		'F'
#define EVMD_GDATA_FIELD_ATTR		'G'
#define EVMD_OUTPUT_FIELD_ATTR		'Q'

#define EVMD_MIN_ADDRESS_BIT		4
#define EVMD_MAX_ADDRESS_BIT		16
#define EVMD_MAX_ADDRESS_RANGE		65536
#define EVMD_MAX_BANK_BIT		8
#define EVMD_MAX_DATA_BIT		16
#define EVMD_APG_PIN_PARTITIONS		16
#define EVMD_MAX_OUTPUT_BIT		(32*EVMD_APG_PIN_PARTITIONS)

#define EVMD_MAX_BUS_SEQUENCE_SIZE 	64
#define EVMD_MAX_FIELD_CHARACTER 	26

#define EVMD_NULL (char)0xFF

#define EVMD_BASE_ADDRESS_FIELD		0
#define EVMD_BASE_SADDRESS_FIELD	(EVMD_MAX_ADDRESS_BIT + EVMD_BASE_ADDRESS_FIELD)
#define EVMD_BASE_DATA_FIELD		(EVMD_MAX_ADDRESS_BIT + EVMD_BASE_SADDRESS_FIELD)
#define EVMD_BASE_EDATA_FIELD		(EVMD_MAX_DATA_BIT + EVMD_BASE_DATA_FIELD)
#define EVMD_BASE_FDATA_FIELD		(EVMD_MAX_DATA_BIT + EVMD_BASE_EDATA_FIELD)
#define EVMD_BASE_GDATA_FIELD		(EVMD_MAX_DATA_BIT + EVMD_BASE_FDATA_FIELD)
#define EVMD_BASE_BANK_FIELD		(EVMD_MAX_DATA_BIT + EVMD_BASE_GDATA_FIELD)
#define EVMD_NUM_FIELD_BITS		(EVMD_MAX_BANK_BIT + EVMD_BASE_BANK_FIELD)

#define EVMD_DATA_ADDR_FIELD		'0'
#define EVMD_DATA_ADDR_STR		"DA"	/* Data Address */
#define EVMD_ROW_ADDR_FIELD		'1'
#define EVMD_ROW_ADDR_STR		"RA"	/* Row Address */
#define EVMD_COL_ADDR_FIELD		'2'
#define EVMD_COL_ADDR_STR		"CA"  	/* Column Address */
#define EVMD_NUM_ADDR_REGS		8

enum EVMD_BTSL_FIELD {				// Values that get loaded in hardware.
  	EVMD_X_ADDR_FIELD = 0x0,
	EVMD_Y_ADDR_FIELD = 0x10,
	EVMD_Z_ADDR_FIELD = 0x20,
	EVMD_D_DATA_FIELD = 0x30
};

enum EVMD_APS_LDR_TYPES {			//What hardware to load.
	EVw_INVALID_TYPE,
	EVw_TOPOLOGY_BANK_NUMBER,
	EVw_TOPOLOGY_RAM,
	EVw_MATRIX_CONFIG_BANK_NUMBER,		//Cross bar matrix
	EVw_MATRIX_CONFIG,			//Cross bar matrix
	EVw_APS_PIN_ASSIGN,			//Pin to APS bit assignment
	EVw_LOAD_MATRICES
};

enum EVMD_FailCollectMode {
    EVMD_Both,
    EVMD_RowOnly,
    EVMD_ColOnly
};

enum EVMD_ADDRESS_TYPE {
    EVMD_XADDR,
    EVMD_YADDR,
    EVMD_ZADDR,
    EVMD_DADDR,
    EVMD_NO_ADDR
};

enum EVMD_ROWCOL_TYPE {
    EVMD_ROW,
    EVMD_COL,
    EVMD_UNDEFINED
};

enum EVMD_EarlyTermination {
    EVMD_NoEarlyTermination	= 0x0,
    EVMD_TerminateByFails	= 0x1,
    EVMD_TerminateByTimeout	= 0x2,
 
    EVMD_TerminateByAll = (EVMD_TerminateByFails | EVMD_TerminateByTimeout)
};

enum EV_BitMapViewType {
    EVM_Logical,
    EVM_Physical,
    EVM_AsDefined,		/* If physical is available, then use physical, else use logical */
    EVM_NumBitMapViews
};

enum EVM_RepairSolution {
    EVM_Default,
    EVM_DefaultNoTerm,
    EVM_UserDefined,
    EVM_NumRepairSolutions
};

enum EVM_SolutionDisplay {
    EVM_BothPoints,
    EVM_TopRow,
    EVM_LeftCol,
    EVM_BotRow,
    EVM_RightCol,
    EVM_TopLeft,
    EVM_BotRight,
    EVM_NumSolutionDisplay
};

enum EVM_SolutionRef {
    EVM_LocalCoord,
    EVM_GlobalCoord,
    EVM_NumSolutionRef
};


class EV_BitMapContainer;			/* forward reference */
class EV_MemoryDescriptor;
class EVMD_BusDescriptor;
class EVMD_BitIdentifier;

#if !defined(STAND_ALONE)
const char * EVM_RepairSolutionToName (EVM_RepairSolution rsol);
const char * EV_BitMapViewTypeToName (EV_BitMapViewType view);
const char * EVMD_APSLoaderTypesToName (EVMD_APS_LDR_TYPES type);
const char * EVM_SolutionDisplayToName (EVM_SolutionDisplay sdis);
const char * EVM_SolutionRefToName (EVM_SolutionRef sref);
#endif // !defined(STAND_ALONE)

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EV_COM) || defined(PHASE_EV_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_EV_TOOLS) || defined(PHASE_BUILD_PREP) || defined(PHASE_ART)

#if defined(STAND_ALONE)
 
// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif
 
#if !defined(SAC_BASESYMBOL_HXX)
#include <SAPatCompile/SAC_BaseSymbol.hxx>
#endif

#if !defined(SAC_PGID_HXX)
#include <SAPatCompile/SAC_Pgid.hxx>
#endif

#if !defined(SAC_TESTPROG_HXX)
#include <SAPatCompile/SAC_TestProg.hxx>
#endif


 
#else		// #if defined(STAND_ALONE)
// The object is to be build for use in shared memory


#if !defined(PIN_GROUP_ID_HXX)
#include <Pgid.hxx>
#endif

#if !defined(FLATARRAY_HXX)
#include <FlatArray.hxx>
#endif

#if !defined(SYMTAB_HXX)
#include <symtab.hxx>
#endif

#if !defined(_char_list_hxx_)
#include <char_list.hxx>
#include <stdlib.h>
#include <string.h>
#endif

#ifndef CHRPTR_1D_ARRAY_HXX
#include <Chrptr1dArray.hxx>
#endif

#ifndef PRIMITIVE_ARRAYS_HXX
#include <PrimitiveArrays.hxx>
#endif

#endif // defined(STAND_ALONE)


#if !defined (SHMPTRNAMEPOOL_HXX)
#include <ShmptrNamePool.hxx>
#endif

#ifndef ARRAY_TYPEDEFS_HXX
#include <array_typedefs.hxx>
#endif


#ifndef EV_FLEXFILE_HXX
#include <EV_FlexFile.h>
#endif


#if !defined(PRIMITIVES_H)
#include <primitives.h>
#endif

/* ***************************************************************************** */

#define EVm_DEEP_LOOKUP_SHIFT	18
#define	EVm_DEEP_LOOKUP_SIZE	262144		/* 1MByte partition */

enum EVM_LookupMod {
    EVM_XMod,				/* Modulo of X loop */
    EVM_XDiv,				/* Dividor of the X loop */
    EVM_XOffset,			/* Offset from MEM_ALG for the X loop */
    EVM_XAdj,				/* Adjustment for cycles between inner & outer loops*/
    EVM_YMod,				/* Modulo of Y loop */
    EVM_YDiv,				/* Dividor of the Y loop */
    EVM_YOffset,			/* Offset from MEM_ALG for the Y loop */
    EVM_YAdj,				/* Adjustment for cycles between inner & outer loops*/
    EVM_ZMod,				/* Modulo of Z loop */
    EVM_ZDiv,				/* Dividor of the Z loop */
    EVM_ZOffset,			/* Offset from MEM_ALG for the Z loop */
    EVM_MaxModVars
};

enum EVM_LookupType {
    EVM_ModLookup,			/* Lookup done with logical math and FLOG data*/
    EVM_DirectLookup,			/* Lookup done with a large table */
    EVM_UserFunction,			/* Lookup done with expressions */
    EVM_DeepLookup,			/* Lookup done with a very large table */
    EVM_FLOGLookup,			/* Lookup done with FLOG cycles only */
    EVM_DeepFLOGLookup,			/* Lookup done with FLOG cycles only with very large table */
    EVM_InvalidLookup
};

union EVM_LookupId {
    struct {
      BITFIELD3(
		unsigned int Loc	: 16,
		unsigned int FLMId	: 10,		/* FLMId assigned to PatternLV */
		unsigned int LId	: 6		/* Lookup index in PatternLV */
		)
    } Id;
    struct {
      BITFIELD2(
		unsigned int Loc	: 16,
		unsigned int Data	: 16
		)
    } Dat;
    unsigned int Word;

    void Set (int flid, int lid)		{ Id.FLMId = flid; Id.LId = lid; }
    void Set (int loc, int flid, int lid)	{ Id.Loc = loc; Id.FLMId = flid; Id.LId = lid; }
};

class FLMLookupData;

class evM_PackedXYZ {
    public:
        evM_PackedXYZ();
        evM_PackedXYZ(const evM_PackedXYZ &);
        ~evM_PackedXYZ();

	bool operator == (const evM_PackedXYZ &ot)	{ return Word == ot.Word; }

        evM_PackedXYZ &operator = (const evM_PackedXYZ &);
        operator int () const;
   
        void Config(int32 val);
	boolean Valid() const		{ return Bits.ValidConf; }
#if !defined(STAND_ALONE)
	const char *Id() const;
#endif

            struct _Bits_{
	      BITFIELD7(
			unsigned32 NumX   : 5,
			unsigned32 NumY   : 5,
			unsigned32 NumZ   : 5,
			unsigned32 YShift : 5,
			unsigned32 ZShift : 5,
			unsigned int ValidConf : 1,
			int32 spare1      : 6
			)
            } ;
    private:
        union {
            int32 Word;
            unsigned32 UWord;
            _Bits_ Bits;
        };
};

class evM_LookupDataStorage : public BaseSharedObject {
    public:
	evM_LookupDataStorage ();
	evM_LookupDataStorage (const evM_LookupDataStorage &);
	~evM_LookupDataStorage ();

	evM_LookupDataStorage &operator = (const evM_LookupDataStorage &);

	bool operator == (const evM_LookupDataStorage &);
	bool operator != (const evM_LookupDataStorage &);
#if !defined(STAND_ALONE)
	void Set (Expr *Xfunc, Expr *Yfunc);
#endif // !defined(STAND_ALONE)




	EVM_LookupType GetType() const		{ return Type; }
	int IncUsage()				{ Usage++; return Usage; }
	int DecUsage()				{ Usage--; return Usage; }
	int GetUsage() const			{ return Usage; }


#if !defined(STAND_ALONE)
	const char *Id() const;
        void DebugDump(FILE * file = stderr, int indent = 0) const;
#endif // !defined(STAND_ALONE)
    private:
        friend class FLMLookupData;

  	EVM_LookupType Type;
	IntArray IData;		/* Data storage for integers */
	IntArray Mask;			/* Which cycles have FLOG on them */
#if !defined(STAND_ALONE)
	BaseSharedObjectArray 	OData;		/* Data storage for objects */
#else
	VirtVPtrArray 	OData;		/* Data storage for objects */
#endif // !defined (STAND_ALONE)
	unsigned32 DataSize;
	int32 LastPos;
	evM_PackedXYZ PB;
        boolean IsRegCap;  	// This object was created by RegCap FLMY
	int Usage;		// how many evM_LookupData classes are pointing to me

	void CopyOData (const evM_LookupDataStorage &other);
	void DeleteOData ();
	void Set (int Xmod, int Xdiv, int Xoff, int Ymod, int Ydiv, int Yoff);
};

// ***************************************************************************** 
// ERT 115098 : Changed evM_LookupData to an interface class to the evM_LookupDataStorage which
// 		is stored globally so it can be re-used by other lookups that are built the same.
//		This was done to reduce shared memory usage because these lookup tables can get
//		very large.

class evM_LookupData : public BaseSharedObject {
    public:
	evM_LookupData ();
	evM_LookupData (const evM_LookupData &);
	~evM_LookupData ();

	evM_LookupData &operator = (const evM_LookupData &);

#if !defined(STAND_ALONE)
#endif // !defined(STAND_ALONE)

	void Zap ();				/* reset lookup contents */


	EVM_LookupType GetType() const		{ return Type; }

#if !defined(STAND_ALONE)
        void DebugDump(FILE * file = stderr, int indent = 0) const;
#endif // !defined(STAND_ALONE)
    private:
        friend class FLMLookupData;

  	EVM_LookupType Type;
	int Index;			/* Index into TestProg_Stage3 array */

	evM_LookupDataStorage &GetStorage();
	const evM_LookupDataStorage &GetStorage() const;
};

class evM_LookupArray : public BaseSharedObject {
    public:
	evM_LookupArray ();
	evM_LookupArray (const evM_LookupArray &);
	~evM_LookupArray ();

	evM_LookupArray &operator = (const evM_LookupArray &);

	void SetLocation (int which, int loc);

	evM_LookupData &operator[] (int which);

	int GetLocation (int which) const;
	int FindLocation (int loc) const;

	int GetSize () const;
        int GetNumLookups() const;


        // returns pointer to offset for each mem alg block. This is used by the
        // FLMLookupData class when writing the FLMLookup data to the epf file.
        int* GetOffsets() const;
        int  GetNumOffsets() const;

#if !defined(STAND_ALONE)
        void DebugDump(FILE * file = stderr, int indent = 0) const;
#endif // !defined(STAND_ALONE)
    private:
        friend class FLMLookupData;
	IntArray Offsets;
#if !defined(STAND_ALONE)
	evM_LookupDataArray Lookups;
#else
	VirtVPtrArray Lookups;
#endif // !defined(STAND_ALONE)

};
inline int evM_LookupArray::GetSize () const 	   { return Lookups.GetSize (); }
inline int evM_LookupArray::GetNumLookups () const { return Lookups.LargestDefined() +1; }
inline int* evM_LookupArray::GetOffsets() const    { return Offsets.GetArray(); }

inline int evM_LookupArray::GetNumOffsets() const  { return Offsets.LargestDefined()+1; }

/* ***************************************************************************** */

class evM_LargeIntArray {
    public:
	evM_LargeIntArray (int def_value = 0, int step = 1, int start = 0);
	evM_LargeIntArray (const int *data, int n_elems, int def_value = 0, int step = 1);
	evM_LargeIntArray (const evM_LargeIntArray &);
	~evM_LargeIntArray ();
	int &operator [] (int i);
	int &operator [] (int i) const;
	int GetData (int i) const;
	evM_LargeIntArray& operator = (const evM_LargeIntArray &);
	int GetSize() const;
	int FindValue(int value, int which_instance = 1) const;
	int FindEmpty(int start=0);
	int LargestDefined() const;
 
	void Zap(int index)                     { (*this)[index] = DefaultValue; };
	void Zap()				{ Arr.Zap (); };
	void PreSize(int index);
 
	void SetStepSize (int new_step) 	{ Arr.SetStepSize (new_step); };

	IntArray &GetBlock (int which)		{ return Arr[which]; };
	const IntArray &GetBlock (int which) const 	{ return ((evM_LargeIntArray *) this) -> GetBlock (which); }
	int BlockSize () const;
	int NumBlocks () const			{ return ((evM_LargeIntArray *) this) -> Arr.LargestDefined () + 1; };
    private:
	int DefaultValue;
	int SizeIndex;
	Int2dArray Arr;
};

/* ***************************************************************************** */

class evM_XYZDPack {
    public:
	evM_XYZDPack ();
	evM_XYZDPack (const evM_XYZDPack &);
	~evM_XYZDPack ();

	evM_XYZDPack &operator = (const evM_XYZDPack &);
	boolean operator == (const evM_XYZDPack &) const;
	boolean operator != (const evM_XYZDPack &) const;

	boolean Config (int numX, int numY, int numZ, int numDA);

	unsigned32 Pack (int Xaddr, int Yaddr, int Zaddr, int Dbit) const;
	unsigned32 Pack (int Xaddr, int Yaddr, int Dbit) const;
	unsigned32 Pack (int Xaddr, int Dbit) const;


	void GetFields (int pack, int &Xaddr, int &Yaddr, int &Zaddr, int &Dnum) const;
	void GetConfig (int &numX, int &numY, int &numZ) const;

	int GetNumX () const;
	int GetNumY () const;
	int GetNumZ () const;
	int GetNumD () const;

	int GetNumBits () const;

	void Reset ();

    private:

        friend class EV_MemoryBitMapFileData;

	unsigned8 YShift;
	unsigned8 ZShift;
	unsigned8 DShift;
	unsigned8 NumBits;
	unsigned16 XMask;
	unsigned16 YMask;
	unsigned16 ZMask;
	unsigned16 DMask;
};

class evM_RowColPack {
    public:
	evM_RowColPack ();
	evM_RowColPack (const evM_RowColPack &);
	~evM_RowColPack ();

	evM_RowColPack &operator = (const evM_RowColPack &);
	boolean operator == (const evM_RowColPack &) const;
	boolean operator != (const evM_RowColPack &) const;

	boolean Config (int numRow, int numCol);

	unsigned32 Pack (int Raddr, int Caddr) const;


	void GetFields (int pack, int &Raddr, int &Caddr) const;

	void GetConfig (int &numRow, int &numCol) const;

	int GetNumBits () const;

	int GetNumR () const;
	int GetNumC () const;

	void Reset ();

    private:
	unsigned8 CShift;
	unsigned8 NumBits;
	unsigned16 Spare;
	unsigned32 RMask;
	unsigned32 CMask;
};

class evM_AddressPack {
    public:
	evM_AddressPack ();
	evM_AddressPack (const evM_AddressPack &);
	~evM_AddressPack ();

	evM_AddressPack &operator = (const evM_AddressPack &);
	boolean operator == (const evM_AddressPack &) const;
	boolean operator != (const evM_AddressPack &) const;

	evM_XYZDPack &GetXYZD ();
	const evM_XYZDPack &GetXYZD () const;

	evM_RowColPack &GetRowCol ();
	const evM_RowColPack &GetRowCol () const;

	boolean Valid () const;
	void Reset ();



    private:
        friend class EV_MemoryBitMapFileData;

	evM_XYZDPack XYZD;
	evM_RowColPack RowCol;
};

/* ***************************************************************************** */

enum EVMD_BusType {
	EVMD_UnknownType	= 0,
	EVMD_Address		= 0x1,				/* X generator */
	EVMD_Data		= 0x2,
	EVMD_Expected		= 0x4,
	EVMD_SecondaryAddress	= 0x8,				/* Y generator */
	EVMD_Output		= 0x10,
	EVMD_Bank		= 0x20,				/* Z generator */
	EVMD_FData		= 0x40,
	EVMD_GData		= 0x80,
	EVMD_AddressMask	= (EVMD_Address | EVMD_SecondaryAddress | EVMD_Bank)
};

enum EVMD_DataType {
	EVMD_unsigned_integer,
	EVMD_integer,
	EVMD_float
};

enum EVMD_Radix {
	EVMD_1,
	EVMD_2,
	EVMD_8,
	EVMD_16
};

enum EVMD_Status {
	EVMD_UpToDate = 0,
	EVMD_ResolvedPrimary = 0x1,		//Primary address as dictated by micro instructions resolve. 
						//This and the next bit setting is deliberately made to 
						//match those the first two fields of the EVMD_BusType enum.
	EVMD_ResolvedSecondary = 0x8,		//Secondary address as dictated by micro instructions resolve.
	EVMD_ResolvedAddressMask = EVMD_ResolvedPrimary | EVMD_ResolvedSecondary,
	EVMD_NeedsResolve = 0x4,		//Something changed. Need to run ExecPrep again.
	EVMD_NeedsReload = 0x2,		
	EVMD_TopologyUsed = 0x10,		//The optional topology object is in effect.
	EVMD_TopologyNewFile = 0x20,		//A new external file is set.
	EVMD_ResolveBank = 0x40,
 	EVMD_NeedsLookup = 0x80,

    	EVMD_SectorsDirty = 0x100,
	EVMD_RedundancyDirty = 0x200,
	EVMD_Show32BitModeAndDvmErr = 0x400,
	EVMD_ShowLowerUpperApgPinErr = 0x800,

	EVMD_RedundancyUsed = 0x1000,
	EVMD_LookupUsed = 0x2000,
	EVMD_ShowApgFieldErr = 0x4000,
	EVMD_ShowInvalidUinstrErr = 0x8000,

	EVMD_ShowErr = (EVMD_Show32BitModeAndDvmErr | EVMD_ShowApgFieldErr | EVMD_ShowInvalidUinstrErr | EVMD_ShowLowerUpperApgPinErr),
	EVMD_NeedsUpdate = (EVMD_NeedsResolve | EVMD_NeedsLookup | EVMD_SectorsDirty | EVMD_RedundancyDirty)
};

enum EVMD_ReturnCode {
	EVMD_SECCESS,
	EVMD_SUCCESS = 0,
	EVMD_DUPLICATE_PGID,
	EVMD_PINMAP_FULL,
	EVMD_NONEXIST_PIN 
};

#define EVMD_UNUSED_PIN	(char)0x3F 


/* ***************************************************************************** */

// May17,04 When increasing elements in enum please update corresponding bit-fields as well.
enum EVm_SCOperators {
    EVm_SC_Invalid,
    EVm_SC_NOP,
    EVm_SC_OR,
    EVm_SC_AND,
    EVm_SC_NAND,
    EVm_SC_NOR,
    EVm_SC_XOR,
    EVm_SC_LEFT		/* For when they use just an assignment operator */
};

enum EVm_SCOperands {
    EVm_SC_Undefined,
    EVm_SC_DescReg,
    EVm_SC_LocalVars
};

union EVm_SC_BitAlg {
    int32 Word;
    struct {
// May17,04 When changing bit fields. Please make sure there are enough fields for all the elements in the enum.    
      BITFIELD10(
		 EVm_SCOperators Op	: 4,		/* Operator */
		 EVm_SCOperands LOper	: 2,		/* Left operand */
		 unsigned int LInvert	: 1,		/* Do we invert the term? */
		 unsigned32 LBit	: 7,		/* Left ref bit */
		 EVm_SCOperands ROper	: 2,		/* Right operand */
		 unsigned int RInvert	: 1,		/* Do we invert the term? */
		 unsigned32 RBit	: 7,		/* Right ref bit */
		 unsigned32 Result	: 6,		/* result bit number */
		 unsigned int FinalResult	: 1,		/* flag to know end result */
		 unsigned int Spare		: 1		
		 )
    } F;
};

class EVM_ScrambleTerm : public BaseSharedObject {
    public:
	EVM_ScrambleTerm ();
	EVM_ScrambleTerm (const EVM_ScrambleTerm &);
	~EVM_ScrambleTerm ();

	EVM_ScrambleTerm &operator = (const EVM_ScrambleTerm &);

			/* Check for valid syntax, return TRUE if it's valid */
	boolean Valid () const;
			/* GetString will return NULL if change hans't been done yet. */
	const char *GetString () const;

			/* Will eagerly update the term, will return TRUE if it resolves */
	boolean Change (const char *str, const EV_MemoryDescriptor &descriptor);

			/* Will return either zero or one depending state of reference terms */
	int Evaluate (const EV_MemoryDescriptor &descriptor) const;

  			/* Will return the number of items stuffed into the array. */
  			/* The array term_bit_list is also filled. */
   	int GetTermBits(int term_bit_list_size, int term_bit_list[]);

	void DebugDump (FILE *fout, unsigned int indent, const char *) const;

        //Add this function to avoid hiding-base-function warning for workshop 6.0
        void DebugDump(FILE *file = stderr, int indent = 0) const;

    private:
	sm_chrptr Str;
	IntArray AlgList;
	boolean ValidSyntax;
	unsigned32 LocalVar;
  
	boolean Parse (const EV_MemoryDescriptor &);
	int GetValue (EVm_SCOperands op, int bit, boolean invert, const EV_MemoryDescriptor &mdesc) const;
};


class EVM_ScramblerArray : public EVM_ScrambleTermArray {
    public:
	EVM_ScramblerArray ();
	EVM_ScramblerArray (const EVM_ScramblerArray &);
	~EVM_ScramblerArray ();

	EVM_ScramblerArray &operator = (const EVM_ScramblerArray &other);
	
      void Zap( int the_index ) { EVM_ScrambleTermArray::Zap( the_index ); }
	void Zap ();
    private:
};
/**************************************************************************
			EVMD_Topology
	This class supplies the requirement for defining the topology
	rules in terms of an address lookup.
 *************************************************************************/
class EVMD_Topology : public BaseSharedObject {
friend class EV_MemoryDescriptor;
    private:
	EVMD_BusDescriptorPtr parent_ptr;	//Pointer to parent Bus Descriptor object.
	unsigned32		data_depth;	//Data depth as specified in the bus descriptor.
	EVMD_DataType		data_type;
	EVMD_Radix		data_radix;
	IntArray		data_scrambler;	//Data to fill up the address scrambler RAM for the
						//X and Y addresses.
	IntArray		expression_ids;	//An id to a logical expression stored in the
						//name pool object below.
	EVMD_Status 		status;		//This is the state of the object.
	int32			reload_id;	//An unique id per object for reloading purposes.
						//Down in the TPA, it uses this id to determine whether
						//a resource is in use by multiple clients, and hence
						//making reloading necessary. 
	int32			loader_mode;	//This tells wether the object and the hardware are in sync.
	static ShmptrNamePool	expressions;	//Name pool of all logical expressions that can be
						//applied to the X and Y address scramblers.
	sm_chrptr		file_path;	//External file path.
	sm_chrptr		file_name;	//External file name.

	void SetStatus (EVMD_Status new_status);
	void ResetStatus (EVMD_Status new_status);
	EVMD_Status GetStatus () const;
	void SetLoaderStatus (int32 new_status);

	EVMD_Topology ();
	EVMD_Topology (const EVMD_Topology &);

	boolean SetDataFromFile ();

    public:
	EVMD_Topology (EVMD_BusDescriptor *parent);
	EVMD_Topology (const EVMD_Topology &other, EVMD_BusDescriptor *parent);
	~EVMD_Topology ();

	EVMD_BusDescriptor *GetParent ();

	unsigned32 DataDepth () const;
	void DataDepth (unsigned32 depth);


	void SetPathName(const char* pathname);
	void SetFileName(const char* filename);
	const char *GetFileName() const;

	int GetDataScrambler(int index) const;
	void Reset1To1Map (); 			//Reset the scrambler RAM to a 1 to 1 mapping.
	void Make1To1Map (int start, int end);  //Set specific locations of array to 1 to 1 mapping.

	void AddExpressionId (char *expr);

	boolean operator == (const EVMD_Topology &) const; 
	EVMD_Topology &operator = (const EVMD_Topology & other);

	void DebugDump(FILE *fout, int indent) const;
#if defined(PHASE_EXEC_LIB)
	boolean ExecPrep();
#endif
};


#if !defined(STAND_ALONE)

/* ***************************************************************************** */
/* EVM_Coord */

class EVM_Coord {
    public:
	EVM_Coord ();
	EVM_Coord (unsigned32, unsigned32);
	EVM_Coord (const EVM_Coord &other);
	~EVM_Coord ();

	EVM_Coord &operator = (const EVM_Coord &);
	boolean operator == (const EVM_Coord &) const;
	boolean operator != (const EVM_Coord &) const;

    	void Reset ();
    	void Set (unsigned32 row, unsigned32 col);
	void SetRow (unsigned32 row);
	void SetCol (unsigned32 col);

	unsigned32 GetRow () const;
	unsigned32 GetCol () const;

					/* Formats a string representing coordinate as: R#:C# */
	const char *Id () const;
	void Set (const char *str);	/* Programs class using same format as Id string */
    private:
    	unsigned32 Row;
    	unsigned32 Col;
}; 		

/* ***************************************************************************** */
/* EVM_Rect - rectangle handling service. This is done as a struct so it can
   be stored in a contiguous memory cache that is generated at run-time. As
   a struct, there is no constructor that will get fired off. */

struct EVM_Rect {
    public:
	void Init ();			/* Sets all points to zero */

	EVM_Rect &operator = (const EVM_Rect &other);
	EVM_Rect &operator += (const EVM_Coord &offset);
	EVM_Rect &operator -= (const EVM_Coord &offset);

	boolean operator == (const EVM_Rect &other) const;
	boolean operator != (const EVM_Rect &other) const;
	boolean operator < (const EVM_Rect &other) const;
	boolean operator > (const EVM_Rect &other) const;
	boolean operator <= (const EVM_Rect &other) const;
	boolean operator >= (const EVM_Rect &other) const;

					/* Valid if Top is less the Bottom, Left is less than Right */
	boolean Valid () const;

	boolean Within (const EVM_Coord &point) const;
	boolean Within (unsigned32 row, unsigned32 col) const;

	void Set (unsigned32 top, unsigned32 left, unsigned32 bottom, unsigned32 right);
	void Set (const EVM_Coord &top_left, const EVM_Coord &bottom_right);

	unsigned32 GetTop () const;
	unsigned32 GetLeft () const;
	unsigned32 GetBottom () const;
	unsigned32 GetRight () const;

	unsigned32 Top;
	unsigned32 Left;
	unsigned32 Bottom;
	unsigned32 Right;
};

/* ***************************************************************************** */
/* EVM_SectorDef */
/* This class is used to partition a physical memory into an array of two dimensional
segments called sectors. This is needed for redundancy analysis and repair. The class is 
used to store user inputs of intent and in that form the user can define a set of simlilar 
sectors that have a simple mathematical offset from each other. The MemoryDescriptor will 
use that intent and it's knowledge of the physical bounds of the memory to create an internal
array of SectorDefs that contain a single instance each. That data structure will also
sort all Redundant elements to the sectors that they cover. */

struct evM_SectorSetup {
    int Handle;
    unsigned32 NRows;		/* NRows and NCols show the size */
    unsigned32 NCols;
    EVM_Rect Area;
    int RowMod;
    int ColMod;
};

class EVM_SectorDef : public BaseSharedObject {
    public:
	EVM_SectorDef ();
	EVM_SectorDef (const EV_MemoryDescriptor &parent);
	EVM_SectorDef (const EVM_SectorDef &);
	~EVM_SectorDef ();

	EVM_SectorDef &operator = (const EVM_SectorDef &);
	boolean operator == (const EVM_SectorDef &) const;
	boolean operator != (const EVM_SectorDef &) const;

	void SetParent (const EV_MemoryDescriptor &parent);
	void SetNumber (int which);
	void StuffSetup (evM_SectorSetup &setup, int num) const;
	boolean Complete () const;
	void MarkDirty ();

				/* Number displayed by GUI representing sector number */
	int GetSectorNumber () const;

				/* RowSize and ColSize describe the size of the sector */
	void SetRowSize (unsigned32 size);
	unsigned32 GetRowSize () const;
	void SetColSize (unsigned32 size);
	unsigned32 GetColSize () const;

				/* Origin is a coordinate into the physical bitmap to place first instance
				   of the sector at. The NextRow and NextCol fields are used as offset
				   to the next sector. */
	EVM_Coord GetOrigin () const;
	EVM_Coord &GetOrigin ();

				/* The NumRowSectors and NumColSectors define arraying of the
				   sector definitions. It is assumed that the sectors are adjacent
				   on each axis. The Rows define the vertical stacking and the
				   Cols define the horzontal stacking. The sector numbers are computed
				   starting with top left going right first, then down. */
	void SetNumRowSectors (unsigned32 nrow);
	unsigned32 GetNumRowSectors () const;
	void SetNumColSectors (unsigned32 nrow);
	unsigned32 GetNumColSectors () const;
				/* return the total number sects defined here, nrowsects * ncolsects */
	unsigned32 GetNumSects () const;

			/* The following are obsolete and will be deleted */
				/* NumSects is used to define how many sectors this def represents */
	void SetNumSects (unsigned32 nsects);

    private:
	EVM_Coord SectSize;
	EVM_Coord Origin;
	unsigned32 NumRowSects;
	unsigned32 NumColSects;
	int SNumber;			/* sector number */
	EV_MemoryDescriptorPtr Parent;

	void UpdateNumbers () const;
};

/* ***************************************************************************** */
/* EVM_RedundancyDef */
/* 	This class keeps the definition of a single redundant memory that
	is used to repair the embedded memory under test. */
/* ***************************************************************************** */

struct EVM_RedundancySetup {
    short SectorHandle;
    short Handle;
  BITFIELD4(
	    unsigned int IsColElement : 1,
	    unsigned int IsSubRegion  : 1,
	    unsigned int DefNumber	: 15,
	    unsigned int NextElem	: 15
	    )
    unsigned32 NRows;
    unsigned32 NCols;
    EVM_Rect Area;

    boolean operator == (const EVM_RedundancySetup &) const;
};

class EVM_RedundancyDef : public BaseSharedObject {
    public:
	EVM_RedundancyDef ();
	EVM_RedundancyDef (const EVM_RedundancyDef &other);
	~EVM_RedundancyDef ();

	EVM_RedundancyDef &operator = (const EVM_RedundancyDef &);
	boolean operator == (const EVM_RedundancyDef &) const;
	boolean operator != (const EVM_RedundancyDef &) const;

	void SetParent (const EV_MemoryDescriptor &parent);
	void SetNumber (int which);
	boolean Complete () const;
	void StuffSetup (int def_num, EVM_RedundancySetup &, evM_SectorSetup &) const;
	boolean IsColumnRepair () const;

				/* Number displayed by GUI representing element number */
	int GetElementNumber () const;

				/* RowSize and ColSize describe the size of the repair element */
	void SetRowSize (unsigned32 size);
	unsigned32 GetRowSize () const;
	void SetColSize (unsigned32 size);
	unsigned32 GetColSize () const;

				/* Top Left describes the top-left coordinate of the area
				   that the element can repair */
	EVM_Coord GetTopLeft () const;
	EVM_Coord &GetTopLeft ();
				/* Bottom Right describes the bottom-right coordinate of the area 
				   that the element can repair */
	EVM_Coord GetBotRight () const;
	EVM_Coord &GetBotRight ();

				/* Repair modulo is an optional field that describes the modulo of
				   the placement of the repair element. It defaults to be the modulo
				   of the cell size (row and column size). */
	EVM_Coord GetRepairMod () const;
	EVM_Coord &GetRepairMod ();
				/* user repair solution, how to display solutions */
	EVM_SolutionDisplay GetSolutionDisplay () const;
	void SetSolutionDisplay (EVM_SolutionDisplay disp);
    private:
	EVM_Coord CellSize;		/* dimensions of repair cell */
	EVM_Coord SectorTL;		/* top left of repair sector */
	EVM_Coord SectorBR;		/* bottom right of repair sector */
	EVM_Coord RepairMod;		/* row and col modulo for where the repair can be placed */
	int ENumber;			/* element number */
	EVM_SolutionDisplay Disp;	/* Which points to display on solution */
	EV_MemoryDescriptorPtr Parent;

	void SetDirty ();
};

#endif // !defined(STAND_ALONE)

/**************************************************************************
			EVMD_BusDescriptor
	This class names the bus by means of a field attribute, and 
	describes the pin to APS bit assignment as well as the content of
	the scrambler RAM through the topological definition object.
 *************************************************************************/
class EVMD_BusDescriptor : public BaseSharedObject {
friend class EV_MemoryDescriptor;
    private:
        unsigned32      bus_size;               //Number of bits within the bus.
	EV_MemoryDescriptorPtr parent_ptr;		//Pointer to parent Memory Descriptor object.
	char		field_attribute;	//A one letter name of the bus.
	EVMD_BusType	bus_type;		//One of address, data, or control. This is a hint given 
						//the user, might not be the final bus type resolved.
#if !defined(STAND_ALONE)
	EV_Pgid		pin_group;		//pin group for the list_of_pins.
	BasePtrArray    list_of_pins;		//Indexed by bus bit number, content is BaseSymbolPtr.
	EVMD_Status 	status;			//This is the state of the object.
	EVMD_Topology	topology_def;		//Topological definition object (optional).
	EVM_ScramblerArray   scrambler_terms;	//Array of strings holding scrambler formula

	void SetStatus (EVMD_Status new_status);
	void ResetStatus (EVMD_Status new_status);
	EVMD_Status GetStatus () const;

        void ResetPinList (int index);
	void UpdatePinList ();

	EVMD_BusDescriptor () : list_of_pins(BASE_SHARED_SHMINFO), topology_def (this), scrambler_terms() {}
	EVMD_BusDescriptor (const EVMD_BusDescriptor &) : BaseSharedObject(), list_of_pins(BASE_SHARED_SHMINFO), topology_def (this), scrambler_terms() {}
#endif // !defined(STAND_ALONE)

    public:
	EVMD_BusDescriptor (BaseSymbol *parent);
	EVMD_BusDescriptor (const EVMD_BusDescriptor &other, BaseSymbol *parent);
	~EVMD_BusDescriptor ();

	unsigned32 BusSize () const;
	void BusSize (unsigned32 size);

	char FieldAttribute () const;
	boolean FieldAttribute (char attr);
	EV_MemoryDescriptor *GetParent ();

	EVMD_BusType BusType () const;

#if !defined(STAND_ALONE)

	void BusType (EVMD_BusType type);

	const char * BusTypeString() const;
        int32 GetPinListSize() const;
        EV_Pgid GetPinList(int index) const;
        const char *GetPinListStr(int index) const;
        boolean SetPinList(int index, EV_Pgid pgid);
        boolean SetPinList(int index, const char *pin_name);

		/* The following is an array of strings that are in parallel with the
		   pins of the PinList above. These strings represent boolean algebra
		   that is used to define the scrambling terms. The GUI should interface
		   with the GetScramblerTerm and SubmitScramberTerm methods. The Submit
		   method will do a syntax check, report any errors, return FALSE if anything
		   fails. */
	const char *GetScramblerTerm (int index) const;
  	boolean SetScramblerTerm (int index, const char *str);

	EVMD_Topology &Topology ();


	const EV_Pgid & GetPgid () const;

	EVMD_BusType ResolvedBusType ();		//Query the bus type of this field attribute.

	EVMD_BusDescriptor &operator = (const EVMD_BusDescriptor &other);

	void DebugDump(FILE *fout, int indent) const;

#if defined(PHASE_EXEC_LIB)
  	void SortTermBits(int &num_terms, const int max_terms, const int max_size, int term_bit_array[], const int default_term);
  	unsigned32 GetApsTerms(EV_MemoryDescriptor &mdesc, int pin_index);
  	unsigned32 GetApsLookup(int pin_index);
	boolean ExecPrep();
#endif

#endif // !defined(STAND_ALONE)
};


/**************************************************************************
			EVMD_BitIdentifier
	Bit identifiers is made up of a field attribute and a bit number
	pair, such as A0, A1 etc. This class is used by the bus sequence
	class in the list_of_states 2-D array.
 *************************************************************************/
class EVMD_BitIdentifier {

    public:
	EVMD_BitIdentifier (char attr = EVMD_NULL, const char *bit = "0");
	EVMD_BitIdentifier (const EVMD_BitIdentifier &other);
	EVMD_BitIdentifier (int);
	~EVMD_BitIdentifier ();

	char FieldAttribute () const;
	void FieldAttribute (char attr);

	int32 BitNumber () const;
	void BitNumber (const char *bit);
	boolean BitNumber (int bit_num);

	operator int () const;
	EVMD_BitIdentifier &operator = (const EVMD_BitIdentifier &other);
 
	EV_Pgid GetPgid(EV_MemoryDescriptor *mdes) const;
	boolean SetBitIdentifier(char *s, EV_MemoryDescriptor *mdes = NULL);
	char * GetBitIdentifier () const;

	boolean Valid ();	//Does the field identifier has meaningful content in it?

	void DebugDump (FILE *fout, int indent) const;

	static boolean ValidField (char FieldAttr);	/* Is is a normal Field Attribute */
	static boolean ValidAddrField (char FieldAttr);	/* Is it an address Field Attribute */
	static boolean Valid (char FieldAttr);		/* IS is either normal or address Attribute */

	    struct _I_{
		char field_attribute;
		char bit_number[4];
	    };

    private:
	union {
	    _I_ I;
	    char str[5];
	    int32 word;
	};
};

/* ***************************************************************************** */

#define EVM_MAX_DATA_ADDRESS	12	/* resolves to 4096 data bits, a little extreme but a limit */

class EVMD_DataAddress : public BaseSharedObject {
    public:
	EVMD_DataAddress (const EV_MemoryDescriptor *parent = NULL);
	EVMD_DataAddress (const EVMD_DataAddress &);
	~EVMD_DataAddress ();

	EVMD_DataAddress &operator = (const EVMD_DataAddress &);

	void SetParent (const EV_MemoryDescriptor &parent);
	const EV_MemoryDescriptor *GetParent () const;
	int GetRealNumDataBits () const			{ return NumDataBits; }

	int *Resolve (int nbits) const;

/* User interface methods for programming object */
		/* Set the number of data address bits. Should be a number
		   in the range of 1 - 8 but bigger values are possible. Enter
		   TR_NO_INT to clear the field. */
	void SetNumDataAddress (int32 num);

		/* Set the number of decoded data bits. By default it will be two
		   to the power of the NumDataAddress. But the user may need to
		   set it to be less. An example is NumDA = 6, the default value
		   of NumDB will be 64 but say the data bus is actually 44 bits
		   long, the user will want to specify this field. Enter TR_NO_INT
		   to clear this field. */
	void SetNumDataBits (int32 num);

		/* Assign one of the decoded data address values to a specific data
		   or output bit that is defined within the parent MemoryDescriptor. 
		   the data_address should be between 0 and NumDataBits. */
	void SetDecodedBit (int data_address, const EVMD_BitIdentifier &bit);

/* User interace methods for accessing object data */
		/* Will return 0 - n, the TR_NO_INT will not come back out */
	int GetNumDataAddress () const;
		/* Will return 0 - n, if set to TR_NO_INT the value returned
		   will be two to the power of NumDataAddress. */
	int GetNumDataBits () const;
		/* Will return an non Valid BitIdentifier if the data_address is not 
	 	   valid or if the decoded data bit is not defined. */
	EVMD_BitIdentifier GetDecodedBit (int data_address) const;
		/* Will stuff an array of available data or output bit handles from the parent
		   object. The caller must supply the array to be stuffed with the size
		   of that array. The routine will return the number of parameters stuffed.
		   A rule of thumb is to define the array size to EVMD_NUM_FIELD_BITS to
		   insure your code will properly scale. */
	int GetAvaliableDataBits (EVMD_BitIdentifier *data, int data_size) const;
		/* Will return a safe string representing the data address or will
		   return "" if it isn't valid. */
	const char *GetDataAddressName (int data_address) const;

	void DebugDump (FILE *fout, unsigned int indent, const char *filter = NULL) const;

        //Add this function to avoid hiding-base-function warning for workshop 6.0
	void DebugDump(FILE *file = stderr, int indent = 0) const;

    private:
	EV_MemoryDescriptorPtr Parent;		/* parent MemoryDescriptor object */
	int32 NumDataAddress;
	int32 NumDataBits;
	IntArray UserBits;
	IntArray DecodedBits;

	void SetStatus (EVMD_Status new_status) const;
};

#if !defined(STAND_ALONE)

/* ***************************************************************************** */
class EVMD_AddressTransform;		/* forward reference */
 
#define EVM_MAX_ADDR_TRANSFORM	32

class EVMD_TransformAxis {
    public:
	EVMD_TransformAxis (const EVMD_AddressTransform *parent = NULL, EVMD_ROWCOL_TYPE = EVMD_UNDEFINED);
	EVMD_TransformAxis (const EVMD_TransformAxis &);
	~EVMD_TransformAxis ();

	EVMD_TransformAxis &operator = (const EVMD_TransformAxis &);

	const EVMD_AddressTransform *GetParent () const;

	void DisableTopology ();
	void EnableTopology ();

	void SetNumAddress (int num);
	int GetNumAddress () const;

	void SetNumBits (int num);
	int GetNumBits () const;

	unsigned32 GetLookup (const EV_MemoryDescriptor &) const;

	void SetBitAssignment (int addr, const EVMD_BitIdentifier &bit);
	EVMD_BitIdentifier GetBitAssignment (int addr) const;

	boolean Resolve (const EV_MemoryDescriptor &) const;

	boolean SetTopologyTerm (int addr, const char *str);
	const char *GetTopologyTerm (int addr) const;

	void DebugDump (FILE *fout, unsigned int indent, const char *filter = NULL) const;
    private:
	EVMD_AddressTransformPtr Parent;		/* parent EVMD_AddressTransform object */
	EVMD_ROWCOL_TYPE Type;
	int32 NumAddress;
	int32 NumBits;
	IntArray BitAssignments;
	EVM_ScramblerArray TopologyTerms;
	boolean TopologyEnabled;
	IntArray ResolvedBits;

	const EV_MemoryDescriptor *GetParentDesc () const;
	void SetStatus (EVMD_Status new_status) const;
};

/* ***************************************************************************** */
 
class EVMD_AddressTransform : public BaseSharedObject {
    public:
	EVMD_AddressTransform (const EV_MemoryDescriptor *parent = NULL);
	EVMD_AddressTransform (const EVMD_AddressTransform &);
	~EVMD_AddressTransform ();

	EVMD_AddressTransform &operator = (const EVMD_AddressTransform &);

	void SetParent (const EV_MemoryDescriptor &);
	const EV_MemoryDescriptor *GetParent () const;

	boolean GetLookup (unsigned32 &row, unsigned32 &col) const;

	boolean Resolve () const;		/* Ready for lookup table generation */

/* User interface methods */
		/* Set number of address lines on specified axis, row or column. Enter TR_NO_INT
		   to clear this field. */
	void SetNumAddress (EVMD_ROWCOL_TYPE type, int num);
		/* Readback the number of address lines on a specified axis. If the value resolves
		   to TR_NO_INT the value of zero will be returned. */
	int GetNumAddress (EVMD_ROWCOL_TYPE type) const;

		/* Set the number of bits covered by the address lines on a specified axis. The
		   default value is TR_NO_INT. */
	void SetNumBits (EVMD_ROWCOL_TYPE type, int num);
		/* Readback the number of bits covered by the address lines on a specfied axis.
		   If the value resolves to TR_NO_INT two to the power of the number address 
		   lines will be returned. */
	int GetNumBits (EVMD_ROWCOL_TYPE type) const;

		/* Make a bit assignment on a specified address line of a specified axis. */
	void SetBitAssignment (EVMD_ROWCOL_TYPE type, int addr, const EVMD_BitIdentifier &bit);
		/* Read a bit assignment on a specified address line of a specified axis. */
	EVMD_BitIdentifier GetBitAssignment (EVMD_ROWCOL_TYPE type, int addr) const;
		/* Will stuff an array of available address and data address bits from parent
		   object. The caller must supply the array to be stuffed with the size
		   of that array. The routine will return the number of parameters stuffed.
		   A rule of thumb is to define the array size to four times EVMD_MAX_ADDRESS_BIT 
		   to insure your code will properly scale. */
	int GetAvaliableBits (EVMD_BitIdentifier *data, int data_size) const;

		/* Change the topology string for the specified line of the specified
		   axis and return TRUE if the it is syntactically correct. In EV_LIB
		   this method will post warnings and errors to user via error tool. */
	boolean SetTopologyTerm (EVMD_ROWCOL_TYPE type, int addr, const char *str);
		/* Readback of the topology string. */
	const char *GetTopologyTerm (EVMD_ROWCOL_TYPE type, int addr) const;

	const char *GetAddrBitName (EVMD_ROWCOL_TYPE type, int addr) const;

	void DebugDump (FILE *fout, unsigned int indent, const char *filter = NULL) const;

        //Add this function to avoid hiding-base-function warning for workshop 6.0
        void DebugDump(FILE *file = stderr, int indent = 0) const;

    private:
	EV_MemoryDescriptorPtr Parent;		/* parent MemoryDescriptor object */
	EVMD_TransformAxis Row;
	EVMD_TransformAxis Col;

	void SetStatus (EVMD_Status new_status) const;
	friend class EVMD_TransformAxis;
};

/* ***************************************************************************** */
/* EVM_SolutionResults */
/* This class is used to store the solution results of redundancy algorithm
   execution. */
 
class EVM_SolutionResults {
    public:
        EVM_SolutionResults ();
        EVM_SolutionResults (const EVM_SolutionResults &);
        ~EVM_SolutionResults ();
 
        EVM_SolutionResults &operator = (const EVM_SolutionResults &);

	const EVM_Coord &GetPlacement () const;
	int GetSectorHandle () const;
	const EVM_Rect &GetSector () const;
	int GetRepairHandle () const;
	const EVM_Rect &GetRepair () const;
	EVM_SolutionDisplay GetDisplay () const;
 
	void Print (FILE *fp) const;

	void Zap ();
        boolean Valid () const;
    private:
	short SectorHandle;
	short RepairHandle;
	short DisplayOut;
	short DisplayRef; 
	EVM_Coord TopLeft;
	EVM_Rect Sector;
	EVM_Rect Repair;
};
 
class EVM_SolutionArray {
    public:
        EVM_SolutionArray ();
        EVM_SolutionArray (const EVM_SolutionArray &);
        ~EVM_SolutionArray ();
 
        EVM_SolutionArray &operator = (const EVM_SolutionArray &);
 
        EVM_SolutionResults &operator [] (int which);
        const EVM_SolutionResults &operator [] (int which) const;
 
    private:
        IntArray Arr;
};
 
/* ***************************************************************************** */

#endif // !defined(STAND_ALONE)

/**************************************************************************
			EV_MemoryDescriptor
	This is a setup object that is used to describe the imbedded
	memory for a specific part under test.
 *************************************************************************/

enum EVm_CacheCells {
    EVm_FailPin,
    EVm_NumSites,
    EVm_FlmPgid,
    EVm_NumBits,
    EVm_StartLookup
};

struct EVm_BitLookup {
    int16 DBit;
    int16 Site;
};

#define EVm_MEM_ALG_MARKER	0x80000000

//------------------------------------------------------------------------------
struct EVM_AddrLookupData
{
      EVM_AddrLookupData( int        NumRows = 0,
                          int        NumCols = 0,
                          int        sizeOfX = 0,
                          const int* XValues = NULL,
                          int        sizeOfY = 0,
                          const int* YValues = NULL,
                          int        sizeOfZ = 0,
                          const int* ZValues = NULL,
                          int        sizeOfQ = 0,
                          const int* QValues = NULL,
                          int        sizeOfR = 0,
                          const int* Rows    = NULL,
                          int        sizeOfC = 0,
                          const int* Cols    = NULL );
      ~EVM_AddrLookupData();

      // since six arrays must either have the same amount of indexes or a
      // single value, return the number of indexes, or -1 if the six arrays do
      // not have the same amount of indexes.
      int numberOfIndexes() const;

      bool isNumRowsWithinRange() const { return(( 0 <= NumRows ) && ( NumRows < 32 )); }
      bool isNumColsWithinRange() const { return(( 0 <= NumCols ) && ( NumCols < 32 )); }

      // For each individual value within the six arrays, check to see that all
      // the values in each cell are within range for given memory descriptor
      bool isAnyValueWithinRange( EV_MemoryDescriptor* memDesc ) const;

      int        NumRows;
      int        NumCols;
      int        sizeOfX;
      const int* XValues;
      int        sizeOfY;
      const int* YValues;
      int        sizeOfZ;
      const int* ZValues;
      int        sizeOfQ;
      const int* QValues;
      int        sizeOfR;
      const int* Rows;
      int        sizeOfC;
      const int* Cols;
};

class EV_MemoryDescriptor : public BaseSymbol {
    private:
        friend class FLMLookupData;
  
	EVMD_BusDescriptorArray	bus_descriptor_array;	// Array of bus descriptor objects.
	int			num_bus_descriptors;	// Number of bus descriptor objects.

#if !defined(STAND_ALONE)
	EVMD_Status 		status;			// Status of this object.
	char			resource_map[EVMD_MAX_FIELD_CHARACTER];	
							// This is a jump table indexed by field attribute.
							// Content specify the hardware resource associated
							// with a field attribute.
  	int 			aps_array_size;
  						// Tell how big each of the following aps are.
	IntArray 		aps_pin_num;	
						// Tell which tester pin is assigned to each aps bit.
  						// Will dynamically allocate for bus size.
	IntArray 		aps_terms;     
  					      	// Tell which terms assigned to each aps bit.
  						// Will dynamically allocate for bus size.
  	IntArray 		aps_lookup;
  						// Holds the terms lookup table for each aps bit.
						// Will dynamically allocate for bus size.

	char			aps_assignment[EV_MAX_POSSIBLE_TESTER_PINS];
						// Tell which tester pin is assigned to which aps bit. Each
						// element represent a tester channel, with a aps bit number or
						// a -1 as its content. 
	char			flm_assignment[EV_MAX_POSSIBLE_TESTER_PINS];
						// Tell which tester pin is assigned to which flm bit. Each
						// element represent a tester channel, with a flm bit number or
						// a -1 as its content. 
	int32			reload_id;	// An unique id per object for reloading purposes.
						// Down in the TPA, it uses this id to determine whether
						// a resource is in use by multiple clients, and hence
						// making reloading necessary. 
	int32			loader_mode;	// This tells wether the object and the hardware are in sync.
	int32			x_bus_size;
	int32			data_size;

	char			log_output[EVMD_MAX_OUTPUT_BIT];
						// Tells whether to collect fail into bit map object
						// for this bit.
        const char             *pattern_name;   // pattern name for error messages
		/* Bitmap fail processing information */
	EVMD_FailCollectMode	bitmap_config;

	EVM_SectorDefArray 	SectorDefs;	// user sector (region) definitions
	EVM_RedundancyDefArray 	RedundancyDefs;	// user redundancy definitions
	ExprPtr			TotalFails;	// early termination limit
	ExprPtr			DUTLatency;	// pipeline through the DUT
	Expr2dArray 		CountLookup;	// Exprs used to resolve X, Y, Z, and DA from count
	int			MemId;		// Unique number for each MemoryDescriptors
	IntArray		CacheData;	// Run-time cache data
	EVMD_DataAddress	DataAddress;	// data address encoding
	EVMD_AddressTransform	AddrTransform;	// address transform for physical bitmap
	int			AddrRegisters[EVMD_NUM_ADDR_REGS];	// Storage for building lookup tables
	evM_AddressPack		PackedAddrs;	// Address config needed for BitMaps
	evM_LargeIntArray	LogToPhys;	// Logical to Physical lookup
	evM_LargeIntArray	PhysToLog;	// Physical to logical lookup
	sm_chrptr		LookupFile;	// User defined physical to logical lookup file
	EV_BitMapViewType  	DefaultView;	// Default user perspective
	EVM_RepairSolution	RepairSolution;	// User's repair solution decision
	EVM_SolutionRef		SolutionRef;	// local or global coordinates on solution display
	IntArray		CachedSectors;	// Cached sector setups
	Int2dArray		CachedRed;	// Cached redundancy setups

	boolean ParseLookupFile (FILE *fp);	// Load Logical to Physical lookup
	FILE *GetLookupFilePtr (boolean rd = TRUE, const char *fname = NULL) const;	// Check for valid file and open it

	boolean ResolveSectors ();
	boolean ResolveRedundancy ();
	void CheckDefaultRedundancy ();		/* Checks to see if virtual memory resident redundancy 
						   code tracks the shared memory data structure. */

	int GetFLMYSizes (int &Xsize, int &Ysize, int &Zsize, int &Dsize) const;
	void UpdatePackedAddr () const;

       // To remove warning EV_MemoryDescriptor::SetStatus hides the 
       // function BaseSymbol::SetStatus(const EVO_SymStatus&).
        void SetStatus(const EVO_SymStatus &) {  EV_ASSERT0(FALSE ,"Method not defined");  }

       // To Remove warning EV_MemoryDescriptor::ResetStatus hides the 
       // function BaseSymbol::ResetStatus(const EVO_SymStatus&).
        void ResetStatus(const EVO_SymStatus &) { EV_ASSERT0(FALSE ,"Method not defined"); }

	virtual void DebugDump__vtl(FILE *fout=stderr, unsigned int indent = 0,
					const char* selector = NULL) const;


#if defined(PHASE_EXEC_LIB)
        boolean GetBusDescriptorTesterChannels(EVMD_BusDescriptor *bus_desc, std::vector<int> &TesterChans);
        boolean PatGensMixAPGDataFields(int size, EVMD_BusDescriptorPtr *array);
	boolean HasInvalidUinst(int size, EVMD_BusDescriptorPtr *array);
	boolean Uses32BitModeAndDvm(int size, EVMD_BusDescriptorPtr *array);
	boolean Uses32ChanMode(int size, EVMD_BusDescriptorPtr *array);
        boolean UsesLowerAndUpperPinsOnDiffApgDutPins(int size, EVMD_BusDescriptorPtr *array);
	virtual boolean ExecPrep__vtl();
	virtual boolean Execute__vtl();
#endif

#else
        // STAND_ALONE version data members
        int DUTLatency;
  
        void SetStatus(int) { }

#endif // !defined(STAND_ALONE)

    public:
	EV_MemoryDescriptor (const char *name = NULL);
	~EV_MemoryDescriptor ();

	const EVMD_BusDescriptor * BusDescriptor (int which) const;
	EVMD_BusDescriptor * BusDescriptor (int which);


		/* The DUT Latency parameter is an integer from zero to n. */
	int32 GetDUTLatency () const;
	void SetBusDescriptor(int index, EVMD_BusDescriptor *bus_desc);

	boolean UsedFieldChar(char c);

	int LookupAddressBit (char *str) const;
	int GetBitValue (int LookupBit) const;

	const EVMD_BusDescriptor * BusDescriptor (EVMD_BusType which) const;
	EVMD_BusDescriptor * BusDescriptor (EVMD_BusType which);
	const EVMD_BusDescriptor * BusDescriptor (char field_attribute) const;
	EVMD_BusDescriptor * BusDescriptor (char field_attribute);

#if !defined(STAND_ALONE)
	EV_MemoryDescriptor (const EV_MemoryDescriptor &other);



	unsigned int BusSizeOfFieldChar(char c);

							// SHMNULL if not found
	void InsertBusDescriptor(int index, EVMD_BusDescriptor *bus_desc);

	EVMD_DataAddress &GetDataAddress ();
	const EVMD_DataAddress &GetDataAddress () const;

	EVMD_AddressTransform &GetAddressTransform ();
	const EVMD_AddressTransform &GetAddressTransform () const;

	boolean AddBusDescriptor (const EVMD_BusDescriptor &bus_descriptor);	
							// Overwrite an existing bus 
							// descriptor object or append a new one
	boolean RemoveBusDescriptor (int which);

 	int NumBusDescriptors () const;

	void Logging (int index, boolean log_this_bit);
							// Assign field attributes to tester resources.
							// Resource determined by the apg pattern micro 
							// instruction parser.
	EVMD_BusType ResolvedBusType (char field_attribute);	
							// Translate a bit identifier into an aps bit number.
							// Used for loading the hardware.
  	int ApsBitSelect (const EVMD_BitIdentifier &identifier);
  							// Translate a bit identifier into bit select value.
  							// Used for laoding hardware
  	void PreSizeApsVars(int bus_size);		// Presize the size of the var arrays
        void SetApsVars(int pin_num, unsigned32 term, unsigned32 lookup);
                                                        // Plug the APS variables into arrays for the Memory Descriptor.
  	void ClearApsVarsPin(int pin_num);
  							// Cear the given pin of all aps terms and lookup.
	void SetStatus (EVMD_Status new_status);
	void ResetStatus (EVMD_Status new_status);
	EVMD_Status GetStatus () const;

	void SetLoaderStatus (int32 new_status);
	char *FlmAssignment ();

		/* The Total Fails parameter is an integer from zero to n. */
	int32 GetTotalFails () const;
	void SetTotalFails (int num);
	void ClearTotalFails ();
	const Expr *GetTotalFailsExpr () const;
	Expr *ObtainTotalFailsExpr ();			/* Will allocate expr if needed */
	void UpdateTotalFails () const;			/* used to sync the default of TotalFails */

	void ClearDUTLatency ();
	const Expr *GetDUTLatencyExpr () const;
	Expr *ObtainDUTLatencyExpr ();			/* Will allocate expr if needed */

		/* The Address Lookup fields is an array of two output expressions, one
		   for the X address and one for the Y address. The array is user defined
		   and usable range starts at index 1. The GUI should not present index
		   zero as a programable field but the first index must be labeled as row
		   1 (because the user is referencing these from thier patterns). Index
		   zero is the default condition. The expressions will be forced to be
		   outputs of type EXPR_REAL. */
	int NumAddressLookup () const;			/* Number including un-used zero slot */
	const Expr *GetAddressLookup (EVMD_ADDRESS_TYPE, int which) const;
	Expr *ObtainAddressLookup (EVMD_ADDRESS_TYPE, int which);	/* Will allocate expr if needed */ 


				/* redundant element descriptions */
	int NumRedundancyDef () const;
	EVM_RedundancyDef &ObtainRedundancyDef (int which);
    	EVM_RedundancyDef &InsertRedundancyDef (int which);
	const EVM_RedundancyDef *GetRedundancyDef (int which) const;
	void DeleteRedundancyDef (int which);
	EVM_RedundancySetup *GetRedundancySetup (int sectindex, int &num_setups, int &numr, int &numc) const;

				/* physical memory sector description */
	int NumSectorDef () const;
	EVM_SectorDef &ObtainSectorDef (int which);
    	EVM_SectorDef &InsertSectorDef (int which);
	const EVM_SectorDef *GetSectorDef (int which) const;
	void DeleteSectorDef (int which);
	void UpdateDefNumbers () const;
	void MarkSectorsDirty ();
	evM_SectorSetup *GetSectorSetup (int &num_setups) const;

		/* Will stuff the file with the resolved lookup */
	void SaveLookupToFile (const char *file_name) const;
		/* By setting this, the user wants to control the logical to physical lookup */
	void SetLookupFileName (const char *file_name);
	const char *GetLookupFileName () const;

		/* User repair solution, default algorithm or user defined method */
	EVM_RepairSolution GetRepairSolution () const;
	void SetRepairSolution (EVM_RepairSolution rsol);

		/* user repair solution, how to adjust coordinates, local or global */
	EVM_SolutionRef GetSolutionRef () const;
	void SetSolutionRef (EVM_SolutionRef ref);

		/* User default view, logical or physical */
	EV_BitMapViewType GetDefaultView () const;
	void SetDefaultView (EV_BitMapViewType view);
	EV_BitMapViewType GetRealDefaultView () const;

		/* Default redundancy support */
#if defined(PHASE_EXEC_LIB)
#endif
	boolean GenerateLookups () const;	// Build Logical to Physical lookups

	int GetMemId () const;

	EVm_BitLookup *GetLookupInfo (int &numbits);

	evM_AddressPack &GetPackedAddrs () const;

	boolean GetPhysical (int xval, int yval, int zval, int dval, int &row, int &col) const;

  	int LookupAddressBitFromTermNum (const int term_bit, const char FieldAttr) const;
	int GetAddressPosition (char FA) const;
  	int GetBitNumber (int lookup_bit, char &Faddr) const;
	void SetRegister(int, int);
  	void SetRegisterBit(int num_terms,int term_array[], unsigned32 value);

	EV_MemoryDescriptor &operator = (const EV_MemoryDescriptor &);
	// Force the entire memory descriptor object to 
							// reload using the current object content.
      boolean SetAddressLookup( const EVM_AddrLookupData& addrLookupData );
#endif // !defined(STAND_ALONE)


};



//==========================================================================
// This class is used to read and write the FLM Lookup Data which is stored
// in the evM_LookupArray object.
//==========================================================================
class FLMLookupData : public EVf_Section {

public:

  //------------------------------------------------------------------------
  // Constructor used for writing data to the .epf file.
  //------------------------------------------------------------------------
  FLMLookupData(const evM_LookupArray* flmlookup, EV_MemoryDescriptor* mem_desc); 

  //------------------------------------------------------------------------
  // Constructor used for reading data from the .epf file.
  //------------------------------------------------------------------------
  FLMLookupData (evM_LookupArray* flmlookup, const EV_MemoryDescriptor* mem_desc);

  //------------------------------------------------------------------------
  // Destructor
  //------------------------------------------------------------------------
  ~FLMLookupData (); 

  //------------------------------------------------------------------------
  // Reads the data from the .epf file into the FLMLookup object (passed in
  // via the constructor).  Returns number of bytes read (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexRead(); 

  //------------------------------------------------------------------------
  // Writes the data in the FLMLookup object (passed in via the constructor)
  // to the .epf file. Returns the number of bytes that were written.
  // (0 if an error occured).
  //------------------------------------------------------------------------
  int FlexWrite(); 


  //------------------------------------------------------------------------
  // Displays the contens of the FLMLookupData object.
  //------------------------------------------------------------------------
  void DebugDump(FILE *, unsigned int) const {}

  //------------------------------------------------------------------------
  // Returns a string which contains the name of the object.
  //------------------------------------------------------------------------
  const char* Id() const; 
  
  //------------------------------------------------------------------------
  // Returns TRUE if the memory descriptor bus sizes read from the file
  // are compatible with the shared memory MemoryDescriptor.
  //------------------------------------------------------------------------
  boolean GetFLMLookupValidFlag() { return FLMLookupValid; }
  
private:
  evM_LookupArray*  flm_lookup;
  EV_MemoryDescriptor* memory_desc;
  boolean FLMLookupValid;

  //------------------------------------------------------------------------
  // Disable the copy constructor
  //------------------------------------------------------------------------
  FLMLookupData(const FLMLookupData &obj);
  
  //------------------------------------------------------------------------
  // Disable the operator= function
  //------------------------------------------------------------------------
  FLMLookupData &operator=(const FLMLookupData &obj);
  
};






#endif

#if defined(TPA)

#if !defined(STAND_ALONE)
 
#if !defined(TR_TYPEDEFS)
#include <tr_typedefs.h>
#endif
#if !defined(TESTER_CONFIG_H)
#include <tester_config.h>
#endif
#if !defined(PATTERN_LOAD_H)
#include <pattern_load.h>
#endif
#ifndef TPA_CONTEXT_H
#include <tpa_context.h>
#endif
#if !defined(TPA_TEST_CONTEXT_H)
#include <tpa_test_context.h>
#endif

#if !defined(VX6_MEMORY_DESCRIPTOR_HXX)
#include <Vx6_MemoryDescriptor.hxx>
#endif


class evW_APS_ReloadId {
private:
    int RId;				/* My ID */
    char *Name;				/* Pattern Sequence name */
    int Users;				/* number of users */
protected:
    void *Data;				/* Pointer to Tester Specific information */
    int DataSize;			/* Size of that data in bytes */

private:
    evW_APS_ReloadId (const evW_APS_ReloadId &);
    void operator = (const evW_APS_ReloadId &);

    static evW_APS_ReloadId **Arr;
    static int ArrSize;
    static int NumIds;
public:
	evW_APS_ReloadId (int id = -1, const char *name = NULL);
	~evW_APS_ReloadId ();

	int GetId () const;
	const char *GetName () const;
	void IncUsers ();

	static int AllocateId (const char *name);
	static int FindId (const char *name, boolean BumpUsage = TRUE);
	static evW_APS_ReloadId *GetIdRec (int id);
	static evW_APS_ReloadId *CreateIdRec (int id, const char *name);

	static int SSCreate ();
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

struct evW_TS_APS_SSIdData {
	int DataId;
        BITFIELD3(		                 //Bank number or stored state id for a particular resource.
		  unsigned int AddressType : 1,	      //Primary (0) or secondary address (1) for the scrambler RAM.
		  unsigned int Type        : 4,       //Resource type.
		  unsigned int ReloadId    : 27	      //Reload id passed in from the TC. This is used to compare 
		  )
				//with the existing reload id occupying a certain resource 
				//to determine if reloading is needed.
 
	void Execute ();	//Execute the stored state or select the bank.
	void Attach ();
	void Detach ();
	void Delete ();		//Clear out the stored state.
};

class evW_TS_APS_ReloadRec {
    private:
        int NumIds;			//Number of used ids.
        int NumAlloc;			//Size of memory allocated so far.
        int Tcid[MAX_TEST_HEAD];	//For multiple test head tracking.
        boolean BankDone;		//Allow for one bank selection per record/reload id.
        evW_TS_APS_SSIdData *Ids;	//A list of stored state ids belonging to the same reload id.
    public:
        evW_TS_APS_ReloadRec ();
        ~evW_TS_APS_ReloadRec ();
        int GetNumIds () const                  { return NumIds; }
        evW_TS_APS_SSIdData *GetIds ()         { return Ids; }
        int AddId (EVMD_APS_LDR_TYPES type, int bus_type, int RId, int Data);
 
        void Execute ();		//Execute all stored states.
        void Attach ();
        void Detach ();
        void Reset ();			//Reset all stored states.
        boolean TcidUsed (int tcid) const;
 
        boolean IsBankDone () const             { return BankDone; }
};

class evW_TS_APS_Reload : public evW_APS_ReloadId {
    public:
        evW_TS_APS_Reload (int id, const char *name) : evW_APS_ReloadId (id, name) { }
        ~evW_TS_APS_Reload () { }
 
        evW_TS_APS_ReloadRec *GetRec ()        { return (evW_TS_APS_ReloadRec *) Data; }
        void SetRec (evW_TS_APS_ReloadRec *);
 
        virtual void Execute ();
        virtual void Reset ();
        virtual void ReadyForDelete ();
        virtual void Attach ();
        virtual void Detach ();
        virtual boolean TcidUsed (int tcid) const;
};

/* ***************************************************************************** */

#endif // !defined(STAND_ALONE)

#endif			/* #if defined(TPA) */

#endif			/* #if !defined(MEMORY_DESCRIPTOR_HXX) */
