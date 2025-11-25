#ifndef MASTER_CELL_LIST_HXX
#define MASTER_CELL_LIST_HXX

#include <shmem_struct.h>
#include <tr_typedefs.h>
#include <expr.hxx>
#include <PinGroupExpr.hxx>
#include <hwoint.hxx>
#include <StoredState.hxx>
#include <Multisite.hxx>
#include <dev/VirtArray.h>
#include <ObjectArray.hxx>

#include <array_typedefs.hxx>
class EV_Mcl;
class EV_MclBackArc;
class EV_MclBackArcList;
class EV_VBlockArray;

enum EV_MclGlobalStatus {
    EV_MclNoStatus =  		0x0,
    EV_MclDirty = 		0x1,
    EV_MclStoredStated =	0x2,
    EV_MclRunTimeVariants =	0x4
};

class EV_MclHStatus
{
  public:
    enum EV_MclHStatusEnum
    // This enumeration represents the state of the current node in the Master
    // Cell List graph, and the state of all of the parents of the current node
    // (i.e. if a bit is set in a node, it is *by definition* also set in it's
    // parents).
    {
        NoStatus           = 0x00,
        NeedsEval          = 0x01, // Indicates that if this object is REDUCED, it needs to re-reduce
                                   // before it can be executed. This also applies to reductions that
                                   // happend for stored states.
        NeedsResize        = 0x02, // indicates that either the size of this object, or the size of one of
                                   // its children (recursively) change, and the size here needs to be
                                   // recalculated.
        HaveRunTimeVariant = 0x04, // contains atleast one runtime variant parameter
        IsDirty            = 0x08, // Incremental edit was made since last execution
        HContextBased      = 0x10  // Identifies that MCL is a context based MCL (use the ContextId)
    };
    EV_MclHStatus();
    EV_MclHStatus(const EV_MclHStatus &mcl);
    EV_MclHStatus(unsigned short bits);

    const EV_MclHStatus &operator=(const EV_MclHStatus &st);
    EV_MclHStatus operator+(const EV_MclHStatus &st);
    const EV_MclHStatus &operator+=(const EV_MclHStatus &st);
    EV_MclHStatus operator-(const EV_MclHStatus &st);
    const EV_MclHStatus &operator-=(const EV_MclHStatus &st);
    boolean IsStatusSet(const EV_MclHStatus &st) const;
    boolean IsStatusSet(unsigned short Bits) const;
    const char *Print() const;
  private:
    unsigned short StatusBits;
};

class EV_MclLStatus
{
  public:
    enum EV_MclLStatusEnum
    // This represents the status that is local to a MasterCellList node, and
    // represents no effect on the parents of the current node.
    {
	NoStatus               = 0x00000000,
	Reduced                = 0x00000001, // have been reduced
	StoredStateOk          = 0x00000002, // Can be StoredStated
	StoredStated           = 0x00000004, // Have been StoredStated
	KeepSequential         = 0x00000008, // Hardware cell list ust be kept sequential
        CheckRedundancies      = 0x00000010,
        // Means that during a reduce, redunancies must be checked, otherwise,
        // just go to the end of the HwCellList and add the quad there. This is
        // here essentially to support the Levels object because all other
        // objects deal with redundancies internally (i.e. the Levels object is
        // too stoopid to handle redundancies properly). It's also here to speed
        // up the process of building a stored state (i.e. the stored state list
        // doesn't need to be traversed every time checking for matches, unless
        // the mcl that's reducing is from a Levels object).
	RTVReduced             = 0x00000020, // Has been reduced with RTVariants
	EmptyMcl               = 0x00000040, // Contains no MCL cells
	HasBlocks              = 0x00000080, // Has blocking to consider for reduce
	MultiSSMcl             = 0x00000100, // Identifies that MCL is a multi stored state MCL
	AllSites               = 0x00000200, // Identifies that the multi stored states should be all sites
	ParallelSS             = 0x00000400, // Identifies that stored state execution should be done in parallel
	LContextBased          = 0x00000800, // Identifies that MCL is a context based MCL (use the ContextId)
	GlobalScope            = 0x00001000, // This MCL generates cells that have global scope (ie. Levels)
	FX1_Patgen_Scope       = 0x00002000, // This MCL generates cells that have FX1 Patgen scope (PEC-FX, PEC-HV)
	FX2_Patgen_MD8CH_Scope = 0x00004000, // This MCL generates cells that have FX2 Patgen in MD8CH scope (32 TCh per PEC on PEC-HS, PEC-HD)
	FX2_Patgen_MD4CH_Scope = 0x00008000, // This MCL generates cells that have FX2 Patgen in MD4CH scope (16 TCh per PEC on PEC-HS, PEC-HD)
	All_Patgen_MD4CH_Scope = 0x00010000, // This MCL generates cells that have Any Patgen in MD4CH scope (16 TCh per PEC on PEC-FX, PEC-HV, PEC-HS, PEC-HD)
    StoredStateInHwCell    = 0x00020000  // The stored state is cached in UTL_ExecHwCell in the generic layer instead of the drivers
    };
    EV_MclLStatus();
    EV_MclLStatus(const EV_MclLStatus &mcl);
    EV_MclLStatus(unsigned int bits);

