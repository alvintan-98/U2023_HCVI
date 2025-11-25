#pragma once

#include "shmptr_template.hxx"
#include "BaseSharedObject.hxx"


//
// These template classes assume that T is a primitive numeric type.
//


template<class T> class PrimitiveArray : public BaseSharedObject
{
public:
  typedef T type;

  PrimitiveArray(const ev_ShmDebugInfo&, T default_value = 0, int step_size = 1,
		 int start_size = 0);
  PrimitiveArray(const ev_ShmDebugInfo&, const T *data, int num_elements,
		 T default_value = 0, int step_size = 1);
  PrimitiveArray(const PrimitiveArray<T>&, const ev_ShmDebugInfo&);
  // TODO: Fix the header hell of object processor
  // so the ascii reader doesn't require this class
  ~PrimitiveArray();

  PrimitiveArray<T>& operator=(const PrimitiveArray<T>&);

  T GetDefault() const { return DefaultValue; }

  // Both of these resize if i is bigger than Length
  T& operator[](int i);
  const T& operator[](int i) const;

  // This doesn't resize - if i is bigger than Length, returns the DefaultValue
  T GetData(int i) const; 
  
  int operator==(const PrimitiveArray<T> &) const;  // Compares data only
  int operator!=(const PrimitiveArray<T> &other) const { return !(*this == other); }

  int GetSize() const { return Length; }

  // Move everything from position i one cell to the right
  void Skootch(int i);
  // Move everything to the right of cell i one cell to the left squeezing out position i.
  void Squeeze(int i);

  // Returns the index of the 'which_instance'th of 'value' in the array
  int FindValue(T value, int which_instance = 1) const;

  // Returns the index of the Min/Max element, respectively, between the start and stop 
  // positions in the array, inclusively
  int Min(int start, int stop);
  int Max(int start, int stop);

  // Sticks value somewhere in the list and returns the index where it put it
  int StickIt(T value);

  // Returns the index of the first empty element at or past start.
  int FindEmpty(int start=0);

  // Returns the highest index whose value is not equal to the default value
  int LargestDefined() const;
  
  T* GetArray() const;

  // Set all data (or data just at index) to DefaultValue - does not free memory
  void Zap();
  void Zap(int index) { (*this)[index] = DefaultValue; };

  void PreSize(int index) { if(index >= 0) (*this)[index]; };

  void Memory_Destroy();

  // Add this API so it matches the API of IntArray for ShmptrReplacement
  void PreSizeExact(int index);
  void SetStepSize(int new_step) { StepSize = new_step; }
  int GetStepSize() const { return StepSize; }
  
  const ev_ShmDebugInfo& GetDebugInfo() const
  { return ev_ShmDebugInfo::FindInfo(Array); }

private:
  ShmPrimitive<T> Array;
  int Length;
  int StepSize;
  T DefaultValue;

  void Resize(int size);
  
  PrimitiveArray(const PrimitiveArray&);  // not implemented
};


#include <shmptr_1d_array.hxx>
template<class T> class Primitive2dArray : public BaseSharedObject
{
public:
  typedef T type;
  
  Primitive2dArray(const ev_ShmDebugInfo&, T default_value = 0, int a_step_size = 1,
		   int a_start_size = 0, int b_step_size = 1, int b_start_size = 0);
  Primitive2dArray(const Primitive2dArray<T>&, const ev_ShmDebugInfo&);
  ~Primitive2dArray();

  Primitive2dArray<T>& operator=(const Primitive2dArray<T>&);

  PrimitiveArray<T>& operator[](int index);

  // Note: even though this is the const version, it will create the array element at
  // the given index if it is null - many of the arrays this template was replacing
  // had that behavior, so that is the safest choice for those and no impact to the
  // ones that did not do this.
  const PrimitiveArray<T>& operator[](int index) const;

  T GetDefault() const { return DefaultValue; }
  
  // Returns how long the list is presently allocated (may be bigger than highest
  // index used).
  int GetSize () const { return List.GetSize(); }

  // Returns largest index which is used, i.e. which has a 1d array in it
  int LargestDefined() const { return List.LargestDefined(); }

  // Returns the largest LargestDefined in all the rows of this array
  int LongestRow() const;

  // PreSize the first dimension
  void PreSize(int);

  // PreSize both dimensions.
  void PreSize(int, int);

  // See description in Primitive array - these do the same thing here but just for
  // the first dimension.
  void Squeeze(int);
  void Skootch(int);

  // Swap the two rows
  void Swap(int index1, int index2) { List.Swap (index1, index2); }

  // Returns true, if index'th 1d array element is not allocated (i.e., NULL array)
  bool IsNull (int index) const;
  
  void Test();

  void Zap(int index);
  void Zap();

  void SetStepSize(int step) { List.SetStepSize(step); }
  void SetBStepSize(int step);

  // Is this really being used - might consider commenting it and let's find out...
  // DNT_WidManager.cxx uses this in AdjustToSortedArray
  BaseSharedShmP< PrimitiveArray<T> > *GetArray() const { return List.GetArray(); }
  
private:
  // This is an array of pointers to PrimitiveArrays of T
  // It is a BaseSharedShm1D because PrimitiveArray derives from BaseSharedObject
  BaseSharedShm1D< PrimitiveArray<T> > List; 

  T DefaultValue;
  
  int BStepSize;
  int BStartSize;

  Primitive2dArray(const Primitive2dArray<T>& array);  // not implemented

};


