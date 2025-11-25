//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Plot.cxx
// Created: May 03, 1995
// Description:
//

#include <Plot.hxx>
#include <X11/Xlib.h>
#include <contextStack.hxx>

extern Window WindowID;

const char *EVP_PlotStatus::
Print() const
{
    char buf[1000];
    sprintf(buf,"%08x [",StatusBits);
    if (IsBitSet(RestoreAxes))
	strcat(buf," RestoreAxes");
    if (IsBitSet(Readable))
	strcat(buf," Readable");
    if (IsBitSet(Halt))
	strcat(buf," Halt");
    if (IsBitSet(SinglePointExec))
	strcat(buf," SinglePointExec");
    if (IsBitSet(IncrementalExec))
	strcat(buf," IncrementalExec");
    if (IsBitSet(ChangedNumAxes))
	strcat(buf," ChangedNumAxes");
    if (IsBitSet(AxisResized))
	strcat(buf," AxisResized");
    if (IsBitSet(PreCondition))
	strcat(buf," PreCondition");
    if (IsBitSet(TestMethodExec))
	strcat(buf," TestMethodExec");
    strcat(buf," ]");

    return EV_Buffer::Submit(buf);
}

EVO_Plot::
EVO_Plot(const char *name)
  : BaseSymbol(name,EV_PLOT),
    Title(),
    PlotMode(EVO_Plot::LINEAR_PLOT),
    PlotStatus(),
    MaxPoint(),
    SinglePoint(),
    Axis(BASE_SYMBOL_SHMINFO),
    NumAxes(0),
    TestSpace(BASE_SYMBOL_SHMINFO),
    AxisPostFlags (0),
    NumTestSpaces(0)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    (void)GetTestSpace(0);
    
    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();

    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::EVO_Plot(name=%s),this=%s",
	      name, Id());
}

EVO_Plot::
EVO_Plot()
  : BaseSymbol(EV_PLOT),
    Title(),
    PlotMode(EVO_Plot::LINEAR_PLOT),
    PlotStatus(),
    MaxPoint(),
    SinglePoint(),
    Axis(BASE_SYMBOL_SHMINFO),
    NumAxes(0),
    AxisPostFlags (0),
    TestSpace(BASE_SYMBOL_SHMINFO),
    NumTestSpaces(0)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    (void)GetTestSpace(0);
    TR_DEBUG1(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::EVO_Plot(),this=%s",
	      Id());
}

EVO_Plot::
EVO_Plot(const EVO_Plot &plot)
  : BaseSymbol(plot),
    Title(plot.Title, BASE_SYMBOL_SHMINFO),
    PlotMode(plot.PlotMode),
    PlotStatus(plot.PlotStatus),
    MaxPoint(plot.MaxPoint),
    SinglePoint(plot.SinglePoint),
    Axis(BASE_SYMBOL_SHMINFO), // HELP! need to copy the axis references
    NumAxes(plot.NumAxes),
    AxisPostFlags (0),
    TestSpace(plot.TestSpace,this,BASE_SYMBOL_SHMINFO),
    NumTestSpaces(plot.NumTestSpaces)
{
    for (int ii = NumAxes-1; ii >= 0; ii--)
    {
        if (!(plot.Axis[ii]).IsNull())
        {
           EVO_Axis* axis = plot.Axis[ii].dref();
           if (axis->GetName() == NULL)
              Axis[ii] = *new(BASE_SYMBOL_SHMINFO) EVO_Axis(*axis);
           else
              Axis[ii] = plot.Axis[ii]; 
           Axis[ii]->AddAncestor(this);
        }
    }
    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::EVO_Plot(plot=%s),this=%s",
	      plot.Id(),Id());
}

EVO_Plot::
~EVO_Plot()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::~EVO_Plot(),this = %08x,%s",
	      this,Id());

    int ii = 0;
    for (ii = 0; ii < NumAxes; ii++)
    {
        Axis[ii]->DelAncestor(this);
	Axis[ii].SetNull(); 
    }
    for (ii = 0; ii < NumTestSpaces; ii++)
    {
	delete TestSpace[ii].dref();
	TestSpace[ii].SetNull(); 
    }

    if ( Title.dref() != NULL)
	Title.free();

    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::~EVO_Plot(),this=%08x,%s",
	      this,Id());
}

