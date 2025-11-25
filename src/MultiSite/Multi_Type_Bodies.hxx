#ifndef MULTI_TYPE_BODIES_HXX
#define MULTI_TYPE_BODIES_HXX
//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: Multi_Type_Bodies.hxx
// Created: Dec 20, 1994
// Description:
//
// @(#) 2/10/95 8.5 Multi_Type_Bodies.hxx LTX

#include <tr_typedefs.h>
#include <stdio.h>

/* NOTE:
 * FIXME
 * When we are on the tpa, ActiveSites is available from tpa_test_context.h
 * or "cxt", however if we include that here, we will need to resolve a bunch
 * of stage 1 vs stage 3 issues in the include hierarchy, so since the comparison
 * operators are really not used in the TPA, then the expedient fix is to just
 * use site 1 for these operators.  -Hence the ifdefs below.
 * Brune 9/2004
 */

const ev_multi_my_type ev_multi_my_type::NIL;

bool ev_multi_my_type::
operator==(const ev_multi_my_type& other) const
{
    if (this == &other)
	return (boolean) TRUE;
    boolean rval = (boolean) FALSE;
    if (IsMultiValued() && other.IsMultiValued())
    {
	rval =  (boolean) TRUE;
	ev_SiteIterator sites(GetActiveSites());
	ev_SiteNumber site = sites.Start();
	while( !sites.Done() )
	{
	    if (this->GetValue(site) != other.GetValue(site))
	    {
		rval = (boolean) FALSE;
		break;
	    }
	    site = sites.Next();
	}
    }
    else
    {
	rval = (boolean)(this->GetValue(1) == other.GetValue(1));
    }
    return rval;
}

ev_multi_my_type::
operator _my_type () const
{
    ev_multi_my_type* NC_This = (ev_multi_my_type*)this;
    if (IsMultiValued())
    {
	ev_SiteIterator sites(GetActiveSites());
	ev_SiteNumber site = sites.Start();
	return (*NC_This)[site];
    }
    else
    {
	return (*NC_This)[1];
    }
}


bool ev_multi_my_type::
operator==(const _my_type other) const
{
    return (boolean)(this->GetValue(1) == other);
}

bool ev_multi_my_type::
operator!=(const ev_multi_my_type& other) const
{
    return (boolean)(!(*this == other));
}

bool ev_multi_my_type::
operator!=(const _my_type other) const
{
    return (boolean)(this->GetValue(1) != other);
}

bool ev_multi_my_type::
operator<(const ev_multi_my_type& other) const
{
    if (this == &other)
	return (boolean) FALSE;
    boolean rval = (boolean) FALSE;
    if (IsMultiValued() && other.IsMultiValued())
    {
	rval =  (boolean) TRUE;
	ev_SiteIterator sites(GetActiveSites());
	ev_SiteNumber site = sites.Start();
	while( !sites.Done() )
	{
	    if (this->GetValue(site) >= other.GetValue(site))
	    {
		rval = (boolean) FALSE;
		break;
	    }
	    site = sites.Next();
	}
    }
    else
    {
	rval = (boolean)(this->GetValue(1) < other.GetValue(1));
    }
    return rval;
}

bool ev_multi_my_type::
operator<(const _my_type other) const
{
    return (boolean)(this->GetValue(1) < other);
}

bool ev_multi_my_type::
operator>(const ev_multi_my_type& other) const
{
    if (this == &other)
	return (boolean) FALSE;
    boolean rval = (boolean) FALSE;
    if (IsMultiValued() && other.IsMultiValued())
    {
	rval =  (boolean) TRUE;
	ev_SiteIterator sites(GetActiveSites());
	ev_SiteNumber site = sites.Start();
	while( !sites.Done() )
	{
	    if (this->GetValue(site) <= other.GetValue(site))
	    {
		rval = (boolean) FALSE;
		break;
	    }
	    site = sites.Next();
	}
    }
    else
    {
	rval = (boolean)(this->GetValue(1) > other.GetValue(1));
    }
    return rval;
}

bool ev_multi_my_type::
operator>(const _my_type other) const
{
    return (boolean)(this->GetValue(1) > other);
}

bool ev_multi_my_type::
operator>=(const ev_multi_my_type& other) const
{
    return (boolean)(!(*this < other));
}

bool ev_multi_my_type::
operator>=(const _my_type other) const
{
    return (boolean)(this->GetValue(1) >= other);
}

bool ev_multi_my_type::
operator<=(const ev_multi_my_type& other) const
{
    return (boolean)(!(*this > other));
}

