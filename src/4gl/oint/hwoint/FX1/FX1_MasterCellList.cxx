/* Note : This file is no longer used. Instead /vobs/src/4gl/oint/hwoint/MasterCellList.cxx is used. */
//
// Modified EV_Mcl::Execute(boolean) to loop on all mapped TPA microfifos for
// "real tester stuff" 
//
// History:
//   10-28-93  vas  Revised to handle multiple TPAs in parallel
//    7-21-94  vas  Corrected error in micro-fifo allocation for D100 w/TPA1 only
//   04-07-97  RST  Added AutoProfiler.
//

#include <MasterCellList.hxx>
#include <StoredState.hxx>
#include <TestProg.hxx>
#include <TimeStamp.hxx>

#include <Profiler/Region_Timer.hxx>

#if PHASE_EXEC_LIB
#include <etic/EVe_Sites.hxx>
#endif

const char *EV_MclHStatus::
Print() const
{
    static char buf[1000];

    sprintf(buf," %04x = [", StatusBits);
    if (IsStatusSet(NeedsEval))
        strcat(buf," NeedsEval");
    if (IsStatusSet(NeedsResize))
        strcat(buf," NeedsResize");
    if (IsStatusSet(HaveRunTimeVariant))
        strcat(buf," HaveRunTimeVariant");
    if (IsStatusSet(IsDirty))
        strcat(buf," IsDirty");
    strcat(buf," ]");
    return buf;
}


const char *EV_MclLStatus::
Print() const
{
    static char buf[1000];

    sprintf(buf," %04x = [", StatusBits);
    if (IsStatusSet(Reduced))
        strcat(buf," Reduced");
    if (IsStatusSet(StoredStateOk))
        strcat(buf," StoredStateOk");
    if (IsStatusSet(StoredStated))
        strcat(buf," StoredStated");
    if (IsStatusSet(KeepSequential))
        strcat(buf," KeepSequential");
    if (IsStatusSet(CheckRedundancies))
        strcat(buf," CheckRedundancies");
    if (IsStatusSet(HasBlocks))
        strcat(buf," HasBlocks");
    if (IsStatusSet(MultiSSMcl))
        strcat(buf," MultiSSMcl");
    if (IsStatusSet(AllSites))
        strcat(buf," AllSites");
    if (IsStatusSet(ParallelSS))
        strcat(buf," ParallelSS");
    if (IsStatusSet(StoredStateInHwCell))
        strcat(buf," StoredStateInHwCell");
    strcat(buf," ]");
    return buf;
}

EV_Mcl::
EV_Mcl()
  : BaseSharedObject(), 
    LCellList(), 
    RCellList(), 
    Child(BASE_SHARED_SHMINFO), 
    Parent(BASE_SHARED_SHMINFO), 
    NumCells(0), 
    HStatus(),
    LStatus(),
    ValidStoredStateSites(ev_NoSite),
    Type(EV_MclUnknownType),
    DomainId (EVr_INVALID_SEGCXT_ID)
{
    memset(TransactionCount, 0, sizeof TransactionCount);
    for(ev_SiteNumber Site = 1; Site <= ev_MaxSite; Site++)
    {
        MclStoredStateId[Site].Zap();
    }
}

EV_Mcl::
EV_Mcl(const EV_MclLStatus &status)
  : BaseSharedObject(), 
    LCellList(), 
    RCellList(), 
    Child(BASE_SHARED_SHMINFO), 
    Parent(BASE_SHARED_SHMINFO), 
    NumCells(0), 
    HStatus(),
    LStatus(status.GetSafeBits()),
    ValidStoredStateSites(ev_NoSite),
    Type(EV_MclUnknownType),
    DomainId (EVr_INVALID_SEGCXT_ID)
{
    memset(TransactionCount, 0, sizeof TransactionCount);
    for(ev_SiteNumber Site = 1; Site <= ev_MaxSite; Site++)
    {
        MclStoredStateId[Site].Zap();
    }
}

EV_Mcl::
EV_Mcl(const EV_MclLStatus &status, EV_MclDataType type)
  : BaseSharedObject(), 
    LCellList(), 
    RCellList(), 
    Child(BASE_SHARED_SHMINFO), 
    Parent(BASE_SHARED_SHMINFO), 
    NumCells(0), 
    HStatus(),
    LStatus(status.GetSafeBits()),	/* regular MCL should not set this bit */
    ValidStoredStateSites(ev_NoSite),
    Type(type),
    DomainId (EVr_INVALID_SEGCXT_ID)
{
    memset(TransactionCount, 0, sizeof TransactionCount);
    for(ev_SiteNumber Site = 1; Site <= ev_MaxSite; Site++)
    {
        MclStoredStateId[Site].Zap();
    }
}

EV_Mcl::
~EV_Mcl()
{
#ifdef PHASE_EXEC_LIB
			// stored states are only in the Ghost
    if (LStatus.IsStatusSet(EV_MclLStatus::StoredStated))
			// have stored states
    {
	ZapStoredState();	/* kill them All */
    }
    for(ev_SiteNumber Site = 1; Site <= ev_MaxSite; Site++) {
	MclStoredStateId[Site].Zap();
    }
#endif
    while (!Parent[0].IsNull())
	DelParent(*(Parent[0].dref()));
    while (!Child[0].IsNull())
	DelChild(*(Child[0].dref()));

    Parent.Compress();
    Child.Compress();

    EV_ASSERT1(Parent.GetSize() == 0,
	       "Still %d parents in mcl",
	       Parent.GetSize());
    EV_ASSERT1(Child.GetSize() == 0,
	       "Still %d children in mcl",
	       Child.GetSize());
}

