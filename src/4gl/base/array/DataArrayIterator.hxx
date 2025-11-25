//
// Copyright (C) LTX-Credence Corporation 2009
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: DataArrayIterator.hxx
// Created: Feb 03, 2009
// Description:
//    This iterator receives and returns all values as doubles, and removes the
//    burden of having cases to deal with each of the different types from the array
//    functions and operators.
//

#include "DataArray.hxx"

// do this as a macro so I can turn it off easily
#define ALWAYS_INLINE() __attribute__((always_inline))

// define it this way for debugging
//#define ALWAYS_INLINE()

class ev_ConstDataArrayIterator {
public:
  inline ev_ConstDataArrayIterator(const ev_DataArray &arr, ev_SiteNumber site) ALWAYS_INLINE(); 
  inline ev_ConstDataArrayIterator(const ev_DataArray &arr, const ev_ArrayCoordinate &coord, 
                                   int numPoints, ev_SiteNumber site) ALWAYS_INLINE();

  ~ev_ConstDataArrayIterator() {}

  inline double getCurrentValue() ALWAYS_INLINE();


  // This should only be used to do bit-wise operations and not integer math
  inline unsigned32 getCurrentBits() ALWAYS_INLINE();

  // This function gets the specified value without incrementing the interator.
  // This should not be used in combination with getCurrentValue because this is
  // actually the offset of valIndex from currentElem, i.e. the beginning of the
  // array is not stored separate from where we are at present.
  inline double getValue(int valIndex) ALWAYS_INLINE();

  inline bool Done() const ALWAYS_INLINE();
protected:
  union {
    const void *currentConstElem;
    void *currentElem;
    ev_ArrayInt *currentInt;
    ev_ArrayUnsigned *currentUInt;
    ev_ArrayFloat *currentFloat;
  };
  void *lastElem; // actually just beyond the end of the array;
  ev_ArrayId::DataType myType;

};


class ev_DataArrayIterator : public ev_ConstDataArrayIterator {
public:
  inline ev_DataArrayIterator(ev_DataArray &arr, ev_SiteNumber site) ALWAYS_INLINE();

  // This coordinate passed to this constructor should be a subarray, i.e. it should
  // have one less dimension that the array. It is used by the Array expr function
  // that takes arrays as args and produces an array with one more dimension
  inline ev_DataArrayIterator(ev_DataArray &arr, const ev_ArrayCoordinate &coord, 
                              int numPoints, ev_SiteNumber site) ALWAYS_INLINE();

  ~ev_DataArrayIterator() {}

  inline void setCurrentValue(double) ALWAYS_INLINE();

  // This should only be used to do bit-wise operations and not integer math
  inline void setCurrentBits(unsigned32 val) ALWAYS_INLINE();

  // This function sets the specified value without incrementing the interator.
  // This should not be used in combination with getCurrentValue because this is
  // actually the offset of valIndex from currentElem, i.e. the beginning of the
  // array is not stored separate from where we are at present.
  inline void setValue(int valIndex, double val) ALWAYS_INLINE();
};


ev_ConstDataArrayIterator::ev_ConstDataArrayIterator(const ev_DataArray &arr, 
                                                     ev_SiteNumber site)
{
  myType = arr.GetPrimitiveDataType();
  currentConstElem = arr.GetArrayInternal(site);

  if (currentElem != NULL) {
    switch (myType) {
    case ev_ArrayId::INT_DATA:
      lastElem = currentInt + arr.GetNumPointsInSite(site); break;
    case ev_ArrayId::UNSIGNED_DATA:
      lastElem = currentUInt + arr.GetNumPointsInSite(site); break;
    case ev_ArrayId::FLOAT_DATA:
      lastElem = currentFloat + arr.GetNumPointsInSite(site); break;
    default:
      currentElem = NULL;
      lastElem = NULL;
      break;
    }
  }
  else
    lastElem = NULL;
}


ev_ConstDataArrayIterator::ev_ConstDataArrayIterator(const ev_DataArray &arr, 
                                                     const ev_ArrayCoordinate &coord,
                                                     int numPoints, ev_SiteNumber site)
{
  myType = arr.GetPrimitiveDataType();

  switch (myType) {
  case ev_ArrayId::INT_DATA:
    currentConstElem = arr.GetIntArray(coord, site); break;
  case ev_ArrayId::UNSIGNED_DATA:
    currentConstElem = arr.GetUnsignedArray(coord, site); break;
  case ev_ArrayId::FLOAT_DATA:
    currentConstElem = arr.GetFloatArray(coord, site); break;
  default:
    currentElem = NULL;
  }

  if (currentElem != NULL) {
    switch (myType) {
    case ev_ArrayId::INT_DATA:
      lastElem = currentInt + numPoints; break;
    case ev_ArrayId::UNSIGNED_DATA:
      lastElem = currentUInt + numPoints; break;
    case ev_ArrayId::FLOAT_DATA:
      lastElem = currentFloat + numPoints; break;
    default:
      currentElem = NULL;
      lastElem = NULL;
      break;
    }
  }
  else
    lastElem = NULL;
}


