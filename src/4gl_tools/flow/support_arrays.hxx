//
// started 9-18-93 VG

#ifndef _HEADER_ARRAY_
#define _HEADER_ARRAY_

#ifndef _POINTER_BASE_
#endif

#include <NewFlow.hxx>

#define FT_COL_NAME -1
#define FT_COL_NODE_TYPE 0
#define FT_COL_MAJOR_ID 1
#define FT_COL_CUM_TIME 2
#define FT_COL_EXITED_PORT 3
#define FT_COL_METHOD 4
#define FT_COL_SW_BIN 5
#define FT_COL_HW_BIN 6
#define FT_COL_COUNT 7
#define FT_COL_CAL_MODE 8
#define FT_COL_CAL_STATE 9
#define FT_COL_CAL_FILE 10
#define FT_COL_CAL_ID 11
#define FT_COL_EXIT_PORTS 12
#define FT_COL_SPECS 13
//SPR152088 11.03.2014 Lidia Remove Count and Cumulative ToggleButton
#define FT_COL_EPORT_SITECOUNT 14
#define FT_COL_EPORT_INTERVAL 15
#define FT_COL_EPORT_ACTION 16
#define FT_COL_EPORT_LOCAL_RUN 17
#define FT_COL_ENTRY_TYPE 18
#define FT_COL_STATE 19
#define FT_COL_INTERNAL_TIME 20
#define FT_COL_BIN_NAME 21
#define FT_COL_FLOWNODE_NAME 22
#define FT_COL_OBJECT_NAME 23
#define FT_COL_FLOWNODE_EXIT_EXPR 24
#define FT_COL_ENABLE_ID 25  // 145634 vsargsya 2013-06-04
#define FT_COL_SYNC_POINT 26 // add Sync Point column SPR146034 Lidia 30.10.2013
#define FT_COL_ALIGNMENT_POINT 27

class flow_col
{
private:
    int         reason;      // what does it represent ??
    BaseSymbol* internal_bs; // for spec mode ...
    int         port_number; // for exit port mode
    int         selected;    // select it, anyone ?
    char        title[80];   // for row -1

public:
    flow_col(int col_reason)
    {
        reason      = col_reason;
        internal_bs = NULL;
        selected    = 0;
        title[0]    = 0;
    }
    ~flow_col() { internal_bs = NULL; }
    void        set_basesymbol(BaseSymbol* bs) { internal_bs = bs; }
    BaseSymbol* get_basesymbol() { return internal_bs; }
    void        set_select(int value) { selected = value; }
    int         get_select() { return (selected); }
    char*       get_title() { return (title); }
    void        set_title(const char* string) { strcpy(title, string); }
    void        set_portnumber(int number) { port_number = number; }
    int         get_portnumber() { return (port_number); }
    void        set_reason(int col_reason) { reason = col_reason; }
    int         get_reason() { return (reason); }
};

class header_array : public pointer_base
{
protected:
    flow_col* alloc_flow_col(int col_reason); // create a node
    void      dealloc_flow_col(int at_index);

public:
    header_array();
    ~header_array();
    void clear_array();

    void        select_flow_col(int position, int sel);
    void        clear_flow_col_selects();
    flow_col*   get_flow_col(int position);
    void        insert_flow_col(int position, int col_reason);
    void        set_flow_col(int position, int col_reason, const char* title = NULL, int portnumber = 0);
    void        remove_flow_col(int position);
    void        set_flow_col_reason(int position, int col_reason);
    void        set_flow_col_title(int position, char* title);
    void        set_flow_col_basesymbol(int position, BaseSymbol* bs);
    int         get_flow_col_reason(int position);
    char*       get_flow_col_title(int position);
    int         get_flow_col_portnumber(int position);
    BaseSymbol* get_flow_col_basesymbol(int position);

    void DebugDump() const;
};

class flow_row
{
private:
    EVO_FlowNode* internal_fn;
    int           selected;

public:
    flow_row(EVO_FlowNode* afn)
    {
        internal_fn = afn;
        selected    = 0;
    }
    ~flow_row() { internal_fn = NULL; }
    EVO_FlowNode* get_node() { return internal_fn; }
    void          set_select(int value) { selected = value; }
    int           get_select() { return (selected); }
    const char*   get_node_string(int column, int expr_value = 0, int portnum = 0, BaseSymbol* basesym = NULL, int site_number = 1);
    void          set_node_string(int column, int portnumber = 0, const char* string = NULL, BaseSymbol* basesym = NULL, int site_number = 1);
};


#endif
