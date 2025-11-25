#include <memory.h>
#include <Levels.hxx>
#include "TestProg.hxx"

extern int ev_i_am_object_mgr;

// DevelopmentTool (for SendChangedEvent)
#include "EventsAPI.h"

LevelsColumn::
LevelsColumn (BaseSymbol * parent, LevelsColumnType col_type)
  : BaseSharedObject (),
    Title (),
    PinGroup (),
    Cell (BASE_SHARED_SHMINFO),
    Parent (*parent),
    Mcl (EV_MclLStatus::KeepSequential + EV_MclLStatus::CheckRedundancies + EV_MclLStatus::GlobalScope),
    ColumnType (col_type),
    my_StepDelay(),
    my_StepSize(),
    DelaySkipExpr()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG3 (LEVELS_SUPPORT, BIT_0, FALSE,
	       "ENTER LevelsColumn::LevelsColumn(parent = %x), this = %x,%s",
	       parent, this, to_cmd_line ());

    tr_assert (parent -> GetType () == EV_LEVELS);
    EVO_PinGroupExpr *group = new(BASE_SHARED_SHMINFO) EVO_PinGroupExpr (parent, 
                                        EV_CURTP->GetSharedStringTable().Submit(EV_LEVELS,"Pins"),
                                        GetTitleSharedString());
    PinGroup		    = EVO_PinGroupExprPtr (group);
    
    switch (ColumnType) {
	case evDigitalType:
	case evSeqPowerType:
	case evDCTestType:
	case evDCRefType:
        case evSerDesType:
	{
	    EVResource evr ((EVResource::EVResourceTypes)ColumnType);
	    const char *sequence_name = evr.GetResourceLabel (0);
			// By convention element 0 is the sequence. 
	    const SharedString *sequence_shared_string =
	      EV_CURTP->GetSharedStringTable().Submit(EV_LEVELS, sequence_name);

	    Expr *sequence = new(BASE_SHARED_SHMINFO)
	                     Expr (Parent, sequence_shared_string,
				   GetTitleSharedString ());
	    tr_assert (Cell[0].dref () == NULL);
	    ExprType temp ("SCALAR");
	    sequence -> FixType (temp);
	    sequence -> Jam (0.0);
	    sequence -> SetStatusFlag (ExprStatusType (SYSTEM_DEFINED_TYPE |
						       SYSTEM_DEFAULTED_VALUE));
	    Cell[0] = *sequence;
	    break;
	}
	case evCalibrationType:
	default:
	    break;
    }

    for (int ii = 0; ii < NumGenExprs; ii++)
	GenExpr[ii].SetNull(); 
    SetDirty ();

    TR_DEBUG2 (LEVELS_SUPPORT, BIT_0, FALSE,
	       "EXIT  LevelsColumn::LevelsColumn(), this = %x,%s",
	       this, to_cmd_line ());
}

LevelsColumn::
LevelsColumn (const LevelsColumn & column, BaseSymbol * parent)
  : BaseSharedObject (),
    Title (((LevelsColumn&)column).GetTitle (), BASE_SHARED_SHMINFO),
    PinGroup (),
    Cell (BASE_SHARED_SHMINFO),
    Mcl (EV_MclLStatus::KeepSequential + EV_MclLStatus::CheckRedundancies + EV_MclLStatus::GlobalScope),
    Parent (*parent),
    ColumnType (column.ColumnType),
    my_StepDelay(),
    my_StepSize(),
    DelaySkipExpr()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    
    EV_ASSERT1 (parent->GetType() == EV_LEVELS,
		"Parent %s wrong type", parent -> Id ());

    EVO_PinGroupExpr *pge = column.PinGroup.dref ();
    if (pge != NULL)
    {
	PinGroup = *new(BASE_SHARED_SHMINFO) EVO_PinGroupExpr (*pge);
	PinGroup -> SetBasePointer (Parent);
    }

    EVResource evr ((EVResource::EVResourceTypes)ColumnType);
    int num = evr.GetNumOfResources();
    int ii = 0;
    for (ii = 0; ii < num; ii++)
    {
        if (!column.Cell[ii].IsNull())
        {
            Expr* cell = new(BASE_SHARED_SHMINFO) Expr (*(column.Cell[ii].dref()),
                                   *parent,
                                   EV_CURTP->GetSharedStringTable().Submit(EV_LEVELS,
                                                                           evr.GetResourceLabel(ii)),
                                   GetTitleSharedString());
            Cell[ii] = *cell;
        }
    }
    for (ii = 0; ii < NumGenExprs; ii++)
	GenExpr[ii].SetNull(); 
    SetDirty ();

    if( get_StepDelayExpr() ) set_StepDelay( column.get_StepDelay() );
    if( get_StepSizeExpr() ) set_StepSize( column.get_StepSize() );

    TR_DEBUG2 (LEVELS_SUPPORT, BIT_0, FALSE,
	       "EXIT  LevelsColumn::LevelsColumn(const LevelsColumn &), this = %x,%s",
	       this, to_cmd_line ());
}

