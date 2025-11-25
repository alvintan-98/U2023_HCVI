#ifndef SHMPTRARRAY_HXX
#define SHMPTRARRAY_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: ShmptrArray - class for an array of shmptrs. The
		array resizes as necessary.

	History:
		created as a wrapper around Shmptr1dArray

 ***************************************************************************/

#include <shmptr_1d_array.hxx>

class ShmptrArray : public Shmptr1dArray 
{
	/* This class label is here so that people can start changing their stuff */
	/* to this class and have a real operator [] that returns a reference to */
    private:
        // this is the copy constructor
        //    ShmptrArray(const ShmptrArray &, const ev_ShmDebugInfo&)
        // so need to make sure the standard version can't be used.
	ShmptrArray ( const ShmptrArray &FromObject);

    public:
	ShmptrArray (const ev_ShmDebugInfo &debugInfo,int step_size = 1, 
		     int start_size = 0)
	  : Shmptr1dArray(debugInfo, step_size, start_size) { }
  
	ShmptrArray ( const ShmptrArray &FromObject, const ev_ShmDebugInfo &debugInfo) 
	  : Shmptr1dArray(FromObject,debugInfo) {}	/* copy constructor */
  
	~ShmptrArray () {}		/* The user is responsible for free()ing whatever
					   s/he puts in the array! */

	ShmptrArray& operator=(const ShmptrArray &FromObject) 
        { return (ShmptrArray&)Shmptr1dArray::operator=(FromObject); } 
    
	shmptr &operator[] (int index);	/* This is the normal way a user uses this class. */

	const shmptr &operator[] (int index) const;	/* Same as the above index but things cannot change, or be resized */

	void DebugDump( FILE *file, int indent) const
		{ Shmptr1dArray::DebugDump(file,indent); }
};


inline shmptr& ShmptrArray::operator[] (int index)
{
  shmptr *tmp = Shmptr1dArray::operator[](index);

  // This use to return SHMNULL if ptr is null -- that is very bad since the caller
  // could then inadvertently modify SHMNULL. Assert instead...
  // EV_ASSERT0(tmp != NULL,
  //          "ShmptrArray::operator[] trying to index an uninitialized element!!");

   if( !( tmp != NULL ) ) 
     ev_assert_fail(__FILE__,__LINE__,1,"ShmptrArray::operator[] trying to index an uninitialized element!!");

  return *tmp;
}


inline const shmptr& ShmptrArray::operator[] (int index) const
{
  const shmptr *tmp = Shmptr1dArray::operator[](index);

  // This use to return SHMNULL if ptr is null -- that is very bad since the caller
  // could then inadvertently modify SHMNULL. Assert instead...

   if( !( tmp != NULL ) ) 
     ev_assert_fail(__FILE__,__LINE__,1,"ShmptrArray::operator[] trying to index an uninitialized element!!");

  return *tmp;
}


#endif
