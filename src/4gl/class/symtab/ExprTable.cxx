#include <cinttypes> //32_to_64_porting
#include <stdio.h>
#include <TestProg.hxx>
#include <stdlib.h>

#define USE_EXPR_TABLE (tr_sp->use_expr_table)

// diana, spr99182, 4/2005 - names were being limited to 200
// This was 200 in some places and 256 in others - made it consistent and matched it to
// EV_SYMBOL_NAME_LEN from symtab.hxx, which use to be just NAME_LEN and which I just
// increased to 512. It would have been nice to eliminate this limit altogether, but
// doing something dynamic for the sorting table was concerning - so for now just
// increase it. 
const int MaxNameLength = EV_SYMBOL_NAME_LEN;

/*********************************************************************************************************
				class ev_ExprTableData
 *********************************************************************************************************/

/*-------------------------------------------
        ev_ExprTableData()
  -------------------------------------------*/
ev_ExprTableData::
ev_ExprTableData ()
  : BaseSharedObject (),
    StatusFlags (),
    NameArray (BASE_SHARED_SHMINFO),
    ExprRef (BASE_SHARED_SHMINFO),
    NextExpr (),
    nameArrayTop (-1)
{
    TR_DEBUG1 (EXPR_TABLE, BIT_1, 0, "      ev_ExprTableData::ev_ExprTableData(): this=%08x", this);
}

/*-------------------------------------------
        ~ev_ExprTableData()
  -------------------------------------------*/
ev_ExprTableData::
~ ev_ExprTableData ()
 /* Walk through, and decrement the usage count on all of the SharedStrings.  Note that if the
    usage count is zero, the SharedString can be deleted */
{
    EV_ASSERT0 (IsResolved (), "Can't delete unresolved references from an object");
    /* In the event an object gets deleted with unresolved expressions pointing to it, a NullObject
       will be created, and these references copied to it. */

    static SharedString NullStr(FALSE);
    
    int max_index = NameArray.LargestDefined ();
    for (int index = 0; index <= max_index; index++) {
	if (!NameArray[index].IsNull()) {
            // diana, 8/2007, spr109565 - In CoreCleanup, we introduced a memory leak:
            // NameArray[index] = SHMNULL was replaced with NameArray[index].SetNull() 
            // unfortunately without reading the comment below. The original
            // assignment was a call to SharedString::operator=, which *did* decrement
            // the usage count, but a call directly to SetNull() did not... fixed it.
	    NameArray[index] = NullStr;/* This has the side effect of decrementing the usage count.
				          What I really wanted to do here was make an explicit call
				          to the destructor like this:
				          NameArray[index].~SharedString(), but our CC compiler
				          wouldn't take that. */
	}
    }
    nameArrayTop = -1;
    TR_DEBUG1 (EXPR_TABLE, BIT_1, 0, "      ev_ExprTableData::~ev_ExprTableData(): this=%08x", this);
};				       /* ~ev_ExprTableData () */


/*-------------------------------------------
        AddUnresolvedReference()
  -------------------------------------------*/
boolean ev_ExprTableData::
AddUnresolvedReference (const Expr * expr_ptr)
{
    TR_DEBUG2 (EXPR_TABLE, BIT_2, 0, "Enter ev_ExprTableData::AddUnresolvedReference(%s): this=%08x", expr_ptr -> Id (), this);
    boolean rval = FALSE;
    EV_ASSERT3 (!IsResolved (), "ev_ExprTableData::AddUnresolvedReference(%s)\nThe expression has already been resolved!\n"
		"Can't add more unresolved references!\nthis=%08x, Name=%s", expr_ptr -> Id (), this, GetName ());
    if ((expr_ptr != NULL) && (!IsResolved ())) {
	EV_ASSERT3 (!IsArray (), "ev_ExprTableData::AddUnresolvedReference(%s)\n"
		    "Adding an expression, whereas this name as already be defined as an array!\nthis=%08x, Name=%s",
		    expr_ptr -> Id (), this, GetName ());
	int where = ExprRef.FindEmpty ();
	ExprRef[where] = *expr_ptr;
	rval = TRUE;
    }
    TR_DEBUG3 (EXPR_TABLE, BIT_2, 0, "Exit  ev_ExprTableData::AddUnresolvedReference(%s)=%s: this=%08x", expr_ptr -> Id (), BooleanName (rval), this);
    return rval;
};				       /* AddUnresolvedReference() */

/*-------------------------------------------
        IsResolved()
  -------------------------------------------*/
boolean ev_ExprTableData::
IsResolved ()
const
{
    return StatusFlags.IsBitSet (ExprNameStatus::Resolved);
};				       /* IsResolved() */

/*-------------------------------------------
        IsArray()
  -------------------------------------------*/
boolean ev_ExprTableData::
IsArray ()
const
{
    return StatusFlags.IsBitSet (ExprNameStatus::IsArray);
};				       /* IsArray() */


/*-------------------------------------------
        DuplicateName Status
  -------------------------------------------*/
boolean ev_ExprTableData::IsDuplicateName() const
{
  return StatusFlags.IsBitSet(ExprNameStatus::IsDuplicateName);
}

void ev_ExprTableData::SetIsDuplicateName(boolean value)
{
  if (value)
    StatusFlags.SetBit(ExprNameStatus::IsDuplicateName);
  else
    StatusFlags.ResetBit(ExprNameStatus::IsDuplicateName);
}

boolean ev_ExprTableData::DuplicateErrorIssued() const
{
  return StatusFlags.IsBitSet(ExprNameStatus::DuplicateErrorIssued);
}

void ev_ExprTableData::SetDuplicateErrorIssued(boolean value)
{
  if (value)
    StatusFlags.SetBit(ExprNameStatus::DuplicateErrorIssued);
  else
    StatusFlags.ResetBit(ExprNameStatus::DuplicateErrorIssued);
}


/*-------------------------------------------
        HasAlias()
  -------------------------------------------*/
boolean ev_ExprTableData::
HasAlias ()
const
{
    return NextExpr.IsValid ();
};				       /* HasAlias() */

/*-------------------------------------------
       SetNextExprId()
  -------------------------------------------*/
void ev_ExprTableData::
SetNextExprId (const ExprId & other)
{
    NextExpr = other;
};				       /* SetNextExprId() */

/*-------------------------------------------
       NextExprId()
  -------------------------------------------*/
const ExprId & ev_ExprTableData::
NextExprId ()
const
{
    return NextExpr;

};				       /* NextExprId() */

/*-------------------------------------------
        ResolveTo()
  -------------------------------------------*/
boolean ev_ExprTableData::
ResolveTo (const Expr * expr_ptr)
{
    TR_DEBUG2 (EXPR_TABLE, BIT_4, 0, "Enter ev_ExprTableData::ResolveTo(%s): this=%08x", expr_ptr -> Id (), this);
    boolean rval = TRUE;
    if ((expr_ptr != NULL) && (!IsResolved ())) {
	EV_ASSERT3 (!IsArray (), "ev_ExprTableData::ResolveTo(%s)\nName has previously been defined as an array.\n"
		    "Now attempting to resolve to an expression!\nthis=%08x Name=%s", expr_ptr -> Id (), this, GetName ());
	StatusFlags.SetBit (ExprNameStatus::Resolved);
	ExprRef.Skootch (0);
	ExprRef[0] = *expr_ptr;
	int max_index = ExprRef.LargestDefined ();
	for (int index = 1; index <= max_index; index++) {
	    /* This loop nexpr_ptr to start at 1, because of the assignment above.  The reason that
	       the above assignment was made, was so that when the below expressions try to
	       resolve, their lookup won't fail. */
	    ExprRef[index] -> ResolveExpression ();
	    ExprRef[index].SetNull(); 
	}
	ExprRef.Compress ();
    }
    TR_DEBUG3 (EXPR_TABLE, BIT_4, 0, "Exit  ev_ExprTableData::ResolveTo(%s)=%s: this=%08x", expr_ptr -> Id (), BooleanName (rval), this);
    return rval;
};				       /* ResolveTo() */

