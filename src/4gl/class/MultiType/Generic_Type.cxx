/***************************************************************************
        Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

        Module: Generic_Type.cxx

        Created: Neela Majumder , October 25, 1994
	
        Purpose: Implementation for member_functions of class ev_generic_type. 

        History:
                

 ***************************************************************************/


#include <Generic_Type.hxx>
#include <string.h>
#include <stdio.h>
#if (PHASE_EXEC_LIB || PHASE_EV_LIB) 
#include <TestProg.hxx>
#include <Pgid.hxx>
#include <expr.hxx>
#endif

/************************************************************************
          operator[](ev_SiteNumber)
************************************************************************/

void ev_generic_type::ExpandToMultiValue ()
{
    for (ev_SiteNumber ii = 1; ii <= ev_MaxSite; ii++)
	values[ii] = values[1];
    my_status = MultiValue;
}

/********************************************************************
       constructor ev_generic_type(const ev_generic_type& other)
********************************************************************/

ev_generic_type::
ev_generic_type(const ev_generic_type& other):
my_status(other.my_status),
my_state(other.my_state),
reference_pointer(other.reference_pointer)
{
   memset( values , 0 , (sizeof( base_type ) * ( ev_MaxSite + 1 )) );
    switch (my_status) {
    case MultiValue:
        memcpy (values, other.values, sizeof(values));
        break;
    case SingleValue:
        values[1] = other.values[1];
        break;
    case Base_TypeReference:
     default:
       break;
    }
}


/************************************************************************
        operator=(const ev_generic_type&)
************************************************************************/

const ev_generic_type& ev_generic_type::
operator=(const ev_generic_type& other)
{
   if (this == &other)
    return *this;
   my_status = other.my_status;
   my_state = other.my_state;
   switch (my_status)
   {
    case MultiValue:
      memcpy (values,other.values,sizeof(values));
      break;
   case SingleValue:
      values[1] = other.values[1];
      break;
   case Base_TypeReference:
      reference_pointer = other.reference_pointer; 
       break;
   default:
      break;
   }
   return *this;
}

/************************************************************************
        operator[](ev_SiteNumber)
************************************************************************/

void* ev_generic_type::
operator[](ev_SiteNumber index)
{
    EV_ASSERT0 (index >= 0, "Calling ev_generic_type::operator[]() with index < 0 !"); 
    EV_ASSERT2 (index <= ev_MaxSite, "Calling ev_generic_type::operator[]() with index %d while max is %d\n",index,ev_MaxSite);

    void *ret = NULL;

    if (my_status == SingleValue)
	ExpandToMultiValue ();

    if (my_status == MultiValue)
    {
         ret = &(values[index]);
    }
    else if (my_status == Base_TypeReference)
    {
          EV_ASSERT1 (index == 1, "Calling ev_generic_type::operator[]() for a Base_TypeReference  with index (%d)  where index should be 1 !", index);
          ret = (void*)reference_pointer;
    }

    return ret;
}


/************************************************************************
          GetValue(ev_SiteNumber)
************************************************************************/

const void* ev_generic_type::
GetValue(ev_SiteNumber index) const
{
    EV_ASSERT0 (index >= 0, "Calling ev_generic_type::operator[]() const with index < 0 !");
    EV_ASSERT2 (index <= ev_MaxSite, "Calling ev_generic_type::operator[]() with index %d while max is %d\n",index,ev_MaxSite);
   switch (my_status)
   {
     case MultiValue:
				     //fprintf(stderr,"Inside GetValue, values[%d] = %d\n",index,values[index]);
       return &(values[index]);
     case SingleValue:
       return &(values[1]);  /* All sites would have same value, no need to flatten them */
     case Base_TypeReference:
       EV_ASSERT1 (index == 1, "Calling ev_generic_type::operator[]() const for a Base_TypeReference  with index (%d) where index should be 1 !\n", index);
       return (void*)reference_pointer;
     default:
       break;
    }
    return( (const void *)NULL);
}



/************************************************************************
           IsMultiValued() const
************************************************************************/

boolean ev_generic_type::
IsMultiValued() const
{
    return (my_status == MultiValue ? ev_True : ev_False);
}


/************************************************************************
           void DebugDump()
************************************************************************/