void EV_Mcl::
Reduce(ExprStatusType status)
// Takes only the cells that have 'status' set on their value expressions
// (either in LCellList, or in one of the childrens cell list, recursively), and
// puts them in the RCellList. Mark MclStatus with REDUCED. This is primarily
// used for execution of the plot object.
{
    if (NeedsReduce())
    {
        IncGlobalTransCount();
        i_Reduce(*this,status, NULL, LStatus.IsStatusSet(EV_MclLStatus::CheckRedundancies) ? EV_ListenToParentCRTrue : EV_ListenToParentCRFalse);
	// restore proper scope if not already done
	if (LCellList.IsLevelsMode()) {
	    LCellList.AddHwCloseContextCell();
	}
	if (RCellList.IsLevelsMode()) {
	    RCellList.AddHwCloseContextCell();
	}
        LStatus += EV_MclLStatus::Reduced;
    }
                                  // end if ...
    TR_DEBUG3(OINT,BIT_30,FALSE,
              "EXIT  EV_Mcl::EV_Mcl::Reduce(status=%08x)"
              " Reduced size = %d,this=%s",
              status,RCellList.GetSize(),Id());
}

void EV_Mcl::
CloseReduce()
{
    EV_ASSERT0(!LStatus.IsStatusSet(EV_MclLStatus::StoredStated),
               "illegal REDUCE operation on StoredState Master Cell list" );
    LStatus += EV_MclLStatus::Reduced;
    HStatus -= EV_MclHStatus::NeedsResize;
}

int EV_Mcl::
i_GetSize()
{
    int rval = 0;	// If this node is visited earlier, return zero as count.
    TR_DEBUG1(OINT,BIT_25,FALSE,
	      "ENTER EV_Mcl::GetSize(), this = %s",
	      Id());

    if (TransactionCount[CheckMclSize] != GetGlobalTransCount())
        // ensures that each child node is only visited once 
    {

	if (!HStatus.IsStatusSet(EV_MclHStatus::NeedsResize))
	    rval = NumCells;
	else
	{
	    EV_ASSERT1(HStatus.IsStatusSet(EV_MclHStatus::NeedsResize),
		       "NeedsResize status not Set, HStatus = %s!!!",
		       HStatus.Print());

	    TR_DEBUG1(OINT,BIT_25,FALSE,
		      "\tTransactionCount out of date, calculating new size,this=%s",
		      Id());

	    NumCells = LCellList.NumberOfCells();

	    TransactionCount[CheckMclSize] = GetGlobalTransCount();
	    int num_children = Child.LargestDefined() + 1;
	    for (int child = 0; child < num_children; child++)
	      NumCells += Child[child]->i_GetSize();

	    HStatus -= EV_MclHStatus::NeedsResize;
	    // reset this flag since Resize is done
	    rval = NumCells;
	}
    }

    TR_DEBUG2(OINT,BIT_25,FALSE,
	      "EXIT  EV_Mcl::GetSize()=%d,this=%s",
	      rval,Id());
    return rval;
}

int EV_Mcl::GetSize()
// if NEEDS_RESIZE bit is set, set NumCells to be LCellList.GetSize() +
// Child[ii]->GetSize() for every Child[ii]
{
    int rval;
    if (!HStatus.IsStatusSet(EV_MclHStatus::NeedsResize))
	rval = NumCells;
    else
    {
	IncGlobalTransCount();
	rval = i_GetSize();
    }
    TR_DEBUG2(OINT,BIT_24,FALSE,
	      "EXIT  Mcl::EV_Mcl::GetSize()=%d,this=%s",
	      rval,Id());
    return rval;
}

void EV_Mcl::
DelArc(EV_MclArray &arc, EV_Mcl &mcl)
{
    TR_DEBUG2(OINT,BIT_27,FALSE,
	      "ENTER EV_Mcl::DelArc(mcl=%s),this=%s",
	      mcl.Id(),Id());
    int size = arc.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
    {
	if (arc[ii].dref() == &mcl)
	{
	    TR_DEBUG2(OINT,BIT_27,FALSE,
		      "\tFound arc to delete at %d,this=%s",
		      ii,Id());
	    arc[ii].SetNull(); 
	    arc.Squeeze(ii);
	    break;
	}
    }
    TR_DEBUG2(OINT,BIT_26,FALSE,
	      "EXIT  EV_Mcl::DelArc(mcl=%s),this=%s",
	      mcl.Id(),Id());
}

void EV_Mcl::
i_AddParent(EV_Mcl &mcl)
{
    TR_DEBUG2(OINT,BIT_29,FALSE,
	      "ENTER EV_Mcl::i_AddParent(mcl=%s),this=%s",
	      mcl.Id(),Id());
    int size	 = Parent.LargestDefined() + 1;
    Parent[size] = mcl;
    TR_DEBUG2(OINT,BIT_28,FALSE,
	      "ENTER EV_Mcl::i_AddParent(mcl=%s),this=%s",
	      mcl.Id(),Id());
}

void EV_Mcl::
i_AddChild(EV_Mcl &mcl)
{
    TR_DEBUG2(OINT,BIT_29,FALSE,
	      "ENTER EV_Mcl::i_AddChild(mcl=%s),this=%s",
	      mcl.Id(),Id());
    int size	= Child.LargestDefined() + 1;
    Child[size]	= mcl;
    SetStatus(mcl.HStatus + EV_MclHStatus::NeedsResize + EV_MclHStatus::NeedsEval + EV_MclHStatus::IsDirty);
    TR_DEBUG2(OINT,BIT_28,FALSE,
	      "ENTER EV_Mcl::i_AddChild(mcl=%s),this=%s",
	      mcl.Id(),Id());
}