/*-------------------------------------------
        ResolveTo()
  -------------------------------------------*/
boolean ev_ExprTableData::
ResolveTo (const ev_ArrayOfExpr * expr_array_ptr)
{
    TR_DEBUG2 (EXPR_TABLE, BIT_4, 0, "Enter ev_ExprTableData::ResolveTo(%08x): this=%08x", expr_array_ptr, this);
    boolean rval = TRUE;
    if ((expr_array_ptr != NULL) && (!IsResolved ())) {
	EV_ASSERT4 (IsArray () || (ExprRef.LargestDefined () == -1),
	 "ev_ExprTableData::ResolveTo(%08x)\nName has previously been defined as an expression.\n"
	   "Now attempting to resolve to an array!\nthis=%08x Name=%s, ExprRef.LargestDefined=%d",
		    expr_array_ptr, this, GetName (), ExprRef.LargestDefined ());
	StatusFlags.SetBit (ExprNameStatus::Resolved);
	StatusFlags.SetBit (ExprNameStatus::IsArray);
	ExprRef.Skootch (0);
	ExprRef[0] = ExprPtr(*expr_array_ptr);
	int max_index = ExprRef.LargestDefined ();
	for (int index = 1; index <= max_index; index++) {
	    /* This loop nexpr_ptr to start at 1, because of the assignment above.  The reason that
	       the above assignment was made, was so that when the below expressions try to
	       resolve, their lookup won't fail. */
	    ExprRef[index] -> ResolveExpression ();
	    ExprRef[index].SetNull(); 
	}
	ExprRef.Compress ();
    }
    TR_DEBUG3 (EXPR_TABLE, BIT_4, 0, "Exit  ev_ExprTableData::ResolveTo(%08x)=%s: this=%08x", expr_array_ptr, BooleanName (rval), this);
    return rval;
}

/*-------------------------------------------
        SetName()
  -------------------------------------------*/
void ev_ExprTableData::
SetName (const SharedString & field1)
{
    TR_DEBUG2 (EXPR_TABLE, BIT_5, 0, "      ev_ExprTableData::SetName(%s): this=%08x", field1.Id (), this);
    NameArray[0] = field1;
    //if(nameArrayTop < 0) nameArrayTop = 0;
}

/*-------------------------------------------
        SetName()
  -------------------------------------------*/
void ev_ExprTableData::
SetName (const SharedString & field1, const SharedString & field2)
{
    TR_DEBUG3 (EXPR_TABLE, BIT_5, 0, "      ev_ExprTableData::SetName(%s,%s): this=%08x", field1.Id (), field2.Id (), this);
    NameArray[1] = field2;
    SetName (field1);
    //if(nameArrayTop < 1) nameArrayTop = 1;
}

/*-------------------------------------------
        SetName()
  -------------------------------------------*/
void ev_ExprTableData::
SetName (const SharedString & field1, const SharedString & field2, const SharedString & field3)
{
    TR_DEBUG4 (EXPR_TABLE, BIT_5, 0, "      ev_ExprTableData::SetName(%s,%s,%s): this=%08x", field1.Id (), field2.Id (), field3.Id (), this);
    NameArray[2] = field3;	       /* Access the highest element first (to minimize resizings) */
    SetName (field1, field2);
    //if(nameArrayTop < 2) nameArrayTop = 2;
}

/*-------------------------------------------
        SetName()
  -------------------------------------------*/
void ev_ExprTableData::
SetName (const SharedString & field1, const SharedString & field2, const SharedString & field3, const SharedString & field4)
{
    TR_DEBUG5 (EXPR_TABLE, BIT_5, 0, "      ev_ExprTableData::SetName(%s,%s,%s,%s): this=%08x", field1.Id (), field2.Id (), field3.Id (), field4.Id (), this);
    NameArray[3] = field4;	       /* Access the highest element first (to minimize resizings) */
    SetName (field1, field2, field3);
    //if(nameArrayTop < 3) nameArrayTop = 3;
}

/*-------------------------------------------
        SetName()
  -------------------------------------------*/
void ev_ExprTableData::
SetName (const SharedString & field1, const SharedString & field2, const SharedString & field3, const SharedString & field4, const SharedString & field5)
{
    TR_DEBUG6 (EXPR_TABLE, BIT_5, 0, "      ev_ExprTableData::SetName(%s,%s,%s,%s,%s): this=%08x", field1.Id (), field2.Id (), field3.Id (), field4.Id (), field5.Id (), this);
    NameArray[4] = field5;	       /* Access the highest element first (to minimize resizings) */
    SetName (field1, field2, field3, field4);
    //if(nameArrayTop < 4) nameArrayTop = 4;
}

/*-------------------------------------------
        Matches()
  -------------------------------------------*/
boolean ev_ExprTableData::Matches(const ev_ExprTableData &other)
{
  int max_index = NameArray.LargestDefined();
  if (max_index != other.NameArray.LargestDefined())
    return FALSE;
  
  for (int index = 0; index <= max_index; index++) {
    if (!NameArray[index].Cmp(other.NameArray[index]))
      return FALSE;
  }

  return TRUE;
}


/*-------------------------------------------
        Matches()
  -------------------------------------------*/
boolean ev_ExprTableData::
Matches (const SharedString & field1, const SharedString & field2, const SharedString & field3, const SharedString & field4, const SharedString & field5)
{
    boolean return_value = boolean (NameArray[0].Cmp (field1) && NameArray[1].Cmp (field2) && NameArray[2].Cmp (field3));
    TR_DEBUG7 (EXPR_TABLE, BIT_6, 0, "      ev_ExprTableData::Matches(%s,%s,%s,%s,%s)=%s: this=%08x", field1.Id (), field2.Id (), field3.Id (), field4.Id (), field5.Id (), BooleanName (return_value), this);
    return return_value;
}

/*-------------------------------------------
        GetExpr()
  -------------------------------------------*/
Expr *ev_ExprTableData::
GetExpr (int which)
const
{
    // LTXun19795,diana - Expression parse needs to call this before it knows if we have
    // an array of expressions or an EXPR_ARRAY. So remove this assert and simply
    // return null if this is an array.
    //  EV_ASSERT3 (!IsArray (), "ev_ExprTableData::GetExpr(%d) Name is an array, but "
    // Note that I made this change when trying to get expressions containing
    // ev_arrayOfExpr references to work for some TestProgData. In the end, I did not
    // use that as the TestProgData solution, but I decided to leave this fix so that
    // ev_ArrayOfExpr references would work again if we ever need them in the future.
    if (IsArray ())
      return NULL;
  
    if (which < 0)
	return NULL;
    if (which > ExprRef.LargestDefined ())
	return NULL;
    return ExprRef[which].dref ();
};				       /* GetExpr() */


/*-------------------------------------------
        GetExprArray()
  -------------------------------------------*/
ev_ArrayOfExpr *ev_ExprTableData::
GetExprArray ()
const
{
    // LTXun19795,diana - remove assert and simply return null if this is not an array.
    // See detailed comments above in ev_ExprTableData::GetExpr.
    //  EV_ASSERT2 (IsArray (), "ev_ExprTableData::GetExprArray() Name is an expression,"
    //     "but trying to get an array!\nthis=%08x, Name=%s", this, GetName ());
    if (!IsArray ())
      return NULL;

    return (ev_ArrayOfExpr *) ExprRef[0].dref ();
};				       /* GetExprArray() */

