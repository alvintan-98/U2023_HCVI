//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: ArrayTypes.hxx
// Created: Nov 18, 1997
// Description:
//

#ifndef ARRAYTYPES_HXX
#define ARRAYTYPES_HXX

#include <vector>
#include <stdio.h>
#include <mtplib/evx_typedefs.hxx>

typedef double ev_ArrayFloat;
typedef int ev_ArrayInt;
typedef unsigned32 ev_ArrayUnsigned;

// I want this to be compatible with ExprValueConversionFn from expr.hxx
// so I am declaring it the same as that...
typedef double (*ArrayValueConversionFn)(double);

// This enum is intended for internal use only. But it needs to be declared
// here so that several different classes can access it.
enum EvArrayIdOperationType { EV_ARRAY_PLUS,
                              EV_ARRAY_RATIO_PLUS,           
                              EV_ARRAY_OCTAVE_PLUS,           
                              EV_ARRAY_DECADE_PLUS,           
                              EV_ARRAY_DB_PLUS,           
                              EV_ARRAY_DB_POWER_PLUS,           
                              EV_ARRAY_MINUS,
                              EV_ARRAY_RATIO_MINUS,           
                              EV_ARRAY_OCTAVE_MINUS,           
                              EV_ARRAY_DECADE_MINUS,           
                              EV_ARRAY_DB_MINUS,           
                              EV_ARRAY_DB_POWER_MINUS,           
                              EV_ARRAY_MULT,
                              EV_ARRAY_DIV,
                              EV_ARRAY_AND,
                              EV_ARRAY_OR,
                              EV_ARRAY_XOR,
                              EV_ARRAY_NOT
                            };
// This class is used to specify a coordinate for a multi-dimensional ev_ArrayId.
// It has been modelled after the EVO_Coord class, which although very similar was
// unsuitable for use directly as the array coordinate class.
class ev_ArrayCoordinate
{
  public:

    enum Constants {
        MaxDimension = 10
    };

    
    // Each argument specifies the index for that dimension. 
    ev_ArrayCoordinate(int d0 = -1, int d1 = -1, int d2 = -1, int d3 = -1, int d4 = -1,
                       int d5 = -1, int d6 = -1, int d7 = -1, int d8 = -1, int d9 = -1);
    ev_ArrayCoordinate(const ev_ArrayCoordinate&);
    ev_ArrayCoordinate(const std::vector<int>& coords);
    
    ~ev_ArrayCoordinate();

    ev_ArrayCoordinate& operator=(const ev_ArrayCoordinate&);

    int operator==(const ev_ArrayCoordinate&) const;
    int operator!=(const ev_ArrayCoordinate&) const;

    int operator[](int) const;
    int GetCoord(int dim) const { return (*this)[dim]; };
    void SetCoord(int dim, int val);
    void Reset();  // set all indices to zero
  
    int GetTotalNumPoints() const;

    int GetNumDimensions() const { return numDimensions; };
    void SetNumDimensions(int dim);
    
    int Increment(int dim);
    int Decrement(int dim);

    // Compute a flattened index representing this coordinate with respect to
    // the provided maximum coordinate.
    int Flatten(const ev_ArrayCoordinate &max) const;
  
    int IsValid() const;
    
    const char* print() const;
    void DebugDump(FILE *fp=stderr, int indent=0) const;
    
  private:

    int numDimensions;
    
    int coord[MaxDimension];

};

class ev_ArrayCoordIterator
{
  public:

    enum Direction { FromStart, FromEnd };
    
    // use this by passing a coordinate with the max index set on each dimension
    ev_ArrayCoordIterator(const ev_ArrayCoordinate &m, Direction d = FromStart);

    // this version can be passed both the min and max index for iteration
    ev_ArrayCoordIterator(const ev_ArrayCoordinate &mn, const ev_ArrayCoordinate &mx,
                          Direction d = FromStart);
    
    ~ev_ArrayCoordIterator() { };

    const ev_ArrayCoordinate& operator()() const { return coord; };

    const ev_ArrayCoordinate& Next();
    
    int Done() const { return done; };

  private:

    Direction dir;
    int done;
    ev_ArrayCoordinate coord;
    ev_ArrayCoordinate zero;
    ev_ArrayCoordinate max;
};

#endif
