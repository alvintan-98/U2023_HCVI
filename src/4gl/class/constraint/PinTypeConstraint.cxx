/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: EVO_PTConstraint.cxx

	Created: 9/14/90 by Mark Deome

	Purpose: This class defines the data structure used to check user
		and hardware constraints of the data passed to the RTLS
		routines when parameter checking is enabled.

	Example: 

	Performance:

	Bugs:

	Limitations & Side effects: 

	Coding and Maintenance Information: 

	History:

 ***************************************************************************/

#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include <evIterator.hxx>
#include <TestProg_TRIL.hxx>
#include <rtus_stubs.h>
#include <string.h>

#define NEW_EXPR_SYNTAX (tr_sp->new_expr_name_syntax)
#define CONSTRAINT_NAME "CS"
#define CONSTRAINT_OBJ_NAME "ev_hwcs"

inline const SharedString *
GetPinTypeResourceSharedName (const char *constrain_name, int row, int column)
{
    const char* row_name = EVO_PinType::GetAllRowName (row);
    const char* column_name = EVO_PinType::GetAllColumnName (column);
    char buff[256];
    sprintf(buff, "%s_%s_%s", EV_NS(constrain_name), EV_NS(row_name), EV_NS(column_name));
    return EV_CURTP->GetSharedStringTable ().Submit(EV_PIN_TYPE, buff);
}


/* ***************************************************************************** */

int evC_get_factor (int, int)
{
    return 1;
}

Expr* evD_CreateConstraintExpr(const char* resource_name, EVP_AllConstraint constraint_index, int column)
{
    char buff[256];
    const char* constraint_name = EVP_AllConstraintName (constraint_index);
    const char* column_name = EVO_PinType::GetAllColumnName (column);
    sprintf(buff, "%s.%s.%s.%s", EV_CURTP->GetConfigRecName(), EV_NS(resource_name),
            EV_NS(constraint_name), EV_NS(column_name));

    Expr* cell = BaseSymbol::ExprLookup(buff);
    if (cell == NULL) {
        cell = EV_CURTP -> CreateConfigExpr (BASE_SHMINFO, resource_name, constraint_name, column_name);

        const evp_TSPinTypeData *type_data = EVO_PinType::GetAllPinTypeData ();
        cell->FixType (type_data[constraint_index].Unit);
        cell->SetJamOnly ();
    }
    return cell;
}

/* ***************************************************************************** */
/*
   Routine: EVO_PTConstraint constructor.
   Purpose: To create a PinType constraint for a LoadPin object (individual pin).
*/

EVO_PTConstraint::
EVO_PTConstraint(BaseSymbolPtr pt)
  : BaseSharedObject(), PType(), MinConstraint(BASE_SHARED_SHMINFO),
    MaxConstraint(BASE_SHARED_SHMINFO)
{
  tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
  int ii=0;
							/* initialize data */
  TR_DEBUG1(DEVICE_SUPPORT, BIT_21, FALSE, "EVO_PTConstraint::EVO_PTConstraint(%08x)", &pt);
  MaxParams = EVO_PinType::GetAllNumRows ();
  int arr_size = EV_CURTP->GetCSSize() + 1;
  for (ii = 0; ii < arr_size; ii++)			/* find first open spot in array */
      if (EV_CURTP->GetCSDefinition(ii) == NULL)
          arr_size = ii;

  ElementNum = arr_size;				/* index into pt_def of this object */
  TR_DEBUG1(DEVICE_SUPPORT, BIT_22, FALSE, "Allocating position %d for EVO_PTConstraint", ElementNum);
  PType = pt;						/* PinType of this data */
  Changed = FALSE;					/* flag to signal a change has occured */
  TypeFlag = 0;						/* data for TPA */
  UpdateType();
  UseHWConstraints();					/* setup initial constraints */
  for (ii = 0; ii < EVc_ANC_DEPTH; ii++)
    Ancestors[ii] = 0;					/* initialize ancestor markers */
  Ancestors[ElementNum >> EVc_ANC_SHIFT] =  1 << ((ElementNum & EVc_ANC_MASK) % EVc_ANC_WORD);

							/* load it to array */
  EV_CURTP->SetConstraint(ElementNum, this);		/* register object to dynamic config */
  TR_DEBUG0(DEVICE_SUPPORT, BIT_21, FALSE, "Exiting EVO_PTConstraint::EVO_PTConstraint");
}