/*-------------------------------------------
        GetName()
  -------------------------------------------*/
const char *ev_ExprTableData::
GetName ()
const
{
    static EV_String buffer(MaxNameLength);
    buffer.replace(0, '\0');
    int max_index = NameArray.LargestDefined ();
    for (int index = 0; index <= max_index; index++) {
	const char *sub_name = NameArray[index].GetFullString ();
	if (index > 0)
	    buffer.concat(".");
	buffer.concat(sub_name);
    }				       /* for index */
    return EV_Buffer::Submit (buffer.getString());
};				       /* GetName() */

/*-------------------------------------------
        GetNameFast()
  -------------------------------------------*/
const char *ev_ExprTableData::
GetNameFast ()
const
{
    // diana, spr99182, 7/2005 - in this spr we are attempting to remove name size
    // restrictions wherever we can in the low level code. To achieve this I am
    // replacing all fixed size string buffers in this ExprTable code with EV_Strings
    // presized to MaxNameLength, but then it will resize as needed for longer names.
    //
    // Note that this GetNameFast method was faster than its counterpart, GetName,
    // for two reasons. First GetName copies the name twice, once to its
    // internal buffer while constructing the full name, and then another copy is
    // done by EV_Buffer::Submit. This code uses its own circular buffer and avoids
    // the second copy. It also did all the name copies manually, avoiding calls to
    // strcat which would have to walk the string on every call to find the end.
    // I am not going to do the latter because EV_String's version of concat also
    // knows where its string ends. It does have a little more overhead than the
    // original code that was here but I am willing to live with that for now.
    
    const int BufSize = 4;	       /* Must be a power of 2 */
    static EV_String buffer_array[BufSize];
    static int buf_index = 0;
    static int buf_init_done = 0;

    if (!buf_init_done) {
      buf_init_done = 1;
      for (int i = 0; i < BufSize; i++)
        buffer_array[i].presize(MaxNameLength);
    }

    buf_index = (buf_index + 1) & (BufSize - 1);
    EV_String &buffer = buffer_array[buf_index];
    buffer.replace(0, '\0');
    
    int max_index = NameArray.LargestDefined ();
    for (int index = 0; index <= max_index; index++) {
      const char *sub_name = NameArray[index].GetFullString ();
      if (index > 0)
        buffer.concat(".");
      buffer.concat(sub_name);
    }

    return buffer.getString();
};				       /* GetName() */
/*-------------------------------------------
        GetMaxContainedTransactionCount()
  -------------------------------------------*/
TransCounter64 ev_ExprTableData::
GetMaxContainedTransactionCount ()
const
{
    TransCounter64 max_count(0);
    int max_index = NameArray.LargestDefined ();
    for (int index = 0; index <= max_index; index++) {
	TransCounter64 trans_count( NameArray[index].GetTransactionCount () );
	if (trans_count > max_count)
	    max_count = trans_count;
    }
    return max_count;
};				       /* GetMaxContainedTransactionCount() */

/*-------------------------------------------
        DebugDump()
  -------------------------------------------*/
void ev_ExprTableData::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sDump of ev_ExprTableData @ %s\tName=%s\n", EV_NS(Indent (indent)), EV_NS(to_cmd_line ()), EV_NS(GetName ()));
    fprintf (fout, "%sNextExprId=%3d\tStatusFlags=%s, NameArray.LargestDefined=%d, ExprRef.LargestDefined=%d\n",
        EV_NS(Indent (indent + 1)), int (NextExprId ()), EV_NS(StatusFlags.Print ()), NameArray.LargestDefined (), ExprRef.LargestDefined ());
    if (IsResolved ()) {
        if (IsArray ())
            fprintf (fout, "%sResolved Array=%0*tx %s\n", EV_NS(Indent (indent + 1)), int(sizeof(uintptr_t)<<1), (uintptr_t)GetExprArray (), EV_NS(GetExprArray () -> to_cmd_line ())); // 32_to_64_porting
        else
            fprintf (fout, "%sResolved Expression=%s\n", EV_NS(Indent (indent + 1)), EV_NS(GetExpr () -> Id ()));
    }
    else {			       /* else not resolved */
        fprintf (fout, "%sUnresolved: %s\n",  EV_NS(Indent (indent + 1)), EV_NS(IsArray () ? "Array" : "Expression"));
        int max_index = ExprRef.LargestDefined ();
        for (int index = 0; index <= max_index; index++)
            fprintf (fout, "%sExpr[%d]=%s\n", EV_NS(Indent (indent + 2)), index, EV_NS(GetExpr (index) -> Id ()));
    }			       /* if IsResolved() else */
};				       /* DebugDump() */

/*********************************************************************************************************
				Sorting stuff
 *********************************************************************************************************/
// diana, spr99182 - create this simple buffer class to replace fixed size string
// buffer used during sorting and eliminate fixed length name restriction
class NameBuffer {
private:
  EV_String *buffer;
  int buffSize;
  int numEntries;
  
public:
  NameBuffer() : buffer(NULL), buffSize(0), numEntries(0) {}
  ~NameBuffer() { if (buffer != NULL) delete [] buffer; }
  
  // 1) Resizes buffer if it is not at least as large as the given size
  // 2) Resets numEntries to 0
  void Reset(int size)
  {
    if (buffSize < size) {
      delete [] buffer;
      buffer = new EV_String[size];
      buffSize = size;
      
      // presize all the strings to MaxStringLen - each will independently resize
      // itself if needed when new names are copied in
      for (int i = 0; i < buffSize; i++) buffer[i].presize(MaxNameLength);
    }
    else {
      for (int i = 0; i < buffSize; i++) buffer[i].replace(0, '\0');
    }
    numEntries = 0;
  }
      
  void AddName(const char *name)
  {
    // the only user of this class, ev_ExprTable::Sort, always resets the size to be
    // as big as needed - so for now don't do anything if the buffer is not big enough
    if (numEntries < buffSize) {
      if (name == NULL)
        buffer[numEntries++].replace(0, '\0');
      else
        buffer[numEntries++].copy(name);
    }
  }

  int compare(int index1, int index2)
  { return strcmp(buffer[index1].getString(), buffer[index2].getString()); }
};

static NameBuffer name_buffer;


/*-------------------------------------------
        QSortExprTableCompare()
  -------------------------------------------*/
extern "C"
{
  static int QSortExprTableCompare (const void *Arg1, const void *Arg2)
    { return name_buffer.compare(*(const int *) Arg1, *(const int *) Arg2); }
}

/*-------------------------------------------
        Sort()
  -------------------------------------------*/
