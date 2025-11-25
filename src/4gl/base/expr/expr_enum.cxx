/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: expr_enum.cxx - Routines dealing with the enumerations
		used in the Expr class.

	Created: Don Organ - June 14, 1990
        
        History:
        
        3/10/04   rrvt  Moved three error functions that call tr_error_handler directly from
                        the expr_error module to here.  They were called from no other 
                        module and did not involve any of the machinery in the expr_error 
                        module.  The line number is communicated using a local global value 
                        since all of the functions that need it are local to this module.
                        All three functions implemented the same few lines and they were 
                        encapsulated in their own function, 'makeDirList'.
                        
                        Errors are reported in a new way.

 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <TestProg.hxx>

#include <unistd.h>


/***************************************************************************
			class ev_ExprEnum
 ***************************************************************************/
 /* This class contains information dealing with a single enumeration type. This information (this
    class) lives in shared memory. */

/*-------------------------------------------
	ev_ExprEnum
  -------------------------------------------*/
class ev_ExprEnum : public BaseSharedObject
{
   public:
      ev_ExprEnum (int new_elements, const char *new_name, ev_ExprEnumType et,
                   const char *fname, const char *lname);
      // Will construct itself in shared memory - use only with the new operator!
      // Stuff the elements themselves with new_element(). 

      ~ev_ExprEnum ();

      void new_element (const char *name, int value);
      // Adds another enumeration element to this type.
      void list () const;
      // for debug - prints to stdout
      const char *GetTypeName () const;
      const char *GetFileName () const;
      const char *GetLibName () const;
      int GetNumberOfElements () const;
      const char *GetEnumElement (int element_index) const;
      int GetEnumValue (int element_index) const;
      ev_ExprEnumType GetEnumerationType () const;

      void IncrRefCount() { reference_count++; }
      int DecrRefCount() { return --reference_count; }

      void AddClientExpr(Expr *expr);
      void RemoveClientExpr(const Expr *expr);

      // This clears out the enumeration and marks it invalid
      // The name is retained so this space can be reclaimed if the enum is reloaded.
      void Unload();

      // This reset validity to true and resizes the arrays
      void Reload(int new_elements, ev_ExprEnumType et,
                  const char *fname, const char *lname, bool resetRefCount);

      // Returns false if enum has been unloaded (and not subsequently reloaded)
      bool IsValid() const { return valid;}

   private:
      sm_chrptr type_name;
      sm_chrptr file_name;   // source file containing enum definition
      sm_chrptr lib_name;    // application library containing the source file
      int number_of_elements;
      int next_insert;
      ev_ExprEnumType enumeration_type;

      int reference_count;  // number of loaded instances of this enum
      ExprArray client_expressions; // all the expressions that use this enum

      Chrptr1dArray element_names;
      // Pointer to a list of sm_chrptr - each contains one name - index
      // corresponds to index into values[] below 

      IntArray values;

      bool valid; 
};



// Local Functions 

static void ev_enum_wrong_n_parms(const char* enum_name, int existing, int new_number, 
				  const char* file_name, const char* include_path);
static void ev_enum_element_mismatch(const char* enum_name, int index, const char* old_name,
                                     const char* new_name, const char* file_name,  
                                     const char* include_path);
static void ev_enum_value_mismatch(const char* enum_name, int index, const char* name, 
                                   int old_value, int new_value, const char* file_name, 
                                   const char* include_path);
static void makeDirList(const char* path, char* dirList);




ev_ExprEnum::
ev_ExprEnum (int new_elements, const char *new_name, ev_ExprEnumType et,
             const char *fname, const char *lname)
   : type_name (new_name, BASE_SHMINFO),
     file_name(fname, BASE_SHMINFO),
     lib_name(lname, BASE_SHMINFO),
     number_of_elements(new_elements),
     next_insert(0),
     enumeration_type (et),
     reference_count(1),
     client_expressions(BASE_SHMINFO),
     element_names(BASE_SHMINFO),
     values(BASE_SHMINFO, 0, 1, new_elements),
     valid(true)
{
    next_insert = 0;
    number_of_elements = new_elements;
    (void) element_names[number_of_elements]; // Sizes the array
}

ev_ExprEnum::~ev_ExprEnum()
{
  // D. Snitily, LTXsj20430: I added this destructor as part of unload cleanup.
  
  // Unload does everything except free the type name
  Unload();
  type_name.free();
}


