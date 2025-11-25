//------------------------------------------------------------------------------
// History:
// Date(Most recent top)        Comments
// -------- --- ----------------------------------------------------------------
//06-13-02  phu   LTXun20055: - modified file_io_ok() to not create the dlog file
//                            - created file_write_access_ok() to check write
//                              permission on a dlog file.
//11-30-00  ming  LTXun14518: file_io_ok(...) added
//------------------------------------------------------------------------------

#include <X11/cursorfont.h>

#include <Xm/DrawnB.h>
#include <Xm/FileSB.h>
#include <Xm/SeparatoG.h>
#include <Xm/SelectioB.h>
#include <Xm/ScrolledW.h>

#include "include/ltxprint.hxx"
#include "xclasslib/shell.hxx"
#include "xclasslib/textf.hxx"

#include <info.hxx>
#include <tool_frames.hxx>   // for datalog-related constant definitions
#include "classlib/hstring.hxx"
#include "xclasslib/file_select.hxx"
#include "ss_streams_classes.hxx"
#include <streams.hxx>
#include <program.hxx>

#include <fcntl.h>
#include <errno.h>

// Contents of context-sensitive menu created in app_frame constructor
typedef enum {
    ContextDestinationLabel,  // 0
    ContextSep1,              // 1
    ContextDataviewer,        // 2
    ContextFile,              // 3
    ContextPrinter,           // 4
    ContextSocket,            // 5
    ContextSocketPath,        // 6
    ContextRemove,            // 7
    ContextRestore,           // 8
    ContextSep2,              // 9
    ContextEventLabel,        // 10
    ContextEndTest,           // 11
    ContextEndDevice,         // 12 //None in IOStreams corresponds to End of Device in the Menu
    ContextEndWafer          // 13
    // ContextEndLot             // 14 //Not used
} ContextButton;

Gcm* gcm = NULL;  // shared object, all spreadsheets get this same pointer
void create_support_objects(Widget seed_widget); // create gcm on demand

static Widget spreadsheetBox;
static ButtonBox* b_box;
static app_frame* demoFrame = NULL;   // our derived spreadsheet object
static EV_IO_TYPE input_io_type;
static Boolean input_dialog_in_progress;
static Widget ssPrinter;
static Widget ssFile;
static SimpleInput* dv_name_input;
static SimpleInput* socket_name_input;
static Widget socket_path_input;
static char* selected_printer;
static SList* printer_slist;
static int num_printers = -1;
static char** printer_list;

// Table of Contents
static void button_sensitivity(Boolean state);
static void close_box(Widget, XtPointer widget, XtPointer);
static void create_dialog_box(Widget seed_widget);
static void file_ok(Widget dialog, XtPointer pointer,
                    XmFileSelectionBoxCallbackStruct* call_data);
static void file_io_ok(Widget dialog, XtPointer pointer,
                       XmFileSelectionBoxCallbackStruct* call_data);
static bool file_access_ok(char *filename);
static int make_printer_list(data_columns* ds);
static void new_client_name(void* pointer, char* name);
static void post_dialog(EV_IO_TYPE io_type, app_frame* frame, XEvent* event);
static void printer_ok(Widget, XtPointer pointer, XmAnyCallbackStruct*);
static void printer_selected(char *selection, void*);
static void update_clients(app_frame* frame, Boolean update_display);

const char* tool_display_name( void )
{
   static char* displayName = 0;
   if(( displayName == NULL ) || ( displayName[0] == '\0' ))
      displayName = XDisplayName( NULL );
   return displayName;
}

const EvxioClient::FlushList EvxioClient::flush_list[4] =
{
    {EV_IO_FLUSH_TEST  , "End Of Test"   },
    //{EV_IO_FLUSH_LOT , "End Of Lot"  },
    {EV_IO_FLUSH_DUT   , "None" },
    {EV_IO_FLUSH_WAFER , "End Of Wafer"  },
    {EV_IO_FLUSH_END   , ""              }
};

const EvxioClient::StreamsList EvxioClient::streams_list[SS_ROWS] =
{
    {STDOUT    , "Test Method Stdout"},
    {BOOTUP_MSG, "Tester Boot-up Messages"},
    {STDERR    , "Test Method Stderr"},
    {SUM       , "Summary"},
    {WMAP      , "WaferMap"},
    {CHRTZ     , "Characterization"},
    {EXTVALIDATION     , "Extended Validation"},   // 152370 stinger extended validation in unison
    {HWT       , "Debug"},
    {STDIN     , "stdin"},
    {DLUSER0   , "Dlog0"},
    {DLUSER1   , "Dlog1"},
    {DLUSER2   , "Dlog2"},
    {DLUSER3   , "Dlog3"},
    {DLUSER4   , "Dlog4"},
    {DLUSER5   , "Dlog5"},
    {DLUSER6   , "Dlog6"},
    {DLUSER7   , "Dlog7"},
    {DLUSER8   , "Dlog8"},
    {DLUSER9   , "Dlog9"}
};

const char* EvxioClient::flushName()
{
    if (empty())
        return "";

    for (int i = 0; *flush_list[i].name; ++i)
    {
        if (flush_list[i].flush == getFlush())
            return flush_list[i].name;
    }
    return "";
}

ToggleState EvxioClient::getStreamsMaskState(EvxioClient::StreamType stream)
{
    if ((empty()) || (stream == -1))
        return TOGGLE_BLANK;

    return (streams_mask & streams_list[stream].mask) ? TOGGLE_ON : TOGGLE_OFF;
}

void EvxioClient::setStreamsMaskState(EvxioClient::StreamType stream,
                                      ToggleState state)
{
    streams_mask &= ~streams_list[stream].mask;
    if (state == TOGGLE_ON)
        streams_mask |= streams_list[stream].mask;
}

void EvxioClient::setFlush(const char* cl_name)
{
    if (!cl_name)
        cl_name = "";

    for (int i = 0; *flush_list[i].name; ++i)
    {
        if (strcmp(cl_name, flush_list[i].name) == 0)
        {
            setFlush(flush_list[i].flush);
            return;
        }
    }
}

// reconditions bgos back to a default state for reuse
void toggleBgo::resetSafe()
{
    identity[BGO_SAFE] = False;       // make bgo undisplayable
    identity[BGO_SELECT_DISABLE] = 0; // not disabled
    identity[BGO_SELECT] = 0;         // unselected
    identity[BGO_TOGGLE] = 0;
    identity[BGO_EVENT] = 0;
    labelString(NULL);                // fast dump of string
    setName(NULL);
}

