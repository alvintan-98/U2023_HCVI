
#include <ShmptrNamePool.hxx>
#include <string.h>

#if defined(STAND_ALONE)
#undef tr_assert
#define tr_assert assert
#endif


/* ***************************************************************************** */
/* This class is a compressed name pool. It keeps an array of strings in a contiguous
   memory with an array of indexes that keep the byte offset from the beggining of
   the name pool to the start of the string of that index. This is done to create
   arrays of names that can directly be cached to file and back. */

ShmptrNamePool::
ShmptrNamePool () : NumIx (0), AllocIx (0), AllocNames (0), NextName (0), Names (), Indexes (),
		cache_enabled(false), CachedIndexes(NULL), CachedNames(NULL)
{
}

/* ***************************************************************************** */

void ShmptrNamePool::
Init(const char *name_pool, const int *idx_ary, int ary_size,
     const ev_ShmDebugInfo &debugInfo)
{
	char *name = NULL;
	int *index = NULL;

	int largest_offset = -1;
	int largest_off_idx = 0;
	for (int ii = 0; ii < ary_size; ii++) {
		if (idx_ary[ii] > largest_offset) {
			largest_offset = idx_ary[ii];
			largest_off_idx = ii;
		}
	}

	//total number of bytes allocated for name = the largest name offset + the len of that name + one byte for the '\0'
	AllocNames = idx_ary[largest_off_idx] + strlen(&name_pool[idx_ary[largest_off_idx]]) + 1;
	NextName = AllocNames; //byte offset of next available string
	Names.malloc(AllocNames, debugInfo);
	Indexes.malloc(AllocIx * sizeof(int), debugInfo);

	name = GetNArray();
	index = GetIArray();

	(void)memcpy((char*)index, (char*)idx_ary, ary_size * sizeof(int));
	(void)memcpy(name, name_pool, AllocNames);

	cache_enabled = false;
	CachedIndexes = NULL;
	CachedNames = NULL;
}

/* ***************************************************************************** */

ShmptrNamePool::
ShmptrNamePool (const char *name_pool, const int *idx_ary, int ary_size,
		const ev_ShmDebugInfo &debugInfo)
  : NumIx (ary_size), AllocIx (ary_size)
{
	Init(name_pool, idx_ary, ary_size, debugInfo);
}

/* ***************************************************************************** */

void
ShmptrNamePool::
Initialize(const char *name_pool, const int *idx_ary, int ary_size,
	   const ev_ShmDebugInfo &debugInfo)
{

	if (Names.dref () != NULL) Names.free ();
	if (Indexes.dref () != NULL) Indexes.free ();

	NumIx = ary_size;
	AllocIx = ary_size;
	Init(name_pool, idx_ary, ary_size, debugInfo);
}

/* ***************************************************************************** */

void 
ShmptrNamePool::
EnableCache()
{
  CachedIndexes = GetIArray (); 
  CachedNames = GetNArray(); 
  cache_enabled = true; ;
}

/* ***************************************************************************** */

void 
ShmptrNamePool::
DisableCache()
{
  cache_enabled = false;
  CachedIndexes = NULL; 
  CachedNames = NULL; 
}

/* ***************************************************************************** */

ShmptrNamePool::
~ShmptrNamePool ()
{
	if (Names.dref () != NULL)  Names.free ();
	if (Indexes.dref () != NULL) Indexes.free ();
}

/* ***************************************************************************** */

//const char *ShmptrNamePool::
//dref (int which) const
//{
//    int offset = GetIArray () [which];
//    if (offset >= 0) return &(GetNArray () [offset]);
//    return NULL;
//}

/* ***************************************************************************** */

const char *ShmptrNamePool::
GetName (int which) const
{
    if (ValidIndex (which)) {
	int byte_offset = GetIArray () [which];
        if (byte_offset >= 0)
	    return &(GetNArray () [byte_offset]);
    }
    return NULL;
}

/* ***************************************************************************** */

void ShmptrNamePool::
Rename (int which, const char *name, const ev_ShmDebugInfo &debugInfo)
{
    if (name != NULL) {
    	if (ValidIndex (which)) {		/* compress out old name */
	    DeleteName (which);
	    GetIArray () [which] = AddNameToPool (name, debugInfo);
	}
	else if (which >= 0) {
	    Irealloc (which, debugInfo);
	    GetIArray () [which] = AddNameToPool (name, debugInfo);
		if (which >= NumIx)
	    	NumIx = which + 1;
	}
    }
}

/* ***************************************************************************** */

int ShmptrNamePool::
AddName (const char *name, const ev_ShmDebugInfo &debugInfo)
{
    int byte_offset = AddNameToPool (name, debugInfo);
    if (byte_offset >= 0) {
    	int *indexes = GetIArray ();
	int ii = 0;
    	for (ii = 0; ii < NumIx; ii++)
	    if (indexes[ii] < 0)
	    	break;
    	if (ii >= AllocIx) {
    	    Irealloc (ii, debugInfo);
    	    GetIArray () [ii] = byte_offset;		/* Irealloc could have relocated array */
	    }
	else
	    indexes[ii] = byte_offset;
	if (ii >= NumIx)
	    NumIx = ii + 1;
    	return ii;
    }
    return -1;
}

