//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: ArrayCoord.cxx
// Created: Oct 14, 1998
// Description:
//

#include <ArrayTypes.hxx>

#include <string.h>
#include <primitives.h>

#include <BaseSharedObject.hxx>
#include <EV_Buf.hxx>

ev_ArrayCoordinate::ev_ArrayCoordinate(int d0, int d1, int d2, int d3, int d4,
                                       int d5, int d6, int d7, int d8, int d9)
{
    coord[0] = d0;
    coord[1] = d1;
    coord[2] = d2;
    coord[3] = d3;
    coord[4] = d4;
    coord[5] = d5;
    coord[6] = d6;
    coord[7] = d7;
    coord[8] = d8;
    coord[9] = d9;

    numDimensions = MaxDimension;
    for (int i = 0; i < MaxDimension; i++)
        if (coord[i] < 0) {
            numDimensions = i;
            break;
        }
}


ev_ArrayCoordinate::ev_ArrayCoordinate(const ev_ArrayCoordinate &other)
{
    *this = other;
}

ev_ArrayCoordinate::ev_ArrayCoordinate(const std::vector<int>& coords)
{
    int i;
    for (i = 0; i < coords.size() && i < MaxDimension; ++i)
    {
        coord[i] = coords[i];
    }
    numDimensions = i;
    for (; i < MaxDimension; ++i)
    {
        coord[i] = -1;
    }
}

ev_ArrayCoordinate::~ev_ArrayCoordinate()
{
    // destructor has nothing to do.
}


ev_ArrayCoordinate& ev_ArrayCoordinate::operator=(const ev_ArrayCoordinate &other)
{
    numDimensions = other.numDimensions;
    for (int i = 0; i < MaxDimension; i++)
        coord[i] = other.coord[i];

    return *this;
}


int ev_ArrayCoordinate::operator==(const ev_ArrayCoordinate &other) const
{
    if (numDimensions != other.numDimensions)
        return FALSE;
    
    for (int i = 0; i < numDimensions; i++)
        if (coord[i] != other.coord[i])
            return FALSE;

    return TRUE;
}


int ev_ArrayCoordinate::operator!=(const ev_ArrayCoordinate &other) const
{
    if (*this == other)
        return FALSE;
    else
        return TRUE;
}

int ev_ArrayCoordinate::operator[](int dim) const
{
    int val = -1;
    
    if (dim >= 0  &&  dim < numDimensions)
        val = coord[dim];
    
    return val;
}


void ev_ArrayCoordinate::SetCoord(int dim, int val)
{
    if (dim >= 0  &&  dim < numDimensions)
        coord[dim] = val;
}


void ev_ArrayCoordinate::Reset()
{
    for (int i = 0; i < numDimensions; i++)
      coord[i] = 0;
}


int ev_ArrayCoordinate::GetTotalNumPoints() const
{
    if (!IsValid())
        return 0;
  
    int numPoints = 0;
    if (numDimensions > 0)
        numPoints = 1;

    for (int i = 0; i < numDimensions; i++)
        numPoints *= coord[i] + 1;
    
    return numPoints;
}


void ev_ArrayCoordinate::SetNumDimensions(int dim)
{
    if (dim >= 0  &&  dim != numDimensions  &&  dim <= MaxDimension) {
        // Both the new and the old coord slots are set to -1. Hence if this is
        // used to increase the number of dimensions, caller needs to explicitly
        // set the coordinates of the new dimensions in order to have a valid coord.
        if (numDimensions < dim)
            for (int i = numDimensions; i < dim; i++)
                coord[i] = -1;
        else
            for (int i = dim; i < numDimensions; i++)
                coord[i] = -1;
        numDimensions = dim;
    }

}

int ev_ArrayCoordinate::Increment(int dim)
{
    if (dim >= 0  &&  dim < MaxDimension)
        coord[dim]++;
    return coord[dim];
}

int ev_ArrayCoordinate::Decrement(int dim)
{
    if (dim >= 0  &&  dim < MaxDimension  &&  coord[dim] > 0)
        coord[dim]--;
    return coord[dim];
}

