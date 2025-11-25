#include <TestProg.hxx>
#include <RunTimeData.hxx>
#include <UTL_ModelInterface.h>

#include <Profiler/Region_Timer.hxx>

#if PHASE_EXEC_LIB
#include <etic/EVe_Sites.hxx>
#endif

boolean EV_Mcl::
AddRPinFilter(EVO_PinGroupExpr *instance)
{
	return RCellList.AddHwCell(NULL,instance,EVp_PIN_FILT,0,0);
}

boolean EV_Mcl::
RemoveRPinFilter()
{
	return RCellList.AddHwCell(NULL,NULL,EVp_PIN_UNFILT,0,0);
}


/* ***************************************************************************** */
/* Moving common functions here because this file is in all tester types. .MED. */
/* ***************************************************************************** */

EV_VBlockArray::
EV_VBlockArray (EV_Mcl *top) : List (BASE_SHMINFO, 0, sizeof (ev_BlockData) / sizeof (int)), OpenBlock (0), Top (top), HasBlocks (FALSE)
{
}

EV_VBlockArray::
EV_VBlockArray (const EV_VBlockArray &other) : List (other.List), OpenBlock (0), Top (other.Top), HasBlocks (other.HasBlocks)
{
}

EV_VBlockArray::
~EV_VBlockArray ()
{
}

int EV_VBlockArray::
FindBlock (int num) const
{
    int NData = List.GetSize () / (sizeof (ev_BlockData) / sizeof (int));
    ev_BlockData *Data = (ev_BlockData *) List.GetArray ();
    for (int ii = 0; ii < NData; ii++)
	if (Data[ii].BlockNum == num)
	    return ii;
    return -1;
}


ev_BlockData *EV_VBlockArray::
GetBlockData (int num) const
{
    int pos = FindBlock (num);
    if (pos >= 0) {
	ev_BlockData *Data = (ev_BlockData *) List.GetArray ();
	return &Data[pos];
    }
    return NULL;
}

void EV_VBlockArray::
AddBlock (int num, int start, int end)
{
    int Pos = (List.LargestDefined () + 1) / (sizeof (ev_BlockData) / sizeof (int));
    List.PreSize (Pos * (sizeof (ev_BlockData) / sizeof (int)));
    ev_BlockData *Data = (ev_BlockData *) List.GetArray ();
    Data[Pos].BlockNum = num;
    Data[Pos].Start = start;
    Data[Pos].End = end;
    HasBlocks = TRUE;
}

void EV_VBlockArray::
UpdateBlock (int pos, int start, int end)
{
    int size = List.GetSize () / (sizeof (ev_BlockData) / sizeof (int));
    if ((pos >= 0) && (pos < size)) {
	ev_BlockData *Data = (ev_BlockData *) List.GetArray ();
	if (Data[pos].Start > start)
	   Data[pos].Start = start;
	if (Data[pos].End < end)
	   Data[pos].End = end;
    }
}

void EV_VBlockArray::
Zap ()
{
    List.Zap ();
    OpenBlock = 0;
    HasBlocks = FALSE;
}

/* ***************************************************************************** */

void EV_Mcl::
ZapStoredState(ev_SiteNumber Site)
{
    TR_DEBUG2(OINT,BIT_31,FALSE,
	      "ENTER EV_Mcl::ZapStoredState(),this=%s Site = %d",
	      Id(), Site);
    EV_ASSERT1(!LStatus.IsStatusSet(EV_MclLStatus::Reduced),
	       "illegal STORE_STATE operation on Reduced Master Cell List, LStatus=%s",
	       LStatus.Print());
    if (Site != ev_NoSite)
    {
        if (MclStoredStateId[Site].Valid())
        {
	    MclStoredStateId[Site].Delete();
	    ValidStoredStateSites.RemoveSite(Site);
        }
        MclStoredStateId[Site].Zap();
    }
    else
    { // Zap everything
	if (LStatus.IsStatusSet(EV_MclLStatus::ParallelSS)) {
            if (MclStoredStateId[1].Valid())
	    	MclStoredStateId[1].Delete();
	    MclStoredStateId[1].Zap();
	}
	else {
	    ev_PackedSiteIterator Iter(ValidStoredStateSites);
	    for(ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            	if (MclStoredStateId[site].Valid())
	            MclStoredStateId[site].Delete();
	    	MclStoredStateId[site].Zap();
	    }
	}
	ValidStoredStateSites.SetSite(ev_NoSite);	/* clear everything off */
	ValidStoredStateSites.Update();
        int num_cells = RCellList.NumberOfCells();
        for (int cell = 0; cell < num_cells; cell++)
        {
	    if (RCellList.GetResource(cell) == EVp_SS_EXEC)
			    // if this is a stored state
	    {
	            ev_StoredStateId NormalId(ev_StoredStateId::
				          MergeSSData(RCellList.GetRange(cell),
						      ev_StoredStateId::Sequential));
	        NormalId.Delete();
			    // delete the Stored state in TPA
            }
        }
        LStatus -= EV_MclLStatus::StoredStated;
        RCellList.Zap();
    }
}