// for memcpy and memcmp
#include <string.h>


//////////////////////////////////////////////////////////////////////////////////
//
//         PrimitiveArray template class
//


template <class T>
PrimitiveArray<T>::PrimitiveArray(const ev_ShmDebugInfo &info, T default_value,
				  int step_size, int start_size)
  : BaseSharedObject(),
    Array(),
    Length(0),
    StepSize(step_size),
    DefaultValue(default_value)
{
  tr_assert(step_size > 0);
  tr_assert(start_size >= 0);

  ev_ShmDebugInfo::StoreInfo(Array, info);
  
  Resize(start_size - 1);
}


template <class T>
PrimitiveArray<T>::PrimitiveArray(const ev_ShmDebugInfo &info, const T *new_data,
				  int num_elements, T default_value, int step_size)
  : BaseSharedObject(),
    Array(),
    Length(0),
    StepSize(step_size),
    DefaultValue(default_value)
{
  tr_assert(step_size > 0);
  tr_assert(num_elements >= 0);
  tr_assert(new_data == NULL ? num_elements == 0 : 1);

  ev_ShmDebugInfo::StoreInfo(Array, info);

  if (num_elements > 0) {
    Resize(num_elements - 1);
  
    T *data = GetArray();
    tr_assert(data != NULL);
    memcpy(data, new_data, num_elements * sizeof(T));
  }
}


template <class T>
PrimitiveArray<T>::PrimitiveArray(const PrimitiveArray<T> &arr,
                                  const ev_ShmDebugInfo &info)
  : BaseSharedObject(),
    Array(),
    Length(0),
    StepSize(arr.StepSize),
    DefaultValue(arr.DefaultValue)
{
  ev_ShmDebugInfo::StoreInfo(Array, info);

  *this = arr;
}


template <class T>
PrimitiveArray<T>::~PrimitiveArray()
{
  ev_ShmDebugInfo::FindInfo(Array, true);
  
  if (!Array.IsNull()) {
    Array.free();
    Length = 0;
  }
}


template <class T>
void PrimitiveArray<T>::Resize(int required_index)
{
  if (required_index >= Length) {
    int required_size = (required_index < 0) ? 0 : (((int) (required_index / ((StepSize) ? StepSize : 1))) + 1) * StepSize;
    int memory_required = required_size * (int)sizeof(T);//32_to_64_porting
    
    if (Length == 0) {
      tr_assert(Array.IsNull());
      Array.malloc(memory_required, GetDebugInfo());
      tr_assert(!Array.IsNull());
    }
    else
      Array.realloc(memory_required, GetDebugInfo());
    int temp = Length;
    
    Length = required_size;
    
    T* arr = Array.dref ();
    for (int ii = temp; ii < Length; ii++)
      arr[ii] = DefaultValue;
  }
}