void ev_ExprTable::
Sort ()
 /* Doesn't sort the DataTable - but rather an array of integer indices into the DataTable
    (SortIndices). Sort by doing string comparisons on the names in the DataTable. For efficiency -
    copy the names from the DataTable into an array of strings (otherwise the GetName() function on
    the DataTable would be called many many times - and it must recreate the string each time). */
{
    int max_data_table_index = dataTableSize; //DataTable.LargestDefined ();
    if (max_data_table_index >= 0)
			// There are elements to sort.
    {
	(void) SortIndices[max_data_table_index];	/* Presize the array */
	int *sort_indices = SortIndices.GetArray ();	/* An array of integer indices into the
							DataTable. This array is what is to be
							sorted. */
				      /* allocate a memory buffer to hold all the string names - basically a "cache" of the strings
				      from the DataTable. */

	name_buffer.Reset(max_data_table_index + 1);

	int sort_index = 0;
	int index = 0;
	for (index = 0; index <= max_data_table_index; index++) {
	    ev_ExprTableData *ptr = DataTable[index].dref ();

	    if (ptr) {
              name_buffer.AddName(ptr -> GetNameFast ());
              sort_indices[sort_index++] = index;
	    }
	    else
              // AddName handles null strings
              name_buffer.AddName(NULL);
	}

	/* clear out the remainder of the sort_indices array */
	for (index = sort_index; index < SortIndices.GetSize (); index++)
	    sort_indices[index]	= -1;

        /* Do the Sort */
	qsort (sort_indices, sort_index, sizeof (int), QSortExprTableCompare);

	SortedTransactionCount = EV_CURTP -> GetSharedStringTransactionCount ();

        // Check for duplicate names
        // The flag for each entry is cleared first, then set if a duplicate is found
        ev_ExprTableData *prevPtr = NULL;
        if (sort_indices[0] >= 0)
          prevPtr = DataTable[sort_indices[0]].dref();
        if (prevPtr) {
          prevPtr->SetIsDuplicateName(FALSE);
          prevPtr->SetDuplicateErrorIssued(FALSE);
        }
        for (index = 1; index <= max_data_table_index; index++) {
          sort_index = sort_indices[index];
          if (sort_index >= 0) {
            ev_ExprTableData *ptr = DataTable[sort_index].dref();
            if (ptr) {
              ptr->SetIsDuplicateName(FALSE);
              ptr->SetDuplicateErrorIssued(FALSE);
              if (prevPtr) {
                if (prevPtr->Matches(*ptr)) {
                  prevPtr->SetIsDuplicateName(TRUE);
                  ptr->SetIsDuplicateName(TRUE);
                }
              }
              prevPtr = ptr;
            }
          }
        }

    }
}				       /* Sort() */


#if UPDATE_ANCESTORS_EXPRS

/*-------------------------------------------
        PutName()
  -------------------------------------------*/
void ev_ExprTableData::PutName(char *buff)
{
        char s[MaxNameLength];
        int i = 0;
        int j = 0;
        int k = 0;
        while (buff[i] != '\0') {
                if (buff[i] != '.')
                        s[j++] = buff[i];
                else {
                        s[j] = '\0';
                        NameArray[k++] = SharedString(s);
                        j = 0;
                }
                i++;
        }
        s[j] = '\0';
        NameArray[k] = SharedString(s);
	//if(nameArrayTop < k) nameArrayTop = k;
};
#endif

/*********************************************************************************************************
				class ev_ExprTable
 *********************************************************************************************************/
/*-------------------------------------------
        ev_ExprTable()
  -------------------------------------------*/
ev_ExprTable::
ev_ExprTable (BaseSymbol * parent)
  : BaseSharedObject (),
    Parent (*parent),
    DataTable (BASE_SHARED_SHMINFO,128,64),
    //ForwardReferences(BASE_SHARED_SHMINFO,50),
    ForwardReferences(BASE_SHARED_SHMINFO),
    MaxForwardReferenceIndex(0),
    SortIndices(BASE_SHARED_SHMINFO, -1,128,64), 
    SortedTransactionCount (0),
    dataTableSize(0),
    RecycleIndices(BASE_SHARED_SHMINFO, -1,128,64),
    RecycleIndexMax(-1)
{
    TR_DEBUG2 (EXPR_TABLE, BIT_10, 0, "      ev_ExprTable::ev_ExprTable(%s): this=%08x", parent -> GetFullName (), this);
    EV_ASSERT1 (parent != NULL, "ev_ExprTable::ev_ExprTable(%08x): Can't have a NULL parent!", parent);
}

/*-------------------------------------------
        ~ev_ExprTable()
  -------------------------------------------*/
ev_ExprTable::
~ ev_ExprTable ()
{
    int max_index = dataTableSize; //DataTable.LargestDefined ();
    for (int index = 0; index <= max_index; index++)
	delete DataTable[index].dref ();
    TR_DEBUG1 (EXPR_TABLE, BIT_10, 0, "      ev_ExprTable::~ev_ExprTable(): this=%08x", this);
}

int ev_ExprTable::
GetNextTableIndex()
{
    int rval = -1;

    // first check the reuse indices
    if (RecycleIndexMax >= 0)
    {
        rval = RecycleIndices[RecycleIndexMax--];
    }
    else
    {
        rval = ++dataTableSize;
    }
    return rval;
}

void ev_ExprTable::
FreeTableIndex(int index)
{
    RecycleIndices[++RecycleIndexMax] = index;
	DataTable[index].SetNull();
}

/*-------------------------------------------
        Install()
  -------------------------------------------*/
ExprId ev_ExprTable::
Install (const Expr * expr_ptr,
	 const SharedString * field1,
	 const SharedString * field2,
	 const SharedString * field3,
	 const SharedString * field4,
	 const SharedString * field5)
{
    TR_DEBUG7 (EXPR_TABLE, BIT_11, 0, "Enter ev_ExprTable::Install(%s,%s,%s,%s,%s,%s): this=%08x",
	       expr_ptr -> Id (), field1 -> Id (), field2 -> Id (), field3 -> Id (), field4 -> Id (), field5 -> Id (), this);
    ExprId rval = InstallInternal (expr_ptr, NULL, ExprId (), field1, field2, field3, field4, field5);
    TR_DEBUG8 (EXPR_TABLE, BIT_11, 0, "Exit  ev_ExprTable::Install(%s,%s,%s,%s,%s,%s)=%d: this=%08x",
	  expr_ptr -> Id (), field1 -> Id (), field2 -> Id (), field3 -> Id (), field4 -> Id (), field5 -> Id (), int (rval), this);
    return rval;
}


/*-------------------------------------------
        Install()
  -------------------------------------------*/
ExprId ev_ExprTable::
Install (const Expr * expr_ptr,
	 const ExprId & expr_id,
	 const SharedString * field1,
	 const SharedString * field2,
	 const SharedString * field3,
	 const SharedString * field4,
	 const SharedString * field5)
{
    TR_DEBUG8 (EXPR_TABLE, BIT_11, 0, "Enter ev_ExprTable::Install(%s,%d,%s,%s,%s,%s,%s): this=%08x",
       expr_ptr -> Id (), int (expr_id), field1 -> Id (), field2 -> Id (), field3 -> Id (), field4 -> Id (), field5 -> Id (), this);
    ExprId rval = InstallInternal (expr_ptr, NULL, expr_id, field1, field2, field3, field4, field5);
    TR_DEBUG9 (EXPR_TABLE, BIT_11, 0, "Exit  ev_ExprTable::Install(%s,%d,%s,%s,%s,%s,%s)=%d: this=%08x",
	       expr_ptr -> Id (), int (expr_id), field1 -> Id (), field2 -> Id (), field3 -> Id (), field4 -> Id (), field5 -> Id (), int (rval), this);
    return rval;
}

/*-------------------------------------------
        Install()
  -------------------------------------------*/
ExprId ev_ExprTable::
Install (const ev_ArrayOfExpr * expr_array_ptr,
	 const SharedString * field1,
	 const SharedString * field2,
	 const SharedString * field3,
	 const SharedString * field4,
	 const SharedString * field5)
{
    TR_DEBUG7 (EXPR_TABLE, BIT_11, 0, "Enter ev_ExprTable::Install(%08x,%s,%s,%s,%s,%s): this=%08x",
	       expr_array_ptr, field1 -> Id (), field2 -> Id (), field3 -> Id (), field4 -> Id (), field5 -> Id (), this);
    ExprId rval = InstallInternal (NULL, expr_array_ptr, ExprId (), field1, field2, field3, field4, field5);
    TR_DEBUG8 (EXPR_TABLE, BIT_11, 0, "Exit  ev_ExprTable::Install(%08x,%s,%s,%s,%s,%s)=%d: this=%08x",
    expr_array_ptr -> Id (), field1 -> Id (), field2 -> Id (), field3 -> Id (), field4 -> Id (), field5 -> Id (), int (rval), this);
    return rval;
};				       /* Install() */


