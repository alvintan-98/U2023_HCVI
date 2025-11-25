/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

        Module: expr_array.cxx -  Implementation of the ev_ArrayOfExpr class.

        Created: Don Organ  June 20, 1990

 ***************************************************************************/

#include <stdio.h>
#include <symtab.hxx>


/*-------------------------------------------
        ev_ArrayOfExpr::ev_ArrayOfExpr()
  -------------------------------------------*/
ev_ArrayOfExpr::
ev_ArrayOfExpr (const ev_ArrayOfExpr & array,
		BaseSymbol * base_symbol,
		const SharedString * s1,
		const SharedString * s2,
                const SharedString * s3,
                const SharedString * s4,
                const SharedString * s5)
  : BaseSharedObject (),
    MinIndex (array.MinIndex),
    Length (array.Length),
    Type (array.Type),
    Array (array.Array, BASE_SHARED_SHMINFO),
    base_symbol_ptr (base_symbol)
{
    BaseSymbol *bs_ptr = GetBaseSymbol ();
    if (bs_ptr)
	expr_id = bs_ptr -> GetExprTable ().Install (this, s1, s2, s3, s4, s5);
}; /* ev_ArrayOfExpr() */

/*-------------------------------------------
        ev_ArrayOfExpr::ev_ArrayOfExpr()
  -------------------------------------------*/
ev_ArrayOfExpr::
ev_ArrayOfExpr (const ev_ArrayOfExpr & array,
		BaseSymbol * base_symbol,
		const char * FOR_DEBUG( fname ),
                int FOR_DEBUG( line ) )
  : BaseSharedObject (),
    MinIndex (array.MinIndex),
    Length (array.Length),
    Type (array.Type),
    Array (array.Array, BASE_SHARED_SHMINFO),
    base_symbol_ptr (base_symbol)
{
}; /* ev_ArrayOfExpr() */

/*-------------------------------------------
        ev_ArrayOfExpr::ev_ArrayOfExpr()
  -------------------------------------------*/
ev_ArrayOfExpr::
ev_ArrayOfExpr (int first_index,
                int length,
                const ExprType &new_type,
                BaseSymbol * base_symbol,
                const SharedString * s1,
                const SharedString * s2,
                const SharedString * s3,
                const SharedString * s4,
                const SharedString * s5)
  : BaseSharedObject (),
    Array (BASE_SHARED_SHMINFO, 1, length),
    Type (new_type),
    MinIndex (first_index),
    Length (length),
    base_symbol_ptr (base_symbol)
{
    EV_ASSERT2 (length >= 0, "ev_ArrayOfExpr::ev_ArrayOfExpr(%d,%d,ExprType)\n2nd argument must be >= 0", first_index, length);
    BaseSymbol *bs_ptr = GetBaseSymbol ();
    if (bs_ptr)
	expr_id = bs_ptr -> GetExprTable ().Install (this,s1,s2,s3,s4,s5);
};				       /* ev_ArrayOfExpr constructor */

ev_ArrayOfExpr::
ev_ArrayOfExpr (int first_index,
                int length,
                ExprFundementalType new_type,
                BaseSymbol * base_symbol,
                const SharedString * s1,
                const SharedString * s2,
                const SharedString * s3,
                const SharedString * s4,
                const SharedString * s5)
  : BaseSharedObject (),
    Array (BASE_SHARED_SHMINFO, 1, length),
    Type (new_type),
    MinIndex (first_index),
    Length (length),
    base_symbol_ptr (base_symbol)
{
    EV_ASSERT2 (length >= 0, "ev_ArrayOfExpr::ev_ArrayOfExpr(%d,%d,ExprType)\n2nd argument must be >= 0", first_index, length);
    BaseSymbol *bs_ptr = GetBaseSymbol ();
    if (bs_ptr)
	expr_id = bs_ptr -> GetExprTable ().Install (this,s1,s2,s3,s4,s5);
};				       /* ev_ArrayOfExpr constructor */

/*-------------------------------------------
        ev_ArrayOfExpr::ev_ArrayOfExpr()
  -------------------------------------------*/
