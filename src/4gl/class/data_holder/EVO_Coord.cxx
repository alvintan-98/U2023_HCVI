
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.
 ***************************************************************************/

#include <stdio.h>
#include <EVO_Coord.hxx>
#include "include/primitives.h"
#include <EV_Buf.hxx>
#include "stdlib.h"
#include "EV_StrBase.hxx"

EVO_Coord::
EVO_Coord(int i0, int i1, int i2, int i3, int i4,
	  int i5, int i6, int i7, int i8, int i9)
  : IntVolume(0)
{
    Coord[0] = i0; 
    Coord[1] = i1; 
    Coord[2] = i2; 
    Coord[3] = i3; 
    Coord[4] = i4; 
    Coord[5] = i5; 
    Coord[6] = i6; 
    Coord[7] = i7; 
    Coord[8] = i8; 
    Coord[9] = i9; 
}

EVO_Coord::
EVO_Coord(const EVO_Coord &coord)
  : IntVolume(coord.IntVolume)
{
    for (int ii = 0; ii < MaxDimension; ii++)
	Coord[ii] = coord.Coord[ii]; 
}

EVO_Coord::
~EVO_Coord()
{
    IntVolume = 0; 
}

int EVO_Coord::
GetCoord(int axis) const
{
    return Coord[axis];
}

void EVO_Coord::
SetCoord(int axis, int coord)
{
    if(( coord >= 0 ) && ( axis >= 0 ))
    {
    Coord[axis] = coord;
    IntVolume   = 0; 
    }
    else
    {
       EV_RefString str( "Unable to set the coordinate.\n" );
       if( axis < 0 )
          str.sprintf( "%s   Axis given is a negative number, %d\n",
                       str.getSafeString(), axis );
       if( coord < 0 )
          str.sprintf( "%s   Coordinate given is a negative number, %d\n",
                       str.getSafeString(), coord );
       tr_error_handler( ERR_CONTINUE, PLOT, TR, "ERROR_1_STR", 0, __FILE__,
                         __LINE__, str.getSafeString() );
    }
}

const char *EVO_Coord::
Print() const
{
    static char pbuf[128];

    pbuf[0] = '\0';
    strcat(pbuf, "(");

    int real_max_dimension = 0;
    for (real_max_dimension = MaxDimension-1;
         real_max_dimension >= 0;
         real_max_dimension--)
    {
        if (Coord[real_max_dimension] != 0)
            break;
    }
    
    for (int ii = 0; ii <= real_max_dimension; ii++)
    {
	static char ibuf[32];
	sprintf(ibuf, "%d", Coord[ii]);
	strcat(pbuf,ibuf);
	if (ii < real_max_dimension)
	    strcat(pbuf,",");
    }
    strcat(pbuf,")");
    return EV_Buffer::Submit(pbuf);
}

const EVO_Coord& EVO_Coord::
operator=(const EVO_Coord& coord)
{
    if (&coord != this)
    {
	for (int ii = 0; ii < MaxDimension; ii++)
	    Coord[ii] = coord.Coord[ii]; 
    }
    IntVolume = 0;		// Illegal IntVolume
    return *this;
}

EVO_Coord EVO_Coord::
operator+(const EVO_Coord& coord) const
{
    EVO_Coord result = *this;
    for (int ii = 0; ii < MaxDimension; ii++)
        result.Coord[ii] += coord.Coord[ii];
    return result;
}

EVO_Coord EVO_Coord::
operator-(const EVO_Coord& coord) const
{
    EVO_Coord result;
    for (int ii = 0; ii < MaxDimension; ii++)
        result.Coord[ii] =  Coord[ii] - coord.Coord[ii];
    
    return result;
}

const EVO_Coord& EVO_Coord::
operator+=(const EVO_Coord& coord)
{
    *this = *this + coord;
    return *this;
}

const EVO_Coord& EVO_Coord::
operator-=(const EVO_Coord& coord)
{
    *this = *this - coord;
    return *this;
}

EVO_Coord EVO_Coord::
operator/(int divisor) const
{
    EV_ASSERT1(divisor > 0, "Illegal divisor %d",
	       divisor);
    
    EVO_Coord result;
    for (int ii = 0; ii < MaxDimension; ii++)
        result.Coord[ii] =  Coord[ii] / divisor;
    
    return result;
}

EVO_Coord EVO_Coord::
operator*(int multiplier) const
{
    EV_ASSERT1(multiplier >= 0, "Illegal multiplier %d",
	       multiplier);
    
    EVO_Coord result;
    for (int ii = 0; ii < MaxDimension; ii++)
        result.Coord[ii] =  Coord[ii] * multiplier;
    
    return result;
}

const EVO_Coord& EVO_Coord::
operator/=(int divisor)
{
    *this = *this / divisor;
    return *this;
}

const EVO_Coord& EVO_Coord::
operator*=(int multiplier)
{
    *this = *this * multiplier;
    return *this;
}

boolean EVO_Coord::
operator==(const EVO_Coord& coord) const
{
    boolean rval = ev_True;

    if (&coord != this)
    {
	for (int ii = 0; ii < MaxDimension; ii++)
	{
	    if (Coord[ii] != coord.Coord[ii])
	    {
		rval = ev_False;
		break;
	    }
	}
    }
    return rval;
}