void EVO_Plot::
SetNumAxes()
{
    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::SetNumAxes(),this = %08x,%s",
	      this,Id());

    Axis.Compress();
    int num_axes = Axis.LargestDefined() + 1;
    if (num_axes != NumAxes)
	PlotStatus.SetBit(EVP_PlotStatus::ChangedNumAxes);

    NumAxes = num_axes;
    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::SetNumAxes(),this=%08x,%s",
	      this,Id());
}

EVO_Axis *EVO_Plot::
GetAxis(int which)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG3(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::GetAxis(which = %d),this = %08x,%s",
	      which,this,Id());

    EVO_Axis* rval = NULL;
    if ((which >= 0)
        && (which < EVO_Coord::MaxDimension))
    {
        rval = Axis[which].dref();
    }
    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::GetAxis(),this=%08x,%s",
	      this,Id());
    return rval;
}

void EVO_Plot::
SetNumTestSpaces()
{
    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::SetNumTestSpaces(), this = %x,%s",
	      this,Id());
    TestSpace.Compress();
    NumTestSpaces = TestSpace.LargestDefined() + 1;
    TR_DEBUG1(PLOT, BIT_1, FALSE,
	      "\tNumTestSpaces = %d",
	      NumTestSpaces);
    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::SetNumTestSpaces(), this = %x,%s",
	      this,Id());
}

EVO_TestSpace& EVO_Plot::
GetTestSpace(int which)
{
    TR_DEBUG3(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::GetTestSpacePtr(which = %d), this = %x,%s",
	      which,this,Id());

    tr_assert(which >= 0);

    EVO_TestSpace *rval	= TestSpace[which].dref();
    if (rval == NULL)
    {
	TR_DEBUG0(PLOT, BIT_1, FALSE,
		  "\tMaking new one:");
	rval = new(BASE_SYMBOL_SHMINFO) EVO_TestSpace(this);
	tr_assert(rval != NULL);

	TestSpace[which] = *rval;
	SetNumTestSpaces();
    }
    tr_assert(rval != NULL);

    TR_DEBUG3(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::GetTestSpacePtr(), this = %x,%s: returning %d",
	      this,Id(),rval);
    return *rval;
}

void EVO_Plot::
SetValue(double value,
         const EVO_Coord &coord,
         int test_space,
         int data_space)
{
    GetDataSpace(test_space, data_space).SetValue(value, coord);
}

double EVO_Plot::
GetValue(const EVO_Coord &coord,
         int test_space,
         int data_space)
{
    return GetDataSpace(test_space, data_space).GetValue(coord);
}


boolean EVO_Plot::
SetupDataSpaces()
{
    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::SetupDataSpaces(), this = %x,%s",
	      this,Id());

    TR_DEBUG0(PLOT, BIT_1, FALSE,
	      "\tEVO_Plot::SetupDataSpaces()Figuring out axis dimensions");

    SetupMaxPoint();
    boolean rval = TRUE; 
    if (MaxPoint.GetIntVolume() > 0)
    {
	TR_DEBUG1(PLOT, BIT_1, FALSE,
		  "\tEVO_Plot::SetupDataSpaces() Dimensions = %s",
		  MaxPoint.Print());
	TR_DEBUG0(PLOT, BIT_1, FALSE,
		  "\tEVO_Plot::SetupDataSpaces() Change DataTypes DataSpaces:");
	for (int ii = 0; rval && (ii < NumTestSpaces); ii++)
	    rval = TestSpace[ii]->SetupDataHolder(MaxPoint);

    }
    else
	rval = FALSE;

    TR_DEBUG3(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::SetupDataSpaces()=%d, this = %x,%s",
	      rval,this,Id());
    return rval;
}

void EVO_Plot::
SetupMaxPoint()
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    MaxPoint = EVO_Coord::Origin; 
    for (int axis = 0; axis < NumAxes; axis++)
    {
        int max_point = (!Axis[axis].IsNull()
                         ? Axis[axis]->GetNumberOfSteps()
                         : 0);
	MaxPoint.SetCoord(axis, max_point);
    }
}

