/***************************************************************************
(C) Trillium A Division of LTX 1989. All rights reserved.

 Module: expr_type.cxx -  the types for the expression class.

 Created: Don Organ  November 7, 1989

 History:
 
  3/10/04   rrvt    Added line number to fatal error message 
                    in do_initialization.  Call tr_error_handler direct rather than use
                    a function in the expr_error module that uses no other facilities in
                    that module.  Added an argument (i.e. token_type* token) to 
                    'parseArrayType', 'parse', 'SetType' to facilitate error reporting.
                    
                    Removed one argument from 'tr_operate_on_expr_types' that was only used
                    in the error reporting process.

 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <memory.h>
#include <parse.tab.h>
#include <token_type.h>
#include <math.h>
#include <ExprTypeConverter.hxx>
#include <TestProg.hxx>
#include <evc_ArrayId.hxx>

#define EXPR_FILE "expr_units.init"



static struct expr_type_str_t {
    const char *common_name;
    const char *fundemental_name;
    ExprFundementalType value;
} expr_type_strings[] = {

    {"SCALAR", "EXPR_REAL", EXPR_REAL},  /* Normally units are used if they exist */
    {"ANY_REAL", "EXPR_ANY_REAL", EXPR_ANY_REAL},
    {"RATIO", "EXPR_RATIO", EXPR_RATIO},
    {"EXP_RATIO", "EXPR_EXP_RATIO", EXPR_EXP_RATIO},
    {"FS_RATIO", "EXPR_FS_RATIO", EXPR_FS_RATIO},
    {"DB_KNOWN_REFERENCE", "EXPR_DB", EXPR_DB},
    {"DB_UNKNOWN_REFERENCE", "EXPR_DB_UNKNOWN_REFERENCE", EXPR_DB_UNKNOWN_REFERENCE},
    {"BOOLEAN", "EXPR_BOOLEAN", EXPR_BOOLEAN},
    {"STRING", "EXPR_STRING", EXPR_STRING},
    {"PIN", "EXPR_PIN", EXPR_PIN},
    {"ENUM", "EXPR_ENUM", EXPR_ENUM},
    {"INTEGER", "EXPR_INTEGER", EXPR_INTEGER},
    {"UNSIGNED", "EXPR_UNSIGNED", EXPR_UNSIGNED},
    {"PATTERN_LABEL", "EXPR_PAT_LABEL", EXPR_PAT_LABEL},
    {"ARRAY", "EXPR_ARRAY", EXPR_ARRAY},
    {"SHMPTR", "EXPR_SHMPTR", EXPR_SHMPTR},
    {"OBJECT_REF", "EXPR_OBJECT_REF", EXPR_OBJECT_REF},
    {"ANY_OBJECT_REF", "EXPR_ANY_OBJECT_REF", EXPR_ANY_OBJECT_REF},
    {"NONE", "EXPR_NONE", EXPR_NONE},
    {"ANY", "EXPR_ANY", EXPR_ANY},
    {"OUTPUT_REF", "EXPR_OUTPUT_REF", EXPR_OUTPUT_REF},
    {"ANY_OUTPUT_REF", "EXPR_ANY_OUTPUT_REF", EXPR_ANY_OUTPUT_REF},
    {"BASIC_TYPE", "EXPR_BASIC_TYPE", EXPR_BASIC_CPLUSPLUS},
    {"PARAMETRIC_TEST", "EXPR_PARAMETRIC_TEST", EXPR_PARAMETRIC_TEST},
    {"FUNCTIONAL_TEST", "EXPR_FUNCTIONAL_TEST", EXPR_FUNCTIONAL_TEST},
    {"ILLEGAL", "EXPR_ILLEGAL_TYPE", EXPR_ILLEGAL_TYPE},
    {NULL}
};


/*-------------------------------------------
        FundmentalTypeName()
  -------------------------------------------*/
const char *
FundementalTypeName (ExprFundementalType type, bool getCommonName)
{
    if ((type < EXPR_REAL) || (type > EXPR_ILLEGAL_TYPE)) {
	char buffer[100];
	sprintf (buffer, "[FundementalTypeName(%d) Illegal type value!]", type);
	return EV_Buffer::Submit (buffer);
    }
    tr_assert (expr_type_strings[type - EXPR_REAL].value == type);

    if (getCommonName)
      return expr_type_strings[type - EXPR_REAL].common_name;
    else
      return expr_type_strings[type - EXPR_REAL].fundemental_name;
};				       /* FundmentalTypeName() */





/*********************************************************************************
 **********************************************************************************
 *
 *                    Value Conversion Functions 
 *
 **********************************************************************************
 **********************************************************************************/
double VoltsToDbv(double val)
{
    return EV_CURTP->DbvExprType.ConvertValueToExternal(val);
}

double DbvToVolts(double val)
{
    return EV_CURTP->DbvExprType.ConvertValueToInternal(val);
}

double VoltsToDbmv(double val)
{
    return EV_CURTP->DbmvExprType.ConvertValueToExternal(val);
}

double DbmvToVolts(double val)
{
    return EV_CURTP->DbmvExprType.ConvertValueToInternal(val);
}

double VoltsToDbuv(double val)
{
    return EV_CURTP->DbuvExprType.ConvertValueToExternal(val);
}

double DbuvToVolts(double val)
{
    return EV_CURTP->DbuvExprType.ConvertValueToInternal(val);
}

double WattsToDbm(double val)
{
    return EV_CURTP->DbmExprType.ConvertValueToExternal(val);
}

double DbmToWatts(double val)
{
    return EV_CURTP->DbmExprType.ConvertValueToInternal(val);
}

double RadiansToDegrees(double val)
{
    return EV_CURTP->RadianExprType.ConvertValueToInternal(val);
}

double DegreesToRadians(double val)
{
    return EV_CURTP->RadianExprType.ConvertValueToExternal(val);
}




/*********************************************************************************
**********************************************************************************
*
*                    ExprType Static Functions
*
**********************************************************************************
**********************************************************************************/

/*-------------------------------------------
        ExprType::do_initialization()
  -------------------------------------------*/
 /* The unit table is read from a disk file. This is performed once per process that uses ExprType. */
void ExprType::
do_initialization ()
{
    tr_assert (initialized == 0);

    /* File is ASCII, each line is of the format: NAME # # # # # ... where name is the units name
       (e.g. "Meter"). The lines must be ordered such that for any unit names that begin with
       the same sequence of letters, the longer name is first (e.g. V2 needs to be before V,
       Hz needs to be before H).  The series of numbers are the exponents for each
       of the simple units (i.e. Volts, Coulombs, Seconds, etc). There is a limit to the maximun
       number of units supported (MAX_NO_OF_UNITS is the .hxx file). Each of these simple units
       must have a name (i.e. there must be a line that has 0 for all of the rest of the simple
       units, and a 1 for this simple unit). Any line beginning with a '#' is ignored, as are blank
       lines. */

    int unit_index2 = 0;

    for (int unit_index = 0; exprUnits[unit_index].name; ++unit_index)
    {
        const char *name = exprUnits[unit_index].name;

        // Include the name in the public UnitNames and FloatUnitNames arrays
        // if the mask is set.
        if (exprUnits[unit_index].mask & FOR_PUBLIC_UNIT_NAMES) {
            UnitNames[unit_index2] = (char *) ::malloc (strlen (name) + 1);
            if (UnitNames[unit_index2] == NULL)
                tr_error_handler(FATAL, EXPR, TR, "EXPR_MALLOC", 0, __FILE__, __LINE__,
                                 strlen(name)+1);
            strcpy(UnitNames[unit_index2], name);
            FloatUnitNames[unit_index2] = (char *) ::malloc (strlen (name) + 1);
            if (FloatUnitNames[unit_index2] == NULL)
                tr_error_handler(FATAL, EXPR, TR, "EXPR_MALLOC", 0, __FILE__, __LINE__,
                                 strlen(name)+1);
            strcpy(FloatUnitNames[unit_index2++], name);
        }
        
	tr_assert (unit_index < MAX_NO_OF_UNITS);
    }

    // add integer, scalar and any real to public names array and mark end of list
    // the float public names array does not get integer
    // these arrays are used by method tool, FloatUnitNames is used for the
    // "Float..." menu, and UnitNames is used for the "Array..." menu
    UnitNames[unit_index2] = (char *) ::malloc (7);
    strcpy(UnitNames[unit_index2], "SCALAR");
    FloatUnitNames[unit_index2] = (char *) ::malloc (7);
    strcpy(FloatUnitNames[unit_index2++], "SCALAR");
    
    UnitNames[unit_index2] = (char *) ::malloc (9);
    strcpy(UnitNames[unit_index2], "ANY_REAL");
    FloatUnitNames[unit_index2] = (char *) ::malloc (9);
    strcpy(FloatUnitNames[unit_index2++], "ANY_REAL");
    FloatUnitNames[unit_index2] = NULL;
    
    UnitNames[unit_index2] = (char *) ::malloc (8);
    strcpy(UnitNames[unit_index2++], "INTEGER");
    UnitNames[unit_index2] = NULL;

    

    /* Initialize simple_unit_index. */
    int ii = 0;
    for (ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)	/* Blank it out */
	simple_unit_index[ii] = -1;
    for (ii = 0; exprUnits[ii].name; ii++) {
	int diff_exponents_found = 0;

	int jj = 0;
	for (jj = 0; jj < MAX_NO_OF_EXPONENTS; jj++)
	    diff_exponents_found += abs (exprUnits[ii].exponents[jj]);
	if (diff_exponents_found == 1) {	/* find which one */
	    for (jj = 0; jj < MAX_NO_OF_EXPONENTS; jj++)
                // D. Snitily - modified this to not overwrite the simple index
                // once it is found - there may be duplicates in the table
                // (e.g. S and s for seconds) and we want to consistently use
                // the first entry for printing the unit.
		if (exprUnits[ii].exponents[jj] == 1  && simple_unit_index[jj] == -1 )
		    simple_unit_index[jj] = ii;
	}
    }

    // Initialize the type converter classes - this initialization uses the
    // unit/exponent tables we just read in
    ExprTypeConverter::Initialize();
}



/*-------------------------------------------
        ExprType::getUnitTableIndex()
  -------------------------------------------*/
int ExprType::getUnitTableIndex(const char *string, int &unitLength)
{
    int table_index = -1;

    initialize();

    // Compare each unit in the unit table to the beginning portion of the
    // string. Note that the table must be organized so that for any units that
    // begin with the same sequence of characters, the longest unit name is first.
    if (string) {

        for (table_index = 0; exprUnits[table_index].name != NULL; table_index++) {
            int len = strlen(exprUnits[table_index].name);
            if (strncmp(exprUnits[table_index].name, string, len) == 0) {
                //!(exprUnits[table_index].mask & UNIT_INTERNAL_ONLY_MASK))
                // found match, set unit length and exit loop
                unitLength = len;
                break;
            }
        }
        if (exprUnits[table_index].name == NULL)
            table_index = -1;
    }

    
    return table_index;
}


/*-------------------------------------------
        ExprType::isNextWordValidUnit()
  -------------------------------------------*/
boolean ExprType::isNextWordValidUnit(const char *str)
{
    bool firstSlash = true;
    int totalLen = 0;
    int tableIndex = getUnitTableIndex(str, totalLen);
    while (tableIndex >= 0) {
        int unitLen = 0;
        tableIndex = getUnitTableIndex(str+totalLen, unitLen);

        // to check chars after first slash e.g. dB/V
        if (tableIndex < 0 && firstSlash && str[totalLen] == '/') {
            firstSlash = false;
            tableIndex = 0;
            unitLen    = 1;
        }

        totalLen += unitLen;
    }
    
    // If we found a unit, we need to check the next character to make sure we
    // really have a unit. It is not a unit if 
    // 1. the next character is alphanumeric (e.g. VVAA is a unit, VVAAfoo is not)
    // 2. the next character is "." (e.g. V.Min), "_" (e.g. V_something),
    //    or "(" (e.g. V(), a function)
    return (totalLen > 0 && isValidUnitDelimiter(str[totalLen]));
}

/*-------------------------------------------
        ExprType::isValidUnitDelimiter()
  -------------------------------------------*/
bool ExprType::isValidUnitDelimiter(char ch)
{
    return (!isalnum(ch) && ch != '.' && ch != '_' && ch != '(');
}



