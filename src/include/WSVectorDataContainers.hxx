#ifndef WSVECTOR_DATA_CONTAINERS_HXX
#define WSVECTOR_DATA_CONTAINERS_HXX
    

/***************************************************************************
   Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

   Module:
      WSVectorDataContainers.hxx

   Created:
      3/29/93

   Purpose:

 	This file contains the classes used to store the differnt kinds of vector
	data. 

   History:
      4/6/93     GLT   Created.
      3/16/98    GLT   Add IndirectVectorData container to support DNT Vx250 mode.

 ***************************************************************************/


#include <stdio.h>
#if defined(STAND_ALONE)

// The StandAlonePrimitives.hxx file defines classes that are used
// to replace the classes in the else pared of STAND_ALONE if.
// This will  make the object work in virtual memory.
#ifndef STANDALONEPRIMITIVES_HXX
#endif

#if !defined(SAC_BASESYMBOL_HXX)
#endif

#if !defined(SAC_PGID_HXX)
#endif

#else
// The object is to be build for use in shared memory

#ifndef PRIMITIVES_H
#endif

#ifndef TR_TYPEDEFS
#endif


#endif // defined(STAND_ALONE)

#ifndef WSVECTOR_DATA_STORAGE_HXX
#include <WSVectorDataStorage.hxx>
#endif

#ifndef WSVECTOR_DATA_OBJECTS_HXX
#endif


#define CMT_BUF_SIZ 1024

/*************************************************************************
            WSLevelsDataBits
	Contains a vertical pin of data for EV_VECTOR_BLOCK_SIZE number of vectors
 *************************************************************************/
  
  class WSLevelsDataBits {
  public:
    
    WSLevelsDataBits():pin_data(NULL) {}	
    WSLevelsDataBits(int16* data):pin_data(data) {}	
    ~WSLevelsDataBits() {}			
    
    void ChangeVectorBit (int number, int bit_on);
    int VectorBitOn(int number);
    void SetDataPtr(int16* data) { pin_data = data; }
    
    void SetData(int index, int16 data) { pin_data[index] = data; }
    
  private:
    int16* pin_data;
  };

/*************************************************************************
            WSLevelsPinContainer
	Contains a vertical pin of data for EV_VECTOR_BLOCK_SIZE number of vectors
 *************************************************************************/

class WSLevelsPinContainer : public Int16Ptr {
public:

  WSLevelsPinContainer() {}
  WSLevelsPinContainer(int size, const ev_ShmDebugInfo &debugInfo);
  WSLevelsPinContainer(const WSLevelsPinContainer &obj);
  ~WSLevelsPinContainer();
  
  const char *Id() const;
  
  //WSLevelsPinContainer &operator=(const WSLevelsPinContainer &obj);
  void ChangeVectorBit (int number, int bit_on);
  void ClearAllVectors (int num_elements);
  int VectorBitOn( int number);

#if !defined(STAND_ALONE)
  void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
  int GetNumElements() const; //inline
#endif // !defined(STAND_ALONE)

  int16 GetVectorData(int index);
  void SetVectorData(int index, int16 data);

#if !defined(STAND_ALONE)
  //-----------------------------------------------------------------
  // Resizes the data array. vector_index is the next location to
  // be written to. Returns TRUE if the object was resized.
  //-----------------------------------------------------------------
  int Resize(int vector_index, int step_size,
	     const ev_ShmDebugInfo &debugInfo);

#else
  //-----------------------------------------------------------------
  // Resizes the data array. vector_index is the next location to
  // be written to. Returns TRUE if the object was resized.
  //-----------------------------------------------------------------
  int Resize(int vector_index, int step_size, int osize,
	     const ev_ShmDebugInfo &debugInfo);
#endif // !defined(STAND_ALONE)
private:
};

/* --- WSLevelsPinContainer inlines --- */


#if !defined(STAND_ALONE)
inline int WSLevelsPinContainer::GetNumElements() const 
	{ return get_size()/2; }
#endif

/*************************************************************************
			WSLevelsPinDataArray
 *************************************************************************/
class WSLevelsPinDataArray : public ShmptrArray {

public:

