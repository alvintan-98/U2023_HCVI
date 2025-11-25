
//
// Copyright (C) LTX 2003
//               ALL RIGHTS RESERVED
//
// Author: Loren A. Stauffer
// Module: PinType.cxx
// Created: July 22, 2003
// Description:
// History:
//   07-22-2003  las  Rewritten with specific pin types as derived classes for flexibility
//

#include <Device.hxx>
#include <rtus_stubs.h>
#include <TestProg.hxx>
#include <string.h>
#include "UTLCommonDigitalSupport.h"
#include "vector"
#ifndef EVITERATOR_HXX
#include <evIterator.hxx>
#endif

#ifndef EXPR_FUNC_HXX
#include <expr_func.hxx>
#endif

#include <bitset>

#define CELL_EXPR_NAME "RangeOfValidValues"
#define CONSTRAINT_OBJ_NAME	"ev_hwcs"
#define PINTYPE_PINS_NAME	"Pins"
#define CONSTRAINT_ICC_MAX_NAME "IccMax"
#define CONSTRAINT_VCC_NAME     "PowerSupply"

/***********************************************************************
 *          Global Supporting Data Structures and Functions            *
 ***********************************************************************/

ev_RTLS_pin_type EVP_AllPinTypes[] =  {
    NORMAL_PIN,
    ANALOG_PIN,
    RESOURCE_PIN,
    POWER_PIN,
    CBIT_PIN,
    NULL_PIN,
    SERDES_PIN,
    RF_PORT_PIN,
    TMU_PIN
};

const evp_TSPinTypeData evp_AllPinTypeData[] = { 
    { EVP_PinVoltage,	"V",	EVp_PIN_VOLTAGE, FALSE},
    { EVP_PinCurrent,	"A",	EVp_PIN_CURRENT, FALSE},
    { EVP_Vswing,	"V",	0, FALSE}, // 0 for obsolete Register field in unison
    { EVP_Vil,		"V",	EVp_VIL, FALSE},
    { EVP_Vih,		"V",	EVp_VIH, FALSE},
    { EVP_Vol,		"V",	EVp_VOL, FALSE},
    { EVP_Voh,		"V",	EVp_VOH, FALSE},
    { EVP_Iol,		"A",	EVp_IOL, FALSE},
    { EVP_Ioh,		"A",	EVp_IOH, FALSE},
    { EVP_Vref,		"V",	EVp_VREF, FALSE},
    { EVP_Vob,		"V",	EVp_VOB, FALSE},
    { EVP_Vod,		"V", 	EVp_VOD, FALSE},
    { EVP_Vcom,		"V",	EVp_VCOM, FALSE},
    { EVP_ClampLo,	"V",	EVp_TCLO, FALSE},
    { EVP_ClampHi,	"V",	EVp_TCHI, FALSE },
    { EVP_LoadComp,	"F",	EVp_PS_COMP, FALSE},
    { EVP_PowerLevel,	"dBm",	0, FALSE}, // 0 for obsolete Register field in unison
};

/* Constraing names as they will appear in the tool and as saved.  MUST BE UNIQUE. */
const char *EVP_AllConstraintName (EVP_AllConstraint constraint)
{
    switch (constraint) {  
        case EVP_PinVoltage:	return "PinVoltage";
	case EVP_PinCurrent:	return "PinCurrent";
	case EVP_Vswing:	return "Vswing";
	case EVP_Vil:		return "Vil";
	case EVP_Vih:		return "Vih";
	case EVP_Vol:		return "Vol";
	case EVP_Voh:		return "Voh";
	case EVP_Iol:		return "Iol";
	case EVP_Ioh:		return "Ioh";
	case EVP_Vref:		return "Vref";
	case EVP_Vob:		return "Vob";
        case EVP_Vod:		return "Vod";
	case EVP_Vcom:		return "Vcom";
	case EVP_ClampLo:	return "ClampLo";
	case EVP_ClampHi:	return "ClampHi";
	case EVP_LoadComp:	return "LoadCapacitance";	  
	case EVP_PowerLevel:	return "PowerLevel";	  
	default:		return "Unknown";
    }
}

const char *EVP_AllColumnName (EVP_AllColumn column)
{
    switch (column) {
	case EVP_ColumnMin:	return "Min";
	case EVP_ColumnMax:	return "Max";
	default:		return "Unknown";
    }
}

EVP_DirectionName evp_AllDirectionName[] = {
    {INPUT_PIN,		"Input"},
    {OUTPUT_PIN,	"Output"},
    {BIDIRECT_PIN,	"Bidirect"}
};

EVP_CouplingName evp_AllCouplingName[] = {
    {EVP_COUPLING_DC, 	"DC"},
    {EVP_COUPLING_AC,	"AC"}
};

/***********************************************************************
 *       Specific Type Supporting Data Structures and Functions        *
 ***********************************************************************/

const EVP_AllColumn evp_DefaultColumns[] = {
    EVP_ColumnMin,
    EVP_ColumnMax
};

/***********************************************************************
 *                      EVP_BasePinType class                          *
 ***********************************************************************/

EVP_BasePinType::
EVP_BasePinType (EVO_PinType &parent, ev_RTLS_pin_type type) : BaseSharedObject (), Parent (parent), Type (type)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_13, 0, "EVP_BasePinType::EVP_BasePinType (EVO_PinType &parent, ev_RTLS_pin_type type = %s)",
	    EV_NS(EVO_PinType::GetPinTypeName (type)));
    for (int ii = 0; ii < EVO_PinType::GetNumRows (Type); ii++) {
	for (int aa = 0; aa < EVO_PinType::GetNumColumns (Type); aa++) {
	    InitializeExpr (ii, aa);
	}
    }
}

EVP_BasePinType::
EVP_BasePinType (const EVP_BasePinType &other, const EVO_PinType &parent) : BaseSharedObject (other),
		Parent (parent), Type (other.Type)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_13, 0, "EVP_BasePinType::EVP_BasePinType (const EVP_BasePinType &other (Type = %s), const EVO_PinType &parent)",
	    EV_NS(EVO_PinType::GetPinTypeName (other.Type)));
}

EVP_BasePinType::
~EVP_BasePinType ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_BasePinType::~EVP_BasePinType ()");
}

ev_RTLS_pin_type EVP_BasePinType::
GetType () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetType () = %s", EV_NS(EVO_PinType::GetPinTypeName (Type)));
    return Type;
}

bool EVP_BasePinType::
ValidDirection () const
{
    SetVPtr (Type);
    return ValidDirection__vtl ();
}

void EVP_BasePinType::
SetDirection (ev_RTLS_pin_direction direction)
{
    SetVPtr (Type);
    SetDirection__vtl (direction);
}

ev_RTLS_pin_direction EVP_BasePinType::
GetDirection () const
{
    SetVPtr (Type);
    return GetDirection__vtl ();
}


bool EVP_BasePinType::
ValidMux () const
{
    SetVPtr (Type);
    return ValidMux__vtl ();
}

void EVP_BasePinType::
SetMux (bool mux)
{
    SetVPtr (Type);
    SetMux__vtl (mux);
}

bool EVP_BasePinType::
GetMux () const
{
    SetVPtr (Type);
    return GetMux__vtl ();
}

bool EVP_BasePinType::
ValidManagedPower () const
{
    SetVPtr (Type);
    return ValidManagedPower__vtl ();
}

void EVP_BasePinType::
SetManagedPower (bool managed)
{
    SetVPtr (Type);
    SetManagedPower__vtl (managed);
}

bool EVP_BasePinType::
GetManagedPower () const
{
    SetVPtr (Type);
    return GetManagedPower__vtl ();
}

bool EVP_BasePinType::
ValidCoupling () const
{
    SetVPtr (Type);
    return ValidCoupling__vtl ();
}

void EVP_BasePinType::
SetCoupling (EVP_Coupling coupling)
{
    SetVPtr (Type);
    SetCoupling__vtl (coupling);
}

EVP_Coupling EVP_BasePinType::
GetCoupling () const
{
    SetVPtr (Type);
    return GetCoupling__vtl ();
}

bool EVP_BasePinType::
ValidSyncWord () const
{
    SetVPtr (Type);
    return ValidSyncWord__vtl ();
}

void EVP_BasePinType::
SetSyncWord (const char* sword)
{
    SetVPtr (Type);
    SetSyncWord__vtl (sword);
}

const Expr* EVP_BasePinType::
GetSyncWord () const
{
    SetVPtr (Type);
    return GetSyncWord__vtl ();
}

const char* EVP_BasePinType::
GetSyncWordString () const
{
    SetVPtr (Type);
    return GetSyncWordString__vtl ();
}

void EVP_BasePinType::
ProcessCellList ()
{
    SetVPtr (Type);
    ProcessCellList__vtl ();
}

bool EVP_BasePinType::
SetValue (int row, int column, const char *value)
{
    SetVPtr (Type);
    return SetValue__vtl (row, column, value);
}

const Expr *EVP_BasePinType::
GetExpr (int row, int column) const
{
    SetVPtr (Type);
    return GetExpr__vtl (row, column);
}

const Expr *EVP_BasePinType::
GetUserExpr (int row, int column) const
{
    SetVPtr (Type);
    return GetUserExpr__vtl (row, column);
}

EVO_PinType *EVP_BasePinType::
GetParent () const
{
    return (EVO_PinType *)Parent.dref ();
}

const EVO_PinType *EVP_BasePinType::
GetParentConst () const
{
    return (EVO_PinType *)Parent.dref ();
}

const evp_TSPinTypeData *EVP_BasePinType::
GetPinTypeData () const
{
    SetVPtr (Type);
    return GetPinTypeData__vtl ();
}

int EVP_BasePinType::
GetNumCE () const
{
    SetVPtr (Type);
    return GetNumCE_vtl ();
}

int EVP_BasePinType::
GetNumCE_vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetNumCE_vtl () = 0");
    return 0;
}

const evp_CEMapData *EVP_BasePinType::
GetCEData () const
{
    SetVPtr (Type);
    return GetCEData__vtl ();
}

const evp_CEMapData *EVP_BasePinType::
GetCEData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetCEData__vtl () = NULL");
    return NULL;
}

const char *EVP_BasePinType::
GetCellExprString (const evp_CEMapData &data) const
{
    SetVPtr (Type);
    return GetCellExprString__vtl (data);
}

const char *EVP_BasePinType::
GetCellExprString__vtl (const evp_CEMapData &) const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetCellExprString__vtl (evp_CEMapData &) = NULL");
    return NULL;
}

int EVP_BasePinType::
GetCellExprIndex__vtl (reg_names reg, int flag) const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetCellExprIndex__vtl (reg_names reg, int flag)");
    const evp_CEMapData *data = GetCEData ();
    int num_data = GetNumCE ();
    if ((data != NULL) && (num_data > 0)) {
	for (int ii = 0; ii < num_data; ii++) {
	    if (data[ii].Reg == reg) {
		if (flag != -1) {
		    /* check the flag field also */
		    if (data[ii].Flag == flag) {
			return ii;
		    }
		}
		else {
		    /* do not check the flag field */
		    return ii;
		}
	    }
	}
    }
    return -1;
}

void EVP_BasePinType::
AddCellList ()
{
    SetVPtr (Type);
    return AddCellList__vtl ();
}

void EVP_BasePinType::
AddCellList__vtl ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::AddCellList__vtl ()");
    EVO_PinType *parent = GetParent ();
    if ((parent != NULL) && (EV_CURTP -> getSessionType() != EVX_UNISON_SESSION_TYPE)) {
	EVO_PinGroupExpr *pg = parent->GetPinGroupExpr ();
	if (pg != NULL) {
	    const evp_CEMapData *ce_data = GetCEData ();
	    int num_ce_data = GetNumCE ();
	    if ((ce_data != NULL) && (num_ce_data > 0)) {
		for (int aa = 0; aa < num_ce_data; aa++) {
		    /*
		     * GetCellExprString is the key to this function.  It is derived by the
		     * unique types and returns the string that should go into the cell expr.
		     */
		    const char *string = GetCellExprString (ce_data[aa]);
		    if ((string != NULL) && (string[0] != '\0')) {
			int ce_index = (int)ce_data[aa].Index;
			TR_DEBUG1(DEVICE_SUPPORT, BIT_7, FALSE, "Expr = %s", EV_NS(string));
			Expr *ee = parent->CellExpr[ce_index].dref ();
			if (ee == NULL)
			{
			    char name_buff[256];
			    sprintf (name_buff, "%s%d", CELL_EXPR_NAME, ce_index);
			    const SharedString *cell_expr_name =
				EV_CURTP->GetSharedStringTable().Submit(EV_PIN_TYPE, name_buff);
			    Expr *ee_inner = new(BASE_SHARED_SHMINFO) Expr(parent, cell_expr_name);
			    if (ee_inner != NULL) {
				ee_inner->Change(string);
				parent->CellExpr[ce_index] = *ee_inner;
				parent->CellReg[ce_index]  = ce_data[aa].Reg;
				parent->CellFlag[ce_index] = ce_data[aa].Flag;
				if (ce_data[aa].Install == EVP_PTRanges) {
				    EV_CURTP->GetPTRanges().AddHwCell(ee_inner, pg, ce_data[aa].Reg, ce_data[aa].Flag);
				}
				else if (ce_data[aa].Install == EVP_PTOneTime) {
				    EV_CURTP->GetPTOneTime().AddHwCell(ee_inner, pg, ce_data[aa].Reg, ce_data[aa].Flag);
				}
			    }
			}
			else {
			    ee->Change(string);
			}
		    }
		}
	    }
	}
    }
}

void EVP_BasePinType::
RemoveCellList ()
{
    SetVPtr (Type);
    return RemoveCellList__vtl ();
}

void EVP_BasePinType::
RemoveCellList__vtl ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVP_BasePinType::RemoveCellList__vtl ()");
    EVO_PinType *parent = GetParent ();
    if (parent != NULL) {
	parent->RemoveCellList (); /* must remove all cell expr's first */
    }
}

int EVP_BasePinType::
GetNumRowsI () const
{
    SetVPtr (Type);
    return GetNumRowsI__vtl ();
}

const char *EVP_BasePinType::
GetRowNameI (int row) const
{
    SetVPtr (Type);
    return GetRowNameI__vtl (row);
}

int EVP_BasePinType::
GetNumColumnsI () const
{
    SetVPtr (Type);
    return GetNumColumnsI__vtl ();
}

const char *EVP_BasePinType::
GetColumnNameI (int column) const
{
    SetVPtr (Type);
    return GetColumnNameI__vtl (column);
}

double EVP_BasePinType::
GetMaxCurrent () const
{
    SetVPtr (Type);
    return GetMaxCurrent__vtl ();
}

int EVP_BasePinType::
GetNumBehaviorFlags() const
{
    SetVPtr (Type);
    return GetNumBehaviorFlags__vtl();
}

const char *EVP_BasePinType::
GetBehaviorFlagName(int row) const
{
    SetVPtr (Type);
    return GetBehaviorFlagName__vtl(row);
}

const char *EVP_BasePinType::
GetBehaviorFlagDesc(int row) const
{
    SetVPtr (Type);
    return GetBehaviorFlagDesc__vtl(row);
}

bool EVP_BasePinType::
GetBehaviorFlag(int row) const
{
    SetVPtr (Type);
    return GetBehaviorFlag__vtl(row);
}

void EVP_BasePinType::
SetBehaviorFlag(int row, bool value)
{
    SetVPtr (Type);
    SetBehaviorFlag__vtl(row, value);
}


bool EVP_BasePinType::
Validate () const
{
    SetVPtr (Type);
    return Validate__vtl ();
}

bool EVP_BasePinType::
Validate__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::Validate__vtl () = TRUE");
    return TRUE;
}

void EVP_BasePinType::
DebugDump (FILE *file, unsigned int indent, const char *selector) const
{
    fprintf (file, "%sDump of EVP_BasePinType Type: %s\n", EV_NS(Indent (indent)), Parent->GetPinTypeName (Type));
    SetVPtr (Type);
    DebugDump__vtl (file, indent+1, selector);
}

void EVP_BasePinType::
DebugDump_dbg (FILE *file, unsigned int indent, const char *selector) const
{
    DebugDump (file, indent, selector);
}

extern void EVP_SetVPtr(void * object, int sizeofobj, int type);

void EVP_BasePinType::
SetVPtr (int which) const
{
    EVP_SetVPtr ((EVP_BasePinType *) this, sizeof (EVP_BasePinType), which);
}

const char *EVP_BasePinType::
GetParentName () const
{
    const EVO_PinType *parent = GetParentConst ();
    if (parent != NULL) {
	return parent->GetFullName ();
    }
    return NULL;
}

int EVP_BasePinType::
GetParentRow (int row) const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetParentRow (int row = %d)", row);
    if ((row >= 0) && (row < GetNumRowsI ())) {
	const evp_TSPinTypeData *pintype_data = GetPinTypeData ();
	if (pintype_data != NULL) {
	    return (int)(pintype_data[row].Constraint);
	}
    }
    return -1;
}

/* If any derived class overrides evp_DefaultColumns this function must be made virtual */

int EVP_BasePinType::
GetParentColumn (int column) const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetParentColumn (int column = %d)", column);
    if ((column >= 0) && (column < GetNumColumnsI ())) {
	return (int)(evp_DefaultColumns[column]);
    }
    return -1;
}

void EVP_BasePinType::
ProcessCellList__vtl ()
{
    /* ProcessCellList must be derived, the default behavior must remove the expr's from the CellList
     * which is under the "else" statement in the old ProcessCellList, while the drived classes for
     * POWER must add the values in.  Perhaps there can be a ProcessPowerCellList
     * and DeleteCellList and the appropriate one can be called from the derived classes.
     */
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVP_BasePinType::ProcessCellList__vtl ()");
    RemoveCellList ();
}

bool EVP_BasePinType::
SetValue__vtl (int row, int column, const char *value)
{
    TR_DEBUG3 (DEVICE_SUPPORT, BIT_14, 0, "EVP_BasePinType::SetValue__vtl (int row = %d, int column = %d, const char *value = %s)",
	    row, column, EV_NS(value));
    bool ret = FALSE;
    if ((value == NULL) || (value[0] == '\0')) {
	DeleteConstraint (row, column);
	ret = InitializeExpr (row, column, 1, TRUE);
    }
    else {
	Expr *expr = AllocExpr (row, column);
	if (expr != NULL) {
	    expr -> Change (value);
	    SetIsDefault (row, column, FALSE);
	    ret = TRUE;
	    AddConstraint (row, column);
	    UpdateMaxAbsExpr(row);
	}
    }
    return ret;
}

Expr *EVP_BasePinType::
AllocExpr (int row, int column)
{
    SetVPtr (Type);
    return AllocExpr__vtl (row, column);
}

Expr *EVP_BasePinType::
AllocExpr__vtl (int row, int column)
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::AllocExpr__vtl (int row = %d, int column = %d)", row, column);
    if ((row >= 0) && (row < GetNumRowsI ()) && (column >= 0) && (column < GetNumColumnsI ())) {
	EVO_PinType *parent = GetParent ();
	const evp_TSPinTypeData *pintype_data = GetPinTypeData ();
	if ((parent != NULL) && (pintype_data != NULL)) {
	    Expr *expr = parent->GetDataExpr (pintype_data[row].Constraint, evp_DefaultColumns[column]);
	    if (expr == NULL) {
		const SharedString *row_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetRowNameI (row));
		const SharedString *column_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetColumnNameI (column));
		expr = parent->CreateDataExpr (pintype_data[row].Constraint, row_string,
			evp_DefaultColumns[column], column_string);
		if (expr != NULL) {
		    expr->FixType (pintype_data[row].Unit);
		    expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
		    SetIsDefault (row, column, TRUE);
	    	    UpdateMaxAbsExpr(row);
		}
	    }
		if(pintype_data[row].Atomic) 
			EV_CURTP->SetChangeFlags (EVG_LB_NEEDS_RESOLVE);
		else
			EV_CURTP->SetChangeFlags (EVG_PIN_TYPE_CHANGE);
	    return expr;
	}
    }
    return NULL;
}

void EVP_BasePinType::
UpdateMaxAbsExpr(int row)
{
    EVO_PinType *parent = GetParent ();
    if (parent != NULL) {
    	const evp_TSPinTypeData *data = GetPinTypeData ();
   	if (data != NULL) { 
            int all_row = (int)data[row].Constraint;
	    parent -> UpdateMaxAbsExpr(all_row);
	}
    }
}

bool EVP_BasePinType::
InitializeExpr (int row, int column, int factor, bool force)
{
    SetVPtr (Type);
    return InitializeExpr__vtl (row, column, factor, force);
}

bool EVP_BasePinType::
InitializeExpr__vtl (int row, int column, int factor, bool force)
{
    TR_DEBUG4 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::InitializeExpr__vtl (int row = %d, int column = %d, int factor = %d, bool force = %s)",
	    row, column, factor, force ? "TRUE" : "FALSE");
    bool ret = FALSE;
    Expr *expr = AllocExpr (row, column);
    EVO_PinType *parent = GetParent ();
    const evp_TSPinTypeData *data = GetPinTypeData ();
    if ((expr != NULL) && (parent != NULL) && (data != NULL) && (GetIsDefault (row, column) || force)) {
	char buff[EVO_PTConstraint::SCRATCH_BUF_LEN];
	int all_row = (int)data[row].Constraint;
	bool valid = parent->GetDefaultString (all_row, column, buff, factor);
	if (valid) {
	    expr -> Change (buff);
	    expr -> SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
	    SetIsDefault (row, column, TRUE);
	    UpdateMaxAbsExpr(row);
	    ret = TRUE;
	}
    }
    return ret;
}

void EVP_BasePinType::
DeleteConstraint (int row, int column)
{
    SetVPtr (Type);
    DeleteConstraint__vtl (row, column);
}

void EVP_BasePinType::
DeleteConstraint__vtl (int row, int column)
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::DeleteConstraint__vtl (int row = %d, int column = %d)", row, column);
    EVO_PinType *parent = GetParent ();
    if (parent != NULL) {
	int p_row = GetParentRow (row);
	int p_column = GetParentColumn (column);
	if ((p_row != -1) && (p_column != -1)) {
	    parent->DeleteConstraint (p_row, p_column);
	}
    }
}

void EVP_BasePinType::
AddConstraint (int row, int column)
{
    SetVPtr (Type);
    AddConstraint__vtl (row, column);
}

void EVP_BasePinType::
AddConstraint__vtl (int row, int column)
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::AddConstraint__vtl (int row = %d, int column = %d)", row, column);
    EVO_PinType *parent = GetParent ();
    if (parent != NULL) {
	int p_row = GetParentRow (row);
	int p_column = GetParentColumn (column);
	if ((p_row != -1) && (p_column != -1)) {
	    parent->AddConstraint (p_row, p_column);
	}
    }
}

bool EVP_BasePinType::
GetIsDefault (int row, int column) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetIsDefault (int row = %d, int column = %d)", row, column);
    bool ret = TRUE;
    if ((row >= 0) && (row < GetNumRowsI ()) && (column >= 0) && (column < GetNumColumnsI ())) {
	const EVO_PinType *parent = GetParentConst ();
	const evp_TSPinTypeData *pintype_data = GetPinTypeData ();
	if ((parent != NULL) && (pintype_data != NULL)) {
	    ret = parent->GetIsDefault (pintype_data[row].Constraint, evp_DefaultColumns[column]);
	}
    }
    return ret;
}

void EVP_BasePinType::
SetIsDefault (int row, int column, bool def)
{
    TR_DEBUG3 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::SetIsDefault (int row = %d, int column = %d, def = %s)",
	    row, column, def ? "TRUE" : "FALSE");
    if ((row >= 0) && (row < GetNumRowsI ()) && (column >= 0) && (column < GetNumColumnsI ())) {
	EVO_PinType *parent = GetParent ();
	const evp_TSPinTypeData *pintype_data = GetPinTypeData ();
	if ((parent != NULL) && (pintype_data != NULL)) {
	    parent->SetIsDefault (pintype_data[row].Constraint, evp_DefaultColumns[column], def);
	}
    }
}

const Expr *EVP_BasePinType::
GetExpr__vtl (int row, int column) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetExpr__vtl (int row = %d, int column = %d)", row, column);
    if ((row >= 0) && (row < GetNumRowsI ()) && (column >= 0) && (column < GetNumColumnsI ())) {
	const EVO_PinType *parent = GetParentConst ();
	const evp_TSPinTypeData *pintype_data = GetPinTypeData ();
	if ((parent != NULL) && (pintype_data != NULL)) {
	    return parent->GetDataExprConst (pintype_data[row].Constraint, evp_DefaultColumns[column]);
	}
    }
    return NULL;
}

const Expr *EVP_BasePinType::
GetUserExpr__vtl (int row, int column) const
{
    if ((row >= 0) && (row < GetNumRowsI ()) && (column >= 0) && (column < GetNumColumnsI ())) {
	const EVO_PinType *parent = GetParentConst ();
	const evp_TSPinTypeData *pintype_data = GetPinTypeData ();
	if ((parent != NULL) && (pintype_data != NULL)) {
	    const Expr *expr =  parent->GetDataExprConst (pintype_data[row].Constraint, evp_DefaultColumns[column]);
	    if (expr != NULL) {
		if (!GetIsDefault (row, column)) {
		    TR_DEBUG3 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetUserExpr__vtl (int row = %d, int column = %d) = 0x%08X",
			    row, column, expr);
		    return expr;
		}
	    }
	}
    }
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetUserExpr__vtl (int row = %d, int column = %d) = NULL", row, column);
    return NULL;
}

bool EVP_BasePinType::
ValidDirection__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::ValidDirection__vtl () = FALSE");
    return FALSE;
}

void EVP_BasePinType::
SetDirection__vtl (ev_RTLS_pin_direction)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::SetDirection__vtl (ev_RTLS_pin_direction)");
}

ev_RTLS_pin_direction EVP_BasePinType::
GetDirection__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetDirection__vtl () = PD_NC");
    return PD_NC;
}


bool EVP_BasePinType::
ValidMux__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::ValidMux__vtl () = FALSE");
    return FALSE;
}

void EVP_BasePinType::
SetMux__vtl (bool)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::SetMux__vtl (bool)");
}

bool EVP_BasePinType::
GetMux__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetMux__vtl () = FALSE");
    return FALSE;
}

bool EVP_BasePinType::
ValidManagedPower__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::ValidManagedPower__vtl () = FALSE");
    return FALSE;
}

void EVP_BasePinType::
SetManagedPower__vtl (bool)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::SetManagedPower__vtl (bool)");
}

bool EVP_BasePinType::
GetManagedPower__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetManagedPower__vtl () = FALSE");
    return FALSE;
}

bool EVP_BasePinType::
ValidCoupling__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::ValidCoupling__vtl () = FALSE");
    return FALSE;
}

