/*
*  Copyright (C) Trillium A Division of LTX 1994
*                ALL RIGHTS RESERVED
*
*  Author: Fannie Ho
*  Module: Bin.cxx
*  Created: Oct 27, 1994
*  Description: This files contains member functions of class EVO_Bin.
*  History:
*     04-07-97  RST  Added AutoProfiler.
*
*
*  Revision History : (Most Recent First)
*
*
*  02-12-02    son     Alignment project: Modified CadenceExecute__vtl() using stack classes
*/

#include <TestProg.hxx>

#include <Profiler/Region_Timer.hxx>

#include <contextStack.hxx>
#include "EventsAPI.h"

#if PHASE_EXEC_LIB
#include <UTL_LimitTable.h>
#include <iostream>
#endif

namespace {
  // this is to support the tool which shows all bins even if the bin is not defined in the binmap
  void notifyBinMapUipcClients()
  {
    BaseSymbol *objects[256];
    int numBinMaps = EV_GetObjectPtrList(objects, 256, EV_BIN_MAP);

    // notify all binmaps
    for (int idx = 0; idx < numBinMaps; ++idx) {
      BaseSymbol *binmap = objects[idx];
      if (binmap) // Notify UIPC clients of children change
        LTXC::UBI::Events::SendChangedEvent(binmap, LTXC::UBI::Events::ChangeType::Children);
    }
  }
}

inline    
const SharedString *
EVO_Bin::GetSharedString (const char *string)
{
    	return EV_CURTP -> GetSharedStringTable ().Submit (EV_BIN, string);
}

// static member initialization:
boolean EVO_Bin::AdjustBinCounts = TRUE;
const char *EVO_Bin::NullBinName = "NullBin";

EVO_Bin::CountsType::CountsType(EVO_Bin & parent, bool ILQA)
    : Count(parent, parent.GetSharedString (ILQA ? EVb_BIN_TCOUNT_ILQA_EXPR : EVb_BIN_TCOUNT_EXPR))
    , FinalCount(parent, parent.GetSharedString (ILQA ? EVb_BIN_TFCOUNT_ILQA_EXPR : EVb_BIN_TFCOUNT_EXPR))
    , TotalCount(parent, parent.GetSharedString (ILQA ? EVb_BIN_COUNT_ILQA_EXPR : EVb_BIN_COUNT_EXPR))
    , FinalTotalCount(parent, parent.GetSharedString (ILQA ? EVb_BIN_FCOUNT_ILQA_EXPR : EVb_BIN_FCOUNT_EXPR))
    , FinalCountDirty(false) // Everything starts at 0 so its as if its not dirty
{
    Count.JamType (EXPR_INTEGER);
    Count.SetOutputExpr ();
    Count.Change("#");
    Count.Jam (0.0);
    FinalCount.JamType (EXPR_INTEGER);
    FinalCount.SetOutputExpr ();
    FinalCount.Change("#");
    FinalCount.Jam (0.0);
    TotalCount.JamType (EXPR_INTEGER);
    TotalCount.SetOutputExpr ();
    TotalCount.Change("#");
    TotalCount.Jam (0.0);
    FinalTotalCount.JamType (EXPR_INTEGER);
    FinalTotalCount.SetOutputExpr ();
    FinalTotalCount.Change("#");
    FinalTotalCount.Jam (0.0);
}


EVO_Bin::
EVO_Bin (const char *name) :
	BaseSymbol (EV_BIN, name),
	BinType (EVB_FAIL),
	MaxCount (INT_MAX),
    ProductionCounts(*this, false),
    ILQACounts(*this, true),
    CombinedCount(0),
    CombinedCountPerSite(),
	CheckOverFlow (TRUE),
	xColor (),
	XColorIndex (0),
	ExecResultExpr (*this, GetSharedString (EVb_BIN_RESULT_EXPR)),
	SoftBinNumber (-1),
  	HardwareBin (EVB_NullBin),
    Editable(true)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_0, FALSE, "EVO_BIN::EVO_BIN(name = %s): this = %s", name, Id ());

    ExecResultExpr.JamType (EXPR_INTEGER);
    ExecResultExpr.SetOutputExpr ();
    ExecResultExpr.Jam (0.0);
    ExecResultExpr.Change ("#");
    memset (LastSerialCount, char (0), sizeof (LastSerialCount));
    memset (LastSerialNum, char (-1), sizeof (LastSerialNum));

    CombinedCountPerSite.JamType (EXPR_INTEGER);
    CombinedCountPerSite.SetOutputExpr ();
    CombinedCountPerSite.Change("#");
    CombinedCountPerSite.Jam (0.0);

    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();

    notifyBinMapUipcClients();
}