/*-------------------------------------------
        InstallInternal()
  -------------------------------------------*/
ExprId ev_ExprTable::
InstallInternal (const Expr * expr_ptr,
		 const ev_ArrayOfExpr * array_ptr,
		 const ExprId & expr_id,
		 const SharedString * field1,
		 const SharedString * field2,
		 const SharedString * field3,
		 const SharedString * field4,
		 const SharedString * field5)
{
    TR_DEBUG9 (EXPR_TABLE, BIT_11, 0, "Enter ev_ExprTable::InstallInternal(%s,%08x,%d,%s,%s,%s,%s,%s): this=%08x",
	       expr_ptr -> Id (), array_ptr, int (expr_id), field1 -> Id (), field2 -> Id (), field3 -> Id (), field4 -> Id (), field5 -> Id (), this);
    EV_ASSERT2 ((expr_ptr != NULL) || (array_ptr != NULL),
		"ev_ExprTable::InstallInternal(%08x,%08x) Both expr_ptr and array_ptr arguments are NULL!\nExactly one must be NULL!",
		expr_ptr, array_ptr);
    EV_ASSERT2 ((expr_ptr == NULL) || (array_ptr == NULL),
		"ev_ExprTable::InstallInternal(%08x,%08x) Neither expr_ptr nor array_ptr arguments are NULL!\nExactly one must be NULL!", expr_ptr, array_ptr);

    ExprId rval;
    if (USE_EXPR_TABLE) {	       /* Temporarily disabled for Debugging */
	SharedString s1(FALSE);
	SharedString s2(FALSE);
	SharedString s3(FALSE);
	SharedString s4(FALSE);
	SharedString s5(FALSE);
	if (field1)
	    s1 = *field1;
	if (field2)
	    s2 = *field2;
	if (field3)
	    s3 = *field3;
	if (field4)
	    s4 = *field4;
	if (field5)
	    s5 = *field5;

	/* First - walk through the DataTable and see if there is already an entry for this name. */
    rval = GetNextTableIndex();
    ev_ExprTableData *new_data_ptr = new(BASE_SHARED_SHMINFO) ev_ExprTableData;
    DataTable[rval] = *new_data_ptr;
    SortedTransactionCount.Reset();/* Marks the sorting invalid. */
    new_data_ptr -> SetName (s1, s2, s3, s4, s5);
    if (expr_ptr)
    new_data_ptr -> ResolveTo (expr_ptr);
    if (array_ptr)
    new_data_ptr -> ResolveTo (array_ptr);

    if (expr_id.IsValid ()) {  /* Want to add the newly created entry (rval) an alias for
                        this existing one (expr_id). Do this with the NextExprId
                        field in the ev_ExprTableData. These NextExprId acts as
                        pointers into this ev_ExprTable. We keep the list
                        circular (if you following the chain long enough you'll
                        go through all the alias and get back to your starting
                        point. Can have two conditions. If expr_id does not yet
                        have an alias, then we will create a short 2 entry loop
                        (rval and expr_id). If there already is a loop, then we
                        just need to add rval in someplace. */

    ev_ExprTableData *existing_ptr = DataTable[int (expr_id)].dref ();
    if (existing_ptr -> HasAlias ()) {
        new_data_ptr -> SetNextExprId (existing_ptr -> NextExprId ());
        existing_ptr -> SetNextExprId (rval);
    }
    else {		       /* Does not yet have an alias */
        existing_ptr -> SetNextExprId (rval);
        new_data_ptr -> SetNextExprId (expr_id);
    }		       /* if HasAlias() else */

    }			       /* if expr_id.IsValid() */

    }				       /* if TR_DEBUG */
    TR_DEBUG10 (EXPR_TABLE, BIT_11, 0, "Exit  ev_ExprTable::InstallInternal(%s,%08x,%d,%s,%s,%s,%s,%s)=%d: this=%08x",
	       expr_ptr -> Id (), array_ptr, int (expr_id),
	       field1 -> Id (), field2 -> Id (), field3 -> Id (), field4 -> Id (), field5 -> Id (), int (rval), this);
    return rval;
};				       /* ev_ExprTable::InstallInternal() */

/*-------------------------------------------
        Uninstall()
  -------------------------------------------*/
 /* Remove the identified ExprId from the ExprTableData. Must remove it from the circular list of
    NextIds: If its NextId is not empty, then must walk the circular list, and find the element
    that points to the one being deleted - then adjust its NextId to point to skip over the one
    being deleted. Special case if the list goes from 2 to 1 (don't want the other one to point to
    itself) */
 /* DVO - 5/25/93 - there are way too many EV_ASSERTs here. I just put them in to be defensive -
    since I'm coding this so close to R2.0. A lot of them should be taken out after a couple of
    months if there hasn't been any problems. */
ExprId ev_ExprTable::
Uninstall (ExprId & uninstall_id, boolean do_all)
{
    TR_DEBUG3 (EXPR_TABLE, BIT_13, 0, "      ev_ExprTable::Uninstall(%d,%s) (%s)", int (uninstall_id), BooleanName (do_all), Id ());

    // Return the id of the entry previous to the one being uninstalled.
    ExprId prev_id;

    if (uninstall_id.IsValid ()) {
	ev_ExprTableData *dt_ptr = DataTable[uninstall_id].dref ();
	EV_ASSERT4 (dt_ptr, "ev_ExprTable::Uninstall(%d,%s): DataTable[%d] is NULL! (%s)", int (uninstall_id), BooleanName (do_all), int (uninstall_id), Id ());

	ExprId next_id = dt_ptr -> NextExprId ();	/* The next_id from the uninstall_id's
							   perspective. */
	if (next_id.IsValid ()) {
	    if (do_all) {
		while (next_id != uninstall_id) {
		    EV_ASSERT3 (next_id.IsValid (), "ev_ExprTable::Uninstall(%d,%s): Invalid next_id! (%s)",
				int (uninstall_id), BooleanName (do_all), Id ());

		    ev_ExprTableData *next_ptr = DataTable[next_id].dref ();
		    EV_ASSERT4 (next_ptr, "ev_ExprTable::Uninstall(%d,%s): Invalid DataTable[%d] (%s)",
				int (uninstall_id), BooleanName (do_all), int (next_id), Id ());
		    prev_id = next_id;
		    next_id = next_ptr -> NextExprId ();
		    delete next_ptr;

            FreeTableIndex(prev_id);
		    SortedTransactionCount.Reset();	/* Mark the sort invalid. */
		}
                prev_id = ExprId(); // reset this so an invalid id gets returned
	    }

	    else {		       /* else do_all! */
		/* Walk through the circular list - look for the "end" (where the Data's NextId
		   points back to the original uninstall_id). */

		ExprId loop_id = next_id;	/* The id to look at this time through the loop to
						   see if it matches with uninstall_id */
		prev_id = uninstall_id;         /* The id that contains loop_id as its NextId. */
		int loop_count = 0;
		while (1) {
		    EV_ASSERT4 (prev_id.IsValid (), "ev_ExprTable::Uninstall(%d,%s): Invalid prev_id (loop=%d) (%s)",
				int (uninstall_id), BooleanName (do_all), loop_count, Id ());
		    EV_ASSERT4 (loop_id.IsValid (), "ev_ExprTable::Uninstall(%d,%s): Invalid next id (loop=%d) (%s)",
				int (uninstall_id), BooleanName (do_all), loop_count, Id ());
		    if (loop_id == uninstall_id) {	/* found end of circular list (element that
							points to the one being
							Uninstalled) */
			ev_ExprTableData *prev_ptr = DataTable[prev_id].dref ();	/* Pointer to the Data
											   indicated by prev_id. */
			EV_ASSERT5 (prev_ptr, "ev_ExprTable::Uninstall(%d,%s): DataTable[%d] is NULL! (loop=%d) (%s)",
				    int (uninstall_id), BooleanName (do_all), int (prev_id), loop_count, Id ());
			if (prev_id == next_id) {	/* This is the only other element in this
							   list. */
			    prev_ptr -> SetNextExprId (ExprId ());
			    break;
			}
			else {
			    prev_ptr -> SetNextExprId (next_id);
			    break;
			}
		    }		       /* if loop_id */
		    prev_id = loop_id;
		    
		    ev_ExprTableData *loop_ptr = DataTable[loop_id].dref ();
		    EV_ASSERT5 (loop_ptr != NULL, "ev_ExprTable::Uninstall(%d,%s): next pointer to NULL table data (id=%d, loop=%d) (%s)",
		      int (uninstall_id), BooleanName (do_all), int (loop_id), loop_count, Id ());
		    loop_id = loop_ptr -> NextExprId ();
		    loop_count++;
		    EV_ASSERT3 (loop_count < 100 /* arbitrary */ , "ev_ExprTable::Uninstall(%d,%s): Circular chain - infinite loop! (%s)",
				int (uninstall_id), BooleanName (do_all), Id ());
		}		       /* while */
	    }			       /* if do_all - else */
	}			       /* if next_id.IsValid () */
	delete dt_ptr;

    FreeTableIndex(uninstall_id);
	SortedTransactionCount.Reset();    /* Mark the sort invalid. */
	uninstall_id = ExprId ();          /* Set it invalid */
	SortedTransactionCount.Reset();    /* Marks the sorting invalid. */
    }				       /* if uninstall_id.IsValid() */

    return prev_id;
}				       /* Uninstall() */