void EVP_BasePinType::
SetCoupling__vtl (EVP_Coupling)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::SetCoupling__vtl (EVP_Coupling)");
}

EVP_Coupling EVP_BasePinType::
GetCoupling__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetCoupling__vtl () = EVP_COUPLING_DC");
    return EVP_COUPLING_DC;
}

bool EVP_BasePinType::
ValidSyncWord__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::ValidSyncWord__vtl () = FALSE");
    return FALSE;
}

void EVP_BasePinType::
SetSyncWord__vtl (const char*)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::SetSyncWord__vtl (const char*)");
}

const Expr* EVP_BasePinType::
GetSyncWord__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetSyncWord__vtl () = \"\"");
    return NULL;
}

const char* EVP_BasePinType::
GetSyncWordString__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetSyncWordString__vtl () = \"\"");
    return "";
}

const evp_TSPinTypeData *EVP_BasePinType::
GetPinTypeData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetPinTypeData__vtl () = NULL");
    return NULL;
}

int EVP_BasePinType::
GetNumRowsI__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetNumRowsI__vtl () = 0");
    return 0;
}

const char *EVP_BasePinType::
GetRowNameI__vtl (int) const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetRowNameI__vtl (int) = NULL");
    return NULL;
}

int EVP_BasePinType::
GetNumColumnsI__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetNumColumnsI__vtl () = 0");
    return 0;
}

const char *EVP_BasePinType::
GetColumnNameI__vtl (int) const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_BasePinType::GetColumnNameI__vtl (int) = NULL");
    return NULL;
}

double EVP_BasePinType::
GetMaxCurrent__vtl () const
{
    return 0.0;
}

int EVP_BasePinType::
GetNumBehaviorFlags__vtl() const
{
    return 0;
}

const char *EVP_BasePinType::
GetBehaviorFlagName__vtl(int) const
{
    return "";
}

const char *EVP_BasePinType::
GetBehaviorFlagDesc__vtl(int) const
{
    return "";
}

bool EVP_BasePinType::
GetBehaviorFlag__vtl(int) const
{
    return false;
}

void EVP_BasePinType::
SetBehaviorFlag__vtl(int, bool)
{
}

void EVP_BasePinType::
RenameExprStrings (const char *old_name, const char *new_name)
{
    SetVPtr (Type);
    RenameExprStrings__vtl (old_name, new_name);
}

void EVP_BasePinType::
RenameExprStrings__vtl (const char *, const char *)
{
}

void EVP_BasePinType::
DebugDump__vtl (FILE *file, unsigned int indent, const char *) const
{
    fprintf (file, "%sDump of %s\n", EV_NS(Indent (indent)), EV_NS(EVO_PinType::GetPinTypeName (Type)));
    if (ValidDirection ()) {
	fprintf (file, "%sDirection = %s\n", EV_NS(Indent (indent+1)), EV_NS(evR_get_pin_dir (GetDirection ())));
    }
    if (ValidMux ()) {
	fprintf (file, "%sMux = %s\n", EV_NS(Indent (indent+1)), GetMux () ? "TRUE" : "FALSE");
    }
    if (ValidManagedPower ()) {
	fprintf (file, "%sManagedPower = %s\n", EV_NS(Indent (indent+1)), GetManagedPower () ? "TRUE" : "FALSE");
    }
    if (ValidCoupling ()) {
	fprintf (file, "%sCoupling = %s\n", EV_NS(Indent (indent+1)), EV_NS(EVO_PinType::GetCouplingName (GetCoupling ())));
    }
    if (ValidSyncWord ()) {
	fprintf (file, "%sSyncWord = %s\n", EV_NS(Indent (indent+1)), EV_NS(GetSyncWordString ()));
    }
    int nflags = GetNumBehaviorFlags();
    for (int zz = 0; zz < nflags; zz++) {
	fprintf (file, "%s%s (%s) = %s\n", EV_NS(Indent (indent+1)), EV_NS(GetBehaviorFlagDesc(zz)), EV_NS(GetBehaviorFlagName(zz)), (GetBehaviorFlag(zz)) ? "true" : "false");
    }
    fprintf (file, "%s%12s", EV_NS(Indent (indent+1)), " ");
    for (int bb = 0; bb < GetNumColumnsI (); bb++) {
	fprintf (file, "%50s", EV_NS(GetColumnNameI (bb)));
    }
    fprintf (file, "\n");
    for (int ii = 0; ii < GetNumRowsI (); ii++) {
	fprintf (file, "%s%12s", EV_NS(Indent (indent+1)), EV_NS(GetRowNameI (ii)));
	for (int aa = 0; aa < GetNumColumnsI (); aa++) {
	    const Expr *expr = GetUserExpr (ii, aa);
	    if (expr != NULL) {
		fprintf (file, "%22s%28s", EV_NS(expr->GetName ()), EV_NS(expr->GetString ()));
	    }
	    else {
		expr = GetExpr (ii, aa);
		if (expr != NULL) {
		    fprintf (file, "%22s%28s", EV_NS(expr->GetName ()), "DEFAULT");
		}
		else {
		    fprintf (file, "%50s", "NULL");
		}
	    }
	}
	fprintf (file, "\n");
    }
    fprintf (file, "\n");
}

/***********************************************************************
 *                      EVP_DigitalPinType class                       *
 ***********************************************************************/

#include <ev_TM_cbit.hxx>

tr_error_codes_t
evC_SWATTNCTL (reg_names /* reg */, int32 pgid, ev_param_union_t value)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "evC_SWATTNCTL");
    int pin;
    int channel = 0;
    bool Attn_Enable = (value.fv > 0.5) ? TRUE : FALSE;
    // Note: Used the following iterator logic instead of evChannelIterator,
    //       since it gives the first pins tester channel twice on EVTC side.
    ev_SiteInfo &active_sites = EV_CURTP -> GetActiveSites ();
    evPinIterator PGloop (pgid);
    while ((pin = PGloop.Next()) >= 0) {
        evSinglePinIterator SPloop (pin, TRUE, &active_sites);
        while ((channel = SPloop.Next ()) != TR_NULL_PIN) {
            evSetAttRelayFlag(channel,Attn_Enable);
        }
    }
    return (EVe_NO_ERROR);
}

const evp_TSPinTypeData evp_DigitalPinTypeData[] = {
    { EVP_PinVoltage,	"V",	EVp_PIN_VOLTAGE, FALSE},
    { EVP_PinCurrent,	"A",	EVp_PIN_CURRENT, FALSE},
    { EVP_Vil,		"V",	EVp_VIL, FALSE},
    { EVP_Vih,		"V",	EVp_VIH, FALSE},
    { EVP_Vol,		"V",	EVp_VOL, FALSE},
    { EVP_Voh,		"V",	EVp_VOH, FALSE},
    { EVP_Iol,		"A",	EVp_IOL, FALSE},
    { EVP_Ioh,		"A",	EVp_IOH, FALSE},
    { EVP_Vref,		"V",	EVp_VREF, FALSE},
    { EVP_ClampLo,	"V",	EVp_TCLO, FALSE},
    { EVP_ClampHi,	"V",	EVp_TCHI, FALSE}
};

EVP_DigitalPinType::
EVP_DigitalPinType (EVO_PinType &parent) : EVP_BasePinType (parent, NORMAL_PIN)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_DigitalPinType::EVP_DigitalPinType (EVO_PinType &parent)");
    Direction = INPUT_PIN;
    Mux = FALSE;
    BehaviorFlags = 0;
}

EVP_DigitalPinType::
EVP_DigitalPinType (const EVP_DigitalPinType &other, EVO_PinType &parent) : EVP_BasePinType (other, parent)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_DigitalPinType::EVP_DigitalPinType (const EVP_DigitalPinType &other, EVO_PinType &parent)");
    Direction = other.Direction;
    Mux = other.Mux;
    BehaviorFlags = other.BehaviorFlags;
}

bool EVP_DigitalPinType::
ValidMux__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::ValidMux__vtl () = TRUE");
    return FALSE; // Mux mode selection of the digital pin-type object has been deprecated
}

void EVP_DigitalPinType::
SetMux__vtl (bool mux)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_14, 0, "EVP_DigitalPinType::SetMux__vtl (bool mux = %s)", mux ? "TRUE" : "FALSE");
    Mux = mux;
}

bool EVP_DigitalPinType::
GetMux__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetMux__vtl () = %s", Mux ? "TRUE" : "FALSE");
    return Mux;
}

const evp_TSPinTypeData *EVP_DigitalPinType::
GetPinTypeData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetPinTypeData__vtl ()");
    return evp_DigitalPinTypeData;
}

int EVP_DigitalPinType::
GetNumRowsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetNumRowsI__vtl () = %d", GetNumRows ());
    return GetNumRows ();
}

const char *EVP_DigitalPinType::
GetRowNameI__vtl (int row) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetRowNameI__vtl (int row = %d) = %s", row, GetRowName (row));
    return GetRowName (row);
}

int EVP_DigitalPinType::
GetNumColumnsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetNumColumnsI__vtl () = %d", GetNumColumns ());
    return GetNumColumns ();
}

const char *EVP_DigitalPinType::
GetColumnNameI__vtl (int column) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetColumnNameI__vtl (int column = %d) = %s", column, GetColumnName (column));
    return GetColumnName (column);
}

int EVP_DigitalPinType::
GetNumBehaviorFlags__vtl() const
{
    return 0;
}

const char *EVP_DigitalPinType::
GetBehaviorFlagName__vtl(int row) const
{
     return "";
}

const char *EVP_DigitalPinType::
GetBehaviorFlagDesc__vtl(int row) const
{
     return "";
}

bool EVP_DigitalPinType::
GetBehaviorFlag__vtl(int row) const
{
     if ((row >= 0) && (row < 32))
	return (BehaviorFlags & (1 << row)) ? true : false;
     return false;
}

void EVP_DigitalPinType::
SetBehaviorFlag__vtl(int row, bool value)
{
    if ((row >= 0) && (row < 32)) {
 	unsigned int before = BehaviorFlags;
	if (value)
	    BehaviorFlags |= (1 << row);
	else
	    BehaviorFlags &= ~(1 << row);
	if (BehaviorFlags != before)
	     EV_CURTP->SetChangeFlags(EVG_PIN_TYPE_CHANGE);
    }
}

/***********************************************************************
 *                     EVP_DigitalPinType class                        *
 *                     static member functions                         *
 ***********************************************************************/

int EVP_DigitalPinType::
GetNumRows ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetNumRows () = %d", EV_DIM (evp_DigitalPinTypeData));
    return EV_DIM (evp_DigitalPinTypeData);
}

const char *EVP_DigitalPinType::
GetRowName (int row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetRowName (int row = %d)", row);
    if ((row >= 0) && (row < GetNumRows ()))
	return EVP_AllConstraintName (evp_DigitalPinTypeData[row].Constraint);
    return "Unknown";
}

int EVP_DigitalPinType::
GetRowIndex (int all_row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetRowIndex (int all_row = %d)", all_row);
    if ((all_row >= 0) && (all_row < EVO_PinType::GetAllNumRows ())) {
	const evp_TSPinTypeData *dig_data = GetPinTypeDataS ();
	if (dig_data != NULL) {
	    for (int ii = 0; ii < GetNumRows (); ii++) {
		if (all_row == dig_data[ii].Constraint) {
		    return ii;
		}
	    }
	}
    }
    return -1;
}

const evp_TSPinTypeData *EVP_DigitalPinType::
GetPinTypeDataS ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetPinTypeDataS ()");
    return evp_DigitalPinTypeData;
}

int EVP_DigitalPinType::
GetNumColumns ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetNumColumns () = %d", EV_DIM (evp_DefaultColumns));
    return EV_DIM (evp_DefaultColumns);
}

const char *EVP_DigitalPinType::
GetColumnName (int column)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DigitalPinType::GetColumnName (int column = %d)", column);
    if ((column >= 0) && (column < GetNumColumns ()))
	return EVP_AllColumnName (evp_DefaultColumns[column]);
    return "Unknown";
}

/***********************************************************************
 *                      EVP_DSPPinType class                        *
 ***********************************************************************/

const evp_TSPinTypeData evp_AnalogPinTypeData[] = {
    { EVP_PinVoltage,	"V",	EVp_PIN_VOLTAGE, FALSE},
    { EVP_PinCurrent,	"A",	EVp_PIN_CURRENT, FALSE},
};

EVP_DSPPinType::
EVP_DSPPinType (EVO_PinType &parent) : EVP_BasePinType (parent, ANALOG_PIN)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_DSPPinType::EVP_DSPPinType (EVO_PinType &parent)");
    Direction = INPUT_PIN;
}

EVP_DSPPinType::
EVP_DSPPinType (const EVP_DSPPinType &other, EVO_PinType &parent) : EVP_BasePinType (other, parent)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_DSPPinType::EVP_DSPPinType (const EVP_DSPPinType &other, EVO_PinType &parent)");
    Direction = other.Direction;
}

bool EVP_DSPPinType::
ValidDirection__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::ValidDirection__vtl () = TRUE");
    return TRUE;
}

void EVP_DSPPinType::
SetDirection__vtl (ev_RTLS_pin_direction direction)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_14, 0, "EVP_DSPPinType::SetDirection__vtl (ev_RTLS_pin_direction direction = %s)",
	    EVO_PinType::GetDirectionName (direction));
    Direction = direction;
}

ev_RTLS_pin_direction EVP_DSPPinType::
GetDirection__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetDirection__vtl () = %s", EVO_PinType::GetDirectionName (Direction));
    return Direction;
}

const evp_TSPinTypeData *EVP_DSPPinType::
GetPinTypeData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetPinTypeData__vtl ()");
    return evp_AnalogPinTypeData;
}

int EVP_DSPPinType::
GetNumRowsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetNumRowsI__vtl () = %d", GetNumRows ());
    return GetNumRows ();
}

const char *EVP_DSPPinType::
GetRowNameI__vtl (int row) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetRowNameI__vtl (int row = %d) = %s", row, GetRowName (row));
    return GetRowName (row);
}

int EVP_DSPPinType::
GetNumColumnsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetNumColumnsI__vtl () = %d", GetNumColumns ());
    return GetNumColumns ();
}

const char *EVP_DSPPinType::
GetColumnNameI__vtl (int column) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetColumnNameI__vtl (int column = %d) = %s", column, GetColumnName (column));
    return GetColumnName (column);
}

/***********************************************************************
 *                     EVP_DSPPinType class                        *
 *                     static member functions                         *
 ***********************************************************************/

int EVP_DSPPinType::
GetNumRows ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetNumRows () = %d", EV_DIM (evp_AnalogPinTypeData));
    return EV_DIM (evp_AnalogPinTypeData);
}

const char *EVP_DSPPinType::
GetRowName (int row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetRowName (int row = %d)", row);
    if ((row >= 0) && (row < GetNumRows ()))
	return EVP_AllConstraintName (evp_AnalogPinTypeData[row].Constraint);
    return "Unknown";
}

int EVP_DSPPinType::
GetRowIndex (int all_row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetRowIndex (int all_row = %d)", all_row);
    if ((all_row >= 0) && (all_row < EVO_PinType::GetAllNumRows ())) {
	const evp_TSPinTypeData *dig_data = GetPinTypeDataS ();
	if (dig_data != NULL) {
	    for (int ii = 0; ii < GetNumRows (); ii++) {
		if (all_row == dig_data[ii].Constraint) {
		    return ii;
		}
	    }
	}
    }
    return -1;
}

const evp_TSPinTypeData *EVP_DSPPinType::
GetPinTypeDataS ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetPinTypeDataS ()");
    return evp_AnalogPinTypeData;
}

int EVP_DSPPinType::
GetNumColumns ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetNumColumns () = %d", EV_DIM (evp_DefaultColumns));
    return EV_DIM (evp_DefaultColumns);
}

const char *EVP_DSPPinType::
GetColumnName (int column)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_DSPPinType::GetColumnName (int column = %d)", column);
    if ((column >= 0) && (column < GetNumColumns ()))
	return EVP_AllColumnName (evp_DefaultColumns[column]);
    return "Unknown";
}

/***********************************************************************
 *                      EVP_SerDesPinType class                       *
 ***********************************************************************/

const evp_TSPinTypeData evp_SerDesPinTypeData[] = {
    { EVP_PinVoltage,	"V",	EVp_PIN_VOLTAGE, FALSE},
    { EVP_PinCurrent,	"A",	EVp_PIN_CURRENT, FALSE},
    { EVP_Vswing,	"V",	0, FALSE}, // 0 for obsolete Register field in unison 
    { EVP_Vil,		"V",	EVp_VIL_HSIO, FALSE},
    { EVP_Vih,		"V",	EVp_VIH_HSIO, FALSE},
    { EVP_Vob,		"V",	EVp_VOB, FALSE},
    { EVP_Vod,		"V", 	EVp_VOD, FALSE},
    { EVP_Vcom,		"V",	EVp_VCOM, FALSE},
    { EVP_Vref,		"V",	EVp_VREF_HSIO, FALSE}    
};

EVP_SerDesPinType::
EVP_SerDesPinType (EVO_PinType &parent) : EVP_BasePinType (parent, SERDES_PIN)
{
    Direction = INPUT_PIN;
    Mux = FALSE;
    Coupling = EVP_COUPLING_DC;

    // Setup SyncWord expr
    EVO_PinType *PT = &parent;
    const SharedString *SS = EV_CURTP->GetSharedStringTable().Submit (EV_PIN_TYPE, EVP_SERDES_SYNC_WORD_NAME);
    Expr *expr = new (BASE_SHARED_SHMINFO) Expr (*PT, SS);
    if (expr != NULL) {
	expr->FixType (EXPR_STRING);
	SyncWord = *expr;
	expr->Change (EXPR_K285_ID_STRING);
	expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFAULTED_VALUE));	     	    
    }
    // Setup UTLSyncWord expr
    SS = EV_CURTP->GetSharedStringTable().Submit (EV_PIN_TYPE, "UTLSyncWord");
    expr = new (BASE_SHARED_SHMINFO) Expr (*PT, SS);
    if (expr != NULL) {
	expr->FixType (EXPR_INTEGER);
	UTLSyncWord = *expr;
	char buff[256];
	buff[0] = '\0';
	sprintf (buff, "evSerdesProcessSyncWord(%s.%s)", EV_NS(PT -> GetFullName ()), EVP_SERDES_SYNC_WORD_NAME);
	expr->Change (buff);
	expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFAULTED_VALUE));	     	    
    }
}

EVP_SerDesPinType::
EVP_SerDesPinType (const EVP_SerDesPinType &other, EVO_PinType &parent) : EVP_BasePinType (other, parent)
{
    Direction = other.Direction;
    Mux = other.Mux;
    Coupling = other.Coupling;

    // Setup SyncWord expr
    EVO_PinType *PT = &parent;

    Expr *expr = other.SyncWord.dref ();
    if (expr != NULL) {
	SyncWord = *new (BASE_SHARED_SHMINFO) Expr (*expr, *PT);
    }
    expr = other.UTLSyncWord.dref ();
    if (expr != NULL) {
	UTLSyncWord = *new (BASE_SHARED_SHMINFO) Expr (*expr, *PT);
    }

}

EVP_SerDesPinType::
~EVP_SerDesPinType ()
{
    Expr *expr = SyncWord.dref();
    if (expr != NULL) {
	delete expr;
	SyncWord.SetNull();
    }
    Expr *utl_expr = UTLSyncWord.dref();
    if (utl_expr != NULL) {
	delete utl_expr;
	UTLSyncWord.SetNull();
    }
}

bool EVP_SerDesPinType::
ValidDirection__vtl () const
{
    return TRUE;
}

void EVP_SerDesPinType::
SetDirection__vtl (ev_RTLS_pin_direction direction)
{
    if ((direction == INPUT_PIN) || (direction == OUTPUT_PIN)) {
    	Direction = direction;
    } // if ((direction == INPUT_PIN) || ...)
    else {
	// Give error to the user and do not change the existing Direction setting
	EV_String errorStr;
	errorStr.sprintf ("Invalid direction '%s' used for '%s' PinType '%s'. Valid direction setting for '%s' PinTypes are: '%s', '%s'. Reverting direction back to: '%s'.",
			  EV_NS(EVO_PinType::GetDirectionName (direction)), EV_NS(EVO_PinType::GetPinTypeName (GetType ())), EV_NS(GetParentName ()), EV_NS(EVO_PinType::GetPinTypeName (GetType ())), EV_NS(EVO_PinType::GetDirectionName (INPUT_PIN)), EV_NS(EVO_PinType::GetDirectionName (OUTPUT_PIN)), EV_NS(EVO_PinType::GetDirectionName (Direction)));
	tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errorStr.getString ());
    } // else part of if ((direction == INPUT_PIN) || ...)
} // EVP_SerDesPinType::SetDirection__vtl ()

ev_RTLS_pin_direction EVP_SerDesPinType::
GetDirection__vtl () const
{
    return Direction;
}

bool EVP_SerDesPinType::
ValidCoupling__vtl () const
{
    return TRUE;
}

void EVP_SerDesPinType::
SetCoupling__vtl (EVP_Coupling coupling)
{
    int index = EVO_PinType::GetCouplingIndex (coupling);
    if (index >= 0) { 
	Coupling = coupling;
    }
}

EVP_Coupling EVP_SerDesPinType::
GetCoupling__vtl () const
{
    return Coupling;
}

bool EVP_SerDesPinType::
ValidSyncWord__vtl () const
{
    return TRUE;
}

bool EVP_SerDesPinType::
CheckSyncWord (const char* sword)
{
    // Check that only "1, 0, X" characters are in the syncword
    static const char* valid_char = "10X\'";
    bool result = FALSE;

    if (sword != NULL) {
	result = TRUE;
	int len = strlen(sword);
	for (int ii = 0; ii < len; ii++) {
	    const char* sptr = strchr(valid_char, toupper(sword[ii]));
	    if (sptr == NULL) {
		result = FALSE;
		char buff[BUFSIZ];
		sprintf(buff, "Valid sync word characters are '1', '0', or 'X'.\n    Sync word %s in PinType %s will not be loaded.", sword, EV_NS(GetParentName()));
		tr_error_handler(ERR_CONTINUE, DEVICE_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		break;
	    } // if (sptr == NULL)
	} // for (int ii = 0; ...)
	if ((result == TRUE) && (len > 12)) { // 10 valid SyncWord characters and +2 for quotes on either side
	    result = FALSE;
	    char buff[BUFSIZ];
	    sprintf(buff, "Maximum allowed length of sync word is %d. Detected sync word length of %d.\n    Only the lower %d bits of sync word %s in PinType %s will be loaded.", 10, (len - 2), 10, sword, EV_NS(GetParentName()));
	    tr_error_handler(ERR_CONTINUE, DEVICE_SUPPORT, TR, "ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	} // if ((result == TRUE) && ...)
    } // if (sword != NULL)
    return (result);
} // EVP_SerDesPinType::CheckSyncWord ()

void EVP_SerDesPinType::
SetSyncWord__vtl (const char* sword)
{
   Expr *expr = SyncWord.dref();
   if (expr != NULL) {
       if ((strcmp(sword, EXPR_K285_ID_STRING) == 0) || (sword == NULL) || (sword[0] == '\0')) { 
	   // set syncword to default value
	   expr->Change (EXPR_K285_ID_STRING);  //Change clears SYSTEM_DEFAULTED_VALUE flag
	   expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFAULTED_VALUE));
       
       }
       else {
	   // check if the syncword is valid but Change the expression even if the string is not
	   // correct for a syncword.
	   CheckSyncWord(sword); 	
	   expr->Change(sword);  //Change clears SYSTEM_DEFAULTED_VALUE flag
       }
   }
}

const Expr* EVP_SerDesPinType::
GetSyncWord__vtl () const
{
   return SyncWord.dref();
}

const char* EVP_SerDesPinType::
GetSyncWordString__vtl () const
{
    Expr *expr = SyncWord.dref();
    if (expr != NULL) {
	const char* sword = expr->GetValue(NATURAL_FORMAT);
	if (strcmp(sword, EXPR_K285_ID_STRING) != 0) {
	    sword = expr->GetString();
	}
	return sword;
    }
    return "";
}

const evp_TSPinTypeData *EVP_SerDesPinType::
GetPinTypeData__vtl () const
{
    return evp_SerDesPinTypeData;
}


const evp_CEMapData evp_SerdesCEData[] = {
    { EVP_CE_SerdesSyncWord, EVP_PinVoltage /*ignore*/, SWSYNCKEY, 0, EVP_PTOneTime }
};

int EVP_SerDesPinType::
GetNumCE_vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_SerDesPinType::GetNumCE_vtl ()");
    return EV_DIM(evp_SerdesCEData);
} // EVP_SerDesPinType::GetNumCE_vtl ()

const evp_CEMapData *EVP_SerDesPinType::
GetCEData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_SerDesPinType::GetCEData__vtl ()");
    return evp_SerdesCEData;
} // EVP_SerDesPinType::GetCEData__vtl ()

void EVP_SerDesPinType::
ProcessCellList__vtl ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVP_SerDesPinType::ProcessCellList__vtl ()");
    RemoveCellList (); /* must remove all cell expr's first */
    AddCellList ();
} // EVP_SerDesPinType::ProcessCellList__vtl ()

const char *EVP_SerDesPinType::
GetCellExprString__vtl (const evp_CEMapData &data) const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_SerDesPinType::GetCellExprString__vtl (evp_CEMapData &data)");
    const char *ret = NULL;
    const EVO_PinType *parent = GetParentConst ();
    const char *pt_name = parent -> GetFullName ();
    if ((parent != NULL) && (pt_name != NULL) && (pt_name[0] != '\0')) {
	switch (data.Index) {
	    case EVP_CE_SerdesSyncWord: {
		    char buff[256];
		    buff[0] = '\0';
		    sprintf (buff, "evSerdesProcessSyncWord(%s.%s)", EV_NS(pt_name), EVP_SERDES_SYNC_WORD_NAME);
		    ret = EV_Buffer::Submit (buff);
		}
		break;
	    default:
		break;
	} // switch (data.Index)
    } // if ((parent != NULL) && ...)
    return (ret);
} // EVP_SerDesPinType::GetCellExprString__vtl ()


int EVP_SerDesPinType::
GetNumRowsI__vtl () const
{
    return GetNumRows ();
}

const char *EVP_SerDesPinType::
GetRowNameI__vtl (int row) const
{
    return GetRowName (row);
}

int EVP_SerDesPinType::
GetNumColumnsI__vtl () const
{
    return GetNumColumns ();
}

const char *EVP_SerDesPinType::
GetColumnNameI__vtl (int column) const
{
    return GetColumnName (column);
}

Expr *EVP_SerDesPinType::
GetUTLSyncWordExpr ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "Enter EVP_SerDesPinType::GetUTLSyncWordExpr ()");
    Expr *ee = UTLSyncWord.dref ();
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "Exit  EVP_SerDesPinType::GetUTLSyncWordExpr () = 0x%08x", ee);
    return (ee);
} // EVP_SerDesPinType::GetUTLSyncWordExpr ()

