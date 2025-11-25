#include <cinttypes> //32_to_64_porting
#include <BaseSharedPrimitives.hxx>
#include <TestProg.hxx>


inline TransCounter64 SetTransactionCount()
 /* This routine is "safe" if called before EV_CURTP is set (such as in the constructor
	of the TestProgram object. */
{
    static TransCounter64 TCZero(0);
    return EV_CURTP ? EV_CURTP -> SetSharedStringTransactionCount() : TCZero;
};

/************************************************************************************************
				Class SharedStringData
 ************************************************************************************************/
/*-------------------------------------------
		SharedStringData()
  -------------------------------------------*/
SharedStringData::
SharedStringData ():UsageCount (0),
	String (),
	Flags (IsEmpty),
	TransactionCount (SetTransactionCount ())
{
};				       /* SharedStringData constructor */

/*-------------------------------------------
		~SharedStringData()
  -------------------------------------------*/
SharedStringData::
~ SharedStringData ()
{
    EV_ASSERT0 (UsageCount <= 0, "SharedStringData::~SharedStringData(): Freeing a string still in use!");
    if (String.dref () != NULL)
	String.free ();
};				       /* ~SharedStringData() */

/*-------------------------------------------
		SetString()
  -------------------------------------------*/
void SharedStringData::
SetString (const char *string, const ev_ShmDebugInfo &debugInfo)
{
    if (string) {
	String.strcpy (string, debugInfo);
	Flags = (StringStatus (Flags & ~IsEmpty));
    }
    else {
	String.free ();
	Flags = (StringStatus (Flags | IsEmpty));
    }
    TransactionCount = SetTransactionCount ();
};				       /* SetString() */
/*-------------------------------------------
		GetString()
  -------------------------------------------*/
const char *SharedStringData::
GetString () const
{
    return String.dref ();
};				       /* GetString() */

/*-------------------------------------------
		GetFullString()
  -------------------------------------------*/
const char *SharedStringData::
GetFullString () const
{
    if (!StringAvailable ())
	return "(uninitialized)";
    const char *string = String.dref ();
    return string ? string : "(NullString)";
};				       /* GetFullString() */

/*-------------------------------------------
		IncUsageCount()
  -------------------------------------------*/
int SharedStringData::
IncUsageCount ()
{
    UsageCount++;
    return UsageCount;
};				       /* IncUsageCount() */

/*-------------------------------------------
		DecUsageCount()
  -------------------------------------------*/
int SharedStringData::
DecUsageCount ()
{
    UsageCount--;
    return UsageCount;
};				       /* DecUsageCount() */

/*-------------------------------------------
		Zap()
  -------------------------------------------*/
void SharedStringData::
Zap ()
{
    String.strcpy ("", BASE_SHARED_SHMINFO);
    Flags = (StringStatus (Flags | IsEmpty));
    TransactionCount = SetTransactionCount ();
};				       /* Zap() */

/*-------------------------------------------
		StringAvailable()
  -------------------------------------------*/
boolean SharedStringData::
StringAvailable ()
const
{
    return boolean ((Flags & IsEmpty) != IsEmpty);
};				       /* StringAvailable() */

/*-------------------------------------------
	GetTransactionCount()
  -------------------------------------------*/
TransCounter64 SharedStringData::
GetTransactionCount ()
const
{
    return TransactionCount;
};				       /* GetTransactionCount() */

/*-------------------------------------------
		DebugDump()
  -------------------------------------------*/
void SharedStringData::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sSharedStringData::DebugDump() this=%p\n", EV_NS(Indent (indent)), this);
	fprintf (fout, "%sUsageCount=%d\nString=%s ->%s<-, Status=%08x, TransactionCount=%" __PRI64_PREFIX "d\n",
		 EV_NS(Indent (indent)), UsageCount, EV_NS(String.to_cmd_line ()), EV_NS(String.dref ()), Flags, TransactionCount.GetInt64() );//32_to_64_porting
};				       /* DebugDump() */

/************************************************************************************************
				Class SharedString
 ************************************************************************************************/

/*-------------------------------------------
	SharedString::SharedString()


        D. Snitily, LTXsj20430:
	See comments in SharedString.hxx regarding this new constructor 
	and the operator= below.
  -------------------------------------------*/
SharedString::
SharedString (boolean allocate)
   :SharedStringDataPtr()
{
  // Added this to replace the default str=NULL in the next constructor
  // if there really is a string we need the debug info, otherwise not
  if (allocate)
    SetString (NULL, BASE_SHARED_SHMINFO);
};

/*-------------------------------------------
	SharedString::SharedString(const char*)
  -------------------------------------------*/