int ev_ArrayCoordinate::Flatten(const ev_ArrayCoordinate &max) const
{
    int index = -1;
    if (numDimensions == max.GetNumDimensions()) {
        // first make sure each coordinate is less that the max for that dimension
	int i = 0;
        for (i = 0; i < numDimensions; i++)
	  if (coord[i] > max[i])
	    return index;

        // Get the index of the last dimension
        index = coord[numDimensions - 1];

        // multiply each coordinate times the size of the all the dimensions
        // to its left, and add that to the index
	// the size of each dimension is one more that its max coord
        int multiplier = max[numDimensions - 1] + 1;
        for (i = numDimensions - 2; i >= 0; i--) {
	    index += coord[i] * multiplier;
            multiplier *= max[i] + 1;
        }
    }
    return index;
}

int ev_ArrayCoordinate::IsValid() const
{
    int valid = (numDimensions > 0);
    for (int i = 0; i < numDimensions  &&  valid; i++)
        if (coord[i] < 0)
            valid = FALSE;
    return valid;
}

const char *ev_ArrayCoordinate::print() const
{
    // room for MaxDimension * 2 for the brackets * 10 for max int
    char buffer[MaxDimension * 2 * 10];
    buffer[0] = '\0';
    for (int i = 0; i < numDimensions; i++) {
        char buf[12];
        sprintf(buf, "[%d]", coord[i]);
        strcat(buffer, buf);
    }
    
    return EV_Buffer::Submit (buffer);
}

void ev_ArrayCoordinate::DebugDump(FILE *fp, int indent) const
{
    const char *ident = EV_NS(BaseSharedObject::Indent(indent));
    fprintf(fp, "%sCoordinate with %d dimensions: %s\n", ident, numDimensions, print());
}


/************************************************************************************/

ev_ArrayCoordIterator::ev_ArrayCoordIterator(const ev_ArrayCoordinate &m, Direction d)
  : dir(d), coord(), zero(), max(m), done(!m.IsValid())
{
    if (dir == FromEnd)
        coord = max;
    else {
        coord.SetNumDimensions(max.GetNumDimensions());
        coord.Reset();
    }
    
    zero.SetNumDimensions(max.GetNumDimensions());
    zero.Reset();
}


ev_ArrayCoordIterator::ev_ArrayCoordIterator(const ev_ArrayCoordinate &mn,
                                             const ev_ArrayCoordinate &mx, Direction d)
  : dir(d), coord(), zero(mn), max(mx), done()
{
    done = (!mn.IsValid()  ||  !mx.IsValid()  ||
            mn.GetNumDimensions() != mx.GetNumDimensions());

    if (!done) {
        if (dir == FromEnd)
            coord = mx;
        else
            coord = mn;
    }
    else {
        // if done is set now then we have an invalid condition
        zero.SetNumDimensions(0);
        max.SetNumDimensions(0);
    }
}

const ev_ArrayCoordinate& ev_ArrayCoordIterator::Next()
{
    // If incrementing (or decrementing) the end coordinate will causes it to 
    // "rollover", then reset it to the min or max for that position (depending on
    // direction), and repeat for the next coordinate. Stops looping as soon as it
    // can increment/decrement  a coordinate entry that is not at the end.
    // Example:  forward on max of [1, 2, 3], i.e. array 2 X 3 X 4
    // produces  [0, 0, 0], [0, 0, 1], [0, 0, 2], [0, 0, 3],
    //           [0, 1, 0], [0, 1, 1], [0, 1, 2], [0, 1, 3],
    //           [0, 2, 0], [0, 2, 1], [0, 2, 2], [0, 2, 3],
    //           [1, 0, 0], [1, 0, 1], [1, 0, 2], [1, 0, 3],
    //           [1, 1, 0], [1, 1, 1], [1, 1, 2], [1, 1, 3],
    //           [1, 2, 0], [1, 2, 1], [1, 2, 2], [1, 2, 3]
    for (int i = coord.GetNumDimensions() - 1; i >= 0; i--) {
        if (dir == FromEnd) {
            if (coord[i] > zero[i]) {
                coord.Decrement(i);
                break;
            }
            else
                coord.SetCoord(i, max[i]);
        }
        else {
            if (coord[i] < max[i]) {
                coord.Increment(i);
                break;
            }
            else
                coord.SetCoord(i, zero[i]);
        }
    }

    // were done if we just rolled the coord back to the starting point
    if (dir == FromEnd)
        done = (coord == max);
    else
        done = (coord == zero);

    return coord;
}