void ev_ExprEnum::Unload()
{
  // Free the file and lib name, but keep the type name so later if the enum comes
  // back in we can reload it in the same slot
  file_name.free();
  lib_name.free();

  // Note - not compressing the arrays because the user will reload this most of the
  // time and this way we can avoid the free/realloc cycle
  // If this is called from the destructor, then the destructor of the arrays will be
  // called and it will free its array space.
  for (int i = 0; i < number_of_elements; i++) {
    element_names[i].free();
    element_names.Zap(i);
  }

  number_of_elements = 0;
  next_insert = 0;

  int numExpr = client_expressions.LargestDefined() + 1;
  for (int j = 0; j < numExpr; j++) {
    Expr *expr = client_expressions[j].dref();
    if (expr) 
      expr->SetNeedsParse();
    client_expressions[j].SetNull();
  }

  valid = false;
}


void ev_ExprEnum::Reload(int new_elements, ev_ExprEnumType et, const char *fname, 
                         const char *lname, bool resetRefCount)
{
  valid = true;
  number_of_elements = new_elements;
  enumeration_type = et;

  // 4/09 diana: At this time, the consumer of this code is the UTL_EnumMidData class.
  // If the enum is being reloaded because a new version came in that the user said
  // to use to replace what was here, then it wants to keep the reference count.
  if (resetRefCount)
    reference_count = 1;
  else
    reference_count++;

  file_name.strcpy(fname, BASE_SHMINFO);
  lib_name.strcpy(lname, BASE_SHMINFO);

  // resize the arrays
  element_names[new_elements];
  values[new_elements];
}


void ev_ExprEnum::
new_element (const char *name, int value)
{
    EV_ASSERT4 (next_insert < number_of_elements,
                "ev_ExprEnum::new_element(%s,%d):\n"
                "Internal allocation is wrong. next_insert=%d, number_of_elements=%d",
		name, value, next_insert, number_of_elements);
    values[next_insert] = value;
    element_names[next_insert].strcpy (name, BASE_SHMINFO);
    next_insert++;
}


const char *ev_ExprEnum::
GetTypeName () const
{
    return (char *) type_name;
}

const char* ev_ExprEnum::GetFileName () const
{
  return (char *)file_name;
}

const char* ev_ExprEnum::GetLibName () const
{
  return (char *)lib_name;
}

int ev_ExprEnum::
GetNumberOfElements ()
const
{
    return next_insert;
}

const char *ev_ExprEnum::
GetEnumElement (int element_index) const
{
    return (char *)(element_names[element_index]);
}

int ev_ExprEnum::
GetEnumValue (int element_index) const
{
    EV_ASSERT1 (element_index >= 0, "ev_ExprEnum::GetEnumValue(%d):\nIllegal argument value - must be >= 0!", element_index);
    EV_ASSERT2 (element_index < number_of_elements, "ev_ExprEnum::GetEnumValue (%d):\nArgument is not less than #of elements(%d)",
		element_index, number_of_elements);
    return values[element_index];
}

ev_ExprEnumType ev_ExprEnum::
GetEnumerationType () const
{
    return enumeration_type;
}


void ev_ExprEnum::AddClientExpr(Expr *expr)
{
  if (expr != NULL) {
    // I could search for an empty spot, but empty spots are only there if the enum 
    // has been removed by unloading a unso, so I'm just going to put it at the end
    int numExpr = client_expressions.LargestDefined() + 1;
    client_expressions[numExpr] = expr;
  }
}


void ev_ExprEnum::RemoveClientExpr(const Expr *expr)
{
  if (expr != NULL) {
    int numExpr = client_expressions.LargestDefined() + 1;
    for (int j = 0; j < numExpr; j++) {
      Expr *cExpr = client_expressions[j].dref();
      if (cExpr  &&  cExpr == expr) 
        client_expressions[j].SetNull();
    }
    // SPR136666 -- Compress added so list size, i.e. LargestDefined, does not keep 
    // increasing. It was causing a per-run increase in test time in a test program 
    // that was changing many many expressions that did stuff like this:
    //     "Site(TM_RESULT::TM_PASS, TM_RESULT::TM_PASS, ...)" 
    // especially when there are lots of sites.
    // There is still a performance hit that could be improved but now it is constant 
    // instead of increasing with each run.
    client_expressions.Compress();
  }
}


/***************************************************************************
			ExprEnum routines
 ***************************************************************************/
// These are the routines that are available to the world to query the Expr
// Enumerations. 

int
ev_EnumNumberOfTypes ()
{
    ExprEnumArray *enum_ptr = Expr::GetExprEnumList ();

    int return_value = enum_ptr -> LargestDefined () + 1;

    return return_value;
}


static bool ev_EnumValidIndex(int enum_index)
{
  return enum_index >= 0  &&  enum_index < ev_EnumNumberOfTypes();
}


static ev_ExprEnum* GetExprEnum(int enum_index, bool invalidOk = false)
{
  ev_ExprEnum *enumPtr = NULL;

  if (ev_EnumValidIndex(enum_index)) {
    ExprEnumArray *enum_ptr = Expr::GetExprEnumList ();
    ev_ExprEnum *ptr = enum_ptr->operator[](enum_index).dref();

    // there should not be any empty slots but it's still a good idea to check for it
    if (ptr  &&  (ptr->IsValid() || invalidOk))
      enumPtr = ptr;
  }

  return enumPtr;
}