    const EV_MclLStatus &operator=(const EV_MclLStatus &st);
    EV_MclLStatus operator+(const EV_MclLStatus &st);
    const EV_MclLStatus &operator+=(const EV_MclLStatus &st);
    EV_MclLStatus operator-(const EV_MclLStatus &st);
    const EV_MclLStatus &operator-=(const EV_MclLStatus &st);
    boolean IsStatusSet(const EV_MclLStatus &st) const;
    boolean IsStatusSet(unsigned int Bits) const;
    const char *Print() const;
    unsigned int GetSafeBits() const;

  private:
    unsigned int StatusBits;
};

class EV_Mcl
  : public BaseSharedObject
// This is the Master Cell List class. It holds information which is to be sent
// to the hardware.  Traversal happens depth first (i.e. this node is evaluated
// first, and the all its children in the order they exist in its list,
// recursively).
{
  public:
    enum EV_RedundancyRule
    {
	EV_ListenToLocalCR		= 0x0,	// Listen to the CheckRedundancy flag of the local LStatus
	EV_ListenToParentCRTrue		= 0x1,	// Listen to the CheckRedundancy flag in the LStatus of Parent which is set to TRUE
	EV_ListenToParentCRFalse	= 0x2	// Listen to the CheckRedundancy flag in the LStatus of Parent which is set to FALSE
    };

    EV_Mcl();
    EV_Mcl(const EV_MclLStatus &status);
    ~EV_Mcl();

    const EV_MclHStatus &GetHStatus() const;
    const EV_MclLStatus &GetLStatus() const;

    void ExecStoredState();

    boolean NeedToRun();
    boolean NeedsReduce();
    void ZapStoredState(ev_SiteNumber Site = ev_NoSite);

    void ReadyForReduce();
    // This should be called before reduce is called the first time. Note that
    // reduce can be called more than once on one Mcl, and each time more cells
    // are added on to the end of RCellList.
    boolean Update();
    // Has this mcl and all its children update themselves for use in a stored
    // state. If any of the values in the mcl's cannot be resolved, the stored
    // state cannot be built, and this returns a FALSE
    boolean StoredState();
    // Create stored states for this master cell list and stuff the RCellList
    // with calls to these stored states and the required runtime variant
    // entries.
    void Reduce(ExprStatusType status);
    // Takes only the cells that have 'status' set on their value expressions
    // (either in LCellList, or in one of the childrens cell list, recursively),
    // and puts them in the RCellList. Mark MclStatus with REDUCED. This is
    // primarily used for execution of the plot object.
    bool HasSharedResources(bool check_reduce = true) const;
    void CloseReduce();
    boolean AddRPinFilter(EVO_PinGroupExpr *instance);
    // Should be used to add pin filtering information during a Reduce operation
    boolean RemoveRPinFilter();
    // Should be used to unfilter information
    void UnReduce();
    // The following nine methods are just wrappers around the similarly named
    // routines in the ev_HwCellList LCellList.
    void Zap();
    boolean AddHwCell(ev_HwCell *cell);
    boolean AddHwCell(const Expr *value,
		      const EVO_PinGroupExpr *instance,
		      int resource,
		      int range	  = 0,
		      double sort = 0.0,
              int hwType = -1,
              int property_id = -1,
              intptr_t driver_id = 0);
    boolean AddHwCell(const Expr *value,
		      const EVO_PinGroupExpr *instance,
		      const ExprPtr &resource,
		      int range	  = 0,
		      double sort = 0.0,
              int hwType = -1,
              int property_id = -1,
              intptr_t driver_id = 0);
    boolean AddHwCell(const Expr *value,
		      const EVO_PinGroupExpr *instance,
		      int resource,
              unsigned int flags,
		      int range	  = 0,
		      double sort = 0.0,
              int hwType = -1,
              int property_id = -1,
              intptr_t driver_id = 0);


    boolean RemoveHwCell(EVO_PinGroupExpr *instance,
			 int resource,
			 int range = 0);
    boolean RemoveHwCell(EVO_PinGroupExpr *instance,
			 const ExprPtr &resource,
			 int range = 0);

    int NumOfCells();
    int NumOfRCells();

    int GetResource(int which);
    void SetResource(int which, int resource);
    Expr *GetInstance(int which);
    int GetInstanceID(int which);
    Expr *GetExpr(int which);
    int GetRange(int which);
                                /* Add a blocking attribute to this range. If to = -1, then only
                                   add it to the from position. */
    void SetBlockNumber (int num, int from, int to = -1);
                                /* Reset any blocking number matching num. If num = -1, then reset
                                   all blocking numbers. Value of zero is reset number (no block) */
    void ResetBlockNumber (int num = -1);

    boolean BlockCheckFlag (ExprStatusType status, int from, int to);
    void TransferBlock (ev_HwCellList &cell_list, int from, int to);
    boolean GetBlocking (EV_VBlockArray &) const;

    void AddParent(EV_Mcl &mcl, unsigned32 child_mask = 0);
    void DelParent(EV_Mcl &mcl);
    boolean IsParent(const EV_Mcl& mcl) const;
    void AddChild(EV_Mcl &mcl, unsigned32 child_mask = 0);
    void DelChild(EV_Mcl &mcl);
    void DelAllChildMcl();
    boolean IsChild(const EV_Mcl& mcl) const;

    void Reset (boolean lZapParent = TRUE);	/* This will remove all children, reset the LCellList and RCellList to zero, etc. */

    void SetNeedsEval();
    void SetAllSites();
    void SetParallelSSExec();
    ev_Car *Execute(boolean in_vmem = boolean(FALSE),
                    boolean do_param_check = boolean(TRUE));
    // If the StatusBit REDUCED is NOT set, allocate a micro fifo with size
    // NumOfCells, and call WriteLCellList() which writes all the cells in the
    // LCellList into it.  It then recursively calls WriteLCellList() on all its
    // children. If, however, the StatusBit REDUCED IS set, WriteRCellList() is
    // called on this object only, not on its child objects. If 'in_vmem' is
    // true, the car list is allocated in virtual memory, filled up, and
    // returned. If it is not set, NULL is returned.
    ev_Car *ExecuteNonStoredState (boolean in_vmem = boolean(FALSE));
    // Similar to Execute (...) above, but will not look at StoredState and
    // whether it was REDUCED or not. It would recursively calls WriteLCellList()
    // on all its children. If 'in_vmem' is true, the car list is allocated in
    // virtual memory, filled up, and returned. If it is not set, NULL is returned.

    void DebugDump(FILE *file, int indent) const;
    int GetDomainId () const { return DomainId; }
    void SetDomainId (int domain_id) { DomainId = domain_id; }
    static int PushDomain(int domain_id); // manage the DomainStack
    static int PopDomain();
    static int CurrentDomain();
    static void HWSpecificInit (EV_Mcl &mcl);
    int ExecuteUnison();
    int GetSize();
    // if NEEDS_RESIZE bit is set, set NumCells to be LCellList.GetSize() +
    // Child[ii]->GetSize() for every Child[ii]
void DebugDump(FILE *fp);
#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS
    void ExtractHwCells(ev_HwCellList& cell_list);
#endif
  protected:
    enum MclAction
    {
        CheckMclSize,
        ReduceMcl,
        ExecuteMcl,
        SetMclStatus,
	ExtractHwCell,
        NumMclActions // used to size the array of transaction counters below.
    };

    EV_Mcl(const EV_Mcl&);
    const EV_Mcl& operator=(const EV_Mcl&);
    // Put the copy constructor and the operator= in the private section,
    // because they should never be invoked.

    ev_HwCellList LCellList;
    // CellList of information local to the object that contains this mcl.
    ev_HwCellList RCellList;
    // Used to store the results of doing a heirarchical compression of this Mcl
    // into a reduced set whose values are affected by some external occurrence

    EV_MclArray Child;
    // The set of children for this mcl. Note that an mcl can be a child many
    // times. This list is always compressed. The order of the members is
    // meaningful only externally.
    EV_MclArray Parent;
    // The set of parents for this mcl. Note that an mcl can be a parent many
    // times. This list is always compressed, and is unordered.
    int32 NumCells;
    // The total number of cells required to be allocated in the micro fifo to
    // write this mcl out to the tpa
    EV_MclHStatus HStatus;
    // Various bits of information about the state of this mcl, and the state of
    // its children (e.g. is everything up to date and ready to be
    // executed). Note that whenever an Mcl is told to point to a descendent
    // (i.e. AddParent is called), This status word needs to be inherited up the
    // chain!!!
    EV_MclLStatus LStatus;
    // Information about this object only, such as whether or not it is stored
    // stated, whether or not it has been visited in a traversal, etc.
    int32 TransactionCount[NumMclActions];
    // This is used for traversals. First increment the global transaction
    // count, then at each node check to see if its local transaction count is
    // equal to the global one. If it is, skip over it in the traversal,
    // otherwise set the local transaction count, do whatever, and continue the
    // traversal.

    ev_PackedSiteInfo ValidStoredStateSites;
    // contains the sites with valid stored states in them.
    ev_StoredStateId MclStoredStateId[ev_MaxSite + 1];
    // Id of the one stored state that is non-sequential and can be executed
    // before hand
    int DomainId;		// DomainId of current MCL (Used by CTest's section MCL's)

    static VIntArray DomainStack;
    static int DomainStackIndex;
    Unsigned32Array ChildMasks; // Parallel array to Child MCL array to store the child_mask for the corresponding children (used by MCL which is ContextBased)
    int32 MclContextId[NumMclActions]; // For ContextBased MCL (either LStatus or HStatus is defined as ContextBased), ContextId for the respective traversal.

    // The following methods (beginning with 'i_') do the actual work of their
    // counterparts (the same name, without the 'i_'). Their counterparts act as
    // an interface layer to these, checking to see if the work needs to be
    // done, printing out debug information, etc.
    void i_SetStatus(const EV_MclHStatus &status);
    int i_GetSize();
    void i_AddParent(EV_Mcl &mcl);
    void i_DelParent(EV_Mcl &mcl);
    void i_AddChild(EV_Mcl &mcl, unsigned32 child_mask);
    void i_DelChild(EV_Mcl &mcl);
    void i_DebugDump(FILE *file, int indent) const;

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS
    void i_WriteLCellList(int32 &, int32&,  ev_Car **fifo, int32 &fifo_cnt);
    void i_WriteLCellList(ev_Car **fifo, int32 fifo_cnt);
    void i_ExtractHwCells(ev_HwCellList& cell_list);
    void i_ExecuteUnison(int &NumExec);
#endif

    void i_Reduce(EV_Mcl &p_mcl, ExprStatusType status, EV_VBlockArray *block = NULL,
		  EV_RedundancyRule redundancy_rule = EV_ListenToLocalCR);


    void i_ReduceStoredState(ev_HwCellList &Normal,
			     ev_HwCellList &RunTime,
			     ev_HwCellList &Seq,
			     boolean &HaveRTV,
			     EV_VBlockArray &block);
    boolean CreateStoredState(const ev_PackedSiteInfo &SitesToDo);


    static void IncGlobalTransCount();
    static int32 GetGlobalTransCount();
    static const char *GetMclActionNames (MclAction action);

    void SetStatus(const EV_MclHStatus &status);
    // Set MclStatus to have 'status' bit on, also ensures that all parents are
    // notified of status change
    void DelArc(EV_MclArray &arc, EV_Mcl &mcl, boolean isChildArc);
    // This routine searches for 'mcl' in its list of arcs.  when it finds it,
    // it removes it, and compresses the array

    void MoveChild(int which, int where);
    // In effect, this changes the order of execution of this objects
    // children. Move the element of the Child array from 'which' position,
    // squeezing out that position, to 'where', pushing everything in a position
    // >= 'where' to the right one spot.

    int i_GetCellPosition (EVO_PinGroupExpr *instance, int resource, int range, int &offset) const;
    void i_SetBlockNumber (int num, int from, int to, int &offset);
    void i_TransferBlock (ev_HwCellList &cell_list, int from, int to, int &offset);
    boolean i_BlockCheckFlag (ExprStatusType status, int from, int to, int &offset);

    boolean i_HasBlockDefs () const;
    void i_GetBlocking (EV_VBlockArray &Arr, int &offset) const;

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS
    void WriteLCellList(ev_Car **fifo, int32 fifo_cnt);
    void WriteLCellList(int32&, int32 &, ev_Car **fifo, int32 &fifo_cnt);
    // This is a recursive routine which writes the contents of the LCellList
    // into 'fifo', checking to make sure that the total cells don't overrun
    // 'num_elements'. It then calls WriteLCellList() on its children.
    // 'cur_element' points to the position in the array that this object should
    // start to write its cells into. When each cell is written, cur_element is
    // incremented for later calls.
#endif

    boolean NeedsResize () const;
    void ResetNeedsResize ();
    bool IsLStatusContextBased (unsigned32 &context_child_mask) const;
};

