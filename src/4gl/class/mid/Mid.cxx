/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	File: Mid.cxx - The base classes for Method Interface Descriptors.
	
	3, 1994 - Revised by Shelley Jeng

// 05/01/02 JT. Redefinition of limit structure
 ***************************************************************************/

#include <memory.h>
#include <Mid.hxx>
#include <RunTimeData.hxx>
#include <UTL_BaseMid.h>

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
#include <DatalogMethod.h>
#endif

/*****************************************************************************************************
				Enumerations and Miscellaneous
 *****************************************************************************************************/

static struct {
    ev_MethodType type;
    const char *name;
    const char *user_name;
} method_names[] = {

    {EV_FIRST_METHOD_TYPE, "EV_FIRST_METHOD_TYPE", ""},
    {EV_TEST_METHOD, "EV_TEST_METHOD", "TestMethod"},
    {EV_USER_FUNCTION, "EV_USER_FUNCTION", "UserFunction"},
    {EV_DLOG_FORMATING, "EV_DLOG_FORMATING", "CustomDatalog"},
    {EV_MICRO_FLOW_METHOD, "EV_MICRO_FLOW_METHOD", "MicroflowMethod"},
    {EV_EXT_INTERFACE, "EV_EXT_INTERFACE", "EIM"},
    {EV_LAST_METHOD_TYPE, "EV_LAST_METHOD_TYPE", ""}
};				       /* method_names */

const char *
Name (ev_MethodType method_type)
{
    if ((method_type < EV_FIRST_METHOD_TYPE) || (method_type > EV_LAST_METHOD_TYPE))
	return "IllegalMethodType";
    tr_assert (method_names[method_type - EV_FIRST_METHOD_TYPE].type == method_type);
    return method_names[method_type - EV_FIRST_METHOD_TYPE].name;
};


#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
static ev_SiteNumber evM_GetActiveSite ()
{
    ev_SiteNumber site = ev_RunTime.GetActiveSite ();
    if (ValidSite (site) == FALSE)
	site = EV_CURTP -> GetActiveSites ().GetMaxSite ();
    return site;
}

static ev_SiteNumber evM_GetOutputActiveSite ()
{
    ev_SiteNumber site = ev_RunTime.GetActiveSite ();
    if (ValidSite (site) == FALSE)
	site = ev_AllSites;
    return site;
}

evm_ReturnValue::
evm_ReturnValue()
  : type(IsNone), aval(FALSE), maval(FALSE)
{
  unit[0] = '\0';
}

evm_ReturnValue::
evm_ReturnValue(const ev_multi_int32& ms_i)
  : type(IsMultiInt32),
    mi32val(ms_i), aval(FALSE), maval(FALSE)
{
    unit[0] = '\0';
}

evm_ReturnValue::
evm_ReturnValue(long ii)
        : type(IsInt),
          ival(ii),
          aval(FALSE),
          maval(FALSE)
{
        unit[0] = '\0';
}

evm_ReturnValue::
evm_ReturnValue(double dd)
      : type(IsDouble),
        dval(dd), aval(FALSE), maval(FALSE)
{
        unit[0] = '\0';
}

evm_ReturnValue::
evm_ReturnValue(const evc_Pgid& pgid)
      : type(IsPgid),
        pval(pgid), aval(FALSE), maval(FALSE)
{
        unit[0] = '\0';
}





evm_ReturnValue::
evm_ReturnValue(int ii)
  : type(IsInt),
    ival(ii), aval(FALSE), maval(FALSE)
{
    unit[0] = '\0';
}

evm_ReturnValue::
evm_ReturnValue(const evc_ArrayId& arrId)
     : type(IsArrayId),
        aval(arrId), maval(FALSE)
{
        unit[0] = '\0';
}

evm_ReturnValue::
evm_ReturnValue(const ev_multi_float& ms_f)
  : type(IsMultiFloat),
    mfval(ms_f), aval(FALSE), maval(FALSE)
{
    unit[0] = '\0';
}

evm_ReturnValue::
evm_ReturnValue(const ev_multi_str& ms_s)
  : type( IsMultiString ),
    aval( FALSE ),
    maval( FALSE ),
    mstrval( ms_s ),
    sval( NULL )
{
  unit[0]	= '\0';
}

evm_ReturnValue::
evm_ReturnValue(const ev_multi_evc_ArrayId& arrId)
  : type(IsMultiArrayId),
    aval(FALSE), maval(arrId)
{
    unit[0] = '\0';
}

evm_ReturnValue::
evm_ReturnValue(const ev_multi_boolean& ms_b)
  : type(IsMultiBoolean),
    mbolval(ms_b), aval(FALSE), maval(FALSE)
{
    unit[0] = '\0';
}


/*
evm_ReturnValue::
evm_ReturnValue(const ev_multi_int32& ms_i)
  : type(IsMultiInt),
    mival(ms_i), aval(FALSE), maval(FALSE)
{
    unit[0] = '\0';
}
*/

evm_ReturnValue::
evm_ReturnValue(const char* str)
  : type(evm_ReturnValue::IsString), aval(FALSE), maval(FALSE)
{
    unit[0] = '\0';
    sval = strdup( str ? str : "");
}

evm_ReturnValue::evm_ReturnValue( const EV_String& the_str )
  : type(evm_ReturnValue::IsString), aval(FALSE), maval(FALSE), sval(NULL)
{
    unit[0] = '\0';
    if( !the_str.isNull() ) sval = strdup( the_str.getString() );
}

evm_ReturnValue::evm_ReturnValue(const EV_Float& ff)
      : type(IsAnyFloat),
	dval(double(ff)), aval(FALSE), maval(FALSE)
    {
      strcpy (unit, ff.GetUnit());
      if (unit[0] != '\0') {
	ExprType exprType(unit);
	ExprValueConversionFn convFunc = exprType.GetMethodOutputValueConvFn();
	if (convFunc)
	  dval = (*convFunc)(dval);
      }
    }

evm_ReturnValue::
evm_ReturnValue(const evm_ReturnValue& rv)
  : type(IsNone), aval(FALSE), maval(FALSE)
{
    *this = rv;
}

evm_ReturnValue::
evm_ReturnValue(const EV_multi_Float& ms_ff)
  : type(IsAnyMultiFloat),
    mfval(ms_ff.GetMultiFloat()), aval(FALSE), maval(FALSE)
{
  strcpy (unit, ms_ff.GetUnit());
  if (unit[0] != '\0') {
    ExprType exprType(unit);
    ExprValueConversionFn convFunc = exprType.GetMethodOutputValueConvFn();
    if (convFunc) {
      // I made this active sites because those are the sites jammed for the
      // IsMultiFloat case in the SetExprValue function
      ev_SiteIterator Iter(EV_CURTP->GetActiveSites());
      for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next())
	mfval[site] = (*convFunc)(mfval[site]);
    }
  }
}

evm_ReturnValue& evm_ReturnValue::
operator=(const evm_ReturnValue& rv)
{
    if (&rv == this) return *this;
    if (GetType() == IsString) {
	if (sval) free(sval);
	sval = NULL;
    }

    switch(type = rv.GetType())
    {
      case IsDouble:
	dval = rv.dval;
	break;
      case IsInt:
	ival = rv.ival;
	break;
      case IsPgid:
	pval = rv.pval;
	break;
      case IsString:
	sval = strdup (rv.sval ? rv.sval : "");
	break;
      case IsAnyFloat:
	dval = rv.dval;
	break;
      case IsMultiFloat:
	mfval = rv.mfval;
	break;
      case IsMultiInt:
	mival = rv.mival;
	break;
      case IsMultiInt32:
	mi32val = rv.mi32val;
	break;
      case IsAnyMultiFloat:
	mfval = rv.mfval;
	break;
      case IsMultiString:
        mstrval = rv.mstrval;
      case IsMultiBoolean:
        mbolval = rv.mbolval; 
	break;
      case IsArrayId:
	aval = rv.aval;
	break;
      case IsMultiArrayId:
	maval = rv.maval;
	break;
      case IsNone:
      default:
	break;
    }
    strcpy (unit, (rv.GetUnit() != NULL ? rv.GetUnit() : ""));
    return *this;
}