const char *
ev_EnumTypeName (int enum_index)
{
    const char *return_value = "??";
    ev_ExprEnum *ptr = GetExprEnum(enum_index);
    if (ptr)
      return_value = ptr -> GetTypeName ();

    return return_value;
}


int
ev_EnumNumberOfElements (int enum_index)
{
    int return_value = 0;
    ev_ExprEnum *ptr = GetExprEnum(enum_index);
    if (ptr)
      return_value = ptr -> GetNumberOfElements ();

    return return_value;
}


const char *
ev_EnumGetElement (int enum_index, int element_index)
{
    const char *return_value = "??";
    ev_ExprEnum *ptr = GetExprEnum(enum_index);
    if (ptr && 
        element_index >= 0  &&  element_index < ptr->GetNumberOfElements()) 
    {
      return_value = ptr -> GetEnumElement (element_index);
    }

    return return_value;
}

const char *
ev_EnumGetFullElement (int enum_index, int element_index)
{
    const char *return_value = "??";

    if (element_index >= 0  &&  element_index < ev_EnumNumberOfElements(enum_index)) 
    {
        EV_String buffer;
	buffer.sprintf("%s%s", EV_NS(ev_EnumTypeName (enum_index)),
                       EV_NS(ev_EnumGetElement (enum_index, element_index)));
	return_value =  EV_Buffer::Submit (buffer.getString());
    }

    return return_value;
};				       /* ev_EnumGetFullElement() */


int
ev_EnumGetValue (int enum_index, int element_index)
{
    int return_value=0;
    ev_ExprEnum *ptr = GetExprEnum(enum_index);
    if (ptr && 
        element_index >= 0 && element_index < ptr->GetNumberOfElements())
    {
      return_value = ptr -> GetEnumValue (element_index);
    }

    return return_value;
};				       /* ev_EnumGetValue() */


// Expect a string of form "type:element" where type is an existing enumeration
// type name, and element is an element in that enumeration. The : is
// literal. Return the value for that element, and return the index for this
// type in enum_index. 
int
ev_EnumLookup (const char *enum_string, int &enum_index)
{
    char type_string[200];
    char element_string[200];

    // Break into two separate strings - the type and the elementn
    strcpy (type_string, enum_string);// Make a copy to work with
    char *colon_ptr = strchr (type_string, ':');
    // Find the separating ':' - change that to a \0 to terminate the
    // type_string, the element_string starts at the next character. 

    if (colon_ptr == NULL)
        // No colon found - syntax error
    {
	enum_index = -1;
	return -1;
    }
    strcpy (element_string, colon_ptr + 1);

    *(colon_ptr + 1) = '\0'; // Terminate after the ':'

    enum_index = ev_EnumTypeLookup (type_string);
    if (enum_index == -1)
    {
	enum_index = -1;
	return -1;
    }

    // Now do a lookup on the type_string
    int dummy=0;
    int value = ev_EnumElementLookup (enum_index, element_string, dummy);

    if (dummy == -1)
    {
	enum_index = -1;
	return -1;
    }

    return value;

}

// Given the enumeration type name - return its index.
int ev_EnumTypeLookup(const char *type_name)
{
  bool is_valid = false;
  int index = ev_EnumTypeLookup(type_name, is_valid);
  if (is_valid)
    return index;
  else 
    return -1;
}

// this one will return the index even for an invalid entry
// this allows the enum mid data to reload the enum into the previous slot
int ev_EnumTypeLookup (const char *type_name, bool &is_valid)
{
  int index = -1;
  is_valid = false;

  if (type_name != NULL) {
    int num = ev_EnumNumberOfTypes();
    for (int ii = 0; ii < num  &&  index == -1;  ii++) {
      ExprEnumArray *enum_ptr = Expr::GetExprEnumList ();
      ev_ExprEnum *ptr = enum_ptr->operator[](ii).dref();

      if (ptr  &&  strcmp(type_name, ptr->GetTypeName()) == 0) {
        is_valid = ptr->IsValid();
        index = ii;
      }
    }
  }

  // Got here for a NULL name or by exhausting the for loop without finding a
  // match. Return error condition. 
  return index;
}



// For this enumeration (enum_index), do a search for the element
// element_string. Return its value and stuff its index into element_index. 
int
ev_EnumElementLookup (int enum_index, const char *element_string, int &element_index)
{
    int numElements = ev_EnumNumberOfElements (enum_index);
    for (int ii = 0; ii < numElements; ii++)
    {
	if (strcmp (element_string, ev_EnumGetElement (enum_index, ii)) == 0)
        {
	    // Found a match
	    element_index = ii;
	    return ev_EnumGetValue (enum_index, element_index);
	}
    }

    // Got here by exhausting the for loop without finding a match. Return error
    // condition. 
    element_index = -1;
    return -1;
}



