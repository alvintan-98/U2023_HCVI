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
//
// Author:      Val Greene (VG)
// Module:      tool_frames.cxx
// Created:     6 6, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as Mylene maintains it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// This file contains the callback handling code for the Digital Tool.
///////////////////////////////////////////////////////////////////////////////
//#define  TESTING_OBJ 1

// IMPORT -- STANDARD LIBRARIES ***********************************************

// X Includes

// C Includes
// Envision Includes


// IMPORT -- LOCAL LIBRARIES **************************************************

// Local Tool includes
#ifndef TOOL_FRAMES_HXX
#include "tool_frames.hxx"
#endif
#include "tool_globals.hxx"
#ifndef UTL_SERMAP_H
#endif
#include <mtplib/mtp_client.hxx>
#include <Xm/DialogS.h>
#include <Xm/MessageB.h>
#include <stdlib.h>

// CONSTANT DECLARATION *******************************************************

#define MAX_EV_OBJECTS 32000
#define SS_CELLS 27
#define TREE_BORDER 10
#define VTREE_BORDER 13
#define FONT_WIDTH 7

// High Power Constants

  #define CAP_PER_BULK_CAP 0
  #define ESR_PER_BULK_CAP 1
  #define NUM_BULK_CAP 2
  #define SUPPLY_TYPE 3
  #define HIPE_SELECTOR 4
  #define SETUP_NAME 0
  #define INTERGRATOR_TIME_CONSTANT 2
  #define BULK_CAP_TIME_CONSTANT 1
  #define GAIN 3
  #define NUM_SUPPLY_TYPES 1


enum UiPinDisplay
{
    upd_none,
    upd_pin,
    upd_group,
    upd_bus
};

// MODULE DATA STRUCTURES DECLARATIONS ****************************************

// GLOBAL DECLARATIONS ********************************************************
Widget PinFinder = NULL;
Widget pintype_finder = NULL, setup_finder = NULL, pinname_finder = NULL;
Expr *PinFinderExpr = NULL;
int CreateSerMapType = 0;
UndoList SharedUndoList;
extern Gcm *gcm;
extern Pixmap graphics_pix; // cell bitmaps 07-21-03 MEM
extern Pixmap pin_groups_pix;
extern Pixmap adapter_board_pix;
extern Pixmap pin_pix;
extern Pixmap calibration_pix;
extern Pixmap instanceMap_pix;
extern Pixmap sermap_pix;
extern Pixmap sermap_site_pix;
extern Pixmap sermap_pin_pix;
extern Pixmap connections_pix;
extern Pixmap setup_pix;
extern PingroupsPage *PingroupsFrame;
extern SiteSerMapPage *SiteSerMapFrame;
extern RefSerMapPage *RefSerMapFrame;
extern PinSiteSerMapPage *PinSiteSerMapFrame;
extern PinSerMapPage *PinSerMapFrame;
extern SiteUserExprPage *SiteUserExprFrame;
extern PinUserExprPage *PinUserExprFrame;

// MODULE DECLARATIONS ********************************************************
const char **direction_choices = NULL;

const char **type_choices = NULL;

// PROTOTYPES *****************************************************************
extern void DoubleClickExplorer ( graybox *selected, graybox *sparen, bool examineObject ) ;
extern void SetToggle( Widget w, boolean bSet);
extern boolean GetToggle( Widget w);
char * getUniqueName(ev_type type);
void set_the_active_object ( graybox_type gb_objtype, void *obj_pointer, const char *obj_name );
void StoreTextIsVisible ( Widget thisSheet ); // in enVisionInit.cxx
void SetBusyCursor ( Widget, int ); // in enVisionInit.cxx
extern void set_watch_cursor( Window, const char * str );
extern void reset_tool_cursor( Window, const char * str );
extern void UpdateToolbars();
extern void UpdateUI_cb( Widget , XtPointer , XtPointer clientEvent);
extern void edit_copy( Widget, XtPointer, XtPointer );
extern void edit_cut( Widget, XtPointer, XtPointer );
extern void edit_paste( Widget, XtPointer, XtPointer );

extern void edit_deep_copy( Widget, XtPointer, XtPointer );
extern void edit_deep_cut( Widget, XtPointer, XtPointer );
extern void edit_deep_paste( Widget, XtPointer, XtPointer );

extern void RefreshTool();
extern Boolean CreateAB( const char *new_name );
extern void Comment_cb(Widget, XtPointer, XtPointer);
void manage_pinnameWizard();
void manage_ppidWizard();
void manage_sheettschDialog(); // LTXtr12690 in LTXtr12692, 9-16-97 VG
void manage_newpinsDialog();
extern void deleteObjectCB( Widget, XtPointer, XtPointer );
extern void resetObjectCB( Widget, XtPointer, XtPointer );
extern void deleteCellRowCB( Widget, XtPointer, XtPointer );
Boolean NodeMatch(tree_node *tn_a, tree_node *tn_b);
void AlertStatus ( const char* string ); //86643 5/12/2004 VG
void SetSerDesToggle(bool is_hsio); // Boolean is_hsio, int tmpDebugWhereCalledFrom );
extern Boolean CreateSerMap ( const char *new_name, Loadboard *lb, EV_String &updateName );
extern int *ConvertStringToIntArray(const char *text, int &size);
extern std::string ConvertIntArrayToString(IntArray *val);
extern void Rename_cb(Widget, XtPointer, XtPointer);
extern void ChangeSerMapTypeOK_cb( Widget, XtPointer , XtPointer ) ;
extern void deleteSerMapCB( Widget, XtPointer, XtPointer );

///
/// sorting controls
///

#define SORT_NOT    0  // unknown, once youre sorting, youre doomed to forever sort.
#define SORT_NATIVE 1  // a column specific native sort.
#define SORT_STRING 2  // simp strcmp
#define SORT_TOMMIE 3  // a special sort which does alphanumerics better

int sorting_mode = SORT_NATIVE; // channels as per spr.1339, if == 1, do alphasort(old mode) 6-8-94 VG
static int sorting_site = 1;  // if not set always sort by using site 1, 02-11-98 JT
static int sort_reverse = 0; // 0 = little to big, 1 = big to little
int deletedRow = -1;

///
/// sorting functions
///

extern "C" {
    static int sort_treenodes_asc_alpha( const void *tx1, const void *tx2 )
    {
        sort_node *t1 = (sort_node *)tx1;
        sort_node *t2 = (sort_node *)tx2;
        tree_node *tree1 = (tree_node*)t1->get_t();
        tree_node *tree2 = (tree_node*)t2->get_t();
        if ( tree1->get_type() != TF_TREE_FOLDER )
        {
            return -1;
        }
        else if ( tree2->get_type() !=TF_TREE_FOLDER )
        {
            return 1;
        }
        graybox *gb1 = (graybox *)t1->get_d();
        graybox *gb2 = (graybox *)t2->get_d();
        if ( gb1 == NULL ) return -1;
        if ( gb2 == NULL ) return  1;
        datablob *db1 = gb1->GetObject();
        datablob *db2 = gb2->GetObject();
        if ( db1 == NULL ) return -1;
        if ( db2 == NULL ) return  1;
        if ( db1->get_namm() == NULL ) return -1;
        if ( db2->get_namm() == NULL ) return  1;
        return strcmp ( db1->get_namm(), db2->get_namm() );
    }
    static int sort_treenodes_des_alpha( const void *tx1, const void *tx2 )
    {
        sort_node *t1 = (sort_node *)tx1;
        sort_node *t2 = (sort_node *)tx2;
        tree_node *tree1 = (tree_node*)t1->get_t();
        tree_node *tree2 = (tree_node*)t2->get_t();
        if ( tree1->get_type() != TF_TREE_FOLDER )
        {
            return -1;
        }
        else if ( tree2->get_type() !=TF_TREE_FOLDER )
        {
            return 1;
        }
        graybox *gb1 = (graybox *)t1->get_d();
        graybox *gb2 = (graybox *)t2->get_d();
        if ( gb1 == NULL ) return  1;
        if ( gb2 == NULL ) return -1;
        datablob *db1 = gb1->GetObject();
        datablob *db2 = gb2->GetObject();
        if ( db1 == NULL ) return  1;
        if ( db2 == NULL ) return -1;
        if ( db1->get_namm() == NULL ) return  1;
        if ( db2->get_namm() == NULL ) return -1;
        return strcmp ( db2->get_namm(), db1->get_namm() );
    }

    static int sort_treenodes_none( const void *, const void * )
    {
        // dont do a sort
        return -1;
    }
}

// for pintype names in the pin spreadsheet
int pintype_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    cell_map *gb1 = *(cell_map**) n1;
    cell_map *gb2 = *(cell_map**) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    PackagePin *b1 = gb1->get_ppin();
    PackagePin *b2 = gb2->get_ppin();
    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;
    if ( b1 )
        s1 = b1->GetPinType();
    if ( b2 )
        s2 = b2->GetPinType();
    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;     // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;   // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;    //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

// for pin comments in the pin spreadsheet
int comm_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    cell_map *gb1 = *(cell_map**) n1;
    cell_map *gb2 = *(cell_map**) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    PackagePin *b1 = gb1->get_ppin();
    PackagePin *b2 = gb2->get_ppin();
    SharedMemory::lock shmLock;
    // 102889 09-26-2005 MEM -begin
  //  EVO_Pin *p1 = b1->GetPinPtr();
  //  EVO_Pin *p2 = b2->GetPinPtr();
    const char *s1 = NULL;
    if (b1)
    {
        s1 = b1->GetComment();//NULL;
    }
    const char *s2 = NULL;
    if (b2)
    {
        s2 = b2->GetComment();//NULL;
    }
//     if ( p1 != NULL )
//         s1 = (char*)b1->GetComment();
//     if ( p2 != NULL )
//         s2 = (char*)b2->GetComment();
    // 102889 09-26-2005 MEM -end
    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;     // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;   // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;    //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}


int res_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    cell_map *gb1 = *(cell_map**) n1;
    cell_map *gb2 = *(cell_map**) n2;
    SharedMemory::lock shmLock;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    PackagePin *pk1 = gb1->get_ppin();
    PackagePin *pk2 = gb2->get_ppin();
    if ( pk1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( pk2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;   // appear at the bottom
    Connection *con1 = pk1->GetConnection(0); // NOTE :: only sort by 1st connections data
    Connection *con2 = pk2->GetConnection(0); // NOTE :: only sort by 1st connections data
    if ( con1 == NULL &&con2 == NULL ) return 0;
    if ( con1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( con2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;     // empty and NULL strings get
    return( (*iSort_reverse)==0 ? con1->GetResource() - con2->GetResource()
            :  con2->GetResource() - con1->GetResource() );
}

/******************************************************************/
/* This routine simply finds the 1st digit of a number at the     */
/* end of a string, like : ValBoy123 and inserts 0's to make the  */
/* number have MAXDIG digits, so ValBoy123 becomes ValBoy00123 if */
/* MAXDIG is defined as 5.                                        */

#define MAXDIG 5  /* This is the Maximum number of digits for sort*/
void AddZerosBeforeNumber(char *s)
{
    int len = 0,ix = 0,jx = 0,dig = 0;
    char *left = NULL, *num = NULL;
    left = (char *)malloc(strlen(s)+MAXDIG+1);
    if ( left == NULL )
    {
        fprintf(stderr,"Malloc failed !! out of memory\n");
        return;
    }
    num = (char *)malloc(strlen(s)+MAXDIG+1);
    if ( num == NULL )
    {
        free(left);
        fprintf(stderr,"Malloc failed !! out of memory\n");
        return;
    }
    len=strlen(s);
    ix=len-1;
    while ( (ix>=0) && (s[ix]>='0') && (s[ix]<='9') )
    {
        ix = ix-1;
    }
    ix = ix+1; /* ix points to the 1st digit of number on end of string */
    dig=len-ix; /* number of digits in number */

    //7-30-02 VG allow this condition // if (ix == 0) { return;} /* no change if string is all digits */
    if ( dig >=MAXDIG )
    {
        free(left);
        free(num);
        return;
    } /*only change string if number of digits>MAX*/
    if ( dig == 0 )
    {
        free(left);
        free(num);
        return;
    } /*no digits on end of string, no change*/
    strcpy(num,&s[ix]);
    s[ix]='\0';
    strcpy(left,s);  /* rebuild the new string */
    for ( jx=0; jx < (MAXDIG-dig); jx++ )
    {
        strcat(left,"0");
    }
    strcat(left,num);
    strcpy(s,left);   /* s should have room because it was expanded before */
    if ( left )
    {
        free(left); left = NULL;
    } /* free up this leak */
    if ( num )
    {
        free(num); num = NULL;
    }
    return;
}

int name_sort (const void *n1, const void *n2, void* sort)
{
    int* compare_params[2];
    int* iSort_reverse = &((int*)sort)[0];
    int* iSorting_mode = &((int*)sort)[1];

    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;   // appear at the bottom
    cell_map *gb1 = *(cell_map**) n1;
    cell_map *gb2 = *(cell_map**) n2;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;   // appear at the bottom
    PackagePin *b1 = gb1->get_ppin();
    PackagePin *b2 = gb2->get_ppin();
    if ( b1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( b2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;   // appear at the bottom

    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;

    if ( (*iSorting_mode) == SORT_NATIVE )
    { // i.e. loadboard order
        if ( b1 == NULL && b2 == NULL ) return 0;
        if ( b1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
        if ( b2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;     // empty and NULL strings get
        return((*iSort_reverse)==0 ? b1->GetIndex() - b2->GetIndex()
               : b2->GetIndex() - b1->GetIndex() );
    }

    if ( b1 != NULL )
        if ( b1->GetPinName() != NULL ) s1 = b1->GetPinName();
    if ( b2 != NULL )
        if ( b2->GetPinName() != NULL ) s2 = b2->GetPinName();

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;     // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;   // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;    //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;

    if ( (*iSorting_mode) == SORT_STRING )
    { // simp alpha
        return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }

    if ( (*iSorting_mode) == SORT_TOMMIE )
    {  // sophisticated alpha
        /* These lines need added in place of the returns */
        char *Ls1 = NULL;  /* Local copies of strings */
        char *Ls2 = NULL;
        char pcns[10];
        /* Now check that s1 and s2 have strlen > 0 */
        int Len_s1 = strlen(s1);
        int Len_s2 = strlen(s2);
        if ( Len_s1==0 ) return(-1); /* don't crash if no length */
        if ( Len_s2==0 ) return(1);
        /* make local copies of the strings with pad  */
        /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
        if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
            strcpy(Ls1,s1);
        }
        else
        {
            fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
        if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
            strcpy(Ls2,s2);
        }
        else
        {
            fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
        /* The malloc errors above should be handled better  */

        /* change the strings, add enough 0s to make the number MAXDIG long*/
        AddZerosBeforeNumber(Ls1);
        //add on connection number string too.
        sprintf ( pcns, "%d", gb1->get_con() );
        strcat ( Ls1, pcns );
        AddZerosBeforeNumber(Ls2);
        //add on connection number string too.
        sprintf ( pcns, "%d", gb2->get_con() );
        strcat ( Ls2, pcns );

        int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
        /* do standard strcmp on local strings */
        if ( Ls1 )
        {
            free(Ls1); Ls1 = NULL;
        } /* Free these babies */
        if ( Ls2 )
        {
            free(Ls2); Ls2 = NULL;
        }
        return(return_int); /* return standard strcmp on local strings */
    }
    return((int)0);
}

int ppid_sort (const void *n1, const void *n2, void* sort)
{
    SharedMemory::lock shmLock;

    int* compare_params[2];
    int* iSort_reverse = &((int*)sort)[0];
    int* iSorting_mode = &((int*)sort)[1];

    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;   // appear at the bottom
    cell_map *gb1 = *(cell_map**) n1;
    cell_map *gb2 = *(cell_map**) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    PackagePin *b1 = gb1->get_ppin();
    PackagePin *b2 = gb2->get_ppin();
    const char *s1 = NULL;
    const char *s2 = NULL;
    if ( b1 )
        if ( b1->GetPPID() != NULL ) s1 = b1->GetPPID();
    if ( b2 )
        if ( b2->GetPPID() != NULL ) s2 = b2->GetPPID();

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL )  return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL )  return (*iSort_reverse)==0 ? -1 : 1;     // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;   // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;    //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;

    if ( (*iSorting_mode) == SORT_NATIVE )
    { // SORT_INTEGER ) // do numeric sort
        int i1 = 0, i2 = 0;
        i1 = atoi(s1 );
        i2 = atoi( s2 );
        return( (*iSort_reverse)==0 ? i1 - i2 :i2 - i1 );
    }

    // do alpa-numeric sorts

    if ( (*iSorting_mode) == SORT_STRING )
    {
        return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
    }

    if ( (*iSorting_mode) == SORT_TOMMIE )
    {
        /* These lines need added in place of the returns */
        char *Ls1 = NULL;  /* Local copies of strings */
        char *Ls2 = NULL;
        /* Now check that s1 and s2 have strlen > 0 */
        int Len_s1 = strlen(s1);
        int Len_s2 = strlen(s2);
        if ( Len_s1==0 ) return(-1); /* don't crash if no length */
        if ( Len_s2==0 ) return(1);
        /* make local copies of the strings with pad  */
        /* We will add a pad of MAXDIG characters to the length of s1 & s2   */
        if ( Ls1 = (char *)malloc(Len_s1+MAXDIG+1) )
        {
            strcpy(Ls1,s1);
        }
        else
        {
            fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
        if ( Ls2 = (char *)malloc(Len_s2+MAXDIG+1) )
        {
            strcpy(Ls2,s2);
        }
        else
        {
            fprintf(stderr,"Malloc failed !! out of memory\n"); return(0);
        }
        /* The malloc errors above should be handled better  */

        /* change the strings , add enough 0s to make the number MAXDIG long*/
        AddZerosBeforeNumber(Ls1);
        AddZerosBeforeNumber(Ls2);

        int return_int = (*iSort_reverse)==0 ? strcmp(Ls1,Ls2) : strcmp(Ls2,Ls1);
        /* do standard strcmp on local strings */
        if ( Ls1 )
        {
            free(Ls1); Ls1 = NULL;
        } /* Free these babies */
        if ( Ls2 )
        {
            free(Ls2); Ls2 = NULL;
        }
        return(return_int); /* return standard strcmp on local strings */
    }
    return((int)0);
}

// for pin instruments in the pin spreadsheet
int instr_sort (const void *n1, const void *n2, void* sort)
{
    int& iSort_reverse = *((int*)sort);

	if ( n1 == NULL && n2 == NULL ) return 0;
	if ( n1 == NULL ) return iSort_reverse==0 ? 1 : -1;   // This stuff makes the empties
	if ( n2 == NULL ) return iSort_reverse==0 ? -1 : 1;  // appear at the bottom

	cell_map *gb1 = *(cell_map**) n1;
	cell_map *gb2 = *(cell_map**) n2;
	if ( gb1 == NULL && gb2 == NULL ) return 0;
	if ( gb1 == NULL ) return iSort_reverse==0 ? 1 : -1;   // This stuff makes the empties
	if ( gb2 == NULL ) return iSort_reverse==0 ? -1 : 1;  // appear at the bottom

	PackagePin *pk1 = gb1->get_ppin();
	PackagePin *pk2 = gb2->get_ppin();
	if ( pk1 == NULL ) return iSort_reverse==0 ? 1 : -1;   // This stuff makes the empties
	if ( pk2 == NULL ) return iSort_reverse==0 ? -1 : 1;   // appear at the bottom

	string s1;
	string s2;
	SharedMemory::lock shmLock;

	if ( gb1 != NULL )
	{
		Connection *con1 = pk1->GetConnection(0);
		if ( con1 )
			 s1 = con1->GetInstrumentNames( );
	}
	if ( gb2 != NULL )
	{
		Connection *con2 = pk2->GetConnection(0);
		if ( con2 )
			s2 = con2->GetInstrumentNames();
	}
	if (s1.empty()) return iSort_reverse==0 ? 1 : -1;
	if (s2.empty()) return iSort_reverse==0 ? -1 : 1;

	return iSort_reverse==0 ? s1.compare(s2) : s2.compare(s1);
}

int tsch_sort (const void *n1, const void *n2, void* sort)
{
    int& iSort_reverse = ((int*)sort)[0];
    int& iSorting_site = ((int*)sort)[1];

    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return iSort_reverse==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return iSort_reverse==0 ? -1 : 1;  // appear at the bottom

	cell_map *gb1 = *(cell_map**) n1;
    cell_map *gb2 = *(cell_map**) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return iSort_reverse==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return iSort_reverse==0 ? -1 : 1;  // appear at the bottom

	PackagePin *pk1 = gb1->get_ppin();
    PackagePin *pk2 = gb2->get_ppin();
    if ( pk1 == NULL ) return iSort_reverse==0 ? 1 : -1;   // This stuff makes the empties
    if ( pk2 == NULL ) return iSort_reverse==0 ? -1 : 1;   // appear at the bottom

    const char *s1 = NULL;
    const char *s2 = NULL;

    SharedMemory::lock shmLock;

    if ( gb1 != NULL )
    {
		Connection *con1 = pk1->GetConnection(0);
        if ( con1 )
            if ( con1->GetAsciiTCStr( iSorting_site ) != NULL )
                s1 = (char*)con1->GetAsciiTCStr( iSorting_site );
    }
    if ( gb2 != NULL )
    {
		Connection *con2 = pk2->GetConnection(0);
        if ( con2 )
            if ( con2->GetAsciiTCStr( iSorting_site ) != NULL )
                s2 = con2->GetAsciiTCStr( iSorting_site );
    }
    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL )  return iSort_reverse==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL )  return iSort_reverse==0 ? -1 : 1;     // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;   // put at the bottom of the list
    if ( s1[0] == '\0' ) return iSort_reverse==0 ? 1 : -1;    //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return iSort_reverse==0 ? -1 : 1;

	string ls1(s1);
	string ls2(s2);

	size_t dot1 = ls1.find ('.');
	size_t dot2 = ls2.find ('.');

	int compSlot=0;

	if (dot1 != string::npos || dot2 != string::npos)
	{
		if ( dot1 != string::npos && dot2 != string::npos)
		{
			string slot_1 = ls1.substr(4, dot1-4);
			string slot_2 = ls2.substr(4, dot2-4);

			if(slot_1.size() == slot_2.size())
			{
				compSlot = iSort_reverse==0 ? slot_1.compare(slot_2) : slot_2.compare(slot_1);
				if (compSlot)
					return compSlot;
			}
			else
				return iSort_reverse==0 ? slot_1.size() - slot_2.size() : slot_2.size() - slot_1.size();

			ls1 = ls1.substr(dot1+1);
			ls2 = ls2.substr(dot2+1);
		}
		else if (dot1 == string::npos )
			return iSort_reverse==0 ? -1 : 1;
		else // if (dot2 == string::npos )
			return iSort_reverse==0 ?  1 : -1;
	}

	size_t underscore11 = ls1.find ('_');
	string pref1 = ls1.substr(0, underscore11);

	size_t underscore21 = ls2.find ('_');
	string pref2 = ls2.substr(0, underscore21);

	if (underscore11 == string::npos || underscore21 == string::npos)
	{
		return iSort_reverse==0 ? pref1.compare(pref2) : pref2.compare(pref1);
	}

	size_t underscore12 = ls1.find ('_', underscore11+1);
	ls1 = underscore12 != string::npos
		? ls1.substr(underscore11+1, underscore12 - underscore11)
		: ls1.substr(underscore11+1);

	size_t underscore22 = ls2.find ('_', underscore21+1);
	ls2 = underscore22 != string::npos
		? ls2.substr(underscore21+1, underscore22 - underscore21)
		: ls2.substr(underscore21+1);

	if(ls1.size() == ls2.size())
		return iSort_reverse==0 ? ls1.compare(ls2) : ls2.compare(ls1);
	else
		return iSort_reverse==0 ? ls1.size() - ls2.size() : ls2.size() - ls1.size();
}

int pgname_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    graybox  *gb1 = *(graybox **) n1;
    graybox  *gb2 = *(graybox **) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;
    if ( gb1 )
        if ( gb1->GetPinGroup() )
            s1 = gb1->GetPinGroup()->GetName();
    if ( gb2 )
        if ( gb2->GetPinGroup() )
            s2 = gb2->GetPinGroup()->GetName();

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;     // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;   // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;    //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

int pgexpr_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    graybox *gb1 = *(graybox **) n1;
    graybox *gb2 = *(graybox **) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;
    if ( gb1 )
        if ( gb1->GetPinGroup() )
            if ( gb1->GetPinGroup()->GetExpr() )
                if ( gb1->GetPinGroup()->GetExpr()->GetString() )
                    s1 = gb1->GetPinGroup()->GetExpr()->GetString();
    if ( gb2 )
        if ( gb2->GetPinGroup() )
            if ( gb2->GetPinGroup()->GetExpr() )
                if ( gb2->GetPinGroup()->GetExpr()->GetString() )
                    s2 = gb2->GetPinGroup()->GetExpr()->GetString();

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;     // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;   // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;    //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}


int pintypename_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    graybox *gb1 = *(graybox**) n1;
    graybox *gb2 = *(graybox**) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;
    if ( gb1 )
        if ( gb1->GetPinType() )
            s1 = gb1->GetPinType()->GetName();
    if ( gb2 )
        if ( gb2->GetPinType() )
            s2 = gb2->GetPinType()->GetName();

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

int pintypedir_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    graybox *gb1 = *(graybox**) n1;
    graybox *gb2 = *(graybox**) n2;
    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;
    if ( gb1 )
        if ( gb1->GetPinType() )
        {
            EVO_PinType * PinType= gb1->GetPinType();
            s1 = PinType->GetDirectionName(PinType->GetDirection());
        }
    if ( gb2 )
       if ( gb2->GetPinType() )
       {
           EVO_PinType * PinType= gb2->GetPinType();
           s2 = PinType->GetDirectionName(PinType->GetDirection());
       }

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

int pintypetype_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    graybox *gb1 = *(graybox**) n1;
    graybox *gb2 = *(graybox**) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;
    if ( gb1 )
        if ( gb1->GetPinType() )
        {
            EVO_PinType * PinType= gb1->GetPinType();
            s1 = PinType->GetDirectionName(PinType->GetDirection());
        }
    if ( gb2 )
        if ( gb2->GetPinType() )
        {
            EVO_PinType * PinType= gb2->GetPinType();
            s2 = PinType->GetDirectionName(PinType->GetDirection());
        }

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

#if 0
// UDIG: PTY_MODE ("Termination") column removed
int pintypemode_sort(const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    graybox *gb1 = *(graybox**) n1;
    graybox *gb2 = *(graybox**) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;
    if ( gb1 )
        if ( gb1->GetPinType() )
        {
            EVO_PinType * PinType= gb1->GetPinType();
            s1 = PinType->GetModeName(PinType->GetModeIndex(PinType->GetMode()));
        }
    if ( gb2 )
        if ( gb2->GetPinType() )
        {
            EVO_PinType * PinType= gb2->GetPinType();
            s2 = PinType->GetModeName(PinType->GetModeIndex(PinType->GetMode()));
        }

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}
#endif

int pintypecomt_sort (const void *n1, const void *n2, void* sort)
{
    int* iSort_reverse = (int*)sort;
    if ( n1 == NULL && n2 == NULL ) return 0;
    if ( n1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( n2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    graybox *gb1 = *(graybox**) n1;
    graybox *gb2 = *(graybox**) n2;
    if ( gb1 == NULL && gb2 == NULL ) return 0;
    if ( gb1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;   // This stuff makes the empties
    if ( gb2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;  // appear at the bottom
    const char *s1 = NULL;
    const char *s2 = NULL;
    SharedMemory::lock shmLock;
    if ( gb1 )
        if ( gb1->GetPinType() )
            s1 = gb1->GetPinType()->GetComment();
    if ( gb2 )
        if ( gb2->GetPinType() )
            s2 = gb2->GetPinType()->GetComment();

    if ( s1 == NULL && s2 == NULL ) return 0;
    if ( s1 == NULL ) return (*iSort_reverse)==0 ? 1 : -1;      // This stuff makes the
    if ( s2 == NULL ) return (*iSort_reverse)==0 ? -1 : 1;      // empty and NULL strings get
    if ( s1[0] == '\0' && s2[0] == '\0' ) return 0;         // put at the bottom of the list
    if ( s1[0] == '\0' ) return (*iSort_reverse)==0 ? 1 : -1;   //  a VG special.  6-26-02
    if ( s2[0] == '\0' ) return (*iSort_reverse)==0 ? -1 : 1;
    return (*iSort_reverse)==0 ? strcmp (s1, s2) : strcmp (s2, s1);
}

//////end sorts of sorts.

Widget pingroupmode_finder = NULL;         // pg mode bob finder 1-21-97 VG
Expr *pingroupmode_expr    = NULL;


void pingroupmode_callback(Widget, XtPointer, XtPointer call)
{
    char *pingroup = NULL;
    SharedMemory::lock shmLock;
    XmSelectionBoxCallbackStruct *acs=(XmSelectionBoxCallbackStruct*)call;
    Boolean selected = False;
    int rr = 0, row = -2, col = -2, tr=0, tc=0;
    SpreadsheetInterface *sheet = NULL;
    Widget focused_w = XmGetFocusWidget ( mainWindow );
    if ( focused_w ) {
        if ( XtIsSubclass( focused_w, spreadsheetWidgetClass )) {

            // because some panes contain multiple spreadsheets, the current
            // editor may not be the current spread sheet.
            sheet = (PingroupsFrame->GetWidget() == focused_w ) ? (SpreadsheetInterface *)PingroupsFrame : (SpreadsheetInterface *)PinSerMapFrame;
            selected = sheet->SelectedCells( row, col, tr, tc );
            if ( !selected )
            {
                selected = sheet->EntryCell( row, col );
                tr = row;
                tc = col;
            }
            if ( selected )
            {
                switch ( acs->reason )
                {
                    case XmCR_OK:
                    case XmCR_APPLY:
                        if ( XmStringGetLtoR(acs->value, XmSTRING_DEFAULT_CHARSET, &pingroup) )
                        {
                            sheet->SetCellText( row, col, pingroup );
                            // 	      // pingroups_obj->set_text( row, col, pingroup, 0, 0 );
                            //  	      global_pingroup_cache.change_by ( CHANGE_FROM_FINDER, pingroup );
                            free ( pingroup );
                            if ( acs->reason == XmCR_OK )
                            {
                                delete pingroupmode_expr;
                                pingroupmode_expr = NULL;
                            }
                        }
                        break;
                        // 	case XmCR_CANCEL:
                        // 	default:
                        // 	  {
                        // 	    delete pingroupmode_expr;
                        // 	    pingroupmode_expr = NULL;
                        // 	  }
                        // 	break;
                    default: break;
                }
            }

            if ( acs->reason == XmCR_CANCEL )
            {
                delete pingroupmode_expr;
                pingroupmode_expr = NULL;
            }
        }
    }
}

void manage_findpingroup( char *pins )
{
    SharedMemory::lock shmLock;

    if ( pingroupmode_expr == NULL )
        pingroupmode_expr = new(BASE_SHMINFO) Expr();
    pingroupmode_expr->Change ( pins );
    pingroupmode_finder = enVision_pin_finder( mainWindow,
                                               pingroupmode_finder, pingroupmode_expr,
                                               (XtCallbackProc) pingroupmode_callback );
}

void got_pinname ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
    SharedMemory::lock shmLock;     // get semaphore
    char *string = NULL;
    XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
    Boolean selected = False;
    int rr = 0, row = -2, col = -2, tr=0, tc=0;
    selected = AdaptersFrame->SelectedCells( row, col, tr, tc );
    if ( !selected )
    {
        selected = AdaptersFrame->EntryCell( row, col );
        tr = row;
        tc = col;
    }
    if ( selected )
    {
        AdaptersFrame->SetCellText( row, col, string );
    }
    XtFree ( string );
}

void got_pintype ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data )
{
    SharedMemory::lock shmLock;     // get semaphore
    char *string = NULL;
    XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
    Boolean selected = False;
    int rr = 0, row = -2, col = -2, tr=0, tc=0;
    selected = AdaptersFrame->SelectedCells( row, col, tr, tc );
    if ( !selected )
    {
        selected = AdaptersFrame->EntryCell( row, col );
        tr = row;
        tc = col;
    }
    if ( selected )
    {
        for ( rr= row; rr<tr+1; rr++ )
        { // go down the column
            AdaptersFrame->SetCellText( rr, col, string );
        }
        AdaptersFrame->SelectedCells( row, col, tr, tc );
        AdaptersFrame->RedrawCells( row, col, tr, tc );
    }

    XtFree ( string );
}


//   ####   #####     ##    #    #  #    #           ####    ####   #    #   #####
//  #       #    #   #  #   #    #  ##   #          #    #  #    #  ##   #     #
//   ####   #    #  #    #  #    #  # #  #          #       #    #  # #  #     #
//       #  #####   ######  # ## #  #  # #          #       #    #  #  # #     #
//  #    #  #       #    #  ##  ##  #   ##          #    #  #    #  #   ##     #
//   ####   #       #    #  #    #  #    # #######   ####    ####   #    #     #

spawn_context::spawn_context() : envision_object(), parent_object()
{
}

spawn_context::~spawn_context()
{
    envision_object.Zap();
    parent_object.Zap();
}


void spawn_context::DebugDump()
{
    fprintf ( stderr, "\n" );
    fprintf ( stderr, "spawn_context::DebugDump() %tX\n", (uintptr_t)this );	// 32_to_64_porting
    fprintf ( stderr, "envision_object\n" );
    if ( envision_object.GetObject() )
        envision_object.GetObject()->DebugDump();
    else fprintf ( stderr, "   datablob = NULL\n" );

    fprintf ( stderr, "parent_object = %tX\n", (uintptr_t)&parent_object );	// 32_to_64_porting
    if ( envision_object.GetParent() )
        envision_object.GetParent()->DebugDump();
    else fprintf ( stderr, "   datablob = NULL\n" );
    fprintf ( stderr, "\n" );
}

/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************

             B R O W S E R ------------ S t a r t s   H e r e !

**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/
// Our friendly bowser column heading
const char * Browser_Heading[] = {"Object Browser", NULL};

/*
 * FUNCTION:    Browser contructor
 * PURPOSE:     The Browser class requires a single column with a heading and no
 *              row headings. We won't be resizing the rows. We actually associate
 *              the spreadsheet, horizontal, and veritical scroll bars to the
 *              browser.
 */
Browser::Browser ( Arg args[], Cardinal ac, Widget sheet,
                   int rows, int cols )
:
m_pane_width( 17 ),
m_text_length( 0 ),
lastClick( 0 ),
clickRow( -1 ),
m_sort_function( sort_treenodes_asc_alpha ),
m_DataSource(NULL),         // data in tree form
m_row_height (18),
m_min_col_width(1),
m_Column_Headings (NULL),
m_widget_height(1),
m_Name (NULL),
m_menu_control (NULL),
m_active_load_board( NULL ),
m_ignore_update(0)
{
    int ii = 0;
    Dimension height = 17;

    // the name of our sheet interface is the same as our sheet
    m_Name = SHStrDup( "Object Browser" );

    // set up the xdefault stuff... LTXun26171 MEM 04/22/03
    XtVaSetValues( sheet, spreadsheetNgridColor,
                   gcm->get_color(CELL_BORDER_COLOR ),
                   spreadsheetNforegroundColor,
                   gcm->get_color(CELL_TEXT_COLOR ),
                   spreadsheetNselectColor,
                   gcm->get_color(SELECT_COLOR ),
                   NULL );

    // determine the size of the sheet. That will be our initial column size
    // if this is too big or we have more than one column, then we'll update it
    // later when we know more. Of course, this measurement is in pixels.
    XtVaGetValues( sheet, XmNwidth, &m_pane_width, XmNheight, &height, NULL );
    // width -= VTREE_BORDER;
    m_widget_height = height;

    // protect ourselves from 0
    if ( cols <= 0 )
    {
        cols = 1;
    }
    if ( rows <= 0 )
    {
        rows = 2;
    }

    // save the size of the string
    m_text_length =  strlen("Object Browser");
    m_min_col_width = m_text_length;

    // convert the incoming width to text
    if ( m_pane_width <=0 )
    {
        m_pane_width = m_min_col_width;
    }
    else
    {
        m_pane_width = m_pane_width/FONT_WIDTH; // pixels to a character
    }
    if ( m_pane_width > m_text_length ) m_min_col_width = m_pane_width;

    browserInit(Browser_Heading, rows, cols);

    // first associate the spreadsheet interface (this object) with the sheet
    // widget
    XtVaSetValues ( sheet, spreadsheetNinterface, this, NULL );

    // add our focus and losing focus callbacks here
    XtAddCallback ( sheet, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );
    XtAddCallback ( sheet, spreadsheetNlosingFocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );

    // associate the UI widgets with our Browser
    XtSetValues ( sheet,args, ac );

    // add a handler to keep the width of the spreadsheet in sync. with the
    // width of the controlling window
    XtAddEventHandler ( sheet, StructureNotifyMask, False,
                        (XtEventHandler)browser_structure_handler, (XtPointer)this );

    // we don't allow the user to resize the columns for the browser
    DisableResizeDragging( True, True );
    SetScrollRow( 1 );// freeze row 0 which is our heading.
    EnableCutPaste( False );
}

/*
 * FUNCTION:    ~Browser
 * PURPOSE:     Typical destructor
 */
Browser::~Browser()
{
    if ( m_DataSource ) delete m_DataSource;
    m_DataSource = NULL;

    if ( m_menu_control ) delete m_menu_control;
    m_menu_control = NULL;

    // delete each one of the column headings first. Then delete the final
    // array.
    int ii = 0;
    if ( m_Column_Headings )
    {
        while ( m_Column_Headings[ii] != NULL )
        {
            delete [] m_Column_Headings[ii];//104427 10-18-2005 MEM
            m_Column_Headings[ii] = NULL;
            ii++;
        }
        delete [] m_Column_Headings;//104427 10-18-2005 MEM
    }
    m_Column_Headings = NULL;

    if ( m_Name )
    {
        delete [] m_Name;
    }
    m_Name = NULL;
	// SPR 112323 02-21-2007 MEM
	SetSavedActiveLoadboard(NULL);
}

/*
 * FUNCTION:    load_basesymbol
 * PURPOSE:     Loads the basesymbol and then unselects the
 *              currently selected cells if appropriate.
 */
void Browser::load_basesymbol ( graybox *, boolean suppressRedraw )
{
    // just a few locals to help us out
    tree_node *rooty = NULL;
    tree_node *folderx = NULL;
    datablob *booya = NULL;
    int row = 1, col = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
        SetMenuSelected(0, 3, True); // by default the ascending order is
        // is set
    }

    // if we are here, then our datasource better exist.
    if ( m_DataSource == NULL )
    { // fill the object, feel the joy
        return;
    }
    // get rid of whatever was already there.
    m_DataSource->Zap();

    defolder_obj1 ( rooty, NULL );

    // sort thread, active, wft folders
    int ff, fdr = m_DataSource->num_folders();
    for ( ff=0; ff<fdr; ff++ )
    { // scan only folders, sort some of them
        folderx = m_DataSource->get_folder_node(ff);
        if ( folderx )
        {
            graybox *gbx = (graybox *)folderx->get_data(); // get data packet
            if ( booya && booya->get_num() == gbt_testprog )
            {
                sort_folder (folderx);
                break;
            }
        }
    }

    m_DataSource->close_all_folders();
    //UpdateStatus(" ");
    resync_size();

    if ( !suppressRedraw ) RedrawAll();
    Unselect();
}


// Find child from the tree relative to its parent
// This function will traverse down the tree to search for matching child name
// child_name, and store the relative row number to the parent node to row
// row number
tree_node *Browser::findChild ( tree_node *parent, const char *child_name, int &row, bool forceExpand )
 {
   tree_node *walk = NULL, *park = NULL, *parkChild = NULL;
   graybox *booya = NULL;
   const char *db_str = NULL;

   if ( parent == NULL || child_name == NULL ) return NULL;

   if (is_folder(parent) && !is_folder_open(parent) && forceExpand) {
       m_DataSource->folder_open(parent);
       m_DataSource->rebuild_visible();
       RedrawAll();
   }
   if (is_folder_open(parent)) {
       walk = parent->get_child();
       while ( walk )
       {
           row++;
           booya = (graybox *)walk->get_data();
           if ( booya )
               if ( db_str = booya->get_namm() )
                   if ( strcmp (db_str, child_name) == 0 )
                   {
                       return (walk);
                   }
                   park = walk->get_child(); // does the child have children??
                   if (park) {  // yes there is atleast one child
                       parkChild = findChild(walk, child_name, row, forceExpand);
                       if (parkChild) {
                           return parkChild;
                       }
                   }
                   walk = walk->get_next();
       }
   }
   return NULL;
 }


int Browser::CopyState(tree_node *src, tree_node *target)
{
    if (!src || !target)
        return 0;
    tree_node *src_child = src->get_child();
    tree_node *target_child = target->get_child();
    target->set_state(src->get_state());
    while (src_child && target_child)
    {
        if (is_folder(src_child) && is_folder_open(src_child)) {
            target_child->set_state(src_child->get_state());
            m_DataSource->rebuild_visible();
        }
        src_child = src_child->get_next();
        target_child = target_child->get_next();
    }
    return m_DataSource->num_visible();
}

/*
 * FUNCTION:    load_basesymbol
 * PURPOSE:     Loads the basesymbol and then unselects the
 *              currently selected cells if appropriate.
 */
void Browser::ResyncObject( const char * set_child )
{
    tree_node *last_match = NULL;
    graybox_type gbt_type = gbt_none;

    if ( m_ignore_update )
    {
        m_ignore_update = 0; // we ignore one time to prevent the
        RedrawAll();
        return;
    }
    // we are going to reload the root.
    // Do this as follows:
    //    1.  create a new datasource. We do this so that the old
    //        datasource can tell us what our current path is so that
    //        we can set our path using the new data.
    //    2.  save the old datasource.
    //    3.  load the object into the new datasource
    //    4.  iterate through the folders and copy the state of each one

    // step #1: Make sure we have the proper foundation of data structures
    tree_house * new_ds = (tree_house*)new gb_tree_house;
    tree_house * old_ds = m_DataSource;
    tree_node *original_node = NULL;
    const char *original_name = NULL;


    if ( new_ds && old_ds )
    {
        new_ds->rebuild_visible(); // unravel threads.
        new_ds->close_all_folders();

        // step #2: Save the old and replace the object's ds pointer with our
        // empty one we just created. Make sure to save a copy of the root
        // and the currently selected node
        tree_node *root = m_DataSource->get_root_node();
        int row = 0, col = 0;
        EntryCell(row, col);

        tree_node *curr_node = m_DataSource->get_visible(ss2ds(row));

        if ( curr_node )
        {
            graybox * gb = (graybox*)curr_node->get_data();
            if ( gb )
            {
                gbt_type = gb->GetType();
                original_node = curr_node;
                original_name = gb->get_namm();
            }
            // if it is a tree file node, then retrieve it parent node which is the adapterboard
            // In the case of serialization map, we need to traverse up two level to find it parents
            if ( curr_node->get_type() == TF_TREE_FILE )
            {

                curr_node = curr_node->get_parent();
                graybox *curgb = (graybox *)curr_node->get_data();
                if (curgb && strcmp(curgb->get_namm(), "Serialization Map") == 0)  {
                    curr_node = curr_node->get_parent();
                }  else original_node = NULL;  // only use this when it is a sermap node
            } else {
                if (strcmp(original_name, "Serialization Map") == 0)
                    curr_node = curr_node->get_parent();
            }
        }
        m_DataSource = new_ds;
        if ( root != NULL )
        {
            graybox *gb = new graybox((graybox*)root->get_data());
            if ( gb )
            {

                // step #3: load the object into our new ds
                load_basesymbol(gb, True);
                delete gb;
            }
        }

        // step #4: For each of our new folders, find the corresponding
        // folder in the old datasource and copy its state. Make sure
        // to note which new node matches the currently selected folder
        tree_node *new_node = NULL, *old_node = NULL;
        int new_ii, num_new = new_ds->num_visible(); // nold_ds->um_folders();
        int old_ii, num_old = old_ds->num_visible(); // new_ds->num_folders();
        // here we go...
        for ( new_ii=0; new_ii<num_new; new_ii++ )
        {
            new_node = new_ds->get_folder_node(new_ii);
            if ( new_node )
            {
                for ( old_ii = 0; old_ii<num_old; old_ii++ )
                {
                    old_node = old_ds->get_folder_node(old_ii);
                    if ( NodeMatch(new_node, old_node) )
                    {
                        // we've got a winner! Copy the old state to the
                        // new node
                        if ((((graybox*)new_node->get_data())->GetType() == gbt_adapter) &&
                            is_folder_open(old_node))
                            num_new = CopyState(old_node, new_node);
                        else new_node->set_state(old_node->get_state());

                        // now check to see if this is the current node
                        if ( curr_node == old_node )
                        {
                            last_match = new_node; // we'll finish this later
                            if (original_node) { // for the children too
                                int new_row = old_ii;
                                original_node = findChild(new_node, original_name, new_row);
                            }
                        }
                        break; // go to next new node
                    }
                }
            }
        }
        // get rid of the old ds
        delete old_ds;
    }
    else
    {
        // don't have enough memory to do it properly
        tree_node *root = m_DataSource ? m_DataSource->get_root_node() : nullptr;
        if ( root != NULL )
        {
            graybox *gb = new graybox((graybox*)root->get_data());
            if ( gb )
            {
                load_basesymbol(gb, True);
                delete gb;
            }
        }
    }
	// SPR 112323 02-21-2007 MEM
	SetSavedActiveLoadboard(NULL);

    SharedMemory::lock shmLock;

    if ( EV_CURTP->GetActiveLoadboard() != NULL )
    { // mode switcher if active AB
		// SPR 112323 02-21-2007 MEM
		SetSavedActiveLoadboard( EV_CURTP->GetActiveLoadboard()->GetName() );
    }

    m_DataSource->rebuild_visible(); // unravel threads.
    resync_size();
    // step #5: open the path
    if ( set_child )
    {
        SetBrowserToChild( set_child );
    }
    else
    {
        if (original_node)
            setPath(original_node, gbt_type);
        else
            setPath ( last_match, gbt_type );
    }
    RedrawAll();
}


int Browser::num_children( tree_node *folderx )
{
    tree_node * tn = NULL;
    int num = 0;
    if ( folderx )
    {
        tn = folderx->get_child();
        while ( tn )
        {
            num++;
            if (is_folder(tn) && is_folder_open(tn))
            {
                tree_node *child = tn->get_child();
                while (child) {
                    num++;
                    child = child->get_next();
                }
            }
            tn = tn->get_next();
        }
    }
    return num;
}

Boolean Browser::SetBrowserToPath( char **trl )
{
    Boolean status = True;
    if ( trl && m_DataSource )
    {
        graybox * gb = NULL;

        //   printTrl(trl);

        int ii;
        // walk it backwards and find the root
        tree_node * tn = m_DataSource->get_root_node();
        for (ii= MAX_TRL-1; ii >= 0; ii--)
        {
            if ( trl[ii] )
            {
                break;
            }
        }

        // if we found the root, then start walking through. we start out
        // using the ds row indices and then will convert to ss indices when
        // needed.
        int row = 0;

        // we do a little cheating here. Because we dont' have all the
        // necessary functionality, we make the assumption either we
        // have the root, root + Pin Groups/Pin Type/Setup, root + AdapterName,
        // or root + AdapterName + Calibrations/Graphics in the trl.
        // We tailor the handling of the object browser based on
        // this assumption.

        if ( ii > 0  && strcmp(trl[ii-1], "Pin Groups") == 0 )
        {
            row += 1;
        }
        else if ( ii > 0  && strcmp(trl[ii-1], "Pin Types") == 0 )
        {
            row += 2;
        }
        else if ( ii > 0  && strcmp(trl[ii-1], "Setup") == 0 )
        {
            row += 3;
        }
        else if ( ii > 0 )
        {

            // if unknown, we assume that we are in the adapterboard,
            // heirarchial arrangment. we will not be dealing with
            // peers. Start by finding the correct adapterboard
            ii--;

            if ( trl[ii] && tn )
            {
                // advance to next level
                tn = tn->get_child();
                row++;

                while ( tn )
                {
                    if ( is_folder(tn) )
                    {
                        gb = (graybox*)tn->get_data();
                        if ( gb )
                        {
                            // we match the adapter name
                            if ( ii >= 0 && ii < MAX_TRL
                                 && strcmp(trl[ii], EV_NS(gb->get_namm())) == 0 )
                            {
                                ii--;
                                // do we match a child?
                                if ( ii >= 0 && ii < MAX_TRL && trl[ii] )
                                {
                                    if ( strcmp(trl[ii], "Calibration") == 0 )
                                    {
                                        m_DataSource->folder_open( tn );
                                        row += 1;
                                        break;
                                    }
                                    if ( strcmp(trl[ii], "Instance Map") == 0 )
                                    {
                                        m_DataSource->folder_open( tn );
                                        row += 2;
                                        break;
                                    }

                                    else if ( strcmp(trl[ii], "Graphics") == 0 )
                                    {
                                        m_DataSource->folder_open( tn );
                                        row += 3;
                                        break;
                                    }
                                    else if ( strcmp(trl[ii], "Serialization Map") == 0 ) {
                                        ii--;
                                        if (ii >= 0) {
                                            int saveRow = row;
                                            tree_node *childNode = findChild(tn, trl[ii], row);
                                            if (!childNode) {
                                                char msg[100];
                                                sprintf(msg, "Unable to find serialization map \"%s\" in active adapterboard \"%s\".", trl[ii], EV_CURTP->GetActiveLoadboard()->GetName());
                                                UpdateStatus(msg);
                                                row = saveRow + 3;
                                                status = False;
                                            }
                                        } else {
                                            row += 3;
                                        }
                                        break;
                                    }
                                }
                                break;
                            }
                            if ( tn->get_state() == TF_TREE_FOLDER_OPENED )
                            {
                                row += num_children( tn );
                            }
                        }
                        else
                        {
                            return False; // something's wrong
                        }
                    }
                     row++;
                    tn = tn->get_next();
                }
            }
        }
        else
        {
            row = 9;
        }
        resync_size();
        RedrawAll();
        ChangeEntryCell( ds2ss(row), 0);
    }
    return status;
}


/*
 * FUNCTION:    SetBrowserToChild
 * PURPOSE:     Finds the child node containing the namm == child_name and
 *              then sets the EntryCell to that cell.... this should cause
 *              any appropriate spawning to occur.
 */
void Browser::SetBrowserToChild( const char *child_name, const char *parent_name )
{
    int ss_row = 0, ss_col = 0;
    int cur_row = 1, cur_col = 0;
    char message[512];

    EntryCell( cur_row, cur_col );

    if ( child_name && m_DataSource )
    {
        // Start at current row of the seleted item
        tree_node * start_node = m_DataSource->get_visible( ss2ds(cur_row) );
        if ( start_node == NULL )
        {
            return;
        }

        if (is_folder(start_node) && !is_folder_open(start_node))
        {
            m_DataSource->folder_open(start_node);
            m_DataSource->rebuild_visible();
            RedrawAll();
        }
        // locate the target tree node in the list.
        tree_node * iter = start_node->get_child();
        while ( iter )
        {
            ss_row++;
            graybox *gb = (graybox*)iter->get_data();
            graybox_type type = gb->GetType();
            // Check for match name
            if ( gb && strcmp(child_name, EV_NS(gb->get_namm())) == 0 )
            {
                // if we found the matching tree node, then set
                // the corresponding entry cell.... this should
                // cause the desired spawning action through the
                // normal means.

                // we'll have to do the spawning here b/c the browser won't
                if (type == gbt_adapter)
                {
                    if (ss_row == cur_row)
                        doubleClickIt(ss_row+1, ss_col);
                    else
                        ChangeEntryCell(ss_row+cur_row, ss_col);
                }
                else
                    ChangeEntryCell(ss_row+cur_row, ss_col);
                RedrawAll();
                return;
            }
            else if ( is_folder( iter )  && is_folder_open( iter ) )
                findChild(iter, child_name, ss_row, false);

            iter = iter->get_next();
        }
        sprintf( message, "Unable to locate proper editor for \"%s\".",
                 child_name );
        UpdateStatus(message);
    }
    return;
}

// SPR 112323 02-21-2007 MEM
/// common place to clear and save a copy of the active adapter board's name
void Browser::SetSavedActiveLoadboard(const char * name)
{
	if(m_active_load_board)
	{
		delete [] m_active_load_board;
		m_active_load_board = NULL;
	}

	if(name) {m_active_load_board = SHStrDup( name );}
}


// SPR 112323 02-21-2007 MEM motif callback to call the explorer and set the
// active adapterboard.
int last_proposed_row = -1;
void Browser::ChangeActiveLoadboardOk(Widget, XtPointer, XtPointer)
{
	if(Explorer) { Explorer->SetActiveLoadboard(last_proposed_row); }
}

// SPR 112323 02-21-2007 MEM do the actuall test program call to set the
// active adapterboard
void Browser::SetActiveLoadboard(int row)
{
	SharedMemory::lock shmLock;

    const char * lbName = getRowLoadboardString(row);
	if(lbName == NULL) {return;}

	BaseSymbol* bs = TR_FindSymbol ( lbName, EV_LOADBOARD);
	if ( bs == NULL ){return;}

	m_ignore_update = 1;
	EV_CURTP->SetActiveLoadboard( bs );

    // Cleanup SerMapClipboard when switching adapterboard
    UTL_SerMapClipboard::Clear();

	// copy our string for fetchcellstyle
	SetSavedActiveLoadboard( bs->GetName());
	ChangeEntryCell(row, 0);
	RedrawAll();
}
// SPR 112323 02-21-2007 MEM helper function
Boolean needsActiveAdapterBoard(graybox_type the_type)
{
	switch (the_type)
	{
		case gbt_setup:        // setup editor
		case gbt_testprog:     // testprog object
		case gbt_pingroup:     // pingroup object
		case gbt_pintype:      // pintype editor/object
			return False;
	}
	return True;
}
// SPR 112323 02-21-2007 MEM ask the derived sheet if this is ok
Boolean Browser::CanEntryCellChange(int row, int)
{
	SharedMemory::lock shmLock;
//	UpdateStatus("");

	// must find out if this is a load board cell or something else
	graybox_type rowType = getRowGrayboxType(row);

	if(needsActiveAdapterBoard(rowType))
	{
		const char * lbName = EV_CURTP->GetActiveLoadboard()?EV_CURTP->GetActiveLoadboard()->GetName():"";
		const char * proposed_loadboard = getRowLoadboardString(row);

		if(proposed_loadboard == NULL) {return False;}

		if( lbName == NULL || strcmp( proposed_loadboard, lbName) != 0 )
		{
			last_proposed_row = row;
			char * msg = new char[strlen(EV_NS(proposed_loadboard)) + 200];
			sprintf(msg,
					"Only the active loadboard can be viewed or edited.\n\nOk to set \"%s\" as the active loadboard?",
					proposed_loadboard);
			EV_MessageBox(GetWidget(), EV_MB_QUESTION, EV_MB_OK_CANCEL_STYLE,"Question",
                   msg,ChangeActiveLoadboardOk, NULL); // send to the cancel and yes button
			delete [] msg;
			msg = NULL;
			return False;
			// change the active load board to the board we're a goin' to
		}
	}

	last_proposed_row = -1;
	return True;
}

/*
 * FUNCTION:    EntryCellChange
 * PURPOSE:     Make sure that when we changed the selected cell, we change
 *				to the proper editor
 */
void Browser::EntryCellChange(int row, int ) // 7-15-02 VG
{
    tree_house *ds8 = getDataSource();
    if ( ds8 )
    {
        graybox *self=NULL, *dparent=NULL;
        tree_node *tn = NULL, *tnparen = NULL;
        tn = ds8->get_visible(ss2ds(row));
        if ( tn )
        {
            // we need to give the spawner its own copy of EVERYTHING!
            self = new graybox((graybox*)tn->get_data());
            tnparen = tn->get_parent();
            if ( tnparen ) dparent = new graybox((graybox *)tnparen->get_data());

            SharedMemory::lock shmLock;

            BaseSymbol* bs = NULL;
            if ( self->GetType() == gbt_adapter )
            {
                bs = (BaseSymbol*)self->GetObjectPointer();
            }
            else if ( (self->GetType() == gbt_graphics || self->GetType() == gbt_calibration || self->GetType() == gbt_instanceMap ||
                      (self->GetType() >= gbt_sermap && self->GetType() <= gbt_pin_sermap))
                      && dparent )
            {
                bs = (BaseSymbol*)dparent->GetObjectPointer();
            }

            if ( bs && bs->GetType() == EV_LOADBOARD )
            {
				const char * saved_active_loadboard = GetSavedActiveLoadboard();
                if ( saved_active_loadboard == NULL )
                {
                    if ( EV_CURTP->GetActiveLoadboard() != NULL )
                    { // mode switcher if active AB
						// SPR 112323 02-21-2007 MEM
						SetSavedActiveLoadboard(SHStrDup( EV_CURTP->GetActiveLoadboard()->GetName() ));
                    }
                }
                if ( EV_CURTP->GetActiveLoadboard() == NULL
                     || strcmp( EV_NS(bs->GetName()),EV_CURTP->GetActiveLoadboard()->GetName()) != 0 )
                {
                    // change the active load board to the board we're a goin' to
                    m_ignore_update = 1;
           //         EV_CURTP->SetActiveLoadboard( bs );
                    // copy our string for fetchcellstyle
					// SPR 112323 02-21-2007 MEM
					SetSavedActiveLoadboard( bs->GetName());
                    RedrawAll();
                }
            }

            DoubleClickExplorer( self, dparent, true ); // attempt to find editor for selected object
            if (self) delete self;
            if (dparent) delete dparent;
        }
    }
}
// SPR 112323 02-21-2007 MEM helper function to locate the name of the active adapter board
const char * Browser::getRowLoadboardString(int row)
{
	SharedMemory::lock shmLock;

    tree_house *ds8 = getDataSource();
    if ( ds8 == NULL){return NULL;}

	tree_node *tn = ds8->get_visible(ss2ds(row));
	if ( tn == NULL){return NULL;}

	graybox *rowGraybox = (graybox*)tn->get_data();
	tree_node *tnparen = tn->get_parent();
	graybox *dparent=NULL;
	if ( tnparen ) dparent = (graybox *)tnparen->get_data();

	BaseSymbol* bs = NULL;
	if ( rowGraybox->GetType() == gbt_adapter ) {bs = (BaseSymbol*)rowGraybox->GetObjectPointer();}
	else if ( (rowGraybox->GetType() == gbt_graphics || rowGraybox->GetType() == gbt_calibration || rowGraybox->GetType() == gbt_instanceMap ||
              (rowGraybox->GetType() >= gbt_sermap && rowGraybox->GetType() <= gbt_pin_sermap))
               && dparent )
	{
        bs = (BaseSymbol*)dparent->GetObjectPointer();
        // if bs is null, and type is sermap; we need to go up one more level for its real parent
        if (!bs && (rowGraybox->GetType() >= gbt_sermap && rowGraybox->GetType() <= gbt_pin_sermap))
        {
            tnparen = tnparen->get_parent();
            if (tnparen) dparent = (graybox *)tnparen->get_data();
            bs = (BaseSymbol *)dparent->GetObjectPointer();
        }

	}
	if(bs == NULL) {return NULL;}

	if ( bs && bs->GetType() == EV_LOADBOARD )
	{
		return bs->GetName();
	}
	return NULL;
}

// SPR 112323 02-21-2007 MEM helper function to get the row's gb type
graybox_type Browser::getRowGrayboxType(int row)
{
	tree_house *ds8 = getDataSource();
	if ( ds8 )
	{
		tree_node *tn = ds8->get_visible(ss2ds(row));
		if ( tn )
		{
			// we need to give the spawner its own copy of EVERYTHING!
			graybox *rowGraybox = (graybox*)tn->get_data();
			if(rowGraybox)
			{
				return rowGraybox->GetType();
			}
		}
	}
	return gbt_none;
}

/*
 * FUNCTION:    doubleClickIt
 * PURPOSE:     This function provides the functionality to package up
 *              the objects and send them to the edit manager to properly
 *              display the correct editor AND spawn a new tool if
 *              necessary.
 */
void Browser::doubleClickIt(int row, int )
{
    tree_house *ds8 = getDataSource();
    if ( ds8 )
    {
        graybox *self=NULL, *dparent=NULL;
        tree_node *tn = NULL, *tnparen = NULL;
        tn = ds8->get_visible(ss2ds(row));
        if ( tn )
        {
            // we need to give the spawner its own copy of EVERYTHING!
            self = new graybox((graybox*)tn->get_data());
            tnparen = ds8->get_parent_folder( tn );

            if ( tnparen )
            {
                dparent = new graybox((graybox *)tnparen->get_data());
            }

	    BaseSymbol* bs = NULL;
            if ( self->GetType() == gbt_adapter )
            {
                bs = (BaseSymbol*)self->GetObjectPointer();
            }
            else if ( (self->GetType() == gbt_graphics || self->GetType() == gbt_calibration || self->GetType() == gbt_instanceMap ||
                       (self->GetType() >= gbt_sermap && self->GetType() <= gbt_pin_sermap) )
                      && dparent )
            {
                bs = (BaseSymbol*)dparent->GetObjectPointer();
                // if sermap, we need to move up one more level to get its true parent
                if (!bs && (self->GetType() >= gbt_sermap && self->GetType() <= gbt_pin_sermap) )
                {
                    delete dparent;
                    tnparen = tnparen->get_parent();
                    if (tnparen)
                    {
                        dparent = new graybox((graybox *)tnparen->get_data());
                        bs = (BaseSymbol *)dparent->GetObjectPointer();
                    }
                    else 
                        bs = NULL;

                }
            }

            if ( bs && bs->GetType() == EV_LOADBOARD )
            {
				const char * saved_loadboard = GetSavedActiveLoadboard();
                if ( saved_loadboard == NULL )
                {
                    SharedMemory::lock shmLock;

                    if ( EV_CURTP->GetActiveLoadboard() != NULL )
                    { // mode switcher if active AB
						// SPR 112323 02-21-2007 MEM
						SetSavedActiveLoadboard( EV_CURTP->GetActiveLoadboard()->GetName() );
                    }
                }
                if ( EV_CURTP->GetActiveLoadboard() == NULL
                     || strcmp( EV_NS(bs->GetName()),EV_CURTP->GetActiveLoadboard()->GetName()) != 0 )
                {
                    // change the active load board to the board we're a goin' to
                    m_ignore_update = 1;
                 //   EV_CURTP->SetActiveLoadboard( bs );
                    // copy our string for fetchcellstyle
					// SPR 112323 02-21-2007 MEM
					SetSavedActiveLoadboard( bs->GetName() );
                    RedrawAll();
                }
            }

            // self and dparent and all of their contents belong to spawn context
            DoubleClickExplorer ( self, dparent, true ); // attempt to find editor for selected object
            if (self) delete self;
            if (dparent) delete dparent;
        }
        else
        {
            set_the_active_object ( gbt_none, NULL, NULL );
            UpdateToolbars();
        }
    }
}



/*
 * FUNCTION:    MouseEvent
 * PURPOSE:     This function overrides the SpreadSheetInterface::MouseEvent so
 *              that we can do the appropriate thing for a Browser MouseEvent.
 *              That is, do we need to simply expand the tree or do we need to
 *              change editors?
 */
Boolean Browser::MouseEvent(int row, int col, XEvent *event)
{
    switch ( event->type )
    {
        case ButtonPress:
            if ( event->xbutton.button == 1 )
            {
                int left = 0, top = 0, right = 0, bottom = 0;
                GetCellLocation( row, col, left, top, right, bottom );
                int didit = toggle_folder_state( row, left, event );
                if ( didit >= 0 )
                {

                    // icon was selected we either toggle or spawn
                    datablob *db = NULL;
                    if ( didit == 1 )
                    {

                        // get the symbol of whatever we're trying to spawn to
                        tree_house *ds8 = getDataSource();
                        if ( ds8 )
                        {
                            tree_node *tn = NULL, *tnparen = NULL;
                            tn = ds8->get_visible( ss2ds(row) );
                            if ( tn )
                            {
                                graybox * gb = (graybox*)tn->get_data();
                                if ( gb )
                                {
                                    db = (datablob*)gb->GetObject();
                                }
                            }
                        }
                    }
                    // moved the code into the following function so that
                    // it could be called from multiple places
                    //    doubleClickIt( row, col );
                    if ( didit == 1 )
                    {
                        // we spawned so tell the current editor to scroll to the
                        // target. This is different than double clicking in the
                        // editor as in the editor we don't want to move. In the
                        // browser we want to move!
                        if ( CurrentEd && db )
                        {

                            CurrentEd->scrollto( db->get_namm() );
                        }
                    }
                }
                RedrawAll();
            }
            break;
    }
    return TRUE;
}

/*
 * FUNCTION:    FetchCellStyle
 * PURPOSE:     This function overrides the SpreadSheetInterface FetchCellStyle.
 *              It is responsible reporting the cell's appropriate style. If
 *              the cell is in an unusable area, it reports the style for
 *              unusable area.
 */
void Browser::FetchCellStyle( int row, int col, SHStyleData *style)
{
    // start by setting the default style
    style->baseStyle = SH_STY_PLAIN;
    if ( m_DataSource )
    {
        int visible_rows = m_DataSource->num_visible(); // get number of expanded datasource rows

        // now update the style based upon what region the cell is in
        if ( col == 0 && row > 0 && ss2ds(row) < visible_rows )
        { // deal with the tree
            style->baseStyle = SH_STY_PLAIN;
            tree_node *tn = m_DataSource->get_visible(ss2ds(row));
            if ( tn )
            {
                style->baseStyle = tn->get_level(); // get level indexed style
            }

			const char * saved_loadboard = GetSavedActiveLoadboard();
            if ( saved_loadboard && tn->get_data() )
            {

                if ( strcmp( saved_loadboard, get_object_name(((graybox*)tn->get_data()))) == 0 )
                {
                    style->setFlags (SH_MARKER_1);
                    style->changeMarker1Corners(SH_MK1_TOPLEFT);
                }
            }
        }
        else if ( row == 0 )
        {
            style->baseStyle = SH_STY_COL_HEADING;
            // center our heading in the viewable area which is not necessarily the
            // whole cell width
            style->changeTextLocation( 160 /*left*/,  0 /*top*/, 0 /*right*/, 0 /*bottom*/ );
        }
        else if ( row >= visible_rows )
        {
            style->changeBaseStyle( SH_STY_READ_ONLY );
            style->changeBackground( gcm->get_color(RO_COLOR) );
        }
    }
}

/*
 * FUNCTION:    unwrap_object
 * PURPOSE:     Deals with its wrapped objects with having to duplicate all the other
 *              TreeEditor code!
 */
void *Browser::unwrap_object( void * object)
{
    graybox * gb = (graybox*)object;
    if ( gb )
    {
        return gb->GetObject(); // this gets us to our datablob
    }
    return NULL;
}

/*
 * FUNCTION:    UpdateBrowserDimensions
 * PURPOSE:     Update the minimum column width and the total row display for
 *              the tree and its container widget.
 */
void Browser::UpdateBrowserDimensions(int width, int height)
{
    int e_row = 0, e_col = 0;
    m_min_col_width = m_text_length;

    // convert the incoming width to text
    if ( width <=0 )
    {
        m_pane_width = m_min_col_width;
    }
    else
    {
        m_pane_width = width/FONT_WIDTH; //  pixels to a character
    }
    m_widget_height = height;
    EntryCell( e_row, e_col );
    resync_size();
    RedrawAll();
    ChangeEntryCell( e_row, e_col ); // replace these in case we added some rows
}

/*
 * FUNCTION:    browserInit
 * PURPOSE:     This function performs the browser initialization
 *              including column 0 and the data structure initialization
 */
void Browser::browserInit(const char ** headings, int rows, int cols)
{
    int nn = 0;
    int width = 0;

    // fprintf (stderr,  "MEM - TODO: Calculate the height of the row based on selected font!\n" );
    m_row_height = 14;

    // fill out our basic spreadsheet
    SetDimensions( rows, cols );
    SetRowHeading( SH_NO_HEADING );
    SetColHeading( SH_NO_HEADING );   // LTXun24993 021203 MEM do our own column headings
    SetColMinWidth( m_min_col_width, False );
    ScrollHorizontally(0);

    // because of the resync_size implementation, we need to save our column headings
    // here. If there are no headings, then we need to tell the spreadsheet widget
    // that there are no headings
    if ( headings )
    {
        // this could be replaced with char_list
        m_Column_Headings = new char*[cols + 1];
        for ( nn = 0; nn < cols; nn++ )
        {
            m_Column_Headings[nn] = SHStrDup(headings[nn]);
        }
        m_Column_Headings[cols] = NULL; // null terimated array of strings
    }

    // set the adjustment for the indentation of the tree's rows. Each level indents
    // by LEVEL_QUANTA
    for ( nn = 0; nn<NUM_ESTYLES; nn++ )
    {
        //  m_estyles[nn].setFlags(SH_NO_TEXT_EDIT);  // prevents ALL contact with cell !?
        m_estyles[nn].changeBaseStyle(SH_STY_MIXED);
        m_estyles[nn].changeTextLocation(LEVEL_QUANTA + ( LEVEL_QUANTA * nn) + 6 /* left */,
                                         0 /* top */, 0 /* right */, 0 /* bottom */);
    }
    SetStyles(m_estyles, NUM_ESTYLES );

    m_DataSource = (tree_house*)new gb_tree_house;  // these are application specific variables.

    m_DataSource->rebuild_visible(); // unravel threads.
    m_DataSource->close_all_folders();
}

/*
 * FUNCTION:    browser_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to
 */
void Browser::browser_structure_handler ( Widget, XtPointer data, XEvent *event)
{
    Browser *browser = NULL;

    switch ( event->type )
    {
        case ConfigureNotify :
            browser = (Browser*)data;
            if ( browser )
            {
                int width = event->xconfigure.width - VTREE_BORDER;
                browser->UpdateBrowserDimensions( width, event->xconfigure.height);
            }
            break;
        default:
            break;
    }
}
/*
 * FUNCTION:    FetchCellText
 * PURPOSE:     gets the cell's text value
 */
char *Browser::FetchCellText(int row, int col, Boolean /*useValue*/, Boolean /*isCellOp*/)
{
    if ( row <= 0 )
    {
        if ( col == 0 ) return SHStrDup("Object Browser");
    }
    else
    {
        if ( m_DataSource )
        {
            tree_node *tn=NULL;
            if ( col == 0 )
            {
                tn= m_DataSource->get_visible(ss2ds(row));
                if ( tn )
                {
                    if ( tn == m_DataSource->get_root_node() )
                        return( SHStrDup(m_DataSource->get_root_name()));
                    else
                    {
                        graybox *gb = (graybox*)tn->get_data();
                        if ( gb )
                        {
                            return( SHStrDup(get_object_name( gb )) );
                        }
                    }
                }
            }
        }
    }
    return( SHStrDup( "" ) );
}

/*
 * FUNCTION:    toggle_folder_state
 * PURPOSE:     Toggle the state of the folder if user clicks on it.
 * RETURNS:     -1 if just selected, 0 if toggle, 1 if spawn
 */
int Browser::toggle_folder_state ( int row, int bgox, XEvent* event )
{
    int what_happened = -1; // we just selected
    int level = -1;
    int xpos = event->xbutton.x;

    if ( m_DataSource )
    {
        tree_node *tn = m_DataSource->get_visible(ss2ds(row));
        if ( tn )
        {
            // get the correct level depending upon whether the instance needs to update the
            // level the item appears
            level = get_nodeLevel(tn);

            if ( xpos > ( LEVEL_QUANTA * (level) ) + bgox && xpos < ( LEVEL_QUANTA * (level + 1)) + bgox )
            { // in the box ???
                if ( is_folder(tn) )
                {
                    if ( tn->get_state() == TF_TREE_FOLDER_CLOSED )
                    {
                        tn->set_state (TF_TREE_FOLDER_OPENED );
                    }
                    else
                    {
                        tn->set_state (TF_TREE_FOLDER_CLOSED );
                    }
                    resync_size();
                    what_happened = 0; // we toggled!
                }
                else
                {
                    // its a 'file', just toggle it if it is not a thread type node
                    // we only spawn the child tools on double click

                    if ( tn->get_sel() == TF_SELECT_YES )
                    {
                        tn->set_sel(TF_SELECT_NO);
                    }
                    else
                    {
                        tn->set_sel(TF_SELECT_YES);
                    }
                    graybox * gb = (graybox *)tn->get_data();   // LTXun26320 04-28-03 MEM
                    what_happened = -1; // in case this isn't a double click, so don't spawn
                    int system_click_time = 2 * XtGetMultiClickTime(XtDisplay(mainWindow));

                    if ( event->xbutton.time <= (lastClick + system_click_time) )
                    {
                        // find out if we clicked in the same cell before (we only
                        // get this call if it was a mixed cell) we do the double
                        // click spawn
                        if ( clickRow == row )
                        {
                            what_happened = 1; // tell it to spawn!
                            lastClick = 0; // prevent a triple click!
                            clickRow = -1;
                        }
                        else
                        {
                            lastClick = event->xbutton.time;
                            clickRow = row;
                        }
                    }
                    else if ( gb && gb->GetType() == gbt_graphics )
                    {     // LTXun26320 04-28-03 MEM
                        what_happened = 1;  // tell it to "spawn"!
                        lastClick = 0;      // prevent a triple click!
                        clickRow = -1;
                    }
                    else
                    {
                        lastClick = event->xbutton.time;
                        clickRow = row;
                    }
                }
            }
            else
            { // select toggle
                if ( !is_folder(tn) )
                {
                    what_happened = -1; // so that we will not spawn
                }
                if ( tn->get_sel() == TF_SELECT_YES )
                    tn->set_sel(TF_SELECT_NO);
                else
                    tn->set_sel(TF_SELECT_YES);
            }
        }
    }

    return( what_happened );
}


/*
 * FUNCTION:    DrawCell
 * PURPOSE:     Draw the squares or circles in the cell.
 */
void Browser::DrawCell(int row, int col )
{
    Widget w = GetWidget();
    GC gc = GetGC(row, col);
    Display *dpy = XtDisplay(w);
    Window win = XtWindow(w);

    if ( win == 0 ) return; // added to get rid of the BadWindow error messages -- didn't work

    int width = 0, height = 0;
    int left = 0, top = 0, right = 0, bottom = 0;
    GetCellLocation(row, col, left, top, right, bottom);

    width = right - left;
    height = bottom - top;

    int what = TF_TREE_FOLDER_CLOSED;  // file, open folder, closed folder
    int level = 1; // level folder depth
    int h2 = 3, fd = -1; // font height, decent statistics, should get them somewhere...

    if ( getDataSource() )
    {  // Get the tree node, genius...
        tree_node *tnx = getDataSource()->get_visible( ss2ds(row) );
        if ( tnx )
        {
            level = tnx->get_level();
            what = tnx->get_state();
        }
        switch ( what )
        { // folder marker selections
            case TF_TREE_FOLDER_NONE :  // ie - FILE
                if ( tnx )
                {
                    graybox * gb = (graybox*)tnx->get_data();
                    if ( gb )
                    {
                        int type = gb->GetType();
                        if ( type == gbt_graphics && graphics_pix != None )
                        {
                            XCopyArea( dpy, graphics_pix, win, gc,
                                       0, 0, 16, 16, // src_ coordinates
                                       left + 4 + ( LEVEL_QUANTA * level ), // dest x
                                       top );  // do icon
                            break;
                        }
                        else if ( type == gbt_pingroup && pin_groups_pix != None )
                        {
                            XCopyArea( dpy, pin_groups_pix, win, gc,
                                       0, 0, 16, 16, // src_ coordinates
                                       left + 4 + ( LEVEL_QUANTA * level ), // dest x
                                       top );  // do icon
                            break;
                        }
                        else if ( type == gbt_calibration && calibration_pix != None )
                        {
                            XCopyArea( dpy, calibration_pix, win, gc,
                                       0, 0, 16, 16, // src_ coordinates
                                       left + 4 + ( LEVEL_QUANTA * level ), // dest x
                                       top );  // do icon
                            break;
                        }
                        else if ( type == gbt_instanceMap && instanceMap_pix != None )
                        {
                            XCopyArea( dpy, instanceMap_pix, win, gc,
                                       0, 0, 16, 16, // src_ coordinates
                                       left + 4 + ( LEVEL_QUANTA * level ), // dest x
                                       top );  // do icon
                            break;
                        }

                        else if ( (type >= gbt_sermap && type <= gbt_pin_sermap) && sermap_pix != None )
                        {
                            XCopyArea( dpy, sermap_pix, win, gc,
                                       0, 0, 16, 16,
                                       left + 4 + ( LEVEL_QUANTA * level ),
                                       top );
                            break;
                        }
                        else if ( type == gbt_pingroup && pin_groups_pix != None )
                        {
                            XCopyArea( dpy, pin_groups_pix, win, gc,
                                       0, 0, 16, 16, // src_ coordinates
                                       left + 4 + ( LEVEL_QUANTA * level ), // dest x
                                       top );  // do icon
                            break;
                        }
                        else if ( type == gbt_pintype && pin_pix != None )
                        {
                            XCopyArea( dpy, pin_pix, win, gc,
                                       0, 0, 16, 16, // src_ coordinates
                                       left + 4 + ( LEVEL_QUANTA * level ), // dest x
                                       top );  // do icon
                            break;
                        }
                        else if ( type == gbt_setup && setup_pix != None )
                        {
                            XCopyArea( dpy, setup_pix, win, gc,
                                       0, 0, 16, 16, // src_ coordinates
                                       left + 4 + ( LEVEL_QUANTA * level ), // dest x
                                       top );  // do icon
                            break;
                        }
                    }
                }

                XSetForeground(dpy, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(dpy)));
                XDrawString(dpy, win, gc,
                            left + 4 + ( LEVEL_QUANTA * level ),
                            top + height - fd - 5,
                            ".", strlen("."));
                break;
            case TF_TREE_FOLDER_CLOSED :
                XSetForeground(dpy, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(dpy)));
                XDrawRectangle( dpy, win, gc,
                                left + (LEVEL_QUANTA * level) + 1,
                                bottom - LEVEL_QUANTA + h2,
                                LEVEL_QUANTA-2,
                                LEVEL_QUANTA-3 );
                XDrawString( dpy, win, gc,
                             left + 4 + (LEVEL_QUANTA * level),
                             top + height - fd - 2,
                             "+", strlen("+"));
                break;
            case TF_TREE_FOLDER_OPENED :
                XSetForeground(dpy, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(dpy)));
                XDrawRectangle( dpy, win, gc,
                                left + (LEVEL_QUANTA * level) + 1,
                                bottom - LEVEL_QUANTA + h2,
                                LEVEL_QUANTA-2,
                                LEVEL_QUANTA-3 );
                XDrawString( dpy, win, gc,
                             left + 4 + (LEVEL_QUANTA * level),
                             top + height - fd - 2,
                             "-", strlen("-"));
                break;
            default :
                break;
        }
    }
}


int Browser::is_folder ( tree_node *target )
{
    if ( target )
        if ( target->get_type() != TF_TREE_FILE ) return True;
    return False;
}

int Browser::is_folder_open ( tree_node *target )
{
    if ( target )
        if ( target->get_type() == TF_TREE_FOLDER )
            if ( target->get_state() == TF_TREE_FOLDER_OPENED ) return True;
    return False;
}

tree_house *Browser::getDataSource ()  // and it will even let you have it back!
{
    return( m_DataSource );
}

/*
 * FUNCTION:    resync_size
 * PURPOSE:     This function synchronizes the sizes of the column.
 */
void Browser::resync_size()
{
    if ( m_DataSource )
    {

        m_DataSource->rebuild_visible();
        int visible_rows = m_DataSource->num_visible(); // get number of expanded datasource rows
        int ss_rows = NRows() ;                         // get the number of rows currently in the
        // spreadsheet

        // calculate the number of rows that can be drawn in the current spreadsheet.
        // this is so that we will always fill up the displayable region on the widget.
        GetRowHeights(&m_row_height, 0, 0);

        if ( m_row_height < 1 )
        {
            m_row_height = 15;
        }
        else m_row_height+=4; // add top and bottom border

        int total_rows = m_widget_height/m_row_height;

        // fake it out
        // if the number of visible rows < the number of rows that will fit in the spreadsheet
        // window area, then reset the visible rows setting to be that of the number of rows that
        // will fit in the spreadsheet
        if ( visible_rows < total_rows )
        {
            visible_rows = total_rows;
        }
        visible_rows++;
        // if we don't have any rows, then just get out of here
        if ( (ss_rows == 0) || (total_rows == 0) )
        {
            return;
        }
        //        fprintf(stderr, "ss2ds(ss_rows) %d, m_row_height %d, m_widget_height %d, visible_rows %d,total_rows %d",
        //                ss2ds(ss_rows), m_row_height, m_widget_height,visible_rows,total_rows);
        // decide whether to shorten or lengthen our spreadsheet presentation
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet

        if ( visible_rows > ss2ds(ss_rows) )
        {
            InsertRows(visible_rows - ss2ds(ss_rows), NRows()-1,
                       False, 0, NULL, True); // ad them at the end.
            //            fprintf(stderr, "insert %d \n", visible_rows - ss2ds(ss_rows));
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss2ds(ss_rows) > visible_rows )
        {
            if ( visible_rows != 0 )
            {
                DeleteRows(ss2ds(ss_rows) - visible_rows, 0, False, 0, NULL, True); // remove them from row 0?
                //                fprintf(stderr, "delete %d \n", ss2ds(ss_rows) - visible_rows);
            }
        }
        // make sure that we are at least as wide as the pane size
        if ( m_pane_width > m_text_length ) m_min_col_width = m_pane_width;
        SetColMinWidth(m_min_col_width, False, 0, INT_MAX, True, True);
    }
}

void Browser::sort_folder ( tree_node *target )
{
    if ( m_DataSource )
    {
        if ( is_folder(target) )
        {
            int numchildren = m_DataSource->num_folder_children( target ); // returns 0!!!
            sort_node *bunch = m_DataSource->get_folder_children( target ); // grab children in flat array

            if ( m_sort_function == NULL )
            {
                m_sort_function = sort_treenodes_asc_alpha;
            }

            qsort( (void*)bunch, numchildren, sizeof(sort_node), m_sort_function );  // sort by name

            m_DataSource->post_sort( target, numchildren, bunch );
        }
    }
}

const char *Browser::get_object_name ( void *objectx )  // penetrate hidden object data.
{
    datablob *xxn = NULL;
    graybox *gbx = (graybox *)objectx;
    if ( gbx )
        xxn = gbx->GetObject();
    if ( xxn )
      return( xxn->get_namm() );
    else return NULL;
}

/*
 * FUNCTION:    NodeMatch
 * PURPOSE:     Given 2 tree nodes, determine if they match.
 *
 *  Note:       Nodes match if they are at the same level, have the
 *              same parent and have the same name.
 */
Boolean NodeMatch(tree_node *tn_a, tree_node *tn_b)
{
    Boolean isMatch = False;

    // are we at the same level?
    if ( tn_a && tn_b
         && (tn_a->get_level() == tn_b->get_level()) )
    {
        graybox * gb_a = (graybox *)tn_a->get_data();
        graybox * gb_b = (graybox *)tn_b->get_data();

        if ( gb_a && gb_b )
        {
            datablob *db_a = (datablob *)gb_a->GetObject();
            datablob *db_b = (datablob *)gb_b->GetObject();

            // do the base symbol pointers point at the same thing?
            if ( db_a && db_b && (db_a->get_base() == db_b->get_base()) )
            {
                const char *str_a = db_a->get_namm();
                const char *str_b = db_b->get_namm();

                // are the object strings the same?
                if ( str_a && str_b && (strcmp(str_a, str_b) == 0 ) )
                {
                    tree_node *parent_a = tn_a->get_parent();
                    tree_node *parent_b = tn_b->get_parent();

                    // since we don't allow duplicates,
                    // hopefully, this rules out most false positives
                    // note that this isn't a complete/generic solution
                    if ( parent_a && parent_b )
                    {

                        graybox * gb_parent_a = (graybox *)parent_a->get_data();
                        graybox * gb_parent_b = (graybox *)parent_b->get_data();

                        if ( gb_parent_a && gb_parent_b )
                        {
                            datablob *db_parent_a = (datablob *)gb_parent_a->GetObject();
                            datablob *db_parent_b = (datablob *)gb_parent_b->GetObject();

                            // do the parent base symbol pointers point at the
                            // same thing?
                            if ( db_parent_a && db_parent_b )
                            {
                                isMatch = (db_a->get_base() == db_b->get_base());
                            }
                        }
                    }
                }
            }
        }
    }
    return isMatch;
}

/*
 * FUNCTION:    setPath
 * PURPOSE:     This function locates the target node row relative to the spreadsheet
 *              Once found, it uses that row number to set the spreadsheet's entry
 *              cell.
 *
 *              Note: if the target node is not found, the spreadsheet's entry cell
 *              is set to row 0
 */
void Browser::setPath( tree_node *target, graybox_type gbt_type )
{
    int row = 0;
    int save_row = 0;
    bool foundSerMap = false;
    int num_visible = m_DataSource->num_visible();
    tree_node *root = m_DataSource->get_root_node();

    if ( target && target != root )
    {
        for ( row = 0; row < num_visible; row++ )
        {
            tree_node *ck = m_DataSource->get_visible( row );
            if ( (ck) && (ck == target) )
            {
                save_row = row;
                if ( is_folder_open(ck) )
                {
                    switch ( gbt_type )
                    {
                        case gbt_calibration:
                            row += 1;
                            break;
                        case gbt_instanceMap:
                            row += 2;
                            break;
                        case gbt_graphics:
                            row += 3;
                            break;
                        case gbt_sermap:
                        case gbt_pin_sermap:
                        case gbt_site_sermap:
                        {
                            m_DataSource->folder_open( ck );
                            // Move to "Serialzation Map" node
                            tree_node *childNode = (tree_node *)ck->get_child();
                            graybox *targetData = (graybox *)target->get_data();
                            const char *targetName = targetData->get_namm();
                            while (childNode) {
                                row++;
                                graybox *childData = (graybox *)childNode->get_data();
                                if (strcmp(childData->get_namm(), "Serialization Map") == 0)
                                {
                                    m_DataSource->folder_open(childNode);
                                    m_DataSource->rebuild_visible();
                                    RedrawAll();

                                    tree_node *smNode = (tree_node *)childNode->get_child();
                                    while (smNode) {
                                        row++;
                                        graybox *smData = (graybox *)smNode->get_data();
                                        if (strcmp(targetName,  EV_NS(smData->get_namm())) == 0) {
                                            foundSerMap = true;
                                            break;
                                        }
                                        smNode = (tree_node *)smNode->get_next();
                                    }
                                    break;
                                }
                                childNode = (tree_node *)childNode->get_next();
                            }
                            if (!foundSerMap)  // not find the matching one, stay at top
                                row = save_row;
                        }
                        break;
                    }
                }
                break; // We found it!
            }
        }
        if ( row == num_visible )
        {
            // drats! we didn't find it
            row = 1;
        }
    }
    ChangeEntryCell(ds2ss(row), 0);

    // open the folder that we found or settled on
    // tree_node * node = m_DataSource->get_visible(row);
    // m_DataSource->folder_open(node);
}

/*
 * FUNCTION:    ss2ds
 * PURPOSE:     Because the browser handles its own column heading, we need to remove
 *              the extra row to deal with it. This function allows us to make that
 *              conversion in one place.
 */
int Browser::ss2ds( int ss_row )
{
    return ss_row-1;
}

/*
 * FUNCTION:    ds2ss
 * PURPOSE:     Because the browser handles its own column heading, we need to add
 *              the extra row to deal with it. This function allows us to make that
 *              conversion in one place.
 */
int Browser::ds2ss( int ds_row )
{
    return ds_row+1;
}

/*
 * FUNCTION:    Expand
 * PURPOSE:     Expands (opens) all of the folders
 */
void Browser::Expand()
{
    set_watch_cursor (XtWindow ( mainWindow ), "Expanding...");
    if ( m_DataSource )
    {
        m_DataSource->open_all_folders();
    }
    resync_size();
    RedrawAll();
    reset_tool_cursor (XtWindow ( mainWindow ), " ");
}
/*
 * FUNCTION:    Collapse
 * PURPOSE:     Collapses (closes) all of the folders
 */
void Browser::Collapse()
{
    set_watch_cursor (XtWindow ( mainWindow ), "Collapsing...");
    if ( m_DataSource )
    {
        m_DataSource->close_all_folders();
    }
    resync_size();
    ChangeEntryCell(1, 0);
    RedrawAll();
    reset_tool_cursor (XtWindow ( mainWindow ), " ");
}
/*
 * FUNCTION:    Sort
 * PURPOSE:     Uses the selected sorting algorithm to sort the folders
 */
void Browser::Sort( Boolean reReadData )
{
    int row = 0, col = 0;
    tree_node *curr_node = NULL;
    tree_node *last_match = NULL;
    graybox_type gbt_type = gbt_none;

    set_watch_cursor (XtWindow ( mainWindow ), "Sorting...");
    EntryCell(row, col);

    curr_node = m_DataSource->get_visible(ss2ds(row));
    if ( curr_node )
    {
        graybox * gb = (graybox*)curr_node->get_data();
        if ( gb )
        {
            gbt_type = gb->GetType();
        }
        if ( curr_node->get_type() == TF_TREE_FILE )
        {
            curr_node = curr_node->get_parent();
        }
    }

    if ( reReadData )
    {

        // this code was taken mainly from load_basesymbol and ResyncObject
        // we have to re-read the data because we don't know what the
        // natural order was. This is the only way to do it at this time.
        tree_node *rooty = NULL;
        graybox *gb = NULL;

        tree_house * new_ds = (tree_house*)new gb_tree_house;
        tree_house * old_ds = m_DataSource;
	//spr:161388 - Klocwork (RNPD.DEREF)
        if ( new_ds /*&& old_ds */)
        {

            new_ds->rebuild_visible(); // unravel threads.
            rooty = m_DataSource->get_root_node();
            if ( rooty != NULL )
            {
                gb = new graybox((graybox*)rooty->get_data());
            }

            // be carefull to check that the base pointer isn't NULL.
            // We use a NULL base pointer to clean things out.
            if ( gb != NULL )
            {
                m_DataSource = new_ds;
                UpdateStatus("Unsorting... This may take a minute.");
                defolder_obj1 ( rooty, NULL );
                delete gb;

                // clean up of visible stuff
                new_ds->rebuild_visible(); // unravel threads.
                new_ds->close_all_folders();

                // now that we've re-read the data, figure out who was open
                // and who was closed
                tree_node *new_node = NULL, *old_node = NULL;
                int new_ii, num_new = old_ds->num_folders();
                int old_ii, num_old = new_ds->num_folders();
                // here we go...
                for ( new_ii=0; new_ii<num_new; new_ii++ )
                {
                    new_node = new_ds->get_folder_node(new_ii);
                    if ( new_node )
                    {
                        for ( old_ii = 0; old_ii<num_old; old_ii++ )
                        {
                            old_node = old_ds->get_folder_node(old_ii);
                            if ( NodeMatch(new_node, old_node) )
                            {
                                // we've got a winner! Copy the old state to the
                                // new node
                                new_node->set_state(old_node->get_state());

                                // now check to see if this is the current node
                                if ( curr_node == old_node )
                                {
                                    last_match = new_node; // we'll finish this later
                                }
                                break; // go to next new node
                            }
                        }
                    }
                }
            }
            else
            {
                old_ds = new_ds;
            }
            // get rid of the old ds
            if ( old_ds ) delete old_ds;
        }
    }
    else
    {
        // since there is no new data, last_match will be the curr_node
        last_match = curr_node;
        // sort thread, active, wft folders
        graybox *booya = NULL;
        int ff = m_DataSource->num_folders();
        if ( ff )
        { // scan only folders, sort some of them
            tree_node *folderx = m_DataSource->get_folder_node( 0 );
            if ( folderx )
            {
                sort_folder( folderx );
            }
        }
    }
    m_DataSource->rebuild_visible();
    // even if last_match wasn't found, then we need to actively set the
    // entry cell
    setPath (last_match, gbt_type );
    RedrawAll();
    reset_tool_cursor (XtWindow ( mainWindow )," ");
}

/*
 * FUNCTION:    AdvanceSeekCell
 * PURPOSE:     advances the seek position based upon the value of the search
 *              direction. This function interacts with NextSeekPosition to
 *              properly skip multiple finds in a single cell.
 */
void Browser::AdvanceSeekCell( int dir )
{
    if ( seek_right != INT_MAX )
    {
        if ( !dir )
        {
            seek_pos = SEARCH_CELL_END;
        }
        else
        {
            seek_pos = SEARCH_CELL_BEGIN;
        }
    }
}
/*
 * FUNCTION:    ResetSeekPosition
 * PURPOSE:     overrides the spreadsheet interface's ResetSeekPosition so
 *              that the start position is at the entry cell.
 */
void Browser::ResetSeekPosition()
{
    EntryCell( seek_row, seek_col );
    seek_pos=0;    // seed current locus
    seek_top=0;    // limit range top
    seek_bottom = INT_MAX; // limit range bottom
    seek_left=0;   // limit range left side
    seek_right= INT_MAX;   // limit range right side
}
/*
 * FUNCTION:   SetMenuSelected
 * PURPOSE:    Wrapper so it it easier to use from static functions.
 */
void Browser::SetMenuSelected( int menu_number, int item_no, Boolean bSet )
{
    m_menu_control->set_menu_toggle( menu_number, item_no, bSet );
}
/*
 * FUNCTION:   menu_1
 * PURPOSE:    Handles the browser's menu.
 *
 * menu_control->add_menu_entry( 0, XmTITLE  );       // Row menu title    -0-
 * menu_control->add_menu_entry( 0, XmSEPARATOR );                         -1-
 * menu_control->add_menu_entry( 0, XmRADIOBUTTON );   // Unsorted           2
 * menu_control->add_menu_entry( 0, XmRADIOBUTTON );   // Ascending          3
 * menu_control->add_menu_entry( 0, XmRADIOBUTTON );   // Descending         4
 * menu_control->add_menu_entry( 0, XmSEPARATOR );                         -5-
 * menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // Expand All         6
 * menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // Collapse All       7
 */
void Browser::menu_1 ( Widget widget, XtPointer client_data, XmAnyCallbackStruct *  )
{
    std::intptr_t item_no  = reinterpret_cast<std::intptr_t>(client_data);
    Browser * browser =(Browser *) evm_get_info_pointer(widget);
    if ( browser == NULL )
    {
        return;
    }
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "Browser::menu_1 ( item = %d)",
                item_no );

    switch ( item_no )
    {
        case 0:  break; //  title -- no action required
        case 1:  break; // separator -- no action required
        case 2: //Unsorted...
            {
                browser->SetMenuSelected(0, 2, True);
                browser->SetMenuSelected(0, 3, False);
                browser->SetMenuSelected(0, 4, False);
                browser->m_sort_function = sort_treenodes_none;
                browser->Sort(True);
            }
            break;
        case 3: // ascending
            {
                browser->SetMenuSelected(0, 2, False);
                browser->SetMenuSelected(0, 3, True);
                browser->SetMenuSelected(0, 4, False);
                browser->m_sort_function = sort_treenodes_asc_alpha;
                browser->Sort(False);
            }
            break;
        case 4: //descending
            {
                browser->SetMenuSelected(0, 2, False);
                browser->SetMenuSelected(0, 3, False);
                browser->SetMenuSelected(0, 4, True);
                browser->m_sort_function = sort_treenodes_des_alpha;
                browser->Sort(False);
            }
            break;
        case 5: break;// separator -- no action required
        case 6: //Expand
            {
                browser->Expand();
            }
            break;
        case 7://Collapse
            {
                browser->Collapse();
            }
            break;
    }
}


void Browser::PostBGMenu(int row, int col, XEvent *event )
{

  //UpdateStatus(" ");

    // right now, we only support doing the menu from the
    // row heading.
    if ( (row == -1 && col == -1)|| (m_menu_control == NULL)
         || (row != 0) )
    {
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
        return;
    }

    // ok, now display the menu....
    m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event );
}

/*
 * FUNCTION:    createSheetMenu
 * PURPOSE:     This function creates the generic pop-up menu system
 */

evm_multimenu * Browser::createSheetMenu()
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( 0, "browserMenu", (XtCallbackProc) Browser::menu_1 );

    menu_control->add_menu_entry( 0, XmTITLE );        //  string cells
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmRADIOBUTTON );  // no sort
    menu_control->add_menu_entry( 0, XmRADIOBUTTON );  // Alpha ascending
    menu_control->add_menu_entry( 0, XmRADIOBUTTON );  // Alpha descending
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // expand
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // collapse

    return menu_control;
}

void Browser::defolder_obj1 ( tree_node *parent, void * ) // an adapterboard
{
    tree_node *e1 = NULL, *base_folder = NULL;
    tree_node *main_editor = NULL, *child_editor = NULL, *sermap_editor = NULL;
    datablob *internal_data = NULL, *child_data = NULL;;
    graybox  *wrapper = NULL, *child_wrapper = NULL;
    int nodet = TF_TREE_FOLDER;
    const char *pname = NULL;

    SharedMemory::lock shmLock;

    if ( pname == NULL ) pname = "Test Program";
    parent = m_DataSource->create_root (pname);
    internal_data = new datablob( pname, EV_NOTHING, NULL ); // make a blank-empty thing.
    wrapper = new graybox( gbt_testprog, internal_data );
    parent->set_data ( (void*)wrapper );
    base_folder = parent;

    // add our special items....
    // first create the datablob to hold our data
    //                   display name, obj type, object
    internal_data = new datablob ( "Pin Groups", EV_NOTHING, NULL );
    // wrap this up for the browser
    wrapper = new graybox( gbt_pingroup,  internal_data);
    // now create the tree node to hold the datablob
    main_editor = m_DataSource->create_node ( TF_TREE_FILE, (void*)wrapper);
    // put the node into the current folder.
    m_DataSource->into_folder_last( main_editor, base_folder );

    // first create the datablob to hold our data
    internal_data = new datablob ( "Pin Types", EV_NOTHING, NULL );
    // wrap this up for the browser
    wrapper = new graybox( gbt_pintype,  internal_data);
    // now create the tree node to hold the datablob
    main_editor = m_DataSource->create_node ( TF_TREE_FILE, (void*)wrapper);
    // put the node into the current folder.
    m_DataSource->into_folder_last( main_editor, base_folder );

    // first create the datablob to hold our data
    internal_data = new datablob ( "Setup", EV_NOTHING, NULL );
    // wrap this up for the browser
    wrapper = new graybox( gbt_setup,  internal_data);
    // now create the tree node to hold the datablob
    main_editor = m_DataSource->create_node ( TF_TREE_FILE, (void*)wrapper);
    // put the node into the current folder.
    m_DataSource->into_folder_last( main_editor, base_folder );

    //// find the adapterboards in the system
    BaseSymbol *obj_list[MAX_EV_OBJECTS];
    int count = 0, ii= 0;
    int objects = 0, num = 0;

    for ( num = 0; num<MAX_EV_OBJECTS; num++ ) obj_list[num] = NULL;
    objects = EV_GetObjectPtrList( obj_list, MAX_EV_OBJECTS, EV_LOADBOARD, NULL, (boolean)FALSE );

    for ( ii=0; ii<objects; ii++ )
    {
        BaseSymbol *symbol = obj_list[ii];
        const char *name = symbol->GetName();
        if ( name != NULL )
        {
            // first create the datablob to hold our data
            internal_data = new datablob ( name,(int)EV_LOADBOARD, (void*)symbol );
            wrapper = new graybox( gbt_adapter,  internal_data);
            main_editor = m_DataSource->create_node ( TF_TREE_FOLDER, (void*)wrapper);
            m_DataSource->into_folder_last( main_editor, base_folder );

            // first create the datablob to hold our data
            internal_data = new datablob ( name,(int)EV_LOADBOARD, (void*)symbol );
            child_data = new datablob ("Calibration", (int)EV_NOTHING, (void*)NULL ); // make data node
            child_wrapper = new graybox( gbt_adapter, internal_data, gbt_calibration, child_data );
            child_editor = m_DataSource->create_node ( TF_TREE_FILE, (void*)child_wrapper );
            m_DataSource->into_folder_last( child_editor, main_editor );

            // first create the datablob to hold our data
            internal_data = new datablob ( name,(int)EV_LOADBOARD, (void*)symbol );
            child_data = new datablob ("Instance Map", (int)EV_NOTHING, (void*)NULL ); // make data node
            child_wrapper = new graybox( gbt_adapter, internal_data, gbt_instanceMap, child_data );
            child_editor = m_DataSource->create_node ( TF_TREE_FILE, (void*)child_wrapper );
            m_DataSource->into_folder_last( child_editor, main_editor );


            // first create the datablob to hold our data
            internal_data = new datablob ( name,(int)EV_LOADBOARD, (void*)symbol );
            child_data = new datablob ("Graphics", (int)EV_NOTHING, (void*)NULL ); // make data node
            child_wrapper = new graybox( gbt_adapter, internal_data, gbt_graphics, child_data );
            child_editor = m_DataSource->create_node ( TF_TREE_FILE, (void*)child_wrapper );
            m_DataSource->into_folder_last( child_editor, main_editor );

            // first create the datablob to hold our data
            internal_data = new datablob ( name, (int)EV_LOADBOARD, (void *)symbol );
            child_data = new datablob ("Serialization Map", (int) EV_NOTHING, (void *)NULL );
            child_wrapper = new graybox( gbt_adapter, internal_data, gbt_sermap, child_data );
            sermap_editor = m_DataSource->create_node (TF_TREE_FOLDER, (void *)child_wrapper );
            m_DataSource->into_folder_last( sermap_editor, main_editor );

            Loadboard *lb = (Loadboard *)symbol;
            int numSerMaps = lb->NumOfSerMaps();
            for (int jj = 0; jj < numSerMaps; jj++ )
            {
                UTL_SerMap *sm = lb->GetSerMap(jj);
                const char *smName = sm->GetName();
                internal_data = new datablob( smName, (int)EV_SERMAP, (void *)sm);
                if (sm->GetType() == UTL_SerMap::SITES_ONLY)
                    wrapper = new graybox( gbt_site_sermap, internal_data );
                else if (sm->GetType() == UTL_SerMap::PINS_AND_SITES)
                    wrapper = new graybox( gbt_pin_sermap, internal_data );
                else
                    continue;
                /*
                else
                    wrapper = new graybox( gbt_sermap, internal_data );
                */
                child_editor = m_DataSource->create_node (TF_TREE_FILE, (void *)wrapper );
                m_DataSource->into_folder_last( child_editor, sermap_editor );
            }
        }
    }
}


void Browser::clear_no_sem() // 88214 object overlay work
{
  if ( m_DataSource ) // remove datasource
    m_DataSource->Zap();

  // resync size-ish the screen
  int visible_rows = m_DataSource->num_visible(); // get number of expanded datasource rows
  int ss_rows = NRows(); // get the number of rows currently in the sheet
  GetRowHeights(&m_row_height, 0, 0);

  if ( m_row_height < 1 ) m_row_height = 15;
  else m_row_height+=4; // add top and bottom border
  int total_rows = m_widget_height/m_row_height;
  if ( visible_rows < total_rows )  visible_rows = total_rows;

  visible_rows++;
  if ( (ss_rows == 0) || (total_rows == 0) ) return;

  if ( visible_rows > ss2ds(ss_rows) )
    {
      InsertRows(visible_rows - ss2ds(ss_rows), NRows()-1, False, 0, NULL, True);
    }
  else if ( ss2ds(ss_rows) > visible_rows )
    {
      if ( visible_rows != 0 )
	DeleteRows(ss2ds(ss_rows) - visible_rows, 0, False, 0, NULL, True); // remove them from row 0?
    }
  if ( m_pane_width > m_text_length ) m_min_col_width = m_pane_width;
  SetColMinWidth(m_min_col_width, False, 0, INT_MAX, True, True);
  RedrawAll();
}

/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************

             S H E E T E D I T O R ------------ S t a r t s   H e r e !

**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/

void SheetDetail::Refresh(int )
{
    resync_size();
    RedrawAll();
}
/*
 * FUNCTION:    ~SheetEditor
 * PURPOSE:     Typical destructor
 */
SheetEditor::~SheetEditor()
{
    if (m_Name) {
        delete [] m_Name;
    }
    m_Name = NULL;
}

SheetEditor::SheetEditor(  Widget sheet, Widget eform )
: SheetDetail( eform  ),
m_Name (NULL)
{
    m_Name = SHStrDup( "" );
    if ( sheet )
    {
        XtAddCallback ( sheet, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );
        XtAddCallback ( sheet, spreadsheetNlosingFocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );
    }
}
SheetEditor::SheetEditor( Arg args[], Cardinal ac,  Widget sheet, Widget eform,
                          const char * EditorName, const char ** ColumnHeadings,
                          int rows, int cols )
: SheetDetail( args, ac, sheet, eform, ColumnHeadings, rows, cols, SH_HEADING_STRING_LIST ),
m_Name (NULL)
{
    m_Name = SHStrDup( EditorName );
    if ( sheet )
    {
        XtAddCallback ( sheet, spreadsheetNfocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );
        XtAddCallback ( sheet, spreadsheetNlosingFocusCallback, (XtCallbackProc)UpdateUI_cb, NULL );
    }
}



void SheetEditor::UpdateDisplay()
{
    resync_size();
    RedrawAll();

}

/*
 * FUNCTION:    AdvanceSeekCell
 * PURPOSE:     advances the seek position based upon the value of the search
 *              direction. This function interacts with NextSeekPosition to
 *              properly skip multiple finds in a single cell.
 */
void SheetEditor::AdvanceSeekCell(int dir)
{
    if ( seek_right != INT_MAX )
    {
        if ( !dir )
        {
            seek_pos = SEARCH_CELL_END;
        }
        else
        {
            seek_pos = SEARCH_CELL_BEGIN;
        }
    }
}
/*
 * FUNCTION:    ResetSeekPosition
 * PURPOSE:     overrides the spreadsheet interface's ResetSeekPosition so
 *              that the start position is at the entry cell.
 */
void SheetEditor::ResetSeekPosition ()
{
    EntryCell(seek_row, seek_col);
    seek_pos=0;    // seed current locus
    seek_top=0;    // limit range top
    seek_bottom = INT_MAX; // limit range bottom
    seek_left=0;   // limit range left side
    seek_right= INT_MAX;   // limit range right side
}



/*
 * FUNCTION:    ~SheetDetail
 * PURPOSE:     Typical destructor
 */
SheetDetail::~SheetDetail()
{
    // delete each one of the column headings first. Then delete the final
    // array.
    int ii = 0;
    if (m_Column_Headings) {
        while (m_Column_Headings[ii] != NULL) {
            delete [] m_Column_Headings[ii];//104427 10-18-2005 MEM
            ii++;
        }
        delete [] m_Column_Headings;
    }
    m_Column_Headings = NULL;

    if (m_menu_control) {
        delete  m_menu_control;
        m_menu_control = NULL;
    }
}

/*
 * FUNCTION:    SheetDetail contructor
 * PURPOSE:     Plain do nothing editor. Mainly for the SplashFrame
 */
SheetDetail::SheetDetail ( Widget eform  )
:
m_editor_form (eform),
m_cmdTextWidget (NULL),
m_row_height (0),
m_min_col_width (0),
m_Column_Headings (NULL),
m_widget_height (0),
m_menu_control (NULL),
m_expression_display (0)
{
}
/*
 * FUNCTION:    SheetDetail contructor
 * PURPOSE:     The SheetEditor class requires the initial set-up be fully defined.
 *              We won't be resizing the rows, but we will specify the number
 *              of initial columns and their headings. We actually associate the
 *              spreadsheet, horizontal, and veritical scroll bars to the page.
 *
 *              Additionally, the SheetEditor ignores the root. All row references are
 *              to the nodes. Therefore, many of the TreeEditor calls are overridden to
 *              allow us to ignore the root by mapping the spreadsheet row to the
 *              correct data source row.
 *
 *              NOTE: This constructor leaves the object unmanaged (hidden). To view it,
 *              simply call SetViewable(True)
 */
SheetDetail::SheetDetail ( Arg args[], Cardinal ac,  Widget sheet, Widget eform,
                           const char ** ColumnHeadings, int rows, int cols,
                           shHeadings type )
:
m_editor_form (NULL),
m_cmdTextWidget (NULL),
m_row_height (0),
m_min_col_width (0),
m_Column_Headings (NULL),
m_widget_height (0),
m_menu_control (NULL),
m_expression_display (0)
{
    int ii = 0;
    Dimension width = 17;
    Dimension height = 17;

    m_row_height = 18; // this will be redone when we have more information

    // the name of our sheet interface is the same as our sheet
    if ( sheet )
    {

        // determine the size of the sheet. That will be our initial column size
        // if this is too big or we have more than one column, then we'll update it
        // later when we know more. Of course, this measurement is in pixels.
        XtVaGetValues ( sheet, XmNwidth, &width, XmNheight, &height, NULL );
        width -= TREE_BORDER;
        m_widget_height = height;

        // protect ourselves from 0
        if ( cols <= 0 )
        {
            cols = 1;
        }
        if ( rows <= 0 )
        {
            // reset the rows to be the number of rows that can fit in the sheet area
            //  rows = m_widget_height/m_row_height;
            rows = 1;
        }

        // because the single column browser has problems with jitter when
        // it has a scrollbar, reduce the size of the column slightly to take
        // the scrollbar into account
        if ( cols > 1 )
        {
            width += TREE_BORDER;
        }
        m_min_col_width = width/cols; // this may need a little adjustment based upon the
        // size of scroll bars or whatever
        editorInit( ColumnHeadings, rows, cols, type );

        // first associate the spreadsheet interface (this object) with the sheet
        // widget
        XtVaSetValues ( sheet,
                        spreadsheetNinterface, this,
                        NULL );

        // associate the UI widgets with our TreeEditor
        XtSetValues ( sheet, args, ac);

        // add a handler to keep the width of the spreadsheet in sync. with the
        // width of the controlling window
        XtAddEventHandler ( sheet, StructureNotifyMask, False,
                            (XtEventHandler)editor_structure_handler, (XtPointer)this );
        m_cmdTextWidget = NULL;
        m_editor_form = eform;

        // save the entry widget for showing/hiding
        XtVaGetValues(sheet, spreadsheetNtextEntryWidget, &m_cmdTextWidget, NULL);
    }
    SetViewable(False);
}
/*
 * FUNCTION:    editorInit
 * PURPOSE:     Does the work of the initialization. virtualized so it can be custom-
 *              ized
 *
*/
void SheetDetail::editorInit( const char ** headings, int rows, int cols,
                              shHeadings type )
{
    int nn = 0;
    int width = 0;

    // fprintf (stderr,  "MEM - TODO: Calculate the height of the row based on selected font!\n" );
    m_row_height = 18;

    // fill out our basic spreadsheet
    SetDimensions( rows, cols );
    SetRowHeading( type );
    SetColMinWidth( m_min_col_width, True );

    // because of the resync_size implementation, we need to save our column headings
    // here. If there are no headings, then we need to tell the spreadsheet widget
    // that there are no headings
    if ( headings )
    {
        // this could be replaced with char_list
        m_Column_Headings = new char*[cols + 1];
        for ( nn = 0; nn < cols; nn++ )
        {
            m_Column_Headings[nn] = SHStrDup(headings[nn]);
        }
        m_Column_Headings[cols] = NULL; // null terimated array of strings
        SetColHeadings((const char **)m_Column_Headings);
    }
    else
    {
        SetColHeading( SH_NO_HEADING );
    }

    // set the adjustment for the indentation of the tree's rows. Each level indents
    // by LEVEL_QUANTA
    for ( nn = 0; nn<NUM_ESTYLES; nn++ )
    {
        m_estyles[nn].changeBaseStyle(SH_STY_MIXED);
        m_estyles[nn].changeTextLocation(LEVEL_QUANTA + ( LEVEL_QUANTA * nn) + 4 /* left */,
                                         0 /* top */, 0 /* right */, 0 /* bottom */);
    }
    SetStyles(m_estyles, NUM_ESTYLES );

    // if left to its own devices, the spreadsheet widget will cut off the top
    // smidgon of our boxes in the tree. We wait until after the display as this
    // has no effect until it is first drawn.
    SetRowHeight(m_row_height, TRUE);


}
/*
 * FUNCTION:    Unhide
 * PURPOSE:     Show hidden Columns
 */
void SheetDetail::Unhide( int begin, int end, Boolean suppressRedraw )
{
    if ( begin == end && begin == -1 )
    {
        ShowAllHidden( suppressRedraw );
    }
    else
    {
        ShowCols(begin, end, suppressRedraw);
    }

    UpdateColumnWidths( suppressRedraw, True );
}


void SheetDetail::InsertUndoEvent( SHUndoEvent * undoEvent, int row, int col,
                                   const char *new_string, int add_row )
{
    if ( undoEvent )
    {

        // Specialized UNDO support:
        int groupId = undoEvent->GetGroupId();
        shStoreOpType opType = StoreOpType();

        // do not do this operation if it is an undo operation or you'll
        // go in circles!
        if ( groupId != -1 && opType != SH_UNDO )
        {
            // get the old value for comparison... this way we know if
            // we're an add'n or a subtract'n
            char * old_value = FetchCellText(row, col, False, False);
            if ( old_value )
            {
                // if this thinks that it is a single op change,
                // then kick it in the head and make it think again!
                // this is necessary so that our add/subtract of the
                // buspin rows are attached to the text cell entry
                if ( groupId == 0 )
                {
                    groupId = SharedUndoList.GetUndoGroupID();
                    undoEvent->SetGroupId( groupId );
                }
                char * tmp_string = NULL;
                if ( undoEvent->GetLabel() == LABEL_WITH_CONTENT )
                {
                    if ( new_string && new_string[0] )
                    {
                        tmp_string = new char[strlen(new_string) + 10];
                        sprintf(tmp_string, "\"%s\"", new_string);
                    }
                    else
                    {
                        tmp_string = new char[25];
                        sprintf(tmp_string, "Clear");
                        add_row = 0;
                    }
                }

                const char *label = tmp_string ? tmp_string : undoEvent->GetLabel();
                SharedUndoList.AddOp(new simpleOp( this, row, col, old_value,
                                                   new_string, Explorer->GetLocator(),
                                                   groupId, label, add_row ),
                                     False);
                if ( tmp_string )
                {
                    delete [] tmp_string;
                }
                undoEvent->SetDone(True); // skip it
                delete [] old_value;
                old_value = NULL;
            }
        }
    }
}

char ** Browser::GetLocator()
{
    char ** trl = NULL;
    int row, col;
    graybox * gb = NULL;

    EntryCell(row, col);
//    fprintf(stderr, "GetLocator(%d, %d)\n", row, col);
    tree_node * tn = m_DataSource->get_visible(ss2ds(row));
    if ( tn )
    {
        trl = new char*[MAX_TRL];
        if ( trl )
        {
            for ( int i = 0; i < MAX_TRL; i++ )
            {
                trl[i] = NULL;
                if ( tn )
                {
                    gb = (graybox*)tn->get_data();

                    if ( gb )
                    {
                        trl[i] = SHStrDup(gb->get_namm());
                    }
                    tn = tn->get_parent();
                }
            }
        }
    }

    return trl;
}


/*
 * FUNCTION:    UpdateSheetDimensions
 * PURPOSE:     Update the minimum column width and the total row display for
 *              the tree and its container widget.
 */
void SheetDetail::UpdateSheetDimensions( int width, int height )
{
    m_min_col_width = width;
    m_widget_height = height;
    UpdateColumnWidths( True, False );
    resync_size();
}

/*
 * FUNCTION:    editor_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to
 */
void SheetDetail::editor_structure_handler( Widget /*widget*/, XtPointer data, XEvent *event )
{
    SheetDetail *editor = NULL;

    switch ( event->type )
    {
        case ConfigureNotify :
            editor = (SheetDetail*)data;
            if ( editor )
            {
                // spread the size evenly over the number of columns
                int cols = editor->NCols();
                int width = event->xconfigure.width - TREE_BORDER;

                if ( cols > 1 )
                {
                    width = event->xconfigure.width/cols;
                }
                editor->UpdateSheetDimensions( width, event->xconfigure.height );


            }
            break;
        default:
            break;
    }
}

/*
 * FUNCTION:    resync_size
 * PURPOSE:     This function synchronizes the sizes of the column.
 */
void SheetDetail::resync_size()
{
}

/*
 * FUNCTION:    get_eform
 * PURPOSE:     returns the page's editor form
 */
Widget SheetDetail::get_eform()
{
    return m_editor_form;
}

/*
 * FUNCTION:    IsSheetViewable
 * PURPOSE:     Returns True if the object is managed, False otherwise.
 */
int SheetDetail::IsSheetViewable()
{
    if ( get_eform() )
        return( XtIsManaged(get_eform()) );
    else return False;
}

/*
 * FUNCTION:    SetViewable
 * PURPOSE:     Causes the page to be managed if value is True, unmanaged if False.
 */
void SheetDetail::SetViewable ( int value )
{
    if ( get_eform() )
    {
        if ( value )
        {
            XtManageChild( get_eform() );
        }
        else
        {
            XtUnmanageChild( get_eform() );
        }
    }
}

/*
 * FUNCTION:    ShowFormulaBar
 * PURPOSE:     Causes the formula bar to be shown
 */
void SheetDetail::ShowFormulaBar()
{
    Widget sheet = GetWidget();
    Widget window = NULL;

    if ( sheet )
    {
        window = XtParent(sheet);
        if ( m_cmdTextWidget )
        {
            XtVaSetValues(m_cmdTextWidget, XmNheight, 34, NULL);
        }
        if ( window )
        {
            XtVaSetValues(window, XmNtopOffset, 38, NULL);
        }
        XtVaSetValues( sheet, spreadsheetNtextEntryWidget, m_cmdTextWidget,  NULL );
    }
}

/*
 * FUNCTION:    HideFormulaBar
 * PURPOSE:     Causes the formula bar to be hidden
 */
void SheetDetail::HideFormulaBar()
{
    Widget sheet = GetWidget();
    Widget window = NULL;

    if ( sheet )
    {
        window = XtParent(sheet);
        if ( m_cmdTextWidget )
        {
            XtVaSetValues(m_cmdTextWidget, XmNheight, 1, NULL);
        }
        if ( window )
        {
            XtVaSetValues(window, XmNtopOffset, 4, NULL);
        }
        XtVaSetValues( sheet, spreadsheetNtextEntryWidget, NULL,  NULL );
    }
}


/*************************************************************************************
**************************************************************************************

             AdaptersPage (pin spreadsheet) ------------ S t a r t s   H e r e !

**************************************************************************************
*************************************************************************************/

namespace {
    // Replace the single call to edit_paste with logic to clear target cells, ensure enough rows, then pastes
    void adapters_paste_with_clear_and_expand(Widget& widget, XtPointer client_data)
    {
        AdaptersPage* spreadsheet = (AdaptersPage*)evm_get_info_pointer(widget); // This works with paste button
        if (!spreadsheet)
            XtVaGetValues(widget, spreadsheetNinterface, &spreadsheet, NULL); // This works with ctrl-v

        if (spreadsheet)
        {
            //Get the numer of rows and column the paste will use
            int numberOfRowsPaste, numberOfcolumnPaste;
            spreadsheet->ClipboardStats(&numberOfRowsPaste, &numberOfcolumnPaste);

            // We just need to find the selected cell or the top most selected cell
            int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
            if (!spreadsheet->SelectedCells(fromRow, fromCol, toRow, toCol))
            {
                spreadsheet->EntryCell(fromRow, fromCol);
                toRow = fromRow;
                toCol = fromCol;
            }

            // Add more rows if needed
            int neededRows  = fromRow + numberOfRowsPaste;
            int currentRows = spreadsheet->NRows() - 1; //remove the extra row on the bottem
            if (neededRows > currentRows)
                spreadsheet->add_new_pins(neededRows - currentRows, -1);

            // Clear the target cells to help avoid unnecessary errors
            for (int r = fromRow; r < fromRow + numberOfRowsPaste; ++r)
                for (int c = fromCol + numberOfcolumnPaste -1; c >= fromCol; --c)
                    spreadsheet->SetCellText(r, c, "");

            // Adding rows can mess with the current entry cell, so reset it
            spreadsheet->ChangeEntryCell(fromRow, fromCol);
            // Now perform the paste operation
            spreadsheet->PasteFromClipboard();
        }
        else // If AdaptersPage is not available, use the original paste logic
            edit_paste(widget, client_data, nullptr);
    }
}

// declare the header array big enough to hold the max number of sites
const char *globals_headings[ev_MaxSite+PINSS_RES_SITE1] = {
    "Pin Name",
    "Pin Type",
    "PPID",
    "Comment",
//    "Connection",
//    "Setup",
    "Resource Type",
    "Instruments"
};

const char *resource_choices[] = {
    "Per Site",
    "Shared",
    "Relayed"
};

/*
 * FUNCTION:    GlobalsPage
 * PURPOSE:     construct the GlobalsPage. What makes the GlobalsPage special is that
 *              it provides modified behaviors and display for the globals page of the
 *              MSD tool.
 */
AdaptersPage::AdaptersPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                             const char * EditorName )
:  SheetEditor ( args, ac, sheet, eform, EditorName, globals_headings, 1, PINSS_RES_SITE1 ),
local_pins(NULL), adapter(), sort_col (0), sort_type (SORT_NATIVE), m_InstrumentSource(NULL)
{
    local_pins = new adata_map; // make the data container.
    local_pins->set_sheet (this); // spreadsheet write home.
    SetUndoList(&SharedUndoList);
    //
    // add sites to the list of headings
    for (int site = 0; site < ev_MaxSite; site++)
    {
      char siteHeading[10];
      sprintf (siteHeading, "Site %d", site+1);
      globals_headings[PINSS_RES_SITE1+site] = SHStrDup (siteHeading);
    }

    XtVaSetValues(sheet, spreadsheetNinterface, this, NULL);

    // Register the action BEFORE installing the translation table
    static XtActionsRec actions[] = {
        {(String) "adaptersPasteWithClearAndExpand", (XtActionProc)adapters_paste_with_clear_and_expand}};
    XtAppAddActions(XtWidgetToApplicationContext(sheet), actions, 1);

    // Now bind Ctrl+V and osfPaste to adapters_paste_with_clear_and_expand
    XtTranslations paste_trans = XtParseTranslationTable(
        "<Key>osfPaste: adaptersPasteWithClearAndExpand()\n"
        "Ctrl<Key>v: adaptersPasteWithClearAndExpand()\n");
    XtOverrideTranslations(sheet, paste_trans);
}

AdaptersPage::~AdaptersPage()
{
    delete local_pins;
}

void AdaptersPage::Remap()
{
    local_pins->remap_object_to_sheet(); // walk down object "rows" and fix the internal rowmap to match.
}
/*
 * FUNCTION:    ExamineObject
 * PURPOSE:     ExamineObject is like load_basesymbol for the browser. It loads
 *              the object into the editor sheet
 */
void AdaptersPage::ExamineObject( void *object )
{
    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    graybox *inobj = (graybox*)object;

    if ( inobj )
    { // unpack sent graybox
        adapter.copy ( inobj );
    }
    else
    {
        adapter.Zap();
    }

    char numx[20];
    SharedMemory::lock shmLock;  // get semaphore

    Loadboard *abx = (Loadboard *)adapter.GetAB(); // get the adapterboard
    local_pins->set_loadboard (abx);
    if ( abx )
    {
        set_the_active_object ( adapter.GetType(), (void *)abx, abx->GetName() );
        local_pins->remap_object_to_sheet(); // set up initial data.
        sprintf ( numx, "%d", abx->GetMaxSite() );
        XmTextSetString( sitesTextField, numx );
        sprintf ( numx, "%d", abx->NumOfPins() );
        XmTextSetString( numPinsTextField, numx );
    }
    else
    { //   find a different active object???
        XmTextSetString( sitesTextField,  (char*)"" );
        XmTextSetString( numPinsTextField, (char*)"" );
    }

    ///// perform_sort ( -1, -1, True, True ); // do default sort, don't put it up for undo 7-30-02 VG


    resync_size();
    UpdateColumnWidths( False, False );
    RedrawAll();
}

void AdaptersPage::DeletePinRow( int row, Boolean suppressRedraw )
{
    Loadboard *abx = (Loadboard *)get_object();
    if ( abx )
    {
        // 92690 10-18-2004 MEM
        cell_map *cellx = local_pins->get_row_sheet ( row );
        int cell = -1;
        if ( cellx )
        {
            cell = cellx->get_row();
        }

        if ( cell >= 0 )
        {
            GraphicsFrame->get_head()->DeletePackagePinFromDrawnArr(lookup_pin (cell));

            SharedMemory::lock shmLock;  // get semaphore
            abx->DelPin( cell );
            local_pins->delete_row_sheet(row);
            if ( !suppressRedraw )
            {
                Remap(); // cause there's no guts to delete
                resync_size();
                RedrawAll();
            }
        }
    }
}

/*
 * FUNCTION:    get_object
 * PURPOSE:     Because we store the globals base object in the root of the tree,
 *              this helper function allows us to put it out
 */
void * AdaptersPage::get_object()
{
    return(void*)adapter.GetAB();
}

//SPR 99003 remove the cached info from Adatpter Page
void AdaptersPage::ClearCacheData()
{
    adapter.Zap();
    local_pins->Zap();
}

PackagePin *AdaptersPage::lookup_pin ( int index )  // find a pin entity in the adapterboard
{
    Loadboard *abx = (Loadboard*)get_object();
    if ( abx )
    {
        SharedMemory::lock shmLock;
        return( abx->GetPin(index) );
    }
    return NULL;
}

void AdaptersPage::resync_size()
{
    // add 1 for the blank row

    // 92690 10-18-2004 MEM removed the EXTRA +1 because num_rows now returns
    // the number of rows used by the sheet to display this adapter.
    // we still add 1 here because we want to have 1 blank row
    int visible_rows = local_pins->num_rows_sheet() + 1;
    int num_sites = local_pins->get_num_sites();

//    num_sites = num_sites > 16 ? 16 : num_sites;

    //// note = HEY VAL, YOU CANT HAVE ZERO ROWS - REMEMBER!

    int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
    int cols = NCols();    // required to fill out the background color.

    // we need at least 1 row
    visible_rows = visible_rows?visible_rows:1;

    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( visible_rows != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( visible_rows > ss_rows )
        {
            InsertRows(visible_rows - ss_rows, 0, False); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > visible_rows )
        {
            if ( visible_rows != 0 )
            {
                DeleteRows(ss_rows - visible_rows, 0, False); // remove them from row 0?
            }
        }
    }

    if ( cols > num_sites + PINSS_RES_SITE1 )
    {
        DeleteCols( cols - (num_sites + PINSS_RES_SITE1), num_sites + PINSS_RES_SITE1,
                    False );
        ScrollHorizontally(0);
    }
    else if ( cols < num_sites + PINSS_RES_SITE1 )
    {
        InsertCols( (num_sites + PINSS_RES_SITE1) - cols, cols, False );
        SetColHeadings((const char **)globals_headings);
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }
}

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void AdaptersPage::UpdateColumnWidths( Boolean suppressRedraw,
                                       Boolean overrideUser )
{
    // this sheet changes its size, often.
    int num_sites = local_pins->get_num_sites();
    SetColMinWidth( 14, false, PINSS_RES_SITE1, PINSS_RES_SITE1 + num_sites, suppressRedraw, overrideUser );
}
/*
 * FUNCTION:    FetchCellText
 * PURPOSE:     Override the TreeEditor's FetchCellText function so that the Global Page's
 *              cell text fetcher can decode our dummy globals object
 *
 *              Caller is responsible for deleting the returned char*
 */
char *AdaptersPage::FetchCellText(int row, int col, Boolean /*useValue*/, Boolean /*isCellOp*/)
{
    int ss_row = row;      // row math 101.

    // if the row doesn't exist, its a looser. There. I said it.
    // 92690 10-18-2004 MEM removed the +1 because num_rows now returns
    // the number of rows used by the sheet to display this adapter.
    if ( ss_row < 0 || ss_row > local_pins->num_rows_sheet() ) return SHStrDup("");

    return( SHStrDup( local_pins->get_object_text(row, col).c_str()));
}
/*
 * FUNCTION:    SaveText
 * PURPOSE:     Save the text to the file. Moved here because of the connections.
 *              Also, we need to have access to the x, y, and shape
 *              86847 5-14-04 MEM
 *
 */
void AdaptersPage::SaveText( FILE *fp )
{
    if (fp && local_pins)
    {
        // 92690 10-18-2004 MEM removed the +1 because num_rows now returns
        // the number of rows used by the sheet to display this adapter.

        int num_pins = local_pins->num_rows_sheet();
        int num_sites = local_pins->get_num_sites();

        for ( int row = 0; row < num_pins;  )
        {
            cell_map *cellx = local_pins->get_row_sheet ( row );  // returns a map/sheet row
            if ( cellx != NULL )
            {
                PackagePin * lp = cellx->get_ppin(); // lookup up packagepin
                if ( lp )
                {
                    if ( lp->GetPinName() )
                        fprintf ( fp, "%-16s", EV_NS(lp->GetPinName() ));
                    else
                        fprintf ( fp, "                " );

                    fprintf ( fp, " " );   // SPACER

                    if ( lp->GetPPID() )
                        fprintf ( fp, "%-8s", EV_NS(lp->GetPPID() ));
                    else
                        fprintf ( fp, "        " );

                    fprintf ( fp, " " );   // SPACER

                    if ( lp->GetPinType() )
                        fprintf ( fp, "%-10s", EV_NS(lp->GetPinType() ));
                    else
                        fprintf ( fp, "          " );


                    fprintf ( fp, " " );   // SPACER


                    fprintf ( fp, " " );   // SPACER

                    fprintf ( fp, "%6d", lp->GetXpos() );

                    fprintf ( fp, " " );   // SPACER

                    fprintf ( fp, "%6d", lp->GetYpos() );

                    fprintf ( fp, " " );   // SPACER

                    if ( lp->GetShapeNumber() == BGO_DT_ROUND )
                        fprintf ( fp, "ROUND  " );
                    else
                        fprintf ( fp, "SQUARE " );

                    fprintf ( fp, " " );   // SPACER
// 102889 09-26-2005 MEM -begin
//                    EVO_Pin *pp = lp->GetPinPtr();
//                     if ( pp ) {
                        if ( lp->GetComment() )
                            fprintf ( fp, "'%15s'", EV_NS(lp->GetComment()  ));
                        else
                            fprintf ( fp, "'               '" );
//                     }
// 102889 09-26-2005 MEM -end
                    fprintf ( fp, " " );   // SPACER

                    int num_connections = lp->GetNumConnections();
                    for ( int ii=0; ii<num_connections; ii++, row++ ) {
                        Connection *con = lp->GetConnection( ii );
                        if ( con ) {
                            if ( ii != 0 ) {
                                fprintf ( fp, "%-78s", " " );
                            }
                            if ( con->GetName() ) {
                                fprintf ( fp, "%-8s", EV_NS(con->GetName()) );
                            } else {
                                fprintf ( fp, "        " );
                            }
                            fprintf ( fp, " " );   // SPACER
                            if ( con->GetResource() == RESOURCE_PER_SITE ) {
                                fprintf ( fp, "%s", "PerSite" );
                            } else if ( con->GetResource() == RESOURCE_SHARED ) {
                                fprintf ( fp, "%s", "Shared " );
                            } else if ( con->GetResource() == RESOURCE_RELAYED ) {
                                fprintf ( fp, "%s", "Relayed" );
                            } else {
                                fprintf ( fp, "       " );
                            }
                            fprintf ( fp, " " );   // SPACER
                            if ( con->GetSetup() ) {
                                fprintf ( fp, "%-10s", EV_NS(con->GetSetup()) );
                            } else {
                                fprintf ( fp, "          " );
                            }
                            // save multisite info  02/11/98 JT
                            for ( int num = 1; num <= num_sites; num ++ ) {
								// Max symbols  => slotSSS.PPPP_CCC_ssss
								// SSS slot num, PPPP - prefix, CCC - channel, ssss - suffix
								// => 21 symbols
                                if ( con->GetAsciiTCStr( num ) )
                                    fprintf ( fp, " %-21s", EV_NS(con->GetAsciiTCStr( num )));
                                else
                                    fprintf ( fp, "                      " );
                            }
                            fprintf ( fp, "\n" );
                        } else {
                            fprintf ( fp, "\n" );
                        }
                    }

                }

            }
        }
    }
}

/*
 * FUNCTION:    StoreCellText
 * PURPOSE:     Override the TreeEditor's StoreCellText function so that the Global Page
 *              can decode our globals object and store the data appropriately
 *
 *              The spreadsheet and data source rows are mapped.
 */
Boolean AdaptersPage::StoreCellText( int ss_row, int col, const char *text, Boolean,
                                     SHUndoEvent* undoEvent )
{
	if (!m_InstrumentSource)
		m_InstrumentSource = &mainWindow;

    local_pins->set_object_text(ss_row, col, text, undoEvent );
	m_InstrumentSource = NULL;

    resync_size(); // will add a new row if that's what is needed 84684 04-19-2004 MEM
    RedrawCell(ss_row, col); // redraw the cell we just updated  84684 04-19-2004 MEM

	if ( col >= PINSS_RES_SITE1)
		RedrawCell(ss_row, PINSS_INSTRUMENTS);

    return True;
}


/*
 * FUNCTION:    FetchCellStyle
 * PURPOSE:     This function overrides the TreeEditor FetchCellStyle. It is responsible
 *              reporting the cell's appropriate style. If the cell is in an unusable area,
 *              it reports the style for unusable area. We need to override because we
 *              have column data to draw.
 *
 *              The spreadsheet and data source rows are mapped.
 */
void AdaptersPage::FetchCellStyle( int ss_row, int col, SHStyleData *style)
{
    int is_conn_zero = True;
    style->baseStyle = SH_STY_PLAIN;

    // 92690 10-18-2004 MEM
    // only stylize valid cells
    // update the style based upon what region the cell is in
    // also if the pin's connection number > 0, some of the fields
    // are grayed out on the pin.
    cell_map *cellx = local_pins->get_row_sheet ( ss_row );  // returns a map/sheet row
    if ( cellx )
    {
        PackagePin *lp = cellx->get_ppin(); // find a pin entity.
        if ( lp )
        {
            SharedMemory::lock shmLock;
            Connection *xcon = NULL;
            xcon = lp->GetConnection ( cellx->get_con() );
            if ( xcon )
                if ( cellx->get_con() > 0 )
                    is_conn_zero = False;
        }
        else
            {
            if ( col > PINSS_BUS )
                {
                style->changeBaseStyle(SH_STY_READ_ONLY);
                style->changeBackground(gcm->get_color(RO_COLOR));
                }
            return;
            }

        if ( col < PINSS_RES_SITE1 && cellx->get_max() > 1 )
        { // center overlapped cells
            style->changeTextVertAlign (SH_CENTER_ALIGN);
        }
        switch ( col )
        {
            case PINSS_BUS :
                if ( !is_conn_zero )
                { // connection > 0
                    style->setFlags (SH_NO_TEXT_EDIT);
                    style->changeBackground(gcm->get_color(RO_COLOR));
                }
                break;
            case PINSS_PINTYPE :
                if ( !is_conn_zero )
                { // connection > 0
                    style->setFlags (SH_NO_TEXT_EDIT);
                    style->changeBackground(gcm->get_color(RO_COLOR));
                }
                break;
            case PINSS_PPID :
                if ( !is_conn_zero )
                { // connection > 0
                    style->setFlags (SH_NO_TEXT_EDIT);
                    style->changeBackground(gcm->get_color(RO_COLOR));
                }
                break;
            case PINSS_COMMENT :
                if ( !is_conn_zero )
                { // connection > 0
                    style->setFlags (SH_NO_TEXT_EDIT);
                    style->changeBackground(gcm->get_color(RO_COLOR));
                }
                break;
            case PINSS_RESOURCE_TYPE :
				{
                    style->changeBaseStyle(SH_STY_COMBO_BOX);
                    //  style->setFlags (SH_NO_TEXT_EDIT);  -----> thisiswrong-ish
                    style->changeChoiceList(resource_choices, sizeof(resource_choices)/sizeof(const char*), False);
                }
                break;
            case PINSS_INSTRUMENTS :
                if ( !is_conn_zero )
                { // connection > 0
                    style->setFlags (SH_NO_TEXT_EDIT);
                    style->changeBackground(gcm->get_color(RO_COLOR));
                }
                break;
			default:
                if ( col < PINSS_RES_SITE1)
                {
                  style->changeBaseStyle(SH_STY_READ_ONLY);
                  style->changeBackground(gcm->get_color(RO_COLOR));
                }
                break;
        }
    }
    else
    {
        if ( col > PINSS_BUS )
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);
            style->changeBackground(gcm->get_color(RO_COLOR));
        }
    }
}


// this method appears to define the overlap start cell and
// tell you if the cell requested is covered by an overlap.
// cheese.
Boolean AdaptersPage::FetchCellOverlap(int row, int col,
                                       int &toRow, int &toCol,
                                       int &obscuringRow, int &obscuringCol)
{
    int sentinal = -1;
    int maxcon = 0;
    if ( local_pins )
    {
        if ( local_pins->is_primary (row, maxcon) && ( col < PINSS_RES_SITE1 ) )
        {
            toRow = row+maxcon;  // define the span
            toCol = col;
        }
        else if ( local_pins->is_overlap(row, sentinal) && ( col < PINSS_RES_SITE1 ) )
        {
            obscuringRow = sentinal;
            obscuringCol = col;
            return True;
        }
    }
    return False;
}



// note :
// sorting_site, sort_reverse and sorting_mode are used inside
// the respective compare functions.
void AdaptersPage::perform_sort ( int row, int col, Boolean isUndo, Boolean noflip ) // everybody should filter to here.
{
    int flip_col = False;

    SetBusyCursor ( GetWidget(), True ); // tell the world were B U S Y
    was_list *wl = NULL;

    sort_type = row;

    if ( col == -1 ) col = sort_col;
    if ( col == sort_col ) flip_col = True; // primed to reverse sort direction
    if ( noflip == True ) flip_col = False; // defeat this when required.

    if (!isUndo)
        {
        char tbuff[40];
        sprintf ( tbuff, "Sort Column %d", col );

        wl = new was_list(tbuff, sort_col, sorting_mode, sort_reverse);
        }

    if ( row == -1 )
    {
        switch ( col )
        { // pick default good sort type
            case PINSS_PINTYPE :
            case PINSS_COMMENT :
            case PINSS_RESOURCE_TYPE :
			case PINSS_INSTRUMENTS :
				{
                    if ( (sorting_mode == SORT_NATIVE) && flip_col )
                    { // doing same sort, reverse dir
                        sort_reverse++;         // inc
                        if ( sort_reverse > 1 ) // and on overflow
                            sort_reverse = 0;     // reset value
                    }
                    else sort_reverse = 0;      // else reset value
                    sorting_mode = SORT_NATIVE;
                }
                break;
            default:{
                    if ( (sorting_mode == SORT_TOMMIE) && flip_col )
                    { // doing same sort, reverse dir
                        sort_reverse++;
                        if ( sort_reverse > 1 )
                            sort_reverse = 0;
                    }
                    else sort_reverse = 0;
                    sorting_mode = SORT_TOMMIE;
                }
                break;
        }
        sort_col = col; // encode this, since it is normally set by the popup menu function.
    }

    //   fprintf ( stderr, "[%d,%d] sorting_mode = %d, sort_reverse = %d, flip_col = %d\n",
    // 	    row, col, sorting_mode, sort_reverse, flip_col );

    switch ( col )
    {
        case PINSS_BUS :
        {
            int compare_params[2];
            compare_params[0] = sort_reverse;
            compare_params[1] = sorting_mode;
            local_pins->row_sort(name_sort, wl, &compare_params);
            break;
        }
        case PINSS_PINTYPE :
        {
            int iSortReverse = sort_reverse;
            local_pins->row_sort(pintype_sort, wl, &iSortReverse);
            break;
        }
        case PINSS_PPID :
        {
            int compare_params[2];
            compare_params[0] = sort_reverse;
            compare_params[1] = sorting_mode;
            local_pins->row_sort(ppid_sort, wl, &compare_params);
            break;
        }
        case PINSS_COMMENT :
        {
            int iSortReverse = sort_reverse;
            local_pins->row_sort(comm_sort, wl, &iSortReverse);
            break;
        }
        case PINSS_RESOURCE_TYPE :
        {
            int iSortReverse = sort_reverse;
            local_pins->row_sort(res_sort, wl, &iSortReverse);
            break;
        }
		case PINSS_INSTRUMENTS :
		{
			int iSortReverse = sort_reverse;
			local_pins->row_sort(instr_sort, wl, &iSortReverse);
			break;
		}
        default:
            if (col >= PINSS_RES_SITE1)
            {
              sorting_site = (col - PINSS_RES_SITE1 + 1);
              int compare_params[2];
              compare_params[0] = sort_reverse;
              compare_params[1] = sorting_site;
              local_pins->row_sort(tsch_sort, wl, &compare_params);
            }
            break;
    }

    RedrawAll();
    SetBusyCursor ( GetWidget(), False ); // tell the world were B U S Y


}


void AdaptersPage::SelectionChange()  // do header sort stuff
{
    int nn = HasSelection();
    int fr=0,tr=0, fc=0, tc=0;

    if ( nn == SH_COL_SELECTION )
    {
        if ( SelectedCells( fr, fc, tr, tc) )
        {
            //  fprintf ( stderr, "SH_COL_SELECTION = %d to %d\n", fc, tc );
            perform_sort ( -1, fc ); // -1 row = signal its "from the top" section of the sheet.
        }
    }
}

void AdaptersPage::PostBGMenu(int row, int col, XEvent *event)
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    int entry_row = 0, entry_col = 0;
    int menu_to_use = 0;

    if ( m_menu_control )
    {
        // find the affected area. That is, get the EntryCell and compare against the
        // selected area.

        menu_to_use = col;
        sort_col = col;

        // 12-09-02 - MEM LTXun24855
        // watch out for error tool, not doing so will bring you the grab
        // of death! This means ungrab the pointer and make sure the request
        // is granted before continuing on. Note that if this is being called
        // as a result of the PostBGMenu (i.e., completeEntry), then when
        // we call the menu popup, the pointer will be re-grabbed on our
        // behalf.
        XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);
        XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
        XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
        // end - MEM LTXun24855
        if ( row == -1 )
        {
            sorting_site = 1;
            switch ( col )
            {
                case PINSS_BUS :
                    // m_menu_control-> popup_menu ( PINSS_MENU_SORT2, (XButtonPressedEvent*)event );
                    m_menu_control-> popup_menu ( PINSS_MENU_SORT3, (XButtonPressedEvent*)event );
                    break;
                case PINSS_PINTYPE :
                case PINSS_COMMENT :
                case PINSS_RESOURCE_TYPE :
                case PINSS_INSTRUMENTS :
                    m_menu_control-> popup_menu ( PINSS_MENU_SORT1, (XButtonPressedEvent*)event );
                    break;
                case PINSS_PPID :
                default:
                    // user click on site other than 1
                    if ( col >= PINSS_RES_SITE1 )  // column 7 is site 1
                        sorting_site = col - PINSS_RES_SITE1 + 1;

                    m_menu_control-> popup_menu ( PINSS_MENU_SORT3, (XButtonPressedEvent*)event );
                    break;
            }
            return;
        }

        // determine the necessary remaining changes to the menu and then call the menu.
        switch ( menu_to_use )
        {
            case -1 :					m_menu_control->popup_menu( PINSS_MENU_ROW, (XButtonPressedEvent*)event ); break;
            case PINSS_BUS      :		m_menu_control->popup_menu( PINSS_MENU_PINNAME, (XButtonPressedEvent*)event ); break;
            case PINSS_PINTYPE  :		m_menu_control->popup_menu( PINSS_MENU_PINTYPE, (XButtonPressedEvent*)event ); break;
            case PINSS_PPID     :		m_menu_control->popup_menu( PINSS_MENU_PPID, (XButtonPressedEvent*)event ); break;
            case PINSS_COMMENT  :		m_menu_control->popup_menu( PINSS_MENU_COMMENT, (XButtonPressedEvent*)event ); break;
            case PINSS_RESOURCE_TYPE :	m_menu_control->popup_menu( PINSS_MENU_RES, (XButtonPressedEvent*)event ); break;
            case PINSS_INSTRUMENTS :	m_menu_control->popup_menu( PINSS_MENU_INSTR, (XButtonPressedEvent*)event ); break;
            default:
                if (menu_to_use >= PINSS_RES_SITE1)
                  m_menu_control->popup_menu ( PINSS_MENU_TSCH, (XButtonPressedEvent*)event );
                else // keep this here or bad things will happen!
                  m_menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                break;
        }
    }
    else
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

int AdaptersPage::find_object_row( PackagePin * xpin )
{
    Loadboard *abx = (Loadboard *)adapter.GetAB(); // get the adapterboard
    if (xpin && abx)
        {
        int npins = abx->NumOfPins();
        for (int ii = 0; ii < npins; ii++)
            {
            PackagePin * tmpPin = abx->GetPin(ii);
            if (tmpPin == xpin)
                {
                return ii;
                }
            }
        }
    return -1;
}
//add a number of new pins to the current adapterboard 8-4-03 VG
void AdaptersPage::add_new_pins( int number, int last  )
{
    int row_count;
    if ( number < 1 || number > 1024 ) return; // range check

    Loadboard *abx = (Loadboard *)adapter.GetAB(); // get the adapterboard
    if ( abx )
        {
        SharedMemory::lock shmLock;  // get semaphore
        int nn = 0;
        if (last < 0)
        {
           row_count = local_pins->num_rows_sheet();
           // 92690 10-18-2004 MEM removed the +1 because num_rows now returns
           // the number of rows used by the sheet to display this adapter.

 //          if ( row_count >0)
 //             row_count= row_count + 1;  // So it starts at the next row if it is not the begining row. peh 07/04
        }
        else
           row_count = last;
        for ( nn=0 ; nn<number; nn++ )
            {
            PackagePin *xpin = abx->AllocPin(); // make the pins
            int sg = 0, objcon = 1;

            if ( xpin )
                {
                int objrow = find_object_row(xpin);
                objcon = xpin->GetNumConnections();
                // if 0 or 1 cons, it a count of 1
                for ( sg = 0; sg <objcon; sg++ )
                    {
                    local_pins->insert_row_sheet ( row_count, objrow, sg, objcon, xpin, row_count );
                    row_count++;
                    }
                }
            }
            local_pins->recalculate(); // bring the adata_maps up to date.

            row_count++; //add 1 for the magic data entry row.

            // Match up the total number of rows required to visualize the current
            // number of raw pins (plus multiple connections, if any) to the number
            // of spreadsheet rows needed. Keep in mind that in cases where there
            // are multiple connections, a additional spreadsheet row will be
            // needed to make it happen.

            int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
            if ( row_count > ss_rows )
                {   // the False arg turns off undo for the operation
                InsertRows( row_count - ss_rows, 0, False, 0, "Insert", True); // ads them at row 0.
                }
            else if ( ss_rows > row_count )
                {
                DeleteRows(ss_rows - row_count, 0, False, 0, "Delete", True); // remove them from the beginning
                local_pins->remove_unused_rows(row_count-1);  // do we need to whack excess cell_maps? probably
                }

            RedrawAll();
        }
}


/*
 * FUNCTION:    createSheetMenu
 * PURPOSE:     AdaptersPage's personal createSheetMenu creates the appropriate set of up-up
 *              menus for the AdaptersPage editor.
 */
evm_multimenu *AdaptersPage::createSheetMenu()
{
    evm_multimenu * menu_control = new evm_multimenu ( GetWidget(), PINSS_MENU_LAST );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( PINSS_MENU_PINNAME, "spreadsheetpinnameMenu", (XtCallbackProc)do_spreadsheetpinname_menu );
    menu_control->add_menu( PINSS_MENU_PPID, "spreadsheetppidMenu", (XtCallbackProc)do_spreadsheetppid_menu );
    // menu_control->add_menu( PINSS_MENU_SHAPE, "spreadsheetshapeMenu", (XtCallbackProc)do_spreadsheetshape_menu );
    menu_control->add_menu( PINSS_MENU_PINTYPE, "spreadsheetpintypeMenu", (XtCallbackProc)do_spreadsheetpintype_menu );
    menu_control->add_menu( PINSS_MENU_COMMENT, "spreadsheetcommentMenu", (XtCallbackProc)do_spreadsheetcomment_menu );
    menu_control->add_menu( PINSS_MENU_RES, "spreadsheetresourceMenu", (XtCallbackProc)do_spreadsheetresource_menu );
    menu_control->add_menu( PINSS_MENU_INSTR, "spreadsheetinstrumentsMenu", (XtCallbackProc)do_spreadsheet_instruments_menu );
    menu_control->add_menu( PINSS_MENU_TSCH, "spreadsheettschMenu", (XtCallbackProc)do_spreadsheettsch_menu );
    menu_control->add_menu( PINSS_MENU_SORT1, "sort1Menu", (XtCallbackProc)do_sort1_menu );
    menu_control->add_menu( PINSS_MENU_SORT2, "sort2Menu", (XtCallbackProc)do_sort2_menu );
    menu_control->add_menu( PINSS_MENU_SORT3, "sort3Menu", (XtCallbackProc)do_sort3_menu );
    menu_control->add_menu( PINSS_MENU_ROW, "spreadsheetRowMenu", (XtCallbackProc)do_spreadsheetrow_menu );

    menu_control->add_menu_entry( PINSS_MENU_PINNAME, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_PINNAME, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_PINNAME, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PINNAME, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PINNAME, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PINNAME, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PINNAME, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PINNAME, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_PPID, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_PPID, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_PPID, XmPUSHBUTTON );// wizard
    menu_control->add_menu_entry( PINSS_MENU_PPID, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_PPID, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PPID, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PPID, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_SHAPE, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_SHAPE, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_SHAPE, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_SHAPE, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_SHAPE, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_SHAPE, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_PINTYPE, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_PINTYPE, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_PINTYPE, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PINTYPE, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_PINTYPE, XmPUSHBUTTON, True ); // object doesn't support
    menu_control->add_menu_entry( PINSS_MENU_PINTYPE, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_PINTYPE, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_COMMENT, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_COMMENT, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_COMMENT, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_COMMENT, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_COMMENT, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_RES, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_RES, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_RES, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_RES, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_RES, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_RES, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_RES, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_RES, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_RES, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_INSTR, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_INSTR, XmSEPARATOR );
    // menu_control->add_menu_entry( PINSS_MENU_INSTR, XmPUSHBUTTON );
    // menu_control->add_menu_entry( PINSS_MENU_INSTR, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_INSTR, XmPUSHBUTTON, True ); // object doesn't support
    menu_control->add_menu_entry( PINSS_MENU_INSTR, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_INSTR, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_TSCH, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_TSCH, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_TSCH, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_TSCH, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_TSCH, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_TSCH, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_TSCH, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_SORT1, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_SORT1, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_SORT1, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_SORT2, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_SORT2, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_SORT2, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_SORT2, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_SORT3, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_SORT3, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_SORT3, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_SORT3, XmPUSHBUTTON );
    menu_control->add_menu_entry( PINSS_MENU_SORT3, XmPUSHBUTTON );

    menu_control->add_menu_entry( PINSS_MENU_ROW, XmTITLE  );
    menu_control->add_menu_entry( PINSS_MENU_ROW, XmSEPARATOR );
    menu_control->add_menu_entry( PINSS_MENU_ROW, XmPUSHBUTTON );

    return menu_control;
}

/*
 * FUNCTION:    do_spreadsheetrow_menu
 * PURPOSE:     Handles the adapater editor's row menu items for display
 *
 *   menu_control->add_menu_entry( PINSS_MENU_ROW, XmTITLE  );       // Row menu title     -0-
 *   menu_control->add_menu_entry( PINSS_MENU_ROW, XmSEPARATOR );                          -1-
 *   menu_control->add_menu_entry( PINSS_MENU_ROW, XmPUSHBUTTON );   // delete row         7
 */
void AdaptersPage::do_spreadsheetrow_menu( Widget widget, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = ( AdaptersPage *)evm_get_info_pointer ( widget );

    // this menu MUST have row selection! Otherwise it couldn't be a row operation menu!
    if ( SH_ROW_SELECTION != page->HasSelection() )
    {
        return;
    }

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // delete
            {
                EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected pins from memory?",
                               deleteCellRowCB, NULL);
            }
            break;
        default:
            break;
    }
}

void AdaptersPage::do_spreadsheetpinname_menu ( Widget widget, XtPointer client_data, XtPointer )
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    int row = -2, col = -2, tr=0, tc = 0;
    if ( !page->SelectedCells( row, col, tr, tc) )
    {
        page->EntryCell ( row, col );
        tr = row;
        tc = col;
    }

    switch ( menu_select )
    {
        case 2 :  /* find... */
            pinname_finder = enVision_object_list ( pinname_finder, page->GetWidget(),
                                                    EV_PIN, (XtCallbackProc)got_pinname,
                                                    NULL, "PinName_enVisionObjectDialog" );
            break;
        case 3: // pinname wizard
            manage_pinnameWizard();
            break;
        case 4: // new pins
            manage_newpinsDialog();
            break;
        case 5: /* Cut */
            XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 6: /* Copy */
            XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 7: /* Paste */
            XmProcessTraversal(page->GetWidget(), XmTRAVERSE_CURRENT);
            adapters_paste_with_clear_and_expand(widget, client_data);
            break;
        default:
            break;
    }
}

void AdaptersPage::do_spreadsheetppid_menu ( Widget widget, XtPointer client_data, XtPointer)
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    switch ( menu_select )
    {
        case 2 :  // ppid wizard
            manage_ppidWizard();
            break;
        case 4 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 5 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 6 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            adapters_paste_with_clear_and_expand(widget, client_data);;

            break;
        default:
            break;
    }
}

void AdaptersPage::do_spreadsheettsch_menu( Widget widget, XtPointer client_data, XtPointer )
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    switch ( menu_select )
    {
        case 2: /* find... */
            manage_sheettschDialog();
            break;
        case 4 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 5 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 6 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            adapters_paste_with_clear_and_expand(widget, client_data);
            break;
        default:
            break;
    }
}

void AdaptersPage::do_spreadsheetpintype_menu ( Widget widget, XtPointer client_data,XtPointer )
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    switch ( menu_select )
    {
        case 2 :  /* Find... */
            pintype_finder = enVision_object_list ( pintype_finder, page->GetWidget(),
                                                    EV_PIN_TYPE, (XtCallbackProc)got_pintype,
                                                    NULL, "PinType_enVisionObjectDialog" );
            break;
        case 4 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 5 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 6 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            adapters_paste_with_clear_and_expand(widget, client_data);
            break;
        default:
            break;
    }
}


void AdaptersPage::do_spreadsheetcomment_menu ( Widget widget, XtPointer client_data, XtPointer )
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    switch ( menu_select )
    {
        case 2 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 3 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 4 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            adapters_paste_with_clear_and_expand(widget, client_data);
            break;
        default:
            break;
    }
}

void AdaptersPage::do_spreadsheetresource_menu ( Widget widget, XtPointer client_data,XtPointer )
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    int rr = 0;
    int groupId = 0;
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    Boolean selected = False;
    int row = -1, col = -1, tr=0, tc=0;
    selected = page->SelectedCells( row, col, tr, tc );
    if ( !selected )
    {
        selected = page->EntryCell( row, col );
        tr = row;
        tc = col;
    }
    if ( !selected ) return;

    switch ( menu_select )
    {
        case 2 :  /* per site */
            groupId = SharedUndoList.GetUndoGroupID();
            for ( rr = row; rr <= tr; rr++ )
            {
                page->SetCellText( rr, col, "PER SITE", groupId );
            }
            break;
        case 3 :  /* shared */
            groupId = SharedUndoList.GetUndoGroupID();

            for ( rr = row; rr <= tr; rr++ )
            {
                page->SetCellText( rr, col, "SHARED", groupId );
            }
            break;
        case 4 :  /* relayed */
            groupId = SharedUndoList.GetUndoGroupID();
            for ( rr = row; rr <= tr; rr++ )
            {
                page->SetCellText( rr, col,  "RELAYED", groupId );
            }
            break;
        case 6 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 7 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 8 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            adapters_paste_with_clear_and_expand(widget, client_data);
            break;

        default:
            break;
    }
}

void AdaptersPage::do_sort1_menu ( Widget widget, XtPointer client_data, XtPointer )
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    ///fprintf ( stderr, "do_sort1_menu(%d)\n", menu_select );
    SharedMemory::lock shmLock;
    switch ( menu_select )
    {
        default :
            sorting_mode = SORT_NATIVE;
            page->perform_sort ( 0, -1 );
            break;
    }
}

void AdaptersPage::do_sort2_menu ( Widget widget, XtPointer  client_data,XtPointer )  /* PinName sort */
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    SharedMemory::lock shmLock;
    switch ( menu_select )
    {
        case 2 : sorting_mode = SORT_STRING; break;
        case 3 : sorting_mode = SORT_TOMMIE; break;
        default : sorting_mode = SORT_NATIVE; break;
    }
    // fprintf ( stderr, "do_sort2_menu(%d) sm = %d\n", menu_select, sorting_mode );
    page->perform_sort ( 0, -1 );
}

void AdaptersPage::do_sort3_menu ( Widget widget, XtPointer client_data, XtPointer) /* PPID,TCH sort */
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    SharedMemory::lock shmLock;
    switch ( menu_select )
    {
        case 2 : sorting_mode = SORT_STRING; break;
        case 3 : sorting_mode = SORT_NATIVE; break;
        case 4 : sorting_mode = SORT_TOMMIE; break;
        default : sorting_mode = SORT_NATIVE; break;
    }
    // fprintf ( stderr, "do_sort3_menu(%d) sm = %d\n", menu_select, sorting_mode );
    page->perform_sort ( 0, -1 );
}






/*************************************************************************************
**************************************************************************************
   PingroupsPage
**************************************************************************************
*************************************************************************************/

const char *pingroup_headings[] = {
    "Pingroup Name",
    "Pins"
};

/*
 * FUNCTION:    PingroupsPage
 * PURPOSE:     contruct the msd patterns page in all its glory
 */
PingroupsPage::PingroupsPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                               const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, pingroup_headings, 1,
               sizeof(pingroup_headings)/sizeof(char*) ), local_pingroups ()
{
    SetUndoList(&SharedUndoList);
    UpdateColumnWidths( True, False );
}

PingroupsPage::~PingroupsPage()  // destructor, dump data, pointers you've allocated
{
    local_pingroups.remove_all_pointers();
}

char *PingroupsPage::FetchCellText(int row, int col, Boolean , Boolean )
{
    // protect FetchCellText from non-initialized values 84747 03-30-2004 MEM
    if (row < 0 || col < 0) {
        return SHStrDup(NULL);
    }
    if ( row < local_pingroups.get_last()+1 )
    {
        const char *namepg = NULL;

        if ( local_pingroups[row]->GetObject() )
            namepg = local_pingroups[row]->GetObject()->get_namm();
        else namepg = "";

        if ( col == 0 )
        { // pingroup name
            return SHStrDup( namepg );
        }
        else if ( col == 1 )
        { // pingroup contents
            SharedMemory::lock shmLock;  // get semaphore
            if ( TR_SymbolExists ( namepg ) )
            {
                EVO_PinGroup *pgptr =
                (EVO_PinGroup*) TR_FindSymbol ( namepg, EV_PIN_GROUP );
                if ( pgptr )
                {
                    EVO_PinGroupExpr *our_pg_expr = pgptr->GetExpr();
                    return( SHStrDup(our_pg_expr->GetString()) );
                }
            }
        }
    }
    return SHStrDup( "" );
}


Boolean PingroupsPage::StoreCellText( int row, int col, const char *str,
                                      Boolean, SHUndoEvent* undoEvent )
{
    // do vis/man check... can be an indication of undo processing.
    StoreTextIsVisible ( GetWidget());

    if ( row < local_pingroups.get_last()+1 )
    {
        const char *namepg = NULL;

        if ( local_pingroups[row]->GetObject() )
            namepg = local_pingroups[row]->GetObject()->get_namm();
        else namepg = "";

        if ( col == 0 )
        { // pingroup re-name
            /// MEM 2009-03-19 Rename the pin group. I dont' know that we should or shouldn't be
            /// clearing the undo, but the create works this way and this will cause a resort, so...
            SharedMemory::lock shmLock;
            EVO_PinGroup *pinhead = (EVO_PinGroup*)TR_FindSymbol( namepg, EV_PIN_GROUP );
            if ( pinhead && str && *str )
            {
              if (pinhead->Rename(str))
              {
                if ( undoEvent )
                {
                    // mark it not to be done
                    undoEvent->SetGroupId( -1 );
                }

                SharedUndoList.Clear();     // kills undo
                ExamineObject( NULL );
                Refresh(0);
              }
            }
        }
        else if ( col == 1 )
        { // pingroup contents
            SharedMemory::lock shmLock;  // get semaphore
            if ( TR_SymbolExists ( namepg ) )
            {
                EVO_PinGroup *pgptr = (EVO_PinGroup*) TR_FindSymbol( namepg, EV_PIN_GROUP );
                if ( pgptr )
                {
                    EVO_PinGroupExpr *our_pg_expr = pgptr->GetExpr();
                    if ( our_pg_expr ) {
                        if ( strcmp( EV_NS( our_pg_expr->GetString()), EV_NS(str) ) != 0)
                        {
                            // add the undo event if we're supposed to. InsertUndoEvent
                            // determines if it is necessary and does the right thing
                            InsertUndoEvent( undoEvent, row, col, str, 0 );
                            our_pg_expr->Change( str );
                        }
                    }
                }
            }
        }
    }
    else
    { // were creating a new pingroup - make SURE were either doing the name OR bring up the name pg box.
        if ( col == 0 )
        { // pingroup name
            SharedMemory::lock shmLock;  // get semaphore
            if ( !TR_FindSymbol( str, EV_PIN_GROUP ) )
            {
                if ( undoEvent )
                {
                    // mark it not to be done
                    undoEvent->SetGroupId( -1 );
                }

                EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
                EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
                XFlush(gcm->get_display());            // now flush that message out quickly

                EVO_PinGroup *pinhead = new(BASE_SHMINFO) EVO_PinGroup( str );

                EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
                EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                                   // Note that we're sort of hacking this but, we want the flow tool
                                                                   // to reread the subflow when this message is recieved
                XFlush(gcm->get_display());            // now flush that message out quickly

                SharedUndoList.Clear();     // kills undo
                ExamineObject( NULL );
            }
        }
        else if ( col == 1 )
        { // pingroup contents
            // make the name 1st
        }
    }

    return TRUE;
}

void PingroupsPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    style->baseStyle = SH_STY_PLAIN;
    if ( row > local_pingroups.get_last() )
    {
        if ( col == 1 )
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);
            style->changeBackground(gcm->get_color(RO_COLOR));
        }
    }
}

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void PingroupsPage::UpdateColumnWidths( Boolean suppressRedraw,
                                        Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[2];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[PG_NAME]     = (int)(width * .48); // "Name",
    minWidths[PG_PINS]     = (int)(width * .47); // "pins",

    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );
}

void PingroupsPage::PostBGMenu(int row, int col, XEvent *event )
{
    if ( m_menu_control )
    {
        if ( col < 0 )
        {
            int fr = 0, fc = 0, tr = 0, tc = 0;
            col = 0;
            if ( !SelectedCells( fr, fc, tr, tc) )
            {
                SelectRows( row, row );
            }
        }
        // 12-09-02 - MEM LTXun24855
        // watch out for error tool, not doing so will bring you the grab
        // of death! This means ungrab the pointer and make sure the request
        // is granted before continuing on. Note that if this is being called
        // as a result of the PostBGMenu (i.e., completeEntry), then when
        // we call the menu popup, the pointer will be re-grabbed on our
        // behalf.
        XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);
        XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
        XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
        // end - MEM LTXun24855

        switch ( col )
        {
            case 0: m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event );
                break;
            case 1: m_menu_control->popup_menu ( 1, (XButtonPressedEvent*)event );
                break;
            default: m_menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                break;
        }
    }
    else
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

void PingroupsPage::resync_size()
{
    int objects = local_pingroups.total_pointer_address();

    objects++; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects  && objects != 0 )
        {
            DeleteRows(ss_rows - objects, 0, False ); // remove them from row 0?
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }
}

void PingroupsPage::ExamineObject(void *)
{
    BaseSymbol *obj_list[MAX_EV_OBJECTS];
    const char *name = NULL;
    int count = 0, ii= 0;
    int objects = 0, num = 0;
    datablob *data_c = NULL;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    set_the_active_object ( gbt_none, NULL, NULL );  // probe , set on row selection...

    local_pingroups.remove_all_pointers();

    for ( num = 0; num<MAX_EV_OBJECTS; num++ ) obj_list[num] = NULL;
    SharedMemory::lock shmLock;  // get semaphore
    objects = EV_GetObjectPtrList( obj_list, MAX_EV_OBJECTS, EV_PIN_GROUP, NULL, (boolean)FALSE );

    for ( ii=0; ii<objects; ii++ )
    {
        BaseSymbol *symbol = obj_list[ii];
        name = symbol->GetName();
        data_c = new datablob ( name, (int)EV_PIN_GROUP, (void*)symbol );
        local_pingroups.add_pointer_address( new graybox ( gbt_pingroup, data_c ) );
    }

    resync_size();
}

void PingroupsPage::SelectionChange()  // do header sort stuff
{
    int nn = HasSelection();
    int fr=0,tr=0, fc=0, tc=0;

    if ( nn == SH_COL_SELECTION )
    {
        if ( SelectedCells( fr, fc, tr, tc) )
            perform_sort ( fr, fc );
        // fprintf ( stderr, "SH_COL_SELECTION = %d to %d\n", fc, tc );
    }
}

void PingroupsPage::perform_sort ( int row, int col ) // everybody should filter to here.
{
    /// fprintf ( stderr, "perform_sort(%d,%d) sorting_mode = %d \n", row, col, sorting_mode );
    if ( row == -1 )
    {
        // reset sort type?
    }

    int iBsort_reverse = sort_reverse;

    switch ( col )
    {
        case 0 : local_pingroups.pointer_sort(pgname_sort, &iBsort_reverse); break;
        case 1 : local_pingroups.pointer_sort(pgexpr_sort, &iBsort_reverse); break;
        default:
            break;
    }
    RedrawAll();
}

void PingroupsPage::EntryCellChange(int row, int  ) // 7-15-02 VG
{
    if ( row < local_pingroups.get_last()+1 )
    {
        const char *namepg = NULL;
        SharedMemory::lock shmLock;  // get semaphore

        if ( local_pingroups[row]->GetObject() )
            namepg = local_pingroups[row]->GetObject()->get_namm();
        if ( namepg )
	  set_the_active_object ( gbt_pingroup, TR_FindSymbol (namepg,EV_PIN_GROUP), namepg );
        else set_the_active_object ( gbt_none, NULL, NULL );
    }
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();
}

Boolean PingroupsPage::CCPOk()
{
    int tr = 0, tc = 0, fr = 0, fc = 0;
    if ( SelectedCells( fr, fc, tr, tc ) )
    {
        if ( fc <= PG_NAME || tc <= PG_NAME )
        {
            return False;
        }
    }
    else if ( EntryCell( fr, fc ) )
    {
        if ( fc <= PG_NAME )
        {
            return False;
        }
    }
    else
    {
        return False; // nothing selected and no entry cell
    }
    return True;
}

void PingroupsPage::InsertRow(void *, Boolean )
{
}

void PingroupsPage::AppendRow(void *)
{
}

evm_multimenu *PingroupsPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 3 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "pgNameMenu", (XtCallbackProc)do_pingroups_name_menu );
    menu_control->add_menu( 1, "pgContentMenu", (XtCallbackProc)do_pingroups_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );


    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );
    return menu_control;
}

/*
 * FUNCTION:    do_pingroups_name_menu
 * PURPOSE:     Handles the pin group editor's column menu items for display
 *
 *   menu_control->add_menu_entry( 0, XmTITLE  );       // Row menu title     -0-
 *   menu_control->add_menu_entry( 0, XmSEPARATOR );                          -1-
 *   menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // reset  row         2
 *   menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // delete row         3
 */
void PingroupsPage::do_pingroups_name_menu ( Widget w, XtPointer client_data, XmAnyCallbackStruct * )
{
    int row = 0, col = 0;
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PingroupsPage *page = ( PingroupsPage *)evm_get_info_pointer ( w );

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // reset
            {
                EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to reset the selected pin groups?",
                               resetObjectCB, NULL);
            }
            break;
        case 3: // delete
            {
                EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected pin groups from memory?",
                               deleteObjectCB, NULL);
            }
            break;
        default:
            break;
    }
}
/*
 * FUNCTION:    do_pingroups_menu
 * PURPOSE:     Handles the pin group editor's pins column menu items for display
 *
 *   menu_control->add_menu_entry( 1, XmTITLE  );       // Contents menu title  -0-
 *   menu_control->add_menu_entry( 1, XmSEPARATOR );                          -1-
 *   menu_control->add_menu_entry( 1, XmPUSHBUTTON );   // Find		       2
 *   menu_control->add_menu_entry( 1, XmSEPARATOR );                          -3-
 *   menu_control->add_menu_entry( 1, XmPUSHBUTTON );   // Cut 		       4
 *   menu_control->add_menu_entry( 1, XmPUSHBUTTON );   // Copy		       5
 *   menu_control->add_menu_entry( 1, XmPUSHBUTTON );   // Paste 	       6
 */

void PingroupsPage::do_pingroups_menu ( Widget w, XtPointer client_data, XmAnyCallbackStruct * )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PingroupsPage *page = ( PingroupsPage *)evm_get_info_pointer ( w );
    int row = -2, col = -2;

    switch ( item_no )
    {
        case 2 :  /* Find Entry...  NOW create entry! */{
                page->EntryCell( row, col );
                char * name = page->FetchCellText( row, col, False, False );
                manage_findpingroup(name);
                delete [] name;
            }
            break;
        case 4 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 5 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 6 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);

            break;
        default:
            break;
    }
}

/*************************************************************************************
**************************************************************************************
   PintypesPage
**************************************************************************************
*************************************************************************************/

const char *pintype_headings[] = {
    "Name",
    "Direction",
    "Type",
    "Comment"
};

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void PintypesPage::UpdateColumnWidths( Boolean suppressRedraw,
                                       Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[PTY_LASTCOL];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[PTY_NAME]     = (int)(width * .18); // "Name",
    minWidths[PTY_DIRECTION]= (int)(width * .10); // "Direction",
    minWidths[PTY_TYPE]     = (int)(width * .18); // "Type",
    minWidths[PTY_COMMENT]  = (int)(width * .38); // "Comment",

    SetColMinWidths( minWidths, True, 0,7, suppressRedraw, overrideUser );
}

/*
 * FUNCTION:    PintypesPage
 * PURPOSE:     contruct the msd patterns page in all its glory
 */
PintypesPage::PintypesPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                             const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, pintype_headings, 1,
               sizeof(pintype_headings)/sizeof(char*) ), m_height(0), local_pintypes()
{
    SetUndoList(&SharedUndoList);
}

PintypesPage::~PintypesPage() // destructor, dump data, pointers you've allocated
{
    local_pintypes.remove_all_pointers();
}

char *PintypesPage::FetchCellText(int row, int col, Boolean , Boolean )
{
    // protect FetchCellText from non-initialized values 84747 03-30-2004 MEM
    if (row < 0 || col < 0) {
        return SHStrDup(NULL);
    }

    if ( row < local_pintypes.get_last()+1 )
    {
        SharedMemory::lock shmLock;  // get semaphore
        const char *namept = NULL;
        if ( local_pintypes[row]->GetObject() )
            namept = local_pintypes[row]->GetObject()->get_namm();
        else namept = "B0gu5";
        EVO_PinType *ptx = (EVO_PinType *) TR_FindSymbol ( namept, EV_PIN_TYPE );
        if ( ptx )
        {
            switch ( col )
            {
                case PTY_NAME : return SHStrDup( ptx->GetName() );
                case PTY_DIRECTION :
                {
                   if ( ptx->ValidDirection())
                      return SHStrDup(ptx->GetDirectionName( ptx->GetDirectionIndex(ptx->GetDirection()))  );
                }
                break;
                case PTY_TYPE :
                {
                   return SHStrDup( ptx->GetPinTypeName(ptx->GetType() ) );
                }
                case PTY_COMMENT : return SHStrDup(  ptx->GetComment() );
            }
        }
    }
    return SHStrDup( "" );
}


Boolean PintypesPage::StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* )
{
    EVO_PinType *ptx = NULL;
    // do vis/man check... can be an indication of undo processing.
    StoreTextIsVisible ( GetWidget());

    if ( row < local_pintypes.get_last()+1 )
    {
        SharedMemory::lock shmLock;  // get semaphore
        char *namept = NULL;
        ptx = local_pintypes[row]->GetPinType();
        if ( ptx )
        {
            switch ( col )
            {
                case PTY_NAME :{
                        if ( ptx->GetName() && text ) // are they both valid?
                            if ( strcmp ( ptx->GetName(), text) != 0 )
                            { // are they unequal?
                                   if (strcmp(ptx->GetName(), "ev_hwcs") == 0) {
                                      AlertStatus ( "The PinType ev_hwcs can not be edited. It is the system type hardware contraints PinType." );
                                   }
                                   else if ( ptx->Rename(text) ) // rename the pintype
				   {
				       ExamineObject (NULL); // make it visible
				       RedrawAll(); // make it visible
				   }
                            }
                    }
                    break;
                case PTY_DIRECTION :  {
                        ptx->SetDirection(ptx->GetDirectionValue(ptx->GetDirectionIndex(text)));
                        RedrawAll(); // make it visible
                    }
                    break;
                case PTY_TYPE :
                {
                    // 01-12-04 - MEM 81428
                    // watch out for error tool, not doing so will bring you the grab
                    // of death! This means ungrab the pointer and make sure the request
                    // is granted before continuing on. Note that if this is being called
                    // as a result of the PostBGMenu (i.e., completeEntry), then when
                    // we call the menu popup, the pointer will be re-grabbed on our
                    // behalf.
                    XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);
                    XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
                    XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
                    // end - MEM 81428

                   if(strlen(text)!=0)
                     ptx->SetType( ptx->GetPinTypeType(ptx->GetPinTypeIndex(text)));

                   SetHighPowerToggle( (ptx->GetBasePowerPinType() != NULL) ? True : False );

		   SetSerDesToggle( HasSerdesBehaviorFlags(ptx) ); // 133787

                   SerDesParametersFrame->ExamineObject(ptx);
                   HighPowerFrame->ExamineObject(ptx);
                   HighPowerEditorFrame-> ExamineObject (ptx);
                   RedrawAll(); // make it visible
                   if ( row < local_pintypes.get_last()+1 )
                   {
                       graybox *sendme = new graybox ( local_pintypes[row] );
                       ParameterFrame->ExamineObject ( sendme );
                   }

                }
                break;
                case PTY_COMMENT : ptx->PutComment(text); break;
            }
        }
    }
    else
    { // creating a pintype?
        SharedMemory::lock shmLock;  // get semaphore

        EV_CURTP->Notify(EV_TP_NT_STARTBATCH); // MEM 146032 01-15-2013 Tell who ever is listening to stop listening
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 02-25-2013 So no other messages are sent
        XFlush(gcm->get_display());            // now flush that message out quickly
        switch ( col )
        {
          case PTY_NAME :
                ptx = new(BASE_SHMINFO) EVO_PinType ( text );
                break;
            case PTY_DIRECTION :
                ptx = new(BASE_SHMINFO) EVO_PinType ( getUniqueName(EV_PIN_TYPE ) );
                if ( ptx )
                { /// make a auto_named pintype.
                    ptx->SetDirection(ptx->GetDirectionValue(ptx->GetDirectionIndex(text)));
                }
                break;
            case PTY_COMMENT :
                ptx = new(BASE_SHMINFO) EVO_PinType ( getUniqueName(EV_PIN_TYPE ) );
                if ( ptx )
                { /// make a auto_named pintype.
                    ptx->PutComment(text); break;
                }
                break;
          default:
            break;
        }
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 02-25-2013 So no other messages are sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 01-15-2013 Tell who ever is listening to START listening
                                                           // Note that we're sort of hacking this but, we want the flow tool
                                                           // to reread the subflow when this message is recieved
        XFlush(gcm->get_display());            // now flush that message out quickly


	// 133787 and fix the post-creation bug
	UpdateDisplay();
        ExamineObject (NULL); // make it visible
    }
    return TRUE;
}

void PintypesPage::SetHighPowerToggle(Boolean is_power)
{
   if ( is_power == True)
   {
      // Make the High Power Editor available only to the high power pins/
      XtManageChild(highPowerToggle);
      if (GetToggle(highPowerToggle))
      {
         XtManageChild (hipForm);
      }

   }
   else
   {
      if(XtIsRealized(highPowerToggle))
      {
         //SetToggle(highPowerToggle,False);
         // Make the High Power Editor available only to the high power pins/
         XtVaSetValues( paramForm,
                        XmNbottomAttachment, XmATTACH_FORM,
                        XmNbottomOffset, 4,
                        NULL);

         XtUnmanageChild (hipForm);
         XtUnmanageChild(highPowerToggle);
      }
   }
}

// control the parameter panel display thru the pintype editor
void PintypesPage::SetParametersToggle ( Boolean show )  //133787 more modularity
{
  if ( show )
    {
      XtManageChild(paramForm);
      SetSerDesToggle(SerDesParametersFrame->IsValid());
    }
  else
    XtUnmanageChild(paramForm);
}

// conditonally control the visibility of the serdes subpanel
void SetSerDesToggle(bool is_hsio) //, int tmpDebugWhereCalledFrom )
{
    if(GetToggle(parameterToggle)) // is the parameter panel visible
    {
      if(is_hsio) // show serdes subpanel
        {

            if(!XtIsManaged(serDesScrolledWindow))
            {
                XtManageChild (serDesScrolledWindow);

                XtVaSetValues( parameterScrolledWindow,
                               XmNtopAttachment, XmATTACH_WIDGET,
                               XmNtopWidget, serDesScrolledWindow,
                               NULL);

                XtManageChild (parameterScrolledWindow);
            }

        }
        else // hide serdes subpanel
        {
            if(XtIsManaged(serDesScrolledWindow))
            {
                XtVaSetValues( parameterScrolledWindow,
                               XmNtopAttachment, XmATTACH_FORM,
                               NULL);

                XtManageChild (parameterScrolledWindow);
                XtUnmanageChild (serDesScrolledWindow);
            }

        }
      XtManageChild (paramForm);  // and have the parameters panel update
    }
}

void PintypesPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    EVO_PinType *ptx = NULL;
    style->baseStyle = SH_STY_PLAIN;
    if ( row < local_pintypes.get_last()+1 )
    {
        SharedMemory::lock shmLock;  // get semaphore
        ptx = local_pintypes[row]->GetPinType();
        if(ptx)
        {
           switch ( col )
           {
               case PTY_NAME : break;
               case PTY_DIRECTION :  {
                    if ( ptx->ValidDirection())
                    {
                       if (direction_choices)
                       {
                          delete [] direction_choices;
                          direction_choices = NULL;
                       }
                       direction_choices = new const char*[ptx->GetNumDirections()];
                       for (int dir=0; dir < ptx->GetNumDirections(); dir++)
                          direction_choices[dir] = ptx->GetDirectionName(ptx->GetDirectionValue(dir));
                        style->changeBaseStyle(SH_STY_COMBO_BOX);
                        style->changeChoiceList(direction_choices,
                                                sizeof(direction_choices)*ptx->GetNumDirections()/sizeof(const char*), False);
                    }
                    else
                    { // not valid
                        style->changeBaseStyle(SH_STY_READ_ONLY);
                        style->changeBackground(gcm->get_color(RO_COLOR));
                    }
                }
                break;
               case PTY_TYPE : {
                    style->changeBaseStyle(SH_STY_COMBO_BOX);
                    style->setFlags (SH_NO_TEXT_EDIT);
                    if(type_choices)
                    {
                       delete [] type_choices;
                       type_choices = NULL;
                    }
                    type_choices = new const char*[ ptx->GetNumPinTypes()];
                    for(int type=0; type < ptx->GetNumPinTypes(); type++)
                       type_choices[type] = ptx->GetPinTypeName(ptx->GetPinTypeType(type));
                    style->changeChoiceList(type_choices,
                                            sizeof(type_choices)*ptx->GetNumPinTypes()/sizeof(const char*), False);
                }
                break;
            case PTY_COMMENT : break;
        }
    }
    }
    else
    {
        if ( col > PTY_NAME )
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);
            style->changeBackground(gcm->get_color(RO_COLOR));
        }
    }
}

void PintypesPage::PostBGMenu(int , int col, XEvent *event )
{
    if ( m_menu_control )
    {
        // 12-09-02 - MEM LTXun24855
        // watch out for error tool, not doing so will bring you the grab
        // of death! This means ungrab the pointer and make sure the request
        // is granted before continuing on. Note that if this is being called
        // as a result of the PostBGMenu (i.e., completeEntry), then when
        // we call the menu popup, the pointer will be re-grabbed on our
        // behalf.
        XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);
        XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
        XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
        // end - MEM LTXun24855

        switch ( col )
        {
            case 0: m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event ); break;
          //  case 5: m_menu_control->popup_menu ( 1, (XButtonPressedEvent*)event ); break;
            default: m_menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                break;
        }
    }
    else
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

// 130946 packagetool crashes after pintype delete
void PintypesPage::ClearSubeditors()
{
  TR_DEBUG0 ( DEVICE_TOOL, BIT_19, 0, "PintypesPage::ClearSubeditors()" );
  local_pintypes.remove_all_pointers();
  // force all subeditors to clear their objects
  set_the_active_object ( gbt_none, NULL, NULL );
  ParameterFrame->ClearEditor();
  HighPowerFrame->ClearEditor();
  HighPowerEditorFrame->ClearEditor();
  SerDesParametersFrame->ClearEditor(); // brought in for PMOS->UTL rebase to adjust for 130946
}

void PintypesPage::ExamineObject(void * )
{
  TR_DEBUG0 ( DEVICE_TOOL, BIT_19, 0, "PintypesPage::ExamineObject()" );
    BaseSymbol *obj_list[MAX_EV_OBJECTS];
    const char *name = NULL;
    int count = 0, ii= 0;
    int objects = 0, num = 0;
    datablob *data_c = NULL;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    set_the_active_object ( gbt_none, NULL, NULL );  // probe , set on row selection...
    HighPowerFrame->ExamineObject(NULL);  // 130946
    HighPowerEditorFrame->ExamineObject (NULL); // 130946
    ParameterFrame->ExamineObject (NULL); // 130946
    SerDesParametersFrame->ExamineObject (NULL); // brought in for PMOS->UTL rebase to adjust for 130946

    SetParametersToggle ( GetToggle(parameterToggle) ); // 133787

    local_pintypes.remove_all_pointers();

    for ( num = 0; num<MAX_EV_OBJECTS; num++ ) obj_list[num] = NULL;

    SharedMemory::lock shmLock;  // get semaphore
    objects = EV_GetObjectPtrList( obj_list, MAX_EV_OBJECTS, EV_PIN_TYPE, NULL, (boolean)FALSE );

    for ( ii=0; ii<objects; ii++ )
    {
        BaseSymbol *symbol = obj_list[ii];
        name = symbol->GetName();
        data_c = new datablob ( name, (int)EV_PIN_TYPE, (void*)symbol );
        local_pintypes.add_pointer_address( new graybox ( gbt_pintype, data_c ) );
    }

    objects++; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects )
        {
            if ( objects != 0 )
            {
                DeleteRows(ss_rows - objects, 0, False); // remove them from row 0?
            }
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

    // 130946 force recontext if parameters are cleared
    if ( ParameterFrame->GetObject() == NULL )
    {
      EntryCellChange( erow, ecol ); // do the restore action
    }

	UpdateColumnWidths( False, False );
}

void PintypesPage::InsertRow(void*, Boolean )
{
}
void PintypesPage::AppendRow(void*)
{
}
void PintypesPage::SelectionChange() // temp to make paramater sheet change
{
    int nn = HasSelection();
    int fr=0,tr=0, fc=0, tc=0;

    if ( nn == SH_COL_SELECTION )
    {
        if ( SelectedCells( fr, fc, tr, tc) )
            perform_sort ( fr, fc );
        // fprintf ( stderr, "SH_COL_SELECTION = %d to %d\n", fc, tc );
    }
}

void PintypesPage::perform_sort ( int row, int col ) // everybody should filter to here.
{
    if ( row == -1 )
    {
        // reset sort type?
    }

    int iBsort_reverse = sort_reverse;

    switch ( col )
    {
        case PTY_NAME : local_pintypes.pointer_sort(pintypename_sort, &iBsort_reverse); break;
        case PTY_DIRECTION :   local_pintypes.pointer_sort(pintypedir_sort, &iBsort_reverse); break;
        case PTY_TYPE :  local_pintypes.pointer_sort(pintypetype_sort, &iBsort_reverse); break;
      //  case PTY_MODE :   local_pintypes.pointer_sort(pintypemode_sort, &iBsort_reverse); break;
        case PTY_COMMENT : local_pintypes.pointer_sort(pintypecomt_sort, &iBsort_reverse); break;
        default:
            break;
    }
    RedrawAll();
}


// check for two conditions, serdes or behavior flags > 0, used to
// determine if the SerDesParametersFrame should be visible. 133787
Boolean PintypesPage::HasSerdesBehaviorFlags(EVO_PinType *ptn) const
{
  if ( ptn )
    {
      SharedMemory::lock shmLock;  // get semaphore
      if ( ptn->GetType() == SERDES_PIN ) return True;
      if ( ptn->GetNumBehaviorFlags() > 0 ) return True;
    }
  return False;
}

void PintypesPage::EntryCellChange(int row, int  ) // 7-15-02 VG
{
    if ( row < local_pintypes.get_last()+1 )
    {
        graybox *sendme = new graybox ( local_pintypes[row] );
        ParameterFrame->ExamineObject ( sendme );

        SharedMemory::lock shmLock;  // get semaphore
        const char *namept = NULL;
        if ( local_pintypes[row]->GetObject() )
            namept = local_pintypes[row]->GetObject()->get_namm();

        if ( namept )
        {
            EVO_PinType *ptx = (EVO_PinType *) TR_FindSymbol ( namept, EV_PIN_TYPE );
            if (ptx)
            {
               set_the_active_object (gbt_pintype , (void *)ptx, (char*)namept );
               SetHighPowerToggle( ( ptx->GetBasePowerPinType() != NULL) ? True : False );
               SetSerDesToggle(HasSerdesBehaviorFlags(ptx) ); // 133787
               SerDesParametersFrame->ExamineObject(ptx);
               HighPowerFrame->ExamineObject(ptx);
               HighPowerEditorFrame-> ExamineObject (ptx);
            }
            else set_the_active_object (gbt_none, NULL, NULL );
        }
        else set_the_active_object (gbt_none, NULL, NULL );
    }
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();
}

Boolean PintypesPage::CCPOk()
{
    int tr = 0, tc = 0, fr = 0, fc = 0;
    if ( SelectedCells( fr, fc, tr, tc ) )
    {
        if ( fc <= PTY_NAME || tc <= PTY_NAME )
        {
            return False;
        }
    }
    else if ( EntryCell( fr, fc ) )
    {
        if ( fc <= PTY_NAME )
        {
            return False;
        }
    }
    else
    {
        return False; // nothing selected and no entry cell
    }
    return True;
}

evm_multimenu *PintypesPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 111);
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "ptNameMenu", (XtCallbackProc)do_name_menu );
    menu_control->add_menu( 1, "ptCommentMenu", (XtCallbackProc) do_comment_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );

    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );
    return menu_control;
}

void PintypesPage::do_name_menu ( Widget w, XtPointer client_data, XtPointer)
{
    int row = 0, col = 0;
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PintypesPage *page = ( PintypesPage*)evm_get_info_pointer ( w );

    SharedMemory::lock shmLock;
    switch ( item_no )
    {
        case 2 :  /* Delete */
            {
                EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected pin types from memory?",
                               deleteObjectCB, NULL);
            }
            break;
        default:
            break;
     }
}

void PintypesPage::do_comment_menu ( Widget , XtPointer , XtPointer )
{
}

/*************************************************************************************
**************************************************************************************
     PintypeParameters
**************************************************************************************
*************************************************************************************/

const char *parameter_headings[] = {
    "Parameter",
    "Minimum",
    "Maximum"
};


PintypeParameters::PintypeParameters ( Arg args[], Cardinal ac, Widget sheet, Widget cmd )
: SpreadsheetInterface(), m_Column_Headings(NULL), m_cmdTextWidget(cmd),
m_menu_control(NULL), m_expression_display(0), ptsource()
{
    editorInit(parameter_headings, 1, sizeof(parameter_headings)/sizeof(char*) );
    m_expression_display = (int) ev_ShowValue;
    XtSetValues ( sheet, args, ac );
    XtVaSetValues ( sheet, spreadsheetNinterface, this, NULL );
    SetUndoList(&SharedUndoList);

	// add a handler to keep the width of the spreadsheet in sync. with the
	// width of the controlling window
	XtAddEventHandler ( sheet, StructureNotifyMask, False,
						(XtEventHandler)pintype_structure_handler, (XtPointer)this );
}

PintypeParameters::~PintypeParameters() // destructor, dump data, pointers you've allocated.
{
    delete [] m_Column_Headings;
    delete m_menu_control;
}
/*
 * FUNCTION:    pintype_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to
 */
void PintypeParameters::pintype_structure_handler( Widget /*widget*/, XtPointer data, XEvent *event )
{
    PintypeParameters *editor = NULL;

    switch ( event->type )
    {
        case ConfigureNotify :
            editor = (PintypeParameters*)data;
            if ( editor )
            {
				editor->UpdateColumnWidths(False, False);
            }
            break;
        default:
            break;
    }
}


void PintypeParameters::editorInit( const char **headings, int rows, int cols )
{
    int nn = 0;
    SetDimensions( rows, cols );
    SetRowHeading( SH_NO_HEADING );
    // because of the resync_size implementation, we need to save our column headings
    // here. If there are no headings, then we need to tell the spreadsheet widget
    // that there are no headings
    if ( headings )
    {
        // this could be replaced with char_list
        m_Column_Headings = new char*[cols + 1];
        for ( nn = 0; nn < cols; nn++ )
        {
            m_Column_Headings[nn] = SHStrDup(headings[nn]);
        }
        m_Column_Headings[cols] = NULL; // null terimated array of strings
        SetColHeading(SH_HEADING_STRING_LIST);
        SetColHeadings((const char **)m_Column_Headings);
    }
    else
    {
        SetColHeading( SH_NO_HEADING );
    }
}

void PintypeParameters::resync_size()
{
    int visible_rows = 0; // replace this with real information!
    EVO_PinType *ptx = (EVO_PinType*)ptsource.GetPinType();
    if ( ptx )
    {
        SharedMemory::lock shmLock;  // get semaphore
        visible_rows = ptx->GetNumRows();
    }

    //// note = HEY VAL, YOU CANT HAVE ZERO ROWS - REMEMBER!

    int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
    int cols = NCols();    // required to fill out the background color.

    // if we don't have any rows, then just get out of here
    if ( ss_rows == 0 )
    {
        return;
    }

    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,1);
    }

    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( visible_rows != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( visible_rows > ss_rows )
        {
            InsertRows(visible_rows - ss_rows, 0, False); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > visible_rows )
        {
            if ( visible_rows != 0 )
            {
                DeleteRows(ss_rows - visible_rows, 0, False); // remove them from row 0?
            }
            else DeleteRows(ss_rows - 1,0,False); // keep only one row
        }
    }
}

char *PintypeParameters::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
    const Expr *evc_ptr= NULL;
    const char *expr_str = NULL;

    // protect FetchCellText from non-initialized values 84747 03-30-2004 MEM
    if (row < 0 || col < 0) {
        return SHStrDup(NULL);
    }

    EVO_PinType *ptx = (EVO_PinType*)ptsource.GetPinType();
    if ( ptx )
    {
        SharedMemory::lock shmLock;  // get semaphore
        if ( col == 0 )
        {
            return SHStrDup( ptx->GetRowName(row));
        }
        else
        {
            evc_ptr = ptx->GetUserExpr(row,col-1);
            if ( evc_ptr )
            {
                if ( useValue == True )
                    expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
                else
                    expr_str = evc_ptr->DisplayCell ( ev_ShowExpr );

                // 	      fprintf ( stderr, "pp::FetchCellText (%d,%d,uv=%s) dm= %d, str= %s\n",
                // 			row, col, useValue?"T":"F", m_expression_display, expr_str );

                return( SHStrDup( expr_str));
            }
            else return SHStrDup( "" );
        }
    }
    else
        return SHStrDup( "" );
}

Boolean PintypeParameters::StoreCellText( int row, int col, const char *string, Boolean, SHUndoEvent* )
{
    Expr *evc_ptr= NULL;
    EVO_PinType *ptx = (EVO_PinType*)ptsource.GetPinType();
    if ( ptx )
    {
        SharedMemory::lock shmLock;  // get semaphore
        ptx->SetValue(row,col-1, string);
        if ( ptx->GetBasePowerPinType() != NULL )
           // Make the High Power Editor available only to the high power pins/
           XtManageChild(highPowerToggle);
        RedrawAll();
        HighPowerEditorFrame->RedrawAll(); // AE 11/02/07 100657
        HighPowerFrame->RedrawAll();       // AE 11/02/07 100657
    }
    return TRUE;
}

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void PintypeParameters::UpdateColumnWidths( Boolean suppressRedraw,
                                       Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[3];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[PTY_PARAMETER]    = (int)(width * .35); // "Parameter",
    minWidths[PTY_MIN]		= (int)(width * .33); // "Min",
    minWidths[PTY_MAX]     	= (int)(width * .33); // "Max",

    SetColMinWidths( minWidths, True, 0,3, suppressRedraw, overrideUser );
}

void PintypeParameters::FetchCellStyle( int, int col, SHStyleData *style )
{
    style->baseStyle = SH_STY_PLAIN;
    if ( col < 1 )
    {
        style->changeBaseStyle(SH_STY_READ_ONLY);
        style->changeBackground(gcm->get_color(RO_COLOR));
    }
}

void PintypeParameters::ClearEditor() // 130946
{
  TR_DEBUG0 ( DEVICE_TOOL, BIT_19, 0, "PintypeParameters::ClearEditor()" );
  ptsource.Zap();
}

EVO_PinType *PintypeParameters::GetObject()  // 130946 packagetool crashes after pintype delete
{
  return (EVO_PinType*) ptsource.GetPinType();
}

void PintypeParameters::ExamineObject(void *object)
{
    graybox *inobj = (graybox*)object;
    int objects = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    if ( inobj )
    {
        // check to see if its the same object to reduce
        // the screen thrashing.
        if ( inobj->GetObject() == ptsource.GetObject() ) return;

        ptsource.copy( inobj );
    }
    else
        ptsource.Zap();

    resync_size();

	UpdateColumnWidths(False, False);
    RedrawAll();
}

void PintypeParameters::PostBGMenu(int , int col, XEvent *event )
{
    if ( m_menu_control )
    {
        // 12-09-02 - MEM LTXun24855
        // watch out for error tool, not doing so will bring you the grab
        // of death! This means ungrab the pointer and make sure the request
        // is granted before continuing on. Note that if this is being called
        // as a result of the PostBGMenu (i.e., completeEntry), then when
        // we call the menu popup, the pointer will be re-grabbed on our
        // behalf.
        XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);
        XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
        XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
        // end - MEM LTXun24855

        switch ( col )
        {
            case 1: m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event ); break;
            case 2: m_menu_control->popup_menu ( 1, (XButtonPressedEvent*)event ); break;
            default: m_menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                break;
        }
    }
    else
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

evm_multimenu *PintypeParameters::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 3 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "pintypeminMenu", (XtCallbackProc)do_pintypemin_menu );
    menu_control->add_menu( 1, "pintypemaxMenu", (XtCallbackProc)do_pintypemax_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );

    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );

    return menu_control;
}

void PintypeParameters::do_pintypemin_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PintypesPage *page = ( PintypesPage *)evm_get_info_pointer ( w );
    switch ( item_no )
    {
	case 2: /* Clear Operation */
	    XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
	    edit_cut(NULL, NULL, NULL);
	    break;
        default:
	    break;
    }
}

void PintypeParameters::do_pintypemax_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PintypesPage *page = ( PintypesPage *)evm_get_info_pointer ( w );
    switch ( item_no )
    {
	case 2: /* Clear Operation */
	    XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
	    edit_cut(NULL, NULL, NULL);
	    break;
        default:
	    break;
    }
}

/*************************************************************************************
**************************************************************************************
  InstanceMapsPage
**************************************************************************************
*************************************************************************************/

const char *instanceMap_headings[] = {
    "Instance",
    "Sites"
};

InstanceMapsPage::InstanceMapsPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                                     const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, instanceMap_headings, 1,
               sizeof(instanceMap_headings)/sizeof(char*) ),
m_num_objects(0),m_expression_display(0)
{
    m_expression_display = (int) ev_ShowValue;
    SetUndoList(&SharedUndoList);
}

InstanceMapsPage::~InstanceMapsPage ()   // destructor, dump data, pointers you've allocated
{
    absource.Zap();
}

void InstanceMapsPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    style->baseStyle = SH_STY_PLAIN;
    if ( row >= m_num_objects )
    {
        if ( col == INS_INSTANCE )
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);
            style->changeBackground(gcm->get_color(RO_COLOR));
            style->changeTextVertAlign(SH_CENTER_ALIGN);
        }
        else if (col == INS_SITES)
        {
            Loadboard *abx = (Loadboard *)absource.GetAB();
            if (abx)
            {
                const char * data = FetchCellText( row, col, False, False );
                std::string cellData(data);
                delete [] data;
                if (abx->ValidInstance(cellData))
                {
                    style->changeBackground(gcm->get_color(GCM_WHITE));
                }
                else
                {
                    SharedMemory::lock shmLock;  // get semaphore
                    auto instanceMap = abx->GetInstanceMapAsStrings();
                    int instanceCount = instanceMap.size();
                    if (row >= instanceCount)
                        style->changeBackground(gcm->get_color(GCM_WHITE));
                    else
                        style->changeBackground(gcm->get_color(PAL_COLOR_1));
                }
            }
        }
    }
}

char *InstanceMapsPage::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
    if (row < 0 || col < INS_INSTANCE)
        return SHStrDup(NULL);  

    Loadboard *abx = (Loadboard *)absource.GetAB();
    if (!abx)
    return SHStrDup( "" );

    SharedMemory::lock shmLock;  // get semaphore
    auto instanceMap = abx->GetInstanceMapAsStrings();
    int instanceCount = instanceMap.size();
    if (row >= instanceCount)
        return SHStrDup( "" );

    if (col == INS_INSTANCE)
    {
        return SHStrDup( std::to_string(row).c_str() );
    }
     
    std::string rval;   
    for (int i = 0; i < instanceMap[row].size(); ++i)
    {
        if (i == 0)
            rval = instanceMap[row][i];
        else
            rval += ", " + instanceMap[row][i];
    }
    return SHStrDup(rval.c_str());
}

void InstanceMapsPage::EntryCellChange(int row, int col )
{
    return;
}

Boolean InstanceMapsPage::StoreCellText( int row, int col, const char *text, Boolean,
                                         SHUndoEvent* undoEvent )
{
    if (col != INS_SITES)
        return false;

    Loadboard *abx = (Loadboard *)absource.GetAB();
    if (!abx)
        return false;

    { // Scope lock
        SharedMemory::lock shmLock;  // get semaphore
        std::string fullRange = text?:"";
        int instances = abx->GetInstanceCount();
        int rows = NRows(); 
        if (row >= instances)
        {
            if (fullRange.empty())
                return false;
            abx->AddInstance(fullRange);
            resync_size();
        }
        else
            abx->SetInstanceSites(row, fullRange);
    }
    RedrawAll();
    return true;   
}


void InstanceMapsPage::resync_size()
{

    Loadboard *abx = (Loadboard *)absource.GetAB();
    if (!abx)
        return;

    int objects = abx->GetInstanceCount() + 1;

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects )
        {
            if ( objects != 0 )
            {
                DeleteRows( ss_rows - objects, 0, False); // remove them from row 0?
            }
        }
    }
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

}

void InstanceMapsPage::ExamineObject(void *object)
{
    graybox *inobj = (graybox*)object; // we don't get to keep ANY of this!
    int objects = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }
    if ( inobj )
    {
        set_the_active_object( gbt_calibration, inobj->GetParentPointer(), inobj->GetParentName() );
        absource.copy( inobj->GetType(), inobj->GetObject(), inobj->GetParentType(), inobj->GetParent() );
    }
    else
    {
        set_the_active_object ( gbt_none, NULL, NULL );  // probe , set on row selection...
        absource.Zap();
    }
    resync_size();
}

void InstanceMapsPage::do_instance_menu (Widget w, XtPointer client_data, XtPointer)
{
    
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    InstanceMapsPage *page = ( InstanceMapsPage *)evm_get_info_pointer ( w );


    switch ( item_no )
    {
        case 2 :  /* Delete  */
            {
                // detemine what is selected
                int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;
                if ( !page->SelectedCells(fr, fc, tr, tc ) )
                {
                    page->EntryCell( fr, fc );
                    tr = fr;
                    tc = fc;
                }
                Loadboard *abx = (Loadboard *)page->absource.GetAB();
                if ( abx )
                {
                    SharedMemory::lock shmLock;  // get semaphore
                    abx->RemoveInstance(fr);
                    page->resync_size();
                }
            }
            break;
        case 4 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 5 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 6 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
    page->RedrawAll();
}


evm_multimenu* InstanceMapsPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 3);
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "instanceMMenu", (XtCallbackProc)InstanceMapsPage::do_instance_menu );
    menu_control->add_menu( 1, "instanceMSiteMenu", (XtCallbackProc)InstanceMapsPage::do_instance_menu );

    menu_control->add_menu_entry( 0, XmTITLE, 1, 0, -1, 0, "Instance" );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON, 1, 0, -1, 0, "Delete Row" );

    menu_control->add_menu_entry( 1, XmTITLE, 1, 0, -1, 0, "Sites" );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON, 1, 0, -1, 0, "Delete Row" );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON, 1, 0, -1, 0, "Cut" ); //  cut
    menu_control->add_menu_entry( 1, XmPUSHBUTTON, 1, 0, -1, 0, "Copy" ); //  copy
    menu_control->add_menu_entry( 1, XmPUSHBUTTON, 1, 0, -1, 0, "Paste" ); //  paste **/

    return menu_control;
}

void InstanceMapsPage::PostBGMenu(int row, int col, XEvent *event )
{
    if ( m_menu_control )
    {
        // 12-09-02 - MEM LTXun24855
        // watch out for error tool, not doing so will bring you the grab
        // of death! This means ungrab the pointer and make sure the request
        // is granted before continuing on. Note that if this is being called
        // as a result of the PostBGMenu (i.e., completeEntry), then when
        // we call the menu popup, the pointer will be re-grabbed on our
        // behalf.
        XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);
        XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
        XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
        // end - MEM LTXun24855

        if ( col < 0 )
        {
            int fr = 0, fc = 0, tr = 0, tc = 0;
            col = 0;
            if ( !SelectedCells( fr, fc, tr, tc) )
            {
                SelectRows( row, row );
            }
        }
        switch ( col )
        {
            case 0: m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event ); break;
            case 1: m_menu_control->popup_menu ( 1, (XButtonPressedEvent*)event ); break;
            default: m_menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                break;
        }
    }
    else
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}


/*************************************************************************************
**************************************************************************************
  CalibrationsPage
**************************************************************************************
*************************************************************************************/

const char *calib_headings[] = {
    "Channel",
    "Calibration Factor"
};


/*
 * FUNCTION:    CalibrationsPage
 * PURPOSE:     contruct the msd patterns page in all its glory
 */
CalibrationsPage::CalibrationsPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                                     const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, calib_headings, 1,
               sizeof(calib_headings)/sizeof(char*) ),
m_num_objects(0),m_expression_display(0)
{
    m_expression_display = (int) ev_ShowValue;
    SetUndoList(&SharedUndoList);
}

CalibrationsPage::~CalibrationsPage()   // destructor, dump data, pointers you've allocated
{
    absource.Zap();
}

void CalibrationsPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    style->baseStyle = SH_STY_PLAIN;
    if ( row >= m_num_objects )
    {
        if ( col == 1 )
        {
            style->changeBaseStyle(SH_STY_READ_ONLY);
            style->changeBackground(gcm->get_color(RO_COLOR));
        }
    }
}
void CalibrationsPage::EntryCellChange(int, int )
{
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();
}

Boolean CalibrationsPage::CCPOk()
{
    int tr = 0, tc = 0, fr = 0, fc = 0;
    if ( SelectedCells( fr, fc, tr, tc ) )
    {
        if ( fc <= CAL_NAME || tc <= CAL_NAME )
        {
            return False;
        }
    }
    else if ( EntryCell( fr, fc ) )
    {
        if ( fc <= CAL_NAME )
        {
            return False;
        }
    }
    else
    {
        return False; // nothing selected and no entry cell
    }
    return True;
}

char *CalibrationsPage::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
    // protect FetchCellText from non-initialized values 84747 03-30-2004 MEM
    if (row < 0 || col < 0) {
        return SHStrDup(NULL);
    }

    Loadboard *abx = (Loadboard *)absource.GetAB();
    if ( abx )
    {
        if ( row < abx->NumTCCalRow () )
        {
            SharedMemory::lock shmLock;  // get semaphore
            if ( col == CAL_NAME )
            {
                if ( abx->GetTCCalRowChan( row ) >= 0 )
					return( SHStrDup(  abx->GetTCCalRowChanName(row) ) );
            }
            else if ( col == CAL_FACTOR )
            {
                const char *expr_str = NULL;
                const Expr *fred = abx->GetTCCalRow ( row);
                if ( fred )
                {
                   if ( !useValue )
                   {
                      expr_str = fred->DisplayCell( (ev_ExprDisplayMode)ev_ShowExpr);
                   }
                   else
                   {
                       expr_str = fred->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
                   }
                    return SHStrDup( expr_str);
                }
            }
        }
    }
    return SHStrDup( "" );
}

Boolean CalibrationsPage::StoreCellText( int row, int col, const char *text, Boolean,
                                         SHUndoEvent* undoEvent )
{
    // do vis/man check... can be an indication of undo processing.
    StoreTextIsVisible ( GetWidget());

    Loadboard *abx = (Loadboard *)absource.GetAB();
    if ( abx )
    {
        SharedMemory::lock shmLock;  // get semaphore
        if ( row >= 0 )
        {
            if ( row >= abx->NumTCCalRow () )
            {
                SharedUndoList.Clear();     // kills undo
                UpdateStatus( "Cleared undo list." );
                abx->AllocTCCalRow();
            }
            if ( col == CAL_NAME )
            {   // set a tc

                if ( text == NULL || text[0] == '\0' )
                {
                    // zap the thing
                    abx->ZapTCCalRowChan(row);
                }
                else
                {
                    int tc = (int) evX_GetResource(text);
                    if ( tc != UTL_NULL_RESOURCE )
                        abx->SetTCCalRowChan ( row, tc, text);
                }
                if ( undoEvent )
                {
                    undoEvent->SetDone( True );
                    undoEvent->SetGroupId( -1 );
                }
            }
            else if ( col == CAL_FACTOR )
            {
                // add the undo event if we're supposed to. InsertUndoEvent
                // determines if it is necessary and does the right thing
                InsertUndoEvent( undoEvent, row, col, text, 0 );

                // set cal factor
                if ( text == NULL || text[0] == '\0' )
                { // zap the thing i.e. CLEAR IT!
                    abx->ZapTCCalRow (row);
                }
                else {
                    abx->SetTCCalRow ( row, text );
                }
            }
        }
        m_num_objects = abx->NumTCCalRow();
        resync_size();
        RedrawAll();
    }
    return TRUE;
}

void CalibrationsPage::DeleteCalRow( int row, Boolean suppressRedraw )
{
    Loadboard *abx = (Loadboard *)absource.GetAB();
    m_num_objects = 0;
    if ( abx )
    {
        SharedMemory::lock shmLock;  // get semaphore
        abx->DeleteTCCalRow( row );
        m_num_objects = abx->NumTCCalRow();
        resync_size();
        if ( suppressRedraw )
        {
            RedrawAll();
        }
    }
}

void CalibrationsPage::ExamineObject(void *object)
{
    graybox *inobj = (graybox*)object; // we don't get to keep ANY of this!
    int objects = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    // fprintf ( stderr, "CalibrationsPage::ExamineObject() ab = %s\n", inobj->GetParent()->get_namm() );
    if ( inobj )
    {
        set_the_active_object( gbt_calibration, inobj->GetParentPointer(), inobj->GetParentName() );  // probe , set on row selection...
        // switch parent/object for this call
        absource.copy( inobj->GetType(), inobj->GetObject(), inobj->GetParentType(), inobj->GetParent() );
    }
    else
    {
        set_the_active_object ( gbt_none, NULL, NULL );  // probe , set on row selection...
        absource.Zap();
    }

    Loadboard *abx = (Loadboard *)absource.GetAB();
    m_num_objects = 0;
    if ( abx )
    {
        SharedMemory::lock shmLock;  // get semaphore
        m_num_objects = abx->NumTCCalRow();
    }

    resync_size();
}

void CalibrationsPage::resync_size()
{
    int objects = m_num_objects + 1; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects )
        {
            if ( objects != 0 )
            {
                DeleteRows( ss_rows - objects, 0, False); // remove them from row 0?
            }
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

}
/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void CalibrationsPage::UpdateColumnWidths( Boolean suppressRedraw,
                                           Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[2];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[CAL_NAME]     = (int)(width * .48); // "Name",
    minWidths[CAL_FACTOR]     = (int)(width * .47); // "pins",

    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );
}

void CalibrationsPage::PostBGMenu(int row, int col, XEvent *event )
{
    if ( m_menu_control )
    {
        // 12-09-02 - MEM LTXun24855
        // watch out for error tool, not doing so will bring you the grab
        // of death! This means ungrab the pointer and make sure the request
        // is granted before continuing on. Note that if this is being called
        // as a result of the PostBGMenu (i.e., completeEntry), then when
        // we call the menu popup, the pointer will be re-grabbed on our
        // behalf.
        XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);
        XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
        XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
        // end - MEM LTXun24855

        if ( col < 0 )
        {
            int fr = 0, fc = 0, tr = 0, tc = 0;
            col = 0;
            if ( !SelectedCells( fr, fc, tr, tc) )
            {
                SelectRows( row, row );
            }
        }
        switch ( col )
        {
            case 0: m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event ); break;
            case 1: m_menu_control->popup_menu ( 1, (XButtonPressedEvent*)event ); break;
            default: m_menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                break;
        }
    }
    else
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

evm_multimenu *CalibrationsPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 3 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "calTcMenu", (XtCallbackProc)CalibrationsPage::do_caltc_menu );
    menu_control->add_menu( 1, "calExprMenu", (XtCallbackProc)CalibrationsPage::do_calexpr_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // clear tc
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // del row

    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // expr
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); //  cut
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); //  copy
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); //  paste

    return menu_control;
}

void CalibrationsPage::do_caltc_menu ( Widget w, XtPointer client_data, XtPointer )
{
    int row = 0, col = 0;
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    CalibrationsPage *page = ( CalibrationsPage *)evm_get_info_pointer ( w );

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // clear
            {
                int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;
                if ( !page->SelectedCells(fr, fc, tr, tc ) )
                {
                    page->EntryCell( fr, fc );
                    tr = fr;
                    tc = fc;
                }
                for ( ii = fr; ii <= tr; ii++ )
                {
                    page->StoreCellText( ii, CAL_NAME, NULL, False );
                }
                page->RedrawAll();
            }
            break;
        case 3: // delete
            {
                int fr = 0, fc = 0, tr = 0, tc = 0;
                if ( !page->SelectedCells(fr, fc, tr, tc) )
                {
                    if ( !page->EntryCell(fr, fc) )
                    {
                        page->SelectRows( fr, fr );
                    }
                }

                EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected calibration rows from memory?",
                               deleteCellRowCB, NULL );
            }
            break;
        default:
            break;
    }



}
void CalibrationsPage::do_calexpr_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    CalibrationsPage *page = ( CalibrationsPage *)evm_get_info_pointer ( w );


    switch ( item_no )
    {
        case 2 :  /* Expr  */{
                // detemine what is selected
                int tr = 0, tc = 0, fc = 0, fr = 0, ii = 0;
                if ( !page->SelectedCells(fr, fc, tr, tc ) )
                {
                    page->EntryCell( fr, fc );
                    tr = fr;
                    tc = fc;
                }
                Loadboard *abx = (Loadboard *)page->absource.GetAB();
                if ( abx )
                {
                    SharedMemory::lock shmLock;  // get semaphore
                    const Expr* expr =abx->GetTCCalRow( fr );
                    if ( expr )
                    {
                        if ( expr_comm->examine_object( expr ) )
                            set_watch_cursor (XtWindow ( mainWindow ), "Busy...");
                    }
                }
            }

            break;
        case 4 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 5 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 6 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);

            break;
        default:
            break;
    }
}


#define M3_CREAT_xtrol 0  // popup menus
#define M3_WR_xtrol 1
#define M3_LPIN_xtrol 2
#define M3_GO_xtrol 3
#define M3_SEC_xtrol 4
#define M3_VOM_xtrol 5
#define M3_LOG_xtrol 6
#define M3_LAST_xtrol 7

static Bgo_sm *TRANSFER_BGO = NULL, *SAVED_BGO = NULL;

extern evm_multimenu *menu_control_graphics;
extern Gcm *gcm;
extern int group_mode, locating;
extern int per_pin_mode;

void do_creat_menu( Widget, XtPointer, XmAnyCallbackStruct * );
void do_wrgo_menu( Widget, XtPointer,  XmAnyCallbackStruct * );
void do_lpin_menu( Widget, XtPointer, XmAnyCallbackStruct * );
void do_wrgo_menu( Widget, XtPointer, XmAnyCallbackStruct * );
void do_sec_menu( Widget, XtPointer,  XmAnyCallbackStruct * );
void do_vomlog_menu ( Widget, XtPointer client_data, XmAnyCallbackStruct * );
void make_big_rect (int x, int y, int width, int height ); // gets total area of exposures
void clip_active_area();
void reset_expose_area();
void set_graphics_scrollbars();
void redraw_expose ( node_list *heady );
int get_x_snap();
int get_y_snap();
void grow_pin_area ( int x1, int y1, int x2, int y2 );
void deselect_last ();
void mag_xor ( int ctrx, int ctry );
void grow_select_area ( int x1, int y1, int x2, int y2 );
void cancel_magnifying_glass( int lx, int ly );
void pin_block_area ( int pin_style, int x1, int y1, int x2, int y2 );
void pan_start ( int px, int py );
void pan_xor ( int ctrx, int ctry );
void cancel_pan ( int px, int py );
void set_select_area (int x1, int y1, int x2, int y2);


// helper function to allow us to clear the TRANSFER_BGO in other files
void clear_transfer_bgo()
{
    //Set it to Null
    TRANSFER_BGO = NULL;
}

GraphicsPage::GraphicsPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                             const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, NULL, 1, 0 ),
lbsource(), Da(0), done_init(0),
head(NULL), CO(NULL), internal_mode(EVDT_INTERFACE_VOM),
add_object_type(0), object_fg(PAL_COLOR_1), keeper(False)  // 86614 08-17-2004 MEM
{
    lbsource.Zap();
    m_editor_form = eform; // connect the dots... this is a rouge editor.
}

GraphicsPage::~GraphicsPage()
{
    if (head) {
        delete head;
        head = NULL;
    }
    if (CO) {
        delete CO;
        CO = NULL;
    }
    lbsource.Zap();
}
void GraphicsPage::Refresh(int)
{
    // 81709 04-22-2004 MEM
    node_list *headx = get_head();
    if ( headx == NULL ) return;

    headx->clear_window();
    headx->draw_list();

}
void GraphicsPage::ExamineObject( void *object  )
{
    graybox *inobj = (graybox*)object;
    if ( inobj )
    {
        set_the_active_object ( gbt_graphics, inobj->GetParentPointer(), inobj->GetParentName() );  // probe , set on row selection...
        //  --- reverse order of parent, object
        lbsource.copy( inobj->GetType(), inobj->GetObject(), inobj->GetParentType(), inobj->GetParent() );
    }
    else
    {
        set_the_active_object ( gbt_none, NULL, NULL );  // probe , set on row selection...
        lbsource.Zap();
    }

    if ( head )
        head->pin_factory( lbsource.GetAB() );  // do it.
}

Loadboard *GraphicsPage::getAB()
{
    return lbsource.GetAB();
}

void GraphicsPage::set_mode ( int value )  // change the mode in the graphics editor
{
    internal_mode = value;
}

void GraphicsPage::set_draw_type ( int value ) // change the object in the graphics editor
{
    add_object_type = value;
}

void GraphicsPage::set_draw_fg ( int value )  // change the fg color in the graphics editor
{
    object_fg  = value;
}

void GraphicsPage::set_draw_keep ( int value ) // keep selection in the graphics editor
{
    keeper = value;
}

void GraphicsPage::log_widgets ( Widget w1, Widget w2, Widget w3, Widget w4,
                                 Widget w5,Widget w6, Widget w7 )
{
    Da = w1;
    Vsb= w2;
    Hsb = w3;
    Edit = w4;
    Oomb = w5;
    Comb =w6;
    Keepsel = w7;

    //   fprintf ( stderr, "GraphicsPage  m_editor_form = %X \n", m_editor_form );
    //   fprintf ( stderr, "GraphicsPage  m_cmdTextWidget = %X \n", m_cmdTextWidget );
    //   fprintf ( stderr, "GraphicsPage  m_row_height = %d \n", m_row_height );
    //   fprintf ( stderr, "GraphicsPage  m_min_col_width = %d \n",m_min_col_width  );
    //   fprintf ( stderr, "GraphicsPage  m_Column_Headings = %X \n", m_Column_Headings );
    //   fprintf ( stderr, "GraphicsPage  m_widget_height = %X \n", m_widget_height );
    //   fprintf ( stderr, "GraphicsPage  m_Name = %X \n", m_Name );
    //   fprintf ( stderr, "GraphicsPage  m_menu_control = %X \n", m_menu_control );
    //   fprintf ( stderr, "GraphicsPage  m_expression_display = %d \n",m_expression_display  );
    //   fprintf ( stderr, "GraphicsPage  Da = %X \n", Da  );
    //   fprintf ( stderr, "GraphicsPage  Vsb = %X \n", Vsb  );
    //   fprintf ( stderr, "GraphicsPage  Hsb = %X \n", Hsb  );
    //   fprintf ( stderr, "GraphicsPage  Edit = %X \n", Edit  );
    //   fprintf ( stderr, "GraphicsPage  Oomb = %X \n", Oomb  );
    //   fprintf ( stderr, "GraphicsPage  Comb = %X \n", Comb  );
    //   fprintf ( stderr, "GraphicsPage  Keepsel = %X \n", Keepsel );

    if ( Vsb )
    {
        XtAddCallback ( Vsb, XmNvalueChangedCallback,  // hook up cb too!
                        (XtCallbackProc) GraphicsPage::scroll_vert, (XtPointer)this );
        XtAddCallback ( Vsb, XmNdragCallback,  // hook up cb too!
                        (XtCallbackProc) GraphicsPage::scroll_vert, (XtPointer)this );
    }

    if ( Hsb )
    {
        XtAddCallback ( Hsb, XmNvalueChangedCallback,  // hook up cb too!
                        (XtCallbackProc) GraphicsPage::scroll_horz, (XtPointer)this );
        XtAddCallback ( Hsb, XmNdragCallback,  // hook up cb too!
                        (XtCallbackProc) GraphicsPage::scroll_horz, (XtPointer)this );
    }

    if ( Da )
        XtAddEventHandler ( Da,  // catch events OD style
                            ButtonPressMask | MotionNotify | Button1MotionMask | Button2MotionMask
                            | Button3MotionMask | ButtonReleaseMask | ExposureMask | StructureNotifyMask
                            | EnterWindowMask | LeaveWindowMask | KeyPressMask | OwnerGrabButtonMask,
                            False, // handle non-maskable events
                            (XtEventHandler) GraphicsPage::x_events, // the callback to connect to
                            this ); // client data pointer

    if ( CO == NULL ) // protect against re-entrancy !!!!
        CO = new sCOORD;  // make a sCOORD = floating point math COORD keeper

    if ( head == NULL )
        head = new node_list();

    CO->swid = XtWindow ( Da );
    CO->setLimits ( 0, 0, 7000, 7000 );           // setup coord keeper
    CO->setScaling( 1.0, 1.0 );                   // scaling
    CO->setViewportOrigin ( 0, 0 );               // viewport origin
    CO->setViewportExtents ( 500, 500 );          // viewport extents

    head->assign_coordgcm( CO, gcm );
    head->set_text_view ( 1, 3);
}

void GraphicsPage::scroll_vert(Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
    GraphicsPage *sfx = ( GraphicsPage*)xptb;
    int old_value = 0, new_value = 0;
    switch ( call->reason )
    {
        case XmCR_DRAG :
        case XmCR_VALUE_CHANGED :{
                node_list *headx = sfx->get_head();
                if ( headx )
                {
                    sCOORD *xco = headx->get_coord();
                    if ( xco )
                    {
                        new_value = call->value;
                        old_value = xco->tX();
                        xco->setViewportOrigin ( old_value, new_value );
                        headx->clear_window();
                        headx->draw_list();
                    }
                }
            }
            break;
        default :
            break;
    }
}

void GraphicsPage::scroll_horz(Widget, XtPointer xptb, XmScrollBarCallbackStruct *call )
{
    GraphicsPage *sfx = ( GraphicsPage*)xptb;
    int old_value = 0, new_value = 0;

    switch ( call->reason )
    {
        case XmCR_DRAG :
        case XmCR_VALUE_CHANGED :{
                node_list *headx = sfx->get_head();
                if ( headx )
                {
                    sCOORD *xco = headx->get_coord();
                    if ( xco )
                    {
                        new_value = call->value;
                        old_value = xco->tY();
                        xco->setViewportOrigin ( new_value, old_value );
                        headx->clear_window();
                        headx->draw_list();
                    }
                }
            }
            break;
        default :
            break;
    }
}


void GraphicsPage::init_gfx()
{
    if ( Da == NULL ) return;
    if ( XtWindow (Da) == 0 ) return;

    menu_control_graphics = new evm_multimenu ( Da, M3_LAST_xtrol );
    menu_control_graphics->add_menu( M3_CREAT_xtrol, "gcreatMenu", (XtCallbackProc)do_creat_menu );
    menu_control_graphics->add_menu( M3_WR_xtrol,    "gwrMenu",    (XtCallbackProc)do_wrgo_menu );
    menu_control_graphics->add_menu( M3_LPIN_xtrol,  "glpinMenu",  (XtCallbackProc)do_lpin_menu );
    menu_control_graphics->add_menu( M3_GO_xtrol,    "ggoMenu",    (XtCallbackProc)do_wrgo_menu );
    menu_control_graphics->add_menu( M3_SEC_xtrol,   "gsecMenu",   (XtCallbackProc)do_sec_menu );
    menu_control_graphics->add_menu( M3_VOM_xtrol,   "gvomMenu",   (XtCallbackProc)do_vomlog_menu );
    menu_control_graphics->add_menu( M3_LOG_xtrol,   "glogMenu",   (XtCallbackProc)do_vomlog_menu );

    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmTITLE  );
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmSEPARATOR );
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); //locator
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); //move to 0,0
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); //zoom in
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); //zoom out
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); //zoom to scale 1
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); //zoom to last scale
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); // alignment dialog
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); // workspace dialog
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); // scale dialog
    menu_control_graphics->add_menu_entry( M3_CREAT_xtrol, XmPUSHBUTTON ); // autofit

    menu_control_graphics->add_menu_entry( M3_WR_xtrol, XmTITLE  );
    menu_control_graphics->add_menu_entry( M3_WR_xtrol, XmSEPARATOR );
    menu_control_graphics->add_menu_entry( M3_WR_xtrol, XmPUSHBUTTON ); //raise
    menu_control_graphics->add_menu_entry( M3_WR_xtrol, XmPUSHBUTTON ); //lower
    menu_control_graphics->add_menu_entry( M3_WR_xtrol, XmPUSHBUTTON ); //delete
    menu_control_graphics->add_menu_entry( M3_WR_xtrol, XmPUSHBUTTON ); //recolor...
    menu_control_graphics->add_menu_entry( M3_WR_xtrol, XmPUSHBUTTON ); //enter text...

    menu_control_graphics->add_menu_entry( M3_LPIN_xtrol, XmTITLE  );
    menu_control_graphics->add_menu_entry( M3_LPIN_xtrol, XmSEPARATOR );
    menu_control_graphics->add_menu_entry( M3_LPIN_xtrol, XmPUSHBUTTON ); //delete
    menu_control_graphics->add_menu_entry( M3_LPIN_xtrol, XmPUSHBUTTON ); //rotate text

    menu_control_graphics->add_menu_entry( M3_GO_xtrol, XmTITLE  );
    menu_control_graphics->add_menu_entry( M3_GO_xtrol, XmSEPARATOR );
    menu_control_graphics->add_menu_entry( M3_GO_xtrol, XmPUSHBUTTON ); //raise
    menu_control_graphics->add_menu_entry( M3_GO_xtrol, XmPUSHBUTTON ); //lower
    menu_control_graphics->add_menu_entry( M3_GO_xtrol, XmPUSHBUTTON ); //delete
    menu_control_graphics->add_menu_entry( M3_GO_xtrol, XmPUSHBUTTON ); //recolor...

    menu_control_graphics->add_menu_entry( M3_SEC_xtrol, XmTITLE  );
    menu_control_graphics->add_menu_entry( M3_SEC_xtrol, XmSEPARATOR );
    menu_control_graphics->add_menu_entry( M3_SEC_xtrol, XmPUSHBUTTON ); //delete pinname

    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmTITLE  );
    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmSEPARATOR );
    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmPUSHBUTTON ); //display...
    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmPUSHBUTTON ); //locator
    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmPUSHBUTTON ); //move to 0,0
    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmPUSHBUTTON ); //zoom in
    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmPUSHBUTTON ); //zoom out
    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmPUSHBUTTON ); //zoom to scale 1
    menu_control_graphics->add_menu_entry( M3_VOM_xtrol, XmPUSHBUTTON ); //autofit

    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmTITLE  );
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmSEPARATOR );
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmPUSHBUTTON ); //display...
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmPUSHBUTTON ); //locator
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmPUSHBUTTON ); //move to 0,0
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmPUSHBUTTON ); //zoom in
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmPUSHBUTTON ); //zoom out
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmPUSHBUTTON ); //zoom to scale 1
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmPUSHBUTTON ); //autofit
    menu_control_graphics->add_menu_entry( M3_LOG_xtrol, XmPUSHBUTTON ); //exit


    int limit_w = 5000, limit_h = 5000;

    head->extent_max ( &limit_w, &limit_h ); // collect max extents
    if ( limit_w < 5000 ) limit_w = 5000; // nothing is in there, reset to nominal.
    else  limit_w += (int)(limit_w * .25); // add some breathing room
    if ( limit_h < 5000 ) limit_h = 5000;
    else  limit_h += (int)(limit_h * .25);
    sCOORD *xco = head->get_coord();
    if ( xco )
        xco->setLimits ( 0, 0, limit_w, limit_h );

    done_init = 1;
}

void GraphicsPage::x_events ( Widget drawingArea, XtPointer booya, XEvent *event )
{
    GraphicsPage *page = (GraphicsPage*)booya;
    static int expose_gfx = False;
    static int anchorX_local=0, anchorY_local=0, lastX=0, lastY=0; // for RB functions

    static int start_pgid = 0;

    node_list *headx = page->get_head();
    if ( headx == NULL ) return;

    sCOORD *xco = headx->get_coord();
    if ( xco == NULL ) return;

    switch ( event->type )
    {
        case Expose :
            TR_DEBUG0 ( DEVICE_TOOL, BIT_3, 0, "x_events_graphics ()Expose");
            if ( expose_gfx == False )
            {
                Dimension width = 0, height = 0;
                XtVaGetValues ( drawingArea, XmNheight, &height, XmNwidth, &width, NULL );
                xco->swid = XtWindow ( drawingArea );
                xco->setViewportExtents ( width, height );   // viewport extents
                set_graphics_scrollbars();
                page->init_gfx();
            }
            reset_expose_area();
            do
            {
                make_big_rect ( event->xexpose.x, event->xexpose.y,    // collect rectangles
                                event->xexpose.width,  event->xexpose.height );
            }
            while ( XCheckWindowEvent( gcm->get_display(), XtWindow(drawingArea), ExposureMask, event) );
            redraw_expose ( headx );
            clip_active_area();
            break;
        case ConfigureNotify :
            TR_DEBUG0 ( DEVICE_TOOL, BIT_3, 0, "x_events_graphics() ConfigureNotify ");{
                xco->setViewportExtents ( event->xconfigure.width, event->xconfigure.height );   // viewport extent
                set_graphics_scrollbars();
                XFlush( gcm->get_display() );
            }
            break;
        case ButtonPress:
            if ( ( page->get_draw_type() != 0 ) && ( event->xbutton.button == 1 ) &&
                 ( page->get_mode() == EVDT_INTERFACE_EDIT_AB ) && ( locating == 0 ) )
            {  // insert an BGO object
                if ( page->get_draw_type() == 1 || page->get_draw_type() == 2 )
                {  // group create pins
                    anchorX_local = lastX = event->xbutton.x;
                    anchorY_local = lastY = event->xbutton.y;  // save these coords for the "area select" operation
                    // head->pin_factory(  add_object_type, event->xbutton.x, event->xbutton.y, object_fg, head->get_font_view() );
                    grow_pin_area ( anchorX_local, anchorY_local, lastX, lastY );
                    group_mode = 1; // set flag
                }
                else
                {  // one-at-a-timers
                    if ( page->get_draw_type() > 2 )
                        headx->graphics_factory( page->get_draw_type(),
                                                 event->xbutton.x, event->xbutton.y,
                                                 page->get_draw_fg(),
                                                 headx->get_font_view() );
                    TRANSFER_BGO = (Bgo_sm*)headx->get_selected_object();
                    if ( TRANSFER_BGO )
                        TRANSFER_BGO->rubberInit ( event->xbutton.x, event->xbutton.y, 0, get_x_snap(), get_y_snap() ); // start RB process
                    if ( page->get_draw_keep() == False )
                    // if ( XmToggleButtonGetState (   ) ) // unset selection
                    {
                        EVM_set_option (objectOptionMenu, 0 ); // unkeep_draw_arbiter ();
                        page->set_draw_type ( 0 );
                    }


                }
            }
            else
            {
                if ( locating > 0 ) TRANSFER_BGO = NULL;  /// this is locator mode !!! 9-7-91 VG
                else TRANSFER_BGO = (Bgo_sm*) headx->find_object ( event->xbutton.x, event->xbutton.y );

                if ( TRANSFER_BGO != NULL )
                { // if a  BGO was found ....
                    if ( event->xbutton.button == 1 )
                    {
                        switch ( page->get_mode() )
                        {
                            case EVDT_INTERFACE_EDIT_AB : // edit lb
                                deselect_last (); // take care of the prevoiusly selected  object
                                TRANSFER_BGO->setSelect(1); // select this object
                                headx->draw_list ();/* newer '91 */
                                TRANSFER_BGO = NULL;        // let it go
                                break;
				//  case EVDT_INTERFACE_EDIT_PP : // pn,ppid,tc & pt
                            case EVDT_INTERFACE_EDIT_PG :  //pin group actions
                                if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_DT_ROUND ||
                                     TRANSFER_BGO->setType(BGO_QUERY) == BGO_DT_SQUARE )
                                { // qualify entry to only dt_pins
                                    // if ( TRANSFER_BGO->setSelect( BGO_QUERY ) == 0 )
                                    //    add_pin_to_group ( TRANSFER_BGO );
                                    // else   delete_pin_from_group ( TRANSFER_BGO );
                                    dt_pin *dookie = (dt_pin*)TRANSFER_BGO;
                                    PackagePin *lpin = dookie->get_lp();     // pointer to PackagePin
                                    if ( lpin )
                                    {
                                        // // SharedMemory::lock shmLock;
                                        // // if ( dookie->setSelect( BGO_QUERY ) == 0 )
                                        // //   global_pingroup_cache.change_by ( CHANGE_FROM_MAIN, lpin->GetPgid(), True );
                                        // // else
                                        // //   global_pingroup_cache.change_by ( CHANGE_FROM_MAIN, lpin->GetPgid(), False );
                                    }
                                }
                                break;
                            case EVDT_INTERFACE_VARY : // monitor mode
                                if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_DT_ROUND ||
                                     TRANSFER_BGO->setType(BGO_QUERY) == BGO_DT_SQUARE )
                                { // qualify entry to only dt_pins
                                    //if ( TRANSFER_BGO->setSelect( BGO_QUERY ) == 0 )
                                    //  add_pin_to_group ( TRANSFER_BGO );
                                    // else
                                    //  delete_pin_from_group ( TRANSFER_BGO );
                                }
                                break;
                        }
                    }

                    if ( event->xbutton.button == 2 )
                    {
                        switch ( page->get_mode() )
                        {
                            case EVDT_INTERFACE_EDIT_AB : // edit lb
                                if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_WRITE )
                                { // alright, alright
                                    // now is the time to
                                    evui_write *wr = (evui_write*)TRANSFER_BGO;                    // grasp at straws
                                    wr->rubberInit ( event->xbutton.x, event->xbutton.y, 1, get_x_snap(), get_y_snap() );
                                }
                                else // just DO it.
                                    TRANSFER_BGO->rubberInit ( event->xbutton.x, event->xbutton.y, 1, get_x_snap(), get_y_snap() );
                                break;
                            default : break;
                        }
                    }

                    if ( event->xbutton.button == 3 )
                    {
                        switch ( page->get_mode() )
                        {
                            case EVDT_INTERFACE_EDIT_AB : // edit lb
                                deselect_last (); // take care of the prevoiusly selected  object
                                TRANSFER_BGO->setSelect(1); // select this object
                                switch ( TRANSFER_BGO->setType( BGO_QUERY ) )
                                {  // see what type BGO we found.
				    case BGO_WRITE :
					menu_control_graphics->popup_menu( M3_WR_xtrol,  (XButtonPressedEvent*)event );
					break;
                                    case BGO_DT_ROUND :
                                    case BGO_DT_SQUARE :
                                        menu_control_graphics->popup_menu( M3_LPIN_xtrol,  (XButtonPressedEvent*)event );
                                        break;
                                    default :
                                        menu_control_graphics->popup_menu( M3_GO_xtrol,  (XButtonPressedEvent*)event );
                                        break;
                                }
                                headx->redraw_from( TRANSFER_BGO ); /* NEW for 90 ! */
                                break;
				// case EVDT_INTERFACE_EDIT_PP : // pn,ppid,tc & pt
                            default :
                                menu_control_graphics->popup_menu( M3_CREAT_xtrol, (XButtonPressedEvent*)event );
                                break;
                        }
                    }
                }
                else
                {   // NO Bgo found under mouse click
                    if ( locating > 0 )
                    { // locating is the highest proirity! 9-7-91 VG
                        if ( event->xbutton.button == 1 )
                        {
                            anchorX_local = event->xbutton.x;      // save these ...
                            anchorY_local = event->xbutton.y;
                            mag_xor ( anchorX_local, anchorY_local );    // now RB in ...
                        }
                        if ( event->xbutton.button == 3 )
                            menu_control_graphics->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                    }
                    else
                    { // do non-locator things
                        if ( event->xbutton.button == 1 )
                        {  // look at queued things or go for a group action
                            switch ( page->get_mode() )
                            {
                                case EVDT_INTERFACE_EDIT_AB : // edit lb
                                    if ( group_mode == 0 )
                                    { // dont tromp on pin block mode !!!
                                        deselect_last();
                                        anchorX_local = lastX = event->xbutton.x;
                                        anchorY_local = lastY = event->xbutton.y;  // save these coords for the "area select" operation
                                        grow_select_area ( anchorX_local, anchorY_local, lastX, lastY );
                                        group_mode = 2; // set flag
                                    }
                                    break;
				    // case EVDT_INTERFACE_EDIT_PP : // ppid/tch
                                case EVDT_INTERFACE_EDIT_PG : // edit lb
                                    if ( group_mode == 0 )
                                    { // dont tromp on pin block mode !!!
                                        deselect_last();
                                        anchorX_local = lastX = event->xbutton.x;
                                        anchorY_local = lastY = event->xbutton.y;  // save these coords for the "area select" operation
                                        grow_select_area ( anchorX_local, anchorY_local, lastX, lastY );
                                        group_mode = 4; // set flag
                                    }
                                    break;
                                default : break;
                            }
                        }

                        if ( event->xbutton.button == 2 )
                        {
                            anchorX_local = event->xbutton.x;   // save these ...
                            anchorY_local = event->xbutton.y;
                            pan_start ( anchorX_local, anchorY_local );
                            pan_xor ( anchorX_local, anchorY_local );
                        }

                        if ( event->xbutton.button == 3 )
                        {
                            switch ( page->get_mode() )
                            {
                                case EVDT_INTERFACE_VOM:   // view only mode 9-10-93 VG
                                    menu_control_graphics->popup_menu( M3_VOM_xtrol,  (XButtonPressedEvent*)event );
                                    break;
                                case EVDT_INTERFACE_LOG: // monitor mode
                                    menu_control_graphics->popup_menu( M3_LOG_xtrol,  (XButtonPressedEvent*)event );
                                    break;
                                default:
                                    if ( locating == 0 ) // dont allow popup while locating
                                        menu_control_graphics->popup_menu( M3_CREAT_xtrol, (XButtonPressedEvent*)event );
                                    else menu_control_graphics->popup_menu( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
                                    break;
                            }
                        }
                    }
                }
            }
            break;

            ////////////////////////////////  BUTTON RELEASE  ////////////////////////////////

        case ButtonRelease:
            TR_DEBUG3 ( DEVICE_TOOL, BIT_3, 0, "x_events_graphics() ButtonRelease  IM = %d, AOT = %d, but = %d ",
                        page->get_mode(),  page->get_draw_type(), event->xbutton.button );
            if ( locating == 1 )
            {   // locator is a priority action 9-7-91 VG
                if ( event->xbutton.button == 1 )
                {
                    mag_xor ( anchorX_local, anchorY_local );   // erase old origin position
                    cancel_magnifying_glass( event->xbutton.x, event->xbutton.y );
                    locating = 0;
                }
            }
            else
            {  // normal mode button release activities
                if ( event->xbutton.button == 1 )
                {
                    switch ( page->get_mode() )
                    {
                        case EVDT_INTERFACE_EDIT_AB :  // create/edit
                            if ( group_mode > 0 )
                            { // complete group action
                                if ( group_mode == 1 )
                                {  // create block of pins
                                    grow_pin_area ( anchorX_local, anchorY_local, lastX, lastY );  // remove last XOR box
                                    pin_block_area ( page->get_draw_type(), anchorX_local, anchorY_local, lastX, lastY ); // do pin block
                                    //      if ( ikeep_check->GetValue() == 0 )
                                    //      {
                                    //         unkeep_draw_arbiter ();
                                    //      }
                                    if ( page->get_draw_keep() == False )
                                    // if ( XmToggleButtonGetState (   ) ) // unset selection
                                    {
                                        EVM_set_option ( objectOptionMenu, 0 ); // unkeep_draw_arbiter ();
                                        page->set_draw_type ( 0 );
                                    }
                                    group_mode = 0; // reset mode
                                }
                                if ( group_mode == 2 )
                                {  // Group select opeeration
                                    grow_select_area ( anchorX_local, anchorY_local, lastX, lastY );  // remove last XOR box
                                    set_select_area (  anchorX_local, anchorY_local, lastX, lastY );
                                    group_mode = 0; // reset mode
                                }
                            }
                            else
                            {
                                if ( TRANSFER_BGO )
                                    if ( TRANSFER_BGO->checkRB(BGO_QUERY) > 0 )
                                    {
                                        TRANSFER_BGO->show( 0,0, xco->vpW(), xco->vpH() );  // show it
                                        TRANSFER_BGO->rubberEnd  (
                                                                 ( event->xbutton.x > 0 ) ? event->xbutton.x : 1,  // do go negative!!!!
                                                                 ( event->xbutton.y > 0 ) ? event->xbutton.y : 1,
                                                                 get_x_snap(), get_y_snap() );
                                        if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_WRITE )
                                            ( (evui_write *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                        else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_fcircle )
                                            ( ( gen_fcircle *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                        else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_circle )
                                            ( ( gen_circle *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                        else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_rect )
                                            ( ( gen_rect *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                        else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_frect )
                                            ( ( gen_frect *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                        else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_line )
                                            ( (gen_line*)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );

                                        /* newer 91 */headx->draw_list ();
                                        TRANSFER_BGO = NULL;
                                    }
                            }
                            break;
                        case EVDT_INTERFACE_EDIT_PG :
                            if ( group_mode == 4 )
                            {  // Group select opeeration
                                grow_select_area ( anchorX_local, anchorY_local, lastX, lastY );  // remove last XOR box
                                // set_pingroup_area ( anchorX_local, anchorY_local, lastX, lastY );
                            }
                            group_mode = 0; // reset mode
                            break;
                        default : break;
                    }
                }

                if ( event->xbutton.button == 2 )
                    if ( TRANSFER_BGO )
                    {
                        SharedMemory::lock shmLock;
                        switch ( page->get_mode() )
                        {
                            case EVDT_INTERFACE_EDIT_AB :  // create/edit
                                if ( TRANSFER_BGO )
                                {
                                    TRANSFER_BGO->rubberEnd ( event->xbutton.x, event->xbutton.y, get_x_snap(), get_y_snap() );
                                    if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_WRITE )
                                        ( (evui_write *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_fcircle )
                                        ( ( gen_fcircle *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_circle )
                                        ( ( gen_circle *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_rect )
                                        ( ( gen_rect *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_frect )
                                        ( ( gen_frect *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_line )
                                        ( (gen_line*)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                                    /* new */headx->draw_list ();
                                    if ( ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_DT_ROUND ) ||
                                         ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_DT_SQUARE ) )
                                        ; //  update_windows ( (int)sheet_list_low_window );
                                    TRANSFER_BGO = NULL;
                                }
                                break;
                            default : break;
                        }
                    }
                    else
                    {  // we have no pending BGO actions ...
                        cancel_pan ( event->xbutton.x, event->xbutton.y );
                        anchorX_local = anchorY_local = -1;
                    }
            }
            break;
            ////////////////////////////////  MOTION NOTIFY  //////////////////////////////////

        case MotionNotify:

            if ( locating == 1 )
            { // hi-proirity !!
                if ( (event->xmotion.state & Button1Mask ) > 0 )
                {
                    mag_xor ( anchorX_local, anchorY_local );   // erase old origin position
                    mag_xor ( event->xmotion.x, event->xmotion.y );   // now RB in ...
                    anchorX_local = event->xmotion.x;   // save these ...
                    anchorY_local = event->xmotion.y;
                }
            }
            else
            {
                if ( (event->xmotion.state & Button1Mask ) > 0 )
                {
                    switch ( page->get_mode() )
                    {
                        case EVDT_INTERFACE_EDIT_AB : // edit lb
                            if ( group_mode == 1 )
                            { // pin block
                                if ( ( event->xmotion.x != lastX ) || ( event->xmotion.y !=  lastY ) )
                                {
                                    grow_pin_area ( anchorX_local, anchorY_local, lastX, lastY );  // remove old box...
                                    grow_pin_area ( anchorX_local, anchorY_local, event->xmotion.x, event->xmotion.y ); // put in new box
                                    lastX = event->xmotion.x;  // save new coords as old coords
                                    lastY = event->xmotion.y;
                                }
                            }
                            else
                                if ( group_mode == 2 )
                            { // selection
                                if ( ( event->xmotion.x != lastX ) || ( event->xmotion.y !=  lastY ) )
                                {
                                    grow_select_area ( anchorX_local, anchorY_local, lastX, lastY );  // remove old box...
                                    grow_select_area ( anchorX_local, anchorY_local, event->xmotion.x, event->xmotion.y ); // put in new box
                                    lastX = event->xmotion.x;  // save new coords as old coords
                                    lastY = event->xmotion.y;
                                }
                            }
                            else
                                if ( TRANSFER_BGO )
                            {
                                TRANSFER_BGO->rubberBand ( event->xmotion.x, event->xmotion.y, get_x_snap(), get_y_snap() ); // RBing
                            }
                            break;
                        case EVDT_INTERFACE_EDIT_PG :
                            if ( group_mode > 0 )
                            {
                                if ( ( event->xmotion.x != lastX ) || ( event->xmotion.y !=  lastY ) )
                                {
                                    grow_select_area ( anchorX_local, anchorY_local, lastX, lastY );  // remove old box...
                                    grow_select_area ( anchorX_local, anchorY_local, event->xmotion.x, event->xmotion.y ); // put in new box
                                    lastX = event->xmotion.x;  // save new coords as old coords
                                    lastY = event->xmotion.y;
                                }
                            }
                            break;
                        default : break;
                    }
                }

                if ( (event->xmotion.state & Button2Mask ) > 0 )
                {
                    if ( TRANSFER_BGO )
                    {
                        switch ( page->get_mode() )
                        {
                            case EVDT_INTERFACE_EDIT_AB : // edit lb
                                TRANSFER_BGO->rubberBand ( event->xmotion.x, event->xmotion.y, get_x_snap(), get_y_snap() ); // RBing
                                break;
                            default : break;
                        }
                    }
                    else
                    {
                        pan_xor ( anchorX_local, anchorY_local );   // erase old origin position
                        pan_xor ( event->xmotion.x, event->xmotion.y );   // now RB in ...
                        anchorX_local = event->xmotion.x;   // save these ...
                        anchorY_local = event->xmotion.y;
                    }
                }
            }
            break;

        case LeaveNotify:   // handle leaving the window gracefully
            if ( locating == 1 )
            {
                int lax = event->xbutton.x;
                int lay = event->xbutton.y;
                if ( lax < 0 ) lax = 0;
                if ( lay < 0 ) lay = 0;
                mag_xor ( anchorX_local, anchorY_local );   // erase old origin position
                cancel_magnifying_glass( lax, lay );
                locating = 0;
            }
            if ( TRANSFER_BGO )
                if ( TRANSFER_BGO->checkRB(-1) != 0 )
                {
                    SharedMemory::lock shmLock; // Added this line to lock shared memory. - LTXsj21426
                    TRANSFER_BGO->rubberEnd ( event->xbutton.x, event->xbutton.y, get_x_snap(), get_x_snap() );
                    if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_WRITE )
                        ( (evui_write *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_fcircle )
                        (( gen_fcircle *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_circle )
                        (( gen_circle *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_rect )
                        (( gen_rect *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_frect )
                        (( gen_frect *)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                    else if ( TRANSFER_BGO->setType(BGO_QUERY) == BGO_generic_line )
                        ((gen_line*)TRANSFER_BGO)->write_back_sm((Loadboard *) page->getAB() );
                    TRANSFER_BGO = NULL;  // swat the current object hard
                }

            if ( anchorX_local < 0 || anchorY_local < 0 )
                cancel_pan ( 0,0 );
            break;
        case EnterNotify :
        case KeyPress :
        case KeyRelease :
        default :
            TR_DEBUG0 ( DEVICE_TOOL, BIT_3, 0, "x_events_graphics() unhandled x event" );
            //      TR_DEBUG0 ( DEVICE_TOOL, BIT_3, 0, "default");
            break;
    }
}

/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************
             G R A Y B O X ------------ S t a r t s   H e r e !

**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/

graybox::graybox ( graybox_type obj_type, datablob *obj)
: data_type(obj_type), data_source(obj),
parent(NULL), parent_data_type(gbt_none)
{  // for self contained data types, or ones without parent relationships


}

/*
 * FUNCTION:    graybox copy constructor
 * PURPOSE:     Performs a deep copy. The only thing not duplicated is the
 *              underlying base symbol
 */
graybox::graybox ( graybox* old )
: data_type(gbt_none), data_source(NULL), parent(NULL), parent_data_type(gbt_none)
{  // for self contained data types, or ones without parent relationships
    datablob *source = NULL;

    if ( old )
    {
        data_type = old->GetType();
        source = old->GetObject();
        if ( source )
        {
            if ( data_source ) delete data_source;
            data_source = NULL;
            data_source = new datablob(source->get_namm(), source->get_num(), source->get_base());
        }
        parent_data_type = old->GetParentType();
        source = old->GetParent();
        if ( source )
        {
            if ( parent ) delete parent;
            parent = NULL;
            parent = new datablob(source->get_namm(), source->get_num(), source->get_base());
        }
    }
}

graybox::graybox ( graybox_type parent_type, datablob *parent_obj,
                   graybox_type obj_type, datablob *obj )
: data_type(obj_type), data_source(obj),
parent(parent_obj), parent_data_type(parent_type)
{  // for parented data sources
}

graybox::~graybox()
{
    if ( data_source ) delete data_source;data_source = NULL;
    if ( parent ) delete parent;parent = NULL;
}

void graybox::Zap() // clean for reuse. 6-14-02 VG
{
    if ( data_source ) delete data_source;
    data_source = NULL;
    if ( parent ) delete parent;
    parent = NULL;
    data_type = gbt_none;
    parent_data_type = gbt_none;
}

void graybox::copy( graybox_type parent_type, datablob *parent_obj,
                        graybox_type obj_type, datablob *obj )
{
    Zap(); // clear it out

    if ( obj )
    {
        data_type = obj_type;
        data_source = new datablob(obj->get_namm(), obj->get_num(), obj->get_base());
    }
    if ( parent_obj )
    {
        parent_data_type = parent_type;
        parent = new datablob(parent_obj->get_namm(), parent_obj->get_num(), parent_obj->get_base());
    }
}

void graybox::copy ( graybox* other )
{
    Zap(); // clear it out

    if ( other )
    {
        datablob *source = NULL;

        data_type = other->GetType();
        source = other->GetObject();
        if ( source )
        {
            if ( data_source )
            {
                delete data_source; data_source = NULL;
            }
            data_source = new datablob(source->get_namm(), source->get_num(), source->get_base());
        }

        parent_data_type = other->GetParentType();
        source = other->GetParent();
        if ( source )
        {
            if ( parent )
            {
                delete parent; parent = NULL;
            }
            parent = new datablob(source->get_namm(), source->get_num(), source->get_base());
        }
    }
}

void graybox::DebugDump() // 9-5-02 VG
{
    fprintf ( stderr, "graybox::DebugDump() for 0x%tX\n", (uintptr_t)this );	// 32_to_64_porting
    fprintf ( stderr, "\tdatatype = " );

    if ( data_type == gbt_graybox ) fprintf ( stderr, "gbt_graybox\n" );
    if ( data_type == gbt_pin ) fprintf ( stderr, "gbt_pin\nt" );
    if ( data_type == gbt_loadpin ) fprintf ( stderr, "gbt_loadpin\n" );
    if ( data_type == gbt_loadpin_conn ) fprintf ( stderr, "gbt_loadpin_conn\n" );
    if ( data_type == gbt_graphics ) fprintf ( stderr, "gbt_graphics\n" );
    if ( data_type == gbt_testprog ) fprintf ( stderr, "gbt_testprog\n" );
    if ( data_type == gbt_adapter ) fprintf ( stderr, "gbt_adapter\n" );
    if ( data_type == gbt_pingroup ) fprintf ( stderr, "gbt_pingroup\n" );
    if ( data_type == gbt_bus ) fprintf ( stderr, "gbt_bus\n" );
    if ( data_type == gbt_setup ) fprintf ( stderr, "gbt_setup\n" );
    if ( data_type == gbt_calibration ) fprintf ( stderr, "gbt_calibration\n" );
    if ( data_type == gbt_pintype ) fprintf ( stderr, "gbt_pintype\n" );
    if ( data_type == gbt_none ) fprintf ( stderr, "gbt_none\n" );
    if ( data_source )
    {
        data_source->DebugDump();
    }
    else fprintf ( stderr, "data_source = NULL\n" );

    fprintf ( stderr, "\tparent_datatype = " );
    if ( parent_data_type == gbt_graybox ) fprintf ( stderr, "gbt_graybox\n" );
    if ( parent_data_type == gbt_pin ) fprintf ( stderr, "gbt_pin\n" );
    if ( parent_data_type == gbt_loadpin ) fprintf ( stderr, "gbt_loadpin\n" );
    if ( parent_data_type == gbt_loadpin_conn ) fprintf ( stderr, "gbt_loadpin_conn\n" );
    if ( parent_data_type == gbt_graphics ) fprintf ( stderr, "gbt_graphics\n" );
    if ( parent_data_type == gbt_testprog ) fprintf ( stderr, "gbt_testprog\n" );
    if ( parent_data_type == gbt_adapter ) fprintf ( stderr, "gbt_adapter\n" );
    if ( parent_data_type == gbt_pingroup ) fprintf ( stderr, "gbt_pingroup\n" );
    if ( parent_data_type == gbt_bus ) fprintf ( stderr, "gbt_bus\n" );
    if ( parent_data_type == gbt_setup ) fprintf ( stderr, "gbt_setup\n" );
    if ( parent_data_type == gbt_calibration ) fprintf ( stderr, "gbt_calibration\n" );
    if ( parent_data_type == gbt_sermap ) fprintf ( stderr, "gbt_serialization_map\n");
    if ( parent_data_type == gbt_pintype ) fprintf ( stderr, "gbt_pintype\n" );
    if ( parent_data_type == gbt_none ) fprintf ( stderr, "gbt_none\n" );
    if ( parent )
    {
        parent->DebugDump();
    }
    else fprintf ( stderr, "parent = NULL\n" );
    fprintf ( stderr, "\n" );
}

const char * graybox::get_namm (  )
{
    if ( data_source )
    {
        return data_source->get_namm();
    }
    return NULL;
}

/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************

            Undo classes!

**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/

undoColSort:: undoColSort ( AdaptersPage *page, const char *title, was_list *wl, char **trl )
: UndoOperation ( sizeof(undoColSort), 0, title ), target_sheet ( page ),
    was (wl),
    m_trl ( trl )
{
}

undoColSort::~undoColSort()
{
    target_sheet = NULL;
    if (m_trl) {
        for (int i = 0; i < MAX_TRL; i++) {
            if (m_trl[i]) {
                delete [] m_trl[i];
            }
        }
        delete [] m_trl;
        m_trl = NULL;
    }
    if (was)
        {
        delete was;
        was = NULL;
        }
}


char ** undoColSort::copyTRL(char ** original)
{
    char ** trl = NULL;
    if (original) {
        trl = new char*[MAX_TRL];
        if (trl) {
            for (int i = 0; i < MAX_TRL; i++) {
                trl[i] = NULL;
                if (original[i]) {
                   trl[i] = SHStrDup(original[i]);
                }
            }
        }
    }
    return trl;
}


undoApplyResult undoColSort::Apply( UndoList *listx )
{
    if ( target_sheet )
    {
        //swap editor here
        if (!Explorer->SetBrowserToPath(m_trl)) {
           UpdateStatus("Unable the undo or redo this operation.");
           return UNDO_ABORT;
        }
#if 0
        // make sure we're saving the right data. if you move from
        // this cell and then do a redo, then we'll save the wrong stuff
        target_sheet->ChangeEntryCell(target_row, target_col);
#endif
        // this line is to make the redo operate successfully. it collects the current
        // state of things ( basically rge reverse of what youre about to do and slams
        // it into the redo list ( i.e listx ).
        char ubuff[40];
        sprintf ( ubuff, "sort column %d", target_sheet->get_sort_col() );
        was_list * redo = new was_list(ubuff, target_sheet->get_sort_col(),
                                       sorting_mode, sort_reverse);

        // save the current map state
        int count = 0;
       // fprintf( stderr, "===============REDO HERE=================\n");
        cell_map ** sortcm = target_sheet->get_flattened( count, redo );
        listx->AddOp ( new undoColSort ( target_sheet, redo->get_label(), redo,
                                         copyTRL(m_trl) ), False );
        sorting_mode = was->get_mode();
        sort_reverse = was->get_reverse();
        target_sheet->set_sort_col( was->get_col() );

       // fprintf(stderr, "xxxxxxxx   was  xxxxxxx\n");
       // was->dump();
        target_sheet->unflatten(count, sortcm, was);
        target_sheet->RedrawAll();

        // remove our temp structs
       if (sortcm)
           {
           for ( int nn = 0; nn < count; nn++)
               {
               if (sortcm[nn]) delete sortcm[nn];
               }
           delete [] sortcm;
           }

        //target_sheet-> perform_sort ( target_row, target_col, True );
        // apply the was_list here
        return UNDO_SUCCESS;
    }
    return UNDO_ABORT;
}

/*************************************************************************************************
*            High Power Page
************************************************************************************************/
const char*  power_headings[] = {
    "Setup Name",
    "T1",
    "T2",
    "Gain "
};


/*
 * FUNCTION:    PintypesPage
 * PURPOSE:     contruct the msd patterns page in all its glory
 */

  HighPowerPage::HighPowerPage( Arg args[], Cardinal ac, Widget sheet, Widget cmd)
:SpreadsheetInterface( ), m_Column_Headings(NULL), m_cmdTextWidget(cmd),
 m_menu_control(NULL), m_expression_display(0), m_num_objects (0), local_highpower(),
 m_local_type(NORMAL_PIN) // 100657 AE 110607

{
    editorInit(power_headings, 1, sizeof(power_headings)/sizeof(char*) );
    m_expression_display = (int) ev_ShowValue;
    XtSetValues ( sheet, args, ac );
    XtVaSetValues ( sheet, spreadsheetNinterface, this, NULL );
    SetUndoList(&SharedUndoList);
    // add a handler to keep the width of the spreadsheet in sync. with the
    // width of the controlling window
    XtAddEventHandler ( sheet, StructureNotifyMask, False,
                        (XtEventHandler)highpower_structure_handler, (XtPointer)this );

}

  HighPowerPage::~HighPowerPage()  // destructor, dump data, pointers you've allocated
  {
  }
/*
 * FUNCTION:    pintype_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to
 */
void HighPowerPage::highpower_structure_handler( Widget /*widget*/, XtPointer data, XEvent *event )
{
    HighPowerPage *editor = NULL;

    switch ( event->type )
    {
        case ConfigureNotify :
            editor = (HighPowerPage*)data;
            if ( editor )
            {
				editor->UpdateColumnWidths(False, False);
            }
            break;
        default:
            break;
    }
}

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void HighPowerPage::UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[4];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[0]    = (int)(width * .27); // "Setup Name",
    minWidths[1]    = (int)(width * .24); // "T1",
    minWidths[2]    = (int)(width * .24); // "T2",
    minWidths[3]    = (int)(width * .20); // "Gain"

    SetColMinWidths(minWidths, True, 0, 4, suppressRedraw, overrideUser);
}

char *HighPowerPage::FetchCellText(int row, int col, Boolean useValue, Boolean )
{
   const  Expr *evc_ptr= NULL;
   const char *expr_str = NULL;
   // protect FetchCellText from non-initialized values 84747 03-30-2004 MEM
   if (row < 0 || col < 0) {
       return SHStrDup(NULL);
   }

   if(local_highpower == NULL) return  ( SHStrDup(NULL));
   SharedMemory::lock shmLock;
   switch ( col )
   {
      case  SETUP_NAME:
      {
         return  ( SHStrDup( local_highpower->GetSetupName(row)));
      }

      case BULK_CAP_TIME_CONSTANT:
      {
         evc_ptr = (local_highpower->ValidField(EVP_PWR_T1)) ? local_highpower->GetSetupField(EVP_PWR_T1, row) : NULL;
         if(evc_ptr)
            if ( !useValue )
            {
               expr_str = evc_ptr->DisplayCell( (ev_ExprDisplayMode)ev_ShowExpr);
            }
            else
            {
                expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
            }

         else
           expr_str = NULL;
         return  ( SHStrDup(expr_str));
      }

      case INTERGRATOR_TIME_CONSTANT:
      {
         evc_ptr = (local_highpower->ValidField(EVP_PWR_T2)) ? local_highpower->GetSetupField(EVP_PWR_T2, row) : NULL;
         if(evc_ptr)
            if ( !useValue )
            {
               expr_str = evc_ptr->DisplayCell( (ev_ExprDisplayMode)ev_ShowExpr);
            }
            else
            {
                expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
            }
         return  ( SHStrDup(expr_str));
      }

      case GAIN:
      {
         evc_ptr = (local_highpower->ValidField(EVP_PWR_GAIN)) ? local_highpower->GetSetupField(EVP_PWR_GAIN, row) : NULL;
         if(evc_ptr)
            if ( !useValue )
            {
               expr_str = evc_ptr->DisplayCell( (ev_ExprDisplayMode)ev_ShowExpr);
            }
            else
            {
                expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
            }
         return  ( SHStrDup(expr_str));
      }

   }
   return SHStrDup ( NULL );
}

  Boolean HighPowerPage::StoreCellText( int row, int col, const char *text, Boolean, SHUndoEvent* )
  {
   SharedMemory::lock shmLock;
   switch ( col )
   {
      case  SETUP_NAME:
      {
         if  ( local_highpower->GetSetupName(row))
            local_highpower->RenameSetup(text,row);
         else
            local_highpower->AddSetup(text, row);
         break;
      }

      case BULK_CAP_TIME_CONSTANT:
      {
         if (local_highpower->ValidField(EVP_PWR_T1))
             local_highpower->SetSetupField(EVP_PWR_T1, row, text);
         break;
      }

      case INTERGRATOR_TIME_CONSTANT:
      {
         if (local_highpower->ValidField(EVP_PWR_T2))
             local_highpower->SetSetupField(EVP_PWR_T2, row, text);
         break;
      }

      case GAIN:
      {
         if (local_highpower->ValidField(EVP_PWR_GAIN))
             local_highpower->SetSetupField(EVP_PWR_GAIN, row, text);
         break;
      }
      default:
         break;
    }
    m_num_objects = local_highpower->GetNumSetup();
    resync_size();
    RedrawAll(); // dependent exprs are not being updated....
    return True;
  }

const char **BulkTimeCapData = NULL;
const char **IntegratorTimeData = NULL;
const char **GainData = NULL;

  void HighPowerPage::FetchCellStyle( int row, int col , SHStyleData *style)
{
  SharedMemory::lock shmLock;
  if ( row< 1)
    {
      //style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground(gcm->get_color(RO_COLOR));
    }
  if(local_highpower)
     if(row == local_highpower->GetSetupSelectionValue())
         style->changeBackground(gcm->get_color(SELECT_COLOR ));

  if(col==BULK_CAP_TIME_CONSTANT) { // 100657 AE 11/02/07
     if (m_local_type == POWER_PIN || m_local_type == DC_PIN) {
        style->changeBaseStyle(SH_STY_READ_ONLY);
        style->changeBackground(gcm->get_color(RO_COLOR));
        return;
     }
  }
  if(col>0 && row > 0)
  {
     switch (col)
     {
        case BULK_CAP_TIME_CONSTANT:
        {
			if (BulkTimeCapData)
            {
               delete [] BulkTimeCapData;
               BulkTimeCapData = NULL;
            }

           int numBulkCap = local_highpower->GetNumFieldValues(EVP_PWR_T1);
           BulkTimeCapData = new const char *[ numBulkCap + 1];
           for( int i=0; i< numBulkCap; i++)
              BulkTimeCapData[i] = local_highpower->GetFieldValue(EVP_PWR_T1,i);
           style->changeBaseStyle(SH_STY_COMBO_BOX);
           style->changeChoiceList(BulkTimeCapData, sizeof(BulkTimeCapData)*numBulkCap/sizeof(const char*), False);
           break;
        }

        case INTERGRATOR_TIME_CONSTANT:
        {
			if (IntegratorTimeData)
            {
               delete [] IntegratorTimeData;
               IntegratorTimeData = NULL;
            }
           int numTimeData = local_highpower->GetNumFieldValues(EVP_PWR_T2);
           IntegratorTimeData = new const char * [numTimeData + 1];
           for( int i=0; i< numTimeData; i++)
              IntegratorTimeData[i] = local_highpower->GetFieldValue(EVP_PWR_T2,i);
           style->changeBaseStyle(SH_STY_COMBO_BOX);
           style->changeChoiceList(IntegratorTimeData, sizeof(IntegratorTimeData)*numTimeData/sizeof(const char*), False);

           break;
        }

        case GAIN:
        {
            if (GainData)
            {
               delete [] GainData;
               GainData = NULL;
            }
           int numGainData = local_highpower->GetNumFieldValues(EVP_PWR_GAIN);
           GainData = new const char * [numGainData + 1];
           for( int i=0; i< numGainData; i++)
              GainData[i] = local_highpower->GetFieldValue(EVP_PWR_GAIN,i);
           style->changeBaseStyle(SH_STY_COMBO_BOX);
           style->changeChoiceList(GainData, sizeof(GainData)*numGainData/sizeof(const char*), False);

           break;
        }
        default:
         break;
     }
  }

}
void HighPowerPage::PostBGMenu(int row, int col, XEvent * event)
{
   if ( m_menu_control )
   {
        // 12-09-02 - MEM LTXun24855
        // watch out for error tool, not doing so will bring you the grab
        // of death! This means ungrab the pointer and make sure the request
        // is granted before continuing on. Note that if this is being called
        // as a result of the PostBGMenu (i.e., completeEntry), then when
        // we call the menu popup, the pointer will be re-grabbed on our
        // behalf.
        XUngrabPointer(XtDisplay(GetWidget()), CurrentTime);
        XFlush(XtDisplay(GetWidget()));         // flush out our ungrab
        XSync(XtDisplay(GetWidget()), False);   // wait until request occurs
        // end - MEM LTXun24855

       if ( col < 0 )
       {
           int fr = 0, fc = 0, tr = 0, tc = 0;
           col = 0;
           if ( !SelectedCells( fr, fc, tr, tc) )
           {
               SelectRows( row, row );
           }
       }
       switch ( col )
       {
           case 0: m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event );
               break;
           default: m_menu_control->popup_menu ( MULTIMENU_DEFAULT, (XButtonPressedEvent*)event );
               break;
       }
    }
    else
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);

  }

void HighPowerPage::ClearEditor() // 130946
{
  TR_DEBUG0 ( DEVICE_TOOL, BIT_19, 0, "HighPowerPage::ClearEditor()" );
  local_highpower =  NULL;
  m_local_type = NORMAL_PIN; // hmm do we have a better enum?
}

  void HighPowerPage::ExamineObject(void* object  )
  {
     EVO_PinType* pinObject = (EVO_PinType*)object;
     if (pinObject) {
        local_highpower = pinObject->GetBasePowerPinType();
        m_local_type = pinObject->GetType(); // 100657 AE 110607
     } else {
        local_highpower = NULL;
     }

     int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
     if (local_highpower)
        m_num_objects = local_highpower->GetNumSetup();
     else
        m_num_objects = 0;
     // decide whether to shorten or lengthen our spreadsheet presentation
    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }
     resync_size();
     RedrawAll();

  }

void HighPowerPage::resync_size()
{
    int objects = m_num_objects + 1; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects )
        {
            if ( objects != 0 )
            {
                DeleteRows( ss_rows - objects, 0, False); // remove them from row 0?
            }
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

}

void HighPowerPage::editorInit( const char **headings, int rows, int cols )
{
    int nn = 0;
    SetDimensions( rows, cols );
    SetRowHeading( SH_NO_HEADING );
    // because of the resync_size implementation, we need to save our column headings
    // here. If there are no headings, then we need to tell the spreadsheet widget
    // that there are no headings
    if ( headings )
    {
        // this could be replaced with char_list
        m_Column_Headings = new char*[cols + 1];
        for ( nn = 0; nn < cols; nn++ )
        {
            m_Column_Headings[nn] = SHStrDup(headings[nn]);
        }
        m_Column_Headings[cols] = NULL; // null terimated array of strings
        SetColHeading(SH_HEADING_STRING_LIST);
        SetColHeadings((const char **)m_Column_Headings);
    }
    else
    {
        SetColHeading( SH_NO_HEADING );
    }
}
  void HighPowerPage::SelectionChange() // temp to make paramater sheet change
  {
  }
  void HighPowerPage::EntryCellChange(int , int ) // 7-15-02 VG
  {
  }

  void HighPowerPage::do_high_power_name_menu ( Widget  widget, XtPointer client_data, XtPointer )
  {
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    HighPowerPage *page =(HighPowerPage*) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    int row = -2, col = -2, tr=0, tc = 0;
    if ( !page->SelectedCells( row, col, tr, tc) )
    {
        page->EntryCell ( row, col );
        tr = row;
        tc = col;
    }
    SharedMemory::lock shmLock;

    switch(menu_select)
   {
     case 2: // select the setup
        page->local_highpower->SetSetupSelection(row);
        break;
     case 3: // delete setup
        page->local_highpower->DelSetup(row);
        page->m_num_objects = page->m_num_objects -1;
        break;
     default:
        break;
   }
   page->resync_size();
   page->RedrawAll();

  }
  evm_multimenu *HighPowerPage::createSheetMenu()
  {
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "hppNameMenu", (XtCallbackProc)do_high_power_name_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );

    return menu_control;

  }


Widget selectorFinder = NULL;
extern HighPowerEditorPage *HighPowerEditorFrame;

void got_selector_cb ( Widget, XtPointer, XmSelectionBoxCallbackStruct *callback_data ) // 100271
{
  SharedMemory::lock shmLock;     // get semaphore
  char *string = NULL;
  XmStringGetLtoR ( callback_data->value, XmSTRING_DEFAULT_CHARSET, &string );
  if (HighPowerEditorFrame )
    {
      int rr = 0, row = -2, col = -2, tr=0, tc=0, selected = False;
      selected = HighPowerEditorFrame->SelectedCells( row, col, tr, tc );
      if ( !selected )
	{
	  selected = HighPowerEditorFrame->EntryCell( row, col );
	  tr = row;
	  tc = col;
	}
      HighPowerEditorFrame->SetCellText(row, col, string  );
      HighPowerEditorFrame->SelectedCells( row, col, tr, tc );
      HighPowerEditorFrame->RedrawCells( row, col, tr, tc );
    }
  // send it to the sheet cell
  XtFree ( string );
}

void map_selector_cb ( Widget selection_dialog, XtPointer, XmAnyCallbackStruct *) // 100271
{
  int num = 0;
  char_list_xt *Items = NULL;
  Widget object_names = None;
  Widget text_entry = None;
  char *str = NULL;
  int row = -2, col = -2;

  if (HighPowerEditorFrame )
    {
      object_names = XmSelectionBoxGetChild ( selection_dialog, XmDIALOG_LIST );
      XmListDeleteAllItems ( object_names );

      // 100657 AE 12-10-07 begin
      text_entry = XmSelectionBoxGetChild (selection_dialog, XmDIALOG_TEXT);
      if (HighPowerEditorFrame->EntryCell(row, col)) {
         str = HighPowerEditorFrame->GetCellText(row, col);
      }
      XmTextSetString(text_entry, (char*)(str?str:""));
      // 100657 AE 12-10-07 end

      EVP_BasePowerPinType *hip = HighPowerEditorFrame->get_hip();
      if ( hip )
	{
	  SharedMemory::lock shmLock;
	  num = hip->GetNumFieldValues(EVP_PWR_SELECT);
	  if ( num > 0 )
	    {
	      Items = new char_list_xt ( num, OBJECT_NAME_LENGTH );
	      for ( int ii=0; ii<num; ii++ )
		{
		  if (hip->GetFieldValue(EVP_PWR_SELECT, ii) )
		    Items->set_entry(ii, hip->GetFieldValue(EVP_PWR_SELECT, ii) );
		  else
		    Items->set_entry(ii, "Unknown" );
		}
	      XmListAddItems ( object_names, Items->create_string_table(), num, 0 );
	      delete Items;
	      Items = NULL;

          // 100657 AE 12-10-07 begin
          if (str != NULL) {
             XmString xstr = XmStringCreateSimple(str);
             XmListSelectItem(object_names, xstr, True);
             XmStringFree(xstr);
          }
          // 100657 AE 12-10-07 end
	    }
	}
    }
}

void spawn_selector_finder() // 100271
{
  if ( selectorFinder == NULL )
    {
      selectorFinder = XmCreateSelectionDialog( mainWindow, (String)"Selector", NULL, 0 );
      XtAddCallback ( selectorFinder, XmNokCallback, (XtCallbackProc)got_selector_cb, NULL );
      XtUnmanageChild ( XmSelectionBoxGetChild ( selectorFinder, XmDIALOG_HELP_BUTTON ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( selectorFinder, XmDIALOG_APPLY_BUTTON ));
      XtAddCallback ( selectorFinder, XmNmapCallback, (XtCallbackProc)map_selector_cb, NULL );
    }
  XtManageChild ( selectorFinder );
}


#define NUM_HIPE_COLS 5

const char*  edit_power_headings[] = {
    "Capacitance PerBulkCap",
    "EsrPerBulkCap",
    "NumBulkCaps",
    "SupplyType",
    "Selector" // 100271
};

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void HighPowerEditorPage::UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[NUM_HIPE_COLS];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[0]    = (int)(width * .22); // "per bulk cap",
    minWidths[1]    = (int)(width * .11); // "EsrPerBulkCap",
    minWidths[2]    = (int)(width * .11); // "NumBulkCaps",
    minWidths[3]    = (int)(width * .29); // "SupplyType"
    minWidths[4]    = (int)(width * .20); //  "Selector" // 100271

    SetColMinWidths(minWidths, True, 0, NUM_HIPE_COLS, suppressRedraw, overrideUser);
}
/*
 * FUNCTION:    PintypesPage
 * PURPOSE:     contruct the msd patterns page in all its glory
 */
 HighPowerEditorPage::HighPowerEditorPage( Arg args[], Cardinal ac, Widget sheet, Widget eform )
: SheetDetail( args, ac, sheet, eform, edit_power_headings, 2,
               sizeof(edit_power_headings)/sizeof(char*) ), local_highpower_editor()
{
  SetUndoList(&SharedUndoList);
}


  HighPowerEditorPage::~HighPowerEditorPage()  // destructor, dump data, pointers you've allocated
  {


  }

  char *HighPowerEditorPage::FetchCellText(int row, int col, Boolean useValue, Boolean )
  {
     const  Expr *evc_ptr= NULL;
     const char *expr_str = NULL;
     // protect FetchCellText from non-initialized values 84747 03-30-2004 MEM
     if (col < 0 || row < 0 ) {
         return SHStrDup(NULL);
     }

     SharedMemory::lock shmLock;
     if(local_highpower_editor == NULL) return  ( SHStrDup(NULL));
     if(col == CAP_PER_BULK_CAP && row == 0 )
     {
         evc_ptr = (local_highpower_editor->ValidField(EVP_PWR_CAP)) ? local_highpower_editor->GetPwrField(EVP_PWR_CAP) : NULL;
         if(evc_ptr)
            if ( !useValue )
            {
               expr_str = evc_ptr->DisplayCell( (ev_ExprDisplayMode)ev_ShowExpr);
            }
            else
            {
                expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
            }
         else
           expr_str = NULL;
         return  ( SHStrDup(expr_str));
     }
     else if(col == ESR_PER_BULK_CAP && row == 0 )
     {
         evc_ptr = (local_highpower_editor->ValidField(EVP_PWR_CAP_ESR)) ? local_highpower_editor->GetPwrField(EVP_PWR_CAP_ESR) : NULL;
         if(evc_ptr)
         if ( !useValue )
         {
            expr_str = evc_ptr->DisplayCell( (ev_ExprDisplayMode)ev_ShowExpr);
         }
         else
         {
            expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
         }
         else
           expr_str = NULL;
         return  ( SHStrDup(expr_str));
     }
     else if (col == NUM_BULK_CAP && row == 0  )
     {
         evc_ptr = (local_highpower_editor->ValidField(EVP_PWR_NUM_CAP)) ? local_highpower_editor->GetPwrField(EVP_PWR_NUM_CAP) : NULL;
         if(evc_ptr)
            if ( !useValue )
            {
               expr_str = evc_ptr->DisplayCell( (ev_ExprDisplayMode)ev_ShowExpr);
            }
            else
            {
                expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
            }
         else
           expr_str = NULL;
         return  ( SHStrDup(expr_str));
     }
     else if(col == SUPPLY_TYPE  && row == 0 )
       {
         evc_ptr = (local_highpower_editor->ValidField(EVP_PWR_STYPE)) ? local_highpower_editor->GetPwrField(EVP_PWR_STYPE) : NULL;
         if(evc_ptr)
           expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
         else
           expr_str = NULL;
         return  ( SHStrDup(expr_str));
       }
     else if(col == HIPE_SELECTOR && row == 0  ) // 100271
       {
         evc_ptr = (local_highpower_editor->ValidField(EVP_PWR_SELECT )) ? local_highpower_editor->GetPwrField(EVP_PWR_SELECT) : NULL;
         if(evc_ptr)
           expr_str = evc_ptr->DisplayCell ( (ev_ExprDisplayMode)m_expression_display  );
         else
           expr_str = NULL;
         return  ( SHStrDup(expr_str));
       }
     else if ( col == 0 && row == 1 ) // managed hi power label 105719
       {
	 return SHStrDup ("Managed Power");
       }
     else if( col == 1 && row == 1 ) // managed hi power toggle button 105719
       {
  	 if (local_highpower_editor->ValidManagedPower() )
 	   {
 	     return SHStrDup( local_highpower_editor->GetManagedPower() ? "on":"off" );
 	   }
 	 else
	   return SHStrDup ( "off" );
       }

     return SHStrDup ( NULL );
  }


  Boolean HighPowerEditorPage::StoreCellText( int row, int col, const char * text, Boolean, SHUndoEvent* )
  {
     //if ( row < 1 ) return True;
     SharedMemory::lock shmLock;
     if(col == CAP_PER_BULK_CAP && row ==0) local_highpower_editor->SetPwrField(EVP_PWR_CAP,text);
     else if(col == ESR_PER_BULK_CAP && row ==0) local_highpower_editor->SetPwrField(EVP_PWR_CAP_ESR,text);
     else if (col == NUM_BULK_CAP  && row ==0)  local_highpower_editor->SetPwrField(EVP_PWR_NUM_CAP,text);
     else if(col == SUPPLY_TYPE  && row ==0) local_highpower_editor->SetPwrField(EVP_PWR_STYPE,text);
     else if(col == HIPE_SELECTOR  && row ==0) local_highpower_editor->SetPwrField(EVP_PWR_SELECT,text);
     else if ( row == 1 && col == 1 ) // 105719
       {
  	 if (local_highpower_editor->ValidManagedPower() )
 	   {
	     if ( strcmp (text, "on") == 0 ) local_highpower_editor->SetManagedPower( TRUE );
	     else  local_highpower_editor->SetManagedPower( FALSE );
	   }
       }
     HighPowerFrame->RedrawAll();
     return True;
  }

const char *SupplyTypes[NUM_SUPPLY_TYPES];

  void HighPowerEditorPage::FetchCellStyle( int row, int col, SHStyleData *style)
  {
  for (int i = 0; local_highpower_editor && i< local_highpower_editor->GetNumFieldValues (EVP_PWR_STYPE); i++)
      SupplyTypes[i] = local_highpower_editor->GetFieldValue (EVP_PWR_STYPE,i);

  style->baseStyle = SH_STY_PLAIN;
  if ( row< 0)
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground(gcm->get_color(RO_COLOR)); // 100657 AE 11/02/07
    }
  if (row ==0 && col == 3)
  {
     style->changeBaseStyle(SH_STY_COMBO_BOX);
     style->changeChoiceList(SupplyTypes, sizeof(SupplyTypes)/sizeof(const char*), False);
  }

  if ( row ==0 && col == CAP_PER_BULK_CAP && local_highpower_editor && !local_highpower_editor->ValidField(EVP_PWR_CAP) )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground(gcm->get_color(RO_COLOR)); // 100657 AE 11/02/07
    }
  if ( row ==0 && col == ESR_PER_BULK_CAP && local_highpower_editor && !local_highpower_editor->ValidField(EVP_PWR_CAP_ESR ) )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground(gcm->get_color(RO_COLOR)); // 100657 AE 11/02/07
    }
  if ( row ==0 && col == NUM_BULK_CAP && local_highpower_editor && !local_highpower_editor->ValidField(EVP_PWR_NUM_CAP ) )
    {
      style->changeBaseStyle(SH_STY_READ_ONLY);
      style->changeBackground(gcm->get_color(RO_COLOR)); // 100657 AE 11/02/07
    }

  if ( row == 1 && ( col == 0 || col > 1 ) ) // 105719
       {
	 style->changeBaseStyle(SH_STY_READ_ONLY);
	 style->changeBackground(gcm->get_color(RO_COLOR)); // 100657 AE 11/02/07
       }

  if ( row == 1 && col == 1 ) // 105719
    {
      style->changeBaseStyle(SH_STY_TOGGLE_BUTTON);
      if (local_highpower_editor )
	{
	  if ( !local_highpower_editor->ValidManagedPower())
	    {
	      style->changeBackground(gcm->get_color(RO_COLOR)); // 100657 AE 11/02/07
	    }
	}
      else  style->changeBackground(gcm->get_color(RO_COLOR)); // 100657 AE 11/02/07
    }




  }

void HighPowerEditorPage::PostBGMenu(int row, int col, XEvent *event )
{
  if ( m_menu_control )
    {
      if ( col == HIPE_SELECTOR && row == 0 )
	m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event );
      else
	XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
    }
}

void HighPowerEditorPage::ClearEditor() // 130946
{
  TR_DEBUG0 ( DEVICE_TOOL, BIT_19, 0, "HighPowerEditorPage::ClearEditor()" );
  local_highpower_editor = NULL;
}

  void HighPowerEditorPage::ExamineObject(void* object )
  {
     if ( m_menu_control == NULL )
        createSheetMenu();

     EVO_PinType* pinObject = (EVO_PinType*)object;
     if (pinObject)
         local_highpower_editor = pinObject->GetBasePowerPinType();
     else
        local_highpower_editor = NULL;
     resync_size();
     RedrawAll();
  }
  void HighPowerEditorPage::InsertRow(void*, Boolean  )
  {
  }
  void HighPowerEditorPage::AppendRow(void*)
  {
  }
  void HighPowerEditorPage::SelectionChange() // temp to make paramater sheet change
  {
  }
  void HighPowerEditorPage::EntryCellChange(int , int ) // 7-15-02 VG
  {
  }

EVP_BasePowerPinType *HighPowerEditorPage::get_hip() { return local_highpower_editor; } // 100271


void HighPowerEditorPage::do_select_menu ( Widget widget, XtPointer client_data, XtPointer )
{
  std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
  HighPowerEditorPage*page =( HighPowerEditorPage*) evm_get_info_pointer(widget);
  if (menu_select == 2) // spawn dialog
    {
      spawn_selector_finder();
    }
}

void HighPowerEditorPage::createSheetMenu()
{
  m_menu_control = new evm_multimenu ( GetWidget(), 4 );
  if (m_menu_control)
    {
      m_menu_control->set_info_pointer ( (XtPointer)this );
      m_menu_control->add_menu( 0, "hipSelectMenu", (XtCallbackProc)HighPowerEditorPage::do_select_menu );
      m_menu_control->add_menu_entry( 0, XmTITLE  );
      m_menu_control->add_menu_entry( 0, XmSEPARATOR );
      m_menu_control->add_menu_entry( 0, XmPUSHBUTTON );  // find...
    }
}


//  #####      #    #    #   ####    ####      #       #      ##
//  #    #     #    ##   #  #       #          #       #     #  #
//  #    #     #    # #  #   ####    ####      #       #    #    #
//  #####      #    #  # #       #       #     #       #    ######
//  #          #    #   ##  #    #  #    #     #       #    #    #
//  #          #    #    #   ####    ####      #       #    #    #


cell_map::cell_map ( int n1, int n2, int n3, PackagePin *n4 ) :
objrow(n1),
objcon(n2),
objmax(n3),
ppin(n4)
{
}

cell_map::~cell_map()
{
    objrow=-1;
    objcon= 0;
    objmax= 0;
    ppin=NULL;
}
void cell_map::set_row ( int value )
{
    objrow = value;
}
void cell_map::set_con( int value )
{
    objcon = value;
}
void cell_map::set_max( int value )
{
    objmax = value;
}
void cell_map::set_ppin (PackagePin* value )
{
    ppin = value;
}
int cell_map::get_row()
{
    return objrow;
}
int cell_map::get_con()
{
    return objcon;
}
int cell_map::get_max()
{
    return objmax;
}
PackagePin *cell_map::get_ppin()
{
    return ppin;
}


void cell_map::DebugDump()
{
    fprintf ( stderr, "{ R %d, C %d, M %d P = 0x%tX }\n",
              objrow, objcon,
              objmax, (uintptr_t)ppin );	// 32_to_64_porting
}

adata_map::adata_map() : sheet(NULL), loadboard(NULL)
{
    set_grow_size ( 25 ); // sets grow_by sizing
}

adata_map::~adata_map ()
{
    Zap();
    sheet = NULL;
    loadboard = NULL;
}

cell_map* adata_map::alloc_node ()
{
    cell_map *temp = new cell_map;
    return( temp );
}

void  adata_map::dealloc_node ( int at_index )
{
    if ( get_index ( at_index ) != NULL )
    {
        cell_map *temp = (cell_map *)get_index ( at_index );
        delete temp;
        temp = NULL;
        clear_index ( at_index );
    }
}

void adata_map::Zap()
{
    for ( int ii=0; ii<void_ptr_length; ii++ )
        {
        dealloc_node(ii);
        }
}

void adata_map::set_loadboard ( Loadboard *lb )
{
    loadboard = lb;
    // do other stuff?

    if ( lb == NULL )
    {
        num_sites = 0;
    }
    else
    {
        SharedMemory::lock shmLock;
        num_sites = lb->GetMaxSite();
    }
}


void adata_map::set_sheet ( AdaptersPage *value )  // embed the sheet map
{
    sheet = value;
}


void adata_map::remap_object_to_sheet() // walk down object "rows" and fix the internal rowmap to match.
{
    int row_count = 0;
    int sg = 0, objcon = 1;
    int rr = 0, objrows = 0;
    int ol_seed = -1, ol_handle = -1;
    PackagePin *xpin = NULL;
    SharedMemory::lock shmLock;

    Zap(); // amnesia, why? ... why what?

    if ( loadboard )
    { // do this without asking the data_map for any info.
        objrows = loadboard->NumOfPins(); // get the number of rows needed for display
        for ( rr = 0; rr<objrows; rr++ )
        {
            xpin = loadboard->GetPin(rr);
            if ( xpin )
            {
                if ( xpin->GetNumConnections() < 2 ) // if 0 or 1 cons, it a count of 1
                    row_count += 1;
                else row_count += xpin->GetNumConnections(); // otherwise the count is > 1
            }
        }
        // presize pointer base to get us in the ballpark.
        insert_row_sheet ( row_count-1,0,0,0 );
    }

    row_count++; //add 1 for the magic data entry row.

    // Match up the total number of rows required to visualize the current
    // number of raw pins (plus multiple connections, if any) to the number
    // of spreadsheet rows needed. Keep in mind that in cases where there
    // are multiple connections, a additional spreadsheet row will be
    // needed to make it happen.

    int ss_rows = sheet->NRows(); // get the number of rows currently in the spreadsheet
    if ( row_count > ss_rows )
    {   // the False arg turns off undo for the operation
        sheet->InsertRows( row_count - ss_rows, 0, False, 0, "Insert", True); // ads them at row 0.
    }
    else if ( ss_rows > row_count )
    {
        sheet->DeleteRows(ss_rows - row_count, 0, False, 0, "Delete", True); // remove them from the beginning
        remove_unused_rows(row_count-1);  // do we need to whack excess cell_maps? probably
    }

    row_count = 0; // fill in the data conversion map
    for ( rr = 0; rr<objrows; rr++ )
    {
        xpin = loadboard->GetPin(rr);
        ol_seed = row_count; // the row where the block starts
        if ( xpin )
            objcon = xpin->GetNumConnections();
        else
            objcon = 0; // fake it for magic row
        for ( sg = 0; sg <objcon; sg++ )
        {
            insert_row_sheet ( row_count, rr, sg, objcon, xpin, row_count );
            row_count++;
        }
    }

    calculate_internals(); // bring the adata_maps up to date.
    sheet->RedrawAll();
}


std::string adata_map::get_object_text ( int sheet_row, int sheet_col )
{
    // Get the information requested from the object itself

    cell_map *cellx = get_row_sheet ( sheet_row );  // returns a map/sheet row
    if ( cellx == NULL )
    {
        return "";
    }
    PackagePin *lp = cellx->get_ppin(); // lookup up packagepin

    if ( lp )
    {
        SharedMemory::lock shmLock;
        Connection *con0 = lp->GetConnection( cellx->get_con() ); // the nth connection
        EVO_PinType *pint = (EVO_PinType *)lp->GetPinTypePtr();

        switch ( sheet_col )
        {
            case PINSS_BUS : return( lp->GetPinName() ?: "");
            case PINSS_PINTYPE :{
                    if ( pint )
                        return( lp->GetPinType() ?: "");
                }
                break;
            case PINSS_PPID : return( lp->GetPPID() ?: "");
            case PINSS_COMMENT : //
//                {
//                     EVO_Pin *dpin = lp->GetPinPtr(); // 102889 09-26-2005 MEM
//                     if ( dpin )
                        return( lp->GetComment() ?: "");
//                 }
//                 break;
            case PINSS_RESOURCE_TYPE :
                if ( con0 )
                {
                    if ( con0->GetResource() == RESOURCE_PER_SITE ) return( "Per Site" );
                    else if ( con0->GetResource() == RESOURCE_SHARED ) return( "Shared" );
                    else if ( con0->GetResource() == RESOURCE_RELAYED ) return( "Relayed" );
                }
                break;
			case PINSS_INSTRUMENTS :
				{
					Connection *pConnection = lp->GetConnection();
					return pConnection ? pConnection->GetInstrumentNames() : "";
				}
				break;
            default:
                if ( sheet_col >= PINSS_RES_SITE1 && con0 )
                {
                    int site_num = sheet_col - PINSS_RES_SITE1 + 1;
                    return( con0->GetAsciiTCStr(site_num) ?: "");
                }
                break;
        }
    }
    return( "" );
}

void adata_map::set_object_text ( int sheet_row, int sheet_col, const char *text,
                                  SHUndoEvent* undoEvent )  // for inside sheet store cell text
{
    PackagePin *lp = NULL; // find a pin entity.

    // 92690 10-18-2004 MEM removed the +1 because num_rows now returns
    // the number of rows used by the sheet to display this adapter.
    // 101438 06-23-2005 MEM  change < to <= so that the last displayed
    // row can be accessed.
    if ( text && sheet_row <= num_rows_sheet())
    {
        SharedMemory::lock shmLock;
        cell_map *cellx = get_row_sheet ( sheet_row );  // returns a map/sheet row
        if ( cellx == NULL )
        {
            if ( sheet != NULL && sheet_col == PINSS_BUS )
                {
                sheet->add_new_pins( 1, sheet_row ); // add the pin and remap sheet
                cellx = get_row_sheet( sheet_row );
                }
            if (cellx == NULL)
                {
                UpdateStatus( "Error in adding pin. Add pin using the Add New Pin dialog." );
                return; // fprintf ( stderr, "Creat a pin genius\n" );
                }
        }
        lp = cellx->get_ppin();
        if ( lp )
        {
            Connection *con0 = lp->GetConnection(cellx->get_con());
            EVO_PinType *pint = (EVO_PinType *)lp->GetPinTypePtr();

            // add the undo event if we're supposed to. InsertUndoEvent
            // determines if it is necessary and does the right thing
            sheet->InsertUndoEvent( undoEvent, sheet_row, sheet_col, text, 0 );

            switch ( sheet_col )
            {
                case PINSS_BUS : lp->PutPin ( text ); break;
                case PINSS_PINTYPE :
                    if (text && *text) {
                        lp->PutPinType ( text );
                    }
                    else {
                        lp->PutPinType( (BaseSymbol*) NULL );
                    }
                    break;
                case PINSS_PPID : lp->PutPPID ( text ); break;
                case PINSS_COMMENT : {
                       // EVO_Pin *pp = lp->GetPinPtr();
                        lp->PutComment( text );// 102889 09-26-2005 MEM
                        //if ( pp ) pp->PutComment( (char*)text );
                    }
                    break;
                case PINSS_RESOURCE_TYPE :
                    if ( con0 )
                    {
                        if ( text == NULL || *text == '\0'
                             || strcasecmp ( text, "PER SITE" ) == 0 ) con0->SetResource( int(RESOURCE_PER_SITE) );
                        else if ( strcasecmp ( text, "SHARED" ) == 0 ) con0->SetResource( int(RESOURCE_SHARED) );
                        else if ( strcasecmp ( text, "RELAYED" ) == 0 ) con0->SetResource( int(RESOURCE_RELAYED) );
                    }
                    break;
				case PINSS_INSTRUMENTS :
					// 151326 2014_02_18 vsargsya
					if ( con0 )
						con0->SetInstrumentNames ( text, true );
					break;
                default:
					if ( con0 && sheet_col >= PINSS_RES_SITE1)
					{
						int site_num = sheet_col - PINSS_RES_SITE1 + 1;
						// 151326 2014_02_18 vsargsya
						con0->PutTC ( *text ? text : NULL, site_num, lp->GetParent());
					}
					break;
            }
        }
    }
    // else
    // {
    //   // fprintf ( stderr, "Create a pin genius\n" );
    // }
}


//This is used for casting static methods that are being pass in
//function do_sort(int, exterm"C" int(*)(const void*, const void*))
extern "C" {
    typedef int(*Compare_Pointer)(const void*, const void*, void*);
}

cell_map ** AdaptersPage::get_flattened( int& obj_row_count, was_list* wl )
{
    obj_row_count = 0;
    if (wl)
        {
        return local_pins->get_flattened(obj_row_count, wl);
        }
    return NULL;
}
void AdaptersPage::unflatten( int count, cell_map**flat, was_list *wl )
{
    local_pins->unflatten(count, flat, wl);
}

void AdaptersPage::EntryCellChange(int row, int col)
{
	if (resourceSelectionBox && XtIsManaged(resourceSelectionBox))
	{
		if (col >= PINSS_RES_SITE1)
		{
			XtSetSensitive(resourceSelectionBox, True);

			Widget textw = XmSelectionBoxGetChild( resourceSelectionBox, XmDIALOG_TEXT);
			if ( textw )
			{
				char * slot_channel = FetchCellText ( row, col, 0, 0 );
				if (slot_channel && *slot_channel)
					XmTextSetString( textw, slot_channel);

				delete [] slot_channel;
			}
		}
		else
		{
			XtSetSensitive(resourceSelectionBox, False);
		}
	}
}

void adata_map::unflatten( int count, cell_map**flat, was_list *wl )
{
    if (flat  && count >= 1 && wl)
        {
        int row_count = count + 1;
        // create the flattened view
        Zap();

        insert_row_sheet ( row_count-1,0,0,0 ); // presize array

        int rc=0, ccn = 0, cct = 0;

        // create a new undo record if there is something to undo and we're not
        // already undoing something
       // fprintf(stderr, "===================  unflatten HERE =====================\n");
        for ( int nn=0; nn<count; nn++ )
            { // unpack sortcm
            cell_map * cell = wl->get_cell(nn, count, flat);
            if (cell)
                {
                cct = cell->get_max();    // retrieve max num connections
                if ( cct == 0 ) cct = 1;        // fix no-cons
                for ( ccn = 0; ccn<cct; ccn++ )
                    { // do it
                    insert_row_sheet ( rc,                 // position
                                       cell->get_row(),    // objrow
                                       ccn,                // objcon
                                       cell->get_max(),    // objmax
                                       cell->get_ppin(),  // PackagePin *
                                       cell->get_uuid());
                    //fprintf(stderr, "rc %d, uuid %d, position %d\n", rc, cell->get_uuid(), rc);// position == sheet_row
                    rc++;
                    }
                }
            }
        insert_row_sheet(rc, -1, 0, 0 ); // magic edit cell

        }
}

void adata_map::row_sort ( int (*compar)(const void *, const void *, void*),was_list* wl, void* sort ) // from PointerKeeper 7-10-02 VG
{
    if ( compar )
    {
        // this wont work! cell_map is a connection FLATTENED data structure.
        // we need to sort a 1:1 PackagePin array, THEN cell_map it.

        // create a 1:1 cell_map array to sort.
        int nn = 0, np = 0;
        cell_map ** sortcm = sheet->get_flattened(np, wl); // gets the flattened cell_map array
                                                           // and copies the current positions
                                                           // into the was list.

        // sort our flattened view

        qsort_r ( (void*)sortcm, np, sizeof (void*), (Compare_Pointer)compar, sort );

        // clear out what's there
        Zap();


        // now take the flat sorted array, and refill the flattened version
        // the tool uses.

        //insert_row_sheet ( row_count-1,0,0,0 ); // presize array

        int rc=0, ccn = 0, cct = 0;

        // create a new undo record if there is something to undo and we're not
        // already undoing something
      //  fprintf(stderr, "%%%%%%%%%%%%%%% row_sort Here %%%%%%%%%%%%%%%\n");
        for ( nn=0; nn<np; nn++ )
            { // unpack sortcm
            if (sortcm[nn])
                {
                cct = sortcm[nn]->get_max();    // retrieve max num connections
                if ( cct == 0 ) cct = 1;        // fix no-cons
                for ( ccn = 0; ccn<cct; ccn++ )
                    { // do it
                    insert_row_sheet ( rc,                       // position
                                       sortcm[nn]->get_row(),    // objrow
                                       ccn,                      // objcon
                                       sortcm[nn]->get_max(),    // objmax
                                       sortcm[nn]->get_ppin(),  // PackagePin *
                                       sortcm[nn]->get_uuid());

                    //fprintf(stderr, "insert_row_sheet: rc %d, uuid %d, position %d\n", rc,
                      //      sortcm[nn]->get_uuid(),rc);

                    rc++;
                    }
                }
            }
        rc++; // add one for the magic row

        // fix the spreadsheet row count
        int ss_rows = sheet->NRows(); // get the number of rows currently in the spreadsheet
        if ( rc > ss_rows )
        {   // the False arg turns off undo for the operation
            sheet->InsertRows( rc - ss_rows, 0, False, 0, "Insert", True);
        }
        else if ( ss_rows > rc )
        {
            sheet->DeleteRows(ss_rows - rc, 0, False, 0, "Delete", True);
            remove_unused_rows( rc-1 );
        }

        if ( wl )
            { // record sort action - wl now belondes to the undo world
            SharedUndoList.AddOp( new undoColSort( sheet, wl->get_label(), wl,
                                                   Explorer->GetLocator()),
                                  False );
            }

        // remove our temp structs
       if (sortcm)
           {
           for ( nn = 0; nn < np; nn++)
               {
               if (sortcm[nn]) delete sortcm[nn];
               }
           delete [] sortcm;
           }

       calculate_internals(); // bring the adata_maps up to date.
       sheet->RedrawAll();

    }
}


cell_map* adata_map::get_row_sheet ( int at_index )   // returns a map/sheet row
{
    return( ( cell_map*)get_index ( at_index ) );
}

int adata_map::num_rows_sheet() // how many map/sheet rows are created.
{
    // 92690 10-18-2004 MEM

    // fixed to return the number of rows used by the sheet to display this adapter.
    // since get_last returns 0 if only 1 row is used (index 0) AND it returns
    // 0 if the map is empty. We need to know the difference.
    int num = get_last();
    if (num == 0) {
        // if the sheet is empty, then we want to return 0
        if (get_row_sheet(0) == NULL) {
            num = -1; // so every one is happy -1 + 1 = 0
        }
    }
    // return the number of rows used in the sheet (+1 to map from index to count).
    return( num+1 );
}


int adata_map::num_rows_object() // number of object rows.
{
    // talk to the object
    if ( loadboard )
    {
        SharedMemory::lock shmLock;
        return loadboard->NumOfPins();
    }
    else return 0;
}

// caller is responsible for releasing memory
cell_map ** adata_map::get_flattened(int& resultant_size, was_list * wl)
{
    resultant_size = 0;

    cell_map *inrow = NULL;
    cell_map **map = NULL;

    resultant_size = num_rows_object();
    // 92690 10-18-2004 MEM removed the +1 because num_rows now returns
    // the number of rows used by the sheet to display this adapter.
    int max_row = num_rows_sheet(); // add 1 to correct the number
    max_row = resultant_size > max_row? resultant_size: max_row;
    if (resultant_size > 0 && max_row > 0 && wl)
        {
        wl->init(resultant_size);
        map = new cell_map*[resultant_size];
        int ii = 0, rr = 0;
        for (rr = 0; rr < resultant_size; rr++) {
            map[rr] = NULL;
        }
        for ( ii = 0, rr = 0; ii < max_row && rr < resultant_size; ii++ )
            {
            inrow = get_row_sheet ( ii );   // returns a map/sheet row
            map[rr] = NULL;
            int max_con = 0;
            if (inrow && is_primary(ii, max_con))
                {
                map[rr] = new cell_map();
                map[rr]->set_row(inrow->get_row());
                map[rr]->set_con(inrow->get_con());
                map[rr]->set_max(inrow->get_max());
                map[rr]->set_ppin(inrow->get_ppin());
                map[rr]->set_uuid( inrow->get_uuid() );
                wl->set(rr, inrow->get_uuid()); // position == sheet_row
                rr++;
                }
            }
        }
    return map;
}

void adata_map::insert_row_sheet( int position, int objrow, int objcon, int conmax,
                                  PackagePin* pinx, int uuid )
{
    if ( position < 0 )
    {
        return;
    }

    cell_map *inrow = get_row_sheet ( position );   // returns a map/sheet row

    //   fprintf ( stderr, "insert_row_sheet(%d,%d,%d,%d) = %X\n",
    // 	    position, objrow, objcon, segmax, inrow );

    if ( inrow == NULL )
    {
        inrow = alloc_node();
        inrow->set_row(objrow);
        inrow->set_con(objcon);
        inrow->set_max(conmax);
        inrow->set_ppin(pinx);
        inrow->set_uuid( uuid );
        set_index ( position, (void*)inrow );
        // calculate_internals();
    }
    else
    {
        inrow->set_row(objrow);
        inrow->set_con(objcon);
        inrow->set_max(conmax);
        inrow->set_ppin(pinx);
        inrow->set_uuid( uuid );
    }
}

void adata_map::delete_row_sheet( int position )
{
    if ( position < 0 )
        {
        return;
        }

    dealloc_node(position);
    calculate_internals();
}
void adata_map::remove_unused_rows(int from)
{
    for ( int ii=from; ii<void_ptr_length; ii++ )
        dealloc_node (ii);
    calculate_internals();
}

// method to program overlapping cells on the fly
int adata_map::is_primary ( int sheet_row_num, int &maxcon )
{
    maxcon = 0;
    if ( sheet_row_num < 0 ) return False;
    cell_map *cm = get_row_sheet ( sheet_row_num );
    if ( cm )
        if ( cm->get_con() == 0 )
        {
            maxcon = cm->get_max()-1;
            if ( maxcon < 0 ) return False;
            return True;
        }
    return False;
}

// method to program overlapping cells on the fly
int adata_map::is_overlap ( int sheet_row_num, int &sentinal )
{
    if ( sheet_row_num < 0 )
    {
        sentinal = -1;
        return False;
    }
    cell_map *cm = get_row_sheet ( sheet_row_num );
    if ( cm )
    {
        if ( cm->get_con() > 0 )
        {
            sentinal = sheet_row_num - cm->get_con();
            return True;
        }
    }
    sentinal=-1;
    return False;
}


/*************************************************************************************
**************************************************************************************
  TocPage
**************************************************************************************
*************************************************************************************/

const char *toc_headings[] = {
    "Adapterboard Name",
    "Pins",
    "Sites",
    "Comments"
};

TocPage::TocPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                   const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, toc_headings, 1,
               sizeof(toc_headings)/sizeof(char*) ),
local_adapters (),
lastClick(0),
clickRow(-1),
clickCol(-1)
{
    SetUndoList(&SharedUndoList);
    UpdateColumnWidths( False, False );
    ChangeEntryCell(0,0); // 88336 MEM 07/13/2004 Allow proper initialization
}

TocPage::~TocPage() // destructor, dump data, pointers you've allocated
{
    local_adapters.remove_all_pointers();
}

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void TocPage::UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[4];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[TOC_NAME]        = (int)(width * .30); // "Name",
    minWidths[TOC_NUMPINS]     = (int)(width * .10); // "Number of pins",
    minWidths[TOC_NUMSITES]    = (int)(width * .10); // "Number of sites",
    minWidths[TOC_COMMENTS]    = (int)(width * .50); // "comments"

    SetColMinWidths(minWidths, True, 0, NCols(), suppressRedraw, overrideUser);
}

char *TocPage::FetchCellText(int row, int col, Boolean, Boolean )
{
    if ( row < 0 || col < 0 || row >= local_adapters.get_last()+1 )
        return SHStrDup("");

    const char *nameab = NULL;
    static char numx[20];

    if ( col == TOC_NAME )
    { // ab name
        if ( local_adapters[row]->GetObject() )
            nameab = local_adapters[row]->GetObject()->get_namm();
        else nameab = "";
    }
    else if ( col == TOC_NUMPINS )
    {
        Loadboard *lb1 = local_adapters[row]->GetAB();
        if ( lb1 )
        {
            SharedMemory::lock shmLock;
            sprintf ( numx, "%d", lb1->NumOfPins() );
            return SHStrDup(numx );
        }
    }
    else if ( col == TOC_NUMSITES )
    {
        Loadboard *lb2 = local_adapters[row]->GetAB();
        if ( lb2 )
        {
            SharedMemory::lock shmLock;
            sprintf ( numx, "%d", lb2->GetMaxSite() );
            return SHStrDup(numx );
        }
    }
    else if ( col == TOC_COMMENTS )
    {
        Loadboard *lb3 = local_adapters[row]->GetAB();
        if ( lb3 )
        {
            SharedMemory::lock shmLock;
            nameab = lb3->GetComment();
        }
    }
    return SHStrDup( nameab );
}

/*
 * FUNCTION:    FetchCellStyle
 * PURPOSE:     This function overrides the SpreadSheetInterface FetchCellStyle.
 *              It is responsible reporting the cell's appropriate style. If
 *              the cell is in an unusable area, it reports the style for
 *              unusable area.
 */
void TocPage::FetchCellStyle( int row, int col, SHStyleData *style)
{
    int objects = local_adapters.total_pointer_address();

    // start by setting the default style
    style->baseStyle = SH_STY_PLAIN;
    if ( row < objects )
    {

        if ( col == TOC_NAME )
        {
            style->changeBaseStyle(SH_STY_MIXED);
            style->changeTextLocation( 25 /* left */,  0 /* top */,
                                       0 /* right */,  0 /* bottom */ );
        }
        if ( col == TOC_NUMPINS || col == TOC_NUMSITES )
        {
            style->setFlags (SH_READ_ONLY | SH_NO_SELECT);
            style->changeBackground(gcm->get_color(RO_COLOR) );
        }
        if ( col == TOC_COMMENTS )
        {
            style->setFlags( SH_NO_TEXT_EDIT );
            style->changeBackground(gcm->get_color(RO_COLOR) );
            style->changeTextVertAlign( SH_TOP_ALIGN );
        }
    }
    else if ( col != TOC_NAME )
    { // leave an new thread entry area.

        style->setFlags (SH_READ_ONLY | SH_NO_SELECT);
        style->changeBackground(gcm->get_color(RO_COLOR) );
    }
}

/*
 * FUNCTION:    DrawCell
 * PURPOSE:     Draw the icon in the name field.
 */
void TocPage::DrawCell(int row, int col )
{
    if ( col == TOC_NAME )
    {
        Widget wid = GetWidget();
        Display *display = XtDisplay( wid );
        Window window = XtWindow(wid);
        GC gc = GetGC(row, col);
        int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
        SHStyleData stylen;
        GetCellLocation(row, col, left, top, right, bottom);
        GetCellStyleData ( row, col, &stylen );

        XSetForeground ( display, gc, stylen.background ); // clear!
        XFillRectangle ( display, window, gc,
                         left, top, (right-left), (bottom-top));

        if ( adapter_board_pix != None && window > 0 )
            XCopyArea( display, adapter_board_pix, window, gc,
                       0, 0, 16, 16, left, top );  // do icon
    }
}

Boolean TocPage::StoreCellText( int row, int col, const char *string, Boolean,
                                SHUndoEvent* undoEvent )
{
    //    if ( row < 0 || col < 0 || row >=  row >= local_adapters.get_last()+1  )
    //     return False;
    if ( row >= local_adapters.get_last()+1 && col == TOC_NAME )
    {

        if ( string && *string )
        {
            // verify that the object does not already exist.
            SharedMemory::lock shmLock;
            if ( TR_SymbolExists( string ) )
            {
                // if the object exists, then report the error and return without
                // closing the dialog.
                int obj_name_len = strlen(string)+133;
                char * message = new char[obj_name_len];
                if ( message )
                {
                    sprintf(message, "The object named \"%s\" already exists.", string);
                    // show error because this isn't already handled by the ErrorTool
                    EV_MessageBox( mainWindow, EV_MB_ERROR, EV_MB_OK_STYLE, "Error",
                                   message, NULL, NULL );
                    delete [] message;
                }
                return FALSE;
            }
            if ( CreateAB(string) )
            {// create it
                if ( undoEvent )
                {
                    // mark it not to be done
                    undoEvent->SetGroupId( -1 );
                }

                SharedUndoList.Clear();     // kills undo
                UpdateStatus( "Cleared undo list." );
            }
            RefreshTool();
        }
    }
    return TRUE;
}

Boolean TocPage::MouseEvent( int row, int col, XEvent *event )
{
    switch ( event->type )
    {

        case ButtonPress:

            if ( event->xbutton.button == 1 )
            {
                if ( col == TOC_NAME )
                {
                    int left = 0, top = 0, right = 0, bottom = 0;
                    GetCellLocation( row, col, left, top, right, bottom );

                    // make sure that we are in the graphics region
                    if ( event->xbutton.x < left || event->xbutton.x > left + 25 )
                    {
                        return True;
                    }
                    //UpdateStatus( " " );
                    if ( event->xbutton.time <=
                         (lastClick + XtGetMultiClickTime(XtDisplay(mainWindow))) )
                    {

                        // find out if we clicked in the same cell before (we only
                        // get this call if it was a mixed cell) we do the double
                        // click spawn
                        if ( clickRow == row && clickCol == col )
                        {

                            // we truely have a double click so get the name and
                            // send it to the browser...
                            char *target_name = FetchCellText( row, col, False, False );
                            if ( target_name )
                            {
                                ChangeEntryCell( row, col ); // doesn't always get done
                                Explorer->SetBrowserToChild( target_name, "Test Program" );
                                delete [] target_name;
                            }
                        }
                        lastClick = 0; // prevent a triple click!
                        clickRow = -1;
                        clickCol = -1;
                    }
                    else
                    {
                        lastClick = event->xbutton.time;
                        clickRow = row;
                        clickCol = col;
                    }
                }
            }
            break;
        default:
            break;
    }

    return True;
}

void TocPage::EntryCellChange(int row, int col ) // 7-15-02 VG
{
    if ( row < local_adapters.get_last()+1 && col == TOC_NAME )
    {
        const char *namepg = NULL;
        SharedMemory::lock shmLock;  // get semaphore

        if ( local_adapters[row]->GetObject() )
            namepg = local_adapters[row]->GetObject()->get_namm();
        if ( namepg && namepg[0] )
            set_the_active_object( gbt_adapter, TR_FindSymbol(namepg,EV_LOADBOARD), namepg );
        else set_the_active_object( gbt_none, NULL, NULL );
    }
    else if ( col == TOC_NAME )
    {
        set_the_active_object( gbt_none, NULL, NULL );
    }
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();
}

Boolean TocPage::CCPOk()
{
    int tr = 0, tc = 0, fr = 0, fc = 0;
    if ( SelectedCells( fr, fc, tr, tc ) )
    {
        if ( fc <= TOC_NAME || tc <= TOC_NAME )
        {
            return False;
        }
    }
    else if ( EntryCell( fr, fc ) )
    {
        if ( fc <= TOC_NAME )
        {
            return False;
        }
    }
    else
    {
        return False; // nothing selected and no entry cell
    }
    return True;
}

void TocPage::empty_out() // 88214
{
  local_adapters.remove_all_pointers();
  resync_size();
  UpdateColumnWidths( False, False );
  RedrawAll();
}

void TocPage::ExamineObject (void * )
{
    int count = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    //  set_the_active_object ( gbt_none, NULL, NULL );  // probe , set on row selection...

    local_adapters.remove_all_pointers();

    //// find the adapterboards in the system
    BaseSymbol *obj_list[MAX_EV_OBJECTS];
    int ii= 0;
    int objects = 0, num = 0;
    const char *name = NULL;
    datablob *data_c = NULL;

    {
        SharedMemory::lock shmLock;
        for ( num = 0; num<MAX_EV_OBJECTS; num++ ) obj_list[num] = NULL;
        objects = EV_GetObjectPtrList( obj_list, MAX_EV_OBJECTS, EV_LOADBOARD, NULL, (boolean)FALSE );
        for ( ii=0; ii<objects; ii++ )
        {
            BaseSymbol *symbol = obj_list[ii];
            name = symbol->GetName();
            data_c = new datablob ( name, (int)EV_LOADBOARD, (void*)symbol );
            local_adapters.add_pointer_address( new graybox ( gbt_adapter, data_c ) );
        }
    }
    resync_size();
    UpdateColumnWidths( False, False );
    RedrawAll();
}

void TocPage::resync_size()
{
    int objects = local_adapters.total_pointer_address();

    // count++; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    int count = ss_rows -1;
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != count )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > count )
        {
            InsertRows( objects - count, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( count > objects )
        {
            if ( objects != 0 )
            {
                DeleteRows( count - objects, 0, False ); // remove them from row 0?
            }
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

}

void TocPage::PostBGMenu(int row, int col, XEvent *event )
{
    int fromRow = 0, fromCol = 0, toRow = 0, toCol = 0;
    int entry_row = 0, entry_col = 0;
    int menu_to_use = -1;
    Boolean bNeedsAdjustment = True;
    int numObjectRows = NRows();  // LTXun24558 11-18-02 MEM - reduce calls to object

    //UpdateStatus("");
    if ( col < 0 )
    {
        menu_to_use = 0;
        int fr = 0, fc = 0, tr = 0, tc = 0;
        if ( !SelectedCells( fr, fc, tr, tc) )
        {
            SelectRows( row, row );
        }
    }
    else if ( col == TOC_NAME )
    {
        menu_to_use = 1;
    }
    else if ( col == TOC_COMMENTS )
    {
        menu_to_use = 2;
    }
    if ( menu_to_use >= 0 )
    {
        // ok, now display the menu....
        m_menu_control-> popup_menu ( menu_to_use, (XButtonPressedEvent*)event );
    }
    else
    {
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
        return;
    }
}

evm_multimenu * TocPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "tocRowMenu", (XtCallbackProc)TocPage::menu_1 );
    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON );

    menu_control->add_menu( 1, "tocNameMenu", (XtCallbackProc)TocPage::menu_2 );
    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON );

    menu_control->add_menu( 2, "tocCommentsMenu", (XtCallbackProc)TocPage::menu_3 );
    menu_control->add_menu_entry( 2, XmTITLE  );
    menu_control->add_menu_entry( 2, XmSEPARATOR );
    menu_control->add_menu_entry( 2, XmPUSHBUTTON );

    return menu_control;
}

/*
 * FUNCTION:    menu_1
 * PURPOSE:     Handles the adapater list editor's column menu items for display
 *
 *   menu_control->add_menu_entry( 0, XmTITLE  );       // Row menu title     -0-
 *   menu_control->add_menu_entry( 0, XmSEPARATOR );                          -1-
 *   menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // delete row         7
 */
void TocPage::menu_1( Widget widget, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    TocPage *page = ( TocPage *)evm_get_info_pointer ( widget );

    // this menu MUST have row selection! Otherwise it couldn't be a row operation menu!
    if ( SH_ROW_SELECTION != page->HasSelection() )
    {
        return;
    }

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // delete
            {
                EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected adapter boards from memory?",
                               deleteObjectCB, NULL);
            }
            break;
        default:
            break;
    }
}


/*
 * FUNCTION:    menu_2
 * PURPOSE:     Handles the adapater list editor's column menu items for display
 *
 *   menu_control->add_menu_entry( 0, XmTITLE  );       // Name menu title    -0-
 *   menu_control->add_menu_entry( 0, XmSEPARATOR );                          -1-
 *   menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // Examine             2
 */
void TocPage::menu_2( Widget widget, XtPointer client_data, XtPointer )
{
    int row = -2, col = -2;
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    TocPage *page = ( TocPage *)evm_get_info_pointer ( widget );

    page->EntryCell( row, col );

    SharedMemory::lock shmLock;
    TR_DEBUG3 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d) at %dx%d",  item_no, row, col );
    switch ( item_no )
    {
        case 0: break; // title -- no action required
        case 1: break; // separator -- no action required
        case 2: // examine
            {
                char * name = page->FetchCellText( row, col, False, False );
                Explorer->SetBrowserToChild( name, "Test Program" );
                delete [] name;
            }
            break;

        default:
            break;
    }
}

/*
 * FUNCTION:    menu_3
 * PURPOSE:     Handles the adapater list editor's column menu items for display
 *
 *   menu_control->add_menu_entry( 0, XmTITLE  );       // Comments menu title  -0-
 *   menu_control->add_menu_entry( 0, XmSEPARATOR );                          	-1-
 *   menu_control->add_menu_entry( 0, XmPUSHBUTTON );   // edit                	 2
 */
void TocPage::menu_3( Widget widget, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    int ii = 0;
    TocPage *page = ( TocPage *)evm_get_info_pointer ( widget );

    switch ( item_no )
    {
        case 0: break; // title -- no action required
        case 1: break; // separator -- no action required
        case 2: // Edit
            {
                int row = 0, col = 0;
                page->EntryCell( row, col );
                page->EntryCellChange( row, TOC_NAME );
                Comment_cb( NULL, NULL, NULL );
            }
            break;

        default:
            break;
    }
}

/*************************************************************************************
**************************************************************************************
  SetupsPage
**************************************************************************************
*************************************************************************************/

const char *setup_headings[] = {
    "Setup",
    "OnConnect",
    "OnDisconnect"
};

SetupsPage::SetupsPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                         const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, setup_headings, 1,
               sizeof(setup_headings)/sizeof(char*) ), local_setups ()
{
    SetUndoList(&SharedUndoList);
}

SetupsPage::~SetupsPage() // destructor, dump data, pointers you've allocated
{
    local_setups.remove_all_pointers();
}

void SetupsPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    style->baseStyle = SH_STY_PLAIN;
    if ((EV_CURTP->getSessionType() ==  EVX_UNISON_SESSION_TYPE )
        || (( row > local_setups.get_last() ) && ( col > 0 ) ))
    {
        style->changeBaseStyle( SH_STY_READ_ONLY );
        style->changeBackground( gcm->get_color(RO_COLOR) );
    }
}

char *SetupsPage::FetchCellText(int row, int col, Boolean, Boolean )
{
    if ( (EV_CURTP->getSessionType() ==  EVX_UNISON_SESSION_TYPE )
        || row < 0 || col < 0 || row >= local_setups.get_last()+1 )
        return SHStrDup("");
    const char *names = NULL;

    if ( col == SETUP_NAME )
    { //   name
        if ( local_setups[row]->GetObject() )
            names = local_setups[row]->GetObject()->get_namm();
        else names = "";
    }
    else if ( col == SETUP_ONCONNECT )
    {
        EVO_SetupConnection *s1 = local_setups[row]->GetSetup();
        if ( s1 )
        {
            SharedMemory::lock shmLock;
            names = s1->GetConnectName();
        }
    }
    else if ( col == SETUP_ONDISCONNECT )
    {
        EVO_SetupConnection *s2 = local_setups[row]->GetSetup();
        if ( s2 )
        {
            SharedMemory::lock shmLock;
            names = s2->GetDisconnectName  ();
        }
    }

    return SHStrDup( names );
}

Boolean SetupsPage::StoreCellText( int row, int col, const char *text, Boolean,
                                   SHUndoEvent* undoEvent )
{
    if ( row < 0 || col < 0 )
        return True;

    if ( row <= local_setups.get_last() )
    {
        if ( col == SETUP_NAME )
        { //   name
            if ( undoEvent )
            {
                // mark it not to be done
                undoEvent->SetGroupId( -1 );
            }

            // not allowed to rename, use the menu
        }
        else if ( col == SETUP_ONCONNECT )
        {
            EVO_SetupConnection *s2 = local_setups[row]->GetSetup();
            if ( s2 )
            {
                SharedMemory::lock shmLock;
                // add the undo event if we're supposed to. InsertUndoEvent
                // determines if it is necessary and does the right thing
                InsertUndoEvent( undoEvent, row, col, text, 0 );

                s2->PutConnectName ( ((text != NULL && text[0] == '\0') ? NULL : text) );
            }
        }
        else if ( col == SETUP_ONDISCONNECT )
        {
            EVO_SetupConnection *s3 = local_setups[row]->GetSetup();
            if ( s3 )
            {
                SharedMemory::lock shmLock;
                // add the undo event if we're supposed to. InsertUndoEvent
                // determines if it is necessary and does the right thing
                InsertUndoEvent( undoEvent, row, col, text, 0 );

                s3-> PutDisconnectName ( ((text != NULL && text[0] == '\0') ? NULL : text) );
            }
        }
    }
    else
    {
        if ( col == 0 && text && text[0] )
        { // setup name

            SharedMemory::lock shmLock;  // get semaphore
            if ( !TR_FindSymbol ( text, EV_CONNECTION_SETUP ) )
            {
                if ( undoEvent )
                {
                    // mark it not to be done
                    undoEvent->SetGroupId( -1 );
                }
                SharedUndoList.Clear();     // kills undo

                EVO_SetupConnection *s1 = new(BASE_SHMINFO) EVO_SetupConnection (text );
                ExamineObject(NULL);
            }
        }
    }
    return TRUE;
}

Boolean SetupsPage::CCPOk()
{
    int tr = 0, tc = 0, fr = 0, fc = 0;
    if ( SelectedCells( fr, fc, tr, tc ) )
    {
        if ( fc <= SETUP_NAME || tc <= SETUP_NAME )
        {
            return False;
        }
    }
    else if ( EntryCell( fr, fc ) )
    {
        if ( fc <= SETUP_NAME )
        {
            return False;
        }
    }
    else
    {
        return False; // nothing selected and no entry cell
    }
    return True;
}

void SetupsPage::EntryCellChange(int row, int  ) // 7-15-02 VG
{
    if ( row < local_setups.get_last()+1 )
    {
        const char *namepg = NULL;
        SharedMemory::lock shmLock;  // get semaphore

        if ( local_setups[row]->GetObject() )
            namepg = local_setups[row]->GetObject()->get_namm();
        if ( namepg )
	  set_the_active_object ( gbt_setup, TR_FindSymbol(namepg, EV_CONNECTION_SETUP), namepg );
        else set_the_active_object ( gbt_none, NULL, NULL );
    }
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();
}

void SetupsPage::ExamineObject (void * )
{
    int count = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    local_setups.remove_all_pointers();
    if (EV_CURTP->getSessionType() !=  EVX_UNISON_SESSION_TYPE )
    {
      //// find the adapterboards in the system
      BaseSymbol *obj_list[MAX_EV_OBJECTS];
      int ii= 0;
      int objects = 0, num = 0;
      const char *name = NULL;
      datablob *data_c = NULL;

      {
          SharedMemory::lock shmLock;
          for ( num = 0; num<MAX_EV_OBJECTS; num++ ) obj_list[num] = NULL;
          objects = EV_GetObjectPtrList( obj_list, MAX_EV_OBJECTS, EV_CONNECTION_SETUP, NULL, (boolean)FALSE );
          for ( ii=0; ii<objects; ii++ )
          {
              BaseSymbol *symbol = obj_list[ii];
              name = symbol->GetName();
              data_c = new datablob ( name, (int) EV_CONNECTION_SETUP, (void*)symbol );
              local_setups.add_pointer_address( new graybox ( gbt_setup, data_c ) );
          }
      }
    }
    resync_size();
    UpdateColumnWidths( False, False );
}

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void SetupsPage::UpdateColumnWidths( Boolean suppressRedraw,
                                     Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[3];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[SETUP_NAME]                 = (int)(width * .33); // "Name",
    minWidths[SETUP_ONCONNECT]            = (int)(width * .31); // "connect",
    minWidths[SETUP_ONDISCONNECT]         = (int)(width * .31); // "disconnect",

    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );
}

void SetupsPage::resync_size()
{
    int objects = local_setups.total_pointer_address();

    objects++; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects )
        {

            if ( objects != 0 )
            {
                DeleteRows( ss_rows - objects, 0, False ); // remove them from row 0?
            }
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

}

void SetupsPage::PostBGMenu(int row, int col, XEvent *event )
{
    if (EV_CURTP->getSessionType() !=  EVX_UNISON_SESSION_TYPE
     &&  m_menu_control != NULL)
    {
        if ( col < 0 )
        {
            int fr = 0, fc = 0, tr = 0, tc = 0;
            col = 0;
            if ( !SelectedCells( fr, fc, tr, tc) )
            {
                SelectRows( row, row );
            }
        }
        switch ( col )
        {
            case 0:
                m_menu_control->popup_menu ( 0, (XButtonPressedEvent*)event );
                break;
            case 1:
            case 2:
                m_menu_control->popup_menu ( 1, (XButtonPressedEvent*)event );
                break;
            default:
                XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
                break;
        }
    }
    else
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
}

evm_multimenu * SetupsPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "setupRowMenu", (XtCallbackProc)do_row_menu );
    menu_control->add_menu( 1, "setupMenu", (XtCallbackProc)do_routine_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // delete

    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // find
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // examine
    menu_control->add_menu_entry( 1, XmSEPARATOR );  //
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // cut
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // paste

    return menu_control;
}

void SetupsPage::do_row_menu ( Widget w, XtPointer client_data, XtPointer )
{
    int row = 0, col = 0;
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    SetupsPage *page = ( SetupsPage *)evm_get_info_pointer ( w );

    SharedMemory::lock shmLock;
    TR_DEBUG1 ( DEVICE_TOOL, BIT_8, 0, "  ( item = %d)",  item_no );
    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // delete
            {
                int fr = 0, fc = 0, tr = 0, tc = 0;
                if ( !page->SelectedCells(fr, fc, tr, tc) )
                {
                    if ( !page->EntryCell(fr, fc) )
                    {
                        page->SelectRows( fr, fr );
                    }
                }

                EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected setup rows from memory?",
                               deleteObjectCB, NULL );
            }
            break;
        default:
            break;
    }
}

void SetupsPage::examine_testmethod( int row, int col )
{

    SharedMemory::lock shmLock;  // get semaphore
    EVO_SetupConnection *setup_holder = NULL;

    if ( row <= local_setups.get_last() )
    {
        setup_holder = (EVO_SetupConnection*)local_setups[row]->GetSetup();
    }

    if ( setup_holder )
    {
        EVO_BaseMid *the_mid = NULL;
        if ( col == SETUP_ONCONNECT )
        {
            the_mid = setup_holder->GetConnectPtr();
        }
        else
        {
            the_mid = setup_holder->GetDisconnectPtr();
        }
        if ( the_mid != NULL )
        {
                if ( method_comm )
                {
                    ev_type otype = the_mid->GetType();
                    method_comm->set_object_type( otype );
                    if ( method_comm->examine_object( the_mid) )
                    {
                        TR_DEBUG2( TEST_TOOL, BIT_5, 0,"%s:%d: change cursor to watch\n",
                                   __FILE__, __LINE__ );
                        set_watch_cursor( XtWindow( mainWindow ), "Busy..." );
                    }
                }
		// and the user can do what about this ??? 86643
		// else
		//   tr_error_handler (ERR_EVERROR, TEST_TOOL, ERR_TR, "ERROR_1_STR",
		//     0, __FILE__, __LINE__,
		//    "EV_Comm MethodTool communication object is NULL" );
        }
        else
            AlertStatus( "There is no Method selected for this test." );


    }
    else
         AlertStatus( "There is no test loaded." );


}

void SetupsPage::do_routine_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    SetupsPage *page = ( SetupsPage *)evm_get_info_pointer ( w );


    switch ( item_no )
    {
        case 2: /* Find */
            if ( flavorFormDialog != NULL )
                flavorFormDialog->Manage();
            break;
        case 3 :  /* Examine  */{
                // detemine what is selected
                int fc = 0, fr = 0;
                if ( !page->EntryCell( fr, fc ) )
                {
                    UpdateStatus( "No cell is selected." );
                    return;
                }
                page->examine_testmethod( fr, fc );
            }

            break;
        case 5 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 6 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 7 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);

            break;
        default:
            break;
    }
}


/*************************************************************************************
**************************************************************************************
  PinSiteSerMapPage
**************************************************************************************
*************************************************************************************/

const char *SiteSerMap_Headings[ev_MaxSite + SERMAP_SITE1] = {
    "Serialization Map"
};

PinSiteSerMapPage::PinSiteSerMapPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                         const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, SiteSerMap_Headings, 1, SERMAP_SITE1 ),
    local_sermaps (),
    lb(NULL),
    lastClick(0),
    clickRow(-1),
    clickCol(-1)
{

    SetUndoList(&SharedUndoList);
    // add sites to the list of headings
    for (int site = 0; site < ev_MaxSite; site++)
    {
        char siteHeading[10];
        sprintf (siteHeading, "Site %d", site+1);
        SiteSerMap_Headings[SERMAP_SITE1+site] = SHStrDup (siteHeading);
    }
    SetExpressionDisplay((int)ev_ShowValue);
    SetScrollCol(SERMAP_NAME+1);

}

PinSiteSerMapPage::~PinSiteSerMapPage() // destructor, dump data, pointers you've allocated
{
    local_sermaps.remove_all_pointers();
    if ( m_menu_control ) delete m_menu_control;
    m_menu_control = NULL;

}

void PinSiteSerMapPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    int obj_rows = local_sermaps.total_pointer_address();
    style->baseStyle = SH_STY_PLAIN;

    if (row < obj_rows)
    {
        UTL_SerMap *sm = local_sermaps[row]->GetSerMap();
        SharedMemory::lock shmLock;
        if (col == SERMAP_NAME) {
            style->changeBaseStyle(SH_STY_MIXED);
            style->changeTextLocation( 25 /* left */,  0 /* top */,
                                       0 /* right */,  0 /* bottom */ );
        } else {
            if ( sm->GetType() == UTL_SerMap::SITES_ONLY)
                style->changeBaseStyle(SH_STY_MIXED);
            else {
                style->setFlags(SH_READ_ONLY | SH_NO_SELECT);
                style->changeBackground(gcm->get_color(RO_COLOR));
            }
        }

    } else if (col != SERMAP_NAME) {
        style->setFlags(SH_READ_ONLY | SH_NO_SELECT);
        style->changeBackground(gcm->get_color(RO_COLOR));
    }

}

/*
 * FUNCTION:    DrawCell
 * PURPOSE:     Draw the icon in the name field.
 */
void PinSiteSerMapPage::DrawCell(int row, int col )
{
    if ( col == SERMAP_NAME )
    {
        Widget wid = GetWidget();
        Display *display = XtDisplay( wid );
        Window window = XtWindow(wid);
        GC gc = GetGC(row, col);
        int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
        SHStyleData stylen;
        GetCellLocation(row, col, left, top, right, bottom);
        GetCellStyleData ( row, col, &stylen );

        XSetForeground ( display, gc, stylen.background ); // clear!
        XFillRectangle ( display, window, gc,
                         left, top, (right-left), (bottom-top));

        SetRowHeight(16, TRUE);
        if (local_sermaps[row]) {
            UTL_SerMap *sm = local_sermaps[row]->GetSerMap();
            if (sm->GetType() == UTL_SerMap::PINS_AND_SITES) {
                if ( sermap_pin_pix != None && window > 0 )
                    XCopyArea( display, sermap_pin_pix, window, gc,
                       0, 0, 16, 16, left, top );  // do icon
            } else {
                if ( sermap_site_pix != None && window > 0 )
                    XCopyArea( display, sermap_site_pix, window, gc,
                       0, 0, 16, 16, left, top );  // do icon
            }
        }
    }
}



char *PinSiteSerMapPage::FetchCellText(int row, int col, Boolean, Boolean )
{
    if ( row < 0 || col < 0 || row >= local_sermaps.get_last()+1 )
        return SHStrDup("");
    std::string text;
    if ( col == SERMAP_NAME )
    { //   sermap name
        if ( local_sermaps[row]->GetObject() )
            text = local_sermaps[row]->GetObject()->get_namm();
        else text = "";
    }
    else if ( col >= SERMAP_SITE1 )
    {
        UTL_SerMap *sm = local_sermaps[row]->GetSerMap();
        SharedMemory::lock shmLock;

        if ( sm && sm->GetType() == UTL_SerMap::SITES_ONLY)
        {
            IntArray *val = const_cast<IntArray *>(sm->GetMapRowSiteValues(col-SERMAP_SITE1));
            text = ConvertIntArrayToString(val);
        }
    }
    return SHStrDup( text.c_str() );
}

void RenameSerMap(const char *oldSerMapName, const char *newSerMapName, graybox_type rename_gbt_type)
{
    if (oldSerMapName && *oldSerMapName && newSerMapName && *newSerMapName)
    {
        SharedMemory::lock shmLock;
        Loadboard *lb = (Loadboard *)(EV_CURTP->GetActiveLoadboard());
        if (lb) {
            UTL_SerMap *sm = lb->GetSerMap(oldSerMapName);
            if (sm) {
                char *oldName = SHStrDup(oldSerMapName);
                char *newName = SHStrDup(newSerMapName);
                int row = 1; // start from testprog
                EV_String updateName = sm->CreateUniqueName("SerializationMap", newName, false);
                sm->SetName(updateName);
                tree_house *th = Explorer->getDataSource();
                if (th) {
                    tree_node *root = th->get_root_node();
                    if (root) {
                        tree_node *lbNode = Explorer->findChild(root, lb->GetName(), row, false);
                        if (lbNode) {
                            tree_node *smNode = Explorer->findChild(lbNode, oldName, row, false);
                            if (smNode) {
                                datablob *smData = new datablob(sm->GetName(), EV_SERMAP, sm);
                                graybox *gb = (graybox *)smNode->get_data();
                                gb->SetObject(smData);
                            }
                        }
                    }
                }
                if ((CurrentEd == RefSerMapFrame) || (CurrentEd == PinSiteSerMapFrame)) {
                    CurrentEd->ExamineObject(NULL);
                } else {
                    datablob *parent_db = new datablob( sm->GetName(), EV_SERMAP, sm);
                    graybox *wrapper = new graybox( rename_gbt_type, parent_db);
                    SiteSerMapFrame->ExamineObject(wrapper);
                }
                delete []newName;
                delete []oldName;
            }
        }
    }
}


Boolean PinSiteSerMapPage::StoreCellText( int row, int col, const char *text, Boolean,
                                   SHUndoEvent* undoEvent )
{
    if (!text) return TRUE;

    SharedMemory::lock shmLock;
    if ( row >= 0 ) {
        bool newRow = ( row >= local_sermaps.get_last()+1 ) ? true : false;
        std::string oldText;
        if (!newRow) {
            UTL_SerMap *sm = local_sermaps[row]->GetSerMap();
            if ( sm )
            {
                if ( col == SERMAP_NAME )
                    oldText = sm->GetName();
                else {
                    const UTL_MapRow *mr = sm->GetMapRow();
                    if (mr) {
                        IntArray *val = const_cast<IntArray *>(sm->GetMapRowSiteValues(col-SERMAP_SITE1));
                        oldText = ConvertIntArrayToString(val);
                    }
                }
                // oldText and text are the same, return
                if (oldText == text)
                    return TRUE;
                else {
                    // we should never use the default ss entry undo for this column.
                    // add the undo event if we're supposed to. InsertUndoEvent
                    // determines if it is necessary and does the right thing
                    InsertUndoEvent(undoEvent, row, col, text, 0);
                    if (col == SERMAP_NAME) {
                        if (*text == '\0') {
                            deletedRow = row;
                            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                                "This operation cannot be undone. OK to delete the selected serialization map from memory?",
                                 deleteSerMapCB, NULL);
                        } else {
                            RenameSerMap(oldText.c_str(), text, (sm->GetType() == UTL_SerMap::SITES_ONLY) ? gbt_site_sermap : gbt_pin_sermap);
                            if (strcmp(text, sm->GetName()) != 0)
                            {
                                EV_String msg;
                                msg.sprintf(" Serialization map %s has been renamed to %s", text, sm->GetName());
                                UpdateStatus(msg.getString());
                            }
                        }
                        RefreshTool();
                    } else  {
                        int size = 0;
                        int *data = ConvertStringToIntArray(text, size);
                        sm->AddMapRowSite(col-SERMAP_SITE1, data, size);
                        free(data);
                    }
                }
            }
        } else { // new row
            if ( text && *text )
            {
                CreateSerMapType = 0;
                EV_String newName;
                if ( CreateSerMap(text, lb, newName) ) // default site based sermap
                {// create it

                    if (strcmp(text, newName.getString()) != 0)
                    {
                        EV_String msg;
                        msg.sprintf(" Serialization map %s has been renamed to %s", text, newName.getString());
                        UpdateStatus(msg.getString());
                    }

                    if ( undoEvent )
                    {
                        // mark it not to be done
                        undoEvent->SetGroupId( -1 );
                    }

                    SharedUndoList.Clear();     // kills undo
                    //UpdateStatus( "Cleared undo list." );
                }
            }
        }
    }
    return TRUE;
}



Boolean PinSiteSerMapPage::CCPOk()
{
    int tr = 0, tc = 0, fr = 0, fc = 0;
    if ( SelectedCells( fr, fc, tr, tc ) )
    {
        if ( fc <= SERMAP_NAME || tc <= SERMAP_NAME )
        {
            return False;
        }
    }
    else if ( EntryCell( fr, fc ) )
    {
        if ( fc <= SERMAP_NAME )
        {
            return False;
        }
    }
    else
    {
        return False; // nothing selected and no entry cell
    }
    return True;
}

void PinSiteSerMapPage::EntryCellChange(int row, int col ) // 7-15-02 VG
{
    CurrentEd = (SheetEditor *)PinSiteSerMapFrame;
    if ( row < local_sermaps.get_last()+1 && col == SERMAP_NAME )
    {
        const char *name = NULL;
        graybox_type type;
        SharedMemory::lock shmLock;  // get semaphore

        if ( local_sermaps[row]->GetObject() ) {
            name = local_sermaps[row]->GetObject()->get_namm();
            type = local_sermaps[row]->GetType();
        }
        if ( name && *name) {
	        set_the_active_object ( type, TR_FindSymbol(name, EV_SERMAP), name );
            // update tree browser
            int row = 1;
            tree_house *th = Explorer->getDataSource();
            if (th) {
                tree_node *root = th->get_root_node();
                if (root) {
                    tree_node *lbNode = Explorer->findChild(root, lb->GetName(), row, false);
                    if (lbNode) {
                        tree_node *smNode = Explorer->findChild(lbNode, name, row, false);
                        //Explorer->Unselect();
                        //Explorer->SelectCells(row, 0, row, 0);
                    }
                }
            }
        }

        else set_the_active_object ( gbt_none, NULL, NULL );
    } else if ( col == SERMAP_NAME) {
        set_the_active_object( gbt_none, NULL, NULL );
    }
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();
}

Boolean PinSiteSerMapPage::MouseEvent( int row, int col, XEvent *event )
{
    switch ( event->type )
    {

        case ButtonPress:

            if ( event->xbutton.button == 1 )
            {
                if ( col == SERMAP_NAME )
                {
                    int left = 0, top = 0, right = 0, bottom = 0;
                    GetCellLocation( row, col, left, top, right, bottom );

                    // make sure that we are in the graphics region
                    if ( event->xbutton.x < left || event->xbutton.x > left + 25 )
                    {
                        return True;
                    }
                    if ( event->xbutton.time <=
                         (lastClick + XtGetMultiClickTime(XtDisplay(mainWindow))) )
                    {

                        // find out if we clicked in the same cell before (we only
                        // get this call if it was a mixed cell) we do the double
                        // click spawn
                        if ( clickRow == row && clickCol == col )
                        {
                            SharedMemory::lock shmLock;  // get semaphore

                            // we truely have a double click so get the name and
                            // send it to the browser...
                            char *target_name = FetchCellText( row, col, False, False );
                            if ( target_name )
                            {
                                ChangeEntryCell( row, col ); // doesn't always get done
                                Explorer->SetBrowserToChild( target_name, lb->GetName() );
                                delete [] target_name;
                            }
                        }
                        lastClick = 0; // prevent a triple click!
                        clickRow = -1;
                        clickCol = -1;
                    }
                    else
                    {
                        lastClick = event->xbutton.time;
                        clickRow = row;
                        clickCol = col;
                    }
                }
            }
            break;
        default:
            break;
    }

    return True;
}

void PinSiteSerMapPage::ExamineObject (void * )
{
    int count = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    local_sermaps.remove_all_pointers();
    {
        SharedMemory::lock shmLock;
        lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
        int numObjects = lb->NumOfSerMaps();
        for ( int ii=0; ii< numObjects; ii++ )
        {
            UTL_SerMap *obj = lb->GetSerMap(ii);
            if (obj->GetType() != UTL_SerMap::REFERENCE) {
                const char *name = obj->GetName();
                datablob *parent_data = new datablob (lb->GetName(), EV_LOADBOARD, (void *)lb);
                datablob *internal_data = new datablob ( name, (int) EV_SERMAP, (void*)obj );
                graybox *self = new graybox( gbt_adapter, parent_data, gbt_sermap, internal_data);
                local_sermaps.add_pointer_address(self);
            }
        }
    }
    resync_size();
    UpdateColumnWidths( False, False );
    RedrawAll();
}


int PinSiteSerMapPage::numSites() {
    SharedMemory::lock shmLock;
    Loadboard *lb = (Loadboard *)(EV_CURTP->GetActiveLoadboard());
    if (lb)
        return (lb->GetMaxSite());
    return 1;
}
/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void PinSiteSerMapPage::UpdateColumnWidths( Boolean suppressRedraw,
                                     Boolean overrideUser )
{
    // this sheet changes its size, often.
    int num_sites = numSites();
    int minWidths[num_sites + 1];
    Dimension width = 10;
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );
    minWidths[SERMAP_NAME] = (int)(width * .3);
    for (int i = 0; i < num_sites; i++ ) {
        minWidths[SERMAP_SITE1 + i] = (int)(width * 0.6/ num_sites);
    }
    //SetColMinWidth( 6, false, SERMAP_SITE1, SERMAP_SITE1 + num_sites, suppressRedraw, overrideUser );
    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );
}

void PinSiteSerMapPage::resync_size()
{
    int obj_rows = local_sermaps.total_pointer_address();

    obj_rows++; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    int cols = NCols();
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( obj_rows != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( obj_rows > ss_rows )
        {
            InsertRows( obj_rows - ss_rows, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > obj_rows )
        {

            if ( obj_rows != 0 )
            {
                DeleteRows( ss_rows - obj_rows, 0, False ); // remove them from row 0?
            }
        }
    }

    Loadboard *lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
    int num_sites = lb->GetMaxSite();

    if ( cols > num_sites + SERMAP_SITE1 )
    {
        DeleteCols( cols - (num_sites + SERMAP_SITE1), num_sites + SERMAP_SITE1,
                    False );
        ScrollHorizontally(0);
    }
    else if ( cols < num_sites + SERMAP_SITE1 )
    {
        InsertCols( (num_sites + SERMAP_SITE1) - cols, cols, False );
        SetColHeadings((const char **)SiteSerMap_Headings);
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }
}

void PinSiteSerMapPage::PostBGMenu(int row, int col, XEvent *event )
{
    int menu_to_use = -1;
    if ( col < 0 )
    {
        menu_to_use = 0;
        int fr = 0, fc = 0, tr = 0, tc = 0;
        if ( !SelectedCells( fr, fc, tr, tc) )
        {
            SelectRows( row, row );
        }
    }
    else if ( col == SERMAP_NAME )
    {
        menu_to_use = 1;
    }
    else
    {
        if (row < local_sermaps.total_pointer_address())
            menu_to_use = 2;
    }
    if ( menu_to_use >= 0 )
    {
        SharedMemory::lock shmLock;
        switch(menu_to_use)
        {
            case 0:
                setupRowMenu(row, col);
                break;
            case 1:
                setupNameMenu(row, col);
                break;
            case 2:
                setupSiteMenu(row, col);
                break;
        }

        // ok, now display the menu....
        m_menu_control-> popup_menu ( menu_to_use, (XButtonPressedEvent*)event );
    }
    /*
    else
    {
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
        return;
    }
    */
}

evm_multimenu * PinSiteSerMapPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "PinSiteSerMapRowMenu", (XtCallbackProc)do_row_menu );
    menu_control->add_menu( 1, "PinSiteSerMapNameMenu", (XtCallbackProc)do_name_menu );
    menu_control->add_menu( 2, "PinSiteSerMapSiteMenu", (XtCallbackProc)do_site_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // delete map
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // copy map
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // paste map

    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // examine
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // create site-based map
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // create pin-based map
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // change map type
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // delete map
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Copy map
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Paste map

    menu_control->add_menu_entry( 2, XmTITLE  );
    menu_control->add_menu_entry( 2, XmSEPARATOR );
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // Cut maprow site
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // Copy maprow site
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // Paste maprow site

    return menu_control;
}

void PinSiteSerMapPage::setupRowMenu(int ss_row, int ss_col)
{
    int menu = 0;
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep

    m_menu_control->enable_menu_entry(menu,2); // Delete
    m_menu_control->enable_menu_entry(menu,3); // Copy
    if (!UTL_SerMapClipboard::IsEmpty())
        m_menu_control->enable_menu_entry(menu,4); // paste
    else
        m_menu_control->disable_menu_entry(menu, 4);

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    int objRows = local_sermaps.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->disable_menu_entry(menu, 2);
        m_menu_control->disable_menu_entry(menu, 3);
    }
}


void PinSiteSerMapPage::setupNameMenu(int ss_row, int ss_col)
{
    int menu = 1;
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,2); // Examine
    m_menu_control->enable_menu_entry(menu,3); // Sep
    m_menu_control->disable_menu_entry(menu,4); // Create Site
    m_menu_control->disable_menu_entry(menu,5); // Create Pin
    m_menu_control->enable_menu_entry(menu,6); // Sep
    m_menu_control->enable_menu_entry(menu,7); // Change Type
    m_menu_control->enable_menu_entry(menu,8); // sep
    m_menu_control->enable_menu_entry(menu,9); // delete map
    m_menu_control->enable_menu_entry(menu,10); // Copy
    if (!UTL_SerMapClipboard::IsEmpty())
        m_menu_control->enable_menu_entry(menu,11); // paste
    else
        m_menu_control->disable_menu_entry(menu, 11);

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    int objRows = local_sermaps.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->enable_menu_entry(menu, 4);
        m_menu_control->enable_menu_entry(menu, 5);
        m_menu_control->disable_menu_entry(menu,2); // Examine
        m_menu_control->disable_menu_entry(menu,7); // Change Type
        m_menu_control->disable_menu_entry(menu,9); // delete map
        m_menu_control->disable_menu_entry(menu,10); // Copy
    }
}



void PinSiteSerMapPage::setupSiteMenu(int ss_row, int ss_col)
{
    int menu = 2;
    unsigned long length = 0;

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep

    m_menu_control->enable_menu_entry(menu,2); // Cut
    m_menu_control->enable_menu_entry(menu,3); // Copy
    m_menu_control->enable_menu_entry(menu,4); // paste
    int objRows = local_sermaps.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->disable_menu_entry(menu, 2);
        m_menu_control->disable_menu_entry(menu, 3);
        m_menu_control->disable_menu_entry(menu, 4);
    }
    if (XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING",  &length)
         != ClipboardSuccess || length == 0)
        m_menu_control->disable_menu_entry(menu,4); // paste
}


void PinSiteSerMapPage::do_row_menu ( Widget w, XtPointer client_data, XtPointer )
{
    PinSiteSerMapPage *page = ( PinSiteSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *) PinSiteSerMapFrame;
    int ii, fr = -1, fc = -1, tr = 0, tc = 0, oldType = 0;
    char *name = NULL;
    // this menu MUST have row selection! Otherwise it couldn't be a row operation menu!
    if ( SH_ROW_SELECTION != page->HasSelection() )
    {
        return;
    }

    if (! page->SelectedCells( fr, fc, tr, tc) )
    {
        page->EntryCell ( fr, fc );
        tr = fr;
        tc = fc;
    }

    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    Loadboard *curlb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
    if (!curlb) return;

    SharedMemory::lock shmLock;

    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // delete
            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected serialization map from memory?",
                               deleteSerMapCB, NULL);
            break;
        case 3: // deep copy map
            if (fr >= 0) {
                UTL_SerMapClipboard::Clear();
                for ( ii = fr; ii <= tr; ii++ ) {
                    name = page->FetchCellText( ii, fc, False, False );
                    UTL_SerMap *srcSM = curlb->GetSerMap(name);
                    if(srcSM)
                        UTL_SerMapClipboard::Copy(srcSM);
                }
            }
            break;
        case 4: // deep paste map
            if (!UTL_SerMapClipboard::IsEmpty()) {
                UTL_SerMapClipboard::Paste(curlb, fr);
                RefreshTool();
            }
            break;
        default:
            break;
    }
}

extern void New_cb(Widget w, XtPointer client_data, XtPointer );

void PinSiteSerMapPage::do_name_menu ( Widget w, XtPointer client_data, XtPointer )
{
    PinSiteSerMapPage *page = ( PinSiteSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *) PinSiteSerMapFrame;
    int ii, fr = -1, fc = -1, tr = 0, tc = 0, oldType = 0;
    char *name = NULL;
    if (! page->SelectedCells( fr, fc, tr, tc) )
    {
        page->EntryCell ( fr, fc );
        tr = fr;
        tc = fc;
    }

    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    Loadboard *curlb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
    if (!curlb) return;

    SharedMemory::lock shmLock;
    switch ( item_no )
    {
        case 2: /* Examine */
            // detemine what is selected
            name = page->FetchCellText( fr, fc, False, False );
            Explorer->SetBrowserToChild(name, curlb->GetName());
            break;
        case 4 : // create site_based map
            CreateSerMapType = 0;
            New_cb(NULL, (XtPointer)(SERMAP_OBJ_TYPE), NULL);

            break;
        case 5 : // create pin based map
            CreateSerMapType = 1;
            New_cb(NULL, (XtPointer)(SERMAP_OBJ_TYPE), NULL);
            break;
        case 7:  // Toggle to change map type
            {
                name = page->FetchCellText(fr, fc, False, False);
                UTL_SerMap *srcSM = curlb->GetSerMap(name);
                if (srcSM) {
                    UTL_SerMap::SerMapType type = srcSM->GetType();
                    set_the_active_object ( (type == UTL_SerMap::SITES_ONLY) ? gbt_site_sermap : gbt_pin_sermap, TR_FindSymbol(name, EV_SERMAP), name );
                    if (!srcSM->IsEmpty())
                    {
                        const char *typeStr = (type == UTL_SerMap::PINS_AND_SITES) ? "SITES_ONLY" : "PINS_AND_SITES";
                        char msg[1024];
                        sprintf(msg, "New serialization map type: %s\n\n Changing serialization map type cannot be undone,  OK to change the serialization map type?", typeStr);
                        EV_MessageBox(mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning", msg, ChangeSerMapTypeOK_cb, NULL);
                    } else {
                        ChangeSerMapTypeOK_cb(NULL, NULL, NULL);
                    }
                }
            }
            break;
        case 9: // delete
            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected serialization map from memory?",
                               deleteSerMapCB, NULL);
            break;
        case 10: // deep copy map
            if (fr >= 0) {
                UTL_SerMapClipboard::Clear();
                for ( ii = fr; ii <= tr; ii++ ) {
                    name = page->FetchCellText( ii, fc, False, False );
                    UTL_SerMap *srcSM = curlb->GetSerMap(name);
                    if(srcSM)
                        UTL_SerMapClipboard::Copy(srcSM);
                }
            }
            break;
        case 11: // deep paste map
            if (!UTL_SerMapClipboard::IsEmpty()) {
                UTL_SerMapClipboard::Paste(curlb, fr);
                RefreshTool();
            }
            break;
    }


}

void PinSiteSerMapPage::do_site_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PinSiteSerMapPage *page = ( PinSiteSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *)PinSiteSerMapFrame;
    switch ( item_no )
    {
        case 2 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 3 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 4 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


/*************************************************************************************
**************************************************************************************
  RefSerMapPage
**************************************************************************************
*************************************************************************************/

const char *RefSerMap_Headings[] = {
    "Serialization Map Reference",
    "Serialization Map",
};

RefSerMapPage::RefSerMapPage ( Arg args[], Cardinal ac, Widget sheet, Widget eform,
                         const char * EditorName )
: SheetEditor( args, ac, sheet, eform, EditorName, RefSerMap_Headings, 1,
               sizeof(RefSerMap_Headings)/sizeof(char*) ), local_refSerMaps (), lb(NULL)
{
    SetUndoList(&SharedUndoList);
    SetExpressionDisplay((int)ev_ShowValue);
}

RefSerMapPage::~RefSerMapPage() // destructor, dump data, pointers you've allocated
{
    local_refSerMaps.remove_all_pointers();
    if ( m_menu_control ) delete m_menu_control;
    m_menu_control = NULL;
}

void RefSerMapPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    int obj_rows = local_refSerMaps.total_pointer_address();
    style->baseStyle = SH_STY_PLAIN;

    if (row < obj_rows)
    {
        SharedMemory::lock shmLock;
        UTL_SerMap *sm = local_refSerMaps[row]->GetSerMap();
        if ( sm && sm->GetType() == UTL_SerMap::REFERENCE)
            style->changeBaseStyle(SH_STY_MIXED);
    } else if (col != REFSERMAP_NAME) {
        style->setFlags(SH_READ_ONLY | SH_NO_SELECT);
        style->changeBackground(gcm->get_color(RO_COLOR));
    }

}

char *RefSerMapPage::FetchCellText(int row, int col, Boolean, Boolean )
{
    if ( row < 0 || col < 0 || row >= local_refSerMaps.get_last()+1 )
        return SHStrDup("");
    const char *names = NULL;
    if ( col == REFSERMAP_NAME )
    { //   name
        if ( local_refSerMaps[row]->GetObject() )
            names = local_refSerMaps[row]->GetObject()->get_namm();
        else names = "";
    }
    else if ( col == SM_NAME )
    {
        UTL_SerMap *s1 = local_refSerMaps[row]->GetSerMap();
        if ( s1 )
        {
            SharedMemory::lock shmLock;
            names = s1->GetReferenceStr((ev_ExprDisplayMode)GetExpressionDisplay());
        }
    }
    return SHStrDup( names );
}



Boolean RefSerMapPage::StoreCellText( int row, int col, const char *text, Boolean,
                                   SHUndoEvent* undoEvent )
{
    if (!text) return TRUE;
    if ( row >= 0 ) {
        SharedMemory::lock shmLock;
        bool newRow = ( row >= local_refSerMaps.get_last()+1 ) ? true : false;
        const char *oldText = NULL;
        if (!newRow) {
            UTL_SerMap *sm = local_refSerMaps[row]->GetSerMap();
            if ( sm )
            {
                if ( col == SERMAP_NAME )
                    oldText = sm->GetName();
                else
                    oldText = sm->GetReferenceValue();
                // oldText and text are the same, return
                if ( oldText && *oldText && (strcmp( text, oldText) == 0) )
                    return TRUE;
                else {
                    // we should never use the default ss entry undo for this column.
                    // add the undo event if we're supposed to. InsertUndoEvent
                    // determines if it is necessary and does the right thing
                    InsertUndoEvent(undoEvent, row, col, text, 0);
                    if (col == REFSERMAP_NAME)  // if change sermap name
                    {
                        if (*text)
                        {
                            RenameSerMap(oldText, text, gbt_sermap);
                            if (strcmp(text, sm->GetName()) != 0)
                            {
                                EV_String msg;
                                msg.sprintf("Serialization map reference %s has been renamed to %s", text, sm->GetName());
                                UpdateStatus(msg.getString());
                            }
                        } else {
                            deletedRow = row;
                            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                                           "This operation cannot be undone. OK to delete the selected setup rows from memory?",
                                           deleteSerMapCB, NULL );
                        }
                        RefreshTool();
                    } else  { // check if the smname that sermapref i referred to does exist
                        // determine is it is a sermap name, then make it EXPR_STRING
                        Loadboard *lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
                        if (lb && lb->GetSerMap(text))
                        {
                            EV_String newText;
                            newText.concatSprintf("\'%s\'", text);
                            sm->SetReferenceExpr(newText.getString());
                        } else { // leave the expr alone
                            sm->SetReferenceExpr(text);
                        }
                    }
                }
            }
        } else { // new row
            if ( text && *text )
            {
                CreateSerMapType = 2;
                EV_String newName;
                if ( CreateSerMap(text, lb, newName) ) // refsermap
                {// create it
                    if (strcmp(text, newName.getString()) != 0)
                    {
                        EV_String msg;
                        msg.sprintf("Serialization map reference %s has been renamed to %s", text, newName.getString());
                        UpdateStatus(msg.getString());
                    }

                    if ( undoEvent )
                    {
                        // mark it not to be done
                        undoEvent->SetGroupId( -1 );
                    }

                    SharedUndoList.Clear();     // kills undo
                    //UpdateStatus( "Cleared undo list." );
                }
                //RefreshTool();
            }
        }
    }
    return TRUE;
}

Boolean RefSerMapPage::CCPOk()
{
    return True;
}

void RefSerMapPage::EntryCellChange(int row, int col ) // 7-15-02 VG
{
    CurrentEd = (SheetEditor *)RefSerMapFrame;
    if ( row < local_refSerMaps.get_last()+1 && col == REFSERMAP_NAME )
    {
        const char *name = NULL;
        SharedMemory::lock shmLock;  // get semaphore

        if ( local_refSerMaps[row]->GetObject() )
            name = local_refSerMaps[row]->GetObject()->get_namm();
        if ( name && *name) {
            set_the_active_object ( gbt_sermap, TR_FindSymbol(name, EV_SERMAP), name );
            // update tree browser
            int row = 1;
            tree_house *th = Explorer->getDataSource();
            if (th) {
                tree_node *root = th->get_root_node();
                if (root) {
                    tree_node *lbNode = Explorer->findChild(root, lb->GetName(), row, false);
                    if (lbNode) {
                        tree_node *smNode = Explorer->findChild(lbNode, name, row, false);
                    }
                }
            }
        }
        else set_the_active_object ( gbt_none, NULL, NULL );
    } else if ( col == REFSERMAP_NAME) {
        set_the_active_object( gbt_none, NULL, NULL );
    }
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();

}

void RefSerMapPage::ExamineObject (void * )
{
    int count = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    local_refSerMaps.remove_all_pointers();
    {
        SharedMemory::lock shmLock;
        lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
        if (lb) {
            int numObjects = lb->NumOfSerMaps();
            for ( int ii=0; ii< numObjects; ii++ )
            {
                UTL_SerMap *obj = lb->GetSerMap(ii);
                if (obj->GetType() == UTL_SerMap::REFERENCE) {
                    const char *name = obj->GetName();
                    datablob *parent_data = new datablob (lb->GetName(), EV_LOADBOARD, (void *)lb);
                    datablob *internal_data = new datablob ( name, (int) EV_SERMAP, (void*)obj );
                    graybox *self = new graybox( gbt_adapter, parent_data, gbt_sermap, internal_data);
                    local_refSerMaps.add_pointer_address(self);
                }
            }
        }
    }
    resync_size();
    UpdateColumnWidths( False, False );
    RedrawAll();

}

/*
 * FUNCTION:    DrawCell
 * PURPOSE:     Draw the icon in the name field.
 */
void RefSerMapPage::DrawCell(int row, int col )
{
    if ( col == REFSERMAP_NAME )
    {
        Widget wid = GetWidget();
        Display *display = XtDisplay( wid );
        Window window = XtWindow(wid);
        GC gc = GetGC(row, col);
        int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
        SHStyleData stylen;
        GetCellLocation(row, col, left, top, right, bottom);
        GetCellStyleData ( row, col, &stylen );

        XSetForeground ( display, gc, stylen.background ); // clear!
        XFillRectangle ( display, window, gc,
                         left, top, (right-left), (bottom-top));

        if ( sermap_pix != None && window > 0 )
            XCopyArea( display, sermap_pix, window, gc,
                       0, 0, 16, 16, left, top );  // do icon
    }
}


Boolean RefSerMapPage::MouseEvent( int row, int col, XEvent *event )
{
    switch ( event->type )
    {

        case ButtonPress:

            if ( event->xbutton.button == 1 )
            {
                if ( col == REFSERMAP_NAME )
                {
                    int left = 0, top = 0, right = 0, bottom = 0;
                    GetCellLocation( row, col, left, top, right, bottom );

                    // make sure that we are in the graphics region
                    if ( event->xbutton.x < left || event->xbutton.x > left + 25 )
                    {
                        return True;
                    }
                    if ( event->xbutton.time <=
                         (lastClick + XtGetMultiClickTime(XtDisplay(mainWindow))) )
                    {

                        // find out if we clicked in the same cell before (we only
                        // get this call if it was a mixed cell) we do the double
                        // click spawn
                        if ( clickRow == row && clickCol == col )
                        {

                            // we truely have a double click so get the name and
                            // send it to the browser...
                            char *target_name = FetchCellText( row, col, False, False );
                            if ( target_name )
                            {
                                ChangeEntryCell( row, col ); // doesn't always get done
                                Explorer->SetBrowserToChild( target_name, lb->GetName() );
                                delete [] target_name;
                            }
                        }
                        lastClick = 0; // prevent a triple click!
                        clickRow = -1;
                        clickCol = -1;
                    }
                    else
                    {
                        lastClick = event->xbutton.time;
                        clickRow = row;
                        clickCol = col;
                    }
                }
            }
            break;
        default:
            break;
    }

    return True;
}


/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void RefSerMapPage::UpdateColumnWidths( Boolean suppressRedraw,
                                     Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[2];
    Dimension width = 10;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[REFSERMAP_NAME]      = (int)(width * .3); // "RefName",
    minWidths[SM_NAME]         = (int)(width * .64); // "Name"

    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );
}

void RefSerMapPage::resync_size()
{
    int objects = local_refSerMaps.total_pointer_address();

    objects++; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects )
        {

            if ( objects != 0 )
            {
                DeleteRows( ss_rows - objects, 0, False ); // remove them from row 0?
            }
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

}

void RefSerMapPage::PostBGMenu(int row, int col, XEvent *event )
{
    if ( m_menu_control != NULL)
    {
        int menu_to_use = -1;
        if ( col < 0 )
        {
            menu_to_use = 0;
            int fr = 0, fc = 0, tr = 0, tc = 0;
            col = 0;
            if ( !SelectedCells( fr, fc, tr, tc) )
            {
                SelectRows( row, row );
            }
        }
        else if ( col == REFSERMAP_NAME )
        {
            menu_to_use = 1;
        }
        else
        {
            menu_to_use = 2;
        }
        if ( menu_to_use >= 0 )
        {
            SharedMemory::lock shmLock;
            switch(menu_to_use)
            {
                case 0:
                    setupRowMenu(row, col);
                    break;
                case 1:
                    setupNameMenu(row, col);
                    break;
                case 2:
                    break;
            }

            // ok, now display the menu....
            m_menu_control-> popup_menu ( menu_to_use, (XButtonPressedEvent*)event );
        }
    }
}

evm_multimenu * RefSerMapPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( 0, "RefSerMapRowMenu", (XtCallbackProc)do_row_menu );
    menu_control->add_menu( 1, "RefSerMapNameMenu", (XtCallbackProc)do_name_menu );
    menu_control->add_menu( 2, "RefSerMapNameExprMenu", (XtCallbackProc)do_refexpr_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );  // row operation
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // delete Ref
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // copy Ref
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // paste Ref

    menu_control->add_menu_entry( 1, XmTITLE  );     // reference menu
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // paste

    menu_control->add_menu_entry( 2, XmTITLE  );     // reference expr menu
    menu_control->add_menu_entry( 2, XmSEPARATOR );
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // find
    menu_control->add_menu_entry( 2, XmSEPARATOR );  //
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // cut
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // paste

    return menu_control;
}


void RefSerMapPage::setupRowMenu(int ss_row, int ss_col)
{
    int menu = 0;
    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }

    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,2); // Delete
    m_menu_control->enable_menu_entry(menu,3); // Copy
    if (!UTL_SerMapClipboard::IsEmpty(false))
        m_menu_control->enable_menu_entry(menu,4); // paste
    else
        m_menu_control->disable_menu_entry(menu,4);

    int objRows = local_refSerMaps.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->disable_menu_entry(menu,2);
        m_menu_control->disable_menu_entry(menu,3);
    }
}


void RefSerMapPage::setupNameMenu(int ss_row, int ss_col)
{
    int menu = 1;
    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,2); // copy
    unsigned long length = 0;
    if (XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING",  &length)
         != ClipboardSuccess || length == 0)
        m_menu_control->disable_menu_entry(menu,3); // paste
    else
        m_menu_control->enable_menu_entry(menu,3);

    int objRows = local_refSerMaps.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->disable_menu_entry(menu, 2);
    }
}

void RefSerMapPage::do_row_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    RefSerMapPage *page = ( RefSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *) RefSerMapFrame;
    // this menu MUST have row selection! Otherwise it couldn't be a row operation menu!
    if ( SH_ROW_SELECTION != page->HasSelection() )
    {
        return;
    }
    int ii, fr = -1, fc = -1, tr = 0, tc = 0, oldType = 0;
    char *name = NULL;
    if (! page->SelectedCells( fr, fc, tr, tc) )
    {
        page->EntryCell ( fr, fc );
        tr = fr;
        tc = fc;
    }

    SharedMemory::lock shmLock;
    Loadboard *curlb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
    if (!curlb) return;
    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // delete
            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                           "This operation cannot be undone. OK to delete the selected setup rows from memory?",
                           deleteSerMapCB, NULL );
            break;
        case 3 :  // deep copy
            if (fr >= 0) {
                UTL_SerMapClipboard::Clear();
                for ( ii = fr; ii <= tr; ii++ ) {
                    name = page->FetchCellText( ii, fc, False, False );
                    UTL_SerMap *srcSM = curlb->GetSerMap(name);
                    if (srcSM)
                        UTL_SerMapClipboard::Copy(srcSM);
                }
            }
            break;
        case 4: // deep paste map
            if (!UTL_SerMapClipboard::IsEmpty(false)) {
                UTL_SerMapClipboard::Paste(curlb, fr);
                RefreshTool();
            }
            break;
        default:
            break;
    }
}


void RefSerMapPage::do_name_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    RefSerMapPage *page = ( RefSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *) RefSerMapFrame;
    switch ( item_no )
    {
        case 2 :  // Copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 3:   // paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}

extern void spawnSerMapFinder(Widget widget, XtPointer data, XtPointer call );

void RefSerMapPage::do_refexpr_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no  = reinterpret_cast<std::intptr_t>(client_data);
    RefSerMapPage *page = (RefSerMapPage *) evm_get_info_pointer(w);
    CurrentEd = (SheetEditor *) RefSerMapFrame;
    if ( page == NULL ) return;

    switch ( item_no )
    {
        case 2 : // find...
            spawnSerMapFinder(w, client_data, 0);
            break;
        case 4 : // cut
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 5 : // copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 6 : // paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}

/*************************************************************************************
**************************************************************************************/

SiteSerMapPage::SiteSerMapPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ) // constructor

 : SheetEditor( args, ac, sheet, eform, EditorName, SiteSerMap_Headings, 1, SERMAP_SITE1 ),
    lb(NULL),
    lastClick(0),
    clickRow(-1),
    clickCol(-1)
{

    SetUndoList(&SharedUndoList);
    SetScrollCol(SITE_SM_NAME+1);

}


SiteSerMapPage::~SiteSerMapPage()  // destructor, dump data, pointers you've allocated
{
    siteSerMap.Zap();
    if ( m_menu_control ) delete m_menu_control;
    m_menu_control = NULL;

}


char *SiteSerMapPage::FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp)
{
    std::string text;
    if (row < 0 || col < 0) {
        return SHStrDup(NULL);
    }

    UTL_SerMap *sm = siteSerMap.GetSerMap();
    if ( sm )
    {
        if ( row == 0 )
        {
            SharedMemory::lock shmLock;  // get semaphore
            if ( col == SITE_SM_NAME )
                text = sm->GetName();
            else if ( col >= SITE_SM_SITE1 )
            {
                const UTL_MapRow *mr = sm->GetMapRow();
                if (mr) {
                    IntArray *val = const_cast<IntArray *>(sm->GetMapRowSiteValues(col-SITE_SM_SITE1));
                    text = ConvertIntArrayToString(val);
                }
            }
        }
    }
    return SHStrDup( text.c_str() );
}


void SiteSerMapPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    int obj_rows = 1;
    style->baseStyle = SH_STY_PLAIN;

    if (row < obj_rows)
    {
        style->changeBaseStyle(SH_STY_MIXED);
    } else {
        style->setFlags(SH_READ_ONLY | SH_NO_SELECT);
        style->changeBackground(gcm->get_color(RO_COLOR));
    }

}

/*
 * FUNCTION:    DrawCell
 * PURPOSE:     Draw the icon in the name field.
 */
void SiteSerMapPage::DrawCell(int row, int col )
{
    if ( col == SITE_SM_NAME )
    {
        Widget wid = GetWidget();
        Display *display = XtDisplay( wid );
        Window window = XtWindow(wid);
        GC gc = GetGC(row, col);
        int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
        SHStyleData stylen;
        GetCellLocation(row, col, left, top, right, bottom);
        GetCellStyleData ( row, col, &stylen );

        XSetForeground ( display, gc, stylen.background ); // clear!
        XFillRectangle ( display, window, gc,
                         left, top, (right-left), (bottom-top));

        if ( sermap_site_pix != None && window > 0 )
            XCopyArea( display, sermap_site_pix, window, gc,
                       0, 0, 16, 16, left, top );  // do icon
    }
}


Boolean SiteSerMapPage::StoreCellText( int row, int col, const char *text, Boolean,
                                   SHUndoEvent* undoEvent )
{
    if ( row == 0 ) {
        SharedMemory::lock shmLock;
        UTL_SerMap *sm = siteSerMap.GetSerMap();
        std::string oldText;
        if (sm && text )
        {
            if ( col == SITE_SM_NAME )
                oldText = sm->GetName();
            else {
                const UTL_MapRow *mr = sm->GetMapRow();
                if (mr) {
                    IntArray *val = const_cast<IntArray *>(sm->GetMapRowSiteValues(col-SERMAP_SITE1));
                    oldText = ConvertIntArrayToString(val);
                }
            }
            // oldText and text are the same, return
            if (oldText == text)
                return TRUE;
            else {

                // we should never use the default ss entry undo for this column.
                // add the undo event if we're supposed to. InsertUndoEvent
                // determines if it is necessary and does the right thing
                InsertUndoEvent(undoEvent, row, col, text, 0);
                if (col == SITE_SM_NAME)  // if change sermap name
                {
                    if (*text) {
                        RenameSerMap(oldText.c_str(), text, gbt_site_sermap);
                        if (strcmp(text, sm->GetName()) != 0)
                        {
                            EV_String msg;
                            msg.concatSprintf("Serialization map %s has been renamed to %s", text, sm->GetName());
                            UpdateStatus(msg.getString());
                        }
                    }
                    RefreshTool();
                } else {
                    int size = 0;
                    int *data = ConvertStringToIntArray(text, size);
                    sm->AddMapRowSite(col-SITE_SM_SITE1, data, size);
                    free(data);
                }
            }
        }
    }
    return TRUE;

}


void SiteSerMapPage::PostBGMenu(int row, int col, XEvent *event)
{
    int menu_to_use = -1;
    if ( col == SITE_SM_NAME )
    {
        menu_to_use = 0;
    }
    else if (col >= SITE_SM_SITE1)
    {
        menu_to_use = 1;
    }
    if ( menu_to_use >= 0 )
    {
        // ok, now display the menu....
        m_menu_control-> popup_menu ( menu_to_use, (XButtonPressedEvent*)event );
    }
}


void SiteSerMapPage::EntryCellChange(int row, int col )
{
    CurrentEd = (SheetEditor *)SiteSerMapFrame;
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();

}


void SiteSerMapPage::ExamineObject(void * object)
{
    lb = (Loadboard *)(EV_CURTP->GetActiveLoadboard());
    if (!lb)  return;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    graybox *inobj = (graybox*)object;

    if ( inobj )
    { // unpack sent graybox
        siteSerMap.copy ( inobj );
        set_the_active_object( gbt_site_sermap, inobj->GetObjectPointer(), inobj->get_namm() );  // probe , set on row selection...
    }
    else
    {
        siteSerMap.Zap();
        set_the_active_object( gbt_none, NULL, NULL );
    }

    resync_size();
    UpdateColumnWidths( False, False );
    RedrawAll();

}


evm_multimenu *SiteSerMapPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 3 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "SiteSerMapNameMenu", (XtCallbackProc)do_name_menu );
    menu_control->add_menu( 1, "SiteSerMapSiteMenu", (XtCallbackProc)do_site_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // copy

    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Cut maprow site
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Copy map site`
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Paste map site

    return menu_control;
}


void SiteSerMapPage::do_name_menu ( Widget w, XtPointer client_data, XtPointer )
{
    SiteSerMapPage *page = ( SiteSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *) SiteSerMapFrame;
    int ss_row = -1, ss_col = -1, tr = 0, tc = 0;
    char *name = NULL;

    if (! page->SelectedCells( ss_row, ss_col, tr, tc) )
        page->EntryCell ( ss_row, ss_col );

    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    switch ( item_no )
    {
        case 2: // deep copy map
            SharedMemory::lock shmLock;
            UTL_SerMapClipboard::Clear();
            UTL_SerMap *srcSM = page->GetSerMap();
            if(srcSM)
                UTL_SerMapClipboard::Copy(srcSM);
            break;
    }

}

void SiteSerMapPage::do_site_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    SiteSerMapPage *page = ( SiteSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *) SiteSerMapFrame;
    switch ( item_no )
    {
        case 2 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 3 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 4 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


void SiteSerMapPage::resync_size()
{
    int obj_rows = 1;
    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    int cols = NCols();
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( obj_rows != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( obj_rows > ss_rows )
        {
            InsertRows( obj_rows - ss_rows, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > obj_rows )
        {

            if ( obj_rows != 0 )
            {
                DeleteRows( ss_rows - obj_rows, 0, False ); // remove them from row 0?
            }
        }
    }

    int num_sites = lb->GetMaxSite();

    if ( cols > num_sites + SITE_SM_SITE1 )
    {
        DeleteCols( cols - (num_sites + SITE_SM_SITE1), num_sites + SITE_SM_SITE1,
                    False );
        ScrollHorizontally(0);
    }
    else if ( cols < num_sites + SITE_SM_SITE1 )
    {
        InsertCols( (num_sites + SITE_SM_SITE1) - cols, cols, False );
        SetColHeadings((const char **)SiteSerMap_Headings);
    }
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }
}



void SiteSerMapPage::UpdateColumnWidths( Boolean suppressRedraw, Boolean overrideUser )
{
    // this sheet changes its size, often.
    int num_sites = numSites();
    int minWidths[num_sites + 1];
    Dimension width = 10;
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );
    minWidths[SITE_SM_NAME] = (int)(width * .3);
    for (int i = 0; i < num_sites; i++ ) {
        minWidths[SITE_SM_SITE1 + i] = (int)(width * 0.6/ num_sites);
    }
    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );

}


Boolean SiteSerMapPage::CCPOk()
{
    int tr = 0, tc = 0, fr = 0, fc = 0;
    if ( SelectedCells( fr, fc, tr, tc ) )
    {
        if ( fc <= SITE_SM_NAME || tc <= SITE_SM_NAME )
        {
            return False;
        }
    }
    else if ( EntryCell( fr, fc ) )
    {
        if ( fc <= SITE_SM_NAME )
        {
            return False;
        }
    }
    else
    {
        return False; // nothing selected and no entry cell
    }
    return True;

}


int SiteSerMapPage::numSites()
{
    if (lb) {
        SharedMemory::lock shmLock;
        return (lb->GetMaxSite());
    }
    return 1;
}


/*************************************************************************************
// SiteUserExprPage
**************************************************************************************/
const char *SiteUserExpr_Headings[] = {
    "Expression Name",
    "Expression",
};

SiteUserExprPage::SiteUserExprPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ) // constructor

: SheetEditor( args, ac, sheet, eform, EditorName, SiteUserExpr_Headings, 1,
               sizeof(SiteUserExpr_Headings)/sizeof(char*) ), local_exprs (), m_num_userexprs(0)
{
    SetUndoList(&SharedUndoList);
    SetExpressionDisplay((int)ev_ShowValue);
}

SiteUserExprPage::~SiteUserExprPage() // destructor, dump data, pointers you've allocated
{
    local_exprs.remove_all_pointers();
    if ( m_menu_control ) delete m_menu_control;
    m_menu_control = NULL;

}

void SiteUserExprPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    int obj_rows = local_exprs.total_pointer_address();
    style->baseStyle = SH_STY_PLAIN;

    if (row < obj_rows)
    {
        style->changeBaseStyle(SH_STY_MIXED);
    } else if (col != SITE_USEREXPR_NAME) {
        style->setFlags(SH_READ_ONLY | SH_NO_SELECT);
        style->changeBackground(gcm->get_color(RO_COLOR));
    }

}

char *SiteUserExprPage::FetchCellText(int row, int col, Boolean, Boolean )
{
    if ( row < 0 || col < 0 || row >= local_exprs.get_last()+1 )
        return SHStrDup("");
    const char *text = NULL;
    if ( col == SITE_USEREXPR_NAME )
    { //   name
        if ( local_exprs[row]->GetObject() )
            text = local_exprs[row]->GetObject()->get_namm();
        else text = "";
    }
    else if ( col == SITE_USEREXPR )
    {
        SharedMemory::lock shmLock;
        UTL_UserExpression *uexpr = (UTL_UserExpression *)(local_exprs[row]->GetObjectPointer());
        if ( uexpr )
            text = uexpr->GetExpressionStr((ev_ExprDisplayMode)GetExpressionDisplay());
    }
    return SHStrDup( text );
}

extern void deleteUserExpressionRowCB( Widget, XtPointer, XtPointer );

Boolean SiteUserExprPage::StoreCellText( int row, int col, const char *text, Boolean,
                                   SHUndoEvent* undoEvent )
{
    if (!text) return TRUE;

    SharedMemory::lock shmLock;
    if ( row >= 0 ) {
        UTL_SerMap *smObj = sm.GetSerMap();
        bool newRow = ( row >= local_exprs.get_last()+1 ) ? true : false;
        const char *oldText = NULL;
        if (!newRow) {
            UTL_UserExpression *uexpr = (UTL_UserExpression *)(local_exprs[row]->GetObjectPointer());
            if (smObj && uexpr)
            {
                if ( col == SITE_USEREXPR_NAME )
                    oldText = uexpr->GetName();
                else
                    oldText = uexpr->GetExpressionStr(ev_ShowValue);
                // oldText and text are the same, return
                if ( oldText && *oldText && (strcmp( text, oldText) == 0) )
                    return TRUE;
                else {
                    // we should never use the default ss entry undo for this column.
                    // add the undo event if we're supposed to. InsertUndoEvent
                    // determines if it is necessary and does the right thing
                    InsertUndoEvent(undoEvent, row, col, text, 0);
                    if (col == SITE_USEREXPR_NAME) {
                        if (*text) {
                            EV_String newText = smObj->CreateUniqueName("UserExpression", text, false);
                            smObj->SetUserExprName(row, newText.getString());
                            if (strcmp(newText.getString(), text) != 0)
                            {
                                EV_String msg;
                                msg.sprintf("User expression %s has been renamed to %s", text, newText.getString());
                                UpdateStatus(msg.getString());
                            }
                        } else {
                            deletedRow = row;
                            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected setup rows from memory?",
                               deleteUserExpressionRowCB, NULL );
                        }
                    } else  {
                        uexpr->SetExpression(text);
                    }
                }
            }
        } else { // new row
            if ( text && *text != '\0' )
            {
                EV_String newText = smObj->CreateUniqueName("UserExpression", text, false);
                if ( smObj->AppendUserExpression(newText.getString(), NULL) == true)
                {
                    if (strcmp(newText.getString(), text) != 0)
                    {
                        EV_String msg;
                        msg.sprintf("User expression %s has been renamed to %s", text, newText.getString());
                        UpdateStatus(msg.getString());
                    }
                    UTL_UserExpression *uexpr = const_cast<UTL_UserExpression *>(smObj->GetUserExpression(row));
                    const char *newName = uexpr->GetName();
                    datablob *parent_data = new datablob (smObj->GetName(), EV_SERMAP, (void *)smObj);
                    datablob *internal_data = new datablob ( newName, (int) EV_NOTHING, (void*)uexpr );
                    graybox *self = new graybox( gbt_site_sermap, parent_data, gbt_none, internal_data);
                    local_exprs.add_pointer_address(self);
                    if ( undoEvent )
                    {
                        // mark it not to be done
                        undoEvent->SetGroupId( -1 );
                    }
                    m_num_userexprs = smObj->NumOfUserExpressions();
                    SharedUndoList.Clear();     // kills undo
                    // UpdateStatus( "Cleared undo list." );
                }
            }
        }
        MapObjectToDataSheet();
        resync_size();
        RedrawAll();
    }
    return TRUE;
}

Boolean SiteUserExprPage::CCPOk()
{
    return True;
}

void SiteUserExprPage::EntryCellChange(int row, int col ) // 7-15-02 VG
{
    CurrentEd = (SheetEditor *)SiteUserExprFrame;
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();

}


void SiteUserExprPage::MapObjectToDataSheet()
{
    local_exprs.remove_all_pointers();
    UTL_SerMap *smObj = sm.GetSerMap();
    SharedMemory::lock shmLock;
    m_num_userexprs = smObj->NumOfUserExpressions();
    if ( smObj && m_num_userexprs )
    {
        for (int i = 0; i < m_num_userexprs; i++) {
            UTL_UserExpression *uexpr = smObj->GetUserExpression(i);
            const char *name = uexpr->GetName();
            datablob *parent_data = new datablob (smObj->GetName(), EV_SERMAP, (void *)smObj);
            datablob *internal_data = new datablob ( name, (int) EV_NOTHING, (void*)uexpr );
            graybox *self = new graybox( gbt_site_sermap, parent_data, gbt_none, internal_data);
            local_exprs.add_pointer_address(self);
        }
    }
}


void SiteUserExprPage::ExamineObject (void *object )
{
    graybox *inobj = (graybox*)object; // we don't get to keep ANY of this!
    int objects = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    local_exprs.remove_all_pointers();
    if ( inobj )
    {
        SharedMemory::lock shmLock;
        set_the_active_object( gbt_site_sermap, inobj->GetObjectPointer(), inobj->get_namm() );  // probe , set on row selection...
        sm.copy( inobj );
        MapObjectToDataSheet();
    }
    else
    {
        set_the_active_object ( gbt_none, NULL, NULL );  // probe , set on row selection...
        sm.Zap();
    }

    resync_size();
    UpdateColumnWidths( False, False );
    RedrawAll();

}

/*
 * FUNCTION:    DrawCell
 * PURPOSE:     Draw the icon in the name field.
 */
void SiteUserExprPage::DrawCell(int row, int col )
{
    if ( col == SITE_USEREXPR_NAME )
    {
        Widget wid = GetWidget();
        Display *display = XtDisplay( wid );
        Window window = XtWindow(wid);
        GC gc = GetGC(row, col);
        int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
        SHStyleData stylen;
        GetCellLocation(row, col, left, top, right, bottom);
        GetCellStyleData ( row, col, &stylen );

        XSetForeground ( display, gc, stylen.background ); // clear!
        XFillRectangle ( display, window, gc,
                         left, top, (right-left), (bottom-top));

    }
}


/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void SiteUserExprPage::UpdateColumnWidths( Boolean suppressRedraw,
                                     Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[2];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[SITE_USEREXPR_NAME]      = (int)(width * .3); // "User Expr Name",
    minWidths[SITE_USEREXPR]         = (int)(width * .64); // "Expr"

    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );
}

void SiteUserExprPage::resync_size()
{
    int objects = m_num_userexprs;

    objects++; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects )
        {

            if ( objects != 0 )
            {
                DeleteRows( ss_rows - objects, 0, False ); // remove them from row 0?
            }
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

}

void SiteUserExprPage::PostBGMenu(int row, int col, XEvent *event )
{
    if ( m_menu_control != NULL)
    {
        int menu_to_use = 0;
        if ( col < 0 )
        {
            int fr = 0, fc = 0, tr = 0, tc = 0;
            col = 0;
            if ( !SelectedCells( fr, fc, tr, tc) )
            {
                SelectRows( row, row );
            }
        }
        else if (col == SITE_USEREXPR_NAME)
            menu_to_use = 1;
        else
            menu_to_use = 2;

        if ( menu_to_use >= 0 )
        {
            SharedMemory::lock shmLock;
            switch(menu_to_use)
            {
                case 0:
                    setupRowMenu(row, col);
                    break;
                case 1:
                    setupNameMenu(row, col);
                    break;
                case 2:
                    break;
            }
            // ok, now display the menu....
            m_menu_control-> popup_menu ( menu_to_use, (XButtonPressedEvent*)event );
        }
    }
}


Boolean SiteUserExprPage::DeleteUserExpr_EntryCell( int row, Boolean suppressRedraw )
{
    // 92690 10-18-2004 MEM removed the +1 because num_rows now returns
    // the number of rows used by the sheet to display this adapter.
    if ( row >= 0 && row < local_exprs.total_pointer_address() )
    {
        SharedMemory::lock shmLock;  // get semaphore
        UTL_SerMap *smObj = sm.GetSerMap();
        UTL_UserExpression *uexpr = (UTL_UserExpression *)(local_exprs[row]->GetObjectPointer());  // returns a map/sheet row
        if ( uexpr && smObj )
        {
            if (strcmp(smObj->GetUserExpression(row)->GetName(), uexpr->GetName()) == 0)
            {
                smObj->DeleteUserExpression(row);
                m_num_userexprs = smObj->NumOfUserExpressions();
                if ( suppressRedraw == True ) {
                    MapObjectToDataSheet();
                    resync_size();
                    RedrawAll();
                    SharedUndoList.Clear();     // kills undo
                }
                return True;
            }
        }
    }

    return False;
}



evm_multimenu * SiteUserExprPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( 0, "SiteUserExprRowMenu", (XtCallbackProc)do_row_menu );
    menu_control->add_menu( 1, "SiteUserExprNameMenu", (XtCallbackProc)do_name_menu );
    menu_control->add_menu( 2, "SiteUserExprMenu", (XtCallbackProc)do_expr_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // delete
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // paste

    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // paste

    menu_control->add_menu_entry( 2, XmTITLE  );
    menu_control->add_menu_entry( 2, XmSEPARATOR );
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // cut
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // paste

    return menu_control;
}


void SiteUserExprPage::setupRowMenu(int ss_row, int ss_col)
{
    int menu = 0;
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,2); // Delete
    m_menu_control->enable_menu_entry(menu,3); // Copy
    m_menu_control->enable_menu_entry(menu,4); // Paste

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    int objRows = local_exprs.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->disable_menu_entry(menu, 2);
        m_menu_control->disable_menu_entry(menu, 3);
    }

}


void SiteUserExprPage::setupNameMenu(int ss_row, int ss_col)
{
    int menu = 1;
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,2); // copy
    m_menu_control->enable_menu_entry(menu,3); // paste
    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    int objRows = local_exprs.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->disable_menu_entry(menu, 2);
    }
}

void SiteUserExprPage::do_row_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    SiteUserExprPage *page = ( SiteUserExprPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *) SiteUserExprFrame;
    // this menu MUST have row selection! Otherwise it couldn't be a row operation menu!
    if ( SH_ROW_SELECTION != page->HasSelection() )
    {
        return;
    }

    SharedMemory::lock shmLock;
    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // delete
            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected setup rows from memory?",
                               deleteUserExpressionRowCB, NULL );
            break;
        case 3 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 4 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


void SiteUserExprPage::do_name_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    SiteUserExprPage *page = ( SiteUserExprPage *)evm_get_info_pointer ( w );
    switch ( item_no )
    {
        case 2 :  // Copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 3 :  // Paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


void SiteUserExprPage::do_expr_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    SiteUserExprPage *page = ( SiteUserExprPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *)SiteUserExprFrame;
    switch ( item_no )
    {
        case 2 :  // Cut
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 3 :  // Copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 4 :  // Paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}



/**********************************************************
* *
* *
* *              T R E E   R O W   C O N T E X T
* *
* *
**********************************************************/
// this designates the row context for the sheets with tree columns
TreeRowContext::TreeRowContext(const char * context_name, ev_type context_type,
                               int main_row, int sub_row)
: EW_Context(context_name, context_type), m_main_row(main_row), m_sub_row(sub_row)
{
}

TreeRowContext::~TreeRowContext()
{
}

/**********************************************************
* *
* *
* *              P I N S E R M A P   R O W   C O N T E X T
* *
* *
**********************************************************/
// this designates the row context for the pin modes sheet  and provides the mapping of
// sheet rows to pin sermap rows so when we toggle the tree we know.
PinSerMapRowContext::PinSerMapRowContext(const char * name,
           const char * pin_row_str, int main_row, int sub_row, bool main_node)
: TreeRowContext(name, EV_SERMAP, main_row, sub_row),
  pinRowStr(NULL)
{
    pinRowStr = SHStrDup(pin_row_str);
    mainNode = main_node;

}

PinSerMapRowContext::~PinSerMapRowContext()
{
    if(pinRowStr)
    {
        delete pinRowStr;
        pinRowStr = NULL;
    }
}




/*************************************************************************************
// PinSerMapPage
**************************************************************************************/

// cachetable is akin to a fully expanded spreadsheet
PinSerMapAdapter::PinSerMapAdapter()
{
}

PinSerMapAdapter::~PinSerMapAdapter()
{
}

void PinSerMapAdapter::ZapRow(int ss_row, int from_col, int to_col)
{
	int view_row = SSRowToView(ss_row);

	for(int col = from_col; col <= to_col; col++)
	{
		ZapCell(view_row, col);
	}
}


const char *PinSerMap_Headings[ev_MaxSite + PIN_SM_SITE1] = {
    "Pin Group"
};
PinSerMapPage::PinSerMapPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ) : // constructor
SheetEditor( args, ac, sheet, eform, EditorName, PinSerMap_Headings, 1, PIN_SM_SITE1 ),
    m_adapter(NULL),
    m_nMatchLoop(BASE_SHARED_SHMINFO),
    lastClick(0),
    clickRow(-1),
    clickCol(-1)
{
    // synchronize to the menu settings
    m_adapter = new  PinSerMapAdapter();

    SetUndoList(&SharedUndoList);
    // add sites to the list of headings
    for (int site = 0; site < ev_MaxSite; site++)
    {
        char siteHeading[10];
        sprintf (siteHeading, "Site %d", site+1);
        PinSerMap_Headings[PIN_SM_SITE1+site] = SHStrDup (siteHeading);
    }
    SetScrollCol(PIN_SM_NAME+1);

    m_DataSource = (tree_house*)new gb_tree_house;

    m_DataSource->rebuild_visible();
    m_DataSource->close_all_folders();

}


PinSerMapPage::~PinSerMapPage()  // destructor, dump data, pointers you've allocated
{
    if( m_adapter ) delete m_adapter;
    m_adapter = NULL;

    if ( m_DataSource ) delete m_DataSource;
    m_DataSource = NULL;
    if ( m_menu_control ) delete m_menu_control;
    m_menu_control = NULL;
    m_nMatchLoop.Zap();

}



void PinSerMapPage::MoveCursorDown()
{
    int ss_row = -1, ss_col = -1;

    // ss_row, ss_col will remain -1 if no entry cell is set
    EntryCell(ss_row, ss_col);
    if(ss_row >= 1)
    {
        int toRow = ss_row, toCol = -1, obscuringRow = -1, obscuringCol = -1;

        FetchCellOverlap(ss_row, PIN_SM_NAME, toRow, toCol, obscuringRow, obscuringCol);
        ss_row = toRow +1;
        ChangeEntryCell( toRow +1, PIN_SM_NAME);
        SelectCells(toRow+1, PIN_SM_NAME, toRow+1, PIN_SM_NAME);
    }
}


/// Get whether the folder is open or closed. returns
/// TF_TREE_FOLDER_NONE if error
char PinSerMapPage::getRowFolderState(int ss_row)
{
    if(m_adapter == NULL){return TF_TREE_FOLDER_NONE;}
    int view_row = m_adapter->SSRowToView(ss_row);
    if(m_DataSource)
    {
        tree_node * cxt_node = (tree_node*) m_DataSource->get_visible(view_row);
        if(cxt_node){return cxt_node->get_state();}
    }
    return TF_TREE_FOLDER_NONE;

}

/// Get whether the item indentation level. returns
/// -1 if error
int PinSerMapPage::getRowNodeLevel(int ss_row)
{
    if(m_adapter == NULL){return -1;}
    int view_row = m_adapter->SSRowToView(ss_row);
    if(m_DataSource)
    {
        tree_node * cxt_node = (tree_node*) m_DataSource->get_visible(view_row);
        if(cxt_node){return cxt_node->get_level() - 1;}
    }
     return -1;
}

void PinSerMapPage::setRowFileSelectState(int ss_row, char value)
{

    if(m_adapter == NULL)return;
    int view_row = m_adapter->SSRowToView(ss_row);
    if (m_DataSource)
    {
        tree_node * cxt_node = (tree_node*) m_DataSource->get_visible(view_row);
        if(cxt_node) { cxt_node->set_sel(value); }
    }
}

char PinSerMapPage::getRowFileSelectState(int ss_row)
{

    if(m_adapter == NULL){return TF_SELECT_NO;}
    int view_row = m_adapter->SSRowToView(ss_row);
    if (m_DataSource)
    {
        tree_node * cxt_node = (tree_node*) m_DataSource->get_visible(view_row);
        if(cxt_node){ return cxt_node->get_sel();}
    }
    return TF_SELECT_NO;
}



int PinSerMapPage::GetGroupId()
{
    if(undoList)
    {
        return undoList->GetUndoGroupID();
    }
    return -1;
}


char PinSerMapPage::getRowNodeType(int ss_row)
{
    if(m_adapter == NULL){return TF_TREE_NA;}
    int view_row = m_adapter->SSRowToView(ss_row);
    if(m_DataSource)
    {
        tree_node * cxt_node = (tree_node*) m_DataSource->get_visible(view_row);
        if(cxt_node){return cxt_node->get_type();}
    }
    return TF_TREE_NA;
}

void PinSerMapPage::getCellToggleOffset(int ss_row, int, int& fromOffset, int& toOffset)
{
    int level = getRowNodeLevel(ss_row);
    level = level<0?0:level;

    fromOffset = (LEVEL_QUANTA * level) + 1;
    toOffset = LEVEL_QUANTA - 2;
}

// get the 2 points the define the tree's toggle rectangle for this cell
void PinSerMapPage::getToggleArea( int ss_row, int ss_col, int& from_x,
                                  int& from_y,  int& to_x, int& to_y )
{
    int left = 0, top = 0, right = 0, bottom = 0, fromOffset=0, toOffset = 0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);
    getCellToggleOffset(ss_row, ss_col, fromOffset, toOffset);

    // the old way
    from_x  = left + fromOffset;
    to_x    = from_x + toOffset;

    // to move the square around you also have to get the text and the mouse events agreeing.
    // this didn't seem high ROI
    int height = LEVEL_QUANTA; // forced to only do the old way for now

    if( height <= LEVEL_QUANTA)
    {
        to_y  = top +  LEVEL_QUANTA;
        from_y  = top;
    }
    else
    {
        int border = (height - LEVEL_QUANTA)/2;
        from_y  = top + border;
        to_y  = bottom - border;
    }

}

void PinSerMapPage::DrawCell(int ss_row, int ss_col)
{
    if (m_adapter == NULL) return;
    Widget wid = GetWidget();
    Display *display = XtDisplay( wid );
    Window window = XtWindow(wid);
    GC gc = GetGC(ss_row, ss_col, True);

    int width = 0, height = 0;
    int left= 0, top=0, right=0, bottom=0;
    GetCellLocation(ss_row, ss_col, left, top, right, bottom);

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if (cell == NULL) return;

    char node_type = getRowNodeType(ss_row);
    char folder_state = getRowFolderState(ss_row);
    int level = getRowNodeLevel(ss_row);
    level = level < 0? 0: level;

    // erase the current background
    Pixel bg;
    XtVaGetValues(wid, spreadsheetNbackgroundColor, &bg,NULL);

    // set up our line drawing stuff
    XSetLineAttributes ( display, gc, 1, LineSolid, CapProjecting, JoinMiter );
    XSetForeground (display, gc, BlackPixelOfScreen(DefaultScreenOfDisplay(display)) );

    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
    getToggleArea(ss_row, ss_col, from_x,  from_y,  to_x, to_y);
    int v_center_pt = top + LEVEL_QUANTA/2;

    if(node_type == TF_TREE_FOLDER)
    {

        XDrawRectangle( display, window, gc,
                        from_x, from_y, to_x - from_x, to_y - from_y);

        if(folder_state == TF_TREE_FOLDER_OPENED)
        {
            XDrawString(display, window, gc,
                        left + 5 + (LEVEL_QUANTA * level),
                        v_center_pt+3, "-", strlen("-"));

        }
        else if(folder_state == TF_TREE_FOLDER_CLOSED)
        {
            XDrawString(display, window, gc,
                        left + 5 + (LEVEL_QUANTA * level),
                        v_center_pt+3, "+", strlen("+"));
        }
    }
    // ignore the otheres... we'll come here if the pin is inside a group. We had to
    // make the cell mixed in order to indent the text.
}

// returns True if the cell has been clicked on again
// within the double click time
Boolean PinSerMapPage::is_double_click(int row, int col, Time currentTime)
{

    if( currentTime <= (lastClick +
                        XtGetMultiClickTime(XtDisplay(GetWidget()))) )
    {
        // find out if we clicked in the same cell before (we only
        // get this call if it was a mixed cell) we do the double
        // click spawn
        if( clickRow == row && clickCol == col )
        {
            // we truely have a double click
            lastClick = 0; // prevent a triple click!
            clickRow = -1;
            clickCol = -1;
            return(True);
        }
    }
    lastClick = currentTime;
    clickCol = col;
    clickRow = row;
    return(False);
}




/*
 * FUNCTION:    toggle_folder_state
 * PURPOSE:     Toggle the state of the folder if user clicks on it.
 * RETURNS:     WAS_NOTHING if not handled
 * RETURNS:     WAS_TOGGLED if it was a folder and was toggled
 * RETURNS:     WAS_DOUBLE_CLICKED if it was on a non folder and double clicked
 * RETURNS:     WAS_SELECTED the even was with in the hot spot, but it was a no op
 */

#define WAS_NOTHING  0
#define WAS_TOGGLED  WAS_NOTHING+1
#define WAS_DOUBLE_CLICKED  WAS_TOGGLED+1
#define WAS_SELECTED  WAS_DOUBLE_CLICKED+1
int PinSerMapPage::toggle_folder_state ( int ss_row, int ss_col, XEvent* event )
{
    int what_happened = WAS_NOTHING; // we just selected
    if(event == NULL){return what_happened;}

    int x = 0;
    int y = 0;
    Time event_time = 0L; // Time is an unsigned int

    if(event->type == ButtonPress)
    {
        x = event->xbutton.x;
        y = event->xbutton.y;
        event_time = event->xbutton.time;
    }
    else
    {
        // all I handle right now are button events
        return what_happened;
    }
    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
    getToggleArea(ss_row, ss_col, from_x,  from_y,  to_x, to_y);

    // if inside toggle area
    if (event && is_inside(from_x, from_y, to_x, to_y, x, y))
    {
        // if toggle
        if ((ss_col == PIN_SM_NAME) && getRowNodeType(ss_row) == TF_TREE_FOLDER)
        {
            Boolean openIt = False;

            // if it was open, then close it
            if(getRowFolderState(ss_row) == TF_TREE_FOLDER_OPENED)
            {
                CloseFolder(ss_row);
                openIt = False;
            }
            else
            {
                // it was closed, so open it
                OpenFolder(ss_row);
                openIt = True;
            }

            //UndoList * sharedUndoList = getUndoList();
            //if(sharedUndoList)
            //{
            //    editorCommandOp * op = new editorCommandOp( openIt ? ED_OP_OPEN_FOLDER:ED_OP_CLOSE_FOLDER, this, NULL,
            //                                                0, openIt ? "Open Folder":"Close Folder");
            //    op->SetContextInfo1(ss_row);
            //    sharedUndoList->AddOp(op,  False);
            //}

            what_happened = WAS_TOGGLED;
        }
        else
        {
            // not doing the selection toggle on the double click under
            // the premise you selected on the first click
            if(is_double_click(ss_row, ss_col, event_time))
            {
                what_happened = WAS_DOUBLE_CLICKED;
            }
            else
            {
                // toggle the file selection
                if ( getRowFileSelectState(ss_row) == TF_SELECT_YES)
                {
                    setRowFileSelectState(ss_row,TF_SELECT_NO);
                }
                else
                {
                    setRowFileSelectState(ss_row,TF_SELECT_YES);
                }
                what_happened = WAS_SELECTED;

            }
        }
    }
    return( what_happened );
}


void PinSerMapPage::FetchCellStyle( int ss_row, int ss_col, SHStyleData *style )
{
    style->baseStyle = SH_STY_PLAIN; // start by setting the default style

    CacheCell * cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        const SHStyleData * cell_style = cell->FetchCellStyle();
        if( cell_style )
            *style = *cell_style;
    }
}

bool PinSerMapPage::foundMatch(IntArray *val)
{
    bool found = false;
    int i, j, srcval, desval;
    for (i = 0; !found && i < m_nMatchLoop.GetSize(); i++)
    {
        srcval = m_nMatchLoop[i];
        for (j = 0; !found && (j < val->GetSize()); j++) {
            desval = (*val)[j];
            if (srcval == desval)
                found = true;
        }
    }
    return found;

}
// Because this gets called everytime you want to find out about some cached cell info,
// make sure that no where do we call anything that will query the cache... otherwise it's
// circular. -- also, don't call this if you don't want to wait for the semaphore
void PinSerMapPage::makeCell(int ss_row, int ss_col)
{
    if(  m_adapter == NULL ){return;}
    int spare_1 = 0; // represents the status of the cell for the application
    Boolean checkCellStatus;
    PinSerMapRowContext *pinRowCxt = (PinSerMapRowContext*)GetRowContext(ss_row);
    CacheCellBuilder builder;

    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(META_CELL));
    UTL_SerMap *smObj = pinSerMap.GetSerMap();

    SharedMemory::lock shmLock;
    // now look if this is the very last row in which case we need to set the Number and
    // reload cells to readonly
    if(ss_row == NRows()-1 && ss_col != PIN_SM_NAME)
    {
        spare_1 |= CELL_READ_ONLY | CELL_EMPTY;
        Pixel newColor = gcm->get_color(RO_COLOR);
        builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_READ_ONLY));
    }
    else if(pinRowCxt != NULL)
    {
        int main_row = pinRowCxt->GetMainRow();
        int sub_row = pinRowCxt->GetSubRow();

        checkCellStatus = False; // this just allows us to have some cleaner code...
        evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;
        spare_1 |= (sub_row == -1)? CELL_IS_MAIN_ROW : spare_1;

        if(ss_col == PIN_SM_NAME)
        {
            checkCellStatus = True;

            const char * name = smObj->GetPinGroupName(main_row, sub_row);
            builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(name)));
            builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(name)));

            if(name == NULL || *name == '\0')
            {
                spare_1 |= CELL_EMPTY;
            }

            if ((smObj->NumOfPinMapRowsForGroup(main_row) > 1) && (sub_row != -1)) // pins in groups is not editavle
                cellStatus = (evPS_CellStatus)(cellStatus | EV_PS_CELL_NONEDITABLE);

            // since we've got a tree model, what level is this row at, but we abandon
            // the root level -- hence the -1 (internal to the getRowNodeLevel)
            int level = getRowNodeLevel(ss_row);
            level = level < 0? 0: level;

            // we want the folders (which are level 0) and the contents of the
            // folders (which are level 1) to be indented.
            if(getRowNodeType(ss_row) == TF_TREE_FOLDER || level > 0)
            {
                // make it a mixed so that we can draw the boxes and have the text indented
                builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(SH_STY_MIXED));

                // indentation is mod 16.
                int * rect = new int[4];
                rect[0] = LEVEL_QUANTA +2; rect[1] = 0; rect[2] = 0; rect[3] = 0;
                builder.SetAttribute(ATTR_TEXT_LOCATION, new RectAData((void*)rect));

            }
            builder.SetAttribute(ATTR_ALIGNMENT, new IntAData(SH_TOP_ALIGN));
        }
        else
        {
            if (pinRowCxt != NULL)
            {
                checkCellStatus = True;
                builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(EXPR_BUILDER));
                builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(EV_EXPR_CELL));
                IntArray *val = NULL;
                if ( sub_row == -1)
                    val = const_cast<IntArray *>(smObj->GetMapRowSiteValuesForGroup( main_row, ss_col - PIN_SM_SITE1));
                else
                    val = const_cast<IntArray *>(smObj->GetPinMapRowSiteValues( main_row, sub_row, ss_col - PIN_SM_SITE1 ));
                if (val) {
                    std::string display = ConvertIntArrayToString(val);
                    if (!display.empty())
                    {
                        // replace the display string
                        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display.c_str())));
                        if (foundMatch(val))
                            cellStatus = (evPS_CellStatus)(cellStatus | EV_PS_CELL_MATCH);
                    }
                }
                if (sub_row == -1) // not editable {
                {
                    //if(getRowNodeType(ss_row) == TF_TREE_FOLDER)
                       cellStatus = (evPS_CellStatus)(cellStatus | EV_PS_CELL_NONEDITABLE);
                }
            }
        }
        if(checkCellStatus)
        {

            if (cellStatus & EV_PS_CELL_NONEDITABLE)
            {
                builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(SH_NO_TEXT_EDIT|SH_READ_ONLY));
                spare_1 |= CELL_READ_ONLY;

                Pixel newColor = gcm->get_color(RO_COLOR);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            }
            if (cellStatus & EV_PS_CELL_MATCH)
            {
                Pixel newColor = gcm->get_color(LOG_COLOR4);
                builder.SetAttribute(ATTR_BG_COLOR,new PixelAData(newColor));
            }

        }
    }
    else
    {
        spare_1 |= CELL_EMPTY;
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(spare_1));

    CacheCell * cell = builder.MakeCacheCell();
    if( cell )
    {
        m_adapter->SetCell(cell, ss_row, ss_col);
    }
}


int PinSerMapPage::getMainRow(int ss_row)
{
    PinSerMapRowContext *pinRowCxt = (PinSerMapRowContext*)GetRowContext(ss_row);
    if(pinRowCxt)
    {
        return pinRowCxt->GetMainRow();
    }
    return -1;
}


int PinSerMapPage::getNumOfObjectRows()
{
    if (m_DataSource)
        return m_DataSource->num_visible();
    return(0);
}

int PinSerMapPage::getNumOfDisplayRows()
{
    return(getNumOfObjectRows());  // with heading row
}


void PinSerMapPage::UpdateDisplay()
{
    if (m_adapter == NULL) return;
    m_adapter->Zap();
    resync_size();
    RedrawAll();

}

void PinSerMapPage::setMainRow(int main_row)
{
    for(int ss_row = 0; ss_row < NRows()-1; ss_row++)
    {
        PinSerMapRowContext *pinRowCxt = (PinSerMapRowContext*)GetRowContext(ss_row);
        if(pinRowCxt && pinRowCxt->GetMainRow() == main_row)
        {
            ChangeEntryCell(ss_row, PIN_SM_NAME);
            break;
        }
    }
}

Boolean PinSerMapPage::MouseEvent(int ss_row, int ss_col, XEvent *event)
{
    switch ( event->type ) {
        case ButtonPress:
            {
                if ( event->xbutton.button == 1 ) {

                    int main_row = getMainRow(ss_row);

                    int didit = toggle_folder_state ( ss_row, ss_col, event );
                    switch(didit)
                    {
                        case WAS_TOGGLED:
                                Unselect(); // clear any selection
                                // we have to dump the cache and redraw
                                UpdateDisplay(); // we want to see the new structure
                                setMainRow(main_row);
                            break;
                        case WAS_DOUBLE_CLICKED:
                            break;
                        case WAS_SELECTED:
                         break;
                        default:
                            break;

                    }
                }
            }
            break;
    }
    return TRUE;
}


int PinSerMapPage::getMaxMainRows()
{
    UTL_SerMap *smObj = pinSerMap.GetSerMap();

    if (smObj == NULL) {
        return -1;      //don't report, this would be a programming error
    }

    SharedMemory::lock shmLock;

    // What are we operating on?
    return smObj->NumOfPinGroupMaps(); // if we're on an empty row, then we'll append
}

int PinSerMapPage::GetNumMainRows()
{
    if(m_DataSource)
      {
         // the root is create directly by the tree house so it is really a tree_node
          tree_node * cxt_node =  m_DataSource->get_root_node();
          if(cxt_node){return m_DataSource->num_folder_children(cxt_node);}
      }
      return 0;
}


const char* PinSerMapPage::getCellObjectText(int ss_row, int ss_col,
                                         ev_ExprDisplayMode displayMode,
                                         Boolean autoCreateOK )
{
    CacheCell * cell = NULL;
    cell = m_adapter->GetCell(ss_row, ss_col);
    if( cell == NULL && autoCreateOK )
    {
        // make cell here since we're doing lazy caching
        makeCell(ss_row, ss_col);

        // see if we can get it now
        cell = m_adapter->GetCell(ss_row, ss_col);
    }
    if( cell )
    {
        return(cell->FetchCellString(displayMode));
    }
    return(NULL);
}


Boolean PinSerMapPage::SetField(int main_row, int ss_col, int sub_row, const char * field_string)
{
    Boolean success = False;

    UTL_SerMap *smObj = pinSerMap.GetSerMap();
    if (!smObj) return False;

    SharedMemory::lock shmLock;
    if(ss_col >= PIN_SM_NAME && ss_col < PIN_SM_SITE1 + numSites())
    {
        if (ss_col == PIN_SM_NAME)
            return True;
            //success = smObj->InsertPinMapRow(main_row, sub_row, field_string);
        else {
            int size = 0;
            int *value = ConvertStringToIntArray(field_string, size);
            success = smObj->InsertPinMapRowSite(main_row, sub_row, ss_col - SITE_SM_SITE1, value, size);
        }
        return True;
    }

    return False;
}

char *PinSerMapPage::FetchCellText(int row, int col, Boolean, Boolean )
{
    std::string text;
    if (row < 0 || col < 0) {
        return SHStrDup(NULL);
    }

    UTL_SerMap *smObj = pinSerMap.GetSerMap();
    if ( smObj )
    {
        SharedMemory::lock shmLock;  // get semaphore
        PinSerMapRowContext *pmRowCxt = (PinSerMapRowContext*)GetRowContext(row);
        int main_row = smObj ==  NULL ? 0 : smObj->NumOfPinGroupMaps();
        int sub_row = -1;
        if(pmRowCxt)
        {
            main_row = pmRowCxt->GetMainRow();
            sub_row = pmRowCxt->GetSubRow();
            if ( col == SITE_SM_NAME )
                text = smObj ? smObj->GetPinGroupName(main_row, sub_row) : "";
            else if ( col >= PIN_SM_SITE1 )
            {
                IntArray *values;
                if (sub_row == -1)
                    values = const_cast<IntArray *>(smObj->GetMapRowSiteValuesForGroup(main_row, col - PIN_SM_SITE1));
                else
                    values = const_cast<IntArray *>(smObj->GetPinMapRowSiteValues(main_row, sub_row, col - PIN_SM_SITE1));
                text = ConvertIntArrayToString(values);
            }
        }

    }
    return SHStrDup( text.c_str() );
}

void PinSerMapPage::MakeLabel(const char * currentLabel, const char * newText, char * buff, int buffSize)
{
    if (currentLabel == NULL || currentLabel == LABEL_WITH_CONTENT)
    {
        if (newText == NULL || newText[0] == '\0')
            strncpy(buff, "Cut", buffSize-1);
        else {
            strncpy(buff, newText, buffSize-1);

            if (strlen(newText) > MAX_UNDO_LABEL_LEN + 4)
            strcpy(&buff[MAX_UNDO_LABEL_LEN], "...");
        }
    }
    else
    {
        strncpy(buff, currentLabel, buffSize-1);
    }
}


Boolean PinSerMapPage::StoreCellText( int ss_row, int ss_col, const char *text, Boolean,
                                   SHUndoEvent* undoEvent )
{
    evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;
    Boolean useDefaultValue = False;

    // we should never use the default ss entry undo for this sheet. This is b/c
    // of the conversion of expression/display strings
    if (undoEvent)
    {
        undoEvent->SetDone(True);
    }

	UpdateStatus("");
    const char *got = getCellObjectText(ss_row, ss_col, ev_ShowValue );
    if ( got == NULL && text && *text == '\0' ) // object string is NULL,
    {
        return True; // and the entered string == "", just return, dont tell the object
    }
    // From USING: In these cases, when isCellOp is true, the routine should treat
    // the incoming text as representing the entire contents of the cell, and when
    // it is false, it should treat it as text entry.
    if (  ( got && got[0] != '\0') && ( text && text[0] != '\0') ) // both got and text
    {   //have contents, current and new equal contents
        if (  strcmp ( got, text ) == 0 )
        {
            return True; // just return, there is no change, do not tell the object.
        }
    }

    // copy the got string b/c we're about to blast it
    char * safe_got = SHStrDup(got);
    int groupId = 0;
    char label[MAX_UNDO_LABEL_LEN + 10];
    memset(label, 0, MAX_UNDO_LABEL_LEN + 10);

    if (undoEvent)
    {
        groupId = undoEvent->GetGroupId();
        MakeLabel(undoEvent->GetLabel(), text, label, MAX_UNDO_LABEL_LEN + 10);
    }
    if (groupId == 0){groupId = undoList->GetUndoGroupID();}

    // set up the context of the edit here
    UTL_SerMap *smObj = NULL;


    // If pmRowCxt is NULL then, we're on the empty row
    PinSerMapRowContext *pmRowCxt = (PinSerMapRowContext*)GetRowContext(ss_row);
    // What are we operating on?
    SharedMemory::lock shmLock;
    smObj = pinSerMap.GetSerMap();

    // set up the main row to be something useful if we are on the last row.
    int main_row = smObj ==  NULL ? 0 : smObj->NumOfPinGroupMaps();
    int sub_row = -1;

    if(pmRowCxt)
    {
        main_row = pmRowCxt->GetMainRow();
        sub_row = pmRowCxt->GetSubRow();
    }
    if(smObj)
    {
        if(ss_col == PIN_SM_NAME)
        {
            // in order to recover, we may need to first insert a row and then use the undo data
            // we need to know in advance what it's going to be. So, figure it out here and then
            // have serialize encode it.
            Boolean bInsertToRecover = (text && *text != '\0')? False: True;
            EV_String * undoData = serialize(ss_row, main_row);

            // are we adding or changing?
            if(text && *text != '\0')
            {
				Boolean isNewRow = (main_row >= smObj->NumOfPinGroupMaps());
                bool status = false;
                if(isNewRow)
                {
                    Expr *ee = new (BASE_SHMINFO) Expr(text);
                    if (ee) {
                        ee->FixType(EXPR_PIN);
                        status = smObj->InsertPinGroupMap(main_row, ee, true);
                        if (status == true)
                            InsertRows(1, ss_row, False, -1, NULL, True);
                    }
                } else {

                    Expr *ee = new (BASE_SHMINFO) Expr(text);
                    if (ee) {
                        ee->FixType(EXPR_PIN);
                        status = smObj->InsertPinGroupMap(main_row, ee, true);
                        if (status)
                            smObj->DeletePinGroupMap(main_row+1);
                    }
                }
				if(status == false) {
					EV_String msg;
					if (isNewRow){msg.sprintf("Failed to InsertPinGroupMap  \"%s\" to the serialization map.", text);}
					else{msg.sprintf("Failed to ChangePinGroupMap \"%s\" in the serialization map.", text);}
					UpdateStatus(msg.getSafeString());
				}
                else
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(DEEP_REPLACE_COMMAND, this, main_row, undoData, groupId, label));
                    undoData = NULL;
                    RebuildData();
				}
            }
            // text is empty or NULL.
            else if(smObj->NumOfPinGroupMaps() >= main_row && sub_row <= 0)
            {
				if(!smObj->DeletePinGroupMap (main_row)) {
					EV_String msg;
					msg.sprintf("Failed to clear pingroup map \"%s\" from the serialization map.", safe_got);
					UpdateStatus(msg.getSafeString());
				}

                else
                {
                    // undo owns the undoData now...
                    undoList->AddOp( new deepCommandOp(bInsertToRecover?DEEP_CLEAR_COMMAND:DEEP_REPLACE_COMMAND,
                                                       this, main_row, undoData, groupId, label));
                    undoData = NULL;

                    DeleteRows(1, ss_row, False, -1, NULL, True);
                    RebuildData();
                }
            }

            // we didn't do anything... don't add an undo then
            if(undoData)
            {
                delete undoData;
                undoData = NULL;
            }
        }
        // handle the site:
        if(ss_col >= PIN_SM_SITE1)
        {
            InsertUndoEvent(undoEvent, ss_row, ss_col, text, 0);
            int *data = NULL, size = 0;
            if (text && *text != '\0')
                data = ConvertStringToIntArray(text, size);
            if (!smObj->InsertPinMapRowSite(main_row, sub_row, ss_col-PIN_SM_SITE1, data, size))
            {
                EV_String msg;
                if(text && *text != '\0'){msg.sprintf("Failed to change the pin map row site to \"%s\"", text);}
                else{msg.sprintf("Failed to reset the pin map row site.");}

                UpdateStatus(msg.getSafeString());
            }
            free(data);
        }
    }
    UpdateColumnWidths( False, False );
    UpdateDisplay();
    return True;
}



Boolean PinSerMapPage::CCPOk()
{
    return True;
}


// will make an undo record of the whole block. and then remove the row.
void PinSerMapPage::DeepClear(int ss_row, int groupId, const char * label)
{
    SetCellText(ss_row, PIN_SM_NAME, "", groupId, label);
}

void PinSerMapPage::EntryCellChange(int row, int col ) // 7-15-02 VG
{
    CurrentEd = (SheetEditor *)PinSerMapFrame;

    if (col >= PIN_SM_SITE1)
    {
        evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;
        const char *got = getCellObjectText(row, col, ev_ShowValue );
        if (got && *got != '\0') {
            int size = 0;
            int *data = ConvertStringToIntArray(got, size);
            m_nMatchLoop.Zap();
            for (int i = 0; i < size; i++)  m_nMatchLoop[i] = data[i];
            UpdateDisplay();
        }
    }
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();
}


void PinSerMapPage::OpenFolder(int ss_row)
{
    if (!m_adapter) return;
    int view_row = m_adapter->SSRowToView(ss_row);
    if(m_DataSource)
    {
        tree_node * cxt_node =  m_DataSource->get_visible(view_row);
        if(cxt_node)m_DataSource->folder_open(cxt_node);

        m_DataSource->rebuild_visible();
    }
}


void PinSerMapPage::CloseFolder(int ss_row)
{

    if (!m_adapter) return;
    int view_row = m_adapter->SSRowToView(ss_row);
    if(m_DataSource)
    {
        tree_node * cxt_node = m_DataSource->get_visible(view_row);
        if(cxt_node)m_DataSource->folder_close(cxt_node);

        m_DataSource->rebuild_visible();
    }
}


const PinSerMapRowContext *PinSerMapPage::GetRowContext(int ss_row)
{
    if (!m_adapter) return NULL;
    int view_row = m_adapter->SSRowToView(ss_row);
    if(m_DataSource)
    {
        tree_node *node = (tree_node*) m_DataSource->get_visible(view_row);
        if(node){return (const PinSerMapRowContext*)node->get_data();}
    }
    return NULL;

}

void PinSerMapPage::RebuildData()
{
    tree_house *new_ds = new tree_house();
    new_ds->rebuild_visible();
    new_ds->close_all_folders();

    // replace the current tree house with new one
    tree_house *old_ds = GetDataSource();
    SetDataSource(new_ds);
    new_ds->Zap();
    SharedMemory::lock shmLock;
    {
        UTL_SerMap *smObj = pinSerMap.GetSerMap();
        const char *name = (smObj) ? smObj->GetName() : "";
        tree_node *parent = new_ds->create_root(name);
        parent->set_data((void *)new PinSerMapRowContext(name));

        defolder(parent, smObj);
    }
    if (!old_ds)
    {
        new_ds->close_all_folders();
        OpenFolder(1);
    } else {
        // set it to a known state
        new_ds->close_all_folders();
        OpenFolder(1);

        int old_num = old_ds->num_folders();
        int new_num = new_ds->num_folders(); // how many folders are in internal cache

        if (old_num > 0 && new_num > 0)
        {
            for(int ii = 0; ii < new_num ; ii++)
            {
                tree_node * new_folder = new_ds->get_folder_node( ii ); // returns a folder from internal cache
                if(new_folder)
                {
                    PinSerMapRowContext * cxt = (PinSerMapRowContext*)new_folder->get_data();
                    if(cxt  == NULL)continue;
                    const char * new_pinRowStr = cxt->GetPinRowStr();
                    if(new_pinRowStr  == NULL)continue;

                    for(int jj = 0; jj < old_num; jj++)
                    {
                        tree_node * old_folder = old_ds->get_folder_node( jj ); // returns a folder from internal cache
                        if(old_folder)
                        {
                             PinSerMapRowContext * old_cxt = (PinSerMapRowContext*)old_folder->get_data();
                             if(old_cxt  == NULL)continue;

                             const char * old_pinRowStr = old_cxt->GetPinRowStr();
                             if(old_pinRowStr  == NULL)continue;

                             // we now allow the user to have duplicates (they will be colored as an error).
                             if( strcmp(new_pinRowStr,old_pinRowStr) == 0 && cxt->GetMainRow() == old_cxt->GetMainRow())
                             {
                                 new_folder->set_state(old_folder->get_state());
                                 break; // done w/ this pin row
                             }
                        }
                    }
                }
            }
        }
        new_ds->rebuild_visible();

        delete old_ds;
        old_ds = NULL;
    }
}


void PinSerMapPage::defolder(tree_node *parent, UTL_SerMap *smObj)
{
    if (lb && smObj && parent)
    {
        SharedMemory::lock shmLock;
        int numGrps = smObj->NumOfPinGroupMaps();
        for (int grpRow = 0; grpRow < numGrps; grpRow++) {
            const char *pgString =  smObj->GetPinGroupName(grpRow);
            int numPins = smObj->NumOfPinMapRowsForGroup(grpRow);
            if (pgString && numPins > 1) {
                tree_node *pgNode = m_DataSource->create_node (TF_TREE_FOLDER,
                                            (void *)new PinSerMapRowContext(smObj->GetName(), pgString, grpRow, -1, true));
                m_DataSource->into_folder_last( pgNode, parent );
                for (int pinRow = 0; pinRow < numPins; pinRow++) {
                    const char *pinName = smObj->GetPinGroupName(grpRow, pinRow);
                    tree_node *pinNode = m_DataSource->create_node(TF_TREE_FILE,
                                            (void *)new PinSerMapRowContext(smObj->GetName(), pinName, grpRow, pinRow));
                    m_DataSource->into_folder_last( pinNode, pgNode);
                }
            } else {
                tree_node *pgNode = m_DataSource->create_node (TF_TREE_FILE,
                                            (void *)new PinSerMapRowContext(smObj->GetName(), pgString, grpRow, 0, true));
                m_DataSource->into_folder_last( pgNode, parent );
            }
        }
    }
}

void PinSerMapPage::ExamineObject (void * object)
{
    lb = (Loadboard *)EV_CURTP->GetActiveLoadboard();
    if (!lb)
        return;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }
    graybox *inobj = (graybox*)object;

    if ( inobj )
    { // unpack sent graybox
        pinSerMap.copy ( inobj );
        set_the_active_object( gbt_pin_sermap, inobj->GetObjectPointer(), inobj->get_namm() );  // probe , set on row selection...
        RebuildData();
    }
    else
    {
        pinSerMap.Zap();
        set_the_active_object( gbt_none, NULL, NULL );
    }

    UpdateColumnWidths( False, False );
    UpdateDisplay();
}

/**/
int PinSerMapPage::numSites() {

    SharedMemory::lock shmLock;
    Loadboard *lb = (Loadboard *)(EV_CURTP->GetActiveLoadboard());
    if (lb)
        return (lb->GetMaxSite());
    return 1;
}


PinSerMapXMLEvtHandler * PinSerMapPage::GetXMLEvtHandler()
{
    return (PinSerMapXMLEvtHandler*) new PinSerMapXmlParser(this);
}

EV_String* PinSerMapPage::serialize(int ss_row, int main_row, int mode)
{
    EV_String* rtval = new EV_String(8196);
    EV_String& output = *rtval;

    SharedMemory::lock shmLock;

    // find out what object from our root... incase we don't have any rows yet
    UTL_SerMap *smObj = pinSerMap.GetSerMap();
    if (smObj && m_adapter) {
        PinSerMapRowContext *pmRowCxt = (PinSerMapRowContext*)GetRowContext(ss_row);
        int main_row = smObj ==  NULL ? 0 : smObj->NumOfPinGroupMaps();
        int sub_row = -1;
        if(pmRowCxt)
        {
            main_row = pmRowCxt->GetMainRow();
        }
        int num_sub_rows = smObj->NumOfPinMapRowsForGroup(main_row);
        const char *pinString =  smObj->GetPinGroupName(main_row, -1);
        char buff[24];
        output = "<MainRow>\n<Mode>";
        sprintf(buff, "%d", mode);
        output += buff;
        output += "</Mode>\n<SheetRow>";
        sprintf(buff, "%d", ss_row);
        output += buff;
        output += "</SheetRow>\n";
        output += "<Pins>";
        output += pinString;
        output += "</Pins>\n";

        for(int sr = -1; sr < num_sub_rows; sr++)
        {
            output += "<SubRow>\n";
            for(int cc=PIN_SM_NAME; cc < PIN_SM_SITE1+numSites(); cc++)
            {
                std::string cell_string;
                if ( cc < PIN_SM_SITE1)
                    cell_string = smObj->GetPinGroupName(main_row, sr);
                else
                {
                    IntArray *values = NULL;
                    if (sr == -1)
                        values = const_cast<IntArray *>(smObj->GetMapRowSiteValuesForGroup(main_row, cc - PIN_SM_SITE1));
                    else
                        values = const_cast<IntArray *>(smObj->GetPinMapRowSiteValues(main_row, sr, cc - PIN_SM_SITE1));
                    cell_string = ConvertIntArrayToString(values);
                }

                char col_id[32];
                sprintf(col_id, "<Col%d>",cc);
                output += col_id;
                output += cell_string.c_str();
                sprintf(col_id, "</Col%d>\n",cc);
                output += col_id;
            }
            output += "</SubRow>\n";
        }
        output += "</MainRow>\n";
    }
    return(rtval);
}

/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void PinSerMapPage::UpdateColumnWidths( Boolean suppressRedraw,
                                     Boolean overrideUser )
{
    // this sheet changes its size, often.
    int num_sites = numSites();
    int minWidths[num_sites + 1];
    Dimension width = 10;
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );
    minWidths[PIN_SM_NAME] = (int)(width * .3);
    for (int i = 0; i < num_sites; i++ ) {
        minWidths[PIN_SM_SITE1 + i] = (int)(width * 0.6/ num_sites);
    }
    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );
}

void PinSerMapPage::resync_size()
{
    SharedMemory::lock shmLock;

    int obj_rows = getNumOfDisplayRows();

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    int cols = NCols();
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( obj_rows != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( obj_rows > ss_rows )
        {
            InsertRows( obj_rows - ss_rows, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > obj_rows )
        {

            if ( obj_rows != 0 )
            {
                DeleteRows( ss_rows - obj_rows, 0, False ); // remove them from row 0?
            }
        }
    }

    Loadboard *lb = static_cast<Loadboard *>(EV_CURTP->GetActiveLoadboard());
    int num_sites = lb->GetMaxSite();

    if ( cols > num_sites + PIN_SM_SITE1 )
    {
        DeleteCols( cols - (num_sites + PIN_SM_SITE1), num_sites + PIN_SM_SITE1,
                    False );
        ScrollHorizontally(0);
    }
    else if ( cols < num_sites + PIN_SM_SITE1 )
    {
        InsertCols( (num_sites + PIN_SM_SITE1) - cols, cols, False );
        SetColHeadings((const char **)PinSerMap_Headings);
    }
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }
}



// can not include toRow
void PinSerMapPage::deleteRows(int fromRow, int toRow)
{

    SharedMemory::lock shmLock;

    // find out what object from our root... incase we don't have any rows yet
    UTL_SerMap *smObj = pinSerMap.GetSerMap();
    if (smObj && m_adapter) {
        PinSerMapRowContext *pmRowCxt = (PinSerMapRowContext*)GetRowContext(fromRow);
        if (!pmRowCxt) return;
        int main_row = pmRowCxt->GetMainRow();
        int sub_row = pmRowCxt->GetSubRow();
        if ((smObj->NumOfPinMapRowsForGroup(main_row) == 1) || (sub_row == -1))
        {
            int fromMainRow = -1, toMainRow = -1;
            if (getSelectRegion(fromRow, toRow-1, fromMainRow, toMainRow))
            {
                // make sure that we get a least 1 main row
                toMainRow++;

                // we don't need to do this in reverse b/c we keep deleteing
                // the same row over and over since there is no relevant ss row data
                for(int row = fromMainRow; row < toMainRow; row++)
                    smObj->DeletePinGroupMap(fromMainRow);
            }
            RebuildData();
        }
    }
}



void PinSerMapPage::InsertMainRow(int main_row)
{
    UTL_SerMap *smObj = pinSerMap.GetSerMap();

    SharedMemory::lock shmLock;
    Expr *ee = new (BASE_SHMINFO) Expr();
    if (ee && smObj) {
        ee->FixType(EXPR_PIN);
        smObj->InsertPinGroupMap(main_row, ee, false);
        RebuildData();
    }
}

void PinSerMapPage::DeletePinGroupRows()
{
    int fromRow= 0, fromCol= 0, toRow= 0, toCol = 0;
    if ( !SelectedCells(fromRow, fromCol, toRow, toCol) )
    {
        if ( !EntryCell(fromRow, fromCol) )
        {
            AlertStatus("No rows are selected.");
            return;
        }
        toRow = fromRow;
        toCol = fromCol;
    }
    toRow++;

    if(toRow > fromRow)
    {
        DeleteRows(toRow - fromRow, fromRow, False,-1, NULL, True);
        ProcessDeleteRows(toRow - fromRow, fromRow);
    }
    UndoList * ulist = GetUndoList();
    if (ulist) ulist->Clear();
}



void PinSerMapPage::ProcessDeleteRows(int nDeleted, int fromRow)
{
    deleteRows(fromRow, fromRow+nDeleted);
    UpdateDisplay();
}

void PinSerMapPage::PostBGMenu(int row, int col, XEvent *event )
{
    int menu_to_use = -1;

    PinSerMapRowContext *pmRowCxt = (PinSerMapRowContext*)GetRowContext(row);
    if (pmRowCxt) {
        bool mainNode = pmRowCxt->isMainNode();
        int sub_row = pmRowCxt->GetSubRow();
        if (((sub_row == -1) && (col >= PIN_SM_SITE1)) || (!mainNode && (col <= PIN_SM_NAME))) {
            XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
            return;
        }
    } else {
        if (col >= PIN_SM_SITE1)
            return;
    }
    if (col < 0)
        menu_to_use = 0;
    else if ( col == PIN_SM_NAME )
        menu_to_use = 1;
    else
        menu_to_use = 2;

    if ( menu_to_use >= 0 )
    {
        SharedMemory::lock shmLock;
        switch(menu_to_use)
        {
            case 0:
                setupRowMenu(row, col);
                break;
            case 1:
                setupNameMenu(row, col);
                break;
            case 2:
                setupSiteMenu(row, col);
                break;
        }

        // ok, now display the menu....
        m_menu_control-> popup_menu ( menu_to_use, (XButtonPressedEvent*)event );
    }
    /*
    else
    {
        XUngrabPointer( XtDisplay(GetWidget()), CurrentTime);
        return;
    }
    */
}

evm_multimenu * PinSerMapPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );

    menu_control->add_menu( 0, "PinSerMapRowMenu",  (XtCallbackProc)do_row_menu );
    menu_control->add_menu( 1, "PinSerMapNameMenu", (XtCallbackProc)do_name_menu );
    menu_control->add_menu( 2, "PinSerMapSiteMenu", (XtCallbackProc)do_site_menu );


    menu_control->add_menu_entry( 0, XmTITLE  );     // row operations
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // Delete group
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // Cut Group
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // Copy group
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // Paste group


    menu_control->add_menu_entry( 1, XmTITLE  );     // pin group
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Find Group
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Cut
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Copy
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // Paste


    menu_control->add_menu_entry( 2, XmTITLE  );     // map row operation
    menu_control->add_menu_entry( 2, XmSEPARATOR );
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // cut
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // Copy
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // Paste

    return menu_control;
}



void PinSerMapPage::setupRowMenu(int ss_row, int ss_col)
{
    int menu = 0;

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,3); // sep
    m_menu_control->enable_menu_entry(menu,6); // Paste

    PinSerMapRowContext *pmRowCxt = (PinSerMapRowContext*)GetRowContext(ss_row);

    if (pmRowCxt) {
        bool mainNode = pmRowCxt->isMainNode();
        if ( mainNode ){
            m_menu_control->enable_menu_entry(menu,2); // Delete
            m_menu_control->enable_menu_entry(menu,4); // cut
            m_menu_control->enable_menu_entry(menu,5); // Copy
        } else  {
            m_menu_control->disable_menu_entry(menu,2);
            m_menu_control->disable_menu_entry(menu,4);
            m_menu_control->disable_menu_entry(menu,5);
        }
    } else  {
        m_menu_control->disable_menu_entry(menu, 2);
        m_menu_control->disable_menu_entry(menu, 4);
        m_menu_control->disable_menu_entry(menu, 5);
    }

    // Fetch clipboard contents
    unsigned long length, retLength;

    if (XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING_IS_XML_TABLE",  &length)
         != ClipboardSuccess || length == 0)
    {
        m_menu_control->disable_menu_entry(menu,6); // Paste
    }

}


void PinSerMapPage::setupNameMenu(int ss_row, int ss_col)
{
    int menu = 1;

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,3); // Sep
    m_menu_control->enable_menu_entry(menu,6); // paste
    PinSerMapRowContext *pmRowCxt = (PinSerMapRowContext*)GetRowContext(ss_row);
    if (pmRowCxt) {
        bool mainNode = pmRowCxt->isMainNode();
        if (mainNode) {
            m_menu_control->enable_menu_entry(menu,2); // Find
            m_menu_control->enable_menu_entry(menu,4); // cut
            m_menu_control->enable_menu_entry(menu,5); // Copy
        } else  {
            m_menu_control->disable_menu_entry(menu,2); // Find
            m_menu_control->disable_menu_entry(menu,4);
            m_menu_control->disable_menu_entry(menu,5);
            m_menu_control->disable_menu_entry(menu,6); // paste

        }
    } else  {
        m_menu_control->disable_menu_entry(menu, 4);
        m_menu_control->disable_menu_entry(menu, 5);
    }
    // Fetch clipboard contents
    unsigned long length;

    if (XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING_IS_XML_TABLE",  &length)
         != ClipboardSuccess || length == 0)
    {
        m_menu_control->disable_menu_entry(menu,6); // Paste
    }


}

void PinSerMapPage::setupSiteMenu(int ss_row, int ss_col)
{
    int menu = 2;

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,2); // Cut
    m_menu_control->enable_menu_entry(menu,3); // Copy
    m_menu_control->enable_menu_entry(menu,4); // paste
    PinSerMapRowContext *pmRowCxt = (PinSerMapRowContext*)GetRowContext(ss_row);
    if (pmRowCxt) {
        int sub_row = pmRowCxt->GetSubRow();
        if ( sub_row == -1 ) {
            m_menu_control->disable_menu_entry(menu,2); // cut
            m_menu_control->disable_menu_entry(menu,3); // copy
            m_menu_control->disable_menu_entry(menu,4); // paste
        }
    }
    // Fetch clipboard contents
    unsigned long length;

    if (XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING",  &length)
         != ClipboardSuccess || length == 0)
    {
        m_menu_control->disable_menu_entry(menu,4); // Paste
    }
}


extern void deletePinGroupMapRowCB( Widget, XtPointer, XtPointer );

void PinSerMapPage::do_row_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PinSerMapPage *page = ( PinSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *)PinSerMapFrame;
    int row = -1, col = -1;
    switch ( item_no )
    {
        case 2 :  /* Delete */
            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                           "This operation cannot be undone. OK to delete the selected rows from memory?",
                           deletePinGroupMapRowCB, NULL );
        break;

        case 4 :  // Cut Group
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_deep_cut(NULL, NULL, NULL);
            break;

        case 5 :  // Copy Group
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_deep_copy(NULL, NULL, NULL);
            break;
        case 6 :  // Paste Group
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_deep_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


void PinSerMapPage::do_name_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PinSerMapPage *page = ( PinSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *)PinSerMapFrame;
    int row = -1, col = -1;
    switch ( item_no )
    {
        case 2 :  /* Find Entry...  NOW create entry! */{
            page->EntryCell( row, col );
            char * name = page->FetchCellText( row, col, False, False );
            manage_findpingroup(name);
            delete [] name;
        }
        break;
        case 4 :  // Cut Group
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_deep_cut(NULL, NULL, NULL);

            break;

        case 5 :  // Copy Group
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_deep_copy(NULL, NULL, NULL);

            break;
        case 6 :  // Paste Group
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_deep_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


void PinSerMapPage::do_site_menu ( Widget w, XtPointer client_data , XtPointer )
{

    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PinSerMapPage *page = ( PinSerMapPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *)PinSerMapFrame;
    switch ( item_no )
    {
        case 2 :  // Cut
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);

            break;
        case 3 :  // Copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);

            break;
        case 4 :  // Paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}



void PinSerMapPage::FlushContents(Boolean suppressRedraw)
{

    if (m_adapter == NULL) return;
    m_adapter->Zap();
    if( !suppressRedraw ){RedrawAll();}
}



/**
 * Provides the framework for a multiple row deep clear..
 *
 * @param fromRow Starting spreadsheet row
 * @param toRow   Ending spreadsheet row. includes toRow
 * @param label   This is the undo label
 */
void PinSerMapPage::clearDeepSelection(int fromRow, int toRow, const char * label)
{
    int fromMainRow = -1;
    int toMainRow = -1;

    if (!getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
    {
        return;
    }

    int groupId = undoList->GetUndoGroupID();
    toMainRow++;

    // I can't actually use storecelltext here b/c the data may not be currently visible in
    // the spreadsheet -- ie, folder is collapsed. Also, do this in reverse b/c the index will
    // change on each cut.
    for(int row = toMainRow-1; row >= fromMainRow; row--)
    {
        int ss_row = fromRow;

        // find the first sheet row that matches the current main row.
        for(int rr = fromRow; rr < toRow; rr++)
        {
            if(getMainRow(rr) == row)
            {
                ss_row = rr;
                break;
            }
        }
        DeepClear(ss_row, groupId, label);
    }
}

/**
 * Makes an XML string representing the selected rows in serialized form.
 * Selected rows are interpreted by the derived sheet. Caller is
 * responsible for deleting the returned string.
 *
 * @param fromRow Starting spreadsheet row
 * @param toRow   Ending spreadsheet row including toRow
 *
 * @return allocatedString
 */
EV_String* PinSerMapPage::makeDeepSelectionString( int fromRow, int toRow )
{
    EV_String* rtval = new EV_String(8196);
    EV_String& output = *rtval;

    int fromMainRow = -1;
    int toMainRow = -1;

    if (!getSelectRegion(fromRow, toRow, fromMainRow, toMainRow))
    {
        return NULL;
    }

    // make sure that we get a least 1 main row
    toMainRow++;
    output += "<Rows>\n";
    for(int row = fromMainRow; row < toMainRow; row++)
    {
        // this is a complete copy so the fromRow is irrelevant.
        EV_String* string = serialize(fromRow++, row,1);
        if(string)
        {
            output += *string;
            delete string;
            string = NULL;
        }
    }
    output += "</Rows>\n";

    return rtval;
}



Boolean PinSerMapPage::getSelectRegion(int fromRow, int toRow, int &fromMainRow, int&toMainRow)
{
    // this is going to need some object info as the sub rows may not be visible
    PinSerMapRowContext *fromRowContext = (PinSerMapRowContext*)GetRowContext(fromRow);
    if(fromRowContext == NULL){ return False;}

    PinSerMapRowContext *toRowContext = (PinSerMapRowContext*)GetRowContext(toRow);
    fromMainRow = fromRowContext->GetMainRow();
    toMainRow = (toRowContext != NULL) ? toRowContext->GetMainRow() : GetNumMainRows()-1;

    return fromMainRow <= toMainRow;
}

/**
* First does a deep copy of the selected main rows and then clears the selected main rows by
* calling clearDeepSelection.
*
* @param fromRow Starting spreadsheet row.
* @param toRow   Ending spreadsheet row.INCLUDES toRow
*/
void PinSerMapPage::DeepCutToClipboard(int fromRow, int toRow)
{
    DeepCopyToClipboard(fromRow, toRow);
    clearDeepSelection(fromRow, toRow, "Cut");
    Unselect();
}


/**
 * Takes the STRING_IS_XML_TABLE text from the xclipboard and pastes it into the selected rows.
 *
 * @param fromRow Starting spreadsheet row.
 * @param toRow   Ending spreadsheet row.
 */
void PinSerMapPage::DeepPasteFromClipboard(int /* fromRow */, int /*toRow*/)
{

   if ( XmClipboardStartRetrieve(XtDisplay(GetWidget()), XtWindow(GetWidget()),
                                XtLastTimestampProcessed(XtDisplay(GetWidget()))) != ClipboardSuccess)
    {
        return;
    }
    // Fetch clipboard contents
    unsigned long length, retLength;
    if (XmClipboardInquireLength(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING_IS_XML_TABLE",  &length)
        != ClipboardSuccess || length == 0)
	{
        return;
    }
    long itemID = 0;
    char *string = new char[length+1];
    if (XmClipboardRetrieve(XtDisplay(GetWidget()), XtWindow(GetWidget()), (String)"STRING_IS_XML_TABLE", string,
                            length, &retLength, &itemID)
        != ClipboardSuccess || retLength == 0)
    {
        XmClipboardEndRetrieve (XtDisplay(GetWidget()), XtWindow(GetWidget()));
    	delete [] string;
    	return;
    }
    string[retLength] = '\0';

    XmClipboardEndRetrieve (XtDisplay(GetWidget()), XtWindow(GetWidget()));


    PinSerMapXMLEvtHandler * handler = GetXMLEvtHandler();
    if(handler)
    {
        // causes the window notify to send the clear command to the EditTimeYesToAll cache.
        // however, then the Continue All, Yes To All, and No To All buttons will work.
        WNQueue noq;

        handler->SetLabel("Paste");
        handler->SetGroupId(GetGroupId());

        // Stuff it into the spreadsheet
        XMLParser parser(handler);
        parser.Create( NULL, "|" ); // yo! this wasn't in the help! create parser here... VG
        parser.EnableElementHandler();
        parser.EnableCharacterDataHandler();

        parser.Parse(string, retLength, True);

        delete handler;
        handler = NULL;

        FlushContents();
    }
    delete [] string;
    Unselect();
}

/**
 * Copies the deep selection string onto the xclipboard
 *
 * @param fromRow Starting spreadsheet row
 * @param toRow   Ending spreadsheet row.
 */
void PinSerMapPage::DeepCopyToClipboard(int fromRow, int toRow)
{
    // Get a deep version of the data designated by the fromRow, toRow
    EV_String* selString = makeDeepSelectionString(fromRow, toRow);
    if (selString == NULL || selString->isEmpty() || selString->isNull())
	{
        if(selString)
        {
            delete selString;
            selString = NULL;
        }
        return;
    }
    // Use the XmClipboard routines to copy the text to the clipboard.
    // If errors occur, just give up.
    long itemID = 0;
    XmString s;
    int stat = XmClipboardStartCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()),
                                    s=XmStringCreateSimple((char*)"enVisionSpreadsheet"),
                                    XtLastTimestampProcessed(XtDisplay(GetWidget())),
                                    (Widget)GetWidget(), (XmCutPasteProc)NULL, &itemID);
    XmStringFree(s);

    if (stat != ClipboardSuccess)
    {
        if(selString)
        {
            delete selString;
            selString = NULL;
        }
        return;
    }

    if (XmClipboardCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID, (String)"STRING_IS_XML_TABLE",
    	    (char*)selString->getSafeString(), selString->length(), 0, NULL) != ClipboardSuccess) {
        if(selString)
        {
            delete selString;
            selString = NULL;
        }
        XmClipboardEndCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID);
        return;
    }
    delete selString;
    selString = NULL;

    XmClipboardEndCopy(XtDisplay(GetWidget()), XtWindow(GetWidget()), itemID);
}



/*************************************************************************************
// PinUserExprPage
**************************************************************************************/

const char *PinUserExpr_Headings[] = {
    "Expression Name",
    "Expression",
};
PinUserExprPage::PinUserExprPage( Arg args[], Cardinal ac, Widget sheet, Widget eform,
			  const char * EditorName ) // constructor

: SheetEditor( args, ac, sheet, eform, EditorName, PinUserExpr_Headings, 1,
               sizeof(PinUserExpr_Headings)/sizeof(char*) ), local_exprs (), m_num_userexprs(0)
{
    SetUndoList(&SharedUndoList);
    SetExpressionDisplay((int)ev_ShowValue);
}

PinUserExprPage::~PinUserExprPage() // destructor, dump data, pointers you've allocated
{
    local_exprs.remove_all_pointers();
    if ( m_menu_control ) delete m_menu_control;
    m_menu_control = NULL;
}

void PinUserExprPage::FetchCellStyle( int row, int col, SHStyleData *style )
{
    int obj_rows = local_exprs.total_pointer_address();
    style->baseStyle = SH_STY_PLAIN;

    if (row < obj_rows)
    {
        style->changeBaseStyle(SH_STY_MIXED);
    } else if (col != PIN_USEREXPR_NAME) {
        style->setFlags(SH_READ_ONLY | SH_NO_SELECT);
        style->changeBackground(gcm->get_color(RO_COLOR));
    }

}

char *PinUserExprPage::FetchCellText(int row, int col, Boolean, Boolean )
{
    if ( row < 0 || col < 0 || row >= local_exprs.get_last()+1 )
        return SHStrDup("");
    const char *text = NULL;
    if ( col == PIN_USEREXPR_NAME )
    { //   name
        if ( local_exprs[row]->GetObject() )
            text = local_exprs[row]->GetObject()->get_namm();
        else text = "";
    }
    else if ( col == PIN_USEREXPR )
    {
        UTL_UserExpression *uexpr = (UTL_UserExpression *)(local_exprs[row]->GetObjectPointer());
        if ( uexpr )
        {
            SharedMemory::lock shmLock;
            text = uexpr->GetExpressionStr((ev_ExprDisplayMode)GetExpressionDisplay());
        }
    }
    return SHStrDup( text );
}



Boolean PinUserExprPage::StoreCellText( int row, int col, const char *text, Boolean,
                                   SHUndoEvent* undoEvent )
{
    if (!text) return TRUE;

    SharedMemory::lock shmLock;
    UpdateStatus("");
    if ( row >= 0 ) {
        UTL_SerMap *smObj = pinSerMap.GetSerMap();
        bool newRow = ( row >= local_exprs.get_last()+1 ) ? true : false;
        const char *oldText = NULL;
        if (!newRow) {
            UTL_UserExpression *uexpr = (UTL_UserExpression *)(local_exprs[row]->GetObjectPointer());
            if (smObj && uexpr )
            {
                if ( col == PIN_USEREXPR_NAME )
                    oldText = uexpr->GetName();
                else
                    oldText = uexpr->GetExpressionStr(ev_ShowValue);
                // oldText and text are the same, return
                if ( oldText && *oldText && (strcmp( text, oldText) == 0) )
                    return TRUE;
                else {
                    // we should never use the default ss entry undo for this column.
                    // add the undo event if we're supposed to. InsertUndoEvent
                    // determines if it is necessary and does the right thing
                    InsertUndoEvent(undoEvent, row, col, text, 0);
                    if (col == SITE_USEREXPR_NAME) {
                        if (*text) {
                            EV_String newText = smObj->CreateUniqueName("UserExpression", text, false);
                            smObj->SetUserExprName(row, newText.getString());
                            if (strcmp(newText.getString(), text) != 0)
                            {
                                EV_String msg;
                                msg.sprintf("User expression %s has been renamed to %s", text, newText.getString());
                                UpdateStatus(msg.getString());
                            }
                        } else {
                            deletedRow = row;
                            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected setup rows from memory?",
                               deleteUserExpressionRowCB, NULL );
                        }
                    } else  {
                        uexpr->SetExpression(text);
                    }
                }
            }
        } else { // new row
            if ( text && *text != '\0')
            {
                EV_String newText = smObj->CreateUniqueName("UserExpression", text, false);
                if ( smObj->AppendUserExpression(newText.getString(), NULL) == true)
                {
                    if (strcmp(newText.getString(), text) != 0)
                    {
                        EV_String msg;
                        msg.sprintf("User expression %s has been renamed to %s", text, newText.getString());
                        UpdateStatus(msg.getString());
                    }
                    UTL_UserExpression *uexpr = const_cast<UTL_UserExpression *>(smObj->GetUserExpression(row));
                    const char *newName = uexpr->GetName();
                    datablob *parent_data = new datablob (smObj->GetName(), EV_SERMAP, (void *)smObj);
                    datablob *internal_data = new datablob ( newName, (int) EV_NOTHING, (void*)uexpr );
                    graybox *self = new graybox( gbt_site_sermap, parent_data, gbt_none, internal_data);
                    local_exprs.add_pointer_address(self);
                    if ( undoEvent )
                    {
                        // mark it not to be done
                        undoEvent->SetGroupId( -1 );
                    }
                    m_num_userexprs = smObj->NumOfUserExpressions();
                    SharedUndoList.Clear();
                }
            }
        }
        MapObjectToDataSheet();
        resync_size();
        RedrawAll();
    }
    return TRUE;
}

Boolean PinUserExprPage::CCPOk()
{
    return True;
}

void PinUserExprPage::EntryCellChange(int row, int col ) // 7-15-02 VG
{
    CurrentEd = (SheetEditor *)PinUserExprFrame;
    Boolean ccp = CCPOk();
    EnableCutPaste( ccp );
    UpdateToolbars();

}


void PinUserExprPage::MapObjectToDataSheet()
{
    local_exprs.remove_all_pointers();
    UTL_SerMap *smObj = pinSerMap.GetSerMap();
    m_num_userexprs = smObj->NumOfUserExpressions();
    if ( smObj && m_num_userexprs )
    {
        SharedMemory::lock shmLock;
        for (int i = 0; i < m_num_userexprs; i++) {
            UTL_UserExpression *uexpr = smObj->GetUserExpression(i);
            const char *name = uexpr->GetName();
            datablob *parent_data = new datablob (smObj->GetName(), EV_SERMAP, (void *)smObj);
            datablob *internal_data = new datablob ( name, (int) EV_NOTHING, (void*)uexpr );
            graybox *self = new graybox( gbt_site_sermap, parent_data, gbt_none, internal_data);
            local_exprs.add_pointer_address(self);
        }
    }
}


void PinUserExprPage::ExamineObject (void *object )
{
    graybox *inobj = (graybox*)object; // we don't get to keep ANY of this!
    int objects = 0;

    if ( m_menu_control == NULL )
    {
        // create our mouse pop-up menu
        m_menu_control = createSheetMenu();
    }

    local_exprs.remove_all_pointers();
    if ( inobj )
    {
        SharedMemory::lock shmLock;
        set_the_active_object( gbt_site_sermap, inobj->GetObjectPointer(), inobj->get_namm() );  // probe , set on row selection...
        pinSerMap.copy( inobj );
        MapObjectToDataSheet();
    }
    else
    {
        set_the_active_object ( gbt_none, NULL, NULL );  // probe , set on row selection...
        pinSerMap.Zap();
    }

    resync_size();
    UpdateColumnWidths( False, False );
    RedrawAll();

}

/*
 * FUNCTION:    DrawCell
 * PURPOSE:     Draw the icon in the name field.
 */
void PinUserExprPage::DrawCell(int row, int col )
{
    if ( col == SITE_USEREXPR_NAME )
    {
        Widget wid = GetWidget();
        Display *display = XtDisplay( wid );
        Window window = XtWindow(wid);
        GC gc = GetGC(row, col);
        int left= 0, top=0, right=0, bottom=0 , ox=0, oy = 0;
        SHStyleData stylen;
        GetCellLocation(row, col, left, top, right, bottom);
        GetCellStyleData ( row, col, &stylen );

        XSetForeground ( display, gc, stylen.background ); // clear!
        XFillRectangle ( display, window, gc,
                         left, top, (right-left), (bottom-top));

    }
}


/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void PinUserExprPage::UpdateColumnWidths( Boolean suppressRedraw,
                                     Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[2];
    Dimension width = 10;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[SITE_USEREXPR_NAME]      = (int)(width * .3); // "User Expr Name",
    minWidths[SITE_USEREXPR]         = (int)(width * .64); // "Expr"

    SetColMinWidths( minWidths, True, 0, NCols(), suppressRedraw, overrideUser );
}

void PinUserExprPage::resync_size()
{
    int objects = m_num_userexprs;

    objects++; // we want 1 more row than is in the object for new data

    int ss_rows = NRows();  // get the number of rows currently in the spreadsheet
    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( objects != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( objects > ss_rows )
        {
            InsertRows( objects - ss_rows, 0, False ); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > objects )
        {

            if ( objects != 0 )
            {
                DeleteRows( ss_rows - objects, 0, False ); // remove them from row 0?
            }
        }
    }
    // check that there is an entry cell set otherwise, EntryCell() doesn't update
    // the row, col!   84747 03-30-2004 MEM
    int erow = 0, ecol = 0;
    if (!EntryCell(erow, ecol)) {
        ChangeEntryCell(0,0);
    }

}

void PinUserExprPage::PostBGMenu(int row, int col, XEvent *event )
{
    if ( m_menu_control != NULL)
    {
        int menu_to_use = 0;
        if ( col < 0 )
        {
            int fr = 0, fc = 0, tr = 0, tc = 0;
            col = 0;
            if ( !SelectedCells( fr, fc, tr, tc) )
            {
                SelectRows( row, row );
            }
        }
        else if (col == PIN_USEREXPR_NAME)
            menu_to_use = 1;
        else
            menu_to_use = 2;
        if ( menu_to_use >= 0 )
        {
            SharedMemory::lock shmLock;
            switch(menu_to_use)
            {
                case 0:
                    setupRowMenu(row, col);
                    break;
                case 1:
                    setupNameMenu(row, col);
                    break;
                case 2:
                    break;
            }

            // ok, now display the menu....
            m_menu_control-> popup_menu ( menu_to_use, (XButtonPressedEvent*)event );
        }
    }
}


Boolean PinUserExprPage::DeleteUserExpr_EntryCell( int row, Boolean suppressRedraw )
{
    // 92690 10-18-2004 MEM removed the +1 because num_rows now returns
    // the number of rows used by the sheet to display this adapter.
    if ( row >= 0 && row < local_exprs.total_pointer_address() )
    {
        SharedMemory::lock shmLock;  // get semaphore
        UTL_SerMap *smObj = pinSerMap.GetSerMap();
        UTL_UserExpression *uexpr = (UTL_UserExpression *)(local_exprs[row]->GetObjectPointer());  // returns a map/sheet row
        if ( uexpr && smObj)
        {
            if (strcmp(smObj->GetUserExpression(row)->GetName(), uexpr->GetName()) == 0)
            {
                smObj->DeleteUserExpression(row);
                m_num_userexprs = smObj->NumOfUserExpressions();
                if ( suppressRedraw == True) {
                    MapObjectToDataSheet();
                    resync_size();
                    RedrawAll();
                    SharedUndoList.Clear();     // kills undo
                }
                return True;
            }
        }
    }

    return False;
}

extern void deleteUserExpressionRowCB( Widget, XtPointer, XtPointer );

evm_multimenu * PinUserExprPage::createSheetMenu()
{
    evm_multimenu *menu_control = new evm_multimenu ( GetWidget(), 4 );
    menu_control->set_info_pointer ( (XtPointer)this );
    menu_control->add_menu( 0, "PinUserExprRowMenu", (XtCallbackProc)do_row_menu );
    menu_control->add_menu( 1, "PinUserExprNameMenu", (XtCallbackProc)do_name_menu );
    menu_control->add_menu( 2, "PinUserExprMenu", (XtCallbackProc)do_expr_menu );

    menu_control->add_menu_entry( 0, XmTITLE  );
    menu_control->add_menu_entry( 0, XmSEPARATOR );
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // delete Expr
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // Copy Expr
    menu_control->add_menu_entry( 0, XmPUSHBUTTON ); // Paste Expr

    menu_control->add_menu_entry( 1, XmTITLE  );
    menu_control->add_menu_entry( 1, XmSEPARATOR );
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( 1, XmPUSHBUTTON ); // paste

    menu_control->add_menu_entry( 2, XmTITLE  );
    menu_control->add_menu_entry( 2, XmSEPARATOR );
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // cut
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // copy
    menu_control->add_menu_entry( 2, XmPUSHBUTTON ); // paste
    return menu_control;
}


void PinUserExprPage::setupRowMenu(int ss_row, int ss_col)
{
    int menu = 0;
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,2); // Delete
    m_menu_control->enable_menu_entry(menu,3); // Copy
    m_menu_control->enable_menu_entry(menu,4); // Paste

    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    int objRows = local_exprs.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->disable_menu_entry(menu, 2);
        m_menu_control->disable_menu_entry(menu, 3);
    }
}


void PinUserExprPage::setupNameMenu(int ss_row, int ss_col)
{
    int menu = 1;
    m_menu_control->enable_menu_entry(menu,0); // title
    m_menu_control->enable_menu_entry(menu,1); // sep
    m_menu_control->enable_menu_entry(menu,2); // copy
    m_menu_control->enable_menu_entry(menu,3); // paste
    if(HasSelection() == SH_COL_SELECTION)
    {
        return;
    }
    int objRows = local_exprs.total_pointer_address();
    if (ss_row >= objRows) {
        m_menu_control->disable_menu_entry(menu, 2);
    }
}

void PinUserExprPage::do_row_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PinUserExprPage *page = ( PinUserExprPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *)PinUserExprFrame;
    // this menu MUST have row selection! Otherwise it couldn't be a row operation menu!
    if ( SH_ROW_SELECTION != page->HasSelection() )
    {
        return;
    }

    SharedMemory::lock shmLock;
    switch ( item_no )
    {
        case 0: break; // zcf title -- no action required
        case 1: break; // separator -- no action required
        case 2: // delete
            EV_MessageBox( mainWindow, EV_MB_WARNING, EV_MB_OK_CANCEL_STYLE, "Warning",
                               "This operation cannot be undone. OK to delete the selected setup rows from memory?",
                               deleteUserExpressionRowCB, NULL );
            break;
        case 3 :  // Copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 4 :  // Paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


void PinUserExprPage::do_name_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PinUserExprPage *page = ( PinUserExprPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *)PinUserExprFrame;
    switch ( item_no )
    {
        case 2 :  // Copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 3 :  // Paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


void PinUserExprPage::do_expr_menu ( Widget w, XtPointer client_data, XtPointer )
{
    std::intptr_t item_no = reinterpret_cast<std::intptr_t>(client_data);
    PinUserExprPage *page = ( PinUserExprPage *)evm_get_info_pointer ( w );
    CurrentEd = (SheetEditor *)PinUserExprFrame;
    SharedMemory::lock shmLock;
    switch ( item_no )
    {
        case 2 :  // Cut
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 3 :  // Copy
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 4 :  // Paste
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}


/*************************************************************************************
**************************************************************************************
**************************************************************************************
**************************************************************************************

      G B _ T R E E _ N O D E   S T U F F ------------ S t a r t s   H e r e !

**************************************************************************************
**************************************************************************************
**************************************************************************************
*************************************************************************************/

/*
 * FUNCTION:    gb_tree_node
 * PURPOSE:     provides means to delete the contents of the tree node properly
 */
gb_tree_node::gb_tree_node( char ntype, void* ndata )
: tree_node( ntype, ndata )
{
}

/*
 * FUNCTION:    ~gb_tree_node
 * PURPOSE:     provides means to delete the contents of the tree node properly
 *              without this, we can't delete the stuff inside the graybox!
 */
gb_tree_node::~gb_tree_node()
{
    level = 0;
    folder_state = TF_TREE_FOLDER_NONE;
    selection=TF_SELECT_NO;
    style_set = 0;
    if ( data ) delete (graybox*)data;data = NULL;
    data = NULL;
    child = NULL;
    next = NULL;
    parent = NULL;
}

/*
 * FUNCTION:    report
 * PURPOSE:     provides means to report the contents of the tree node properly
 */
void gb_tree_node::report()
{
    fprintf ( stderr, "Node data = 0x%tX , TYp%c, LeV%d, STa%d SEL%d ",
              (uintptr_t)data,
              (node_type == TF_TREE_FILE) ? 'n' : 'F',
              level,
              folder_state, selection );	// 32_to_64_porting

    if ( parent ) fprintf ( stderr, "Pa=0x%tX, ", (uintptr_t)parent->get_data() );
    else  fprintf ( stderr, "Pa=NULL, " );
    if ( next )   fprintf ( stderr, "Nx=0x%tX, ", (uintptr_t)next->get_data() );
    else  fprintf ( stderr, "Nx=NULL, " );
    if ( child )  fprintf ( stderr, "Ch=0x%tX", (uintptr_t)child->get_data() );
    else  fprintf ( stderr, "Ch=NULL" );

    if ( data )
    {
        graybox *gb = (graybox *)data;
        fprintf ( stderr, "\tgraybox 0x%tX, ", (uintptr_t)gb );		// 32_to_64_porting
        gb->DebugDump();
    }

    fprintf ( stderr, "\n" );
}

/*
 * FUNCTION:    create_node
 * PURPOSE:     provides means to create a gb_node in the tree house
 */
tree_node *gb_tree_house::create_node ( char ntype, void* ndata )
{
    gb_tree_node *tn = new gb_tree_node ( ntype, ndata );
    add_folder ( (tree_node*)tn ); // add it to the pile.
    return(tree_node*)tn;
}

simpleOp::simpleOp ( SheetDetail* sheet, int row, int col, const char * old_value,
                     const char * new_value,  char **trl, int undType,
                     const char *string, int add_row ) :

  UndoOperation ( sizeof(simpleOp), undType, string ),
  m_new ( NULL ),
  m_old ( NULL ),
  m_sheet ( sheet ),
  m_row ( row ),
  m_col ( col ),
  m_trl ( trl ),
  m_add_row (add_row)
{
    if (old_value) {
        m_old = SHStrDup( old_value );
    }

    if (new_value) {
        m_new = SHStrDup( new_value );
    }
   // printTrl(m_trl);
}

simpleOp::~simpleOp()
{
    if (m_old) {
       delete [] m_old;
       m_old = NULL;
    }

    if (m_new) {
       delete [] m_new;
       m_new = NULL;
    }

    if (m_trl) {
        for (int i = 0; i < MAX_TRL; i++) {
            if (m_trl[i]) {
                delete [] m_trl[i];
            }
        }
        delete [] m_trl;
    }
}

char ** simpleOp::copyTRL(char ** original)
{
    char ** trl = NULL;
    if (original) {
        trl = new char*[MAX_TRL];
        if (trl) {
            for (int i = 0; i < MAX_TRL; i++) {
                trl[i] = NULL;
                if (original[i]) {
                   trl[i] = SHStrDup(original[i]);
                }
            }
        }
    }
    return trl;
}
undoApplyResult simpleOp::Apply( UndoList*listx )
{
    if (m_sheet) {

        //swap editor here
        if (!Explorer->SetBrowserToPath(m_trl)) {
           UpdateStatus("Unable the undo or redo this operation.");
           return UNDO_ABORT;
        }

        // make sure we're saving the right data. if you move from
        // this cell and then do a redo, then we'll save the wrong stuff
        m_sheet->ChangeEntryCell(m_row, m_col);

        // set up the opposite function
        listx->AddOp ( new simpleOp ( m_sheet, m_row, m_col, m_new, m_old, copyTRL(m_trl),
                                      GetGroupID(), GetLabel(), -m_add_row), False );
        // make change
        // fprintf(stderr, "undoing %s and m_add_row = %d\n", m_old, m_add_row);
        if (m_add_row > 0) {
            m_sheet->ProcessDeleteRows(1, m_row);
        }
        else if (m_add_row <= 0) {
            m_sheet->SetCellText(m_row, m_col, m_old, -1, NULL, True);
        }
        // update our view of the world
//        m_sheet->ZapCache();
        m_sheet->resync_size();
        m_sheet->RedrawAll();

        // now figure out where to move the entry cell
        if (m_sheet->NRows() > m_row+1) {
            m_sheet->ChangeEntryCell(m_row+1, m_col);
        }
        else {
            m_sheet->ChangeEntryCell(m_row, m_col);
        }
        return UNDO_SUCCESS;
    }
  return UNDO_ABORT;
}


was_list::was_list(const char *iLabel, int icol, int imode, int ireverse)
: list(NULL), listSize(0), reverse(ireverse), mode(imode), col(icol), label(NULL)
{
    if (iLabel)
        {
        label = new char[strlen(iLabel) + 1];
        strcpy(label, iLabel);
        }
}
was_list::~was_list()
{
    if (label)
        {
        delete [] label;
        label = NULL;
        }
    if (list)
        {
        delete [] list;
        list = NULL;
        listSize = 0;
        }
}


cell_map * was_list::get_cell( int icell, int max_cell, cell_map**map)
{
    if (list == NULL || icell >= listSize) return NULL;
    int rr = icell;

    // now that we know the uuid, locate the cell_map that corresponds
    for (int ii = 0; ii < max_cell; ii++ )
        {
        if (map[ii] && map[ii]->get_uuid() == list[rr])
            {
            return map[ii];
            }
        }
    return NULL;
}
// initialize the list to be the same size as your array of cellmap
int was_list::init( int size )
{
    // can't re-init
    if ( size <= 0 || list)
        {
        return -1;
        }
    // create the list
    list = new int[size];
    listSize = size;
    // initialize the list
    for (int ii = 0; ii < listSize; ii++)
        {
        list[ii] = -1;
        }
    return listSize;
}

void was_list::set( int irow, int iuuid )
{
    if (list != NULL && irow < listSize && irow >= 0)
        {
        list[irow] = iuuid;     // most likely equates to object row
       // fprintf(stderr, "row %d uuid %d\n",irow,list[irow] );
        }
}

///////////////////////////////////////////////////////////////////////////////////////
// SerDesParameters implementaion  (aararaty)
// added BehaviorFlags 133787 VG

extern SerDesParameters *SerDesParametersFrame;

const EVP_Coupling   SerDesParameters::ms_defaultPinCoupling = EVP_COUPLING_DC;

SerDesParameters::SerDesParameters( Arg args[], Cardinal ac, Widget sheet, Widget eform )
: SheetDetail( args, ac, sheet, eform, NULL, 1, 4, SH_NO_HEADING),
  m_pPinType(NULL),
  m_cells()
{
    SetUndoList(&SharedUndoList);
    DisableResizeDragging( true, false ); // dont allow row height resize
    // add a handler to keep the width of the spreadsheet in sync. with the
    // width of the controlling window
    XtAddEventHandler ( sheet, StructureNotifyMask, False,
                        (XtEventHandler)pintype_structure_handler, (XtPointer)this );
}

SerDesParameters::~SerDesParameters()
{
  m_cells.clear();
}

void SerDesParameters::ClearEditor() // brought in for the PMOS->UTL rebase to adjust for 130946
{
  TR_DEBUG0 ( DEVICE_TOOL, BIT_19, 0, "SerDesParameters::ClearEditor()" );
  m_pPinType = NULL; // no pintype
  m_cells.clear(); // clear cell map
}

bool SerDesParameters::IsValid()
{
    return (m_pPinType != NULL   &&   SERDES_PIN == m_pPinType->GetType());
}

/*
 * FUNCTION:    pintype_structure_handler
 * PURPOSE:     Event handler to resize the column to the width of the spreadsheet.
 *              widget is the widget that has something occur to
 */
void SerDesParameters::pintype_structure_handler( Widget /*widget*/, XtPointer data, XEvent *event )
{
    SerDesParameters *editor = NULL;

    switch ( event->type )
    {
        case ConfigureNotify :
            editor = (SerDesParameters*)data;
            if ( editor )
            {
				editor->UpdateColumnWidths(False, False);
            }
            break;
        default:
            break;
    }
}

const char **hsioCoupling_choices = NULL;
const char **hsioSyncWord_choices = NULL;

// configuration for cells, now depend on map for personality
void SerDesParameters::FetchCellStyle( int row, int col, SHStyleData* style)
{
    style->baseStyle = SH_STY_PLAIN;

    HSIO_SS_COLS celltype = get_cellmap_type ( row, col ); // return cell type for coord

    switch ( celltype )
    {
        case etHSIO_SYNCWORD_VAL: // this is a stock cell
            break;

        case etBEHAVIORFLAG_VAL :  // these are toggle buttons
        {
	    style->changeBaseStyle( SH_STY_TOGGLE_BUTTON );
        }
	break;

        case etHSIO_COUPLING_VAL: // this is a combo box
	    if(IsValid()) // and the pin type is serdes
            {
                style->changeBaseStyle(SH_STY_COMBO_BOX);

                if (hsioCoupling_choices)
                {
                   delete [] hsioCoupling_choices;
                   hsioCoupling_choices = NULL;
                }

                int nCouplings = EVO_PinType::GetNumCouplings();

                hsioCoupling_choices = new const char*[nCouplings];

                for (int i=0; i < nCouplings; i++)
                {
                    hsioCoupling_choices[i] = EVO_PinType::GetCouplingName(i);
                }

                // 'ndx' contains now the real number of valid coupling choices
                style->changeChoiceList(hsioCoupling_choices, nCouplings, False);

            } // else proceed with making inactive read-only
	    break;

        case etHSIO_COUPLING_LBL:  // all labels are read only
        case etHSIO_SYNCWORD_LBL:
        case etBEHAVIORFLAG_LBL:
        case etHSIO_LAST_COL: // this should never be seen, but if it does...
        default:
                {
                    style->changeBaseStyle(SH_STY_READ_ONLY);
                    style->changeBackground(gcm->get_color(RO_COLOR));
                }
    }
}

// get text for the cells, now depend on map for text sources
char* SerDesParameters::FetchCellText(int row, int col, Boolean useValue, Boolean isCellOp)
{
    // protect FetchCellText from non-initialized values
    if (row < 0 || col < 0)
    {
        return SHStrDup(NULL);
    }

  HSIO_SS_COLS celltype = get_cellmap_type ( row, col ); // return cell type for coord

  switch ( celltype )
    {
        case etHSIO_COUPLING_LBL:  return SHStrDup( "Coupling" );
        case etHSIO_SYNCWORD_LBL:  return SHStrDup( "Sync Word" );
        case etHSIO_COUPLING_VAL:
      {
	SharedMemory::lock shmLock;  // get semaphore
            if(IsValid())
            {
                EVP_Coupling coupling = m_pPinType->GetCoupling();
                return SHStrDup(EVO_PinType::GetCouplingName(coupling));
            }
      }
      break;
    case etHSIO_SYNCWORD_VAL:
      {
	SharedMemory::lock shmLock;  // get semaphore
            if(IsValid())
                return SHStrDup(m_pPinType->GetSyncWordString());
      }
      break;
    case etBEHAVIORFLAG_LBL :
      {
	int indx = get_cellmap_index ( row, col ); // return bfindex for coord
	if ( m_pPinType )
	  {
	    SharedMemory::lock shmLock;  // get semaphore
	    return SHStrDup( m_pPinType->GetBehaviorFlagDesc(indx) );
	  }
      }
      break;
    case etBEHAVIORFLAG_VAL :
      {
	int indx = get_cellmap_index ( row, col ); // return bfindex for coord
	if ( m_pPinType )
	  {
	    SharedMemory::lock shmLock;  // get semaphore
	    if (m_pPinType->GetBehaviorFlag(indx) )
	      return SHStrDup("on");
	    else
	      return SHStrDup("off");
	  }
      }
      break;

    }

  return SHStrDup(NULL);
}

// set text for cells
Boolean SerDesParameters::StoreCellText( int row, int col, const char* text,
                                                Boolean isCellOp, SHUndoEvent* undo /*NULL*/)
{
  HSIO_SS_COLS celltype = get_cellmap_type ( row, col ); // return cell type for coord

  switch ( celltype )
    {
        case etHSIO_COUPLING_LBL:
        case etHSIO_SYNCWORD_LBL:  break;  // Nothing to store

        case etHSIO_COUPLING_VAL:
            {
	SharedMemory::lock shmLock;  // get semaphore
                EVP_Coupling coupling = SerDesParameters::ms_defaultPinCoupling;
                int ndx = EVO_PinType::GetCouplingIndex(text);

                // Change 'coupling' only in vase of invalid user entry
                if(ndx >= 0) //  &&  EVP_COUPLING_NONE != EVO_PinType::GetCouplingValue(ndx))
                {
                    coupling = EVO_PinType::GetCouplingValue(ndx);
                }

                // Force to default coupling if inalid data received
                if (m_pPinType)
                {
                  m_pPinType->SetCoupling(coupling);
                }
//                    RedrawAll(); // make it visible
            }
            break;

        case etHSIO_SYNCWORD_VAL:
            {
              if (m_pPinType)
               {
	    SharedMemory::lock shmLock;  // get semaphore
                m_pPinType->SetSyncWord(text);
              }
            }
            break;

    case etBEHAVIORFLAG_VAL :
      {
	int indx = get_cellmap_index ( row, col ); // return bfindex for coord
	if ( m_pPinType && text )
	  {
	    if (strlen( text ) > 0 )
	      {
		SharedMemory::lock shmLock;  // get semaphore
		if ( strcmp (text,"on" ) == 0 )
		  m_pPinType->SetBehaviorFlag(indx, true);
		else
		  m_pPinType->SetBehaviorFlag(indx, false);

		RedrawAll(); // force update, other settings could change
	      }
	  }
      }
      break;
    }

  return True;
}

// add object to subpanel
void SerDesParameters::ExamineObject(void* object)
{
    m_pPinType = (EVO_PinType*)object;

    UpdateColumnWidths(False, False);

    if (m_pPinType)  // have a pintype
      {
	m_cells.clear(); // wipe the list, we may fill it up
	SharedMemory::lock shmLock;  // get semaphore
	int count = 0;
	if (IsValid()) // has hsio content, fill that in first
	  {
	    encode_cellmap ( etHSIO_COUPLING_LBL, count++ );
	    encode_cellmap ( etHSIO_COUPLING_VAL, count++ );
	    encode_cellmap ( etHSIO_SYNCWORD_LBL, count++ );
	    encode_cellmap ( etHSIO_SYNCWORD_VAL, count++ );
	  }
	if ( m_pPinType->GetNumBehaviorFlags() > 0 ) // has behavior flags
	  {
	    int nn= 0;
	    for ( nn=0; nn<m_pPinType->GetNumBehaviorFlags(); nn++)
	      {
		encode_cellmap ( etBEHAVIORFLAG_LBL, count++, nn );
		encode_cellmap ( etBEHAVIORFLAG_VAL, count++, nn );
	      }
	  }
      }
    else // no pintype, show no contents.
      {
	m_cells.clear();
      }

    // find out the number of rows we need
    // note = HEY VAL, YOU CANT HAVE ZERO ROWS - REMEMBER!

    int nn=0, needed_rows = 0;
    for ( nn=0; nn<m_cells.size(); nn++)
      if ( m_cells[nn].get_row() > needed_rows )
	needed_rows = m_cells[nn].get_row();

    needed_rows++; // add one so we can do math on it...

    int ss_rows = NRows(); // get the number of rows currently in the spreadsheet
    int cols = NCols();    // required to fill out the background color.

    // decide whether to shorten or lengthen our spreadsheet presentation
    if ( needed_rows != ss_rows )
    {
        // we have more rows than are visible than in the spreadsheet, so add more
        // rows to the spreadsheet
        if ( needed_rows > ss_rows )
        {
            InsertRows( needed_rows - ss_rows, 0, False); // ad them at row 0.
        }
        // we have less visible rows than the number in the spreadsheet, so reduce
        // the number of rows in the spreadsheet
        else if ( ss_rows > needed_rows )
        {
            if ( needed_rows != 0 )
            {
                DeleteRows(ss_rows - needed_rows, 0, False); // remove them from row 0?
            }
            else DeleteRows(ss_rows - 1,0,False); // keep only one row
        }
    }
    // now, magically, fix the size of the host widget to fit the rows.
    if (m_pPinType)
      {
	if ( IsValid() || m_pPinType->GetNumBehaviorFlags() > 0 ) // if we need too...
	  {
	    SetRowHeight(18, TRUE); // set all row heights
	    int *heights = new int [ needed_rows+20];  // storage for row heights
	    GetRowHeights( heights, 0, needed_rows+1 ); // get the row heights out of the sheet...

	    int nn=0, hx = 0;
	    for ( nn=0; nn<needed_rows; nn++ )
	      hx += ( heights[nn] + 7 ); // size of rows, plus space
	    hx += 4; // fudge factor for container height

	    XtVaSetValues( serDesScrolledWindow, XmNheight, hx, NULL); // fix the panel size
	    XtUnmanageChild (serDesScrolledWindow);
	    XtManageChild (serDesScrolledWindow);
	    XtManageChild (parameterScrolledWindow);
 	    XtManageChild (paramForm);  // and have the parameters panel update

 	    if(!GetToggle(parameterToggle)) // SPR 139899
 	        SetToggle(parameterToggle, true);

	    delete []heights;
	  }
      }
    RedrawAll();
}


/*
 * FUNCTION:    UpdateColumnWidths
 * PURPOSE:     Calculate the appropriate size of the columns and update
 *              the target area.
 */
void SerDesParameters::UpdateColumnWidths( Boolean suppressRedraw,
                                       Boolean overrideUser )
{
    // this sheet stays the same size, always.
    int minWidths[4];
    Dimension width = 17;

    // adjust the display as necessary. Start by getting the size of
    // the widget
    XtVaGetValues( GetWidget(), XmNwidth, &width,  NULL );

    minWidths[etHSIO_COUPLING_LBL]  = (int)(width * .25);
    minWidths[etHSIO_COUPLING_VAL]  = (int)(width * .25);
    minWidths[etHSIO_SYNCWORD_LBL]  = (int)(width * .25);
    minWidths[etHSIO_SYNCWORD_VAL]  = (int)(width * .25);

    SetColMinWidths( minWidths, True, 0, 4, suppressRedraw, overrideUser );
}

// return cell type for coord
HSIO_SS_COLS SerDesParameters::get_cellmap_type ( int row, int col )
{
  int nn =0;
  for ( nn=0; nn<m_cells.size(); nn++ )
    {
      if ( m_cells[nn].get_row() == row
	   && m_cells[nn].get_col() == col )
	{
	  return m_cells[nn].get_type();
	}
    }
  return etHSIO_LAST_COL;
}

// return bfindex for coord
int SerDesParameters::get_cellmap_index ( int row, int col )
{
  int nn =0;
  for ( nn=0; nn<m_cells.size(); nn++ )
    {
      if ( m_cells[nn].get_row() == row
	   && m_cells[nn].get_col() == col )
	{
	  return m_cells[nn].get_index();
	}
    }
  return -1;
}

// fill up cellmap in ExamineObject
void SerDesParameters::encode_cellmap ( HSIO_SS_COLS ct, int count, int sbfi )
{
  int row = count / 4;
  int col = count % 4;
  m_cells.push_back ( sbf_cell (ct, row, col, sbfi) );
}


//******************************************************************************
//
//        D E E P  C O M M A N D   U N D O   O P E R A T I O N
//
//******************************************************************************
//
//
/// undo operation that is intended to toggle between view states such as browser enabled/disabled
/// editor expand/collapse
deepCommandOp::deepCommandOp( int command, PinSerMapPage * sheet, int main_row, EV_String* undoData,
                              int groupId, const char * undoLabel )
: UndoOperation(sizeof(UndoOperation), groupId, undoLabel),
m_view_command(command), // what command should be run
_sheet(sheet),
m_main_row(main_row), // 1st command argument
m_undoData(undoData)
{
}

deepCommandOp::~deepCommandOp()
{
    if(m_undoData)
    {
        delete m_undoData;
        m_undoData = NULL;
    }
}
undoApplyResult deepCommandOp::Apply(UndoList* uox)
{
    // calls the sheet's custom pre apply
    // we return -1 if there is a problem
    if ( CustomPreApply() < 0 )
    {
        return UNDO_ABORT;
    }

    // issue command and then put the opposite on the stack
    if ( uox && _sheet)
    {
        // perform operation
        if( m_view_command == DEEP_PASTE_COMMAND )
        {
             if (_sheet->CustomUndoPreApply(this) < 0)
             {
                return UNDO_ABORT;
             }
             _sheet->DeepClear(m_main_row, GetGroupID(), GetLabel());
             _sheet->UpdateDisplay();
             _sheet->Unselect();
        }
        else if( m_view_command == DEEP_CLEAR_COMMAND )
        {
             if (_sheet->CustomUndoPreApply(this) < 0)
             {
                return UNDO_ABORT;
             }
             PinSerMapXMLEvtHandler * handler = (PinSerMapXMLEvtHandler *)(_sheet->GetXMLEvtHandler());
             if(handler && m_undoData)
             {
                 // causes the window notify to send the clear command to the EditTimeYesToAll cache.
                 // however, then the Continue All, Yes To All, and No To All buttons will work.
                 WNQueue noq;
                 handler->SetLabel(GetLabel());
                 handler->SetGroupId(GetGroupID());// overrides' the sheet's undo id

                _sheet->InsertMainRow(m_main_row);

                // Stuff it into the spreadsheet
                XMLParser parser(handler);
                parser.Create( NULL, "|" ); // yo! this wasn't in the help! create parser here... VG
                parser.EnableElementHandler();
                parser.EnableCharacterDataHandler();

                // internally, the parser will call the spreadsheet's SetCellText on the pin col of
                // the main row. This will intern, add a deep replace undo op
                parser.Parse(m_undoData->getSafeString(), m_undoData->length(), True);

                _sheet->UpdateDisplay(); //FlushContents();
                _sheet->Unselect();

                //psetToolApp->SetWatchCursor(False);
            }
            if (handler)
            {
                 delete handler;
                 handler = NULL;
            }
        }
        else if( m_view_command == DEEP_REPLACE_COMMAND )
         {
              if (_sheet->CustomUndoPreApply(this) < 0)
              {
                 return UNDO_ABORT;
              }
              PinSerMapXMLEvtHandler * handler = (PinSerMapXMLEvtHandler *)(_sheet->GetXMLEvtHandler());
              if(handler && m_undoData)
              {
                  // causes the window notify to send the clear command to the EditTimeYesToAll cache.
                  // however, then the Continue All, Yes To All, and No To All buttons will work.
                  WNQueue noq;

                  handler->SetLabel(GetLabel());
                  handler->SetGroupId(GetGroupID());// overrides' the sheet's undo id

                  // Stuff it into the spreadsheet
                  XMLParser parser(handler);
                  parser.Create( NULL, "|" ); // yo! this wasn't in the help! create parser here... VG
                  parser.EnableElementHandler();
                  parser.EnableCharacterDataHandler();

                  // internally, the parser will call the spreadsheet's SetCellText on the pin col of
                  // the main row. This will intern, add a deep replace undo op
                  parser.Parse(m_undoData->getSafeString(), m_undoData->length(), True);

                  _sheet->UpdateDisplay(); //FlushContents();
                  _sheet->Unselect();

              }
              if (handler)
              {
                   delete handler;
                   handler = NULL;
              }
         }

        return(UNDO_SUCCESS);
    }
    return(UNDO_ABORT);
}




#if 0
#ifndef XMLPARSER_H_INCLUDED
#include "XMLParser.h"
#endif
#endif

#ifndef XmlParse_INCLUDED
#include "expat.h"
#endif
#ifndef  _ASSERT_H
#include <assert.h>
#endif
#ifndef _STRING_H
#include <string.h>
#endif

/********************************************** Internal Parser Callbacks **/

extern "C" {

static void StartElementHandler(void* pUserData, const XML_Char* name, const XML_Char** attrs)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnStartElement(name, attrs);
}

static void EndElementHandler(void* pUserData, const XML_Char* name)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnEndElement(name);
}

static void CharacterDataHandler(void* pUserData, const XML_Char* data, int len)
{
	XMLEvtHandler* ph = static_cast<XMLEvtHandler*>(pUserData);
	ph->OnCharacterData(data, len);
}
}// end of "C" decl


XMLParser::XMLParser(XMLEvtHandler* pHandler)
{
	m_parser   = NULL;
	m_pHandler = pHandler;
}

XMLParser::~XMLParser()
{
	Destroy();
}

bool XMLParser::Create(const XML_Char* encoding, const XML_Char* sep)
{
	// Destroy the old parser.
	Destroy();

	// If the encoding or seperator are empty, then NULL.
	if (encoding != NULL && *encoding == '\0')
		encoding = NULL;
	if (sep != NULL && *sep == '\0')
		sep = NULL;

	// Create the new one, if possible, and initialise.
	m_parser = XML_ParserCreate_MM(encoding, NULL, sep);
	if (m_parser == NULL)
		return false;
	m_pHandler->OnPostCreate();

	// Set the user data used in callbacks.
	XML_SetUserData(m_parser, (void*) m_pHandler);
	return true;
}

void XMLParser::Destroy()
{
	if (m_parser != NULL)
		XML_ParserFree(m_parser);
	m_parser = NULL;
}

bool XMLParser::Parse(const char* buf, size_t len, bool isFinal)
{
	if (m_parser == NULL) return False;
	return XML_Parse(m_parser, buf, len, isFinal) != 0;
}


/******************************** Parser callback enable/disable methods **/

void XMLParser::EnableStartElementHandler(bool enable)
{
	if (m_parser == NULL) return;
	XML_SetStartElementHandler(m_parser, enable ? StartElementHandler : NULL);
}

void XMLParser::EnableEndElementHandler(bool enable)
{
	if (m_parser == NULL) return;
	XML_SetEndElementHandler(m_parser, enable ? EndElementHandler : NULL);
}

void XMLParser::EnableElementHandler(bool enable)
{
	if (m_parser == NULL) return;
	EnableStartElementHandler(enable);
	EnableEndElementHandler(enable);
}

void XMLParser::EnableCharacterDataHandler(bool enable)
{
	if (m_parser == NULL) return;
	XML_SetCharacterDataHandler(m_parser, enable ? CharacterDataHandler : NULL);
}


/*********************************** Event Handler Default Implementation **/

XMLEvtHandler::XMLEvtHandler()
{
}

void XMLEvtHandler::OnPostCreate(void)
{
}

void XMLEvtHandler::OnStartElement(const XML_Char* , const XML_Char** )
{
}

void XMLEvtHandler::OnEndElement(const XML_Char* )
{
}

void XMLEvtHandler::OnCharacterData(const XML_Char* , int )
{
}

void XMLEvtHandler::OnProcessingInstruction(const XML_Char* , const XML_Char* )
{
}

void XMLEvtHandler::OnComment(const XML_Char* )
{
}

void XMLEvtHandler::OnStartCdataSection(void)
{
}

void XMLEvtHandler::OnEndCdataSection(void)
{
}

void XMLEvtHandler::OnDefault(const XML_Char* , int )
{
}

bool XMLEvtHandler::OnUnknownEncoding(const XML_Char* , XML_Encoding* )
{
	return false;
}

void XMLEvtHandler::OnStartNamespaceDecl(const XML_Char* , const XML_Char* )
{
}

void XMLEvtHandler::OnEndNamespaceDecl(const XML_Char* )
{
}

void XMLEvtHandler::OnXmlDecl(const XML_Char* , const XML_Char* , bool )
{
}

void XMLEvtHandler::OnStartDoctypeDecl(const XML_Char* , const XML_Char* , const XML_Char* , bool )
{
}

void XMLEvtHandler::OnEndDoctypeDecl(void)
{
}



//******************************************************************************
//
//     PinSerMapXmlParser
//
//******************************************************************************

PinSerMapXmlParser::PinSerMapXmlParser(PinSerMapPage *sheet )
  : PinSerMapXMLEvtHandler(sheet),
    m_pin_string(NULL)
{
}

PinSerMapXmlParser::~PinSerMapXmlParser()
{
  _sheet = NULL;
  if(m_pin_string)
  {
      delete [] m_pin_string;
      m_pin_string = NULL;
  }
}

/**
    @param name  element tag name
    @param attrs  element attrbutes
*/
void PinSerMapXmlParser::OnStartElement(const XML_Char* name, const XML_Char** )
{
    if(!m_keep_going)
    {
        return;
    }
    if ( _sheet == NULL ) // problem ... the programmer has been non-genius like.
    {
      SetElement ( "**ERROR**" ); // pass in an element name that wont match...
      return;
    }

    SetElement ( name ); // capture name

    if ( m_element.compare ( "Rows" ) ==  0 )
    {
        m_main_row = getSelectionRow();
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )
    {
        // this will be the case if we are doing undo/redo operation
        if (m_main_row < 0) m_main_row = getSelectionRow();
        m_sub_row = -1;
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Pins" ) ==  0 )
    {
        if(m_pin_string)
        {
            delete [] m_pin_string;
            m_pin_string = NULL;
        }
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )
    {
    }
}

/**
    @param name  element tag name
 */
void PinSerMapXmlParser::OnEndElement(const XML_Char* )
{
   const char * nextElement = NULL;
   if(!m_keep_going)
   {
       return;
   }
    if ( m_element.compare ( "MainRow" ) ==  0 )
    {
        m_sub_row = -1;
        if (m_main_row >= 0) m_main_row++;
        nextElement = "Rows";

        // prepare for the next main row
        PinSerMapPage * psmsheet = (PinSerMapPage*)_sheet;
        if (m_mode == 1) psmsheet->MoveCursorDown(); // advance the selection for pastes only
    }
    else if ( m_element.compare ( "Mode" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Pins" ) ==  0 )
    {
        if(m_pin_string == NULL)
        {
            // then we need to zap the row
            _sheet->SetCellText(m_sheet_row, PIN_SM_NAME, "", m_group_id, m_label);
        }
        nextElement = "MainRow";
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )
    {
        m_sub_row++;
        nextElement = "MainRow";
        m_sheet_row++;
    }
    else if (m_element.compareNChar("Col", 3)  ==  0)
    {
        nextElement = "SubRow";
    }

    SetElement (nextElement); // clear the element name
}


void removeWhiteSpace(char *string)
{
	char *outPtr = string;
	while(TRUE) {
		if(*string == 0) {
			*outPtr = 0;
			return;
		}
		else if(*string != ' ' && *string != '\t' && *string != '\n')
			*(outPtr++) = *(string++);
		else
			string++;
	}
}

/**
    @param data  element data buffer, it will be a potentially a big
    block of text, extract only len of contained text.
    @param len number of chars used for this tag data

    And note, it will need white space removed.
*/
void PinSerMapXmlParser::OnCharacterData(const XML_Char* data, int len)
{
  int nn = 0;
  char *tbuff = new char[len+1];
  memset(tbuff, 0, len+1);
  strncpy (tbuff, data, len); // capture the data

  removeWhiteSpace (tbuff); // remove what we dont need ...

  if (strlen (tbuff) == 0 )
    {
      delete [] tbuff;
      return;
    }

  if(!m_keep_going)
  {
      return;
  }
  // if there is anything left, process it.
   if ( m_element.compare ( "Mode" ) ==  0 )
   {
       m_mode = atoi(tbuff); // insert a row??
   }
    else if ( m_element.compare ( "SheetRow" ) ==  0 )
    {
        m_sheet_row = atoi(tbuff);

        // if this is a paste, then use the ss_row that is currently selected.
        if(m_mode == 1)
        {
            getSelectionRow( m_sheet_row );
        }
        m_main_row = getMainRow(m_sheet_row);
    }
    else if ( m_element.compare ( "Rows" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "MainRow" ) ==  0 )
    {
    }
    else if ( m_element.compare ( "Pins" ) ==  0 )
    {
        if(m_pin_string)
        {
            delete [] m_pin_string;
            m_pin_string = NULL;
        }
        PinSerMapPage* psmSheet = (PinSerMapPage*)_sheet;
        m_pin_string = SHStrDup(tbuff);
        psmSheet->SetPasteMode(true);
        psmSheet->SetCellText(m_sheet_row, PIN_SM_NAME, tbuff, m_group_id, m_label);
        psmSheet->ChangeEntryCell(m_sheet_row, PIN_SM_NAME);// reset to the currently active cell
        psmSheet->SetPasteMode(false);

        // we only have to clear it on the undo as the paste set all the fields
        //if (m_main_row >= 0 && m_mode == 0)psmSheet->ClearBlock(m_main_row);
    }
    else if ( m_element.compare ( "SubRow" ) ==  0 )
    {
    }
    else if ( m_element.compareNChar("Col", 3)  ==  0)
    {
        EV_String id_string = m_element;
        id_string.removeHead(3);
        int col = atoi(id_string.getSafeString());

       // No matter how much you'd like to, we just can't use the spreadsheet's setcelltext
       // as the cells may not be visible. There is no specific undo record for these entries.
       // it is inferred from the SetCellText above.
       if (m_main_row >= 0)
       {
           PinSerMapPage* psmSheet = (PinSerMapPage*)_sheet;
           psmSheet->SetPasteMode(true);
           m_keep_going = psmSheet->SetField(m_main_row, col, m_sub_row, tbuff);
           psmSheet->SetPasteMode(false);
       }
    }

    delete [] tbuff;
    tbuff = NULL;
}


PinSerMapXMLEvtHandler::PinSerMapXMLEvtHandler(PinSerMapPage * sheet)
  : XMLEvtHandler(),
    _sheet(sheet),
    m_element(),
    m_main_row(-1),
    m_sub_row(-1),
    m_sheet_row(-1),
    m_mode(0),
    m_keep_going(True),
    m_label(NULL),
    m_group_id(0)
{
    if(_sheet)
    {
        SetGroupId(_sheet->GetGroupId());
    }
}

PinSerMapXMLEvtHandler::~PinSerMapXMLEvtHandler()
{
    SetLabel(NULL);
}
void PinSerMapXMLEvtHandler::SetLabel(const char * label)
{
    if(m_label)
    {
        delete [] m_label;
        m_label = NULL;
    }
    if(label)
    {
        m_label = SHStrDup(label);
    }
}


void PinSerMapXMLEvtHandler::SetElement( const char *str ) {  m_element = str; }

int PinSerMapXMLEvtHandler::getSelectionRow()
{
   if(_sheet == NULL){return -1;}

    int fr = 0;
    int tr = 0;
    int fc = 0;
    int tc = 0;
    if(!_sheet->SelectedCells(fr, fc, tr, tc))
    {
        if(!_sheet->EntryCell(fr, fc))
        {
            return -1;
        }
        tr = fr;
    }
    int main_row = getMainRow(fr);
    return main_row;
}

int PinSerMapXMLEvtHandler::getMainRow(int ss_row)
{
     int main_row = _sheet->getMainRow(ss_row);
     if(main_row == -1)
     {
         main_row = _sheet->getMaxMainRows();
     }
     return main_row;
}
int PinSerMapXMLEvtHandler::getSelectionRow(int& ss_row)
{
    ss_row = -1;
    if(_sheet == NULL){return 0;}

    int fr = 0;
    int tr = 0;
    int fc = 0;
    int tc = 0;
    if(!_sheet->SelectedCells(fr, fc, tr, tc))
    {
        if(!_sheet->EntryCell(fr, fc))
        {
            return 0;
        }
        tr = fr;
    }
    ss_row = fr;
    return 1;
}
void AdaptersPage::do_spreadsheet_instruments_menu( Widget widget, XtPointer client_data, XtPointer )
{
    std::intptr_t menu_select = reinterpret_cast<std::intptr_t>(client_data);
    AdaptersPage *page = NULL;
    page =(AdaptersPage *) evm_get_info_pointer(widget);
    if ( page == NULL ) return;

    switch ( menu_select )
    {
        case 2 :  /* Cut */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_cut(NULL, NULL, NULL);
            break;
        case 3 :  /* Copy */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_copy(NULL, NULL, NULL);
            break;
        case 4 :  /* Paste */
            XmProcessTraversal( page->GetWidget(), XmTRAVERSE_CURRENT);
            edit_paste(NULL, NULL, NULL);
            break;
        default:
            break;
    }
}



