////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2001


#ifndef TOOL_FRAMES_HXX
#define TOOL_FRAMES_HXX

#include <stdio.h>

#ifndef __stdlib_h
#include <stdlib.h>
#endif

#ifndef __string_h
#include <string.h>
#endif

#ifndef _strings_h
#include <strings.h>
#endif

#ifndef __math_h
#include <math.h>
#endif

#ifndef _Xm_h
#include <Xm/Xm.h>
#endif

#ifndef _XmText_h
#include <Xm/Text.h>
#endif

#ifndef  Spreadsheet_H
#include <spreadsheet.hxx>
#endif

#ifndef EV_TREE_HXX
#include <ev_tree.hxx>
#endif

#ifndef globalWid_H
#include "globalWid.hxx"
#endif

//#include <SaUi_Containers.hxx>
#include <pointer_base.hxx>
#include <spreadsheet.hxx>
#include <evm_multimenu.hxx>
#include "testserver.hxx"

#define VTREE_BORDER 13

#define NUM_STYLES             50
#define LEVEL_QUANTA           16
#define GROW_BY_SIZE           25
#define BS_LUT_CACHE_SIZE      55
#define TF_TREE_NA             0x00
#define TF_TREE_FILE           0x01
#define TF_TREE_FOLDER         0x02
#define TF_SELECT_NO           0x00
#define TF_SELECT_YES          0x01
#define TF_TREE_FOLDER_NADA    0x00
#define TF_TREE_FOLDER_NONE    0x01
#define TF_TREE_FOLDER_CLOSED  0x02
#define TF_TREE_FOLDER_OPENED  0x04
#define MAXX_STACK_EVENT       1000

#define NUM_ESTYLES            NUM_STYLES

// conversion functions
extern Pixel read_only_color;
extern Pixel selected_color;
extern Pixel name_to_pixel ( const char *name ); 
 
class widget_data 
{
private:
    char * name;
    char * type;
    char * label;
    char * title;
    
public:
    widget_data();
    ~widget_data();

    void SetName(const char * n);
    void SetType(const char * t);
    void SetLabel(const char *l);
    void SetTitle(const char *t);

    const char * GetName() {return name;}
    const char * GetType() {return type;}
    const char * GetLabel() {return label;}
    const char * GetTitle() {return title;}

    // caller must delete returned string
    char * FetchString();

    void report();
};

class TServerSheet : public SpreadsheetInterface 
{
protected:
    TestServer    *m_channel; 
    static void sheet_structure_handler ( Widget, XtPointer data, XEvent *event);

public : 
  TServerSheet( TestServer * schannel); 
  virtual ~TServerSheet(){};                   
  virtual  void UpdateDisplay(int pid, const char * app_name=NULL){pid; app_name;}

  virtual void DebugDump(){}
};

class wd_tree_node : public tree_node
{
public:
    wd_tree_node( char ntype, void* ndata );
    virtual ~wd_tree_node();
};

class BrowserTree : public tree_house
{
public:
    BrowserTree(){};
    ~BrowserTree();
    virtual void Zap();
    virtual tree_node *create_node ( char ntype, void* ndata ); // creates  a folder|file and tags it with data.
    virtual void report_node(tree_node *what);
    virtual void unreport(tree_node *what);
};

//  ####  #####   ####  #   #  ####  ####  ####   
//  #   # #    #  #  #  #   #  #     #     #   #  
//  ####  #####   #  #  #   #  ####  #     #   #  
//  #   # #    #  #  #  # # #     #  ####  ####  
//  #   # #    #  #  #  ## ##     #  #     #   #  
//  ####  #    #  ####  #   #  ####  ####  #   #
// This class Morphs the SpreadsheetInterface into a widget browser
class Browser : public TServerSheet 
{

protected:
  BrowserTree    *m_DataSource;          // data in tree form
  TServerSheet  *dependentSheet;

  evm_multimenu * m_popup_menu; 

  void browserInit( const char ** headings); 
  virtual int toggle_folder_state ( int row, int bgox, XEvent* event ); // select, open/close 
  void resync_size();
  evm_multimenu * createSheetMenu();
  void Expand();
  void Collapse();