void toggleBgo::display(int x_entry, int y_entry)
{
    if (identity[BGO_SAFE] == False) return;  // turn off bgo
    Rect[0].x = x_entry;
    Rect[0].y = y_entry;
    Rect[0].width = Cso->sX(identity[BGO_EX]) + 1;
    Rect[0].height = Cso->sY(identity[BGO_EY]) + 1;

    XSetClipRectangles(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4),
                       0, 0, Rect, 1, Unsorted);

    if (identity[BGO_TOGGLE] == TOGGLE_ON)
    {
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(TOGGLE_COLOR));
        XFillRectangles(Gcmo->get_display(),
                        Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1);
    }
    else if (identity[BGO_TOGGLE] == TOGGLE_OFF)
        XClearArea(Gcmo->get_display(), Cso->swid,
                   x_entry, y_entry, Rect[0].width, Rect[0].height, False);
    else if (identity[BGO_SELECT_DISABLE] > 0)
    {
        // selection ability turned off
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_SELECT_DISABLE] ));
        XFillRectangles(Gcmo->get_display(),
                        Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1);
    }
    else if (identity[BGO_SELECT] > 0)
    {
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));
        XFillRectangles(Gcmo->get_display(),
                        Cso->swid, (GC)Gcmo->get_GC(4), Rect, 1);
    }
    else
        // just clear the cell to parent widget background color.
        XClearArea(Gcmo->get_display(), Cso->swid,
                   x_entry, y_entry, Rect[0].width, Rect[0].height, False);

    if (identity[BGO_TOGGLE] > 0 ||  identity[BGO_SELECT_DISABLE] > 0)
        // a toggle cell, ro cell text color
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));
    else if (identity[BGO_SELECT] > 0)
        // selected or disabled
        XSetForeground(Gcmo->get_display(),
                       (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_BG]));
    else XSetForeground(Gcmo->get_display(),
                        (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_FG]));

    Gcmo->change_font_in_gc(identity[BGO_FONT], 4);   // change font in GC3

    if (identity[BGO_APP_ROW] == -1)
    {
        // handle row -1 differently
        if (identity[BGO_APP_COL] == -1)
        {
            // tag to draw the cell at -1, -1
            char sel_buffer[80], dest_buffer[80], event_buffer[80];
            sprintf(sel_buffer, "Selection");
            sprintf(dest_buffer, "Destination:");
            sprintf(event_buffer, "Event:");
            XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                        x_entry+4,
                        y_entry + Rect[0].height -
                        Gcmo->get_font_descent(identity[BGO_FONT]) - 3,
                        sel_buffer, strlen(sel_buffer));
            XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                        x_entry+4+(Rect[0].width/2),
                        y_entry + 6 + Gcmo->get_font_height(identity[BGO_FONT]),
                        dest_buffer, strlen(dest_buffer));
            XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                        x_entry+4+(Rect[0].width/2),
                        y_entry + Rect[0].height -
                        Gcmo->get_font_descent(identity[BGO_FONT]) - 3,
                        event_buffer, strlen(event_buffer));
        }
        else // draw column headers
        {
            // labelstring is the destination, bgoname is the event...
            if (buffer[0] != '\0')
                XDrawString(
                    Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                    x_entry+4,
                    y_entry + 6 + Gcmo->get_font_height(identity[BGO_FONT]),
                    buffer, strlen(buffer));
            if (BGOName != NULL)
                XDrawString(
                    Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                    x_entry+4,
                    y_entry + Rect[0].height -
                    Gcmo->get_font_descent(identity[BGO_FONT]) - 3,
                    BGOName, strlen(BGOName));
        }
    }
    else // just draw text normally...
    {
        if (buffer[0] != '\0')
        {
            XDrawString(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
                        x_entry+4,
                        y_entry + Rect[0].height -
                        Gcmo->get_font_descent(identity[BGO_FONT]) - 3,
                        buffer, strlen(buffer));
        }
    }

    XSetForeground(Gcmo->get_display(),
                   (GC)Gcmo->get_GC(4), Gcmo->get_color(identity[BGO_I13]));
    XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
              Rect[0].x,
              Rect[0].y+Rect[0].height-2,
              Rect[0].x+Rect[0].width-2,
              Rect[0].y+Rect[0].height-2);// bottom side
    XDrawLine(Gcmo->get_display(), Cso->swid, (GC)Gcmo->get_GC(4),
              Rect[0].x+Rect[0].width-2,
              Rect[0].y,
              Rect[0].x+Rect[0].width-2,
              Rect[0].y+Rect[0].height-2);// Right side
}

Boolean client_column::is_changed()
{
    if (current.empty() && evxio_table.empty())
        return False;

    return ((Boolean) (name_or_type_changed() ||
                       (evxio_table.getStreamsMask() !=
                        current.getStreamsMask())));
}

Boolean client_column::name_or_type_changed()
{
    if (current.empty() && evxio_table.empty())
        return False;
    if (current.empty() != evxio_table.empty())
        return True;

    Boolean io_changed = (current.getType() != evxio_table.getType());
    Boolean flush_changed = (evxio_table.getFlush() != current.getFlush());
    Boolean name_changed = (strcmp(evxio_table.getName(), current.getName()) !=
                            0);
    Boolean cmd_changed = ((current.getType() == EV_IO_TYPE_SOCKET) &&
                           (strcmp(evxio_table.getSocketCmd(),
                                   current.getSocketCmd()) != 0));
    return (io_changed || flush_changed || name_changed || cmd_changed);
}

data_columns::data_columns(int wanted)
{
    int nn;
    allocated = wanted;
    columns = new client_column* [allocated];
    for (nn=0; nn < allocated; nn++)
        columns[nn] = NULL;
}

data_columns::~data_columns()
{
    for (int nn = 0; nn<allocated; nn++)
    {
        if (columns[nn])
            delete columns[nn];
        columns[nn] = NULL;
    }
    if (columns)
        delete [] columns;
    columns = NULL;
    allocated = 0;
}

client_column* data_columns::set(int where) // for filling the columns
{
    if (where >=0 && where < allocated)
    {
        if (columns[where]) // blast if there's something there
            delete columns[where];
        columns[where] = new client_column; // create the column
        return (columns[where]);
    }
    return (NULL);
}

// for adding to the data
client_column* data_columns::add(int where)
{
    if (where >=0 && where < allocated)
    {
        for (int move = allocated-2; move >= where; move--)
            columns[move+1] = columns[move];
        columns[where] = NULL; // clear target spot

        columns[where] = new client_column; // create the column
        return (columns[where]);
    }
    return (NULL);
}

Boolean data_columns::match(char* Name, EV_IO_TYPE Type)
{
    int max = displayable() - 1;

    for (int i = 0; i < max; ++i)
    {
        if (columns[i] && columns[i]->match(Name, Type))
            return True;
    }
    return False;
}

void data_columns::remove(int where)
{

    if (where >=0 && where < allocated)
    {
        if (columns[where])
        {
            delete columns[where];
            columns[where] = NULL;
            // move the rest down to take up the empty space
            for (int move = where; move < allocated-1; move++)
                columns[move] = columns[move+1];
            columns[allocated-1] = NULL;
        }
    }
}

// how many columns have content
int data_columns::displayable()
{
    int cols = 0;
    while (get_column(cols) != NULL)
        cols++;
    return (cols+1);
}

Boolean data_columns::any_change()
{
    int max = displayable() - 1;

    for (int i = 0; i < max; ++i)
    {
        if (columns[i] && columns[i]->is_changed())
            return True;
    }
    return False;
}

// to work with the data
client_column* data_columns::get_column(int where)
{
    if (where >=0 && where < allocated)
        return (columns[where]);
    return (NULL);
}


void app_frame::dump_datasource()
{
    if (DataSource)
        delete DataSource;
    DataSource = NULL;
}

data_columns* app_frame::get_datasource()
{
    return (DataSource);
}

void app_frame::set_datasource(data_columns* ds)
{
    if (DataSource)
        delete DataSource;

    DataSource = ds;
}