	WSLevelsPinDataArray(const ev_ShmDebugInfo &debugInfo, int step_size, int start_size);
	WSLevelsPinDataArray(const WSLevelsPinDataArray &obj, const ev_ShmDebugInfo &debugInfo);
	~WSLevelsPinDataArray();

	void ClearContainers();
	WSLevelsPinDataArray &operator=( const WSLevelsPinDataArray &obj);
        WSLevelsPinContainer &operator[](int index); //inline
        WSLevelsPinContainer &operator[](int index) const; //inline

#if !defined(STAND_ALONE)
	void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;

        //Add this function to avoid hiding-base-function warning for workshop 6.0
        void DebugDump(FILE *file = stderr, int indent = 0) const;

#endif // !defined(STAND_ALONE)

	const char *Id() const;
	void EnableCache();
	void DisableCache();
	int16* GetPinData(int index);
	int16* GetPinDataDref(int index);

#if defined(STAND_ALONE)
        void SetDataSize(int index, int size) { data_sizes[index] = size; }
        int  GetDataSize(int index)       { return data_sizes[index]; }
#endif // defined(STAND_ALONE)

private:
	int16** cache_ptrs;
        WSLevelsPinDataArray(const WSLevelsPinDataArray& ot); // not defined

#if defined(STAND_ALONE)
    VIntArray data_sizes;       // contains the size of the data that is containd in the vector arrays.
#endif // defined(STAND_ALONE)

};

/* --- WSLevelsPinDataArray inlines --- */


inline WSLevelsPinDataArray &WSLevelsPinDataArray::operator=(const WSLevelsPinDataArray &obj) 
	{ ShmptrArray::operator=(obj); return *this; }

inline  WSLevelsPinContainer &WSLevelsPinDataArray::operator[](int index) 
{ return *(WSLevelsPinContainer  *)&(ShmptrArray::operator[](index)); }

inline WSLevelsPinContainer &WSLevelsPinDataArray::operator[](int index) const
{ return *(WSLevelsPinContainer*)&(ShmptrArray::operator[](index)); }

/*************************************************************************
			WSLabelsContainer
 *************************************************************************/

class WSLabelsContainer : public IntArray {
private:
        WSLabelsContainer(const WSLabelsContainer &obj); // not defined
public:
	WSLabelsContainer(const ev_ShmDebugInfo &debugInfo, int initial_value=-1, int step_size=1, int start_size=1);
	WSLabelsContainer(const WSLabelsContainer &obj, const ev_ShmDebugInfo &debugInfo);
	WSLabelsContainer(const VectorLabelsData &obj, const ev_ShmDebugInfo &debugInfo);
	~WSLabelsContainer();

	WSLabelsContainer &operator=( const WSLabelsContainer &obj);
	void SetLabelsData (const VectorLabelsData &labels_data);
	int GetLabelsData (VectorLabelsData &labels_data) const;
	int GetNumLabels () const;

	void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
        void DebugDump(FILE *file, int block_index) const;   //Added for WorkShop6
	const char *Id() const;

	/* The following functions should only be called in the Read/Write file functions */

	const IntArray* GetLabelIds() const; //inline
};

/* --- WSLabelsContainer inlines --- */

inline void WSLabelsContainer::DebugDump (FILE *file, int block_index) const
        { DebugDump(block_index, file); }

inline const IntArray* WSLabelsContainer::GetLabelIds() const 
	{ return (IntArray*)this; }

/*************************************************************************
			WSLabelsDataArray
 *************************************************************************/

class WSLabelsDataArray : public ShmptrArray {
private:
        WSLabelsDataArray(const WSLabelsDataArray &obj); // not implemented
public:
	WSLabelsDataArray(const ev_ShmDebugInfo &debugInfo, int step_size=0, int start_size=GetVectorBlockSize());
	WSLabelsDataArray(const WSLabelsDataArray &obj, const ev_ShmDebugInfo &debugInfo);
	~WSLabelsDataArray();

	void ClearContainers();
	WSLabelsDataArray &operator=( const WSLabelsDataArray &obj); //inline
        WSLabelsContainerPtr &operator[](int index) const; //inline  Added for WorkShop6
	WSLabelsContainerPtr &operator[](int index); //inline

	void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
        void DebugDump( FILE *file, int block_index ) const;  //Added for WorkShop6
	const char *Id() const;
};