bool ev_multi_my_type::
operator<=(const _my_type other) const
{
    return (boolean)(this->GetValue(1) <= other);
}

_my_type& ev_multi_my_type::operator[](ev_SiteNumber index)
			// The indexing operator is to be used only by non_const
			// ev_multi_my_type objects.If the object is
			// multi_valued it just returns the contents of the
			// array at the specified index. If the object is
			// single_valued and the index is 1 then this function
			// returns the contents at index 1 of the array and does
			// not do anything else. However if the object is
			// single_valued and the index is > 1, then this
			// operator will copy the contents at index 1 into all
			// the available sites and label the object
			// multi_valued.
{
  EV_ASSERT0 (index >= 0, "Calling ev_multi_my_type::operator[]() with index < 0 !"); 
  EV_ASSERT2 (index <= ev_MaxSite, "Calling ev_multi_my_type::operator[]() with index %d while max is %d\n",index,ev_MaxSite);


  if (my_status == SingleValue) 
  {
  	ExpandToMultiValue ();
    return (values[index]);
  }	
  if (my_status == MultiValue)
  {
    return (values[index]);
  }
  // the only other possibility is this case so I removed the if -BB
  // else if(my_status == My_TypeReference)
  else 
  {
    EV_ASSERT1 (index == 1, "Calling ev_multi_my_type::operator[]() for a My_TypeReference  with index (%d)  where index should be 1 !", index);
    return *reference_pointer;
  }

}  

void ev_multi_my_type::ExpandToMultiValue ()
{
	_my_type v = values[1];
    for (ev_SiteNumber ii = 1; ii <= ev_MaxSite; ii++)
    	values[ii] = v;
    my_status = MultiValue;
}

/************************************************************************
           void DebugDump()
************************************************************************/

void ev_multi_my_type::
DebugDump (FILE * fout, unsigned int , const char *, available_types type_to_use) const
{
   fprintf (fout, "ev_multi_my_type::DebugDump() this=%0*tx: ", int(sizeof(this)<<1), (uintptr_t)this);//32_to_64_porting
   _dump(fout,ev_MaxSite,type_to_use);
}

void ev_multi_my_type::
LoadedSitesDebugDump (FILE * fout, unsigned int , const char *, available_types type_to_use) const
{
    fprintf (fout, "ev_multi_my_type::LoadedSitesDebugDump() this=%0*tx: ", int(sizeof(this)<<1), (uintptr_t)this);//32_to_64_porting
    fprintf (stderr, "type_to_use = %d\n", type_to_use);
   _dump(fout, GetLoadedSites().GetMaxSite(), type_to_use);
}

void ev_multi_my_type::_dump(FILE *fout, int max_sites, available_types type_to_use) const
{
	switch (my_status) {
	case MultiValue:
	    {
                fprintf (fout, "MultiValue: number of sites: %d \n",max_sites);
                if (type_to_use == TYPE_INT)
                    {
                    for (ev_SiteNumber index = 1; index <= max_sites; index++)
                        fprintf (fout, "\tSite %2d: %d\n", index, (int)values[index]);
                    }
                else
                if (type_to_use == TYPE_FLOAT)
                {
                    for (ev_SiteNumber index = 1; index <= max_sites; index++)
                       fprintf (fout, "\tSite %2d: %f\n", index, (float)values[index]);
                }
               else
                if (type_to_use == TYPE_DOUBLE)
                {
                    for (ev_SiteNumber index = 1; index <= max_sites; index++)
                       fprintf (fout, "\tSite %2d: %g\n", index, (double)values[index]);
                }
		else if (type_to_use == TYPE_EVC_PGID)
                {
                    for (ev_SiteNumber index = 1; index <= max_sites; index++)
                       fprintf (fout, "\tSite %2d: %d\n", index, (int)values[index]);
                }
	    }
	    break;
	case SingleValue:
            if (type_to_use == TYPE_INT)
                fprintf (fout, "SingleValue: %d\n", (int)values[1]);
            else if (type_to_use == TYPE_FLOAT)
                fprintf (fout, "SingleValue: %f\n", (float)values[1]);
            else if (type_to_use == TYPE_DOUBLE)
                fprintf (fout, "SingleValue: %g\n", (double)values[1]);
	    else if (type_to_use == TYPE_EVC_PGID)
                fprintf (fout, "SingleValue: %d\n", (int)values[1]);
	case My_TypeReference:
	    break;
	default:
	    break;
	}
}


#endif
