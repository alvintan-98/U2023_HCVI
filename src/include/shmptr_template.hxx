////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Julie Techasaratoole (juliet)
// Module:      shmptr_template.hxx
// Created:     Dec 21, 1998
//
// Description:
//
// History:
//    Date      Author        Comments
//    --------  ---           ------------------------------------------------
//    12/21/98  JT.           Initial implementation by juliet
//    7/2002    CoreCleanup   Added hierachy and completion of API
//              Project Team
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/include/shmptr_template.cxx
//
////////////////////////////////////////////////////////////////////////////////

#if !defined(SHMPTR_TEMPLATE_HXX)
#define SHMPTR_TEMPLATE_HXX


#include <stdio.h>
#if !defined(STAND_ALONE)

#include <Shmptr.hxx>

#if defined(PHASE_EV_LIB) || defined(PHASE_EXEC_LIB) || defined(PHASE_EV_TOOLS) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM) || defined(PHASE_ART) || defined(PHASE_EV_COM) || defined(PHASE_LTX_COM) || defined(PHASE_TPA)

// Ideally, the array templates should each go in their own files so that we don't
// have the overhead of include these everywhere. We will come back and do that if we
// have time, if not we may postpone it to OStore.
#include <ShmptrArray.hxx>
#include <shmptr_2d_array.hxx>

#endif

#else

#include <VirtPtr.h>

#endif

#include <primitives.h>

////////////////////////////////////////////////////////////////////////////////
// Generic shmptr template class.
//
// If your class is a descendent of BaseSharedObject,
// then this IS NOT what you should derive your pointer class from.
// Use one of BaseSharedShmP, BaseTypedShmP, or BaseSymbolShmP defined below.
////////////////////////////////////////////////////////////////////////////////
template<class T> class ShmP : public shmptr
{ 
   public: 
      ShmP() : shmptr() {}
      ~ShmP() {}
      ShmP(const ShmP<T>& other) : shmptr(other) {}
      ShmP(const T& tt) : shmptr((void*)&tt) {}
      ShmP(const T* tt) : shmptr((void*)tt) {}

#if defined(PHASE_EV_LIB) || defined(PHASE_EXEC_LIB) || defined(PHASE_EV_TOOLS) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM) || defined(PHASE_ART) || defined(PHASE_EV_COM) || defined(PHASE_LTX_COM) || defined(PHASE_TPA)
      // This constructor is not defined in VirtPtr and is used for 'shm:%hu:%d:' formatted strings
      ShmP(const char *cmd_line_arg) : shmptr(cmd_line_arg) {}
#endif

      ShmP<T>& operator=(const ShmP<T>& other)
            { shmptr::operator=(other); return *this; } 
      ShmP<T>& operator=(const T& tt)
            { shmptr::operator=(tt); return *this; } 
      ShmP<T>& operator=(const T* ptr)
	      // casting to void* so that callers instantiating this do not need to know
	      // that <T> derives from BaseSharedObject
            { if (ptr) shmptr::operator=(shmptr((void *)ptr));
              else SetNull(); 
              return *this; 
            }

      T* dref() const { return (T*)shmptr::dref(); } 
      T* operator->() const; // see inline below ...{ return dref(); } 

      static ShmP<T> SHMNULL() { return ShmP<T>(); }


      T* instantiate( void )
      {
	 T* ptr = dref();
	 if( ptr == NULL )
	 {
	    ptr = new( BASE_SHMINFO ) T();
	    *this = *ptr;
	 }
	 return ptr;
      }

      void DebugDump(FILE *file, int indent) const;

   private:
      // These are intentionally not implemented to protect the typesafety that these
      // templates are providing for us.
      ShmP<T>& operator=(const shmptr& stranger);
      ShmP( const shmptr& ptr );
  
   protected:
     // This is only for subclasses to call and those subclasses are also expected 
     // to protect the typesafety  
     ShmP(void *ptr) : shmptr(ptr) {}
}; 

template <class T>
#ifndef WS6
inline
#endif
T*  ShmP<T>::operator->() const
{
  return dref();
}

template <class T>
#ifndef WS6
inline
#endif
void ShmP<T>::DebugDump(FILE *file, int indent) const
{
  T* ptr = dref();
  if( ptr != NULL ) ptr->DebugDump(file,indent);
}

