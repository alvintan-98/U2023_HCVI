#include <alloca.h>
#include <TestProg.hxx>

const char *EVO_Status::
Print() const
{
    char buf[1000];
    buf[0] = '\0';

    if (ChangeStatus)
    {
        strcat(buf,"Change[");
        if (IsChangeBitSet(Changed))
            strcat(buf," Changed");
        if (IsChangeBitSet(ChangedExprValue))
            strcat(buf," ChangedExprValue");
        if (IsChangeBitSet(ChangedExprEquation))
            strcat(buf," ChangedExprEquation");
        if (IsChangeBitSet(ChangedExpr))
            strcat(buf," ChangedExpr");
        if (IsChangeBitSet(ChangedPwid))
            strcat(buf," ChangedPwid");
        if (IsChangeBitSet(DeletedSubObj))
            strcat(buf," DeletedSubObj");
        if (IsChangeBitSet(ChangedSubObj))
            strcat(buf," ChangedSubObj");
        if (IsChangeBitSet(ChangedCalSetup))
            strcat(buf," ChangedCalSetup");
        if (IsChangeBitSet(RenameSubObj))
            strcat(buf," RenameSubObj");
        strcat(buf," ] ");
    }

    if (ErrStatus)
    {
        strcat(buf,"Err[");
        if (IsErrBitSet(IllegalValue))
            strcat(buf," IllegalValue");
        if (IsErrBitSet(MissingValue))
            strcat(buf," MissingValue");
        if (IsErrBitSet(SyntaxError))
            strcat(buf," SyntaxError");
        if (IsErrBitSet(NotResolved))
            strcat(buf," NotResolved");
        if (IsErrBitSet(Resource))
            strcat(buf," Resource");
        strcat(buf," ] ");
    }

    if (OptStatus)
    {
        strcat(buf,"Opt[");
        if (IsOptBitSet(Optimized0))
            strcat(buf," Optimized0");
        if (IsOptBitSet(Optimized1))
            strcat(buf," Optimized1");
        if (IsOptBitSet(Optimized2))
            strcat(buf," Optimized2");
        if (IsOptBitSet(Optimized3))
            strcat(buf," Optimized3");
        if (IsOptBitSet(Optimized4))
            strcat(buf," Optimized4");
        strcat(buf," ] ");
    }

    if (CompStatus)
    {
        strcat(buf,"Opt[");
        if (IsCompBitSet(Complete))
            strcat(buf," Complete");
        strcat(buf," ] ");
    }

    if (AltStatus)
    {
        strcat(buf,"Opt[");
        if (IsAltBitSet(Change))
            strcat(buf," Change");
        if (IsAltBitSet(Err))
            strcat(buf," Err");
        if (IsAltBitSet(Opt))
            strcat(buf," Opt");
        if (IsAltBitSet(Comp))
            strcat(buf," Comp");
        strcat(buf," ]");
    }
    return EV_Buffer::Submit(buf);
}

const EVO_Status &EVO_Status::
operator=(const EVO_Status &st)
{
    ChangeStatus = st.ChangeStatus;
    ErrStatus = st.ErrStatus;
    OptStatus = st.OptStatus;
    CompStatus = st.CompStatus;
    AltStatus = st.AltStatus;
    return *this;
}

EVO_Status EVO_Status::
operator+(const EVO_Status &st)
{
    EVO_Status rval;
    rval.ChangeStatus = ChangeStatus + st.ChangeStatus;
    rval.ErrStatus = ErrStatus + st.ErrStatus;
    rval.OptStatus = OptStatus + st.OptStatus;
    rval.CompStatus = CompStatus + st.CompStatus;
    rval.AltStatus = AltStatus + st.AltStatus;
    return rval;
}

const EVO_Status &EVO_Status::
operator+=(const EVO_Status &st)
{
    *this = *this + st;
    return *this;
}

BaseStatusObj::
BaseStatusObj(ev_type type)
  : BaseTypedObject(type),
    LStatus(),
    HStatus(),
    TransactionCount(0),
    Ancestor(BASE_TYPED_SHMINFO),
    QueuedEventsStopped(0)
{}