void EVO_Plot::
SetAxis(int axis, EVO_Axis *axis_ptr)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG4(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::SetAxis(axis-%d,axis_ptr=%08x),this = %08x,%s",
	      axis,axis_ptr,this,Id());

    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::SetAxis(),this=%08x,%s",
	      this,Id());
    EVO_Axis* old_axis = Axis[axis].dref();
    if (old_axis != NULL)
    {
        old_axis->DelAncestor(this);
    }
    Axis[axis].SetNull(); 
    if (axis_ptr != NULL)
    {
       Axis[axis] = *axis_ptr; 
       axis_ptr->AddAncestor(this);
    }
    SetNumAxes();
}

void EVO_Plot::
SetTestGroup(const BaseSymbol *testgrp, int test_space)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG4(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::SetTestGroup(testgrp=%08x,test_space=%d),this = %08x,%s",
	      testgrp,test_space,this,Id());

    GetTestSpace(test_space).SetTestGroup(testgrp);
    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::SetTestGroup(),this=%08x,%s",
	      this,Id());
}

EVO_FlowNode *EVO_Plot::
GetTestGroup(int test_space)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG3(PLOT, BIT_0, FALSE,
	      "ENTER EVO_Plot::GetTestGroup(test_space=%d),this = %08x,%s",
	      test_space,this,Id());

    TR_DEBUG2(PLOT, BIT_0, FALSE,
	      "EXIT  EVO_Plot::GetTestGroup(),this=%08x,%s",
	      this,Id());
    return GetTestSpace(test_space).GetTestGroup();
}

void EVO_Plot::
SetAncChange__vtl(BaseStatusObj*    the_obj,
		  const EVO_Status& status,
		  EVO_StatusData*   the_data)
{
   if(( status.IsChangeBitSet( EVO_Status::DeletedSubObj )) ||
      ( status.IsChangeBitSet( EVO_Status::ChangedSubObj )))

   {
      // When doing a destruct (not overlay), the_obj is the
      // object being deleted.  However, for overlay, the_obj
      // is a_NullSymbol replacing old object.
      const BaseSymbol* oldobj = ( const BaseSymbol* )the_obj;
      const BaseSymbol* newobj = NULL;
      if( the_data && ( the_data->GetType() == EVO_StatusData::SubObjChange ))
      {
         EVO_SubObjChangeData* data = ( EVO_SubObjChangeData* )the_data;
         oldobj = data->GetOldSymbol();
         newobj = data->GetNewSymbol();
      }

      boolean found = FALSE;
      ev_type atype = ( oldobj ? oldobj->GetType() : EV_NOTHING );
      if( atype == EV_NULL_SYMBOL )
         atype = (( EVO_NullSymbol* )oldobj )->GetOldType();

      if( !found && ( atype == EV_AXIS ) && (newobj != NULL) )
         for( int ii = NumAxes - 1; ii >= 0; ii-- ) // may have a dupl object
            if( Axis[ii].dref() == oldobj )
            {
               found = TRUE;
               SetAxis( ii,( EVO_Axis* )newobj );
            }

      if( !found && (atype == EV_FLOWNODE) && (newobj != NULL) )
         for( int ii = 0; ii < NumTestSpaces; ii++ )
	    if( GetTestSpace( ii ).GetTestGroup() == oldobj )
            {
               found = TRUE;
               SetTestGroup(newobj, ii);
            }
   }
}

