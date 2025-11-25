// StatusDisplay.hxx
// Editor/Debugger Textual Status Page Class


#ifdef ClassDoc

NAME

    StatusPage

DESCRIPTION

    The StatusPage class is designed to be instantiated once for each
    Editor/Debugger session.  It provides an external definition 'status_page'
    which is the address of the status page object to be used throughout
    Editor/Debugger and plot code.


*****************************************************************************

NAME

    StatusPageGroup

DESCRIPTION

    Each instance of StatusPageGroup represents one group stored by the
    status_page.  The StatusPage class stores a list of groups and the address
    of the current group. 

REVISION HISTORY
    02-07-01    bji     Added memorization and hardware setup access.
    00-01-11    pal     Added save_geometry()
    97-02-18    sgorin  SPR 9749 - Add print_text(), to print the pad in text mode.
    14-Feb-96   pk      spr #8050 - save scrollbar widget pointer in StatusPage
                            to enable more intelligent scroll control when adding
                            variables to the status page
    01-Dec-94   alb     added setCurrentPage inline
    21-Nov_94   alb     added non-member prototype sd_dpm_msg
    13-Oct-94   alb     added prototype for recreateInitialGroup, inline
                        notifyOnChange()
    17-Aug-94   alb     added prototype for graph_number_to_symbol and
                        variable_name_to_symbol
    15-Aug-94   alb     added prototype for index_info
    13-Aug-94   alb     add prototype for graph_info_to_symbol
    05-17-94    alb     fixed some gnu problems
    05-17-94    alb     Added prototype for setSensitivity
    04-26-94	bsa	Added a couple of tic marks to close off strings
			in the big comment above because the gnu compiler
			is simply too stupid to ignore strings, quote,
			and tic marks within comments or #ifdef areas.
    04-25-94    alb     added reTitle(), reMap()
    04-21-94    alb     changed return type of addLine to COUNT and added
                        XmTextPosition parameter to updateText; added
                        scrollPosition method
    04-20-94    alb     Added doCommand method
    1-10-93     alb     Created

#endif // ClassDoc  

#ifndef STAT_DISP_HXX
#define STAT_DISP_HXX

#include <util/ltx_trans_path.h>
#include <stdio.h>
#include <stdlib.h>
#include <X11/Xatom.h>
#include <Xm/MainW.h>
#include <Xm/RowColumn.h>
#include <Xm/Text.h>
#include <Xm/PanedW.h>
#include <Xm/Form.h> 
#include <Xm/AtomMgr.h> // gnu requires
#include <Xm/Protocols.h>
#include <list>

#include "include/htmlpad.hxx"
#include "include/sd_line_rec.h"

#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"
#include "include/util.h" 
#include "include/token.h"
#include "include/statpage.h"
#include "include/comline.h" 
#include "include/max_line_size.h" 
#include "include/sd_line.h" 
#include "include/ipc_msg.hxx"
#include "include/stat_disp_sup.h"
#include "include/edsubs.h" 
#include "include/stat_disp.h" 
#include "include/debugger.h"
#include "include/streq.h"
#include "editor_if.hxx" 
#include "include/filename.hxx"

#include "include/interface.hxx"
#include "include/bpagemgrw.hxx"
#include "include/tpad.hxx"
#include "include/plot.h"         
#include "include/plot_area.hxx"  
#include "include/plot_pad.hxx" 
#include "include/plot_subs.h"
#include "include/ll.hxx" 
#include "include/list.hxx"      
#include "include/text_widget_strm.hxx"
#include "include/html_widget_strm.hxx"
#include "sdlinks.hxx"
                        
#define MAXSDVARBUF 100000

typedef SDBUF ED_GROUP;

enum HwMenuState {SD_HW_DEFAULT, SD_HW_SHOW_ALL, SD_HW_SHOW_HIDDEN};

/////////////////////////////////////////////////////////////////////////
//                        StatusPageGroup Class                        //
/////////////////////////////////////////////////////////////////////////

// HW_DATA Struct - Node in hw add command list
struct HW_DATA
{
  char name[100];              // Stored hardware name  
  char chan[6000];             // String of Channels desired
  char pin[1000];              // String of Pins desired
  char list[6000];             // List of valid channels
  int tmid;
  
  // char headercolor[20];     // Assigned Header color
};

