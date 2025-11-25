#ifndef DATA_ARRAY_HXX
#define DATA_ARRAY_HXX
/* *****************************************************************************
	DataArray.hxx
	Created by Mark Deome, 10-26-96

	The ev_DataArray class is meant to be a generic data array class used
	for storing large arrays of arbitrary data. The main purpose of this
	class at creation time is to support arrays of data needed for Mixed
	Signal support in enVision.

	History:
	10-26-96 .MED.	Created.
   ***************************************************************************** */

#include <expr.hxx>
#include <utility>

// This has the typedefs for ev_ArrayFloat and ev_ArrayInt


/* ***************************************************************************** */
// The attributes associated with the data - each ev_DataBlock has an array of these,
// one for each array of data in the multi-dimensional array.
class ev_DataAttributes : public BaseSharedObject {
public:
  ev_DataAttributes(); 
                     
  ev_DataAttributes(const ev_DataAttributes &other) { *this = other; };
  ~ev_DataAttributes() {};

  // store these as double so we don't lose precision on int/unsigned
  double GetMin() const { return Min; };
  double GetMax() const { return Max; };
  ev_ArrayFloat GetDataOffset() const { return DataOffset; };
  ev_ArrayFloat GetDataLSB() const { return DataLSB; };
  ev_ArrayFloat GetReferenceValue() const { return RefValue; };
  void SetMin(double val) { Min = val; };
  void SetMax(double val) { Max = val; };
  void SetDataOffset(ev_ArrayFloat val) { DataOffset = val; };
  void SetDataLSB(ev_ArrayFloat val) { DataLSB = val; };
  void SetReferenceValue(ev_ArrayFloat val) { RefValue = val; };
  
  ev_DataAttributes& operator=(const ev_DataAttributes &other)
    {
      Min = other.Min;
      Max = other.Max;
      DataOffset = other.DataOffset;
      DataLSB = other.DataLSB;
      RefValue = other.RefValue;
      return *this;
    }
  
private:
  // Minimum and maximum array value
  double Min;
  double Max;

  // Data offset, LSB 
  ev_ArrayFloat DataOffset;
  ev_ArrayFloat DataLSB;

  // Reference value was originally added to support DB - could be retrofitted
  // to use DB type when that is better understood wrt array usage
  ev_ArrayFloat RefValue;
  
};

// DataAttrList was the IntArray member variable, now it is an Shm1D template
class ev_DataAttributesArray : public DataAttrList {
public:

  ev_DataAttributesArray(int step = 1, int start = 0);
  ev_DataAttributesArray(const ev_DataAttributesArray &);
  ~ev_DataAttributesArray();

  ev_DataAttributesArray &operator=(const ev_DataAttributesArray &);

  // This version of PreSize not only sizes the array up to index ii, it also
  // allocates the ev_DataAttributes elements at each index from present size to ii
  void PreSize(int ii);

  // These non-const versions of the index operators also perform the PreSize above
  ev_DataAttributes &operator[](int ii);
  ev_DataAttributes &GetAttributes(int ii);

  // The const versions do not use this modified PreSize - instead they will return a
  // default constructed version of ev_DataAttributes
  const ev_DataAttributes &operator[](int ii) const;
  const ev_DataAttributes &GetAttributes(int ii) const;

  // This version of LargestDefined returns -1 if the underlying array has not
  // been allocated -- ShmptrArray assert in that case.
  int LargestDefined () const;
};


/* ***************************************************************************** */
//
// The actual data for a single array
//
// Had to derive from BaseSharedObject so I could make a shared memory pointer to it
// so I could have an array of pointers to these blocks.
//
class ev_DataBlock : public BaseSharedObject {
    public:
	ev_DataBlock (int size_in_bytes = sizeof (ev_ArrayFloat));
	ev_DataBlock (const ev_DataBlock &);
	~ev_DataBlock ();

	void ResetByteSize (int new_size);
	void PreSize (const ev_ArrayCoordinate& maxCoord);
	int GetSize () const;