void EV_Mcl::
i_SetStatus(const EV_MclHStatus &status)
{
    TR_DEBUG2(OINT, BIT_21, FALSE,
	      "ENTER EV_Mcl::i_SetStatus(status=%s), this = %s",
	      status.Print(),Id());

    EV_ASSERT2(!HStatus.IsStatusSet(status),
	       "HStatus=%s, %s already set",
	       HStatus.Print(),status.Print());
    if (TransactionCount[SetMclStatus] != GetGlobalTransCount())
    {
	TransactionCount[SetMclStatus] = GetGlobalTransCount();
	HStatus	       += status;
	if (LStatus.IsStatusSet(EV_MclLStatus::MultiSSMcl) && (status.IsStatusSet(EV_MclHStatus::NeedsEval) ||
		status.IsStatusSet(EV_MclHStatus::NeedsResize) || status.IsStatusSet(EV_MclHStatus::IsDirty))) {
					/* This is a hack but I can't see putting in a shared memory
					   virtual table just to do this one notification. If I'm wrong
					   then feel free to call me a hacker. .MED. */
	    ((EV_MultiSSMcl *)this) -> SetStat(-1, EV_MclDirty);
	}
	int num_parents	= Parent.LargestDefined() + 1;
	for (int parent = 0; parent < num_parents; parent++)
	    Parent[parent]->SetStatus(status);
    }
    TR_DEBUG2(OINT, BIT_20, FALSE,
	      "EXIT  EV_Mcl::SetStatus(status=%s), this = %s",
	      status.Print(),Id());
}

boolean EV_Mcl::
StoredState()
{
    boolean rval = TRUE;
#ifdef PHASE_EXEC_LIB
    if (LStatus.IsStatusSet(EV_MclLStatus::StoredStated) &&
	!(HStatus.IsStatusSet(EV_MclHStatus::NeedsResize) ||
	  HStatus.IsStatusSet(EV_MclHStatus::NeedsEval))) {

	/* if stored states have already been created */
	if (LStatus.IsStatusSet(EV_MclLStatus::ParallelSS)) {
	    ev_SiteInfo Temp = ~ValidStoredStateSites;
	    Temp &= EV_CURTP -> GetActiveSites();
	    if (Temp.NumberOfSites() > 0) {
	    	ZapStoredState();
	    	CreateStoredState(ev_PackedSiteInfo(EV_CURTP -> GetActiveSites()));
	    }
	}
	else {
	    ev_PackedSiteInfo Tmp(ValidStoredStateSites);

	    Tmp &= EV_CURTP->GetActiveSites();
	    if (!(Tmp == EV_CURTP->GetActiveSites())) { /* Not all active sites are valid */
	    	Tmp = ~ValidStoredStateSites;
	    	Tmp &= EV_CURTP->GetActiveSites();
	    	CreateStoredState(Tmp);
	    }
	}
    } else {
	ZapStoredState();
	CreateStoredState(ev_PackedSiteInfo(EV_CURTP->GetActiveSites()));
    }
#endif
    return rval;
}