class StatusPageGroup : public LIST_ELEM
    {
      TEXT *group_name;             // name of the group
      WORD group_type;              // type: SD_PLOT, SD_HTML, SD_TEXT, SD_UNDEFINED
      ED_GROUP *group_pointer;      // address of group as known to debugger
      PLOT_ID plot_id;              // plot_info address as known to debugger
      BOOL multisite_flag;          // True if multisite variables have been added
      BOOL show_grid;               // True if we want to show the grid
      BOOL use_html_grouping;       // True if we want to use html grouping
      SD_LINE_REC *group_memorized; // If memorized, points to the saved text list for comparison

      std::list<HW_DATA*> hw_table; // A linked list of HW_DATA nodes for currently added extm HW

      char pin_setup[500];           // Pin setting
      char chan_setup[10000];        // Channel setting 
      char full_channel_list[10000]; // compiled chan list from chan/site/pin settings


      /////////////////////////////////////////////////////////////////////////
      //  public methods/data
      /////////////////////////////////////////////////////////////////////////
    public:

    CTOR StatusPageGroup (TEXT *name = NULL, ED_GROUP *ptr = NULL, 
                          WORD type = SD_UNDEFINED, PLOT_ID pid = NULL);    

    // gnu wants virtual 
    virtual DTOR ~StatusPageGroup ();

    // Status Display Hardware Settings 

    void add_to_hw_list(char* hw_name, char* hw_chan, char* hw_pin, int tmid);
    void del_from_hw_list(char* hw_name);
    void initialize_hw_node(HW_DATA* hardware); 
    std::list<HW_DATA*>::iterator find_hw_iter(char* hardware);
    HW_DATA* find_hw_name(const char* hardware);

    void free_hw_table();
    int  num_hardware_entries();
    void set_hw_data(HW_DATA* hw, char* hw_name, char* hw_chan, char* hw_pin, int tmid);
    void update_hw_channel_lists(BOOL skip_refresh=FALSE);

    int get_tmid(const char* hardware);
    const char* get_chan_settings(const char* hardware);
    const char* get_pin_settings(const char* hardware);
    const char* get_list_settings(const char* hardware);

    const char* make_full_chan_list(const char* hw_name);  // calls get_full_chan_list using internals
    void make_full_chan_list_all_hw();
    void update_full_chan_list(char* hw_name);  
    void del_from_chan_list(int chan, char* hw_name); 

    void dump_hw_table(FILE* file);        // dump the contents of the hardware_table (debugging)      

    void set_chan_setup(char* list, char* hw);
    void set_pin_setup(const char* list, const char* hw);
    void set_site_setup(const char* list); 
    char* get_site_setup();                
    char* replace_spans(char* string);

    void save_to_cmdf(char* filename, BOOL add_group, BOOL append);

    char* full_chan_list;

    // For Status Page memorization
    BOOL memorized; 
    BOOL memorizing; 
    VOID memorizeGroup(){ group_memorized = copy_sd_line_text(group_pointer->sd_line_hdr); }
    BOOL searchMemorizedGroup(char* text) {return(find_sd_line_text(text, group_memorized)); }
    VOID unmemorizeGroup() {free_sd_line_now(group_memorized); group_memorized = NULL;}

    VOID setPointer (ED_GROUP *gpointer)
        { group_pointer = gpointer; }

    ED_GROUP *getPointer ()
        { return group_pointer; }  

    WORD groupType ()
        { return group_type; } 

    VOID groupType (WORD type)
        { group_type = type; } 

    VOID setPlotId (PLOT_ID pid)
        { plot_id = pid; }

    PLOT_ID getPlotId ()
        { return plot_id; }

    TEXT *name()
        { return group_name; }

    VOID rename (TEXT *name);

    SD_LINE_REC* get_memorized_group()
    { if(is_memorized()) return(group_memorized); else return(NULL); }

    SD_LINE_REC* get_unmemorized_group()
    { if(is_memorized()) return(group_pointer->sd_line_hdr); else return(NULL); }

    BOOL is_memorized()
        { return memorized; }

    BOOL areMultisitesDisplayed() {return(multisite_flag); }
    VOID setMultisitesDisplayed(BOOL flag) { multisite_flag = flag; }

    BOOL getGridStatus() {return(show_grid); }
    VOID setGridStatus(BOOL flag) { show_grid = flag; }

    BOOL getHtmlGrouping() {return(use_html_grouping);}
    VOID setHtmlGrouping(BOOL flag) { use_html_grouping = flag; }

    };

    
////////////////////////////////////////////////////////////////////////////
//                     StatusPage Class                                   //
////////////////////////////////////////////////////////////////////////////    
 
DEFINE_LIST (StatusPageGroup *, StGroupList, NULL);