void EVO_Plot::
DebugDump__vtl(FILE *file,
               unsigned int indent,
               const char* section) const
{
    if ((section == NULL) || (strcmp(section, "all") == 0))
    {
        fprintf(file,"%sTitle=\"%s\"\n",EV_NS(Indent(indent)),Title.GetStringSafe());
        fprintf(file,"%sStatus : %s\n",EV_NS(Indent(indent)),EV_NS(PlotStatus.Print()));
        fprintf(file,"%sMaxPoint = %s\n",EV_NS(Indent(indent)),EV_NS(MaxPoint.Print()));

	int ii = 0;
        for (ii = 0; ii < NumAxes; ii++)
        {
            fprintf(file,"%s\tAxes[%d]:\n",EV_NS(Indent(indent)),ii);
            Axis[ii]->DebugDump(file,indent+2,NULL);
        }

        for (ii = 0; ii < NumTestSpaces; ii++)
        {
            fprintf(file,"%s\tTestSpace[%d]:\n",EV_NS(Indent(indent)),ii);
            TestSpace[ii]->DebugDump(file,indent+2);
        }
    }
    if ((section != NULL) && (strcmp(section, "data") == 0))
    {
        for (int ii = 0; ii < NumTestSpaces; ii++)
        {
            TestSpace[ii]->GetDataHolder().DebugDump(file,indent);
        }
    }
}

#ifdef PHASE_EXEC_LIB
boolean EVO_Plot::
ExecAxes(const EVO_Coord &coord)
{
    boolean rval = TRUE;
    for (int axis = 0; rval && (axis < NumAxes); axis++)
    {
	TR_DEBUG2(PLOT,BIT_2,FALSE,
		  "\t\tEVO_Plot::ExecAxes() Going to execute Axis %d,%s",
		  axis,Axis[axis]->Id());
        if (!Axis[axis].IsNull()) {
            rval = Axis[axis]->Execute(coord.GetCoord(axis));
        }
    }
    return rval;
}

void EVO_Plot::
ExecutePostProcess()
{
    if ((AxisPostFlags != 0) && (PlotStatus.IsBitSet(EVP_PlotStatus::SinglePointExec) == FALSE)) {
	for (int axis = 0; axis < NumAxes; axis++) {
	    if (AxisPostFlags & (1 << axis))
		Axis[axis]->EvaluatePostProcessExpr ();
	}
    }
}

void EVO_Plot::
GetLastValuesForAxes()
{
    for (int axis = 0; axis < NumAxes; axis++)
    {
        if (!Axis[axis].IsNull())
            Axis[axis]->SaveState();
    }
}

void EVO_Plot::
RestoreAxes()
{
    for (int axis = 0; axis < NumAxes; axis++)
    {
        if (!Axis[axis].IsNull())
            Axis[axis]->RestoreState();
    }
    
    for (int test_space = 0; test_space < NumTestSpaces; test_space++)
    {
	EVO_TestSpace& ts = GetTestSpace(test_space);
	ts.GetEntryMcl().Execute ();
	ts.GetExitMcl().Execute ();
    }
}


boolean EVO_Plot::
ExecPrep__vtl()
// walk the TestSpaces reducing their EntryMcl and ExitMcl to only cells that
// are marked with REDUCE_MARK. HELP: This needs to be expanded such that the
// output arguments and result expressions of previous tests are marked as well
// so that their effect on future tests wont be ignored by the reduction!!!
{
StackContext stkCtx(this);                          // Push BaseSymbol ptr onto stack

    boolean rval = SetupDataSpaces();
    AxisPostFlags = 0;

    TR_DEBUG1(PLOT,BIT_0,FALSE,
	      "ENTER EVO_Plot::ExecPrep(), SetupDataSpaces = %d",
              rval);

    if (rval)
    {
        GetLastValuesForAxes();
        for (int axis = 0; axis < NumAxes; axis++)
        {
            if (!Axis[axis].IsNull()) {
		EVO_Axis *AxisObj = Axis[axis].dref ();
		tr_assert (AxisObj != NULL);
                AxisObj->Setup();
		if (AxisObj->PostProcessExprIsValid())
		    AxisPostFlags |= (1 << axis);
	    }
        }
        
	for (int test_space = 0; test_space < NumTestSpaces; test_space++)
	{
	    EVO_TestSpace& ts = GetTestSpace(test_space);
			
	    if (rval = ts.ExecPrep())
	    {
		EV_Mcl &entry = ts.GetEntryMcl();
		EV_Mcl &exit  = ts.GetExitMcl();

		if (entry.NeedsReduce())
		{
		    entry.ReadyForReduce();
		    for (int axis_inner = 0; axis_inner < NumAxes; axis_inner++)
                    {
                        if (!Axis[axis_inner].IsNull())
                            Axis[axis_inner]->Reduce(entry);
                    }
		    entry.RemoveRPinFilter();
		    entry.CloseReduce();
		}

		if (exit.NeedsReduce())
		{
		    exit.ReadyForReduce();
		    for (int axis_inner = 0; axis_inner < NumAxes; axis_inner++)
                    {
                        if (!Axis[axis_inner].IsNull())
                            Axis[axis_inner]->Reduce(exit);
                    }
                    
		    exit.RemoveRPinFilter();
		    exit.CloseReduce();
		}
	    }
	    else
		break;
	}
    }
    return rval;
}