const char *evm_ReturnValue::
GetResult () const
{
    char buffer[200];
    switch (type)
    {
      case IsDouble:
	sprintf (buffer, "%g", dval);
	break;
      case IsInt:
	sprintf (buffer, "%d", ival);
	break;
      case IsPgid:
	sprintf (buffer, "%d", (int)pval);
	break;
      case IsString:
	strncpy (buffer, sval ? sval : "", sizeof (buffer) - 1);
	break;
      case IsAnyFloat:
	sprintf (buffer, "%g", dval);
	break;
      case IsMultiFloat:
      case IsMultiInt:
      case IsMultiInt32:
      case IsAnyMultiFloat:
      case IsMultiBoolean:
      case IsMultiString:
	sprintf(buffer, "Is Multi Valued\n");
      case IsNone:
	strcat (buffer, "NoValue");
	break;
      case IsArrayId:
      case IsMultiArrayId:
        // These char* GetResult functions should not be used for ArrayIds
        // ArrayIds are not translatable into a string representation
	sprintf (buffer, "Is Array Id\n");
	break;
      default:
	strcat (buffer, "IllegalType");
	break;
    }				       /* switch */
    return EV_Buffer::Submit (buffer);
};				       /* GetResult */

void evm_ReturnValue::
SetExprValue(Expr* result) const
{
    TR_DEBUG1(MID_TM, BIT_12, FALSE,
	      "ENTER evm_ReturnValue::SetExprValue(result=%s)",
	      result->Id());
    
    switch(type)
    {
      case IsAnyFloat:
	TR_DEBUG1(MID_TM, BIT_13, FALSE,
		  "\tJam Units = %s",
		  GetUnit());
	result->JamUnits(GetUnit());
        // no break here.
      case IsDouble:
	TR_DEBUG2(MID_TM, BIT_13, FALSE,
		  "\tValue = %g, site = %d",
		  dval, evM_GetOutputActiveSite());
	result->Jam(dval, evM_GetOutputActiveSite());
	break;
      case IsInt:
	TR_DEBUG2(MID_TM, BIT_13, FALSE,
		  "\tValue = %d, site = %d",
		  ival, evM_GetOutputActiveSite());
	result->Jam(ival, evM_GetOutputActiveSite());
	break;
      case IsString:
	TR_DEBUG1(MID_TM, BIT_13, FALSE, "\tString = %s", sval);
	result->JamString(sval);
	break;
      case IsPgid:
	TR_DEBUG1(MID_TM, BIT_13, FALSE,
		  "\tValue = %d", (int)pval);
	result->Jam((double)pval);
	break;
      case IsAnyMultiFloat:
	TR_DEBUG1(MID_TM, BIT_13, FALSE,
		  "\tJam Units = %s",
		  GetUnit());
	result->JamUnits(GetUnit());
        // no break here.
      case IsMultiFloat:
	if (TR_DEBUG(MID_TM, BIT_13, FALSE))
	{
	    ev_SiteIterator Iter(EV_CURTP->GetEnabledSites());
	    for (ev_SiteNumber site = Iter.Start();
		 !Iter.Done();
		 site = Iter.Next())
	    {
		printf("\tValue[%d] = %g\n",
		       site, mfval.GetValue(site));
	    }
	}
	result->Jam(mfval, EV_CURTP->GetActiveSites());
	break;
      case IsMultiString:
        result->JamString( mstrval, EV_CURTP->GetActiveSites() );
        break;
      case IsMultiInt:
	if (TR_DEBUG(MID_TM, BIT_13, FALSE))
	{
	    ev_SiteIterator Iter(EV_CURTP->GetEnabledSites());
	    for (ev_SiteNumber site = Iter.Start();
		 !Iter.Done();
		 site = Iter.Next())
	    {
		printf("\tValue[%d] = %d\n",
		       site, mival.GetValue(site));
	    }
	}
	result->Jam(mival, EV_CURTP->GetEnabledSites());
	break;
      case IsMultiInt32:
	if (TR_DEBUG(MID_TM, BIT_13, FALSE))
	{
	    ev_SiteIterator Iter(EV_CURTP->GetEnabledSites());
	    for (ev_SiteNumber site = Iter.Start();
		 !Iter.Done();
		 site = Iter.Next())
	    {
		printf("\tValue[%d] = %d\n",
		       site, mi32val.GetValue(site));
	    }
	}
	result->Jam(mi32val, EV_CURTP->GetEnabledSites());
	break;
      case IsMultiBoolean:
	if (TR_DEBUG(MID_TM, BIT_13, FALSE))
	{
	    ev_SiteIterator Iter(EV_CURTP->GetEnabledSites());
	    for (ev_SiteNumber site = Iter.Start();
		 !Iter.Done();
		 site = Iter.Next())
	    {
		printf("\tValue[%d] = %s\n",
		       site, EV_NS(BooleanName(mbolval.GetValue(site))));
	    }
	}
        result->Jam(mbolval, EV_CURTP->GetEnabledSites());
        break;
      case IsArrayId:
	TR_DEBUG0(MID_TM, BIT_13, FALSE, "\tValue = ArrayId\n");
	if (result->GetExprType().HasAnyRealArrayType()) {
	  result->JamAnyRealArrayUnits(aval);
	  ExprValueConversionFn convFn = aval.GetDataType().GetMethodOutputValueConvFn();
	  if (convFn) {
	    evc_ArrayId id = aval.ConvertData(convFn);
	    result->Jam(id);
	  }
	  else
	    result->Jam(aval);
	}
	else
	  result->Jam(aval);
	break;
      case IsMultiArrayId:
	TR_DEBUG0(MID_TM, BIT_13, FALSE, "\tValue = MultiArrayId\n");
	if (result->GetExprType().HasAnyRealArrayType()) {
	  result->JamAnyRealArrayUnits(maval);
	  ExprValueConversionFn convFn =
	    maval.GetDataType().GetMethodOutputValueConvFn();
	  if (convFn) {
	    ev_multi_evc_ArrayId multiId(FALSE);
	    multiId = maval.ConvertData(convFn);
	    result->Jam(multiId, EV_CURTP->GetEnabledSites());
	  }
	  else
	    result->Jam(maval,EV_CURTP->GetEnabledSites());
	}
	else
	  result->Jam(maval,EV_CURTP->GetEnabledSites());
	break;
      case IsNone:
	result -> Jam(TR_NO_FLOAT);
	break;
    }

    TR_DEBUG1(MID_TM, BIT_12, FALSE,
	      "EXIT evm_ReturnValue::SetExprValue(result=%s)",
	      result->Id());
    
}

#endif
/*****************************************************************************************************
				evm_BaseMethod
 *****************************************************************************************************/

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)

evm_BaseMethod::
evm_BaseMethod(ev_MethodType type, int version)	: evm_FundementalMethod(type,version),MidDataPtr(NULL),my_methodptr_record_address(0),my_user_revision(0) 
{}

const char *evm_BaseMethod::
Indent (int indent)
{
    return BaseSymbol::Indent (indent);
};

const char* evm_BaseMethod::
GetName() const
{
    if (MidDataPtr)
	return MidDataPtr->GetName();
    else return "";
}

void evm_BaseMethod::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sEnter DebugDump of evm_BaseMethod. this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting
    fprintf (fout, "%sMethodType=%s\n", EV_NS(Indent (indent + 1)), EV_NS(Name (GetType ())));
    fprintf (fout, "%sVersion=%d\n", EV_NS(Indent (indent + 1)), GetVersion ());
    fprintf (fout, "%sEnd of DebugDump of evm_BaseMethod\n", EV_NS(Indent (indent)));
};				       /* evm_BaseMethod::DebugDump() */