ev_ArrayOfExpr::
ev_ArrayOfExpr (int first_index, int length, const ExprType &new_type,
                BaseSymbol * base_symbol,
                const char * FOR_DEBUG( filename ), int FOR_DEBUG( line ) )
  : BaseSharedObject (),
    Array (BASE_SHARED_SHMINFO, 1, length),
    Type (new_type),
    MinIndex (first_index),
    Length (length),
    base_symbol_ptr (base_symbol)
{
    EV_ASSERT2 (length >= 0,
                "ev_ArrayOfExpr::ev_ArrayOfExpr(%d,%d,ExprType)\n"
                "2nd argument must be >= 0",
                first_index, length);
};				       /* ev_ArrayOfExpr constructor */

ev_ArrayOfExpr::
ev_ArrayOfExpr (int first_index, int length, ExprFundementalType new_type,
                BaseSymbol * base_symbol,
                const char *  /*filename*/, int   /*line*/)
  : BaseSharedObject (),
    Array (BASE_SHARED_SHMINFO, 1, length),
    Type (new_type),
    MinIndex (first_index),
    Length (length),
    base_symbol_ptr (base_symbol)
{
    EV_ASSERT2 (length >= 0,
                "ev_ArrayOfExpr::ev_ArrayOfExpr(%d,%d,ExprType)\n"
                "2nd argument must be >= 0",
                first_index, length);
};				       /* ev_ArrayOfExpr constructor */


/*-------------------------------------------
        ev_ArrayOfExpr::~ev_ArrayOfExpr()
  -------------------------------------------*/
ev_ArrayOfExpr::
~ev_ArrayOfExpr ()
{
    BaseSymbol *bs_ptr = GetBaseSymbol();
    if (bs_ptr) bs_ptr->GetExprTable().Uninstall (expr_id);
};				       /* ev_ArrayOfExpr destructor */


/*--------------------------------------------------------------------------
        ev_ArrayOfExpr::LargestDefined() added to fix spr.0857, 5-11-93 VG
  --------------------------------------------------------------------------*/
int ev_ArrayOfExpr::
LargestDefined() const
{
    // Rewrote to use Array's LargestDefined, adjusting for MinIndex.
    // Also returns -1 if array is empty.  2003-10-22, jhj
    int largest = Array.LargestDefined();
    if (largest >= 0) return (largest+MinIndex);
    return largest;
}


/*-------------------------------------------
        ev_ArrayOfExpr::GetElement()
  -------------------------------------------*/
Expr *ev_ArrayOfExpr::
GetElement (int index) const
{
    EV_ASSERT2 (index >= MinIndex,
                "ev_ArrayOfExpr::GetElement(%d)\nIndex must be >= %d",
                index, MinIndex);
    Expr *return_value = NULL;
    if (index < (MinIndex + Length))
	return_value = (Expr *) Array[index - MinIndex].dref ();
    
    return return_value;
}; /* ev_ArrayOfExpr::GetElement() */


/*-------------------------------------------
        ev_ArrayOfExpr::SetElement
  -------------------------------------------*/
void ev_ArrayOfExpr::
SetElement (int index, Expr * expr_ptr)
{
    EV_ASSERT2 (index >= MinIndex,
                "ev_ArrayOfExpr::SetElement(%d)\nIndex must be >= %d",
                index, MinIndex);

    Array[index - MinIndex] = *expr_ptr;
    expr_ptr -> SetExprArrayId (expr_id);
}; /* ev_ArrayOfExpr::SetElement() */

/*-------------------------------------------
        ev_ArrayOfExpr::InsertElement
  -------------------------------------------*/
void ev_ArrayOfExpr::
InsertElement (int index, Expr * expr_ptr)
{
    EV_ASSERT2 (index >= MinIndex,
                "ev_ArrayOfExpr::InsertElement(%d)\nIndex must be >= %d",
                index, MinIndex);


    Array.Skootch (index - MinIndex);
    Length = (index >= MinIndex + Length ? (index - MinIndex) + 1 : Length + 1);

    if (expr_ptr != NULL)
    {
        Array[index - MinIndex] = *expr_ptr;
        expr_ptr -> SetExprArrayId (expr_id);
    }
    else
        Array[index - MinIndex].SetNull(); 
}; /* ev_ArrayOfExpr::InsertElement() */