/* ***************************************************************************** */
/*
   Routine: EVO_PTConstraint constructor.
   Purpose: To create a PinType constraint for a PinGroup object (group of pins).
*/
EVO_PTConstraint::
EVO_PTConstraint(int32 pg_num, int32 *ancestors, int32 *cells, int32 size)
  : BaseSharedObject(), PType(), MinConstraint(BASE_SHARED_SHMINFO),
    MaxConstraint(BASE_SHARED_SHMINFO)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    int ii=0;
    std::vector<std::string> names(size);
    
    TR_DEBUG4(DEVICE_SUPPORT, BIT_21, FALSE, "EVO_PTConstraint::EVO_PTConstraint(%d, %08X, %08X, %d)", pg_num, ancestors, cells, size);
    
    /* initialize data */
    MaxParams  = EVO_PinType::GetAllNumRows ();
    ElementNum = EV_CURTP->GetCSSize() + 1;		/* get next array position */
    
    TR_DEBUG1(DEVICE_SUPPORT, BIT_22, FALSE, "Allocating position %d for EVO_PTConstraint", ElementNum);
    
    for (ii = 0; ii < EVc_ANC_DEPTH; ii++)		/* copy recognition array into data */
        Ancestors[ii] = ancestors[ii];
    
    TypeFlag = 0;
    Changed  = TRUE;
    
    if (size > 0)					/* if any but the hardware constraints */
    {
        for (ii = 0; ii < size; ii++)
        {
            EVO_PTConstraint *cs = EV_CURTP->GetCSDefinition(cells[ii]);
            names[ii]            = cs->GetName();
            TR_DEBUG3(DEVICE_SUPPORT, BIT_23, FALSE, "PinGroup %d is using EVO_PinType %s (CSIndex %d)", 
                      pg_num, names[ii].c_str(), (int)cells[ii]);
            
            TypeFlag |= cs->GetTypeFlag();
        }
        MinConstraint.PreSize( MaxParams );
        MaxConstraint.PreSize( MaxParams );
        for (ii = 0; ii < MaxParams; ii++)
        {
            const char *cell_name = EVO_PinType::GetAllRowName (ii);

            char expr_buf[EVO_PTConstraint::SCRATCH_BUF_LEN];
            CreateExprStr(expr_buf, "max", cell_name, "Min", names, size, evC_get_factor (ii, TypeFlag), PinGroupConstructorMethod);
            Expr *ee = new(BASE_SHARED_SHMINFO) Expr(expr_buf);
            MinConstraint[ii] = *ee;
            CreateExprStr(expr_buf, "min", cell_name, "Max", names, size, evC_get_factor (ii, TypeFlag), PinGroupConstructorMethod);
            ee                = new(BASE_SHARED_SHMINFO) Expr(expr_buf);
            MaxConstraint[ii] = *ee;
        }
    }
    else
        UseHWConstraints();
    /* load it to array */
    EV_CURTP->SetConstraint(ElementNum, this);
    /* register object to dynamic config */
    EV_CURTP->SetCSIndex(pg_num, ElementNum);	

    TR_DEBUG0(DEVICE_SUPPORT, BIT_21, FALSE,
              "Exiting EVO_PTConstraint::EVO_PTConstraint");
}

/* ***************************************************************************** */

EVO_PTConstraint::
EVO_PTConstraint(const EVO_PTConstraint &ptc, BaseSymbolPtr pt) :
	BaseSharedObject(), PType(pt), 
	ElementNum(ptc.ElementNum), MaxParams(ptc.MaxParams),
	Changed(ptc.Changed),TypeFlag(ptc.TypeFlag),
	MinConstraint(ptc.MinConstraint,pt,BASE_SHARED_SHMINFO),
	MaxConstraint(ptc.MaxConstraint,pt,BASE_SHARED_SHMINFO)
{
	tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
	TR_DEBUG0(DEVICE_SUPPORT, BIT_21, FALSE, "Exiting EVO_PTConstraint::EVO_PTConstraint");
	for (int ii = 0; ii < EVc_ANC_DEPTH; ii++)
		Ancestors[ii] = ptc.Ancestors[ii];
}

/* ***************************************************************************** */