template <class T>
PrimitiveArray<T>& PrimitiveArray<T>::operator=(const PrimitiveArray<T> &other)
{
  if (this == &other)
    return *this;

  StepSize = other.StepSize;
  tr_assert(StepSize > 0);

  tr_assert(other.Length >= 0);

  DefaultValue = other.DefaultValue;
  if (other.Length > 0) {
    Resize(other.Length - 1);			/* Resize points to last index */

    T* from_data = other.GetArray();
    T* to_data = GetArray();
    tr_assert(from_data != NULL);
    tr_assert(to_data != NULL);
	
    // I changed this to use other.Length, NOT Length, because it is possible for
    // these to be different if the input array was PreSizedExact and we want to
    // be sure we only copy what the input array actually has. If this Length was
    // allocated larger (e.g. if other.Length is 9, but StepSize is 2) then Resize
    // already filled the extra with the default value. -- diana, 6/2002
    memcpy(to_data, from_data, other.Length * sizeof(T));
  }

  // If current array was already larger than other array,
  // we need to clear the remaining elements by setting DefaultValue in all of them.
  if (Length > other.Length) {
    T* to_data = GetArray ();
    tr_assert (to_data != NULL);
    for (int ii = other.Length; ii < Length; ii++)
      to_data[ii] = DefaultValue;
  }
  
  return *this;
}


template <class T>
T& PrimitiveArray<T>::operator[](int i)
{
  if (i >= Length)
    Resize(i);
  
  return (*(Array.dref() + i));
}


// I want to make this return a const&, but I have to finish first cause the classes
// that derive from IntArray, e.g. ByteArray, call this in their const versions
template <class T>
const T& PrimitiveArray<T>::operator[](int i) const
{
  if (i >= Length) {
    PrimitiveArray<T> *non_const_this = (PrimitiveArray<T> *)this;
    non_const_this->Resize(i);
  }
  
  return (*(Array.dref() + i));
}


template <class T>
T PrimitiveArray<T>::GetData(int index) const
{
  if (index < 0 || index >= Length)
    return DefaultValue;

  return (*(Array.dref() + index));
}


template <class T>
int PrimitiveArray<T>::operator==(const PrimitiveArray<T> &other) const
{
  if (this == &other)
    return 1;

  int my_largest = LargestDefined();
  int other_largest = other.LargestDefined();

  if (my_largest != other_largest)
    return 0;

  T* my_data = GetArray();
  T* other_data = other.GetArray();

  if (my_data == other_data) // I don't see how they can both have the same array ptr
                             // but this allows for the case where both are NULL
    return 1;

  if (my_data == NULL)
    return 0;
  if (other_data == NULL)
    return 0;

  return memcmp(my_data, other_data, (my_largest+1) * sizeof(T)) == 0;
}


/*
 *      Move everything from position index on one cell to the right
 *      and nullify the entry at position index.
 *
 */
template <class T>
void PrimitiveArray<T>::Skootch(int index)
{
  tr_assert(index >= 0);
  int size = GetSize();

  if (index < size) {
    auto *ptr = GetArray();
    if (ptr[size-1] != DefaultValue)
    {    
      Resize(size);
      ptr = GetArray();
    }
    else
      --size;
    std::copy_backward(&ptr[index], &ptr[size], &ptr[size+1]);
    ptr[index] = DefaultValue;
  }
}


/*
 *      Move everything to the right of position index one cell
 *      to the left overwriting position index.
 *
 */
template <class T>
void PrimitiveArray<T>::Squeeze(int index)
{
  tr_assert (index >= 0);
  int size = GetSize();
  T* ptr = GetArray();

  if (index < size) {
    for (int jj = index; jj < size - 1; jj++)
      ptr[jj] = ptr[jj + 1];
    ptr[size - 1] = DefaultValue;
  }
}


template <class T>
int PrimitiveArray<T>::FindValue(T value, int which_instance) const
{
  int count = 0;
  T* ptr = GetArray();
  for (int ii = 0; ii < GetSize(); ii++)
    if (ptr[ii] == value && ++count == which_instance)
      return ii;

  return -1;
}


template <class T>
int PrimitiveArray<T>::Max(int start, int stop)
{
  T max_value = (*this)[start];
  int max_index = start;

  for (int ii = start + 1; ii <= stop; ii++) {
    if ((*this)[ii] > max_value) {
      max_value = (*this)[ii];
      max_index = ii;
    }
  }
  
  return max_index;
}