/*-------------------------------------------
        Lookup()
  -------------------------------------------*/
Expr *ev_ExprTable::
Lookup (const Expr * expr_ptr, const char *string1, const char *string2, const char *string3,
	const char *string4, const char *string5, bool issueAmbiguousError)
{
  // D. Snitily, 11/99, LTXun07942: This function use to have args that were
  // SharedStrings instead of char*. Then the Lookup function below had the char*
  // args, and created local SharedStrings from these char* which it used to call
  // this function. But this function was then just accessing the char* in the
  // SharedStrings it was passed. So for every call to Lookup that passed in char*
  // the overhead of creating/deleting the temporary SharedStrings was being incurred
  // needlessly. So I made this function take char* args and just use them
  // directly. Then the version that takes SharedString args can call this one by
  // simply accessing their char*'s and no temporary objects need to be constructed.
  // Note that BaseSymbol::ExprLookup calls this Lookup with char* args so this made
  // a significant improvement on our lookup times.
  
    TR_DEBUG7 (EXPR_TABLE, BIT_13, 0, "Enter ev_ExprTable::Lookup(%s,%s,%s,%s,%s,%s): this=%08x",
	       expr_ptr -> Id (), EV_NS(string1), EV_NS(string2), EV_NS(string3), EV_NS(string4), EV_NS(string5), this);
    if (!SortValid ())
	Sort ();

    EV_String bufferStr(MaxNameLength);
    if (string1) {
	bufferStr.copy(string1);
	if (string2) {
	    bufferStr.concat (".");
	    bufferStr.concat (string2);
	    if (string3) {
		bufferStr.concat (".");
		bufferStr.concat (string3);
		if (string4) {
		    bufferStr.concat (".");
		    bufferStr.concat (string4);
		    if (string5) {
			bufferStr.concat (".");
			bufferStr.concat (string5);
		    }		       /* if string5 */
		}		       /* if string4 */
	    }			       /* if string3 */
	}			       /* if string2 */
    }				       /* if string1 */

    const char *buffer = bufferStr.getSafeString();
    
    if (TR_DEBUG (EXPR_TABLE, BIT_15, 0)) {
	int max_sort_index = SortIndices.LargestDefined ();
	for (int sort_index = 0; sort_index <= max_sort_index; sort_index++)
	    TR_DEBUG2 (EXPR_TABLE, BIT_14, 0, "\t%5d %s\n", sort_index, SortIndices[sort_index] >= 0 ? DataTable[SortIndices[sort_index]] -> GetName () : "");
    }


    Expr *rval		= NULL;
    boolean found_match	= FALSE;
    int min_index	= 0;
    int max_index	= dataTableSize; //DataTable.LargestDefined ();

    // if this environment variable is set then ambiguous expressions will be
    // issued as advisories instead of errors
    static Severity exprAmbiguousSeverity = 
      (getenv("AMBIGUOUS_EXPR_ADVISORY_ONLY") == NULL) ? ERR_EVERROR : ERR_ADVISORY;

    while ((max_index >= 0) && (SortIndices[max_index] == -1))
	max_index--;
    while (min_index <= max_index) {
	int index = (min_index + max_index) / 2;
	int table_index = SortIndices[index];

	int result = strcmp (buffer, DataTable[table_index] -> GetName ());
	TR_DEBUG7 (EXPR_TABLE, BIT_15, 0, "min_index=%d,max_index=%d,index=%d,table_index=%d strcmp(%s,%s)=%d\n",
		   min_index, max_index, index, table_index, buffer, DataTable[table_index] -> GetName (), result);

	if (result > 0)
	    min_index = index + 1;
	else if (result < 0)
	    max_index = index - 1;
	else
	     /* if (result == 0) */ {
	    if (DataTable[table_index] -> IsResolved ()) {
		rval = DataTable[table_index] -> GetExpr ();
                if (issueAmbiguousError  &&
                    DataTable[table_index]->IsDuplicateName() &&
                    !DataTable[table_index]->DuplicateErrorIssued()) {
                  EV_String errMsg;
                  errMsg.sprintf("The following expression name is ambiguous:\n%s%s%s",
                                 Parent->GetFullName(), ".", buffer);
                  tr_error_handler(exprAmbiguousSeverity, EXPR_TABLE, TR,
                                   "ERROR_1_STR", 0, __FILE__, __LINE__,
                                   errMsg.getString());
                  DataTable[table_index]->SetDuplicateErrorIssued(TRUE);
                }
            }
	    else if (expr_ptr)
		DataTable[table_index] -> AddUnresolvedReference (expr_ptr);
	    break;
	    }
    }				       /* while */

    TR_DEBUG8 (EXPR_TABLE, BIT_13, 0, "Exit  ev_ExprTable::Lookup(%s,%s,%s,%s,%s,%s)=%s: this=%08x",
	       expr_ptr -> Id (), string1, string2, string3, string4, string5, rval -> Id (), this);
    return rval;
};				       /* Lookup() */

/*-------------------------------------------
        ArrayLookup()
  -------------------------------------------*/
