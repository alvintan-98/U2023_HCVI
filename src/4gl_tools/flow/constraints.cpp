
#include <stdio.h>

#include "bfPort.hxx"
#include "constraints.hxx"


Constraints::Constraints( bfShape& s)
: _type(s.constraintsType()), _shapeArray(0), _width(s.width()), _height(s.height())
{
  //  XImage *image = s.getFilledImage();   // the old way...
  // _shapeArray = getImageData( image );   // the old way...
  _shapeArray = new unsigned char [ _width * _height ]; //LTXtr14224, make enough room...
  s.getImageData( _shapeArray );   // LTXtr14224, 24bit enabling... 1-13-97 VG
  //if(image) XDestroyImage(image);         // the old way...
}

/*
---------------------------------------------------
METHOD
        Constraints::xyPosition


DESCRIPTION


----------------------------------------------------------------------
   calculate an xy point on the bbox from a given angle.  the angle is
   0 for north and rotates through 360.  The x,y location is found at
   the intersection of the bbox and a line from the center of the bbox
   eminating out at the given angle.
----------------------------------------------------------------------




UPDATES

---------------------------------------------------
*/

basePoint
Constraints::newPosition( int angle )
{

  int x = 0,y = 0,w_2 = 0,h_2 = 0,hyp = 0;
  double dx = 0.0, dy = 0.0;
  w_2 = _width/2;
  h_2 = _height/2;
  hyp = w_2 * h_2;
  basePoint mycenter( w_2, h_2 );


  // make sure angle is positive
  while( angle <= 0 ) angle += 360;

  // calculate x,y from the angle for the right quadrant.
  // we're assumming a rectangular bbox here, we get all positive
  // values and set the right quadrant ourselves.
  if( angle >= 0 )
  {
	if( angle <= 90)
	{
	  double a = 90.0 - angle;
	  dy = h_2;
	  dx = dy / tan( a * RADIANS );
	  if( dx > w_2 )
	  {
		dx = w_2;
		dy = dx * tan ( a * RADIANS );
	  }
	  dy *= -1;
	}
	else if( angle <= 180 )
	{
	  double a = angle - 90.0;
	  dy = h_2;
	  dx = dy / tan( a * RADIANS );
	  if( dx > w_2 )
	  {
		dx = w_2;
		dy = dx * tan ( a * RADIANS );
	  }
	}
	else if( angle <= 270 )
	{
	  double a = 270.0 - angle;
	  dy = h_2;
	  dx = dy / tan( a * RADIANS );
	  if( dx > w_2 )
	  {
		dx = w_2;
		dy = dx * tan ( a * RADIANS );
	  }
	  dx *= -1;
	}
	else
	{
	  double a = angle - 270;
	  dy = h_2;
	  dx = dy / tan( a * RADIANS );
	  if( dx > w_2 )
	  {
		dx = w_2;
		dy = dx * tan ( a * RADIANS );
	  }
	  dx *= -1;
	  dy *= -1;
	}
  }

  x = (int)dx + mycenter.x();
  y = (int)dy + mycenter.y();

  // now traverse down the line till we hit daylight
  int *bresPts = new int[hyp*2];
  int i = 0;
  for(i = 0; i < hyp; i++ ) { bresPts[i*2] = 0; bresPts[(i*2) + 1] = 0; }
  int p = getBresenhamLine(mycenter.x(),mycenter.y(),x,y,bresPts);

  int _x = 0,_y = 0;
  for( i = 0; i < p; i++ )
  {
	 _x = bresPts[i * 2];
	 _y = bresPts[(i * 2) + 1];

     if(( _x >= _width ) || (_y >= _height))
     {
	delete [] bresPts; //104427 10-18-2005 MEM
        return basePoint(_x,_y);
     }

     if(*(_shapeArray + (_y * _width) + _x) == 0)
     {
	delete [] bresPts; //104427 10-18-2005 MEM
	return basePoint(_x,_y);
     }
  }


  // hit the end
  delete [] bresPts; //104427 10-18-2005 MEM
  return( basePoint(_x,_y) );

}



int
Constraints::getBresenhamLine(int x1, int y1, int x2, int y2, int result[])
{
        int x = 0, y = 0, deltax = 0, deltay = 0, s1 = 0, s2 = 0, tmp = 0, interchanged = 0, error = 0, i = 0;
        if((x1 == x2) && (y1 == y2))
        {
                result[0] = x1;
                result[1] = y1;
                return(1);
        }
        x = x1;
        y = y1;
        deltax = x2 - x1;
	if(deltax < 0 )
	{
		s1 = -1;
		deltax *= s1;
	}
	else s1 = 1;

        deltay = y2 - y1;
	if(deltay < 0)
	{
		s2 = -1;
		deltay *= s2;
	}
	else s2 = 1;

        if(deltay > deltax)
        {
                tmp = deltax;
                deltax = deltay;
                deltay = tmp;
                interchanged = TRUE;
        }
        else
        {
                interchanged = FALSE;
        }
        error = (2 * deltay) - deltax;
        for(i = 0;i <= deltax;i++)
        {
                result[i*2] = x;
                result[(i*2) + 1] = y;
                while(error >= 0)
                {
                        if(interchanged)
                                x += s1;
                        else
                                y += s2;
                        error -= 2 * deltax;
                }
                if(interchanged)
                        y += s2;
                else
                        x += s1;
                error += 2 * deltay;
        }
        return(deltax+1);
}