	double GetMin () const;
	double GetMin (const ev_ArrayCoordinate&) const;
	double GetMax () const;
	double GetMax (const ev_ArrayCoordinate&) const;
	ev_ArrayFloat GetDataOffset () const;
	ev_ArrayFloat GetDataOffset (const ev_ArrayCoordinate&) const;
	ev_ArrayFloat GetDataLSB () const;
	ev_ArrayFloat GetDataLSB (const ev_ArrayCoordinate&) const;
	ev_ArrayFloat GetReferenceValue () const;
	ev_ArrayFloat GetReferenceValue (const ev_ArrayCoordinate&) const;
        void SetMin(double);
        void SetMax(double);
	void SetReferenceValue (ev_ArrayFloat val);
	void SetReferenceValue (ev_ArrayFloat val, const ev_ArrayCoordinate&);
  

        // This was added to support BasicVar MLs which can have a different number
        // of elements in different sites. The owner of the ArrayId sets/gets this. 
        // The DataBlock itself does not use it -- it just requires that is has been
        // allocated previously and if it is not large enough for the given number of
        // points then SetNumPoints does nothing. 
        int GetNumPoints() const;
        void SetNumPoints(int num);

        void *GetArray ();
	const void *GetArray () const;
    
	void *operator [] (int);
	const void *operator [] (int) const;

	ev_DataBlock &operator = (const ev_DataBlock &);
        
  
	void DebugDump (FILE *fp, int indent, const ev_ArrayCoordinate& maxCoord,
			ev_ArrayId::DataType dType) const;
	void DebugDump (FILE *fp, int indent) const;

    private:
	shmptr Data;
	int NumAlloc;				/* Number of bytes allocated */
	int SizeInBytes;			/* Number of bytes per word */

        // see comments above on GetNumPoints
        int NumPoints;

        // Min, Max, DataOffset, DataLSB and Reference Value now need to be
        // multi-dimensional. So these values were moved into the ev_DataAttributes
        // class, and this is an array of those values.
        ev_DataAttributesArray DataAttributes;
        ev_ArrayCoordinate MaxAttrCoord;

        typedef ev_ArrayFloat (ev_DataAttributes::*GetAttrFn)() const;
        typedef void (ev_DataAttributes::*SetAttrFn)(ev_ArrayFloat);
        ev_ArrayFloat GetAttribute(GetAttrFn, const ev_ArrayCoordinate&) const;
        void SetAttribute(SetAttrFn, ev_ArrayFloat);
        void SetAttribute(SetAttrFn, ev_ArrayFloat, const ev_ArrayCoordinate&);
  
        void Realloc (int size);
};


/* ***************************************************************************** */

//
// An array of pointers to ev_DataBlocks, i.e. a 2d array of data
//
// Used for multi-site.
// When multi-value is added in addition to multi-site, then this will
// probably be for the multi-values, and multi-sited multi-valued will use
// an array of ev_DataBlockArray (i.e. a 3d array of data)
// This use to be a wrapper of IntArray - now it is a Shm1D template
class ev_DataBlock2dArray : public ev_DataBlockArray {
public:
    ev_DataBlock2dArray (int step = 1, int start = 0);
    ~ev_DataBlock2dArray ();
  
    // Wrappers for ev_DataBlock functions
    void ResetByteSize(int new_size);
    
    void DebugDump (FILE *fp, int indent, const ev_ArrayCoordinate& maxCoord,
		    ev_ArrayId::DataType dType) const;
      void DebugDump (FILE *, int ) const;
      void DebugDump (FILE *file, int indent, const char *) const;

private:
    // These were defined before but should not have been.
    // They were not being used -- make sure it stays that way.
    ev_DataBlock2dArray (const ev_DataBlock2dArray &);
    ev_DataBlock2dArray &operator = (const ev_DataBlock2dArray &);
};

/* ***************************************************************************** */

class ev_ArrayIndex
{
  public:
    
    ev_ArrayIndex()
      : NumPoints(0), Itype(EXPR_INTEGER), Istep(1.0), Ioffset(0.0) { };

    ev_ArrayIndex(const ev_ArrayIndex &other) { *this = other; };
    
    ~ev_ArrayIndex() {};

    ev_ArrayIndex& operator=(const ev_ArrayIndex&);
    