ev_ArrayOfExpr *ev_ExprTable::
ArrayLookup (const Expr * expr_ptr,
	     const SharedString & field1,
	     const SharedString & field2,
	     const SharedString & field3,
	     const SharedString & field4,
	     const SharedString & field5)
{
    TR_DEBUG7 (EXPR_TABLE, BIT_13, 0, "Enter ev_ExprTable::ArrayLookup(%s,%s,%s,%s,%s,%s): this=%08x", expr_ptr -> Id (), field1.Id (), field2.Id (), field3.Id (), field4.Id (), field5.Id (), this);
    ev_ArrayOfExpr *rval = NULL;
    //boolean found_match = FALSE;
    int max_index = dataTableSize; //DataTable.LargestDefined ();
    for (int index = 0; index <= max_index; index++) {
	ev_ExprTableData *data_ptr = DataTable[index].dref ();
	if (data_ptr != NULL) {
	    if (data_ptr -> Matches (field1, field2, field3, field4, field5)) {
		//found_match = TRUE;
		if (data_ptr -> IsResolved ())
		    rval = data_ptr -> GetExprArray ();
		else if (expr_ptr)
		    data_ptr -> AddUnresolvedReference (expr_ptr);
		break;
	    }
	}
    }
    TR_DEBUG8 (EXPR_TABLE, BIT_13, 0, "Exit  ev_ExprTable::ArrayLookup(%s,%s,%s,%s,%s,%s)=%s: this=%08x", expr_ptr -> Id (), field1.Id (), field2.Id (), field3.Id (), field4.Id (), field5.Id (), rval -> Id (), this);
    return rval;
};				       /* ArrayLookup() */

/*-------------------------------------------
        ArrayLookup()
  -------------------------------------------*/
ev_ArrayOfExpr *ev_ExprTable::
ArrayLookup (const Expr * expr_ptr, const char *field1, const char *field2, const char *field3, const char *field4, const char *field5)
{
    SharedString s1 (field1, BASE_SHARED_SHMINFO);
    SharedString s2 (field2, BASE_SHARED_SHMINFO);
    SharedString s3 (field3, BASE_SHARED_SHMINFO);
    SharedString s4 (field4, BASE_SHARED_SHMINFO);
    SharedString s5 (field5, BASE_SHARED_SHMINFO);
    return ArrayLookup (expr_ptr, s1, s2, s3, s4, s5);
};				       /* ArrayLookup */

/*-------------------------------------------
        NumAliases()
  -------------------------------------------*/
int ev_ExprTable::
NumAliases (int index)
const
{
    if ((this == NULL) ||
	(index < 0) ||
	(index > dataTableSize)) //DataTable.LargestDefined ()))
	return 0;
    ev_ExprTableData *ptr = DataTable[index].dref ();
    if (ptr == NULL)
	return 0;
    if (ptr -> HasAlias () == FALSE)
	return 0;
    else {
	int return_value = 0;
	ExprId original_index = index;
	do {
	    ExprId alias_index = ptr -> NextExprId ();
	    return_value++;
	    EV_ASSERT4 (alias_index.IsValid (), "ev_ExprTable::NumAliases(%d) Alias ExprId is not valid!\nptr=%08x, id=%d, cnt=%d",
			index, ptr, int (alias_index), return_value);
	    if (alias_index == original_index)
		return return_value;
	    else {
		ptr = DataTable[int (alias_index)].dref ();
		EV_ASSERT3 (ptr, "ev_ExprTable::NumAliases(%d) Pointer is NULL for %d! (cnt=%d)", index, int (alias_index), return_value);
	    }
	} while (return_value < 40 /* arbitrary - but huge */ );
	/* Should never get here. */
	EV_ASSERT1 (0, "ev_ExprTable::NumAliases(%d) Infinite loop?", index);
    }
    return -1;			       /* Should never get here - keeps the compiler from issuing a
				          warning. */
};				       /* NumAliases() */



/*-------------------------------------------
        GetAlias()
  -------------------------------------------*/
ev_ExprTableData *ev_ExprTable::
GetAlias (int index, int alias_index)
const
{
    if ((this == NULL) ||
	(index < 0) ||
	(alias_index < 0) ||
	(index > dataTableSize)) //DataTable.LargestDefined ()))
	return NULL;
    ev_ExprTableData *ptr = DataTable[index].dref ();
    if (ptr == NULL)
	return NULL;
    if (alias_index == 0)
	return ptr;
    /* Get here only if alias_index is > 0 */
    if (ptr -> HasAlias () == FALSE)
	return NULL;		       /* failed because alias_index is > 0, but this has no
				          aliases */
    int alias_count = 0;
    do {
	EV_ASSERT3 (ptr, "ev_ExprTable::GetAlias(%d,%d) Get a NULL pointer! (alias_count=%d)", index, alias_index, alias_count);
	ExprId next_id = ptr -> NextExprId ();
	if (int (next_id) == index)    /* the aliases are kept in a circular list. This tests
				          whether we have looped back to the original (i.e. was
				          alias_index larger than the number of aliases (which is
				          the size of the loop)) */
	    return NULL;
	if (next_id.IsValid () == FALSE)
	    return NULL;
	
	ptr = DataTable[int (next_id)].dref ();
	alias_count++;
    } while (alias_count < alias_index);
    return ptr;
};				       /* GetAlias() */

/*-------------------------------------------
        GetString()
  -------------------------------------------*/
const char *ev_ExprTable::
GetString (int index, int alias_index)
const
{
    ev_ExprTableData *ptr = GetAlias (index, alias_index);
    if (ptr == NULL)
	return NULL;
    return ptr -> GetName ();
};				       /* GetString() */

/*-------------------------------------------
        GetLastAliasString()
  -------------------------------------------*/
const char *ev_ExprTable::
GetLastAliasString (int index) const
{
    ev_ExprTableData *ptr = DataTable[index].dref ();
    if ((ptr == NULL) ||
	(index < 0) ||
	(index > dataTableSize)) //DataTable.LargestDefined ()))
	return NULL;

    // At present the last alias added is stored at the original index in ExprTable
    // Any changes made in the way ev_ExprTable::Install(...) or Expr::SetAlias (...)
    // works, needs to also change how we get the unique string. The changes would
    // most probably be uncommenting the above code put in #ifdef NEVER #endif block
    return (ptr -> GetName ());
}				       /* GetLastAliasString() */

/*-------------------------------------------
        GetBaseSymbol()
  -------------------------------------------*/
BaseSymbol *ev_ExprTable::
GetBaseSymbol ()
const
{
    return Parent.dref ();
};				       /* GetBaseSymbol() */

/*-------------------------------------------
        GetExpr()
  -------------------------------------------*/
Expr *ev_ExprTable::
GetExpr (const ExprId & expr_id)
const
{
    int index = int (expr_id);
    if ((this == NULL) ||
	(index < 0) ||
	(index > dataTableSize)) //DataTable.LargestDefined ()))
	return NULL;
    ev_ExprTableData *ptr = DataTable[index].dref ();
    if (ptr == NULL)
	return NULL;
    return ptr -> GetExpr ();
};				       /* GetExpr() */


/*-------------------------------------------
        GetMaxContainedTransactionCount()
  -------------------------------------------*/
TransCounter64 ev_ExprTable::
GetMaxContainedTransactionCount ()
const
{
    TransCounter64 max_count(0);
    int max_index = dataTableSize; //DataTable.LargestDefined ();
    for (int index = 0; index <= max_index; index++) {
	ev_ExprTableData *ptr = DataTable[index].dref ();
	if (ptr) {
	    TransCounter64 trans_count( ptr -> GetMaxContainedTransactionCount () );
	    if (trans_count > max_count)
		max_count = trans_count;
	}
    }
    return max_count;
};				       /* GetMaxContainedTransactionCount() */


/*-------------------------------------------
        GetSortedTransactionCount()
  -------------------------------------------*/
TransCounter64 ev_ExprTable::
GetSortedTransactionCount ()
const
{
    return SortedTransactionCount;
};				       /* GetSortedTransactionCount() */

/*-------------------------------------------
        SortValid()
  -------------------------------------------*/