LevelsColumn::
~LevelsColumn ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    
    TR_DEBUG2 (LEVELS_SUPPORT, BIT_0, FALSE,
	       "ENTER LevelsColumn::~LevelsColumn(): this = %x, %s",
	       this, to_cmd_line ());
			// Delete all the expressions in this LevelsColumn 
    SetDirty ();
    int size = Cell.GetSize ();
    int ii = 0;
    for (ii = 0; ii < size; ii++)
    {
	delete Cell[ii].dref ();
	Cell[ii].SetNull(); 
    }

    EVO_PinGroupExpr *group = PinGroup.dref ();
    tr_assert (group != NULL);
    delete group;
    PinGroup.SetNull(); 

    for (ii = 0; ii < NumGenExprs; ii++) {
	Expr *ee = GenExpr[ii].dref ();
	if (ee != NULL) {
	    delete ee;
	    GenExpr[ii].SetNull(); 
	}
    }
    
    TR_DEBUG2 (LEVELS_SUPPORT, BIT_0, FALSE,
	       "EXIT  LevelsColumn::~LevelsColumn(): this = %x, %s",
	       this, to_cmd_line ());

    delete VilVih.dref();
    VilVih.SetNull(); 
    delete VihVil.dref();
    VihVil.SetNull(); 
    delete ClampLoHi.dref();
    ClampLoHi.SetNull(); 
    delete ClampHiLo.dref();
    ClampHiLo.SetNull(); 
}

LevelsColumnType LevelsColumn::
GetColumnType () const
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    return ColumnType;
}

boolean LevelsColumn::
ChangePinGroup (const char *str)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    
    EVO_PinGroupExpr *group = PinGroup.dref ();
    tr_assert (group != NULL);
    return group -> Change (str);
}

const char *LevelsColumn::
GetPinGroupStr ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    
    EVO_PinGroupExpr *group = PinGroup.dref ();
    tr_assert (group != NULL);
    return group -> GetString ();
}

const char *LevelsColumn::
GenExprLabel (EVl_LevelsExprs which)
{
    switch (which) {
	case VolNonInverting:	return "Vol_NonInvert";
	case VolInverting:	return "Vol_Invert";
	case VohNonInverting:	return "Voh_NonInvert";
	case VohInverting:	return "Voh_Invert";
	case LoadRange:		return "LoadRange";
	case HWClampHi:		return "ClampHigh";
	case HWClampLo:		return "ClampLow";
	default:		return "Invalid";
    }
}

Expr *LevelsColumn::
AllocExpr (EVl_LevelsExprs which)
{
    if ((which >= VolNonInverting) && (which < NumGenExprs)) {
	Expr *ee = GenExpr[(int) which].dref ();
	if (ee == NULL) {
	    Levels *parent = (Levels *) Parent.dref ();
	    if (parent != NULL) {
    		const SharedString *SS = EV_CURTP->GetSharedStringTable().Submit (EV_LEVELS, LevelsColumn::GenExprLabel (which));
		ee = new(BASE_SHARED_SHMINFO) Expr (*parent, SS, GetTitleSharedString ());
	    }
	    else
		ee = new(BASE_SHARED_SHMINFO) Expr ();
	    GenExpr[(int) which] = *ee;
	}
	return ee;
    }
    return NULL;
}

EVO_PinGroupExpr *LevelsColumn::
GetPinGroupExprPtr ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    return PinGroup.dref ();
}

double LevelsColumn::
GetCellVal (int which)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (which >= 0);
    Expr *cell = Cell[which].dref ();
    if (cell != NULL)
	return cell -> GetValue ();
    else
	return TR_NO_FLOAT;
}

const Expr *LevelsColumn::
GetCell (int which)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (which >= 0);
    return Cell[which].dref ();
}

void LevelsColumn::
SetCell (int which, const char *str)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    static ExprType voltsExprType ("V");
    static ExprType ampsExprType  ("A");
    static ExprType delayExprType ("S");

    tr_assert (which >= 0);
    if ((str != NULL) && (*str != '\0')) {
	if (ColumnType == evDCTestType) {
	    // Allocate if not already done so, else return existing one
	    Expr *cell = AllocCell (which);
	    if (cell != NULL) {
		// For ExecSeq, no check needed
		if (which == 0) {
		    cell -> Change (str);
		}
		else {
		    Expr tempExpr (str);	// Create temp. expr to unit of input string
		    const ExprType &tempExprType = tempExpr.GetExprType();
		    const char *tempExprUnit = tempExprType.PrintUnit ();
		    if ((tempExprUnit != NULL) && 
			((strcmp (tempExprUnit, voltsExprType.PrintUnit ()) == 0) ||
			 (strcmp (tempExprUnit,  ampsExprType.PrintUnit ()) == 0))) {
			cell -> FixType (tempExprType);
			cell -> Change (str);
		    }
		    else {
			if (ev_i_am_object_mgr == FALSE) {
			    tr_error_handler (CONTINUE, LEVELS_SUPPORT, ERR_TR, "EXPR_WRONG_UNIT2", 0, __FILE__, __LINE__,
					      EV_NS(cell -> GetName (0, TRUE)), EV_NS(str),
					      EV_NS(voltsExprType.PrintUnit ()), EV_NS(ampsExprType.PrintUnit ()), EV_NS(tempExprUnit));
			}
			cell -> FixType ("ANY_REAL");	// Check whether we should set "EXPR_ANY" instead?
			cell -> Change (str);
			cell -> SetBadValue();	// So as tool shows "???" to indicate bad input
		    }
		}
	    }
	}
	else if (ColumnType == evDCRefType) {
	    // Allocate if not already done so, else return existing one
	    Expr *cell = AllocCell (which);
	    if (cell != NULL) {
		// For ExecSeq and Delay, no check needed
		if ((which == 0) || (strcmp (EV_NS(cell -> GetUnit ()), delayExprType.PrintUnit ()) == 0)) {
		    cell -> Change (str);
		}
		else {
		    Expr tempExpr (str);	// Create temp. expr to unit of input string
		    const ExprType &tempExprType = tempExpr.GetExprType();
		    const char *tempExprUnit = tempExprType.PrintUnit ();
		    if ((tempExprUnit != NULL) && 
			((strcmp (tempExprUnit, voltsExprType.PrintUnit ()) == 0) ||
			 (strcmp (tempExprUnit,  ampsExprType.PrintUnit ()) == 0))) {
			cell -> FixType (tempExprType);
			cell -> Change (str);
		    }
		    else {
			if (ev_i_am_object_mgr == FALSE) {
			    tr_error_handler (CONTINUE, LEVELS_SUPPORT, ERR_TR, "EXPR_WRONG_UNIT2", 0, __FILE__, __LINE__,
					      EV_NS(cell -> GetName (0, TRUE)), EV_NS(str),
					      EV_NS(voltsExprType.PrintUnit ()), EV_NS(ampsExprType.PrintUnit ()), EV_NS(tempExprUnit));
			}
			cell -> FixType ("ANY_REAL");	// Check whether we should set "EXPR_ANY" instead?
			cell -> Change (str);
			// Do not JAM the expression, instead call Expr::SetBadValue() (not available at present)
			// cell -> Jam (BAD_FLOAT_NUMBER);	// So as tool shows "???" to indicate bad input
		    }	
		}
	    }
	}
	else {
	    // Allocate if not already done so, else return existing one
	    Expr *cell = AllocCell (which);
	    if (cell != NULL) {
		cell -> Change (str);
	    }
	}
    }
    else {
	DelCell (which);
    }
}

