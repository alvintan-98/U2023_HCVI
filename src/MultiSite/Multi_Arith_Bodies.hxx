//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_Arith_Type.hxx
// Created: Oct 21, 1994
// Description:
//


// This file is an extension of Multi_Type.hxx. This has inline definitions of
// all the possible arithmetic operations that can be performed on a
// ev_multi_my_type object.


ev_multi_my_type ev_multi_my_type::
operator+ (const ev_multi_my_type& other) 
{
    ev_multi_my_type tmp;
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        tmp[ii] = this->GetValue(ii) + other.GetValue(ii);
    return tmp;
}

ev_multi_my_type ev_multi_my_type::
operator- (const ev_multi_my_type& other)
{
    ev_multi_my_type tmp;
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        tmp[ii] = this->GetValue(ii) - other.GetValue(ii);
    return tmp;
}

ev_multi_my_type ev_multi_my_type::
operator* (const ev_multi_my_type& other)
{
    ev_multi_my_type tmp;
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        tmp[ii] = this->GetValue(ii) * other.GetValue(ii);
    return tmp;
}

ev_multi_my_type ev_multi_my_type::
operator/ (const ev_multi_my_type& other)
{
    ev_multi_my_type tmp;
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        tmp[ii] = this->GetValue(ii) / other.GetValue(ii);
    return tmp;
}

#ifdef mod_type

ev_multi_my_type ev_multi_my_type::
operator% (const ev_multi_my_type& other)
{
    ev_multi_my_type tmp;
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        tmp[ii] = this->GetValue(ii) % other.GetValue(ii);
    return tmp;
}

ev_multi_my_type& ev_multi_my_type::
operator%= (const ev_multi_my_type& other)
{
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        (*this)[ii] = this->GetValue(ii) % other.GetValue(ii);
    return *this;
}

#endif

ev_multi_my_type& ev_multi_my_type::
operator+= (const ev_multi_my_type& other)
{
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        (*this)[ii] = this->GetValue(ii) + other.GetValue(ii);
    return *this;
    
}

ev_multi_my_type& ev_multi_my_type::
operator-= (const ev_multi_my_type& other)
{
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        (*this)[ii] = this->GetValue(ii) - other.GetValue(ii);
    return *this;
}

ev_multi_my_type& ev_multi_my_type::
operator*= (const ev_multi_my_type& other)
{
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        (*this)[ii] = this->GetValue(ii) * other.GetValue(ii);
    return *this;
}

ev_multi_my_type& ev_multi_my_type::
operator/= (const ev_multi_my_type& other)
{
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        (*this)[ii] = this->GetValue(ii) / other.GetValue(ii);
    return *this;
}

ev_multi_my_type& ev_multi_my_type::
operator++ ()
{
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        (*this)[ii] = this->GetValue(ii) + 1;
    return *this;
}

ev_multi_my_type& ev_multi_my_type::
operator-- ()
{
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        (*this)[ii] = this->GetValue(ii) - 1;
    return *this;
}

ev_multi_my_type& ev_multi_my_type::
operator- ()
{
    for (int ii = 1; ii <= ev_MaxSite; ii++)
        (*this)[ii] = -(this->GetValue(ii));
    return *this;
}

ev_multi_my_type EVt_ABS( ev_multi_my_type value )
{
  ev_multi_my_type rval;
  _my_type tempval;
  for (int ii = 1; ii <= ev_MaxSite; ii++) {
    tempval = value[ii]; 
    rval[ii] = (tempval == (my_no_type)? tempval: (tempval < ((_my_type)0) ? -tempval : tempval));
  }

  return rval;
}

_my_type EVt_ABS( _my_type value )
{
	return ( value == my_no_type ? value : (value < (_my_type)0 ? -value : value ));
}