BaseStatusObj::
BaseStatusObj(const BaseStatusObj &obj, ev_type type)
  : BaseTypedObject(type),
    LStatus(),
    HStatus(), 
    TransactionCount(0),
    Ancestor(BASE_TYPED_SHMINFO),
    QueuedEventsStopped(0)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    EV_ASSERT1(type == EV_NULL_SYMBOL, "Can't use this constructor with type %s,",
               ev_GetTypeStr(type));
    int num = obj.NumAncestors();
    for (int ii = 0; ii < num; ii++)
        AddAncestor(obj.GetAncestor(ii));
}


BaseStatusObj::~BaseStatusObj()
{
  while (NumAncestors() > 0)
    DelAncestor(GetAncestor(0));
}


void BaseStatusObj::
AddAncestor__vtl(const BaseStatusObj* backarc)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);
    TR_DEBUG2(SYMBOL_TABLE, BIT_5, FALSE, "ENTER BaseStatusObj::AddAncestor(backarc=%s), this=%s", backarc->Id(), Id());
    if (backarc != NULL)
    {
        int where = Ancestor.LargestDefined() + 1;
        Ancestor[where] = *backarc;
        Ancestor.Compress();
        ((BaseStatusObj*)backarc)->HStatus += (LStatus + HStatus);
    }
    TR_DEBUG1(SYMBOL_TABLE, BIT_5, FALSE, "EXIT  BaseStatusObj::AddAncestor(), this=%s", Id());
}

void BaseStatusObj::
DelAncestor__vtl(const BaseStatusObj *backarc)
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG2(SYMBOL_TABLE, BIT_5, FALSE, "ENTER BaseStatusObj::DelAncestor__vtl(backarc=%s), this=%s",backarc->Id(),Id());

    if (backarc != NULL)
    {
        int size = Ancestor.LargestDefined() + 1;
        for (int ii = 0; ii < size; ii++) {
            if (Ancestor[ii].dref() == backarc) {
                Ancestor[ii].SetNull(); 
                break;
            }
        }
        Ancestor.Compress();
    }
    TR_DEBUG1(SYMBOL_TABLE, BIT_5, FALSE, "EXIT  BaseStatusObj::DelAncestor__vtl(), this=%s",Id());
}

void BaseStatusObj::
SetAncErr(BaseStatusObj *obj,const EVO_Status &status, EVO_StatusData *data)
{
    EV_ASSERT0(obj != NULL, "NULL child object passing status");
    SetVPtr();
    SetAncErr__vtl(obj,status,data);
}

void BaseStatusObj::
SetAncComp(BaseStatusObj *obj,const EVO_Status &status, EVO_StatusData *data)
{
    EV_ASSERT0(obj != NULL, "NULL child object passing status");
    SetVPtr();
    SetAncComp__vtl(obj,status,data);
}

void BaseStatusObj::
SetAncOpt(BaseStatusObj *obj,const EVO_Status &status, EVO_StatusData *data)
{
    EV_ASSERT0(obj != NULL, "NULL child object passing status");
    SetVPtr();
    SetAncOpt__vtl(obj,status,data);
}

void BaseStatusObj::
SetAncAlt(BaseStatusObj *obj,const EVO_Status &status, EVO_StatusData *data)
{
    EV_ASSERT0(obj != NULL, "NULL child object passing status");
    SetVPtr();
    SetAncAlt__vtl(obj,status,data);
}