    boolean operator==(const ev_ArrayIndex&) const;
    boolean SizeStepAndOffsetEqual(const ev_ArrayIndex&) const;
    boolean IndexTypeIdentical(const ExprType &type) const
                                  { return Itype.Identical(type) ?  TRUE : FALSE; };
    boolean IndexTypeEquals(const ExprType &type) const
                                  { return Itype == type ?  TRUE : FALSE; };
    boolean IndexStepEquals(ev_ArrayFloat val) const
                                  { return Istep.GetValue() == val ?  TRUE : FALSE; };
    boolean IndexOffsetEquals(ev_ArrayFloat val) const
                                  { return Ioffset.GetValue() == val ?  TRUE : FALSE; };
    
    int GetNumPoints() const { return NumPoints; };
    const ExprType &GetIndexType() const { return Itype; };
    const ExprValueType &GetIndexStep() const { return Istep; };
    const ExprValueType &GetIndexOffset() const { return Ioffset; };
    
    void SetNumPoints(int n) { NumPoints = n; };
    void SetIndexStep(ev_ArrayFloat val) { Istep.SetValue( val ); };
    void SetIndexOffset(ev_ArrayFloat val) { Ioffset.SetValue( val ); };

    // There is no SetIndexType function because Indices manipulates Itype
    // directly so that it can manage the index links properly.
    
  private:
    int NumPoints;			/* number elements in this dimension */
    
    ExprType Itype;			/* type that array index relates to */
    ExprValueType Istep;		/* LSB value of index */
    ExprValueType Ioffset;		/* Offset of index, where point zero is */

    // so it can manipulate the array_type links in Itype
    friend class ev_ArrayIndices;

};

/* ***************************************************************************** */

class ev_ArrayIndices
{
  public:

    ev_ArrayIndices();
    ev_ArrayIndices(int d);
    ev_ArrayIndices(const ev_ArrayIndices&);

    ~ev_ArrayIndices();

    ev_ArrayIndices& operator=(const ev_ArrayIndices&);
    void AssignSteps(const ev_ArrayIndices&);
    void AssignStepsAndOffsets(const ev_ArrayIndices&);
    
    boolean operator==(const ev_ArrayIndices&) const;
    boolean SizeStepAndOffsetEqual(const ev_ArrayIndices&) const;
    boolean IndexTypeIdentical(const ExprType &, int d) const;
    boolean IndexStepEquals(ev_ArrayFloat val, int d) const;
    boolean IndexOffsetEquals(ev_ArrayFloat val, int d) const;
    
    int GetNumDimensions() const;
    const ev_ArrayCoordinate& GetMaxCoord() const;
    const ExprType &GetIndexType(int d) const;
    const ExprValueType &GetIndexStep(int d) const;
    const ExprValueType &GetIndexOffset(int d) const;

    // Size of specified dimension.
    int GetNumPoints(int d) const;

    // Total number of points across all dimensions.
    int GetTotalNumPoints() const;
    
    void SetNumDimensions(int d);
    void SetNumPoints(int size, int d);
    void SetNumPoints(const ev_ArrayCoordinate &maxCoord);
    void SetIndexType(const ExprType &type, int d);
    void SetIndexStep(ev_ArrayFloat val, int d);
    void SetIndexOffset(ev_ArrayFloat val, int d);

  private:
    int NumDimensions;

    ev_ArrayCoordinate MaxCoord;
    
    // This means all arrays will carry the overhead of MaxDimension (currently 10)
    // number of index instances. But I find that preferable to the shared memory
    // overhead of dynamically allocating these. 
    ev_ArrayIndex Indices[ev_ArrayCoordinate::MaxDimension];

    void setupIndexTypeLinks();
};

/* ***************************************************************************** */


/* ***************************************************************************** */

class ev_DataArray : public BaseSharedObject {
  public:
    
        // I have to keep this public otherwise compiler warns when it is a
        // return type for a member function - even private ones.
    
	enum evD_StatusFlags {
	    NoStatus = 		0x0,
	    IntForFloat = 	0x1,
	    MinDefined = 	0x2,
	    MaxDefined = 	0x4,
            MultiSite =         0x8,
            FixedSize =         0x10,
            
	    Loaded = 		0x100
	};

  private:
	ev_DataArray (boolean enableMultiSite = FALSE);
	~ev_DataArray ();