EVO_Bin::
EVO_Bin (const EVO_Bin & bin) :
	BaseSymbol (bin),
	BinType (bin.BinType),
	MaxCount (bin.MaxCount),
    ProductionCounts(*this, false),
    ILQACounts(*this, true),
	CheckOverFlow (bin.CheckOverFlow),
	xColor (bin.xColor, BASE_SYMBOL_SHMINFO),
	XColorIndex (bin.XColorIndex),
	ExecResultExpr (bin.ExecResultExpr, *this, GetSharedString (EVb_BIN_RESULT_EXPR)),
	SoftBinNumber (bin.SoftBinNumber),
  	HardwareBin (EVB_NullBin),
	Editable (bin.Editable)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    memset (LastSerialCount, char (0), sizeof (LastSerialCount));
    memset (LastSerialNum, char (-1), sizeof (LastSerialNum));
    TR_DEBUG2 (BIN, BIT_0, FALSE, "EVO_BIN::EVO_BIN(bin = %s): this = %s", bin.Id (), Id ());

    notifyBinMapUipcClients();
}

EVO_Bin::
~EVO_Bin ()
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    TR_DEBUG1 (BIN, BIT_0, FALSE, "ENTER EV0_Bin::~EVO_Bin(): this = %s", Id ());

    if (!xColor.IsNull())
	xColor.free ();

    notifyBinMapUipcClients();

    TR_DEBUG0 (BIN, BIT_0, FALSE, "EXIT EV0_Bin::~EVO_Bin()");
}


void EVO_Bin::
PutHWBinAll (int number)
{
    tr_check_shm_sem_c CheckSem( __FILE__, __LINE__ );

    TR_DEBUG2( BIN, BIT_16, FALSE,
               "ENTER EVO_Bin::PutHWBinAll(number = %d), this = %s", number,
               Id() );  

    // set the active binmap first
    EVO_BinMap* active_binmap = (EVO_BinMap*)EV_CURTP->GetActiveBinMap();
    if( active_binmap != NULL )
       active_binmap->AddHWBin( *this, number );

    const int MAX_BINMAP_OBJECTS = 100;
    BaseSymbol* obj_list[MAX_BINMAP_OBJECTS];
    for( int ii = 0; ii < MAX_BINMAP_OBJECTS; ++ii )
       obj_list[ii] = NULL;
    int num = EV_GetObjectPtrList( obj_list, MAX_BINMAP_OBJECTS,
                                   EV_BIN_MAP, NULL, (boolean)TRUE );
    for( int ii = 0; ii < num; ++ii )
    {
       EVO_BinMap* bm = (EVO_BinMap*)obj_list[ii];
       if( bm != active_binmap )
          bm->AddHWBinOnlyWhenNull( *this, number );
    }

    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT  EVO_Bin::PutHWBin()");
}

void EVO_Bin::
PutHWBin (int number)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);

    TR_DEBUG2 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::PutHWBin(number = %d), this = %s", number, Id ());

    EVO_BinMap *BinMap = (EVO_BinMap *) EV_CURTP -> GetActiveBinMap ();
    if (BinMap != NULL)
	BinMap -> AddHWBin (*this, number);

    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT  EVO_Bin::PutHWBin()");
}

int EVO_Bin::
GetHWBin () const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    return HardwareBin;
}

void EVO_Bin::
SetBinType (evb_bin_type type)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_17, FALSE, "EVO_Bin::SetBinType(type = %d): this = %s", type, Id ());
    EV_ASSERT1 ((type == EVB_FAIL) || (type == EVB_PASS),
		"EVO_Bin::SetBinType: Illegal type %d", type);

    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    BinType = type;
}