////////////////////////////////////////////////////////////////////////////////
// Specialized shmptr template class for BaseSharedObjects.
//
// Use this to instantiate pointers to subclasses of BaseSharedObject,
//
// If your class is a descendent of BaseTypedObject
// then this IS NOT what you should derive your pointer class from.
// Use one of BaseTypedShmP, or BaseSymbolShmP defined below.
////////////////////////////////////////////////////////////////////////////////
template<class T> class BaseSharedShmP : public ShmP<BaseSharedObject>
{
   public: 
      BaseSharedShmP() : ShmP<BaseSharedObject>() {}; 
      ~BaseSharedShmP() {}; 
      BaseSharedShmP(const BaseSharedShmP<T>& other) : ShmP<BaseSharedObject>(other) {}; 
      BaseSharedShmP(const T& tt) : ShmP<BaseSharedObject>((void*)&tt) {}; 
      BaseSharedShmP(const T* tt) : ShmP<BaseSharedObject>((void*)tt) {}; 
      BaseSharedShmP(const BaseSharedObject& obj) 
	: ShmP<BaseSharedObject>((void*)&obj) {}

#if defined(PHASE_EV_LIB) || defined(PHASE_EXEC_LIB) || defined(PHASE_EV_TOOLS) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM) || defined(PHASE_ART) || defined(PHASE_EV_COM) || defined(PHASE_LTX_COM) || defined(PHASE_TPA)
      BaseSharedShmP(const char *cmd_line_arg) : ShmP<BaseSharedObject>(cmd_line_arg) {}
#endif
  
      BaseSharedShmP<T>& operator=(const BaseSharedShmP<T>& other)
            { ShmP<BaseSharedObject>::operator=(other); return *this; } 
  
      BaseSharedShmP<T>& operator=(const T* other);

      BaseSharedShmP<T>& operator=(const T& other)
      { ShmP<BaseSharedObject>::operator=((BaseSharedObject&)other); return *this; }

  
    T* dref() const;
    
    T* operator->() const; //see inline below......{ return dref(); } 
  
      static BaseSharedShmP<T> SHMNULL() { return BaseSharedShmP<T>(); }
      
      T* instantiate( void );


   private:
      // These are intentionally not implemented to protect the typesafety that these
      // templates are providing for us.
      BaseSharedShmP<T>& operator=(const shmptr& stranger);
      BaseSharedShmP( const shmptr& ptr );

   protected:
     // This is only for subclasses to call and those subclasses are also expected 
     // to protect the typesafety  
     BaseSharedShmP(void *ptr) : ShmP<BaseSharedObject>(ptr) {};
};

template <class T>
#ifndef WS6
inline
#endif
T*  BaseSharedShmP<T>::operator->() const
{
  return dref();
}

template <class T>
#ifndef WS6
inline
#endif
T* BaseSharedShmP<T>::dref() const { return (T*)ShmP<BaseSharedObject>::dref(); }

template <class T>
#ifndef WS6
inline
#endif
T*  BaseSharedShmP<T>::instantiate( void )
{
  T* ptr = dref();
  if( ptr == NULL ) {
    ptr = new( BASE_SHMINFO ) T();
    *this = *ptr;
  }
  return ptr;
}

template <class T>
#ifndef WS6
inline
#endif
BaseSharedShmP<T>& BaseSharedShmP<T>::operator=(const T* other)
{ ShmP<BaseSharedObject>::operator=((BaseSharedObject*)other); return *this; }

////////////////////////////////////////////////////////////////////////////////
// Specialized shmptr template class for BaseTypedObjects.
//
// Use this to instantiate pointers to subclasses of BaseTypedObject,
//
// If your class is a descendent of BaseStatusObj
// then this IS NOT what you should derive your pointer class from.
// Use BaseStatusShmP defined below.
////////////////////////////////////////////////////////////////////////////////
#define BaseTypedShmP BaseSharedShmP


////////////////////////////////////////////////////////////////////////////////
// Specialized shmptr template class for BaseStatusObjects.
//
// Use this to instantiate pointers to subclasses of BaseStatusObj
//
// If your class is a descendent of BaseSymbol
// then this IS NOT what you should derive your pointer class from.
// Use BaseSymbolShmP defined below.
////////////////////////////////////////////////////////////////////////////////
#define BaseStatusShmP BaseTypedShmP


