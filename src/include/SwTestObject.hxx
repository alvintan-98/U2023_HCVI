////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
// Copyright (C) LTX 2004


#ifndef SW_TEST_OBJ_HXX
#define SW_TEST_OBJ_HXX

#include <Xm/Xm.h>

#include <stdio.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/time.h>

#include <X11/IntrinsicP.h>
#include <X11/StringDefs.h>
#include "expat.h"

class SheetTestObject;
class SwTestObject;
class TabTestObject;

// will this chunk size limit any one element to 8k??
#define CHUNK_SIZE  8192

// default size of argument array is TEST_MAX_NUM_ARGS
#define TEST_MAX_NUM_ARGS 9

#define CLIENT_TIME_OUT 300
#define SERVER_TIME_OUT 200
#define SERVER_PORT 12741
#define MAXDATASIZE 4098

typedef enum {
    CH_INIT_STATE = 0,
    CH_OPEN_STATE
} CHANNEL_STATE;

// tag strings:

#define CONTROL_CONTEXT_TAG "control"
#define READ_CONTEXT_TAG "read"
#define ID_TAG "id"
#define CODE_TAG "code"
#define ITEM_TAG "item"
#define INFO_TAG "info"



#define QUERY_TAG "query"
#define COMMAND_TAG "command"
#define SUBJECT_TAG "subject"
#define WIDGET_TAG "widget"
#define TYPE_TAG "type"
#define NAME_TAG "name"
#define LABEL_TAG "label"
#define ARG_TAG "arg"
#define MINOR_TAG "minor"
#define ATTRIBUTE_TAG "attribute"

enum query_tags
{
    QUERY_COMMAND,
    QUERY_MINOR,
    QUERY_SUBJECT,
    QUERY_WIDGET,
    QUERY_TYPE,
    QUERY_NAME,
    QUERY_NAME_CONTINUE,
    QUERY_LABEL,
    QUERY_LABEL_CONTINUE,
    QUERY_ARG,
    QUERY_ARG_CONTINUE,
    QUERY_ATTRIBUTE,
    QUERY_RESPONSE,
    QUERY_ERROR,
    QUERY_NONE           /////////////////// nada thing

};

enum RES_TYPE {
    DIM_RES,
    POS_RES,
    STR_RES,
    CHAR_RES,
    INT_RES,

    // Spreadsheet widget value types
    SS_VALUE,
    // matrix_frame value types
    MF_VALUE
};

enum ATTRI_LEVELS {
    NO_ATTRIBUTE = 0,
    DEBUG_ATTRIBUTE_1,
    DEBUG_ATTRIBUTE_2,
    DEBUG_ATTRIBUTE_3
};

enum FID_UTIL_IDS {
    FID_UTIL_NONE = 0,
    FID_UTIL_PRINT_TREE,
    FID_UTIL_LIST,
    FID_UTIL_WIDGET_TREE,
    FID_UTIL_RESOURCE_LIST,
    FID_UTIL_IS_FOCUSED,
    FID_UTIL_GADGET_POSITION,
    FID_UTIL_LIST_ITEM_POSITION,
    FID_UTIL_TRANSLATE_COORDS,
    FID_UTIL_SET_DEBUG,
    FID_UTIL_WINDOW_LIST,
    FID_UTIL_WINDOW_ID,
    FID_UTIL_CHECK_WIDGET,
    FID_UTIL_LAST
};

enum FID_RES_IDS {
    FID_RES_NONE = 0,
    FID_RES_GET_VALUE,
    FID_RES_LIST,
    FID_RES_LAST
};

enum GART_ERR_CODE {
    GERR_NO_ERROR   = 0,

    // syntax errors
    GERR_SYN_WIDGET = 202,
    GERR_SYN_TEST_OBJ = 203,
    GERR_SYN_ID = 204,
    GERR_SYN_MINOR = 205,
    GERR_SYN_REQUEST = 206,
    GERR_SYN_INV_ARG = 207,
    GERR_SYN_UNNAMED_WIDGET = 208,
    GERR_SYN_INV_TYPE = 209,

    // operational errors
    GERR_NOT_VISIBLE = 500,
    GERR_NOT_SUPPORTED = 501,
    GERR_NOT_FOUND = 502,
    GERR_EMPTY = 503,
    GERR_UNKNOWN = 999
};

extern XtIntervalId swto_InputId;