// ---------------------------------------------------------------------------

void  EVP_SerDesPinType::
DebugDump__vtl (FILE *file, unsigned int indent, const char *selector) const
{
    EVP_BasePinType::DebugDump__vtl (file, indent, selector);
    const Expr *ee = UTLSyncWord.dref ();
    if (ee != NULL) {
	fprintf (file, "%sUTLSyncWord = %s\n", EV_NS(Indent (indent+1)), EV_NS(ee -> Id ()));
    } // if (ee != NULL)
} // EVP_SerDesPinType::DebugDump__vtl ()

// ---------------------------------------------------------------------------

ExprValueType ev_SerdesProcessSyncWord ( EXPR_FUNC_ARGS )
{
    ExprValueType final_result = 0;    // default return value
    EXTRACT_EXPR_FUNC_ARGS1( sync_word );
    // Only supported on FX digital
    std::bitset<10> key_bitset, key_mask_bitset;
    key_mask_bitset.set ();
    const char *sync_word_string = sync_word.GetCharPtr ();
    if (sync_word_string != NULL) {
	int length = strlen (sync_word_string);
	int char_index = 0;
	for (int ii = 0; ii < length; ii++, char_index++) {
	    char KeyChar = sync_word_string[length - ii - 1];
	    bool set_bit = false, set_mask_bit = true, skip_bit = false;
	    switch (KeyChar) {
		case '0': set_bit = false; set_mask_bit = false; skip_bit = false; break;
		case '1': set_bit = true;  set_mask_bit = false; skip_bit = false; break;
		case ' ': set_bit = false; set_mask_bit = false; skip_bit = true;  break;
		case 'x':
		case 'X':
		default : set_bit = false; set_mask_bit = true;  skip_bit = false; break;
	    } // switch (KeyChar)
	    if (skip_bit == false) {
		if ((char_index >= 0) && (char_index < 10)) {
		    key_bitset.set (char_index, set_bit);
		    key_mask_bitset.set (char_index, set_mask_bit);
		} // if ((char_index >= 0) && ...)
		else {
		    // Key is larger than 10 character, we care about lower 10 characters only
		    break; // out of for (int ii = 0; ...)
		} // else part of else if ((char_index >= 20) && ...)
	    } // if (skip_bit == false)
	    else {
		char_index--; // skip the white space character
	    } // else part of if (skip_bit == false)
	} // for (int ii = 0; ...)
    } // if (sync_word_string != NULL)
    final_result = (int)((key_bitset.to_ulong () & 0x3FF) | ((key_mask_bitset.to_ulong () & 0x3FF) << 16));
    return (final_result);
}

/***********************************************************************
 *                     EVP_SerDesPinType class                         *
 *                     static member functions                         *
 ***********************************************************************/

int EVP_SerDesPinType::
GetNumRows ()
{
    return EV_DIM (evp_SerDesPinTypeData);
}

const char *EVP_SerDesPinType::
GetRowName (int row)
{
    if ((row >= 0) && (row < GetNumRows ()))
	return EVP_AllConstraintName (evp_SerDesPinTypeData[row].Constraint);
    return "Unknown";
}

int EVP_SerDesPinType::
GetRowIndex (int all_row)
{
    if ((all_row >= 0) && (all_row < EVO_PinType::GetAllNumRows ())) {
	const evp_TSPinTypeData *dig_data = GetPinTypeDataS ();
	if (dig_data != NULL) {
	    for (int ii = 0; ii < GetNumRows (); ii++) {
		if (all_row == dig_data[ii].Constraint) {
		    return ii;
		}
	    }
	}
    }
    return -1;
}

const evp_TSPinTypeData *EVP_SerDesPinType::
GetPinTypeDataS ()
{
    return evp_SerDesPinTypeData;
}

int EVP_SerDesPinType::
GetNumColumns ()
{
    return EV_DIM (evp_DefaultColumns);
}

const char *EVP_SerDesPinType::
GetColumnName (int column)
{
    if ((column >= 0) && (column < GetNumColumns ()))
	return EVP_AllColumnName (evp_DefaultColumns[column]);
    return "Unknown";
}

/***********************************************************************
 *                      EVP_RFPinType class                            *
 ***********************************************************************/

const evp_TSPinTypeData evp_RFPinTypeData[] = {
    { EVP_PowerLevel,	"dBm",	0, FALSE }
};

EVP_RFPinType::EVP_RFPinType(EVO_PinType &parent)
        : EVP_BasePinType(parent, RF_PORT_PIN),
          Direction(INPUT_PIN)
{
}

EVP_RFPinType::EVP_RFPinType(const EVP_RFPinType &other, EVO_PinType &parent)
        : EVP_BasePinType(other, parent),
          Direction(other.Direction)
          
{
}

bool EVP_RFPinType::ValidDirection__vtl() const
{
    return TRUE;
}

void EVP_RFPinType::SetDirection__vtl(ev_RTLS_pin_direction direction)
{
    Direction = direction;
}

ev_RTLS_pin_direction EVP_RFPinType::GetDirection__vtl() const
{
    return Direction;
}

const evp_TSPinTypeData *EVP_RFPinType::GetPinTypeData__vtl() const
{
    return evp_RFPinTypeData;
}

int EVP_RFPinType::GetNumRowsI__vtl() const
{
    return GetNumRows();
}

const char *EVP_RFPinType::GetRowNameI__vtl(int row) const
{
    return GetRowName(row);
}

int EVP_RFPinType::GetNumColumnsI__vtl() const
{
    return GetNumColumns();
}

const char *EVP_RFPinType::GetColumnNameI__vtl(int column) const
{
    return GetColumnName(column);
}

int EVP_RFPinType::GetNumRows()
{
    return EV_DIM(evp_RFPinTypeData);
}

const char *EVP_RFPinType::GetRowName(int row)
{
    if (row >= 0 && row < GetNumRows())
	return EVP_AllConstraintName(evp_RFPinTypeData[row].Constraint);
    return "Unknown";
}

int EVP_RFPinType::GetRowIndex(int all_row)
{
    if (all_row >= 0 && all_row < EVO_PinType::GetAllNumRows()) {
	const evp_TSPinTypeData *data = GetPinTypeDataS();
	if (data) {
	    for (int ii = 0; ii < GetNumRows(); ii++) {
		if (all_row == data[ii].Constraint)
		    return ii;
	    }
	}
    }
    return -1;
}

const evp_TSPinTypeData *EVP_RFPinType::GetPinTypeDataS()
{
    return evp_RFPinTypeData;
}

int EVP_RFPinType::GetNumColumns()
{
    return EV_DIM(evp_DefaultColumns);
}

const char *EVP_RFPinType::GetColumnName(int column)
{
    if (column >= 0 && column < GetNumColumns())
	return EVP_AllColumnName(evp_DefaultColumns[column]);
    return "Unknown";
}

/* ***************************************************************************** */

static const char *EVP_SetupFieldNames[] = {
    "SetupName",		/* EVP_PWR_SEL_NAME */
    "T1",			/* EVP_PWR_T1 */
    "T2",			/* EVP_PWR_T2 */
    "Gain",			/* EVP_PWR_GAIN */
    "Unknown"			/* EVP_PWR_SETUP_MAX */
};

static struct {
    ExprFundementalType Ftype;
    const char *Unit;
} EVP_SetupFieldETypes[] = {
    { EXPR_STRING,		"" },		/* EVP_PWR_SEL_NAME */
    { EXPR_ILLEGAL_TYPE,	"S" },		/* EVP_PWR_T1 */
    { EXPR_ILLEGAL_TYPE,	"S" },		/* EVP_PWR_T2 */
    { EXPR_ANY_REAL,		"" },		/* EVP_PWR_GAIN */
    { EXPR_NONE,		"" }		/* EVP_PWR_SETUP_MAX */
};

static bool EVP_PwrSetupFieldValid[] = {
    TRUE,			/* EVP_PWR_SEL_NAME */
    FALSE,			/* EVP_PWR_T1 */
    TRUE,			/* EVP_PWR_T2 */
    TRUE,			/* EVP_PWR_GAIN */
    FALSE			/* EVP_PWR_SETUP_MAX */
};

static bool EVP_PwrSetupFieldGlobalChange[] = {
    FALSE,			/* EVP_PWR_SEL_NAME */
    FALSE,			/* EVP_PWR_T1 */
    FALSE,			/* EVP_PWR_T2 */
    FALSE,			/* EVP_PWR_GAIN */
    TRUE			/* EVP_PWR_SETUP_MAX */
};

const char *EVP_GetSetupFieldName(EVP_PwrSetupFields field)
{
    if ((field >= 0) && (field < EVP_PWR_SETUP_MAX))
	return EVP_SetupFieldNames[field];
    return "Unknown";
}

static void EVP_SetupFieldEType(ExprType &ET, EVP_PwrSetupFields field)
{
    if ((field >= 0) && (field < EVP_PWR_SETUP_MAX)) {
	if (EVP_SetupFieldETypes[field].Ftype == EXPR_ILLEGAL_TYPE)
	    ET.SetType(EVP_SetupFieldETypes[field].Unit);
	else
	    ET.SetType(EVP_SetupFieldETypes[field].Ftype);
    }
}

static bool EVP_ValidSetupField(EVP_PwrSetupFields field, ev_RTLS_pin_type ptype)
{
    if ((field >= 0) && (field < EVP_PWR_SETUP_MAX)) {
	return EVP_PwrSetupFieldValid[field];
    }
    return FALSE;
}

double ev_GetSafeT1 (double cap, double esr)
{
    double ret = TR_NO_FLOAT;
    if ((cap != TR_NO_FLOAT) && (esr != TR_NO_FLOAT)) {
	ret = cap*esr;
    }
    return ret;
}

double ev_GetSafeT2 (double cap, int numcaps, double gain, double icc, int ptype)
{
    if ((cap != TR_NO_FLOAT) && (numcaps != TR_NO_INT) && (gain != TR_NO_FLOAT)) {
	if (ptype == POWER_PIN)
	    return EVP_VIPinType::GetSafeT2(cap, gain, icc);
    }
    return TR_NO_FLOAT;
}

double ev_GetSafeGain (double cap, int numcaps, int type, double icc, int ptype)
{
    double ret = TR_NO_FLOAT;
    if ((cap != TR_NO_FLOAT) && (numcaps != TR_NO_INT) && (type != TR_NO_INT)) {
	if (ptype == POWER_PIN)
	    return EVP_VIPinType::GetSafeGain(cap, type, icc);
    }
    return ret;
}

//
// Check to see if 
static bool evTestForTmids(const EV_Pgid &pgid, const char **restypes, int ntypes)
{
    if ((pgid.Valid()) && (restypes != NULL) && (ntypes > 0)) {
			/* Cache all the loaded sites */
	ev_SiteIterator Iter(EV_CURTP->GetLoadedSites());
	int Sites[ev_MaxSite];
	int NSites = 0, ii = 0, site = 0;
	for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	    Sites[NSites++] = site;
			/* Walk all the pins, all the channels, and look for our resource types */
	int npins = 0;
	int *pins = pgid.GetPinList(npins);
	UTL_RESOURCE_MANAGER_PORTAL *RM = UTL_RESOURCE_MANAGER_PORTAL::instance();
	for ( ii = 0; ii < npins; ii++) {
	    PackagePin *PP = EV_CURTP -> GetPackagePin(pins[ii]);
	    if (PP != NULL) {
		for (site = 0; site < NSites; site++) {
		    int tch = PP -> GetTC(Sites[site]);
		    if ((tch != NO_TESTER_CHANNEL) && (tch >= 0)) { 
			int hw_type = RM -> GetHardwareType(tch);
			const char *type_name = RM -> GetHardwareTypeName(hw_type);
			for (int zz = 0; zz < ntypes; zz++)
			    if ((type_name != NULL) && (strcmp(type_name, restypes[zz]) == 0))
                                return TRUE;
		    }
		}
	    }
	}
    }
    return FALSE;
}

/* The EVP_PowerPTSetup class is a supporting object to Power PinTypes */

EVP_PowerPTSetup::
EVP_PowerPTSetup (const char *name, int index, const EVP_BasePinType &parent) : BaseSharedObject (), Parent (parent),
	Name (name, BASE_SHARED_SHMINFO), Index (), Fields(), IsDefault(0xFFFFFFF)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_PowerPTSetup::EVP_PowerPTSetup (const char *name, int index, EVP_BasePinType &parent)");
    EVO_PinType *PT = parent.GetParent();
    if ((name != NULL) && (name[0] != '\0') && (PT != NULL)) { /* this object must have a valid unique (to the EVO_PinType) name */
	
	ev_RTLS_pin_type type = parent.GetType();
	char buff[32];
	sprintf(buff, "e%d", type);
	const SharedString *ln = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, buff);
	const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_HPWR_SELECT_STRING);
	const SharedString *name_str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, Name.dref ());
	Expr *expr = new (BASE_SHARED_SHMINFO) Expr (*PT, str, name_str, ln);
	if (expr != NULL) {
	    expr->FixType (EVP_HPWR_SELECT_TYPE);
	    Index = *expr;
	    expr->Jam (index);
	}

   	for (int ii = EVP_PWR_T1; ii < EVP_PWR_SETUP_MAX; ii++) {
	    EVP_PwrSetupFields field = EVP_PwrSetupFields(ii);
	    if (EVP_ValidSetupField(field, type)) {
		str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_GetSetupFieldName(field));
		expr = new (BASE_SHARED_SHMINFO) Expr (*PT, str, name_str, ln);
		if (expr != NULL) {
		    ExprType ET;
		    EVP_SetupFieldEType(ET, field);
	    	    expr->FixType (ET);
	    	    Fields[ii] = *expr;
	    	    expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
	     	    SetIsDefault (field, TRUE);
		}
	    }
	}
    }
}

EVP_PowerPTSetup::
EVP_PowerPTSetup (const EVP_PowerPTSetup &other, const EVP_BasePinType &parent) : BaseSharedObject (other),
	Parent (parent), Name (other.Name, BASE_SHARED_SHMINFO), Index (), Fields(), IsDefault(0xFFFFFF)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_PowerPTSetup::EVP_PowerPTSetup (const EVP_PowerPTSetup &other, EVO_PinType &parent)");
    const char *name = Name.dref ();
    EVO_PinType *PT = parent.GetParent();
    if ((name != NULL) && (name[0] != '\0') && (PT != NULL)) { /* this object must have a valid unique (to the EVO_PinType) name */

	ev_RTLS_pin_type type = parent.GetType();
	char buff[32];
	sprintf(buff, "e%d", type);
	const SharedString *ln = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, buff);
	const SharedString *name_str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, name);

	Expr *expr = other.Index.dref ();
	if (expr != NULL) {
	    const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_HPWR_SELECT_STRING);
	    Index = *new (BASE_SHARED_SHMINFO) Expr (*expr, *PT, str, name_str, ln);
	}

   	for (int ii = EVP_PWR_T1; ii < EVP_PWR_SETUP_MAX; ii++) {
	    EVP_PwrSetupFields field = EVP_PwrSetupFields(ii);
	    if (EVP_ValidSetupField(field, type)) {
		expr = other.Fields[ii].dref ();
		if (expr != NULL) {
		    const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_GetSetupFieldName(field));
	    	    Fields[ii] = *new (BASE_SHARED_SHMINFO) Expr (*expr, *PT, str, name_str, ln);
		}
	    }
	}

    }
}

EVP_PowerPTSetup::
EVP_PowerPTSetup (const EVP_PowerPTSetup &other, const char *new_name, const EVP_BasePinType &parent) : BaseSharedObject (other),
	Parent (parent), Name (new_name, BASE_SHARED_SHMINFO), Index (), Fields(), IsDefault(0xFFFFFF)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_PowerPTSetup::EVP_PowerPTSetup (const EVP_PowerPTSetup &other, EVO_PinType &parent)");
    const char *name = Name.dref ();
    EVO_PinType *PT = parent.GetParent();
    if ((name != NULL) && (name[0] != '\0') && (PT != NULL)) { /* this object must have a valid unique (to the EVO_PinType) name */

	ev_RTLS_pin_type type = parent.GetType();
	char buff[32];
	sprintf(buff, "e%d", type);
	const SharedString *ln = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, buff);
	const SharedString *name_str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, name);

	Expr *expr = other.Index.dref ();
	if (expr != NULL) {
	    const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_HPWR_SELECT_STRING);
	    Index = *new (BASE_SHARED_SHMINFO) Expr (*expr, *PT, str, name_str, ln);
	}

   	for (int ii = EVP_PWR_T1; ii < EVP_PWR_SETUP_MAX; ii++) {
	    EVP_PwrSetupFields field = EVP_PwrSetupFields(ii);
	    if (EVP_ValidSetupField(field, type)) {
		expr = other.Fields[ii].dref ();
		if (expr != NULL) {
		    const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_GetSetupFieldName(field));
	    	    Fields[ii] = *new (BASE_SHARED_SHMINFO) Expr (*expr, *PT, str, name_str, ln);
		}
	    }
	}
    }
}

EVP_PowerPTSetup::
~EVP_PowerPTSetup ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_PowerPTSetup::~EVP_PowerPTSetup ()");
    Expr *expr = Index.dref ();
    if (expr != NULL) {
	delete expr;
	Index.SetNull ();
    }

    for (int ii = EVP_PWR_T1; ii < EVP_PWR_SETUP_MAX; ii++) {
    	expr = Fields[ii].dref();
    	if (expr != NULL) {
	    delete expr;
	    Fields[ii].SetNull ();
	}
    }

    if (!Name.IsNull ()) {
 	Name.free ();
    }
}

const char *EVP_PowerPTSetup::
GetName () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_PowerPTSetup::GetName ()");
    return Name.dref ();
}

bool EVP_PowerPTSetup::
SetIndex (int index)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_14, 0, "EVP_PowerPTSetup::SetIndex (int index)");
    bool ret = FALSE;
    Expr *expr = Index.dref ();
    if (expr != NULL) {
	expr->Jam (index);
	ret = TRUE;
    }
    return ret;
}

int EVP_PowerPTSetup::
GetIndex () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_PowerPTSetup::GetIndex ()");
    int ret = -1;
    Expr *expr = Index.dref ();
    if (expr != NULL) {
	ret = expr->GetIntValue ();
    }
    return ret;
}

static bool ev_InCheckAssignment = FALSE;

bool EVP_PowerPTSetup::
SetField (EVP_PwrSetupFields field, const char *str)
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_14, 0, "EVP_PowerPTSetup::Field (%d, %s)", field, EV_NS(str));
    bool ret = FALSE;
    if ((field > EVP_PWR_SEL_NAME) && (field < EVP_PWR_SETUP_MAX)) {
    	Expr *expr = Fields[field].dref ();
    	if (expr != NULL) {
	    expr->Change (str);
	    if ((str == NULL) || (str[0] == '\0')) {
	    	expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
	    	SetIsDefault (field, TRUE);
	    }
	    else {
	    	SetIsDefault (field, FALSE);
		if (ev_InCheckAssignment == FALSE)
		    CheckAssignments(field);
		ev_InCheckAssignment = FALSE;
	    }

	    // Gate wether this is a global adapter board change or only effects the MCLs
	    if( EVP_PwrSetupFieldGlobalChange[field] ) {
		EV_CURTP->SetChangeFlags (EVG_PIN_TYPE_CHANGE);
	    } else {
		// Use a static variable to prevent recursion into validate repeatedly
		static bool InValidateAlready = FALSE;

		// Call the parent validate (prevent recursive looping)
		const EVP_BasePinType *parent = Parent.dref ();
		if( parent && !InValidateAlready ) {
		    InValidateAlready = TRUE;
		    parent->Validate();
		    InValidateAlready = FALSE;
		}
	    }

	    ret = TRUE;
	}
    }
    return ret;
}

const Expr *EVP_PowerPTSetup::
GetField (EVP_PwrSetupFields field) const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_PowerPTSetup::GetBulkCapTimeConstant (%d)", field);
    if ((field > EVP_PWR_SEL_NAME) && (field < EVP_PWR_SETUP_MAX))
    	return Fields[field].dref ();
    return NULL;
}

void EVP_PowerPTSetup::
SetIsDefault (EVP_PwrSetupFields index, bool def)
{
    if ((index >= 0) && (index < EVP_PWR_SETUP_MAX)) {
	if (def)
	    IsDefault |= (1 << index);
	else
	    IsDefault &= ~(1 << index);
    }
}

void EVP_PowerPTSetup::
SetDefaults(const EVP_PowerPTSetup &safe)
{
    for (int ii = EVP_PWR_T1; ii < EVP_PWR_SETUP_MAX; ii++) {
	EVP_PwrSetupFields field = EVP_PwrSetupFields(ii);
	const Expr *expr = safe.GetField(field);
	if (expr != NULL) {
	    double value = expr->GetValue ();
	    if (value != TR_NO_FLOAT) {
		const char *str = expr->GetValue (ENGINEERING, 0);
		SetField (field, str);
	    }
	}
    }
}

bool EVP_PowerPTSetup::
Validate () const
{
    return TRUE;		// 10/19/2011 - .med. I removed the enforcement of the safe settings for Unison. The HCOVI driver is dealing with
				// the condition of protecting the user if they do not program this field. The VI PinType was using that to protect
				// the user. Under ERT 133787 we folded the VI and POWER pin types together but I kept the POWER pin type so I had
				// to remove this validation.
}

void EVP_PowerPTSetup::
RenameExprStrings (const char *old_name, const char *new_name)
{
    if ((old_name != NULL) && (old_name[0] != '\0') && (new_name != NULL) && (new_name[0] != '\0')) {
    	for (int ii = EVP_PWR_SEL_NAME; ii <= EVP_PWR_GAIN; ii++) {
	    EVP_PwrSetupFields field = EVP_PwrSetupFields(ii);
    	    Expr *expr = (ii == EVP_PWR_SEL_NAME) ? Index.dref() : Fields[field].dref();
	    if (expr != NULL) {
		int ren_count = expr->RenameParameter(old_name, new_name);
	    	TR_DEBUG2 (DEVICE_SUPPORT, BIT_7, FALSE,
		    "EVP_PowerPTSetup::RenameExprStrings (): "
		    "renamed expressions for %s = %d",
		    expr->GetName (), ren_count);
	    }
	}
    }
}

void EVP_PowerPTSetup::
CheckAssignments(EVP_PwrSetupFields field)
{
    EVP_BasePowerPinType *parent = (EVP_BasePowerPinType *)Parent.dref ();
    int index = GetIndex();
    if ((parent != NULL) && (index > 0)) {
	ev_InCheckAssignment = TRUE;
	parent -> CheckSetup(index, field);
	ev_InCheckAssignment = FALSE;
    }
}

void EVP_PowerPTSetup::
Print (FILE *file, int indent) const
{
    fprintf (file, "%sDump of EVP_PowerPTSetup index %d (%s): %s\n", EV_NS(Indent (indent)), GetIndex (),
	    EV_NS(Index.dref () != NULL ? Index.dref ()->GetName () : "NULL"), EV_NS(GetName ()));

    for (int ii = EVP_PWR_T1; ii <= EVP_PWR_GAIN; ii++) {
	EVP_PwrSetupFields field = EVP_PwrSetupFields(ii);
    	const Expr *expr = GetField(field);
    	fprintf (file, "%s%s: %s\n", EV_NS(Indent (indent)), EVP_GetSetupFieldName(field), expr -> Id());
    }
}

/* ***************************************************************************** */

static struct {
    const EVP_CellExprMap Map;
    const EVP_PwrSetupFields PF;
} evp_PowerSelectData[] = {
    { EVP_CE_T1,   EVP_PWR_T1 },
    { EVP_CE_T2,   EVP_PWR_T2 },
    { EVP_CE_Gain, EVP_PWR_GAIN }
};

static const char *EVP_PwrFieldNames[] = {
    "Capacitance",	/* EVP_PWR_CAP */
    "NumBulkCaps",	/* EVP_PWR_NUM_CAP */
    "EsrPerBulkCap",	/* EVP_PWR_CAP_ESR */
    "SupplyType",	/* EVP_PWR_STYPE */
    "SetupSelection",	/* EVP_PWR_SELECT */
    "Unknown"		/* EVP_PWR_FIELD_MAX */
};

static struct {
    ExprFundementalType Ftype;
    const char *Unit;
} EVP_PwrFieldTypes[] = {
    { EXPR_ILLEGAL_TYPE, 	"F" },		/* EVP_PWR_CAP */
    { EXPR_INTEGER, 		"" },		/* EVP_PWR_NUM_CAP */
    { EXPR_ILLEGAL_TYPE, 	"Ohm" },	/* EVP_PWR_CAP_ESR */
    { EXPR_NONE, 		"" },		/* EVP_PWR_STYPE */
    { EXPR_INTEGER, 		"" },		/* EVP_PWR_SELECT */
    { EXPR_NONE, 		"" }
};

static bool EVP_ValidNormPwrFields[] = {
    FALSE,		/* EVP_PWR_CAP */
    FALSE,		/* EVP_PWR_NUM_CAP */
    FALSE,		/* EVP_PWR_CAP_ESR */
    TRUE,		/* EVP_PWR_STYPE */
    TRUE,		/* EVP_PWR_SELECT */
    FALSE
};

static bool EVP_PwrFieldsGlobalChange[] = {
    TRUE,		/* EVP_PWR_CAP */
    TRUE,		/* EVP_PWR_NUM_CAP */
    TRUE,		/* EVP_PWR_CAP_ESR */
    TRUE,		/* EVP_PWR_STYPE */
    FALSE,		/* EVP_PWR_SELECT */
    TRUE
};

static struct {
    ev_RTLS_pin_type ptype;
    const char *type_str;
} EVP_PwrSupplyETypes[] = {
    {	POWER_PIN,		"PowerType:"		},
};

static const char *EVP_GetPwrFieldName(EVP_PwrPTFields field)
{
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX))
	return EVP_PwrFieldNames[field];
    return "Unknown";
}

static const char *EVP_UTLPwrFieldNames[] = {
    "AbsLoadComp",	// EVP_UTL_PWR_ABS_LOAD_COMP, 
    "AbsIccMax",	// EVP_UTL_PWR_ABS_ICC_MAX,
    "VccMin",		// EVP_UTL_PWR_VCC_MIN,
    "VccMax",		// EVP_UTL_PWR_VCC_MAX, 
    "ActiveTimeConst",	// EVP_UTL_PWR_TIME_CONST,
    "ActiveGain",	// EVP_UTL_PWR_GAIN,
    "Unknown",		// EVP_UTL_PWR_FIELD_MAX
};