////////////////////////////////////////////////////////////////////////////////
// Specialized shmptr template class for BaseSymbols.
//
// Use this to instantiate pointers to subclasses of BaseSymbol.
//
////////////////////////////////////////////////////////////////////////////////
class BaseSymbol;

template<class T> class BaseSymbolShmP : public BaseStatusShmP<BaseSymbol>
{
   public: 
      BaseSymbolShmP() : BaseStatusShmP<BaseSymbol>() {}; 
      ~BaseSymbolShmP() {}; 
      BaseSymbolShmP(const BaseSymbolShmP<T>& other) : BaseStatusShmP<BaseSymbol>(other) {}; 
      BaseSymbolShmP(const T& tt) : BaseStatusShmP<BaseSymbol>((void*)&tt) {}; 
      BaseSymbolShmP(const T* tt) : BaseStatusShmP<BaseSymbol>((void*)tt) {}; 
      BaseSymbolShmP(const BaseSharedObject& obj) : BaseStatusShmP<BaseSymbol>(obj) {}

#if defined(PHASE_EV_LIB) || defined(PHASE_EXEC_LIB) || defined(PHASE_EV_TOOLS) || defined(PHASE_EXEC_TOOLS) || defined(PHASE_TM) || defined(PHASE_ART) || defined(PHASE_EV_COM) || defined(PHASE_LTX_COM) || defined(PHASE_TPA)
      BaseSymbolShmP(const char *cmd_line_arg) : BaseStatusShmP<BaseSymbol>(cmd_line_arg) {}
#endif

      BaseSymbolShmP<T>& operator=(const BaseSymbolShmP<T>& other)
            { BaseStatusShmP<BaseSymbol>::operator=(other); return *this; } 
  
      BaseSymbolShmP<T>& operator=(const T& other)
            { BaseStatusShmP<BaseSymbol>::operator=((BaseSymbol&)other); return *this; } 

      BaseSymbolShmP<T>& operator=(const T* other);
  
      T* dref() const { return (T*)BaseStatusShmP<BaseSymbol>::dref(); } 
      T* operator->() const; // see inline below ...{ return dref(); } 
      T* instantiate( void ) { return (T*)BaseStatusShmP<BaseSymbol>::instantiate(); }

      static BaseSymbolShmP<T> SHMNULL() { return BaseSymbolShmP<T>(); }
 
   private:
      // These are intentionally not implemented to protect the typesafety that these
      // templates are providing for us.
      BaseSymbolShmP<T>& operator=(const shmptr& stranger);
      BaseSymbolShmP( const shmptr& ptr );

   protected:
     // This is only for subclasses to call and those subclasses are also expected 
     // to protect the typesafety  
     BaseSymbolShmP(void *ptr) : BaseStatusShmP<BaseSymbol>(ptr) {};
};

template <class T>
#ifndef WS6
inline
#endif
T*  BaseSymbolShmP<T>::operator->() const
{
  return dref();
}
template <class T>
#ifndef WS6
inline
#endif
BaseSymbolShmP<T>& BaseSymbolShmP<T>::operator=(const T* other)
{ BaseStatusShmP<BaseSymbol>::operator=((BaseSymbol*)other); return *this; } 