/* --- WSLabelsDataArray inlines --- */

inline void WSLabelsDataArray::DebugDump( FILE *file, int block_index ) const
        { DebugDump(block_index, file);  }

inline WSLabelsDataArray &WSLabelsDataArray::operator=(const WSLabelsDataArray &obj) 
{ ShmptrArray::operator=(obj); return *this; }

inline WSLabelsContainerPtr &WSLabelsDataArray::operator[](int index) 
{ return *(WSLabelsContainerPtr *)&(ShmptrArray::operator[](index)); }

inline WSLabelsContainerPtr &WSLabelsDataArray::operator[](int index) const
{ return *(WSLabelsContainerPtr*)&(ShmptrArray::operator[](index)); }

/*************************************************************************
			WSCommentContainer
 *************************************************************************/

class WSCommentContainer : public CharPtr {
public:
	WSCommentContainer();
	WSCommentContainer(const char* text, EV_VectorCommentType type, 
			   const ev_ShmDebugInfo &debugInfo);
	WSCommentContainer(const WSCommentContainer &obj);
	WSCommentContainer(const VectorCommentData &obj, const ev_ShmDebugInfo &debugInfo);
	~WSCommentContainer();

	void SetCommentData (const VectorCommentData &comments, const ev_ShmDebugInfo &debugInfo);
	int GetCommentData(VectorCommentData &comments) const;

	void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
	const char *Id() const;

	/* The following functions should only be called in the Read/Write file functions */

	const char* GetContent() const;
#if defined(STAND_ALONE)
        int get_size() const;
#endif // defined(STAND_ALONE)

private:
#if defined(STAND_ALONE)
  int memsize;
#endif // defined(STAND_ALONE)

	void SetContainerContent(const VectorCommentData &, const ev_ShmDebugInfo &debugInfo);
	void FillString(const char *text_buf, const ev_ShmDebugInfo &debugInfo);
};

/* --- WSCommentContainer inlines --- */

#if defined(STAND_ALONE)
inline int WSCommentContainer::get_size() const { return (dref() == NULL) ? 0 : strlen((char*)dref()); }
#endif // defined(STAND_ALONE)

/*************************************************************************
			WSCommentDataArray
 *************************************************************************/
class WSCommentDataArray : public ShmptrArray {
private:
        WSCommentDataArray(const WSCommentDataArray &obj); // not implemented
public:
	WSCommentDataArray(const ev_ShmDebugInfo &debugInfo, int step_size=0, int start_size=GetVectorBlockSize());
	WSCommentDataArray(const WSCommentDataArray &obj, const ev_ShmDebugInfo &debugInfo);
	~WSCommentDataArray();

	void ClearContainers();
	WSCommentDataArray &operator=( const WSCommentDataArray &obj); //inline
        WSCommentContainer &operator[](int index) const; //inline  Added for WorkShop6
	WSCommentContainer  &operator[](int index); //inline

	void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
        void DebugDump( FILE *file, int block_index ) const;  //Added for WorkShop6
	const char *Id() const;
};

/* --- WSCommentDataArray inlines --- */

inline void WSCommentDataArray::DebugDump( FILE *file, int block_index ) const
        { DebugDump(block_index, file);  }

inline WSCommentDataArray &WSCommentDataArray::operator=(const WSCommentDataArray &obj) 
	{ ShmptrArray::operator=(obj); return *this; }

inline WSCommentContainer &WSCommentDataArray::operator[](int index) const
{ return *(WSCommentContainer*)&(ShmptrArray::operator[](index)); }

inline WSCommentContainer &WSCommentDataArray::operator[](int index) 
{ return *( WSCommentContainer  *)&(ShmptrArray::operator[](index)); }

/*************************************************************************
			WSMicroInstContainer
 *************************************************************************/

typedef int WSMicroInstContainer;

class WSMicroInstDataArray : public VectorDataArray {
private:
        WSMicroInstDataArray(const WSMicroInstDataArray &); // not implemented
public:
	
	WSMicroInstDataArray(const ev_ShmDebugInfo &debugInfo, int default_id = -1, int step_size = 0, int start_size = GetVectorBlockSize());
	WSMicroInstDataArray(const WSMicroInstDataArray &obj, const ev_ShmDebugInfo &debugInfo);
	~WSMicroInstDataArray();