static void update_clients(app_frame* frame, Boolean update_display)
{
    data_columns* ds = frame->get_datasource();

    if (!ds)
        return;

    Boolean any_change = False;
    for (int nn = ds->displayable() - 2; nn >=0; --nn)
    {
        EVXAStatus status;

        client_column* ccol = ds->get_column(nn);
        if (!ccol)
            continue;

        if (ccol->is_changed())
        {
            any_change = True;
            EVXA_ULONG stream_mask = ccol->current.getStreamsMask();
            if (ccol->name_or_type_changed())
            {
                Boolean remove = False;
                if (!ccol->evxio_table.empty())
                {
                    char* init_name = ccol->evxio_table.getName();
                    PrintTimeMessage("Deleting client %s\n", init_name);
                    program->clearStatus();
                    status = program->delClient(init_name,
                                                ccol->evxio_table.getType());
                    if (status !=  EVXA::OK)
                        errMgr->issue(ERR_ERROR,
                                      "Deleting client \"%s\":\n   %s",
                                      init_name,
                                      testhead->getStatusBuffer());
                    else
                       kill_client( init_name, ccol->evxio_table.getType() );
                    remove = True;
                }
                if (!ccol->current.empty())
                {
                    char* name = ccol->current.getName();
                    char *new_name;

                    if (ccol->current.getType() == EV_IO_TYPE_SOCKET
                        && !strlen(ccol->current.getSocketCmd()))
                    {
                        errMgr->issue(ERR_ERROR,
                                      "No Socket Path specified for socket client %s.\nClient will not be created.",
                                      ccol->current.getName());
                        ccol->clear();
                        continue;
                    }

                    PrintTimeMessage("Adding client %s\n", name);
                    program->clearStatus();
                    status = program->addClient( name,
                                                 ccol->current.getType(),
                                                 ccol->current.getFlush(),
                                                 stream_mask,
                                                 ccol->current.getSocketCmd(),
                                                 ( char* )tool_display_name(),
                                                 new_name);
                    if (status !=  EVXA::OK)
                    {
                        errMgr->issue(ERR_ERROR,
                                      "Adding client \"%s\":\n   %s",
                                      name,
                                      program->getStatusBuffer());
                        ccol->clear();
                    }
                    else
                    {
                        ccol->current.setName(new_name);
                        invoke_client( new_name, ccol->current.getType() );
                        ccol->initialize(ccol->current.getName(),
                                         ccol->current.getType(),
                                         ccol->current.getFlush(),
                                         stream_mask,
                                         ccol->current.getSocketCmd());
                    }
                }
                else if (update_display && (remove || !ccol->removed.empty()))
                    ds->remove(nn);
            }
            else
            {
                PrintTimeMessage("Modifying streams for client %s\n",
                                 ccol->current.getName());
                testhead->clearStatus();
                status = testhead->setStreams(ccol->current.getName(),
                                              ccol->current.getType(),
                                              stream_mask);

                if (status !=  EVXA::OK)
                    errMgr->issue(ERR_ERROR,
                                  "Modifying client \"%s\":\n   %s",
                                  ccol->current.getName(),
                                  testhead->getStatusBuffer());

                ccol->initialize(ccol->current.getName(),
                                 ccol->current.getType(),
                                 ccol->current.getFlush(),
                                 stream_mask,
                                 ccol->current.getSocketCmd());

                // update the saved streams in the optool client_table...
                update_client_streams(ccol->current.getName(),
                                      ccol->current.getType(),
                                      stream_mask);
            }
        }
        else if (update_display && !ccol->removed.empty())
            ds->remove(nn);
        else
            PrintTimeMessage("Client %s was not changed\n", ccol->current.getName());
    }
    if (any_change && update_display)
    {
        frame->resync_size();
        frame->update();
        frame->draw_list();
        button_sensitivity(ds->any_change());
    }
}

// Apply button callback
void app_frame::do_spreadsheet_apply(Widget, XtPointer pointer, XtPointer)
{
    update_clients((app_frame*)pointer, True);
    modified_program = True;
}

// Ok button callback
void app_frame::do_spreadsheet_ok(Widget, XtPointer pointer,
                                  XtPointer)
{
    update_clients((app_frame*)pointer, False);
    XtUnmanageChild(XtParent(spreadsheetBox));
    modified_program = True;
}

// user has brought up the dialog box, fill in the blanks
void app_frame::do_spreadsheet_map(Widget, XtPointer pointer, XtPointer)
{
    char clientName[MAX_CLIENT_NAME+1];
    EV_IO_TYPE io_type;
    EV_IO_FLUSH io_flush;
    EVXA_ULONG streams = 0;
    char socket_cmd[MAX_PNAME];

    app_frame* frame = (app_frame*)pointer;

    frame->dump_datasource();
    data_columns* ds = new data_columns(HARD_100);
    frame->set_datasource(ds);

    testhead->clearStatus();
    int cols = testhead->getNumClients();
    EVXAStatus status = testhead->getStatus();
    if (status  != EVXA::OK)
    {
        errMgr->issue(ERR_ERROR,
                      "Getting the number of I/O Streams clients:\n\n   %s",
                      testhead->getStatusBuffer());
        testhead->clearStatus();
    }
    else
    {
        for (int col = 0; col < cols; col++)
        {
            status = testhead->getClient(col,
                                         clientName,
                                         &io_type,
                                         &io_flush,
                                         &streams,
                                         socket_cmd);
            if (status  != EVXA::OK)
            {
                errMgr->issue(ERR_ERROR,
                              "Getting information about client %d of %d clients:"
                              "n\n   %s",
                              col+1, cols, testhead->getStatusBuffer());
                testhead->clearStatus();
                break;
            }
            client_column* ccol = ds->set(col); // ask for a column to fill out.
            if (ccol)
                ccol->initialize(clientName, io_type, io_flush, streams,
                                 socket_cmd);
        }
    }
    frame->update(); // do an initial layout of spreadsheet cells
    frame->resync_size(); // tell the spreadsheet more about it's extents
    button_sensitivity(ds->any_change());
}

app_frame::app_frame(Gcm* lgcm, Widget da, Widget vsb, Widget hsb, Widget)
{
    Dimension width, height;
    vScroll = vsb;
    hScroll = hsb;
    dArea = da;
    if (da)
    {
        XtVaGetValues(da,
                      XmNheight, &height,
                      XmNwidth, &width,
                      NULL);
        local_coord = new iCOORD;
        local_coord->swid = XtWindow(da);
        local_coord->setScaling(1.0, 1.0);
        local_coord->setLimits(0, 0, width+200, height+200);
        local_coord->setViewportOrigin(0, 0);
        local_coord->setViewportExtents(width, height);
        setWindowExtents(width, height);
    }
    setBgoPointers(local_coord, lgcm, None);
    setWidth(-1,200);
    setHeight(-1,44);
    setAppRows(SS_ROWS);
    setLocalRows(SS_ROWS);
    setAppCols(20);
    setLocalCols(20);
    setAppSelect(-2,-2);
    XtAddCallback(getVsb(), XmNvalueChangedCallback,
                  (XtCallbackProc) scroll_vert, (XtPointer)this);
    XtAddCallback(getVsb(), XmNdragCallback,
                  (XtCallbackProc) scroll_vert, (XtPointer)this);
    XtAddCallback(getHsb(), XmNvalueChangedCallback,
                  (XtCallbackProc) scroll_horz, (XtPointer)this);
    XtAddCallback(getHsb(), XmNdragCallback,
                  (XtCallbackProc) scroll_horz, (XtPointer)this);
    XtAddEventHandler(getDa(), // catch events OD style
                      ButtonPressMask | PointerMotionMask |
                      ButtonReleaseMask | ExposureMask | StructureNotifyMask |
                      EnterWindowMask | LeaveWindowMask | KeyPressMask,
                      False, // handle non-maskable events
                      (XtEventHandler) x_events,
                      (XtPointer)this);
    x_popup = new evm_popup(da, "Menu", (XtCallbackProc)popup_action);
    XtVaSetValues(x_popup->get_menu_widget(),
                  XmNuserData, (XtPointer)this,
                  NULL);
    x_popup->menu_entry(XmTITLE);      //  0 - Output Destination ContextLabel1
    x_popup->menu_entry(XmSEPARATOR);  //  1 -                ContextSep1,
    x_popup->menu_entry(XmPUSHBUTTON); //  2 - Dataviewer     ContextDataviewer
    x_popup->menu_entry(XmPUSHBUTTON); //  3 - File           ContextFile
    x_popup->menu_entry(XmPUSHBUTTON); //  4 - Printer        ContextPrinter
    x_popup->menu_entry(XmPUSHBUTTON); //  5 - Socket         ContextSocket
    x_popup->menu_entry(XmPUSHBUTTON); //  6 - Socket Path    ContextSocketPath
    x_popup->menu_entry(XmPUSHBUTTON); //  7 - Remove         ContextRemove
    x_popup->menu_entry(XmPUSHBUTTON); //  8 - Restore        ContextRestore
    x_popup->menu_entry(XmSEPARATOR);  //  9 -                ContextSep2
    x_popup->menu_entry(XmTITLE);      // 10 - Output Event   ContextLabel2
    x_popup->menu_entry(XmPUSHBUTTON); // 11 - None
//  x_popup->menu_entry(XmPUSHBUTTON); // 12 - End of Lot     ContextEndLot
    x_popup->menu_entry(XmPUSHBUTTON); // 13 - End of Test    ContextEndTest
//  x_popup->menu_entry(XmPUSHBUTTON); // 14 - End of Wafer   ContextEndWafer

    DataSource = NULL;
    resync_size();
}