////////////////////////////////////////////////////////////////////////////////
//
// Generic ShmptrArray template class for shmptrs.
//
////////////////////////////////////////////////////////////////////////////////
template<class T> class Shm1D : public ShmptrArray { 
   public: 
      Shm1D(const ev_ShmDebugInfo &debugInfo, int step_size = 1, int start_size = 0)
	 : ShmptrArray(debugInfo, step_size, start_size) {} 
      ~Shm1D() {}; 

      Shm1D(const Shm1D<T>& other, const ev_ShmDebugInfo &debugInfo) : ShmptrArray(other, debugInfo) {}; 

      // diana -- I wasn't going to add this unless I found a user -- when eliminating
      // ShmptrSArray, which had it, I found a user of ShmptrSArray::operator= in
      // MemoryDescriptor. So I added ShmptrArray::operator= and this interface
      Shm1D<T>& operator=(const Shm1D<T> &other) 
          { return (Shm1D<T>&)ShmptrArray::operator=(other); }

      ShmP<T>& operator[](int index)
      {
	return (ShmP<T>&)ShmptrArray::operator[](index);
      }
  
      const ShmP<T>& operator[](int index) const
      {
	return (ShmP<T>&)ShmptrArray::operator[](index);
      }

      ShmP<T>* GetArray() const; //see inline below { return (ShmP<T>*) ShmptrArray::GetArray(); }

      void DebugDump(FILE *file, int indent) const
          {
		  int last = LargestDefined();
		  for( int ii = 0; ii <= last; ii++ )
		  {
			  fprintf(file,"%s (Shm1D::DebugDump) Row: %d\n",ev_Indent(indent),ii);
			  (*this)[ii].DebugDump(file,indent);
		  }
          }
      void DebugDump(FILE *file, int indent, const char *header) const
          {
		  int last = LargestDefined();
		  for( int ii = 0; ii <= last; ii++ )
		  {
			  fprintf(file,"%s %s %d\n",ev_Indent(indent),header,ii);
			  (*this)[ii].DebugDump(file,indent);
		  }
          }

private:
  Shm1D(const Shm1D<T>& other); // not implemented

};

template <class T>
#ifndef WS6
inline
#endif
ShmP<T> *Shm1D<T>::GetArray() const
{
  return (ShmP<T>*) ShmptrArray::GetArray();  
} 

////////////////////////////////////////////////////////////////////////////////
//
// Generic ShmptrArray template classes for BaseSharedObjects and BaseSymbols.
//
////////////////////////////////////////////////////////////////////////////////
template<class T> class BaseSharedShm1D : public Shm1D<T> { 
   public:
   
      BaseSharedShm1D(const ev_ShmDebugInfo &debugInfo, int step_size = 1,
		      int start_size = 0);

      BaseSharedShm1D(const BaseSharedShm1D<T>& other, 
		      const ev_ShmDebugInfo &debugInfo);

      ~BaseSharedShm1D() {}; 

      BaseSharedShm1D<T>& operator=(const BaseSharedShm1D<T> &other) 
            { return (BaseSharedShm1D<T>&)Shm1D<T>::operator=(other); }

      BaseSharedShmP<T>& operator[](int index)
            { return (BaseSharedShmP<T>&)Shm1D<T>::operator[](index); } 
      const BaseSharedShmP<T>& operator[](int index) const
            { return (BaseSharedShmP<T>&)Shm1D<T>::operator[](index); } 

      BaseSharedShmP<T>* GetArray() const
      		{ return (BaseSharedShmP<T>*) Shm1D<T>::GetArray(); }

      void DebugDump(FILE *file, int indent) const
          {
		  Shm1D<T>::DebugDump(file,indent);
          }
      void DebugDump(FILE *file, int indent, const char *header) const
          {
		  Shm1D<T>::DebugDump(file,indent,header);
          }

   private: 
      BaseSharedShm1D(const BaseSharedShm1D<T>& other); // not implemented
};

template <class T>
#ifndef WS6
inline
#endif
BaseSharedShm1D<T>::BaseSharedShm1D(const ev_ShmDebugInfo &debugInfo, int step_size ,
		      int start_size )
	 : Shm1D<T>(debugInfo, step_size, start_size) 
{} 

template <class T>
#ifndef WS6
inline
#endif
BaseSharedShm1D<T>::BaseSharedShm1D(const BaseSharedShm1D<T>& other, 
		      const ev_ShmDebugInfo &debugInfo) 
	: Shm1D<T>(other, debugInfo) 
{} 

#define BaseTypedShm1D  BaseSharedShm1D
#define BaseStatusShm1D BaseTypedShm1D

