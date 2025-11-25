#ifndef STATE_MACHINE_HXX
#define STATE_MACHINE_HXX

#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

#include <limits.h>

#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#include <SAPatCompile/StandAlonePrimitives.hxx>
#endif

#else
// The object is to be build for use in shared memory


#if !defined(INTSTACK_HXX)
#include <IntStack.hxx>
#endif


#endif // defined(STAND_ALONE)

#if !defined (SHMPTRNAMEPOOL_HXX)
#include <ShmptrNamePool.hxx>
#endif

#include <array_typedefs.hxx>

#define DFA_DEFAULT_REALLOC_SIZE 1000
class EVD_StateDataId                               /* Used to identify a piece of data stored externally to the state machine. When
                                                    a piece of data is inserted (see below), an EVD_DataId is allocated for it, and
                                                    from then on, all communication about this data happens with the EVD_StateDataId */
{
    public:
        EVD_StateDataId(int id);
        EVD_StateDataId(const EVD_StateDataId &id);
        EVD_StateDataId();
        void operator=(const EVD_StateDataId &id);
        operator int() const;
        boolean Valid() const;
    protected:
        int Id;
};

struct EVD_StateInfo
{
    public:
        void Init(int alphabet_size);               /* Initialize the memory for this state. This sets DataId = INT_MIN, 
                                                    UsageCount = 0, AcceptCount = 0, NextState[ii] = INT_MIN for all
                                                    0 <= ii < alphabet_size */
        const EVD_StateDataId &GetDataId() const;
        void SetDataId(const EVD_StateDataId &id);

		void SetNextState(int input, int state);
		void ResetNextState(int input);

        void IncAcceptCount(int incr_by = 1);       /* First increment the usage count by 'incr_by', then return the value to the caller */
        void DecAcceptCount(int decr_by = 1);       /* First decrement the usage count by 'decr_by', then return the value to the caller */
        int GetAcceptCount() const;                 /* Return the usage count to the caller */

        void IncUsageCount(int incr_by = 1);        /* First increment the usage count by 'incr_by', then return the value to the caller */
        void DecUsageCount(int decr_by = 1);        /* First decrement the usage count by 'decr_by', then return the value to the caller */
        int GetUsageCount() const;                  /* Return the usage count to the caller */

        int GetNextState(int which) const;           /* The assumption made here is that which is within the size of the alphabet.
                                                    Note that this must be ensured by the consumer of this class (EVD_StateMachine). */
    private:
        EVD_StateDataId DataId;                     /* This is the interface to the external world. This DataId is used
                                                    externally to get to the data that resolved to this state. This should
                                                    NEVER be less that zero (that is it is always in a valid state). If
                                                    The usage count goes to zero, then this EVD_StateInfo should be freed
                                                    up. */
        int AcceptCount;                            /* How many symbols are accepted at this state. This is just for bookeeping,
                                                    and can be used during debug dump. This indicates the number of symbols that
                                                    map to this state, and there should be some sort of consistancy with
                                                    the external world here. */
        int UsageCount;                             /* How many symbols currently use this state. When the UsageCount goes
                                                    to zero, this state may be deleted. So on successful Insert() operation 
                                                    (see below), Each time a state is encountered, bump this count. On successful
                                                    Delete, decrement this usage count each time a state is encountered. */
        int NextState[1];                           /* For a given input symbol, NextState[symbol] gives the next state to go to
                                                    in the state machine. If NextState[symbol] == INT_MIN, then no state is available.
                                                    The array size here is really more than one, but this is a trick used to fool the
                                                    compiler. */
};

