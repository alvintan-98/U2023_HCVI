 
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: <name and brief description>

	Created: <date and author>

	Purpose: <a description for someone who doesn't know what
		this module does, or why it was developed>

	Example: <show how it is used>

	Performance: <time and / or space measurements>

	Bugs:	<if you know any, describe them here>

	Limitations & Side effects: <cautions to the user>

	Coding and Maintenance Information: <notes to however may maintain this>

	History:
	  Update: Shelley Jeng. Oct.8, 1993, 
	          add SetNumOfElements() and SetArray() to support dynamic columns.


***************************************************************************/
#include <TestProg.hxx>

EV_ArrayArg::EV_ArrayArg()
   : PhysicalSize (0),
     NumOfElements(0),
     IsIn(TRUE),
     array(NULL),
     MultiValued( FALSE )
{
}

EV_ArrayArg::~EV_ArrayArg()
{
}

boolean EV_ArrayArg::
Internal_Alloc(int32 num_of_elements, int32 size_of_element)
{
    boolean rval = FALSE; 
    if (num_of_elements >= 0 && size_of_element >= 0)
    {
	if (num_of_elements > PhysicalSize || array == NULL)
	{
	    PhysicalSize = num_of_elements;

	    delete_array();
	    array = new char[PhysicalSize * size_of_element];
            memset( array, 0, PhysicalSize * size_of_element );
	    rval  = TRUE; 
	}
	if (array)
	    NumOfElements = num_of_elements;				    
    }
    return rval;
}


void EV_ArrayArg::
SetNumOfElements(int number)
{
    NumOfElements = (int32) number;
}

boolean EV_ArrayArg::
IsMultiValued() const
{
    return MultiValued;
}

EV_FloatArray::~EV_FloatArray()
{
    if (unit)
    {
	for (int i = 0; i < PhysicalSize; i++)
           free( unit[i] );
	delete[] unit;
    }
    unit = NULL; 
    delete_array();
}

void EV_FloatArray::
Alloc(int num_of_elements) 
{
    // LTXun01562 Ev_exec crashes when a column in a testtool is copied. 4-28-99 VG
    // the function Internal_Alloc() changes NumOfElements and is then used!
    int old_physical_size = PhysicalSize;
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(tr_float_t)))
    {
	// The array was reallocated
	if (unit)
	{
	    for (int i = 0; i < old_physical_size; i++)
		if (unit[i]) free (unit[i]);
	    delete[] unit;
            unit = NULL;
	}
	unit              = new char*[num_of_elements];
        for ( int i = 0; i < num_of_elements; i++ )
            unit[i]       = NULL;
	tr_float_t* l_array = GetArray(); 
	for (int ii=0; ii < num_of_elements; ii++)
	{
	    SetUnit(ii, "");
	    l_array[ii] = TR_NO_FLOAT; 
	}
    }
}

void EV_FloatArray::
MultiAlloc(int num_of_elements) 
{
    // LTXun01562 Ev_exec crashes when a column in a testtool is copied. 4-28-99 VG
    // the function Internal_Alloc() changes NumOfElements and is then used!
    int old_physical_size = PhysicalSize;
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(ev_multi_float)))
    {
	if (unit)
	{
	    for (int i = 0; i < old_physical_size; i++)
		if (unit[i]) free (unit[i]);
	    delete[] unit;
            unit = NULL;
	}
	unit = new char*[num_of_elements];
        for ( int j = 0; j < num_of_elements; j++ )
            unit[j]           = NULL;
        ev_multi_float* l_array = GetMultiArray(); 
	for (int i=0; i < num_of_elements; i++)
	{
	    SetUnit(i, "");
	    l_array[i] = ev_multi_float::NIL;
	}
    }
}


void EV_FloatArray::
SetUnit (int index, const char* u)
{
    tr_assert (index < NumOfElements);
    if (unit[index] != NULL)
    {
	free (unit[index]);
	unit[index] = NULL;
    }
    if (u != NULL)
	unit[index] = strdup(u);
    else
	unit[index] = strdup("");
}

void EV_FloatArray::
delete_array()
{
    if (array != NULL)
    {
        // now delete the array held in the base class since we know it's an array of Floats
        tr_float_t* ar = GetArray();
        delete[] ar;
        array = NULL;
    }
}

void EV_IntArray::delete_array()
{
	if( array != NULL )
	{
		// delete the array held in the base class here since we know it's an array of ints
		int32* ar = GetArray();
		delete[] ar;
		array = NULL;
	}
}

void EV_IntArray::
Alloc(int num_of_elements) 
{ 
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(int32)))
    {
	int* l_array = GetArray(); 
	for (int ii = 0; ii < num_of_elements; ii++)
	    l_array[ii] = TR_NO_INT;
    }
}