// For this enumeration (enum_index), do a search for the element with the
// indicated value. Returns its index. 
int
ev_EnumValueLookup (int enum_index, int value)
{
    int numElements = ev_EnumNumberOfElements (enum_index);
    for (int ii = 0; ii < numElements; ii++)
    {
	if (value == ev_EnumGetValue (enum_index, ii))
	    return ii;
    }

    // Got here by exhausting the for loop without finding a match. Return error
    // condition. 
    return -1;
}



// Returns an enum_index.
int
ev_EnumCreateType (const char *type_name, int max_number_of_elements, 
                   ev_ExprEnumType et, const char *file_name, const char *lib_name)
{
    // Verify that it ends with a ':'
    if (type_name[strlen (type_name) - 1] != ':')
	return -1;
    // Verify that the name does not already exist as a type name.
    if (ev_EnumTypeLookup (type_name) != -1)
	return -1;

    // Create an new ev_ExprEnum in shared memory.
    ExprEnumArray *enum_list = Expr::GetExprEnumList ();
    int enum_index = 0;

    // diana 4/2009 -- This use to find the first empty slot. Not sure why it was
    // like that since before there was no way to have an empty slot except at the
    // end of the table. With my new updates that allow an enumeration to be removed
    // from the table there are still no empty slots in the middle. Change this to
    // avoid that confusion.
    enum_index = ev_EnumNumberOfTypes();

    ev_ExprEnum *ep = new(BASE_SHMINFO) ev_ExprEnum(max_number_of_elements,type_name, 
                                                    et, file_name, lib_name);
    enum_list->operator[](enum_index) = ep;

    // Put pointer to the new ev_ExprEnum into the ShmptrArray.
    return enum_index;

}

// Add a new element into an existing enum type. enum_index must be valid. You
// must supply both element_name and element_value - both must be unique within
// this enum type. 
void
ev_EnumAddElement (int enum_index, const char *element_name, int element_value)
{
    if (element_name == NULL) return;

    ev_ExprEnum *ptr = GetExprEnum(enum_index);
    if (ptr)
      ptr -> new_element (element_name, element_value);

}

ev_ExprEnumType 
ev_EnumGetType (int enum_index)
{
  ev_ExprEnumType enumType = NotDefined;
  ev_ExprEnum *ptr = GetExprEnum(enum_index);
  if (ptr)
    enumType = ptr -> GetEnumerationType ();

  return enumType;
}


const char* ev_EnumGetFileName(int enum_index)
{
  const char *fname = NULL;
  ev_ExprEnum *ptr = GetExprEnum(enum_index);
  if (ptr)
    fname = ptr->GetFileName();
  return fname;
}


const char* ev_EnumGetLibName(int enum_index)
{
  const char *lname = NULL;
  ev_ExprEnum *ptr = GetExprEnum(enum_index);
  if (ptr)
    lname = ptr->GetLibName();
  return lname;
}


void ev_EnumIncrRefCount(int enum_index)
{
  ev_ExprEnum *ptr = GetExprEnum(enum_index);
  if (ptr)
    ptr->IncrRefCount();
}


int ev_EnumDecrRefCount(int enum_index)
{
  int refCount = -1;

  ev_ExprEnum *ptr = GetExprEnum(enum_index);
  if (ptr)
    refCount = ptr->DecrRefCount();

  return refCount;
}


void ev_EnumAddClientExpr(int enum_index, Expr *expr)
{
  ev_ExprEnum *ptr = GetExprEnum(enum_index);
  if (ptr)
    ptr->AddClientExpr(expr);
}


void ev_EnumRemoveClientExpr(int enum_index, const Expr *expr)
{
  ev_ExprEnum *ptr = GetExprEnum(enum_index);
  if (ptr)
    ptr->RemoveClientExpr(expr);
}


void ev_EnumRemoveType(int enum_index)
{
  ev_ExprEnum *ptr = GetExprEnum(enum_index);
  if (ptr)
    ptr->Unload();
}


bool ev_EnumReloadType(int enum_index, int max_number_of_elements, ev_ExprEnumType et,
                       const char *file_name, const char *lib_name, bool resetRefCount)
{
  bool ok = false;
  ev_ExprEnum *ptr = GetExprEnum(enum_index, true);

  // don't allow reload of a valid enum
  if (ptr  &&  !ptr->IsValid()) {
    ok = true;

    ptr->Reload(max_number_of_elements, et, file_name, lib_name, resetRefCount);
  }
  return ok;
}