EVO_PTConstraint::
~EVO_PTConstraint()
{
  tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
  int ii=0;

  TR_DEBUG0(DEVICE_SUPPORT, BIT_21, FALSE, "Enter EVO_PTConstraint::~EVO_PTConstraint");
  for (ii = 0; ii < MaxParams; ii++)
    {						/* free expression memory */
      if (!MinConstraint[ii].IsNull())
        delete(MinConstraint[ii].dref());
      if (!MaxConstraint[ii].IsNull())
        delete(MaxConstraint[ii].dref());
    }
  for (ii = 0; ii < MAX_PINS; ii++)
      if (EV_CURTP->GetCSIndex(ii) == ElementNum)
          EV_CURTP->SetCSIndex(ii, EV_NULL_CONFIG);		/* default to hw constraints */
  for (ii = EV_GROUP_START; ii < EV_GROUP_START + EV_CURTP->GetCSIndexSize(); ii++) {
      if (EV_CURTP->GetCSIndex(ii) == ElementNum)
          EV_CURTP->SetCSIndex(ii, EV_NULL_CONFIG);		/* default to hw constraints */
  }

  EV_CURTP->NullCSDef(ElementNum);
  TR_DEBUG0(DEVICE_SUPPORT, BIT_21, FALSE, "Exiting EVO_PTConstraint::~EVO_PTConstraint");
}

/* ***************************************************************************** */

double EVO_PTConstraint::
GetMinValue(int index) 
{ 
   // SPR133101: with units of dBm, the result returned from GetValue() is
   // a normalized value that needs to be converted to the external value
   const Expr     *expr = MinConstraint[index].dref();
   const ExprType &type = expr->GetExprType();
   return type.ConvertValueToExternal(expr->GetValue());
}

/* ***************************************************************************** */
Expr *EVO_PTConstraint::
GetMinConstraint(int index) 
{ 
   return (Expr *)MinConstraint[index].dref(); 
}

/* ***************************************************************************** */
Expr *EVO_PTConstraint::
GetMaxConstraint(int index) 
{ 
   return (Expr *)MaxConstraint[index].dref(); 
}

/* ***************************************************************************** */

double EVO_PTConstraint::
GetMaxValue(int index) 
{ 
   // SPR133101: with units of dBm, the result returned from GetValue() is
   // a normalized value that needs to be converted to the external value
   const Expr     *expr = MaxConstraint[index].dref();
   const ExprType &type = expr->GetExprType();
   return type.ConvertValueToExternal(expr->GetValue());
}

/* ***************************************************************************** */


const char *EVO_PTConstraint::
GetName()
{
  EVO_PinType *pt = (EVO_PinType *)PType.dref();
  if (pt == NULL)
    return CONSTRAINT_OBJ_NAME;
  else
    return pt->GetFullName();
}
// in general, for now we do different for legacy and unison because the
// UTLResourceManager does not fill up the hardware types. Later we should use
// one mechanism.
int EVO_PTConstraint::
GetNumInstruments()
{
    if ( EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE) {
        //        UTL_RESOURCE_MANAGER *resManager = UTL_RESOURCE_MANAGER::instance();
        //        return resManager->GetHardwareTypeNum();
        return evX_NumHardwareTypes();
    }
    else {
        return EVc_MAX_INST_TYPES;
    }
}

std::string EVO_PTConstraint::
GetInstrumentName(int hardwareType)
{
        if ( EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE) {
            //                UTL_RESOURCE_MANAGER *resManager = UTL_RESOURCE_MANAGER::instance();
            //                return resManager->GetHardwareTypeName(hardwareType);
            return evX_GetHardwareTypeName(hardwareType);
        }
        else {
                return evD_get_instrument_name(hardwareType);
        }
}

int EVO_PTConstraint::
GetInstrumentType(int resource)
{
    if ( EV_CURTP->getSessionType() == EVX_UNISON_SESSION_TYPE) {
        //	    UTL_RESOURCE_MANAGER *resManager = UTL_RESOURCE_MANAGER::instance();
        //	    return resManager->GetHardwareType(resource);
        return evX_GetHardwareType(resource);
    }
    else {
        return evD_get_instrument_type(resource);
    }
}

std::string EVO_PTConstraint::
GetInstrumentAltName(int inst_type)
{
    std::string real_name = GetInstrumentName(inst_type);
    if (!real_name.empty()) {
        real_name += "_ALT";
    }
	return real_name;
}


/* ***************************************************************************** */

VByteArray EVO_PTConstraint::CachedInstrumentMap ((int8)0, 1, 4);
int EVO_PTConstraint::CachedPgid = -1;

void EVO_PTConstraint::
ResetCachedInstrumentMap()
{
    CachedPgid = -1;
    CachedInstrumentMap.Zap();
}