/* ***************************************************************************** */
/* The EV_MultiSSMcl class is derived from EV_Mcl and is used to give stored state
functionality of the EV_Mcl with the exception that there can be multiple stored
states for this single Mcl. The EV_MultiSSMcl class also supports execution of
a single stored state that represents all Loaded sites. The only consumer of this
class at this time is the EVO_PSeq which utilizes hardware stored states on some
of the tester variations. As part of a project under ERT 103045, the timing Mcl
and stored states were removed from the FlowNode and managed directly in the
EVO_PSeq::Execute method. .MED. */

class EV_MultiSSMcl : public EV_Mcl {
    public:
    	EV_MultiSSMcl();
    	EV_MultiSSMcl(const EV_MclLStatus &status);
    	~EV_MultiSSMcl();

    	boolean SSReady(int which, int (*init)(ev_HwCellList &rcell_list) = NULL);
    	void Exec(int which, boolean do_param_check = boolean(TRUE), boolean exec_ss = boolean(TRUE));
	boolean ExecSS(int which);
	void ZapSS(int which = -1);		/* -1 indicates to zap all stored states */
	void SetStat(int which, EV_MclGlobalStatus stat);
	void DebugDump(FILE *fp, int indent = 0) const;

    private:
	ev_StoredStateArray SSIds;		/* One to two dimensional array of stored states */
	IntArray SSStatus;			/* Array of EV_MclGlobalStatus flags */
	ev_HwCellListArray RTVs;		/* Array of RCellLists */
	ev_HwCellList ExecBeforeSSList;		/* HwCells to be executed before stored state entries */
        ObjectArray<ev_PackedSiteInfo> SSValidStoredStateSites;