SharedString::
SharedString (const char *str, const ev_ShmDebugInfo &debugInfo)
   :SharedStringDataPtr()
{
    SetString (str, debugInfo);
};				       /* SharedString constructor */

/*-------------------------------------------
	Copy Constructor
  -------------------------------------------*/
SharedString::
SharedString (const SharedString & handle)
   :SharedStringDataPtr(handle)
{
    if (!(*this).IsNull())
	(void) dref () -> IncUsageCount ();
};				       /* SharedString constructor */




/*-------------------------------------------
	Constructor
  -------------------------------------------*/
SharedString::
SharedString (const SharedStringData & str)
   :SharedStringDataPtr( str )
{
    if (!(*this).IsNull())
	(void) dref () -> IncUsageCount ();
};				       /* SharedString copy constructor */


/*-------------------------------------------
	~SharedString()
  -------------------------------------------*/
SharedString::
~ SharedString ()
{
    if (!(*this).IsNull())
    {
	int usage_count = dref()->DecUsageCount();
	if (usage_count == 0)
	{
	    delete dref ();
	}
    }
};				       /* ~SharedString() */

/*-------------------------------------------
		SharedString::dref()
  -------------------------------------------*/
SharedStringData *SharedString::
dref () const
{
   return SharedStringDataPtr::dref();
};				       /* dref() */

/*
 -------------------------------------------
	operator->
  -------------------------------------------
const char *SharedString::
 operator -> ()
 const
{
    return GetString ();
};
*/

/*-------------------------------------------
	(const char*)
  -------------------------------------------*/
SharedString::
operator const char *()
 const
{
    return GetString ();
};				       /* operator const char* */

/*-------------------------------------------
	(char*)
  -------------------------------------------*/
SharedString::
operator char *()
 const
{
    return (char *) GetString ();
};				       /* operator char* */

/*-------------------------------------------
	Init()
  -------------------------------------------*/
void SharedString::
Init ()
{
    (void) GetSharedStringData ();
};				       /* Init() */

/*-------------------------------------------
	GetTransactionCount()
  -------------------------------------------*/
TransCounter64 SharedString::
GetTransactionCount ()
const
{
    return dref () -> GetTransactionCount ();
};				       /* GetTransactionCount() */

/*-------------------------------------------
	GetSharedStringData()
  -------------------------------------------*/
SharedStringData *SharedString::
GetSharedStringData ()
const
{
    SharedStringData *rval = dref ();
    if (rval == NULL) {
	rval			     = new(BASE_SHARED_SHMINFO) SharedStringData;
	SharedString *non_const_this = (SharedString *) this;
	*non_const_this		     = SharedString(*rval);
			// a side effect of the above assignment is to increment
			// the usage count. Therefore the explicit call:
			// rval->IncUsageCount (); is not needed.

    }
    return rval;
};				       /* GetSharedStringData() */

/*-------------------------------------------
	operator=()
  -------------------------------------------*/
void SharedString::
 operator = (const SharedString & other_string) {
    SharedStringData * ss = dref ();
    if (ss != NULL) {
	if (ss -> DecUsageCount () == 0)
	    delete ss;
    }
    SharedStringDataPtr::operator=( other_string );
    ss = dref ();
    if (ss != NULL)
	(void) ss -> IncUsageCount ();
};				       /* operator=() */

/*-------------------------------------------
	GetString()
  -------------------------------------------*/
const char *SharedString::
GetString () const
{
    return GetSharedStringData () -> GetString ();
};				       /* GetString() */

/*-------------------------------------------
	GetFullString()
  -------------------------------------------*/
const char *SharedString::
GetFullString () const
{
    return GetSharedStringData () -> GetFullString ();
};				       /* GetFullString() */

/*-------------------------------------------
	SetString()
  -------------------------------------------*/
void SharedString::
SetString (const char *str, const ev_ShmDebugInfo &debugInfo)
{
    GetSharedStringData () -> SetString (str, debugInfo);
};				       /* SetString() */

/*-------------------------------------------
	strcpy()
  -------------------------------------------*/
void SharedString::
strcpy (const char *str, const ev_ShmDebugInfo &debugInfo)
{
    SetString (str, debugInfo);
};				       /* strcpy() */

/*-------------------------------------------
	Cmp()
  -------------------------------------------*/