evb_bin_type EVO_Bin::
GetBinType () const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_17, FALSE, "EVO_Bin::GetBinType(): returning %d, this = %s", BinType, Id ());

    return BinType;
}

void EVO_Bin::
PutMaxCount (int max)
{
    tr_check_shm_sem_c CheckSem (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::PutMaxCount(max = %d), this = %s", max, Id ());

    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    MaxCount = max;

    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT  EVO_Bin::PutMaxCount()");
}

int EVO_Bin::
GetMaxCount () const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "EVO_Bin::GetMaxCount(): returning %d, this = %s", MaxCount, Id ());

    return MaxCount;
}

void EVO_Bin::
SetCount (int value)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::SetCount(value = %d), this = %s", value, Id ());
    CountsType & counts = Counts();
    counts.TotalCount.Jam ((double) value);
    counts.FinalCountDirty = true;
}

int EVO_Bin::
GetCount () const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::GetCount(), this = %x,%s", Counts().Count.GetIntValue(), Id ());
    return Counts().TotalCount.GetIntValue ();
}

void EVO_Bin::
ResetCounts ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG1 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::ResetCounts (), %s", Id ());

    CountsType & counts = Counts();
    counts.TotalCount.Jam (0.0);
    counts.Count.Jam (0.0);
    CombinedCount = 0;
    CombinedCountPerSite.Jam(0.0);


    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT  EVO_Bin::ResetCounts()");
}

void EVO_Bin::
ResetFinalCounts ()
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG1 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::ResetFinalCounts (), %s", Id ());

    CountsType & counts = Counts();
    counts.FinalTotalCount.Jam (0.0);
    counts.FinalCount.Jam (0.0);

    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT  EVO_Bin::ResetFinalCounts()");
}

int EVO_Bin::
GetFinalCount (boolean Update, ev_SiteNumber site) const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    const CountsType & counts = Counts();
    TR_DEBUG2 (BIN, BIT_16, FALSE, "EVO_Bin::GetFinalCount(): returning %d, this = %s", counts.FinalCount.GetIntValue (), Id ());

    if (counts.FinalCountDirty && Update) {
        double newCount = counts.TotalCount.GetIntValue ();
        if (newCount != 0) // Don't jam if we don't need to
        {
            newCount += counts.FinalTotalCount.GetIntValue();
            counts.FinalTotalCount.Jam(newCount);
        }
        ev_SiteIterator Iter (&EV_CURTP -> GetSelectedSites ());
        for (ev_SiteNumber site_num = Iter.Start (); !Iter.Done (); site_num = Iter.Next ())
        {
            double newSiteCount = counts.Count.GetIntValue (site_num);
            if (newSiteCount == 0) // Don't jam if we don't need to
                continue;
            newSiteCount += counts.FinalCount.GetIntValue (site_num);
            counts.FinalCount.Jam (newSiteCount, site_num);
        }
        counts.FinalCountDirty = false;
    }
    if (ValidSite (site))
        return counts.FinalCount.GetIntValue (site);
    return counts.FinalTotalCount.GetIntValue ();
}

void EVO_Bin::
IncPerSiteCount (ev_SiteNumber site)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    CountsType & counts = Counts();
    EV_ASSERT1 (ValidSite (site), "EVO_Bin::IncPerSiteCount: Invaild site %d", site);
    EV_RUNMODE run_mode = EV_CURTP -> GetRunMode ();
    TR_DEBUG4 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::IncPerSiteCount(site = %d): %s - %s; EV_CURTP->GetRunMode(): %d",
        site, counts.Count.Id (), Id (), run_mode);
    if (AdjustBinCounts
        && ((run_mode == EV_TP_TEST) || (run_mode == EV_TP_RETEST)))
    {
        counts.Count.Jam ((double) (counts.Count.GetIntValue (site) + 1), site);
        counts.TotalCount.Jam ((double) (counts.TotalCount.GetIntValue (site) + 1));
        counts.FinalCountDirty = true;
        int SN = EV_CURTP -> GetCurSerial (site);
        if (LastSerialNum[site] == SN)
            LastSerialCount[site]++;
        else
        {
            LastSerialCount[site] = 1;
            LastSerialNum[site] = SN;
        }
    }
    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT  EVO_Bin::IncPerSiteCount()");
}