    	boolean CreateSS(int which, int (*init)(ev_HwCellList &rcell_list));
    	EV_MultiSSMcl(const EV_MultiSSMcl&);
    	const EV_MultiSSMcl& operator=(const EV_MultiSSMcl&);
};

/* ***************************************************************************** */

struct ev_BlockData {
    int Start;
    int End;
    int BlockNum;
};

class EV_VBlockArray {
    public:
        EV_VBlockArray (EV_Mcl *top = NULL);
        EV_VBlockArray (const EV_VBlockArray &);
        ~EV_VBlockArray ();
        int FindBlock (int num) const;
        ev_BlockData *GetBlockData (int block_num) const;
        EV_Mcl *GetTop () const         { return Top; }
        int GetOpenBlock () const       { return OpenBlock; }
        boolean HasBlocking () const    { return HasBlocks; }

        void AddBlock (int num, int start, int end);
        void UpdateBlock (int pos, int start, int end);
        void Zap ();
        void SetOpenBlock (int num)     { OpenBlock = num; };
    private:
        VIntArray List;
        int OpenBlock;
        EV_Mcl *Top;
        boolean HasBlocks;
};

/* ***************************************************************************** */

inline EV_MclHStatus::
EV_MclHStatus()
  : StatusBits(NoStatus)
{
}