Expr *LevelsColumn::
AllocCell (int which)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (which >= 0);
    Expr *cell = Cell[which].dref ();
    if (cell == NULL)
    {
	EVResource evr ((EVResource::EVResourceTypes)ColumnType);
	tr_assert (which < evr.GetNumOfResources ());
	
	const char *resource_name = 
	    evr.GetResourceLabel (which);
	const SharedString *resource_shared_string =
	    EV_CURTP -> GetSharedStringTable ().Submit (EV_LEVELS,
							resource_name);

	cell = new(BASE_SHARED_SHMINFO) Expr (Parent, resource_shared_string, GetTitleSharedString ());
	const char *unit = evr.GetResourceType (which);
	ExprType temp ((unit[0] != '\0') ? unit : "ANY_REAL");
	cell -> FixType (temp);
	cell -> SetStatusFlag (ExprStatusType (SYSTEM_DEFINED_TYPE |
					       SYSTEM_DEFAULTED_VALUE));
	Cell[which] = *cell;
	SetDirty ();

    }
    return cell;
}

void LevelsColumn::
DelCell (int which)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    
    tr_assert (which >= 0);
    Expr *cell = Cell[which].dref ();
    if (cell)
    {
	boolean lDeleteCell = TRUE;
	switch (ColumnType) {
	    case evDigitalType:
	    case evSeqPowerType:
	    case evDCTestType:
	    case evDCRefType:
	    case evSerDesType:
	    {
		if (which == 0)		// ExecSeq cell not to be deleted, instead set to "0" (Deafult value)
		{
		    lDeleteCell = FALSE;
		    cell->Change("");
		    ExprType temp ("SCALAR");
		    cell->FixType (temp);
		    cell->Jam(0.0);
		    // Set the status flag as System Defaulted Value, so as it doesnot get saved to EVA file.
		    cell->SetStatusFlag(ExprStatusType (SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
		}
		else
		{
		    EVResource evr ((EVResource::EVResourceTypes)ColumnType);
		    Mcl.RemoveHwCell (PinGroup.dref (), evr.GetResourceReg (which));
		}
	    }
	    break;
	    case evCalibrationType:
	    {
		/* At present MCL are generated for evCalibrationType (in future they may not). */
		EVResource evr ((EVResource::EVResourceTypes)ColumnType);
		Mcl.RemoveHwCell (PinGroup.dref (), evr.GetResourceReg (which));
	    }
	    break;
	    default:
	    break;
	}
	SetDirty ();
	if (lDeleteCell == TRUE) {
	    delete cell;
	    Cell[which].SetNull(); 
	}
    }
}

int LevelsColumn::
NumLabels () const
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVResource evr ((EVResource::EVResourceTypes)ColumnType);
    return (evr.GetNumOfResources ());
}

const char *GetDCTestTypeLabel (int which)
{
    switch (which) {
	case 0: return "ExecSeq";
	case 1: return "ForceValue";
	case 2: return "ForceRange";
	case 3: return "MeasureRange";
	case 4: return "LowClamp";
	case 5: return "HighClamp";
	case 6: return "LowLimit";
	case 7: return "HighLimit";
    }
    return "Unknown";
}

const char *GetDCRefTypeLabel (int which)
{
    switch (which) {
	case 0: return "ExecSeq";
	case 1: return "ForceValue";
	case 2: return "ForceRange";
	case 3: return "MeasureRange";
	case 4: return "LowClamp";
	case 5: return "HighClamp";
	case 6: return "Delay";
    }
    return "Unknown";
}

