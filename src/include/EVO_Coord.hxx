#ifndef EVO_COORD_HXX
#define EVO_COORD_HXX

//
// 	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.
//
// 	Module:
// 		EVO_Coord.hxx
//
// 	Created:
// 		4/28/94		Michael D. Carney
//
// 	Purpose:
// 		Header for the EVO_Coord object.
//
// 	Description:
//					
// 	History:
// 		4.28/91	MDC		Created
//

#include <string.h>
#include <tr_typedefs.h>

class EVO_Coord
// Defines a coordinate object for points in the first quadrant (i.e. coords
// must be >= 0 for all dimensions.
{
  public:
    enum CoordConstants
    {
        MaxDimension = 10
        // maximum number of axes supported by object
    };
    
    EVO_Coord(int i0 = 0,
	      int i1 = 0,
	      int i2 = 0,
	      int i3 = 0,
	      int i4 = 0,
	      int i5 = 0,
	      int i6 = 0,
	      int i7 = 0,
	      int i8 = 0,
	      int i9 = 0);
    EVO_Coord(const EVO_Coord &coord);
    ~EVO_Coord();

    int GetCoord(int axis) const;
    // Returns the value of the coordinate for the given dimension.
    void SetCoord(int axis, int coord);
    
    const char *Print() const;
    // formats the coordinate for a printf()

    // Mathematical operators
    const EVO_Coord& operator=(const EVO_Coord&);
    EVO_Coord operator+(const EVO_Coord&) const;
    EVO_Coord operator-(const EVO_Coord&) const;
    const EVO_Coord& operator+=(const EVO_Coord&);
    const EVO_Coord& operator-=(const EVO_Coord&);
    EVO_Coord operator/(int divisor) const;
    EVO_Coord operator*(int multiplier) const;
    const EVO_Coord& operator/=(int divisor);
    const EVO_Coord& operator*=(int multiplier);
    
    // Relational operators
    boolean operator==(const EVO_Coord&) const;
    boolean operator!=(const EVO_Coord&) const;
    boolean operator< (const EVO_Coord&) const;
    boolean operator<=(const EVO_Coord&) const;
    boolean operator> (const EVO_Coord&) const;
    boolean operator>=(const EVO_Coord&) const;

    // Logical operators. These don't work exactly like their c
    // counterparts. For instance, if I '|' two coords together, the result is
    // all of the non-zero values of first coord, and the
    EVO_Coord operator&(const EVO_Coord&) const;
    EVO_Coord operator|(const EVO_Coord&) const;
    const EVO_Coord& operator&=(const EVO_Coord&);
    const EVO_Coord& operator|=(const EVO_Coord&);

    int GetIntVolume() const;
    // Returns the IntVolume between the origin and this coordinate. Note that
    // "area" (for 2 dimensions) and "length" (for 1 dimension) are degenerate
    // forms of IntVolume.
    int GetDimension() const;
    // Returns the largest non-zero component of the coordinate.
    int Flatten(const EVO_Coord& end) const;
    void Increment(const EVO_Coord& start, const EVO_Coord& end);
    // This more general version of Increment allows incrementing within a
    // rectangular region.
    void Increment(const EVO_Coord& end);
    // This version of the Increment operation increments coordinate between the
    // origin and the end passed in.
    EVO_Coord Mask(unsigned int mask) const;
    EVO_Coord Mask(unsigned int mask, const EVO_Coord& origin) const;
    void Clip(const EVO_Coord& start, const EVO_Coord& end);
    boolean IsCorner(const EVO_Coord& start,
                     const EVO_Coord& end);
    boolean InsideRegion(const EVO_Coord& start,
                         const EVO_Coord& end);
    
    static const EVO_Coord Origin;
    // Represents a coordinate with zero dimensions
    static const EVO_Coord Unit;
    // the unit coordinate
  private:
    int IntVolume;
    // the IntVolume between this  point and the origin
    int Coord[MaxDimension];
    // acts as a coordinate for a multi-dimensional space.  That is, in a three
    // dimensional space where each point is represented by (x,y,z) coordinates,
    // the first three elements of Coord will hold the numbers corresponding to
    // x,y, and z, respectively

    static int Max(int ii, int jj) { return (ii > jj ? ii : jj); }
    static int Min(int ii , int jj) { return (ii < jj ? ii : jj); }
};

#endif
