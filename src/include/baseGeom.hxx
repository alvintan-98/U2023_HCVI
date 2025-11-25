   
/*
-----------------------------------------------------------------------------
FILE
 	baseGeom.hxx       

DESCRIPTION
       
      
	This set of classes handles 2 d geometry points and bounding boxes
	with various convenience functions

	basePoint - cartesian coordinate point
	baseGraphicBounds - object bounding box 

------------------------------------------------------------------------
      TEMPORARY NOTICE - will be removed at a future date...
	This implementation is in transition.  Currently all operator
	functions are implemented in simple symetrical arithmetic fashion
	which may not make sense in the long run, but for now is the
	most intuitive approach.  These implementations may change as the
	usage is clarified.  For example, what does bbox * point mean???
	currently you will get a new bbox moved and scaled by the point 
	value.  What you may in fact want is just the scale change, not
	the move.  As the useage is refined, this class will be updated.

UPDATES

--------------------------------------------------------------------
*/

#ifndef _baseGeom
#define _baseGeom


#include <X11/Intrinsic.h>

/***********************************************************************
 *
 * The basePoint struct specifies a two-dimensional device coordinate.
 * These are used in preference to passing individual x and y values
 * to the various drawing operations.
 * 
 ***********************************************************************/

class baseGraphicBounds;



class basePoint {

  friend class baseGraphicBounds;

protected:

  int x_, y_;

public:
  static const basePoint NullPoint;

  basePoint(int x = 0, int y = 0) : x_(x), y_(y) {};

  basePoint(const basePoint& v) : x_(v.x_), y_(v.y_) {};

  int x() const { return x_; }
  void x( int v ) { x_ = v; };
  int y() const { return y_; }
  void y( int v ) { y_ = v; };


//  -default assign operator should do fine
//  -default copy constructor should do fine

  basePoint& operator +=(const basePoint& v)
    	{ x_ += v.x_; y_ += v.y_; return *this; }

  basePoint& operator -=(const basePoint& v)
    	{ x_ -= v.x_; y_ -= v.y_; return *this; }

  basePoint& operator *=(int s) 
	{ x_ *= s; y_ *= s; return *this; }

  basePoint& operator *=(float s) { 
	x_ = (int)((s * (float)x_) + .5); 
	y_ = (int)((s * (float)y_) + .5); 
	return *this; }

  basePoint& operator *=(const basePoint& v) 
	{ x_ *= v.x_; y_ *= v.y_; return *this; }

  basePoint& operator /=(int s) 
	{ x_ /= (s?s:1); y_ /= (s?s:1); return *this; }

  basePoint& operator /=(const basePoint& v) 
	{ x_ /= (v.x_?v.x_:1); y_ /= (v.y_?v.y_:1); return *this; }


  friend basePoint abs(const basePoint& v);
  friend basePoint operator +( const basePoint& v1, int );
  friend basePoint operator +(const basePoint& v1, const basePoint& v2);
  friend basePoint operator -( const basePoint& v1, int );
  friend basePoint operator -(const basePoint& v);
  friend basePoint operator -(const basePoint& v1, const basePoint& v2);
  friend basePoint operator *(const basePoint& v, int s);
  friend basePoint operator *(int s, const basePoint& v);
  friend basePoint operator *(float s, const basePoint& v);
  friend basePoint operator *(const basePoint& v,float s);
  friend basePoint operator *(const basePoint& v1, const basePoint& v2);
  friend basePoint operator /(const basePoint& v, int s);
  friend basePoint operator /(const basePoint& v1, const basePoint& v2);
  friend Boolean   operator ==(const basePoint& v1, const basePoint& v2);
  friend Boolean   operator !=(const basePoint& v1, const basePoint& v2);
  friend Boolean   operator !(const basePoint& v);
  friend Boolean   operator <(const basePoint& v1, const basePoint& v2);
  friend Boolean   operator >(const basePoint& v1, const basePoint& v2);
  friend Boolean   operator <(const basePoint& v, int );
  friend Boolean   operator >(const basePoint& v, int );

  basePoint  min( const basePoint& ); 
  basePoint  max( const basePoint& );

};

inline basePoint 
basePoint::min( const basePoint& p )
    { return  (basePoint( (x_ <= p.x() ? x_ : p.x() ),
    		          (y_ <= p.y() ? y_ : p.y() ))); 
    };