class EVD_StateMachine : public BaseSharedObject    /* This class implements a DFA (Deterministic Finite Automota) state machine
                                                    while is general purpose, and exists in shared memory */
{
    public:
        EVD_StateMachine(int alphabet_size = UCHAR_MAX, int realloc_size = DFA_DEFAULT_REALLOC_SIZE);
        ~EVD_StateMachine();
        const EVD_StateDataId &Insert(const char *value, int size = -1, int incr_by = 1);
                                                    /* value points to an arbitrary block of size bytes. On successful insertion,
                                                    returns a valid DataId. A -1 size indicates a NULL termination of value */
        void Delete(const char *value, int size = -1, int decr_by = 1);
                                                    /* see comments for Insert() */
        const EVD_StateDataId &Find(const char *valid, int size = -1);
                                                    /* see comments for Insert() */
		void DumpInfo(FILE *file = stderr, int indent = 0) const;
		void StateDump(int state, FILE *file = stderr, int indent = 0, boolean print_titles = (boolean)TRUE) const;
		void DumpAlphabet(FILE *file = stderr, int indent = 0) const;
        void DebugDump(FILE *file = stderr, int indent = 0) const;
                                                    /* Print out the state machine in tabular format */
    private:
        IntStack FreeDataId;                        /* Stack of free DataId's. If the stack is empty (i.e. the Pop() operation
                                                    returns INT_MIN), then the next free spot is at StateInfo.LargestDefined()+1 */
        IntStack FreeState;                         /* Stack of the free states for the DFA. If the stack is empty, the next free
                                                    state is LargestState + 1 */
        EVD_StateInfoPtr  Machine;                             /* This is a two dimensional array of integers. The horizontal index is the
                                                    next input symbol (any ascii character), and the vertical index is the state.
                                                    This can be pictured as Machine[state][input_symbol], but it is more complicated
                                                    than that. */
        EVD_StateInfo *VMachine;             	/* This is used as a static buffer for the virtual address of Machine. This is only
                                                    valid within the context of a method call to an object, and must be reset every
                                                    time such a method is entered */
        int NumUsedStates;                          /* This starts out at 0 (i.e. there are no active states). If the FreeState
                                                    stack (above) is empty, use NumUsedStates as the next available spot, incrementing
                                                    NumUsedStates */
        int NumStates;
        int NumDataIds;                             /* how many dataids have been used so far */
        int InputAlphabetSize;                      /* How many characters are in the input alphabet */
        int RowSize;                                /* Given the InputAlphabetSize, then RowSize =
                                                    sizeof(EVD_StateInfo) + (InputAlphabetSize-1)*sizeof(int). The minus one
                                                    is because of the int Next[1] in the EVD_StateInfo data structure above.*/
		int ReallocSize;							/* How many states should be allocated at a time */
        char InputAlphabet[UCHAR_MAX];              /* This is a mapping of the ascii character set to some set of numbers from 0
                                                    to UCHAR_MAX. Each input character is mapped through this before use in the
                                                    state machine. To start with, this is set up such that 
                                                    InputAlphabet[letter] = letter % alphabet_size, where alphabet_size is passed
                                                    into the constructor */
        static const EVD_StateDataId ErrId;         /* Used as the return value when operations such as Insert(), Delete(), and
                                                    Find() fail */
        int AllocState();                           /* Allocate a new state, and return which state it is */
        void DeallocState(int which);
        EVD_StateDataId AllocDataId();
        EVD_StateInfo &GetState(int state);       /* Get the address of the `which`th state, offset from `VMachine`. */
        void SetVMachine();
};

inline EVD_StateDataId::
EVD_StateDataId(int id) : Id(id) 
{
}

inline EVD_StateDataId::
EVD_StateDataId(const EVD_StateDataId &id) : Id(id.Id) 
{
}

inline void EVD_StateDataId::
operator=(const EVD_StateDataId &id) 
{
    Id = id.Id;
}

inline EVD_StateDataId::
operator int() const
{
    return Id;
}

inline boolean EVD_StateDataId::
Valid() const 
{
    return boolean(Id >= 0);
}

inline const EVD_StateDataId &EVD_StateInfo::
GetDataId() const 
{
    return DataId;
}

inline void EVD_StateInfo::
SetDataId(const EVD_StateDataId &id) 
{
    DataId = id;
}

inline void EVD_StateInfo::
IncAcceptCount(int incr_by) 
{
    AcceptCount += incr_by;
}

inline void EVD_StateInfo::
DecAcceptCount(int decr_by) 
{
    AcceptCount -= decr_by;
}

inline int EVD_StateInfo::
GetAcceptCount() const 
{
    return AcceptCount;
}

inline void EVD_StateInfo::
IncUsageCount(int incr_by) 
{
    UsageCount += incr_by;
}

inline void EVD_StateInfo::
DecUsageCount(int decr_by) 
{
    UsageCount -= decr_by;
}

inline int EVD_StateInfo::
GetUsageCount() const 
{
    return UsageCount;
}

inline void EVD_StateInfo::
SetNextState(int input, int state)
{
	NextState[input] = state;
}

inline void EVD_StateInfo::
ResetNextState(int input)
{
	NextState[input] = INT_MIN;
}

inline int EVD_StateInfo::
GetNextState(int which) const 
{
    return NextState[which];
}