//------------------------------------------------------------------------------
evm_BaseMethod::~evm_BaseMethod( void )
{
   if( MidDataPtr )
   {
      MidDataPtr->remove_method_address( this );
      MidDataPtr = 0;
   }
   if( my_methodptr_record_address )
      (( evm_MethodPtrRec* )my_methodptr_record_address )->zap_method_ptr();
   my_methodptr_record_address = 0;
}

//------------------------------------------------------------------------------
void evm_BaseMethod::set_methodptr_rec( evm_MethodPtrRec * the_ptr )
{
   my_methodptr_record_address = the_ptr;
} // evm_BaseMethod::set_methodptr_rec */

//------------------------------------------------------------------------------
// class evm_BaseMethod1dArray
evm_BaseMethod1dArray::evm_BaseMethod1dArray (int start_array_size, int incre_size)
{
    TR_DEBUG2(MID_BASE,BIT_11,0,"evm_BaseMethod1dArray::evm_BaseMethod1dArray():start_array_size=%d,incre_size=%d", start_array_size, incre_size);
    array = NULL;
    total_array_size = start_array_size;
    real_array_size = 0;
    increment_size = incre_size;
}

evm_BaseMethod1dArray::~evm_BaseMethod1dArray()
{
    TR_DEBUG0(MID_BASE,BIT_11,0,"evm_BaseMethod1dArray::~evm_BaseMethod1dArray()");
    if (array != NULL) delete [] array;
    array = NULL;
    real_array_size = 0;
    total_array_size = 0;
}


void evm_BaseMethod1dArray::PutPtr (evm_BaseMethod* ptr, int index)
{
    TR_DEBUG2(MID_BASE,BIT_11,0,"evm_BaseMethod1dArray::PutPtr: index=%d, ptr=0x%x",index, ptr);
    if( index == -1 ) index = real_array_size;
    if (array == NULL)
    {
        if (index < 3)
	    total_array_size = 3;
	else 
	    total_array_size = index+increment_size;

	array = new evm_BaseMethod* [total_array_size];
	real_array_size = 0;
    }
    else
    {
        if (index >= total_array_size)
        {
            evm_BaseMethod** tmp_array = new evm_BaseMethod* [index+increment_size];
	    int i = 0;
            for (i=0; i < total_array_size; i++)
                tmp_array[i] = array[i];
            for (i = total_array_size; i < index + increment_size; i++)
                tmp_array[i] =NULL;
            delete [] array;
            array = tmp_array;
            total_array_size = index + increment_size;
        }
    }
    array [index] = ptr;
    if( index >= real_array_size ) real_array_size = index+1;
}

evm_BaseMethod* evm_BaseMethod1dArray::GetPtr (int index) const
{
    if (array == NULL || index < 0 || index >= real_array_size) return NULL;
    return array[index];
}

evm_BaseMethod* &evm_BaseMethod1dArray::operator[] (int index)
{
    TR_DEBUG1(MID_BASE,BIT_11,0,"evm_BaseMethod1dArray::operator[]: index=%d",index);
    if (array == NULL)
    {
        if (index < 3)
	    total_array_size = 3;
	else 
	    total_array_size = index+increment_size;

	array = new evm_BaseMethod* [total_array_size];
	for (int i=0; i < total_array_size; i++)
	    array[i] = NULL;
	real_array_size = 0;
    }
    else
    {
        if (index >= total_array_size)
        {
            evm_BaseMethod** tmp_array = new evm_BaseMethod* [index+increment_size];
	    int i = 0;
            for (i=0; i < total_array_size; i++)
                tmp_array[i] = array[i];
            for (i = total_array_size; i < index + increment_size; i++)
                tmp_array[i] =NULL;
            delete [] array;
            array = tmp_array;
            total_array_size = index + increment_size;
        }
    }
    if( index >= real_array_size ) real_array_size = index+1;
    return (array[index]);
}

#endif

evm_MethodPtrRec::evm_MethodPtrRec():mid_ptr()
{
    TR_DEBUG1(MID_BASE,BIT_30,0,"evm_MethodPtrRec::evm_MethodPtrRec():this=%s", Id());
    Lghost_pid_index = -1;
    method_void_ptr = NULL;
    dirty = FALSE;
    dirty_locked = FALSE;
}

extern int ev_i_am_ghost;

evm_MethodPtrRec::~evm_MethodPtrRec()
{
    TR_DEBUG1(MID_BASE,BIT_30,0,
	      "evm_MethodPtrRec::~evm_MethodPtrRec():this=%s",
	      Id());
    if (ev_i_am_ghost)
    {
        TR_DEBUG1(MID_BASE,BIT_30,0,
		  "evm_MethodPtrRec::~evm_MethodPtrRec():"
		  "delete method_ptr = 0x%x", method_void_ptr);
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
        DeleteMethodPtr();
#endif
    }
    else
    {
        TR_DEBUG1(MID_BASE,BIT_30,0,
		  "evm_MethodPtrRec::~evm_MethodPtrRec():"
		  "send msg method_ptr = 0x%x to Ghost", method_void_ptr);
        // boolean rvalue = EV_Command(EXEC_DELETE_METHOD_PTR, method_ptr);
        // HELP: This can't possibly be right! method_ptr points to a spot in
        // virtual memory in the Ev_exec process, but the call to EV_Command
        // takes a shmptr argument. Perhaps we need a different EV_Command
        // interface, like one that takes an address or something. But what is
        // here will *always* be wrong. MDC 5/5/95
    }
    Lghost_pid_index = -1;
    mid_ptr.SetNull(); 
    method_void_ptr = NULL;
    dirty = FALSE;
}

evm_BaseMethod* evm_MethodPtrRec::GetBaseMethodPtr()
{
  if (IsaEvoBaseMid())
    return (evm_BaseMethod*)method_void_ptr;
  else
    return NULL;
}


UTL::TMFamily* evm_MethodPtrRec::GetTmFamilyPtr()
{
  if (IsaUtlTMFamily())
    return (UTL::TMFamily*)method_void_ptr;
  else
    return NULL;
}

UTL::DatalogMethod* evm_MethodPtrRec::GetDatalogPtr()
{
  if (IsaUtlDatalogMethod())
    return (UTL::DatalogMethod *)method_void_ptr;
  else
    return NULL;
}



void evm_MethodPtrRec::PutBaseSymbolPtr(const BaseSymbolPtr& mid )
{
    TR_DEBUG1(MID_BASE,BIT_30,0,"ENTER  evm_MethodPtrRec::PutBaseSymbolMidPtr():this=%s", Id());
    // Because of Hard reset on Ev_exec, the method_ptr address is no longer
    // valid, so delete a dangling pointer causes a crash
#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
    ClearUtlDatalogMethodPtr();
    DeleteMethodPtr();
#endif
    method_void_ptr = NULL;
    dirty = FALSE;
    Lghost_pid_index = -1;   // restore pid index to -1, so method_ptr will get created again
    mid_ptr = mid;
    TR_DEBUG2(MID_BASE,BIT_30,0,"EXIT  evm_MethodPtrRec::PutBaseSymbolMidPtr(): mid_ptr=%x, %s", mid_ptr.dref(), mid_ptr.to_cmd_line());
}


bool evm_MethodPtrRec::IsaEvoBaseMid() const
{
  bool evoBaseMid = false;
  
  if (!mid_ptr.IsNull()) {
    ev_type midType = mid_ptr->GetType();
    if (midType == EV_MID_TEST_METHOD  ||
        midType == EV_MID_USER_FUNC)
      evoBaseMid = true;
  }

  return evoBaseMid;
}

void evm_MethodPtrRec::PutMidPtr(const EVO_BaseMidPtr& mid )
{
  PutBaseSymbolPtr((const BaseSymbolPtr&)mid);
}