boolean EV_Mcl::
NeedToRun()
{
   Region_Timer rt( "EV_Mcl::NeedToRun", __FILE__, __LINE__, 0 );
#if PHASE_EXEC_LIB
    boolean ret = FALSE;
    if ( HStatus.IsStatusSet(EV_MclHStatus::HaveRunTimeVariant) ) {
	TR_DEBUG0(OINT, BIT_1,FALSE,"HAVE RUNTIMEVARIANT: \n");
	ret = ev_True;
    } else if (!GetStoredStateStatus() ||
	       HStatus.IsStatusSet(EV_MclHStatus::NeedsEval) ||
	       !(LStatus.IsStatusSet(EV_MclLStatus::StoredStateOk)) ||
	       !(LStatus.IsStatusSet(EV_MclLStatus::StoredStated))) {
	ret = ev_True;
    } else {
	/* Now we need to find out if the stored states we have is valid for all
	   the active sites we want to run */
	ev_PackedSiteInfo Tmp = ValidStoredStateSites;
	Tmp &= EV_CURTP->GetActiveSites();	// make sure all active site have a valid site associated with it
	if (Tmp == EV_CURTP->GetActiveSites()) {
	    TR_DEBUG0(OINT, BIT_1, FALSE, "EVERYONE IS HAPPY AND VALID");
	    ret = ev_False;

	    // Need to check for valid stored states only if it's not empty.
	    if (!LStatus.IsStatusSet(EV_MclLStatus::EmptyMcl) && !(LStatus.IsStatusSet(EV_MclLStatus::ParallelSS))) {
		/* HELP : We May not need this check to see if all the stored states are valid  */
		Tmp = EV_CURTP->GetActiveSites();
		ev_PackedSiteIterator Iter(Tmp);
		for(ev_SiteNumber Site = Iter.Start(); !Iter.Done(); Site = Iter.Next()) {
		    if (!MclStoredStateId[Site].Valid()) {
			ValidStoredStateSites.RemoveSite(Site);
			TR_DEBUG1(OINT, BIT_1, FALSE, "SITE %d is not VALID anymore ", Site);
			ret = ev_True;
			break;
		    }
		}
	    }
	} else {
	    TR_DEBUG0(OINT, BIT_1, FALSE, "EVERYONE IS NOT HAPPY AND NOT VALID");
	    ret = ev_True;
	}
    }
   return ret;
#else
    return FALSE;
#endif
}


void EV_Mcl::
ExecStoredState()
{
   Region_Timer rt( "EV_Mcl::ExecStoredState", __FILE__, __LINE__, 0 );
#if PHASE_EXEC_LIB
    if (GetStoredStateStatus() && !(HStatus.IsStatusSet(EV_MclHStatus::NeedsEval)) &&
	LStatus.IsStatusSet(EV_MclLStatus::StoredStateOk) && LStatus.IsStatusSet(EV_MclLStatus::StoredStated)
	&& !LStatus.IsStatusSet(EV_MclLStatus::EmptyMcl)) {

		/* If the parallel stored state flag is set, call the appropriate driver. Otherwise
		   walk each site and execute them one at a time */
	if (LStatus.IsStatusSet(EV_MclLStatus::ParallelSS)) {
	    if (!MclStoredStateId[1].Valid())
		ValidStoredStateSites.Reset();
	    else
		MclStoredStateId[1].Execute(1);
	} else {
	    ev_PackedSiteInfo Tmp = ValidStoredStateSites;
	    ev_PackedSiteIterator Iter((Tmp &= (ev_PackedSiteInfo) EV_CURTP->GetActiveSites()));
	    for (ev_SiteNumber Site = Iter.Start(); !Iter.Done(); Site = Iter.Next()) {
	    	if (!MclStoredStateId[Site].Valid()) {
		    ValidStoredStateSites.RemoveSite(Site);
		    TR_DEBUG1(OINT, BIT_1, FALSE, "    ExecStoredState() SITE %d is not VALID anymore ", Site);
	    	}
		else
		    MclStoredStateId[Site].Execute(Site);
	    }
	}
	HStatus -= EV_MclHStatus::IsDirty;
    }
#endif
}