int EVO_Bin::
GetPerSiteCount (ev_SiteNumber site) const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    TR_DEBUG3 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::GetPerSiteCount(site = %d): %s - %s", site, Counts().Count.Id (), Id ());
    if (ValidSite (site))
        return Counts().Count.GetIntValue (site);
    return 0;
}

void EVO_Bin::
DecPerSiteCount (ev_SiteNumber site)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    EV_RUNMODE run_mode = EV_CURTP -> GetRunMode ();
    if (AdjustBinCounts
        && ((run_mode == EV_TP_TEST) || (run_mode == EV_TP_RETEST)))
    {
        CountsType & counts = Counts();
        if (ValidSite (site))
        {
            counts.Count.Jam ((double) (counts.Count.GetIntValue (site) - 1), site);
            counts.TotalCount.Jam ((double) (counts.TotalCount.GetIntValue (site) - 1));
            counts.FinalCountDirty = true;
        }
        else {
            ev_SiteIterator Iter (&EV_CURTP -> GetSelectedSites ());
            for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
            {
                int SN = EV_CURTP -> GetCurSerial (site);
                if ((LastSerialNum[site] == SN) && (LastSerialCount[site] > 0))
                {
                    counts.Count.Jam ((double) (counts.Count.GetIntValue (site) - LastSerialCount[site]), site);
                    counts.TotalCount.Jam ((double) (counts.TotalCount.GetIntValue (site) - LastSerialCount[site]));
                    counts.FinalCountDirty = true;
                    LastSerialCount[site] = 0;
                }
            }
        }
    }
}

void EVO_Bin::
ResetLastSerialCount ()
{
    ev_SiteIterator Iter (&EV_CURTP -> GetSelectedSites ());
    for (ev_SiteNumber site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
        LastSerialNum[site] = -1;
        LastSerialCount[site] = 0;
    }
}

void EVO_Bin::
SetOverFlow (boolean overflow)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::SetOverFlow(overflow = %d), this = %s", overflow, Id ());

    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    CheckOverFlow = overflow;

    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT EVO_Bin::SetOverFlow()");
}

boolean EVO_Bin::
GetOverFlow () const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "EVO_Bin::GetOverFlow(): returning %d, this = %s", CheckOverFlow, Id ());

    return CheckOverFlow;
}

void EVO_Bin::
PutXColor( const char* color )
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::PutColor(color = %s), this = %s", color, Id ());

    xColor.strcpy (color, BASE_SYMBOL_SHMINFO);

    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT EVO_Bin::PutColor()");
}

const char *EVO_Bin::
GetXColor () const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "EVO_Bin::GetXColor(): returning %s, this = %s", xColor.GetStringSafe(), Id ());

    return xColor.GetString();
}

void EVO_Bin::
PutXColorMapIndex (int index)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "ENTER EVO_Bin::PutXColorMapIndex(index = %d), this = %s", index, Id ());

    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);

    XColorIndex = index;

    TR_DEBUG0 (BIN, BIT_16, FALSE, "EXIT EVO_Bin::PutXColorMapIndex()");
}

int EVO_Bin::
GetXColorMapIndex () const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    TR_DEBUG2 (BIN, BIT_16, FALSE, "EVO_Bin::GetXColorMapIndex(): returning %d, this = %s", XColorIndex, Id ());

    return XColorIndex;
}

void EVO_Bin::
PutSoftBinNumber (int bin_num)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);

    // Notify UIPC clients of children change
    LTXC::UBI::Events::SendChangedEvent(this, LTXC::UBI::Events::ChangeType::Children);
    notifyBinMapUipcClients();

    SoftBinNumber = bin_num;
}

int EVO_Bin::
GetSoftBinNumber () const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    return SoftBinNumber;
}

void EVO_Bin::
SetEditable(bool editable)
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    Editable = editable;
}

bool EVO_Bin::
GetEditable() const
{
    tr_check_shm_sem_c CheckShm (__FILE__, __LINE__);
    return Editable;
}