static struct {
    ExprFundementalType Ftype;
    const char *Unit;
} EVP_UTLPwrFieldTypes[] = {
    { EXPR_ILLEGAL_TYPE, 	"F" },		/* EVP_UTL_PWR_ABS_LOAD_COMP */
    { EXPR_ILLEGAL_TYPE, 	"A" },		/* EVP_UTL_PWR_ABS_ICC_MAX */
    { EXPR_ILLEGAL_TYPE, 	"V" },		/* EVP_UTL_PWR_VCC_MIN */
    { EXPR_ILLEGAL_TYPE, 	"V" },		/* EVP_UTL_PWR_VCC_MAX */
    { EXPR_ILLEGAL_TYPE, 	"S" },		/* EVP_UTL_PWR_TIME_CONST */
    { EXPR_ANY_REAL, 		"" },		/* EVP_UTL_PWR_GAIN */
    { EXPR_NONE, 		"" }
};

static const char *EVP_GetUTLPwrFieldName(EVP_UTLPwrFields field)
{
    if ((field >= 0) && (field < EVP_UTL_PWR_FIELD_MAX))
	return EVP_UTLPwrFieldNames[field];
    return "Unknown";
}

static void EVP_StuffUTLPwrFieldEType(ExprType &ET, EVP_UTLPwrFields field)
{
    if ((field >= 0) && (field < EVP_UTL_PWR_FIELD_MAX)) {
	if (EVP_UTLPwrFieldTypes[field].Ftype == EXPR_ILLEGAL_TYPE)
	    ET.SetType(EVP_UTLPwrFieldTypes[field].Unit);
	else
	    ET.SetType(EVP_UTLPwrFieldTypes[field].Ftype);
    }
}

static void EVP_StuffPwrFieldEType(ExprType &ET, EVP_PwrPTFields field, ev_RTLS_pin_type ptype)
{
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX)) {
	if (field == EVP_PWR_STYPE) {
	    for (int ii = 0; ii < EV_DIM(EVP_PwrSupplyETypes); ii++) {
		if (EVP_PwrSupplyETypes[ii].ptype == ptype) {
		    ET.SetType(EVP_PwrSupplyETypes[ii].type_str);
		    return;
		}
	    }
	}
	else {
	    if (EVP_PwrFieldTypes[field].Ftype == EXPR_ILLEGAL_TYPE)
		ET.SetType(EVP_PwrFieldTypes[field].Unit);
	    else
		ET.SetType(EVP_PwrFieldTypes[field].Ftype);
	}
    }
}

static const char *EVP_GetPwrEnumType(ev_RTLS_pin_type ptype)
{
    for (int ii = 0; ii < EV_DIM(EVP_PwrSupplyETypes); ii++)
	if (EVP_PwrSupplyETypes[ii].ptype == ptype)
	    return EVP_PwrSupplyETypes[ii].type_str;
    return NULL;
}

static bool EVP_IsValidPwrField(EVP_PwrPTFields field, ev_RTLS_pin_type ptype)
{
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX)) {
    	return EVP_ValidNormPwrFields[field];
    }
    return FALSE;
}

/* ***************************************************************************** */

EVP_BasePowerPinType::
EVP_BasePowerPinType (EVO_PinType &parent, ev_RTLS_pin_type type) : EVP_BasePinType(parent, type),
	PwrFields(), SetupArray(BASE_SHARED_SHMINFO), DefFlags(0xFFFFFF), UTLPwrFields()
{
    char buff[32];
    sprintf(buff, "e%d", type);
    const SharedString *ln = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, buff);
    int ii = 0;
    for (ii = 0; ii < EVP_PWR_FIELD_MAX; ii++) {
	EVP_PwrPTFields field = EVP_PwrPTFields(ii);
	if (EVP_IsValidPwrField(field, type)) {
    	    const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_GetPwrFieldName(field));
    	    Expr *expr = new (BASE_SHARED_SHMINFO) Expr(parent, str, ln);
    	    if (expr != NULL) {
		ExprType ET;
		EVP_StuffPwrFieldEType(ET, field, type);
		expr->FixType (ET);
		PwrFields[ii] = *expr;
		expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
		SetDefaultFlag (field, TRUE);
	    }
	}
    }
    for (ii = 0; ii < EVP_UTL_PWR_FIELD_MAX; ii++) {
	EVP_UTLPwrFields field = EVP_UTLPwrFields(ii);
    	const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_GetUTLPwrFieldName(field));
    	Expr *expr = new (BASE_SHARED_SHMINFO) Expr(parent, str, ln);
    	if (expr != NULL) {
	    ExprType ET;
	    EVP_StuffUTLPwrFieldEType(ET, field);
	    expr->FixType (ET);
	    UTLPwrFields[ii] = *expr;
	    expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
	    SetDefaultFlag (field, TRUE);
	}
    }
    AddSetupSafe ();
    InitializeSafe ();
    DefaultPwrField(EVP_PWR_SELECT, GetSetupSelectorName(0));
}

EVP_BasePowerPinType::
EVP_BasePowerPinType (const EVP_BasePowerPinType &other, EVO_PinType &parent) : EVP_BasePinType(parent, other.Type),
	PwrFields(), SetupArray(BASE_SHARED_SHMINFO), DefFlags(0xFFFFFF), UTLPwrFields()
{
    ev_RTLS_pin_type type = other.GetType();
    char buff[32];
    sprintf(buff, "e%d", type);
    const SharedString *ln = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, buff);
    int ii = 0;
    for (ii = 0; ii < EVP_PWR_FIELD_MAX; ii++) {
	EVP_PwrPTFields field = EVP_PwrPTFields(ii);
	const Expr *oee = other.PwrFields[ii].dref ();
	if ((oee != NULL) && EVP_IsValidPwrField(field, type)) {
    	    const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_GetPwrFieldName(field));
    	    Expr *expr = new (BASE_SHARED_SHMINFO) Expr(*oee, parent, str, ln);
    	    if (expr != NULL) {
		PwrFields[ii] = *expr;
		SetDefaultFlag (field, (expr -> GetStatusFlag() & SYSTEM_DEFAULTED_VALUE) ? TRUE : FALSE);
	    }
	}
    }
    for (ii = 0; ii < EVP_UTL_PWR_FIELD_MAX; ii++) {
	EVP_UTLPwrFields field = EVP_UTLPwrFields(ii);
    	const SharedString *str = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, EVP_GetUTLPwrFieldName(field));
    	Expr *expr = new (BASE_SHARED_SHMINFO) Expr(parent, str, ln);
    	if (expr != NULL) {
	    ExprType ET;
	    EVP_StuffUTLPwrFieldEType(ET, field);
	    expr->FixType (ET);
	    UTLPwrFields[ii] = *expr;
	    expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
	    SetDefaultFlag (field, TRUE);
	}
    }

    AddSetupSafe ();
    InitializeSafe ();
    int num_setups = other.GetNumSetup ();
    for (int ii = 1; ii < num_setups; ii++) {
	EVP_PowerPTSetup *setup = other.SetupArray[ii].dref ();
	if (setup != NULL)
	    SetupArray[ii] = *new (BASE_SHARED_SHMINFO) EVP_PowerPTSetup (*setup, *this);
    }
}

EVP_BasePowerPinType::
~EVP_BasePowerPinType ()
{
    int ii = 0;
    for (ii = 0; ii < EVP_PWR_FIELD_MAX; ii++) {
    	Expr *expr = PwrFields[ii].dref ();
    	if (expr != NULL) {
	    delete expr;
	    PwrFields[ii].SetNull ();
    	}
    }

    int num_setups = GetNumSetup ();
    for (ii = 0; ii < num_setups; ii++) {
	EVP_PowerPTSetup *setup = SetupArray[ii].dref ();
	if (setup != NULL) {
	    delete setup;
	    SetupArray[ii].Zap ();
	}
    }

    for (ii = 0; ii < EVP_UTL_PWR_FIELD_MAX; ii++) {
    	Expr *expr = UTLPwrFields[ii].dref ();
    	if (expr != NULL) {
	    delete expr;
	    UTLPwrFields[ii].SetNull ();
    	}
    }
}

bool EVP_BasePowerPinType::
SetPwrField (EVP_PwrPTFields field, const char *str)
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_14, 0, "EVP_BasePowerPinType::SetPwrField (%d, %s)", field, EV_NS(str));
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX)) {
    	Expr *expr = PwrFields[field].dref ();
    	if (expr != NULL) {
	    expr->Change (str);
	    if ((str == NULL) || (str[0] == '\0')) {
	    	expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
	    	SetDefaultFlag (field, TRUE);
	    }
	    else 
	    	SetDefaultFlag (field, FALSE);

	    // Gate wether this is a global adapter board change or only effects the MCLs
	    if( EVP_PwrFieldsGlobalChange[field] ) {
		EV_CURTP->SetChangeFlags (EVG_PIN_TYPE_CHANGE);
	    } else {
		Validate();
	    }

	    return TRUE;
    	}
    }
    return FALSE;
}

bool EVP_BasePowerPinType::
DefaultPwrField (EVP_PwrPTFields field, const char *str)
{
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX)) {
    	Expr *expr = PwrFields[field].dref ();
    	if (expr != NULL) {
	    expr->Change (str);
	    expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
	    SetDefaultFlag (field, FALSE);
			EV_CURTP->SetChangeFlags (EVG_PIN_TYPE_CHANGE);
	    return TRUE;
    	}
    }
    return FALSE;
}

const Expr *EVP_BasePowerPinType::
GetPwrField(EVP_PwrPTFields field) const
{
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX))
	return PwrFields[field].dref();
    return NULL;
}

Expr *EVP_BasePowerPinType::
GetPwrField(EVP_PwrPTFields field)
{
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX))
	return PwrFields[field].dref();
    return NULL;
}

bool EVP_BasePowerPinType::
SetSetupSelection (int index)
{
    if ((index >= 0) && (index < GetNumSetup ())) {
	char str[128];
	sprintf(str, "%d", index);
	return SetPwrField(EVP_PWR_SELECT, str);
    }
    return FALSE;
}

int EVP_BasePowerPinType::
GetSetupSelectionValue () const
{
    const Expr *expr = GetPwrField(EVP_PWR_SELECT);
    if (expr != NULL)
	return expr -> GetIntValue();
    return 0;
}

int EVP_BasePowerPinType::
GetNumSetup () const
{
    return SetupArray.LargestDefined() + 1;
}

#define EVP_PWR_SETUP_PREFIX "_PowerSetup_"
const char *EVP_BasePowerPinType::
GenerateSetupName()
{
    char name[128];
    int nsetups = GetNumSetup ();
    for (int cnt = 1; cnt < 10000; cnt++) {
	sprintf (name, "%s%d", EVP_PWR_SETUP_PREFIX, cnt);
	int ii = 0;
	for (ii = 0; ii < nsetups; ii++) {
	    if (!strcmp (name, GetSetupName (ii))) {
		/* Name already exists */
		break;
	    }
	}
	if (ii >= nsetups)
	    return EV_Buffer::Submit (name);
    }
    return NULL;
}

bool EVP_BasePowerPinType::
AddSetup (const char *name, int index)
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_15, 0, "EVP_BasePowerPinType::AddSetup (%s, %d)", EV_NS(name), index);
    bool ret = FALSE;
    if ((index >= 0) && (index <= GetNumSetup ()) && (index != EVP_HPWR_SAFE_INDEX)) {
	if ((name == NULL) || (name[0] == '\0')) {
	    name = GenerateSetupName ();
	    if (name == NULL) {
		char buff[512];
		sprintf (buff, "Power PinType Setup rows must be named.\nAn acceptable default could not be generated.\nPlease re-create the Setup row with a valid, unique name.");
		tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
			"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		return ret;
	    }
	}
	int ii = 0;
	/* Make sure a row with this name doesn't already exist */
	EVO_PinType *parent = GetParent ();
	for (; ii < GetNumSetup (); ii++) {
	    if (!strcmp (name, GetSetupName (ii))) {
		char buff[512];
		sprintf (buff, "Power PinType Setup row name, %s, already exists at index %d for PinType %s.\nNew row has not been added.",
		EV_NS(name), ii, (parent != NULL) ? EV_NS(parent->GetFullName ()) : "<nil>");
		tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
			"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		break;
	    }
	}
	if ((ii == GetNumSetup ()) && (parent != NULL)) {
	    if (index < GetNumSetup ()) {
		SetupArray.Skootch (index);
		/* Now that a new slot has been opened up reset the setup indexes beyond it */
		for (int aa = index + 1; aa < GetNumSetup (); aa++) {
		    EVP_PowerPTSetup *setup = SetupArray[aa].dref ();
		    if (setup != NULL) {
			setup->SetIndex (aa);
		    }
		}
	    }
	    EVP_PowerPTSetup *setup = new (BASE_SHARED_SHMINFO) EVP_PowerPTSetup (name, index, *this);
	    SetupArray[index] = *setup;
	    EVP_PowerPTSetup *safe = SetupArray[EVP_HPWR_SAFE_INDEX].dref();
	    if ((safe != NULL) && (setup != NULL))
	    	setup -> SetDefaults(*safe);

	    // 20050914 - EvB - Pretty sure we don't need this and it causes a lot of unnecessary updates
	    // EV_CURTP->SetChangeFlags (EVG_PIN_TYPE_CHANGE);

	    ret = TRUE;
	    ProcessCellList ();
	}
    }
    else if ((index < 0) || (index > GetNumSetup ())) {
	char buff[512];
	sprintf (buff, "%s : Power PinType Setup row index, %d, out of range: Min 0 / Max %d.\nNew row has not been added.",
		GetParentName(), index, GetNumSetup ());
	tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
		"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
    }
    else if (index == EVP_HPWR_SAFE_INDEX) {
	char buff[512];
	sprintf (buff, "%s : Power PinType Setup row index, %d, is reserved for %s.\nNew row has not been added.",
		GetParentName(), index, EVP_HPWR_SAFE_STRING);
	tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
		"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
    }
    return ret;
}

bool EVP_BasePowerPinType::
AddSetupSafe ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVP_BasePowerPinType::AddSetupSafe ()");
    bool ret = FALSE;
    EVO_PinType *parent = GetParent ();
    /* AddSetupSafe should only be called from the constructor before any other rows are created */
    if ((GetNumSetup () == 0) && (parent != NULL)) {
	SetupArray[EVP_HPWR_SAFE_INDEX] = *new (BASE_SHARED_SHMINFO)
	    EVP_PowerPTSetup (EVP_HPWR_SAFE_STRING, EVP_HPWR_SAFE_INDEX, *this);
	ret = TRUE;
	ProcessCellList ();
    }
    else if (GetNumSetup () > 0) {
	char buff[512];
	sprintf (buff, "Power PinType trying to add Setup row %d (%s),\nhowever, a Setup row already exists at index %d.",
		EVP_HPWR_SAFE_INDEX, EVP_HPWR_SAFE_STRING, EVP_HPWR_SAFE_INDEX);
	tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
		"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
    }
    return ret;
}

bool EVP_BasePowerPinType::
RenameSetup (const char *name, int index)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVP_BasePowerPinType::RenameSetup (const char *name, int index)");
    bool ret = FALSE;
    if ((index >= 0) && (index < GetNumSetup ()) && (index != EVP_HPWR_SAFE_INDEX) && (name != NULL) && (name[0] != '\0')) {
	int ii = 0;
	/* Make sure a row with this name doesn't already exist */
	EVO_PinType *parent = GetParent ();
	for (; ii < GetNumSetup (); ii++) {
	    if (!strcmp (name, GetSetupName (ii))) {
		char buff[512];
		sprintf (buff, "Power PinType Setup row name, %s, already exists at index %d for PinType %s.\nCould not rename Setup row.",
			EV_NS(name), ii, (parent != NULL) ? EV_NS(parent->GetFullName ()) : "<nil>");
		tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
			"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
		return ret;
	    }
	}
	if (parent != NULL) {
	    EVP_PowerPTSetup *setup = SetupArray[index].dref ();
	    if (setup != NULL) {
		SetupArray[index] = *new (BASE_SHARED_SHMINFO) EVP_PowerPTSetup (*setup, name, *this);
		const char *old_name = setup->GetName ();
		setup->RenameExprStrings (old_name, name);
		ret = TRUE;
		ProcessCellList ();
		delete setup;
	    }
	}
    }
    else if ((index == GetNumSetup ()) && (name != NULL) && (strlen(name) > 0))
	ret = AddSetup(name, index);
    else if ((index < 0) || (index >= GetNumSetup ())) {
	char buff[512];
	sprintf (buff, "High Power PinType Setup row index, %d, does not exist.\nCould not rename Setup row.", index);
	tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
		"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
    }
    else if (index == EVP_HPWR_SAFE_INDEX) {
	char buff[512];
	sprintf (buff, "Power PinType Setup row index, %d, is reserved for %s.\nCould not rename Setup row.",
		index, EVP_HPWR_SAFE_STRING);
	tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
		"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
    }
    else if ((name == NULL) || (name[0] == '\0')) {
	char buff[512];
	sprintf (buff, "Power PinType Setup rows must be named.\nPlease rename the Setup row with a valid, unique name.");
	tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
		"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
    }
    return ret;
}

bool EVP_BasePowerPinType::
DelSetup (int index)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVP_BasePowerPinType::DelSetup (int index)");
    bool ret = FALSE;
    EVO_PinType *parent = GetParent ();
    if ((index >= 0) && (index < GetNumSetup ()) && (index != EVP_HPWR_SAFE_INDEX) && (parent != NULL)) {
	EVP_PowerPTSetup *old_setup = SetupArray[index].dref ();
	if (old_setup != NULL) {
	    delete old_setup;
	    SetupArray[index].SetNull ();
	}
	int sel_val = GetSetupSelectionValue();
	SetupArray.Squeeze (index);
	/* Update the index on each setup after the deleted setup */
	for (int aa = index; aa < GetNumSetup (); aa++) {
	    EVP_PowerPTSetup *setup = SetupArray[aa].dref ();
	    if (setup != NULL) {
		setup->SetIndex (aa);
	    }
	}
	int new_sel = GetSetupSelectionValue();
	if (new_sel >= GetNumSetup())
	    SetSetupSelection (EVP_HPWR_SAFE_INDEX); /* must have deleted the selected setup */
	else if (new_sel == sel_val)			/* must have been entered using integer value */
	    SetSetupSelection((sel_val > 0) ? sel_val - 1 : 0);
	ret = TRUE;
	ProcessCellList ();
    }
    return ret;
}

bool EVP_BasePowerPinType::
SaveSetup (int index) const
{
    if ((index == EVP_HPWR_SAFE_INDEX) || (index < 0) || (index >= GetNumSetup()))
	return FALSE;
    return TRUE;
}

bool EVP_BasePowerPinType::
InitializeSafe ()
{
    SetVPtr (GetType());
    return InitializeSafe__vtl();
}

bool EVP_BasePowerPinType::
InitializeSafe__vtl ()
{
    return FALSE;
}

void EVP_BasePowerPinType::
CheckSetup (int index, EVP_PwrSetupFields field)
{
    SetVPtr (GetType());
    CheckSetup__vtl(index, field);
}

void EVP_BasePowerPinType::
CheckSetup__vtl (int, EVP_PwrSetupFields)
{
}

const char *EVP_BasePowerPinType::
GetSetupName (int index) const
{
    if ((index >= 0) && (index < GetNumSetup())) {
    	EVP_PowerPTSetup *setup = SetupArray[index].dref ();
    	if (setup != NULL) {
	    return setup->GetName ();
	}
    }
    return "";
}

const char *EVP_BasePowerPinType::
GetSetupSelectorName (int index) const
{
    char buff[512];
    EVO_PinType *PT = GetParent();
    const char *name = GetSetupName(index);
    if ((PT != NULL) && (name != NULL)) {
	sprintf(buff, "%s.%s.%s.e%d", PT -> GetFullName(), EVP_HPWR_SELECT_STRING, name, GetType());
	return EV_Buffer::Submit(buff);
    }
    return "";
}

bool EVP_BasePowerPinType::
SetSetupField (EVP_PwrSetupFields field, int index, const char *str)
{
    if ((index >= 0) && (index < GetNumSetup())) {
    	EVP_PowerPTSetup *setup = SetupArray[index].dref ();
   	if (setup != NULL)
	    return setup -> SetField(field, str); 
    }
    return FALSE;
}

const Expr *EVP_BasePowerPinType::
GetSetupField(EVP_PwrSetupFields field, int index) const
{
    if ((index >= 0) && (index < GetNumSetup())) {
    	const EVP_PowerPTSetup *setup = SetupArray[index].dref ();
   	if (setup != NULL)
	    return setup -> GetField(field); 
    }
    return NULL;
}

void EVP_BasePowerPinType::
SetDefaultFlag(EVP_PwrPTFields field, bool def)
{
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX)) {
	if (def)
	   DefFlags |= (1 << field);
	else
	   DefFlags &= ~(1 << field);
    }
}

void EVP_BasePowerPinType::
SetDefaultFlag(EVP_UTLPwrFields field, bool def)
{
    if ((field >= 0) && (field < EVP_UTL_PWR_FIELD_MAX)) {
	if (def)
	   DefFlags |= (1 << (field + +EVP_PWR_FIELD_MAX));
	else
	   DefFlags &= ~(1 << (field + +EVP_PWR_FIELD_MAX));
    }
}

bool EVP_BasePowerPinType::
GetDefaultFlag(EVP_PwrPTFields field) const
{
    if ((field >= 0) && (field < EVP_PWR_FIELD_MAX) && (DefFlags & (1 << field)))
	return TRUE;
    return FALSE;
}

bool EVP_BasePowerPinType::
GetDefaultFlag(EVP_UTLPwrFields field) const
{
    if ((field >= 0) && (field < EVP_UTL_PWR_FIELD_MAX) && (DefFlags & (1 << (field + +EVP_PWR_FIELD_MAX))))
	return TRUE;
    return FALSE;
}


bool EVP_BasePowerPinType::
ValidField(EVP_PwrPTFields field) const
{
    return EVP_IsValidPwrField(field, (this != NULL) ? GetType() : POWER_PIN);
}

int EVP_BasePowerPinType::
GetNumFieldValues (EVP_PwrPTFields field) const
{
    SetVPtr(GetType());
    return GetNumFieldValues__vtl(field);
}

int EVP_BasePowerPinType::
GetNumFieldValues__vtl (EVP_PwrPTFields) const
{
    return 0;
}

const char *EVP_BasePowerPinType::
GetFieldValue (EVP_PwrPTFields field, int which) const
{
    SetVPtr(GetType());
    return GetFieldValue__vtl(field, which);
}

const char *EVP_BasePowerPinType::
GetFieldValue__vtl (EVP_PwrPTFields, int) const
{
    return "";
}

bool EVP_BasePowerPinType::
ValidField(EVP_PwrSetupFields field) const
{
    return EVP_ValidSetupField(field, (this != NULL) ? GetType() : POWER_PIN);
}

int EVP_BasePowerPinType::
GetNumFieldValues (EVP_PwrSetupFields field) const
{
    SetVPtr(GetType());
    return GetNumFieldValues__vtl(field);
}

int EVP_BasePowerPinType::
GetNumFieldValues__vtl (EVP_PwrSetupFields) const
{
    return 0;
}

const char *EVP_BasePowerPinType::
GetFieldValue (EVP_PwrSetupFields field, int which) const
{
    SetVPtr(GetType());
    return GetFieldValue__vtl(field, which);
}

const char *EVP_BasePowerPinType::
GetFieldValue__vtl (EVP_PwrSetupFields, int) const
{
    return "";
}

bool EVP_BasePowerPinType::
NeedToValidate__vtl() const
{
    return FALSE;
}

bool EVP_BasePowerPinType::
Validate__vtl () const
{
    if (NeedToValidate__vtl() == FALSE)
	return TRUE;		/* Conditionally execute the checks based on pin usage */
    bool ret = TRUE;
    int ii = 0;
    for (ii = 0; ii < EVP_PWR_FIELD_MAX; ii++) {
	EVP_PwrPTFields field = EVP_PwrPTFields(ii);
	if (EVP_IsValidPwrField(field, GetType())) {
	    const Expr *expr = GetPwrField(field);
	    if ((expr == NULL) || GetDefaultFlag(field) || (expr -> GetValue() == TR_NO_FLOAT)) {
		ret = FALSE;
		char buff[512];
		sprintf (buff, "Power PinType %s is invalid.\n%s value is NULL or invalid.",
			EV_NS(GetParentName ()), EVP_GetPwrFieldName(field));
		tr_error_handler (ERR_ADVISORY, DEVICE_SUPPORT, TR, 
			"ERROR_1_STR", 0, __FILE__, __LINE__, buff);
	    }
	}
    }
    if (ret) {
	for (ii = 0; ii < GetNumSetup (); ii++) {
	    const EVP_PowerPTSetup *setup = SetupArray[ii].dref ();
	    if ((setup != NULL) && (setup -> Validate() == FALSE))
		ret = FALSE;
	}
    }
    if (ret)
	((EVP_BasePowerPinType *)this) -> ProcessCellList();	/* Need this to add power setups to CellList */
    return ret;
}


void EVP_BasePowerPinType::
RenameExprStrings__vtl (const char *old_name, const char *new_name)
{
    int ii = 0;
    for (ii = 0; ii < EVP_PWR_FIELD_MAX; ii++) {
	EVP_PwrPTFields field = EVP_PwrPTFields(ii);
	if (EVP_IsValidPwrField(field, GetType())) {
	    Expr *expr = GetPwrField(field);
	    if (expr != NULL)
		expr -> RenameParameter(old_name, new_name);
	}
    }
    for (ii = 0; ii < GetNumSetup (); ii++) {
	EVP_PowerPTSetup *setup = SetupArray[ii].dref ();
	if (setup != NULL)
	    setup -> RenameExprStrings(old_name, new_name);
    }
}

bool EVP_BasePowerPinType::
BuildRefString(char *buff, EVO_PinType *pt, int row, int col)
{
    if (pt -> GetIsDefault(row, col) == FALSE) {
	Expr *ee1 = pt -> GetDataExpr(row, col);
	if (ee1 != NULL) {
	    sprintf(buff, "%s", ee1 -> GetName());
	    return true;
	}
    }
    buff[0] = '\0';
    return false;
}

bool EVP_BasePowerPinType::
BuildAbsString(char *buff, EVO_PinType *pt, int row)
{
    if ((pt -> GetIsDefault(row, EVP_ColumnMin) == FALSE) && (pt -> GetIsDefault(row, EVP_ColumnMax) == FALSE)) {		// both defined
	Expr *ee1 = pt -> GetDataExpr(row, EVP_ColumnMin);
	Expr *ee2 = pt -> GetDataExpr(row, EVP_ColumnMax);
	if ((ee1 != NULL) && (ee2 != NULL)) {
	    sprintf(buff, "max(fabs(%s),fabs(%s))", ee1 -> GetName(), ee2 -> GetName());
	    return true;
	}
    }
    else if ((pt -> GetIsDefault(row, EVP_ColumnMin) == TRUE) && (pt -> GetIsDefault(row, EVP_ColumnMax) == FALSE)) {	// max defined only
	Expr *ee2 = pt -> GetDataExpr(row, EVP_ColumnMax);
	if (ee2 != NULL) {
	    sprintf(buff, "fabs(%s)", ee2 -> GetName());
	    return true;
	}
    }
    else if ((pt -> GetIsDefault(row, EVP_ColumnMin) == FALSE) && (pt -> GetIsDefault(row, EVP_ColumnMax) == TRUE)) {	// min defined only
	Expr *ee1 = pt -> GetDataExpr(row, EVP_ColumnMin);
	if (ee1 != NULL) {
	    sprintf(buff, "fabs(%s)", ee1 -> GetName());
	    return true;
	}
    }
    buff[0] = '\0';
    return false;
}

