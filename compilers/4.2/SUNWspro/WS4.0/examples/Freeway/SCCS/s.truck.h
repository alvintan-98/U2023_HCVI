h62960
s 00000/00000/00035
d D 1.3 95/06/22 16:43:20 kts 4 3
c Motif of basic functionality: still problems with canvas size
e
s 00009/00009/00026
d D 1.2 94/11/23 11:48:26 kts 3 1
c name and comment update
e
s 00000/00000/00000
d R 1.2 94/09/19 17:42:56 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 truck.h
e
s 00035/00000/00000
d D 1.1 94/09/19 17:42:55 kts 1 0
c date and time created 94/09/19 17:42:55 by kts
e
u
U
f e 0
t
T
I 3
#pragma ident   "%W%    %E% SMI"

// Copyright 1994 Sun Microsystems, Inc.  All Rights Reserved

E 3
I 1
#ifndef V_TRUCK_H
#define V_TRUCK_H

//
D 3
// v_truck.H
E 3
I 3
// Header file for truck class for "Freeway".
E 3
//
D 3
// Header file for truck class for "highway".
E 3
//
D 3
// Written by Adam Finkelstein, summer 1991.
// Copyright 1991 by Sun Microsystems, Inc.
//
E 3

#include <stream.h>

#include "vehicle.h"

#define CLASS_TRUCK 1

D 3
class truck : public vehicle {
E 3
I 3
class Truck : public Vehicle {
E 3
 protected:
  
 public:
D 3
  truck (int = 0, int = 0, double = 0.0, double = 0.0);
E 3
I 3
  Truck (int = 0, int = 0, double = 0.0, double = 0.0);
E 3

D 3
  virtual char         *classname()       { return "truck"; }
E 3
I 3
  virtual char         *classname()       { return "Truck"; }
E 3
  virtual int           classnum()        { return CLASS_TRUCK; }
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