template <class T>
int PrimitiveArray<T>::Min(int start, int stop)
{
  T min_value = (*this)[start];
  int min_index = start;
  
  for (int ii = start + 1; ii <= stop; ii++) {
    if ((*this)[ii] < min_value) {
      min_value = (*this)[ii];
      min_index = ii;
    }
  }

  return min_index;
}


template <class T>
int PrimitiveArray<T>::StickIt(T value)
{
  int where = FindEmpty();
  (*this)[where] = value;
  return where;
}


template <class T>
int PrimitiveArray<T>::FindEmpty(int start)
{
  int max_index = GetSize();
  T* ptr = GetArray();

  for(int index = start; index < max_index; index++)
    if (ptr[index] == DefaultValue)
      return index;

  if (start > max_index) max_index = start;

  // operator[] always resizes - so I got rid of the ASSERT that IntArray was doing.
  (*this)[max_index];
  
  return max_index;
}


template <class T>
int PrimitiveArray<T>::LargestDefined() const
{
  int ii = GetSize() - 1;
  T* ptr = GetArray();

  EV_ASSERT1(ii==-1 || ptr != NULL,
	     "PrimitiveArray::LargestDefined(): GetArray return NULL, but GetSize() is %d", 
	     ii+1);
  
  while (ii >= 0 && ptr[ii] == DefaultValue)
    ii--;
  
  return ii;
}


template <class T>
T* PrimitiveArray<T>::GetArray() const
{
    return Array.dref();
}


template <class T>
void PrimitiveArray<T>::Zap()
{
  T* ptr = GetArray();
  for (int ii = 0; ii < GetSize(); ii++)
    ptr[ii] = GetDefault();
}


template <class T>
void PrimitiveArray<T>::Memory_Destroy()
{
  if(!Array.IsNull()) Array.free();
  Array.SetNull();
  Length = 0;
}


template <class T>
void PrimitiveArray<T>::PreSizeExact(int required_index)
{
  // ignore current step size, make sure the array is big enough
  // to hold data in required_index
  int saved_step_size = StepSize;

  StepSize = 1;
  Resize(required_index);
  
  // put the step size back so the array resizes using the step
  // size if a resize is required.
  StepSize = saved_step_size;
}



//////////////////////////////////////////////////////////////////////////////////
//
//         Primitive2dArray template class
//

template <class T>
Primitive2dArray<T>::Primitive2dArray(const ev_ShmDebugInfo &dbginfo, T default_value,
				      int a_step, int a_start, int b_step, int b_start)
  : BaseSharedObject(),
    List(dbginfo, a_step, a_start),
    DefaultValue(default_value),
    BStepSize(b_step),
    BStartSize(b_start)
{
  tr_assert(b_step > 0);
  tr_assert(b_start >= 0);
}


template <class T>
Primitive2dArray<T>::Primitive2dArray(const Primitive2dArray<T>& array,
				      const ev_ShmDebugInfo& dbginfo)
  : BaseSharedObject(),
    List(dbginfo, array.List.GetStepSize(), array.List.GetSize()),
    BStepSize(array.BStepSize),
    BStartSize(array.BStartSize),
    DefaultValue(array.DefaultValue)
{
  *this = array;
}


template <class T>
Primitive2dArray<T>::~Primitive2dArray()
{
 int size = List.GetSize();
 for (int ii = size-1; ii >= 0; ii--) {
   PrimitiveArray<T> *ptr = List[ii].dref();
   if (ptr != NULL) {
     delete ptr;
     List[ii].SetNull();
   }
 } 
}


template<class T>
Primitive2dArray<T>& Primitive2dArray<T>::operator=(const Primitive2dArray<T>& array)
{
  if (this == &array)
    return *this;

  List.SetStepSize(array.List.GetStepSize());
  BStepSize = array.BStepSize;
  BStartSize = array.BStartSize;
  DefaultValue = array.DefaultValue;

  // Note that I am intentionally not calling Zap in the code below because it calls
  // LargestDefined and makes checks that have effectively already been made here
  // I especially don't want the overhead of LargestDefined.
  int size = array.List.GetSize();
  for (int i = size-1; i >= 0; i--) {
    if (array.List[i].IsNull()) {
      if (!List[i].IsNull()) {
        // no entry at this spot in the other list, so delete this one
        PrimitiveArray<T> *ptr = List[i].dref();
        delete ptr;
        List[i].SetNull();
      }
    }
    else {
      // copy other entry into this list
      PrimitiveArray<T> *ptr = List[i].dref();
      if (ptr == NULL) {
        List[i] = *new(List.GetDebugInfo())
          PrimitiveArray<T>(*array.List[i].dref(), List.GetDebugInfo());
      }
      else
        *ptr = *array.List[i].dref();
    }
  }

  // If current array was already larger than other array,
  // we need to clear the remaining elements by setting them to null.
  int oldSize = List.GetSize();
  if (oldSize > size)
    for (int ii = size; ii < oldSize; ii++) {
      if (!List[ii].IsNull()) {
        PrimitiveArray<T> *ptr = List[ii].dref();
        delete ptr;
      }
      List[ii].SetNull();
    }

  return *this;
}