template<class T> class BaseSymbolShm1D : public BaseStatusShm1D<T> { 
   public: 
      BaseSymbolShm1D(const ev_ShmDebugInfo &debugInfo, int step_size = 1,
		      int start_size = 0)
	 : BaseStatusShm1D<T>(debugInfo, step_size, start_size) {} 

      BaseSymbolShm1D(const BaseSymbolShm1D<T>& other, const ev_ShmDebugInfo &debugInfo) : BaseStatusShm1D<T>(other, debugInfo) {}; 

      ~BaseSymbolShm1D() {}; 

      BaseSymbolShm1D<T>& operator=(const BaseSymbolShm1D<T> &other) 
            { return (BaseSymbolShm1D<T>&)BaseStatusShm1D<T>::operator=(other); }

      BaseSymbolShmP<T>& operator[](int index)
            { return (BaseSymbolShmP<T>&)BaseStatusShm1D<T>::operator[](index); } 
      const BaseSymbolShmP<T>& operator[](int index) const
            { return (BaseSymbolShmP<T>&)BaseStatusShm1D<T>::operator[](index); } 
      BaseSymbolShmP<T>* GetArray() const
      		{ return (BaseSymbolShmP<T>*) BaseStatusShm1D<T>::GetArray(); }

   private: 

      BaseSymbolShm1D(const BaseSymbolShm1D<T>& other); // not implemented

};


////////////////////////////////////////////////////////////////////////////////
//
// Deepcopy version of ShmptrArray template class.
//
////////////////////////////////////////////////////////////////////////////////

// This version of the ShmptrArray template does deep copies in its copy
// constructors and has a version of the copy constructor that also has a
// BaseSymbol* argument. In order to use this template, the class T must also have a
// copy constructor that has a BaseSymbol* argument.
template<class T> class Shm1dDeepCopy : public Shm1D<T> { 
   public: 
      Shm1dDeepCopy(const ev_ShmDebugInfo &debugInfo, int step_size = 1,
		    int start_size = 0)
	 : Shm1D<T>(debugInfo, step_size, start_size) {} 
      ~Shm1dDeepCopy() {}; 

      Shm1dDeepCopy(const Shm1dDeepCopy<T>& other, const ev_ShmDebugInfo &debugInfo) 
	: Shm1D<T>(debugInfo, other.GetStepSize(), other.GetSize())
      {
	int size = other.GetSize ();
	for (int ii = size - 1; ii >= 0; ii--)
	  {
	    T *t = other[ii].dref ();
	    if (t != NULL)
	      (*this)[ii] = *new(debugInfo) T (*t);
	  }

      }

      // I need to eliminate the warnings about creating temporaries for the parent
      // arg... I have two choices: don't make it a reference or make it a 
      // const reference. I don't want to make it a const reference because the
      // constructor of T that takes this as an arg may not be const. So at least
      // for now I am not making it a reference.
      Shm1dDeepCopy(const Shm1dDeepCopy<T>& other, 
		    BaseStatusShmP<BaseSymbol> parent,
		    const ev_ShmDebugInfo &debugInfo)
	: Shm1D<T>(debugInfo, other.GetStepSize(), other.GetSize())
      {
	int size = other.GetSize ();
	for (int ii = size - 1; ii >= 0; ii--)
	  {
	    T *t = other[ii].dref ();
	    if (t != NULL)
	      (*this)[ii] = *new(debugInfo) T (*t, parent);
	    else
	      (*this)[ii].SetNull();
	  }

      }

      Shm1dDeepCopy(const Shm1dDeepCopy<T>& other, BaseSymbol *parent,
		    const ev_ShmDebugInfo &debugInfo)
	: Shm1D<T>(debugInfo, other.GetStepSize(), other.GetSize())
      {
	int size = other.GetSize ();
	for (int ii = size - 1; ii >= 0; ii--)
	  {
	    const T *t = other[ii].dref ();
	    if (t != NULL)
	      (*this)[ii] = *new(debugInfo) T (*t, parent);
	    else
	      (*this)[ii].SetNull();
	  }

      }

  
   private: 
      void operator=(const Shm1dDeepCopy<T>&); /* not implemented */ 
      Shm1dDeepCopy(const Shm1dDeepCopy<T>& other);
};