inline basePoint  
basePoint::max( const basePoint& p ) 
    { return  (basePoint( (x_ > p.x() ? x_ : p.x() ),
			  (y_ > p.y() ? y_ : p.y() ))); 
    };
inline basePoint abs(const basePoint& v)
    { return basePoint(v.x_ >= 0 ? v.x_ : -v.x_, 
			v.y_ >= 0 ? v.y_ : -v.y_); 
    }

inline basePoint operator +(const basePoint&v1, int n)
    { return basePoint(v1.x_+n, v1.y_+n); }

inline basePoint operator +(const basePoint& v1, const basePoint& v2)
    { return basePoint(v1.x_+v2.x_, v1.y_+v2.y_); }

inline basePoint operator -(const basePoint& v) 
    { return basePoint(-v.x_, -v.y_);}

inline basePoint operator -(const basePoint&v1, int n)
    { return basePoint(v1.x_-n, v1.y_-n); }

inline basePoint operator -(const basePoint& v1, const basePoint& v2)
    { return basePoint(v1.x_-v2.x_, v1.y_-v2.y_); }

inline basePoint operator *(const basePoint& v, int s)
    { return basePoint(v.x_*s, v.y_*s); }

inline basePoint operator *(int s, const basePoint& v)
    { return basePoint(s*v.x_, s*v.y_); }

inline basePoint operator *(float s, const basePoint& v)
    { return basePoint((int)((s*(float)v.x_)+.5), (int)((s*(float)v.y_)+.5)); }

inline basePoint operator *(const basePoint& v, float s)
    { return basePoint((int)(((float)v.x_*s)+.5), (int)(((float)v.y_*s)+.5)); }

inline basePoint operator *(const basePoint& v1, const basePoint& v2)
    { return basePoint(v1.x_*v2.x_, v1.y_*v2.y_); }

inline basePoint operator /(const basePoint& v, int s)
    { return basePoint(v.x_/(s?s:1), v.y_/(s?s:1)); }

inline basePoint operator /(const basePoint& v1, const basePoint& v2)
    { return basePoint(v1.x_/(v2.x_?v2.x_:1), v1.y_/(v2.y_?v2.y_:1)); }

inline Boolean operator ==(const basePoint& v1, const basePoint& v2)
    { return v1.x_ == v2.x_ && v1.y_ == v2.y_; }

inline Boolean operator !=(const basePoint& v1, const basePoint& v2)
    { return v1.x_ != v2.x_ || v1.y_ != v2.y_; }

inline Boolean operator !(const basePoint& v)
    { return ((v.x_ == 0) && (v.y_ == 0)); }

inline Boolean operator <(const basePoint& v1, const basePoint& v2)
    { return v1.x_ < v2.x_ || v1.y_ < v2.y_; }

inline Boolean operator >(const basePoint& v1, const basePoint& v2)
    { return v1.x_ > v2.x_ || v1.y_ > v2.y_; }

inline Boolean operator >(const basePoint& v, int n )
    { return v.x_ > n || v.y_ > n; }

inline Boolean operator <(const basePoint& v, int n )
    { return v.x_ < n || v.y_ < n; }

/**********************************************************************/
// baseGraphicBounds 
//  
//     This class manages the bounding box for a baseGraphic object
//
//	The bounding box is defined as 2 basePoints:
//		top left,  and bottom right.
//	These coordinates are relative to the parent window of the object
//	
/***********************************************************************/
class baseGraphicBounds {

  friend class basePoint;

protected:

  basePoint minXY_, maxXY_;	// minXY (top left), maxXY (bottom right)

public:

  const basePoint& minXY() const { return minXY_; }
  void minXY( const basePoint& v ) { minXY_ = v; };
  const basePoint& maxXY() const { return maxXY_; }
  void maxXY( const basePoint& v ) { maxXY_ = v; };

  baseGraphicBounds() : minXY_(0,0), maxXY_(0,0) {}

  baseGraphicBounds(const basePoint& p) : minXY_(p), maxXY_(p) {}

  baseGraphicBounds(const basePoint& p, const basePoint& q) 
		: minXY_(p), maxXY_(q) {}

  baseGraphicBounds(const baseGraphicBounds& b) 
		: minXY_(b.minXY_), maxXY_(b.maxXY_) {}

  baseGraphicBounds& operator=(const baseGraphicBounds& b)
        { minXY_ = b.minXY_; maxXY_ = b.maxXY_; return *this; }  