/*-------------------------------------------
        ExprType::ExprType()
  -------------------------------------------*/
ExprType::
ExprType ()
  : BaseSharedObject(),
    type(EXPR_NONE),
    any_real_status(ExprNotAnyReal),
    array_type(), // SHMNULL with default ctor
    array_size(-1),
    typeConverter()
{
    initialize ();
    resetUnitExponents();
};				       /* ExprType constructor */

/*-------------------------------------------
        ExprType::ExprType(fundemental_type)
  -------------------------------------------*/
ExprType::
ExprType (ExprFundementalType ft)
   :BaseSharedObject(),
    type(EXPR_NONE),
    any_real_status(ExprNotAnyReal),
    array_type(), // SHMNULL with default ctor
    array_size(-1),
    typeConverter()
{
    initialize ();
    SetType (ft);
};				       /* ExprType constructor */

/*-------------------------------------------
        ExprType::ExprType(char*)
  -------------------------------------------*/
ExprType::
ExprType (const char *str)
   :BaseSharedObject(),
    type(EXPR_NONE),
    any_real_status(ExprNotAnyReal),
    array_type(), // SHMNULL with default ctor
    array_size(-1),
    typeConverter()
{
    initialize ();
    type = EXPR_NONE;
    array_size = -1;
    SetType (str);
};				       /* ExprType constructor */



/*-------------------------------------------
        ExprType::ExprType(const ExprType &e)
  -------------------------------------------*/
ExprType::
ExprType (const ExprType & e)
   :BaseSharedObject(),
    type(EXPR_NONE),
    any_real_status(ExprNotAnyReal),
    array_type(), // SHMNULL with default ctor
    array_size(-1),
    typeConverter()
{
    // Use our operator= so we don't duplicate this code in multiple places.
    *this = e;
}

void ExprType::internalSetType(ExprFundementalType t)
{
  type = t;
  if (t == EXPR_ANY_REAL)
    any_real_status = ExprIsAnyReal;
  else
    any_real_status = ExprNotAnyReal;
}

ExprType & ExprType::
operator = (const ExprType &e)
{
    // The TRUE tells internalAssignOperator to free the array_type list if we
    // had one and this was reassigned to some type other than EXPR_ARRAY.
    // The internalAssignOperator function was added so that setIndirectType
    // could recurse through the array_type assignments without having
    // to delete and reallocate each array_type in the list.
    return internalAssignOperator(e, TRUE);
}