  BrowserTree *getDataSource () {return m_DataSource; }
  int is_folder ( tree_node *target );
  int is_folder_open ( tree_node *target );
  int is_selected ( tree_node *target );
  char * get_xml_subject_string(int);
  char * get_perl_subject_string(int);

public : 
  Browser( Arg args[], Cardinal ac, Widget sheet, TestServer * schannel, 
           TServerSheet * childSheet=NULL); 
  ~Browser();                   
  void FillTree(BrowserTree *ds, char * the_str);
  void DebugDump();

  // spreadsheet overrides etc.
  void        FetchCellStyle ( int row, int col, SHStyleData *style );
  char        *FetchCellText ( int row, int col, Boolean useValue=False, Boolean isCellOp=False );
  Boolean     MouseEvent ( int row, int col, XEvent *event );
  void        DrawCell ( int row, int col );
  void        UpdateDisplay(int pid, const char *app_name);
  void        EntryCellChange(int row, int col);
  virtual void AdvanceSeekCell(int dir);
  virtual void ResetSeekPosition ();

  void PostBGMenu(int row, int col, XEvent *event );
  static void menu_1 ( Widget/* widget*/, XtPointer client_data, XmAnyCallbackStruct *  );

};

class ListNode 
{
private:
    char * str;

public:
    ListNode(char * src);
    ~ListNode();

    const char * FetchString() { return str;}
};


class ListBase : public pointer_base
{
private:
    ListNode * alloc_node( char * src );
    void dealloc_node( int at_index );

public:
    ListBase( int the_increment ): pointer_base(){set_grow_size(the_increment);}
    ListBase(){};
    ~ListBase();

    void Insert( char * src );

    void Insert(ListNode* node);
    void sort_list();

};

class SimpleList : public TServerSheet 
{

protected:
  ListBase * base;
  TServerSheet * dependentSheet;
  const char ** columnHeadings;

  void simpleListInit( const char ** headings); 
  void resync_size();
  char * get_minor_string(int);
  virtual void fill_base(char *){};
  virtual char * get_query_string(const char *){return NULL;}
  virtual char * get_alt_response_string(const char *){return NULL;}

public : 
  SimpleList( Arg args[], Cardinal ac, Widget sheet, TestServer * schannel, 
              const char * headings[], TServerSheet * childSheet=NULL); 
  ~SimpleList();                   
  
  // spreadsheet overrides .
  virtual void  FetchCellStyle ( int row, int col, SHStyleData *style );
  virtual char* FetchCellText ( int row, int col, Boolean useValue=False, Boolean isCellOp=False  );
  virtual void  EntryCellChange(int, int){};
};

class  MinorList : public SimpleList 
{

protected:
  void fill_base(char * xml_str);
  char * get_query_string(const char * command);
  char * get_alt_response_string(const char *command);
  char * get_xml_string(int row);

public : 
  MinorList( Arg args[], Cardinal ac, Widget sheet, TestServer * schannel, 
            const char * headings[], TServerSheet * childSheet=NULL );  
  ~MinorList(){};              

  // spreadsheet overrides
  void  EntryCellChange(int row, int);
  // tserver function overrides
  void  UpdateDisplay(int pid=0, const char * command=NULL);
};

class  ArgsList : public SimpleList 
{
private:
    TServerSheet *browserSheet;
    TServerSheet *commandSheet;

protected:
  
  void fill_base(char * xml_str);
  char * get_query_string(const char * command);
  char * get_alt_response_string(const char *command);
  char * get_xml_string(int row);

public : 
  ArgsList( Arg args[], Cardinal ac, Widget sheet, TestServer *schannel, 
            const char * headings[], TServerSheet*childSheet=NULL);  
  ~ArgsList(){};   

  // spreadsheet overrides
  void  EntryCellChange(int row, int);
  // tserver function overrides
  void  UpdateDisplay(int pid=0, const char * command=NULL);

  // ArgList specials
  void SetSubjectContainer(TServerSheet *bSheet){browserSheet = bSheet;}
  void SetCommandContainer(TServerSheet *cmdSheet){commandSheet = cmdSheet;}

};
#endif
