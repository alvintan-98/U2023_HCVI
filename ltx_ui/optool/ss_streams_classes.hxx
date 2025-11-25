#ifndef SS_STREAMS_CLASSES_HXX
#define SS_STREAMS_CLASSES_HXX

#include "sys/param.h"
#include <Xm/ScrollBar.h>

#include  <X11/Xutil.h>
#include <string.h>
#include  <math.h>
#include <stdio.h>
#include  <malloc.h>
#include "xclasslib/multimenu.hxx"
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/CascadeBG.h>
#include <Xm/RowColumn.h>
#include <Xm/Xm.h>
#include <Xm/Label.h>
#include <Xm/Separator.h>
#include <stdlib.h>
#include <Xm/CascadeB.h>
#include "xclasslib/spreadsheet.hxx"

#include <testhead.hxx>


#define BGO_TOGGLE    BGO_21
#define BGO_EVENT     BGO_22

#define SS_ROWS       19

#define RO_COLOR       6

#define TOGGLE_COLOR   7

typedef enum {
    TOGGLE_BLANK,
    TOGGLE_OFF,
    TOGGLE_ON
} ToggleState;

const int HARD_100 = 100;

// derived bgo, the "cell" in the spreadsheet
class toggleBgo : public bgo_frame
{
  public :
    toggleBgo(COORD *system, Gcm *GCm) : bgo_frame(system, GCm)
        {
            setType(BGO_FRAME_TYPE + 1);
            setFont(GCM_FONT_1);
        }
    ~toggleBgo() { };
    void display(int x_entry, int y_entry);   // display actual object
    void resetSafe();
};

class EvxioClient
{
  private:
    char name[MAX_CLIENT_NAME+1];
    EV_IO_TYPE type;
    EV_IO_FLUSH flush;
    unsigned int streams_mask;
    char socket_cmd[MAXPATHLEN];
    static const struct FlushList {
        EV_IO_FLUSH flush;
        const char* name;
    } flush_list[4];
    static const struct StreamsList {
        unsigned int mask;
        const char* name;
    } streams_list[SS_ROWS];

  public:
    enum StreamType {
        Stdout,
        BootupMsg,
        Stderr,
        Sum,
        Wmap,
        Chrtz,
        Trace, // 152370 stinger extended validation in unison
        Hwt,
        Ocsout,
        Stdin,
        Dluser0,
        Dluser1,
        Dluser2,
        Dluser3,
        Dluser4,
        Dluser5,
        Dluser6,
        Dluser7,
        Dluser8,
        Dluser9,
        NEGATIVE_STREAM_TYPE = -1 // Unused, but makes the enum signed to support == -1 checks done in ss_streams.cpp
    };
    EvxioClient() { clear(); socket_cmd[0] = '\0';}
    ~EvxioClient() { };
    EvxioClient& operator=(const EvxioClient& in)
        {
            if (&in != this)
            {
                int len = strlen(in.name);
                memmove(name, in.name, len);
                name[len] = '\0';
                type = in.type;
                flush = in.flush;
                streams_mask = in.streams_mask;
                len = strlen(in.socket_cmd);
                memmove(socket_cmd, in.socket_cmd, len);
                socket_cmd[len] = '\0';
            }
            return *this;
        }

    void clear() { name[0] = '\0'; }
    Boolean empty() { return (name[0] == '\0'); }
    const char* flushName();
    EV_IO_FLUSH getFlush() { return flush; }
    char* getName() { return name; }
    char* getSocketCmd() { return socket_cmd; }
    unsigned int getStreamsMask() { return streams_mask; }
    ToggleState getStreamsMaskState(StreamType stream);
    EV_IO_TYPE getType() { return  type; }
    void initialize(const char* Name, EV_IO_TYPE Type, EV_IO_FLUSH Flush,
                    unsigned int Mask, const char* SocketCmd)
        {
            setName(Name);
            setType(Type);
            setFlush(Flush);
            setStreamsMask(Mask);
            setSocketCmd(SocketCmd);
        }