void BaseStatusObj::
Destruct(boolean overlay) // Use this instead of the delete operator.
{
    tr_check_shm_sem_c CheckSem(__FILE__,__LINE__);

    TR_DEBUG1(SYMBOL_TABLE, BIT_4, FALSE, "ENTER BaseStatusObj::Destruct(), this=%s", Id());

    // D. Snitily, LTXtr11686 - We only notify ancestors at this point if we
    // are not doing an overlay.  The BaseSymbol destructor will make an
    // EV_NULL_SYMBOL for the ancestors to use as a placeholder during the
    // overlay operation. If we are overlaying and we notify ancestors 
    // now, then their reference to this symbol will be gone by the time 
    // the EV_NULL_SYMBOL is created.
    if (!overlay)
    {
        int num = NumAncestors();
        BaseStatusObj** ancestor = (BaseStatusObj**)(alloca(num*sizeof(BaseStatusObj**)));
        // use alloca() instead of malloc so I don't need to worry about freeing it.
        
        int ii = 0;
        for (ii = 0; ii < num; ii++)
        // Notify all the ancestors that this parameter is being deleted. This
        // should most affect Mask objects.
        {
            ancestor[ii] = GetAncestor(ii);
        }
        for (ii = 0; ii < num; ii++)
        {
            if(ancestor[ii] != NULL)
            ancestor[ii]->SetAncChange(this, EVO_Status::DeletedSubObj);
        }

        while (NumAncestors() > 0)
            DelAncestor(GetAncestor(0));
    }

    BlockQueuedEvents();
    SetVPtr();
    delete this;

    TR_DEBUG0(SYMBOL_TABLE, BIT_4, FALSE, "EXIT  BaseStatusObj::Destruct()");
}

// public entrypoint to the Cache virtual function
void BaseStatusObj::
InitTPCache()
{
    TR_DEBUG1(TESTPROG_CACHE,BIT_0,FALSE,"Enter BaseStatusObj::InitTPCache(), this = %s", Id());
    tr_check_shm_sem_c tp_check(__FILE__,__LINE__);
 
    SetVPtr();
    InitTPCache__vtl();

    TR_DEBUG1(TESTPROG_CACHE,BIT_0,FALSE,"Exit BaseStatusObj::InitTPCache(), this = %s", Id());
}

void BaseStatusObj::
CheckNullReplace__vtl(boolean)
{
    // it should not get here at this time- no general implementation for
    // BaseStatusObj 
    // TAKE THIS OUT AND MAKE IT A PURE VIRTUAL FUNCTION
    EV_ASSERT0(FALSE, 
               "CheckNullReplace__vtl not implemenmted at BaseStatusObj level, "
               "should have been implemented higher up");
}

boolean BaseStatusObj::
CacheableObject__vtl()
{
    // TAKE THIS OUT AND MAKE IT A PURE VIRTUAL FUNCTION
    EV_ASSERT0(FALSE, 
               "CacheableObject__vtl not implemenmted at BaseStatusObj level, "
               "should have been implemented higher up");
    return FALSE;
}

boolean BaseStatusObj::
LoadCacheFile__vtl(ev_type, const char *, const char *, const char *, BaseSymbol *, boolean *)
{
    // it should not get here at this time- no general implementation for
    // BaseStatusObjk
    // TAKE THIS OUT AND MAKE IT A PURE VIRTUAL FUNCTION
    EV_ASSERT0(FALSE, 
               "LoadCacheFile__vtl not implemenmted at BaseStatusObj level, "
               "should have been implemented higher up");
    return FALSE;
}

void BaseStatusObj::
AddAncestor(const BaseStatusObj *backarc)
{
  if (LStatus.IsChangeBitSet(EVO_Status::LockNullObjAncList))
    return;

    SetVPtr();
    AddAncestor__vtl(backarc);
}

void BaseStatusObj::
DelAncestor(const BaseStatusObj * anc)
{
  if (LStatus.IsChangeBitSet(EVO_Status::LockNullObjAncList))
    return;

  SetVPtr();
  DelAncestor__vtl(anc);
}