inline EV_MclHStatus::
EV_MclHStatus(const EV_MclHStatus &mcl)
  : StatusBits(mcl.StatusBits)
{
}

inline EV_MclHStatus::
EV_MclHStatus(unsigned short bits)
  : StatusBits(bits)
{
}

inline const EV_MclHStatus &EV_MclHStatus::
operator=(const EV_MclHStatus &st)
{
    StatusBits = st.StatusBits;
    return *this;
}

inline EV_MclHStatus EV_MclHStatus::
operator+(const EV_MclHStatus &st)
{
    EV_MclHStatus temp(StatusBits | st.StatusBits);
    return temp;
}

inline const EV_MclHStatus &EV_MclHStatus::
operator+=(const EV_MclHStatus &st)
{
    *this = *this + st;
    return *this;
}

inline EV_MclHStatus EV_MclHStatus::
operator-(const EV_MclHStatus &st)
{
    EV_MclHStatus temp(StatusBits & ~(st.StatusBits));
    return temp;
}

inline const EV_MclHStatus &EV_MclHStatus::
operator-=(const EV_MclHStatus &st)
{
    *this = *this - st;
    return *this;
}

inline boolean EV_MclHStatus::
IsStatusSet(const EV_MclHStatus &st) const
{
    return boolean ((StatusBits & st.StatusBits) == st.StatusBits);
}