int EV_Mcl::
GetCellPosition (EVO_PinGroupExpr *instance, int resource, int range) const
{
    int offset = 0;
    return i_GetCellPosition (instance, resource, range, offset);
}

int EV_Mcl::
i_GetCellPosition (EVO_PinGroupExpr *instance, int resource, int range, int &offset) const
{
    EV_Mcl *Ptr = (EV_Mcl *) this;
    int pos = LCellList.GetCellPosition (instance, resource, range);
    if (pos >= 0)
	return offset + pos;
    offset += Ptr -> LCellList.NumberOfCells ();
    int num_children = Child.LargestDefined() + 1;
    for (int child = 0; child < num_children; child++) {
	pos = Child[child]->i_GetCellPosition(instance, resource, range, offset);
	if (pos >= 0)
	    return pos;
    }
    return -1;
}

boolean EV_Mcl::
BlockCheckFlag (ExprStatusType status, int from, int to)
{
    int offset = 0;
    return i_BlockCheckFlag (status, from, to, offset);
}

boolean EV_Mcl::
i_BlockCheckFlag (ExprStatusType status, int from, int to, int &offset)
{
    if (offset > to)
	return FALSE;
    int ncells = LCellList.NumberOfCells ();
    int start = offset;
    int end = offset + ncells - 1;
    int lfrom = ((from >= start) && (from <= end)) ? from - start : ((from < start) && (to >= start)) ? 0 : -1;
    int lto = 	((to >= start) && (to <= end)) ? to - start : (lfrom >= 0) ? end - start : -1;
    if ((lfrom >= 0) && (lto >= 0)) {
	for (int ii = lfrom; ii <= lto; ii++) {
	    Expr *ee              = LCellList.GetExpr(ii);
            EVO_PinGroupExpr *pge = LCellList.GetInstance(ii);
	    if (((status == RUN_TIME_VARIANT) && ((ee && ee->IsRunTimeVariant(TRUE))  || (pge && pge->IsRunTimeVariant(TRUE)))) ||
		((status != RUN_TIME_VARIANT) && ((ee && ee->IsStatusFlagSet(status)) || (pge && pge->IsStatusFlagSet(status)))))
		return TRUE;
	}
    }
    offset += ncells;
    int num_children = Child.LargestDefined() + 1;
    for (int child = 0; child < num_children; child++)
	if (Child[child]->i_BlockCheckFlag(status, from, to, offset))
	    return TRUE;

    return FALSE;
}

void EV_Mcl::
TransferBlock (ev_HwCellList &cell_list, int start, int stop)
{
   int offset = 0;
   i_TransferBlock (cell_list, start, stop, offset);
}

void EV_Mcl::
i_TransferBlock (ev_HwCellList &cell_list, int from, int to, int &offset)
{
    if (offset > to)
	return;
    int saved_cell_list_DomainId = cell_list.GetDomainId ();
    if (GetDomainId () != EVr_INVALID_SEGCXT_ID) {
	cell_list.SetDomainId (GetDomainId ());		// Set Mcl.DomainId as HwCellList.DomainId
    }
    int ncells = LCellList.NumberOfCells ();
    int start = offset;
    int end = offset + ncells - 1;
    int lfrom = ((from >= start) && (from <= end)) ? from - start : ((from < start) && (to >= start)) ? 0 : -1;
    int lto = 	((to >= start) && (to <= end)) ? to - start : (lfrom >= 0) ? end - start : -1;
    if ((lfrom >= 0) && (lto >= 0)) {
	boolean LCellListUsed = FALSE;
	for (int ii = lfrom; ii <= lto; ii++) {
	    LCellListUsed = TRUE;
    	    cell_list.AddHwCell (this, LCellList.GetCell (ii));
	}
	if (LCellListUsed == TRUE) {
	    if (LStatus.IsStatusSet(EV_MclLStatus::KeepSequential)) {
		cell_list.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
	    }
	}
    }
    offset += ncells;
    int num_children = Child.LargestDefined() + 1;
    for (int child = 0; child < num_children; child++)
	Child[child]->i_TransferBlock(cell_list, from, to, offset);
    cell_list.SetDomainId (saved_cell_list_DomainId);	// Unconditional restore the HwCellList.DomainId
}

boolean EV_Mcl::
GetBlocking (EV_VBlockArray &Arr) const
{
    Arr.Zap ();
    if (i_HasBlockDefs ()) {
	int offset = 0;
	i_GetBlocking (Arr, offset);
	return TRUE;
    }
    return FALSE;
}
	
void EV_Mcl::
i_GetBlocking (EV_VBlockArray &Arr, int &offset) const
{
    EV_Mcl *Ptr = (EV_Mcl *)this;
    if (LStatus.IsStatusSet(EV_MclLStatus::HasBlocks)) {
	int ncells = Ptr -> LCellList.NumberOfCells ();
	for (int ii = 0; ii < ncells; ii++) {
	    int num = Ptr -> LCellList.GetBlockNumber (ii);
	    if (num != 0) {
		int zz = ii+1;
		for ( zz = ii+1; zz < ncells; zz++)
		    if (Ptr -> LCellList.GetBlockNumber (zz) != num)
			break;
		int start = ii + offset;
		int end = (zz - 1) + offset;
		int Pos = Arr.FindBlock (num);
		if (Pos < 0)
		    Arr.AddBlock (num, start, end);
		else
		    Arr.UpdateBlock (Pos, start, end);
		ii = end;
	    }
	}
    	offset += ncells;
    }
    else
    	offset += Ptr -> LCellList.NumberOfCells ();
    int num_children = Child.LargestDefined() + 1;
    for (int child = 0; child < num_children; child++)
	Child[child]->i_GetBlocking (Arr, offset);
}