void BaseStatusObj::
PostChange__vtl(const EVO_Status &status, EVO_StatusData *data)
{
    LStatus.SetChangeBit(status);
    if (!HStatus.IsAltBitSet(EVO_Status::Visited))
    {
        IncTransactionCount();
        HStatus.SetChangeBit(status);
        HStatus.SetAltBit(EVO_Status::Visited);
	int num_anc = NumAncestors();
	if (num_anc > 0) {

	  // The following code prevents the Ancestor list for NullObjects from being
	  // changed while processing the PostChange. NullObjects are use when an object
	  // is Destructed, it ancestors are copied to the NullObject, and PostChange
	  // is called to tell other objects of the destruction. When the object comes
	  // back, the ancestors are copied from the NullObject back to the BaseSymbol.
	  // Changing the Ancestor list in PostChange, caused missing ancestors when the
	  // object came back.
	  BaseStatusObj* null_obj = NULL;
	  BaseStatusObj* other_obj = NULL;
	  if (data != NULL)
	    {
	      if (status.IsChangeBitSet(EVO_Status::ChangedSubObj) || status.IsChangeBitSet(EVO_Status::DeletedSubObj))
		{
		  if (data != NULL)
		    {
		      // check to see if either old or new symbols are a NullObject
		      // and the set the bit to prevent the NullObject ancestor list
		      // from being modified.
		      const BaseSymbol* old_obj =((EVO_SubObjChangeData*)data)->GetOldSymbol();
		      const BaseSymbol* new_obj = ((EVO_SubObjChangeData*)data)->GetNewSymbol();
		      if (old_obj != NULL && old_obj->GetType() == EV_NULL_SYMBOL) 
			{
			  null_obj = (BaseSymbol*)old_obj;
			  other_obj = (BaseSymbol*)new_obj;
			}
		      else if (new_obj != NULL && new_obj->GetType() == EV_NULL_SYMBOL) 
			{
			  null_obj = (BaseSymbol*) new_obj;
			  other_obj = (BaseSymbol*)old_obj;
			}
		    }
		  else 
		    {
		      if (GetType() == EV_NULL_SYMBOL) null_obj = this;
		    }
		}
	    }

	    if (null_obj) 
	      {
		((EVO_Status&)null_obj->GetLStatus()).SetChangeBit(EVO_Status::LockNullObjAncList);

		// make sure the ancestor list of the object being replaced does not get modified
		// during the replace operation.
		if (other_obj) ((EVO_Status&)other_obj->GetLStatus()).SetChangeBit(EVO_Status::LockNullObjAncList);
	      }

	    if (data -> ProcessUniqAncestors () == FALSE) {
		for (int ii = 0; ii < num_anc; ii++)
		{
		    BaseStatusObj *anc = GetAncestor(ii);
		    if (anc != NULL) {
			anc->SetAncChange(this,status,data);
		    }
		}
	    }
	    else {
		// Local object to store all unique ancestor object pointers
		PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
		int ii = 0;
		for (ii = 0; ii < num_anc; ii++)
		{
		    BaseStatusObj *anc = GetAncestor(ii);
		    if (anc != NULL)
			keeper.add_pointer_address(anc);
		}
		num_anc = keeper.get_last () + 1;	// Unique ancestors
		for (ii = 0; ii < num_anc; ii++)
		{
		    BaseStatusObj *anc = keeper.get_pointer_address(ii);
		    anc->SetAncChange(this,status,data);
		}
	    }

	    if (null_obj) ((EVO_Status&)null_obj->GetLStatus()).ResetChangeBit(EVO_Status::LockNullObjAncList);
	    if (other_obj) ((EVO_Status&)other_obj->GetLStatus()).ResetChangeBit(EVO_Status::LockNullObjAncList);
	}
        HStatus.ResetAltBit(EVO_Status::Visited);
    }
}

void BaseStatusObj::
DebugDump__vtl(FILE *, unsigned int, const char*)
const
{
}

ExprPtr BaseStatusObj::
Lookup__vtl(char *, char *, char *, char *, char *)
{
    return ExprPtr::SHMNULL();
}

ExprPtr BaseStatusObj::
ExLookup__vtl(const char *, const char *, const char *, const char *, const char *)
{
    return ExprPtr::SHMNULL();
}

ev_ArrayOfExprPtr BaseStatusObj::
ArrayLookup__vtl(char *, char *, char *, char *, char *)
{
    return ev_ArrayOfExprPtr::SHMNULL();
}