const char *LevelsColumn::
GetLabel (int which)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (which >= 0);
    if (ColumnType == evDCTestType) {
	return GetDCTestTypeLabel (which);
    }
    else if (ColumnType == evDCRefType) {
	return GetDCRefTypeLabel (which);
    }
    else {
	EVResource evr ((EVResource::EVResourceTypes)ColumnType);
	tr_assert (which < evr.GetNumOfResources ());
	return (evr.GetResourceLabel (which));
    }
}

boolean LevelsColumn::
ChangeTitle (const char *title)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    // Need to mark dirty, since Levels Column have expressions which
    // use TitleName as part of the expression names.
    SetDirty ();
    // NULL title or blank title, skip the NameSyntac checking.
    if ((title == NULL) || (*title == '\0')) {
	Title.SetString ("", BASE_SHARED_SHMINFO);
	// Call GetTitleSharedString(), so as it would assign unique name
	GetTitleSharedString ();
	return TRUE;
    }

    if (EV_CheckNameSyntax (title)) {
	Title.SetString (title, BASE_SHARED_SHMINFO);
	return TRUE;
    }
    else
	return FALSE;
}

#define EVl_COLUMN_NO_NAME	"_Row"
const char *LevelsColumn::
GetTitle ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    const char *str = Title.GetString ();
    if (str != NULL) {					/* Check for annonymous name */
	if (strncmp (str, EVl_COLUMN_NO_NAME, strlen (EVl_COLUMN_NO_NAME)) == 0)
	    return "";
    }
    return str;
}

const SharedString * LevelsColumn::
GetTitleSharedString ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    const char *str = Title.GetString ();
    if ((str == NULL) || (strlen (str) < 1)) {		/* Generate annonymous name */
	Levels *parent = (Levels *)Parent.dref ();
	if (parent != NULL) {
	    char buff[256];
	    sprintf (buff, "%s%d", EVl_COLUMN_NO_NAME, parent -> AllocInstanceNum ());
	    Title.SetString (buff, BASE_SHARED_SHMINFO);
	}
    }
    return &Title;
}

void LevelsColumn::
SetDirty () const
{
	LevelsColumn *Ptr = (LevelsColumn *)this;
	BaseSymbol *Par = Ptr -> Parent.dref ();
	if (Par != NULL) {
    	    EVO_Status stat (EVO_Status::ChangedExpr);
    	    Par -> SetChange (stat);
	}
}

/*void LevelsColumn::
Available (int )
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

}
*/

const char *LevelsColumn::
LevelsColumnTypeName (LevelsColumnType col_type)
{
    EVResource evr(EV_LEVELS);
    boolean lFound = FALSE;
    int num_resources = evr.GetNumOfResources();
    for (int i = 0; i < num_resources; i++) {
	if ((int)evr.GetResourceReg(i) == (int) col_type) {
	    return (evr.GetResourceLabel(i));
	}
    }
    return "";
}

void LevelsColumn::
DebugDump (FILE * file, int indent)
{
    EVResource evr ((EVResource::EVResourceTypes)ColumnType);
    fprintf (file, "%sTitle=%s\tType=%s\n",
	     EV_NS(Indent (indent)), EV_NS(Title.GetString ()), EV_NS(LevelsColumn::LevelsColumnTypeName (ColumnType)));
    for (int ii = 0; ii < evr.GetNumOfResources (); ii++)
    {
	Expr *cell = Cell[ii].dref ();
	if (cell != NULL)
	    fprintf (file,
		     "%s%s: %s\n",
		     EV_NS(Indent (indent + 1)),
		     EV_NS(evr.GetResourceLabel (ii)),
		     EV_NS(cell -> Id ()));
    }

    if( get_StepDelayExpr() )
       fprintf( file, "%sStepDelay: %s\n", EV_NS( Indent( indent + 1 )),
		get_StepDelayExpr()->Id() );

    if( get_StepSizeExpr() )
    fprintf( file, "%sStepSize : %s\n", EV_NS( Indent( indent + 1 )),
	     get_StepSizeExpr()->Id() );

    if (!DelaySkipExpr.IsNull())
      fprintf(file, "%sDelaySkipExpr : %s\n", EV_NS( Indent( indent + 1 )),
	      DelaySkipExpr.dref()->Id()); 
}

Levels::
Levels ( const char *name)
  : BaseSymbol (name, EV_LEVELS),
    Column (BASE_SYMBOL_SHMINFO),
    LevelsID(EV_CURTP -> AllocateLevelsId(*this)),
    AlwaysExec(),
    LevelsColumnMap (BASE_SYMBOL_SHMINFO, -1,
		     1, MAX_LEVELS_COL_TYPE, 1, MAX_LEVELS_COL_TYPE),
    Mcl (EV_MclLStatus::KeepSequential + EV_MclLStatus::CheckRedundancies + EV_MclLStatus::GlobalScope), InstanceCounter (0)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG2 (LEVELS_SUPPORT, BIT_8, FALSE,
	       "ENTER Levels::Levels(): this = %x, %s",
	       this, to_cmd_line ());

    // D. Snitily, LTXtr11686 - If this object was created to overlay an existing one,
    // then an EV_NULL_SYMBOL was created as a place holder for the original object.
    // This function tells the ancestors to replace that EV_NULL_SYMBOL with this one.
    CheckNullReplace();

    const SharedString *SS = EV_CURTP->GetSharedStringTable().Submit (EV_LEVELS, "AlwaysExec");
    Expr *ee = new(BASE_SHMINFO) Expr(this, SS);
    ee -> FixType(EXPR_BOOLEAN);
    ee -> Change("FALSE");
    AlwaysExec = *ee;

    TR_DEBUG2 (LEVELS_SUPPORT, BIT_8, FALSE,
	       "EXIT  Levels::Levels(): this = %x, %s",
	       this, to_cmd_line ());
    EV_CURTP->UpdateDerivedPrivacy();
}