boolean EV_Mcl::
#if PHASE_EXEC_LIB
CreateStoredState(const ev_PackedSiteInfo &SitesToDo)
#else
CreateStoredState(const ev_PackedSiteInfo &)
#endif
{
	boolean rval = ev_True;
#if PHASE_EXEC_LIB
	IncGlobalTransCount();
	ev_HwCellList Normal;
	ev_HwCellList BeforeSS;
	boolean evRunTimeVariant = FALSE;
	HStatus			-= EV_MclHStatus::HaveRunTimeVariant;
	EV_VBlockArray Block (this);
	GetBlocking (Block);

	i_ReduceStoredState(Normal,
                            RCellList,
                            BeforeSS,
                            evRunTimeVariant,
			    Block);

			// call the internal stored state routine
	if (Normal.NumberOfCells() > 0) {
        ev_StoredStateId::StoredStateType type = (LStatus.IsStatusSet(EV_MclLStatus::StoredStateInHwCell)) ? ev_StoredStateId::HWCell : ev_StoredStateId::Sequential;
	    if (LStatus.IsStatusSet(EV_MclLStatus::ParallelSS)) {
		if (!MclStoredStateId[1].Valid()) {
		    if ((rval = MclStoredStateId[1].OpenCreate(type))) {
			Normal.Execute(TRUE, TRUE, TRUE);  // This Execute also processes the Unison cells
			MclStoredStateId[1].Close();
			ValidStoredStateSites = EV_CURTP->GetActiveSites();
		    }
		}
	    }
	    else {
	    	ev_PackedSiteInfo Tmp(ev_NoSite);
	    	ev_PackedSiteInfo SaveSites(EV_CURTP->GetActiveSites());;
	    	ev_PackedSiteIterator Iter(SitesToDo);
	    	for(ev_SiteNumber Site = Iter.Start(); !Iter.Done(); Site = Iter.Next()) {
		    if (!MclStoredStateId[Site].Valid()) {
			TR_DEBUG1(OINT, BIT_2, FALSE,"EV_Mcl::StoredState() Creating stored state for Site %d", Site);

			Tmp.SetSite(Site);
			force_active_sites(Tmp, __FILE__, __LINE__);
			if ((rval = MclStoredStateId[Site].OpenCreate(type))) {
				Normal.Execute();           // This Execute also processes the Unison cells
				MclStoredStateId[Site].Close();
				ValidStoredStateSites.AddSite(Site);
				TR_DEBUG2(OINT, BIT_2, FALSE," 	    EV_Mcl::StoredState() Created stored state %d for Site %d ", MclStoredStateId[Site].GetId(), Site);
			}
		    }
	    	}
	    	force_active_sites(SaveSites, __FILE__, __LINE__);
	    }
	    Normal.UpdateLastLevels();
	    LStatus -= EV_MclLStatus::EmptyMcl;
	    HStatus -= EV_MclHStatus::IsDirty;
	}
	else {
	    // Save current sites as ValidStoredSites, eventhough there are no cells.
	    ValidStoredStateSites |= SitesToDo;
	    LStatus += EV_MclLStatus::EmptyMcl;
	}
	if (rval)
	{
	    LStatus += EV_MclLStatus::StoredStated;
	    if (evRunTimeVariant == TRUE) {
		HStatus			+= EV_MclHStatus::HaveRunTimeVariant;
	    }
	    EV_ASSERT1(!HStatus.IsStatusSet(EV_MclHStatus::NeedsResize),
		       "Stored State created, but Mcl still needs resize, HStatus = %s",
		       HStatus.Print());
	}
#endif
	return rval;
}

void EV_Mcl::
i_DebugDump(FILE *file, int indent) const
{
    EV_Mcl *This = (EV_Mcl*)this;
    // Cast away constness to deal with the traversal of the graph at this
    // point.

    fprintf(file,"%sMcl: %s\n", EV_NS(Indent(indent)),EV_NS(Id()));
    fprintf(file,"%sLStatus=%s\n", EV_NS(Indent(indent+1)),EV_NS(LStatus.Print()));
    fprintf(file,"%sHStatus=%s\n", EV_NS(Indent(indent+1)),EV_NS(HStatus.Print()));
    fprintf(file,"%sDomainId=%d, NumCells=%d\n", EV_NS(Indent(indent+1)), GetDomainId (), NumCells);
    if (TR_DEBUG (OINT, BIT_23, 0)) {	// to get TransactionCount, MclContextId set BIT_23 (0x00800000)
	fprintf(file,"%s[# - MclAction      ]: TransactionCount, MclContextId\n", EV_NS(Indent(indent+1)));
	for (int action = 0; action < NumMclActions; action++) {
	    fprintf(file,"%s[%d - %15s]: %16d, %12d\n", EV_NS(Indent(indent+1)), action, EV_Mcl::GetMclActionNames ((MclAction) action), TransactionCount[action], MclContextId[action]);
	}
    }
    fprintf(file,"%sStoredState:\n", EV_NS(Indent(indent+1)));
    fprintf(file,"%sValidStoredStateSites:\n", EV_NS(Indent(indent+2)));
    ValidStoredStateSites.DebugDump(file, indent+3);
    if (LStatus.IsStatusSet(EV_MclLStatus::ParallelSS)) {
	fprintf(file,"%sSite %d: ", EV_NS(Indent(indent+2)), 1);
	This->MclStoredStateId[1].DebugDump(file, indent+3);
    }
    else {
    	ev_PackedSiteIterator Iter(ValidStoredStateSites);
    	for(ev_SiteNumber Site = Iter.Start(); !Iter.Done(); Site = Iter.Next()) {
            fprintf(file,"%sSite %d: ", EV_NS(Indent(indent+2)), Site);
            This->MclStoredStateId[Site].DebugDump(file, indent+3);
	}
    }
    if (This->LCellList.NumberOfCells() > 0) {
	fprintf(file,"%sLCellList:\n", EV_NS(Indent(indent+1)));
	This->LCellList.DebugDump(file,indent+2);
    }
    if (This->RCellList.NumberOfCells() > 0) {
        fprintf(file,"%sRCellList:\n", EV_NS(Indent(indent+1)));
        This->RCellList.DebugDump(file,indent+2);
    }
    int num_children = Child.LargestDefined() + 1;
    if (num_children > 0) {
	bool is_lstatus_context_based = (LStatus.IsStatusSet(EV_MclLStatus::LContextBased)) ? true : false;
        fprintf(file,"%sChildren: (num_children = %d)\n", EV_NS(Indent(indent+1)), num_children);
        for (int cc = 0; cc < num_children; cc++) {
	    fprintf(file,"%sChild[%d]:", EV_NS(Indent(indent+2)), cc);
	    if (is_lstatus_context_based == true) {
		fprintf(file," ChildMask = 0x%08x", ChildMasks[cc]);
	    }
	    fprintf(file,"\n");
            This->Child[cc]->i_DebugDump(file,indent+2);
	}
    }
}