app_frame::~app_frame()
{
    if (DataSource)
        delete DataSource;
    DataSource = NULL;
    if (local_coord)
        delete local_coord;
    local_coord = NULL;

}

void app_frame::popup_action(Widget widget, int item_no,
                             XmAnyCallbackStruct* cbs)
{
    XtPointer spreadsheet_ptr = NULL;
    XtVaGetValues(XtParent(widget),
                  XmNuserData, &spreadsheet_ptr,
                  NULL);
    app_frame* frame = (app_frame*)spreadsheet_ptr;
    data_columns* ds = frame->get_datasource();
    int col = frame->getSelectCol(); // what column is selected ?
    client_column* column = ds->get_column(col);

    switch ((ContextButton) item_no)
    {
      case ContextDestinationLabel:
      case ContextEventLabel:
      case ContextSep1:
      case ContextSep2:
        return;
        break;

      case ContextPrinter:
        post_dialog(EV_IO_TYPE_PRINTER, frame, cbs->event);
        return;
        break;

      case ContextFile:
        post_dialog(EV_IO_TYPE_FILE, frame, cbs->event);
        return;
        break;

      case ContextDataviewer:
        post_dialog(EV_IO_TYPE_DATAVIEWER, frame, cbs->event);
        return;
        break;

      case ContextSocket:
        post_dialog(EV_IO_TYPE_SOCKET, frame, cbs->event);
        return;
        break;

      case ContextSocketPath:
        post_dialog(EV_IO_TYPE_BEGIN, frame, cbs->event);
        return;
        break;

      case ContextRemove:
        column->remove();
        break;

      case ContextRestore:
        column->restore();
        break;

      case ContextEndTest:
        column->current.setFlush("End Of Test");
        break;

      case ContextEndDevice:
        column->current.setFlush("None");
        break;

/*

       case ContextEndLot:
        column->current.setFlush("End Of Lot");
        break;

      case ContextEndDevice:
        column->current.setFlush("End Of Device");
        break;

*/
      case ContextEndWafer:
        column->current.setFlush("End Of Wafer");
        break;
    }

    frame->setAppSelect(-2, -2);
    frame->update();
    frame->draw_list();
    button_sensitivity(ds->any_change());
}

void app_frame::scroll_horz(Widget, XtPointer xframe,
                            XmScrollBarCallbackStruct* acs)
{
    app_frame* frame = (app_frame*)xframe;
    switch (acs->reason)
    {
      case XmCR_VALUE_CHANGED: case XmCR_DRAG:
        frame->setScrollCol(acs->value);
        break;
      default : break;
    }
    frame->update();
    frame->draw_list();
}

void app_frame::scroll_vert(Widget, XtPointer xframe,
                            XmScrollBarCallbackStruct* acs)
{
    app_frame* frame = (app_frame*)xframe;
    switch (acs->reason)
    {
      case XmCR_VALUE_CHANGED:
      case XmCR_DRAG:
        frame->setScrollRow(acs->value);
        break;

      default : break;
    }
    frame->update();
    frame->draw_list();
}

void app_frame::popup_menu(int col, XEvent* event)
{
    if (make_printer_list(DataSource))
        XtManageChild(x_popup->get_entry_widget(ContextPrinter));
    else
        XtUnmanageChild(x_popup->get_entry_widget(ContextPrinter));

    client_column* column = DataSource->get_column(col);

    if (column)
    {
        // column exists
        if (column->current.getType() == EV_IO_TYPE_PRINTER)
        {
            XtManageChild(x_popup->get_entry_widget(ContextSep2));
            XtManageChild(x_popup->get_entry_widget(ContextEventLabel));
            XtManageChild(x_popup->get_entry_widget(ContextEndTest));
            XtManageChild(x_popup->get_entry_widget(ContextEndDevice));
         // XtManageChild(x_popup->get_entry_widget(ContextEndWafer)); //Not used
         // XtManageChild(x_popup->get_entry_widget(ContextEndLot));   //Not used
        }
        else
        {
            XtUnmanageChild(x_popup->get_entry_widget(ContextSep2));
            XtUnmanageChild(x_popup->get_entry_widget(ContextEventLabel));
            XtUnmanageChild(x_popup->get_entry_widget(ContextEndTest));
            XtUnmanageChild(x_popup->get_entry_widget(ContextEndDevice));
         // XtUnmanageChild(x_popup->get_entry_widget(ContextEndWafer)); //Not used
         // XtUnmanageChild(x_popup->get_entry_widget(ContextEndLot));   //Not used
        }

        if (column->current.getType() == EV_IO_TYPE_SOCKET)
            XtManageChild(x_popup->get_entry_widget(ContextSocketPath));
        else
            XtUnmanageChild(x_popup->get_entry_widget(ContextSocketPath));

        if (!column->current.empty())
        {
            XtManageChild(x_popup->get_entry_widget(ContextRemove));
            XtUnmanageChild(x_popup->get_entry_widget(ContextRestore));
        }
        else
        {
            XtUnmanageChild(x_popup->get_entry_widget(ContextRemove));
            if (!column->removed.empty())
                XtManageChild(x_popup->get_entry_widget(ContextRestore));
            else
                XtUnmanageChild(x_popup->get_entry_widget(ContextRestore));
        }
    }
    else
    {
        XtUnmanageChild(x_popup->get_entry_widget(ContextSep2));
        XtUnmanageChild(x_popup->get_entry_widget(ContextEventLabel));
        XtUnmanageChild(x_popup->get_entry_widget(ContextEndTest));
        XtUnmanageChild(x_popup->get_entry_widget(ContextEndDevice));
     // XtUnmanageChild(x_popup->get_entry_widget(ContextEndWafer));  //Not used
     // XtUnmanageChild(x_popup->get_entry_widget(ContextEndLot));    //Not used
        XtUnmanageChild(x_popup->get_entry_widget(ContextSocketPath));
        XtUnmanageChild(x_popup->get_entry_widget(ContextRemove));
        XtUnmanageChild(x_popup->get_entry_widget(ContextRestore));
    }

    x_popup->popup_menu((XButtonPressedEvent*)event);
}