boolean EV_Mcl::
i_HasBlockDefs () const
{
    if (LStatus.IsStatusSet(EV_MclLStatus::HasBlocks))
	return TRUE;
    int num_children = Child.LargestDefined() + 1;
    for (int child = 0; child < num_children; child++)
	if (Child[child]->i_HasBlockDefs())
	    return TRUE;

    return FALSE;
}
 
void EV_Mcl::
SetBlockNumber (int num, int from, int to)
{
    int offset = 0;
    if (to < from)
	to = from;
    i_SetBlockNumber (num, from, to, offset);
}

void EV_Mcl::
i_SetBlockNumber (int num, int from, int to, int &offset)
{
    if (offset > to)
	return;
    EV_Mcl *Ptr = (EV_Mcl *) this;
    int ncells = Ptr -> LCellList.NumberOfCells ();
    int start = offset;
    int end = offset + ncells - 1;
    int lfrom = ((from >= start) && (from <= end)) ? from - start : ((from < start) && (to >= start)) ? 0 : -1;
    int lto = 	((to >= start) && (to <= end)) ? to - start : (lfrom >= 0) ? end - start : -1;
    if ((lfrom >= 0) && (lto >= 0)) {
    	LCellList.SetBlockNumber (num, lfrom, lto);
	LStatus += EV_MclLStatus::HasBlocks;
    }
    offset += ncells;
    int num_children = Child.LargestDefined() + 1;
    for (int child = 0; child < num_children; child++)
	Child[child]->i_SetBlockNumber(num, from, to, offset);
}
 
void EV_Mcl::
ResetBlockNumber (int num)
{
    LCellList.ResetBlockNumber (num);
    if (num < 0)
    	LStatus -= EV_MclLStatus::HasBlocks;
    int num_children = Child.LargestDefined() + 1;
    for (int child = 0; child < num_children; child++)
	Child[child]->ResetBlockNumber(num);
}

void EV_Mcl::
i_Reduce(EV_Mcl &p_mcl, ExprStatusType status, EV_VBlockArray *Blocking, EV_RedundancyRule redundancy_rule)
{
    TR_DEBUG3(OINT,BIT_31,FALSE,
	      "ENTER EV_Mcl::i_Reduce(p_mcl=%s,status=%08x),this=%s",
	      p_mcl.Id(),status,Id());
    if (TransactionCount[ReduceMcl] != GetGlobalTransCount())
    {
	boolean CheckRedundancy = LStatus.IsStatusSet(EV_MclLStatus::CheckRedundancies);
	if (redundancy_rule == EV_ListenToParentCRTrue) {
	    CheckRedundancy = TRUE;
	}
	else if (redundancy_rule == EV_ListenToParentCRFalse) {
	    CheckRedundancy = FALSE;
	}
	
	EV_VBlockArray *LBlock = Blocking;
	if (LBlock == NULL) {
	    LBlock = new EV_VBlockArray (this);
	    GetBlocking (*LBlock);
	}
	TransactionCount[ReduceMcl] = GetGlobalTransCount();
	int saved_p_mcl_RCellList_DomainId = p_mcl.RCellList.GetDomainId ();
	if (GetDomainId () != EVr_INVALID_SEGCXT_ID) {
	    p_mcl.RCellList.SetDomainId (GetDomainId ());	// Set Mcl.DomainId as HwCellList.DomainId
	}
	int num_cells              = LCellList.NumberOfCells();
	for (int cell = 0; (cell < num_cells); cell++)
	{
	    Expr *ee		  = LCellList.GetExpr(cell);
	    EVO_PinGroupExpr *pge = LCellList.GetInstance(cell);
	    int block_num	  = LCellList.GetBlockNumber(cell);
	    boolean Continue	  = TRUE;
	    if (block_num != 0) {
		if (LBlock -> GetOpenBlock () != block_num) {
		    if (((status == RUN_TIME_VARIANT) && ((ee && ee->IsRunTimeVariant(TRUE))  || (pge && pge->IsRunTimeVariant(TRUE)))) ||
			((status != RUN_TIME_VARIANT) && ((ee && ee->IsStatusFlagSet(status)) || (pge && pge->IsStatusFlagSet(status))))) {
			ev_BlockData *BData = LBlock -> GetBlockData (block_num);
			tr_assert (BData != NULL);
			EV_Mcl *PMcl = LBlock -> GetTop ();
			tr_assert (PMcl != NULL);
			PMcl -> TransferBlock (p_mcl.RCellList, BData->Start, BData->End);
			LBlock -> SetOpenBlock (block_num);
		    }
		}
	    }
	    else if (((status == RUN_TIME_VARIANT) && ((ee && ee->IsRunTimeVariant(TRUE))  || (pge && pge->IsRunTimeVariant(TRUE)))) ||
		     ((status != RUN_TIME_VARIANT) && ((ee && ee->IsStatusFlagSet(status)) || (pge && pge->IsStatusFlagSet(status)))))
	    {
		TR_DEBUG0(OINT,BIT_31,FALSE,"\tAdding cell to reduced list");
                // AddHwCell (unless changed) will not add another cell
                // into the list if a cell already existed with the same
                // resource instance and range.  This is not how the
                // hardware works but it have to be changed in HwCell
                // stuff and not here -- MMS -- Thu Oct 22 18:02:15 PDT
                // 1992
		p_mcl.RCellList.AddHwCell(this, LCellList.GetCell(cell),
                                          CheckRedundancy);
		if (LStatus.IsStatusSet(EV_MclLStatus::KeepSequential)) {
		    p_mcl.RCellList.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
		}
	    }
	}

	int num_children = Child.LargestDefined() + 1;
	for (int child = 0; child < num_children; child++)
	{
	    Child[child]->i_Reduce(p_mcl, status, LBlock, redundancy_rule);
	}
	if ((Blocking == NULL) && (LBlock != NULL))
	    delete LBlock;
	HStatus	-= EV_MclHStatus::NeedsEval; 
	p_mcl.RCellList.SetDomainId (saved_p_mcl_RCellList_DomainId);	// Unconditional restore the HwCellList.DomainId
    }
    TR_DEBUG3(OINT,BIT_31,FALSE,
	      "EXIT  EV_Mcl::i_Reduce(p_mcl=%s,status=%08x),this=%s",
	      p_mcl.Id(),status,Id());
}