typedef struct {
    GART_ERR_CODE error_code;
    const char * error_code_str;
    const char * error_message;
} GART_ERROR;

extern GART_ERROR error_table[];

typedef struct {
    const char * id;
    const char * name;
    RES_TYPE type;
} RES_RECORD;

extern RES_RECORD resource_table[];
extern RES_RECORD spreadsheet_table[];

/// prints the widget tree to standard out
extern void print_widget_tree ( FILE *, Widget wid, int indent );
extern void print_indent(FILE* fout, int indent);
extern void print_widget( FILE *fout, Widget wid, int indent );


class SwBase
{
private:
     int last_used;        // index of the last non-NULL index
     int number_valid;     // number of non-NULL entries

     virtual int grow_array ( int needed_size );  // request array resize, all
         // internal statistics are not updated

   protected :

     void **void_ptr;      // array of pointers
     int void_ptr_length;  // length of pointer array
     int grow_by;          // resize increment

     virtual void calculate_internals(); // gen last, and # valid

     virtual void swap_index ( int index1, int index2 );  // swap pointers

     virtual void clear_index ( int at_index );  // disappears "at_index" and doesnt
           // make any index adjustments. Old contents if not NULL are overwritten.

     virtual void remove_index ( int at_index );  // disappears "at_index" and adjusts
           // all following entries up one index.

     virtual void set_index ( int at_index, void* pointer = NULL );  // replaces
           // "at_index" with the passed pointer, old contents is overwritten (lost)
           // It will resize the array only if at_index > length of the array.

     virtual int contract_array();  // get rid of empties at the end of the array
         // if possible, returns True if it succeeded.

     virtual void compress_array();  // readjusts indexes so there are no NULLs.
         // will adjust #valid, last used variables, if necessary.

     virtual int remove_duplicates(); // searches array for duplicate pointers
         // and removes duplicates if any are found, returns True if it found
         // any, then internal stats will be updated.

   public :


     virtual void set_grow_size ( int increment = 5 ); // sets grow_by sizing

     virtual int get_array_length() const;  // returns pointer array size

     virtual int get_last() const;   // get last non-NULL pointer index

     virtual int get_grow_size() const;  // returns grow_by

     virtual int get_non_null() const;   // returns number of non-null indexes

     virtual void invert_array();  // flips valid index smallest to largest.

     virtual int append_array ( SwBase *append_array = NULL );  // append
           // entire array at the end of the local array.

     virtual int merge_array ( SwBase *append_array, int start_index,
        int end_index, int place_at );  // more options to merge two arrays

     virtual SwBase *sub_array ( int from_index, int to_index ); // returns a
          // subsection of the list, copies pointers values only.

     virtual void *get_index ( int at_index ); // returns void pointer for "at_index"
           // will not resize array, will return NULL is index outside of the array is
           // entered.

     virtual const void *get_index ( int at_index ) const; // returns void pointer for "at_index"
           // will not resize array, will return NULL is index outside of the array is
           // entered.

     virtual void insert_index ( int at_index, void* pointer = NULL ); // inserts
           // pointer at index with the passed pointer moves following entries down 1
           // It may resize the array, if necessary.

     virtual void move_index ( int at_index, int to_index );  // takes "at_index" and
           // it inserts it at "to_index", then the array is adjusted to fill holes.
           // and pushes all entries down by 1. Will resize array if necessary.

       // If the_duplicate is given, don't look for the same address in the array
       virtual void append_tail( void* the_ptr = NULL, int the_duplicate = 0 );

       // search the first empty slot and place in that slot, otherwise append
       // the tail.  If the_duplicate is given, don't look for same address in
       // the array
       virtual int  insert_at_empty( void* the_ptr = NULL, int the_duplicate = 0 );

       // replace the index with the_ptr given.  If the_duplicate is given, don't
       // look for same address in the array.  However, if no duplicate, will
       // return the found index and ignore the_index given.
       virtual int  insert_at( int the_index, void* the_ptr = NULL, int the_duplicate = 0 );

       // returns the pointer at index and null out that pointer as well.
       virtual void* get_N_null_out_index( int the_index );

       // Move all item starting from the_from till the last item in the array,
       // and put it in the head of the array.  Ex: Array of 5 items, and the
       // from is 2.  Then item 2 is at 0, 3 at 1, 4 at 2, 0 will be at 3, and 1
       // will be at 4 -- the from is the index of the array
       virtual void move_to_head_of_array( int the_from );