/*-------------------------------------------
        ev_ArrayOfExpr::RemoveElement
  -------------------------------------------*/
void ev_ArrayOfExpr::
RemoveElement (int index)
{
    EV_ASSERT2 (index >= MinIndex,
                "ev_ArrayOfExpr::RemoveElement(%d)\n"
                "Index must be >= %d", index, MinIndex);

    Array[index - MinIndex].SetNull(); 
}; /* ev_ArrayOfExpr::RemoveElement() */

/*-------------------------------------------
        ev_ArrayOfExpr::DeleteElement
  -------------------------------------------*/
void ev_ArrayOfExpr::
DeleteElement (int index)
{
    EV_ASSERT2 (index >= MinIndex,
                "ev_ArrayOfExpr::DeleteElement(%d)\n"
                "Index must be >= %d", index, MinIndex);
    EV_ASSERT4 (index < (MinIndex + Length),
                "ev_ArrayOfExpr::DeleteElement(%d)\n"
                "Index must be < %d (MinIndex=%d, Length=%d)", index, MinIndex + Length, MinIndex, Length);
    EV_ASSERT2 (Array[index - MinIndex].dref () == NULL,
                "ev_ArrayOfExpr::DeleteElement(%d)\nElement is not NULL (%s)",
                index, Array[index - MinIndex].to_cmd_line ());
    Array.Squeeze (index - MinIndex);
    Length--;
}

/*-------------------------------------------
        ev_ArrayOfExpr::ChangeType()
-------------------------------------------*/
void ev_ArrayOfExpr::
ChangeType(const ExprType& type)
{
    Type = type;
}


/*-------------------------------------------
        ev_ArrayOfExpr::DebugDump
  -------------------------------------------*/
void ev_ArrayOfExpr::
DebugDump (FILE * fout, int indent) const
{
    fprintf (fout, "%sev_ArrayOfExpr::DebugDump() this=%p, %s\n", EV_NS(Indent (indent)), this, EV_NS(to_cmd_line()));
	fprintf (fout, "%sLength=%d, LargestDefined=%d, MinIndent=%d, ExprId=%d, Type:\n",
                 Indent (indent + 1), Length, LargestDefined(), MinIndex, int (expr_id));
	Type.DebugDump (fout, indent + 2);

	for (int index = MinIndex; index < (MinIndex + Length); index++)
	    fprintf (fout, "%sElement[%3d]: %s\n", EV_NS(Indent (indent + 1)), index, EV_NS(GetElement (indent) -> Id ()));
	fprintf (fout, "%sEnd of ev_ArrayOfExpr::DebugDump() this=%p\n", EV_NS(Indent (indent)), this);

}; /* DebugDump() */



/////////////////////////////////////////////////////////////////////////////
//
//   EV_ExprParamCacheEntry  and   EV_ExprParamCache
//
/////////////////////////////////////////////////////////////////////////////
EV_ExprParamCacheEntry::EV_ExprParamCacheEntry()
  : type(PARAM_IS_NOTHING), param()
{
}

EV_ExprParamCacheEntry::EV_ExprParamCacheEntry(Expr *expr)
  : type(PARAM_IS_EXPR), param(expr)
{
}

EV_ExprParamCacheEntry::EV_ExprParamCacheEntry(ev_ArrayOfExpr *arrayOf)
  : type(PARAM_IS_ARRAY), param(arrayOf)
{
}

EV_ExprParamCacheEntry::~EV_ExprParamCacheEntry()
{
  Zap(true);
}

bool EV_ExprParamCacheEntry::IsExpr() const
{
  return (type == PARAM_IS_EXPR);
}

bool EV_ExprParamCacheEntry::IsArray() const
{
  return (type == PARAM_IS_ARRAY);
}

void EV_ExprParamCacheEntry::SetIsExpr()
{
  type = PARAM_IS_EXPR;
}

void EV_ExprParamCacheEntry::SetIsArray()
{
  type = PARAM_IS_ARRAY;
}

Expr* EV_ExprParamCacheEntry::GetExpr() const
{
  if (IsExpr())
    return (Expr*)(param.dref());
  else
    return NULL;
}