	WSMicroInstDataArray &operator=( const WSMicroInstDataArray &obj); //inline
	WSMicroInstContainer &operator[](int index); //inline
        WSMicroInstContainer &operator[](int index) const; //inline  Added for WorkShop6

	void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
        void DebugDump( FILE *file, int block_index ) const;  //Added for WorkShop6
	const char *Id() const;
};

/* --- WSMicroInstDataArray inlines --- */
inline void WSMicroInstDataArray::DebugDump( FILE *file, int block_index ) const
        { DebugDump(block_index, file);  }

inline WSMicroInstContainer &WSMicroInstDataArray::operator[](int index) const
        { return *(WSMicroInstContainer*)&(VectorDataArray::operator[](index)); }

inline WSMicroInstDataArray &WSMicroInstDataArray::operator=(const WSMicroInstDataArray &obj) 
	{ VectorDataArray::operator=(obj); return *this; }

inline WSMicroInstContainer &WSMicroInstDataArray::operator[](int index) 
	{ return *(int*)&(VectorDataArray::operator[](index)); }

/*************************************************************************
			WSWidNumContainer
 *************************************************************************/

typedef int WSWidNumContainer;

class WSWidNumDataArray : public VectorDataArray {
private:
        WSWidNumDataArray(const WSWidNumDataArray &obj); // not implemented
public:
	
	WSWidNumDataArray(const ev_ShmDebugInfo &debugInfo, int default_value = -1, int step_size = 0, int start_size = GetVectorBlockSize());
	WSWidNumDataArray(const WSWidNumDataArray &obj, const ev_ShmDebugInfo &debugInfo);
	~WSWidNumDataArray();

	WSWidNumDataArray &operator=( const WSWidNumDataArray &obj); //inline
	WSWidNumContainer &operator[](int index); //inline

        void DebugDump( FILE *file, int block_index ) const;  //Added for WorkShop6
        WSWidNumContainer &operator[](int index) const; //inline  Added for WorkShop6

	void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
	const char *Id() const;
};


/* --- WSWidNumDataArray inlines --- */
inline void WSWidNumDataArray::DebugDump( FILE *file, int block_index ) const
        { DebugDump(block_index, file);  }

inline WSWidNumContainer &WSWidNumDataArray::operator[](int index) const
        { return *(WSWidNumContainer*)&(VectorDataArray::operator[](index)); }

inline WSWidNumDataArray &WSWidNumDataArray::operator=(const WSWidNumDataArray &obj) 
	{ VectorDataArray::operator=(obj); return *this; }

inline WSWidNumContainer &WSWidNumDataArray::operator[](int index) 
	{ return *(int*)&VectorDataArray::operator[](index); }


/*************************************************************************
			WSDirNumContainer
 *************************************************************************/
typedef int WSDirNumContainer;

class WSDirNumDataArray : public VectorDataArray {
private:  
public:
   WSDirNumDataArray(const ev_ShmDebugInfo &debugInfo, int default_value = -1, int step_size = 0, int start_size = GetVectorBlockSize());
   WSDirNumDataArray(const WSDirNumDataArray &obj, const ev_ShmDebugInfo &debugInfo);
   ~WSDirNumDataArray();

   WSDirNumDataArray &operator=(const WSDirNumDataArray &obj); //inline
   WSDirNumContainer &operator[](int index); // inline

   void DebugDump(FILE *file, int block_index) const;
   WSDirNumContainer &operator[](int index) const;

   void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
   const char *Id() const;
};


/* --- WSDirNumDataArray inlines --- */
inline void WSDirNumDataArray::DebugDump( FILE *file, int block_index ) const
        { DebugDump(block_index, file);  }

inline WSDirNumContainer &WSDirNumDataArray::operator[](int index) const
        { return *(WSDirNumContainer*)&(VectorDataArray::operator[](index)); }

inline WSDirNumDataArray &WSDirNumDataArray::operator=(const WSDirNumDataArray &obj) 
	{ VectorDataArray::operator=(obj); return *this; }

inline WSDirNumContainer &WSDirNumDataArray::operator[](int index) 
	{ return *(int*)&VectorDataArray::operator[](index); }