void EV_Mcl::
HWSpecificInit (EV_Mcl &mcl)
{
// *** to be cleaned up in UOX
// SPR 132359 - Unconditionally set the AllSites flag, so that only one stored state
// is used for all sites. Long term we need to add a Unison driver property to
// query the digital driver for whether it requires/supports timing  stored state per site
//    if (ev_ts->TesterHWConfig.tester_config.valid_baseline_for_hw_ss) {
//	mcl.SetAllSites ();
//    }
    mcl.SetAllSites ();
}

/* ***************************************************************************** */

EV_MultiSSMcl::
EV_MultiSSMcl() : EV_Mcl(),
		  SSIds(BASE_SHMINFO), SSStatus(BASE_SHMINFO, 0), RTVs(BASE_SHMINFO), ExecBeforeSSList()
{
    LStatus += EV_MclLStatus::MultiSSMcl;
    LStatus += EV_MclLStatus::StoredStateOk;
}

EV_MultiSSMcl::
EV_MultiSSMcl(const EV_MclLStatus &stat) : EV_Mcl(stat),
			SSIds(BASE_SHMINFO), SSStatus(BASE_SHMINFO, 0), RTVs(BASE_SHMINFO), ExecBeforeSSList()
{
    LStatus += EV_MclLStatus::MultiSSMcl;
    LStatus += EV_MclLStatus::StoredStateOk;
}

EV_MultiSSMcl::
~EV_MultiSSMcl()
{
    ZapSS(-1);		/* clear out the stored states */
}

boolean EV_MultiSSMcl::
#ifdef PHASE_EXEC_LIB
SSReady(int which, int (*init)(ev_HwCellList &))
#else
SSReady(int , int (*)(ev_HwCellList &))
#endif
{
    boolean rval = FALSE;
#ifdef PHASE_EXEC_LIB
    ev_SiteInfo activeButNotSS = EV_CURTP -> GetActiveSites() & ~(SSValidStoredStateSites[which]);
    if ((which >= 0) && GetStoredStateStatus() && LStatus.IsStatusSet(EV_MclLStatus::StoredStateOk)) {
	if (((SSStatus[which] & EV_MclStoredStated) == 0) || (SSStatus[which] & EV_MclDirty) ||
            activeButNotSS.NumberOfSites() > 0) {
	    ZapSS(which);
	    CreateSS(which, init);
	}
	rval = TRUE;
    }
#endif
    return rval;
}

boolean EV_MultiSSMcl::
ExecSS(int which)
{
    Region_Timer rt( "EV_MultiSSMcl::ExecSS", __FILE__, __LINE__, 0 );
    if ((which >= 0) && (which < SSStatus.GetSize())) {
#ifdef PHASE_EXEC_LIB
		/* We either process a single stored state for all sites or we have a space for each possible
		   loaded site. Remember the sites start at one so we'll be offset by 1 from the site numbers. */
	if (LStatus.IsStatusSet(EV_MclLStatus::AllSites)) {
	    if (SSIds.Valid(which))
		SSIds.Execute(which);
	}
	else {
	    int num = EV_CURTP -> GetLoadedSites().GetMaxSite();
	    int start = which * num;
	    int last = start + (num - 1);
	    ev_SiteIterator Iter(EV_CURTP -> GetActiveSites());
	    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		int ii = start + (site - 1);
		if ((ii >= start) && (ii <= last))
	    	    if (SSIds.Valid(ii))
			SSIds.Execute(ii);
	    }
	}
	return TRUE;
#endif
    }
    return FALSE;
}