boolean BaseStatusObj::
ExecPrep__vtl()
{
    return TRUE;
}

boolean BaseStatusObj::
Execute__vtl()
{
    return TRUE;
}


void BaseStatusObj::
Notify__vtl(int16, int16, int16, int16)
{
}

void BaseStatusObj::
QueueEvent__vtl()
{
}

int BaseStatusObj::
NumAncestors__vtl() const
{
    return Ancestor.LargestDefined()+1;
}

BaseStatusObj *BaseStatusObj::
GetAncestor__vtl(int which) const
{
    BaseStatusObj *rval = Ancestor[which].dref();
    TR_DEBUG3(SYMBOL_TABLE,
              BIT_5,
              FALSE,
              "Returning BaseStatusObj::GetAncestor__vtl(%d): %s for %s",
              which,
              rval->Id(),
              Id());
    return rval;
}

std::set<BaseStatusObj*> BaseStatusObj::GetUniqueAncestors()
{
    std::set<BaseStatusObj*> ancestors;
    int num =  Ancestor.LargestDefined() + 1;
    for (int idx = 0; idx < num; ++idx)
    {
        BaseStatusObj *rval = Ancestor[idx].dref();
        if (rval)
            ancestors.insert(rval);
    }

    return ancestors;
}

void BaseStatusObj::
SetErr__vtl(const EVO_Status &status)
{
    LStatus.SetErrBit(status);
    int num_anc = NumAncestors();
    if (num_anc > 4)
      {
	// get a list of the unique ancestors
	PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	int ii = 0;
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      keeper.add_pointer_address(anc);
	  }
	
	num_anc = keeper.get_last () + 1;	// unique ancestors
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = keeper.get_pointer_address(ii);
	    anc->SetAncErr(this,status);
	  }
      }
    else
      {
	for (int ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      anc->SetAncErr(this,status);
	  }
      }

}

void BaseStatusObj::
SetChange__vtl(const EVO_Status &status)
{
    LStatus.SetChangeBit(status);
    int num_anc = NumAncestors();
    if (num_anc > 4)
      {
	// get a list of the unique ancestors
	PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	int ii = 0;
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      keeper.add_pointer_address(anc);
	  }
	
	num_anc = keeper.get_last () + 1;	// unique ancestors
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = keeper.get_pointer_address(ii);
	    anc->SetAncChange(this,status);
	  }
      }
    else
      {
	for (int ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      anc->SetAncChange(this,status);
	  }
      }

}

void BaseStatusObj::
SetExprChange__vtl(const EVO_Status &stat, const Expr *)
{
    SetChange__vtl(stat);
}

void BaseStatusObj::
SetOpt__vtl(const EVO_Status &status)
{
    LStatus.SetOptBit(status);
    int num_anc = NumAncestors();
    if (num_anc > 4)
      {
	// get a list of the unique ancestors
	PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	int ii = 0;
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      keeper.add_pointer_address(anc);
	  }
	
	num_anc = keeper.get_last () + 1;	// unique ancestors
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = keeper.get_pointer_address(ii);
	    anc->SetAncOpt(this,status);
	  }
      }
    else
      {
	for (int ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      anc->SetAncOpt(this,status);
	  }
      }
}

void BaseStatusObj::
SetComp__vtl(const EVO_Status &status)
{
    LStatus.SetCompBit(status);
    int num_anc = NumAncestors();
    if (num_anc > 4)
      {
	// get a list of the unique ancestors
	PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	int ii = 0;
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      keeper.add_pointer_address(anc);
	  }
	
	num_anc = keeper.get_last () + 1;	// unique ancestors
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = keeper.get_pointer_address(ii);
	    anc->SetAncComp(this,status);
	  }
      }
    else
      {
	for (int ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      anc->SetAncComp(this,status);
	  }
      }

}