int EVO_PTConstraint::
GetPinInstrumentList(std::vector<std::string>& instrument_list, int constraint, boolean use_alt)
{
    EVO_PinType *pt = (EVO_PinType *)PType.dref();
    if (pt == NULL)
        return 0;
    const char *PTName = pt -> GetFullName();
    int pgid = pt->GetPGID();

    int num_pins;
    int* pin_list = EV_Pgid(pgid).GetPinList(num_pins);
    if (num_pins == 0)
        return 0;

    VByteArray ExprName(0, 1, 1024);
    char* expr_name = (char*) ExprName.GetArray();

    int num_instruments = GetNumInstruments();
    CachedInstrumentMap.PreSize(num_instruments);
    int8* instrument_map = CachedInstrumentMap.GetArray();

    if (CachedPgid != pgid) {
        CachedInstrumentMap.Zap();
	CachedPgid = pgid;
        
	evChannelIterator chan_iter(pgid, TRUE, &EV_CURTP -> GetLoadedSites ());
	chan_iter.Start();
	for( int chan = chan_iter.Next(); !chan_iter.Done(); chan = chan_iter.Next() ) {
	    int inst_id = GetInstrumentType(chan);
	    if (inst_id >= 0 && inst_id < num_instruments)
	        instrument_map[inst_id] = (int8)1;
	}
    }
    
    int num_inst = 0;
    for (int ii = 0; ii < num_instruments; ii++) {
      if (instrument_map[ii]) {
          std::string instrument_name = GetInstrumentName(ii);
	    if ((use_alt) && (EV_CURTP->getSessionType() != EVX_UNISON_SESSION_TYPE) && (constraint >= 0)) {
            std::string alt_name = GetInstrumentAltName(ii);
            if (!alt_name.empty()) {
                expr_name = GetHwConstraintExprName (expr_name, alt_name.c_str(), constraint, EVP_ColumnMin);
		    if (BaseSymbol::ExprLookup(expr_name) != NULL) {
	    		instrument_list[num_inst++] = alt_name;
			continue;
		    }
		}
	    }
	    if (constraint >= 0) {
	        // also check if the constraint is valid before adding to the list
	        expr_name = GetHwConstraintExprName (expr_name, instrument_name.c_str(), constraint, EVP_ColumnMin);
		if (BaseSymbol::ExprLookup(expr_name) == NULL)
		    continue;
	    }
	    instrument_list[num_inst++] = instrument_name;
	}
    }

    return num_inst;
}

char* EVO_PTConstraint::
GetHwConstraintExprName (char* constraint_name, const char *instrument_name, int row, int column)
{
    const char* row_name = EVO_PinType::GetAllRowName (row);
    const char* column_name = EVO_PinType::GetAllColumnName (column);
    if (strcmp(instrument_name, CONSTRAINT_OBJ_NAME) == 0)
        sprintf(constraint_name, "%s.%s.%s", EV_NS(instrument_name), EV_NS(row_name), EV_NS(column_name));
    else
        sprintf(constraint_name, "%s.%s.%s.%s", EV_NS(EV_CURTP->GetConfigRecName()),EV_NS(instrument_name), EV_NS(row_name), EV_NS(column_name));
    return constraint_name;
}

/* ***************************************************************************** */