void EVO_Plot::
ExecCleanUp()
{
    for (int test_space = 0; test_space < NumTestSpaces; test_space++)
	GetTestSpace(test_space).ExecCleanUp();

    for (int axis = 0; axis < NumAxes; axis++)
    {
        if (!Axis[axis].IsNull())
        {
            Axis[axis]->Cleanup();
            Axis[axis]->RestoreState();
        }
    }
}

void EVO_Plot::
ExecutePoint(const EVO_Coord& coord)
{
    PlotStatus.SetState(EVP_PlotStatus::Readable,
			ExecAxes(coord));
    for (int test_space = 0; test_space < NumTestSpaces; test_space++)
    {
	if (!PlotStatus.IsBitSet(EVP_PlotStatus::Readable))
	    break;
	if (PlotStatus.IsBitSet(EVP_PlotStatus::Halt))
	    break;
	TR_DEBUG1(PLOT,BIT_2,FALSE,
		  "\t\tEVO_Plot::ExecutePoint() Going to execute DataSpace %d",
		  test_space);
	TestSpace[test_space]->ClearCheckParam( coord );
	PlotStatus.SetState (EVP_PlotStatus::Readable,
			     TestSpace[test_space]-> Execute(coord, AxisPostFlags));
    }
}

void EVO_Plot::
ExecuteLinear()
			// BITS 28-31 are used for timing different parts of the
			// execution 
{
    double start_exec,stop_exec;

    TR_DEBUG0(PLOT, BIT_1, FALSE,
		  "Enter EVO_Plot::ExecuteLinear()" );

    if (TR_DEBUG(PLOT,BIT_28,FALSE))
	start_exec = ev_GetTime();    
    
    int points_tested         = 0;
    double percent_tested     = 0.0;
    double old_percent_tested = 0.0;
    double five_percent       = 0.0;

    // These are here just to support incremental updating of the plotviewtool. 
    double old_value          = DBL_MAX;
    double new_value          = DBL_MAX;
    EVO_Coord start_coord     = EVO_Coord::Origin;
    EVO_Coord end_coord       = EVO_Coord::Origin;
    
    EVO_Region region(EVO_Coord::Origin, MaxPoint, FALSE);
    for (EVO_Coord coord = region.Start();
	 region.Done(coord) == FALSE;
         region.Next(coord))
    {
	if (!PlotStatus.IsBitSet(EVP_PlotStatus::Readable))
	    break;
	if (PlotStatus.IsBitSet(EVP_PlotStatus::Halt))
	    break;
	if (tr_sp->reset_flag == EVs_SOFT_RESET)
	    break;
        
	TR_DEBUG1(PLOT, BIT_1, FALSE,
		  "\tEVO_Plot::ExecuteLinear(), at %s",
		  coord.Print());
	ExecutePoint(coord);
	if (!PlotStatus.IsBitSet(EVP_PlotStatus::Readable))
	    break;

	if (PlotStatus.IsBitSet(EVP_PlotStatus::IncrementalExec))
	{
            new_value = GetValue(coord);
            if (old_value == DBL_MAX)
                old_value = new_value;
            if (old_value != new_value)
                // we had a change in value, so note the region and update the
                // info
            {
                DisplayFifo.WriteRegion(EVO_Region(start_coord,
                                                   end_coord,
                                                   FALSE),
                                        old_value);
                old_value = new_value;
                start_coord = coord;
            }
            end_coord = coord;
	}

        // deal with updating the progress bar.
	points_tested++;
        old_percent_tested    = percent_tested; 
	percent_tested        = ((double)points_tested)
                                / (double)(MaxPoint.GetIntVolume());
        five_percent += percent_tested - old_percent_tested; 
        if (five_percent >= 0.05)
        {
            Notify(EV_INTERTOOL, EV_CHANGE, int16(percent_tested*100.0));
            // Notify the plot tool which point we currenty
            // executed. 
            while (five_percent >= 0.05)
                five_percent -= 0.05;
        }
    }
    if (PlotStatus.IsBitSet(EVP_PlotStatus::IncrementalExec))
        // finish up the last points in the plot.
    {
	DisplayFifo.WriteRegion(EVO_Region(start_coord,
                                           MaxPoint,
                                           FALSE),
                                new_value);
        // Make sure the tool knows we're done.
        DisplayFifo.WriteRegion(EVO_Region(MaxPoint,
                                           EVO_Coord::Origin,
                                           FALSE),
                                DBL_MAX);
    }
    if (TR_DEBUG(PLOT,BIT_28,FALSE))
    {
	stop_exec = ev_GetTime();
	fprintf(stderr,
		"%s %d: EVO_Plot::ExecuteLinear(), Plot execution took %sS\n", 
		EV_NS(__FILE__),__LINE__,EV_NS(feng(stop_exec-start_exec,0)));
    }
}