/***************************************************************************
			Destruction
 ***************************************************************************/

void Expr::DestructEnumList()
{
  // D. Snitily, LTXsj20430: I added this function so the TestProg destructor could
  // call it... had to add ev_ExprEnum destructor too.
  // Jan. 2003, also added ev_ExprEnum::operator delete and cleaned up code below to
  // work properly.
  
  ExprEnumArray &enum_list = *Expr::GetExprEnumList();
  int size = enum_list.LargestDefined() + 1;
  for (int i = 0; i < size; i++) {
    ev_ExprEnum *enum_ptr = (ev_ExprEnum *)(enum_list[i].dref());
    if (enum_ptr) {
      delete enum_ptr;
      enum_list.Zap(i);
    }
  }
}

/***************************************************************************
			Initialization and file scanning
 ***************************************************************************/

static int line_number;
// Scan the input and return the next token. Tokens here are either identifiers,
// letters, otherwise single characters (such as '+', '{', ';', etc.). White
// space is consumed here. #includes are NOT followed! This is implemented as a
// state machine. 
static char *
get_next_token (FILE * fp)
{
    static char ret_buf[200];
    int index = 0;

    int ch = 0;

    ret_buf[0] = 0;
    int state = 0;

    while (1)
        // will return when a token is found
    {
	ch = getc (fp);
	if (ch == '\n')
	    line_number++;
	switch (state)
        {
          case 0:
            // start state - nothing or whitespace only has been encountered
	    if (ch == EOF)
		return NULL;
	    if ((ch == ' ') || (ch == '\t') || (ch == '\n'))
		state = 0; // whitespace
	    else if (ch == '/')
		state = 1;
	    else if (isalpha (ch) || (ch == '_'))
            {
		ret_buf[0] = ch;
		index = 1;
		state = 5;
	    }
	    else if (isdigit (ch) || (ch == '.'))
            {
		ret_buf[0] = ch;
		index = 1;
		state = 6;
	    }
	    else
                // return single character
            {
		ret_buf[0] = ch;
		ret_buf[1] = '\0';
		return ret_buf;
	    }
	    break;
          case 1:
            // found initial '/' - is this a comment?
	    if (ch == '*')
		state = 2;
	    else if (ch == '/')
		state = 3;
	    else
                // return it as a single character token
            {
		ret_buf[0] = '/';
		ret_buf[1] = '\0';
		return ret_buf;
	    }
	    break;
          case 2:
            // initial start of comment found in whitespace - eat up everything
            // until a '*' (possibly precedding '/') is found 
	    if (ch == '*')
		state = 4;
	    // else stay in comment
	    break;
          case 3:
            // initial // found in whitespace - eat up everything until a '\n'
	    if (ch == '\n')
		state = 0; // end of comment
            // else stay in comment
	    break;
          case 4:
            // a '*' found in a start of comment
	    if (ch == '/')// end of comment
		state = 0;
	    else if (ch != '*')
		state = 2;
            // if == '*' then stay here
	    break;
          case 5:
            // Initial [a-zA-Z_] found (an identifier)
	    if (isalpha (ch) || (ch == '_') || isdigit (ch))
                // legal identifier character?
            {
		ret_buf[index++] = ch; // stay in this state
            }
	    else
            {
		ungetc (ch, fp); // put character back for next time
		if (ch == '\n')
		    line_number--;
		ret_buf[index] = '\0';
		return ret_buf;
	    }
	    break;
          case 6:
            // Initial [0-9.] found (a value)
	    if (isxdigit (ch)
                || (ch == '.')
                || (ch == 'x')
                || (ch == 'X'))
                // Help - probably guarentee that a number has at most 1 '.'
            {
		ret_buf[index++] = ch; // stay in this state
            }
	    else
            {
		ungetc (ch, fp);
		if (ch == '\n')
		    line_number--;
		ret_buf[index] = '\0';
		return ret_buf;
	    }
	    break;
          default: // How do you get here?
	    fprintf (stderr, "ERROR: %s %d: state=%d\n", EV_NS(__FILE__), __LINE__, state);
	    tr_assert (0);
	    break;
	}
    }
}



// boolean - returns whether or not the string is a C identifier (i.e. starts
// with a letter or underscore, contains letters, underscores and digits). 
static int
isname (const char *string)
{
    if ((string == NULL) || (*string == '\0'))
	return 0;
    for (int ii = 0; string[ii]; ii++)
    {
	if (isdigit (string[ii]) && (ii != 0))
	    continue;
	if (isalpha (string[ii]))
	    continue;
	if (string[ii] == '_')
	    continue;
	return 0;
    }
    return 1;
}