void app_frame::x_events(Widget dav, XtPointer xframe, XEvent* event)
{
    app_frame* frame = (app_frame*)xframe;
    bgo_frame * foundBgo = NULL,* lastBgo = NULL;
    static int firstXpose = True;
    static int in_drag_area = 0;
    switch (event->type)
    {
      case Expose:
        if (firstXpose)
        {
            // build/fix the screen on the 1st expose event received.
            iCOORD* xco = frame->get_coord();
            xco->swid = XtWindow(dav);
            frame->update();
            firstXpose = False;
        }
        do  // to compress the expose events in the queue
        {
            ;
        }
        while (XCheckWindowEvent(XtDisplay(dav),
                                 XtWindow(dav), ExposureMask, event));
        frame->draw_list();
        break;

      case ConfigureNotify: // happend when the window is resized
        frame->setWindowExtents(event->xconfigure.width,
                                event->xconfigure.height, True);
        frame->update();
        break;

      case ButtonPress:
        if (!in_drag_area &&
            ((event->xbutton.button == 1) || (event->xbutton.button == 3)))
        {
            int xrow = -2, xcol = -2;
            //lookup the new cell
            foundBgo = (bgo_frame*)frame->findBgo(event->xbutton.x,
                                                  event->xbutton.y);
            // we find the last selected cell (if any) and unselect it
            xrow = frame->getSelectRow();
            xcol = frame->getSelectCol();
            lastBgo = frame->get_frame_bgo(xrow, xcol);
            if (lastBgo) // clean it up, if necessary
            {
                if (lastBgo->setSelect(BGO_QUERY) == 1)
                {
                    lastBgo->setSelect(0); // unselect it
                    lastBgo->show();
                }
            }
            if (foundBgo)
            {
                xrow = foundBgo->getAppRow();
                xcol = foundBgo->getAppCol();
                if ((xrow>=0) && (xcol >= 0) && (event->xbutton.button == 1))
                {
                    // in data area, do "toggle" behavior
                    frame->toggle_cell(xrow, xcol);
                    foundBgo->setSelect(1);
                    foundBgo->show();
                }
                // sets selected row, col
                frame->setAppSelect(xrow, xcol);
            }
            else
                frame->setAppSelect(-2,-2);

            if (event->xbutton.button == 3)
            {
                if (!input_dialog_in_progress)
                    frame->popup_menu(xcol, event);
                else
                    post_dialog(input_io_type, frame, event);
            }
        }

        if ((event->xbutton.button == 2) ||
            (in_drag_area && event->xbutton.button == 1))
        {
            // this is for cell resizing in the matrix
            Gcm* gcm = frame->get_gcm();
            XRectangle Rc[1];
            Rc[0].x = Rc[0].y = 0;
            Rc[0].width = Rc[0].height = 32000;
            XSetClipRectangles(gcm->get_display(),
                               (GC)gcm->get_GC(5), 0, 0, Rc, 1, Unsorted);
            frame->startDragArea(event->xbutton.x, event->xbutton.y,
                                 event->xbutton.state);
        }
        break;

      case LeaveNotify: // this is for cell resizing in the matrix
        frame->stopDragArea(event->xcrossing.x, event->xcrossing.y,
                            event->xcrossing.state);
        break;

      case ButtonRelease: // this is for cell resizing in the matrix
        if ((event->xbutton.button == 2) ||
            (in_drag_area && event->xbutton.button == 1))
            frame->stopDragArea(event->xbutton.x, event->xbutton.y,
                                event->xbutton.state);
        break;

      case MotionNotify:  // this is for cell resizing in the matrix
        if (event->xmotion.state & (Button2Mask | Button1Mask))
            frame->motionDragArea(event->xmotion.x, event->xmotion.y);
        else if (!(event->xmotion.state & (Button1Mask | Button3Mask)))
            in_drag_area = frame->setDragCursor(event->xmotion.x,
                                                event->xmotion.y);
        break;

      default :
        break;
    }
}

void app_frame::toggle_cell(int row, int col)
{
    bgo_frame * foundBgo = get_frame_bgo(row, col) ;
    if (!foundBgo)
        return;  // nothing selected

    if (row>=0 && col >= 0) // in data area, do "toggle" behavior
    {
        if (DataSource)
        {
            // look at the persistant data source for current state,
            // then invert it
            client_column* column = DataSource->get_column(col);
            if (column)
            {
                EvxioClient::StreamType stream = (EvxioClient::StreamType) row;
                ToggleState state =column->current.getStreamsMaskState(stream);

                if (state == TOGGLE_OFF)
                    state = TOGGLE_ON;
                else
                    state = TOGGLE_OFF;
                column->current.setStreamsMaskState(stream, state);
                configure_bgo(foundBgo); // make the cell right
            }
            button_sensitivity(DataSource->any_change());
        }
    }
}

// decode position, fill in the right stuff.
// for use in simple connect, incremental changes.
void app_frame::configure_bgo(bgo_frame* bgox)
{
    client_column* column = NULL;
    if (bgox)
    {
        // retrieve the normalized cell location that has
        // been encoded in it during update().
        int arow = bgox->getAppRow();
        int acol = bgox->getAppCol();

        if (arow>=0 && acol >= 0) // look at the persistant data source
        {
            if (DataSource)
                column = DataSource->get_column(acol);
            if (column)
                // set the toggle
                bgox->setIdentity(BGO_TOGGLE,
                                  column->current.getStreamsMaskState(
                                      (EvxioClient::StreamType)arow));

            // get the string for the cell.
            bgox->labelString(get_string(arow, acol));
        }
        else // stuff around the edges
        {
            // get the string for the cell.
            bgox->labelString(get_string(arow, acol));
        }
        if (arow == -1)
        {
            // do column headers
            if (DataSource)
                column = DataSource->get_column(acol);
            if (column)
            {
		bgox->labelString(column->current.getName()); // is envision
                bgox->setName((char*) column->current.flushName());
            }
        }
    }
}

// change the destination for a column
void app_frame::change_destination(int col, EV_IO_TYPE iotype, char* name)
{
    EVXA_ULONG streams = 0; 
    client_column* column = DataSource->get_column(col);
    if (column)
      {
	if (input_io_type == EV_IO_TYPE_BEGIN)
	  {
	    column->current.setSocketCmd(name);
	    button_sensitivity(DataSource->any_change());
	    return;
	  }
	
	streams = column->current.getStreamsMask(); // initialize with current settings
	if (iotype == EV_IO_TYPE_DATAVIEWER)
	  streams = DFLT_DV_STRM_LIST;
	else if (iotype == EV_IO_TYPE_PRINTER)
	  streams = DFLT_PRINTER_STRM_LIST;
	else if (iotype == EV_IO_TYPE_FILE)
	  streams = DFLT_FILE_STRM_LIST;
	else if (iotype == EV_IO_TYPE_SOCKET)
	  streams = DFLT_SOCKET_STRM_LIST;
      }
    
    if (!column)
    {
        column = DataSource->add(col);

	// SPR 155080
 	if (iotype == EV_IO_TYPE_DATAVIEWER)
	  streams = DFLT_DV_STRM_LIST;
	else if (iotype == EV_IO_TYPE_PRINTER)
	  streams = DFLT_PRINTER_STRM_LIST;
	else if (iotype == EV_IO_TYPE_FILE)
	  streams = DFLT_FILE_STRM_LIST;
	else if (iotype == EV_IO_TYPE_SOCKET)
	  streams = DFLT_SOCKET_STRM_LIST;
    }

    if (column)
    {
        column->current.setType(iotype);
        column->current.setName(name);
        EV_IO_FLUSH flush = (iotype == EV_IO_TYPE_PRINTER) ?
                            EV_IO_FLUSH_TEST : EV_IO_FLUSH_BEGIN;
        column->current.setFlush(flush);
        column->current.setStreamsMask(streams);
        resync_size();  // tell ss new stats
        update();       // layout row,cols
        draw_list();    // visualize
        button_sensitivity(DataSource->any_change());
    }
}

bgo_frame* app_frame::userCreateBgo()   // you may need this later...
{
    // default bgo_frame
    // constructor, when a new type bgo_frame is used,
    // put it's constructor here.
    toggleBgo* return_bgo = new toggleBgo(local_coord, local_gcm);
    return_bgo->setFont(1);
    return_bgo->setColors(4,6); // cell FG, BG
    return_bgo->setIdentity(BGO_I13, 4); // cell border
    return_bgo->setIdentity(BGO_20, 0); // cell select
    return_bgo->setIdentity(BGO_21, 0); // cell select
    return_bgo->setIdentity(BGO_22, 0); // cell select
    return_bgo->setIdentity(BGO_23, 0); // cell select

    return ((bgo_frame*)return_bgo);   // send it back to matrix_frame::getBgo()
}