void BaseStatusObj::
ResetErr__vtl(const EVO_Status &status)
{
    LStatus.ResetErrBit(status);
    int num_anc = NumAncestors();
    if (num_anc > 4)
      {
	// get a list of the unique ancestors
	PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	int ii = 0;
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      keeper.add_pointer_address(anc);
	  }
	
	num_anc = keeper.get_last () + 1;	// unique ancestors
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = keeper.get_pointer_address(ii);
	    anc->SetAncAlt(this,EVO_Status::Err);
	  }
      }
    else
      {
	for (int ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      anc->SetAncAlt(this,EVO_Status::Err);
	  }
      }

}

void BaseStatusObj::
ResetChange__vtl(const EVO_Status &status)
{
    LStatus.ResetChangeBit(status);
    int num_anc = NumAncestors();
    if (num_anc > 4)
      {
	// get a list of the unique ancestors
	PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	int ii = 0;
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      keeper.add_pointer_address(anc);
	  }
	
	num_anc = keeper.get_last () + 1;	// unique ancestors
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = keeper.get_pointer_address(ii);
	    anc->SetAncAlt(this,EVO_Status::Change);
	  }
      }
    else
      {
	for (int ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      anc->SetAncAlt(this,EVO_Status::Change);
	  }
      }

}

void BaseStatusObj::
ResetOpt__vtl(const EVO_Status &status)
{
    LStatus.ResetOptBit(status);
    int num_anc = NumAncestors();
    if (num_anc > 4)
      {
	// get a list of the unique ancestors
	PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	int ii = 0;
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      keeper.add_pointer_address(anc);
	  }
	
	num_anc = keeper.get_last () + 1;	// unique ancestors
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = keeper.get_pointer_address(ii);
	    anc->SetAncAlt(this,EVO_Status::Opt);
	  }
      }
    else
      {
	for (int ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      anc->SetAncAlt(this,EVO_Status::Opt);
	  }
      }
}

void BaseStatusObj::
ResetComp__vtl(const EVO_Status &status)
{
    LStatus.ResetCompBit(status);
    int num_anc = NumAncestors();
    if (num_anc > 4)
      {
	// get a list of the unique ancestors
	PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	int ii = 0;
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      keeper.add_pointer_address(anc);
	  }
	
	num_anc = keeper.get_last () + 1;	// unique ancestors
	for (ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = keeper.get_pointer_address(ii);
	    anc->SetAncAlt(this,EVO_Status::Comp);
	  }
      }
    else
      {
	for (int ii = 0; ii < num_anc; ii++)
	  {
	    BaseStatusObj *anc = GetAncestor(ii);
	    if (anc != NULL)
	      anc->SetAncAlt(this,EVO_Status::Comp);
	  }
      }
    
}

void BaseStatusObj::
SetAncErr__vtl(BaseStatusObj *,const EVO_Status &status, EVO_StatusData *data)
{
    if (!HStatus.IsAltBitSet(EVO_Status::Visited))
    {
        IncTransactionCount();
        HStatus.SetErrBit(status);
        HStatus.SetAltBit(EVO_Status::Visited);
        int num_anc = NumAncestors();
	if (num_anc > 4)
	  {
	    // get a list of the unique ancestors
	    PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	    int ii = 0;
	    for (ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = GetAncestor(ii);
		if (anc != NULL)
		  keeper.add_pointer_address(anc);
	      }
	    
	    num_anc = keeper.get_last () + 1;	// unique ancestors
	    for (ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = keeper.get_pointer_address(ii);
		anc->SetAncErr(this,status,data);
	      }
	  }
	else
	  {
	    for (int ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = GetAncestor(ii);
		if (anc != NULL)
		  anc->SetAncErr(this,status,data);
	      }
	  }

        HStatus.ResetAltBit(EVO_Status::Visited);
    }
}