static int
ishexnumber (const char *string)
{
    int ii = 0;
    for (ii = 0; string[ii]; ii++)
    {
	if (!isxdigit (string[ii])
            && (string[ii] != '.')
            && (string[ii] != '-')
            && (string[ii] != 'x')
            && (string[ii] != 'X'))
        {
	    return 0; // failed
        }
    }
    return ii > 0;
}


/***************************************************************************
			Class temp_enums
 ***************************************************************************/

// A class used only during initializations. This class holds the information as
// it is read from a file. After all information is acquired for an enumeration
// type, then shared memory may be allocated, and this information copied into
// shared memory. This class exists as an optimization so that we don't
// continually realloc shared memory during read-in from a file. 

#define MAX_ENUM_VALUES 500
class temp_enums
{
  public:
    temp_enums ();
    ~temp_enums ();
    void set_type_name (const char *);
    void set_enum_name (const char *);
    void set_enum_value (const char *);
    void accept (ev_ExprEnumType et = NotDefined, const char *file_name = NULL, const char *include_path = NULL);
    void init ();
  private:
    char *name;
    int index; // increment before using (value is number of elements -1)
    int values[MAX_ENUM_VALUES];
    char *element_names[MAX_ENUM_VALUES];
    int previous_value;
};

temp_enums::
temp_enums ()
{
    name = NULL;
    for (int ii = 0; ii < MAX_ENUM_VALUES; ii++)
	element_names[ii] = NULL;
    previous_value = -1;
    index = -1;
};

temp_enums::
~temp_enums ()
{
    if (name)
	free (name);
    for (int ii = 0; ii < MAX_ENUM_VALUES; ii++)
    {
	if (element_names[ii])
	    free (element_names[ii]);
    }
}

void temp_enums::
set_type_name (const char *string)
{
    tr_assert (name == NULL);
    name = (char *) malloc (strlen (string) + 1);
    tr_assert (name != NULL);
    strcpy (name, string);
};

// Transfer information from this class into shared memory (the ev_ExprEnum class).
void temp_enums::
accept (ev_ExprEnumType et, const char *file_name, const char *include_path)
{
    tr_assert (name != NULL);
    int enum_index = 0;

    if ((enum_index = ev_EnumTypeLookup (name)) == -1)
        // Does a enum of this type exist?
    {
        // No - create it here
	enum_index = ev_EnumCreateType (name, index + 1, et);

	for (int ii = 0; ii <= index; ii++)
        {
	    tr_assert (element_names[ii] != NULL);
	    ev_EnumAddElement (enum_index, element_names[ii], values[ii]);
	}
    }
    else
        // Already exists - so verify it is identical
    {
      int local_index = index + 1;
      if (ev_EnumNumberOfElements (enum_index) != (index + 1)){
	    ev_enum_wrong_n_parms (name, ev_EnumNumberOfElements (enum_index), index + 1, file_name, include_path);
	    // set the local_index to the value that is less.
	    // This logic is added so that we don't try to get the elements
	    // that don't exist and thereby avoid NullPointerRead.
	    if(ev_EnumNumberOfElements (enum_index) < (index + 1))
	      local_index = ev_EnumNumberOfElements (enum_index);
      }
      for (int ii = 0; ii < local_index; ii++)
        {
	    if (strcmp (EV_NS(element_names[ii]), EV_NS(ev_EnumGetElement (enum_index, ii))) != 0)
		ev_enum_element_mismatch (name, ii, ev_EnumGetElement (enum_index, ii), element_names[ii], file_name, include_path);
	    if (values[ii] != ev_EnumGetValue (enum_index, ii))
		ev_enum_value_mismatch (name, enum_index, element_names[ii], ev_EnumGetValue (enum_index, ii), values[ii], file_name, include_path);

	}
    }

    free (name);
    name = NULL;
    for (int ii = 0; ii <= index; ii++)
    {
	tr_assert (element_names[ii] != NULL);
	free (element_names[ii]);
	element_names[ii] = NULL;
    }
}

void temp_enums::
set_enum_name (const char *string)
{
    index++;
    //make sure it does not overflow
    tr_assert (index < MAX_ENUM_VALUES);
    previous_value += 1;
    //just make sure the memory is not there
    if (element_names[index])
        free (element_names[index]);
    element_names[index] = (char *) malloc (strlen (string) + 1);
    tr_assert (element_names[index] != NULL);
    strcpy (element_names[index], string);
    values[index] = previous_value;
}

void temp_enums::
set_enum_value (const char *string)
{
    previous_value = (int)strtol (string, NULL, 0);
    values[index] = previous_value;
}

void temp_enums::
init ()
{
    previous_value = -1;
    index = -1;
}


/////////////////////////////////////////////////////////////////////////////
//			Initialization
/////////////////////////////////////////////////////////////////////////////