inline double ev_ConstDataArrayIterator::getCurrentValue()
{
  switch (myType) {
  case ev_ArrayId::INT_DATA:
    return (double)(*currentInt++);
  case ev_ArrayId::UNSIGNED_DATA:
    return (double)(*currentUInt++);
  case ev_ArrayId::FLOAT_DATA:
    return (double)(*currentFloat++);
  default:
    return TR_NO_FLOAT;
  }
}


inline unsigned32 ev_ConstDataArrayIterator::getCurrentBits()
{
  switch (myType) {
  case ev_ArrayId::INT_DATA:
  case ev_ArrayId::UNSIGNED_DATA:
    // this assumes that ev_ArrayInt and ev_ArrayUnsigned are the same size
    return *currentUInt++;
  case ev_ArrayId::FLOAT_DATA:
    return (unsigned32)(*currentFloat++);
  default:
    return (unsigned32)TR_NO_FLOAT;
  }
}



inline double ev_ConstDataArrayIterator::getValue(int valIndex)
{
  switch (myType) {
  case ev_ArrayId::INT_DATA:
  {
    ev_ArrayInt *valPtr = currentInt + valIndex;
    if (valPtr < lastElem)
      return (double)(*valPtr);
    break;
  }
  case ev_ArrayId::UNSIGNED_DATA:
  {
    ev_ArrayUnsigned *valPtr = currentUInt + valIndex;
    if (valPtr < lastElem)
      return (double)(*valPtr);
    break;
  }
  case ev_ArrayId::FLOAT_DATA:
  {
    ev_ArrayFloat *valPtr = currentFloat + valIndex;
    if (valPtr < lastElem)
      return (double)(*valPtr);
    break;
  }
  default:
    return TR_NO_FLOAT;
  }

  return TR_NO_FLOAT;
}


inline bool ev_ConstDataArrayIterator::Done() const
{
  return currentElem >= lastElem;
}






ev_DataArrayIterator::ev_DataArrayIterator(ev_DataArray &arr, ev_SiteNumber site)
  : ev_ConstDataArrayIterator(arr, site)
{
  arr.DependentsNeedEval();
}



ev_DataArrayIterator::ev_DataArrayIterator(ev_DataArray &arr, 
                                           const ev_ArrayCoordinate &coord, 
                                           int numPoints, ev_SiteNumber site)
  : ev_ConstDataArrayIterator(arr, coord, numPoints, site)
{
  arr.DependentsNeedEval();
}


inline void ev_DataArrayIterator::setCurrentValue(double val)
{
  switch (myType) {
  case ev_ArrayId::INT_DATA:
    *currentInt++ = (ev_ArrayInt)val; break;
  case ev_ArrayId::UNSIGNED_DATA:
    *currentUInt++ = (ev_ArrayUnsigned)val; break;
  case ev_ArrayId::FLOAT_DATA:
    *currentFloat++ = (ev_ArrayFloat)val; break;
  default: break;
  }
}
  

inline void ev_DataArrayIterator::setCurrentBits(unsigned32 val)
{
  switch (myType) {
  case ev_ArrayId::INT_DATA:
  case ev_ArrayId::UNSIGNED_DATA:
    *currentUInt++ = (ev_ArrayUnsigned)val; break;
  case ev_ArrayId::FLOAT_DATA:
    *currentFloat++ = (ev_ArrayFloat)val; break;
  default: break;
  }
}


inline void ev_DataArrayIterator::setValue(int valIndex, double val)
{
  switch (myType) {
  case ev_ArrayId::INT_DATA:
  {
    ev_ArrayInt *valPtr = currentInt + valIndex;
    if (valPtr < lastElem)
      *valPtr = (ev_ArrayInt)val;
    break;
  }
  case ev_ArrayId::UNSIGNED_DATA:
  {
    ev_ArrayUnsigned *valPtr = currentUInt + valIndex;
    if (valPtr < lastElem)
      *valPtr = (ev_ArrayUnsigned)val; 
    break;
  }
  case ev_ArrayId::FLOAT_DATA:
  {
    ev_ArrayFloat *valPtr = currentFloat + valIndex;
    if (valPtr < lastElem)
      *valPtr = (ev_ArrayFloat)val;
    break;
  }
  default:
    break;
  }
}