inline boolean EV_MclHStatus::
IsStatusSet(unsigned short Bits) const
{
    return boolean ((StatusBits & Bits) == Bits);
}

inline EV_MclLStatus::
EV_MclLStatus()
  : StatusBits(NoStatus)
{
}

inline EV_MclLStatus::
EV_MclLStatus(const EV_MclLStatus &mcl)
  : StatusBits(mcl.StatusBits)
{
}

inline EV_MclLStatus::
EV_MclLStatus(unsigned int bits)
  : StatusBits(bits)
{
}

inline const EV_MclLStatus &EV_MclLStatus::
operator=(const EV_MclLStatus &st)
{
    StatusBits = st.StatusBits;
    return *this;
}

inline EV_MclLStatus EV_MclLStatus::
operator+(const EV_MclLStatus &st)
{
    EV_MclLStatus temp(StatusBits | st.StatusBits);
    return temp;
}

inline const EV_MclLStatus &EV_MclLStatus::
operator+=(const EV_MclLStatus &st)
{
    *this = *this + st;
    return *this;
}

inline EV_MclLStatus EV_MclLStatus::
operator-(const EV_MclLStatus &st)
{
    EV_MclLStatus temp(StatusBits & ~(st.StatusBits));
    return temp;
}

inline const EV_MclLStatus &EV_MclLStatus::
operator-=(const EV_MclLStatus &st)
{
    *this = *this - st;
    return *this;
}