// Parsing for C/C++ enum statements - want to scan C/C++ source and read in the
// enumerations and their values. Use a state machine here. Different states
// represent different conditions in scanning, for example state 0 is start
// state, state 4 is inside the enumeration list looking for the next
// enumeration, etc. Actions take place on the transitions from one state to
// another. The states pretty much define only what the legal input is. NOTE:
// this does not run cpp first! This may be a problem in some applications
// (e.g. #includes are not followed, #defines are not substituted).
void
ev_EnumInit (const char *base_file, ev_ExprEnumType et)
{
    temp_enums enums;

    for (int ii = 1;; ii++)
        // loop through all files in ENV_INCLUDE_PATH that are named base_file
    {
	char *include_path = (char *) getenv ("ENV_INCLUDE_PATH");
	char *file_name = (char *) ev_find_n_file (include_path,
                                                   base_file,
                                                   ii);
        // Finds the next base_file in the path

	if (file_name == NULL)
	    break;

	FILE *fptr = NULL;

	if ((fptr = fopen (file_name, "r")) == NULL)
        {
	    fprintf (stderr,
                     "ev_EnumInit(%s): %s exists - but can't be opened for reading! [%s,%d]\n",
                     EV_NS(base_file), EV_NS(file_name), EV_NS(__FILE__), __LINE__);
	    continue;
	}

	char *token = NULL; // The current symbol scanned from the input file
	boolean typedef_flag = FALSE;
        // boolean - indicates whether or not the enumeration is within a
        // typedef. If not, then the name is the name of the enumeration, if
        // yes, then the name is the name of the typedef. This is necessary only
        // in the case of "typedef enum XXX { ... } YYY;" - which name to use
        // XXX or YYY? We are using YYY since XXX is optional. However in "enum
        // XXX { ... } YYY;" we use the name XXX (since YYY is here a name of a
        // variable). HELP - XXX is still optional - in that case we should
        // probably ignore the enumeration altogether. 
	int state = 0;

	line_number = 1;
	while ((token = get_next_token (fptr)) != NULL)
            // Gets next symbol from the input file.
        {
	    switch (state)
            {
              case 0:
                // start state - look either for typedef (goto 1) or enum
                // (goto 2) else stay at 0 
		typedef_flag = FALSE;
		enums.init ();
                
		if (strcmp ("typedef", token) == 0)
		    state = 1;
		else if (strcmp ("enum", token) == 0)
		    state = 2;
		else
		    state = 0;
		break;
              case 1:
                // found typedef - look for enum (goto 2) else goto 0 
		if (strcmp ("enum", token) == 0)
                {
		    state = 2;
		    typedef_flag = TRUE; // means found a typedef enum
		}
		else
		    state = 0;
		break;
              case 2:
                // found enum (possibly precedded by typedef) - look for name
                // (goto 3) or { (goto 4) else error 
		if (isname (token))
                {
		    if (typedef_flag == FALSE)
                    {
			enums.set_type_name (strcat (token, ":"));
		    }
		    state = 3;
		}
		else if (strcmp ("{", token) == 0)
		    state = 4;
		else
                {
		    fprintf (stderr,
                             "Error in initializing enumerations: line %d in %s - token %s\n",
                             line_number, EV_NS(file_name), EV_NS(token));
		    state = 0;
		}
		break;
              case 3:
                // found enum (possibly preceded by typedef) and name - look for
                // { (goto 4), , or ; (goto 0) else error 
                if (strcmp ("{", token) == 0)
		    state = 4;
		else if (strcmp (",", token) == 0)
		    state = 0;
		else if (strcmp (";", token) == 0)
		    state = 0;
		else
                {
		    fprintf (stderr,
                             "Error in initializing enumerations: line %d in %s - token %s\n",
                             line_number, EV_NS(file_name), EV_NS(token));
		    state = 0;
		}
		break;
              case 4:
                // in enum list - look for next name (goto 5) or } (case 8)
		if (isname (token))
                {
		    enums.set_enum_name (token);
		    state = 5;
		}
		else if (strcmp ("}", token) == 0)
		    state = 8;
		else
                {
		    fprintf (stderr,
                             "Error in initializing enumerations: line %d in %s - token %s\n",
                             line_number, EV_NS(file_name), EV_NS(token));
		    state = 0;
		}
		break;
              case 5:
                // in enum list, found name - look for a comma (case 4), = (case
                // 6) or } (case 8) 
		if (strcmp (",", token) == 0)
		    state = 4;
		else if (strcmp ("=", token) == 0)
		    state = 6;
		else if (strcmp ("}", token) == 0)
		    state = 8;
		else
                {
		    fprintf (stderr,
                             "Error in initializing enumerations: line %d in %s - token %s\n",
                             line_number, EV_NS(file_name), EV_NS(token));
		    state = 0;
		}
		break;
              case 6:
                // in enum list, found name and = - look for value (case 7)
		if (ishexnumber (token))
                {
		    enums.set_enum_value (token);
		    state = 7;
		}
		else
                {
		    state = 0;
		}
		break;
              case 7:
                // in enum list, found name = value - look for comma (case 4) or
                // } (case 8) 
		if (strcmp (",", token) == 0)
		    state = 4;
		else if (strcmp ("}", token) == 0)
		    state = 8;
		else
                {
		    fprintf (stderr,
                             "Error in initializing enumerations: line %d in %s - token %s\n",
                             line_number, EV_NS(file_name), EV_NS(token));
		    state = 0;
		}
		break;
              case 8:
                // found terminating } of enum list - look for name (case 9) or
                // ; (case 0) 
		if (isname (token))
                {
		    if (typedef_flag == TRUE)
                    {
			enums.set_type_name (strcat (token, ":"));
		    }
		    state = 9;
		}
		else if (strcmp (";", token) == 0)
                {
                    // Accept what we have
		    enums.accept (et, file_name, include_path);
		    state = 0;
		}
		else
                {
		    fprintf (stderr,
                             "Error in initializing enumerations: line %d in %s - token %s\n",
                             line_number, EV_NS(file_name), EV_NS(token));
		    state = 0;
		}
		break;
              case 9:
                // found name after terminating } of enum list - look for ;
                // (case 0) 
		if (strcmp (";", token) == 0)
                {
		    enums.accept (et, file_name, include_path);
		    state = 0;
		}
		else
                {
		    fprintf (stderr,
                             "Error in initializing enumerations: line %d in %s - token %s\n",
                             line_number, EV_NS(file_name), EV_NS(token));
		    state = 0;
		}
		break;
              default:
                {
                    fprintf (stderr,
                             "Error in initializing enumerations: line %d in %s - token %s\n",
                             line_number, EV_NS(file_name), EV_NS(token));
                    state = 0;
                }
                break;
	    }
	}
        fclose(fptr);
    }

    // Inform the test program that the 
    EV_CURTP->SetExprSystemEnumsLoaded();
}