boolean SharedString::
Cmp (const SharedString & other_string)
const
{
    if (this == &other_string)	       /* Same object */
	return TRUE;

    // LTXun19795, diana - it seems that when ExprTable entries are inserted, the
    // SharedStrings that correspond to the null fields have null SharedStringData.
    // However, when the SharedString constructor is passed a null char*, it does
    // construct the SharedStringData (which then contains a null string).
    // The original code that was here failed the comparison if one of the
    // SharedStrings had SharedStringData and the other did not. But that is not
    // correct since if the one that has SharedStringData has a null string, we
    // should consider those SharedStrings as equal. So I changed it to handle this
    // case correctly.
    // Note that I discovered this when trying to get some TestProgData working as an
    // ev_ArrayOfExpr. In the end I did not go with that solution but I decided to
    // leave this fix here anyway.

    SharedStringData *ptr = dref ();   /* Avoid using GetSharedStringData() because it will change
				          SHMNULL pointers. */
    SharedStringData *other_ptr = other_string.dref ();
    if (ptr == other_ptr)	       /* Same ShardStringData */
	return TRUE;

    const char *s1 = NULL;
    const char *s2 = NULL;
    if (ptr != NULL && StringAvailable())
      s1 = GetString ();
    if (other_ptr != NULL && other_string.StringAvailable())
      s2 = other_string.GetString ();
    
    if (s1 == NULL)
	return (s2 == NULL) ? TRUE : FALSE;
    if (s2 == NULL)
	return FALSE;
    return boolean (strcmp (s1, s2) == 0);
};				       /* Cmp() */
/*-------------------------------------------
	StringAvailable()
  -------------------------------------------*/
boolean SharedString::
StringAvailable ()
const
{
    return GetSharedStringData () -> StringAvailable ();
};				       /* StringAvailable() */

/*-------------------------------------------
	Zap()
  -------------------------------------------*/
void SharedString::
Zap ()
{
    GetSharedStringData () -> Zap ();
};				       /* Zap() */


/*-------------------------------------------
	Id()
  -------------------------------------------*/
const char *SharedString::
Id ()
const
{
    char buffer[500];
	SharedStringData *ptr = dref ();
	if (ptr) {
	    sprintf (buffer, "[%d:%s]", ptr -> UsageCount, EV_NS(GetString ()));
	}
	else
	    sprintf (buffer, "[NULL]");

    return EV_Buffer::Submit (buffer);
};				       /* Id() */

/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void SharedString::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sSharedString::DebugDump() this=%p, %s=%p\n", EV_NS(BaseSharedObject::Indent (indent)), this, EV_NS(to_cmd_line ()), dref ());
	dref () -> DebugDump (fout, indent + 1);
};				       /* DebugDump() */

/************************************************************************************************
				class SharedStringArray
 ************************************************************************************************/


/*-------------------------------------------
	SharedStringArray()
  -------------------------------------------*/
SharedStringArray::
SharedStringArray (const ev_ShmDebugInfo &debugInfo, int step_size, int start_size)
   : SharedStringSimpleArray( debugInfo, step_size, start_size )
{
};				       /* SharedStringArray() */

/*-------------------------------------------
	Copy constructor
  -------------------------------------------*/
SharedStringArray::
SharedStringArray (const SharedStringArray & array, const ev_ShmDebugInfo &debugInfo)
   : SharedStringSimpleArray( debugInfo )
{
    int size = array.GetSize ();
    for (int ii = size - 1; ii >= 0; ii--)
	(*this)[ii] = array[ii];       /* Copy the handle */
};				       /* SharedStringArray() */

/*-------------------------------------------
	operator[]
  -------------------------------------------*/
SharedString & SharedStringArray::
operator[] (int index) {
  // diana, 11/2002
  // SharedStringSimpleArray::operator[] returns a ShmP<SharedStringData>,
  // i.e. a SharedStringDataPtr, which is the base class of SharedString
  // But I know we only put pointers to SharedString in here, so it is safe to cast
  
    return (SharedString &) SharedStringSimpleArray::operator[] (index);
}				       /* operator[] () */

/*-------------------------------------------
	operator[] const
  -------------------------------------------*/
SharedString & SharedStringArray::
operator[] (int index)
const
{
    SharedStringArray *non_const_this = (SharedStringArray *) this;	/* work around the
									   "const"ness for now (DVO
									   6/11/93) */
    return (SharedString &)(non_const_this -> operator[] (index));
}				       /* operator[] () */

/************************************************************************************************
				class SharedStringIndirectArray
 ************************************************************************************************/

class BSOSharedString:public BaseSharedObject	/* Just a SharedString that can new itself into
						   SharedMemory. */
{
    public:
    SharedString shared_string;
};

/* This is an array of shmptrs - each which points to a BSOSharedString (which itself contains a shmptr) in shared memory. In this way, this array can grow and resort (by the client), but the SharedStrings they "contain" do not relocate. */