void EV_Mcl::
#ifdef PHASE_EXEC_LIB
i_ReduceStoredState(ev_HwCellList &Normal,
                    ev_HwCellList &RunTime, 
		    ev_HwCellList &Seq,
                    boolean &HaveRTV,
		    EV_VBlockArray &Block)
#else
i_ReduceStoredState(ev_HwCellList &, ev_HwCellList &, ev_HwCellList &, boolean &, EV_VBlockArray &)
#endif
{
#ifdef PHASE_EXEC_LIB
    TR_DEBUG1(OINT,BIT_31,FALSE,
	      "ENTER EV_Mcl::i_ReduceStoredState(),this=%s",
	      Id());
    if (TransactionCount[ReduceMcl] != GetGlobalTransCount())
    {
	TransactionCount[ReduceMcl] = GetGlobalTransCount();
	int saved_Normal_DomainId = Normal.GetDomainId ();
	int saved_RunTime_DomainId = Normal.GetDomainId ();
	int saved_Seq_DomainId = Normal.GetDomainId ();
	if (GetDomainId () != EVr_INVALID_SEGCXT_ID) {
	    Normal.SetDomainId (GetDomainId ());	// Set Mcl.DomainId as HwCellList.DomainId
	    RunTime.SetDomainId (GetDomainId ());	// Set Mcl.DomainId as HwCellList.DomainId
	    Seq.SetDomainId (GetDomainId ());		// Set Mcl.DomainId as HwCellList.DomainId
	}
	int num_cells	 = LCellList.NumberOfCells();
	boolean lNormalAdded = FALSE, lRunTimeAdded = FALSE, lSeqAdded = FALSE;
	for (int cell = 0; (cell < num_cells); cell++)
	{
	    Expr *ee		  = LCellList.GetExpr(cell);
	    EVO_PinGroupExpr *pge = LCellList.GetInstance(cell);
	    int block_num = LCellList.GetBlockNumber(cell);

	    if ( block_num != 0 ) {
                int OpenBlock = Block.GetOpenBlock();
		if ( block_num != OpenBlock ) {
                    ev_BlockData *BData = Block.GetBlockData (block_num);
                    tr_assert (BData != NULL);
                    EV_Mcl *PMcl = Block.GetTop ();
                    tr_assert (PMcl != NULL);
		    if (HaveRTV || ( PMcl -> BlockCheckFlag (RUN_TIME_VARIANT, BData->Start, BData->End))) {
                        PMcl -> TransferBlock (RunTime, BData->Start, BData->End);
                        HaveRTV = TRUE;
		    } else
                        PMcl -> TransferBlock (Normal, BData->Start, BData->End);
                    Block.SetOpenBlock (block_num);
		}
	    }
	    else if ( (ee && ee->IsRunTimeVariant(TRUE)) || (pge && pge->IsRunTimeVariant(TRUE)) )
	    {
		TR_DEBUG0(OINT,BIT_31,FALSE,
			  "\tAdding cell to Run Time variant list");
		if (Block.HasBlocking ()) {
		    if (block_num != 0) {
		    }
		    else {
			lRunTimeAdded = TRUE;
		    	RunTime.AddHwCell(this, LCellList.GetCell(cell), FALSE);
		    }
		}
		else {
		    lRunTimeAdded = TRUE;
		    RunTime.AddHwCell(this, LCellList.GetCell(cell), FALSE);
		}
		HaveRTV	= TRUE;
	    }
	    else
	    {
		TR_DEBUG0(OINT,BIT_31,FALSE,"\tAdding cell to StoredState list");
		if (HaveRTV &&
		    LStatus.IsStatusSet(EV_MclLStatus::KeepSequential))
			// keep separate
		{
		    lRunTimeAdded = TRUE;
		    RunTime.AddHwCell(this, LCellList.GetCell(cell), FALSE);
		}
		else {
		    lNormalAdded = TRUE;
		    Normal.AddHwCell(this, LCellList.GetCell(cell), FALSE);
		}
	    }
	}
	if (num_cells > 0) {
	    if (LStatus.IsStatusSet(EV_MclLStatus::KeepSequential)) {
		if (lNormalAdded == TRUE) {
		    Normal.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
		}
		if (lRunTimeAdded == TRUE) {
		    RunTime.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
		}
		if (lSeqAdded == TRUE) {
		    Seq.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
		}
	    }
	}

	int num_children = Child.LargestDefined() + 1;
	for (int child = 0; child < num_children ; child++)
	{
	    Child[child]->i_ReduceStoredState(Normal,
                                              RunTime,
                                              Seq,
                                              HaveRTV,
					      Block);
	}
	HStatus	-= EV_MclHStatus::NeedsEval;
	Normal.SetDomainId (saved_Normal_DomainId);	// Unconditional restore the HwCellList.DomainId
	RunTime.SetDomainId (saved_RunTime_DomainId);	// Unconditional restore the HwCellList.DomainId
	Seq.SetDomainId (saved_Seq_DomainId);		// Unconditional restore the HwCellList.DomainId
    }
    TR_DEBUG1(OINT,BIT_31,FALSE,
	      "EXIT  EV_Mcl::i_ReduceStoredState()this=%s",
	      Id());
	
#endif
}

