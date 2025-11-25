/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: Pgid.cxx - Methods in the PinGroup Identifier class.

	Created: Don Organ - October 13, 1991

 ***************************************************************************/

#include <Device.hxx>
#include <dlog/EV_DlogProgInfo.hxx>
#include "TestProg.hxx"


static const char no_name_str[]  = "< No Name >";

inline void Indent(FILE *file, int cnt)
{
    while(cnt--)
    {
	fprintf(file,"\t");
    }
}

/*-------------------------------------------
		DebugDump()
  -------------------------------------------*/
void EV_Pgid::
DebugDump (FILE *file, int indent) const
{
    Indent(file, indent);
    fprintf(file, "EV_Pgid (0x%0*tX) %-4d %6s ", int(sizeof(EV_Pgid*) << 1), (uintptr_t)this, GetGroupIndex(), 
	    EV_NS((Valid() ? (IsPin() ? "PIN": "GROUP") : "NOT VALID\n")));//32_to_64_porting
    if (Valid())
    {
	if (IsGroup())
	{
	    fprintf(file, "%20s ", EV_NS(GetExprString()));
	    if (GetData() == NULL)
		fprintf(stderr,"\n");
	    else
	    {
		fprintf(file, "Number of Pins = %d\n",NumPins());
		for(int cnt = 0; cnt < NumPins(); cnt++)
		    GetPgid(cnt).DebugDump(file, indent+1);
	    }
	}
	else
	{ /* pin only */
	    Loadboard *load_board = (Loadboard *) EV_CURTP->GetActiveLoadboard ();
	    if (IsPin ())
	    {
		PackagePin *package_pin = load_board->GetPin(GetGroupIndex(), TRUE);
		if (package_pin != NULL)
		{
		    fprintf(file, "%-15s", EV_NS(package_pin->GetPinName()));
		    fprintf(file, " PPID %4s", EV_NS(package_pin->GetPPID()));
		    fprintf(file, " Type %15s", EV_NS(package_pin->GetPinType()));
		    fprintf(file, " Tester Channel ");
		    ev_SiteIterator Loop(&(EV_CURTP->GetLoadedSites()));
		    for(ev_SiteNumber Site = Loop.Start(); !Loop.Done(); Site = Loop.Next()) {
		        fprintf(file, " %4s", EV_NS(GetTCStr(Site)));
		    }
		    fprintf(file, "\n");
		}
		else
		    fprintf(file, "***\n");
	    }
	    else
		fprintf(file, "ILLEGAL PIN %d\n", GetGroupIndex());
	}
    }
}
	

/*-------------------------------------------
		GetExprString()
  Modified to call the GetExprString(int32)
  below.  This call is used most and passes
  the max allowable return string length by
  a pin expr created inside an Array(...).
  LTXun10172  
  -------------------------------------------*/
const char * EV_Pgid::
GetExprString() const
{
    return GetExprString(MAX_PIN_STRING_LEN);
}


/*-------------------------------------------
		GetExprString()
   max_chars only limits the size of pgid's
   that were built using intersection or union
   inside and Array(...) expr.  The string
   must be built as a list of single pins
   with a '+' ( "P1+P2" ) and may not be
   exactly like the expression entered by
   the user.
  -------------------------------------------*/