// do this AFTER an update(), BEFORE a draw_list()
void app_frame::resync_size()
{
    if (DataSource)
    {
        // find out the number of steps for each dimension
        int cols = 0, rows = 0; // get number of datasource rows
        setAppRows(SS_ROWS);
        if (rows <= 0) rows = 1;
        setLocalRows(SS_ROWS);
        cols =  DataSource->displayable();
        setAppCols(cols);
        setLocalCols(cols);
    }
    else // no datasource, just fill the screen
    {
        setAppRows(SS_ROWS);
        setLocalRows(SS_ROWS);
        setAppCols(10);
        setLocalCols(10);
    }

    update();  // Layout BGOS, see how many will be on screen,
    // then adjust the scroll bars too.
    int slider_size = getCreatedRows()-2;
    if (getCreatedRows() < 2)
        slider_size = 1;

    x_configure_scrollbar(getVsb(), getLocalRows(),
                          slider_size, 1, slider_size);
    slider_size = getCreatedCols()-2;
    if (getCreatedCols() < 2)
        slider_size = 1;
    x_configure_scrollbar(getHsb(), getLocalCols(),
                          slider_size, 1, slider_size);
}

// walks the displayable cells find the requested one
bgo_frame* app_frame::get_frame_bgo(int row, int col)
{
    int arow = -1 , acol = -1, count = 0;

    // walk thru the cache of bgos that are created
    for (count=0; count<cache_length; count++)
    {
        if (bgo_cache[count] != NULL)
            if (bgo_cache[count]->getSafe() == True)
            {
                // actively using it, so
                // retrieve the normalized cell location that has
                // been encoded in it during update().
                arow = bgo_cache[count]->getAppRow();
                acol = bgo_cache[count]->getAppCol();
                if (arow == row && acol == col)
                    return (bgo_cache[count]);
            }
    }
    return (NULL);
}

// walks the displayable cells and assigns text and other attributes.
void app_frame::simpleConnect()
{
    int arow = -1 , acol = -1, count = 0;

    // walk thru the cache of bgos that are created
    for (count=0; count<cache_length; count++)
    {
        if (bgo_cache[count] != NULL)
            if (bgo_cache[count]->getSafe() == True)
            {
                // actively using it, so
                // retrieve the normalized cell location that has
                // been encoded in it during update().
                arow = bgo_cache[count]->getAppRow();
                acol = bgo_cache[count]->getAppCol();

                if (getSelectRow() == arow && getSelectCol() == acol)
                    bgo_cache[count]->setSelect(1);
                else
                    bgo_cache[count]->setSelect(0);

                if (acol == -1)
                    // tag col -1 as read only
                    bgo_cache[count]->setIdentity(BGO_SELECT_DISABLE, 8 );

                // make the cells contents right
                configure_bgo(bgo_cache[count]);
            }
    }
}

// the main work, to get application specific data into string form.
const char* app_frame::get_string(int row, int col)
{
    static char dlog_labels[MAX_DATALOG_NUMBER][100];

    EvxioClient::StreamType stream = (EvxioClient::StreamType) row;

    if (col == -1)
    {
        if (row == -1)
            return "Source:";
        else
        {
            char *strm_name =(char*)EvxioClient::streamName(stream);

            // for dlog streams, append the associated datalog formatter name...
            if (strncmp(strm_name, "Dlog", 4) == 0)
            {
                const char *dlog_str;
                char *index_str = strm_name + 4;
                int index = strtol(index_str, NULL, 10);

                if (index < 0 || index >= MAX_DATALOG_NUMBER)
                    return strm_name;

                // check immediate formats first...
                dlog_str = program->getDatalogString(index, 1, 1);
                if (!(dlog_str && dlog_str[0]))
                    // no immediate format found - check buffered formats...
                   dlog_str = program->getDatalogString(index, 2, 1);

                if (dlog_str && dlog_str[0])
                    sprintf(dlog_labels[index],
                            "%s  (%s)", strm_name, dlog_str);
                else
                    sprintf(dlog_labels[index],
                            "%s  (Unassigned)", strm_name);

                return (dlog_labels[index]);
            }

//	    if ( !program->isSessionTypeUnison()    // 152370 stinger extended validation in unison
	    if (  program->isSessionTypeCadence()    // 152370 stinger extended validation in unison
		 && stream == EvxioClient::Trace )
		return "Trace";

            return EvxioClient::streamName(stream);
        }
    }

    if (!DataSource)
        return "";

    client_column* column = DataSource->get_column(col);
    if (column)
    {
        const char* values[] = {"", "OFF", "ON"};

        return values[column->current.getStreamsMaskState(stream)];
    }
    return "";
}

static void printer_cancel(Widget, XtPointer, XmAnyCallbackStruct*)
{
    XtUnmanageChild(ssPrinter);
    input_dialog_in_progress = False;
    XtFree(selected_printer);
    selected_printer = NULL;
}

static void printer_ok(Widget, XtPointer pointer, XmAnyCallbackStruct*)
{
    app_frame* frame = (app_frame*)pointer;
    frame->change_destination(frame->getSelectCol(),
                              EV_IO_TYPE_PRINTER, selected_printer);
    printer_cancel(NULL, NULL, NULL);
}

static void printer_selected(char *selection, void*)
{
    if (selected_printer)
        XtFree(selected_printer);

    selected_printer = XtNewString(selection);
}

static void file_ok(Widget dialog, XtPointer pointer,
                    XmFileSelectionBoxCallbackStruct* call_data)
{
    input_dialog_in_progress = False;
    XtUnmanageChild(dialog);
    if (call_data->reason == XmCR_CANCEL)
        return;

    char* text;

    if (XmStringGetLtoR(call_data->value,
                        XmSTRING_DEFAULT_CHARSET, &text))
    {
        app_frame* frame = (app_frame*)pointer;

        frame->change_destination(frame->getSelectCol(),
                                  input_io_type,
                                  text);
        XtFree(text);
    }
}

static void file_io_ok(Widget dialog, XtPointer pointer,
                    XmFileSelectionBoxCallbackStruct* call_data)
{
    if (call_data->reason == XmCR_CANCEL)
    {
        input_dialog_in_progress = False;
        XtUnmanageChild(dialog);
        return;
    }

    char *text, *sym; 
    int errno_saved;
    BOOL valid_file = YES;
    bool write_access_failed = false;
    char dir_name[MAXPATHLEN];

    memset(dir_name, 0, sizeof(dir_name));

    if (XmStringGetLtoR(call_data->value,
                        XmSTRING_DEFAULT_CHARSET, &text))
    {
        // check existence.
        if (access(text, F_OK) != 0)   // file does not exist
        {
            strcpy(dir_name, text);
            
            if ( (sym = strrchr(dir_name, '/')) )  // this must be true
                *(++sym) = '\0';
            else  // should never happen
            {
                XBell(XtDisplay(dialog), 50);
                errMgr->issue(ERR_ERROR,
                              "%s: Invalid pathname", text);
            }
            
            if ( (access(dir_name, F_OK) != 0) || (access(dir_name, W_OK) != 0) )
            {   // can not create a file 
                errno_saved = errno;
                valid_file = NO;
            }   
        }
        // file exists. check write permission.
        else if ( file_access_ok(text) == false )
        {
            // doesn't have write permission.
            errno_saved         = EACCES;
            valid_file          = NO;
            write_access_failed = true; 
        }

        if (valid_file)
        {
            input_dialog_in_progress = False;
            XtUnmanageChild(dialog);
            app_frame* frame = (app_frame*)pointer;
            frame->change_destination(frame->getSelectCol(),
                                      input_io_type,
                                      text);
        }
        else
        {
            char szError[1024];
            XBell(XtDisplay(dialog), 50);
            if(write_access_failed)
                errMgr->issue(ERR_ERROR,
                              "%s: %s\nThis dlog file must have r+w permission for user and w permission for group and other", text, strerror_r(errno_saved, szError, 1024));
            else
                errMgr->issue(ERR_ERROR,
                              "%s: %s", text, strerror_r(errno_saved, szError, 1024));
        }
        XtFree(text);
    }
}