void ev_generic_type::
DebugDump (FILE * fout, unsigned int , const char *, available_types type_to_use) const
{
   fprintf (fout, "ev_generic_type::DebugDump() this=%08x: ", this);
   if (this) {
	switch (my_status) {
	case MultiValue:
	    {
                fprintf (fout, "MultiValue:\n");
                if (type_to_use == TYPE_INT)
                    {
                    for (ev_SiteNumber index = 1; index <= ev_MaxSite; index++)
                        fprintf (fout, "\tSite %2d: %d\n", index, *(int*)(&values[index]));
                    }
                else
                if (type_to_use == TYPE_FLOAT)
                {
                    for (ev_SiteNumber index = 1; index <= ev_MaxSite; index++)
                       fprintf (fout, "\tSite %2d: %f\n", index, *(float*)(&values[index]));
                }
               else
                if (type_to_use == TYPE_DOUBLE)
                {
                    for (ev_SiteNumber index = 1; index <= ev_MaxSite; index++)
                       fprintf (fout, "\tSite %2d: %g\n", index, *(double*)(&values[index]));
                }

#if (PHASE_EXEC_LIB || PHASE_EV_LIB)
		else if (type_to_use == TYPE_EVC_PGID)
                {
                    for (ev_SiteNumber index = 1; index <= ev_MaxSite; index++)
                       fprintf (fout, "\tSite %2d: %s\n", index, EV_NS(((EV_Pgid)(*(int *)(&values[index]))).GetExprString()));
                }
#endif

	    }
	    break;
	case SingleValue:
            if (type_to_use == TYPE_INT)
                fprintf (fout, "SingleValue: %d\n", *(int*)(&values[1]));
            else if (type_to_use == TYPE_FLOAT)
                fprintf (fout, "SingleValue: %f\n", *(float*)(&values[1]));
            else if (type_to_use == TYPE_DOUBLE)
                fprintf (fout, "SingleValue: %g\n", *(double*)(&values[1]));
#if (PHASE_EXEC_LIB || PHASE_EV_LIB)
	    else if (type_to_use == TYPE_EVC_PGID)
                fprintf (fout, "SingleValue: %s\n", EV_NS(((EV_Pgid)(*(int*)(&values[1]))).GetExprString()));
#endif
	case Base_TypeReference:
	    break;
	default:
	    break;
	}
    }
    else
	fprintf (fout, "NULL Object!\n");
}

#if (PHASE_EXEC_LIB || PHASE_EV_LIB)
void ev_generic_type::
LoadedSitesDebugDump (FILE * fout, unsigned int , const char *, available_types type_to_use) const
{
    fprintf (fout, "ev_generic_type::LoadedSitesDebugDump() this=%08x: ", this);
    fprintf (stderr, "type_to_use = %d\n", type_to_use);
   if (this) {
	switch (my_status) {
	case MultiValue:
	    {
                fprintf (fout, "MultiValue:LoadedSites = %d\n", EV_CURTP->GetLoadedSites().GetMaxSite());
                if (type_to_use == TYPE_INT)
		{
                    for (ev_SiteNumber index = 1; index <= EV_CURTP->GetLoadedSites().GetMaxSite(); index++)
                        fprintf (fout, "\tSite %2d: %d\n", index, *(int*)(&values[index]));
		}
                else
                if (type_to_use == TYPE_FLOAT)
                {
                    for (ev_SiteNumber index = 1; index <= EV_CURTP->GetLoadedSites().GetMaxSite(); index++)
                       fprintf (fout, "\tSite %2d: %f\n", index, *(float*)(&values[index]));
                }
               else
                if (type_to_use == TYPE_DOUBLE)
                {
                    for (ev_SiteNumber index = 1; index <= EV_CURTP->GetLoadedSites().GetMaxSite(); index++)
                       fprintf (fout, "\tSite %2d: %g\n", index, *(double*)(&values[index]));
                }

		else if (type_to_use == TYPE_EVC_PGID)
                {
                    for (ev_SiteNumber index = 1; index <= EV_CURTP->GetLoadedSites().GetMaxSite(); index++)
                       fprintf (fout, "\tSite %2d: %s\n", index, EV_NS(((EV_Pgid)(*(int *)(&values[index]))).GetExprString()));
                }
	    }
	    break;
	case SingleValue:
            if (type_to_use == TYPE_INT)
                fprintf (fout, "SingleValue: %d\n", *(int*)(&values[1]));
            else if (type_to_use == TYPE_FLOAT)
                fprintf (fout, "SingleValue: %f\n", *(float*)(&values[1]));
            else if (type_to_use == TYPE_DOUBLE)
                fprintf (fout, "SingleValue: %g\n", *(double*)(&values[1]));
	    else if (type_to_use == TYPE_EVC_PGID)
                fprintf (fout, "SingleValue: %s\n", EV_NS(((EV_Pgid)(*(int*)(&values[1]))).GetExprString()));
	case Base_TypeReference:
	    break;
	default:
	    break;
	}
    }
    else
	fprintf (fout, "NULL Object!\n");
};
#endif