void EV_MultiSSMcl::
SetStat(int which, EV_MclGlobalStatus stat)
{
    if (which >= 0)
	SSStatus[which] = SSStatus[which] | stat;
    else {				/* hit them all */
	int num = SSStatus.LargestDefined() + 1;
	for (int ii = 0; ii < num; ii++)
	    SSStatus[ii] = SSStatus[ii] | stat;
    }
}

void EV_MultiSSMcl::
#ifdef PHASE_EXEC_LIB
Exec(int which, boolean do_param_check, boolean exec_ss)
#else
Exec(int, boolean, boolean)
#endif
{
#ifdef PHASE_EXEC_LIB
    Region_Timer rt( "EV_MultiSSMcl::Exec", __FILE__, __LINE__, 0 );

    if ((tr_sp->reset_flag == EVs_RUN_MODE) && (which >= 0)) {
	int num_cells	= 1;
		/* We either process a single stored state for all sites or we have a space for each possible
		   loaded site. Remember the sites start at one so we'll be offset by 1 from the site numbers. */
	int num = LStatus.IsStatusSet(EV_MclLStatus::AllSites) ? 1 : EV_CURTP -> GetLoadedSites().GetMaxSite();
	int start = which * num;
	int last = start + (num - 1);
			// need to have one extra ev_Car for header info
	if (LStatus.IsStatusSet(EV_MclLStatus::Reduced))
	    num_cells = RCellList.NumberOfCells() + 1; // for the header
	else
	    num_cells = GetSize() + 1; 			// for the header

	if (SSReady(which, NULL)) {  		// create the Stored state
	    ev_HwCellList *rtv = RTVs[which].dref();
	    num_cells = (rtv != NULL) ? rtv -> NumberOfCells() + 1 : 1;
	}
	else {
	    num_cells = GetSize() + 1; // use the orginal size
			// have a stored state but usage is turned off, so zap the stored state
	    if (SSStatus[which] & EV_MclStoredStated)
		ZapSS(which);
	}

			// indicate that we are going into the microfifo
	EV_CURTP->SetChangeFlags(EVG_HARDWARE_CELL_EXEC);

	ev_Car *car_array[MAX_TPA];
        memset( car_array, 0, sizeof( ev_Car* ) * MAX_TPA );
	int32 fifo_count = 0;
	int32 MicroFifoCellsLeft = 0;
	int CellsLeft = 0;	/* this is set and modified in the Execute */

	boolean is_stored_state = (SSStatus[which] & EV_MclStoredStated) ? TRUE : FALSE;
	if (is_stored_state || LStatus.IsStatusSet(EV_MclLStatus::Reduced)) {
            if ((is_stored_state) && (exec_ss)) {
                if (ExecBeforeSSList.NumberOfCells() > 0)
                    ExecBeforeSSList.ExecuteUnison();
		ExecSS(which);
	    }
	    ev_HwCellList *rtv = RTVs[which].dref();
	    if (rtv != NULL) {
		int nUnison = rtv -> ExecuteUnison();
		if ((nUnison < (num_cells - 1)) && (UTL_GetDigitalBurstSelfSufficiency() == false)) {
		    MicroFifoCellsLeft = num_cells - nUnison;
	    	    rtv -> Execute(MicroFifoCellsLeft, CellsLeft, car_array, fifo_count, is_stored_state, FALSE, do_param_check);
		}
	    }
	}
	else if (num_cells > 1) {
		/* fifo_count and CellsLeft  are set inside the WriteCellList */
            if (ExecBeforeSSList.NumberOfCells() > 0)
                ExecBeforeSSList.ExecuteUnison();
	    int nUnison = ExecuteUnison();
	    if ((nUnison < (num_cells - 1)) && (UTL_GetDigitalBurstSelfSufficiency() == false)) {
		MicroFifoCellsLeft = num_cells - nUnison;
	    	WriteLCellList(MicroFifoCellsLeft, CellsLeft, car_array, fifo_count);
	    	for (int index = 0; index < fifo_count && car_array[index] != NULL ; index++) {
		    ev_Car *tmp_car = car_array[index];
		    while (car_array[index]->header.last_written < (MicroFifoCellsLeft - 1 )) {
                        // fill any empty spaces with NOPS
                        (tmp_car+1)->car.resource = FIRST_REG;
		    	car_array[index]->header.last_written = car_array[index]->header.last_written + 1;
		    	tmp_car++;
               	    }
		    EV_ASSERT2(car_array[index]->header.magic == CAR_MAGIC, "Bad Magic number %d != %d",
			       car_array[index]->header.magic,CAR_MAGIC);
		}
	    }
	}

	UTL_PostMCLExec(0);
	EV_CURTP->ResetChangeFlags(EVG_HARDWARE_CELL_EXEC);
	HStatus -= EV_MclHStatus::IsDirty;
    }
#endif
}