static bool file_access_ok(char *filename)
{
    struct stat buf;
    mode_t cur_mod;
    
    if(!filename)
        return false;

    if ( stat(filename, &buf) == 0 )  // success
    {
        cur_mod = buf.st_mode;

        // check user and group write permission
        if ( (cur_mod & S_IWUSR) && (cur_mod & S_IRUSR) &&
             (cur_mod & S_IWGRP) && (cur_mod & S_IWOTH) )  // bitwise comparison
            return true;
        else
            return false;
    }
    else  // not success
        return false;
}
        
    
static int make_printer_list(data_columns* ds)
{
    if (num_printers < 0)
        num_printers = ltxprint_printers(&printer_list);

    int count = num_printers;

    for (int i = 0; i < num_printers; ++i)
    {
        if (ds->match(printer_list[i], EV_IO_TYPE_PRINTER))
            --count;
    }

    return count;
}

static void new_client_name(void* pointer, char* name)
{
    if (name)
    {
        app_frame* frame = (app_frame*)pointer;
        frame->change_destination(frame->getSelectCol(),
                                  input_io_type, name);
    }
    input_dialog_in_progress = False;

    if (input_io_type == EV_IO_TYPE_DATAVIEWER)
        dv_name_input = NULL;
    else if (input_io_type == EV_IO_TYPE_SOCKET)
        socket_name_input = NULL;
    else if (input_io_type == EV_IO_TYPE_SOCKET)
        socket_path_input = NULL;
}

static Boolean unique_name(void* data, char* test)
{
    data_columns* ds = (data_columns*) data;

    return !ds->match(test, input_io_type);
}

static void client_name_verify(Widget w, XtPointer, XmTextVerifyPtr cbs)
{
    if (cbs->text->ptr)
    {
        for (int i = 0; i < cbs->text->length; ++i)
        {
            char c = cbs->text->ptr[i];
            if (isgraph(c))
                continue;

            cbs->doit = False;
            XBell(XtDisplay(w), 50);
            return;
        }
    }
}

static void post_dialog(EV_IO_TYPE io_type, app_frame* frame, XEvent* event)
{
    if (!frame)
        return;

    Widget shell_child;
    char *initial_input;

    data_columns* ds = frame->get_datasource();
    int col = frame->getSelectCol();
    client_column* column = ds->get_column(col);
    if (column)
        initial_input = column->current.getName();
    else
        initial_input = NULL;

    if (io_type == EV_IO_TYPE_PRINTER)
    {
        if (ssPrinter == NULL)
        {
            ssPrinter = CreateDialogShell(spreadsheetBox, event,
                                          "IOStreamsPrinter");
            ButtonBox* b_box = new ButtonBox(ssPrinter);
            b_box->addButton("Ok", NULL,
                             (XtCallbackProc)printer_ok, (XtPointer) frame, true);
            b_box->addButton("Cancel", NULL,
                             (XtCallbackProc)printer_cancel, (XtPointer) NULL);
            XtVaSetValues(ssPrinter, XmNdefaultButton,
                          b_box->defaultButton, NULL);

            printer_slist = new SList(ssPrinter, "Printer:", printer_selected,
                                      (XtPointer) NULL);
            XtVaSetValues(printer_slist->wMain,
                          XmNleftAttachment, XmATTACH_FORM,
                          XmNleftOffset, 5,
                          XmNrightAttachment, XmATTACH_FORM,
                          XmNrightOffset, 5,
                          NULL);
            XtAddCallback(printer_slist->wList, XmNdefaultActionCallback,
                          (XtCallbackProc) printer_ok, (XtPointer) frame);

            XtVaCreateManagedWidget("separator",
                                    xmSeparatorGadgetClass, ssPrinter,
                                    XmNleftAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_FORM,
                                    XmNtopAttachment, XmATTACH_WIDGET,
                                    XmNtopWidget, printer_slist->wMain,
                                    XmNtopOffset, 10,
                                    XmNbottomAttachment, XmATTACH_WIDGET,
                                    XmNbottomWidget, b_box->wBox,
                                    NULL);
            input_io_type = EV_IO_TYPE_PRINTER;
            input_dialog_in_progress = True;
        }
        make_printer_list(ds);
        printer_slist->setItems(num_printers, printer_list);
        char *default_printer = ltxprint_default_printer();
        int initial_choice = -1;
        for (int i = 0; i < num_printers; ++i)
        {
            // remove any printers that are already clients.  If the default
            // printer is still in the list, make it the initial choice,
            // otherwise make the first remaining element the initial choice.
            if (ds->match(printer_list[i], EV_IO_TYPE_PRINTER))
                printer_slist->deleteItem(printer_list[i]);
            else if (initial_choice == -1
                     || strcmp(printer_list[i], default_printer) == 0)
                initial_choice = i;
        }

        printer_slist->selectItem(printer_list[initial_choice], True);
        printer_slist->addItem( "DefaultPrinter", 1 );

        shell_child = ssPrinter;
    }
    else if (io_type == EV_IO_TYPE_FILE)
    {
        if (ssFile == NULL)
        {
            ssFile = CreateFileSelectionDialog(spreadsheetBox,
                                               "IOStreamsFile",
                                               (XtCallbackProc)file_io_ok,
                                               (XtPointer)frame);
        }
        input_dialog_in_progress = True;
        input_io_type = EV_IO_TYPE_FILE;
        shell_child = ssFile;
        setFileSelectOkSensitive(shell_child);
    }
    else if (io_type == EV_IO_TYPE_DATAVIEWER)
    {
        if (dv_name_input == NULL)
        {
            dv_name_input = new SimpleInput(spreadsheetBox,
                                            "UniqueDataViewerName",
                                            "Name:",
                                            new_client_name,
                                            frame,
                                            initial_input,
                                            (XtCallbackProc) client_name_verify,
                                            event,
                                            False);
            dv_name_input->validateProc(unique_name, ds);
            input_io_type = EV_IO_TYPE_DATAVIEWER;
        }
        input_dialog_in_progress = True;
        dv_name_input->display();
        return;
    }
    else if (io_type == EV_IO_TYPE_SOCKET)
    {
        if (socket_name_input == NULL)
        {
            socket_name_input = new SimpleInput(spreadsheetBox,
                                                "UniqueSocketName",
                                                "Name:",
                                                new_client_name,
                                                frame,
                                                initial_input,
                                                (XtCallbackProc) client_name_verify,
                                                event,
                                                False);
            socket_name_input->validateProc(unique_name, ds);
            input_dialog_in_progress = True;
            input_io_type = EV_IO_TYPE_SOCKET;
        }
        socket_name_input->display();
        return;
    }
    else if (io_type == EV_IO_TYPE_BEGIN)
    {
        if (socket_path_input == NULL)
        {
            socket_path_input = CreateFileSelectionDialog(frame->getDa(),
                                                          "SocketPath",
                                                          (XtCallbackProc)file_ok,
                                                          (XtPointer)frame);
        }
        char path[MAXPATHLEN];

        strcpy(path, column->current.getSocketCmd());
        if (path[0])
        {
            char* p = strrchr(path, '/');
            if (p)
            {
                *p = '\0';
                HString dir = path;
                dir += "/*";
                XmString xm_dirmask = XmStringCreateSimple((char*)dir.data());
                XmFileSelectionDoSearch(socket_path_input, xm_dirmask);
                XmStringFree(xm_dirmask);
                XmString str = XmStringCreateSimple(p+1);
                Widget list = XmFileSelectionBoxGetChild(socket_path_input,
                                                         XmDIALOG_LIST);
                XmListSelectItem(list, str, True);
                XmListSetItem(list, str);
                XmStringFree(str);
            }
        }

        input_dialog_in_progress = True;
        input_io_type = EV_IO_TYPE_BEGIN;
        shell_child = socket_path_input;
        setFileSelectOkSensitive(shell_child);
    }
    else
        return;

    if (!raise_if_managed(shell_child))
        XtManageChild(shell_child);
}