class SharedStringIndirectArray:public BSOSharedStringArray
{
    public:
    SharedStringIndirectArray (const ev_ShmDebugInfo &debugInfo, int step_size = 5, int start_size = 10):BSOSharedStringArray (debugInfo, step_size, start_size) {};
    SharedStringIndirectArray (const BSOSharedStringArray & array, const ev_ShmDebugInfo &debugInfo):BSOSharedStringArray (array,debugInfo) {
    };
    SharedString & operator[] (int index);
    SharedString & operator[] (int index) const;

    private:
       SharedStringIndirectArray (const SharedStringArray &);
};



/*-------------------------------------------
        operator[]
  -------------------------------------------*/
SharedString & SharedStringIndirectArray::
operator[] (int index) {
   BSOSharedStringPtr& bsoptr = BSOSharedStringArray::operator[]( index );

   if( bsoptr.dref () == NULL )
   {
      BSOSharedString* bso = new( GetDebugInfo() ) BSOSharedString();
      bsoptr = *bso;
   }				       /* if NULL */

   EV_ASSERT2( bsoptr.dref (), "SharedStringIndirectArray::operator[%d] - "
	       "pointer did not initalize! this=%08x", index, this ); 
   return bsoptr->shared_string;
}				       /* operator[] () */

/*-------------------------------------------
        operator[] const
  -------------------------------------------*/
SharedString & SharedStringIndirectArray::
operator[] (int index)
const
{
    SharedStringIndirectArray *non_const_this = (SharedStringIndirectArray *) this;
    return non_const_this -> operator[] (index);	/* HELP - should so this right - make sure
							   array doesn't resize (or initialize new
							   BSOSharedStrings?) DVO 7/23/93 */
}				       /* operator[] () */






/************************************************************************************************
				class SharedString2dArray
 ************************************************************************************************/

/*-------------------------------------------
	SharedString2dArray()
  -------------------------------------------*/
SharedString2dArray::
SharedString2dArray (const ev_ShmDebugInfo &debugInfo)
   : BaseSharedObjectArray( debugInfo, 1, int( EV_END_TYPES ))
{
};				       /* SharedString2dArray() */

/*-------------------------------------------
	~SharedString2dArray()
  -------------------------------------------*/
SharedString2dArray::
~ SharedString2dArray ()
{
};				       /* ~SharedString2dArray() */

/*-------------------------------------------
	operator[]
  -------------------------------------------*/
const SharedStringIndirectArray & SharedString2dArray::
 operator[] (ev_type index) const {
   BaseSharedObjectPtr& bsoptr = (BaseSharedObjectPtr&)BaseSharedObjectArray::operator[] (int (index));
   if( bsoptr.dref () == NULL )
   {
      const SharedStringIndirectArray* string_array_ptr = new(GetDebugInfo()) SharedStringIndirectArray (GetDebugInfo(),5, 10);
      bsoptr = *string_array_ptr;
   }
   const SharedStringIndirectArray* ptr = (SharedStringIndirectArray *) bsoptr.dref ();
   return *ptr;
}


/*-------------------------------------------
	TableSearch()
  -------------------------------------------*/
 /* Maintain the list in sorted order. Do a binary search on the string argument (str_arg) to find
    where it is (or should be in the table. Do this search by keeping 3 indices: High, Low and
    Current. High and Low delimit the search range. Originally, they span the entire search. They
    are closed down smaller and smaller until they are the same. Current identifies the element in
    the list be compared against the passed in argument. After the comparision is made, we know the
    desired element must be either greater or less than the Current, so the value of the Current is
    assigned to either Low or High respectively. */
SharedString *SharedString2dArray::
TableSearch (ev_type type_index, const char *str_arg, boolean create_if_needed)
const
{
    const SharedStringIndirectArray & array = operator[] (type_index);
    int low_index = 0;
    int current_index = 0;
    int high_index = array.LargestDefined () + 1;	/* Start out pointing to a NULL string just
							   beyond the end of the list. */
    boolean keep_going = TRUE;	       /* For loop control */
    do {
	current_index = (high_index + low_index) / 2;
	const char *array_string = array[current_index].GetString ();
	int str_cmp = (array_string != NULL) ? strcmp (str_arg, array_string) : -1;
	TR_DEBUG6 (EXPR_TABLE, BIT_31, 0, "high_index=%d, current_index=%d, low_index=%d, strcmp(%s,%s)=%d",
		   high_index, current_index, low_index, str_arg, array_string, str_cmp);
	if (str_cmp == 0)
	    return &array[current_index];
	else if (str_cmp < 0) {
	    if (high_index == current_index)
		keep_going = FALSE;
	    else
		high_index = current_index;
	}
	else if (str_cmp > 0) {
	    if (low_index == current_index) {
		keep_going = FALSE;
		current_index++;
	    }
	    else
		low_index = current_index;
	}
	else
	    tr_assert (0);
    } while (keep_going);

    /* Get here if not found in array */
    if (create_if_needed) {
	((SharedStringIndirectArray &) array).Skootch (current_index);
	array[current_index].SetString (str_arg, GetDebugInfo());
	TR_DEBUG3 (EXPR_TABLE, BIT_31, 0, "Skootch(%d): SetString(%s), GetString()=%s",
		   current_index, str_arg, array[current_index].GetString ());
	return &array[current_index];
    }
    else
	return NULL;
};				       /* TableSearch */