void EV_IntArray::
MultiAlloc(int num_of_elements) 
{ 
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(ev_multi_int32)))
    {
	ev_multi_int32* l_array = GetMultiArray(); 
	for (int ii = 0; ii < num_of_elements; ii++)
	    l_array[ii] = ev_multi_int32::NIL;
    }
}


#if (PHASE_EXEC_LIB || PHASE_EXEC_TOOLS)
void
EV_PinArray::delete_array()
{
	if( array )
	{
		// delete the array held in the base class here since we know it's an array of Pgids
		evc_Pgid *ar = GetArray();
		delete[] ar;
		array = NULL;
	}
}

void EV_PinArray::
Alloc(int num_of_elements) 
{ 
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(evc_Pgid)))
    {
	evc_Pgid* l_array = GetArray(); 
	for (int ii = 0; ii < num_of_elements; ii++)
	    l_array[ii] = (int)EV_Pgid::NIL;
    }
}

void EV_PinArray::
MultiAlloc(int num_of_elements) 
{ 
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(ev_multi_evc_Pgid)))
    {
	ev_multi_evc_Pgid* l_array = GetMultiArray();
	ev_multi_evc_Pgid default_val;
	for (int ii = 0; ii < num_of_elements; ii++)
	    l_array[ii] = default_val;
    }
}


void
EV_ArrayIdArray::delete_array()
{
	if(array != NULL)
	{
		// delete the base class array here since we know it's type
		evc_ArrayId* ar = GetArray();
      		for (int ii = 0; ii < NumOfElements; ii++)
			delete &ar[ii];
		array = NULL;
	}
}

void EV_ArrayIdArray::Alloc(int num_of_elements)
{
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(evc_ArrayId)))
    {
      // Call the evc_ArrayId::new function for each element in the array.
      // This version of new does not actually allocate any memory - it just
      // passes back out the pointer that was passed in. But the constructor will
      // then be called for that memory so that the evc_ArrayId is properly
      // initialized.
      evc_ArrayId* array_arg = (evc_ArrayId*)EV_ArrayArg::GetArray();
      for (int ii = 0; ii < num_of_elements; ii++)
	new(&array_arg[ii]) evc_ArrayId(FALSE);
    }
}

void EV_ArrayIdArray::MultiAlloc(int num_of_elements)
{
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(ev_multi_evc_ArrayId)))
    {
      // Call the ev_multi_evc_ArrayId::new function for each element in the array.
      // This version of new does not actually allocate any memory - it just
      // passes back out the pointer that was passed in. But the constructor will
      // then be called for that memory so that the ev_multi_evc_ArrayId is properly
      // initialized.
      ev_multi_evc_ArrayId* array_arg = (ev_multi_evc_ArrayId*)EV_ArrayArg::GetArray(); 
      for (int ii = 0; ii < num_of_elements; ii++)
	new(&array_arg[ii]) ev_multi_evc_ArrayId(FALSE);
    }
}

//------------------------------------------------------------------------------
#endif


void
EV_ObjectArray::delete_array()
{
	if( array != NULL )
	{
		BaseSymbol **ar = GetArray();
		delete[] ar;
		array = NULL;
	}
}

void EV_ObjectArray::
Alloc(int num_of_elements) 
{ 
    if (EV_ArrayArg::Internal_Alloc(num_of_elements, sizeof(BaseSymbol *)))
    {
	BaseSymbol** l_array = GetArray(); 
	for (int ii = 0; ii < num_of_elements; ii++)
	    l_array[ii] = NULL;
    }
}


void
EV_StringArray::delete_array()
{
	if( array != NULL )
	{
		char** char_array = GetArray();
		for (int num = 0; num < PhysicalSize; num++)
	    		delete char_array[num];
    		delete[] char_array;
    		array = NULL;
	}
}

void EV_StringArray::Alloc (int num_of_elements, int str_len)
{
    if (num_of_elements >=0 && str_len >= 0)
    {
	// create the char* pointer array
	if (num_of_elements > PhysicalSize || array == NULL) 
	{
	    delete_array();

	    PhysicalSize = num_of_elements;
	    array	 = new char* [PhysicalSize]; 
	    if (array)
	    {
		char** char_array = GetArray();
		for (int num=0; num < PhysicalSize; num++)
		    char_array[num] = new char[str_len * sizeof (char)];
	    }
	}
	if (array)
	    NumOfElements = num_of_elements;				    
    }
}
/*
void EV_StringArray::MultiAlloc (int num_of_elements, int string_length)
{
    ev_SiteInfo enabled_sites;
    const ev_SiteNumber* site_list;
    int site = 0;
    ev_SiteNumber site_no;
    
    if (num_of_elements >=0 && string_length >= 0)
    {
	// create the char* pointer array
	if (num_of_elements > PhysicalSize || array == NULL) 
	{
	    enabled_sites = EV_CURTP->GetEnabledSites();
	    site_list	  = enabled_sites.GetSiteList();
	    
	    if (array)
	    {
		ev_multi_ev_char_ptr* char_array = GetMultiArray();
		for (int num=0; num < PhysicalSize; num++)
		{
		    site = 0;
		    site_no     = site_list[site++];
		    while (site_no != ev_NoSite)
		    {
			delete char_array[num][site_no];
			site_no	= site_list[site++];
		    }
		}
		delete array;
	    }

	    PhysicalSize = num_of_elements;
	    array	 = new ev_multi_ev_char_ptr* [PhysicalSize]; 
	    if (array)
	    {
		ev_multi_ev_char_ptr* char_array = GetMultiArray();
		for (int num=0; num < PhysicalSize; num++)
		{
		    site = 0;
		    site_no     = site_list[site++];
		    while (site_no != ev_NoSite)
		    {
			char_array[num][site_no] = (char *)new char[string_length * sizeof (char)];
			site_no	= site_list[site++];
		    }
		}
	    }
	}
	if (array)
	    NumOfElements = num_of_elements;				    
    }
}
*/