static EVO_BaseMidPtr NULL_BASE_MID_PTR;
const EVO_BaseMidPtr& evm_MethodPtrRec::GetMidPtr() const
{
    TR_DEBUG1(MID_BASE,BIT_30,0,"ENTER  evm_MethodPtrRec::GetMidPtr():this=%s", Id());
    TR_DEBUG2(MID_BASE,BIT_30,0,"evm_MethodPtrRec::GetMidPtr(): mid_ptr=%x, %s", mid_ptr.dref(), mid_ptr.to_cmd_line());

    if (IsaEvoBaseMid())
      return (EVO_BaseMidPtr&)mid_ptr;
    else
      return NULL_BASE_MID_PTR;
}


bool evm_MethodPtrRec::IsaUtlTMFamily() const
{
  bool utlTMFamily = false;
  
  if (!mid_ptr.IsNull()) {
    ev_type midType = mid_ptr->GetType();
    if (midType == EV_MID_TM_FAMILY)
      utlTMFamily = true;
  }

  return utlTMFamily;
}


static UTL_TMFamilyPtr NULL_UTL_TMMID_PTR;
const UTL_TMFamilyPtr& evm_MethodPtrRec::GetUtlMidPtr() const
{
  if (IsaUtlTMFamily())
    return (UTL_TMFamilyPtr&)mid_ptr;
  else
    return NULL_UTL_TMMID_PTR;
}

bool evm_MethodPtrRec::IsaUtlDatalogMethod() const
{
  bool utlDatalog = false;
  
  if (!mid_ptr.IsNull()) {
    ev_type midType = mid_ptr->GetType();
    if (midType == EV_MID_DATALOG_METHOD)
      utlDatalog = true;
  }

  return utlDatalog;
}

void evm_MethodPtrRec::PutUtlDatalogPtr(const UTL_DatalogMethodPtr& mid)
{
  PutBaseSymbolPtr((const BaseSymbolPtr&)mid);
}

static UTL_DatalogMethodPtr NULL_UTL_DLMID_PTR;
const UTL_DatalogMethodPtr& evm_MethodPtrRec::GetUtlDatalogMethodPtr() const
{
  if (IsaUtlDatalogMethod())
    return (UTL_DatalogMethodPtr&)mid_ptr;
  else
    return NULL_UTL_DLMID_PTR;
}

void evm_MethodPtrRec::PutTestMethodPtr(const BaseSymbolPtr& mid)
{
  // This version is so the flow node can generalize some of its code
  // In this context, the BaseSymbol can either be NULL  or else it must
  // either be a EVO_TMMid or a UTL_TMFamily
  if (mid.IsNull()  ||  mid->GetType() == EV_MID_TEST_METHOD ||
      mid->GetType() == EV_MID_TM_FAMILY)
    PutBaseSymbolPtr(mid);
}

void evm_MethodPtrRec::SetDirty (boolean is_dirty) 
{ 
  // diana, 5/2011: The dirty flag is locked when ParamCheck is run so that when at
  // an IDE breakpoint the TestTool cannot sneak in and change this flag before
  // Initialize can get called.
  if (!dirty_locked)
    dirty = is_dirty; 
}


#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)

// SPR148615 - API to delete the DatalogMethod pointer and clear the UTLDatalogMethod ptr
void evm_MethodPtrRec::ClearUtlDatalogMethodPtr()
{
  if (method_void_ptr && IsaUtlDatalogMethod())
  {
      delete static_cast<UTL::DatalogMethod *>(method_void_ptr);
      method_void_ptr = NULL;
      mid_ptr = NULL;
  }
}

// SPR148615 - API to delete the DatalogMethod pointer
void evm_MethodPtrRec::DeleteUtlDatalogPtr()
{
  if (method_void_ptr && IsaUtlDatalogMethod())
  {
      delete static_cast<UTL::DatalogMethod *>(method_void_ptr);
      method_void_ptr = NULL;
  }
}

void evm_MethodPtrRec::DeleteMethodPtr()
{
  evm_BaseMethod *method_ptr = GetBaseMethodPtr();
  if (method_ptr != NULL)
  {
    evm_BaseMidData* mid = method_ptr->GetEVMMidDataPtr();
    if( mid ) mid->remove_method_address( method_ptr );
    delete method_ptr;
  }
  else {
    UTL::TMFamily* tmFamilyPtr = GetTmFamilyPtr();
    UTL_TMFamily* utlTmFamily = GetUtlMidPtr().dref();
    if (tmFamilyPtr != NULL  &&  utlTmFamily != NULL) {
      utlTmFamily->DeleteFamilyInstance(tmFamilyPtr);
    }
  }
  // If after the above, we're actually a UTL::DatalogMethod pointer, delete it
  // This resolves a valgrind error, see SPR 194005
  DeleteUtlDatalogPtr();
  method_void_ptr = NULL;
  dirty = FALSE;
  Lghost_pid_index = -1;
}

evm_BaseMethod* evm_MethodPtrRec::GetMethodPtr()
{
    TR_DEBUG1(MID_BASE,BIT_30,0,"evm_MethodPtrRec::GetMethodPtr():this=%s", Id());
    if( mid_ptr.IsNull() )
    {
       tr_error_handler( ERR_SEVERE, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, "Unable to get the method "
                         "pointer because of SHMNULL mid pointer" );
       return 0;
    }

    // If the mid_ptr is not an EVO_BaseMid, return NULL
    if (!IsaEvoBaseMid())
      return NULL;
    
    evm_BaseMethod *method_ptr = GetBaseMethodPtr();
    EVO_BaseMid* evo_mid = GetMidPtr().dref();
    if(( method_ptr == NULL ) ||
       ( shmem_struct::get_Lghost_pid_index() != Lghost_pid_index ) ||
       ( evo_mid->linking_status() != 0 ) ||
       ( evo_mid->GetUserRevision() != method_ptr->GetUserRevision() ))
    {
        DeleteMethodPtr();
	Lghost_pid_index = shmem_struct::get_Lghost_pid_index();
	TR_DEBUG2(MID_BASE, BIT_30, 0,
                  "evm_MethodPtrRec::GetMethodPtr():mid_ptr=0x%x, %s",
                  mid_ptr.dref(),
                  mid_ptr.to_cmd_line());

            evm_BaseMidData *mm = GetMidPtr().dref()->GetMidPtr();
            if( mm == NULL )
            {
                tr_error_handler( ERR_SEVERE, MID_BASE, ERR_TR, "ERROR_2_STR", 0,
                                  __FILE__, __LINE__, "Unable to get the method "
                                  "pointer because the mid has been unlinked",
                                  EV_NS(mid_ptr.dref()->GetName()) );
                return 0;
            }
        method_ptr = evo_mid->CreateMethodObject();
        method_void_ptr = method_ptr;

           method_ptr->set_methodptr_rec(this);
	EV_ASSERT1( method_ptr != NULL, "Unable to create the %s method object",
                    evo_mid->GetName() );
	TR_DEBUG1(MID_BASE, BIT_30, 0,
                  "evm_MethodPtrRec::GetMethodPtr():method_ptr=0x%x",
                  method_ptr);
        evo_mid->done_link_method();
    }
    TR_DEBUG1(MID_BASE,BIT_30,0,"evm_MethodPtrRec::GetMethodPtr():method_ptr=0x%x", method_ptr);
    return method_ptr;
}


UTL::TMFamily* evm_MethodPtrRec::GetUtlMethodPtr ()
{
  if (mid_ptr.IsNull()  ||  !IsaUtlTMFamily())
    return NULL;

  UTL::TMFamily* tmFamilyPtr = GetTmFamilyPtr();

  // see legacy version above -- there's some other version checks that we don't have
  // yet -- presumably will need those eventually
  // plus is the pid check even necessary any more????
  if (tmFamilyPtr == NULL  ||
      shmem_struct::get_Lghost_pid_index() != Lghost_pid_index) {
    DeleteMethodPtr();

    UTL_TMFamily* utlTmFamily = GetUtlMidPtr().dref();
    if (utlTmFamily != NULL) {
      Lghost_pid_index = shmem_struct::get_Lghost_pid_index();
      tmFamilyPtr = utlTmFamily->CreateFamilyInstance(this);
      method_void_ptr = tmFamilyPtr;
    }
  }

  return tmFamilyPtr;
}

