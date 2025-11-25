////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1994 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#ifndef _WBGO_hxx_
#define _WBGO_hxx_

#define WAFERMAP_DIE      2001
#define IS_PASS              0
#define IS_FAIL              1 
#define IS_UNTESTED          2
#define IS_INPROGRESS        3

#define DIFF_NOT_DIE         0
#define DIFF_DIE_SAME        1
#define DIFF_DIE_CHANGED     2

#define DISPLAY_TEST_RESULTS 0
#define DISPLAY_TEST_SOFTBIN 1
#define DISPLAY_TEST_HARDBIN 2
#define DISPLAY_TEST_SERIALN 3
#define DISPLAY_TEST_SITE    4
#define DISPLAY_TEST_UNKNOWN 5

#define BIN_COLOR            BGO_I13  
#define TEXT_COLOR           BGO_19
#define BORDER_COLOR         BGO_20
#define RO_COLOR             BGO_21
#define SELECT_COLOR         BGO_22
#define ERROR_COLOR          BGO_23

#include <bgo_base.hxx>
 
class virtual_wp;

class wafer_bgo : public Bgo
{        
protected :
  
  int text_color;    // bgo creation characteristics
  int border_color;  
  // int result_state;  // cache waferpoint info
  // int wafer_x;       // cache waferpoint info
  // int wafer_y;       // cache waferpoint info
  // int serial_num;    // cache waferpoint info
  // int result_color;  // what it will be...
  virtual_wp *vwp;
  
public : 
  
  wafer_bgo( COORD *system, Gcm *GCm ); 
  void set_vwp ( virtual_wp * );
  virtual_wp *get_vwp();
  void display ( int x_entry, int y_entry ); // display actual object 
  int lookup_wafer ( int x_coord, int y_coord );
  int get_wafer_x();
  int get_wafer_y();
  
  // int diff_die ( int x_coord, int y_coord, int ser_num, int result );
  //  void set_result ( int color_index, char *text ); // die background color
  //  void enter_die ( int x_coord, int y_coord, int ser_num, int result );
};



                              
#endif