/*-------------------------------------------
	Submit()
  -------------------------------------------*/
const SharedString *SharedString2dArray::
Submit (ev_type type_index, const char *str)
{
    return TableSearch (type_index, str, TRUE);
};

/*-------------------------------------------
	MaxStringIndex()
  -------------------------------------------*/
int SharedString2dArray::
MaxStringIndex (ev_type type_index)
const
{
    return operator[] (type_index).LargestDefined ();
};				       /* MaxStringIndex() */

/*-------------------------------------------
	GetString()
  -------------------------------------------*/
const char *SharedString2dArray::
GetString (ev_type type_index, int index)
const
{
    return operator[] (type_index).operator[] (index).GetString ();

};				       /* GetString() */

/*-------------------------------------------
	Indent()
  -------------------------------------------*/
inline const char *
Indent (int indent)
{
    return BaseSharedObject::Indent (indent);
};				       /* Indent */


/*-------------------------------------------
	Destruct()
  -------------------------------------------*/
void SharedString2dArray::Destruct()
{
  int size = LargestDefined() + 1;
  for (int i = 0; i < size; i++) {
     BaseSharedObjectPtr& str_ptr = BaseSharedObjectArray::operator[]( i );
     if( str_ptr.dref() != NULL )
     {
      const SharedStringIndirectArray &array =
	*(SharedStringIndirectArray *) str_ptr.dref();
      int size2 = array.LargestDefined () + 1;
      for (int j = 0; j < size2; j++) {
	SharedString &shrstr = array[j];
	// if this array is the only user then this will destruct the SharedString.
	// diana - This use to be shrstr = SHMNULL. The normal SHMNULL assign
	// replacement is to call SetNull(). But in this case we must call
	// SharedString::operator= if we want the reference counting to work and
	// delete the string when it should.
	shrstr.SetNull();
	/* This is what I wanted to do but don't have the access
	if (shrstr.dref() != NULL) {
	  SharedStringData *sharedStringData = shrstr.GetSharedStringData();
	  delete sharedStringData;
	}
	shrstr.free();
	*/
      }
    }
  }
}


/*-------------------------------------------
	DebugDump()
  -------------------------------------------*/
void SharedString2dArray::
DebugDump (FILE * fout, int indent)
const
{
    fprintf (fout, "%sSharedString2dArray::DebugDump this=%p\n", EV_NS(Indent (indent)), this);
	for (int index = EV_BEGIN_TYPES; index < EV_END_TYPES; index++) {
	    int max_strings = MaxStringIndex ((ev_type)index);
	    fprintf (fout, "%sIndex[%s]: Maximum String Index=%d.\n", EV_NS(Indent (indent + 1)), EV_NS(ev_GetTypeStr ((ev_type)index)), max_strings);
	    for (int ii = 0; ii < max_strings; ii++) {
		fprintf (fout, "%sString[%2d]=%s\n", EV_NS(Indent (indent + 2)), ii, EV_NS(GetString ((ev_type)index, ii)));
	    }			       /* for ii */
	}			       /* for index */
};				       /* DebugDump () */




/************************************************************************************************
				Class BaseSharedString
 ************************************************************************************************/
BaseSharedString::BaseSharedString(const char* arg)
  : BaseSharedObject(), data(arg, BASE_SHMINFO)
{
}

/*-------------------------------------------
		GetString()
  -------------------------------------------*/
const char *BaseSharedString::
GetString () const
{
    return data.dref ();
};

/*-------------------------------------------
	(char* operator ())
  -------------------------------------------*/
char *BaseSharedString::
operator ()()
 const
{
    return data.dref();
};				       /* operator const char* */

/*-------------------------------------------
	(operator char*)
  -------------------------------------------*/
BaseSharedString::
operator char *()
 const
{
    return data.dref();
};	