Expr *EVP_BasePowerPinType::
GetUTLPowerExpr(EVP_UTLPwrFields field)
{
    if ((field >= 0) && (field < EVP_UTL_PWR_FIELD_MAX))
	return UTLPwrFields[field].dref();
    return NULL;
}

const Expr *EVP_BasePowerPinType::
GetUTLPowerExpr(EVP_UTLPwrFields field) const
{
    if ((field >= 0) && (field < EVP_UTL_PWR_FIELD_MAX))
	return UTLPwrFields[field].dref();
    return NULL;
}

void EVP_BasePowerPinType::
UpdateUTLFields()
{
    EVO_PinType *pt = GetParent ();
    if (pt != NULL) {
	char buff[8192];
    	EVP_UTLPwrFields field = EVP_UTL_PWR_ABS_LOAD_COMP;
    	Expr *ee = GetUTLPowerExpr(field);
    	if (ee != NULL) {
	    SetDefaultFlag(field, BuildAbsString(buff, pt, EVP_LoadComp) ? FALSE : TRUE);
	    ee -> Change(buff);
	}
    	field = EVP_UTL_PWR_ABS_ICC_MAX;
    	ee = GetUTLPowerExpr(field);
    	if (ee != NULL) {
	    SetDefaultFlag(field, BuildAbsString(buff, pt, EVP_PinCurrent) ? FALSE : TRUE);
	    ee -> Change(buff);
	}
    	field = EVP_UTL_PWR_VCC_MIN;
    	ee = GetUTLPowerExpr(field);
    	if (ee != NULL) {
	    SetDefaultFlag(field, BuildRefString(buff, pt, EVP_PinVoltage, EVP_ColumnMin) ? FALSE : TRUE);
	    ee -> Change(buff);
	}
    	field = EVP_UTL_PWR_VCC_MAX;
    	ee = GetUTLPowerExpr(field);
    	if (ee != NULL) {
	    SetDefaultFlag(field, BuildRefString(buff, pt, EVP_PinVoltage, EVP_ColumnMax) ? FALSE : TRUE);
	    ee -> Change(buff);
	}
    	field = EVP_UTL_PWR_TIME_CONST;
    	ee = GetUTLPowerExpr(field);
    	if (ee != NULL) {
            int num_setups = GetNumSetup ();
            bool safe_only = (bool)(num_setups == 1);
            if (safe_only) {
                sprintf (buff, "%s.%s.%s.e%d", EV_NS(pt -> GetFullName()), EVP_GetSetupFieldName(EVP_PWR_T2), EVP_HPWR_SAFE_STRING, GetType());
	        SetDefaultFlag(field, TRUE);
	    }
            else {
                int position = sprintf (buff, "selectx(%s.%s.e%d,%s.%s.%s.e%d", EV_NS(pt -> GetFullName()),
                    EVP_GetPwrFieldName(EVP_PWR_SELECT), GetType(), EV_NS(pt -> GetFullName()), EVP_GetSetupFieldName(EVP_PWR_T2), EVP_HPWR_SAFE_STRING, GetType());
                for (int aa = 1; aa < num_setups; aa++) { /* start at 1 because 0 is the safe setup */
                    const char *setup_name = GetSetupName (aa);
                    position += sprintf (buff+position, ",%s.%s.%s.e%d", EV_NS(pt -> GetFullName()), EVP_GetSetupFieldName(EVP_PWR_T2),
                            (setup_name != NULL) ? setup_name : EVP_HPWR_SAFE_STRING, GetType());
                }
                sprintf (buff+position, ")");
	        SetDefaultFlag(field, FALSE);
            }
	    ee -> Change(buff);
	}
    	field = EVP_UTL_PWR_GAIN;
    	ee = GetUTLPowerExpr(field);
    	if (ee != NULL) {
            int num_setups = GetNumSetup ();
            bool safe_only = (bool)(num_setups == 1);
            if (safe_only) {
                sprintf (buff, "%s.%s.%s.e%d", EV_NS(pt -> GetFullName()), EVP_GetSetupFieldName(EVP_PWR_GAIN), EVP_HPWR_SAFE_STRING, GetType());
	        SetDefaultFlag(field, TRUE);
	    }
            else {
                int position = sprintf (buff, "selectx(%s.%s.e%d,%s.%s.%s.e%d", EV_NS(pt -> GetFullName()),
                    EVP_GetPwrFieldName(EVP_PWR_SELECT), GetType(), EV_NS(pt -> GetFullName()), EVP_GetSetupFieldName(EVP_PWR_GAIN), EVP_HPWR_SAFE_STRING, GetType());
                for (int aa = 1; aa < num_setups; aa++) { /* start at 1 because 0 is the safe setup */
                    const char *setup_name = GetSetupName (aa);
                    position += sprintf (buff+position, ",%s.%s.%s.e%d", EV_NS(pt -> GetFullName()), EVP_GetSetupFieldName(EVP_PWR_GAIN),
                            (setup_name != NULL) ? setup_name : EVP_HPWR_SAFE_STRING, GetType());
                }
                sprintf (buff+position, ")");
	        SetDefaultFlag(field, FALSE);
            }
	    ee -> Change(buff);
	}
    }
}

void EVP_BasePowerPinType::
AddCellList__vtl ()
{
    InitializeSafe__vtl();
    if (EV_CURTP -> getSessionType() == EVX_UNISON_SESSION_TYPE)
	UpdateUTLFields();
    EVP_BasePinType::AddCellList__vtl ();
}

void EVP_BasePowerPinType::
DebugDump__vtl (FILE *file, unsigned int indent, const char *selector) const
{
    EVP_BasePinType::DebugDump__vtl(file, indent, selector);
    fprintf (file, "\n%sDump of Power Editor Specifics\n", EV_NS(Indent (indent)));
    fprintf (file, "%s--------------------------------------\n", EV_NS(Indent (indent)));

    int ii = 0;
    for (ii = 0; ii < EVP_PWR_FIELD_MAX; ii++) {
	EVP_PwrPTFields field = EVP_PwrPTFields(ii);
	if (EVP_IsValidPwrField(field, GetType())) {
	    const Expr *expr = GetPwrField(field);
	    fprintf(file, "%s%s : %s\n", EV_NS(Indent (indent)), EVP_GetPwrFieldName(field), expr -> Id());
	}
    }
    for (ii = 0; ii < EVP_UTL_PWR_FIELD_MAX; ii++) {
	EVP_UTLPwrFields field = EVP_UTLPwrFields(ii);
	if (GetDefaultFlag(field) == FALSE) {
	    const Expr *expr = GetUTLPowerExpr(field);
	    fprintf(file, "%s%s : %s\n", EV_NS(Indent (indent)), EVP_GetUTLPwrFieldName(field), expr -> Id());
	}
    }


    int num_setups = GetNumSetup ();
    for (ii = 0; ii < num_setups; ii++) {
	const EVP_PowerPTSetup *setup = SetupArray[ii].dref ();
	if (setup != NULL) {
	    setup->Print (file, indent + 1);
	}
    }
}

/***********************************************************************
 *                      EVP_ResourcePinType class                      *
 ***********************************************************************/

const evp_TSPinTypeData evp_ResourcePinTypeData[] = {
};

EVP_ResourcePinType::
EVP_ResourcePinType (EVO_PinType &parent) : EVP_BasePinType (parent, RESOURCE_PIN)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_ResourcePinType::EVP_ResourcePinType (EVO_PinType &parent)");
}

EVP_ResourcePinType::
EVP_ResourcePinType (const EVP_ResourcePinType &other, EVO_PinType &parent) : EVP_BasePinType (other, parent)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_ResourcePinType::EVP_ResourcePinType (const EVP_ResourcePinType &other, EVO_PinType &parent)");
}

const evp_TSPinTypeData *EVP_ResourcePinType::
GetPinTypeData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetPinTypeData__vtl ()");
    return evp_ResourcePinTypeData;
}

int EVP_ResourcePinType::
GetNumRowsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetNumRowsI__vtl () = %d", GetNumRows ());
    return GetNumRows ();
}

const char *EVP_ResourcePinType::
GetRowNameI__vtl (int row) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetRowNameI__vtl (int row = %d) = %s", row, GetRowName (row));
    return GetRowName (row);
}

int EVP_ResourcePinType::
GetNumColumnsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetNumColumnsI__vtl () = %d", GetNumColumns ());
    return GetNumColumns ();
}

const char *EVP_ResourcePinType::
GetColumnNameI__vtl (int column) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetColumnNameI__vtl (int column = %d) = %s", column, GetColumnName (column));
    return GetColumnName (column);
}

/***********************************************************************
 *                     EVP_ResourcePinType class                       *
 *                     static member functions                         *
 ***********************************************************************/

int EVP_ResourcePinType::
GetNumRows ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetNumRows () = %d", EV_DIM (evp_ResourcePinTypeData));
    return EV_DIM (evp_ResourcePinTypeData);
}

const char *EVP_ResourcePinType::
GetRowName (int row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetRowName (int row = %d)", row);
    const evp_TSPinTypeData *dig_data = GetPinTypeDataS ();
    if ((row >= 0) && (row < GetNumRows()))
	return EVP_AllConstraintName (dig_data[row].Constraint);
    return "Unknown";
}

int EVP_ResourcePinType::
GetRowIndex (int all_row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetRowIndex (int all_row = %d)", all_row);
    if ((all_row >= 0) && (all_row < EVO_PinType::GetAllNumRows ())) {
	const evp_TSPinTypeData *dig_data = GetPinTypeDataS ();
	if (dig_data != NULL) {
	    for (int ii = 0; ii < GetNumRows (); ii++) {
		if (all_row == dig_data[ii].Constraint) {
		    return ii;
		}
	    }
	}
    }
    return -1;
}

const evp_TSPinTypeData *EVP_ResourcePinType::
GetPinTypeDataS ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetPinTypeDataS ()");
    return evp_ResourcePinTypeData;
}

int EVP_ResourcePinType::
GetNumColumns ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetNumColumns () = %d", EV_DIM (evp_DefaultColumns));
    return EV_DIM (evp_DefaultColumns);
}

const char *EVP_ResourcePinType::
GetColumnName (int column)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_ResourcePinType::GetColumnName (int column = %d)", column);
    if ((column >= 0) && (column < GetNumColumns ()))
	return EVP_AllColumnName (evp_DefaultColumns[column]);
    return "Unknown";
}

/***********************************************************************
 *                      EVP_VIPinType class                         *
 ***********************************************************************/

static struct {
    EVP_PWR_SupplyType Type;
    const char *Name;
    double UGF;
} EVP_PTypeData[] =  {
    { EVP_PT_HCOVI, "HCOVI", 40000.0 } 		/* Help... Need Unity Gain Frequency for HCOVI?? */
};

const evp_TSPinTypeData evp_VIPinTypeData[] = {
    { EVP_PinCurrent,	"A",	EVp_ICC_MAX, FALSE},
    { EVP_PinVoltage,	"V",	EVp_VCC, FALSE},
    { EVP_LoadComp,	"F",	EVp_PS_COMP, FALSE}       
};

const evp_CEMapData evp_PowerCEData[] = {
    { EVP_CE_PSComp,	EVP_LoadComp,		EVp_PS_COMP,	3,	EVP_PTRanges	},
    { EVP_CE_VccMin,	EVP_PinVoltage,	EVp_VCC,	1,	EVP_PTRanges	},
    { EVP_CE_VccMax,	EVP_PinVoltage,	EVp_VCC,	2,	EVP_PTRanges	},
    { EVP_CE_IccMax,	EVP_PinCurrent,		EVp_ICC_MAX,	3,	EVP_PTRanges	},
    { EVP_CE_T2,	EVP_PinVoltage /*ignore*/,	EVp_PS_T2,	0,	EVP_PTRanges	},
    { EVP_CE_Gain,	EVP_PinVoltage /*ignore*/,	EVp_PS_GAIN,	0,	EVP_PTRanges	}
};

static struct {
    double Value;
    const char *Str;
    int Group;
} evp_HCOVI_T2Values[] = {
    { 1.5e-3,	"1.5mS",	1 },
    { 500e-6,	"500uS",	0 },
    { 150e-6,	"150uS",	1 },
    { 50e-6,	"50uS",		0 },
    { 15e-6,	"15uS",		1 },
    { 5e-6,	"5uS",		0 },
    { 3e-6,	"3uS",		1 },
    { 1e-6,	"1uS",		0 }
};

static struct {
    double Value;
    const char *Str;
    int Group;
} evp_HCOVI_GainValues[] = {
    { 40.0,	"40",		0 },
    { 12.0,	"12",		1 },
    { 10.0,	"10",		0 },
    { 3.0,	"3",		1 },
    { 2.5,	"2.5",		0 },
    { 0.75,	"0.75",		1 },
    { 0.625,	"0.625",	0 },
    { 0.1875,	"0.1875",	1 }
};

EVP_VIPinType::
EVP_VIPinType (EVO_PinType &parent) : EVP_BasePowerPinType (parent, POWER_PIN), BehaviorFlags(0)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_VIPinType::EVP_VIPinType (EVO_PinType &parent)");
    const char *tstr = EVP_GetPwrEnumType(GetType());
    if (tstr != NULL) {
	char buff[512];
        sprintf(buff, "%s%s", tstr, EVP_PTypeData[0].Name);
	DefaultPwrField(EVP_PWR_STYPE, buff);
    }
}

EVP_VIPinType::
EVP_VIPinType (const EVP_VIPinType &other, EVO_PinType &parent) : EVP_BasePowerPinType (other, parent), BehaviorFlags(other.BehaviorFlags)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_VIPinType::EVP_VIPinType (const EVP_VIPinType &other, EVO_PinType &parent)");
}

const char *EVP_VIPinType::
GetCellExprString__vtl (const evp_CEMapData &data) const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetCellExprString__vtl (evp_CEMapData &data)");
    const char *ret = NULL;
    const EVO_PinType *parent = GetParentConst ();
    const char *pt_name = parent->GetFullName ();
    if ((parent != NULL) && (pt_name != NULL) && (pt_name[0] != '\0')) {
	int CellCount = 0;
	char buff[8192];
	buff[0] = '\0';
	int pintype_index = (int)data.Constraint;
	const char *cs_name = parent->GetAllRowName (pintype_index);
	bool min_used = parent->IsUserExpr (pintype_index, EVP_ColumnMin);
	if (min_used) CellCount++;
	bool max_used = parent->IsUserExpr (pintype_index, EVP_ColumnMax);
	if (max_used) CellCount++;
	if (data.Index == EVP_CE_PSComp) {
	    if (CellCount < 1) { // no cells specified
	        EVO_PTConstraint* ptc = GetParent()->GetConstraintNC();
		if (ptc)
		    ptc->GenerateConstraintExpr(buff, 1, pintype_index, EVP_ColumnMax);
	    }
	    else if (min_used && max_used)
		sprintf(buff,"AbsMax(%s.%s.Min, %s.%s.Max)", 
			EV_NS(pt_name), EV_NS(cs_name), EV_NS(pt_name), EV_NS(cs_name));
	    else if (min_used)
		sprintf(buff,"%s.%s.Min", EV_NS(pt_name), EV_NS(cs_name));
	    else
		sprintf(buff,"%s.%s.Max", EV_NS(pt_name), EV_NS(cs_name));
	}
	else if (data.Index == EVP_CE_IccMax) {
	    if (CellCount < 1) // no cells specified
		sprintf(buff, "evDefPower(%s.%s)", EV_NS(pt_name), PINTYPE_PINS_NAME);
	    else if (min_used && max_used)
		sprintf(buff,"AbsMax(%s.%s.Min, %s.%s.Max)", 
			EV_NS(pt_name), EV_NS(cs_name), EV_NS(pt_name), EV_NS(cs_name));
	    else if (min_used)
		sprintf(buff,"%s.%s.Min", EV_NS(pt_name), EV_NS(cs_name));
	    else
		sprintf(buff,"%s.%s.Max", EV_NS(pt_name), EV_NS(cs_name));
	}
	else if (data.Index == EVP_CE_VccMin) {
	    if (min_used)
		sprintf(buff,"%s.%s.Min", EV_NS(pt_name), EV_NS(cs_name));
	    else {
	//	sprintf(buff, "-(evDefVcc(%s.%s))", EV_NS(pt_name), PINTYPE_PINS_NAME);
                EVO_PTConstraint* ptc = GetParent()->GetConstraintNC();
                if (ptc)
                    ptc->GenerateConstraintExpr(buff, 1, pintype_index, EVP_ColumnMin);
	    }
	}
	else if (data.Index == EVP_CE_VccMax) {
	    if (max_used)
		sprintf(buff,"%s.%s.Max", EV_NS(pt_name), EV_NS(cs_name));
	    else {
	//	sprintf(buff, "evDefVcc(%s.%s)", EV_NS(pt_name), PINTYPE_PINS_NAME);
                EVO_PTConstraint* ptc = GetParent()->GetConstraintNC();
                if (ptc)
                    ptc->GenerateConstraintExpr(buff, 1, pintype_index, EVP_ColumnMax);
	    }
	}
	else if (((data.Index == EVP_CE_T2) || (data.Index == EVP_CE_Gain)) && NeedToValidate__vtl()) {
	    int num_setupdata = EV_DIM(evp_PowerSelectData);
	    int data_index = -1;
	    for (int index = 0; index < num_setupdata; index++) {
		if (evp_PowerSelectData[index].Map == data.Index) {
		    if (EVP_ValidSetupField(evp_PowerSelectData[index].PF, GetType()))
		    	data_index = index;
		    break;
		}
	    }
	    if (data_index >= 0) {
		int num_setups = GetNumSetup ();
		bool safe_only = (bool)(num_setups == 1);
		if (safe_only)
		    sprintf (buff, "%s.%s.%s.e%d", EV_NS(pt_name), EVP_GetSetupFieldName(evp_PowerSelectData[data_index].PF), EVP_HPWR_SAFE_STRING, GetType());
		else {
		    int position = sprintf (buff, "selectx(%s.%s.e%d,%s.%s.%s.e%d", EV_NS(pt_name), 
			EVP_GetPwrFieldName(EVP_PWR_SELECT), GetType(), EV_NS(pt_name), 
			EVP_GetSetupFieldName(evp_PowerSelectData[data_index].PF), EVP_HPWR_SAFE_STRING, GetType());
		    for (int aa = 1; aa < num_setups; aa++) { /* start at 1 because 0 is the safe setup */
			const char *setup_name = GetSetupName (aa);
			position += sprintf (buff+position, ",%s.%s.%s.e%d", EV_NS(pt_name),
				EVP_GetSetupFieldName(evp_PowerSelectData[data_index].PF), 
				(setup_name != NULL) ? setup_name : EVP_HPWR_SAFE_STRING, GetType());
		    }
		    sprintf (buff+position, ")");
		}
	    }
	}
	ret = EV_Buffer::Submit (buff);
    }
    return ret;
}

void EVP_VIPinType::
ProcessCellList__vtl ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVP_VIPinType::ProcessCellList__vtl ()");
    RemoveCellList (); /* must remove all cell expr's first */
    AddCellList ();
}

const evp_TSPinTypeData *EVP_VIPinType::
GetPinTypeData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetPinTypeData__vtl ()");
    return evp_VIPinTypeData;
}

int EVP_VIPinType::
GetNumCE_vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetNumCE_vtl ()");
    return EV_DIM(evp_PowerCEData);
}

const evp_CEMapData *EVP_VIPinType::
GetCEData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetCEData__vtl ()");
    return evp_PowerCEData;
}

int EVP_VIPinType::
GetNumRowsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetNumRowsI__vtl () = %d", GetNumRows ());
    return GetNumRows ();
}

const char *EVP_VIPinType::
GetRowNameI__vtl (int row) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetRowNameI__vtl (int row = %d) = %s", row, GetRowName (row));
    return GetRowName (row);
}

int EVP_VIPinType::
GetNumColumnsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetNumColumnsI__vtl () = %d", GetNumColumns ());
    return GetNumColumns ();
}

const char *EVP_VIPinType::
GetColumnNameI__vtl (int column) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetColumnNameI__vtl (int column = %d) = %s", column, GetColumnName (column));
    return GetColumnName (column);
}

double EVP_VIPinType::
GetMaxCurrent__vtl () const
{
    double ret = 0.0;
    const EVO_PinType *parent = GetParentConst ();
    if (parent != NULL) {
	for (int ii = EVP_ColumnMin; ii <= EVP_ColumnMax; ii++) {
	    const Expr *ee = parent->GetDataExprConst(EVP_PinCurrent, ii);
	    if ((ee != NULL) && (parent->GetIsDefault(EVP_PinCurrent, ii) == FALSE)) {
	    	double val = ee -> GetValue();
	    	if (val < 0.0) val = -val;
		if (val > ret)
		    ret = val;
	    }
	}
    }
    return ret;
}

bool EVP_VIPinType::
InitializeSafe__vtl ()
{
    bool ret = FALSE;
    EVO_PinType *parent = GetParent ();
    if (parent != NULL) {
	ret = TRUE;
	char buff[2048];
	const char *parent_name = parent -> GetFullName();
	int lcomp_mask = 0;
        if (parent->IsUserExpr (EVP_LoadComp, EVP_ColumnMin))
	    lcomp_mask |= 1;
        if (parent->IsUserExpr (EVP_LoadComp, EVP_ColumnMax))
	    lcomp_mask |= 2;
	char lcomp_str[512];
	const char *lcomp = EVP_AllConstraintName(EVP_LoadComp);
	switch(lcomp_mask) {
	    case 1:
		sprintf(lcomp_str, "%s.%s.Min", parent_name, lcomp);
		break;
	    case 3:
		sprintf(lcomp_str, "AbsMax(%s.%s.Min,%s.%s.Max)", parent_name, lcomp, parent_name, lcomp);
		break;
	    default:
		sprintf(lcomp_str, "%s.%s.Max", parent_name, lcomp);
		break;
	}

	char iccm_str[512];
	const char *iccm = EVP_AllConstraintName(EVP_PinCurrent);
	int iccm_mask = 0;
        if (parent->IsUserExpr (EVP_PinCurrent, EVP_ColumnMin))
	    iccm_mask |= 1;
        if (parent->IsUserExpr (EVP_PinCurrent, EVP_ColumnMax))
	    iccm_mask |= 2;
	switch(iccm_mask) {
	    case 1:
		sprintf(iccm_str, "%s.%s.Min", parent_name, iccm);
		break;
	    case 3:
		sprintf(iccm_str, "AbsMax(%s.%s.Min,%s.%s.Max)", parent_name, iccm, parent_name, iccm);
		break;
	    default:
		sprintf(iccm_str, "%s.%s.Max", parent_name, iccm);
		break;
	}

	sprintf (buff, "evSafeGain(%s,1,%s.%s.e%d,%s,%d)", 
		lcomp_str, parent_name, EVP_GetPwrFieldName(EVP_PWR_STYPE), GetType(), iccm_str, GetType());
	if (SetSetupField (EVP_PWR_GAIN, EVP_HPWR_SAFE_INDEX, buff) == FALSE)
	    ret = FALSE;

	sprintf (buff, "evSafeT2(%s,1,%s.%s.%s.e%d,%s,%d)", 
		lcomp_str, parent_name, EVP_GetSetupFieldName(EVP_PWR_GAIN), EVP_HPWR_SAFE_STRING, 
		GetType(), iccm_str, GetType());
	if (SetSetupField (EVP_PWR_T2, EVP_HPWR_SAFE_INDEX, buff) == FALSE)
	    ret = FALSE;
    }
    return ret;
}

static int evp_PowerNFV(const EVP_BasePowerPinType *ptr, EVP_PwrPTFields field)
{
    switch(field) {
	case EVP_PWR_STYPE:	return EV_DIM(EVP_PTypeData);
	case EVP_PWR_SELECT:	return ptr -> GetNumSetup();
	default:
	    break;
    }
    return 0;
}

static const char *evp_PowerGFV(const EVP_BasePowerPinType *ptr, EVP_PwrPTFields field, int which)
{
    switch(field) {
	case EVP_PWR_STYPE:
	    if ((which >= 0) && (which < EV_DIM(EVP_PTypeData))) {
		const char *tstr = EVP_GetPwrEnumType(ptr -> GetType());
		if (tstr != NULL) {
		    char buff[512];
		    sprintf(buff, "%s%s", tstr, EVP_PTypeData[which].Name);
		    return EV_Buffer::Submit(buff);
		}
	    }
	    break;
	case EVP_PWR_SELECT:	return ptr -> GetSetupSelectorName(which);
	default:
	    break;
    }
    return "";
}

static int evp_PowerNFV(const EVP_BasePowerPinType *, EVP_PwrSetupFields field)
{
    switch(field) {
	case EVP_PWR_T2:	return EV_DIM(evp_HCOVI_T2Values);
	case EVP_PWR_GAIN:	return EV_DIM(evp_HCOVI_GainValues);
	default:
	    break;
    }
    return 0;
}

static const char *evp_PowerGFV(const EVP_BasePowerPinType *, EVP_PwrSetupFields field, int which)
{
    switch(field) {
	case EVP_PWR_T2:	
	    if ((which >= 0) && (which < EV_DIM(evp_HCOVI_T2Values)))
		return evp_HCOVI_T2Values[which].Str;
	    break;
	case EVP_PWR_GAIN:	
	    if ((which >= 0) && (which < EV_DIM(evp_HCOVI_GainValues)))
		return evp_HCOVI_GainValues[which].Str;
	    break;
	default:
	    break;
    }
    return "";
}

int EVP_VIPinType::
GetNumFieldValues__vtl (EVP_PwrPTFields field) const
{
    return evp_PowerNFV(this, field);
}

const char *EVP_VIPinType::
GetFieldValue__vtl (EVP_PwrPTFields field, int which) const
{
    return evp_PowerGFV(this, field, which);
}

int EVP_VIPinType::
GetNumFieldValues__vtl (EVP_PwrSetupFields field) const
{
    return evp_PowerNFV(this, field);
}

const char *EVP_VIPinType::
GetFieldValue__vtl (EVP_PwrSetupFields field, int which) const
{
    return evp_PowerGFV(this, field, which);
}