void EVO_Bin::
UpdateBin(EVO_Flow *flow, EVO_Bin *prevBin, EVO_Bin *prevNullHWBin, ev_SiteNumber site)
{
#if PHASE_EXEC_LIB
   // If there was a previous bin, decrease its count

    if (!Editable) return; // don't execute if NullBin
    if (flow == NULL) return;

    if (prevBin)
	prevBin->DecPerSiteCount(site);
    if (prevNullHWBin)
	prevNullHWBin->DecPerSiteCount(site);

    IncPerSiteCount (site);

    if (HardwareBin >= 0)
    {
	flow->PutBin(this,site);
	flow->PutBinWithNullHardware(NULL, site);
    }
    else
    {
	flow->PutBin(NULL,site);
	flow->PutBinWithNullHardware(this, site);
    }
#endif
}


boolean EVO_Bin::
Execute__vtl ()
{
    return ExecuteSites(EV_CURTP->GetEnabledSites());
}


boolean EVO_Bin::
ExecuteSites (const ev_SiteInfo & sites)
{
#if PHASE_EXEC_LIB
    StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    Region_Timer rt( "EVO_Bin::Execute__vtl", __FILE__, __LINE__, this );

    if (EV_CURTP->TestStatusFlag(EVG_StatusFlags::EVG_ErrorOnProgramLoad))
    {
        EVO_Bin * resetBin = static_cast<EVO_Bin *>(TR_FindSymbol("evResetBin", EV_BIN));
        if (resetBin && this != resetBin)
            return resetBin->ExecuteSites(sites);
    }

    if (!Editable) // don't execute if NullBin
        return TRUE;

    EVO_Flow *flow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
    if (flow != NULL) {
        UTL_LimitTable *limitTable = (UTL_LimitTable *) EV_CURTP -> GetActiveLimitTable ();
        bool binPriority = (limitTable == NULL) || limitTable->IsBinPrioritySoftBin();

        // SPR126689 - old behavior does not decrease previous bin counts
        // New behavior correctly rolls back previous pass counts and keeps only
        // one bin assigned per site instead of the possibility of one normal bin
        // and one null hardware bin.
        ev_SiteIterator Iter (sites);
        for (ev_SiteNumber site = Iter.Start ();
                  Iter.Done () == FALSE;
                  site = Iter.Next ())
        {
            const EVO_Bin* bin = flow->GetBin(site);
            const EVO_Bin* nhw_bin = flow->GetBinWithNullHardware( site );
	    bool update_bin = true;
	    if (binPriority == true) {
		// If BinPriority is true then we want to change the bin 
		// if the current softbin number is greater than the previous 
		// softbin number AND the previous bin is a pass.
		// We keep the first fail bin.
		if ( ((bin == NULL) || (bin->GetBinType() == EVB_PASS)) &&
		     (( nhw_bin == NULL ) || ( nhw_bin->GetBinType() == EVB_PASS )) ) {
		    // if current bin is a FAIL then update the bin since we went from PASS to FAIL.
		    if ((bin != NULL) && (GetBinType() == EVB_PASS)) {
			update_bin = false;
			int prevSoftBin = bin->GetSoftBinNumber();
			int curSoftBin = this->GetSoftBinNumber();
			if ((curSoftBin > prevSoftBin) && (bin->GetBinType() == EVB_PASS)) {
			    update_bin = true;
			}
		    }
		}
		else {
		    update_bin = false;
		}
	    }
	    else {
		// keep the old behavior the way it was.
		if ( ((bin == NULL)
		     || (bin->GetBinType() == EVB_PASS)) &&
		    (( nhw_bin == NULL ) ||
		     ( nhw_bin->GetBinType() == EVB_PASS ))
		     ) {
		    update_bin = true;
		}
		else {
		    update_bin = false;
		}

	    }
	    if (update_bin == true )
            {
		// Explicitly cast away the const-ness to change the counts
		UpdateBin(flow, const_cast<EVO_Bin*>(bin), const_cast<EVO_Bin*>(nhw_bin), site);
            }	    
        }
	return TRUE;
    }
    else
#endif
	return FALSE;
}