void EV_Mcl::
i_DelParent(EV_Mcl &mcl)
{
    DelArc(Parent,mcl);
}

void EV_Mcl::
i_DelChild(EV_Mcl &mcl)
{
    DelArc(Child,mcl);
    SetStatus(mcl.HStatus + EV_MclHStatus::NeedsResize + EV_MclHStatus::NeedsEval);
}

void EV_Mcl::
DelAllChildMcl()
{
    while (!Child[0].IsNull())
	DelChild(*(Child[0].dref()));
}

void EV_Mcl::
Reset (boolean lZapParent)
{
    while (!Child[0].IsNull())
	DelChild(*(Child[0].dref()));
    if (lZapParent == TRUE) {
	while (!Parent[0].IsNull())
	    DelParent(*(Parent[0].dref()));
    }
    LCellList.Zap ();
    RCellList.Zap ();
    SetStatus (EV_MclHStatus::NoStatus);
    LStatus -= EV_MclLStatus::Reduced;
}

#ifdef PHASE_EXEC_LIB
void EV_Mcl::
i_WriteLCellList(ev_Car **fifo, int32 fifo_cnt)
{
    TR_DEBUG3(OINT,BIT_31,FALSE,
	      "ENTER EV_Mcl::WriteLCellList(fifo=%08x),fifo_cnt=%d,this=%s",
	      fifo,fifo_cnt,Id());
			// Don't need to check for cycles here
    if (TransactionCount[ReduceMcl] != GetGlobalTransCount())
    {
	TR_DEBUG1(OINT,BIT_31,FALSE,
		  "\tTransactionCount out of date, writing cells into fifo,this=%s",
		  Id());
	TransactionCount[ReduceMcl] = GetGlobalTransCount();

	// If current MCL has KeepSequential flag, mark the LCellList to check for TPA to TC driver calls
	if (LStatus.IsStatusSet(EV_MclLStatus::KeepSequential)) {
	    LCellList.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
	}
	LCellList.Execute(fifo, fifo_cnt);
	int num_children = Child.LargestDefined() + 1;
	for (int child = 0; child < num_children; child++)
	    Child[child]->i_WriteLCellList(fifo, fifo_cnt);
    }
    TR_DEBUG4(OINT,BIT_31,FALSE,
	      "EXIT  EV_Mcl::WriteLCellList(fifo=%08x), wrote %d cells, %d total, this=%s",
	      fifo,LCellList.NumberOfCells(), fifo[0]->header.last_written, Id());
}

void EV_Mcl::
i_WriteLCellList(int32 &TotalLeft, int32 &CellsLeft, ev_Car **fifo, int32 &fifo_cnt)
{
    TR_DEBUG5(OINT,BIT_31,FALSE,
	      "ENTER EV_Mcl::WriteLCellList(TotalLeft=%d CellsLeft = %d fifo=%08x),fifo_cnt=%d,this=%s",
	      TotalLeft, CellsLeft, fifo,fifo_cnt,Id());
			// Don't need to check for cycles here
    if (TransactionCount[ReduceMcl] != GetGlobalTransCount())
    {
	TR_DEBUG1(OINT,BIT_31,FALSE,
		  "\tTransactionCount out of date, writing cells into fifo,this=%s",
		  Id());
	TransactionCount[ReduceMcl] = GetGlobalTransCount();

	// If current MCL has KeepSequential flag, mark the LCellList to check for TPA to TC driver calls
	if (LStatus.IsStatusSet(EV_MclLStatus::KeepSequential)) {
	    LCellList.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
	}
	LCellList.Execute(TotalLeft, CellsLeft, fifo, fifo_cnt);
	int num_children = Child.LargestDefined() + 1;
	for (int child = 0; child < num_children; child++)
	    Child[child]->i_WriteLCellList(TotalLeft, CellsLeft, fifo, fifo_cnt);
    }
    TR_DEBUG6(OINT,BIT_31,FALSE,
	      "EXIT  EV_Mcl::WriteLCellList(TotalLeft=%d CellsLeft = %d fifo=%08x), wrote %d cells, %d total, this=%s",
	      TotalLeft, CellsLeft, fifo,LCellList.NumberOfCells(), fifo[0]->header.last_written, Id());
}