inline boolean EV_MclLStatus::
IsStatusSet(const EV_MclLStatus &st) const
{
    return boolean((StatusBits & st.StatusBits) == st.StatusBits);
}

inline boolean EV_MclLStatus::
IsStatusSet(unsigned int Bits) const
{
    return boolean ((StatusBits & Bits) == Bits);
}

inline unsigned int EV_MclLStatus::
GetSafeBits() const
{
    return StatusBits & (~EV_MclLStatus::MultiSSMcl);
}

inline void EV_Mcl::
ReadyForReduce()
{
    EV_ASSERT0(!LStatus.IsStatusSet(EV_MclLStatus::StoredStated),
	       "illegal REDUCE operation on STORED_STATE Master Cell list" );
    RCellList.Zap();
}

inline void EV_Mcl::
IncGlobalTransCount()
{
    tr_sp->MclTransactionCount++;
}


inline void EV_Mcl::
UnReduce()
{
    LStatus -= EV_MclLStatus::Reduced;
}

inline void EV_Mcl::
SetStatus(const EV_MclHStatus &status)
// Set MclStatus to have 'status' bit on, also ensures that all parents are
// notified of status change
{
    if (!HStatus.IsStatusSet(status))
    {
	IncGlobalTransCount();
	i_SetStatus(status);
    }
}

inline void EV_Mcl::
Zap()
{
    SetStatus(EV_MclHStatus::NeedsResize); LCellList.Zap();
}

inline boolean EV_Mcl::
AddHwCell(ev_HwCell *cell)
{
    SetStatus(EV_MclHStatus::NeedsResize + EV_MclHStatus::NeedsEval + EV_MclHStatus::IsDirty);
    return LCellList.AddHwCell(cell);
}

inline boolean EV_Mcl::
AddHwCell(const Expr *value,
	  const EVO_PinGroupExpr *instance,
	  int resource,
	  int range,
	  double sort,
      int hwType,
      int property_id,
      intptr_t driver_id)
{
    SetStatus(EV_MclHStatus::NeedsResize + EV_MclHStatus::NeedsEval + EV_MclHStatus::IsDirty);
    return LCellList.AddHwCell(value,instance,resource,range,sort, FALSE, hwType, property_id, driver_id, 0);
}


inline boolean EV_Mcl::
AddHwCell(const Expr *value,
	  const EVO_PinGroupExpr *instance,
	  int resource,
	  unsigned int flags,
	  int range,
	  double sort,
      int hwType,
      int property_id,
      intptr_t driver_id)
{
    SetStatus(EV_MclHStatus::NeedsResize + EV_MclHStatus::NeedsEval + EV_MclHStatus::IsDirty);
    return LCellList.AddHwCell(value,instance,resource,range, sort, FALSE, hwType, property_id, driver_id, flags);
}

inline boolean EV_Mcl::
RemoveHwCell(EVO_PinGroupExpr *instance,
	     int resource,
	     int range)
{
    SetStatus(EV_MclHStatus::NeedsResize);
    return LCellList.RemoveHwCell(instance,resource,range);
}

inline boolean EV_Mcl::
RemoveHwCell(EVO_PinGroupExpr *instance,
	     const ExprPtr &resource,
	     int range)
{
    SetStatus(EV_MclHStatus::NeedsResize);
    return LCellList.RemoveHwCell(instance,resource,range);
}

inline int EV_Mcl::
NumOfCells()
{
    return LCellList.NumberOfCells();
}