        // DataArrays should never be constructed from other data arrays. So these
        // should not be used - declare them so we don't get defaults created, but
        // don't implement them... that way code that tries to use them will not link.
	ev_DataArray (const ev_DataArray &);
	ev_DataArray &operator = (const ev_DataArray &);

	// Copy the attributes of another data array into ourself, just like DeepCopy
	// except no data is copied.
	void CopyAttrs(const ev_DataArray &);

        void DeepCopy(const ev_DataArray &);

        boolean ConvertDataInPlace(ArrayValueConversionFn);
        boolean ConvertData(ArrayValueConversionFn, const ev_DataArray &);

	const ExprType &GetDataType () const;
        int GetNumDimensions() const;
	int GetNumPoints () const;
	int GetNumPoints (int dimension) const;
	int GetTotalNumPoints () const;
	const ev_ArrayCoordinate& GetMaxCoord () const;

        // The coordinate arg on the Min,Max,DataOffset,DataLSB and ReferenceValue 
        // functions should have 1 less dimension than the array.
        // If the array is multi-dimensional and the version of these functions without
        // a coordinate is called, the Get* return the zero'th value requested
        // and the Set* functions set all the respective values.
    std::pair<size_t, double> GetMinIndexValue(ev_SiteNumber sn = 1) const;
    std::pair<size_t, double> GetMaxIndexValue(ev_SiteNumber sn = 1) const;
	double GetMin (ev_SiteNumber sn = 1) const;
	double GetMin (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1) const;
	double GetMax (ev_SiteNumber sn = 1) const;
	double GetMax (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1) const;
	const ExprType &GetIndexType () const;
	const ExprType &GetIndexType (int dimension) const;
	const ExprValueType &GetIndexStep (int dimension) const;
	const ExprValueType &GetIndexOffset () const;
	const ExprValueType &GetIndexOffset (int dimension) const;
	ev_ArrayFloat GetDataOffset (ev_SiteNumber sn = 1) const;
	ev_ArrayFloat GetDataOffset (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1) const;
	ev_ArrayFloat GetDataLSB (ev_SiteNumber sn = 1) const;
	ev_ArrayFloat GetDataLSB (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1) const;
        ev_ArrayFloat GetReferenceValue (ev_ArrayFloat defaultRef = TR_NO_FLOAT,
                                         ev_SiteNumber sn = 1) const;
        ev_ArrayFloat GetReferenceValue (const ev_ArrayCoordinate&,
                                         ev_ArrayFloat defaultRef = TR_NO_FLOAT,
					 ev_SiteNumber sn = 1) const;

  
        boolean SetNumDimensions (int);
        boolean SetNumPoints (int);
        boolean SetNumPoints (int, int);
        boolean SetNumPoints (const ev_ArrayCoordinate& maxCoord);

        int GetNumPointsInSite (ev_SiteNumber sn) const;
        bool SetNumPointsInSite (int, ev_SiteNumber sn);

        void SetMin(double, ev_SiteNumber sn = ev_AllSites);
        void SetMax(double, ev_SiteNumber sn = ev_AllSites);
	boolean SetDataType (const char *str);
	boolean SetDataType (const ExprType&, boolean notifyDependents = TRUE);
	boolean SetIndexType (const char *str, int dimension);
  
	boolean SetIndexType (const ExprType&);
	boolean SetIndexType (const ExprType&, int dimension);
	void SetIndexStep (ev_ArrayFloat val);
	void SetIndexStep (ev_ArrayFloat val, int dimension);
	void SetIndexOffset (ev_ArrayFloat val);
	void SetIndexOffset (ev_ArrayFloat val, int dimension);
	void SetReferenceValue (ev_ArrayFloat val, ev_SiteNumber sn = ev_AllSites);
        void SetReferenceValue (ev_ArrayFloat val, const ev_ArrayCoordinate&,
				ev_SiteNumber sn = ev_AllSites);

	ev_DataBlock *GetData (ev_SiteNumber sn = 1);
	const ev_DataBlock *GetData (ev_SiteNumber sn = 1) const;