template<class T> class BaseSharedShm1dDeepCopy : public Shm1dDeepCopy<T> { 
   public: 

      BaseSharedShm1dDeepCopy(const ev_ShmDebugInfo &debugInfo, int step_size = 1,
			      int start_size = 0);
      
      BaseSharedShm1dDeepCopy(const BaseSharedShm1dDeepCopy<T>& other, 
			      const ev_ShmDebugInfo &debugInfo) ;
      
      BaseSharedShm1dDeepCopy(const BaseSharedShm1dDeepCopy<T>& other, 
			      BaseStatusShmP<BaseSymbol> parent,
			      const ev_ShmDebugInfo &debugInfo);

      BaseSharedShm1dDeepCopy(const BaseSharedShm1dDeepCopy<T>& other,
			      BaseSymbol *parent,
			      const ev_ShmDebugInfo &debugInfo);


 
      ~BaseSharedShm1dDeepCopy() {}

      BaseSharedShmP<T>& operator[](int index)
            { return (BaseSharedShmP<T>&)Shm1dDeepCopy<T>::operator[](index); } 
      const BaseSharedShmP<T>& operator[](int index) const
            { return (BaseSharedShmP<T>&)Shm1dDeepCopy<T>::operator[](index); } 

      BaseSharedShmP<T>* GetArray() const
      		{ return (BaseSharedShmP<T>*) Shm1D<T>::GetArray(); }
  
   private: 
      void operator=(const BaseSharedShm1dDeepCopy<T>&); /* not implemented */ 
      BaseSharedShm1dDeepCopy(const BaseSharedShm1dDeepCopy<T>& other);
};

template <class T>
#ifndef WS6
inline
#endif
BaseSharedShm1dDeepCopy<T>::BaseSharedShm1dDeepCopy(const ev_ShmDebugInfo &debugInfo, int step_size ,
			      int start_size )
	 : Shm1dDeepCopy<T>(debugInfo, step_size, start_size) 
{} 

template <class T>
#ifndef WS6
inline
#endif
BaseSharedShm1dDeepCopy<T>::BaseSharedShm1dDeepCopy(const BaseSharedShm1dDeepCopy<T>& other, 
			      const ev_ShmDebugInfo &debugInfo) 
	: Shm1dDeepCopy<T>(other, debugInfo) 
{}

template <class T>
#ifndef WS6
inline
#endif
BaseSharedShm1dDeepCopy<T>::BaseSharedShm1dDeepCopy(const BaseSharedShm1dDeepCopy<T>& other, 
			      BaseStatusShmP<BaseSymbol> parent,
			      const ev_ShmDebugInfo &debugInfo)
	: Shm1dDeepCopy<T>(other, parent, debugInfo) 
{}

template <class T>
#ifndef WS6
inline
#endif
BaseSharedShm1dDeepCopy<T>::BaseSharedShm1dDeepCopy(const BaseSharedShm1dDeepCopy<T>& other,
			      BaseSymbol *parent,
			      const ev_ShmDebugInfo &debugInfo)
	: Shm1dDeepCopy<T>(other, parent, debugInfo) 
{}



#define BaseTypedShm1dDeepCopy BaseSharedShm1dDeepCopy
#define BaseStatusShm1dDeepCopy BaseTypedShm1dDeepCopy

template<class T> class BaseSymbolShm1dDeepCopy : public BaseStatusShm1dDeepCopy<T> { 
   public: 
      BaseSymbolShm1dDeepCopy(const ev_ShmDebugInfo &debugInfo, int step_size = 1,
			      int start_size = 0)
	 : BaseStatusShm1dDeepCopy<T>(debugInfo, step_size, start_size) {} 
      ~BaseSymbolShm1dDeepCopy() {}

      BaseSymbolShm1dDeepCopy(const BaseSymbolShm1dDeepCopy<T>& other, 
			      const ev_ShmDebugInfo &debugInfo) 
	: BaseStatusShm1dDeepCopy<T>(other, debugInfo) {}

      BaseSymbolShm1dDeepCopy(const BaseSymbolShm1dDeepCopy<T>& other, 
			      BaseStatusShmP<BaseSymbol> parent,
			      const ev_ShmDebugInfo &debugInfo)
	: BaseStatusShm1dDeepCopy<T>(other, parent, debugInfo) {}

      BaseSymbolShm1dDeepCopy(const BaseSymbolShm1dDeepCopy<T>& other,
			      BaseSymbol *parent,
			      const ev_ShmDebugInfo &debugInfo)
	: BaseStatusShm1dDeepCopy<T>(other, parent, debugInfo) {}
  
      BaseSymbolShmP<T>& operator[](int index)
            { return (BaseSymbolShmP<T>&)BaseStatusShm1dDeepCopy<T>::operator[](index); } 
      const BaseSymbolShmP<T>& operator[](int index) const
            { return (BaseSymbolShmP<T>&)BaseStatusShm1dDeepCopy<T>::operator[](index); } 

      BaseSymbolShmP<T>* GetArray() const
      		{ return (BaseSymbolShmP<T>*) BaseStatusShm1D<T>::GetArray(); }
  
   private: 
      void operator=(const BaseSymbolShm1dDeepCopy<T>&); /* not implemented */ 
      BaseSymbolShm1dDeepCopy(const BaseSymbolShm1dDeepCopy<T>& other);
};