void EVO_Bin::
DebugDump__vtl (FILE * file, unsigned int indent, const char *) const
{
	BaseSymbol::DebugDump__vtl (file, indent);
	fprintf (file, "%sEVO_Bin DebugDump: %s at %s\n", EV_NS(Indent (indent)), EV_NS(GetFullName ()), EV_NS(Id ()));
	fprintf (file, "%sHardBinNumber = %d", EV_NS(Indent (indent + 1)), GetHWBin ());
	fprintf (file, "%sBinType = %d", EV_NS(Indent (indent + 1)), BinType);
    fprintf (file, "%sMaxCount = %d, TotalCount = %s, FinalTotalCount = %s\n", EV_NS(Indent (indent + 1)), MaxCount,
                EV_NS(ProductionCounts.TotalCount.GetValue (NATURAL_FORMAT)), EV_NS(ProductionCounts.FinalTotalCount.GetValue (NATURAL_FORMAT)));
    fprintf (file, "%sILQATotalCount = %s, ILQAFinalTotalCount = %s\n", EV_NS(Indent (indent + 1)),
                EV_NS(ILQACounts.TotalCount.GetValue (NATURAL_FORMAT)), EV_NS(ILQACounts.FinalTotalCount.GetValue (NATURAL_FORMAT)));
    fprintf (file, "%sCounts = %s\n", EV_NS(Indent (indent + 1)), EV_NS(ProductionCounts.Count.Id ()));
    fprintf (file, "%sFinalCounts = %s\n", EV_NS(Indent (indent + 1)), EV_NS(ProductionCounts.FinalCount.Id ()));
    fprintf (file, "%sILQACounts = %s\n", EV_NS(Indent (indent + 1)), EV_NS(ILQACounts.Count.Id ()));
    fprintf (file, "%sILQAFinalCounts = %s\n", EV_NS(Indent (indent + 1)), EV_NS(ILQACounts.FinalCount.Id ()));
	fprintf (file, "%sCheckOverFlow = %d\n", EV_NS(Indent (indent + 1)), CheckOverFlow);
	fprintf (file, "%sxColor = \"%s\", XColorIndex = %d\n", EV_NS(Indent (indent + 1)), xColor.GetStringSafe(), XColorIndex);
	fprintf (file, "%sExecResultExpr = %s\n", EV_NS(Indent (indent + 1)), EV_NS(ExecResultExpr.Id ()));
	fprintf (file, "%sEditable = %s\n", EV_NS(Indent (indent + 1)), Editable ? "true" : "false");
	fprintf (file, "%sEnd of EVO_BIn %s DebugDump\n", EV_NS(Indent (indent)), EV_NS(GetFullName ()));
}

/* ***************************************************************************** */

void EVO_Bin::
InstallHWBin (int BinNum)
{
	HardwareBin = BinNum;
}

/* ***************************************************************************** */

void EVO_Bin::
ClearLinkToHWBins ()
{
    BaseSymbol *ObjList[4096];
    int NumBins =  EV_GetObjectPtrList (ObjList, 4096, EV_BIN);
    tr_assert (NumBins < 4096);

    for (int ii = 0; ii < NumBins; ii++) {
	EVO_Bin *Bin = (EVO_Bin *)ObjList[ii];
	if (Bin != NULL)
	    Bin -> HardwareBin = EVB_NullBin;
    }
}


boolean EVO_Bin::
GetAdjustBinCounts()
{
    return AdjustBinCounts;
}


void EVO_Bin::
SetAdjustBinCounts(boolean flag)
{
    AdjustBinCounts = flag;
}

void EVO_Bin::DestroyBin()
{
    // find all flow node parents
    int numAncestors = NumAncestors();
    int numNodes     = 0;
    BaseStatusObj *flownodes[numAncestors];
    for (int idx = 0; idx < numAncestors; ++idx) {
        BaseStatusObj *obj = GetAncestor(idx);
        if (obj && obj->GetType() == EV_SHARED_FLOWNODE)
            flownodes[numNodes++] = obj;
    }

    // destruct flow node parents
    for (int idx = 0; idx < numNodes; ++idx)
        flownodes[idx]->Destruct();

    // destruct myself
    Destruct();
}