/*************************************************************************
			WSGWIDContainer
 *************************************************************************/

typedef int WSGWIDContainer;

class WSGwidDataArray : public VectorDataArray {
private:
    WSGwidDataArray(const WSGwidDataArray &); // not implemented

public:
    WSGwidDataArray(const ev_ShmDebugInfo &debugInfo, int default_id = -1, int step_size = 0, int start_size = GetVectorBlockSize());
    WSGwidDataArray(const WSGwidDataArray &obj, const ev_ShmDebugInfo &debugInfo);
    ~WSGwidDataArray();

    WSGwidDataArray &operator=(const WSGwidDataArray& obj); //inline
    WSGWIDContainer &operator[](int index); //inline
    WSGWIDContainer &operator[](int index) const; //inline  Added for WorkShop6

    void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
    void DebugDump(FILE *file, int block_index) const;  //Added for WorkShop6
    const char *Id() const;
};

/* --- WSGwidDataArray inlines --- */
inline void WSGwidDataArray::DebugDump(FILE *file, int block_index) const
{
    DebugDump(block_index, file);
}

inline WSGWIDContainer &WSGwidDataArray::operator[](int index) const
{
    return *(WSGWIDContainer*)&(VectorDataArray::operator[](index));
}

inline WSGwidDataArray& WSGwidDataArray::operator=(const WSGwidDataArray& obj)
{
    VectorDataArray::operator=(obj); return *this;
}

inline WSGWIDContainer &WSGwidDataArray::operator[](int index)
{
    return *(int*)&(VectorDataArray::operator[](index));
}

/*************************************************************************
			WSPatSelContainer
 *************************************************************************/

typedef int WSPatSelContainer;

class WSPatSelDataArray : public VectorDataArray {
private:
	WSPatSelDataArray(const WSPatSelDataArray &); // not implemented
public:

	WSPatSelDataArray(const ev_ShmDebugInfo &debugInfo, int default_id = -1, int step_size = 0, int start_size = GetVectorBlockSize());
	WSPatSelDataArray(const WSPatSelDataArray &obj, const ev_ShmDebugInfo &debugInfo);
	~WSPatSelDataArray();

	WSPatSelDataArray &operator=( const WSPatSelDataArray &obj); //inline
	WSPatSelContainer &operator[](int index); //inline
	WSPatSelContainer &operator[](int index) const; //inline  Added for WorkShop6

	void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
	void DebugDump(FILE *file, int block_index) const;  //Added for WorkShop6
	const char *Id() const;
};

/* --- WSPatSelDataArray inlines --- */
inline void WSPatSelDataArray::DebugDump( FILE *file, int block_index ) const
{
	DebugDump(block_index, file);
}

inline WSPatSelContainer &WSPatSelDataArray::operator[](int index) const
{
	return *(WSPatSelContainer*)&(VectorDataArray::operator[](index));
}

inline WSPatSelDataArray &WSPatSelDataArray::operator=(const WSPatSelDataArray &obj)
{
	VectorDataArray::operator=(obj); return *this;
}

inline WSPatSelContainer &WSPatSelDataArray::operator[](int index)
{
	return *(int*)&(VectorDataArray::operator[](index));
}

// ---------------------------------------------------------------------------
// WSDomainGwidContainer, WSDomainGwidDataArray
// ---------------------------------------------------------------------------

typedef int WSDomainGwidContainer;

class WSDomainGwidDataArray : public VectorDataArray {
private:
    WSDomainGwidDataArray(const WSDomainGwidDataArray&); // not implemented

public:
    WSDomainGwidDataArray(const ev_ShmDebugInfo& debugInfo, int default_id = -1, int step_size = 0, int start_size = GetVectorBlockSize());
    WSDomainGwidDataArray(const WSDomainGwidDataArray& obj, const ev_ShmDebugInfo& debugInfo);
    ~WSDomainGwidDataArray();

    WSDomainGwidDataArray &operator=( const WSDomainGwidDataArray &obj); //inline
    WSDomainGwidContainer &operator[](int index); //inline
    WSDomainGwidContainer &operator[](int index) const; //inline  Added for WorkShop6

    void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
    void DebugDump(FILE *file, int block_index) const;  //inline  Added for WorkShop6
};

