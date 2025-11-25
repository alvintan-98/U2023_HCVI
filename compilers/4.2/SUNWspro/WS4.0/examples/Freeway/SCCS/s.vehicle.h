h08358
s 00002/00002/00087
d D 1.6 95/07/13 11:30:33 kts 8 7
c type patch-up for use of VState enum
e
s 00000/00000/00089
d D 1.5 95/07/12 19:43:42 kts 7 5
i 6
c Merged changes between child workspace "/home/kts/hbird/MFreeway" and
c  parent workspace "/net/tribbles91/export/home5/kts/hbird/Freeway".
c 
e
s 00000/00001/00087
d D 1.2.1.1 95/06/22 16:43:25 kts 6 3
c Motif of basic functionality: still problems with canvas size
e
s 00003/00003/00087
d D 1.4 95/02/05 17:16:03 kts 5 4
c Change to enum types to get symbolic values in debugging.
e
s 00011/00009/00079
d D 1.3 95/01/28 17:52:49 kts 4 3
c Change #defines to enum constants to assist debugging
e
s 00013/00014/00075
d D 1.2 94/11/23 11:48:27 kts 3 1
c name and comment update
e
s 00000/00000/00000
d R 1.2 94/09/19 17:42:57 Codemgr 2 1
c SunPro Code Manager data about conflicts, renames, etc...
c Name history : 1 0 vehicle.h
e
s 00089/00000/00000
d D 1.1 94/09/19 17:42:56 kts 1 0
c date and time created 94/09/19 17:42:56 by kts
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
#ifndef VEHICLE_H
#define VEHICLE_H

//
D 3
// vehicle.H
E 3
I 3
// Header file for vehicle class for "Freeway".
E 3
//
D 3
// Header file for vehicle class for "highway".
//
// Written by Adam Finkelstein, summer 1991.
// Copyright 1991 by Sun Microsystems, Inc.
//
E 3

#include <stream.h>

#include <X11/Xlib.h>

#define CLASS_VEHICLE 0

D 4
#define VSTATE_MAINTAIN     0 // I'm maintaining speed.
#define VSTATE_ACCELERATE   1 // I'm accelerating.
#define VSTATE_COAST        2 // I'm coasting down to a lower speed.
#define VSTATE_BRAKE        3 // I'm braking.
#define VSTATE_CRASH        4 // I have crashed into the car in front of me.
#define VSTATE_MAX_SPEED    5 // I've topped out at maximum speed for this car.
#define VSTATE_CHANGE_LANE  6 // I'm switching lanes.
#define VSTATE_CHANGE_LEFT  7 // I'm switching lanes to the left.
#define VSTATE_CHANGE_RIGHT 8 // I'm switching lanes to the right.
E 4
I 4
D 5
enum {
E 5
I 5
enum VState {
E 5
	VSTATE_MAINTAIN = 0,	// I'm maintaining speed.
	VSTATE_ACCELERATE,	// I'm accelerating.
	VSTATE_COAST,		// I'm coasting down to a lower speed.
	VSTATE_BRAKE,		// I'm braking.
	VSTATE_CRASH,		// I have crashed into the car in front of me.
	VSTATE_MAX_SPEED,	// I've topped out at maximum speed for this car.
	VSTATE_CHANGE_LANE,	// I'm switching lanes.
	VSTATE_CHANGE_LEFT,	// I'm switching lanes to the left.
	VSTATE_CHANGE_RIGHT	// I'm switching lanes to the right.
};
E 4


D 3
class vehicle {
E 3
I 3
class Vehicle {
E 3
 protected:
  int     classID;
  int     name_int;
  double  position;
  double  velocity;
  int     max_speed;         // top speed of this vehicle
D 5
  int     state;	     // one of the VSTATE_ values above
E 5
I 5
  VState  state;	     // one of the VSTATE_ values above
E 5
  int     xlocation;	     // location on screen relative to window (x)
  int     ylocation;	     // location on screen relative to window (y)
  int     lane_num;	     // number of the lane in which I'm driving
  int     change_state;	     // how far through a lane change I've progressed
  int     restrict_change;   // counter restricts making lane changes too often
  int     absent_mindedness; // how long it's been since I updated my state
  
 public:
D 3
  vehicle (int = 0, int = 0, double = 0.0, double = 0.0);
E 3
I 3
  Vehicle (int = 0, int = 0, double = 0.0, double = 0.0);
E 3

  int     name()            { return name_int; }
D 8
  int     vstate()          { return state; }
D 5
  int     vstate(int s)     { return state    = s; }
E 5
I 5
  int     vstate(VState s)  { return state    = s; }
E 8
I 8
  VState  vstate()          { return state; }
  VState  vstate(VState s)  { return state = s; }
E 8
E 5
  int     lane()            { return lane_num; }
  int     lane(int l)       { return lane_num = l; }
  double  pos()             { return position; }
  double  pos(double p)     { return position = p; }
  double  rear_pos()        { return position - vehicle_length(); }
  double  vel()             { return velocity; }
  double  vel(double v)     { return velocity = v; }
  int     xloc()            { return xlocation; }
  int     xloc(int x)       { return xlocation = x; }
  int     yloc()            { return ylocation; }
  int     yloc(int y)       { return ylocation = y; }
  int     top_speed()       { return max_speed; }
  int     top_speed(int s)  { return max_speed = s; }
  int     lane_change()     { return change_state; }
  int     lane_change(int s){ return change_state = s; }
  
  virtual char         *classname()       { return "vehicle"; }
  virtual int           classnum()        { return CLASS_VEHICLE; }
D 3
  virtual void          recalc (vehicle *in_front, const int limit, 
E 3
I 3
  virtual void          recalc (Vehicle *in_front, const int limit, 
E 3
				void *neighbors);
  virtual void          recalc_pos();
D 3
  virtual void          recalc_state (vehicle *in_front, const int limit);
  virtual void          check_lane_change(vehicle *in_front, void *neighbors);
E 3
I 3
  virtual void          recalc_state (Vehicle *in_front, const int limit);
  virtual void          check_lane_change(Vehicle *in_front, void *neighbors);
E 3
  virtual void          recalc_velocity();
  virtual int           limit_speed(int limit);
  virtual double        vehicle_length();
D 3
  virtual double        optimal_dist(vehicle *in_front);
E 3
I 3
  virtual double        optimal_dist(Vehicle *in_front);
E 3
D 6
  virtual void          sound(int state);
E 6
  virtual void          draw (Display *display, Drawable pix, GC gc, 
			      int x, int y, int direction_right, int scale, 
			      int xorg, int yorg, int selected);
  friend  void          draw_selection(Display *dpy, Drawable pix, GC gc, 
				       int x, int y, int width, 
				       int height, int scale);
D 3
  friend  ostream&      operator<< (ostream&, const vehicle&); 
  friend  istream&      operator>> (istream&,       vehicle&); 
E 3
I 3
  friend  ostream&      operator<< (ostream&, const Vehicle&); 
  friend  istream&      operator>> (istream&,       Vehicle&); 
E 3
};

#endif
E 1