UTL::DatalogMethod* evm_MethodPtrRec::GetUtlDatalogPtr ()
{
  if (mid_ptr.IsNull()  ||  !IsaUtlDatalogMethod())
    return NULL;

  UTL::DatalogMethod* DlogPtr = GetDatalogPtr();

  // see legacy version above -- there's some other version checks that we don't have
  // yet -- presumably will need those eventually
  // plus is the pid check even necessary any more????
  if (DlogPtr == NULL  ||
      shmem_struct::get_Lghost_pid_index() != Lghost_pid_index) {
    DeleteMethodPtr();

    UTL_DatalogMethod* utlDlogMethod = GetUtlDatalogMethodPtr().dref();
    if (utlDlogMethod != NULL) {
      Lghost_pid_index = shmem_struct::get_Lghost_pid_index();
      DlogPtr = utlDlogMethod->CreateInstance();
      method_void_ptr = DlogPtr;
    }
  }

  return DlogPtr;
}

#endif

/*****************************************************************************************************
				EV_MidParam
 *****************************************************************************************************/

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
EV_MidParam::
EV_MidParam(
    const char *name, const char *descript, ExprFundementalType type, 
    const char *unit, unsigned32 status_flags, const char *default_arg, 
    const char *condition, ev_type object_type, int min_index, 
    int length, const char *file, int line, ExprFundementalType test_type
    ) :
  Name (name), Descript (descript), Type (type),
  Unit (unit), StatusFlags (status_flags),
  Default (default_arg), Condition (condition), ObjType (object_type),
  MinIndex (min_index), Length (length), TestType( test_type )
{
    boolean do_err_chk = FALSE;
    if (file != NULL)
        do_err_chk = TRUE;
    if (do_err_chk || TR_DEBUG(MID_BASE, BIT_31, FALSE)) {
        int errcnt = 0;
        char errbuf[1024];
        sprintf(errbuf,"Errors in mid param %s, on file %s, line %d:\n",EV_NS(name),EV_NS(file),line);
        if (ObjType != EV_NOTHING) {
            if ((StatusFlags & EVM_IS_EXPR) != 0) {
                char buf[1024];
                sprintf (buf, "\tObject Type is set, but so is Status flag EVM_IS_EXPR.\n");
                strcat(errbuf,buf);
                errcnt++;
            }
            if ((StatusFlags & EVM_IS_STRUCT) != 0) {
                char buf[1024];
                sprintf (buf, "\tObject Type is set, but so is Status flag EVM_IS_STRUCT.\n");
                strcat(errbuf,buf);
                errcnt++;
            }
        }

        if (MinIndex != 0) {
            if ((StatusFlags & EVM_IS_ARRAY) == 0) {
                char buf[1024];
                sprintf(buf,"\tMin Index is set (non zero), but the EVM_IS_ARRAY flag is not set.\n");
                strcat(errbuf,buf);
                errcnt++;
            }
        }

        if (Length != 0) {
            if ((StatusFlags & EVM_IS_ARRAY) == 0) {
                char buf[1024];
                sprintf(buf, "\tLength is set (non zero), but the EVM_IS_ARRAY flag is not set.\n");
                strcat(errbuf,buf);
                errcnt++;
            }
        }

        if (Default == NULL) {
            if ((StatusFlags & EVM_IS_REQUIRED) == 0) {
                char buf[1024];
                sprintf(buf,"\tEVM_IS_REQUIRED is not set, but no Default is supplied.\n");
                errcnt++;
            }
        }
        if (errcnt > 0)
            tr_error_handler(CONTINUE, MID_BASE, TR, "MID_PARAM_ERRORS", 0, __FILE__, __LINE__,EV_NS(errbuf));
    }
}

#endif

/*****************************************************************************************************
				evm_BaseMidData
 *****************************************************************************************************/

#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
evm_BaseMidData::
evm_BaseMidData (ev_MethodType method_type,
		 int class_rev,
		 const char *name,
		 int rev,
		 const char *file,
		 const char *date,
		 const char *descr,
		 ExprFundementalType fund_type,
		 const char *type,
		 EV_Enum * elist,
		 int elist_size,
		 EV_MidParam * plist,
		 int plist_size,
		 const char *filter,
		 method_siteType ms_type,
		 const char *build_info,
                 TM_Condition the_tm_condition,
                 int numPhases )
  : evm_FundementalMid (method_type, class_rev),
    Name (name),
    UserRevision (rev),
    File (0),
    Date (date),
    Descript (descr),
    ResultType (fund_type),
    ResultUnit (type),
    EnumList (elist),
    NumOfEnums (elist_size),
    Param (plist),
    NumOfParams (plist_size),
    FlavorFilter(filter),
    MethodSiteType (ms_type),
    BuildInfo (build_info),
    my_location( MidIndex ),
    my_dll_handle( 0 ),
    my_dll_path( 0 ),
    my_tm_condition( the_tm_condition ),
    my_method_address( NULL ),
    my_save_as_extref( 0 ),
    Phases( numPhases )
{
   const char* name_of_file = strrchr( file, '/' );
   const char* filename     = file;
   if( name_of_file ) filename = name_of_file + 1;

   const char* ext = strrchr( filename, '.' );
   if( ext == 0 ) ext = "";

   int  size = strlen( filename ) - strlen( ext );
   char plain_name[ 200 ];
   strcpy( plain_name, filename );
   plain_name[ size ] = 0;
   File     = new char[ size + 5 ];  // for .cxx extension

   sprintf( File, "%s.cxx", plain_name );

   MidTable[MidIndex++] = this;
};				       /* evm_BaseMidData constructor */

//------------------------------------------------------------------------------
int evm_BaseMidData::add_method_address( const evm_BaseMethod* the_ptr )
{
   if( the_ptr == 0 ) return -1;
   if( my_method_address == NULL )
      my_method_address = new PointerKeeper<evm_BaseMethod>;

   return my_method_address->add_pointer_address(( evm_BaseMethod* )the_ptr );
} // evm_BaseMidData::add_method_address */

//------------------------------------------------------------------------------
void evm_BaseMidData::remove_method_address( const evm_BaseMethod* the_ptr )
{
   my_method_address->nullout_pointer_address( the_ptr );
} // evm_BaseMidData::remove_method_address */

//------------------------------------------------------------------------------
void evm_BaseMidData::squeeze( void )
{
   for( int empty = 0; empty < total_mids(); empty++ )
   {
      if( MidTable[ empty ] == 0 )  // found empty one
      {
         int     non_empty = empty;           // location of non-empty item
         boolean filled    = FALSE;           // able to find non-empty item

         // search for next non-empty and filled into the empty slot.
         while(( ++non_empty < total_mids() ) && ( filled == FALSE ))
            if( MidTable[ non_empty ] != 0 )   // find non-empty item
            {
               MidTable[ empty ]     = MidTable[ non_empty ];
               MidTable[ non_empty ] = 0;
               filled = TRUE;                 // able to fill empty slot

               (( evm_BaseMidData* )MidTable[ empty ] )->my_location = empty;
            } // if found non-empty

         if( filled == FALSE ) MidIndex = empty;   // no more item to filled.
      } // if found empty one
   } // for empty loop
} // emv_BaseMidData::squeeze */

//------------------------------------------------------------------------------

void evm_BaseMidData::set_dll_path( const char* the_dll_path )
{
   if(( the_dll_path == 0 ) || ( the_dll_path[0] == 0 )) return;

   int len = strlen( the_dll_path );
   my_dll_path = new char[ len + 1 ];
   strcpy( my_dll_path, the_dll_path );
   my_dll_path[ len ] = 0;          // pat null
} // evm_BaseMidData::set_dll_path */

//------------------------------------------------------------------------------

void evm_BaseMidData::zap_SMMidPtr( void )
{
   if( SM_Mid_ptr ) SM_Mid_ptr = 0;
} // evm_BaseMidData::zap_SMMidPtr */