Levels::
Levels ()
  : BaseSymbol (EV_LEVELS),
    Column (BASE_SYMBOL_SHMINFO),
    LevelsID(EV_CURTP -> AllocateLevelsId(*this)),
    AlwaysExec(),
    LevelsColumnMap (BASE_SYMBOL_SHMINFO, -1,
		     1, MAX_LEVELS_COL_TYPE, 1, MAX_LEVELS_COL_TYPE),
    Mcl (EV_MclLStatus::KeepSequential + EV_MclLStatus::CheckRedundancies + EV_MclLStatus::GlobalScope), InstanceCounter (0)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG2 (LEVELS_SUPPORT, BIT_8, FALSE,
	       "ENTER Levels::Levels(): this = %x, %s",
	       this, to_cmd_line ());
    const SharedString *SS = EV_CURTP->GetSharedStringTable().Submit (EV_LEVELS, "AlwaysExec");
    Expr *ee = new(BASE_SHMINFO) Expr(this, SS);
    ee -> FixType(EXPR_BOOLEAN);
    ee -> Change("FALSE");
    AlwaysExec = *ee;
    TR_DEBUG2 (LEVELS_SUPPORT, BIT_8, FALSE,
	       "EXIT  Levels::Levels(): this = %x, %s",
	       this, to_cmd_line ());
}

Levels::
Levels (const Levels & levels)
  : BaseSymbol (levels),
    Column (BASE_SYMBOL_SHMINFO),
    LevelsID(EV_CURTP -> AllocateLevelsId(*this)),
    AlwaysExec(levels.AlwaysExec),
    LevelsColumnMap (levels.LevelsColumnMap, BASE_SYMBOL_SHMINFO),
    Mcl (EV_MclLStatus::KeepSequential + EV_MclLStatus::CheckRedundancies + EV_MclLStatus::GlobalScope), InstanceCounter (levels.InstanceCounter)
{
    EV_CURTP->DisableDerivedPrivacyUpdate();
    const SharedString *SS = EV_CURTP->GetSharedStringTable().Submit (EV_LEVELS, "AlwaysExec");
    Expr *oee = levels.AlwaysExec.dref();
    Expr *ee = NULL;
    if (oee != NULL)
        ee = new(BASE_SHMINFO) Expr(*oee, this, SS);
    else {
        ee = new(BASE_SHMINFO) Expr(this, SS);
        ee -> FixType(EXPR_BOOLEAN);
        ee -> Change("FALSE");
    }
    AlwaysExec = *ee;
    int size = levels.Column.LargestDefined () + 1;
    for (int ii = 0; ii < size; ii++)
    {
	LevelsColumn *lc = levels.Column[ii].dref ();
	if (lc != NULL)
	    Column[ii] = *new(BASE_SYMBOL_SHMINFO) LevelsColumn (*lc, this);
    }

    EV_CURTP->EnableDerivedPrivacyUpdate();
    EV_CURTP->UpdateDerivedPrivacy();
}

Levels::
~Levels ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG2 (LEVELS_SUPPORT, BIT_8, FALSE,
	       "ENTER Levels::~Levels(): this = %x, %s",
	       this, to_cmd_line ());
    int size = Column.GetSize ();
    for (int ii = 0; ii < size; ii++)
    {
	LevelsColumn *column = Column[ii].dref ();
	if (column != NULL)
	{
	    delete column;
	    Column[ii].SetNull(); 
	}
    }
    Expr *ee = AlwaysExec.dref();
    if (ee != NULL) {
        delete ee;
        AlwaysExec.SetNull();
    }
    LevelsColumnMap.Zap ();
    EV_CURTP -> DeallocateLevelsId(LevelsID);
    TR_DEBUG2 (LEVELS_SUPPORT, BIT_8, FALSE,
	       "EXIT  Levels::~Levels(): this = %x, %s",
	       this, to_cmd_line ());
}

boolean Levels::
ChangePinGroup (int column, const char *str)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG4 (LEVELS_SUPPORT, BIT_11, FALSE,
	       "ENTER Levels::ChangeSet(column = %d, str = %s): this = %x, %s",
	       column, str, this, to_cmd_line ());
    tr_assert (column >= 0);
    tr_assert (str != NULL);

    boolean rval = FALSE;

    LevelsColumn *c = Column[column].dref ();
    if (c == NULL)
    {
	return FALSE;
    }
    rval = c -> ChangePinGroup (str);

    Notify (EV_GLOBAL_REFRESH);
    TR_DEBUG2 (LEVELS_SUPPORT, BIT_11, FALSE,
	       "EXIT  Levels::ChangeSet(): this = %x, %s",
	       this, to_cmd_line ());
    return rval;
}

const char *Levels::
GetPinGroupStr (int column)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (column >= 0);
    LevelsColumn *c = Column[column].dref ();
    if (c)
	return c -> GetPinGroupStr ();
    else
	return NULL;
}