        // The coordinate arg for these should have 1 less dimension than the array
	ev_ArrayFloat *GetFloatArray (ev_SiteNumber sn = 1);
	ev_ArrayFloat *GetFloatArray (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1);
	const ev_ArrayFloat *GetFloatArray (ev_SiteNumber sn = 1) const;
        const ev_ArrayFloat *GetFloatArray (const ev_ArrayCoordinate&,
                                            ev_SiteNumber sn = 1) const;
	ev_ArrayInt *GetIntArray (ev_SiteNumber sn = 1);
	ev_ArrayInt *GetIntArray (const ev_ArrayCoordinate&, ev_SiteNumber sn = 1);
	const ev_ArrayInt *GetIntArray (ev_SiteNumber sn = 1) const;
	const ev_ArrayInt *GetIntArray (const ev_ArrayCoordinate&, 
                                        ev_SiteNumber sn = 1) const;
        ev_ArrayUnsigned* GetUnsignedArray(ev_SiteNumber sn = 1);
        ev_ArrayUnsigned *GetUnsignedArray (const ev_ArrayCoordinate&, 
                                            ev_SiteNumber sn = 1);
        const ev_ArrayUnsigned* GetUnsignedArray(ev_SiteNumber sn = 1) const;
        const ev_ArrayUnsigned *GetUnsignedArray (const ev_ArrayCoordinate&, 
                                                  ev_SiteNumber sn = 1) const;
    
	ev_ArrayFloat GetFloatValue(int index, ev_SiteNumber sn = 1) const;
        ev_ArrayFloat GetFloatValue(const ev_ArrayCoordinate&,
                                    ev_SiteNumber sn = 1) const;
        boolean SetFloatValue(ev_ArrayFloat val, const ev_ArrayCoordinate&,
                              ev_SiteNumber sn = 1);
        ev_ArrayInt GetIntValue(int index, ev_SiteNumber sn = 1) const;
        ev_ArrayInt GetIntValue(const ev_ArrayCoordinate&, ev_SiteNumber sn = 1) const;
        boolean SetIntValue(ev_ArrayInt val, const ev_ArrayCoordinate&,
                            ev_SiteNumber sn = 1);

        // This API is different because there is no reasonable TR_NO_UNSIGNED and the
        // caller needs a reliable way to know if the value is good
        bool GetUnsignedValue(ev_ArrayUnsigned &val, int index, ev_SiteNumber sn = 1) const;
        bool GetUnsignedValue(ev_ArrayUnsigned &val, const ev_ArrayCoordinate&,
                              ev_SiteNumber sn = 1) const;

        int GetIndex(ev_ArrayFloat indexValue, int dimension) const;
        ExprValueType GetIndexValue(int index, int dimension) const;
  
	double GetDisplayValue (const ev_ArrayCoordinate&, ev_SiteNumber sn =1) const;
        double GetIndexDisplayValue(int index, int dimension) const;

	void DebugDump (FILE *fp = stdout, int indent = 0) const;
	void DebugDumpStats (FILE *fp = stdout, int indent = 0) const;

	void SetStatus (evD_StatusFlags bits);
	void ResetStatus (evD_StatusFlags bits);
	evD_StatusFlags GetStatus () const;

        // This will update the size and set the fixed size status bit.
        // The fixed size restriction is turned off by using ResetStatus.
        // The ArrayId functions provide the convenience functions for this.   
        boolean IsFixedSize() const;
    
        boolean IsIntForFloat() const;
        boolean HasIntegerData() const;
        boolean HasAnyIntegerData() const;  // true for both signed and unsigned int
        ev_ArrayId::DataType GetPrimitiveDataType() const;
    
        void SetMultiSiteFlag(boolean);
        boolean MultiSiteEnabled() const;
        boolean SitesIncreased() const;
        const ev_SiteNumber *GetSiteList (ev_SiteNumber, ev_SiteNumber buffer[2]) const;
    
        int GetUsageCount() const;

        void AddDependentExpression(Expr*);
        void RemoveDependentExpression(Expr*);
        void DependentsNeedParse();    
        void DependentsNeedEval();
        void SetDependentsType();
        void SetCreatingExpression (const ExprPtr&);
        const Expr* GetCreatingExpression () const;

    private:

	evD_StatusFlags StatusFlag;

	ExprType Dtype;			/* array data type, see expr.hxx */