template<class T>
PrimitiveArray<T>& Primitive2dArray<T>::operator[](int index)
{
  PrimitiveArray<T> *item = List[index].dref();
  if (item == NULL) {
    item = new(List.GetDebugInfo())
      PrimitiveArray<T>(List.GetDebugInfo(), DefaultValue, BStepSize, BStartSize);
    List[index] = *item;
  }
  
  return *item;  
}


template<class T>
const PrimitiveArray<T>& Primitive2dArray<T>::operator[](int index) const
{
  // I really hate modifying const objects -- but many of the existing 2d array
  // implementations create the 1d array at the given index (when it is does not yet
  // exist), even in the const version operator[]. So this is the safest choice for
  // those 2d arrays that were doing this. For those that were not there's no impact.
  Primitive2dArray<T> *non_const_this = (Primitive2dArray<T> *)this;
  return (*non_const_this)[index];
}


template<class T>
int Primitive2dArray<T>::LongestRow() const
{
  int max_index = LargestDefined ();
  int longest_row = -1;
  
  for (int index = 0; index <= max_index; index++) {
    int row_size = (*this)[index].LargestDefined ();
    if (row_size > longest_row)
      longest_row = row_size;
  }
  return longest_row;
}


template<class T>
void Primitive2dArray<T>::PreSize(int aa)
{
  if(aa < 0) aa = 0;
  for (int ii = aa; ii >= 0; ii--)
    (*this)[ii];
}


template<class T>
void Primitive2dArray<T>::PreSize(int aa, int bb)
{
  if(aa < 0) aa = 0;
  if(bb < 0) bb = 0;
  for (int ii = aa; ii >= 0; ii--)
    (*this)[ii][bb];
}


template<class T>
void Primitive2dArray<T>::Squeeze(int index)
{
  tr_assert(index >= 0);
  int largest_index = List.LargestDefined ();
  if (index <= largest_index) {
    Zap(index);

    for (int jj = index; jj <= largest_index - 1; jj++)
      List[jj] = List[jj + 1];
    List[largest_index].SetNull();
  }
}


template<class T>
void Primitive2dArray<T>::Skootch(int index)
{
  tr_assert(index >= 0);
  int largest_index = List.LargestDefined ();
  if (index <= largest_index) {
    List.Skootch (index);
    List[index] = *new(List.GetDebugInfo()) 
      PrimitiveArray<T> (List.GetDebugInfo(), DefaultValue, BStepSize, BStartSize);
  }
}


template<class T>
bool Primitive2dArray<T>::IsNull (int index) const
{
  bool is_null = true;
  if ((index >= 0) && (index < List.GetSize())) {
    is_null = (List[index].dref() == NULL);
  }
  return (is_null);
}


template<class T>
void Primitive2dArray<T>::Zap(int index)
{
  int largest_index = List.LargestDefined ();
  if (index <= largest_index)
    if (!List[index].IsNull()) {
      PrimitiveArray<T> *ptr = List[index].dref();
      delete ptr;
      List[index].SetNull();
    }
}


template<class T>
void Primitive2dArray<T>::Zap()
{
  int size = List.GetSize();
  for (int ii = size-1; ii >= 0; ii--)
    Squeeze(ii);
}


template<class T>
void Primitive2dArray<T>::SetBStepSize(int step)
{
  BStepSize = step;
  int size = GetSize();
  for (int index = 0; index < size; index++)
    if (!List[index].IsNull()) {
      PrimitiveArray<T> *ptr = List[index].dref ();
      ptr->SetStepSize(step);
    }
}