static const char *EVP_PResTypes[] = {
    "HCOVI"
};

bool EVP_VIPinType::
NeedToValidate__vtl() const
{
    EVO_PinType *PT = GetParent();
    if (PT != NULL) {
	int pt_id = PT -> GetPGID();
	EV_Pgid pt_pgid = pt_id;
	return evTestForTmids(pt_pgid, EVP_PResTypes, EV_DIM(EVP_PResTypes));
    }
    return FALSE;
}

void EVP_VIPinType::
CheckSetup__vtl (int index, EVP_PwrSetupFields field)
{
    const Expr *ee1 = GetSetupField(EVP_PWR_T2, index);
    const Expr *ee2 = GetSetupField(EVP_PWR_GAIN, index);
    if ((ee1 != NULL) && (ee2 != NULL)) {
	const char *st1 = ee1 -> GetString();
	const char *st2 = ee2 -> GetString();
	if ((st1 != NULL) && (st2 != NULL) && (strlen(st1) > 0) && (strlen(st2) > 0)) {
	    int ii = 0;
	    int sel1 = -1;
	    for (ii = 0; ii < EV_DIM(evp_HCOVI_T2Values); ii++) {
		if (strcmp(st1, evp_HCOVI_T2Values[ii].Str) == 0) {
		    sel1 = ii;
		    break;
		}
	    }
	    int sel2 = -1;
	    for (ii = 0; ii < EV_DIM(evp_HCOVI_GainValues); ii++) {
		if (strcmp(st2, evp_HCOVI_GainValues[ii].Str) == 0) {
		    sel2 = ii;
		    break;
		}
	    }
	    if ((sel1 >= 0) && (sel2 >= 0)) {
		if (evp_HCOVI_T2Values[sel1].Group != evp_HCOVI_GainValues[sel2].Group) {
			/* If we get to here, both entries were made by selecting values from the 
			   menu and the values are not compatible with each other. The goal is to
			   update the first one in to match the new one. If the last one is
			   modified, the user will never get unstuck. */
		    if (field == EVP_PWR_T2) {
			double curr = evp_HCOVI_GainValues[sel2].Value;
			double prev = (sel2 > 0) ? evp_HCOVI_GainValues[sel2 - 1].Value : TR_NO_FLOAT;
			double next = (sel2 < (EV_DIM(evp_HCOVI_GainValues) - 1)) ? evp_HCOVI_GainValues[sel2 + 1].Value : TR_NO_FLOAT;
			int nsel2 = (fabs(curr - prev) < fabs(curr - next)) ? sel2 - 1 : sel2 + 1;
			SetSetupField(EVP_PWR_GAIN, index, evp_HCOVI_GainValues[nsel2].Str);
		    }
		    else if (field == EVP_PWR_GAIN) {
			double curr = evp_HCOVI_T2Values[sel1].Value;
			double prev = (sel1 > 0) ? evp_HCOVI_T2Values[sel1 - 1].Value : TR_NO_FLOAT;
			double next = (sel1 < (EV_DIM(evp_HCOVI_T2Values) - 1)) ? evp_HCOVI_T2Values[sel1 + 1].Value : TR_NO_FLOAT;
			int nsel1 = (fabs(curr - prev) < fabs(curr - next)) ? sel1 - 1 : sel1 + 1;
			SetSetupField(EVP_PWR_T2, index, evp_HCOVI_T2Values[nsel1].Str);
		    }
		}
	    }
	}
    }
}

struct VIBehaviorFlagsT {
    const char *Name;
    const char *Desc;
};

static  VIBehaviorFlagsT VIBehaviorFields[] = {
    { "EnableGanging", "Enable Ganging" }
};

bool EVP_VIPinType::
GetBehaviorFlag(BFlags which) const
{
    if ((which == ReloadAtStart) && (BehaviorFlags & (1 << ReloadAtNode)))		// don't want it in both PTFirstTime and PTRanges
	return false;
    return ((which >= 0) && (which < NumFlags) && (BehaviorFlags & (1 << which))) ? true : false;
}

int EVP_VIPinType::
GetNumBehaviorFlags__vtl() const
{
    return EV_DIM(VIBehaviorFields);
}

const char *EVP_VIPinType::
GetBehaviorFlagName__vtl(int row) const
{
    if ((row >= 0) && (row < EV_DIM(VIBehaviorFields)))
	return VIBehaviorFields[row].Name;
    return "";
}

const char *EVP_VIPinType::
GetBehaviorFlagDesc__vtl(int row) const
{
    if ((row >= 0) && (row < EV_DIM(VIBehaviorFields)))
	return VIBehaviorFields[row].Desc;
    return "";
}

bool EVP_VIPinType::
GetBehaviorFlag__vtl(int row) const
{
     if ((row >= 0) && (row < 32))
	return (BehaviorFlags & (1 << row)) ? true : false;
     return false;
}

void EVP_VIPinType::
SetBehaviorFlag__vtl(int row, bool value)
{
    if ((row >= 0) && (row < 32)) {
	unsigned int before = BehaviorFlags;
        if (value) {
	    if ((row == ReloadAtStart) && (BehaviorFlags & (1 << ReloadAtNode)))	// only one of ReloadAtStart and ReloadAtNode should be high
		BehaviorFlags &= ~(1 << ReloadAtNode);
	    if ((row == ReloadAtNode) && (BehaviorFlags & (1 << ReloadAtStart)))	// only one of ReloadAtStart and ReloadAtNode should be high
		BehaviorFlags &= ~(1 << ReloadAtStart);
            BehaviorFlags |= (1 << row);
	}
        else
            BehaviorFlags &= ~(1 << row);
	if (BehaviorFlags != before)
	     EV_CURTP->SetChangeFlags(EVG_PIN_TYPE_CHANGE);
    }
}

/***********************************************************************
 *                     EVP_VIPinType class                          *
 *                     static member functions                         *
 ***********************************************************************/

int EVP_VIPinType::
GetNumRows ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetNumRows () = %d", EV_DIM (evp_VIPinTypeData));
    return EV_DIM (evp_VIPinTypeData);
}

const char *EVP_VIPinType::
GetRowName (int row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetRowName (int row = %d)", row);
    if ((row >= 0) && (row < GetNumRows ()))
	return EVP_AllConstraintName (evp_VIPinTypeData[row].Constraint);
    return "Unknown";
}

int EVP_VIPinType::
GetRowIndex (int all_row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetRowIndex (int all_row = %d)", all_row);
    if ((all_row >= 0) && (all_row < EVO_PinType::GetAllNumRows ())) {
	const evp_TSPinTypeData *dig_data = GetPinTypeDataS ();
	if (dig_data != NULL) {
	    for (int ii = 0; ii < GetNumRows (); ii++) {
		if (all_row == dig_data[ii].Constraint) {
		    return ii;
		}
	    }
	}
    }
    return -1;
}

const evp_TSPinTypeData *EVP_VIPinType::
GetPinTypeDataS ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetPinTypeDataS ()");
    return evp_VIPinTypeData;
}

int EVP_VIPinType::
GetNumColumns ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetNumColumns () = %d", EV_DIM (evp_DefaultColumns));
    return EV_DIM (evp_DefaultColumns);
}

const char *EVP_VIPinType::
GetColumnName (int column)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_VIPinType::GetColumnName (int column = %d)", column);
    if ((column >= 0) && (column < GetNumColumns ()))
	return EVP_AllColumnName (evp_DefaultColumns[column]);
    return "Unknown";
}

static struct {
     double Cap;
     double Icc;
     double T2;
     double Gain;
} EVP_SafePower[] = {
    {	1e-6,	5e-6,	1.5e-3, 0.0 },
    {	1e-6,	50e-6,	1.5e-3,	0.0 },
    {	1e-6,	500e-6,	500e-6, 0.0 },
    {	1e-6,	5e-3,	50e-6, 	0.0 },
    {	1e-6,	50e-3,	50e-6, 	0.0 },
    {	1e-6,	1.0,	50e-6, 	0.0 },

    {	10e-6,	5e-6,	1.5e-3, 0.0 },
    {	10e-6,	50e-6,	1.5e-3, 0.0 },
    {	10e-6,	500e-6,	1.5e-3, 0.0 },
    {	10e-6,	5e-3,	500e-6, 0.0 },
    {	10e-6,	50e-3,	50e-6, 	0.0 },
    {	10e-6,	1.0,	5e-6, 	0.0 },

    {	100e-6,	5e-6,	1.5e-3, 0.0 },
    {	100e-6,	50e-6,	1.5e-3, 0.0 },
    {	100e-6,	500e-6,	1.5e-3, 0.0 },
    {	100e-6,	5e-3,	1.5e-3, 0.0 },
    {	100e-6,	50e-3,	500e-6, 0.0 },
    {	100e-6,	1.0,	50e-6, 	0.0 },

    {	1.9,	5e-6,	1.5e-3, 0.0 },
    {	1.9,	50e-6,	1.5e-3, 0.0 },
    {	1.9,	500e-6,	1.5e-3, 0.0 },
    {	1.9,	5e-3,	1.5e-3, 0.0 },
    {	1.9,	50e-3,	1.5e-3, 0.0 },
    {	1.9,	1.0,	500e-6, 0.0 }
};

double EVP_VIPinType::
GetSafeT2 (double cap, double gain, double icc)
{
    double abscap = fabs(cap);
    if ((cap != TR_NO_FLOAT) && (icc != TR_NO_FLOAT) && (abscap < 1.9) && (gain != TR_NO_FLOAT)) {
	double absicc = fabs(icc);
	int Nsup = int ((absicc - 1e-12) / 1.0) + 1;
	if (Nsup < 1)
	    Nsup = 1;
	abscap /= Nsup;
	absicc /= Nsup;
	for (int ii = 0; ii < EV_DIM(EVP_SafePower); ii++)
	    if ((abscap < EVP_SafePower[ii].Cap) && (absicc <= EVP_SafePower[ii].Icc))
		return EVP_SafePower[ii].T2;
    	return EVP_SafePower[EV_DIM(EVP_SafePower) - 1].T2;
    }
    return TR_NO_FLOAT;
}

double EVP_VIPinType::
GetSafeGain (double cap, int type, double icc)
{
    double abscap = fabs(cap);
    if ((cap != TR_NO_FLOAT) && (icc != TR_NO_FLOAT) && (abscap < 1.9) && 
		(type >= 0) && (type < EV_DIM(EVP_PTypeData))) {
	double absicc = fabs(icc);
	int Nsup = int ((absicc - 1e-12) / 1.0) + 1;
	if (Nsup < 1)
	    Nsup = 1;
	abscap /= Nsup;
	absicc /= Nsup;
	for (int ii = 0; ii < EV_DIM(EVP_SafePower); ii++)
	    if ((abscap < EVP_SafePower[ii].Cap) && (absicc <= EVP_SafePower[ii].Icc))
		return EVP_SafePower[ii].Gain;
    	return EVP_SafePower[EV_DIM(EVP_SafePower) - 1].Gain;
    }
    return TR_NO_FLOAT;
}

void EVP_VIPinType::
InitializeEnum ()
{
    int NumTokens = EV_DIM(EVP_PTypeData);
    const char *stype_name = EVP_GetPwrEnumType(POWER_PIN);
    if ((stype_name != NULL) && (NumTokens > 0)) {
    	int EnumIndex = ev_EnumCreateType (stype_name, NumTokens, SystemDefined);
    	if (EnumIndex >= 0) {
    	    for (int ii = 0; ii < NumTokens; ii++)
		ev_EnumAddElement (EnumIndex, EVP_PTypeData[ii].Name, (int) EVP_PTypeData[ii].Type);
	}
    }
}

/***********************************************************************
 *                      EVP_HWCSPinType class                       *
 ***********************************************************************/

/* Should line up with EVP_AllColumn fields - these are the values Jam'd
 * into the Expr's by default when the ev_hwcs object is constructed.
 */

const double evp_hwcsdefvalues[] = {
    (double)TR_MIN_PARAM_LIMIT,
    (double)TR_MAX_PARAM_LIMIT
};

EVP_HWCSPinType::
EVP_HWCSPinType (EVO_PinType &parent) : EVP_BasePinType (parent, END_PIN_TYPE)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_HWCSPinType::EVP_HWCSPinType (EVO_PinType &parent)");
}

EVP_HWCSPinType::
EVP_HWCSPinType (const EVP_HWCSPinType &other, EVO_PinType &parent) : EVP_BasePinType (other, parent)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVP_HWCSPinType::EVP_HWCSPinType (const EVP_HWCSPinType &other, EVO_PinType &parent)");
}

Expr *EVP_HWCSPinType::
GetMin (int row)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetMin (int row)");
    EVO_PinType *parent = GetParent ();
    if (parent != NULL) {
	return parent->GetDataExpr (row, EVP_ColumnMin);
    }
    return NULL;
}

Expr *EVP_HWCSPinType::
GetMax (int row)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetMax (int row)");
    EVO_PinType *parent = GetParent ();
    if (parent != NULL) {
	return parent->GetDataExpr (row, EVP_ColumnMax);
    }
    return NULL;
}

bool EVP_HWCSPinType::
SetValue__vtl (int, int, const char *)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_14, 0, "EVP_HWCSPinType::SetValue__vtl (int, int, const char *)");
    /* This object cannont be modified */
    return FALSE;
}

Expr *EVP_HWCSPinType::
AllocExpr__vtl (int row, int column)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::AllocExpr__vtl (int row, int column)");
    if ((row >= 0) && (row < GetNumRowsI ()) && (column >= 0) && (column < GetNumColumnsI ())) {
	EVO_PinType *parent = GetParent ();
	const evp_TSPinTypeData *pintype_data = GetPinTypeData ();
	if ((parent != NULL) && (pintype_data != NULL)) {
	    Expr *expr = parent->GetDataExpr (pintype_data[row].Constraint, evp_DefaultColumns[column]);
	    if (expr == NULL) {
		const SharedString *row_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetRowNameI (row));
		const SharedString *column_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetColumnNameI (column));
		expr = parent->CreateDataExpr (pintype_data[row].Constraint, row_string,
			evp_DefaultColumns[column], column_string);
		if (expr != NULL) {
		    expr->FixType (pintype_data[row].Unit);
		    expr->Jam (evp_hwcsdefvalues[column]);
		    expr->SetJamOnly ();
		    expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
		    SetIsDefault (row, column, TRUE);
		}
	    }
	    else {
		expr->Jam (evp_hwcsdefvalues[column]);
		expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
		SetIsDefault (row, column, TRUE);
	    }
		if(pintype_data[row].Atomic) 
			EV_CURTP->SetChangeFlags (EVG_LB_NEEDS_RESOLVE);
		else
			EV_CURTP->SetChangeFlags (EVG_PIN_TYPE_CHANGE);
	    return expr;
	}
    }
    return NULL;
}

bool EVP_HWCSPinType::
InitializeExpr__vtl (int row, int column, int, bool)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::InitializeExpr__vtl (int row, int column, int, bool)");
    bool ret = FALSE;
    Expr *expr = AllocExpr (row, column);
    if (expr != NULL) {
	ret = TRUE;
    }
    return ret;
}

const evp_TSPinTypeData *EVP_HWCSPinType::
GetPinTypeData__vtl () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetPinTypeData__vtl ()");
    return evp_AllPinTypeData;
}

int EVP_HWCSPinType::
GetNumRowsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetNumRowsI__vtl () = %d", GetNumRows ());
    return GetNumRows ();
}

const char *EVP_HWCSPinType::
GetRowNameI__vtl (int row) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetRowNameI__vtl (int row = %d) = %s", row, GetRowName (row));
    return GetRowName (row);
}

int EVP_HWCSPinType::
GetNumColumnsI__vtl () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetNumColumnsI__vtl () = %d", GetNumColumns ());
    return GetNumColumns ();
}

const char *EVP_HWCSPinType::
GetColumnNameI__vtl (int column) const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetColumnNameI__vtl (int column = %d) = %s", column, GetColumnName (column));
    return GetColumnName (column);
}

/***********************************************************************
 *                     EVP_HWCSPinType class                        *
 *                     static member functions                         *
 ***********************************************************************/

int EVP_HWCSPinType::
GetNumRows ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetNumRows () = %d", EV_DIM (evp_AllPinTypeData));
    return EV_DIM (evp_AllPinTypeData);
}

const char *EVP_HWCSPinType::
GetRowName (int row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetRowName (int row = %d)", row);
    if ((row >= 0) && (row < GetNumRows ()))
	return EVP_AllConstraintName (evp_AllPinTypeData[row].Constraint);
    return "Unknown";
}

int EVP_HWCSPinType::
GetRowIndex (int all_row)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetRowIndex (int all_row = %d)", all_row);
    if ((all_row >= 0) && (all_row < EVO_PinType::GetAllNumRows ())) {
	const evp_TSPinTypeData *dig_data = GetPinTypeDataS ();
	if (dig_data != NULL) {
	    for (int ii = 0; ii < GetNumRows (); ii++) {
		if (all_row == dig_data[ii].Constraint) {
		    return ii;
		}
	    }
	}
    }
    return -1;
}

const evp_TSPinTypeData *EVP_HWCSPinType::
GetPinTypeDataS ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetPinTypeDataS ()");
    return evp_AllPinTypeData;
}

int EVP_HWCSPinType::
GetNumColumns ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetNumColumns () = %d", EV_DIM (evp_DefaultColumns));
    return EV_DIM (evp_DefaultColumns);
}

const char *EVP_HWCSPinType::
GetColumnName (int column)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVP_HWCSPinType::GetColumnName (int column = %d)", column);
    if ((column >= 0) && (column < GetNumColumns ()))
	return EVP_AllColumnName (evp_DefaultColumns[column]);
    return "Unknown";
}

/***********************************************************************
 *                      EVP_TMUPinType class                      *
 ***********************************************************************/

const evp_TSPinTypeData evp_TMUPinTypeData[] = {};

EVP_TMUPinType::
EVP_TMUPinType(EVO_PinType &parent) : EVP_BasePinType(parent, TMU_PIN)
{
}

EVP_TMUPinType::
EVP_TMUPinType(const EVP_TMUPinType &other, EVO_PinType &parent) : EVP_BasePinType(other, parent)
{
}

const evp_TSPinTypeData *EVP_TMUPinType::
GetPinTypeData__vtl() const
{
    return evp_TMUPinTypeData;
}

int EVP_TMUPinType::
GetNumRowsI__vtl() const
{
    return GetNumRows();
}

const char *EVP_TMUPinType::
GetRowNameI__vtl(int row) const
{
    return GetRowName(row);
}

int EVP_TMUPinType::
GetNumColumnsI__vtl() const
{
    return GetNumColumns();
}

const char *EVP_TMUPinType::
GetColumnNameI__vtl(int column) const
{
    return GetColumnName(column);
}

int EVP_TMUPinType::
GetNumRows()
{
    return EV_DIM(evp_TMUPinTypeData);
}

const char *EVP_TMUPinType::
GetRowName(int row)
{
    const evp_TSPinTypeData *data = GetPinTypeDataS();
    if (row >= 0 && row < GetNumRows())
	return EVP_AllConstraintName (data[row].Constraint);
    return "Unknown";
}

int EVP_TMUPinType::
GetRowIndex(int all_row)
{
    if (all_row >= 0 && all_row < EVO_PinType::GetAllNumRows()) {
	const evp_TSPinTypeData *data = GetPinTypeDataS();
	if (data) {
	    for (int ii = 0; ii < GetNumRows (); ++ii) {
		if (all_row == data[ii].Constraint)
		    return ii;
	    }
	}
    }
    return -1;
}

const evp_TSPinTypeData *EVP_TMUPinType::
GetPinTypeDataS()
{
    return evp_TMUPinTypeData;
}

int EVP_TMUPinType::
GetNumColumns()
{
    return EV_DIM(evp_DefaultColumns);
}

const char *EVP_TMUPinType::
GetColumnName(int column)
{
    if (column >= 0 && column < GetNumColumns())
	return EVP_AllColumnName(evp_DefaultColumns[column]);
    return "Unknown";
}

/***********************************************************************
 *                      EVO_PinType class                           *
 ***********************************************************************/

EVO_PinType::
EVO_PinType (const char *name) : BaseSymbol (name, EV_PIN_TYPE), BasePinTypeArray (BASE_SYMBOL_SHMINFO), PinGroup (),
                    Data (BASE_SYMBOL_SHMINFO), Constraint (), CellExpr (BASE_SYMBOL_SHMINFO),
		    CellReg (BASE_SYMBOL_SHMINFO, (int)FIRST_REG), CellFlag (BASE_SYMBOL_SHMINFO), Type (NULL_PIN),
		    IsDefault (BASE_SYMBOL_SHMINFO, 1), CachedName (GetFullName (), BASE_SYMBOL_SHMINFO), 
		    MaxAbsExprs (BASE_SYMBOL_SHMINFO), CustomHWConstraints (BASE_SYMBOL_SHMINFO), PinTypeID(EV_CURTP -> AllocateObjectId(*this))
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVO_PinType::EVO_PinType (const char *name)");
    EVO_PinGroupExpr *expr = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr (this,
	    EV_CURTP -> GetSharedStringTable ().Submit (EV_PIN_TYPE, PINTYPE_PINS_NAME));
    tr_assert (expr != NULL);
    expr->GetJamPGID ();
    PinGroup = expr;

    EVP_BasePinType *bpt = CreateType (Type);
    tr_assert (bpt != NULL);
    BasePinTypeArray[Type] = *bpt;
    tr_assert (bpt->GetType () == Type); /* Unrecoverable error */
    bpt->ProcessCellList ();

    EVO_PTConstraint *cs = new(BASE_SYMBOL_SHMINFO) EVO_PTConstraint (*this);
    tr_assert (cs != NULL);
    Constraint = *cs;

    /* This block new's the Expr's so they are named,
     * then fills in default values.
     */
    int max_column = GetAllNumColumns() - 1;
    int max_row    = GetAllNumRows() - 1;
    IsDefault.PreSize( max_column, max_row );
    int column = max_column;
    for( ; column >= 0; column-- )
       Data[column].PreSize( max_row );
    for( column = 0; column <= max_column; column++) {
       for ( int row = 0; row <= max_row; row++) {
	    AllocExpr (row, column, FALSE, TRUE);
 	}
     }

    CheckNullReplace ();
}

EVO_PinType::
EVO_PinType () : BaseSymbol (EV_PIN_TYPE), BasePinTypeArray (BASE_SYMBOL_SHMINFO), PinGroup (),
                    Data (BASE_SYMBOL_SHMINFO), Constraint (), CellExpr (BASE_SYMBOL_SHMINFO),
		    CellReg (BASE_SYMBOL_SHMINFO, (int)FIRST_REG), CellFlag (BASE_SYMBOL_SHMINFO),
		    Type (NULL_PIN), IsDefault (BASE_SYMBOL_SHMINFO, 1),
		    CachedName (GetFullName (), BASE_SYMBOL_SHMINFO), 
		    MaxAbsExprs (BASE_SYMBOL_SHMINFO), CustomHWConstraints (BASE_SYMBOL_SHMINFO), PinTypeID(EV_CURTP -> AllocateObjectId(*this))
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVO_PinType::EVO_PinType ()");
    EVO_PinGroupExpr *expr = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr (this);
    tr_assert (expr != NULL);
    expr->GetJamPGID ();
    PinGroup = expr;

    EVP_BasePinType *bpt = CreateType (Type);
    tr_assert (bpt != NULL);
    BasePinTypeArray[Type] = *bpt;
    tr_assert (bpt->GetType () == Type); /* Unrecoverable error */
    bpt->ProcessCellList ();

    EVO_PTConstraint *cs = new(BASE_SYMBOL_SHMINFO) EVO_PTConstraint (*this);
    tr_assert (cs != NULL);
    Constraint = *cs;

    /* This block new's the Expr's so they are named,
     * then fills in default values.
     */
    int max_column = GetAllNumColumns() - 1;
    int max_row    = GetAllNumRows() - 1;
    IsDefault.PreSize( max_column, max_row );
    int column = max_column;
    for( ; column >= 0; column-- )
       Data[column].PreSize( max_row );
    for ( column = 0; column <= max_column; column++) {
       for ( int row = 0; row <= max_row; row++) {
	    AllocExpr (row, column, FALSE, TRUE);
	}
    }

}

EVO_PinType::
EVO_PinType (double) : BaseSymbol (CONSTRAINT_OBJ_NAME, EV_PIN_TYPE), BasePinTypeArray (BASE_SYMBOL_SHMINFO),
			PinGroup (), Data (BASE_SYMBOL_SHMINFO), Constraint (), CellExpr (BASE_SYMBOL_SHMINFO),
			CellReg (BASE_SYMBOL_SHMINFO, (int)FIRST_REG), CellFlag (BASE_SYMBOL_SHMINFO),
			IsDefault (BASE_SYMBOL_SHMINFO, 1), CachedName (GetFullName (), BASE_SYMBOL_SHMINFO), 
		        MaxAbsExprs (BASE_SYMBOL_SHMINFO), CustomHWConstraints (BASE_SYMBOL_SHMINFO), PinTypeID(EV_CURTP -> AllocateObjectId(*this))
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVO_PinType::EVO_PinType (double)");
    EVO_PinGroupExpr *expr = new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(this);
    tr_assert(expr != NULL);
    expr->GetJamPGID();
    PinGroup = expr;

    /* This block simply new's the Expr's so they are named,
     * it doesn't fill in default values.  This is up to the
     * ev_hwcs type when it is constructed.
     */
    int max_column = GetAllNumColumns() - 1;
    int max_row    = GetAllNumRows() - 1;
    IsDefault.PreSize( max_column, max_row );
    int column = max_column;
    for( ; column >= 0; column-- )
       Data[column].PreSize( max_row );
    for ( column = 0; column <= max_column; column++) {
       for ( int row = 0; row <= max_row; row++) {
	    AllocExpr (row, column, TRUE, FALSE);
	}
    }

    EVP_BasePinType *bpt = CreateType (END_PIN_TYPE); /* this is the EVP_HWCSPinType object */
    tr_assert (bpt != NULL);
    BasePinTypeArray[END_PIN_TYPE] = *bpt;
    tr_assert (bpt->GetType () == END_PIN_TYPE); /* Unrecoverable error */
    Type = END_PIN_TYPE;

    EVO_PTConstraint *cs = new(BASE_SYMBOL_SHMINFO) EVO_PTConstraint (*this);
    tr_assert (cs != NULL);
    Constraint = *cs;

    SetReserved();
}