boolean EVO_Coord::
operator!=(const EVO_Coord& coord) const
{
    return boolean(!(*this == coord));
}

boolean EVO_Coord::
operator< (const EVO_Coord& coord) const
{
    return boolean((*this <= coord) &&
		   !(*this == coord));
}

boolean EVO_Coord::
operator<=(const EVO_Coord& coord) const
{
    boolean rval = ev_True;
    for (int ii = MaxDimension-1; ii >= 0; ii--)
    {
	if (Coord[ii] < coord.Coord[ii])
	    break;
	else if (Coord[ii] > coord.Coord[ii])
	{
	    rval = ev_False;
	    break;
	}
    }
    return rval;
}

boolean EVO_Coord::
operator> (const EVO_Coord& coord) const
{
    return boolean(!(*this <= coord));
}

boolean EVO_Coord::
operator>=(const EVO_Coord& coord) const
{
    return boolean((*this == coord) || (*this > coord));
}

EVO_Coord EVO_Coord::
operator&(const EVO_Coord& other) const
{
    EVO_Coord result;
    for (int ii = 0; ii < MaxDimension; ii++)
    {
        if ((Coord[ii] != 0)
            && (other.Coord[ii] != 0))
        {
            result.Coord[ii] = Coord[ii];
        }
    }
    return result;
}

EVO_Coord EVO_Coord::
operator|(const EVO_Coord& other) const
{
    EVO_Coord result;
    for (int ii = 0; ii < MaxDimension; ii++)
    {
        if (Coord[ii] != 0)
            result.Coord[ii] = Coord[ii];
        else
            result.Coord[ii] = other.Coord[ii];
    }
    return result;
}

const EVO_Coord& EVO_Coord::
operator&=(const EVO_Coord& other)
{
    *this = *this & other;
    return *this;
}

const EVO_Coord& EVO_Coord::
operator|=(const EVO_Coord& other)
{
    *this = *this | other;
    return *this;
}

int EVO_Coord::
GetIntVolume() const
{
    EVO_Coord* This = (EVO_Coord*)this;
    if (IntVolume == 0)
    {
	if (*this != Origin)
	{
	    This->IntVolume = 1;
	    for (int ii = 0; ii < MaxDimension; ii++)
	    {
		This->IntVolume *= (Coord[ii] + 1);
	    }
	}
	else
	    This->IntVolume = 0; 
    }
    return IntVolume;
}

int EVO_Coord::
GetDimension() const
{
    for (int ii = MaxDimension - 1;
	 ii >= 0;
	 ii--)
    {
	if (Coord[ii] != 0)
	    return ii + 1;
    }
    return 0;
}

int EVO_Coord::
Flatten(const EVO_Coord& end) const
{
    int flat = 0;
    if (*this != Origin)
    {
	int mult = 1;
	for (int ii = 0; ii < MaxDimension; ii++)
	{
	    if (ii > 0)
	    {
		mult *= (end.Coord[ii-1] + 1);
	    }
	    flat += Coord[ii] * mult;
	}
    }
    EV_ASSERT2((end.GetIntVolume() <= 0) || (flat < end.GetIntVolume()),
	       "%s out of range of %d elements",
	       Print(),end.GetIntVolume());
    return flat;
}

void EVO_Coord::
Increment(const EVO_Coord& start, const EVO_Coord &end)
{
    TR_DEBUG3(PLOT, BIT_12, FALSE,
              "ENTER EVO_Coord::Increment(start=%s,end=%s), this = %s\n",
              start.Print(), end.Print(), Print());

    for (int ii = 0; ii < MaxDimension; ii++)
    {
	Coord[ii]++;
	if (Coord[ii] <= end.Coord[ii])
	{
	    break;
	}
	else
	    Coord[ii] = start.Coord[ii];

	if (*this <= start)
	{
	    if (ii < MaxDimension-1)
		Coord[ii+1]++;
	    else
		Coord[MaxDimension-1]++;
	    break;
	}
    }
}

void EVO_Coord::
Increment(const EVO_Coord &end)
{
    Increment(Origin, end);
}

EVO_Coord EVO_Coord::
Mask(unsigned int mask) const
{
    return Mask(mask, Origin);
}

EVO_Coord EVO_Coord::
Mask(unsigned int mask, const EVO_Coord& origin) const
{
    EVO_Coord result = origin;
    for (int ii = 0; ii < MaxDimension; ii++)
    {
	if (0x1 & (mask >> ii))
	{
	    result.Coord[ii] = Coord[ii]; 
	}
    }
    return result;
}

void EVO_Coord::
Clip(const EVO_Coord& start, const EVO_Coord& end)
{
    for (int ii = 0; ii < MaxDimension; ii++)
        Coord[ii] = Max(Min(Coord[ii], end.Coord[ii]), start.Coord[ii]);
}

boolean EVO_Coord::
IsCorner(const EVO_Coord& start, const EVO_Coord& end)
{
    for (int ii = 0; ii < MaxDimension; ii++)
    {
        if ((Coord[ii] != start.Coord[ii])
            && (Coord[ii] != end.Coord[ii]))
        {
            return FALSE;
        }
    }
    return TRUE;
}    
