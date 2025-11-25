h06790
s 00000/00000/00036
d D 1.3 95/06/22 16:43:20 kts 4 3
c Motif of basic functionality: still problems with canvas size
e
s 00009/00008/00027
d D 1.2 94/11/23 11:48:26 kts 3 1
c name and comment update
e
s 00000/00000/00000
d R 1.2 94/09/19 17:42:55 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 sports.h
e
s 00035/00000/00000
d D 1.1 94/09/19 17:42:54 kts 1 0
c CodeManager Uniquification: sports.h
c date and time created 94/09/19 17:42:54 by kts
e
u
U
f e 0
t
T
I 3
#pragma ident   "%W%    %E% SMI"

// Copyright 1991, 1994 Sun Microsystems, Inc.  All Rights Reserved

E 3
I 1
#ifndef V_SPORTS_H
#define V_SPORTS_H

//
D 3
// v_sports.H
E 3
//
D 3
// Header file for sports_car class for "highway".
E 3
I 3
// Header file for sports_car class for "Freeway".
E 3
//
D 3
// Written by Adam Finkelstein, summer 1991.
// Copyright 1991 by Sun Microsystems, Inc.
E 3
//

#include <stream.h>

#include "vehicle.h"

#define CLASS_SPORTS_CAR 2

D 3
class sports_car : public vehicle {
E 3
I 3
class Sports_car : public Vehicle {
E 3
 protected:
  
 public:
D 3
  sports_car (int = 0, int = 0, double = 0.0, double = 0.0);
E 3
I 3
  Sports_car (int = 0, int = 0, double = 0.0, double = 0.0);
E 3

D 3
  virtual char         *classname()       { return "sports car"; }
E 3
I 3
  virtual char         *classname()       { return "Sports car"; }
E 3
  virtual int           classnum()        { return CLASS_SPORTS_CAR; }
  virtual double        vehicle_length();
  virtual void          recalc_velocity();
D 3
  virtual double        optimal_dist(vehicle *in_front);
E 3
I 3
  virtual double        optimal_dist(Vehicle *in_front);
E 3
  virtual void          draw (Display *display, Drawable pix, GC gc, 
			      int x, int y, int direction_right, int scale, 
			      int xorg, int yorg, int selected);
};

#endif
E 1
