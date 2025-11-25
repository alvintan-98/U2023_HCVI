////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//       Confidential and Proprietary.  Copyright (C) 1993 by LTX/Trillium,       //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//  LTX/Trillium reserves all rights, title and interest with respect to copying, //
//  modification or the distribution of such software programs and associated     //
//  documentation.                                                                //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////

#ifndef _levels_frame_hxx_
#define _levels_frame_hxx_

#include <stdio.h>
#include <stdlib.h>

#ifndef _XtIntrinsic_h
#include <X11/Intrinsic.h>
#endif

#ifndef _matrix_frame_hxx_
#include <matrix_frame.hxx>
#endif

#ifndef SYMTAB_HXX
#endif

#ifndef LEVELS_HXX
#include <Levels.hxx>
#endif
#include <char_list.hxx>
#include <string.h>

#define LCOL_TITLE  -1
#define LCOL_DATA    0
#define LCOL_EMPTY   1
#define NO_OBJECT_COL -2

// hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
//#define QUICKSHMOO_MENU 5
//#define QUICKSHMOO_MENU_ENTRY 13

class levels_col_map
{
private:
  int object_cols;
  int map_cols;
  int *col_map;  // object column numbers  0-N, NO_OBJECT_COL
  int *col_type; // column type = LCOL_TITLE/LCOL_DATA/LCOL_EMPTY

public:
  levels_col_map();
  ~levels_col_map();
  void set_obj_cols ( int value ); // for autoconfig changes
  int get_obj_cols();  // for autoconfig changes
  int get_map_cols(); // how many in map data structure
  int get_map_used(); // how many are used, for SB scaling, etc.
  void set_map_entry ( int ui_col, int typec, int value ); // program map
  int get_map_entry ( int ui_col ); // for general usage
  int get_type_entry ( int ui_col ); // for general usage
  void resize_map ( int num ); // grow when necessary
  void zap_map();

  int real_to_ui(  int real_col ); // for general usage  85052 07-19-2005 MEM

  void DebugDump();

};


class levels_frame : public matrix_frame
{
protected :

   signed int transaction_count;
   Widget commandLine;      // id of command line widget
   Widget vScroll;          // id of vertical scrollbar widget
   Widget hScroll;          // id of horizontal scrollbar widget
   Widget dArea;            // id of drawing area widget
   Levels *levels_holder;   // pointer to current levels object
   //levels_col_map col_map;  // LTXun03769 new levels arrangement
   char_list *paste_col_strs;  // column copy-paste
   LevelsColumnType paste_col_type; // column copy-paste
   char* paste_cell_str; // cell cut-copy-paste

  public :

   levels_frame ( Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget cmd ); // constructor
   ~levels_frame();  // destructor
   void setLevels ( Levels *holder );
   Levels *getLevels ();
   void update_levels_frame();
   levels_col_map col_map;  // LTXun03769 new levels arrangement
   void simpleConnect();
   void setWindowExtents ( int width, int height, int update_on_shrink = True );
   Widget getVsb() { return vScroll; }
   Widget getHsb() { return hScroll; }
   Widget getDa()  { return dArea; }
   Widget getCmd() { return commandLine; }
   const char *get_levels_string( int row, int ui_col, enum ev_ExprDisplayMode);
   void set_levels_string( int row, int ui_col, const char *str);
   int getColumn(const char * column_string); // This returns the ui column for a given string.
                                        // -1 is returned if the string is not found. 6-28-00 peh
   bgo_frame* userCreateBgo();
   int get_identity_bit(int row, int ui_col);
   Expr *get_levels_expr(int ui_col, int row );
   int DragStart ( int xpos, int ypos, int modifier_key );
   void DropSiteUpdate ( int xpos, int ypos, int modifier_key  );

   void configure_object_matrix ();  // it is suspected the object has changed, re-layout the matrix
   void fix_num_cols();
   void delete_col ( int ui_col );
   void copy_col ( int ui_col );
   void paste_col( int ui_col );
   int insert_col ( int ui_col, LevelsColumnType typen ); // 85052 07-19-2005 MEM
   void layoutMatrix();  // remove column -1
   int check_paste( int ui_col );
   void paste_real( int real_col );
   void dnd_copy_col ( int from_col, int to_col );
   void dnd_move_col ( int from_col, int to_col );

   int selectNextCell( int do_update=True );  // performs function to move the selected cell 9-9-93 VG, 7-27-01 peh
   static void command_exec( Widget cmd_text, XtPointer client, XmAnyCallbackStruct * );
   int col_traverse_check( int wanted_cell ); // check to see if the next traversed cell is good,
                                             // otherwise return a better one
   int row_traverse_check( int wanted_cell );
   void sent_to_cmdline ( const char *string );

   void do_copy(); // x copy buffer
   void do_paste(); // x copy buffer

   void updateAlwaysExecExpr();// 156720 5/12/2015 MEM 

   // find support, LTXun24511, 11-14-02 VG
   int FindString ( char *string, int csen, int dir, Boolean useValue );
   void ResetSeekPosition ();
   void AdvanceSeekCell(int dir); // LTXun21745 03-04-03 MEM
};

#endif