const char * EV_Pgid::
GetExprString(int32 max_chars, boolean force_max_chars) const
{
    const char *rtn = NULL;
    if (IsPin())
    { 
	rtn = GetFullName(); 
	return  ( rtn != NULL ? rtn : no_name_str );
    }
    EV_PinGroupData *Ptr = GetData();
    int NumberOfPins	 = 0;
    TR_DEBUG3(TR_PIN_GRP_DEBUG, BIT_12, 0,
	      "Enter EV_Pgid::GetExprString(max_chars) "
	      "max_chars = %4d pgid = %4d EV_PinGroupData = 0x%08X",
	      max_chars, GetGroupIndex(), Ptr);
    if (Ptr != NULL)
    {
	EVO_PinGroupExpr *expr_ptr = Ptr->GetExprPtr();
	TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_14, 0,
		  "  expr_ptr = 0x%08X (%s)",
		  expr_ptr, expr_ptr->to_cmd_line());
	if ((expr_ptr != NULL) || (force_max_chars == TRUE))
	{
	    BaseSymbol *symbol = (expr_ptr != NULL) ? expr_ptr->GetBaseSymbol () : NULL;
	    boolean call_exprstring = TRUE;
	    if ((symbol != NULL) && (expr_ptr != NULL))
	    {
		/* Ok, if the pgid we are dealing with is out of an Array(...) and
		 * is some sort of union or intersection expr (ex. "P1+P2" or "GRP1-P1")
		 * then there is no Expr object to represent the string used to create
		 * the pgid.  A string representing all the single pins in the group
		 * must be built.
		 */
		boolean is_group = (boolean)(symbol -> GetType () == EV_PIN_GROUP);
		call_exprstring = (boolean)(is_group || (!is_group &&
					    (expr_ptr->GetFundementalType() != EXPR_ARRAY)));
	    }

	    if ((call_exprstring) && (expr_ptr != NULL)) /* get the string the normal way (from the Expr) */
	    {
		const char *string_ptr = expr_ptr->GetExprString(EXPR_PIN);
		TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_14, 0,
			"    FullName string = 0x%08X ", string_ptr);
		if (string_ptr != NULL)
		{
		    TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_14, 0,
			    "       Returning %s ", string_ptr);
		    return(string_ptr);
		}
	    }
	    else if ((NumberOfPins = NumPins())) /* Expr came from an array and must be built */
	    {
	
		const char *ret = FormatExprString(max_chars);
		return(ret);
	    }
	}
	/* This block is a lot like the one above, but is
	 * for the case where no valid expr_ptr was found
	 * in the pgid.  This never limited the size of the
	 * return string, so I'm not either.  I changed the
	 * ident used for the size of ptr to a #define equal
	 * to 16384, which is what it was before. LTXun10172
	 */
	else if ((NumberOfPins = NumPins()))
	{
	    char ptr[MAX_PIN_STRING_LEN];
	    ptr[0] = '\0';
	    char tmp_buf[NAME_MAX];
	    for(int cnt = 0; cnt < NumberOfPins; cnt++)
	    {
		if (cnt)
		    strcat(ptr, "+");
		rtn = GetPgid(cnt).GetFullName(); 
		strcpy(tmp_buf, rtn != NULL ? rtn : no_name_str);

		strcat(ptr, tmp_buf);
	    }
	    const char *ret = EV_Buffer::Submit (ptr);
	    return(ret);
	}
    }
			
    TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_12, 0,
	      "Exit  EV_Pgid::GetExprString(max_chars) max_chars = %4d pgid = %4d return NONE",
	      max_chars, GetGroupIndex());
    return("");
}


// cached external buffer version; never returns NULL
const char * EV_Pgid::
GetCachedExprString(char* buf, int32 max_chars) const
{
    TR_DEBUG3(TR_PIN_GRP_DEBUG, BIT_12, 0, "EV_Pgid::GetCachedExprString(0x%08X, %d); pgid = %4d", buf, max_chars, GetGroupIndex());
    EV_ASSERT0(buf != NULL, "Buffer pointer buf must be valid");
    EV_ASSERT0(max_chars > 0, "max_chars must be greater than 0");
#ifdef PHASE_EXEC_LIB
    if (IsPin())
    { 
        return FormatCachedExprString(buf, max_chars);
    }
    // msh - this is based on the GetExprString code but I'm not convinced that it gets us
    // anything over just calling FormatCachedExprString other than in some cases we get the
    // original unparsed Expr string (why is that better?)
    EV_PinGroupData *Ptr = GetData();
    TR_DEBUG1(TR_PIN_GRP_DEBUG, BIT_14, 0, "  EV_PinGroupData = 0x%08X", Ptr);
    const char *str = 0;
    if (Ptr)
    {
        EVO_PinGroupExpr *expr_ptr = Ptr->GetExprPtr();
        TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_14, 0, "  expr_ptr = 0x%08X (%s)", expr_ptr, EV_NS(expr_ptr->to_cmd_line()));
        if (expr_ptr)
        {
            /* Ok, if the pgid we are dealing with is out of an Array(...) and
             * is some sort of union or intersection expr (ex. "P1+P2" or "GRP1-P1")
             * then there is no Expr object to represent the string used to create
             * the pgid.  A string representing all the single pins in the group
             * must be built.
             */
            BaseSymbol *symbol = expr_ptr->GetBaseSymbol();
            // This is the similar logic to that in GetExprString but presented in a
            // (hopefully) clearer manner
            if (!symbol)
            {	// msh - I don't know how this could happen but the function on which this is based has it.
                // It seems unlikely to me that the BaseSymbol could be gone and yet the Expr instance
                // would still be valid and able to return good data from member functions.
                str = expr_ptr->GetString();
            }
            else if (symbol->GetType() == EV_PIN_GROUP)
            {	// it's a pin-group so we can get the single name from the cache
                str = EV_DlogProgInfo::GetCachedPinName(GetGroupIndex());
            }
            else if (expr_ptr->GetFundementalType() != EXPR_ARRAY)
            {	// not a pin-group or array use the expr string as entered
                str = expr_ptr->GetString();
            }
            else if (NumPins())
            {	// Expr came from an array and must be built
                return FormatCachedExprString(buf, max_chars);
            }
        } // expr_ptr
        else
        {	// no valid expr_ptr was found in the pgid.
            return FormatCachedExprString(buf, max_chars);
        }
    } // Ptr
            