inline char *
string_concat(char* to_ptr, const char* from_ptr)
// this acts like a strcat, except that it returns a pointer pointing to the end
// of the resulting string instead of the beginning. This is only used by
// CreateExprStr (below) to clean up that code a bit.
//
// Note that it is the responsibility of the caller to terminate the string
// properly after calling this function.
{
    while (*to_ptr++ = *from_ptr++);
    to_ptr--;		// back up the to_ptr so that a subsequent call to
			// string_concat will copy over the '\0';
    return to_ptr;
}
void EVO_PTConstraint::
CreateExprStr(char expr_buf[EVO_PTConstraint::SCRATCH_BUF_LEN],
              const char *min_max, const char *row, const char *column,
              const std::vector<std::string> names, int size, int factor, parent_method method,
              boolean lExtraConstraint, const char *pin_type_name, const char *extra_constraint_row)
{
    char *to_ptr = &expr_buf[0];

    if (TR_DEBUG(DEVICE_SUPPORT, BIT_24, FALSE))
    {
        printf("ENTER EVO_PTConstraint::CreateExprStr(%s, %s, %s, %d)\n", 
	      EV_NS(min_max), EV_NS(row), EV_NS(column), size);
        for (int ii = 0; ii < size; ii++)
        {
            printf("\tnames[%d] = %s\n", ii,EV_NS2(names[ii]));
        }
    }
    if (NEW_EXPR_SYNTAX)
    {
        int adj_size = size - 1;
	if ((method == AddConstraintMethod || method == AddHwConstraintMethod) && (lExtraConstraint == TRUE)) {
	    char buff[128];
	    sprintf (buff, "%s(%s.%s.%s", min_max, pin_type_name, extra_constraint_row, column);
	    to_ptr = string_concat(to_ptr, buff);
	    if (size > 0)
	        to_ptr = string_concat(to_ptr, ",");
	}
	else if (method == AddConstraintMethod && size > 0) {
	    char buff[128];
	    sprintf (buff, "%s(", min_max);
	    to_ptr = string_concat(to_ptr, buff);
	}
        int ii = 0;
	for (ii = 0; ii < adj_size; ii++)
			// put the min - max statements in buff
	{
	    to_ptr = string_concat(to_ptr,min_max);
	    to_ptr = string_concat(to_ptr,"(");
	}

	char value[256];
	if (size > 0) {
	    // add first entry or only entry
	    if (method == AddConstraintMethod || method == AddHwConstraintMethod) {
		sprintf(value, "%s.%s.%s.%s", pin_type_name, EV_NS2(names[0]), EV_NS(row), EV_NS(column));
		if (BaseSymbol::ExprLookup(value) == NULL)
	            sprintf(value, "%s.%s.%s.%s", EV_NS(EV_CURTP->GetConfigRecName()), EV_NS2(names[0]), EV_NS(row), EV_NS(column));
	    }
	    else { /* method == PinGroupConstructorMethod */
	        sprintf(value, "%s.%s_%s_%s", EV_NS2(names[0]), EV_NS(CONSTRAINT_NAME), EV_NS(row), EV_NS(column));
	    }
	    to_ptr = string_concat(to_ptr, value); 
	}

	for (ii = 1; ii < size; ii++)
			// put the row_column_name into buff
	{
			// If the type of the pin is pecx2 or pecx3 then we need
			// to expand the constraints by the given amount (either
			// x2 or x3).
        if (method == AddConstraintMethod || method == AddHwConstraintMethod) {
            sprintf(value, "%s.%s.%s.%s", pin_type_name, EV_NS2(names[ii]), EV_NS(row), EV_NS(column));
            if (BaseSymbol::ExprLookup(value) == NULL) {
                sprintf(value, "%s.%s.%s.%s)", EV_NS(EV_CURTP->GetConfigRecName()), EV_NS2(names[ii]), EV_NS(row), EV_NS(column));
            }
            else {
                sprintf(value, "%s.%s.%s.%s)", pin_type_name, EV_NS2(names[ii]), EV_NS(row), EV_NS(column));
            }
        }
	    else { /* method == PinGroupConstructorMethod */
            if (names[ii].compare(CONSTRAINT_OBJ_NAME) == 0)
	          sprintf(value, "%s.%s.%s)", EV_NS2(names[ii]), EV_NS(row), EV_NS(column));
	      else
		  sprintf(value, "%s.%s_%s_%s)", EV_NS2(names[ii]), EV_NS(CONSTRAINT_NAME), EV_NS(row), EV_NS(column));
	    }

	    to_ptr = string_concat(to_ptr, ",");
	    to_ptr = string_concat(to_ptr, value); 
	}
	if (method == AddConstraintMethod) {
	    EVO_PinType *pt = (EVO_PinType *)PType.dref ();
	    const char *PTName = (pt != NULL) ? pt -> GetFullName () : NULL;
	    sprintf(value, ",%s.%s.%s", EV_NS(PTName), EV_NS(row), EV_NS(column));
	    to_ptr = string_concat(to_ptr, value); 
	}
	if ((method == AddConstraintMethod) || ((method == AddHwConstraintMethod) && (lExtraConstraint == TRUE))) {
	    to_ptr = string_concat(to_ptr, ")");
	}
    }
    else		// OLD WAY
    {
	int ii = 0;
	for (ii = 0; ii < size; ii++)
			// put the min - max statements in buff
	{
	    to_ptr = string_concat(to_ptr,min_max);
	    to_ptr = string_concat(to_ptr,"(");
	}
	to_ptr = string_concat(to_ptr, row);
	to_ptr = string_concat(to_ptr, ".");
	to_ptr = string_concat(to_ptr, column);
	to_ptr = string_concat(to_ptr, ".");
	to_ptr = string_concat(to_ptr, CONSTRAINT_OBJ_NAME);
	for (ii = 0; ii < size; ii++)
			// put the row_column_name into buff
	{
			// If the type of the pin is pecx2 or pecx3 then we need
			// to expand the constraints by the given amount (either
			// x2 or x3).
	    char value[128];
	    sprintf(value, "(%d * %s.%s.%s))",  factor, EV_NS(row), EV_NS(column), EV_NS2(names[ii]));

	    to_ptr = string_concat(to_ptr, ", ");
	    to_ptr = string_concat(to_ptr, value);
	}
    } // if NEW_EXPR_SYNTAX else OLD_WAY
    *to_ptr = '\0';

    TR_DEBUG1(DEVICE_SUPPORT, BIT_24, FALSE,
	      "exit EVO_PTConstraint::CreateExprStr (%s)", 
	      expr_buf);
}