EVO_PinType::
EVO_PinType(const EVO_PinType &other) : BaseSymbol(other), Type(other.Type),
			Data(other.Data, BASE_SYMBOL_SHMINFO), PinGroup(),
			BasePinTypeArray (other.BasePinTypeArray, BASE_SYMBOL_SHMINFO),
			Constraint (), CellExpr (BASE_SYMBOL_SHMINFO),
			CellReg (BASE_SYMBOL_SHMINFO, (int)FIRST_REG), CellFlag (BASE_SYMBOL_SHMINFO),
			IsDefault (other.IsDefault, BASE_SYMBOL_SHMINFO),
			CachedName (GetFullName (), BASE_SYMBOL_SHMINFO), PinTypeID(EV_CURTP -> AllocateObjectId(*this)),
		        MaxAbsExprs (BASE_SYMBOL_SHMINFO), CustomHWConstraints (BASE_SYMBOL_SHMINFO)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVO_PinType::EVO_PinType(const EVO_PinType &other)");
    /* help - need to deep copy Data, I think - must make sure all Expr's are named */

    EVO_PTConstraint *constraint = ((EVO_PinType&)other).Constraint.dref ();
    if (constraint != NULL) {
	Constraint = *new(BASE_SYMBOL_SHMINFO) EVO_PTConstraint (*constraint,*this);
    }

    EVO_PinGroupExpr *pge = ((EVO_PinType&)other).PinGroup.dref();
    if (pge != NULL) {
	PinGroup = *new(BASE_SYMBOL_SHMINFO) EVO_PinGroupExpr(*pge, this,
		EV_CURTP -> GetSharedStringTable ().Submit (EV_PIN_TYPE, PINTYPE_PINS_NAME));
    }

    int num_base = other.BasePinTypeArray.LargestDefined () + 1;
    BasePinTypeArray.PreSize (num_base);
    for (int aa = 0; aa < num_base; aa++) {
	EVP_BasePinType *otherbpt = other.BasePinTypeArray[aa].dref();
	if (otherbpt != NULL) {
	    EVP_BasePinType *bpt = CreateType ((ev_RTLS_pin_type) aa, *otherbpt);
	    if (bpt != NULL) {
		BasePinTypeArray[aa] = *bpt;
		tr_assert (bpt->GetType () == otherbpt->GetType ()); /* Unrecoverable error */
	    }
	}
    }

    int NumGenExpr = other.CellExpr.LargestDefined () + 1;
    CellExpr.PreSize (NumGenExpr);
    CellReg.PreSize (NumGenExpr);
    CellFlag.PreSize (NumGenExpr);
    for (int ii = 0; ii < NumGenExpr; ii++) {
	Expr *ee = other.CellExpr[ii].dref();
	if (ee != NULL) {
	    char buff[256];
	    sprintf(buff, "%s%d", CELL_EXPR_NAME, ii);
	    const SharedString *cell_expr_name =
		EV_CURTP -> GetSharedStringTable ().Submit (EV_PIN_TYPE, buff);
	    CellExpr[ii] = *new(BASE_SYMBOL_SHMINFO) Expr(*ee, *this, cell_expr_name);
	    CellReg[ii] = other.CellReg[ii];
	    CellFlag[ii] = other.CellFlag[ii];
	}
    }
}

EVO_PinType::
~EVO_PinType()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_13, 0, "EVO_PinType::~EVO_PinType()");
    int ii = 0;
    int num_arrays = Data.LargestDefined () + 1;
    for (ii = 0; ii < num_arrays; ii++) {
	ExprPtr *array = Data[ii].GetArray ();
	if (array != NULL) {
	    int length = Data[ii].LargestDefined () + 1;
	    for (int aa = 0; aa < length; aa++) {
		Expr *expr = array[aa].dref ();
		if (expr != NULL) {
		    delete expr;
		}
		Data[ii][aa].SetNull ();
	    }
	    Data[ii].Zap ();
	}
    }

    num_arrays = CustomHWConstraints.LargestDefined () + 1;
    for (ii = 0; ii < num_arrays; ii++) {
	ExprPtr *array = CustomHWConstraints[ii].GetArray ();
	if (array != NULL) {
	    int length = CustomHWConstraints[ii].LargestDefined () + 1;
	    for (int aa = 0; aa < length; aa++) {
		Expr *expr = array[aa].dref ();
		if (expr != NULL) {
		    delete expr;
		}
		CustomHWConstraints[ii][aa].SetNull ();
	    }
	    CustomHWConstraints[ii].Zap ();
	}
    }

    EVP_BasePinTypePtr *pt_array = BasePinTypeArray.GetArray ();
    if (pt_array != NULL) {
	int pt_length = BasePinTypeArray.LargestDefined () + 1;
	for (int aa = 0; aa < pt_length; aa++) {
	    EVP_BasePinType *pt_ptr = pt_array[aa].dref ();
	    if (pt_ptr != NULL) {
		pt_ptr->Destruct();
	    }
	    BasePinTypeArray[aa].SetNull ();
	}
    }

    int num_expr = MaxAbsExprs.LargestDefined() + 1;
    for (ii = 0; ii < num_expr; ii++) {
    	Expr *ee = MaxAbsExprs[ii].dref();
	if (ee != NULL) {
	    delete ee;
	    MaxAbsExprs[ii].SetNull();
	}
    }

    EVO_PTConstraint *cs = Constraint.dref();
    if (cs != NULL) {
	delete cs;
	Constraint.SetNull ();
    }

    RemoveCellList ();

    EVO_PinGroupExpr *pg = PinGroup.dref();
    if (pg != NULL) {
	delete pg;
	PinGroup.SetNull ();
    }

    if (!CachedName.IsNull ()) {
	CachedName.free ();
    }

    EV_CURTP->DeallocateObjectId(PinTypeID);
    EV_CURTP->SetChangeFlags (EVG_LB_NEEDS_RESOLVE);
}

unsigned int EVO_PinType::
GetPinTypeID() const
{
    return PinTypeID;
}

bool EVO_PinType::
SetType (ev_RTLS_pin_type type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_14, 0, "EVO_PinType::SetType (ev_RTLS_pin_type type)");
    bool ret = FALSE;
    /* must check if someone is trying to set the type to ev_hwcs or changing the type of the ev_hwcs object */
    if ((type < END_PIN_TYPE) && (Type < END_PIN_TYPE)) {
	if (BasePinTypeArray[type].IsNull ()) {
	    EVP_BasePinType *bpt = CreateType (type);
	    if (bpt != NULL) {
		BasePinTypeArray[type] = *bpt;
		tr_assert (bpt->GetType () == type); /* Unrecoverable error */
		Type = type;
		ret = TRUE;
	    }
	}
	else if (Type != type) { /* check for no change */
	    Type = type;
	    ret = TRUE;
	}
	if (ret == TRUE) {
	    /* RemoveCellList should be redundant with the following call to
	     * ProcessCellList, but it must be called, so consider this insurance.
	     */
	    RemoveCellList (); 
	    ProcessCellList ();
	    UpdateConstraint ();
		EV_CURTP->SetChangeFlags (EVG_LB_NEEDS_RESOLVE);
	}
    }
    return ret;
}

ev_RTLS_pin_type EVO_PinType::
GetType () const
{
    TR_DEBUG2 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetType () = %s (%s)", GetPinTypeName (Type), EV_NS(GetFullName ()));
    return Type;
}

EVP_BasePinType *EVO_PinType::
CreateType (ev_RTLS_pin_type type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::CreateType (ev_RTLS_pin_type type)");
    switch (type) {
	case NORMAL_PIN:
	    return new(BASE_SYMBOL_SHMINFO) EVP_DigitalPinType (*this);
	case ANALOG_PIN:
	    return new(BASE_SYMBOL_SHMINFO) EVP_DSPPinType (*this);
	case RESOURCE_PIN:
	    return new(BASE_SYMBOL_SHMINFO) EVP_ResourcePinType (*this);
	case POWER_PIN:
	    return new(BASE_SYMBOL_SHMINFO) EVP_VIPinType (*this);
	case SERDES_PIN:
	    return new(BASE_SYMBOL_SHMINFO) EVP_SerDesPinType (*this);
	case RF_PORT_PIN:
	    return new(BASE_SYMBOL_SHMINFO) EVP_RFPinType (*this);
	case TMU_PIN:
	    return new(BASE_SYMBOL_SHMINFO) EVP_TMUPinType (*this);
	case CBIT_PIN:
	case NULL_PIN:
	case GROUND_PIN:
	    return new(BASE_SYMBOL_SHMINFO) EVP_BasePinType (*this, type);
	case END_PIN_TYPE:
	    return new(BASE_SYMBOL_SHMINFO) EVP_HWCSPinType (*this);
	default:
	    return NULL;
    }
}

EVP_BasePinType *EVO_PinType::
CreateType (ev_RTLS_pin_type type, EVP_BasePinType &other)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::CreateType (ev_RTLS_pin_type type, EVP_BasePinType &other)");
    switch (type) {
	case NORMAL_PIN:
	{
	    EVP_DigitalPinType *digpt = GetDigitalPinType (FALSE);
	    if (digpt != NULL) {
		return new(BASE_SYMBOL_SHMINFO) EVP_DigitalPinType (*digpt, *this);
	    }
	    break;
	}
	case ANALOG_PIN:
	{
	    EVP_DSPPinType *anapt = GetAnalogPinType (FALSE);
	    if (anapt != NULL) {
		return new(BASE_SYMBOL_SHMINFO) EVP_DSPPinType (*anapt, *this);
	    }
	    break;
	}
	case RESOURCE_PIN:
	{
	    EVP_ResourcePinType *respt = GetResourcePinType (FALSE);
	    if (respt != NULL) {
		return new(BASE_SYMBOL_SHMINFO) EVP_ResourcePinType (*respt, *this);
	    }
	    break;
	}
	case POWER_PIN:
	{
	    EVP_VIPinType *powpt = GetVIPinType (FALSE);
	    if (powpt != NULL) {
		return new(BASE_SYMBOL_SHMINFO) EVP_VIPinType (*powpt, *this);
	    }
	    break;
	}
	case SERDES_PIN:
	{
	    EVP_SerDesPinType *digpt = GetSerDesPinType (FALSE);
	    if (digpt != NULL) {
		return new(BASE_SYMBOL_SHMINFO) EVP_SerDesPinType (*digpt, *this);
	    }
	    break;
	}
	case RF_PORT_PIN:
	{
	    EVP_RFPinType *rfpt = GetRFPinType(FALSE);
	    if (rfpt)
		return new(BASE_SYMBOL_SHMINFO) EVP_RFPinType(*rfpt, *this);
	    break;
	}
	case TMU_PIN:
	{
	    EVP_TMUPinType *tmupt = GetTMUPinType(FALSE);
	    if (tmupt)
		return new(BASE_SYMBOL_SHMINFO) EVP_TMUPinType(*tmupt, *this);
	    break;
	}
	case CBIT_PIN:
	case NULL_PIN:
	case GROUND_PIN:
	{
	    return new(BASE_SYMBOL_SHMINFO) EVP_BasePinType (other, *this);
	}
	case END_PIN_TYPE:
	{
	    EVP_HWCSPinType *hwcspt = GetHWCSPinType (FALSE);
	    if (hwcspt != NULL) {
		return new(BASE_SYMBOL_SHMINFO) EVP_HWCSPinType (*hwcspt, *this);
	    }
	    break;
	}
	default:
	    return NULL;
    }
    return NULL;
}

const Expr *EVO_PinType::
GetUserAbsMaxExpr (int row) const
{
    if ((row >= 0) && (row < MaxAbsExprs.GetSize())) {
	
	Expr *ee = MaxAbsExprs[row].dref();
	return ee;
    }
    return NULL;
}

void EVO_PinType::
UpdateHardwareConstraintExpr(int hw_type, int row, double min, double max)
{
    const char *hw_name = UTL_RESOURCE_MANAGER_PORTAL::instance() -> GetHardwareTypeName(hw_type);
    if ((hw_name != NULL) && (row >= 0) && (row < EVP_NumAllConstraint)) {
	int offs = hw_type * 2;
	Expr *emax = CustomHWConstraints[row][offs + EVP_ColumnMax].dref();
	Expr *emin = CustomHWConstraints[row][offs + EVP_ColumnMin].dref();
	bool InitCS = false;
	if ((emax == NULL) || (emax == NULL)) {
	    const SharedString *hw_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, hw_name);
	    const SharedString *row_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetAllRowName (row));
	    const SharedString *column_string = NULL;
	    if (emin == NULL) {
	    	column_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetAllColumnName (EVP_ColumnMin));
	    	emin = new(BASE_SHMINFO) Expr(*this, hw_string, row_string, column_string);
	    	CustomHWConstraints[row][offs + EVP_ColumnMin] = *emin;
		emin->FixType (evp_AllPinTypeData[row].Unit);
		emin->SetJamOnly();
	    }
	    if (emax == NULL) {
	    	column_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetAllColumnName (EVP_ColumnMax));
	    	emax = new(BASE_SHMINFO) Expr(*this, hw_string, row_string, column_string);
	    	CustomHWConstraints[row][offs + EVP_ColumnMax] = *emax;
		emax->FixType(evp_AllPinTypeData[row].Unit);
		emax->SetJamOnly();
	    }
	    InitCS = true;
	}
        emin -> Jam(min);
        emax -> Jam(max);
	if (InitCS) {
	    EVO_PTConstraint* ptc = GetConstraintNC();
	    if (ptc != NULL)
	        ptc->InitializeConstraints();
	}
    }
}

void EVO_PinType::
UpdateMaxAbsExpr(int row)
{
    char buff[8192];
    bool GenExpr = false;
    if ((GetIsDefault(row, EVP_ColumnMin) == FALSE) && (GetIsDefault(row, EVP_ColumnMax) == FALSE)) {               // both defined
        Expr *ee1 = GetDataExpr(row, EVP_ColumnMin);
        Expr *ee2 = GetDataExpr(row, EVP_ColumnMax);
        if ((ee1 != NULL) && (ee2 != NULL)) {
            sprintf(buff, "max(fabs(%s),fabs(%s))", ee1 -> GetName(), ee2 -> GetName());
	    GenExpr = true;
        }
    }
    else if ((GetIsDefault(row, EVP_ColumnMin) == TRUE) && (GetIsDefault(row, EVP_ColumnMax) == FALSE)) {   // max defined only
        Expr *ee2 = GetDataExpr(row, EVP_ColumnMax);
        if (ee2 != NULL) {
            sprintf(buff, "fabs(%s)", ee2 -> GetName());
	    GenExpr = true;
        }
    }
    else if ((GetIsDefault(row, EVP_ColumnMin) == FALSE) && (GetIsDefault(row, EVP_ColumnMax) == TRUE)) {   // min defined only
        Expr *ee1 = GetDataExpr(row, EVP_ColumnMin);
        if (ee1 != NULL) {
            sprintf(buff, "fabs(%s)", ee1 -> GetName());
	    GenExpr = true;
        }
    }
    Expr *ma_expr = MaxAbsExprs[row].dref();
    if (GenExpr) {
	if (ma_expr == NULL) {
	    const SharedString *row_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetAllRowName (row));
	    const SharedString *abs_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, "MaxAbsolute");
	    ma_expr = new(BASE_SHMINFO) Expr(*this, row_string, abs_string);
	    MaxAbsExprs[row] = *ma_expr;
	}
	ma_expr -> Change(buff);
	ma_expr -> SetStatusFlag(ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
    }
}

bool EVO_PinType::
ValidDirection () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::ValidDirection () (%s)", EV_NS(GetFullName ()));
    if (!BasePinTypeArray[Type].IsNull ()) {
	return BasePinTypeArray[Type]->ValidDirection ();
    }
    return FALSE;
}

void EVO_PinType::
SetDirection (ev_RTLS_pin_direction direction)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::SetDirection (ev_RTLS_pin_direction direction) (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	base_ptr->SetDirection (direction);
	UpdateConstraint ();
    }
}

ev_RTLS_pin_direction EVO_PinType::
GetDirection () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetDirection () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->GetDirection ();
    }
    return PD_NC;
}

int EVO_PinType::
GetNumDirections ()
{
    return EV_DIM (evp_AllDirectionName);
}

const char *EVO_PinType::
GetDirectionName (int index)
{
    if ((index >= 0) && (index < GetNumDirections ())) {
	return evp_AllDirectionName[index].Name;
    }
    return "Unknown";
}

const char *EVO_PinType::
GetDirectionName (ev_RTLS_pin_direction direction)
{
    return GetDirectionName (GetDirectionIndex (direction));
}

ev_RTLS_pin_direction EVO_PinType::
GetDirectionValue (int index)
{
    if ((index >= 0) && (index < GetNumDirections ())) {
	return evp_AllDirectionName[index].Direction;
    }
    return PD_NC;
}

int EVO_PinType::
GetDirectionIndex (const char *direction)
{
    if (direction != NULL) {
	for (int ii = 0; ii < GetNumDirections (); ii++) {
	    if (!strcmp (evp_AllDirectionName[ii].Name, direction)) {
		return ii;
	    }
	}
	/* Now check the list of exceptions */
	return GetPinTypeDirEx (direction);
    }
    return -1;
}

struct EVP_PinTypeDirEx {
    const char *String;
    ev_RTLS_pin_direction NewDir;
};

EVP_PinTypeDirEx EVP_PTDirEx[] = {
    { "FreeRun", INPUT_PIN },
    { "Gated",   INPUT_PIN }
};

int EVO_PinType::
GetPinTypeDirEx (const char *direction)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetPinTypeDirEx (const char *direction = %s)",
	    EV_NS(direction != NULL ? direction : "NULL"));
    if (direction != NULL) {
	for (int ii = 0; ii < EV_DIM (EVP_PTDirEx); ii++) {
	    if (!strcmp (EVP_PTDirEx[ii].String, direction)) {
		return GetDirectionIndex (GetDirectionName (EVP_PTDirEx[ii].NewDir));
	    }
	}
    }
    return -1;
}

int EVO_PinType::
GetDirectionIndex (ev_RTLS_pin_direction direction)
{
    for (int ii = 0; ii < GetNumDirections (); ii++) {
	if (evp_AllDirectionName[ii].Direction == direction) {
	    return ii;
	}
    }
    return -1;
}


bool EVO_PinType::
ValidMux () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::ValidMux () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->ValidMux ();
    }
    return FALSE;
}

void EVO_PinType::
SetMux (bool mux)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::SetMux (bool mux) (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	base_ptr->SetMux (mux);
	UpdateConstraint ();
    }
}

bool EVO_PinType::
GetMux () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetMux () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->GetMux ();
    }
    return FALSE;
}

void EVO_PinType::
SetManagedPower (bool managed)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::SetManagedPower (bool managed) (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	base_ptr->SetManagedPower (managed);
	UpdateConstraint ();
    }
}

bool EVO_PinType::
GetManagedPower () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetManagedPower () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->GetManagedPower ();
    }
    return FALSE;
}

bool EVO_PinType::
ValidCoupling () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::ValidCoupling () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->ValidCoupling ();
    }
    return FALSE;
}

void EVO_PinType::
SetCoupling (EVP_Coupling coupling)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::SetCoupling (EVP_Coupling coupling) (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	base_ptr->SetCoupling (coupling);
    }
}

EVP_Coupling EVO_PinType::
GetCoupling () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetCoupling () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->GetCoupling ();
    }
    return EVP_COUPLING_DC;
}

int EVO_PinType::
GetNumCouplings ()
{
    return EV_DIM (evp_AllCouplingName);
}

const char *EVO_PinType::
GetCouplingName (int index)
{
    if ((index >= 0) && (index < GetNumCouplings ())) {
	return evp_AllCouplingName[index].Name;
    }
    return "Unknown";
}

const char *EVO_PinType::
GetCouplingName (EVP_Coupling coupling)
{
    return GetCouplingName (GetCouplingIndex (coupling));
}

EVP_Coupling EVO_PinType::
GetCouplingValue (int index)
{
    if ((index >= 0) && (index < GetNumCouplings ())) {
	return evp_AllCouplingName[index].Coupling;
    }
    return EVP_COUPLING_DC;
}

int EVO_PinType::
GetCouplingIndex (const char *coupling)
{
    if (coupling != NULL) {
	for (int ii = 0; ii < GetNumCouplings (); ii++) {
	    if (!strcmp (evp_AllCouplingName[ii].Name, coupling)) {
		return ii;
	    }
	}
    }
    return 0; // Return the default index
}

int EVO_PinType::
GetCouplingIndex (EVP_Coupling coupling)
{
    for (int ii = 0; ii < GetNumCouplings (); ii++) {
	if (evp_AllCouplingName[ii].Coupling == coupling) {
	    return ii;
	}
    }
    return 0; // Return the default index
}

bool EVO_PinType::
ValidSyncWord () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::ValidSyncWord () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->ValidSyncWord ();
    }
    return FALSE;
}

void EVO_PinType::
SetSyncWord (const char* sword)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::SetSyncWord (EVP_Coupling coupling) (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	base_ptr->SetSyncWord (sword);
    }
}

const Expr* EVO_PinType::
GetSyncWord () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetSyncWord () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->GetSyncWord ();
    }
    return NULL;
}

const char* EVO_PinType::
GetSyncWordString () const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetSyncWordString () (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->GetSyncWordString ();
    }
    return "";
}

int EVO_PinType::
GetNumBehaviorFlags() const
{
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref();
    if (base_ptr != NULL)
	return base_ptr->GetNumBehaviorFlags();
    return 0;
}

const char *EVO_PinType::
GetBehaviorFlagName(int row) const
{
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref();
    if (base_ptr != NULL)
	return base_ptr->GetBehaviorFlagName(row);
    return "";
}

const char *EVO_PinType::
GetBehaviorFlagDesc(int row) const
{
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref();
    if (base_ptr != NULL)
	return base_ptr->GetBehaviorFlagDesc(row);
    return "";
}

bool EVO_PinType::
GetBehaviorFlag(int row) const
{
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref();
    if (base_ptr != NULL)
	return base_ptr->GetBehaviorFlag(row);
    return false;
}

void EVO_PinType::
SetBehaviorFlag(int row, bool value)
{
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref();
    if (base_ptr != NULL)
	base_ptr->SetBehaviorFlag(row, value);
}

bool EVO_PinType::
SetValue (int row, int column, const char *value)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::SetValue (int row, int column, const char *value) (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->SetValue (row, column, value);
    }
    return FALSE;
}

const Expr *EVO_PinType::
GetUserExpr (int row, int column) const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetUserExpr (int row, int column) (%s)", EV_NS(GetFullName ()));
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->GetUserExpr (row, column);
    }
    return NULL;
}

void EVO_PinType::
AllocExpr (int row, int column, bool jam, bool initialize)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::AllocExpr (int row, int column, bool jam, bool initialize) (%s)", EV_NS(GetFullName ()));
    if ((row >= 0) && (row < GetAllNumRows ()) && (column >= 0) && (column < GetAllNumColumns ())) {
	Expr *expr = GetDataExpr (row, column);
	if (expr == NULL) {
	    const SharedString *row_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetAllRowName (row));
	    const SharedString *column_string = EV_CURTP->GetSharedStringTable ().Submit (EV_PIN_TYPE, GetAllColumnName (column));
	    expr = CreateDataExpr (row, row_string, column, column_string);
	    if (expr != NULL) {
		expr->FixType (evp_AllPinTypeData[row].Unit);
		if (initialize) {
		    char initial_value[EVO_PTConstraint::SCRATCH_BUF_LEN];
		    bool good_value = GetDefaultString (row, column, initial_value);
		    if (good_value) {
			expr->Change (initial_value);
		    }
		}
		if (jam) {
		    expr->SetJamOnly ();
		}
		expr->SetStatusFlag (ExprStatusType(SYSTEM_DEFINED_TYPE | SYSTEM_DEFAULTED_VALUE));
		SetIsDefault (row, column, TRUE);
	    }
	}
	if (evp_AllPinTypeData[row].Atomic)
	    EV_CURTP->SetChangeFlags (EVG_LB_NEEDS_RESOLVE);
	else
	    EV_CURTP->SetChangeFlags (EVG_PIN_TYPE_CHANGE);
    }
}

Expr *EVO_PinType::
CreateDataExpr (int row, const SharedString *row_string, int column, const SharedString *column_string)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::CreateDataExpr (int row, const SharedString *row_string, int column, const SharedString *column_string) (%s)", EV_NS(GetFullName ()));
    Expr *expr = new (BASE_SYMBOL_SHMINFO) Expr (*this, row_string, column_string);
    if (expr != NULL) {
	Data[column][row] = *expr;
    }
    return expr;
}

Expr *EVO_PinType::
GetDataExpr (int row, int column)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetDataExpr (int row, int column) (%s)", EV_NS(GetFullName ()));
    if (!Data[column][row].IsNull ()) {
	return Data[column][row].dref ();
    }
    return NULL;
}

const Expr *EVO_PinType::
GetDataExprConst (int row, int column) const
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetDataExprConst (int row, int column) (%s)", EV_NS(GetFullName ()));
    if (!Data[column][row].IsNull ()) {
	return Data[column][row].dref ();
    }
    return NULL;
}

void EVO_PinType::
DeleteConstraint (int row, int column)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_15, 0, "EVO_PinType::DeleteConstraint (int row, int column) (%s)", EV_NS(GetFullName ()));
    EVO_PTConstraint *cs = GetConstraintNC ();
    if (cs != NULL) {
	bool min = (bool)(column == (int) EVP_ColumnMin);
	cs->DelConstraint (row, min);
	EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
	if (base_ptr != NULL) {
	    base_ptr->ProcessCellList ();
	}
    }
}

void EVO_PinType::
AddConstraint (int row, int column)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_15, 0, "EVO_PinType::AddConstraint (int row, int column) (%s)", EV_NS(GetFullName ()));
    EVO_PTConstraint *cs = GetConstraintNC ();
    if (cs != NULL) {
	bool min = (bool)(column == (int) EVP_ColumnMin);
	cs->AddConstraint (row, min);
	EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
	if (base_ptr != NULL) {
	    base_ptr->ProcessCellList ();
	}
    }
}

void EVO_PinType::
UpdateConstraint ()
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_15, 0, "EVO_PinType::UpdateConstraint () (%s)", EV_NS(GetFullName ()));
    EVO_PTConstraint *cs = Constraint.dref ();
    if (cs != NULL) {
	cs->UpdateType ();
    }
    EV_CURTP->SetChangeFlags (EVG_PIN_TYPE_CHANGE);
}

#define CONSTRAINT_NAME "CS"

static void StuffHWConstraintExpr (char *buff, const char *name, int row, int column)
{
    tr_assert(buff != NULL);
    const char* row_name = EVO_PinType::GetAllRowName (row);
    const char* column_name = EVO_PinType::GetAllColumnName (column);
    sprintf(buff, "%s.%s_%s_%s", EV_NS(name), CONSTRAINT_NAME, EV_NS(row_name), EV_NS(column_name));
}