/*
ev_multi_ev_char_ptr* EV_StringArray::
GetMultiArray()
{
    return (ev_multi_ev_char_ptr*)EV_ArrayArg::GetArray();     
}
char* EV_StringArray::
GetString(int which, int site) 
{ 
    return (char *) (GetMultiArray()[which][site]);
}
*/

/*
int EV_StringArray::
strlen(int which, int site) 
{ 
    return ::strlen(GetString(which, site)); 
}
*/

//------------------------------------------------------------------------------

void
EV_ArgStrArray::delete_array()
{
   if( IsMultiValued() )
   {
      ev_multi_str* strAry = GetMultiArray();
      if( strAry ) delete[] strAry;
   }
   else
   {
      EV_String* strAry = GetArray();
      if( strAry ) delete[] strAry;
   }
   array = NULL;
}

//------------------------------------------------------------------------------
void EV_ArgStrArray::Alloc( int the_elements )
{
   if( the_elements >= 0 )
   {
      if(( the_elements > PhysicalSize ) || ( array == NULL ))
      {
	 PhysicalSize = the_elements;
	 delete_array();
	 EV_String* ary = new EV_String[the_elements];
	 for( int ii = 0; ii < the_elements; ii++ ) ary[ii] = NULL;
	 array = ( void* )ary;
      }
      if( array ) NumOfElements = the_elements;
   }
} // EV_ArgStrArray::Alloc */

//------------------------------------------------------------------------------
void EV_ArgStrArray::MultiAlloc( int the_elements )
{
   if( the_elements >= 0 )
   {
      if(( the_elements > PhysicalSize ) || ( array == NULL ))
      {
	 PhysicalSize = the_elements;
	 delete_array();
	 array = ( void* ) new ev_multi_str[the_elements];
      }
      if( array ) NumOfElements = the_elements;
   }
} // EV_ArgStrArray::MultiAlloc */

//------------------------------------------------------------------------------
EV_String* EV_ArgStrArray::GetArray( void )
{
   return(( EV_String* )EV_ArrayArg::GetArray() );
} // EV_ArgStrArray::GetArray */

//------------------------------------------------------------------------------
ev_multi_str* EV_ArgStrArray::GetMultiArray( void )
{
   return(( ev_multi_str* )EV_ArrayArg::GetArray() );
} // EV_ArgStrArray::GetMultiArray */

EV_Float::EV_Float() : fval (TR_NO_FLOAT)
{
    unit[0] = '\0'; 
}

EV_Float::EV_Float(double ff) : fval (ff)
{
    unit[0] = '\0'; 
}

EV_Float::EV_Float(const EV_Float& ff) : fval ((double)ff)
{
    strcpy (unit, ff.GetUnit());
}

const char* EV_Float::GetUnit() const
{
    if (unit && unit[0] != '\0')
	return unit;
    else
	return "";
}

EV_multi_Float::EV_multi_Float() : fval()
{
    unit[0] = '\0'; 
}

EV_multi_Float::EV_multi_Float(float ff) : fval (ff)
{
    unit[0] = '\0'; 
}

EV_multi_Float::EV_multi_Float(ev_multi_float ff) : fval (ff)
{
    unit[0] = '\0'; 
}

EV_multi_Float::EV_multi_Float(const EV_multi_Float& ff) : fval (ff.fval)
{
    strcpy (unit, ff.GetUnit());
}

EV_multi_Float::operator float () const
{
#if !defined(TPA)
    if (fval.IsMultiValued())
    {
	ev_SiteIterator sites(GetActiveSites());
	ev_SiteNumber site = sites.Start();
	return fval.GetValue(site);
    }
    else
    {
#endif
	return fval.GetValue(1);
#if !defined(TPA)
    }
#endif

}

const char* EV_multi_Float::GetUnit() const
{
    if (unit && unit[0] != '\0')
	return unit;
    else
	return "";
}