void Levels::
SetAlwaysExec(const char *str)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    if (str != NULL) {
        Expr *ee = AlwaysExec.dref();
        if (ee != NULL)
        {
            ee -> Change(str);
            // DevelopmentTool - Send events for Levels inside of a BaseSymbol
            LTXC::UBI::Events::SendChangedEvent(this);
        }
    }
}

const Expr * Levels::
GetAlwaysExecExpr() const
{
    return AlwaysExec.dref();
}

bool Levels::
GetAlwaysExec() const
{
    Expr *ee = AlwaysExec.dref();
    if (ee != NULL) {
        if (ee -> IsStatusFlagSet(MULTI_VALUED)) {
            ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
            ev_SiteNumber site = 0;
            for (site = Iter.Start(); Iter.Done() == FALSE; site = Iter.Next())            
               if (ee -> GetIntValue(site) != 0)
                   return true;
            return false;
        }
       return (ee -> GetIntValue() == 0) ? false : true;
    }
    return true;
}

boolean Levels::
ChangeColumn (int column, const char *title)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (column >= 0);
    LevelsColumn *cc = Column[column].dref ();
    if (cc == NULL)
    {
	return FALSE;
    }
    // Validate for unique title only if it's not Blank
    if ((title != NULL) && (*title != '\0')) {
	// Make sure that none of the other column have same title
	// i.e., ensure that title given to LevelsColumn in one Levels object is unique
	int size = Column.GetSize ();
	for (int ii = 0; ii < size; ii++)
	{
	    LevelsColumn *temp_cc = Column[ii].dref ();
	    if ((temp_cc != NULL) && (ii != column))
	    {
		if (temp_cc->GetTitle() != NULL) // peh 09-25-99 make sure there is a title otherwise you will crash
                if (strcmp(temp_cc -> GetTitle (), title) == 0)
		{
		    tr_error_handler (ERR_ADVISORY, LEVELS_SUPPORT, ERR_TR, "LEVELSTOOL_TITLE_NAME_DUP_ERR", 0, __FILE__, __LINE__,
                                 EV_NS(GetName()), EV_NS(title), column, ii);

		    return FALSE;
		}
	    }
	}
    }
    boolean rval = cc->ChangeTitle( title );
    Notify( EV_GLOBAL_REFRESH );

    // DevelopmentTool - Send events for Levels inside of a BaseSymbol
    LTXC::UBI::Events::SendChangedEvent(this);

    return rval;
}

void Levels::
InsertColumn (int c, LevelsColumnType col_type)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    TR_DEBUG3 (LEVELS_SUPPORT, BIT_9, FALSE,
	       "ENTER Levels::InsertColumn(c = %d): this = %x, %s",
	       c, this, to_cmd_line ());
    tr_assert (c >= 0);
    Column.Skootch (c);
    LevelsColumn *l = new(BASE_SYMBOL_SHMINFO)  LevelsColumn (this, col_type);
    Column[c] = *l;

    // Clear the earlier mapping information
    int ii = 0;
    for (ii = 0; ii < MAX_LEVELS_COL_TYPE; ii++) {
	LevelsColumnMap.Zap(ii);
    }
    // Update the LevelsColumnMap with latest column type information
    int size = Column.LargestDefined () + 1;
    for (ii = 0; ii < size; ii++) {
	LevelsColumn *lc = Column[ii].dref ();
	if (lc != NULL) {
	       LevelsColumnType temp_col_type = lc -> GetColumnType();
	       int col_index = LevelsColumnMap[temp_col_type].LargestDefined() + 1;
	       LevelsColumnMap[temp_col_type][col_index] = ii;
	}
    }
    Notify (EV_GLOBAL_REFRESH);
    TR_DEBUG2 (LEVELS_SUPPORT, BIT_9, FALSE,
	       "EXIT  Levels::InsertColumn(): this = %x, %s",
	       this, to_cmd_line ());

    // DevelopmentTool - Send events for Levels inside of a BaseSymbol
    LTXC::UBI::Events::SendChangedEvent(this);
}

boolean Levels::
DeleteColumn (int column)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    boolean rval = FALSE;
    if (column >= 0)
    {
	LevelsColumn *cc = Column[column].dref ();
	if (cc != NULL)
	{
	    delete cc;
	}
	Column[column].SetNull(); 
	Column.Squeeze (column);
	Notify (EV_GLOBAL_REFRESH);

    // DevelopmentTool - Send events for Levels inside of a BaseSymbol
    LTXC::UBI::Events::SendChangedEvent(this);

	rval = TRUE;
	// Clear the earlier mapping information
	int ii = 0;
	for (ii = 0; ii < MAX_LEVELS_COL_TYPE; ii++) {
	    LevelsColumnMap.Zap(ii);
	}
	// Update the LevelsColumnMap with latest column type information
	int size = Column.LargestDefined () + 1;
	for (ii = 0; ii < size; ii++) {
	    LevelsColumn *lc = Column[ii].dref ();
	    if (lc != NULL) {
		LevelsColumnType temp_col_type = lc -> GetColumnType();
		int col_index = LevelsColumnMap[temp_col_type].LargestDefined() + 1;
		LevelsColumnMap[temp_col_type][col_index] = ii;
	    }
	}
    }
    return rval;
}

const char *Levels::
GetTitle (int column)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (column >= 0);
    LevelsColumn *cc = Column[column].dref ();
    if (cc != NULL)
	return cc -> GetTitle ();
    else
	return NULL;
}

