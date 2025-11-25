#pragma once
/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// 
//  DataBuffer execution API supporting multi-thread CPU/GPU access.
//  This API header is used in both CPU and GPU multi-thread user code.
//
//   This cannot depend on anything other than native CPU data-types to
//   assure the interface operates transparently with minimal overhead,
//   and with both GPU and CPU C++ compilers.
//
#include <iostream> // TODO ok for GPU compiler? (uses template)
#include <memory> // TODO ok for GPU compiler? (uses template)

namespace LTXC {

  class DataBuffer {
  public:
    // Warning: must be in sync with UTL::DATABUFF_DATATYPE
    // cannot easily share with common include because of UTL .h path issue and difficulty with documentation
    enum DataType { NonData,
                    DblData,
                    I64Data,
                    I32Data,
                    I16Data,
                    I8Data,
                    U64Data,
                    U32Data,
                    U16Data,
                    U8Data
    };

    //----------------------------------------------------------------------
    //  DataBuffer remote API interface.
    //----------------------------------------------------------------------
    static DataBuffer &get(); // Get access to the interface for the current thread.

    DataBuffer           (DataBuffer const &) = delete; // No copies.
    DataBuffer &operator=(DataBuffer const &) = delete; // No assignment.
    DataBuffer           (DataBuffer &&) = delete; // No move
    DataBuffer &operator=(DataBuffer &&) = delete; // No move assignment.
    virtual ~DataBuffer();


    //----------------------------------------------------------------------
    // Pin information supporting mapping back to UTL PinML
    //----------------------------------------------------------------------
    class PinId {
    public:
      static PinId const &getNullId(); // Returns static-const nullPinId

      //PinId(); // Creates an null/empty PinId.
      PinId(PinId const &);
      PinId &operator=(PinId const &);
      virtual ~PinId();

      bool              isNull() const;
      char const   *getPinName() const { return _pinName;  } // PinId does not own cstring pointed to by _pinName. _pinName guaranteed non null.
      unsigned int getUniqueId() const { return _uniqueId; }
      int             getUtlId() const { return _utlId;    }
      int            getSiteId() const { return _siteId;   }
      
    protected:
      PinId(char const *name, unsigned int uniqueId, int utlId, int siteId);

    private:
      // non constant to support assignment operator (deep copy)
      char const *_pinName; // not owned by PinId but by PinIdManager, assumed always valid
      unsigned int _uniqueId;
      int _utlId;
      int _siteId;
    };

    //----------------------------------------------------------------------
    // Owns buffer data access in a given thread.
    //----------------------------------------------------------------------
    class BufferHandle { // Pure interface object.
    public:
      friend std::ostream &operator<<(std::ostream &stm, DataBuffer::BufferHandle const &self);

      BufferHandle(BufferHandle const &);
      BufferHandle &operator=(BufferHandle const &);
      virtual ~BufferHandle(); // When buffer handle goes away, Buffer is nolonger locked to thread.

      char const *getBufferName() const;
      char const *getAttribute(char const *const token) const;

      bool  isNull() const; // with current implementation, always false
      bool isValid() const; // with current implementation, always true

      DataType            getDataType() const;
      char const     *getDataTypeName() const;
      PinId const           &getPinId() const;
      unsigned int       getNumSlices() const;
      unsigned long long getSliceSize() const;  // Actual/allocated array size in bytes.
      unsigned long long getArraySize() const;  // Requested array size
      unsigned int         getSliceId() const { return _sliceId; }
      std::size_t    getDataTypeBytes() const;

      bool isDataComplete() const;
      bool isWritable() const { return _isWritable; }
      bool isDbl() const { return DataType::DblData == getDataType(); }
      bool isI64() const { return DataType::I64Data == getDataType(); }
      bool isI32() const { return DataType::I32Data == getDataType(); }
      bool isI16() const { return DataType::I16Data == getDataType(); }
      bool isI8 () const { return DataType::I8Data  == getDataType(); }
      bool isU64() const { return DataType::U64Data == getDataType(); }
      bool isU32() const { return DataType::U32Data == getDataType(); }
      bool isU16() const { return DataType::U16Data == getDataType(); }
      bool isU8 () const { return DataType::U8Data  == getDataType(); }

      // Indexing methods work on readonly and writable buffers.
      void setSliceId(unsigned int sliceId);
      void setPinId(PinId const &pinId);

      // Waits for all attached writers to complete and returns available data element count.
      virtual unsigned long long waitForCompletion(double secondsTimeOut, bool isPerSlice = false) const;
      virtual unsigned long long waitForAvailable(unsigned long long numSamples, double secondsTimeOut, bool isPerSlice = false) const;

      double             const *getConstDblArray() const;
      long long          const *getConstI64Array() const;
      int                const *getConstI32Array() const;
      short              const *getConstI16Array() const;
      char               const *getConstI8Array() const;
      unsigned long long const *getConstU64Array() const;
      unsigned int       const *getConstU32Array() const;
      unsigned short     const *getConstU16Array() const;
      unsigned char      const *getConstU8Array() const;

      // Writable array interface. Noop if not writable array.
      double             *getDblArray();
      long long          *getI64Array();
      int                *getI32Array();
      short              *getI16Array();
      char               *getI8Array();
      unsigned long long *getU64Array();
      unsigned int       *getU32Array();
      unsigned short     *getU16Array();
      unsigned char       *getU8Array();

      virtual void setArraySize(unsigned int sliceSize, unsigned int numSlices = 1);
      virtual void setDataComplete(bool isComplete); // Set data complete when done.