    Boolean match(char* Name, EV_IO_TYPE Type)
        {
            if (empty())
                return False;
            return ((type == Type) && (strcmp(name, Name) == 0));
        }
    void setFlush(EV_IO_FLUSH Flush) { flush = Flush; }
    void setFlush(const char* name);
    void setName(const char* Name)
        {
            if (Name) 
            {
                int len = strlen(Name);
                memmove(name, Name, len);
                name[len] = '\0';
            }
            else
                clear();
        }

    void setStreamsMask(unsigned int Mask) { streams_mask = Mask; }
    void setStreamsMaskState(StreamType stream, ToggleState state);
    static const char* streamName(StreamType stream)
        { return streams_list[stream].name; }
    static unsigned int streamMask(StreamType stream)
        { return streams_list[stream].mask; }
    void setSocketCmd(const char* cmd)
        {
            if (!cmd)
                cmd = "";
            int len = strlen(cmd);
            memmove(socket_cmd, cmd, len);
            socket_cmd[len] = '\0';
        }

    void setType(EV_IO_TYPE Type) { type = Type; };
};

class client_column // a column in the spreadsheet
{
  public:
    EvxioClient current;
    EvxioClient evxio_table;
    EvxioClient removed;
    client_column() { clear(); }
    ~client_column() {};
    void clear() { current.clear(); evxio_table.clear(); removed.clear(); }
    void initialize(const char* Name, EV_IO_TYPE Type, EV_IO_FLUSH Flush,
                    unsigned int Mask, const char* SocketCmd)
        {
            current.initialize(Name, Type, Flush, Mask, SocketCmd);
            evxio_table = current;
            removed.clear();
        }
    Boolean is_changed();
    Boolean match(char* Name, EV_IO_TYPE Type)
        { return (current.match(Name, Type) || removed.match(Name, Type)); }
    Boolean name_or_type_changed();
    void remove() { removed = current; current.clear(); }
    void restore() { current = removed; removed.clear(); }
};

class data_columns  // container class to holds the column pointers
{
  private:
    int allocated;
    client_column **columns;  // columns of data
  public:
    data_columns(int wanted );
    ~data_columns();
    client_column *set(int where);
    client_column* add(int where);
    void remove(int where);
    client_column* get_column(int where);
    Boolean match(char* Name, EV_IO_TYPE Type);
    int displayable();
    Boolean any_change();
};

class app_frame : public matrix_frame  // the spreadsheet object
{
  protected:
    Widget vScroll;            // vertical scrollbar
    Widget hScroll;            // horizontal scrollbar
    Widget dArea;              // drawing area
    data_columns* DataSource;  // persistant data source
    evm_popup* x_popup;        // popup menu for header actions

  public:

    app_frame(Gcm *lgcm, Widget da, Widget vsb, Widget hsb, Widget msg);
    ~app_frame();

    // for "internal" use, if you need a different looking cell.
    bgo_frame* userCreateBgo();

    Widget getVsb() { return vScroll; }
    Widget getHsb() { return hScroll; }
    Widget getDa()  { return dArea; }
    Gcm *get_gcm() { return (local_gcm); }
    bgo_frame* get_frame_bgo(int row, int col); // get a bgo in the frame

    // use to track screen dimensions
    iCOORD *get_coord() { return (local_coord); }
    static void scroll_vert(Widget, XtPointer, XmScrollBarCallbackStruct*);
    static void scroll_horz(Widget, XtPointer, XmScrollBarCallbackStruct*);
    static void x_events(Widget , XtPointer, XEvent*);
    static void popup_action(Widget, int, XmAnyCallbackStruct*);
    static void do_spreadsheet_map(Widget, XtPointer pointer, XtPointer);
    static void do_spreadsheet_apply(Widget, XtPointer pointer, XtPointer);
    static void do_spreadsheet_ok(Widget, XtPointer pointer, XtPointer);

    // association and mapping of datasource information to the screen.
    void simpleConnect();

    // the preferred way of extracting application
    // specific data type into string form for display.
    const char *get_string(int row, int col);

    // datasource has changed it's dimensions.
    void resync_size();

    void dump_datasource(); // remove datasource after Ok, cancel is pressed.
    data_columns* get_datasource();
    void set_datasource(data_columns *ds);
    void popup_menu(int col, XEvent *event);
    void configure_bgo(bgo_frame *bgox);
    void toggle_cell(int row, int col);
    void change_destination(int col, EV_IO_TYPE iotype, char *value);
};



//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