// This is similar to Shm1dDeepCopy, except that the second template parameter,
// P (for parent), specifies the type that will be passed to the copy constructor
// and hence to the constructor of T
template<class T, class P> class Shm1dDeepCopy2 : public Shm1D<T> { 
   public: 
      Shm1dDeepCopy2(const ev_ShmDebugInfo &debugInfo, int step_size = 1,
		     int start_size = 0);

      ~Shm1dDeepCopy2() {}; 

      Shm1dDeepCopy2(const Shm1dDeepCopy2<T,P>& other, P *parent,
		     const ev_ShmDebugInfo &debugInfo)
	: Shm1D<T>(debugInfo, other.GetStepSize(), other.GetSize())
      {
	int size = other.GetSize ();
	for (int ii = size - 1; ii >= 0; ii--)
	  {
	    const T *t = other[ii].dref ();
	    if (t != NULL)
	      (*this)[ii] = *new(debugInfo) T (*t, parent);
	    else
	      (*this)[ii].SetNull();
	  }

      }
  
   private: 
      void operator=(const Shm1dDeepCopy2<T,P>&); /* not implemented */ 
      Shm1dDeepCopy2(const Shm1dDeepCopy2<T,P>& other);
};

template <class T, class P>
#ifndef WS6
inline
#endif
Shm1dDeepCopy2<T, P>::Shm1dDeepCopy2(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size): 
  Shm1D<T>(debugInfo, step_size, start_size) 
{}

template<class T> class Shm2D : public Shmptr2dArray
{ 
   public: 
      Shm2D(const ev_ShmDebugInfo &debugInfo, int a_step = 1, int a_start = 0, 
	    int b_step = 1, int b_start = 0)
	: Shmptr2dArray(debugInfo, a_step, a_start, b_step, b_start) {}; 
      Shm2D(const Shm2D<T>& other, const ev_ShmDebugInfo &debugInfo)
	      : Shmptr2dArray(other,debugInfo) {};
      ~Shm2D() {}; 

      Shm1D<T>& operator[](int index)
            { return (Shm1D<T>&)Shmptr2dArray::operator[](index); }
      const Shm1D<T>& operator[](int index) const
            { return (Shm1D<T>&)Shmptr2dArray::operator[](index); } 
      void DebugDump(FILE *file, int indent ) const
            { int last = LargestDefined();
	      for( int ii = 0; ii <= last; ii++ )
	      {
		      fprintf(file,"%s (Shm2D::DebugDump) Column: %d\n",ev_Indent(indent),ii);
		      (*this)[ii].DebugDump(file,indent);
	      }
	    }
      void DebugDump(FILE *file, int indent, const char *header2, const char *header1 ) const
            { int last = LargestDefined();
	      for( int ii = 0; ii <= last; ii++ )
	      {
		      fprintf(file,"%s %s %d\n",ev_Indent(indent),header2, ii);
		      (*this)[ii].DebugDump(file,indent, header1);
	      }
	    }

   private: 
      void operator=(const Shm2D<T>&); /* not implemented */ 
      Shm2D(const Shm2D<T>& other);
}; 