inline EVD_StateDataId EVD_StateMachine::
AllocDataId()                                       /* Allocate a new state, and return which state it is */
{
    int id = FreeDataId.Pop();
    if (id < 0)                                     /* stack is empty */
        id = NumDataIds++;
    return EVD_StateDataId(id);
}

/************************************************************************
	structure to keep track of the size of the shared memory allocated
 ************************************************************************/
struct OverlapSymHdr {
	int	alloc_num; //total number of bytes allocated
	int	used_num;  //total number of bytes allocated that are used
};

/************************************************************************
	this class has two functions:
	1) to keep track of the overlaping symbols from the state machine;
		the state machine may assign the same id to two different
		strings.
	2) to keep track of the usage count for each symbol added.

	this class behaves like a shmptr_1d_array using a shmptr,
	the OverlapSymHdr structure is inserted as the first field in the
	shared memory to keep track of the need to resize, and the rest
	of the contigious memory are where the data are stored.  as a 
	result, the operator[] always skip over the header information.
 ************************************************************************/
class OverlapSymbols : public shmptr  {  // not fixing this for now -BB
public:
	OverlapSymbols();
	~OverlapSymbols();

	int GetSize();
	void Squeeze(int index);
	int *operator [](int index);
};

/************************************************************************
	this class is similar to the EVD_StateMachine, but it will assign 	unique id to different strings even if the width of the state ma
	chine is smaller than UCHAR_MAX.

	in addition, this class utilize the ShmptrNamePool class to store
	the strings that are added into a contigious shared memory. 
	duplicate strings are entered into the ShmptrNamePool once, but 
	the usage count is incremented.

	as a result, this class provides both fast string lookup as well
	as ease of writing out the content to file.

	The mechanism is to insert a symbol into both the EVD_StateMachine
	and the ShmptrNamePool. The EVD_StateMachine will return a state 
	id that might not be unique across different strings while the 
	ShmptrNamePool always return unique pool ids for different 
	strings. The two id information are kept track of by a 2D array,
	with one dimemsion indexed by the state id, and the other
	dimemsion by the pool id.  This is how collision of state ids for
	two or more symbols are kept track of.  Customer of this class 
	will always be returned the pool id.
 ************************************************************************/
class EVD_SymbolLookup : public BaseSharedObject {
public:
	//create an empty state machine
	EVD_SymbolLookup(int alphabet_size = UCHAR_MAX, int realloc_size = DFA_DEFAULT_REALLOC_SIZE);
	//re-initialize the state machine and the name pool
	EVD_SymbolLookup(const char *name_pool, const int *idx_ary, const int *usage_ary, int ary_size, int alphabet_size = UCHAR_MAX, int realloc_size = DFA_DEFAULT_REALLOC_SIZE);
	void Initialize(const char *name_pool, const int *idx_ary, const int *usage_ary, int ary_size);
	~EVD_SymbolLookup();
	EVD_StateDataId Insert(const char *value, int size = -1);
        // returns true if the symbol name was removed (i.e., usage == 0)
	bool Delete(const char *value, int size = -1);
	EVD_StateDataId Find(const char *valid, int size = -1);

	const int *GetIdxArray() const; //inline
	const int *GetUsageArray() const;
	const char *GetNameArray() const; //inline
	const char *GetName(int idx) const;
	
	int TotalNameBytes() const; //inline
	int IndexAllocated() const; //inline
	int IndexUsed() const;

	void Test();
        void DebugDump(FILE *file = stderr, int indent = 0) const;

private:
	EVD_StateMachine state_machine; //state machine for fast symbols lookup
	ShmptrNamePool	 symbols; //all the symbols that has been added to the state machine
	OverlapSymbolsArray overlap_symbols; //2d array to keep track of name space collision
	OverlapSymbols	 usage_cnt; //how many times a symbol is inserted
	int		 num_free_id; //manage the free_ids
	int		 alloc_free_id; //manage the free_ids
	IntPtr 	 free_ids; //ids that are freed up when a symbol is deleted
	boolean		 initialized;
	
	void FreeIdsRealloc();
	void Init(const char *name_pool, const int *idx_ary, const int *usage_ary, int ary_size);
};

inline const int *EVD_SymbolLookup::GetIdxArray() const
	{ return symbols.GetIndexArray(); }
inline const char *EVD_SymbolLookup::GetNameArray() const
	{ return symbols.GetNameArray(); }
inline int EVD_SymbolLookup::TotalNameBytes() const
	{ return symbols.LastByte(); }
inline int EVD_SymbolLookup::IndexAllocated() const
	{ return symbols.NumNames(); }

#endif