ExprType& ExprType::internalAssignOperator(const ExprType &e, boolean freeArrayType)
{
    if (this == &e)
        return *this;
        
    initialize ();
    type = e.type;
    any_real_status = e.any_real_status;
    array_size = e.array_size;

    typeConverter = e.typeConverter;
        
    // copy appropriate union variable
    resetUnitExponents();
    switch (type) {
    case EXPR_INTEGER:
    case EXPR_REAL:
    case EXPR_ANY_REAL:
        {
	  for (int ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
	    unit_exponents[ii] = e.unit_exponents[ii];
	}
	break;
    case EXPR_ENUM:
	enum_index = e.enum_index;
	break;
    case EXPR_ARRAY:
        // Copy the array type list from e to this.
        // Note that assignment ExprType whose type is not EXPR_ARRAY
        // will NOT assign the array_type even though it may have a value.
        // This is intentional, e.g. this code
        //    ExprType dataType = someExprType.GetIndirectType();
        // wants the resulting dataType to be only the array data type and
        // not to include the index type.
        if (!(e.array_type).IsNull())
	  setIndirectType(*e.array_type.dref());
	else 
	  // free the array_type list if we have one
	  freeArrayTypeList();

	break;
    case EXPR_OBJECT_REF:
    case EXPR_ANY_OBJECT_REF:
      {
        obj_group_type = e.obj_group_type;
        break;
      }
    default:
	break;
    }

    // If this is no longer an EXPR_ARRAY and we were told to free any existing
    // array type list, then do so. The freeArrayType flag was added so that we
    // can call this function to do the type assignment for each element in the
    // array type list (which are not of type EXPR_ARRAY) - in this case we don't
    // want to free this list because then the next call would just have to
    // reallocate it - better to just assign to what is already allocated.
    if (!array_type.IsNull() &&  type != EXPR_ARRAY  &&  freeArrayType)
      freeArrayTypeList();

    return *this;
}


/*-------------------------------------------
        ExprType::resetUnitExponents()
  -------------------------------------------*/
#if 0  // inlined this into the header file -BB

void ExprType::resetUnitExponents()
{
  for (int ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
    unit_exponents[ii] = 0;
}
#endif


/*-------------------------------------------
        ExprType::freeArrayTypeList()
  -------------------------------------------*/
void ExprType::freeArrayTypeList()
{
    ExprTypePtr etype_ptr = array_type;
    while (!etype_ptr.IsNull()) {
        ExprTypePtr free_me = etype_ptr;
        ExprType *next_type = etype_ptr.dref();
        if (next_type) //check the pointer
            {
            next_type->typeConverter.destruct();
            etype_ptr = next_type->array_type;
            }
        else
            etype_ptr.SetNull(); //force break
        free_me.free();
    }
    array_type.SetNull();
}

/*-------------------------------------------
        ExprType::~ExprType()
  -------------------------------------------*/
ExprType::
~ ExprType ()
{
    freeArrayTypeList();
    typeConverter.destruct();
};				       /* ExprType destructor */


/*-------------------------------------------
        ExprType::operate and its helpers
  -------------------------------------------*/
int ExprType::findUnitColumn(const char *unitName)
{
    int unitColumn = -1;
    if (unitColumn == -1) {
        int unitRow = -1;
	int i = 0;
        for (i = 0; i < MAX_NO_OF_UNITS  &&  unitRow == -1; i++)
            if (strcmp(exprUnits[i].name, unitName) == 0)
                unitRow = i;
        EV_ASSERT1(unitRow >= 0, "ExprType cannot find %s in unit's table!", unitName);
        for (i = 0; i < MAX_NO_OF_EXPONENTS  &&  unitColumn == -1; i++)
            if (exprUnits[unitRow].exponents[i] == 1)
                unitColumn = i;
        EV_ASSERT1(unitColumn >= 0, "ExprType cannot find %s unit's column!", unitName);
    }

    return unitColumn;
}

int ExprType::findFsColumn()
{
    static int fsColumn = -1;
    if (fsColumn == -1)
        fsColumn = findUnitColumn("FS");
    return fsColumn;
}

boolean ExprType::isaRealWithFsDenominator() const
{
    boolean haveOne = FALSE;
    int fsColumn = findFsColumn();

    if (fsColumn >= 0  &&  unit_exponents[fsColumn] < 0  &&
        IsaRealType())
      haveOne = TRUE;

    return haveOne;
}

int ExprType::operateOnReal(const ExprType & e1, const ExprType & e2, int op,
                            boolean operatingOnArrayData)
{
    // only call this function if both operands are real
    if (!e1.IsaRealType() ||  !e2.IsaRealType())
        return ERROR;
    
    int ii = 0;
    ExprProcessType process_type = Expr::GetProcessType();

    if (op == UNARY_MINUS) {
        *this = e1;
    }
    else if (op == MULT  ||  op == DIV)
    {    
        for (ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
            if (op == MULT)  // Add exponents for multiplication
                unit_exponents[ii] = e1.unit_exponents[ii] + e2.unit_exponents[ii];
            else             // Subtract exponents for division
                unit_exponents[ii] = e1.unit_exponents[ii] - e2.unit_exponents[ii];

        
        if (e1.type == EXPR_INTEGER && e2.type == EXPR_INTEGER)
            internalSetType(EXPR_INTEGER);
        else if (e1.type == EXPR_UNSIGNED && e2.type == EXPR_UNSIGNED)
            internalSetType(EXPR_UNSIGNED);
        else if ((e1.type == EXPR_UNSIGNED && e2.type == EXPR_INTEGER)  || 
                 (e1.type == EXPR_INTEGER && e2.type == EXPR_UNSIGNED))
            internalSetType(EXPR_INTEGER);
        else if (e1.type == EXPR_ANY_REAL || e2.type == EXPR_ANY_REAL)
            internalSetType(EXPR_ANY_REAL);
        else
            internalSetType(EXPR_REAL);

        // Now this function will figure out how to combine the type converters.
        // Also performs any needed type conversions resulting from the exponent
        // combination. For instance, V * dB/V = dB and needs to become EXPR_DB.
        typeConverter = ExprTypeConverter::CombineAndConvert(*this, e1.typeConverter.dref(),
                                                             e2.typeConverter.dref());
    }
    else if (op == PLUS  ||  op == MINUS ||
             (operatingOnArrayData &&  (op == AND || op == OR || op == XOR || op == NOT)))
    {
        // note - operatingOnArrayData flag allows reuse of this EXPR_ANY_REAL code
        // for combining array data types - some operations (like the logical ones
        // behave differently for array data...
        for (ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++) {	/* Verify exponents are equal */
            if (e1.unit_exponents[ii] != e2.unit_exponents[ii]) {
                if (process_type == EXPR_PROC_LOADER) {
                    if (e1.type == EXPR_ANY_REAL || e2.type == EXPR_ANY_REAL)
                    {
                        internalSetType(EXPR_ANY_REAL);
                        break;
                    }
                    else
                        return ERROR;
                }
                else if (process_type == EXPR_PROC_UI) {
                    if ((*e1.PrintUnit() == '\0'  && e1.type == EXPR_ANY_REAL) ||
                        (*e2.PrintUnit() == '\0'  && e2.type == EXPR_ANY_REAL))
                    {
                        internalSetType(EXPR_ANY_REAL);
                        break;
                    }
                    else
                        return ERROR;
                }
                else
                    return ERROR;
            }
            else
                unit_exponents[ii] = e1.unit_exponents[ii];
        }
        if (e1.type == EXPR_INTEGER && e2.type == EXPR_INTEGER)
            internalSetType(EXPR_INTEGER);
        else if (e1.type == EXPR_UNSIGNED && e2.type == EXPR_UNSIGNED)
            internalSetType(EXPR_UNSIGNED);
        else if ((e1.type == EXPR_UNSIGNED && e2.type == EXPR_INTEGER)  || 
                 (e1.type == EXPR_INTEGER && e2.type == EXPR_UNSIGNED))
            internalSetType(EXPR_INTEGER);
        else if (e1.type == EXPR_ANY_REAL || e2.type == EXPR_ANY_REAL)
            internalSetType(EXPR_ANY_REAL);
        else
            internalSetType(EXPR_REAL);
        
        // Copy type converter - this is a deep copy and it has it's own
        // exponent values - if we compared them and they were the same this is ok.
        // But what if we had an EXPR_ANY_REAL arg??
        typeConverter = e1.typeConverter;
    }			       /* + or - */
    else if (op == EQUAL      ||  op == NOT_EQUAL ||  op == GTR_EQUAL  ||
             op == LSS_EQUAL  ||  op == GTR_THEN  ||  op == LSS_THEN)
    {
        for (ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++) {	/* Verify exponents are equal */
            if (e1.unit_exponents[ii] != e2.unit_exponents[ii]) {
                if (process_type == EXPR_PROC_LOADER) {
                    if (e1.type == EXPR_ANY_REAL || e2.type == EXPR_ANY_REAL)
                        break;
                    else
                        return ERROR;
                }
                else if (process_type == EXPR_PROC_UI) {
                    if ((*e1.PrintUnit() == '\0' && e1.type == EXPR_ANY_REAL) ||
                        (*e2.PrintUnit() == '\0' && e2.type == EXPR_ANY_REAL))
                        break;
                    else
                        return ERROR;
                }
            }
        }
        SetType(EXPR_BOOLEAN);
    }			       /* boolean operators */
    else
        return ERROR;

    return END_OF_RPN;    // normal return - leaves token unchanged
}


int ExprType::operateOnMixedTypes(const ExprType & e1, const ExprType & e2, int op,
                                  boolean operatingOnArrayData)
{
    int rtnVal = END_OF_RPN;    // normal return - leaves token unchanged
    const ExprType *ptr1 = NULL, *ptr2 = NULL;        

    // For %FS, dB and exponential ratios, I need EXPR_REAL with the external unit
    // set in the exponents, i.e. I don't want the type converted, it will
    // have a typeConverter but it won't be called. EXPR_RATIO is similar except
    // that I need the n_ratio unit set in the exponents array instead of the
    // external form of % or ppm. In both cases the purpose is so I can use
    // operateOnReal to combine the units and handle the result appropriately.
    ExprType other1, other2;

    if (e1.IsaRealType())
        ptr1 = &e1;
    else if (e1.type == EXPR_DB  ||  e1.type == EXPR_EXP_RATIO ||
             e1.type == EXPR_FS_RATIO) {
        other1.SetType(e1.PrintUnit(), FALSE);
        ptr1 = &other1;
    }
   
    if (e2.IsaRealType())
        ptr2 = &e2;
    else if (e2.type == EXPR_DB  ||  e2.type == EXPR_EXP_RATIO ||
             e2.type == EXPR_FS_RATIO) {
        other2.SetType(e2.PrintUnit(), FALSE);
        ptr2 = &other2;
    }

    if (ptr1  &&  ptr2)
        rtnVal = operateOnReal(*ptr1, *ptr2, op, operatingOnArrayData);
    else
        rtnVal = ERROR;
    
    return rtnVal;
}


int ExprType::operateOnRatio(const ExprType & e1, const ExprType & e2, int op,
                             boolean operatingOnArrayData)
{
    int rtnVal = END_OF_RPN;    // normal return - leaves token unchanged

    // only call this function if one of the operands is a ratio
    if (e1.type != EXPR_RATIO   &&  e2.type != EXPR_RATIO)
        return ERROR;

    // If one is an array (and we're not already operating on array data)
    // then we have a ratio operating on an array. Call operateOnArray so that it
    // translates the operators into the array version.
    // If we are already operating on array data and we have an array, then I don't
    // know how to handle that (is that even allowed?) so just let it error out via
    // the cases below.
    if (!operatingOnArrayData && (e1.type == EXPR_ARRAY || e2.type == EXPR_ARRAY))
      return operateOnArray(e1, e2, op);
    
    // Ratio  + or -  Ratio
    if (e1.type == EXPR_RATIO  &&  e2.type == EXPR_RATIO &&
	(op == PLUS  ||  op == MINUS  ||  op == UNARY_MINUS || op == MULT || op == DIV))
    {
        // This will copy the type as well as the typeConverter. This arbitrarily
        // sets the result's format to that of the left hand operand.
        // E.g.  10% + 300ppm = 10.03%, 300ppm + 10% = 100300ppm
        *this = e1;
    }
    // Ratio,Ratio comparisons
    else if (e1.type == EXPR_RATIO  &&  e2.type == EXPR_RATIO &&
	     (op == EQUAL      ||  op == NOT_EQUAL ||  op == GTR_EQUAL  ||
	      op == LSS_EQUAL  ||  op == GTR_THEN  ||  op == LSS_THEN))
    {
        SetType(EXPR_BOOLEAN);
    }
    // Real - Ratio
    else if (e1.IsaRealType()  &&  op == MINUS)
    {
        *this = e1;
        rtnVal = RATIO_MINUS;
    }
    // Real + Ratio
    else if (e1.IsaRealType()  &&  op == PLUS)
    {
        *this = e1;
        rtnVal = RATIO_PLUS;
    }
    // Real * Ratio or Ratio * Real 
    else if (op == MULT) {
	if (e1.type == EXPR_RATIO)
	    *this = e2;         
	else                    
	    *this = e1; 
    }
    //Real / Ratio or Ratio / Real
    else if (op == DIV) {
	if (e1.type == EXPR_RATIO) {
            // call operateOnMixedTypes with a scalar for the numerator so that
	    // it will handle the translation of e2's units into the denominator
	    ExprType scalar(EXPR_REAL);
	    rtnVal = operateOnMixedTypes(scalar, e2, op, operatingOnArrayData);
	}
	else
	    *this = e1; 
    }
    else
        rtnVal = ERROR;

    return rtnVal;
}

int ExprType::operateOnFsRatio(const ExprType & e1, const ExprType & e2, int op,
                               boolean operatingOnArrayData)
{
    int rtnVal = END_OF_RPN;    // normal return - leaves token unchanged
    
    // only call this function if one of the operands is a %FS
    if (e1.type != EXPR_FS_RATIO   &&  e2.type != EXPR_FS_RATIO)
        return ERROR;
    
    // %FS  + or -  %FS
    if (e1.type == EXPR_FS_RATIO  &&  e2.type == EXPR_FS_RATIO &&
	(op == PLUS  ||  op == MINUS  ||  op == UNARY_MINUS))
    {
        *this = e1;
    }
    // %FS,%FS comparisons
    else if (e1.type == EXPR_FS_RATIO  &&  e2.type == EXPR_FS_RATIO &&
	     (op == EQUAL      ||  op == NOT_EQUAL ||  op == GTR_EQUAL  ||
	      op == LSS_EQUAL  ||  op == GTR_THEN  ||  op == LSS_THEN))
    {
        SetType(EXPR_BOOLEAN);
    }
    // these first two are the combination of a scalar with the %FS - result is %FS
    else if (e1.IsScalar()  && (op == MULT  ||  op == DIV)) {
        *this = e2;  
    }
    else if (e2.IsScalar()  && (op == MULT  ||  op == DIV)) {
        *this = e1;
    }
    // either 
    // 1. %FS * real with FS in denominator behaves like a ratio multiplication
    //       e.g.  10%FS * 3V/FS = 300mV
    // or
    // 2. everything else combines the units
    else if (op == MULT  ||  op == DIV) {
        // This is used for the first two cases which handle item 1 above. For those
        // I need an ExprType that's just FS and use it to cancel the FS in
        // the other denominator. Then the multiply operation produces
        // the correct result because the %FS value is in normalized form.
        ExprType fs("FS");
        
        if (op == MULT  && e1.isaRealWithFsDenominator())
            rtnVal = operateOnMixedTypes(e1, fs, op, operatingOnArrayData);
        else if (op == MULT  && e2.isaRealWithFsDenominator())
            rtnVal = operateOnMixedTypes(fs, e2, op, operatingOnArrayData);
        else 
            rtnVal = operateOnMixedTypes(e1, e2, op, operatingOnArrayData);
    }
    else
        rtnVal = ERROR;

    return rtnVal;
}


int ExprType::operateOnDb(const ExprType & e1, const ExprType & e2, int op,
                          boolean operatingOnArrayData)
{
    // only call this function if one of the operands is a dB
    if (e1.type != EXPR_DB  &&   e2.type != EXPR_DB)
        return ERROR;

    // If one is an array (and we're not already operating on array data)
    // then we have a dB operating on an array. Call operateOnArray so that it
    // translates the operators into the array version.
    // If we are already operating on array data and we have an array, then I don't
    // know how to handle that (is that even allowed?) so just let it error out via
    // the cases below.
    if (!operatingOnArrayData && (e1.type == EXPR_ARRAY || e2.type == EXPR_ARRAY))
      return operateOnArray(e1, e2, op);
	
    int rtnVal = END_OF_RPN;      // normal return - leaves token unchanged

    static ExprType volts("V");
    static ExprType watts("W");
    static ExprType amps("A");

    ExprProcessType process_type = Expr::GetProcessType();

    // if (+ or -) then either both must be dB or the left must be volts, amps or watts
    if (op == PLUS  ||  op == MINUS  ||  op == UNARY_MINUS) {
        if ((e1.type == EXPR_DB   &&   e2.type == EXPR_DB)  ||    // both args are dB
            e1.type == EXPR_DB_UNKNOWN_REFERENCE)                 // left is e.g. dBm0
            // this is simple addition/subtraction with type of left arg
            *this = e1;
        else if (e1.sameUnits(volts) || e1.sameUnits(amps) || e1.sameUnits(watts)) {
	    // left is V, A or W
            *this = e1;
            if (op == PLUS) {
                if (e1.sameUnits(watts))
                    rtnVal = DB_POWER_PLUS;
                else
                    rtnVal = DB_PLUS;
            }
            else if (op == MINUS) {
                if (e1.sameUnits(watts))
                    rtnVal = DB_POWER_MINUS;
                else
                    rtnVal = DB_MINUS;
            }
	}
	else if (e1.type == EXPR_ANY_REAL  &&  *e1.PrintUnit() == '\0' &&
		 (process_type == EXPR_PROC_LOADER || process_type == EXPR_PROC_UI))
	    // For this case leave the operator token unchanged - we should come back
	    // through and reparse when the ANY_REAL gets filled in. One hole is if a
	    // scalar has been entered - here in operate we have no way of
	    // distinguishing between an ANY_REAL expression that's empty and one
	    // that's a scalar...
	    internalSetType(EXPR_ANY_REAL);
        else
            rtnVal = ERROR;
    }
    // dB,dB comparisons
    else if (op == EQUAL      ||  op == NOT_EQUAL ||  op == GTR_EQUAL  ||
	     op == LSS_EQUAL  ||  op == GTR_THEN  ||  op == LSS_THEN)
    {
      // Either both must be db or one can be any real if its units aren't set yet.
      if ((e1.type == EXPR_DB  &&  e2.type == EXPR_DB) ||
	  ((process_type == EXPR_PROC_LOADER || process_type == EXPR_PROC_UI) &&
	   ((e1.type == EXPR_ANY_REAL  &&  *e1.PrintUnit() == '\0') ||
	    (e2.type == EXPR_ANY_REAL  &&  *e2.PrintUnit() == '\0'))))
        SetType(EXPR_BOOLEAN);
      else
	rtnVal = ERROR;
    }
    else if (op == MULT || op == DIV)
    {
        // combine the types into a real
        rtnVal = operateOnMixedTypes(e1, e2, op, operatingOnArrayData);
    }
    else
        rtnVal = ERROR;

    return rtnVal;
}


int ExprType::operateOnArray(const ExprType & e1, const ExprType & e2, int op)
{
    // only call this function if one of the operands is an array
    if (e1.type != EXPR_ARRAY  &&   e2.type != EXPR_ARRAY)
        return ERROR;

    int rtnVal = ERROR;      // we return a new token for all valid array ops
    
    const ExprType *e1DataType = NULL;
    const ExprType *e2DataType = NULL;
    if (e1.type != EXPR_ARRAY  ||  e2.type != EXPR_ARRAY)
    {
        // one arg is an array, the other is something else, e.g. real, dB, %, etc.
        if (e1.type == EXPR_ARRAY) {
            // the left arg is the array and the right is something else
            e1DataType = e1.GetIndirectType();
            e2DataType = &e2;
        }
        else {
            // the right arg is the array and the left is something else
            // Originally did not allow left operand of real with - or / 
            // e.g. wasn't sure what   5V - SomeArray   was suppose to mean?? 
            // Then realized that NewArray[i] = 5V - SomeArray[i] is semantically
            // acceptable. So added - and / back for this case.
            e1DataType = &e1;
            e2DataType = e2.GetIndirectType();;
        }
    }
    else if (e1.type == EXPR_ARRAY  &&   e2.type == EXPR_ARRAY  &&
             e1.CompatibleArrayIndices(e2)) {
        // both operands are arrays and their indices are compatible
        e1DataType = e1.GetIndirectType();
        e2DataType = e2.GetIndirectType();
    }
    
    // if we don't have both the data types set then either we had an illegal
    // operation or one of the arrays is missing its data type
    if (e1DataType != NULL  &&  e2DataType != NULL &&
        (op == PLUS || op == MINUS || op == AND || op == OR ||
         op == XOR || op == NOT || op == MULT  ||  op == DIV)) {
    
        // The resulting array's data type is the result of performing
        // the operation on the data types of e1 and e2. By calling operate
        // we get all the same type compatibility for array as any other
        // type and if both are real we also get the EXPR_ANY_REAL
        // allowances made by operateOnReal.
        ExprType newDataType;
        int dataOperation = newDataType.operate(*e1DataType, *e2DataType, op, TRUE);

        // translate the possible ops returned by operate into their array op
        switch (dataOperation) {
          case RATIO_PLUS:      rtnVal = ARRAY_RATIO_PLUS; break;
          case OCTAVE_PLUS:     rtnVal = ARRAY_OCTAVE_PLUS; break;
          case DECADE_PLUS:     rtnVal = ARRAY_DECADE_PLUS; break;
          case DB_PLUS:         rtnVal = ARRAY_DB_PLUS; break;
          case DB_POWER_PLUS:   rtnVal = ARRAY_DB_POWER_PLUS; break;
          case RATIO_MINUS:     rtnVal = ARRAY_RATIO_MINUS; break;
          case OCTAVE_MINUS:    rtnVal = ARRAY_OCTAVE_MINUS; break;
          case DECADE_MINUS:    rtnVal = ARRAY_DECADE_MINUS; break;
          case DB_MINUS:        rtnVal = ARRAY_DB_MINUS; break;
          case DB_POWER_MINUS:  rtnVal = ARRAY_DB_POWER_MINUS; break;

          case END_OF_RPN:
            // this is the normal return from operate when it does not change token
            switch (op) {
              case PLUS:  rtnVal = ARRAY_PLUS; break;
              case MINUS: rtnVal = ARRAY_MINUS; break;
              case MULT:  rtnVal = ARRAY_MULT; break;
              case DIV:   rtnVal = ARRAY_DIV; break;
              case AND:   rtnVal = ARRAY_AND; break;
              case OR:    rtnVal = ARRAY_OR; break;
              case XOR:   rtnVal = ARRAY_XOR; break;
              case NOT:   rtnVal = ARRAY_NOT; break;
            }
        }
            
        if (rtnVal != ERROR) {
            SetIndirectType(newDataType);

            if (e1.type != EXPR_ARRAY) 
                SetArrayIndexType(*e2.GetArrayIndexType());
            else if (e2.type != EXPR_ARRAY)
                SetArrayIndexType(*e1.GetArrayIndexType());
            else {
                // Both are arrays and we know that they have compatible indices.
                // Hence, each time through the loop, we should be guaranteed to have
                // either both type1 and type2 or neither.
                // We should always have myType, because in all cases it is what
                // we just set/created in the last call to either SetIndirectType
                // or setIndirectType.
                const ExprType *type1 = e1.GetArrayIndexType();
                const ExprType *type2 = e2.GetArrayIndexType();
                ExprType *myType = (ExprType *)GetIndirectType();
                while (type1  &&  type2  &&  myType) {
                    if (type2->GetType() == EXPR_ANY_REAL)
                        myType->setIndirectType(*type2, FALSE);
                    else
                        myType->setIndirectType(*type1, FALSE);
                    type1 = type1->GetIndirectType();
                    type2 = type2->GetIndirectType();
                    myType = (ExprType *)(myType->GetIndirectType());
                }
            }
        }
    }

    return rtnVal;
}


/* This routine decides which operators may be used to combine which types and units of
    sub-expressions. It is a straight-forward, brute-force approach. */
int ExprType::
operate (const ExprType & e1, const ExprType & e2, int op,
         boolean operatingOnArrayData)
{
    initialize ();

    
    /*******************  EXPR_BOOLEAN     EXPR_BOOLEAN    *************************/
    if (e1.type == EXPR_BOOLEAN  &&  e2.type == EXPR_BOOLEAN &&
	(op == AND  ||  op == OR  ||  op == XOR ||  op == NOT  ||
         op == EQUAL  ||  op == NOT_EQUAL))
    {
        SetType(EXPR_BOOLEAN);
    }
    
    /*******************  EXPR_REAL     EXPR_REAL         *************************/
    else if (e1.IsaRealType()  &&  e2.IsaRealType())
    {
        return operateOnReal(e1, e2, op, operatingOnArrayData);
    }
    
    /*******************  either expr is an  EXPR_RATIO    *************************/
    else if (e1.type == EXPR_RATIO  ||  e2.type == EXPR_RATIO)
    {
        return operateOnRatio(e1, e2, op, operatingOnArrayData);
    }
    
    /*******************  either expr is an  EXPR_FS_RATIO    *************************/
    else if (e1.type == EXPR_FS_RATIO  ||  e2.type == EXPR_FS_RATIO)
    {
        return operateOnFsRatio(e1, e2, op, operatingOnArrayData);
    }
    
    /*******************    EXPR_REAL      EXPR_EXP_RATIO  *************************/
    else if (e1.IsaRealType()  &&  e2.type == EXPR_EXP_RATIO &&
             (op == PLUS  || op == MINUS))
    {
        *this = e1;
        if (strcmp(e2.PrintUnit(), "octave") == 0) {
            if (op == PLUS)
                return OCTAVE_PLUS;
            else
                return OCTAVE_MINUS;
        }
        else {   // must be decade
            if (op == PLUS)
                return DECADE_PLUS;
            else
                return DECADE_MINUS;
        }
    }
    
    /********************    EXPR_EXP_RATIO    EXPR_EXP_RATIO  ***********************/
    else if (e1.type == EXPR_EXP_RATIO &&  e2.type == EXPR_EXP_RATIO)
    {
        if (op == PLUS  || op == MINUS) {
            // require same type of exp ratio to add them
            if (strcmp(e1.PrintUnit(), e2.PrintUnit()) == 0)
                *this = e1;
            else
                return ERROR;
        }
        else if (op == MULT  || op == DIV) {

            // This will make EXPR_REALs with the octave/decade exponent set and the
            // FALSE will tell it not to do the type conversion to EXPR_EXP_RATIO
            ExprType other1, other2;
            other1.SetType(e1.PrintUnit(), FALSE);
            other2.SetType(e2.PrintUnit(), FALSE);
            return operateOnReal(other1, other2, op, operatingOnArrayData);
        }
        else
	    return ERROR;
    }

    /*******************    either expr is an   EXPR_DB   *************************/
    else if (e1.type == EXPR_DB  ||  e2.type == EXPR_DB)
    {
        return operateOnDb(e1, e2, op, operatingOnArrayData);
    }

    /*******************  EXPR_ENUM     EXPR_ENUM         *************************/
    else if (e1.type == EXPR_ENUM   &&
             e1 == e2               &&           // this guarantees same enum type
             (op == EQUAL  ||  op == NOT_EQUAL))
    {
        SetType(EXPR_BOOLEAN);
    }


    /*******************  EXPR_PIN     EXPR_PIN         *************************/
    else if (e1.type == EXPR_PIN  &&  e2.type == EXPR_PIN)
    {
	if (op == MULT  || /* Intersection */
	    op == PLUS  || /* Union */
	    op == MINUS)   /* Difference */
	    internalSetType(EXPR_PIN);
	else if (op == EQUAL     ||	/* Equality */
		 op == NOT_EQUAL ||	/* Inequality */
		 op == GTR_THEN  ||	/* Proper superset */
		 op == GTR_EQUAL ||	/* Improper superset */
		 op == LSS_THEN  ||	/* Proper subset */
		 op == LSS_EQUAL)	/* Improper subset */
	    SetType(EXPR_BOOLEAN);
	else
	    return ERROR;
    }				       /* if type == EXPR_PIN, EXPR_PIN */


    /* SPR148696, EXPR_PAT_LABEL operations no longer allowed */
    

    /*******************    either is EXPR_ARRAY     *************************/
    else if (e1.type == EXPR_ARRAY  ||  e2.type == EXPR_ARRAY)
    {
        return operateOnArray(e1, e2, op);
    }

    /*******************  other combinations   *************************/
    else
	return ERROR;

    return END_OF_RPN;		       /* normal return */
}


// This version is for callers outside of the expression module who don't
// have access to token types. I added it for use by one of the DataArray
// return type functions and for simplicity kept it to the simple arithmetic
// operators. Others can be added later if needed.
boolean ExprType::operate (const ExprType & e1, const ExprType & e2, char op)
{
  boolean status = FALSE;
  
  int opVal = 0;
  switch (op) {
    case '+': opVal = PLUS; break;
    case '-': opVal = MINUS; break;
    case '*': opVal = MULT; break;
    case '/': opVal = DIV; break;
    default: return FALSE;
  }
  int returned = operate(e1, e2, opVal);
  if (returned != ERROR)
    status = TRUE;
  return status;
}


boolean ExprType::sameUnits(const ExprType &e) const
{
  if (!IsaRealType() || !e.IsaRealType())
    return FALSE;
  
  for (int i = 0; i < MAX_NO_OF_EXPONENTS; i++)
    if (unit_exponents[i] != e.unit_exponents[i])
      return FALSE;
  
  return TRUE;
}

/*-------------------------------------------
        ExprType::parseArrayType()
  -------------------------------------------*/
/* convert a string representation of an array type into the internal representation. */
/* return true if it is a valid array type specification */
boolean ExprType::parseArrayType(const char *type_string, boolean convertType, 
                                                                    const token_type* token) 
{
    // The following are all legal examples: "V[]" "V[s]" "V[256]" "V[256s]" "[]"
    // When there is no data type it is defaulted to EXPR_REAL
    // and when there is no index type it is defaulted to EXPR_INTEGER
    boolean status = FALSE;
    ExprType *data_type = NULL, *index_type = NULL;
    
    // Make sure there is at least one an opening and closing bracket.
    char *bracket_ptr = (char *)strchr (type_string, '[');
    char *closing_bracket_ptr = (char *)strchr (type_string, ']');
    if (bracket_ptr==NULL || closing_bracket_ptr==NULL)
        return status;
        
    // The stuff before the bracket specifies the data type - if there isn't anything
    // there then default it to EXPR_REAL
    data_type = new(BASE_SHARED_SHMINFO) ExprType(EXPR_REAL);
    if (bracket_ptr != type_string) {
        int data_type_len = bracket_ptr - type_string;
        char *data_type_string = new char[data_type_len+1];
        strncpy(data_type_string, type_string, data_type_len);
        data_type_string[data_type_len] = '\0';
        data_type->SetType(data_type_string, convertType);

        // Make sure the type is valid and is not EXPR_ARRAY
        // i.e. "ARRAY[]" is not legal syntax for a multi-dimensional array
        if (data_type->type == EXPR_ILLEGAL_TYPE || data_type->type == EXPR_ARRAY) {
            delete data_type;
            data_type = NULL;
        }
        delete[] data_type_string;
    }
    
    // Get the index type.
    if (data_type)
        index_type = parseArrayIndexType(bracket_ptr, 0, convertType);

    // If we have both the data and index type then there weren't any errors.
    if (data_type  &&  index_type) {
        status = TRUE;
        internalSetType(EXPR_ARRAY);
        array_type = *data_type;
        data_type->array_type = *index_type;
    }
    else {
        Expr::ParseError(__FILE__, __LINE__, ERR_EVERROR, token, "EXPR_INVALID_ARRAY", EV_NS(type_string));
        if (data_type)
            delete data_type;
    }
    
    return status;
}

ExprType* ExprType::parseArrayIndexType(const char *type_string, int numSoFar, 
                                        boolean convertType)
{
    ExprType *index_type = NULL;
    boolean status = TRUE;
    char *bracket_ptr = (char *)strchr (type_string, '[');
    char *closing_bracket_ptr = (char *)strchr (type_string, ']');
    if (bracket_ptr==NULL || closing_bracket_ptr==NULL)
        return index_type;

    if (closing_bracket_ptr[1] != '\0' && numSoFar == ev_ArrayCoordinate::MaxDimension)
        return index_type;

    // Default is integer
    index_type = new(BASE_SHARED_SHMINFO) ExprType(EXPR_INTEGER);
    
    if (closing_bracket_ptr != bracket_ptr) {
        int index_type_len = closing_bracket_ptr - bracket_ptr - 1;
        char *index_type_string = new char[index_type_len+1];
        strncpy(index_type_string, bracket_ptr+1, index_type_len);
        index_type_string[index_type_len] = '\0';

        // Size does not have to be specified, but it must be positive and
        // what follows must be a valid type or unit specifier which means
        // at a minimum it must either begin with a letter or a percent sign.
        char *rest_of_string = NULL;
        int size = strtol(index_type_string, &rest_of_string, 10);
        if (size < 0  ||  rest_of_string == NULL  ||  *rest_of_string == '\0' ||
            !(isalpha(*rest_of_string)  || *rest_of_string == '%'  ||
              *rest_of_string == ']'))
            status = FALSE;

        if (status  &&  *rest_of_string != ']') {
            index_type->SetType(rest_of_string, convertType);
            index_type->array_size = size;
            
            // Make sure the type is valid and is not EXPR_ARRAY
            // i.e. "[ARRAY]" or "[V[s]] is not a valid multi-dimensional array type
            if (index_type->type == EXPR_ILLEGAL_TYPE ||
                index_type->type == EXPR_ARRAY) {
                status = FALSE;
	        delete index_type;
		index_type = NULL;
		return index_type;
	    }
        }
            
        delete [] index_type_string;
    }

    if (closing_bracket_ptr[1] != '\0') {
        ExprType *next_index = parseArrayIndexType(closing_bracket_ptr + 1,
                                                   numSoFar + 1, convertType);
        if (next_index)
            index_type->array_type = *next_index;
        else {
            delete index_type;
            index_type = NULL;
        }
    }

    return index_type;
}



/*-------------------------------------------
        ExprType::parse()
  -------------------------------------------*/
 /* convert a string representation of a type and/or unit into the internal representation. */
boolean ExprType::
parse (const char *string, ExprFundementalType defaultType, boolean convertType,
       const token_type* token, bool issueErrors)
{
    initialize ();

    resetUnitExponents();

    // This is needed for calls not makde from SetType, e.g. SetUnits. SetType also
    // does the destruct (it has to because it doesn't always call parse) -- so when
    // called from there this is a duplication of effort but still cleaner this
    // way than adding the destruct call to SetUnits.
    if (convertType)
      typeConverter.destruct();
    
    int index = 0;
    int numerator = 1;		       /* Flag indicating whether the units being scanned are on
				          the numerator or the denominator (i.e. before or after
				          the /) */
    int unrecognizedUnit = 0;
    int needsConversion = FALSE;
    
    // Handle the special case where the numerator is a scalar, 
    // by allowing SCALAR to appear as the numerator type. We need
    // to write expression types to the eva file like this. For gui
    // printing, we just print the value without a type in the numerator.
    for (int slashIndex = 0; string[slashIndex] != '\0'; slashIndex++)
      if (string[slashIndex] == '/')
	if (strncmp(string, "SCALAR", 6) == 0) {
	  index = slashIndex;
	  break;
	}
	    
    while (string[index] != '\0') {

	if (string[index] == '/') {
            // D. Snitily 5/97 - modified the code below to remove expectation
            // of the second '/' - complex units are now represented by a single '/'
            
            // D. Snitily 12/97 - removed this tr_assert
	    //   tr_assert (numerator);
            // If we are here because we are parsing an expression, a type string with
            // 2 slashes will never happen anyway and if we are parsing only an ExprType
            // (like from MethodTool) then a tr_assert is not the right behavior!
            if (!numerator) {
                if (issueErrors)
                  tr_unrecognized_unit_yyerror (__FILE__, __LINE__, ERR_EVERROR, token, "/", string + index);
                resetUnitExponents();
                return FALSE;
            }
            
	    numerator = 0;
	    index++;
	    continue;
	}

	/* Get the table index for the next unit */
        int unitLen = 0;
        int table_index = getUnitTableIndex(string+index, unitLen);
        if (table_index < 0  ||  exprUnits[table_index].name == NULL) {
            unrecognizedUnit = 1;
            break;
	}

        // Check the mask for this unit
        //    - CONVERT_WHEN_PRIMITIVE_MASK - convert when the unit is not combined
        //          with any other units. E.g. %, dB
        //    - CONVERT_ALWAYS_MASK - this unit is always converted, even if it is
        //          combined with other units. E.g. dBV
        //    - CONVERT_AND_REQUIRE_PRIMITIVE_MASK - This unit needs conversion and
        //          may NOT be combined with other types.
        //
        int isPrimitive = 0;
        if (index == 0  &&  string[unitLen] == '\0')
            isPrimitive = 1;
        if ((exprUnits[table_index].mask & CONVERT_ALWAYS_MASK) ||
            (isPrimitive &&
             (exprUnits[table_index].mask & CONVERT_WHEN_PRIMITIVE_MASK)))
        {
            needsConversion = TRUE;
        }
        else if (exprUnits[table_index].mask & CONVERT_AND_REQUIRE_PRIMITIVE_MASK)
        {
            if (!isPrimitive) {
                unrecognizedUnit = 1;
                break;
            }
            else
                needsConversion = TRUE;
        }
        else if (exprUnits[table_index].mask & UNIT_INTERNAL_ONLY_MASK)
        {
            unrecognizedUnit = 1;
            break;
        }
        
        /* set up index for next unit */
	index += unitLen;

	/* Set unit_exponents entry for this unit */
        for (int ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
            if (numerator)
                unit_exponents[ii] += exprUnits[table_index].exponents[ii];
            else
                unit_exponents[ii] -= exprUnits[table_index].exponents[ii];
    }

    if (unrecognizedUnit) {
        if (issueErrors) {
          char unit[2];
          unit[0] = string[index];
          unit[1] = '\0';
          tr_unrecognized_unit_yyerror(__FILE__, __LINE__, ERR_EVERROR, token, unit, string);
        }
        resetUnitExponents();
        return FALSE;
    }
    else if (needsConversion)
        typeConverter = ExprTypeConverter::MakeConverter(unit_exponents);

    internalSetType(defaultType);
    if (typeConverter.dref() && convertType)
        typeConverter.dref()->convertTypeToInternal(*this);
    
    return TRUE;
};				       /* ExprType parse() */

/*-------------------------------------------
        ExprType::ConvertTypeToInternal()
  -------------------------------------------*/
double ExprType::ConvertValueToInternal(double value) const
{
    return (!IsEnvisionConstant(value) && !typeConverter.IsNull()) ?
        typeConverter->convertValueToInternal(value) : value;
}

//
// These functions are used by method tool during code generation and by the
// test method load/unload functions in the ANY_REAL cases.
// 8/99 Replaced simple string compares with additions made to ExprTypeConverter class.
// Needed to be able to get converter functions at runtime for usage with
// ANY_REAL method arguments and wanted to reduce overhead so non-converted types
// would not be effected.
const char* ExprType::GetMethodInputValueConvFnName() const
{
  if (typeConverter.dref())
    return typeConverter->GetMethodInputValueConvFnName();
  else if (type == EXPR_ARRAY &&  GetIndirectType())
    return GetIndirectType()->GetMethodInputValueConvFnName();
  else
    return "NULL";
}

ExprValueConversionFn ExprType::GetMethodInputValueConvFn() const
{
  if (typeConverter.dref())
    return typeConverter->GetMethodInputValueConvFn();
  else if (type == EXPR_ARRAY &&  GetIndirectType())
    return GetIndirectType()->GetMethodInputValueConvFn();
  else
    return NULL;
}

const char* ExprType::GetMethodOutputValueConvFnName() const
{
  if (typeConverter.dref())
    return typeConverter->GetMethodOutputValueConvFnName();
  else if (type == EXPR_ARRAY &&  GetIndirectType())
    return GetIndirectType()->GetMethodOutputValueConvFnName();
  else
    return "NULL";
}

ExprValueConversionFn ExprType::GetMethodOutputValueConvFn() const
{
  if (typeConverter.dref())
    return typeConverter->GetMethodOutputValueConvFn();
  else if (type == EXPR_ARRAY &&  GetIndirectType())
    return GetIndirectType()->GetMethodOutputValueConvFn();
  else
    return NULL;
}

double ExprType::ConvertMethodValueToInternal(double val) const
{
  // If I get a function from GetMethodOutputValueConvFn, then the
  // conversion should be done. Otherwise it shouldn't.
  if (GetMethodOutputValueConvFn() == NULL)
    return val;
  else
    // I could just call the function I got back above but this is a little more direct.
    return ConvertValueToInternal(val);
}


/*-------------------------------------------
        ExprType::ConvertValueToExternal()
  -------------------------------------------*/
double ExprType::ConvertValueToExternal(double val) const
{
    return (!IsEnvisionConstant(val) && !typeConverter.IsNull()) ?
        typeConverter->convertValueToExternal(val) : val;
}


/*-------------------------------------------
        ExprType::PrintUnit()
  -------------------------------------------*/
const char *ExprType::
PrintUnit ()
const
{
    if (type == EXPR_ENUM  || type == EXPR_OBJECT_REF || type == EXPR_ANY_OBJECT_REF)
      return "";

    initialize ();

    // The return buffer and the denominator buffer
    static EV_String rbuf(80);
    static EV_String dbuf(80);
    rbuf.replace(0, '\0');
    dbuf.replace(0, '\0');

    if (typeConverter.IsNull()) {
	int ii = 0;
        for (ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
            if (unit_exponents[ii] != 0)
                break;
        if (ii == MAX_NO_OF_EXPONENTS)
            // then we don't have any units
            return "";
    }

    // This will point to our original exponents if we have no type converter
    // or the copy we make if we do have a converter.
    const signed char *unit_exp = NULL;
    
    signed char exp_copy[MAX_NO_OF_EXPONENTS];
    const char *convertedUnits = NULL;
    if (!typeConverter.IsNull()) {
        // copy the unit exponents first - the type converter needs to subtract out
        // what it printed for us
        for (int i = 0; i < MAX_NO_OF_EXPONENTS; i++)
            exp_copy[i] = unit_exponents[i];
        unit_exp = exp_copy;
        convertedUnits = typeConverter.dref()->printUnit(exp_copy);
    }
    else
        unit_exp = unit_exponents;
    

    // Look for an exact match in the unit_table for the remaining units
    for (int ii = 0; exprUnits[ii].name; ii++) {
        tr_assert (ii < MAX_NO_OF_UNITS);
	int jj = 0;
        for (jj = 0; jj < MAX_NO_OF_EXPONENTS; jj++)
            if (unit_exp[jj] != exprUnits[ii].exponents[jj])
                // unit_exponents doesn't match, so go on to next entry
                break;
        if (jj == MAX_NO_OF_EXPONENTS) {	/* A match! */
            rbuf.copy(exprUnits[ii].name);
            break;
        }
    }				       /* for ii */

    // If rbuf has not been set then we didn't have an exact match. 
    // Make one pass through the unit_exponents array. Write the positive exponents 
    // into the output string (this is the numerator) and store the negative
    // exponents in the denominator string so we can concatenate it at the end.
    if (rbuf.isEmpty())
      for (int i = 0; i < MAX_NO_OF_EXPONENTS; i++) {
	int exponent = unit_exp[i];

	while (exponent != 0) {
            if (exponent > 0) {
                // concatenate numerator directly onto the return string
                rbuf.concat(exprUnits[simple_unit_index[i]].name);
                exponent--;
            }
            else {
                // concatenate denominator into temporary space
                dbuf.concat(exprUnits[simple_unit_index[i]].name);
                exponent++;
            }
	}
      }

    // concatenate all the right stuff onto the return string
    char *convertedSlashPos = NULL;
    if (convertedUnits  &&  *convertedUnits) {
        convertedSlashPos = (char *)strchr(convertedUnits, '/');
        int ncharToCat = convertedSlashPos ? convertedSlashPos - convertedUnits
                                           : strlen(convertedUnits);

        // I'm not sure if strncat null terminates the result or not so make sure
        rbuf.concat(convertedUnits, ncharToCat);
    }
    
    if (dbuf[0] != '\0'  ||  convertedSlashPos) {
        rbuf.concat("/");

        if (dbuf[0] != '\0')
            rbuf.concat(dbuf);

        if (convertedSlashPos)
            rbuf.concat(convertedSlashPos+1);
    }

    return EV_Buffer::Submit (rbuf.getSafeString());
}


/*-------------------------------------------
        ExprType::PrintType()
  -------------------------------------------*/
const char *ExprType::
PrintType ()
const
{
    initialize ();
    tr_assert (initialized != 0);
    
    static EV_String buffer(100);
    const char *ptr = NULL;
    
    if ((type < EXPR_REAL) || (type > EXPR_ILLEGAL_TYPE)) {
	buffer.sprintf("[ExprType::PrintType() Illegal type value (%d) this=%08x!]", type, this);
	return EV_Buffer::Submit (buffer.getString());
    }
    tr_assert (expr_type_strings[type - EXPR_REAL].value == type);

    switch (type) {
      case EXPR_REAL:
      case EXPR_ANY_REAL:
      case EXPR_RATIO:
      case EXPR_FS_RATIO:
      case EXPR_EXP_RATIO:
      case EXPR_DB:
      case EXPR_DB_UNKNOWN_REFERENCE:
        // If this returns an empty string we get the common_name below.
	ptr = PrintUnit ();
        break;
      case EXPR_ENUM:
	buffer.sprintf("%s", EV_NS(ev_EnumTypeName (enum_index)));
	ptr = EV_Buffer::Submit (buffer.getSafeString());
        break;
      case EXPR_ARRAY:
        ptr = printArrayType();
        break;
      case EXPR_OBJECT_REF:
      case EXPR_ANY_OBJECT_REF:
      {
        const char *typeStr = ev_GetTypeStr(obj_group_type);
        buffer.sprintf("EXPR_OBJECT_REF<%s>",
                       typeStr == NULL ? "EV_NOTHING" : typeStr);
        ptr = EV_Buffer::Submit (buffer.getSafeString());
        break;
      }
      default:
        break;
    }
    
    if (ptr == NULL  || *ptr == '\0')
      ptr = expr_type_strings[type - EXPR_REAL].common_name;
    else if (ptr && *ptr == '/') {
      // then this is a complex unit with no units in the numerator
      buffer.sprintf("%s%s", "SCALAR", ptr);
      ptr  = EV_Buffer::Submit (buffer.getString());
    }
    
    return ptr;
}				       /* ExprType::PrintType() */

/*-------------------------------------------
        ExprType::PrintAnyUnit()
  -------------------------------------------*/
const char *ExprType::
PrintAnyUnit(bool noFundType)
const
{
    initialize ();
    tr_assert (initialized != 0);

    if ((type < EXPR_REAL) || (type > EXPR_ILLEGAL_TYPE)) {
	char buffer[100];
	sprintf (buffer, "[ExprType::PrintType() Illegal type value (%d) this=%p!]", type, this);
	return EV_Buffer::Submit (buffer);
    }
    tr_assert (expr_type_strings[type - EXPR_REAL].value == type);

    // Note: The difference between this and PrintType is that when there are no
    // units, PrintType always prints the fundemental type. This function only
    // prints the fundemental type for types that don't have units. E.g. for an
    // EXPR_REAL with no units, PrintType returns "EXPR_REAL" while this
    // function returns "". Also, if noFundType is true, then fundemental types are
    // also never printed, "" is returned instead.
    switch (type) {
      case EXPR_REAL:
      case EXPR_ANY_REAL:
      case EXPR_RATIO:
      case EXPR_FS_RATIO:
      case EXPR_EXP_RATIO:
      case EXPR_DB:
      case EXPR_DB_UNKNOWN_REFERENCE:
	return PrintUnit ();
      case EXPR_ENUM:
        {
	static EV_String buffer(80);

	buffer.sprintf("%s", EV_NS(ev_EnumTypeName (enum_index)));
	return EV_Buffer::Submit (buffer.getSafeString());
        }
      case EXPR_ARRAY:
        return printArrayType();
      default:
        if (noFundType)
          return "";
        else
          return EV_Buffer::Submit (expr_type_strings[type - EXPR_REAL].common_name);
    }
}				       /* ExprType::PrintType() */

/*-------------------------------------------
        ExprType::printArrayType()
  -------------------------------------------*/
const char* ExprType::printArrayType() const
{
    if (array_type.IsNull())
        return expr_type_strings[EXPR_ARRAY - EXPR_REAL].common_name;
    else {

        // It should not be possible to create an EXPR_ARRAY type without
        // a data and index type - should at least always have defaults. So if
        // either are NULL something is wrong.
        ExprType *dataType = array_type.dref();
        EV_ASSERT0(dataType, "printArrayType has EXPR_ARRAY with NULL data type!!");

        ExprType *indexType = dataType->array_type.dref();
        
        static EV_String indexBuffer(200);
        indexBuffer.replace(0, '\0');
        
        while (indexType) {
            const char* indexString = indexType->PrintType();
            
            if (indexType->array_size > 0)
                indexBuffer.concatSprintf("[%d%s]", indexType->array_size, indexString);
            else
                // size is not specified
                indexBuffer.concatSprintf("[%s]", indexString);

            indexType = indexType->array_type.dref();
        }
        
        const char *dataString = "";
        if (dataType->type != EXPR_NONE)
            dataString = dataType->PrintType();

        static EV_String typeBuffer(200);
        typeBuffer.sprintf("%s%s", dataString, indexBuffer.getSafeString());
        
        return EV_Buffer::Submit(typeBuffer.getSafeString());
    }
}


/*-------------------------------------------
        ExprType::SetType()
  -------------------------------------------*/
void ExprType::
SetType (const char *type_string, boolean convertType, const token_type* token,
         bool issueErrors) 
{
    initialize ();

    // Only null the existing typeConverter if we are creating a new one as needed.
    // When convertType is NULL we are being called internally from another function
    // that is manipulating the type and whatever typeConverter we have we want to keep.
    if (convertType)
        typeConverter.destruct();
    any_real_status = ExprNotAnyReal;
    
    if ((type_string == NULL) || (type_string[0] == '\0')) {
	type = EXPR_NONE;
	return;
    }

    /* if type_string ends with a ':' - then by definition it is an enumeration. Otherwise assume
       it is REAL. If it contains a ':' anywhere besides the end then it is an error (REAL units
       can't contain ':') */
    char *colon_ptr = (char *)strchr (type_string, ':');

    /* if the type string contains a left bracket then assume it is an array specifier */
    char *bracket_ptr = (char *)strchr (type_string, '[');

    /* if the type string contains an angle bracket then assume it's an object ref */
    char *l_angle_bracket_ptr = (char *)strchr (type_string, '<');


    if (colon_ptr != NULL) {	       /* then ENUM */
	type = EXPR_ENUM;
	tr_assert (colon_ptr[1] == '\0');	/* verify that the colon is at the end. */

	enum_index = ev_EnumTypeLookup (type_string);
    }
    else if (bracket_ptr != NULL) {
        if (!parseArrayType(type_string, convertType, token))
            type = EXPR_ILLEGAL_TYPE;
    }
    else if (l_angle_bracket_ptr != NULL) {
      /* it must begin with the EXPR_OBJECT_REF fundemental type and have a '>' */
      char *r_angle_bracket_ptr = (char *)strchr (type_string, '>');
      if (r_angle_bracket_ptr != NULL   && 
          strncmp(type_string, "EXPR_OBJECT_REF", 15) == 0) {
        /* what is between the "< ... >" is the ev_type */
        int type_len = r_angle_bracket_ptr - l_angle_bracket_ptr - 1;
        char *type_name = new char[type_len + 1];
        strncpy(type_name, l_angle_bracket_ptr+1, type_len);
        type_name[type_len] = '\0';
        ev_type objType = ev_GetType(type_name);
        if (objType != EV_NOTHING) {
          type = EXPR_OBJECT_REF;
          obj_group_type = objType;
        }
        else
          type = EXPR_ILLEGAL_TYPE;
        delete [] type_name;
      }
      else
        type = EXPR_ILLEGAL_TYPE;
    }
    else {
	for (int jj = 0; expr_type_strings[jj].common_name != NULL; jj++) {
	    if (strcmp (expr_type_strings[jj].common_name, type_string) == 0) {
	      SetType (ExprFundementalType (expr_type_strings[jj].value));
	      if (type == EXPR_ANY_REAL)
		any_real_status = ExprIsAnyReal;
	      return;
	    }
	}
	/* Reads and decodes the string into the exponents */
	if (!parse(type_string, EXPR_REAL, convertType, token, issueErrors))
	  type = EXPR_ILLEGAL_TYPE;
    }				       /* if colon_ptr - else */
}


/*-------------------------------------------
        ExprType::SetType()
  -------------------------------------------*/
void ExprType::
SetType (ExprFundementalType f_type, boolean convertType)
{
    initialize ();
    any_real_status = ExprNotAnyReal;
    type = f_type;
    array_size = -1;
    resetUnitExponents();

    // Only null the existing typeConverter if we are creating a new one as needed.
    // When convertType is NULL we are being called internally from another function
    // that is manipulating the type and whatever typeConverter we have we want to keep.
    if (convertType)
        typeConverter.destruct();
    
    // If we have an array type list, then free it.
    freeArrayTypeList();

    switch (type) {
    case EXPR_ENUM:
	enum_index = -1;
	break;
        
    // Either we just shouldn't allow this or we need to set up defaults for
    // these type converters. For now I'll take the default approach.
    case EXPR_RATIO:
      if (convertType)
          SetType("%");
      break;
    case EXPR_EXP_RATIO:
      if (convertType)
          SetType("octave");
      break;
    case EXPR_FS_RATIO:
      if (convertType)
          SetType("%FS");
      break;
    case EXPR_DB:
      if (convertType)
          SetType("dB");
      break;
    case EXPR_DB_UNKNOWN_REFERENCE:
      if (convertType)
          SetType("dBm0");
      break;
    case EXPR_ARRAY:
        // default the data type to REAL and the index type to INTEGER
        SetIndirectType(EXPR_REAL);
        SetArrayIndexType(EXPR_INTEGER);
        break;
    case EXPR_ANY_REAL:
        any_real_status = ExprIsAnyReal;
        break;
    case EXPR_OBJECT_REF:
    case EXPR_ANY_OBJECT_REF:
      {
        obj_group_type = EV_NOTHING;
        break;
      }
    default:
	break;
    }				       /* switch */
}

/*-------------------------------------------
        ExprType::SetUnits()
  -------------------------------------------*/

void ExprType::
SetUnits (const char *new_units, const token_type* token)
{
    initialize ();

    if (type == EXPR_REAL)
        parse (new_units, EXPR_REAL, TRUE, token);
    else if (HasTheAnyRealType()) {
        // Tell parse that the default type is EXPR_ANY_REAL so that if the type 
        // is presently something like dB, but we are switching back to say volts, 
        // we will get the EXPR_ANY_REAL fundemental type back.
        parse (new_units, EXPR_ANY_REAL, TRUE, token);

	// If the new units resulted in type conversion, e.g. dB, then we need
	// to reset this status flag.
	if (type != EXPR_ANY_REAL)
	  any_real_status = ExprIsAnyReal;
    }
    else {
	EV_WARNING2 (0, "ExprType::SetUnits(%s): Only allowed if type is EXPR_REAL or EXPR_ANY_REAL.\n"
		     "Called when type is %s!", new_units, FundementalTypeName (type));
    }
}


// This version of UpdateAnyRealType handles both the original case where this type
// is EXPR_ANY_REAL as well as the case where new_type is EXPR_ANY_REAL but this
// type is not. For the latter we to use this function so that the EXPR_ANY_REAL
// is not propagated.  This was written in an attempt to fix a bug that was
// found where EXPR_ANY_REAL was in fact being propagated when it shouldn't be.
// However the problem was only partially solved with this function and needed
// to be thought through more thoroughly.


void ExprType::
UpdateAnyRealType (const ExprType & new_type)
{
    // D. Snitily, 5/98 - modified this to also handle EXPR_ARRAYs with
    // EXPR_ANY_REAL data or index types.
    if (GetType() == EXPR_ARRAY) {
        // It should not be possible to make an incomplete array and this funtion
        // should not be called unless this type has an EXPR_ANY_REAL. But check 
        // anyway.  First make sure we have a data type and at least one index type.
        // Then make sure we have an any real in this array type.
        EV_ASSERT0((GetIndirectType() && GetArrayIndexType() &&
                    new_type.GetIndirectType()  && new_type.GetArrayIndexType()),
                   "Called ExprType::UpdateAnyRealType with an incomplete array type");
        EV_ASSERT2(HasAnyRealArrayType(),
                   "Called ExprType::UpdateAnyRealType() for an array with no EXPR_ANY_REAL component.\nthis=%s, input = %s",
                   PrintType(), new_type.PrintType());

        // Make sure we have compatible types throughout.
        EV_ASSERT2(CompatibleArrayType(new_type),
                   "Called ExprType::UpdateAnyRealType() called for incompatible array types.\nthis=%s, input = %s",
                   PrintType(), new_type.PrintType());

        // First we need to know where all the original EXPR_ANY_REAL types
        // were so store that for the data type and all the index types.
        boolean orgDataTypeIsAnyReal = GetIndirectType()->HasTheAnyRealType();
        boolean orgIndexTypeIsAnyReal[ev_ArrayCoordinate::MaxDimension];
        int dim = 0;
	ExprType *indexType;
        for (indexType = (ExprType *)GetArrayIndexType(); indexType != NULL;
             indexType = (ExprType *)(indexType->GetIndirectType()))
            orgIndexTypeIsAnyReal[dim++] = indexType->HasTheAnyRealType();

        // Now assign the new type - this will overwrite all the original
        // EXPR_ANY_REAL fundemental types with e.g. EXPR_REAL
	// This will also maintain the any_real_status properly and if that's the
	// only any real indicator then we're done. If we still have an EXPR_REAL
	// or EXPR_INTEGER fundemental type, the next section reinstates the ANY_REAL.
        operator= (new_type);

        // Now set all the types that were EXPR_ANY_REAL back. Note that if are
	// assigning a different fundemental type like EXPR_DB then the first time
	// that happens we will lose the EXPR_ANY_REAL fundemental type and we will
	// only maintain the any_real_status indicator.
	ExprType *dataType = (ExprType *)GetIndirectType();
        if (orgDataTypeIsAnyReal) {
	  if (dataType->IsaRealType())
	    dataType->internalSetType(EXPR_ANY_REAL);
	  else
	    dataType->any_real_status = ExprIsAnyReal;
        } else {
	    if (dataType->IsaRealType())
	      dataType->internalSetType(EXPR_REAL);
	    else
	      dataType->any_real_status = ExprNotAnyReal;
	}
        dim = 0;
        for (indexType = (ExprType *)GetArrayIndexType(); indexType != NULL;
             indexType = (ExprType *)(indexType->GetIndirectType()))
	  if (orgIndexTypeIsAnyReal[dim++]) {
	    if (indexType->IsaRealType())
	      indexType->internalSetType(EXPR_ANY_REAL);
	    else
	      indexType->any_real_status = ExprIsAnyReal;
	  } else {
	      if (indexType->IsaRealType())
		indexType->internalSetType(EXPR_REAL);
	      else
		indexType->any_real_status = ExprNotAnyReal;
	  }
    }
    else {
        // This is the original code
        EV_ASSERT2 (any_real_status == ExprIsAnyReal,
                    "Called ExprType::UpdateAnyRealType(%s) with this != EXPR_ANY_REAL.\nthis=%s",
                    new_type.PrintType(), PrintType());
        EV_ASSERT1 (new_type.IsAnyRealCompatible(),
                    "Called ExprType::UpdateAnyRealType(%s) with a non-real argument.", new_type.PrintType ());

        // Now set back the EXPR_ANY_REAL if appropriate. Note that if are
	// assigning a different fundemental type like EXPR_DB then the first time
	// that happens we will lose the EXPR_ANY_REAL fundemental type and we will
	// only maintain the any_real_status indicator after that.
	boolean orgTypeIsAnyReal = HasTheAnyRealType();
        operator= (new_type);
	if (orgTypeIsAnyReal) {
	  if (IsaRealType())
	    internalSetType(EXPR_ANY_REAL);
	  else
	    any_real_status = ExprIsAnyReal;
	} else {
	    if (IsaRealType())
	      internalSetType(EXPR_REAL);
	    else
	      any_real_status = ExprNotAnyReal;
	}
    }
}


/*-------------------------------------------
        ExprType::operator==()
  -------------------------------------------*/
int ExprType::
 operator == (const ExprType & ptr)
const
{
    initialize ();
    if (any_real_status == ExprIsAnyReal  &&  ptr.IsAnyRealCompatible())
	return 1;
    if ( ptr.any_real_status == ExprIsAnyReal  &&  IsAnyRealCompatible())
	return 1;

    if (type == EXPR_ANY_OBJECT_REF  &&  
        (ptr.type == EXPR_ANY_OBJECT_REF  ||  ptr.type == EXPR_OBJECT_REF))
      return 1;
    else if (ptr.type == EXPR_ANY_OBJECT_REF  &&  ptr.type == EXPR_OBJECT_REF) {
      // Note this is slightly different than the any-real check above (which I think
      // is wrong). I only want to allow equality against any object type if this
      // expression is ANY_OBJECT, i.e. I don't want the case where ptr is ANY_OBJECT
      // and this expr is not to be == unless that have the same object type.
      if (obj_group_type == ptr.obj_group_type)
        return 1;
      else
        return 0;
    }

    if (type != ptr.type) {
      if ((type == EXPR_REAL && (ptr.type != EXPR_INTEGER && ptr.type != EXPR_UNSIGNED)) ||
          (type == EXPR_INTEGER && (ptr.type != EXPR_REAL && ptr.type != EXPR_UNSIGNED)) ||
          (type == EXPR_UNSIGNED && (ptr.type != EXPR_INTEGER && ptr.type != EXPR_REAL)) ||
          (type != EXPR_REAL && type != EXPR_INTEGER && type != EXPR_UNSIGNED))
	    return 0;
    }
    switch (type) {
    case EXPR_INTEGER:
    case EXPR_UNSIGNED:
    case EXPR_REAL:
	{
	    for (int ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
		if (unit_exponents[ii] != ptr.unit_exponents[ii])
		    return 0;
	}
        break;
    case EXPR_EXP_RATIO:
    case EXPR_DB_UNKNOWN_REFERENCE:
        // compare the type converter since it is used to distinguish between
        // these various kinds of these types, i.e. between octave and decade for
        // EXPR_EXP_RATIO and between dBrnC0, dBc, etc. for EXPR_DB_UNKNOWN_REFERENCE
        // These types are classified as one expr type due to some of their
        // commonalities, but they may not be combined as equivalent units.
        if (typeConverter != ptr.typeConverter)
            return 0;
        break;
    case EXPR_ENUM:
	if (enum_index != ptr.enum_index)
	    return 0;
	break;
    case EXPR_ARRAY:
        {
            // I don't want to use recursion here like I did in Identical
            // because I want to be able to call this function to do checks like
            //            dataType == arrayType.GetIndirectType()
            // which would check that the array dataType matches some expectations
            // without recursing through the array index type.

            // First make sure the array data type and first index type are both
            // defined, otherwise do not consider them equal. After that we just make
            // sure that if one is defined, both are defined. 
            if (array_type.IsNull()  ||  ptr.array_type.IsNull())
                return 0;
            if (array_type.dref()->array_type.IsNull()  ||
                ptr.array_type.dref()->array_type.IsNull())
                return 0;

            // Iterate through the data and index types
            ExprType *type1 = array_type.dref();
            ExprType *type2 = ptr.array_type.dref();
            while (type1  ||  type2) {
                if (type1 == NULL  ||  type2 == NULL  ||  *type1 != *type2)
                    return 0;
                type1 = type1->array_type.dref();
                type2 = type2->array_type.dref();
            }
            return 1;
        }
    case EXPR_OBJECT_REF:
        if (obj_group_type != ptr.obj_group_type)
            return 0;
        break;
    default:
	break;
    }				       /* switch */

    return 1;
}				       /* operator == */

/*-------------------------------------------
        ExprType::operator!=()
  -------------------------------------------*/
int ExprType::
 operator != (const ExprType & ptr)
 const
{
    return !operator == (ptr);
}				       /* operator != */

/*-------------------------------------------
        ExprType::Identical()
  -------------------------------------------*/
int ExprType::
Identical (const ExprType & ptr)
const
{
    initialize ();
    if (type != ptr.type)
	return 0;
    switch (type) {
    case EXPR_INTEGER:
    case EXPR_REAL:
    case EXPR_ANY_REAL:
	{
	    for (int ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
		if (unit_exponents[ii] != ptr.unit_exponents[ii])
		    return 0;
	}
	break;
    case EXPR_ENUM:
	if (enum_index != ptr.enum_index)
	    return 0;
	break;
    case EXPR_ARRAY:
        // Make sure the array data type and index are both defined
        // Otherwise do not consider them identical
        if (array_type.IsNull()  ||  ptr.array_type.IsNull())
            return 0;
        if (array_type.dref()->array_type.IsNull()  ||
            ptr.array_type.dref()->array_type.IsNull())
            return 0;
        break;
    case EXPR_OBJECT_REF:
    case EXPR_ANY_OBJECT_REF:
        if (obj_group_type != ptr.obj_group_type)
          return 0;
        break;
    default:
	break;
    }				       /* switch */

    // compare the type converter - not entirely sure if we want identical to include
    // the type converter but Expr::parse calls identical to determine if the
    // result_type needs to be replaced with the parse_type. Different converters
    // means the result_type does need to be updated.  If comparing the converters
    // in this function turns out not to be the desired general solution,
    // then the Expr::parse issue will need to be dealt with separately.
    if (typeConverter != ptr.typeConverter)
        return 0;

    
    // if either of the sizes are -1 (unitialized) then don't compare them
    if (array_size != -1  &&  ptr.array_size != -1  &&  array_size != ptr.array_size)
        return 0;

    // Everything else is equal and both array type pts are null ==> equal
    if (array_type.IsNull()  &&  ptr.array_type.IsNull())
        return 1;

    // One array_type is null and the other is not ==> not equal
    if (array_type.IsNull()  ||  ptr.array_type.IsNull())
        return 0;

    // If we got here then we have two array_types, recurse on them
    return (array_type.dref()->Identical(*ptr.array_type.dref()));
}				       /* Identical() */


/*-------------------------------------------
        ExprType::CompatibleArrayType()
  -------------------------------------------*/
int ExprType::CompatibleArrayType(const ExprType &other) const
{
    boolean compatible = TRUE;
    
    const ExprType *myType = GetIndirectType();
    const ExprType *otherType = other.GetIndirectType();
    
    if (myType == NULL  ||  otherType == NULL  ||  *myType != *otherType  ||
        !CompatibleArrayIndices(other))
        compatible = FALSE;
    
    return compatible;
}

/*-------------------------------------------
        ExprType::CompatibleArrayIndices()
  -------------------------------------------*/
int ExprType::CompatibleArrayIndices(const ExprType &/*otherType*/) const
{
  // Get each index type 
  const ExprType *myIndexType = GetArrayIndexType();
  const ExprType *otherIndexType = GetArrayIndexType();

  // Make sure that we have at least one index in each array (note that this also
  // covers the case where we don't even have EXPR_ARRAYs).
  // We need this check because if both were null, we'd never go into the while
  if (myIndexType == NULL  ||  otherIndexType == NULL)
      return 0;
  
  // Iterate through all the indices
  while (myIndexType  ||  otherIndexType) {
      if (myIndexType == NULL  ||  otherIndexType == NULL)
          // have different number of indices - not compatible
          return 0;

      // Use != to check for compatibility - this allows for EXPR_ANY_REAL 
      if (*myIndexType != *otherIndexType)
          return 0;
      
      myIndexType = myIndexType->GetIndirectType();
      otherIndexType = otherIndexType->GetIndirectType();
  }
  
  return 1;
}

/*-------------------------------------------
        ExprType::IsScalar()
  -------------------------------------------*/
boolean ExprType::
IsScalar (void)
const
{
    if (type == EXPR_INTEGER  ||  type == EXPR_UNSIGNED)
	return TRUE;
    if ((type == EXPR_REAL) || (type == EXPR_ANY_REAL)) {
	for (int ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
	    if (unit_exponents[ii] != 0)
		return FALSE;
	return TRUE;
    }				       /* if type == EXPR_REAL */
    return FALSE;
}

/*-------------------------------------------
        ExprType::HasIntegerData()
  -------------------------------------------*/
boolean ExprType::HasIntegerData() const
{
    switch(type) {
      case EXPR_BOOLEAN:
      case EXPR_PIN:
      case EXPR_ENUM:
      case EXPR_INTEGER:
      case EXPR_PAT_LABEL:
        return TRUE;

      default:
        return FALSE;
    }
}

/*-------------------------------------------
        ExprType::HasFloatData()
  -------------------------------------------*/
boolean ExprType::HasFloatData() const
{
    switch(type) {
      case EXPR_REAL:
      case EXPR_ANY_REAL:
      case EXPR_RATIO:
      case EXPR_EXP_RATIO:
      case EXPR_FS_RATIO:
      case EXPR_DB:
      case EXPR_DB_UNKNOWN_REFERENCE:
        return TRUE;

      default:
        return FALSE;
    }
}

/*-------------------------------------------
        ExprType::HasTheAnyRealType()
  -------------------------------------------*/
boolean ExprType::HasTheAnyRealType(boolean includeArrayTypes) const
{
  if (type == EXPR_ANY_REAL  ||  any_real_status == ExprIsAnyReal  ||
      (includeArrayTypes  &&  type == EXPR_ARRAY  &&  HasAnyRealArrayType()))
    return TRUE;
  else
    return FALSE;
}

/*-------------------------------------------
        ExprType::IsAnyRealCompatible()
  -------------------------------------------*/
boolean ExprType::IsAnyRealCompatible() const
{
  if (HasFloatData() || type == EXPR_INTEGER)
    return TRUE;
  else
    return FALSE;
}


/*-------------------------------------------
        ExprType::IsaRealType()
  -------------------------------------------*/
boolean ExprType::IsaRealType() const
{
  if (type == EXPR_ANY_REAL  || type == EXPR_REAL  ||  type == EXPR_INTEGER  || 
      type == EXPR_UNSIGNED)
    return TRUE;
  else
    return FALSE;
}



/*-------------------------------------------
        ExprType::GetNumArrayDimensions
  -------------------------------------------*/
int ExprType::GetNumArrayDimensions() const
{
    // Traverse the list and count them - this could be stored to make it more
    // efficient but since I don't expect this to be called at runtime I'd rather
    // not increase the size of ExprType any more.
    int numDimensions = 0;
    const ExprType* nextIndex = GetArrayIndexType();
    while (nextIndex) {
        numDimensions++;
        nextIndex = nextIndex->GetIndirectType();
    }
    return numDimensions;
}


/*-------------------------------------------
        ExprType::SetNumArrayDimensions
  -------------------------------------------*/
void ExprType::SetNumArrayDimensions(int dim)
{
  // dim must be > 0 else we wouldn't have an array anymore
  if (dim <= 0)
    return;

  // Traverse to the end of our indices or for "dim" number of indices whichever 
  // comes first.
  int nextDimension = 1;
  ExprType* nextIndexParent = (ExprType*)(GetIndirectType());
  ExprType* nextIndex = (ExprType*)(GetArrayIndexType());
  while (nextIndex  &&  dim >= nextDimension) {
    nextDimension++;
    nextIndexParent = nextIndex;
    nextIndex = (ExprType*)(nextIndex->GetIndirectType());
  }

  if (nextIndex) {
    if (dim < nextDimension)
      // dim < presentIndices so delete the rest
      nextIndexParent->freeArrayTypeList();
  }
  else {   // we reached the end of the indices we have
    // dim > presentIndices so add INTEGER indices for the extra specified
    while (nextDimension <= dim) {
      nextIndexParent->setIndirectType(ExprType(EXPR_INTEGER), FALSE);
      nextIndexParent = (ExprType*)(nextIndexParent->GetIndirectType());
      nextDimension++;
    }
  }

}


/*-------------------------------------------
        ExprType::GetIndirectType
  -------------------------------------------*/
const ExprType* ExprType::GetIndirectType() const
{
    if (array_type.IsNull())
        return NULL;
    else
        return array_type.dref();
}


/*-------------------------------------------
        ExprType::GetArrayIndexType
  -------------------------------------------*/
const ExprType* ExprType::GetArrayIndexType() const
{
    const ExprType *myArrayType = GetIndirectType();
    if ((myArrayType == NULL) || (type != EXPR_ARRAY))
        return NULL;
    else
        return myArrayType->GetIndirectType();
}

const ExprType* ExprType::GetArrayIndexType(int dimension) const
{
  // Note: dimensions are a 0-based index.
  const ExprType *myArrayIndexType = GetArrayIndexType();
  for (int atDim = 0; myArrayIndexType  &&  atDim < dimension; atDim++)
    myArrayIndexType = myArrayIndexType->GetIndirectType();

  return myArrayIndexType;
}

/*-------------------------------------------
        ExprType::SetArrayIndexType
  -------------------------------------------*/
void ExprType::SetArrayIndexType(const ExprType &newIndex)
{
  // Don't do anything if this isn't an EXPR_ARRAY or if we don't have
  // an array_type set
  ExprType *myArrayType = array_type.dref();
  if (type == EXPR_ARRAY  &&  myArrayType != NULL) {
    // the index is the array_type of our array_type
    myArrayType->setIndirectType(newIndex);
  }
}

    
void ExprType::SetArrayIndexType(const ExprType &newIndex, int dimension)
{
  // Note: dimensions are a 0-based index.

  const ExprType *myArrayIndexType = GetArrayIndexType();
  for (int atDim = 0; myArrayIndexType  &&  atDim < dimension; atDim++)
    myArrayIndexType = myArrayIndexType->GetIndirectType();

  if (myArrayIndexType)
    ((ExprType*)myArrayIndexType)->internalAssignOperator(newIndex, FALSE);
}

    
/*-------------------------------------------
        ExprType::SetIndirectType
  -------------------------------------------*/
void ExprType::SetIndirectType(const ExprType &newArrayType)
{
  // We want to be able to call this to completely set up an array ExprType,
  // so if this isn't an EXPR_ARRAY, then make it one.
  boolean recurse = TRUE;
  if ((type == EXPR_ANY_OUTPUT_REF) || (type == EXPR_OUTPUT_REF)) 
    recurse = FALSE;
  else if (type != EXPR_ARRAY) {
    internalSetType(EXPR_ARRAY);
    resetUnitExponents();
  }
  setIndirectType(newArrayType, recurse);
}


/*-------------------------------------------
        ExprType::setIndirectType
  -------------------------------------------*/
void ExprType::setIndirectType(const ExprType &otherType, boolean recurse)
{
  // a private function which assigns this array_type member
  // variable to otherType recursively copying the entire list

  // first set this array_type to otherType
  ExprType *myArrayType = NULL;
  if (array_type.IsNull()) {
    myArrayType = new(BASE_SHARED_SHMINFO) ExprType();
    array_type = *myArrayType;
  }
  else
    myArrayType = array_type.dref();

  // call this internal version of the assignment operator so that we can tell it
  // not to free the existing array_type - no sense freeing it and then
  // reallocating it again...
  myArrayType->internalAssignOperator(otherType, FALSE);

  // if recurse is FALSE then we only want to set the array type at this level
  // without effecting the rest of the list
  if (!(otherType.array_type).IsNull() && recurse) {
    ExprType *otherArrayType = otherType.array_type.dref();

    // recurse through the type list if other type has an array_type
    myArrayType->setIndirectType(*otherArrayType, recurse);
  }
  else if (!(myArrayType->array_type).IsNull() && recurse)
      // We've hit the bottom of the other type list but we still have some
      // left in our existing list - so free them (e.g. the new array has
      // fewer dimensions than the original array)
      myArrayType->freeArrayTypeList();
}


/*-------------------------------------------
        ExprType::JamArrayType
  -------------------------------------------*/
boolean ExprType::JamArrayType(const evc_ArrayId& aid)
{
  if (!HasAnyRealArrayType())
    return FALSE;
  
  const ExprType &dataType = aid.GetDataType();
  const ExprType &indexType = aid.GetIndexType();

  ExprType newType;
  newType.type = EXPR_ARRAY;
  newType.setIndirectType(dataType, FALSE);
  
  // make sure we set the array type in our temporary ExprType and that *its*
  // array_type is *not* set -- if it were set it would already have an index
  // type and that means something is wrong.
  if (newType.array_type.dref() == NULL)
    return FALSE;
  ExprType *newDataType = newType.array_type.dref();
  if (newDataType->array_type.dref() != NULL)
    return FALSE;
  
  // This saves the overhead of copying all the index types. We had to copy
  // the data type so we could assign its array_type pointer.
  newDataType->array_type = indexType;
  
  const char *orgType = PrintType();
  UpdateAnyRealType(newType);

  // now null this out so we don't destruct what doesn't belong to us
  newDataType->array_type.SetNull();
  
  return (strcmp(orgType, PrintType()) != 0);
}

/*-------------------------------------------
        ExprType::HasAnyRealArrayDataType
  -------------------------------------------*/
boolean ExprType::HasAnyRealArrayDataType() const
{
    boolean anyRealDataType = FALSE;
    
    const ExprType *arrayDataType = GetIndirectType();
    if (arrayDataType  &&  arrayDataType->any_real_status == ExprIsAnyReal)
        anyRealDataType = TRUE;
    
    return anyRealDataType;
}

/*-------------------------------------------
        ExprType::HasAnyRealArrayIndexType
  -------------------------------------------*/
boolean ExprType::HasAnyRealArrayIndexType() const
{
    boolean anyRealIndexType = FALSE;
    
    // look at every index until we reach the end or find an any real
    for (const ExprType *arrayIndexType = GetArrayIndexType();
         arrayIndexType  &&  !anyRealIndexType;
         arrayIndexType = arrayIndexType->GetIndirectType())
    {
        if (arrayIndexType->any_real_status == ExprIsAnyReal)
            anyRealIndexType = TRUE;
    }
    
    return anyRealIndexType;
}


/*-------------------------------------------
        ExprType::dbx_DebugDump()
  -------------------------------------------*/
void ExprType::
dbx_DebugDump ()
const
{
    DebugDump (stderr);
};	/* dbx_DebugDump() */


/*-------------------------------------------
        ExprType::DebugDump()
  -------------------------------------------*/
void ExprType::
DebugDump (FILE * fout, int indent)
const
{
    char indent_string[80];
    strcpy (indent_string, BaseSharedObject::Indent (indent));

    fprintf (fout, "%sExprType::DebugDump() this=%p\n", EV_NS(indent_string), this);

	initialize ();
	fprintf (fout, "%stype=%d, %s\n", EV_NS(indent_string), type, EV_NS(FundementalTypeName (type)));
	fprintf (fout, "%sinitialized=%d\n", EV_NS(indent_string), initialized);

	switch (any_real_status) {
	case ExprNotAnyReal:
	  fprintf (fout, "%sAnyRealStatusFlag = ExprNotAnyReal\n", EV_NS(indent_string));
	  break;
	case ExprIsAnyReal:
	  fprintf (fout, "%sAnyRealStatusFlag = ExprIsAnyReal\n", EV_NS(indent_string));
	  break;
	}

	switch (type) {
	case EXPR_ANY_REAL:
	case EXPR_REAL:
	    {
		fprintf (fout, "%sunit_exponents: ", EV_NS(indent_string));
		for (int ii = 0; ii < MAX_NO_OF_EXPONENTS; ii++)
		    fprintf (fout, " %2d", unit_exponents[ii]);
		fprintf (fout, "\n");
		fprintf (fout, "%s(%s)\n", EV_NS(indent_string), EV_NS(PrintUnit ()));
	    }
	    break;
	case EXPR_ENUM:
	    fprintf (fout, "%sEnumeration index: %d\n", EV_NS(indent_string), enum_index);
	    break;
        case EXPR_OBJECT_REF:
        case EXPR_ANY_OBJECT_REF:
          {
            fprintf (fout, "%sObject Group Type: %s\n", EV_NS(indent_string),
                     EV_NS(ev_GetTypeStr(obj_group_type)));
            break;
          }
	default:
	    break;
	}
	fprintf (fout, "%sPrintType=%s\n", EV_NS(indent_string), EV_NS(PrintType ()));
    fprintf (fout, "%sEnd of ExprType::DebugDump()\n", EV_NS(indent_string));

}


/*-------------------------------------------
        tr_operate_on_expr_type
        new_type  - token pointing to operator of binary or unary expression -- needed for error
                    reporting.
        op        - actual code for operator (to handle unary minus issue)
        e1, e2    - left and right expressions (or tokens)
  -------------------------------------------*/

void
tr_operate_on_expr_types (token_type * new_type, token_type * e1, token_type * e2,
                          int op) 
{
    tr_assert (new_type != NULL);
    tr_assert (e1 != NULL);
    tr_assert (e2 != NULL);

    int returned = new_type -> TypePtr.operate (e1 -> TypePtr, e2 -> TypePtr, op);

    switch (returned) {
      case ERROR:
	tr_type_mismatch(__FILE__, __LINE__, ERR_EVERROR, new_type, e1, e2);
	break;
      case END_OF_RPN:		       /* normal return */
	break;
      default:
        // if any other token is returned, then the op was converted to something else
	new_type -> token = returned;
	break;
    }

}