        ev_ArrayIndices Indices;        /* contains NumPoints, Itype, Istep and
                                           Ioffset for each dimension */
    
        ev_DataBlock2dArray SiteData;	/* Pointer to data blocks - array is for multi-site */

	ev_ArrayFloat FilterFreq;	/* Optional filter frequency for programming inputs */

        // The following data members are now site specific and were moved to 
        // ev_DataBlock:   Min, Max, DataOffset, DataLSB, and RefValue
    
        FloatPtr floatArray;            /* to hold intermediate array of floats
                                           converted from int with data offset and lsb */
    
        int UsageCount;               /* For memory management */

        ExprArray dependentExpressions;

        ExprPtr creatingExpression;       /* Pointer to the Expr that created this array */

        // I want the iterator to have access to the internal functions, e.g. the array accessors
        friend class ev_ConstDataArrayIterator;
        friend class ev_DataArrayIterator;

        // No one except DataArray should call these functions
        void AllocateDataBlocks();
        void AllocateData();
    
        int ComputeIndex(const ev_ArrayCoordinate&) const;
        int ComputeArrayOffset(const ev_ArrayCoordinate&) const;
    
	ev_DataBlock *GetDataInternal(ev_SiteNumber) const;
	void *GetArrayInternal(ev_SiteNumber) const;
	ev_ArrayFloat *GetFloatArrayInternal(ev_SiteNumber);
	ev_ArrayFloat *GetFloatArrayInternal(const ev_ArrayCoordinate&, ev_SiteNumber);

        // I expect ArrayId to call these functions to manage the usage counts.
        friend class ev_ArrayId;
        int IncrementUsageCount();
        int DecrementUsageCount();

        typedef ev_ArrayFloat (ev_DataBlock::*GetAttrFn1)() const;
        typedef ev_ArrayFloat (ev_DataBlock::*GetAttrFn2)(const ev_ArrayCoordinate&) const;
        typedef void (ev_DataBlock::*SetAttrFn1)(ev_ArrayFloat);
        typedef void (ev_DataBlock::*SetAttrFn2)(ev_ArrayFloat,
						 const ev_ArrayCoordinate&);

        ev_ArrayFloat GetDataAttribute(GetAttrFn1, ev_SiteNumber) const;
        ev_ArrayFloat GetDataAttribute(GetAttrFn2, const ev_ArrayCoordinate&,
				       ev_SiteNumber) const;
        void SetDataAttribute(GetAttrFn1, SetAttrFn1, ev_ArrayFloat, ev_SiteNumber);
        void SetDataAttribute(GetAttrFn2, SetAttrFn2, ev_ArrayFloat,
			      const ev_ArrayCoordinate&, ev_SiteNumber);
  
        // These functions do not do any type checking and are intended for use
        // during expression evaluation after the type checking has already been done
        // They are called via our friend the ArrayId class.
        boolean operate(const ev_DataArray&, const ev_DataArray&,
                        EvArrayIdOperationType, ev_SiteNumber);
        boolean operate(const ev_DataArray&, double,
                        EvArrayIdOperationType, ev_SiteNumber);
        boolean operate(double, const ev_DataArray&, 
                        EvArrayIdOperationType, ev_SiteNumber);
        boolean operate(const ev_DataArray&, double,
                        EvArrayIdOperationType, ev_SiteNumber, boolean);
        boolean logical_operate(const ev_DataArray&, const ev_DataArray&, 
                                EvArrayIdOperationType, ev_SiteNumber);
        boolean logical_operate(const ev_DataArray&, ev_ArrayInt,
                                EvArrayIdOperationType, ev_SiteNumber);
        boolean subrange(const ev_DataArray&, const ev_ArrayCoordinate&,
                         const ev_ArrayCoordinate&, ev_SiteNumber);
        boolean subarray(const ev_DataArray&, const ev_ArrayCoordinate&, ev_SiteNumber);
        boolean subarray(const ev_DataArray&, const ev_ArrayCoordinate&,
			 const ev_ArrayCoordinate&, ev_SiteNumber);
        boolean indexValues(const ev_DataArray&, int dimension);


        boolean copyData(const ev_DataArray&, ev_SiteNumber);
    
};



#endif				/* #ifndef DATA_ARRAY_HXX */