class StatusPage
    {

    StGroupList group_list;                // list of groups
    StatusPageGroup *current_group;        // currently displayed group                  
    Widget scrollBar;                      // scrollbar widget
    OutputPad *opad;                       // output pad for text    
    PLOT_AREA *gpad;                       // output pad for graphics
    BanneredPageManagerWidgetType *banner; // banner widget 
    INTERFACE *interface;                  // address of user config object
    StatusPageGroup *initial_group;        // address of initial group
    WORD display_type;                     // type of current display
                                           // SD_PLOT, SD_TEXT, SD_UNDEFINED
    Widget sd_top_level;                   // application shell widget 
    TextWidgetStrm *text_strm;             // for updating text display
    HTMLWidgetStrm *html_text_strm;        // for updating HTML Display
    HTMLpad *htmlpad;                      // HTML output pad

    Boolean sd_pinmap_filter;    // Status Display pinmap filter flag
    Boolean sd_memory;           // Global memorized group status
    Boolean hourglass;           // State of the Status Page Hourglass
    int font_size;               // Status Display default text font size
    int sort_flag;               // Open Platform status table sorting value      
    int html_error_level;        // HTML error reporting level
    char header_color[20];       // color used in extm status headers
    char expr_value[MAXPATHLEN]; // Holds contents of sd_contents_file expression
    WORD sd_default_display_type; // Default status page display type
      
    public: 

    Boolean show_hidden_hw;
    Boolean enable_all_hw;
    CTOR StatusPage (TEXT *interface_def);
    DTOR ~StatusPage ();
    VOID addGroup (TEXT *name, ED_GROUP *group = NULL);
    VOID addGroup (ED_GROUP *group);
    VOID delGroup (TEXT *name = NULL);
    VOID delGroup (ED_GROUP *group);
    COUNT addLine (const char *line, BOOL use_text_strm = NO);
    VOID listGroups (); 
    StatusPageGroup *findGroup (ED_GROUP *group);
    StatusPageGroup *locateGroup (TEXT *name); 
    ED_GROUP *findSdGroup (TEXT *name);
    VOID displayGroup (ED_GROUP *group = NULL); 
    VOID save (TEXT *filename, int format = 0); // Save in HTML format
    VOID print (TEXT *printer);
    VOID print_text ();
    VOID tearoff ();
    VOID clear (); 
    VOID clearPlot ();
    VOID setDisplayType (WORD dtype);
    VOID toggleDisplay ();                          
    VOID toggleHtmlGrouping ();
    VOID dummyText ();  
    VOID renameInitialGroup (TEXT *newname); 
    COUNT columnWidth(); 
    VOID  plotWindowSize (OFFSET &size);
    VOID  plotWindowOffset (OFFSET &offset); 
    PLOT_ID getPlotId (ED_GROUP *group = NULL); 
    StatusPageGroup *firstGroup();
    StatusPageGroup *nextGroup();
    BOOL initialGroup (StatusPageGroup *group); 
    VOID setDefaultDisplayType (WORD dtype); 
    WORD getDefaultDisplayType () { return(sd_default_display_type); };
    VOID setInitialGroupName (TEXT *name);
    VOID updateText(BOOL show_scrolled = NO, XmTextPosition position = 0);
    VOID resetText(); 
    VOID doCommand (TEXT *command); 
    VOID reTitle( TEXT *tester = NULL, COUNT head = 1);
    VOID setSensitivity (TEXT *button_group, Boolean state);
    VOID recreateInitialGroup ();
    BOOL isDisplayed(COUNT lineNumber);
    VOID dump_sd_group_contents(FILE* file);

    VOID unMap()
        { XtUnmapWidget (sd_top_level); }

    VOID reMap(BOOL refresh=TRUE, BOOL move_to_foreground=FALSE);

    LCOUNT scrollPosition ()
        { return (LCOUNT)XmTextGetTopCharacter (opad->wText);}

    VOID setGroup (ED_GROUP *cur_grp)
        { current_group->setPointer (cur_grp); }

    ED_GROUP *getGroup ()
        { return current_group->getPointer(); } 

    WORD groupType()
        { return current_group->groupType(); } 

    VOID groupType (WORD type)
        { current_group->groupType (type); } 

    BOOL graphicGroup ()
        { return groupType() == SD_PLOT; }

    BOOL textGroup ()
        { return groupType() == SD_TEXT; } 

    BOOL htmlGroup ()
        { return groupType() == SD_HTML; } 

    BOOL undefinedGroup ()
        { return groupType() == SD_UNDEFINED; }

    BOOL pinmapAvailable ()
    { return is_pinmap_valid() == TRUE; }

    BOOL memorizeAvailable ()
    { return isCurrentGroupMemorized() == TRUE; }

    VOID displayType (WORD dtype)
        { display_type = dtype; }

    WORD displayType ()
        { return display_type; }

    BOOL textDisplay ()
        { return displayType() == SD_TEXT; }

    BOOL htmlDisplay ()
        { return displayType() == SD_HTML; }

    BOOL graphicDisplay ()
        { return displayType() == SD_PLOT; } 

    BOOL undefinedDisplay()
        { return displayType() == SD_UNDEFINED; }

    StatusPageGroup *getCurGroup ()
        { return current_group; }

    VOID setCurGroup (StatusPageGroup *group)
        { current_group = group; } 

    VOID setPlotId (PLOT_ID pid)
        { current_group->setPlotId (pid); }

    PLOT_ID currentPlotId ()
        { return current_group->getPlotId(); }

    TEXT *groupName ()
        { return current_group->name(); }  


    INT numberGroups ()
        { return group_list.len(); } 

    BOOL currentGroup (ED_GROUP *group)
        { return current_group->getPointer() == group; } 

    VOID notifyOnChange (Boolean on)
        { banner->notifyOnChange (on); } 

    Boolean setCurrentPage (TEXT *name)
        {   return banner->setCurrentPage (name); }

    BOOL searchMemorized(char* text)
    { return current_group->searchMemorizedGroup(text); }

    VOID rememorizeCurrentGroup()
    {   if(isCurrentGroupMemorized()){unmemorizeCurrentGroup(); memorizeCurrentGroup();}}

    VOID unmemorizeCurrentGroup()
    { current_group->unmemorizeGroup(); current_group->memorized = FALSE; sd_memory = 0;}

    VOID memorizeCurrentGroup()
    { current_group->memorizeGroup(); current_group->memorized = TRUE; sd_memory = 1;}

    VOID toggleCurGroupMemStatus()
    { if(current_group->memorizing) current_group->memorizing = 0;
      else current_group->memorizing = 1; 
    }

    BOOL getCurGroupMemStatus()
    { return(current_group->memorizing); }

    BOOL isCurrentGroupMemorized()
    {   return(current_group->memorized); }

    BOOL getGlobalMemoryStatus()
    {   return(sd_memory); }

    const void save_geometry();
    void update_latest_pinmap();
    const void sd_font_size(int size);
    const void sd_html_errors(int level);
    char* get_htmlpad_anchor(int x, int y);
    void set_htmlpad_callbacks(Boolean x);
    void show_memorized_diffs_in_tables();
    void show_memorized_diffs_in_vars();
    void show_memorized_diffs();
    void highlight_table_cell(SD_LINE_REC* printing, int back_to_td);
    void highlight_text_line(SD_LINE_REC* saved_td, SD_LINE_REC* printing);
    void make_full_chan_list_all_hw(StatusPageGroup* group);
    void update_all_sd_groups(Boolean skip_refresh=FALSE);
    void set_hourglass(BOOL state, BOOL force=FALSE);
    BOOL get_hourglass() { return(hourglass); };
    void update_sd_hw_status();
    void set_hw_group_status(const char* name, BOOL status);
    BOOL check_all_enabled_list(char* list);
    BOOL check_any_enabled_list(char* list);
    void set_hw_menu(HwMenuState state);
    void save_all_groups_to_cmdf(char* filename);
    void apply_sdrc_settings();
    void save_settings_to_sdrc();
    const char* get_header_color();
    void set_header_color(char* color);
    int get_sort_flag() { return(sort_flag); }
    void set_sort_flag(int flag) { sort_flag = flag; }
    Boolean get_pinmap_filter() {return(sd_pinmap_filter); }
    void set_pinmap_filter(Boolean set) { sd_pinmap_filter = set; }
    int get_font_size() { return(font_size); }
    void set_font_size(int size) { font_size = size; }
    void restore_sd_from_eva();
    void read_cmdf(char* filename);
    BOOL read_sd_contents_expression(BOOL report_errors=FALSE);
    void set_interface_group(const char* group, BOOL state);
    };
    

extern StatusPage *status_page;
extern "C" SYMBOL_LIST *graph_info_to_symbol (COUNT, LCOUNT, TEXT *, STS &); 
extern "C" TEXT *index_info (SYMBOL_LIST *);
extern "C" SYMBOL_LIST *graph_number_to_symbol (COUNT, STS &);
extern "C" SYMBOL_LIST *variable_name_to_symbol (TEXT *, STS &);
extern "C" VOID sd_dpm_msg (const char  *msg); 
extern "C" char* get_sd_varlist(); 

#endif // STAT_DISP_HXX
    