  baseGraphicBounds& operator=(const basePoint &p)
        { minXY_ = maxXY_ = p; return *this; }  

  // move bbox by point values applied to both min and max
  baseGraphicBounds& operator +=(const basePoint& v)
	{ minXY_ += v; maxXY_ += v; return *this; }

  // sum min and max values to get a new bbox
  baseGraphicBounds& operator +=(const baseGraphicBounds& b)
	{ minXY_ += b.minXY_; maxXY_ += b.maxXY_; return *this; }

  // move bbox by point values applied to both min and max
  baseGraphicBounds& operator -=(const basePoint& v)
	{ minXY_ -= v; maxXY_ -= v; return *this; }

  // subtract bbox to get a new bbox
  baseGraphicBounds& operator -=(const baseGraphicBounds& b)
	{ minXY_ -= b.minXY_; maxXY_ -= b.maxXY_; return *this; }

  // move and scale the bbox by float value
  baseGraphicBounds& operator *=(float v)
	{ minXY_ *= v; maxXY_ *= v; return *this; }

  // move and scale the bbox by point value
  baseGraphicBounds& operator *=(const basePoint& v)
	{ minXY_ *= v; maxXY_ *= v; return *this; }

  // move and scale the bbox by bbox values
  baseGraphicBounds& operator *=(const baseGraphicBounds& b)
	{ minXY_ *= b.minXY_; maxXY_ *= b.maxXY_; return *this; }

  // move and scale the bbox by point value
  baseGraphicBounds& operator /=(const basePoint& v)
	{ minXY_ /= v; maxXY_ /= v; return *this; }

  // move and scale the bbox by bbox values
  baseGraphicBounds& operator /=(const baseGraphicBounds& b)
	{ minXY_ /= b.minXY_; maxXY_ /= b.maxXY_; return *this; }

  // add a point to a bbox changing its pos and size
  friend baseGraphicBounds operator +(const baseGraphicBounds& b, 
				const basePoint& p);

  // add a point to a bbox changing its pos and size
  friend baseGraphicBounds operator +(const basePoint& p, 
				const baseGraphicBounds& b);

  // add 2 bboxs together to get a new bbox
 // friend baseGraphicBounds operator +(const baseGraphicBounds& b1, 
//				const baseGraphicBounds& b2);

  // add a point to a bbox changing its pos and size
  friend baseGraphicBounds operator -(const baseGraphicBounds& b, 
				const basePoint& p);

  // add 2 bboxs together to get a new bbox
 // friend baseGraphicBounds operator -(const baseGraphicBounds& b1, 
//				const baseGraphicBounds& b2);

  // move and scale a bbox by a point value
  friend baseGraphicBounds operator *(const baseGraphicBounds& b, 
				const basePoint& p);

  // move and scale a bbox by a point value
  friend baseGraphicBounds operator *(const basePoint& p, 
				const baseGraphicBounds& b);

  // move and scale a bbox by another bbox
//  friend baseGraphicBounds operator *(const baseGraphicBounds& b1, 
//				const baseGraphicBounds& b2);

  // move and scale a bbox by a point value
  friend baseGraphicBounds operator /(const baseGraphicBounds& b, 
				const basePoint& p);

  // move and scale a bbox by another bbox
//  friend baseGraphicBounds operator /(const baseGraphicBounds& b1, 
//				const baseGraphicBounds& b2);

  // are 2 bbox's equal?
  friend Boolean   operator ==(const baseGraphicBounds& v1, 
				const baseGraphicBounds& v2);
  // are 2 bbox's not equal??
  friend Boolean   operator !=(const baseGraphicBounds& v1, 
				const baseGraphicBounds& v2);

  // null bbox?
  friend Boolean operator !(const baseGraphicBounds& v);

  // less than
  friend Boolean operator <(const baseGraphicBounds& v1,
				const baseGraphicBounds& v2);

  // greater than
  friend Boolean operator >(const baseGraphicBounds& v1,
				const baseGraphicBounds& v2);

  // do we intersect with another bbox?
  Boolean intersects(const baseGraphicBounds& bounds) const;

  // do we contain another point?
  Boolean contains(const basePoint& point) const;

  void margin(int marginWidth);

  // our width
  int width() const { return (maxXY_.x() - minXY_.x()); }; 

  // our height
  int height() const { return (maxXY_.y() - minXY_.y()); };