static int num_combinations[] =
{
    0x00,
    0x01,
    0x03,
    0x07,
    0x0f,
    0x11,
    0x13,
    0x17,
    0x1f,
    0x31,
    0x33,
    0x37,
    0x3f,
    0x71,
    0x73,
    0x77,
    0x7f,
    0xf1,
    0xf3,
    0xf7,
    0xff
};

void EVO_Plot::
NewExecuteBinary()
{
    double start_exec,stop_exec;
    if (TR_DEBUG(PLOT,BIT_28,FALSE))
	start_exec = ev_GetTime();    

    EVP_TestSpaceStatus tss =  GetTestSpace(0).GetStatus();
    boolean can_do_binary = TRUE;
    if (tss.IsBitSet(EVP_TestSpaceStatus::UseLastTestRtls) == TRUE)
    {
        if (tss.IsBitSet(EVP_TestSpaceStatus::UsePatCntOnFail))
            can_do_binary = FALSE;
    }
    else
    {
        if (GetTestSpace(0).GetDataGenType(0).GetType() != EXPR_BOOLEAN)
            can_do_binary = FALSE;
    }

    if (can_do_binary == FALSE)
    {
        tr_error_handler (CONTINUE, PLOT, TR, "BAD_BINARY_TYPE", 0,
                          __FILE__, __LINE__, EV_NS(GetFullName()));
        return;
    }
    
    int points_tested = 0;
    int dimension = MaxPoint.GetDimension();
    i_ExecuteBinary(EVO_Coord::Origin,
                    MaxPoint,
                    0,
                    dimension,
                    MaxPoint.GetIntVolume(),
                    points_tested);
    if (TR_DEBUG(PLOT,BIT_28,FALSE))
    {
	stop_exec = ev_GetTime();
	fprintf(stderr,
		"%s %d: EVO_Plot::ExecuteBinary(), Plot execution took %sS\n", 
		EV_NS(__FILE__),__LINE__,EV_NS(feng(stop_exec-start_exec,0)));
    }
}