    protected:
      BufferHandle(void *ptr, bool writable);
      void *getInternals() const; 
    private:
      unsigned int _sliceId;
      bool _isWritable;
      void *_internals;
      /* _internals must implement methods:
           char const *getBufferName() const;
           PinId const     &getPinId() const;
           unsigned int getNumSlices() const;
           unsigned long long getSliceSize() const;
           bool       isDataComplete() const;
           char const      *getArray() const;
           char            *getArray();
      */

      template<typename T> T *getArray() const;
      template<typename T> T *getArray();
    };

    //----------------------------------------------------------------------
    // Owns site/pin iteration into buffer data in a given thread.
    //----------------------------------------------------------------------
/*  class MultiPinHandle { // Pure interface object.
    public:
      MultiPinHandle(); // Creates an empty-null handle. 
      MultiPinHandle(MultiPinHandle const &);
      MultiPinHandle &operator=(MultiPinHandle const &);
      ~MultiPinHandle();

      class PinIterator { // Baseclass returns null Handle / pinId
      public:
        PinIterator           (PinIterator const &) = delete; // No copies
        PinIterator &operator=(PinIterator const &) = delete; // No assignment
        PinIterator           (PinIterator &&) = delete; // No move
        PinIterator &operator=(PinIterator &&) = delete; // No move assignment
        virtual ~PinIterator();

        virtual BufferHandle getBuffer();

        virtual bool isNull() const;
        virtual char const *getBufferName() const;
        virtual PinId const &getPinId() const;

        virtual bool atEnd() const;
        virtual void           setBegin() = 0;
        virtual PinIterator &operator++() = 0;

        bool operator==(PinIterator const &) const;
        bool operator!=(PinIterator const &) const;
        bool operator< (PinIterator const &) const;
        bool operator> (PinIterator const &) const;
        bool operator<=(PinIterator const &) const;
        bool operator>=(PinIterator const &) const;

      protected:
        PinIterator();
      };

      class SiteIterator {
      public:
        SiteIterator           (SiteIterator const &) = delete; // No copies
        SiteIterator &operator=(SiteIterator const &) = delete; // No assignment
        SiteIterator           (SiteIterator &&) = delete; // No move
        SiteIterator &operator=(SiteIterator &&) = delete; // No move assignment
        virtual ~SiteIterator();

        virtual PinIterator &getPinIter();

        virtual bool isNull() const;
        virtual char const *getBufferName() const;
        virtual int getSiteId() const;

        virtual bool atEnd() const;
        virtual void            setBegin() = 0;
        virtual SiteIterator &operator++() = 0;

        bool operator==(SiteIterator const &) const;
        bool operator!=(SiteIterator const &) const;
        bool operator< (SiteIterator const &) const;
        bool operator> (SiteIterator const &) const;
        bool operator<=(SiteIterator const &) const;
        bool operator>=(SiteIterator const &) const;

      protected:
        SiteIterator();
      };

      char const *getBufferName() const;
      SiteIterator &begin();

    protected:
      MultiPinHandle(void *ptr); // Creates an empty-null handle. 

    private:
      void *_internals;
    };
*/
    //----------------------------------------------------------------------
    //   Thread execution interface / factory.
    //----------------------------------------------------------------------
    class BufferExec {
    public:
      BufferExec(char const *name);
      BufferExec           (BufferExec const &) = delete; // No copies
      BufferExec &operator=(BufferExec const &) = delete; // No assignment
      BufferExec           (BufferExec &&) = delete; // No move
      BufferExec &operator=(BufferExec &&) = delete; // No move assignment
      virtual ~BufferExec();

      virtual std::string const &getName() const { return _name; }
      virtual void userCode(BufferHandle &) = 0;

    protected:
      unsigned int _wakeupByteSize;

    private:
      std::string _name;
    };

/*  class MultiPinExec {
    public:
      MultiPinExec(char const *name);
      MultiPinExec           (MultiPinExec const &) = delete; // No copies
      MultiPinExec &operator=(MultiPinExec const &) = delete; // No assignment
      MultiPinExec           (MultiPinExec &&) = delete; // No move
      MultiPinExec &operator=(MultiPinExec &&) = delete; // No move assignment
      virtual ~MultiPinExec();

      virtual void userCode(MultiPinHandle &) = 0;
    };
*/
  public:
    // ok to return lightweight object by value
    BufferHandle   getDataBuffer    (char const *buffName, DataType dataType=DataType::NonData); // isWritable defaulted to true
    BufferHandle   getDataBuffer    (char const *buffName, PinId const &pinId, bool isWritable = false, DataType dataType=DataType::NonData);
//  MultiPinHandle getMultiPinBuffer(char const *buffName, bool isWritable = false);

//  void assignMultiPinExec(char const *buffName, char const *execName); // all pins/slices
    void assignExec        (char const *buffName, char const *execName); // global data
    void assignPerPinExec  (char const *buffName, char const *execName); // per pin
//  void assignPerSliceExec(char const *buffName, char const *execName); // per pin/per slice

    void releaseStorage(char const *buffName, bool forceDelete=false);    // Informs buffer that data can be released.
    void reEnableExecution(char const *buffName); // Clears data complete/available flags and re-arms for execution.

    void displayStatus(bool isDetail = false);

  protected:
    DataBuffer();
  };

  bool operator==(DataBuffer::PinId const &lhs, DataBuffer::PinId const &rhs);
  bool operator!=(DataBuffer::PinId const &lhs, DataBuffer::PinId const &rhs);
  bool operator< (DataBuffer::PinId const &lhs, DataBuffer::PinId const &rhs);

  std::ostream &operator<<(std::ostream &stm, DataBuffer::DataType const &self);
  std::ostream &operator<<(std::ostream &stm, DataBuffer::PinId const &self);
  std::ostream &operator<<(std::ostream &stm, DataBuffer::BufferExec const &self);
  std::ostream &operator<<(std::ostream &stm, DataBuffer const &self);
}