#else  // PHASE_EXEC_LIB
    const char *str = GetExprString(max_chars);
#endif // PHASE_EXEC_LIB
    if (!str) { str = no_name_str; }
    if (strlen(str) >= max_chars) { str = ""; }
    strcpy(buf, str); // safe due to length check
    TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_14, 0, "    Expr string = 0x%08X (%s)", buf, buf);
    return buf;
}



/*
  FormatExprString() is written to get the
  pin list of desired length
*/
const char* EV_Pgid::
FormatExprString(int32 max_chars) const
{
    const char *rtn = NULL;
    if (IsPin())
    { 
	rtn = GetFullName(); 
	return  ( rtn != NULL ? rtn : no_name_str );
    }
    char ptr[MAX_PIN_STRING_LEN];
    ptr[0] = '\0';
    int cur_len = 0;
    char tmp_buf[NAME_MAX];
    int NumberOfPins = NumPins();
    for(int cnt = 0; cnt < NumberOfPins; cnt++)
    {
	if (cnt) {
	    strcat(ptr, "+");
	    cur_len += 1;
	}
	rtn = GetPgid(cnt).GetFullName(); 
	strcpy(tmp_buf, rtn != NULL ? rtn : no_name_str);
	int tmp_len = strlen(tmp_buf);
	
	/* Make sure this string, tmp_buf, is not going to
	 * put the return string, ret, over the number of
	 * max_chars desired by the caller.  The '+5' is
	 * to account for the "+..." that will be added to
	 * ptr in addition to cur_len. LAS LTXun10172
	 */
	if ((cur_len + tmp_len + 5) <= max_chars)
	{
	    strcat(ptr, tmp_buf);
	    cur_len += tmp_len;
	}
	else
	{
	    strcat(ptr, "...");
	    cur_len += 3;
	    break;
	}
    }
    const char *ret = EV_Buffer::Submit (ptr);
    return(ret);
}


// cached external buffer version; never returns NULL
const char* EV_Pgid::
FormatCachedExprString(char* buf, int32 max_chars) const
{
    TR_DEBUG3(TR_PIN_GRP_DEBUG, BIT_12, 0, "EV_Pgid::FormatCachedExprString(0x%08X, %d); pgid = %4d", buf, max_chars, GetGroupIndex());
    EV_ASSERT0(buf != NULL, "Buffer pointer buf must be valid");
    EV_ASSERT0(max_chars > 0, "max_chars must be greater than 0");

#ifdef PHASE_EXEC_LIB
    if (IsPin())
    { 
        const char* name = EV_DlogProgInfo::GetCachedPinName(GetGroupIndex());
        if (!name) { name = no_name_str; }
        if (strlen(name) > max_chars) { name = ""; }
        strcpy(buf, name); // safe due to length check
        TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_14, 0, "    Expr string = 0x%08X (%s)", buf, buf);
        return  buf;
    }

    const char* ellipsis = "...";
    const int   ellipsis_len = 3; // "..."
    const char  separator_char = '+';
    int space = max_chars - 1;
    char* pwrite = buf;
    char* plast  = space >= ellipsis_len ? buf : 0;
    int npins = NumPins();
    char separator = '\0';
    for (int pin = 0; pin < npins; ++pin)
    {
        const char* name = EV_DlogProgInfo::GetCachedPinName(GetPin(pin));
        if (!name) { name = no_name_str; }
        int len = strlen(name);
        if (separator != '\0') { ++len; }

        // make sure there is room for pin name and separator
        if (len > space)
        {	if (plast) { strcpy(plast, ellipsis); } // append ellipis at last good location
        	else       { *buf = '\0'; }             // no space, return empty string
        	break;
        }
        if (separator != '\0') { *pwrite++ = separator; }
        else                   { separator = separator_char; }
        strcpy(pwrite, name); // safe due to length check
        // in case we run out of room keep a pointer to the last place that had
        // enough space to write the elipsis
        if (space >= ellipsis_len) { plast = pwrite; }
        pwrite += len;
        space -= len;
    }
#else  // PHASE_EXEC_LIB
    const char *str = FormatExprString(max_chars);
    if (!str) { str = no_name_str; }
    if (strlen(str) >= max_chars) { str = ""; }
    strcpy(buf, str); // safe due to length check
#endif // PHASE_EXEC_LIB
    TR_DEBUG2(TR_PIN_GRP_DEBUG, BIT_14, 0, "    Expr string = 0x%08X (%s)", buf, buf);
    return buf;
}



/*-------------------------------------------
		GetEVO_Pin()
  -------------------------------------------*/
EVO_Pin *EV_Pgid::
GetEVO_Pin () const
{
    return EV_CURTP -> GetPin (pin_group_index);
}