int Levels::
GetNumOfColumns ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    return Column.LargestDefined () + 1;
}

const char *Levels::
GetLabel (int column, int cell)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (column >= 0);
    tr_assert (cell >= 0);

    LevelsColumn *cc = Column[column].dref ();
    if (cc)
	return cc -> GetLabel (cell);
    else
	return NULL;
}

const Expr *Levels::
GetCell (int column, int cell)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (column >= 0);
    tr_assert (cell >= 0);

    LevelsColumn *cc = Column[column].dref ();
    if (cc)
	return cc -> GetCell (cell);
    else
	return NULL;
}

void Levels::
SetCell (int column, int cell, const char *str)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    tr_assert (column >= 0);
    tr_assert (cell >= 0);

    LevelsColumn *cc = Column[column].dref ();
    if (cc)
	cc -> SetCell (cell, str);
    Notify( EV_GLOBAL_REFRESH );

    // DevelopmentTool - Send events for Levels inside of a BaseSymbol
    LTXC::UBI::Events::SendChangedEvent(this);
}


//------------------------------------------------------------------------------
Expr* LevelsColumn::get_StepDelayExpr( void )
{
   return my_StepDelay.dref();
} // LevelsColumn::get_StepDelay

//------------------------------------------------------------------------------
double LevelsColumn::get_StepDelay( void ) const
{
   return(( my_StepDelay.dref() == NULL )
	  ? TR_NO_FLOAT
	  : my_StepDelay->GetValue() );
} // LevelsColumn::get_StepDelay */

//------------------------------------------------------------------------------
void LevelsColumn::set_StepDelay( double the_time )
{
   if( my_StepDelay.dref() == NULL )
   {
      Expr* expr = new( BASE_SHARED_SHMINFO ) Expr();
      expr->FixType( "s" );
      my_StepDelay = *expr;
   }

   my_StepDelay->Jam( the_time );
} // LevelsColumn::set_StepDelay */


//------------------------------------------------------------------------------
Expr* LevelsColumn::get_StepSizeExpr( void )
{
   return my_StepSize.dref();
} // LevelsColumn::get_StepSize

//------------------------------------------------------------------------------
double LevelsColumn::get_StepSize( void ) const
{
   return(( my_StepSize.dref() == NULL )
	  ? TR_NO_FLOAT
	  : my_StepSize->GetValue() );
} // LevelsColumn::get_StepSize */

//------------------------------------------------------------------------------
void LevelsColumn::set_StepSize( double the_time )
{
   if( my_StepSize.dref() == NULL )
   {
      Expr* expr = new( BASE_SHARED_SHMINFO ) Expr();
      expr->FixType( "s" );
      my_StepSize = *expr;
   }

   my_StepSize->Jam( the_time );
} // LevelsColumn::set_StepSize */

//------------------------------------------------------------------------------
Expr *LevelsColumn::GetVilVihExpr()
{
   EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
   const Expr *vil = GetCell(evr.GetResourceLabelIndex("Vil"));
   const Expr *vih = GetCell(evr.GetResourceLabelIndex("Vih"));
   if (!vil || !vih)
      return 0;

   Expr *expr = VilVih.dref();
   if (!expr) {
      expr = new( BASE_SHARED_SHMINFO ) Expr();
      VilVih = *expr;
   }

   char buf[1024];
   sprintf(buf, "skip(%s,%s)", vil->GetName(), vih->GetName());
   expr->Change(buf);
   return expr;
}

//------------------------------------------------------------------------------
Expr *LevelsColumn::GetVihVilExpr()
{
   EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
   const Expr *vil = GetCell(evr.GetResourceLabelIndex("Vil"));
   const Expr *vih = GetCell(evr.GetResourceLabelIndex("Vih"));
   if (!vil || !vih)
      return 0;

   Expr *expr = VihVil.dref();
   if (!expr) {
      expr = new( BASE_SHARED_SHMINFO ) Expr();
      VihVil = *expr;
   }

   char buf[1024];
   sprintf(buf, "skip(%s,%s)", vih->GetName(), vil->GetName());
   expr->Change(buf);
   return expr;
}

//------------------------------------------------------------------------------
Expr *LevelsColumn::GetClampLoHiExpr()
{
   EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
   const Expr *lo = GetCell(evr.GetResourceLabelIndex("ClampLo"));
   const Expr *hi = GetCell(evr.GetResourceLabelIndex("ClampHi"));
   if (!lo || !hi)
      return 0;

   Expr *expr = ClampLoHi.dref();
   if (!expr) {
      expr = new( BASE_SHARED_SHMINFO ) Expr();
      ClampLoHi = *expr;
   }

   char buf[1024];
   sprintf(buf, "skip(%s,%s)", lo->GetName(), hi->GetName());
   expr->Change(buf);
   return expr;
}

//------------------------------------------------------------------------------
Expr *LevelsColumn::GetClampHiLoExpr()
{
   EVResource evr(EVResource::LEVELS_COL_DIGITAL_PINS);
   const Expr *lo = GetCell(evr.GetResourceLabelIndex("ClampLo"));
   const Expr *hi = GetCell(evr.GetResourceLabelIndex("ClampHi"));
   if (!lo || !hi)
      return 0;

   Expr *expr = ClampHiLo.dref();
   if (!expr) {
      expr = new( BASE_SHARED_SHMINFO ) Expr();
      ClampHiLo = *expr;
   }

   char buf[1024];
   sprintf(buf, "skip(%s,%s)", hi->GetName(), lo->GetName());
   expr->Change(buf);
   return expr;
}

