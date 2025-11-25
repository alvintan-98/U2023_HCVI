//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 3 $
//   $Date: 3/06/03 9:21p $
//   $Author: Hcai $
//
//****************************************************************************
//
//   $Workfile: display.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2001
//
//   Version:       1.0
//
//   Date:          Dec, 02, 2003
//
//   Author:        Hanna Cai
//
//   Description:   template classes used to display data contained in the
//                  STL containers, namely vector<> and map<>   
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//   12/02/03 1.0	   Hanna Cai  Created
//
//=============================================================================

//##ModelId=3FCE31200342
#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include <iostream>
#include <vector>
#include <map>

//vector display class, in order to use this template class for
//vectors of value or references to objects.  The object must have an 
//overloaded "<<" operator 
//Each displayed object will be placed on a new line
template<class _Ty>
class vectorDisplay {
//  this declarations are needed to avoid
//  warning "Implicit typename is deprecated" in g++ ver 3 and upper
  //##ModelId=3FCE31200375
   typedef typename std::vector<_Ty>::const_iterator VEC_VAL_ITER;
   //##ModelId=3FCE3120038A
  typedef typename std::vector<_Ty*>::const_iterator VEC_REF_ITER;

public:
  //Display a vector of value objects
  //These objects must have an overloaded "<<" operator
  //##ModelId=3FCE3121000F
   static void displayValue(std::ostream& os, const std::vector<_Ty>& vec){
    VEC_VAL_ITER pos;
    for(pos = vec.begin(); pos != vec.end(); ++pos){
      os << *pos << std::endl;
    }
  }
  
  //NOTE: the object of type _Ty and the key must have an overloaded "<<" operator
  //in order for this function to work!
  //##ModelId=3FCE3121001B
   static void displayRef(std::ostream& os, const std::vector<_Ty*>& vec){
    VEC_REF_ITER pos;
    for(pos = vec.begin(); pos != vec.end(); ++pos){
      os << *(*pos) << std::endl;
    }
  }
};

//Map display class
//##ModelId=3FCE3120028F
template<class _Key, class _Value, class _Pr = std::less<_Key>, class _ValCast = _Value >
class mapDisplay{
  //  this declarations are needed to avoid
  //  warning "Implicit typename is deprecated" in g++ ver 3 and upper
  //##ModelId=3FCE312002FC
   typedef typename std::map<_Key, _Value, _Pr>::const_iterator MAP_VAL_ITER;
   //##ModelId=3FCE31200310
  typedef typename std::map<_Key, _Value*, _Pr>::const_iterator MAP_REF_ITER;

public:

  //Display a vector of value objects
  //These objects must have an overloaded "<<" operator 
  //The key also must have an overloaded "<<" operator
  //##ModelId=3FCE312003C5
   static void displayValueToValue(std::ostream& os, const std::map<_Key, _Value, _Pr>& theMap){
    MAP_VAL_ITER pos;
    for(pos = theMap.begin(); pos != theMap.end(); ++pos){
      os << "Key = " << pos->first << std::endl;
      os << "Value = " << pos->second << std::endl;
    }
  }

  //NOTE: the object of type _Ty must have an overloaded "<<" operator
  //The key also must have an overloaded "<<" operator
  //in order for this function to work!
  //##ModelId=3FCE312003D0
   static void displayValueToRef(std::ostream& os, const std::map<_Key, _Value*, _Pr>& theMap){
    MAP_REF_ITER pos;
    for(pos = theMap.begin(); pos != theMap.end(); ++pos){
      os << "Key = " << pos->first << std::endl;
      os << "Value = " << *(pos->second) << std::endl;
    }
  }
};

#endif //__DISPLAY_H__