void EVO_Plot::
i_ExecuteBinary(const EVO_Coord& start,
                const EVO_Coord& end,
                int level,
                int dimension,
                int num_points,
                int& points_tested
                )
{
    TR_DEBUG0(PLOT, BIT_1, FALSE,
              "Enter EVO_Plot::ExecuteBinary()" );

    // declare some local variables to hold values on the stack
    boolean same_result         = ev_True;
    double result               = (double)EVO_DataSpace::NO_TEST;
    
    if (level < 2)
	// Force a couple of subdivisions. This is to ensure that we don't give
        // up too soon.
    {
	same_result = ev_False; 
    }
    else
    {
	double prev_result = result; 
        EVO_Coord temp = end - start;
        int combinations = num_combinations[dimension];
	for (unsigned int mask = 0; mask <= combinations; mask++)
            // Test all of the 'corners' of this n-dimensional cube.
	{
	    EVO_Coord coord = start + (temp.Mask(mask));
            result = GetValue(coord);
            if ((result != (double)EVO_DataSpace::PASS)
                && (result != (double)EVO_DataSpace::FAIL))
            {
                ExecutePoint(coord);
                result = GetValue(coord);
                points_tested++;
            }
	    if ((mask != 0) && (result != prev_result))
		same_result = ev_False;
            if (end == start)
                break;
	    prev_result = result; 
	}
    }
    
    if (same_result == FALSE)
        // The corners didn't evaluate to the same value so we have to subdivide 
        // the region and recursively re-execute the same algorithm on smaller
        // subregions. 
    {
	EVO_Coord midpoint = start + ((end - start) / 2);
        if ((midpoint == start) || (midpoint == end))
            return;
        else {
            EVO_Coord diff = midpoint - start;
            EVO_Coord mid_diff = end - midpoint;
            for (unsigned int mask = 0; mask <= num_combinations[dimension]; mask++)
            {
                unsigned int imask = (~mask) & num_combinations[dimension];
                // try this out. The big difference is here that we don't add the
                // Unit it. This way we should end up checking fewer points.
                EVO_Coord new_start = start + diff.Mask(mask);
                EVO_Coord new_end = midpoint + mid_diff.Mask(mask);
                // Now make sure that both the calculated starting and ending points 
                // are within the original region. Under certain circumstance, the
                // above equations can yield new points outside the original region.
                i_ExecuteBinary(new_start,
                                new_end,
                                level+1,
                                dimension,
                                num_points,
                                points_tested);
            }
        }
    }
    else
        // All corner points in the region are the same, so fill
        // in the data in that region with the result
    {
	double assume_val = result;
        // Although we require that the actual type of the test be a binary
        // result (either true or false), we convert those true and false values 
        // to either PASS, FAIL, ASSUME_PASS, ASSUME_FAIL. This give 4 different 
        // colors in the final plot to show the difference between actually
        // tested points, and points whose values are just assumed based on the
        // results of the corners in a region.
        //
        // Also, this gives us the ability to go back aftwards and do an edge
        // detection on the results (see the ExecuteEdgeDetect() routine for
        // more information on how this works.
        if (result == (double)(EVO_DataSpace::PASS))
            assume_val = (double)EVO_DataSpace::ASSUME_PASS;
        else if (result == (double)(EVO_DataSpace::FAIL))
            assume_val = (double)EVO_DataSpace::ASSUME_FAIL;
        else
        {
            EV_ASSERT1(FALSE, "Expected boolean result, got %g", result);
        }
        
        // Now loop through the region and set the assumed value for each point.
        EVO_Region region(start, end, TRUE);
        for (EVO_Coord coord = region.Start();
             !region.Done(coord);
             region.Next(coord))
        {
            if (coord.IsCorner(start,end) == FALSE)
                // Only set an assumed value of not at one of the tested
                // corners.
            {
                SetValue(assume_val, coord);
                points_tested++;
            }
        }
        if (PlotStatus.IsBitSet(EVP_PlotStatus::IncrementalExec))
            // Write the above region into the fifo with the assumed_value
        {
            DisplayFifo.WriteRegion(region, assume_val);
        }

        // Now notify the tool so it can update its display.
	double percent_tested = ((double)points_tested
                                 / (double)num_points);
        Notify(EV_INTERTOOL, EV_CHANGE, int16(percent_tested*100.0));
    }
}