/* ***************************************************************************** */

void EVO_PTConstraint::
UseHWConstraints(boolean lDelConstraint, int index, boolean min_constraint)
{
    Expr *ee = NULL;
    char buff1[EVO_PTConstraint::SCRATCH_BUF_LEN];
    char buff2[EVO_PTConstraint::SCRATCH_BUF_LEN];
    EVO_PinType *pt = (EVO_PinType *)PType.dref ();
    const char *PTName = (pt != NULL) ? pt -> GetFullName () : NULL;

    // In case of lDelConstaint == FALSE, go though all the Parameters
    // where as for lDelConstraint == TRUE, process only the index'th parameter
    /* setup default constaints to point to hardware constraint PinType */
    if( lDelConstraint == FALSE )
    {
        MinConstraint.PreSize( MaxParams );
        MaxConstraint.PreSize( MaxParams );
    }
    for (int ii = ((lDelConstraint == FALSE) ? 0 : index);
	 (((lDelConstraint == FALSE) && (ii < MaxParams)) || ((lDelConstraint == TRUE ) && (ii == index)));
	 ii++) {
      	const char *cell_name = EVO_PinType::GetAllRowName (ii);

	int factor = evC_get_factor (ii, TypeFlag);

	boolean status1 = GenerateConstraintExpr(buff1, factor, ii, EVP_ColumnMin);
	boolean status2 = GenerateConstraintExpr(buff2, factor, ii, EVP_ColumnMax);

	if (lDelConstraint == TRUE) {
	    if (min_constraint == TRUE) {
		// Restore the MinConstraint[ii] to it's original HWConstraint
		MinConstraint[ii].dref()->Change (buff1);
	    }
	    else {
		// Restore the MaxConstraint[ii] to it's original HWConstraint
		MaxConstraint[ii].dref()->Change (buff2);
	    }
	}
	else {
	    if (PTName == NULL) {
	        if (!status1) // when not able to generate expr from pin_list, point to ev_hwcs
		    GetHwConstraintExprName (buff1, CONSTRAINT_OBJ_NAME, ii, EVP_ColumnMin);
		ee = new(BASE_SHARED_SHMINFO) Expr (buff1);
		MinConstraint[ii] = *ee;
		if (!status2)
		    GetHwConstraintExprName (buff2, CONSTRAINT_OBJ_NAME, ii, EVP_ColumnMax);
		ee = new(BASE_SHARED_SHMINFO) Expr (buff2);
		MaxConstraint[ii] = *ee;
	    }
	    else {
	        const SharedString *s1 = GetPinTypeResourceSharedName(CONSTRAINT_NAME, ii, EVP_ColumnMin);
		const SharedString *s2 = GetPinTypeResourceSharedName(CONSTRAINT_NAME, ii, EVP_ColumnMax);
		ee = new(BASE_SHARED_SHMINFO) Expr (*pt, s1);
		if (status1)
		    ee->Change(buff1);
		else
		    ee->Jam(-TR_NO_FLOAT);
		MinConstraint[ii] = *ee;
		ee = new(BASE_SHARED_SHMINFO) Expr (*pt, s2);
		if (status2)
		    ee->Change(buff2);
		else
		    ee->Jam(TR_NO_FLOAT-1);
		MaxConstraint[ii] = *ee;
	    }
	}
    }
}