void EV_MultiSSMcl::
#ifdef PHASE_EXEC_LIB
ZapSS(int which)
#else
ZapSS(int)
#endif
{
#ifdef PHASE_EXEC_LIB
    int start = 0;
    int last = SSIds.LargestDefined();
    if (which >= 0) {
		/* We either process a single stored state for all sites or we have a space for each possible
		   loaded site. Remember the sites start at one so we'll be offset by 1 from the site numbers. */
	int num = LStatus.IsStatusSet(EV_MclLStatus::AllSites) ? 1 : EV_CURTP -> GetLoadedSites().GetMaxSite();
	start = which * num;
	last = start + (num - 1);
	if (last > SSIds.LargestDefined())
	    return;
	SSStatus[which] = (SSStatus[which] & (~EV_MclStoredStated));
	ev_HwCellList *rtv = RTVs[which].dref();
	if (rtv != NULL) {
	    delete rtv;
	    RTVs[which].Zap();
	}
        SSValidStoredStateSites[which].Reset();
    }
    else {
	int num = RTVs.LargestDefined() + 1;
	for (int ii = 0; ii < num; ii++) {
	    SSStatus[ii] = (SSStatus[ii] & (~EV_MclStoredStated));
	    ev_HwCellList *rtv = RTVs[ii].dref();
	    if (rtv != NULL) {
		delete rtv;
		RTVs[ii].Zap();
	    }
	}
        num = SSValidStoredStateSites.LargestIndex() + 1;
        for (int ii = 0; ii < num; ii++)
            SSValidStoredStateSites[ii].Reset();
    }
    for (int ii = start; ii <= last; ii++) {
	if (SSIds.Valid(ii)) {
	    SSIds.Delete(ii);
	    SSIds.Zap(ii);
	}
    }
    ExecBeforeSSList.Zap();
#endif
}

boolean EV_MultiSSMcl::
#ifdef PHASE_EXEC_LIB
CreateSS(int which, int (*init)(ev_HwCellList &))
#else
CreateSS(int , int (*)(ev_HwCellList &))
#endif
{
    Region_Timer rt( "EV_MultiSSMcl::CreateSS", __FILE__, __LINE__, 0 );
    boolean rval = ev_True;
#ifdef PHASE_EXEC_LIB
    if (which >= 0) {
	IncGlobalTransCount();
	ev_HwCellList Normal;
	boolean evRunTimeVariant = FALSE;
	HStatus	-= EV_MclHStatus::HaveRunTimeVariant;
	SSStatus[which] = SSStatus[which] & (~EV_MclRunTimeVariants);
	EV_VBlockArray Block (this);
	GetBlocking (Block);
	ev_HwCellList *rtv = RTVs[which].dref();
	if (rtv == NULL) {
	    rtv = new (BASE_SHMINFO)ev_HwCellList();
	    RTVs[which] = *rtv;
	}
	else
	    rtv -> Zap();		/* Need to clear out the contents */
	int num_base_rcells = 0;
	if (init != NULL)
	    num_base_rcells = init(*rtv);

	ExecBeforeSSList.Zap();
	i_ReduceStoredState(Normal, *rtv, ExecBeforeSSList, evRunTimeVariant, Block);

			/* If all that is in the reduced cell list is the initial stuff, clear it out */
	if ((rtv -> NumberOfCells() <= num_base_rcells) && (num_base_rcells > 0))
	    rtv -> Zap();

	if (Normal.NumberOfCells() > 0) {
	    ev_SiteInfo SaveSites = EV_CURTP -> GetActiveSites();
		/* We either process a single stored state for all sites or we have a space for each possible
		   loaded site. Remember the sites start at one so we'll be offset by 1 from the site numbers. */
	    if (LStatus.IsStatusSet(EV_MclLStatus::AllSites)) {
                ev_SiteInfo loadedSites = EV_CURTP -> GetLoadedSites();
		force_active_sites(loadedSites, __FILE__, __LINE__);
                if (ExecBeforeSSList.NumberOfCells() > 0)
                    ExecBeforeSSList.ExecuteUnison();
 		if (SSIds.OpenCreate(which, ev_StoredStateId::Sequential)) {
                    Normal.Execute();           // This Execute also processes the Unison cells
		    SSIds.Close(which);
		}
		else
		    rval = FALSE;
	    }
	    else {
		int num = EV_CURTP -> GetLoadedSites().GetMaxSite();
		int start = which * num;
		int last = start + num - 1;
	    	ev_SiteIterator Iter(EV_CURTP -> GetLoadedSites());
	    	for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		    int slot = start + site - 1;	/* we start at zero, sites start at one */
		    if (SSIds.Valid(slot) == FALSE) {
			TR_DEBUG1(OINT, BIT_2, FALSE,"EV_Mcl::StoredState() Creating stored state for Site %d", site);

			force_active_sites(site, __FILE__, __LINE__);
                        if (ExecBeforeSSList.NumberOfCells() > 0)
                            ExecBeforeSSList.ExecuteUnison();
				// open the stored state
			if (SSIds.OpenCreate(slot, ev_StoredStateId::Sequential)) {
			    Normal.Execute();           // This Execute also processes the Unison cells
			    SSIds.Close(slot);
			}
			else
			    rval = FALSE;
		    }
		}
	    }
	    force_active_sites(SaveSites, __FILE__, __LINE__);
            SSValidStoredStateSites[which] = SaveSites;
	    LStatus -= EV_MclLStatus::EmptyMcl;
	    HStatus -= EV_MclHStatus::IsDirty;
	}
	else
	    LStatus += EV_MclLStatus::EmptyMcl;
	if (rval) {
	    LStatus += EV_MclLStatus::StoredStated;
	    SSStatus[which] = SSStatus[which] | EV_MclStoredStated;
	    SSStatus[which] = SSStatus[which] & (~EV_MclDirty);
	    if (evRunTimeVariant == TRUE) {
		HStatus	+= EV_MclHStatus::HaveRunTimeVariant;
	    	SSStatus[which] = SSStatus[which] | EV_MclRunTimeVariants;
	    }
	}
    }