void EVO_Plot::
CheckNeighbors(const EVO_Coord& coord, int dimension)
{
    // find all the neighbors and check to see if their values are assumed or
    // actually tested. If they are assumed, test them and recursively call this 
    // function on them.

    EVO_DataSpace::BooleanResults val
        = (EVO_DataSpace::BooleanResults)GetValue(coord);

    // Check all the surrounding points. A surrounding point is defined as all
    // the points inside the region (coord-1) to (coord + 1) also inside origin
    // to MaxPoint.
    EVO_Coord start = coord - EVO_Coord::Unit.Mask(num_combinations[dimension]);
    EVO_Coord end   = coord + EVO_Coord::Unit.Mask(num_combinations[dimension]);

    // clip the region in case we're at one of the corners of the overall plot
    // instead of someplace in the middle
    start.Clip(EVO_Coord::Origin, MaxPoint);
    end.Clip(EVO_Coord::Origin, MaxPoint);

    EVO_Region region(start,end,TRUE);
    for (EVO_Coord neighbor = region.Start();
         !region.Done(neighbor);
         region.Next(neighbor))
    {
        if (neighbor != coord)
        {
            EVO_DataSpace::BooleanResults neighbor_val
                = (EVO_DataSpace::BooleanResults)GetValue(neighbor);
            
            if ((neighbor_val == EVO_DataSpace::NO_TEST)
                || ((val == EVO_DataSpace::PASS)
                    && (neighbor_val == EVO_DataSpace::ASSUME_FAIL))
                || ((val == EVO_DataSpace::FAIL)
                    && (neighbor_val == EVO_DataSpace::ASSUME_PASS)))
            {
                ExecutePoint(neighbor);
                CheckNeighbors(neighbor, dimension);
            }
        }
    }
}

void EVO_Plot::
ExecuteEdgeDetect()
{
    EVO_Region region(EVO_Coord::Origin, MaxPoint);
    for (EVO_Coord coord = region.Start();
         !region.Done(coord);
         region.Next(coord))
    {
        switch((EVO_DataSpace::BooleanResults)GetValue(coord))
        {
          case EVO_DataSpace::PASS:
          case EVO_DataSpace::FAIL:
            CheckNeighbors(coord, MaxPoint.GetDimension());
            break;
          case EVO_DataSpace::NO_TEST:
          case EVO_DataSpace::ASSUME_PASS:
          case EVO_DataSpace::ASSUME_FAIL:
          default:
            break;
        }
    }
}

#endif

enum evc_PlotCacheField
{
    PlotHeader,
    TestSpaceHeader,
    PlotData
};

class evc_PlotHeader
{
  public:
    evc_PlotHeader(int transaction_count = 0, int num_test_spaces = 0)
      : TransactionCount(transaction_count),
	NumTestSpaces(num_test_spaces)
    {
    }
    ~evc_PlotHeader() {}
    int GetNumTestSpaces()
    {
	return NumTestSpaces;
    }
  private:
    int TransactionCount;
    int NumTestSpaces;
};

class evc_PlotTestSpaceHeader
{
  public:
    evc_PlotTestSpaceHeader(int test_space = 0, int num_data_spaces = 0)
      : TestSpace(test_space),
	NumDataSpaces(num_data_spaces)
    {
    }
    int GetNumDataSpaces()
    {
	return NumDataSpaces;
    }
    int GetTestSpace()
    {
	return TestSpace;
    }
  private:
    int NumDataSpaces;
    int TestSpace;
};

void EVO_Plot::
LastSinglePointRestore()	
{
   // Restore to the state before Re-Execute Point
#if PHASE_EXEC_LIB
   if (LastSinglePoint != NULL)
   {
      TR_DEBUG0(PLOT,BIT_0,FALSE, "LastSinglePoint Restore in progress.");
      LastSinglePoint->Restore();
      LastSinglePoint = NULL;
   }
#endif
}


EVO_TestSpaceExpr::
EVO_TestSpaceExpr(BaseSymbol *parent)
      : BaseSharedObject(), Parent(*parent),
        DataGen(*parent),
        DataGenStatus(EVP_DataGenStatus::NoDataGenExpr)
{
}


EVO_TestSpaceExpr::
EVO_TestSpaceExpr(const EVO_TestSpaceExpr &ee, BaseSymbol *parent)
      : BaseSharedObject(), Parent(*parent),
        DataGen(ee.DataGen)
{
       DataGen.SetBasePointer(Parent);
}



//
// Local Variables:
// c-file-style: "envision"
// End:
//