       // null out the pointer in the index given
       virtual void null_out_index( int the_index );
       virtual int  find_index( const void* the_ptr = NULL ) const;
       virtual void** get_void_ptr( void ) const;

     virtual void DebugDump();  // view into internals

     virtual void do_sort ( int (*compar)(const void *, const void *) ); // 7-10-02 VG

     SwBase( int the_increment );

     SwBase();
     virtual ~SwBase();

};

class WidgetNode
{
private:
    char * type;
    char * name;
    char * label;
public:
    WidgetNode();
    ~WidgetNode();

    void SetType(char * element);
    void SetLabel(char * element);
    void SetName(char * element);


    void AppendLabel(char * element);
    void AppendName(char * element);


    const char* GetType() {return type;}
    const char* GetLabel() {return label;}
    const char* GetName() {return name;}
    Boolean Matches (Widget wid);

    void DebugDump();

};

class WidgetBase : public SwBase
{
   protected :

     WidgetNode *alloc_widget( );  // create a node
     void dealloc_widget ( int at_index );

   public :

     WidgetBase( int the_increment );

     WidgetBase();
     ~WidgetBase();
     void SetType(char * element, int at_index);
     void SetLabel(char * element, int at_index);
     void SetName(char * element, int at_index);
     void AppendWidget();
     WidgetNode * GetLastWidget();
     void DebugDump();
     Widget FindWidget(Widget w, int at_index);


};

class ArgNode
{
private:
    char * argString;

public:
    ArgNode();
    ArgNode(char * arg_str);
    ~ArgNode();

    const char* GetArg() {return argString;}
    void AppendArg(char * element);
};

class ArgBase : public SwBase
{
   protected :

     ArgNode *alloc_arg( char * arg_str );  // create a node
     void dealloc_arg ( int at_index );

   public :

     ArgBase( int the_increment );
     ArgBase();
     ~ArgBase();

     void AppendArgData(char *arg);
     void AppendArg(char *arg);
     const char* GetArg(int at_index);
     void DebugDump();
};

class WindowBase : public SwBase
{

   protected :

     Window *alloc_wid( Window id );  // create a node
     void dealloc_wid ( int at_index );

   public :

     WindowBase( int the_increment );

     WindowBase();
     ~WindowBase();
     void Insert(Window id);
     void RemoveDuplicate();

};

class SheetBase : public SwBase
{
   protected :

     SheetTestObject *alloc_sto( SheetTestObject* sto ) {return sto;}  // create a node
     void dealloc_sto ( int at_index );

   public :

     SheetBase( int the_increment ):SwBase(the_increment){};
     SheetBase(){};
     ~SheetBase();
     void Insert(SheetTestObject * sto);
     SheetTestObject * GetSto(Widget widget);
};

class TabBase : public SwBase
{
    protected :

      TabTestObject *alloc_tto( TabTestObject* tto ) {return tto;}  // create a node
      void dealloc_tto ( int at_index );

    public :

      TabBase( int the_increment ):SwBase(the_increment){};
      TabBase() {}
      ~TabBase();
};

class WidgetTree; // forward declare this so we can get our tree

class WidgetTreeNode
{
    private:
        WidgetTree * children;

        //<name></name><type></type><titile></title><label></label>
        char * xml_str;
        int xml_size;

        // {TYPE=>,NAME=>,LABEL=>,TITLE=>}
        char * perl_str;
        int perl_size;

    public:
        WidgetTreeNode(char * n, char *ty, char * tl, char * lb);
        ~WidgetTreeNode();
        WidgetTree * GetChildren(); // makes it if NULL
        int GetXMLSize();
        void GetXMLStr(char *buffer);
        int GetPerlSize();
        void GetPerlStr(char *buffer);
};

class WidgetTree : public SwBase
{
    protected:
        WidgetTreeNode * alloc_node( char * n, char *ty, char * tl, char * lb );
        void dealloc_node( int at_index );

    public:
        WidgetTree( int the_increment ):SwBase(the_increment){};
        WidgetTree(){};
        ~WidgetTree();
        void Insert( WidgetTreeNode * node );
        void Append( WidgetTreeNode * node );

        void GetXMLStr(char ** );
        int GetXMLSize(); // returns the number of bytes needed to represent as xml
        int GetPerlSize(); // returns the number of bytes needed to represent as perl array of hashes
        void GetPerlStr(char **);