//------------------------------------------------------------------------------
/*void Levels::
Available (int col, int cell)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

}
*/

EVO_PinGroupExpr *Levels::
GetColumnExprPtr (int column)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    EVO_PinGroupExpr *rval = NULL;
    if (column >= 0) {
	LevelsColumn *cc = Column[column].dref ();
	if (cc != NULL)
	    rval = cc -> GetPinGroupExprPtr ();
    }
    return rval;
}

LevelsColumn *Levels::
GetColumn (int column)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    LevelsColumn *rval = NULL;
    if (column >= 0) {
	rval = Column[column].dref ();
    }
    return rval;
}

LevelsColumnType Levels::
GetColumnType (int column) const
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);

    LevelsColumnType rval = MAX_LEVELS_COL_TYPE;
    if (column >= 0) {
	LevelsColumn *cc = Column[column].dref ();
	if (cc != NULL)
	    rval = cc -> GetColumnType ();
    }
    return rval;
}


//------------------------------------------------------------------------------
Expr* Levels::get_StepSizeExpr( int the_column )
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );

   if( the_column >= 0 )
   {
      LevelsColumn* col = Column[the_column].dref();
      if( col ) return col->get_StepSizeExpr();
   }
   return NULL;
} // Levels::get_StepSizeExpr */


//------------------------------------------------------------------------------
Expr* Levels::get_StepDelayExpr( int the_column )
{
   tr_check_shm_sem_c CheckShmSem( __FILE__, __LINE__ );

   if( the_column >= 0 )
   {
      LevelsColumn* col = Column[the_column].dref();
      if( col ) return col->get_StepDelayExpr();
   }
   return NULL;
} // Levels::get_StepDelayExpr */

//------------------------------------------------------------------------------

int Levels::
FindLevelsColumn (const LevelsColumn *col)
{
    if (col != NULL) {
	int NumCol = Column.LargestDefined () + 1;
	for (int ii = 0; ii < NumCol; ii++)
	    if (Column[ii].dref () == col)
		return ii;
    }
    return -1;
}

int Levels::
AllocInstanceNum ()
{
    return InstanceCounter++;
}

void Levels::
DebugDump__vtl (FILE * file, unsigned int indent, const char*)
const
{
    fprintf (file,
	     "%sDebugDump of Levels %s\n",
	     EV_NS(Indent (indent)), EV_NS(GetName ()));
    
    BaseSymbol::DebugDump__vtl (file, indent + 1);

    fprintf (file, "%sInstanceCounter = %d\n", EV_NS(Indent (indent)), InstanceCounter);
    fprintf (file, "%sLevelsColumnMap:\n", EV_NS(Indent (indent)));
    for (int col_type = (int)evDigitalType; col_type < (int)MAX_LEVELS_COL_TYPE; col_type++) {
	fprintf (file, "%s%s = [ ", EV_NS(Indent (indent+1)), EV_NS(LevelsColumn::LevelsColumnTypeName ((LevelsColumnType)col_type)));
	if (!BaseSharedObjectPtr(LevelsColumnMap[col_type]).IsNull()) {
	    int col_size = LevelsColumnMap[col_type].LargestDefined() + 1;
	    for (int col = 0; col < col_size; col++) {
		fprintf (file, "%d%s", LevelsColumnMap[col_type][col], EV_NS((col < col_size - 1) ? ", " : " "));
	    }
	}
	fprintf (file, "]\n");
    }
    fprintf (file, "%s\n", EV_NS(Indent (indent)));
    int size = Column.GetSize ();
    fprintf (file, "%sThere are %d columns\n", EV_NS(Indent (indent)), size);
    for (int ii = 0; ii < size; ii++)
    {
	LevelsColumn *column = Column[ii].dref ();
	if (column != NULL)
	{
	    fprintf (file, "%sColumn[%d]:\n", EV_NS(Indent (indent + 1)), ii);
	    column -> DebugDump (file, indent + 2);
	}
    }
    fprintf (file, "%s\tMasterCellList:\n", EV_NS(Indent (indent)));
    Mcl.DebugDump (file, indent + 1);
    fprintf (file, "%sEnd of DebugDump of Levels %s\n",
	     EV_NS(Indent (indent)), EV_NS(GetName ()));
}

// #include <HWT_Support.hxx>

void Levels::
SetChange__vtl (const EVO_Status & status)
{
/*    if (status.IsChangeBitSet (EVO_Status::ChangedExprValue))
	Mcl.SetNeedsEval ();	Taken out 7/27/95 .MED. This is a normal operation through links */
    if (status.IsChangeBitSet (EVO_Status::ChangedExpr)) {
	Mcl.SetNeedsEval ();
#if PHASE_EV_LIB
	if (GetLStatus ().IsHWOutOfDate () == FALSE) {
	    GetLStatus ().SetHWOutOfDate ();
//	    EVO_Hardware::NotifyAll (EVH_HWT_ObjUpdate);
	}
#else
	GetLStatus ().SetHWOutOfDate ();
#endif
    }
    if (status.IsErrBitSet (EVO_Status::SyntaxError))
	Mcl.SetNeedsEval ();
    BaseSymbol::SetChange__vtl (status);
			// needs to be __vtl because otherwise there would be
			// and infinite loop 
}