/* --- WSDomainGwidDataArray inlines --- */
inline WSDomainGwidDataArray& WSDomainGwidDataArray::operator=(const WSDomainGwidDataArray& obj)
{
    VectorDataArray::operator=(obj);
    return *this;
}

inline WSDomainGwidContainer& WSDomainGwidDataArray::operator[](int index)
{
    return *(int*)&(VectorDataArray::operator[](index));
}

inline WSDomainGwidContainer& WSDomainGwidDataArray::operator[](int index) const
{
    return *(WSDomainGwidContainer*)&(VectorDataArray::operator[](index));
}

inline void WSDomainGwidDataArray::DebugDump(FILE *file, int block_index) const
{
    DebugDump(block_index, file);
}

// ---------------------------------------------------------------------------
// WSDomainPSelIdContainer, WSDomainPSelIdDataArray
// ---------------------------------------------------------------------------

typedef int WSDomainPSelIdContainer;

class WSDomainPSelIdDataArray : public VectorDataArray {
private:
    WSDomainPSelIdDataArray(const WSDomainPSelIdDataArray&); // not implemented

public:
    WSDomainPSelIdDataArray(const ev_ShmDebugInfo& debugInfo, int default_id = -1, int step_size = 0, int start_size = GetVectorBlockSize());
    WSDomainPSelIdDataArray(const WSDomainPSelIdDataArray& obj, const ev_ShmDebugInfo& debugInfo);
    ~WSDomainPSelIdDataArray();

    WSDomainPSelIdDataArray &operator=( const WSDomainPSelIdDataArray &obj); //inline
    WSDomainPSelIdContainer &operator[](int index); //inline
    WSDomainPSelIdContainer &operator[](int index) const; //inline  Added for WorkShop6

    void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
    void DebugDump(FILE *file, int block_index) const;  //inline  Added for WorkShop6
};

/* --- WSDomainPSelIdDataArray inlines --- */
inline WSDomainPSelIdDataArray& WSDomainPSelIdDataArray::operator=(const WSDomainPSelIdDataArray& obj)
{
    VectorDataArray::operator=(obj);
    return *this;
}

inline WSDomainPSelIdContainer& WSDomainPSelIdDataArray::operator[](int index)
{
    return *(int*)&(VectorDataArray::operator[](index));
}

inline WSDomainPSelIdContainer& WSDomainPSelIdDataArray::operator[](int index) const
{
    return *(WSDomainPSelIdContainer*)&(VectorDataArray::operator[](index));
}

inline void WSDomainPSelIdDataArray::DebugDump(FILE *file, int block_index) const
{
    DebugDump(block_index, file);
}

// ---------------------------------------------------------------------------
// WSDomainDirIdContainer, WSDomainDirIdDataArray
// ---------------------------------------------------------------------------

typedef int WSDomainDirIdContainer;

class WSDomainDirIdDataArray : public VectorDataArray {
private:
    WSDomainDirIdDataArray(const WSDomainDirIdDataArray&); // not implemented

public:
    WSDomainDirIdDataArray(const ev_ShmDebugInfo& debugInfo, int default_id = -1, int step_size = 0, int start_size = GetVectorBlockSize());
    WSDomainDirIdDataArray(const WSDomainDirIdDataArray& obj, const ev_ShmDebugInfo& debugInfo);
    ~WSDomainDirIdDataArray() {}

    WSDomainDirIdDataArray &operator=( const WSDomainDirIdDataArray &obj); //inline
    WSDomainDirIdContainer &operator[](int index); //inline
    WSDomainDirIdContainer &operator[](int index) const; //inline  Added for WorkShop6

    void DebugDump(int block_index, FILE *file=stderr, int indent=0) const;
    void DebugDump(FILE *file, int block_index) const;  //inline  Added for WorkShop6
};

/* --- WSDomainDirIdDataArray inlines --- */
inline WSDomainDirIdDataArray& WSDomainDirIdDataArray::operator=(const WSDomainDirIdDataArray& obj)
{
    VectorDataArray::operator=(obj);
    return *this;
}

inline WSDomainDirIdContainer& WSDomainDirIdDataArray::operator[](int index)
{
    return *(int*)&(VectorDataArray::operator[](index));
}