ev_Car *EV_Mcl::
Execute(boolean in_vmem,
        boolean do_param_check)
{
   Region_Timer rt( "EV_Mcl::Execute", __FILE__, __LINE__, 0 );
    TIMESTAMP_SECTION("EV_Mcl::Execute()");
    TR_DEBUG2(OINT,BIT_31,FALSE,
	      "ENTER EV_Mcl::Execute(in_vmem=%d),this=%s",
	      in_vmem,Id());

    ev_Car *rval    = NULL;


    if (tr_sp->reset_flag == EVs_RUN_MODE)
    {
	int32 trans_num	= 0;
	int num_cells	= 1;
			// need to have one extra ev_Car for header info
	ev_Car *v_car_array = NULL;
			// Car array for virtual memory

	if (LStatus.IsStatusSet(EV_MclLStatus::Reduced))
	{
	    TR_DEBUG1(OINT,BIT_31,FALSE,
		      "\tStatus is Reduced, So sizing for RCellList,this=%s",
		      Id());
	    num_cells = RCellList.NumberOfCells() + 1 /* for the header */;
	}
	else
	    num_cells = GetSize() + 1;
			// for the header

	if (!in_vmem)
	{
	    ev_Car *car_array[MAX_TPA];
            memset( car_array, 0, sizeof( ev_Car* ) * MAX_TPA );
// 			// micro-fifo pointer array (per TPA)
// 	    for(int cnt = 0; cnt < MAX_TPA; cnt++) {
// 		car_array[cnt] = NULL;
// 	    }
	    int32 fifo_count = 0;
	    int32 MicroFifoCellsLeft = 0;

			// Doing real tester stuff
	    if (GetStoredStateStatus() &&
		LStatus.IsStatusSet(EV_MclLStatus::StoredStateOk))
			// OK to stored state stuff
	    {
		TR_DEBUG1(OINT,BIT_31,FALSE,"\tStored State Creation Begins ,this=%s",Id());
		if (StoredState())
			// create the Stored state
		{
		    num_cells = RCellList.NumberOfCells() + 1;
			// for the header
		    TR_DEBUG2(OINT,BIT_31,FALSE,
			      "\tStored State Creation Created a RCellList of %d ,this=%s"
			      ,num_cells,Id());
		}
		else
		{
		    EV_WARNING0(FALSE, "Stored State Creation Failed!");
		    num_cells = GetSize() + 1;
			// use the orginal size
		}
		TIMESTAMP("StoredState stuff");
	    }
	    else
	    {
		if (LStatus.IsStatusSet(EV_MclLStatus::StoredStated))
		{ 
			// have a stored state but usage is turned off, so zap
			// the stored state 
		    TR_DEBUG1(OINT,BIT_31,FALSE,
			      "\tStored State Turned Off ,this=%s",
			      Id());
		    ZapStoredState();
		    TIMESTAMP("ZapStoredState()");
		}
	    }
			// indicate that we are going into the microfifo
	    EV_CURTP->SetChangeFlags(EVG_HARDWARE_CELL_EXEC);

	    MicroFifoCellsLeft = num_cells;
	    int CellsLeft = 0;	/* this is set and modified in the Execute */
	    
	    if (LStatus.IsStatusSet(EV_MclLStatus::StoredStated) ||
		LStatus.IsStatusSet(EV_MclLStatus::Reduced))
	    {
		TR_DEBUG1(OINT,BIT_31,FALSE,
			  "\tStatus is Reduced or StoredStated, so writing out RCellList ONLY,this=%s",
			  Id());
		// If current MCL has KeepSequential flag, mark the RCellList to check for TPA to TC driver calls
		if (LStatus.IsStatusSet(EV_MclLStatus::KeepSequential)) {
		    RCellList.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
		}
		RCellList.Execute(MicroFifoCellsLeft, CellsLeft, car_array, fifo_count, LStatus.IsStatusSet(EV_MclLStatus::StoredStated), FALSE, do_param_check);
		TIMESTAMP("RCellList.Execute()");

	    }
	    else if (num_cells > 1) /* don't do anything if it is empty */
	    {
		/* fifo_count and CellsLeft  are set inside the WriteCellList */
		WriteLCellList(MicroFifoCellsLeft, CellsLeft, car_array, fifo_count);
		for (int index = 0; index < fifo_count && car_array[index] != NULL ; index++)
		{
		    ev_Car *tmp_car = car_array[index];
                    while (car_array[index]->header.last_written < (MicroFifoCellsLeft - 1 ))
                        // fill any empty spaces with NOPS
                    {
                        (tmp_car+1)->car.resource = FIRST_REG;
                        car_array[index]->header.last_written++;
                        tmp_car++;
                    }
		    EV_ASSERT2(car_array[index]->header.magic == CAR_MAGIC,
			       "Bad Magic number %d != %d",
			       car_array[index]->header.magic,CAR_MAGIC);
		}
	    }

			// done with the micro fifo
	    EV_CURTP->ResetChangeFlags(EVG_HARDWARE_CELL_EXEC);

	    TR_DEBUG4(OINT,BIT_30,FALSE,
		      "EXIT  EV_Mcl::Execute(in_vmem=%d)=%08x,wrote %d cells, this=%s\n",
		      in_vmem,rval,(car_array[0] != NULL ? car_array[0]->header.last_written: 0) ,Id());

	    HStatus -= EV_MclHStatus::IsDirty;
	}
	else
	{
	    TR_DEBUG1(OINT,BIT_31,FALSE,
		      "\tin_vmem is TRUE, allocating car array in virual memory,this=%s",
		      Id());
            if (LStatus.IsStatusSet(EV_MclLStatus::StoredStated))
                // The assumption is that if I get here that I'm doing focus
                // calibration and there's still a stored state at this
                // level. So, zap the stored state and update num cells. (The
                // was done after talking to Mark Deome and Stuart Nelson. If
                // you have any questions, please see them).
            { 
                // have a stored state but usage is turned off, so zap
                // the stored state 
                TR_DEBUG1(OINT,BIT_31,FALSE,
                          "\tStored State Turned Off ,this=%s",
                          Id());
                ZapStoredState();
                TIMESTAMP("ZapStoredState()");
            }
//            num_cells = GetSize() + 1;
				/* This service can only work in single site. At this time,
				   the only consumers of the in_vmem capability is the EVe_ParSearch
				   and EVe_ParamSearch ETICs. In that, they don't want any
				   multi-values because they will be manipulating the values.
				   So this is good for the two consumers and it will cause this
				   routing to hang or corrupt memory if called with multi-values. */
	    ev_SiteInfo SaveSites = EV_CURTP -> GetActiveSites();
	    ev_SiteIterator Iter(SaveSites);
	    EV_CURTP -> GetActiveSites().SetSite(Iter.Start());
	    v_car_array				     = new ev_Car[num_cells];
            memset( v_car_array, 0, sizeof( ev_Car ) * num_cells );
	    v_car_array[0].header.transaction_number = 0;
	    v_car_array[0].header.last_written	     = 0;
	    v_car_array[0].header.size		     = num_cells;
	    v_car_array[0].header.magic		     = CAR_MAGIC;

	    if (LStatus.IsStatusSet(EV_MclLStatus::Reduced)) {
		// If current MCL has KeepSequential flag, mark the RCellList to check for TPA to TC driver calls
		if (LStatus.IsStatusSet(EV_MclLStatus::KeepSequential)) {
		    RCellList.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
		}
		RCellList.Execute((ev_Car **)&v_car_array, 1);
	    }
	    else
            	WriteLCellList((ev_Car **)&v_car_array,1);
            while (v_car_array[0].header.last_written < (num_cells - 1))
                // fill any empty spaces with NOPS
            {
                v_car_array[v_car_array[0].header.last_written+1].car.resource = 
                                                                                 FIRST_REG;
                v_car_array[0].header.last_written++;
	    }
	    rval = v_car_array;

	    EV_ASSERT2(v_car_array[0].header.size == num_cells,
		       "car_array size %d != num_cells %d",
		       v_car_array[0].header.size,num_cells);
	    EV_ASSERT2(v_car_array[0].header.last_written == num_cells - 1,
		       "Last written cell at %d not %d",
		       v_car_array[0].header.last_written,num_cells-1);
	    EV_ASSERT2(v_car_array[0].header.magic == CAR_MAGIC,
		       "Bad Magic number %d != %d",
		       v_car_array[0].header.magic,CAR_MAGIC);

	    TR_DEBUG4(OINT,BIT_30,FALSE,
		      "EXIT  EV_Mcl::Execute(in_vmem=%d)=%08x,wrote %d cells, this=%s\n",
		      in_vmem,rval,v_car_array[0].header.last_written,Id());
	    EV_CURTP->GetActiveSites() = SaveSites;
	}
    }
    return rval;
}

