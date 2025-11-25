//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: DataHolder.hxx
// Created: June 31, 1991
// Description:
//

#ifndef DATAHOLDER_HXX
#define DATAHOLDER_HXX

#include <memory.h>
#include <BaseSharedObject.hxx>
#include <expr.hxx>
#include <EVO_Coord.hxx>
#include "include/primitives.h"

#include <array_typedefs.hxx>
class BaseSymbol;
class EVO_DataSpace
			// This class holds one block of n-dimensional data,
			// each element of which is the same ExprType. 
  : public BaseSharedObject
{
  public:
    enum BooleanResults
    {
        NO_TEST = -2,
        ASSUME_FAIL = -1, // future support
        FAIL = FALSE,
        PASS = TRUE,
        ASSUME_PASS = 2 // future support
    };

    enum DataSpaceConstants
    {
        NumRanges = 65
    };
    
    EVO_DataSpace(BaseSymbol *parent);
    EVO_DataSpace(const EVO_DataSpace &data, BaseSymbol *parent);
    ~EVO_DataSpace();

    boolean ChangeDataType(ExprType &type);
    const ExprType& GetDataType() { return DataType; }

    void SetValue(double val, const EVO_Coord& coord);
    double GetValue(const EVO_Coord& coord) const;
    // formats the value, no mattern the DataType, for ascii
    // output 
    

    boolean ChangeMaxPoint(const EVO_Coord& max);
    // returns FALSE if number of bytes required exceeds
    // SHARED_MEM_SEGMENT_SIZE, and TRUE otherwise. Note that if 'DataBlob' !=
    // SHMNULL, a realloc happens.  The caller of this must decide how to move
    // the data around such that it still makes sense. Note that the size of
    // each element is defined by the ExprFundementalType of DataGen. This
    // requires that the ExprFundementalType of DataGen be defined at the time
    // of this call. A change to the type will cause this memory to be freed,
    // and another call to AllocDataBlob() will be required. When the data blob
    // is allocated, all of the memory in it is zero'd out.  No other
    
    double GetMinVal()
    {
	return MinVal;
    }
    double GetMaxVal()
    {
	return MaxVal;
    }
    void *GetDataBlobPtr() { return DataBlob.dref(); }
    void PrintSlice(EVO_Coord& lower,
                    const EVO_Coord& upper,
                    const EVO_Coord& to,
                    double range_values[EVO_DataSpace::NumRanges],
                    FILE* file,
                    int indent) const;
    void PrintData(FILE* file = stderr, int indent = 0) const;
    void DebugDump(FILE *file = stderr, int indent = 0) const;
    int8 GetParameterCheck(const EVO_Coord &coord);
    void SetParameterCheck(int8 value, const EVO_Coord &coord);
  
private:
    BaseSymbolPtr Parent;
    sm_chrptr Title;
    EVO_Coord MaxPoint;
    // holds how many dimensions this sub space has, how many elements, and the
    // size of each dimension
    
    ExprType DataType;
    // type of DataGen above, set once at the beginning of the execution.
    shmptr DataBlob;
    // Flattened array of one of the above EVO_PlotDataCell derived types.
    // Which one depends on the ExprFundementalType of DataGen.

    int DataSize;
    // cached value of the size of the data depending on the type of DataType.
    
    double MinVal;
    // This is used only if the data type is integer, and stores the minimum
    // value received in a SetInteger() call.
    double MaxVal;
    // Used only if the data type is integer, and stores the maximum value
    // received in a SetInteger() call.

    boolean AllocDataBlob(int num_bytes);
    // Allocates 'num_bytes' in shared memory. Returns TRUE on successful
    // allocation
    boolean AllocSpace();
    // calculates how many bytes need to be allocated to store the data, based
    // on DataSize, and the number of elements described by DimInfo. Returns
    // TRUE if this size can fit in one block of shared memory.
    void PrintSlice(EVO_Coord& from,
                    const EVO_Coord& to,
                    double range_values[NumRanges],
                    FILE* file,
                    int indent) const;
    void *GetDataPtr(const EVO_Coord &coord);
    // returns the address of the data, user of result needs to cast to proper
    // data type

    const void* GetDataPtr(const EVO_Coord &coord) const ;
    // returns the address of the data, user of result needs to cast to proper
    // data type

    ByteArray CheckParam;
};


class EVO_DataHolder
			// A general format for holding data for objects
			// including the Plot object, and the Log object. It
			// consists of a set of data spaces, each of which has
			// its own dimension information, title, and data type 
  : public BaseSharedObject
{
  public:
    EVO_DataHolder(BaseSymbol *parent);
    EVO_DataHolder(const EVO_DataHolder &holder, BaseSymbol *parent);
    ~EVO_DataHolder();

    void ZapDataSpaces(); // Deletes all of the DataSpaces
    const char *GetTitle();

    boolean ChangeDataSpaceType(ExprType &type, int data_space = 0);

    void SetValue(double value, const EVO_Coord& coord, int data_space = 0);
    
    double GetMinVal(int data_space)
    {
	return GetDataSpace(data_space).GetMinVal();
    }

    double GetMaxVal(int data_space)
    {
	return GetDataSpace(data_space).GetMaxVal();
    }
    
    void DeleteDataSpace(int data_space);
    const char *GetDataSpaceTitle(int data_space = 0);
    boolean ChangeDataSpaceMaxPoint(const EVO_Coord& max_point, int data_space = 0);

    EVO_DataSpace& GetDataSpace(int which);

    void DebugDump(FILE *file = stderr, int indent = 0);

    //Solve of hiding the base class method with the new compiler workshop 6
        void DebugDump(FILE *fout, int indent) const {
          BaseSharedObject::DebugDump( fout, indent); };

  private:
    BaseSymbolPtr Parent;
    sm_chrptr Title;
    
    EVO_DataSpaceArray DataSpace;
    int NumDataSpaces;

    void SetNumDataSpaces();
};


#endif