void EVO_PTConstraint::
InitializeConstraints()
{
    EVO_PinType *pt = (EVO_PinType *)PType.dref ();

    EVO_PTConstraint::ResetCachedInstrumentMap();

    char buff[EVO_PTConstraint::SCRATCH_BUF_LEN];
    for (int ii = 0; ii < EVO_PinType::GetAllNumRows (); ii++) {
        const char* row_name = EVO_PinType::GetAllRowName (ii);
        for (int aa = 0; aa < EVO_PinType::GetAllNumColumns (); aa++) {
	    int factor = evC_get_factor (ii, TypeFlag);
	    boolean status = GenerateConstraintExpr(buff, factor, ii, aa, TRUE);

	    // determine if the constraint expression (CS_) already exists
	    Expr *ee = NULL;
	    if (aa == EVP_ColumnMin) {
	        ee = MinConstraint[ii].dref();
		if (ee == NULL) {
		    // create the new constraint expression
		    const SharedString *s1 = GetPinTypeResourceSharedName(CONSTRAINT_NAME, ii, aa);
		    ee = new(BASE_SHARED_SHMINFO) Expr (*pt, s1);
		    MinConstraint[ii] = *ee;
		}
		// set the expression to the new value;
		if (status)
		    ee->Change(buff);
		else
		    ee->Jam(-TR_NO_FLOAT);
	    }
	    else {
	        ee = MaxConstraint[ii].dref();
		if (ee == NULL) {
		    // create the new constraint expression
		    const SharedString *s1 = GetPinTypeResourceSharedName(CONSTRAINT_NAME, ii, aa);
		    ee = new(BASE_SHARED_SHMINFO) Expr (*pt, s1);
		    MaxConstraint[ii] = *ee;
		}
		// set the expression to the new value;
		if (status)
		    ee->Change(buff);
		else
		    ee->Jam(TR_NO_FLOAT-1);
	    }
	}
    }
}

boolean EVO_PTConstraint::
GenerateConstraintExpr(char* expr_buf, int factor, int row, int column, boolean add_user_constraint)
{
    if (add_user_constraint)
        add_user_constraint = UserConstraintExists(row, column);

    int max_num_inst = GetNumInstruments();
    VIntArray InstrumentList(0, 1, max_num_inst);
    std::vector<std::string> instrument_list(max_num_inst);
    int num_instruments = GetPinInstrumentList(instrument_list, row, add_user_constraint);

    if (num_instruments == 0) {
					// point to ev_hwcs to get proper typing before pins are added
	GetHwConstraintExprName(expr_buf, CONSTRAINT_OBJ_NAME, row, column);
        return TRUE;
    }

    parent_method mode;
    if (add_user_constraint)
        mode = AddConstraintMethod;
    else
        mode = AddHwConstraintMethod;
    
    int extra_constrain_index = -1;
    boolean lExtraConstraint = NeedExtraConstraint(row, extra_constrain_index);
    if (lExtraConstraint)
        lExtraConstraint = UserConstraintExists(extra_constrain_index, column);

    if (column) {
        CreateExprStr(expr_buf,
		      "min", EVO_PinType::GetAllRowName (row),
		      "Max", instrument_list, num_instruments, factor, mode,
		      lExtraConstraint, GetName(), EVO_PinType::GetAllRowName (extra_constrain_index));
    }
    else {
        CreateExprStr(expr_buf,
		      "max", EVO_PinType::GetAllRowName (row),
		      "Min", instrument_list, num_instruments, factor, mode,
                      lExtraConstraint, GetName(), EVO_PinType::GetAllRowName (extra_constrain_index));
    }
    return TRUE;
}
boolean EVO_PTConstraint::
UserConstraintExists(int row, int column)
{
    EVO_PinType *pt = (EVO_PinType *)PType.dref ();
    if (pt == NULL)
        return FALSE;

    // converts a all constraint index to a pin type constraint and then check existence
    int num_pt_constraints = pt->GetNumRows();
    const evp_TSPinTypeData *pin_type_data = EVO_PinType::GetPinTypeData(pt->GetType());

    for (int ii = 0; ii < num_pt_constraints; ii++) {
        if (pin_type_data[ii].Constraint == row) {
	    if (pt->GetUserExpr(ii, column))
	        return TRUE;
	    else
	        return FALSE;
	}
    }
    return FALSE;
}

/* ***************************************************************************** */