boolean delay = TRUE;

/*-------------------------------------------
        ev_enum_wrong_n_parms()
  -------------------------------------------*/

static void ev_enum_wrong_n_parms(const char* enum_name, int existing, int new_number, 
				  const char* file_name, const char* include_path)
{
  char dirList[PATH_MAX];

  makeDirList(include_path, dirList);

  if (delay) {
    sleep(5);
    delay = 0;
  }

  tr_error_handler(EVERROR, EXPR, TR, "EXPR_ENUM_PARM_N", 0, __FILE__, -1,
                   EV_NS(enum_name), EV_NS(file_name), line_number, existing, new_number, 
                   EV_NS(enum_name), EV_NS(dirList));
}


/*-------------------------------------------
        ev_enum_element_mismatch()
  -------------------------------------------*/

static void ev_enum_element_mismatch(const char* enum_name, int index,
				     const char* old_name, const char* new_name,
				     const char* file_name, const char* include_path)
{
  char dirList[PATH_MAX];

  makeDirList(include_path, dirList);

  if (delay) {
    sleep(5);
    delay = 0;
  }

  tr_error_handler(EVERROR, EXPR, TR, "EXPR_ENUM_E_MATCH", 0, __FILE__, -1,
                   EV_NS(enum_name), EV_NS(file_name), line_number,
                   index, EV_NS(new_name), EV_NS(old_name), EV_NS(enum_name), 
                   EV_NS(dirList));
}


/*-------------------------------------------
        ev_enum_value_mismatch()
  -------------------------------------------*/

static void ev_enum_value_mismatch(const char* enum_name, int index, const char* name, 
				   int old_value, int new_value, const char* file_name,
				   const char* include_path)
{
  char dirList[PATH_MAX];

  makeDirList(include_path, dirList);

  if (delay) {
    sleep(5);
    delay = 0;
  }

  tr_error_handler(EVERROR, EXPR, TR, "EXPR_ENUM_V_MATCH", 0, __FILE__, -1,
                   EV_NS(enum_name), EV_NS(file_name), line_number,
                   index, EV_NS(name), old_value, new_value, EV_NS(enum_name), 
                   EV_NS(dirList));
}


static void makeDirList(const char* path, char* dirList)
{
  const char* p = path;
  const char* q;

  if (p) {

    for (*dirList = 0; (q = strchr(p, ':')) != 0; p = q + 1) {
      strcat(dirList, "\t");
      strncat(dirList, p, q - p);
      strcat(dirList, "\n");
    }

    if (p) {
      strcat(dirList, "\t");
      strcat(dirList, p);
      strcat(dirList, "\n");
    }
  }
  else
    *dirList = 0;
}
