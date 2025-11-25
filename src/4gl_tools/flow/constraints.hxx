



#ifndef _CONSTRAINTS_HXX
#define _CONSTRAINTS_HXX


#include "bfShape.hxx"
#include "include/baseGeom.hxx"

class Constraints {

    	unsigned char *_shapeArray;
	ShapeType _type;
    	int _width;
    	int _height;

    public:

		Constraints( bfShape& );
	 	~Constraints() { if(_shapeArray) delete _shapeArray; };

		ShapeType type() { return _type; };
		int width() { return _width; }
		int height() { return _height; }


 	    basePoint newPosition( basePoint currentPosition, basePoint delta );

	    basePoint newPosition( int );   // convert from angle

	    basePoint getTangentPoint( const basePoint& );

	    int getBresenhamLine(int x1, int y1, int x2, int y2, int result[]);
	    int getBresenhamLineXPoints(int x0, int y0, int x1, int y1, XPoint *xpoints);

};


#endif