void BaseStatusObj::
SetAncChange__vtl(BaseStatusObj *,const EVO_Status &status, EVO_StatusData *data)
{
    TR_DEBUG1(SYMBOL_TABLE, BIT_4, FALSE, "ENTER BaseStatusObj::SetAncChange__vtl(), this=%s", Id());
    if (!HStatus.IsAltBitSet(EVO_Status::Visited))
    {
        IncTransactionCount();
        HStatus.SetChangeBit(status);
        HStatus.SetAltBit(EVO_Status::Visited);
        int num_anc = NumAncestors();
        for (int ii = 0; ii < num_anc; ii++)
        {
            BaseStatusObj *anc = GetAncestor(ii);
            if (anc != NULL)
                anc->SetAncChange(this,status,data);
        }
        HStatus.ResetAltBit(EVO_Status::Visited);
    }
}

void BaseStatusObj::
SetAncOpt__vtl(BaseStatusObj *,const EVO_Status &status, EVO_StatusData *data)
{
    if (!HStatus.IsAltBitSet(EVO_Status::Visited))
    {
        IncTransactionCount();
        HStatus.SetOptBit(status);
        HStatus.SetAltBit(EVO_Status::Visited);
        int num_anc = NumAncestors();
	if (num_anc > 4)
	  {
	    // get a list of the unique ancestors
	    PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	    int ii = 0;
	    for (ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = GetAncestor(ii);
		if (anc != NULL)
		  keeper.add_pointer_address(anc);
	      }
	    
	    num_anc = keeper.get_last () + 1;	// unique ancestors
	    for (ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = keeper.get_pointer_address(ii);
		anc->SetAncOpt(this,status,data);
	      }
	  }
	else
	  {
	    for (int ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = GetAncestor(ii);
		if (anc != NULL)
		  anc->SetAncOpt(this,status,data);
	      }
	  }

        HStatus.ResetAltBit(EVO_Status::Visited);
    }
}

void BaseStatusObj::
SetAncComp__vtl(BaseStatusObj *,const EVO_Status &status, EVO_StatusData *data)
{
    if (!HStatus.IsAltBitSet(EVO_Status::Visited))
    {
        IncTransactionCount();
        HStatus.SetCompBit(status);
        HStatus.SetAltBit(EVO_Status::Visited);
        int num_anc = NumAncestors();
	if (num_anc > 4)
	  {
	    // get a list of the unique ancestors
	    PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	    int ii = 0;
	    for (ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = GetAncestor(ii);
		if (anc != NULL)
		  keeper.add_pointer_address(anc);
	      }
	    
	    num_anc = keeper.get_last () + 1;	// unique ancestors
	    for (ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = keeper.get_pointer_address(ii);
		anc->SetAncComp(this,status,data);
	      }
	  }
	else
	  {
	    for (int ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = GetAncestor(ii);
		if (anc != NULL)
		  anc->SetAncComp(this,status,data);
	      }
	  }


        HStatus.ResetAltBit(EVO_Status::Visited);
    }
}

void BaseStatusObj::
SetAncAlt__vtl(BaseStatusObj *,const EVO_Status &status, EVO_StatusData *data)
{
    if (!HStatus.IsAltBitSet(EVO_Status::Visited))
    {
        IncTransactionCount();
        HStatus.SetAltBit(status);
        HStatus.SetAltBit(EVO_Status::Visited);
        int num_anc = NumAncestors();

	if (num_anc > 4)
	  {
	    // get a list of the unique ancestors
	    PointerKeeper<BaseStatusObj> keeper( PointerKeeper<BaseStatusObj>::NO_DELETE );
	    int ii = 0;
	    for (ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = GetAncestor(ii);
		if (anc != NULL)
		  keeper.add_pointer_address(anc);
	      }
	    
	    num_anc = keeper.get_last () + 1;	// unique ancestors
	    for (ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = keeper.get_pointer_address(ii);
		anc->SetAncAlt(this,status,data);
	      }
	  }
	else
	  {
	    for (int ii = 0; ii < num_anc; ii++)
	      {
		BaseStatusObj *anc = GetAncestor(ii);
		if (anc != NULL)
		  anc->SetAncAlt(this,status,data);
	      }
	  }

        HStatus.ResetAltBit(EVO_Status::Visited);
    }
}

boolean BaseStatusObj::
Update__vtl(const EVO_Status &status)
{
    return boolean(LStatus.IsOptBitSet(status) && HStatus.IsOptBitSet(status));
}