void EV_Mcl::
ExtractHwCells(ev_HwCellList& cell_list)
// This is a recursive routine which writes the contents of the LCellList into
// cell_list. It then calls ExtractHwCells() on its children. It returns total
// number of cells extracted in cell_list.
{
    IncGlobalTransCount();
    i_ExtractHwCells(cell_list);
    TR_DEBUG0(OINT,BIT_30,FALSE,
	      "*** DONE READING HEIRARCHICAL LOCAL CELL LISTS ***");
}

void EV_Mcl::
i_ExtractHwCells(ev_HwCellList& cell_list)
{
    TR_DEBUG1(OINT,BIT_31,FALSE,
	      "ENTER EV_Mcl::ExtractHwCells(),this=%s",
	      Id());
    // Don't need to check for cycles here
    if (TransactionCount[ExtractHwCell] != GetGlobalTransCount())
    {
	TR_DEBUG1(OINT,BIT_31,FALSE,
		  "\tTransactionCount out of date, writing cells into fifo,this=%s",
		  Id());
	TransactionCount[ExtractHwCell] = GetGlobalTransCount();

	int saved_cell_list_DomainId = cell_list.GetDomainId ();
	if (GetDomainId () != EVr_INVALID_SEGCXT_ID) {
	    cell_list.SetDomainId (GetDomainId ());		// Set Mcl.DomainId as HwCellList.DomainId
	}
	boolean LCellListUsed = FALSE;
	int num_cells = LCellList.NumberOfCells();
	for (int cell = 0; (cell < num_cells); cell++)
	{
	    LCellListUsed = TRUE;
	    cell_list.AddHwCell(this, LCellList.GetCell(cell));
	}
	if (LCellListUsed == TRUE) {
	    if (LStatus.IsStatusSet(EV_MclLStatus::KeepSequential)) {
		cell_list.SetHWCellListStatus (ev_HWCL_NeedsTCDriver);
	    }
	}
	int num_children = Child.LargestDefined() + 1;
	for (int child = 0; child < num_children; child++)
	    Child[child]->i_ExtractHwCells(cell_list);
	cell_list.SetDomainId (saved_cell_list_DomainId);	// Unconditional restore the HwCellList.DomainId
    }
    TR_DEBUG1(OINT,BIT_31,FALSE,
	      "EXIT  EV_Mcl::ExtractHwCells(), this=%s",
	      Id());
}

#endif