        void GetDecendents ( Widget wid );
        void GetAncestors ( Widget top, Widget wid );

};

class TestData
{
    private:

        // test data from xml string
        query_tags      m_query_context; // what are we doing NOW?
        WidgetBase*     m_widget_base;  // subject
        ArgBase*        m_arg_base;         // args
        char *          m_command;
        char *          m_minor;
        char *          m_attribute; // attributes

        // SETS - the only way to publically set is to
        // do the start_element/xml_value/end_tag sequence.
        virtual void set_command(char * element);
        virtual void set_minor(char * element);
        virtual void set_attribute(char * element);
        virtual void append_widget();
        virtual void set_widget_type(char * element);
        virtual void set_widget_name(char *element);
        virtual void set_widget_label(char *element);

        virtual void append_arg(char * arg);

    public:

        TestData();
        virtual ~TestData();

        virtual void start_tag(const char *el, const char **attr);
        virtual void end_tag(const char *el);
        virtual void xml_value(const char *txt, int txtlen);


        const char * GetArg(int which);
        const char * GetCommand() { return m_command;}
        const char * GetMinorCommand() {return m_minor;}
        const char * GetAttributeStr() { return m_attribute;}
        void DebugDump();
        Widget FindWidget(Widget w);
};


class Channel
{
    private:
        XtAppContext m_app;
        Display * display;

        int sockfd;
        fd_set master;   // master file descriptor list
        fd_set read_fds; // temp file descriptor list for select()
        int fdmax;        // maximum file descriptor number

        CHANNEL_STATE m_state;
        SwTestObject *m_runtest;

       // set the current state and return the previous state
        CHANNEL_STATE setState(CHANNEL_STATE state);

        void writeTestResponse(char *response_string);

        // if test data is test data message, then do the
        // registered run test function. otherwise, return error
        // string
        char * runTest(TestData* test_data);

        // STATIC HELPERS

        void do_test_event();


    protected:
        static int       verbose; // 0 means don't print progress strings.

    public:
        // initializes our channel to the control state
        Channel(XtAppContext app, SwTestObject *testObj);

        // close down all channels and clean up
        ~Channel();
        int read_msg(char ** resp_msg);
        int send_msg(char *msg);

        // get the channel state.
        CHANNEL_STATE GetChannelState() { return m_state;}

        int IsConnected() { return GetChannelState() == CH_OPEN_STATE;}
        int Connect();

        void SetVerbose(int v) {verbose = v;}
        int GetVerbose() { return verbose;}
        void Disconnect();
        static void TimerLoopHandler( XtPointer client_data, XtIntervalId *);
};

// so far the largest string to be replace is
// "&quot;" or 6 characters
#define LARGEST_REPLACE 6

// escape a char string - remove &<>" and replace with escape codes
// caller must delete returned string
char *XMLEscape(const char *pstr);
// this is our abstract class to wrap the matrix frame and
// the LTX Spreadsheet test object handling
class SheetTestObject
{
protected:
    Widget sheet_widget;
     SwTestObject * swto;

    virtual GART_ERR_CODE getEntryCell( TestData * , char **  ) = 0;
    virtual GART_ERR_CODE getCellCoords( TestData * , char **  ) = 0;
    virtual GART_ERR_CODE getCellText( TestData * , char **  )  = 0;
    Widget getWidget() { return sheet_widget; }

public:
    SheetTestObject(  SwTestObject * swTest, Widget sheetWidget);
    virtual ~SheetTestObject();
    virtual Boolean ItsMe( Widget widget ) { return (sheet_widget == widget);}
    virtual GART_ERR_CODE DoSheet( TestData *, char ** ) = 0;
};


// this is our abstract class to wrap the evm_tab_manager. It's done similarly
// to the sheet object. The default derived class is LTXTabTestObject
class TabTestObject
{
protected:
    SwTestObject * _swto;

    // tab manager recognizes these things

    // get selected tab number
    virtual GART_ERR_CODE getSelectedTab(TestData * , char ** ) = 0;

    // get the number of tabs
    virtual GART_ERR_CODE numTabs(TestData * , char ** ) = 0;

    // given tab number, get tab string
    virtual GART_ERR_CODE getTabText(TestData * , char ** ) = 0;