/*-------------------------------------------
		GetEVO_PinType()
  -------------------------------------------*/
EVO_PinType *EV_Pgid::
GetEVO_PinType () const
{
    if (IsPin())
    {
	EVO_Pin *ptr = GetEVO_Pin ();
	//BQ1 return ptr ? (EVO_PinType *) ptr -> GetPinType () : NULL;
	if ( ptr )
	{
	   PackagePin *pp = EV_CURTP -> GetPackagePin (pin_group_index);
	   return ( pp ? (EVO_PinType *)pp->GetPinTypePtr() : NULL );
	}
	else
	{
	   return (EVO_PinType *)NULL;
	}
    }
    else if (IsGroup())
			// Walk active loadboard and check for compatibility
    {
	EVO_PinType *pt	= NULL;
	Loadboard *lb	= (Loadboard *)EV_CURTP->GetActiveLoadboard();
	if (lb != NULL)
	{
	    int NumPins = 0;
	    int *pins = GetPinList(NumPins);
	    for (int ii = 0; ii < NumPins; ii++)
	    {
		PackagePin *lp = lb->GetPin(pins[ii], TRUE);
		if (lp != NULL)
		{
		    if (ii == 0)
			pt = (EVO_PinType *)lp->GetPinTypePtr();
		    else if ((EVO_PinType *)lp->GetPinTypePtr() != pt)
			// insure all pins default to same PinType
			return NULL;
		}
	    }
	}
	return pt;
    }
    return NULL;
}


/*-------------------------------------------
		GetPinType()
  -------------------------------------------*/
ev_RTLS_pin_type EV_Pgid::
GetPinType () const
{
    EVO_PinType *ptr = GetEVO_PinType ();
    return ptr ? ptr -> GetType () : PT_NC;
}


/*-------------------------------------------
		TCToPgid()
  -------------------------------------------*/
void EV_Pgid::
TCToPgid(int tc, ev_SiteNumber site)
{
    int new_val	= -1;
    if (IS_PIN(tc))
    {
	Loadboard *lb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
	if (lb != NULL)
	{
	    int size = lb->NumOfPins();
	    for (int ii = 0; ii < size; ii++)
	    {
		PackagePin *lp = lb->GetPin(ii);
		if (lp != NULL)
		{
		    if (tc == lp->GetTC(site))
		    {
			new_val	= lp->GetPgid();
			break;
		    }
		}
	    }
	}
    }
    pin_group_index = new_val;
}

/********************************************************************************/

#if !TPA

int EV_Pgid::GetTCNum(ev_SiteNumber site) const				//	use to return a resource now returns an instance - yes, they are different
{
	return	GetTCInstance( site );
}

int EV_Pgid::GetTCResource(ev_SiteNumber site) const		//	this is what GetTCNum() formerly did
{
	int	resource = NIL;
    if (IsTCh())
	{
		resource = pin_group_index - EV_MAX_POSSIBLE_PINS;
	}
    else if (IsPin()) // and not a tester channel
	{
        resource = ev_PG_GetTCNum(pin_group_index, site);
	}
    return resource;
}
#else
int EV_Pgid::GetTCNum(ev_SiteNumber) const
{
    return NIL;
}
int EV_Pgid::GetTCResource(ev_SiteNumber) const
{
    return NIL;
}
#endif

/********************************************************************************/

int EV_Pgid::GetTCInstance( ev_SiteNumber site ) const
{
	int	index	 = NIL;
	int	resource = GetTCResource( site );
	if ( resource != (int)NIL )
	{
		index = evX_ResourceInstance( (ev_TesterResource)resource ); 
	}
	return	index;
}

/********************************************************************************/


EV_PgidArray::EV_PgidArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size)
  : IntArray(debugInfo, -1,step_size,start_size)
{
    EV_ASSERT0(sizeof(EV_Pgid) == sizeof(int),
               "Can't use IntArray for EV_Pgid, they have different sizes");
}

/********************************************************************************/

const char *EV_Pgid::GetAdjacentPinName (ev_SiteNumber site) const
{
    int tpin = GetTCNum (site);
    if (tpin != (int)NIL) {
	int adj_tpin = tpin ^ 0x1;
	EV_Pgid tmp_pgid;
	tmp_pgid.TCToPgid (adj_tpin, site);
	return tmp_pgid.GetName();
    }
    return NULL;
}

// Returns a vector of the pin pgids in the pin group. If
// the pgid is a pin id, it will return a vector of a single
// pin.
std::vector<int> EV_Pgid::
GetPinVector() const
{
    std::vector<int> rval;
    int size;
    int* pins = GetPinList(size);
    if (pins && size)
        rval.insert(rval.begin(), pins, pins+size);

    return rval;
}