  // our origin (top left)
  const basePoint& origin() const { return minXY_; }

  // our center (with roundoff of course)
  basePoint center() const; 
  // our extent (width,height)

  baseGraphicBounds abs();

  baseGraphicBounds abs_zoom(int n);
	
  // make a minimum bbox
  baseGraphicBounds min( const baseGraphicBounds& v)
	{ return( baseGraphicBounds( 
			minXY_.max(v.minXY()), 
			maxXY_.min(v.maxXY()) ));
	};

  // make a maximum bbox
  baseGraphicBounds max( const baseGraphicBounds& v);

};

const baseGraphicBounds NullBounds;

inline 
baseGraphicBounds operator +(const baseGraphicBounds& b, const basePoint& p)
	{ return baseGraphicBounds(b.minXY_+p, b.maxXY_+p);}

inline 
baseGraphicBounds operator +(const basePoint& p, const baseGraphicBounds& b)
	{ return baseGraphicBounds(b.minXY_+p, b.maxXY_+p);}

// inline 
// baseGraphicBounds operator +(const baseGraphicBounds& b1, const baseGraphicBounds& b2)
//	{ return baseGraphicBounds(b1.minXY_ += b2.minXY_, b1.maxXY_ += b2.maxXY_);}

inline 
baseGraphicBounds operator -(const baseGraphicBounds& b, const basePoint& p)
	{ return baseGraphicBounds(b.minXY_ - p, b.maxXY_ - p); }

// inline 
// baseGraphicBounds operator -(const baseGraphicBounds& b1, const baseGraphicBounds& b2)
//	{ return baseGraphicBounds(b1.minXY_ -= b2.minXY_, b1.maxXY_ -= b2.maxXY_);}

inline 
baseGraphicBounds operator *(const baseGraphicBounds& b, const basePoint& p)
	{ return baseGraphicBounds(b.minXY_ * p, b.maxXY_ * p); }

inline 
baseGraphicBounds operator *(const basePoint& p, const baseGraphicBounds& b)
	{ return baseGraphicBounds(b.minXY_ * p, b.maxXY_ * p); }

//inline 
//baseGraphicBounds operator *(const baseGraphicBounds& b1, const baseGraphicBounds& b2)
//	{ return baseGraphicBounds(b1.minXY_ * b2.minXY_, b1.maxXY_ * b2.maxXY_); }

inline 
baseGraphicBounds operator /(const baseGraphicBounds& b, const basePoint& p)
	{ return baseGraphicBounds(b.minXY_ / p, b.maxXY_ / p); }

//inline 
//baseGraphicBounds operator /(const baseGraphicBounds& b1, const baseGraphicBounds& b2)
//	{ return baseGraphicBounds(b1.minXY_ / b2.minXY_, b1.maxXY_ / b2.maxXY_);  }

inline 
Boolean   operator ==(const baseGraphicBounds& v1, const baseGraphicBounds& v2)
		{ return ( v1.minXY_ == v2.minXY_ && v1.maxXY_ == v2.maxXY_ ); }
inline 
Boolean   operator !=(const baseGraphicBounds& v1, const baseGraphicBounds& v2)
		{ return ( v1.minXY_ != v2.minXY_ || v1.maxXY_ != v2.maxXY_ ); }
inline 
Boolean   operator <(const baseGraphicBounds& v1, const baseGraphicBounds& v2)
		{ return ( v1.minXY_ < v2.minXY_ ); }
inline 
Boolean   operator >(const baseGraphicBounds& v1, const baseGraphicBounds& v2)
		{ return ( v1.maxXY_ > v2.maxXY_ ); }

inline 
Boolean   operator !(const baseGraphicBounds& v )
		{ return ((!v.minXY_)  && (!v.maxXY_)); }

inline 
Boolean baseGraphicBounds::intersects(const baseGraphicBounds& bounds) const
{
  return bounds.minXY_.x_ <= maxXY_.x_ && minXY_.x_ < bounds.maxXY_.x_ &&
	 bounds.minXY_.y_ <= maxXY_.y_ && minXY_.y_ < bounds.maxXY_.y_;
}

inline 
Boolean baseGraphicBounds::contains(const basePoint& point) const
{
  return minXY_.x_ <= point.x_ && point.x_ < maxXY_.x_ &&
	 minXY_.y_ <= point.y_ && point.y_ < maxXY_.y_;
}

#endif
