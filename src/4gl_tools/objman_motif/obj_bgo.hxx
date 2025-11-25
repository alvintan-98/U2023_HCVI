////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1993 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. // 
//                         All Rights Reserved.                                   //
//                                                                                // 
//    Trillium reserves all rights, title and interest with respect to copying,   //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                // 
////////////////////////////////////////////////////////////////////////////////////
#ifndef _obj_bgo_hxx_
#define _obj_bgo_hxx_

#define ICON_SIDE_SIZE 16
#define LEVEL_QUANTA   16

#define COLOR_TEXT    2
#define COLOR_BORDER  3
#define COLOR_RO      4
#define COLOR_SELECT  5
#define COLOR_ERROR   6
#define COLOR_CAD     7
#define COLOR_PAT     8 
#define COLOR_EXT     9
#define COLOR_BG     10

#define TF_TREE_FILE    0x01
#define TF_TREE_FOLDER  0x02

#define TF_TREE_NA             0x00
#define TF_TREE_FOLDER_NONE    0x01
#define TF_TREE_FOLDER_CLOSED  0x02
#define TF_TREE_FOLDER_OPENED  0x04


#include <bgo_frame.hxx>
       
// derived bgo, the "cell" in the tree
class tBgo : public bgo_frame
{
public :
  tBgo(COORD *system, Gcm *GCm); 
  ~tBgo() { };
  void display(int x_entry, int y_entry);   // display actual object
  void resetSafe();
};

                  
#endif