template<class T> class BaseSharedShm2D : public Shm2D<T> { 
   public: 
      BaseSharedShm2D(const ev_ShmDebugInfo &debugInfo, int a_step = 1, int a_start = 0, 
		      int b_step = 1, int b_start = 0);
      BaseSharedShm2D(const BaseSharedShm2D<T>& other, const ev_ShmDebugInfo &debugInfo)
	      : Shm2D<T>(other, debugInfo) {}
      ~BaseSharedShm2D() {}; 

      BaseSharedShm1D<T>& operator[](int index)
            { return (BaseSharedShm1D<T>&)Shm2D<T>::operator[](index); } 
      const BaseSharedShm1D<T>& operator[](int index) const
            { return (BaseSharedShm1D<T>&)Shm2D<T>::operator[](index); } 
      void DebugDump(FILE *file, int indent) const
      	    { Shm2D<T>::DebugDump(file,indent); }
      void DebugDump(FILE *file, int indent, const char *header2, const char *header1) const
      	    { Shm2D<T>::DebugDump(file,indent,header2,header1); }

   private: 
      void operator=(const BaseSharedShm2D<T>&); /* not implemented */ 
      BaseSharedShm2D(const BaseSharedShm2D<T>& other);
};

template <class T>
#ifndef WS6
inline
#endif
BaseSharedShm2D<T>::BaseSharedShm2D(const ev_ShmDebugInfo &debugInfo, int a_step,
				    int a_start, int b_step, int b_start)
  : Shm2D<T>(debugInfo, a_step, a_start, b_step, b_start)
{
}


#define BaseTypedShm2D BaseSharedShm2D
#define BaseStatusShm2D BaseTypedShm2D


template<class T> class BaseSymbolShm2D : public BaseStatusShm2D<T> { 
   public: 
      BaseSymbolShm2D(const ev_ShmDebugInfo &debugInfo, int a_step = 1, int a_start = 0, 
		      int b_step = 1, int b_start = 0);
      BaseSymbolShm2D(const BaseSymbolShm2D<T>& other, const ev_ShmDebugInfo &debugInfo);

      ~BaseSymbolShm2D() {}; 

      BaseSymbolShm1D<T>& operator[](int index)
            { return (BaseSymbolShm1D<T>&)BaseStatusShm2D<T>::operator[](index); } 
      const BaseSymbolShm1D<T>& operator[](int index) const
            { return (BaseSymbolShm1D<T>&)BaseStatusShm2D<T>::operator[](index); } 

   private: 
      void operator=(const BaseSymbolShm2D<T>&); /* not implemented */ 
      BaseSymbolShm2D(const BaseSymbolShm2D<T>& other);
};

template <class T>
#ifndef WS6
inline
#endif
BaseSymbolShm2D<T>::BaseSymbolShm2D(const ev_ShmDebugInfo &debugInfo, int a_step,
				    int a_start, int b_step, int b_start)
  : BaseStatusShm2D<T>(debugInfo, a_step, a_start, b_step, b_start)
{
}

template <class T>
#ifndef WS6
inline
#endif
BaseSymbolShm2D<T>::BaseSymbolShm2D(const BaseSymbolShm2D<T>& other,
				    const ev_ShmDebugInfo &debugInfo)
  : BaseStatusShm2D<T>(other, debugInfo)
{
}

// Template class for primitive data types
// 
// The -> operator is not implemented because the compiler
// insists that the return type be the template not T
//
template<class T> class ShmPrimitive : public shmptr
{
   public: 
      ShmPrimitive() : shmptr() {}; 
      ~ShmPrimitive() {}; 
      ShmPrimitive(int size, const ev_ShmDebugInfo &info) : shmptr( size, info) {};
      ShmPrimitive(const ShmPrimitive<T>& other) : shmptr(other) {}; 
      ShmPrimitive(const T& other) : shmptr((void *)&other) {}; 
      ShmPrimitive(const T* tt) : shmptr((void*)tt) {}; 

      ShmPrimitive<T>& operator=(const ShmPrimitive<T>& other)
            { shmptr::operator=(other); return *this; } 
      T& operator=(const T& other)
            { shmptr::operator=((void *)&other); return *dref(); } 
      T& operator=(const T* ptr)
            { if (ptr) shmptr::operator=(shmptr((void *)ptr));
              else SetNull(); 
              return *dref(); 
            }

      void destruct() { if (!IsNull()) { delete dref(); SetNull(); } }



      T* dref() const { return (T*)shmptr::dref(); } 
      // cant do this
      //T* operator->() const { return dref(); } 
};



#endif // SHMPTR_TEMPLATE_HXX