boolean ev_ExprTable::
SortValid () const	// A sort is considered valid in the following
			// circumstances, and invalid otherwise.
{
    if (EV_CURTP -> GetSharedStringTransactionCount () > SortedTransactionCount)
			// if True - then some shared string has been changed
			// more recently then this has been sorted. Must now go
			// and see if it is a shared string in this ExprTable. 
    {
	TransCounter64 contained_trans( GetMaxContainedTransactionCount () );
	if ((contained_trans > SortedTransactionCount) ||
	    (SortedTransactionCount.IsZero()))
			// Either the transaction numbers of the shared strings
			// are larger than the transaction number of this object
			// (indicating that at least one of the shared strings
			// has changed more recently than this object), or the
			// value of SortedTransactionCount is zero which
			// indicates one of two things: either the table is in
			// the default state or a change to the DataTable has
			// occured (either inserting or deleting an element).
	    return FALSE;
	else
	{
	    ev_ExprTable *non_const_this = (ev_ExprTable *) this;
			// cast away "const"ness
	    non_const_this -> SortedTransactionCount = EV_CURTP -> GetSharedStringTransactionCount ();
	}
    }
    return TRUE;
};				       /* SortValid() */

/*-------------------------------------------
        MaxIndex()
  -------------------------------------------*/
int ev_ExprTable::
MaxIndex ()
const
{
	return dataTableSize; //DataTable.LargestDefined ();
};					/* MaxIndex() */

/*-------------------------------------------
        IsArray()
  -------------------------------------------*/
boolean ev_ExprTable::
IsArray (int index)
const
{
    if ((this == NULL) ||
	(index < 0) ||
	(index > dataTableSize)) //DataTable.LargestDefined ()))
	return FALSE;
    ev_ExprTableData *ptr = DataTable[index].dref ();
    if (ptr == NULL)
	return FALSE;
return ptr -> IsArray();
};					/* IsArray() */

/*-------------------------------------------
        DebugDump()
  -------------------------------------------*/
void ev_ExprTable::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sDebugDump of ev_ExprTable, this=%0*tx\n", EV_NS(Indent (indent)), int(sizeof(uintptr_t)<<1), (uintptr_t)this); 
    fprintf (fout, "%sParent=%s\n", EV_NS(Indent (indent + 1)), EV_NS(Parent.dref () -> Id ()));
    int name_largest = dataTableSize; //DataTable.LargestDefined ();
    fprintf (fout, "%sDataTableSize=%d\n", EV_NS(Indent (indent + 1)), name_largest);
    fprintf (fout, "%sSortedTransactionCount=%" __PRI64_PREFIX "d, MaxContainedTransactionCount=%" __PRI64_PREFIX "d, SortValid=%s\n",
        EV_NS(Indent (indent + 1)), GetSortedTransactionCount ().GetInt64(), GetMaxContainedTransactionCount ().GetInt64(), EV_NS(BooleanName (SortValid ())));//32_to_64_porting
    for (int index = 0; index <= name_largest; index++) {
        fprintf (fout, "%sDataTable[%d]:\n", EV_NS(Indent (indent + 1)), index);
        ev_ExprTableData * ptr = DataTable[index].dref();
        if (ptr)
            ptr -> DebugDump (fout, indent + 2);
    }			       /* for index */
    int max_sort_index = SortIndices.LargestDefined ();
    fprintf (fout, "%sSortIndices: LargestDefined=%d, Data:", EV_NS(Indent (indent + 1)), max_sort_index);
    int sort_index = 0;
    for (sort_index = 0; sort_index <= max_sort_index; sort_index++) {
        if ((sort_index % 20) == 0)
        fprintf (fout, "\n%s", EV_NS(Indent (indent + 1)));
        fprintf (fout, "%4d ", SortIndices[sort_index]);
    }			       /* for sort_index */
    fprintf (fout, "\n");

    if (SortValid ())
        for (sort_index = 0; sort_index <= max_sort_index; sort_index++)
            fprintf (fout, "%s%s\n",  EV_NS(Indent (indent + 1)), EV_NS(SortIndices[sort_index] >= 0 ? DataTable[SortIndices[sort_index]] -> GetName () : ""));

    fprintf (fout, "%sEnd of DebugDump of ev_ExprTable\n", EV_NS(Indent (indent)));
};				       /* DebugDump() */

/*-------------------------------------------
        Id()
  -------------------------------------------*/
const char *ev_ExprTable::
Id ()
const
{
    EV_String buffer(MaxNameLength*2);
    buffer.sprintf ("ev_ExprTable(%s) for %s", EV_NS(to_cmd_line ()), EV_NS(GetBaseSymbol () -> GetFullName ()));
    return EV_Buffer::Submit (buffer.getString());
};				       /* Id() */


int ev_ExprTable::NumDataTableEntries() const
{
  return dataTableSize + 1;  // dataTableSize is LargestDefined
}

const ev_ExprTableData* ev_ExprTable::GetTableData(int which) const
{
  ev_ExprTableData *data = NULL;
  if (which >= 0 && which <= dataTableSize) {
    data = DataTable[which].dref();
  }

  return data;
}


#if UPDATE_ANCESTORS_EXPRS
/*-------------------------------------------
        GetExprName()
  -------------------------------------------*/
const char *ev_ExprTable::GetExprName(int n)
{
        ev_ExprTableDataPtr &aaa = DataTable[n];
        ev_ExprTableData *bbb = aaa.dref();
        const char *ccc = bbb->GetName();
        return(ccc);
};

/*-------------------------------------------
        PutExprName()
  -------------------------------------------*/
void ev_ExprTable::PutExprName(int n, char *buff)
{
        ev_ExprTableDataPtr &aaa = DataTable[n];
        ev_ExprTableData *bbb = aaa.dref();
        bbb->PutName(buff);
};
#endif

/*********************************************************************************************************
				class ExprNameStatus
 *********************************************************************************************************/


ExprNameStatus::
ExprNameStatus ()
:StatusBits (0x0)
{
}

ExprNameStatus::
ExprNameStatus (const ExprNameStatus & status)
:StatusBits (status.StatusBits)
{
}

ExprNameStatus::
ExprNameStatus (ExprNameStatusEnum status)
:StatusBits (status)
{
}

ExprNameStatus::
~ ExprNameStatus ()
{
}

void ExprNameStatus::
SetBit (const ExprNameStatus & status)
{
    StatusBits |= status.StatusBits;
}

void ExprNameStatus::
ResetBit (const ExprNameStatus & status)
{
    StatusBits &= ~status.StatusBits;
}

boolean ExprNameStatus::
IsBitSet (const ExprNameStatus & status) const
{
    return boolean ((StatusBits & status.StatusBits) == status.StatusBits);
}

const char *ExprNameStatus::
Print ()
const
{
    char buffer[40];
    sprintf (buffer, "ExprNameStatus=%08x", StatusBits);
    return EV_Buffer::Submit (buffer);
};				       /* Print() */

/*********************************************************************************************************
				class ExprId
 *********************************************************************************************************/

ExprId::
ExprId ()
:Id (-1)
{
}

ExprId::
ExprId (int id)
:Id (id)
{
}

ExprId::
ExprId (const ExprId & p_id)
:Id (p_id.Id)
{
}

ExprId::
ExprId (EVO_PinGroupExpr * expr)
:Id (ev_PG_Allocate (BASE_SHMINFO, expr))
{
}

ExprId & ExprId::
operator = (const ExprId & id) {
    Id = id;
    return *this;
}

boolean ExprId::
IsValid () const
{
    return boolean (Id >= 0);
}

boolean ExprId::
 operator == (const ExprId & id) const
{
    return boolean (Id == id.Id);
}

boolean ExprId::
 operator != (const ExprId & id) const
{
    return boolean (!(operator == (id)));
}

ExprId::
operator int () const
{
    return Id;
}