bool EVO_PinType::
GetDefaultString (int row, int column, char *buff, int factor)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetDefaultString (int row, int column, char *buff, int factor)");
    bool ret = FALSE;
    if (buff != NULL) {
	if ((row >= 0) && (row < GetAllNumRows ()) && (column >= 0) && (column < GetAllNumColumns ())) {
	    const evp_TSPinTypeData *data = GetAllPinTypeData ();
	    if (data != NULL) {
		EVP_AllConstraint constraint = data[row].Constraint;
		EVP_AllColumn min_max = (EVP_AllColumn) column;
		if ((GetType() == POWER_PIN) && (constraint == EVP_PinCurrent)) {
		    if (min_max == EVP_ColumnMin) {
			if (factor > 1)
			    sprintf (buff, "-(evDefPower(%s.%s)*%d)", EV_NS(GetFullName ()), PINTYPE_PINS_NAME, factor);
			else
			    sprintf (buff, "-(evDefPower(%s.%s))", EV_NS(GetFullName ()), PINTYPE_PINS_NAME);
		    }
		    else {
			if (factor > 1)
			    sprintf (buff, "evDefPower(%s.%s)*%d", EV_NS(GetFullName ()), PINTYPE_PINS_NAME, factor);
			else
			    sprintf (buff, "evDefPower(%s.%s)", EV_NS(GetFullName ()), PINTYPE_PINS_NAME);
		    }
		    ret = TRUE;
		}
		else if ((GetType() == POWER_PIN) && (constraint == EVP_PinVoltage)) {
		    if (min_max == EVP_ColumnMin) {
			if (factor > 1)
			    sprintf (buff, "-(evDefVcc(%s.%s)*%d)", EV_NS(GetFullName ()), PINTYPE_PINS_NAME, factor);
			else
			    sprintf (buff, "-(evDefVcc(%s.%s))", EV_NS(GetFullName ()), PINTYPE_PINS_NAME);
		    }
		    else {
			if (factor > 1)
			    sprintf (buff, "evDefVcc(%s.%s)*%d", EV_NS(GetFullName ()), PINTYPE_PINS_NAME, factor);
			else
			    sprintf (buff, "evDefVcc(%s.%s)", EV_NS(GetFullName ()), PINTYPE_PINS_NAME);
		    }
		    ret = TRUE;
		}
		else {
		    StuffHWConstraintExpr(buff, GetFullName(), row, column);
		    ret = TRUE;
		}
	    }
	}
    }
    return ret;
}

EVP_BasePowerPinType *EVO_PinType::
GetBasePowerPinType ()
{
    if (Type == POWER_PIN)
	return (EVP_BasePowerPinType *)(BasePinTypeArray[Type].dref ());
    return NULL;
}

EVP_DigitalPinType *EVO_PinType::
GetDigitalPinType (bool use_type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetDigitalPinType (bool use_type)");
    if ((Type == NORMAL_PIN) || (use_type == FALSE)) {
	return (EVP_DigitalPinType *)(BasePinTypeArray[NORMAL_PIN].dref ());
    }
    return NULL;
}

EVP_DSPPinType *EVO_PinType::
GetAnalogPinType (bool use_type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetAnalogPinType (bool use_type)");
    if ((Type == ANALOG_PIN) || (use_type == FALSE)) {
	return (EVP_DSPPinType *)(BasePinTypeArray[ANALOG_PIN].dref ());
    }
    return NULL;
}

EVP_SerDesPinType *EVO_PinType::
GetSerDesPinType (bool use_type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetSerDesPinType (bool use_type)");
    if ((Type == SERDES_PIN) || (use_type == FALSE)) {
	return (EVP_SerDesPinType *)(BasePinTypeArray[SERDES_PIN].dref ());
    }
    return NULL;
}

EVP_RFPinType *EVO_PinType::
GetRFPinType(bool use_type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetRFPinType(bool use_type)");
    if (Type == RF_PORT_PIN || use_type == FALSE)
	return (EVP_RFPinType *)(BasePinTypeArray[RF_PORT_PIN].dref());
    return NULL;
}

EVP_ResourcePinType *EVO_PinType::
GetResourcePinType (bool use_type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetResourcePinType (bool use_type)");
    if ((Type == RESOURCE_PIN) || (use_type == FALSE)) {
	return (EVP_ResourcePinType *)(BasePinTypeArray[RESOURCE_PIN].dref ());
    }
    return NULL;
}

EVP_VIPinType *EVO_PinType::
GetVIPinType (bool use_type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetVIPinType (bool use_type)");
    if ((Type == POWER_PIN) || (use_type == FALSE)) {
	return (EVP_VIPinType *)(BasePinTypeArray[POWER_PIN].dref ());
    }
    return NULL;
}

EVP_HWCSPinType *EVO_PinType::
GetHWCSPinType (bool use_type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetHWCSPinType (bool use_type)");
    if ((Type == END_PIN_TYPE) || (use_type == FALSE)) {
	return (EVP_HWCSPinType *)(BasePinTypeArray[END_PIN_TYPE].dref ());
    }
    return NULL;
}

EVP_TMUPinType *EVO_PinType::
GetTMUPinType(bool use_type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetTMUPinType(bool use_type)");
    if (Type == TMU_PIN || use_type == FALSE)
	return (EVP_TMUPinType *)(BasePinTypeArray[TMU_PIN].dref());
    return NULL;
}

int EVO_PinType::
GetNumRows () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetNumRows ()");
    return GetNumRows (Type);
}

int EVO_PinType::
GetPGID () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetPGID ()");
    EVO_PinGroupExpr *group = PinGroup.dref();
    if (group != NULL) {
	int pgid = group->GetPGID();
	if (IS_PGID (pgid)) {
	    return pgid;
	}
    }
    return (int)(EV_Pgid::NIL);
}

EVO_PinGroupExpr *EVO_PinType::
GetPinGroupExpr ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetPinGroupExpr ()");
    EVO_PinGroupExpr *group = PinGroup.dref();
    if (group != NULL) {
	return group;
    }
    return NULL;
}

const EVO_PTConstraint *EVO_PinType::
GetConstraint () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetConstraint ()");
    return Constraint.dref();
}

EVO_PTConstraint *EVO_PinType::
GetConstraintNC ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetConstraintNC ()");
    return Constraint.dref();
}

bool EVO_PinType::
Validate () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::Validate ()");
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL) {
	return base_ptr->Validate ();
    }
    return FALSE;
}

void EVO_PinType::
UpdatePins (int *pins, int num_pins)
{
    RemoveCellList();
    EV_Pgid pgid = GetPGID();
    if (pgid.IsGroup()) {
	pgid.Clear();
	if (pins != NULL) {
	    for (int ii = 0; ii < num_pins; ii++)
	    	pgid += EV_Pgid(pins[ii]);
	}
	if (num_pins > 0) {
	    EVO_PTConstraint* ptc = GetConstraintNC();
	    if (ptc)
	        ptc->InitializeConstraints();
	    AddCellList();
	}
    }
}

double EVO_PinType::
GetMaxCurrent () const
{
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL)
	return base_ptr->GetMaxCurrent ();
    return 0.0;
}

void EVO_PinType::
RemoveCellList ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVO_PinType::RemoveCellList ()");
    EVO_PinGroupExpr *pg = PinGroup.dref();
    int NumGenExpr = CellExpr.LargestDefined () + 1;
    for (int aa = 0; aa < NumGenExpr; aa++) {
	Expr *ex = CellExpr[aa].dref();
	if (ex != NULL) {
	    EV_CURTP->GetPTRanges().RemoveHwCell(pg, (reg_names)CellReg[aa], CellFlag[aa]);
	    EV_CURTP->GetPTOneTime().RemoveHwCell(pg, (reg_names)CellReg[aa], CellFlag[aa]);
	    delete ex;
	    CellExpr[aa].SetNull();
	    CellReg.Zap (aa);
	    CellFlag.Zap (aa);
	}
    }
}

void EVO_PinType::
AddCellList ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVO_PinType::AddCellList ()");
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL)
	base_ptr->AddCellList ();
}

void EVO_PinType::
ProcessCellList ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_15, 0, "EVO_PinType::ProcessCellList ()");
    EVP_BasePinType *base_ptr = BasePinTypeArray[Type].dref ();
    if (base_ptr != NULL)
	base_ptr->ProcessCellList ();
}

const char *EVO_PinType::
GetRowName (int row) const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetRowName (int row)");
    return GetRowName (Type, row);
}

int EVO_PinType::
GetNumColumns () const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetNumColumns ()");
    return GetNumColumns (Type);
}

const char *EVO_PinType::
GetColumnName (int column) const
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetColumnName (int column)");
    return GetColumnName (Type, column);
}

bool EVO_PinType::
IsUserExpr (int row, int column) const
{
    bool ret = FALSE;
    if ((row >= 0) && (row < GetAllNumRows ()) && (column >= 0) && (column < GetAllNumColumns ())) {
	const Expr *expr =  GetDataExprConst (row, column);
	if (expr != NULL) {
	    if (!GetIsDefault (row, column)) {
		ret = TRUE;
	    }
	}
    }
    TR_DEBUG4 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::IsUserExpr (int row = %d, int column = %d) = %s (%s)",
	    row, column, ret ? "TRUE" : "FALSE", EV_NS(GetFullName ()));
    return ret;
}

bool EVO_PinType::   
GetIsDefault (int row, int column) const
{
    bool ret = TRUE;
    if ((row >= 0) && (row < GetAllNumRows ()) && (column >= 0) && (column < GetAllNumColumns ())) {
	ret = (bool)IsDefault[column][row];
    }
    return ret;
}

void EVO_PinType::   
SetIsDefault (int row, int column, bool def)
{
    if ((row >= 0) && (row < GetAllNumRows ()) && (column >= 0) && (column < GetAllNumColumns ())) {
	IsDefault[column][row] = def;
    }
}

void EVO_PinType::
DebugDump__vtl (FILE *file, unsigned int indent, const char*) const
{
    fprintf (file, "%sDump of EVO_PinType %s %s\n", EV_NS(Indent (indent)), EV_NS(GetFullName()), EV_NS(to_cmd_line()));
    BaseSymbol::DebugDump__vtl(file,indent+2);

    indent++;

    fprintf (file, "\n%sAll PinTypes in BasePinTypeArray\n", EV_NS(Indent (indent)));
    fprintf (file, "%s--------------------------------\n", EV_NS(Indent (indent)));
    for (int type = 0; type < GetNumPinTypes (); type++) {
	EVP_BasePinType *bpt = BasePinTypeArray[type].dref ();
	const char *active_type = " ";
	if (type == (int)Type) {
	    active_type = "*";
	}
	fprintf (file, "%s%s%s = %s\n", EV_NS(Indent (indent)), active_type,
		EV_NS(GetPinTypeName ((ev_RTLS_pin_type) type)), (bpt == NULL) ? "NULL" : "DEFINED");
    }
    fprintf (file, "\n%sCurrent Set Type: %s\n", EV_NS(Indent (indent)), EV_NS(GetPinTypeName (Type)));
    fprintf (file, "%s--------------------------------\n", EV_NS(Indent (indent)));
    EVP_BasePinType *bpt = BasePinTypeArray[Type].dref ();
    if (bpt != NULL) {
	bpt->DebugDump (file, indent, NULL);
    }
    fprintf (file, "\n%sDump of EVO_PinType: %s Cell Exprs\n", EV_NS(Indent (indent)), EV_NS(GetPinTypeName (Type)));  //SPR 161389 
    fprintf (file, "%s--------------------------------\n", EV_NS(Indent (indent)));

    int NumGenExpr = CellExpr.LargestDefined () + 1;
    for (int aa = 0; aa < NumGenExpr; aa++) {
	Expr *ex = CellExpr[aa].dref();
	if (ex != NULL) {
	    fprintf (file, "%sCellExpr[%d] = %s\n", EV_NS(Indent (indent)), aa, EV_NS(ex->GetString ()));
	}
    }

    fprintf (file, "\n\n%sDump of PTRanges\n", EV_NS(Indent (indent)));
    EV_CURTP -> GetPTRanges().DebugDump (file, indent);

    indent--;

    fprintf (file, "%sEnd of Dump EVO_PinType (%s) 0x%0*tX\n", EV_NS(Indent (indent)), Id (), int(sizeof(EVO_PinType*) << 1), (uintptr_t)this);	// 32_to_64_porting
}

void EVO_PinType::
DebugDump_dbg () const
{
    DebugDump__vtl (stderr, 0, NULL);
}

/***********************************************************************
 *                      EVO_PinType class                           *
 *                     static member functions                         *
 ***********************************************************************/

int EVO_PinType::
GetNumPinTypes ()
{
    return EV_DIM (EVP_AllPinTypes);
}

const char *EVO_PinType::
GetPinTypeName (ev_RTLS_pin_type type)
{
    switch (type) {
	case NORMAL_PIN:
	    return "DigitalPin";
	case ANALOG_PIN:
	    return "DSPPin";
	case RESOURCE_PIN:
	    return "ResourcePin";
	case POWER_PIN:
	    return "VIPin";
	case CBIT_PIN:
	    return "CBitPin";
	case NULL_PIN:
	    return "NullPin";
	case GROUND_PIN:
	    return "GroundPin";
	case SERDES_PIN:
	    return "SerDesPin";
        case RF_PORT_PIN:
	    return "RFPin";
        case TMU_PIN:
	    return "TMUPin";
	case END_PIN_TYPE:
	default:
	    return "Unknown";
    }
}

const char *EVO_PinType::
GetPinTypeNameAIO (ev_RTLS_pin_type type)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetPinTypeNameAIO (ev_RTLS_pin_type type)");
    switch (type) {
	case NORMAL_PIN:
	    return "DigitalPin";	// was Digital
	case ANALOG_PIN:
	    return "DSPPin";		// was DSP
	case RESOURCE_PIN:
	    return "ResourcePin"; 	// was Resource
	case POWER_PIN:
	    return "VIPin";		// was VI
	case CBIT_PIN:
	    return "CBitPin";		// was CBit
	case NULL_PIN:
	    return "NullPin";
	case GROUND_PIN:
	    return "GroundPin";		// was Gnd
	case SERDES_PIN:
	    return "SerDesPin";		// was SerDes
        case RF_PORT_PIN:
	    return "RFPin";		// was RF
        case TMU_PIN:
	    return "TMUPin";
	case END_PIN_TYPE:
	default:
	    return "__Unknown";
    }
}

ev_RTLS_pin_type EVO_PinType::
GetPinTypeType (int index)
{
    if ((index >= 0) && (index < GetNumPinTypes ()))
	return EVP_AllPinTypes[index];
    if (index == END_PIN_TYPE)
	return END_PIN_TYPE;
    return PT_NC;
}

int EVO_PinType::
GetPinTypeIndex (const char *pintype)
{
    if (pintype != NULL) {
	for (int ii = 0; ii < GetNumPinTypes (); ii++) {
	    if (!strcmp (GetPinTypeName (EVP_AllPinTypes[ii]), pintype)) {
		return ii;
	    }
	}
    }
    return -1;
}

int EVO_PinType::
GetPinTypeIndexAIO (const char *pintype, int &flags)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetPinTypeIndexAIO (const char *pintype)");
    if (pintype != NULL) {
	for (int ii = 0; ii < GetNumPinTypes (); ii++) {
	    if (!strcmp (GetPinTypeNameAIO (EVP_AllPinTypes[ii]), pintype)) {
		flags = -1;			// indicates current syntax
		return ii;
	    }
	}
	/* Now check the list of exceptions */
	return GetPinTypeIndexAIOEx (pintype, flags);
    }
    return -1;
}

struct EVP_PinTypeTypeEx {
    const char *String;
    ev_RTLS_pin_type NewType;
    int Flags;
};

static int PowerTypeFlags = (1 << EVP_VIPinType::AllowGanging) | (1 << EVP_VIPinType::ReloadAtNode);
static int VITypeFlags =  (1 << EVP_VIPinType::ReloadAtNode);

EVP_PinTypeTypeEx EVP_PTTypeEx[] = {
    { "Norm", NORMAL_PIN, 0 },
    { "Digital", NORMAL_PIN, 0 },
    { "AnalogPin", ANALOG_PIN, 0 },
    { "DSP", ANALOG_PIN, 0 },
    { "Res", RESOURCE_PIN },
    { "Resource", RESOURCE_PIN },
    { "Pwr", POWER_PIN, PowerTypeFlags },
    { "Power", POWER_PIN, PowerTypeFlags },
    { "VI", POWER_PIN, VITypeFlags },
    { "DCRef", POWER_PIN, VITypeFlags },
    { "CBit", CBIT_PIN, 0 },
    { "Gnd", GROUND_PIN, 0 },
    { "SerDes", SERDES_PIN, 0 },
    { "RF", RF_PORT_PIN, 0 }
};

int EVO_PinType::
GetPinTypeIndexAIOEx (const char *pintype, int &flags)
{
    TR_DEBUG1 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::GetPinTypeIndexAIOEx (const char *pintype = %s)",
	    EV_NS(pintype != NULL ? pintype : "NULL"));
    if (pintype != NULL) {
	for (int ii = 0; ii < EV_DIM (EVP_PTTypeEx); ii++) {
	    if (!strcmp (EVP_PTTypeEx[ii].String, pintype)) {
		flags = EVP_PTTypeEx[ii].Flags;
		int temp = 0;
		return GetPinTypeIndexAIO (GetPinTypeNameAIO (EVP_PTTypeEx[ii].NewType), temp);
	    }
	}
    }
    flags = 0;
    return -1;
}

int EVO_PinType::
GetNumRows (ev_RTLS_pin_type type)
{
    switch (type) {
	case NORMAL_PIN:
	    return EVP_DigitalPinType::GetNumRows ();
	case ANALOG_PIN:
	    return EVP_DSPPinType::GetNumRows ();
	case RESOURCE_PIN:
	    return EVP_ResourcePinType::GetNumRows ();
	case POWER_PIN:
	    return EVP_VIPinType::GetNumRows ();
	case SERDES_PIN:
	    return EVP_SerDesPinType::GetNumRows ();
        case RF_PORT_PIN:
	    return EVP_RFPinType::GetNumRows ();
        case TMU_PIN:
	    return EVP_TMUPinType::GetNumRows ();
	case END_PIN_TYPE:
	    return EVP_HWCSPinType::GetNumRows ();
    }
    return 0;
}

const char *EVO_PinType::
GetRowName (ev_RTLS_pin_type type, int row)
{
    switch (type) {
	case NORMAL_PIN:
	    return EVP_DigitalPinType::GetRowName (row);
	case ANALOG_PIN:
	    return EVP_DSPPinType::GetRowName (row);
	case RESOURCE_PIN:
	    return EVP_ResourcePinType::GetRowName (row);
	case POWER_PIN:
	    return EVP_VIPinType::GetRowName (row);
	case SERDES_PIN:
	    return EVP_SerDesPinType::GetRowName (row);
        case RF_PORT_PIN:
	    return EVP_RFPinType::GetRowName (row);
        case TMU_PIN:
	    return EVP_TMUPinType::GetRowName (row);
	case END_PIN_TYPE:
	    return EVP_HWCSPinType::GetRowName (row);
    }
    return NULL;
}

int EVO_PinType::
GetRowIndex (ev_RTLS_pin_type type, int all_row)
{
    switch (type) {
	case NORMAL_PIN:
	    return EVP_DigitalPinType::GetRowIndex (all_row);
	case ANALOG_PIN:
	    return EVP_DSPPinType::GetRowIndex (all_row);
	case RESOURCE_PIN:
	    return EVP_ResourcePinType::GetRowIndex (all_row);
	case POWER_PIN:
	    return EVP_VIPinType::GetRowIndex (all_row);
	case SERDES_PIN:
	    return EVP_SerDesPinType::GetRowIndex (all_row);
        case RF_PORT_PIN:
	    return EVP_RFPinType::GetRowIndex (all_row);
        case TMU_PIN:
	    return EVP_TMUPinType::GetRowIndex (all_row);
	case END_PIN_TYPE:
	    return EVP_HWCSPinType::GetRowIndex (all_row);
    }
    return -1;
}

int EVO_PinType::
GetAllNumRows ()
{
    return EV_DIM (evp_AllPinTypeData);
}

const char *EVO_PinType::
GetAllRowName (int row)
{
    if ((row >= 0) && (row < GetAllNumRows ()))
	return EVP_AllConstraintName (evp_AllPinTypeData[row].Constraint);
    return "Unknown";
}

int EVO_PinType::
GetAllRowIndex (const char *row)
{
    if (row != NULL) {
	for (int ii = 0; ii < GetAllNumRows (); ii++) {
	    if (!strcmp (EVP_AllConstraintName (evp_AllPinTypeData[ii].Constraint), row)) {
		return ii;
	    }
	}
    }
    return -1;
}

struct EVP_ACNameConvert {
    const char *OldName;
    const char *NewName;
};

static struct EVP_ACNameConvert EVP_AllConstraintUpdate[] = {
    { "IccMax", 	"PinCurrent" },
    { "LoadComp", 	"LoadCapacitance" },
    { "PowerSupply", 	"PinVoltage" },
    { "RefPinCurrent", 	"PinCurrent" },
    { "RefPinVoltage", 	"PinVoltage" }
};

int EVO_PinType::
GetAllRowIndexAIO (const char *row)
{
    int ret = GetAllRowIndex(row);
    if ((ret < 0) && (row != NULL))
	for (int ii = 0; ii < EV_DIM(EVP_AllConstraintUpdate); ii++)
	    if (strcmp(row, EVP_AllConstraintUpdate[ii].OldName) == 0)
		return GetAllRowIndex(EVP_AllConstraintUpdate[ii].NewName);
    return ret;
}

const evp_TSPinTypeData *EVO_PinType::
GetPinTypeData (ev_RTLS_pin_type type)
{
    switch (type) {
	case NORMAL_PIN:
	    return EVP_DigitalPinType::GetPinTypeDataS ();
	case ANALOG_PIN:
	    return EVP_DSPPinType::GetPinTypeDataS ();
	case RESOURCE_PIN:
	    return EVP_ResourcePinType::GetPinTypeDataS ();
	case POWER_PIN:
	    return EVP_VIPinType::GetPinTypeDataS ();
	case SERDES_PIN:
	    return EVP_SerDesPinType::GetPinTypeDataS ();
        case RF_PORT_PIN:
	    return EVP_RFPinType::GetPinTypeDataS ();
        case TMU_PIN:
	    return EVP_TMUPinType::GetPinTypeDataS ();
	case END_PIN_TYPE:
	    return EVP_HWCSPinType::GetPinTypeDataS ();
    }
    return NULL;
}

const evp_TSPinTypeData *EVO_PinType::
GetAllPinTypeData ()
{
    return evp_AllPinTypeData;
}

int EVO_PinType::
GetNumColumns (ev_RTLS_pin_type type)
{
    switch (type) {
	case NORMAL_PIN:
	    return EVP_DigitalPinType::GetNumColumns ();
	case ANALOG_PIN:
	    return EVP_DSPPinType::GetNumColumns ();
	case RESOURCE_PIN:
	    return EVP_ResourcePinType::GetNumColumns ();
	case POWER_PIN:
	    return EVP_VIPinType::GetNumColumns ();
	case SERDES_PIN:
	    return EVP_SerDesPinType::GetNumColumns ();
        case RF_PORT_PIN:
	    return EVP_RFPinType::GetNumColumns ();
        case TMU_PIN:
	    return EVP_TMUPinType::GetNumColumns ();
	case END_PIN_TYPE:
	    return EVP_HWCSPinType::GetNumColumns ();
    }
    return 0;
}

const char *EVO_PinType::
GetColumnName (ev_RTLS_pin_type type, int column)
{
    switch (type) {
	case NORMAL_PIN:
	    return EVP_DigitalPinType::GetColumnName (column);
	case ANALOG_PIN:
	    return EVP_DSPPinType::GetColumnName (column);
	case RESOURCE_PIN:
	    return EVP_ResourcePinType::GetColumnName (column);
	case POWER_PIN:
	    return EVP_VIPinType::GetColumnName (column);
	case SERDES_PIN:
	    return EVP_SerDesPinType::GetColumnName (column);
        case RF_PORT_PIN:
	    return EVP_RFPinType::GetColumnName (column);
        case TMU_PIN:
	    return EVP_TMUPinType::GetColumnName (column);
	case END_PIN_TYPE:
	    return EVP_HWCSPinType::GetColumnName (column);
    }
    return NULL;
}

int EVO_PinType::
GetAllNumColumns ()
{
    return EV_DIM (evp_DefaultColumns);
}

const char *EVO_PinType::
GetAllColumnName (int column)
{
    if ((column >= 0) && (column < GetAllNumColumns ()))
	return EVP_AllColumnName (evp_DefaultColumns[column]);
    return "Unknown";
}

int EVO_PinType::
GetAllColumnIndex (const char *column)
{
    if (column != NULL) {
	for (int ii = 0; ii < GetAllNumColumns (); ii++) {
	    if (!strcmp (EVP_AllColumnName (evp_DefaultColumns[ii]), column)) {
		return ii;
	    }
	}
    }
    return -1;
}

void EVO_PinType::
InitializeEnum ()
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::InitializeEnum ()");
    EVP_VIPinType::InitializeEnum ();
}

/* ***************************************************************************** */

void EVO_PinType::
RenameActions__vtl(const char* old_name)
{
    TR_DEBUG0 (DEVICE_SUPPORT, BIT_12, 0, "EVO_PinType::RenameActions__vtl(const char* old_name)");
    if (old_name == NULL) {
	old_name = CachedName.dref ();
    }
    if ((old_name != NULL) && (old_name[0] != '\0')) {
	int ren_count=0;
	int num_rows = GetAllNumRows ();
	int num_columns = GetAllNumColumns ();
	for (int ii = 0; ii < num_columns; ii++) {
	    for (int aa = 0; aa < num_rows; aa++) {
		Expr *expr = Data[ii][aa].dref();
		if (expr != NULL)
		{
		    ren_count = expr->RenameParameter(old_name, GetFullName ());
		    TR_DEBUG3(DEVICE_SUPPORT, BIT_7, FALSE,
			    "EVO_PinType::Rename(): "
			    "renamed expressions for %s.%s = %d",
			    GetAllRowName (aa), GetAllColumnName (ii), ren_count);
		}
	    }
	}
	EVO_PinGroupExpr *group = GetPinGroupExpr ();
	if (group != NULL) {
	    ren_count = group->RenameParameter(old_name, GetFullName ());
	    TR_DEBUG2 (DEVICE_SUPPORT, BIT_7, FALSE,
		    "EVO_PinType::Rename(): "
		    "renamed expressions for %s = %d",
		    PINTYPE_PINS_NAME, ren_count);
	}
	for (int type = 0; type < GetNumPinTypes (); type++) {
	    EVP_BasePinType *bpt = BasePinTypeArray[type].dref ();
	    if (bpt != NULL) {
		bpt->RenameExprStrings (old_name, GetFullName ());
	    }
	}
    }
    CachedName.strcpy (GetFullName (), BASE_SYMBOL_SHMINFO);
}