inline WSDomainDirIdContainer& WSDomainDirIdDataArray::operator[](int index) const
{
    return *(WSDomainDirIdContainer*)&(VectorDataArray::operator[](index));
}

inline void WSDomainDirIdDataArray::DebugDump(FILE *file, int block_index) const
{
    DebugDump(block_index, file);
}

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class   : WSBlockInstrumentDataArray
// Purpose : To manage block specific instrument data array.
// ---------------------------------------------------------------------------
class WSBlockInstrumentDataArray : public ShmptrArray {
public:
    WSBlockInstrumentDataArray(const ev_ShmDebugInfo& debugInfo);
    ~WSBlockInstrumentDataArray();

    void ClearContainers();

    // -------------------------------------------------------------------------
    // Allocates the size bytes of memory for the index BlockInstrumentData.
    // It also defines the compression mode (EVf_WriteMode) to use for the BlockInstrumentData.
    // If the memory was allocated for the index, it gets resized to the new size.
    // Returns the change in size allocated (in case memory got reallocated).
    // Note: Use GetInstrumentData(index) to get the data blob.
    //       Use GetDataSize(index) to get the size of data blob.
    //       Use GetDataMode(index) to get the compression mode of data blob.
    // -------------------------------------------------------------------------
    int AllocateInstrumentData(int index, int size, int mode);

    // -------------------------------------------------------------------------
    // This method return BlockInstrumentData blob for the given data index.
    // Caller is responsible for providing large enought buffer to store the block data blob information.
    // The compressData flag identifies whether the blob data should be returned in LTXC proprietary zip format or uncompressed.
    // Returns the number of data (bytes) returned in the buffer.
    // Returns -1 (as error), for invalid block number or data index or buffer_size.
    // Note: Normally called after AllocateInstrumentData(index, size, mode).
    // -------------------------------------------------------------------------
    int GetInstrumentData(int index, void* buffer, int buffer_size, bool compressData) const;

    // -------------------------------------------------------------------------
    // This method copies the data in the buffer into the specified BlockInstrumentData.
    // The BlockInstrumentData has to be allocated and be big enough to contain the
    // specified buffer. The return status will be true on success and false if there
    // is an error.
    // -------------------------------------------------------------------------
    bool SetInstrumentData(int index, void* buffer, int buffer_size);

    // -------------------------------------------------------------------------
    // Return the size of the index BlockInstrumentData.
    // Return value is 0, for invalid index and if there is no allocation made.
    // -------------------------------------------------------------------------
    int GetDataSize(int index) const;

    // -------------------------------------------------------------------------
    // Return the number of bytes allocated of the index BlockInstrumentData.
    // Return value is 0, for invalid index and if there is no allocation made.
    // -------------------------------------------------------------------------
    int GetDataBytesAllocated(int index) const;

    // -------------------------------------------------------------------------
    // Return the compression mode of the index BlockInstrumentData.
    // Return value 0 = EVf_WriteNormal, 1 = EVf_WriteCompressed (EVf_DefaultWriteMode), 2 = EVf_ltxzipCompressed.
    // Return value is 1, for invalid index and if there is no allocation made.
    // -------------------------------------------------------------------------
    int GetDataMode(int index) const;

    // -------------------------------------------------------------------------
    // Return the number of elements in BlockInstrumentDataArraySize.
    // Used by reading the contents from pattern file.
    // -------------------------------------------------------------------------
    int GetNumSizeElements() const;

private:
    IntArray BlockInstrumentDataArrayAllocated;   // contains the size of the data block allocated in the vector arrays.
    IntArray BlockInstrumentDataArraySize;       // contains the size of the data block that is containd in the vector arrays.
    IntArray BlockInstrumentDataArrayMode;       // contains the compresson mode (EVf_WriteMode) of the data block that is containd in the vector arrays.

    WSBlockInstrumentDataArray();                                                 // Default constructor (not supported)
    WSBlockInstrumentDataArray(const WSBlockInstrumentDataArray& ot);             // Copy constructor (not supported)
    WSBlockInstrumentDataArray& operator=(const WSBlockInstrumentDataArray& ot);  // Assignment operator (not supported)

    friend class WSFileBlockInstrumentData;
};

// ---------------------------------------------------------------------------

#endif