/* ***************************************************************************** */

int ShmptrNamePool::
AddNameToPool (const char *name, const ev_ShmDebugInfo &debugInfo)
{
    if (name != NULL) {
	int len = strlen (name) + 1;
	Nrealloc (NextName + len, debugInfo);
	strcpy (&GetNArray ()[NextName], name);
	NextName += len;
	return (NextName - len);
    }
    return -1;
}

/* ***************************************************************************** */

void ShmptrNamePool::
DeleteName (int which)
{
    const char *name = GetName (which);
    if (name != NULL) {
	int len = strlen (name) + 1;
	int *indexes = GetIArray ();
	int start = indexes[which];
	char *names = GetNArray ();

	int ii = 0;
	for (ii = start; ii < NextName - len; ii++)
	    names[ii] = names [ii + len];
	NextName -= len;
	memset (&names[NextName], char (0), len);

	for (ii = 0; ii < NumIx; ii++) {
	    if (indexes[ii] > start)
		indexes[ii] -= len;
	}
	indexes[which] = -1;
    }
}


#if !defined(STAND_ALONE)
/* ***************************************************************************** */

void ShmptrNamePool::
Zap ()
{
    if (Names.dref () != NULL)  
	Names.free ();
    if (Indexes.dref () != NULL) 
	Indexes.free ();
    NumIx = 0;
    AllocIx = 0;
    AllocNames = 0;
    NextName = 0;
    CachedIndexes = NULL;
    CachedNames = NULL;
}
#endif // !defined(STAND_ALONE)

/* ***************************************************************************** */

static char *EVs_NamePoolArray = NULL;

/* ***************************************************************************** */

int ShmptrNamePool::
InsertName (int where, const char *name, const ev_ShmDebugInfo &debugInfo)
{
    if (ValidIndex (where)) {
	Irealloc (NumIx, debugInfo);
	int *indexes = GetIArray ();
	for (int ii = NumIx; ii > where; ii--)
	    indexes[ii] = indexes[ii - 1];
	indexes[where] = AddNameToPool (name, debugInfo);
	NumIx++;
  	return where;
	
    }
    else if (where >= 0) {
	Irealloc (where, debugInfo);
	GetIArray () [where] = AddNameToPool (name, debugInfo);
	NumIx = where + 1;
  	return where;
    }
    return -1;
}

/* ***************************************************************************** */

void ShmptrNamePool::
SqueezeName (int where)
{
    if (ValidIndex (where)) {
	DeleteName (where);
	int *indexes = GetIArray ();
  	for (int ii = where + 1; ii < NumIx; ii++)
	    indexes[ii - 1] = indexes[ii];
	indexes[--NumIx] = -1;
    }
}

/* ***************************************************************************** */

int ShmptrNamePool::
FindName (const char *name, int instance) const
{
    int *indexes = GetIArray ();
    char* names  = GetNArray ();
    int which = 0;
    for (int ii = 0; ii < NumIx; ii++) {
        char* cmp_name = NULL;
        if (ValidIndex (ii)) {
	    int byte_offset = indexes[ii];
        if (byte_offset >= 0)
            cmp_name = &(names[byte_offset]);
	}
	if (cmp_name != NULL && name != NULL)
	if (strcmp (name, cmp_name) == 0) {
	    if (which++ == instance)
		return ii;
	}
    }
    return -1;
}

/* ***************************************************************************** */

const int *ShmptrNamePool::
GetIndexArray () const
{
    return (cache_enabled ? (const int *)CachedIndexes : (const int *)Indexes.dref ());    
}

/* ***************************************************************************** */

const char *ShmptrNamePool::
GetNameArray () const
{
    return (cache_enabled ? (const char *)CachedNames : (const char *)Names.dref ());   
}

/* ***************************************************************************** */
#define EVs_IREALLOC_STEP	8

void ShmptrNamePool:: 
Irealloc (int index, const ev_ShmDebugInfo &debugInfo)
{
   int old = AllocIx;
    if (index >= AllocIx) {
	AllocIx = ((index / EVs_IREALLOC_STEP) + 1) * EVs_IREALLOC_STEP;
	Indexes.realloc (AllocIx * sizeof (int), debugInfo);
    }
    for( int ii = old; ii < AllocIx; ii++ )
       GetIArray() [ii] = -1;
}

/* ***************************************************************************** */
#define EVs_NREALLOC_STEP	64

void ShmptrNamePool:: 
Nrealloc (int index, const ev_ShmDebugInfo &debugInfo)
{
    if (index >= AllocNames) {
	AllocNames = ((index / EVs_NREALLOC_STEP) + 1) * EVs_NREALLOC_STEP;
	Names.realloc (AllocNames, debugInfo);
    }
}

/* ***************************************************************************** */
int *ShmptrNamePool::
GetIArray () const			
{ 
  return (cache_enabled ? CachedIndexes : (int *)Indexes.dref ()); 
}

/* ***************************************************************************** */
char *ShmptrNamePool::
GetNArray () const			
{ 
  return (cache_enabled ? CachedNames : (char *)Names.dref ()); 
}