ev_ArrayOfExpr* EV_ExprParamCacheEntry::GetArrayOfExpr() const
{
  if (IsArray())
    return (ev_ArrayOfExpr*)(param.dref());
  else
    return NULL;
}

void EV_ExprParamCacheEntry::PutExpr(Expr *expr)
{
  param = expr;
  type = PARAM_IS_EXPR;
}

void EV_ExprParamCacheEntry::PutArrayOfExpr(ev_ArrayOfExpr *arrayOf)
{
  param = arrayOf;
  type = PARAM_IS_ARRAY;
}

void EV_ExprParamCacheEntry::Zap(bool deleteParam)
{
  BaseSharedObject *bso = param.dref();
  if (deleteParam  &&  bso != NULL) {
    if (IsExpr()) 
      delete (Expr*)bso;
    else if (IsArray()) {
      ev_ArrayOfExpr *aof = (ev_ArrayOfExpr*)bso;
      if (aof != NULL) {
        for (int i = 0; i < aof->GetLen(); i++) {
          Expr *expr = aof->GetElement(i);
          if (expr != NULL)
            delete expr;
        }
        delete aof;
      }
    }
  }

  param.SetNull();
}





EV_ExprParamCache::EV_ExprParamCache(int startSize)
  : cache(BASE_SHARED_SHMINFO, 1, startSize), maxFilledIndex(-1)
{
}

EV_ExprParamCache::~EV_ExprParamCache()
{
  Zap(true);
}

void EV_ExprParamCache::MakeNewEntry(int index)
{
  if (maxFilledIndex < index) {
    cache.PreSize(index);
    maxFilledIndex = index;
  }

  if (cache[index].IsNull())
    cache[index] = new(BASE_SHARED_SHMINFO) EV_ExprParamCacheEntry();
}

bool EV_ExprParamCache::ParamIsExpr(int index) const
{
  if (index >= 0  &&  index <= maxFilledIndex  &&  !cache[index].IsNull())
    return cache[index]->IsExpr();
  else
    return false;
}

bool EV_ExprParamCache::ParamIsArray(int index) const
{
  if (index >= 0  &&  index <= maxFilledIndex  &&  !cache[index].IsNull())
    return cache[index]->IsArray();
  else
    return false;
}

void EV_ExprParamCache::SetParamIsExpr(int index)
{
  if (index >= 0) {
    MakeNewEntry(index);  // makes entry if needed
    cache[index]->SetIsExpr();
  }
}

void EV_ExprParamCache::SetParamIsArray(int index)
{
  if (index >= 0) {
    MakeNewEntry(index);  // makes entry if needed
    cache[index]->SetIsArray();
  }
}

Expr* EV_ExprParamCache::GetExpr(int index) const
{
  if (index >= 0  &&  index <= maxFilledIndex  &&  !cache[index].IsNull())
    return cache[index]->GetExpr();
  else
    return NULL;
}

ev_ArrayOfExpr* EV_ExprParamCache::GetArrayOfExpr(int index) const
{
  if (index >= 0  &&  index <= maxFilledIndex  &&  !cache[index].IsNull())
    return cache[index]->GetArrayOfExpr();
  else
    return NULL;
}

void EV_ExprParamCache::PutExpr(Expr *expr, int index)
{
  if (index >= 0) {
    MakeNewEntry(index);  // makes entry if needed
    cache[index]->PutExpr(expr);
  }
}

void EV_ExprParamCache::PutArrayOfExpr(ev_ArrayOfExpr *arrayOf, int index)
{
  if (index >= 0) {
    MakeNewEntry(index);  // makes entry if needed
    cache[index]->PutArrayOfExpr(arrayOf);
  }
}

void EV_ExprParamCache::Zap(bool deleteElements)
{
  for (int i = 0; i <= maxFilledIndex; i++) {
    EV_ExprParamCacheEntry *cacheEntry = cache[i].dref();
    if (cacheEntry != NULL) {
      if (deleteElements)
        cacheEntry->Zap(true);
      else
        cacheEntry->Zap(false);

      delete cacheEntry;
      cache[i].SetNull();
    }
  }
  
}