#endif
    return rval;
}

static void DumpSpecCxt(FILE *fp, int indent, VIntArray &scxt)
{
    int num = scxt.LargestDefined() + 1;
    if ((fp != NULL) && (num > 1)) {
	fprintf(fp, "%s CalID            Spec                  Mask             Category Name       Number\n", BaseSharedObject::Indent(indent));
	fprintf(fp, "%s--------  --------------------  --------------------  --------------------  --------\n", BaseSharedObject::Indent(indent));
	EVs_MaskCatPair MC;
	boolean IsFirst = TRUE;
	for (int ii = 1; ii < num; ii++) {
	    MC.Word = scxt[ii];
	    if (MC.Bits.Valid) {
		const EVO_Spec *spec = EV_CURTP -> GetSpec(ii - 1);
		const EVO_Mask *mask = EV_CURTP -> GetMask(MC.Bits.MaskID);
		if ((spec != NULL) && (mask != NULL)) {
	    	    if (IsFirst) {
			fprintf(fp, "%s %4d     ", BaseSharedObject::Indent(indent), scxt[0]);
			IsFirst = FALSE;
		    }
	    	    else
			fprintf(fp, "%s%10s", BaseSharedObject::Indent(indent), "");
		    fprintf(fp, "%20s  %20s  %20s  %5d\n", EV_NS(spec -> GetName()), EV_NS(mask -> GetName()), EV_NS(spec -> GetCategoryName(MC.Bits.CatNum)), MC.Bits.CatNum);
		}
	    }
	}
    }
}

void EV_MultiSSMcl::
DebugDump(FILE *fp, int indent) const
{
    fprintf(fp, "%sMultiSSMcl: %s\n", EV_NS(Indent(indent)),EV_NS(Id()));
    int num = SSStatus.LargestDefined() + 1;
    for (int ii = 1; ii < num; ii++) {
	fprintf(fp, "%sSpecCxt %2d : SSIDs[", EV_NS(Indent(indent + 1)), ii);
        int num_ss = LStatus.IsStatusSet(EV_MclLStatus::AllSites) ? 1 : EV_CURTP -> GetLoadedSites().GetMaxSite();
        int start = ii * num_ss;
	for (int zz = 0; zz < num_ss; zz++) {
	    if (zz > 0)
		fprintf(fp, ", %d", SSIds.GetId(start + zz));
	    else
		fprintf(fp, "%d", SSIds.GetId(start + zz));
	}
	fprintf(fp, "],   RTV CellList:\n");
	VIntArray scxt;
	if (EV_CURTP -> StuffSpecCxt(ii, scxt))
	    DumpSpecCxt(fp, indent + 2, scxt);
	ev_HwCellList *rtv = RTVs[ii].dref();
	if (rtv != NULL)
	    rtv -> DebugDump(fp, indent + 2);
	fprintf(fp, "\n");
    }
    EV_Mcl::DebugDump(fp, indent);
}