    // given tab number, get tab location
    virtual GART_ERR_CODE getTabCoords(TestData * , char ** ) = 0;

    // given tab string, get tab number
    virtual GART_ERR_CODE getTabNumber(TestData * , char ** ) = 0;

    // get location of close box
    virtual GART_ERR_CODE getCloseCoords(TestData * , char ** ) = 0;

    // given tab number, is tab sensitive
    virtual GART_ERR_CODE isSensitive(TestData * , char ** ) = 0;

    virtual Widget getWidget() = 0;

public:
    TabTestObject(  SwTestObject * swTest) { _swto = swTest;}
    virtual ~TabTestObject() {};
    virtual Boolean ItsMe( Widget ) { return False;}
    virtual GART_ERR_CODE DoTab( TestData *, char ** ) = 0;
};


class SwTestObject
{
    protected:
        Widget           parent; // needed for NameToWidget
        char *           program_name;
        Channel *        test_channel;
        SheetBase *      sheet_base;
        TabBase *        tab_base;

        static int       verbose; // 0 means don't print progress strings.

        // does the widget support/have this resource?
        virtual int has_resource ( Widget widget, const char *resource_name );

        // looks up the resource in the resource table using search_resource_table
        // and uses the returned res record to call the appropriate GetXXValue
        // function
        virtual GART_ERR_CODE get_resource_value( Widget wid, const char *resource_name,
                                                  char ** value );

        // starting at Widget w, fill the WindowBase for all of the
        // windows below.
        virtual void window_list( WindowBase * pb, Widget w );

        // utility command handlers
        virtual const char * get_utility_func(int id);
        virtual int get_utility_id(const char * resource_name);
        char * get_utility_list();

        // resource command handlers
        const char * get_resource_func(int id);
        int get_resource_id(const char * resource_name);
        char * get_resource_list();

        // finds the target resource and returns a copy of the resource_type
        // string. caller must delete [] returned string. Returns NULL if
        // error or named resource is not found.
        char * get_resource_type( Widget widget, const char *resource_name );

        // frees the internals of the block array. caller should then free the
        // block array using XtFree.
        void free_block_array(XmSecondaryResourceData* block_array, int num_blocks);

        // generic function for searching the widget for the given resource name.
        // it looks in the widget's resource, constraint, and secondary lists. If
        // found in the resource or constraint lists, then the block_array is null
        // caller must then free the returned resource list. If found in the secondary
        // list, both the resource list and the block list are returned. caller
        // must use free_block_array to first free the contents of the block and
        // then the block itself using XtFree, DO NOT free the resource list as
        // this is freed by free_block_array
        void find_resource( Widget widget, const char *resource_name,
                            int* res_index_ptr, XtResource** res_list_ptr,
                            int *num_blocks_ptr,
                            XmSecondaryResourceData** block_array_ptr );

        // gets the position of the item in the selectionbox's list
        virtual GART_ERR_CODE getListItemPosition( Widget selection_box,
                                                   TestData * td,
                                                   char ** result_string);


        // gets the position of the item in the scrolled window's list
        virtual GART_ERR_CODE getScrolledItemPosition( Widget Scrolled_window,
                                                       TestData * td,
                                                       char **result_buffer );

        // helper function to install guispy. traverses the parent widget
        // until it finds the help pulldown menu returns NULL if not found
        Widget find_help(Widget w);

        // if there is a help putlldown, it appends a GUISpy Lite push button
        // with the F9 accelerator to toggle to guispy mode.
        void install_guispy();

        static void LtxGuiSpy( Widget, XtPointer client_data, XtPointer );


public:
        // initializes our test object. top_widget is considered the
        // parent for any internal calls that require a parent.
        SwTestObject(XtAppContext app, const char * name, Widget top_widget = NULL);

        // close down all channels and clean up
        virtual ~SwTestObject();

        virtual Widget GetParent() { return parent;}

        // parse the complete xml_string and put the data into the
        // returned TestData object. The calling funtion is responsible
        // for deleting the returned TestData Object.
        virtual TestData *  Parse(char * xml_string);

        // perform the desired command given the TestData. The returned
        // string is appropriate for sending to the calling program. The
        // calling function is responsible for deleting the returned
        // string.
        virtual char * Command(TestData *td);

        // get the window id of the target widget. Returns 0 if no
        // id.
        virtual GART_ERR_CODE GetWindowId( TestData *td,
                                                    char **value);