// create gcm object
// This function needs to be non-static because all spreadsheets will
// use this object ( I/O streams, EVX Datalog. OpVars ) 7-22-98 VG
void create_support_objects(Widget seed_widget)
{
    if (gcm == NULL)
      {
        gcm = new Gcm;  // make a X Graphics Context Manager, 1 per program

        // initialize data
        gcm->set_display(XtDisplay(seed_widget));
        gcm->set_screen(DefaultScreen(gcm->get_display()));
        gcm->set_planes(XDisplayPlanes(gcm->get_display(),  gcm->get_screen()));
        gcm->set_cmap(DefaultColormap(gcm->get_display(),  gcm->get_screen()));
        if (gcm->get_planes() > 1)  gcm->color_init(); // color initialization
        else  gcm->mono_init();
        gcm->init_font(GCM_FONT_0, gcm->get_display(),
                       "variable", "xdefFont", "sheetDemo");
        gcm->init_font(GCM_FONT_1, gcm->get_display(),
                       "variable", "cellFont", "sheetDemo");
        gcm->init_color(3, gcm->get_display(), gcm->get_cmap(),
                        "black", "cellBorder", "sheetDemo", GCM_BLACK);
        gcm->init_color(4, gcm->get_display(), gcm->get_cmap(),
                        "black", "cellForeground", "sheetDemo", GCM_BLACK);
        gcm->init_color(5, gcm->get_display(), gcm->get_cmap(),
                        "yellow", "resizeLine", "sheetDemo", GCM_BLACK);
        gcm->init_color(6, gcm->get_display(), gcm->get_cmap(),
                        "gray", "readOnlyColor", "sheetDemo", GCM_WHITE);
        gcm->init_color(7, gcm->get_display(), gcm->get_cmap(),
                        "#F3E4C5", "toggleColor", "sheetDemo", GCM_BLACK);

	gcm->init_color(8, gcm->get_display(), gcm->get_cmap(), 
			"#DBECFC", "headingBackground", "sheetDemo", GCM_BLACK ); // was cellHeader
        gcm->init_color(9, gcm->get_display(), gcm->get_cmap(),
                         "#F3E4C5", "cellSelect", "sheetDemo", GCM_BLACK);
        // init all GCs
        Window window;
        for (window = XtWindow(seed_widget);
             !window;
             seed_widget = XtParent(seed_widget),
             window = XtWindow(seed_widget));
        gcm->init_gc(-1, window, GCM_FONT_0, 0);
        XSetState(gcm->get_display(), (GC)gcm->get_GC(GCM_5),
                  gcm->get_color(0), gcm-> get_color(1), GXxor, AllPlanes);
        XSetForeground(gcm->get_display(), (GC)gcm->get_GC(GCM_5),
                       gcm->get_color(1));
        gcm->scan_Xdefaults((char *) "Optool");
        gcm->change_font_in_gc(GCM_FONT_0, GCM_0);
        gcm->change_font_in_gc(GCM_FONT_0, GCM_1);
        gcm->change_font_in_gc(GCM_FONT_0, GCM_2);
        gcm->change_font_in_gc(GCM_FONT_0, GCM_4);
        gcm->change_font_in_gc(GCM_FONT_1, GCM_3);
        gcm->change_font_in_gc(GCM_FONT_1, GCM_5);

        gcm->init_standard_cursor(GCM_CURSOR_0, gcm->get_display(),
                                  window, XC_watch);
        gcm->init_standard_cursor(GCM_CURSOR_1, gcm->get_display(),
                                  window, XC_dotbox);
        gcm->init_standard_cursor(GCM_CURSOR_2, gcm->get_display(),
                                  window, XC_icon);
        gcm->init_standard_cursor(GCM_CURSOR_3, gcm->get_display(),
                                  window, XC_sb_v_double_arrow);
        gcm->init_standard_cursor(GCM_CURSOR_4, gcm->get_display(),
                                  window, XC_sb_h_double_arrow);
        XFlush( gcm->get_display() );

    }
}

static void button_sensitivity(Boolean state)
{
    XtSetSensitive(b_box->children[0], state);
    XtSetSensitive(b_box->children[1], state);
}

static void close_box(Widget, XtPointer widget, XtPointer)
{
    XtUnmanageChild((Widget)widget);
}

static void create_dialog_box(Widget seed_widget)
{
    b_box = new ButtonBox(seed_widget);

    spreadsheetBox
        = XtVaCreateManagedWidget("spreadsheetWindow",
                                  xmScrolledWindowWidgetClass,
                                  seed_widget ,
                                  XmNscrollingPolicy, XmAPPLICATION_DEFINED,
                                  XmNscrollBarDisplayPolicy, XmSTATIC,
                                  XmNvisualPolicy,  XmVARIABLE,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNtopOffset, 5,
                                  XmNleftOffset, 5,
                                  XmNrightOffset, 5,
                                  NULL);
    Widget vsb = XtVaCreateManagedWidget("vScrollbar",
                                         xmScrollBarWidgetClass, spreadsheetBox,
                                         XmNorientation, XmVERTICAL,
                                         NULL);
    Widget hsb = XtVaCreateManagedWidget("hScrollbar",
                                         xmScrollBarWidgetClass, spreadsheetBox,
                                         XmNorientation, XmHORIZONTAL,
                                         NULL);
    Widget bgo_area = XtVaCreateManagedWidget("sDrawingArea",
                                              xmDrawnButtonWidgetClass,
                                              spreadsheetBox,
                                              XmNmarginHeight, 0,
                                              XmNmarginWidth, 0,
                                              XmNshadowThickness, 0,
                                              XmNwidth, 640,
                                              XmNheight, 400,
                                              NULL);

    demoFrame = new app_frame(gcm, bgo_area, vsb, hsb, NULL);
    
    XtVaCreateManagedWidget("separator",
                            xmSeparatorGadgetClass, seed_widget,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_FORM,
                            XmNtopAttachment, XmATTACH_WIDGET,
                            XmNtopWidget, spreadsheetBox,
                            XmNtopOffset, 10,
                            XmNbottomAttachment, XmATTACH_WIDGET,
                            XmNbottomWidget, b_box->wBox,
                            NULL);

    b_box->addButton("Ok", NULL,
                     (XtCallbackProc)app_frame::do_spreadsheet_ok,
                     (XtPointer)demoFrame, true);
    b_box->addButton("Apply", NULL,
                     (XtCallbackProc)app_frame::do_spreadsheet_apply,
                     (XtPointer)demoFrame);
    b_box->addButton("Dismiss", NULL,
                     (XtCallbackProc)close_box, (XtPointer)seed_widget);
    XtVaSetValues(seed_widget, XmNdefaultButton, b_box->defaultButton, NULL);

    XtAddCallback(seed_widget, XmNmapCallback,
                  (XtCallbackProc)app_frame::do_spreadsheet_map,
                  (XtPointer)demoFrame);
}

// creates the visual components of a spreadsheet
void io_streams_box(Widget parent)
{
    if (!spreadsheetBox)
    {
        create_support_objects(parent);
        create_dialog_box(parent);
        XtManageChild(spreadsheetBox);
    }
}




//
// Local Variables:
// c-file-style: "envision"
// End:
//

