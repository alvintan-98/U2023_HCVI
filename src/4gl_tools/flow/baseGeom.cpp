/*
-----------------------------------------------------------------------------
FILE
 	baseGeom.cxx       

DESCRIPTION
       
      
UPDATES
  
-----------------------------------------------------------------------------
*/
#include "baseGeom.hxx"
#include <X11/X.h>

const basePoint basePoint::NullPoint(-1, -1);


// our center (with roundoff of course)
basePoint baseGraphicBounds::center() const
{
        return (basePoint(minXY_.x() + (maxXY_.x() - minXY_.x())/2,
                minXY_.y() + (maxXY_.y() - minXY_.y())/2));
}

// make a maximum bbox
baseGraphicBounds baseGraphicBounds::max( const baseGraphicBounds& v)
{ 
	return( baseGraphicBounds( minXY_.min(v.minXY()), maxXY_.max(v.maxXY()) ));
};

baseGraphicBounds baseGraphicBounds::abs_zoom(int n)
{ 
	return( baseGraphicBounds(minXY_.min(maxXY_) - n,
				  maxXY_.max(minXY_) + n)); 
}

baseGraphicBounds baseGraphicBounds::abs()
{ 
	return( baseGraphicBounds(minXY_.min(maxXY_),maxXY_.max(minXY_))); 
}