void EVO_PTConstraint::
UpdateType()
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    int32 new_type = 0;
    EVO_PinType *pt = (EVO_PinType *)PType.dref();
    tr_assert(pt != NULL);
    
    switch(pt->GetType())
    {
      case NORMAL_PIN:
	new_type = PT_NORM;
	break;
      case ANALOG_PIN:
	new_type = PT_ANALOG;
	break;
      case RESOURCE_PIN:
	new_type = PT_RES;
	break;
      case POWER_PIN:
	new_type = PT_POWER;
	break;
      case HIGH_POWER_PIN:
	new_type = PT_HIGHPOWER;
	break;
      case DC_PIN:
	new_type = PT_DC;
	break;
      case DCREF_PIN:
	new_type = PT_DCREF;
	break;
      case CBIT_PIN:
	new_type = PT_CBIT;
	break;
      case SERDES_PIN:
	new_type = PT_SERDES;
	break;
      case HIGH_VOLTAGE_PIN:
	new_type = PT_HIGHVOLTAGE;
	break;
      default:
	new_type = PT_NULL;
	break;
    }
    switch(pt->GetDirection()) {
      case BIDIRECT_PIN:
	new_type |= PT_BI;
	break;
      case OUTPUT_PIN:
	new_type |= PT_OUT;
	break;
      default:
	new_type |= PT_IN;
	break;
    }

    if (pt->GetMux() == TRUE)
	new_type |= PT_MUX;
    
    if (new_type != TypeFlag)			/* change detected */
    {
	Changed	 = TRUE;
	TypeFlag = new_type;
    }
}

/* ***************************************************************************** */
static struct extra_constaint_lookup {
  int normal_reg;
  int constraint_reg;
} extra_constaint_lookup_table[] = { { EVp_VIL,  EVp_PIN_VOLTAGE },
				     { EVp_VIH,  EVp_PIN_VOLTAGE },
				     { EVp_VOL,  EVp_PIN_VOLTAGE },
				     { EVp_VOH,  EVp_PIN_VOLTAGE },
				     { EVp_VREF, EVp_PIN_VOLTAGE },
				     { EVp_IOL,  EVp_PIN_CURRENT },
				     { EVp_IOH,  EVp_PIN_CURRENT },
				     { EVp_VOB,  EVp_PIN_VOLTAGE },
				     { EVp_VOD,  EVp_PIN_VOLTAGE },
				     { EVp_VCOM, EVp_PIN_VOLTAGE },
				     { EVp_VSWING, EVp_PIN_VOLTAGE }};

const int num_extra_constaint_lookup_table = sizeof(extra_constaint_lookup_table)/sizeof(struct extra_constaint_lookup);

boolean EVO_PTConstraint::
NeedExtraConstraint(int index, int &extra_constrain_index)
{
    tr_assert(index < MaxParams);

    extra_constrain_index = -1;
    const evp_TSPinTypeData *pin_type_data = EVO_PinType::GetAllPinTypeData ();
    // Get the register for which ExtraConstraint check needs to be made
    int current_reg = pin_type_data[index].Register;
    for (int ii = 0; ii < num_extra_constaint_lookup_table; ii++) {
	if (extra_constaint_lookup_table[ii].normal_reg == current_reg) {
	    // Need extra constraint checking.
	    // Find the index of the constraint_register stored in lookup table.
	    for (int jj = 0; jj < MaxParams; jj++) {
		if (pin_type_data[jj].Register == extra_constaint_lookup_table[ii].constraint_reg) {
		    // Return the constraint register index
		    extra_constrain_index = jj;
		    return TRUE;
		} /* if (pin_type_data[jj].Register == extra_constaint_lookup_table[ii].constraint_reg) */
	    } /* for (int jj = 0; jj < MaxParams; jj++) */
	} /* if (extra_constaint_lookup_table[ii].normal_reg == current_reg) */
    } /* for (int ii = 0; ii < num_extra_constaint_lookup_table; ii++) */

    // No extra contraint required for current index register
    return FALSE;
}

/* ***************************************************************************** */

void EVO_PTConstraint::
AddConstraint(int index, boolean min_constraint)
{
    tr_check_shm_sem_c CheckShm(__FILE__,__LINE__);
    tr_assert(index >= 0);
    tr_assert(index < MaxParams);
    
    int factor = evC_get_factor (index, TypeFlag);

    char expr_buf[EVO_PTConstraint::SCRATCH_BUF_LEN];
    if (min_constraint)
    {
        GenerateConstraintExpr(expr_buf, factor, index, EVP_ColumnMin, TRUE);
	MinConstraint[index].dref()->Change(expr_buf);
    }
    else
    {
        GenerateConstraintExpr(expr_buf, factor, index, EVP_ColumnMax, TRUE);
	MaxConstraint[index].dref()->Change(expr_buf);
    }

    Changed = TRUE;
}

/* ***************************************************************************** */

void EVO_PTConstraint::
DelConstraint(int index, boolean min_constraint)
{
    UseHWConstraints (TRUE, index, min_constraint);
    Changed = TRUE;
}

/* ***************************************************************************** */