        virtual GART_ERR_CODE GetGadgetPosition( TestData * td,
                                                 char **result_buffer);

        // gets the position of the item in the selectionbox's list or
        // scrolled window's list... there's a difference
        virtual GART_ERR_CODE GetListItemPosition( TestData * td,
                                                   char ** result_string);

        // gets the target value as specified by resource_name from the
        // target widget as specified by widget_name. in0 and in1 both
        // specify any necessary arguments. If no error occurred, the resulting
        // string (value) is appropriate for sending to the calling program.
        // The calling function is responsible for deleting the returned string.
        // Otherwise, the calling function must create the appropriate error
        // string using the returned error code. Calls the appropriate GetXXXValue
        // helper function to get the appropriate data.
        virtual GART_ERR_CODE GetValue( TestData * td, char **value);

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a Dimension data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetDimensionValue( Widget wid, const char * resid_name,
                                                 char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a Position data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetPositionValue( Widget wid, const char * resid_name,
                                                char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a int data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetIntValue( Widget wid, const char * resid_name,
                                           char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a char* data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetCharValue( Widget wid, const char * resid_name,
                                            char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a XmString data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the caEntryCelllling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetXmStringValue( Widget wid, const char * resid_name,
                                                char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a KeySym data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetKeySymValue( Widget wid, const char * resid_name,
                                                char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a flow data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetFloatValue( Widget wid, const char * resid_name,
                                             char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a Bool or Boolean data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetBoolValue( Widget wid, const char * resid_name,
                                            char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a short data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetShortValue( Widget wid, const char * resid_name,
                                             char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a unsigned char data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetUnCharValue( Widget wid, const char * resid_name,
                                              char **value );

        // gets the target value as specified by resource_name from the
        // target widget as specified by wid. The resource_name is expected to
        // be a Cardinal data type and is from the name field of the resource_table.
        // If no error occurred, the resulting string (value) is appropriate for
        // sending to the calling program and the calling function is responsible
        // for deleting the returned string. Otherwise, the calling function must
        // create the appropriate error string using the returned error code.
        virtual GART_ERR_CODE GetCardinalValue( Widget wid, const char * resid_name,
                                                char **value );

        virtual GART_ERR_CODE DoUtil( TestData * td, char **value);

        // derived classes can support their own minor commands by overriding
        // this funtion. This is called with the "tool" major command
        virtual GART_ERR_CODE DoToolSpecific ( TestData *, char **)
                                               { return GERR_SYN_REQUEST;}

        // derived classes can support their own minor commands by overriding
        // this funtion. This is called with the "sheet" major command
        virtual GART_ERR_CODE DoSheet ( TestData *, char **)
                                               { return GERR_SYN_REQUEST;}

        // derived classes can support their own minor commands by overriding
        // this function. This is called with the "tab" major command
        virtual GART_ERR_CODE DoTab ( TestData *, char **)
                                                { return GERR_SYN_REQUEST;}

        virtual GART_ERR_CODE PrintWidgetTree( TestData * td );
        virtual GART_ERR_CODE GetWidgetTree( TestData * td, char **buff );
        virtual GART_ERR_CODE GetXResourceList( TestData * td, char **buff );
        virtual GART_ERR_CODE IsFocused( TestData * td, char **value );

        // manage the underlying test data
        virtual TestData *  newTestData();
        virtual void        zapTestData(TestData *td);

        // MakeResponseString is the most basic return string
        // function. It creates an xml response string from the data
        // passed in. Caller is responsible for releasing string.
        static char *MakeResponseString( const char* context,
                                         const char* result,
                                         const char* result_id,
                                         const char* item_str = NULL,
                                         const char* response = NULL,
                                         const char* response_str = NULL );

        // create an xml success response string where the context is
        // read, the code will be '0' and the info will not be included.
        // response_str is expected to be wrapped in <item></item> pairs
        // as required.
        static char *MakeSuccessString( const char* response_str );

        // create an xml error string where code will be error_code and the
        // and info is from the gart error table or the over_ride string if
        // provided.
        static char *MakeErrorString( const char* context, int error_code,
                                      const char *over_ride = NULL );

        // find the error record for the given error_code.
        static GART_ERROR * GetError(int error_code);
        // what is our name?
        const char* GetName() { return program_name;}

        // support for guispy lite
        void  do_guispy();


        friend class SheetTestObject;

};

#endif