//------------------------------------------------------------------------------

void evm_BaseMidData::destroy( void )
{

   if( my_location != -1 )
   {
      MidTable[ location_in_table() ] = 0;
      my_location = -1;
   }

   if( SM_Mid_ptr )
   {
      SM_Mid_ptr->unlink_method();
      SM_Mid_ptr->ZapMidPtr();
      SM_Mid_ptr = NULL;
   }

   if( my_dll_path ) delete [] my_dll_path;
   if( File ) delete[] File;
   File = my_dll_path = 0;
   my_save_as_extref  = 0;

   if( my_method_address )
   {
      delete my_method_address;
      my_method_address = 0;
   }
}

//------------------------------------------------------------------------------

evm_BaseMidData::
~evm_BaseMidData ()
{
   destroy();
}				       /* evm_BaseMidData() */

boolean evm_BaseMidData::
CheckBuildInfomation()
{
   return( ev_ValidateBuild( BuildInfo, 1 ));
}

void evm_BaseMidData::
DebugDump (FILE * fout, int indent)
{
    fprintf (fout, "%sDebugDump of evm_BaseMidData. this=%0*tx\n", EV_NS(BaseSharedObject::Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this);//32_to_64 porting

    fprintf (fout, "%sName:         %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(Name));
    fprintf (fout, "%sUserRevision: %d\n", EV_NS(BaseSharedObject::Indent (indent + 1)), UserRevision);
    fprintf (fout, "%sFile:         %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(File));
    fprintf (fout, "%sDate:         %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(Date));
    fprintf (fout, "%sDescript:     %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(Descript));
    fprintf (fout, "%sFundType:     %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(FundementalTypeName (ResultType)));
    fprintf (fout, "%sUnit:         %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(ResultUnit));
    fprintf (fout, "%sFlavorFilter: %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(FlavorFilter));
    fprintf (fout, "%sMethodSiteType: %d\n", EV_NS(BaseSharedObject::Indent (indent + 1)), MethodSiteType);
    fprintf (fout, "%sBuildInfo:    %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), EV_NS(BuildInfo));
    fprintf (fout, "%sLocation:   %d\n", EV_NS(BaseSharedObject::Indent (indent + 1)), location_in_table());
    fprintf (fout, "%sDLL handle: %p\n", EV_NS(BaseSharedObject::Indent (indent + 1)), get_dll_handle());//32_to_64 porting
    fprintf (fout, "%sDLL path:   %s\n", EV_NS(BaseSharedObject::Indent (indent + 1)), get_dll_path());
    fprintf (fout, "%sEnumList is %d long (address=%0*tx):\n", EV_NS(BaseSharedObject::Indent (indent + 1)), NumOfEnums, int(sizeof(uintptr_t)<<1), (uintptr_t)EnumList);//32_to_64 porting

#if defined(NEVER)			       /* Not yet defined */
    for (int ii = 0; ii < NumOfEnums; ii++)
        EnumList[ii].DebugDump (fout, indent + 2);
#endif

    fprintf (fout, "%sParamList is %d long (address=%0*tx):\n", EV_NS(BaseSharedObject::Indent (indent + 1)), NumOfParams, int(sizeof(uintptr_t)<<1), (uintptr_t)Param);//32_to_64 porting

#if defined(NEVER)			       /* Not yet defined */
	for (int ii = 0; ii < NumOfParams; ii++)
	    Param[ii].DebugDump (fout, indent + 2);
#endif

    //fprintf (fout, "%sBaseMethodPtr=%08x\n", EV_NS(BaseSharedObject::Indent (indent + 1)), BaseMethodPtr);
    fprintf (fout, "%sEnd of DebugDump of evm_BaseMidData\n", EV_NS(BaseSharedObject::Indent (indent)));
};				       /* DebugDump() */

#endif



#if defined(PHASE_EXEC_LIB) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM)
/* *****************************************************************************
			evm_FundementalMid
   ***************************************************************************** */
 /* There are three classes involved with Mids/Methods: 1) The class that the user creates which
    contains the desired executable code. Call this the "method" class. This class exists only in
    virtual memory of the ev_exec process. It is intended that compiled code containing these
    objects/ classes will be supported by enVision forever (without recompilation). These classes
    are all derived from the class evm_FundementalMethod, which should never change (through the
    life-cycle of enVision). This evm_FundementalMethod provides a consistent interface for other
    software to learn about the revision of the derived class. 2) The class, derived from
    evm_FundementalMid that is used, in the users MID file, to register with enVision. Call this
    the "mid" class. It exists only in the virtual memory of the ev_exec_process". It is intended
    that evm_FundementalMid class never changes (as enVision is revised over time), but that the
    classes derived from it may change (such as evm_BaseMidData) will change. the
    evm_FundementalMid class contains a ClassRevision field so it can know what verision of the
    derived classes are using it. 3) The class that resides in shared memory. Call this the
    "EVO_Mid" class. These may change entirely for one revision of enVision to another.
 
 The routines implemented below are all generic and static methods. (By static, the member
    functions being called do not have access to the non-static data members in the class). They
    are generic since they are called in a common manner, regardless of whether they are
    TestMethods, or Datalog Formatting routines, and regardless of whether the methods are actually
    referenced anywhere in the enVision program. (They are invoked independently of Flows.)
 
 Since the ev_MidTable[] is and array of evm_FundementalMid, the is some work to be done to
    "down-cast" its pointers to pointers of the correct class type (i.e. if we add a new generic
    function sometime in the future, existing TestMethods obviously won't support it, so this code
    must distinguish between those that do and don't support the function call).
 
 */


evm_FundementalMid::
evm_FundementalMid (ev_MethodType type, int class_rev):
  MethodType (type),
  ClassRevision (class_rev)
{
};

ev_MethodType evm_FundementalMid::
GetMethodType ()
{
    return MethodType;
};

int evm_FundementalMid::
GetClassRevision ()
{
    return ClassRevision;
};


static struct {
    const char *name;		       /* For Debuging and error messages. */
    evm_FundementalMid::Mid_Action action;		       /* For consistency checks. */
    int first_supported_rev;	       /* Objects where the evm_FundementalMid::ClassRevision is
				          this, or higher, are supported for this action. */
    int last_supported_rev;	       /* similar to first_supported_rev */
} Mid_Action_Table[] = {

    {"NoAction", evm_FundementalMid::Mid_No_Action, INT_MAX, -1},
    {"CheckBuildInfomation", evm_FundementalMid::Mid_CheckBuildInfomation, 0, INT_MAX},    
    {"InstallIntoSharedMemory", evm_FundementalMid::Mid_InstallIntoSharedMemory, 0, INT_MAX},
    {"VerifySharedMemory", evm_FundementalMid::Mid_VerifySharedMemory, 0, INT_MAX},
    {"DebugDump", evm_FundementalMid::Mid_DebugDump, 1, 1},
    {"ProgramLoad", evm_FundementalMid::Mid_ProgramLoad, 1, 1},
    {"ProgramUnLoad", evm_FundementalMid::Mid_ProgramUnLoad, 1, 1},
    {"ProcessStart", evm_FundementalMid::Mid_ProcessStart, 1, 1},
    {"ProcessEnd", evm_FundementalMid::Mid_ProcessEnd, 1, 1},
    {"ResetRecover", evm_FundementalMid::Mid_ResetRecover, 1, 1},
    {"LastAction", evm_FundementalMid::Mid_Last_Action, INT_MAX, -1},
    {NULL}
};				       /* Mid_Action_Table[] */

boolean evm_FundementalMid::
Valid (Mid_Action action)
{
    boolean result = boolean ((action >= Mid_No_Action) && (action <= Mid_Last_Action));
    if (result) {
	EV_ASSERT2 (Mid_Action_Table[action].action == action, "Mid_Action_Table has incorrect indices. Element %d is %d",
		    action, Mid_Action_Table[action].action);
    }
    return boolean ((action >= Mid_No_Action) && (action <= Mid_Last_Action));
};

const char *evm_FundementalMid::
Name (Mid_Action action)
{
    if (Valid (action))
	return Mid_Action_Table[action].name;
    return NULL;
};

evm_FundementalMid *evm_FundementalMid::
GetMid (int index)
{
   return ( (( 0 <= index ) && ( index < evm_FundementalMid::total_mids() ))
            ? MidTable[index]
            : 0 );
};

void evm_FundementalMid::
ProgramLoadWrapper ()
{
    TR_DEBUG1 (MID_BASE, BIT_0, 0, "Executing evm_FundementalMid::ProgramLoadWrapper(): this=%08x", this);
};
void evm_FundementalMid::
ProgramUnLoadWrapper ()
{
    TR_DEBUG1 (MID_BASE, BIT_0, 0, "Executing evm_FundementalMid::ProgramUnLoadWrapper(): this=%08x", this);
};
void evm_FundementalMid::
ProcessStartWrapper ()
{
    TR_DEBUG1 (MID_BASE, BIT_0, 0, "Executing evm_FundementalMid::ProcessStartWrapper(): this=%08x", this);
};
void evm_FundementalMid::
ProcessEndWrapper ()
{
    TR_DEBUG1 (MID_BASE, BIT_0, 0, "Executing evm_FundementalMid::ProcessEndWrapper(): this=%08x", this);
};
void evm_FundementalMid::
ResetRecoverWrapper ()
{
    TR_DEBUG1 (MID_BASE, BIT_0, 0, "Executing evm_FundementalMid::ResetRecoverWrapper(): this=%08x", this);
};

void evm_FundementalMid::
DebugDump (FILE * fout, int)
{
    fprintf (fout, "evm_FundementalMid::DebugDump()\n");
}

boolean evm_FundementalMid::DoSuppress = FALSE;


boolean evm_FundementalMid::
PerformMidAction(boolean IamEIMProc, evm_FundementalMid *fund_mid_ptr)
{
  switch (fund_mid_ptr->GetMethodType()) {

  case EV_TEST_METHOD:
  case EV_USER_FUNCTION:
  case EV_DLOG_FORMATING:
  case EV_MICRO_FLOW_METHOD:
    { // only process if Ev_exec
    if(IamEIMProc == TRUE)
      return FALSE;
    else
      return TRUE;
    }
  
  case EV_EXT_INTERFACE:
     { // only process if EIM_Proc
    if(IamEIMProc == TRUE)
      return TRUE;
    else
      return FALSE;
    }

  default:
    return TRUE; //Process as before
  }
}


void evm_FundementalMid::
DoAction (Mid_Action action, boolean IamEIMProc)
{
    EV_ASSERT1 (Valid (action), "Mid_DoAction(%d): Invalid Action", action);
    eV_timer timer;
    if (TR_DEBUG4 (MID_BASE, BIT_16, FALSE, "Enter Mid_DoAction(%s): MidIndex=%d, MidTable=%08x IamEIMProc=%d", Name (action), MidIndex, MidTable, IamEIMProc)) {
	timer.start ();
    };

    int min_revision	    = Mid_Action_Table[action].first_supported_rev;
    int max_revision	    = Mid_Action_Table[action].last_supported_rev;
    int TM_build_fail_count =0 ;
    int TM_build_fail_index[NUM_OF_MIDS];  // save the mid_index if TestMethod BUILD_ID against the BUILD_ID in shared memory
    
//    for (int mid_index = 0; mid_index < MidIndex; mid_index++)
    for( int mid_index = ( MidIndex - 1 ); mid_index >= 0; mid_index-- )
    {
	evm_FundementalMid *fund_mid_ptr = GetMid( mid_index );
        if( fund_mid_ptr )
        {
	int mid_revision		 = fund_mid_ptr -> GetClassRevision ();
	if ((mid_revision >= min_revision) && (mid_revision <= max_revision))
	{
	    if (mid_revision != 1)
	    {
		EV_ASSERT1 (0, "Illegal Mid revision encountered! (%d)", mid_revision);
	    }
	    TR_DEBUG6 (MID_BASE, BIT_17, FALSE, "Mid Action %s on %s. Index=%d, Version=%d, Type=%s, FundMid=%08x",
		       Name (action), fund_mid_ptr -> GetName (), mid_index,
		       fund_mid_ptr -> GetClassRevision (), ::Name (fund_mid_ptr -> GetMethodType ()),
		       fund_mid_ptr);

	    switch (action)
	    {
	      case Mid_CheckBuildInfomation:
		{
		    // check the build consistancy if fail we need to report to user
		    // and do not continue any operation
		    if (!fund_mid_ptr -> CheckBuildInfomation ())
			TM_build_fail_index[TM_build_fail_count++] = mid_index; 
		}
		break;
	      case Mid_InstallIntoSharedMemory:
		{
		    boolean result = fund_mid_ptr->InstallIntoSharedMemory();
		    EV_ASSERT4( result, "Failure during installation of MID "
                                "<0x%x,%s> into shared memory, the index in "
                                "MidTable = %d, with %d mids in the table",
				fund_mid_ptr, EV_NS( fund_mid_ptr->GetName() ),
                                mid_index, MidIndex );
		}
		break;
              case Mid_VerifySharedMemory:
		{
		    boolean result = fund_mid_ptr->VerifySharedMemory();
		    EV_ASSERT4(result, "Failure during Verification of "
                               "installation of MID <0x%x,%s> into shared "
                               "memory, the index in MidTable = %d, with %d "
                               "mids in the table", fund_mid_ptr,
                               EV_NS( fund_mid_ptr->GetName() ), mid_index,
                               MidIndex );
		}
		break;
              case Mid_DebugDump:
		break;
              case Mid_ProgramLoad:
		if(PerformMidAction(IamEIMProc, fund_mid_ptr) == TRUE) {
		  fund_mid_ptr -> ProgramLoadWrapper ();
		}
		break;
              case Mid_ProgramUnLoad:
		if(PerformMidAction(IamEIMProc, fund_mid_ptr) == TRUE) {
		  fund_mid_ptr -> ProgramUnLoadWrapper ();
		}
		break;
              case Mid_ProcessStart:
		if(PerformMidAction(IamEIMProc, fund_mid_ptr) == TRUE) {
		  fund_mid_ptr -> ProcessStartWrapper ();
		}
		break;
              case Mid_ProcessEnd:
		if(PerformMidAction(IamEIMProc, fund_mid_ptr) == TRUE) {
		  fund_mid_ptr -> ProcessEndWrapper ();
		}
		break;
              case Mid_ResetRecover:
		if(PerformMidAction(IamEIMProc, fund_mid_ptr) == TRUE) {
		  fund_mid_ptr -> ResetRecoverWrapper ();
		}
		break;
              case Mid_No_Action:
              case Mid_Last_Action:
              default:
		break;
	    }			       /* switch */
	}			       /* if acceptable revision */
        } // if fund_mid_ptr
    }				       /* for mid_index */

    // If build information against the BUILD_ID in shared memory
    if (TM_build_fail_count != 0)
    {
	for (int i = 0; i < TM_build_fail_count; i++)
	{
	    evm_FundementalMid *fund_mid_ptr = GetMid( TM_build_fail_index[i] ); 
            if( fund_mid_ptr )
            {
            const char* linked
               = ( (( evm_BaseMidData* )fund_mid_ptr )->get_dll_handle() 
                   ? "Dynamic" : "Static" );
            fprintf( stderr, "%s-Linked Method <%s,%s> was build at %s under "
                     "the BUILD_ID %s\n", linked,
//	    int reply;
// 	    reply = tr_error_handler (ERR_YES_NO, MID_BASE, ERR_TR,
// 				      "MID_BUILD_CONSISTENCY",
// 				      0, __FILE__, __LINE__,
// 				      ev_GetBuildId(),
 				      fund_mid_ptr -> GetName (),
 				      ::Name (fund_mid_ptr -> GetMethodType ()),
 				      fund_mid_ptr -> CompileDate(), 
 				      fund_mid_ptr -> GetBuildInfo());

// 	    if (reply == 0)
// 		/* Do not show next TM build error */			      
// 		break;
	    // continue to show next TM build error
            } // if fund_mid_ptr
	}
	// FATAL ERROR cannot recover
       char buf[ 2048 ] = "";
       sprintf( buf, "Build Consistency Check Failure:\n\nCurrent build "
                "information: %s\n\tThere are %d mids that are compiled under "
                "different build than %s. Do you still want to install them?\n"
                "\nNOTE:  All the mids' name and their type are printed to the "
                "`stderr`", EV_NS( ev_GetBuildId() ), TM_build_fail_count,
                EV_NS( ev_GetBuildId() ));
       if( tr_error_handler( ERR_YES_NO, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, EV_NS(buf) ) == 0 )
 	tr_error_handler (ERR_FATAL, MID_BASE, ERR_TR,
 			  "MID_BUILD_CONSISTENCY_FATAL",
 			  0, __FILE__, __LINE__);
    }
    TR_DEBUG3 (MID_BASE, BIT_16, FALSE, "Exit Mid_DoAction(%s): %d Mids took %sS", Name (action), MidIndex, feng (timer.stop (),0));
};				       /* Mid_DoAction() */
// For the maintainance issue - SJ. 07/18/1994
// The following functions are used in the TestMethods' LoadFields() and UnLoadFields().

int initialize_array_args (EV_ArrayArg& array, const ev_ArrayOfExpr* shm_array)
{
    int number_of_elements = shm_array->GetLen();
    array.Alloc (number_of_elements);
    array.SetNumOfElements(number_of_elements);
    return number_of_elements;
}

//////////////////////////////////////////////////////////////////////////
//
// For LTXun09062 - These methods load/unload a single column
// They are called from both the single site and multi site (ev_ms_xxx)
// versions of these functions. They are static so no one else can
// call them - don't want to have to add bounds checking for every column.
//
// The bodies of each of these functions was taken directly from their
// respective existing multi-column function.
//
//////////////////////////////////////////////////////////////////////////

static void load_float_array_arg(EV_FloatArray& array,
				 const ev_ArrayOfExpr* shm_array,
				 ExprFundementalType expr_type,
				 ExprValueConversionFn converter,
				 int column, int site_no = -1)
{
  Expr* expr = shm_array->GetElement(column);
  
  // Get appropriate value conversion. If the type is ANY_REAL then we
  // had no way of knowing whether we'd need value conversion or
  // not at method creation time. So we have to check for that now.
  ExprValueConversionFn convFunc = converter;
  if (expr != NULL && expr_type == EXPR_ANY_REAL && converter == NULL)
    convFunc = expr->GetExprType().GetMethodInputValueConvFn();
  
  if (site_no == -1) {
    tr_float_t* array_arg = (tr_float_t*) array.GetArray();
    if (expr != NULL) {
      array_arg[column] = (tr_float_t) expr->GetValue(evM_GetActiveSite());
      if (convFunc != NULL)
	array_arg[column] = (*convFunc)(array_arg[column]);
    }
    else
      array_arg[column] = TR_NO_FLOAT;
  }
  else {
    ev_multi_float* array_arg = (ev_multi_float*) array.GetMultiArray();
    ev_multi_float default_val;
    if (expr != NULL) {
      array_arg[column][site_no] = (float) expr->GetValue(site_no);
      if (convFunc != NULL)
	array_arg[column][site_no] = (*convFunc)(array_arg[column][site_no]);
    }
    else
      array_arg[column] = default_val;
  }
  
  if (expr != NULL && expr_type == EXPR_ANY_REAL) // Set the unit
    array.SetUnit (column, expr->GetUnit());
}
void
load_float_array_args(EV_FloatArray& array,
		      const ev_ArrayOfExpr* shm_array,
		      boolean input,
		      ExprFundementalType expr_type,
                      ExprValueConversionFn converter,
		      int column)
{
    int number_of_elements = initialize_array_args (array, shm_array);
    if (input)
    {
      if (column >= 0) {
	EV_ASSERT2(column < number_of_elements,
		   "Mid.cxx: load_float_array_args column %d exceeds max %d ",
		   column, number_of_elements - 1);
	load_float_array_arg(array, shm_array, expr_type, converter, column);
      }
      else
	for (int i=0; i < number_of_elements; i++)
	  load_float_array_arg(array, shm_array, expr_type, converter, i);
    }
}

void
load_int_array_args(EV_IntArray& array,
		    const ev_ArrayOfExpr* shm_array,
		    boolean input,
		    int column)
{
    int number_of_elements = initialize_array_args (array, shm_array);
    if (input)
    {
	int* array_arg = (int*) array.GetArray();
	for (int i=0; i < number_of_elements; i++)
	{
	    if (column != -1) i = column;
	    Expr* expr	 = shm_array->GetElement(i);
	    if (expr != NULL)
		array_arg[i] = (int) expr->GetIntValue(evM_GetActiveSite());
	    else
		array_arg[i] = TR_NO_INT; 
	    if (column != -1) break;
	}
    }
}

void load_str_array_args( EV_ArgStrArray&       array,
                          const ev_ArrayOfExpr* shm_array,
                          boolean               input,
                          int                   column )
{
    int number_of_elements = initialize_array_args( array, shm_array );
    if( !input ) return;

    EV_String* array_arg = array.GetArray();
    int ii = 0;
    if( column != -1 )
    {
        ii = column;
        number_of_elements = column+1;
    }
    for( ; ii < number_of_elements; ii++ )
    {
        Expr* expr = shm_array->GetElement( ii );
        const char* str = ( expr ? expr->GetStringValue() : NULL );
        array_arg[ii] = ( str ? str : "" );
    }
}

void
load_obj_array_args(EV_ObjectArray& array,
		    ev_ArrayOfSymbols* shm_array,
		    boolean input,
		    int column)
{
    int number_of_elements = shm_array->GetLen();
    array.Alloc (number_of_elements);
    array.SetNumOfElements(number_of_elements);
    if (input)
    {
	BaseSymbol** array_arg = (BaseSymbol**) array.GetArray();
	if (column != -1)
	  array_arg[column] = (BaseSymbol*) (*shm_array)[column].dref();
	else
	  for (int i=0; i < number_of_elements; i++)
	    array_arg[i] = (BaseSymbol*) (*shm_array)[i].dref(); 
    }
}
void
load_int_arg (int& arg, const Expr* expr)
{
    if (expr != NULL)
	arg = (int)expr->GetIntValue(evM_GetActiveSite());
    else
	arg = TR_NO_INT; 
}

void
load_bool_arg (boolean& arg, const Expr* expr)
{
    if (expr != NULL)
	arg = (boolean)expr->GetIntValue(evM_GetActiveSite());
    else
	arg = FALSE; 
}

void load_str_arg( EV_String& the_str, const Expr* the_expr )
{
    if( the_expr )
	the_str = the_expr->GetStringValue( evM_GetActiveSite() );
    else
	the_str = NULL; 
}

void
load_pin_arg (evc_Pgid& arg, const Expr* expr)
{
    if (expr != NULL)
	arg = (evc_Pgid)expr->GetPgid(evM_GetActiveSite());
    else
	arg = (int)(EV_Pgid::NIL); 
}

void
unload_int_array_args(EV_IntArray& array,
		      ev_ArrayOfExpr* shm_array,
		      int column)
{
    int number_of_elements = shm_array->GetLen();
    int* array_arg  = (int*)array.GetArray();
    if (column != -1)
      shm_array->GetElement(column)->Jam((double)array_arg[column]);
    else      
      for (int i=0; i < number_of_elements; i++)
	shm_array->GetElement(i)->Jam((double)array_arg[i]);
}

#endif

//
// Local Variables:
// c-file-style: "envision"
// End:
//