inline int EV_Mcl::
NumOfRCells()
{
    return RCellList.NumberOfCells();
}

inline int EV_Mcl::
GetResource(int which)
{
    return LCellList.GetResource(which);
}

inline void EV_Mcl::
SetResource(int which, int resource)
{
    LCellList.SetResource(which, resource);
}

inline Expr *EV_Mcl::
GetInstance(int which)
{
    return LCellList.GetInstance(which);
}

inline int EV_Mcl::
GetInstanceID(int which)
{
    return LCellList.GetInstanceID(which);
}

inline Expr *EV_Mcl::
GetExpr(int which)
{
    return LCellList.GetExpr(which);
}

inline int EV_Mcl::
GetRange(int which)
{
    return LCellList.GetRange(which);
}

inline void EV_Mcl::
AddParent(EV_Mcl &mcl, unsigned32 child_mask)
{
    i_AddParent(mcl);
    mcl.i_AddChild(*this, child_mask);
}

inline void EV_Mcl::
DelParent(EV_Mcl &mcl)
{
    i_DelParent(mcl);
    mcl.i_DelChild(*this);
}

inline void EV_Mcl::
AddChild(EV_Mcl &mcl, unsigned32 child_mask)
{
    i_AddChild(mcl, child_mask);
    mcl.i_AddParent(*this);
}

inline void EV_Mcl::
DelChild(EV_Mcl &mcl)
{
    i_DelChild(mcl);
    mcl.i_DelParent(*this);
}

inline void EV_Mcl::
SetNeedsEval()
{
    SetStatus(EV_MclHStatus::NeedsEval + EV_MclHStatus::IsDirty);
}
inline void EV_Mcl::
SetAllSites()
{
    LStatus += EV_MclLStatus::AllSites;
}

inline void EV_Mcl::
SetParallelSSExec()
{
    LStatus += EV_MclLStatus::ParallelSS;
}

inline const EV_MclHStatus &EV_Mcl::
GetHStatus() const
{
    return HStatus;
}

inline const EV_MclLStatus &EV_Mcl::
GetLStatus() const
{
    return LStatus;
}

inline int32 EV_Mcl::
GetGlobalTransCount()
{
    return tr_sp->MclTransactionCount;
}

inline void EV_Mcl::
DebugDump(FILE *file, int indent) const
{
    IncGlobalTransCount();
    i_DebugDump(file, indent);
}

#if PHASE_EXEC_LIB || PHASE_EXEC_TOOLS
inline void EV_Mcl::
WriteLCellList(ev_Car **fifo, int32 fifo_cnt)
// This is a recursive routine which writes the contents of the LCellList into
// 'fifo', checking to make sure that the total cells don't overrun
// 'num_elements'. It then calls WriteLCellList() on its children.
// 'cur_element' points to the position in the array that this object should
// start to write its cells into. When each cell is written, cur_element is
// incremented for later calls.
{
    IncGlobalTransCount();
    i_WriteLCellList(fifo, fifo_cnt);
    TR_DEBUG0(OINT,BIT_30,FALSE,
	      "*** DONE WRITING HEIRARCHICAL LOCAL CELL LISTS ***");
}

inline void EV_Mcl::
WriteLCellList(int32 &TotalLeft, int32 &CellsLeft, ev_Car **fifo, int32 &fifo_cnt)
// This is a recursive routine which writes the contents of the LCellList into
// 'fifo', checking to make sure that the total cells don't overrun
// 'num_elements'. It then calls WriteLCellList() on its children.
// 'cur_element' points to the position in the array that this object should
// start to write its cells into. When each cell is written, cur_element is
// incremented for later calls.
{
    IncGlobalTransCount();
    i_WriteLCellList(TotalLeft, CellsLeft, fifo, fifo_cnt);
    TR_DEBUG0(OINT,BIT_30,FALSE,
	      "*** DONE WRITING HEIRARCHICAL LOCAL CELL LISTS (other) ***");
}
#endif

#endif