void BaseStatusObj::
DumpBaseData(FILE * file, unsigned int indent, const char* selector)
const
{
    fprintf (file, "%s%s\n", EV_NS(Indent(indent)), EV_NS(Id()));
    if (DumpEnable(file,
                   selector,
                   "status", "ev_Status fields (LStatus and HStatus)" ))
    {
        fprintf (file, "%s\tLStatus: %s\n",EV_NS(Indent(indent+1)),EV_NS(LStatus.Print()));
        fprintf (file, "%s\tHStatus: %s\n",EV_NS(Indent(indent+1)),EV_NS(HStatus.Print()));
    }
    if (DumpEnable(file,
                   selector,
                   "ancestors", "Direct Ancestors" ))
    {
        int size = NumAncestors();
        if (size > 0)
        {
            fprintf (file, "%sDirect Ancestors:\n",EV_NS(Indent(indent+1)));
            for (int ii = 0; ii < size; ii++)
            {
                BaseStatusObj *bb = GetAncestor(ii);
                if (bb != NULL)
                    fprintf (file, "%s%s\n", EV_NS(Indent(indent+2)), EV_NS(bb->Id()));
            }
        }
    }
}

const char *BaseStatusObj::
Id__vtl() const
{
   char id_buf[128];
   sprintf(id_buf,"%s at %s", EV_NS(ev_GetTypeStr(EVType)), EV_NS(to_cmd_line()));
   return EV_Buffer::Submit(id_buf);
}

const char *BaseStatusObj::
Id() const
{
   SetVPtr();
   return Id__vtl();
}

void BaseStatusObj::
DebugDump(FILE *file,unsigned int indent, const char* selector) const
{
   SetVPtr();
   DumpBaseData(file,indent, selector);
   DebugDump__vtl(file,indent,selector);
}

void BaseStatusObj::
IncTransactionCount()
{
    TransactionCount++; // HELP: Its more complicated than this
}

int BaseStatusObj::
GetTransactionCount() const
{
    return TransactionCount;
}

void BaseStatusObj::
SetTransactionCount(int count)
{
    TransactionCount = count; // HELP: Its more complicated than this
    
}

// Default action for derived classes of InitTPCache
void BaseStatusObj::
InitTPCache__vtl(evc_prog_reset_t)
{
    TR_DEBUG1(TESTPROG_CACHE,BIT_0,FALSE,"BaseStatusObj::InitTPCache__vtl(), this = %s", Id());
}
boolean BaseStatusObj::
ReadyToExecute__vtl() const
{
    return TRUE;
}



//****************************************************************************/
// This method will go though first 'num_ancs' Ancestors of 'this_obj' and
// when accumulate unique 'required_type' object pointer in 'UniqueObjects'.
// It has been observed that it's possible to have same objects more than
// once in the ancestor list. While sending notifications we need to send
// only once to that object and not as many times as their referances.
// So this method will separate out all unqiue instances of required ancestor type.
// Note : Allocation/Deallocation of 'UniqueObjects' object array is callers
//        responsibility.
//        For most cases 'num_ancs' will be passed as this_obj->NumAncestors();
//****************************************************************************/
int BaseStatusObj::
GetUniqueAncestorObjects (BaseStatusObj *this_obj, int num_ancs, BaseStatusObj **UniqueObjects, ev_type required_type)
{
    int num_unique_objects = 0;
    for (int ii = 0; ii < num_ancs; ii++) 
    {
	BaseStatusObj *ancestor = this_obj->GetAncestor(ii);
	if (ancestor != NULL) 
	{
	    if (ancestor->GetType() == required_type) {
		boolean lFound = FALSE;
		for (int jj = 0; jj < num_unique_objects; jj++) {
		    if (UniqueObjects[jj] == ancestor) {
			lFound = TRUE;
			break;
		    }
		}
		if (lFound == FALSE) {
		    UniqueObjects[num_unique_objects++] = ancestor;
		}
	    }
	}
    }
    return num_unique_objects;
}
