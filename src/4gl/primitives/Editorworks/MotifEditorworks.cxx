////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#include <Xm/Xm.h>
#include <X11/IntrinsicP.h>
#include <X11/cursorfont.h>
#include <Xm/MenuShell.h>
#include <MotifEditorworks.hxx>

#define RESIZER_SIZE 10
#define CENTER_FIX 2

extern XtPointer BX_CONVERT(Widget, const char *, const char *, int, Boolean *);
const char* comment_xpm[] = { 
"16 16 9 1", 
"  c None", 
"! c #000000", 
"# c #333366", 
"$ c #6600CC", 
"% c #CC9933", 
"& c #CCCC33", 
"' c #5F5F5F", 
"( c #969696", 
") c #FFFFFF", 
"  ' ' ' ' '     ", 
"'''''''''''''   ", 
"')')')')')')'   ", 
"')))))))))))'   ", 
"')))))))))))'  !", 
"')((((((((()' !$", 
"')))))))))))'!$#", 
"')((((((((()!$##", 
"'))))))))))!$##!", 
"')((((((((!!!#! ", 
"'))))))))!&%!!  ", 
"')((((((!&%%!   ", 
"'))))))!!!!!!   ", 
"')((((!(((()'   ", 
"')))))))))))'   ", 
"'''''''''''''   "};
 
const char * copy_xpm[] = {
"16 16 3 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffffff",
"                ",
"``````          ",
"`aaaa``         ",
"`a``a`a`        ",
"`aaaa```````    ",
"`a```a`aaaa``   ",
"`aaaaa`a``a`a`  ",
"`a`````aaaa```` ",
"`aaaaa`a```aaa` ",
"`a`````aaaaaaa` ",
"`aaaaa`a`````a` ",
"```````aaaaaaa` ",
"      `a`````a` ",
"      `aaaaaaa` ",
"      ````````` ",
"                "};

const char * cut_xpm[] = {
"16 16 3 1 0 0",
" 	s None	c None",
".	c black",
"X	c red",
"                ",
"     .   .      ",
"     .   .      ",
"     .   .      ",
"     .. ..      ",
"      . .       ",
"      ...       ",
"       .        ",
"      XXX       ",
"      X XXX     ",
"    XXX X  X    ",
"   X  X X  X    ",
"   X  X X  X    ",
"   X  X  XX     ",
"    XX          ",
"                "};

const char * find_xpm[] = {
"16 16 3 1 -1 -1",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor6	m white	c yellow",
"                ",
"                ",
"   ...   ...    ",
"   .X.   .X.    ",
"   ...   ...    ",
"  ..... .....   ",
"  .X... .X...   ",
" .............  ",
"..X...X..X..... ",
"..X...X..X..... ",
"..X......X..... ",
"....... ....... ",
".X...     .X... ",
".X...     .X... ",
".....     ..... ",
"                "};

const char * func_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	c #999999999999",
"    ...X        ",
"   .....X       ",
"  ..X  ..       ",
"  ..X           ",
"  ..X           ",
"   ..X          ",
"   ...X         ",
"    ..X         ",
"  ....X..X      ",
" ........X      ",
" ..X....X..X ..X",
"    ..XX ..X ..X",
"    ..X    ..X  ",
"    ..X    ..X  ",
".X....X  ..X ..X",
" ....X   ..X ..X"};

const char * open_xpm[] = {
"16 16 6 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffff9b",
"b	c  #ad8800",
"c	c  #ffffff",
"d	c  #0000ff",
"                ",
"         ddd    ",
"        d   d d ",
"             dd ",
" ```        ddd ",
"`ccc```````     ",
"`aaaaaaaaa`     ",
"`aaaaaaaaa`     ",
"`aaaa```````````",
"`aaa`bbbbbbbbb` ",
"`aa`bbbbbbbbb`  ",
"`a`bbbbbbbbb`   ",
"``bbbbbbbbb`    ",
"```````````     ",
"                ",
"                "};

const char * paste_xpm[] = {
"16 16 6 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #c6c6c6",
"b	c  #848484",
"c	c  #ffffff",
"d	c  #debd9c",
"     ````       ",
" `````cc`````   ",
"`ddd`cccc`ddd`  ",
"`db`aaaaaa`bd`  ",
"`db````````bd`  ",
"`dddddddddddd`  ",
"`dddddddddddd`  ",
"`ddddd````````  ",
"`ddddd`ccccc``  ",
"`ddddd`c```c`c` ",
"`ddddd`ccccc``` ",
"`ddddd`c```ccc` ",
"`ddddd`ccccccc` ",
"`ddddd`c`````c` ",
" ``````ccccccc` ",
"      ````````` "};

const char * printer_xpm[] = {
"16 16 4 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffff9c",
"b	c  #ffffff",
"                ",
"      ````````` ",
"      `bbbbbbb` ",
"      `b````bb` ",
"     `bbbbbbb`  ",
"     `b````bb```",
"    `bbbbbbb`aa`",
"  ```````````a``",
" `aaaaaaaaaaa`b`",
"````````````````",
"`aaaaaaaaaaaaaa`",
"`aaaaaaaa```aaa`",
"`aaaaaaaaaaaaaa`",
" `````````````a`",
"  `aaaaaaaaa`a` ",
"  ````````````  "};

const char * redo_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	c #FFFF00000000",
"X	s iconColor3	m black	c red",
"                ",
"                ",
"      ....      ",
"    ........    ",
"   ...    ...   ",
"   ..      ..   ",
"  ..        ..  ",
"  ..        ..  ",
"  ..        ..  ",
"  ..     X  ..  ",
"   ..    . ..   ",
"   ..    ....   ",
"         ...    ",
"         ....X  ",
"                ",
"                "};

const char * ev_savegeo_xpm[] = {
"16 16 6 1 0 0",
" 	s iconColor1	m black	c black",
".	s none	m none	c none",
"X	s iconGray1	m white	c #dededededede",
"o	s iconGray8	m black	c #212121212121",
"O	s iconColor5	m black	c blue",
"+	s iconColor2	m white	c white",
"    ........    ",
" XXX........XXX ",
" X .......... X ",
" X.ooooooooo .X ",
"...oOOOOOOOOo...",
"...oOOOOOOOOo...",
"...oOOOOOOOOo...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
"...o++++++++o...",
" X.oooooooooo.X ",
" X .......... X ",
" XXX........XXX ",
"    ........    "};


const char* ufunc_xpm[] = {
"16 16 4 1",
"  c None",
"! c #000000",
"# c #FFB591",
"$ c #FFFFFF",
"           !!   ",
"  !!!     !  !  ",
" !$$$!   !      ",
"!$$$$$!  !      ",
"!$$$$$!   !     ",
"!$$$$$!   !     ",
" !$$$!     !    ",
"  !!!      !    ",
"!!!!!!!! !!!!!  ",
"!######!   !    ",
"!######!   !    ",
"!######!   !    ",
"!######!   ! ! !",
"!######!   !  ! ",
"!######! ! ! ! !",
"!!!!!!!!  !     "};

const char * undo_xpm[] = {
"16 16 2 1 0 0",
" 	s none	m none	c none",
".	s iconColor5	m black	c blue",
"                ",
"                ",
"      ....      ",
"    ........    ",
"   ...    ...   ",
"   ..      ..   ",
"  ..        ..  ",
"  ..        ..  ",
"  ..        ..  ",
"  ..  .     ..  ",
"   .. .         ",
"   ....         ",
"    ...         ",
"  .....         ",
"                ",
"                "};

const char * zoomin_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor2	m white	c white",
"                ",
"    ....        ",
"  ..XXXX..      ",
"  .XX..XX.      ",
" .XXX..XXX.     ",
" .X......X.     ",
" .X......X.     ",
" .XXX..XXX.     ",
"  .XX..XX.      ",
"  ..XXXX..      ",
"    ....  ..    ",
"          ...   ",
"           ...  ",
"            ... ",
"             .. ",
"                "};

const char * zoomout_xpm[] = {
"16 16 3 1 0 0",
" 	s none	m none	c none",
".	s iconColor1	m black	c black",
"X	s iconColor2	m white	c white",
"                ",
"    ....        ",
"  ..XXXX..      ",
"  .XXXXXX.      ",
" .XXXXXXXX.     ",
" .X......X.     ",
" .X......X.     ",
" .XXXXXXXX.     ",
"  .XXXXXX.      ",
"  ..XXXX..      ",
"    ....  ..    ",
"          ...   ",
"           ...  ",
"            ... ",
"             .. ",
"                "};

const char * blankdoc_xpm[] = {
"16 16 3 1",
" 	s None	c None",
"`	c  #000000",
"a	c  #ffffff",
"                ",
"  ````````      ",
"  `aaaaaa``     ",
"  `aaaaaa`a`    ",
"  `aaaaaa````   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  `aaaaaaaaa`   ",
"  ```````````   ",
"                ",
"                "};

const char * display_menu_strings[] =
{
    "Value",
    "Expression",
    "MultiValue",
    "MultiRange",
    NULL
};


/***********************************************************************************************
*
*
*                               EW_Tile
*
*
************************************************************************************************/
EW_Tile::EW_Tile( EW_MotifLayout * layout, EW_TileZone *parent, EW_MotifEditor *edn )
: EW_Element(EW_TILE_FTYPE, parent),
_layoutManager(layout),
type (EWTILE_SINGLE),
editor (edn),
size_pixel(-1),
size_best(-1)
{ 
  if (edn) // fish out editor widget, set the XmNresizePolicy to none 
    {      // so they dont wreck the layout conditions.
      Widget mywid = edn->GetWidget();
      if(mywid) /// LM2 requires this
	XtVaSetValues(mywid, XmNresizePolicy, XmRESIZE_NONE, NULL );
    }
}

EW_Tile::~EW_Tile()
{
    if(editor)
    {
        // get the editor's widget before deleting the editor
        Widget goner = editor->GetWidget();

        // doing this first so the editor can remove any appropriate callbacks
        delete editor;
        editor = NULL;

        // now delete the widget
        if (goner)
        {
            XtUnmanageChild(goner);
            XtDestroyWidget(goner);
        }

    }
}

void EW_Tile::SetType (EW_TILE_TYPE etype )
{
    type = etype;
}
EW_TILE_TYPE EW_Tile::GetType()
{
    return(type);
}

void EW_Tile::Reparent( EW_Element * )
{
} // apparently not an allowed option

void EW_Tile::SetEditor ( EW_MotifEditor *ed )
{
    editor = ed;
}

EW_MotifEditor *EW_Tile::GetEditor()
{
    return(editor);
}

void EW_Tile::UnEditor()
{
    editor = NULL;
}

void EW_Tile::SetTitleString( const char* )
{
} // soon...

void EW_Tile::SetSize ( int sizex ) 
{
    size_pixel = sizex;
}

int EW_Tile::GetSize()
{
     return(size_pixel);
}

void EW_Tile::SetBest ( int sizex ) 
{
    size_best = sizex;
}

int EW_Tile::GetBest()
{
     return(size_best);
}

void EW_Tile::MapTile ( int x1, int y1, int x2, int y2 ) // fix tile positions in percentages
{
    if(editor == NULL){return;}

    Widget mywid = editor->GetWidget(); // get from editor
    Widget parent = NULL;

//     TR_DEBUG5(SPEC_TOOL,BIT_15 ,0,"EW_Tile::MapTile(%d,%d,%d,%d) %s\n",
//               x1,y1,x2,y2, mywid?XtName(mywid):"No Widget");
//     fprintf( stderr, "   EW_Tile::MapTile() %s = %d,%d,%d,%d  (%dx%d)\n",
// 	     mywid?XtName(mywid):"No Widget", x1,y1,x2,y2, x2-x1, y2-y1);

    if(mywid)
      if( XtIsRealized(mywid) ) // otherwise it crashes on startup
        {
	  int ax=x1,ay=y1,aw=x2-x1,ah=y2-y1; // check the values for goodness
	  if ( ax<0 ) ax=0; // keep the origins positive and 
	  if ( ay<0 ) ay=0; // dont let the widget get to be 0 sized. 
	  if ( aw<1 ) aw=1; 
	  if ( ah<1 ) ah=1;

	  XtVaSetValues(mywid, 
			XmNtopAttachment, XmATTACH_FORM, 
			XmNleftAttachment, XmATTACH_FORM, 
			XmNbottomAttachment, XmATTACH_NONE,
			XmNrightAttachment, XmATTACH_NONE,
			XmNtopOffset, ay, //y1, 
			XmNleftOffset, ax, //x1,
			XmNwidth, aw, //x2-x1, 
			XmNheight, ah, //y2-y1,
			NULL );
	  //  XtManageChild (mywid);  // make it show?
        }
}

void EW_Tile::DebugDump()
{
    fprintf( stderr, "EW_Tile 0x%tX type=%X ed=0x%tX, pixel=%d want=%d\n",
             (uintptr_t)this, type, (uintptr_t)editor, size_pixel, size_best); // 32_to_64_porting
}  


/***********************************************************************************************
*
*
*                               EW_TabTile
*
*
************************************************************************************************/
const int TAB_MENU_COMMENTS = 2;
const int TAB_MENU_RENAME = 4;
const int TAB_MENU_CLONE = 5;
const int TAB_MENU_CLOSE = 7;
const int TAB_MENU_CLOSE_ALL = 8;



/// \todo why isn't the tab orientation configurable?
EW_TabTile::EW_TabTile(EW_MotifLayout * layout, EW_TileZone *parent)
: EW_Tile (layout, parent, NULL),
tman(NULL)
{
    SetType (EWTILE_TABTOP);
    if(parent)
    {
        EW_MotifLayout *molo = (EW_MotifLayout*)parent->GetParent(EW_LAYOUTMAN_FTYPE);
        if(molo )
        {
            Widget parenW = molo->GetLayoutWidget(); // get the parent widget to create the tabbym 
            tman = new evm_tab_manager ( parenW, EVM_TAB_TOP, 7 ); 

	    // fish out the tabmgr widget, set the XmNresizePolicy to none 
	    // so they dont wreck the layout conditions.
	    Widget mywid = tman->get_manager();
	    if(mywid) /// LM2 requires this
	      XtVaSetValues(mywid, XmNresizePolicy, XmRESIZE_NONE, NULL );
	    
            // get the tabs drawing widget not the whole widget otherwise you only get the 
            // pop-up the first time.
            m_popup_menu = new evm_multimenu(GetTabDrawingWidget(), 2 );
            m_popup_menu->set_info_pointer ( (XtPointer)this );

            m_popup_menu->add_menu( EW_TAB_MENU, "tileTabMenu", (XtCallbackProc)EW_TabTile::doTabMenu);

            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmTITLE ); // 0 - title...
            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmSEPARATOR ); // 1
            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmPUSHBUTTON ); // 2 Comments...
            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmSEPARATOR ); // 3
            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmPUSHBUTTON ); // 4 Rename...
            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmPUSHBUTTON ); // 5 Clone...
            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmSEPARATOR );  // 6
            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmPUSHBUTTON ); // 7 Close
            m_popup_menu->add_menu_entry( EW_TAB_MENU, XmPUSHBUTTON ); // 8 Close All

            /// turn on the close service functionality 
            /// \todo make this into something configurable
            tman->set_close_service(1);

            /// register with the tab manager
            tman->set_call_data((void*)this);

            /// set the closer callback so we can keep our interface up to date
            tman->delete_page(EW_TabTile::delete_tab_cb);

            /// so we know what the new page is
            tman->add_page_change(EW_TabTile::select_tab_cb);

            /// so we know when a tab menu is requested
            tman->add_post_callback(EW_TabTile::menu_tab_cb);

            /// so we know when a double click occurs
            tman->add_doubleclick(EW_TabTile::dclick_tab_cb);
        }
    }
}

EW_TabTile::~EW_TabTile()
{
    if(editor)
    {
        delete editor;
        editor = NULL;
    }

    if(tman)
    {
        delete tman;
        tman = NULL;
    }

    if(m_popup_menu)
    {
        delete m_popup_menu;
        m_popup_menu = NULL;    
    }
}

/**
 * delete_tab_cb motif event received when the current tab is
 * being deleted
 * 
 * @param goner - form widget of the editor to be
 *               deleted/closed
 * @param  - no idea
 * @param call_data  evm_tab_manager
 */
void EW_TabTile::delete_tab_cb(Widget goner, XtPointer, XtPointer call_data)
{
    evm_tab_manager * etm = (evm_tab_manager*)call_data;
    if(etm == NULL){return;}

    EW_TabTile* tabTile = (EW_TabTile*)etm->get_call_data();
    if(tabTile == NULL) { return; }

    EW_MotifLayout * molo = tabTile->GetLayoutManager();
    if(goner && molo)
    {
        EW_Event * event = new EW_Event(EW_Event::EW_TAB_DELETE_ID,EW_NULL_DATA_TYPE, NULL);
  //      EW_Element *element = manager->getElement(goner);

        molo->deleteTabEvent(molo, event);

        delete event;
        event = NULL;
    }
}
/**
 * select_tab_cb motif event received when the tab is selected
 * (that is, there is a page change going on)
 * 
 * @param gonnabe - form widget of the editor to be
 *                  changed to
 * @param call_data  evm_tab_manager
 */
void EW_TabTile::select_tab_cb(Widget gonnabe, XtPointer, XtPointer call_data)
{
    evm_tab_manager * etm = (evm_tab_manager*)call_data;
    if(etm == NULL) {return;}

    EW_TabTile* tabTile = (EW_TabTile*)etm->get_call_data();
    if(tabTile == NULL) { return; }

    EW_MotifLayout * molo = tabTile->GetLayoutManager();
    if(gonnabe && molo)
    {
        EW_Event * event = new EW_Event(EW_Event::EW_TAB_SELECT_ID,EW_NULL_DATA_TYPE, NULL);
       // EW_Element *element = manager->getElement(gonnabe);

        molo->selectTabEvent(molo, event);

        delete event;
        event = NULL;
    }
}
/**
 * menu_tab_cb motif event received when the tab is M3'd
 * (that is, need to popup). Unlike the other motif events, this
 * event is handled internally to the Motif layout manager.
 * 
 * @param  client_data - XEvent that triggered this
 * @param call_data  - evm_tab_manager
 */
void EW_TabTile::menu_tab_cb(Widget, XtPointer client_data, XtPointer call_data)
{
    evm_tab_manager * etm = (evm_tab_manager*)call_data;
    if(etm == NULL)  { return; }

    XEvent * event = (XEvent*)client_data;
    if(event == NULL) { return; }

    EW_TabTile* tabTile = (EW_TabTile*)etm->get_call_data();
    if(tabTile == NULL) { return; }

    tabTile->postTabMenu(event);
}

/**
 * Post the tab menu
 * @param xevent
 */
void EW_TabTile::postTabMenu(XEvent * xevent)
{
    if(m_popup_menu)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_15 ,0, "EW_TabTile::postTabMenu called\n");
        //fprintf(stderr, "EW_TabTile::postTabMenu called\n");

        m_popup_menu->popup_menu(EW_TAB_MENU, (XButtonPressedEvent*)xevent);
    }
}

/**
 * menu_tab_cb motif event received a double click
 * 
 * @param darea - tab manager's drawing area widget
 * @param  client_data -tab number selected
 * @param call_data  -  evm_tab_manager
 */
void EW_TabTile::dclick_tab_cb(Widget darea, XtPointer client_data, XtPointer call_data)
{
    evm_tab_manager * etm = (evm_tab_manager*)call_data;
    if(etm == NULL){return;}

    EW_TabTile* tabTile = (EW_TabTile*)etm->get_call_data();
    if(tabTile == NULL) { return; }

    EW_MotifLayout * molo = tabTile->GetLayoutManager();
    if(darea && molo)
    {
        EW_Event * event = new EW_Event(EW_Event::EW_TAB_DCLICK_ID,EW_NULL_DATA_TYPE, NULL);
       // EW_Element *element = manager->getElement(darea);

        molo->dclickTabEvent(molo, event);

        delete event;
        event = NULL;
    }
}


// 1 Comments...
// 2
// 3 Rename...
// 4 Clone...
// 5
// 6 Close
void EW_TabTile::doTabMenu(Widget w, XtPointer client_data, XtPointer)
{
    // This should really be using an enum.
    intptr_t menu_item = reinterpret_cast<intptr_t&>(client_data);
    EW_TabTile * tabTile = ( EW_TabTile *)evm_get_info_pointer ( w );
    if(tabTile == NULL) {return;}

    EW_MotifLayout * molo = tabTile->GetLayoutManager();
    if(molo == NULL) {return;}

    EW_Event::EW_EVENT_ID event_id = EW_Event::EW_EVENT_NONE_ID;

    switch( menu_item )
    {
        case TAB_MENU_COMMENTS: // 2Comments...
            {
                event_id = EW_Event::EW_TAB_COMMENTS;
            }
            break;
        case TAB_MENU_RENAME:// 4 Rename...
            {
                event_id = EW_Event::EW_TAB_RENAME;
            }
            break;
        case TAB_MENU_CLONE:// 5 Clone...
            {
                event_id = EW_Event::EW_TAB_CLONE;
            }
            break;
        case TAB_MENU_CLOSE:// 7 Close
            {
                event_id = EW_Event::EW_TAB_CLOSE;
            }
            break;
        case TAB_MENU_CLOSE_ALL: // 8 Close All
            {
                event_id = EW_Event::EW_TAB_CLOSE_ALL;
            }
            break;
        default:
            break;
    }

    if(event_id)
    {
        EW_Event * event = new EW_Event(event_id,EW_NULL_DATA_TYPE, NULL);
       // EW_Element *element = manager->getElement(darea);

        molo->tabEvent(molo, event);

        delete event;
        event = NULL;
    }
}


Widget EW_TabTile::TabParent()
{
    if(tman)
        return(tman->get_manager());
    return(NULL);
}

Widget EW_TabTile::GetTabDrawingWidget()
{
    if(tman)
        return(tman->get_tabs());
    return(NULL);
}

void EW_TabTile::ReloadTabContext(int page)
{
    if(tman)
    {
        EW_MotifEditor * edx = (EW_MotifEditor*)tman->get_tab_editor(page);
        if(edx)
        {
            char buffer[16]; // HELP tab name should come thru the EW_MotifEditor
            sprintf ( buffer, "Page %d", page ); // fake the name for now 

            const char * name = NULL;
            EW_Context * cxt = edx->GetContext();
            if(cxt) { name = cxt->m_name;}

            tman->set_tab_name(page, name? name:buffer);
            tman->render();
        }
    }
}

// HELP -- tabby only contains widgets, not editors, 
// will we need a editor tabby?
void EW_TabTile::SetTabEditor (int page, EW_MotifEditor *edx ) 
{
    if(tman && edx)
    {
        char buffer[16]; // HELP tab name should come thru the EW_MotifEditor
        sprintf ( buffer, "Page %d", page ); // fake the name for now 

        const char * name = NULL;
        EW_Context * cxt = edx->GetContext();
        if(cxt) { name = cxt->m_name;}

        tman->insert_tab( page, name? name:buffer, edx->GetWidget(), edx ); // insert a new tab name, child.

        // using the editor type guarantes that we can figure out the stupid
        // location
        int slot = (int)edx->GetEditorType();
        if(slot >= 0)
        {
            Pixmap pm = tman->get_pm_at(slot);
            if(pm == None)
            {
                // if it's not already there, then we have to load it
                const char ** pixmap_data = edx->GetPixmapData();
                if (pixmap_data)
                {
                    tman->set_icon(slot, pixmap_data);
                }
            }
            pm = tman->get_pm_at(slot);
            if(pm != None)
                tman->set_tab_icon(page, slot);
        }
        
        // The child widget has the (correct) form attachments done automatically.
    }
}

void EW_TabTile::DeleteTabEditor (int page ) 
{
    // HELP this will get rid of the widget NOT the Editor, leaky...
    if(tman)
    {
        int tabx = tman->selected_tab(); // find the current tab.
        if(page == tabx && tman->num_tabs() > 0 ) // find new tab to select
        {
            if( tabx-1 >= 0 ) tman->select_tab ( tabx-1, False );
            else tman->select_tab ( tabx+1, False );
        }
        tman->delete_tab (page);
    }
}
int EW_TabTile::NumTabs()
{
    if(tman)
    {
        return(tman->num_tabs());
    }
    return(0);
}

void EW_TabTile::UnTabEditor (int page ) 
{
    // HELP this will get rid of the widget NOT the Editor, leaky...
    if(tman)
    {
        tman->delete_tab (page);
    }
}

EW_MotifEditor *EW_TabTile::GetEditor() 
{
    if(tman)
    {
        int selected = tman->selected_tab();
        if (selected >= 0) return (EW_MotifEditor*)tman->get_tab_editor(selected);
    }
    return(NULL); 
}


void EW_TabTile::SetTabSelect(int page)
{
    if(tman) tman->select_tab(page);
}

int EW_TabTile::GetTabSelected()
{
    if(tman)
         return tman->selected_tab();
     return(-1); 
}

EW_MotifEditor *EW_TabTile::GetTabEditor(int num) 
{
    if(tman)
        return (EW_MotifEditor*)tman->get_tab_editor(num);
    return(NULL); 
}

void EW_TabTile::MapTile ( int x1, int y1, int x2, int y2 ) // fix tile positions in percentages
{
    Widget mywid = TabParent(); // get from tabby
    Widget parent = NULL;

//     TR_DEBUG5(SPEC_TOOL,BIT_15 ,0,  "EW_TabTile::MapTile(%d,%d,%d,%d) %s\n",
//              x1,y1,x2,y2, mywid?XtName(mywid):"No Widget");
//     fprintf( stderr, "   EW_TabTile::MapTile() %s = %d,%d,%d,%d   (%dx%d)\n",
// 	     mywid?XtName(mywid):"No Widget",x1,y1,x2,y2, x2-x1, y2-y1 );
    
    if(mywid)
      if( XtIsRealized(mywid) ) // otherwise it crashes on startup
        {
	  int ax=x1,ay=y1,aw=x2-x1,ah=y2-y1; // check the values for goodness
	  if ( ax<0 ) ax=0;
	  if ( ay<0 ) ay=0;
	  if ( aw<1 ) aw=1;
	  if ( ah<1 ) ah=1;
	  XtVaSetValues(mywid, 
			XmNtopAttachment, XmATTACH_FORM, 
			XmNleftAttachment, XmATTACH_FORM, 
			XmNbottomAttachment, XmATTACH_NONE,
			XmNrightAttachment, XmATTACH_NONE,
			XmNtopOffset,ay, //y1, 
			XmNleftOffset, ax, //x1,
			XmNwidth, aw, //x2-x1, 
			XmNheight, ah, //y2-y1,
			NULL );
	  //	  XtManageChild (mywid);  // make it show?
        }
}

/***********************************************************************************************
*
*
*                               EW_TileZone
*
*
************************************************************************************************/
EW_TileZone::EW_TileZone( EW_MotifLayout * layout, EW_Element *parent, EW_AXIS orient) 
: EW_Element(EW_TILEZONE_FTYPE, parent),
_layoutManager(layout),
orientation (orient),
enable_resize(TRUE),
enable_tile_resize(TRUE),
inout_number (-1),
size_pixel(DEFAULT_PIXEL),
size_best(DEFAULT_PIXEL),
tiles(),
sizer()
{

}

EW_TileZone::~EW_TileZone()
{
    tiles.remove_all_pointers();
    tiles.compress_pointer_address();
}

int EW_TileZone::is_window( XRectangle ww ) 
{ 
  if (ww.x == sizer.x && ww.y == sizer.y
      && ww.width == sizer.width && ww.height == sizer.height ) 
         return 1;
  return 0;
}

void EW_TileZone::DebugDump()
{
    fprintf( stderr, "EW_TileZone 0x%tX axis=%s tz=%d, pixel=%d, want=%d, %d tiles\n",
             (uintptr_t)this, EwAxisName(orientation),
             inout_number, size_pixel, size_best, GetNum()); // 32_to_64_porting

    int count = 0;
    int num = GetNum();
    for(int ii = 0; ii < num; ii++)
    {
        fprintf( stderr, " tile[%d] =", count++ );
        EW_Tile * tile = GetTile(ii);
        tile->DebugDump();
    }
}  

int EW_TileZone::GetNum() // number of tiles total
{
    return(tiles.total_pointer_address());
} 

int EW_TileZone::GetTileTabs(int tilenum ) // returns if num of tabs in tz
{
    EW_Tile *tilex = GetTile(tilenum);
    if(tilex)
    {
        if( tilex->GetType() == EWTILE_SINGLE ) return(0);
        else
            return((EW_TabTile*)tilex)->NumTabs();
    }
    return(0);
} 

int EW_TileZone::GetTilesSize()
{
    int sizee = 0;
    int num = GetNum();
    for(int ii = 0; ii < num; ii++)
    {
        EW_Tile * tile = GetTile(ii);
        if(tile && tile->GetSize() != -1 )
            sizee += tile->GetSize();
    }
    return(sizee);
}  

void EW_TileZone::MapZones ( int x1, int y1, int x2, int y2 )  // fix tile positions in percentages
{
  //   TR_DEBUG6(SPEC_TOOL,BIT_15 ,0,  "EW_TileZone::MapZones(%d,%d,%d,%d) %s num=%d\n",
  //            x1,y1,x2,y2, EwAxisName(orientation), GetNum() );

  
  if(GetNum() == 0 ) return;
  int fx1 = x1+RESIZER_SIZE; // make room for the resizers... 
  int fy1 = y1+RESIZER_SIZE;
  int fx2 = x2-RESIZER_SIZE; // make room for the resizers... 
  int fy2 = y2-RESIZER_SIZE;
  
  EW_MotifLayout *lm = GetLayoutManager();
  if (lm == NULL ) return;
  
  Widget parenW = lm->GetLayoutWidget(); // get the parent widget to create the resizer
  if (parenW == NULL ) return;    
      
  Display *dp = XtDisplay (parenW);
  if (dp == NULL) return;

  if (GetNum() == 0 ) return;
 
  Dimension width=0, height=0;
  XtVaGetValues ( parenW, XmNwidth, &width, XmNheight, &height, NULL );

 //   fprintf( stderr, "EW_TileZone::MapZones()%dx%d  %9s[%d] = %d,%d,%d,%d (%dx%d)\n",
 //	    width,height,  EwAxisName(orientation), GetNum(), x1,y1,x2,y2, x2-x1, y2-y1 );

 // watch out for tiles with a size of -1, these will have to be negoiated
  int range = 0, incr = 0, count = 0;
  
  sizer.x = x1; 
  sizer.y = y1;
  sizer.width = x2-x1; // these are XRectangles.
  sizer.height = y2-y1;
  
 //    fprintf( stderr, " rect=%d,%d,%d,%d\n",
 //  	   sizer.x,sizer.y, sizer.width,sizer.height );
  
  if (orientation==EW_NORTH || orientation == EW_SOUTH ) // horizontal mapping  
    {           
      if (orientation==EW_NORTH) // north sizer is on bottom, south sizer is on top 
	sizer.y = y2-RESIZER_SIZE; //	sizer.x = x2 - 5; //fix 
      sizer.height = RESIZER_SIZE; // sizer is RESIZER_SIZE pixels high
      
      range = fx2-x1; // total width for tile
      // auto size the tiles for now... 
      incr = range / GetNum();  // calc single tile width
      int nn=0; // for the tiles
      EW_Tile* iterx=NULL;
      for ( nn=0; nn< GetNum(); nn++ )
	{
	  iterx = GetTile(nn);
	  if (iterx)
	    {
	      if (orientation==EW_NORTH )
		iterx->MapTile ( x1+(incr*count),   y1,  x1+(incr*(count+1)), fy2 );
	      else if (orientation == EW_SOUTH)
		iterx->MapTile ( fx1+(incr*count), fy1,  fx1+(incr*(count+1)), y2 );
	      count++;
	    }
	}      
    }
  else if (orientation==EW_EAST || orientation == EW_WEST ) // vertical mapping
    {    
      if (orientation==EW_WEST) // west sizer is on right, east sizer on left
	sizer.x = x2-RESIZER_SIZE; // move west origin
      sizer.width = RESIZER_SIZE; // fix width
      
      range = fy2-y1; // total height for tiles
      // auto size the tiles for now... 
      incr = range / GetNum();  // calc height for tiles
      int nn = 0; // for the tiles... 
      EW_Tile* itery = NULL;
      for ( nn=0; nn<GetNum(); nn++ )
	{
	   itery = GetTile(nn);
           if ( itery )
           {
	     if (orientation == EW_WEST)
	       itery->MapTile (x1, y1+(incr*count), 
			      fx2, y1+(incr*(count+1)) );
	     else if (orientation==EW_EAST)
	       itery->MapTile (fx1, y1+(incr*count), 
			       x2, y1+(incr*(count+1)) );
	     count++;
           }
	}
    }
  else // center mapping
    {    
      range = x2-x1; // total width for tile
      // auto size the tiles for now... 
      incr = range / GetNum();  // calc single tile width
      int nn=0; // for the tiles
      EW_Tile* iterx=NULL;
      for ( nn=0; nn< GetNum(); nn++ )
	{
	   iterx = GetTile(nn);
	   if (iterx)
           {
	     iterx->MapTile ( x1+(incr*count), 
			     y1,
			     x1+(incr*(count+1)),
			     fy2 );
	     count++;
           }
	}      
    }
}

void EW_TileZone::InsertTile ( int location, EW_Tile *mytile ) // inserts a tile into the TZ
{
    int where = location;
    //  if ( location >= GetNum() ) where = GetNum() -1;
    tiles.insert_pointer_address(location, mytile);
}

void EW_TileZone::InsertEditor ( int location, EW_MotifEditor *myed ) // inserts a tile into the TZ
{
    EW_Tile *mytile = new EW_Tile( GetLayoutManager(), this, myed );
    int where = location;
    //  if ( location >= GetNum() ) where = GetNum() -1;
    tiles.insert_pointer_address(location, mytile);
}

void EW_TileZone::InsertEditorTab ( int location, int page,  EW_MotifEditor *myed ) // inserts a tile into the TZ
{

    EW_TabTile *mytile = (EW_TabTile *) GetTile(location);
    if(mytile)
    {
        if(mytile->GetType() == EWTILE_SINGLE )
            return; // wrong type tile, no tabby there
        else
            mytile->SetTabEditor (page, myed );
    }
    else
    {
        mytile = new EW_TabTile( GetLayoutManager(),this );
        mytile->SetTabEditor (page, myed );

        if( location >= GetNum() )
        {
            tiles.add_pointer_address(mytile);
        }
        else
        {
            tiles.insert_pointer_address(location, mytile);
        }
    }
}

EW_Tile *EW_TileZone::GetTile( int tnum ) // returns a tile from the TZ
{
    int num = GetNum();
    if(num == 0 || tnum < 0 || tnum > num) return(NULL);  // OI! stl deth!
    return(tiles.get_pointer_address(tnum));
}

EW_MotifEditor *EW_TileZone::GetEditor( int tnum ) // returns a tile from the TZ
{
    EW_Tile *tilex = GetTile(tnum);
    if(tilex)
    {
        if( tilex->GetType() == EWTILE_SINGLE ) return(tilex->GetEditor());
        else return((EW_TabTile*)tilex)->GetTabEditor(0);
    }
    return(NULL);
}

void EW_TileZone::SetTabSelect(int tnum, int page)
{
    EW_Tile *tilex = GetTile(tnum);
    if(tilex)
    {
        if( tilex->GetType() != EWTILE_SINGLE )
             ((EW_TabTile*)tilex)->SetTabSelect(page);
    }
}    

int EW_TileZone::GetTabSelected(int tnum)
{
    EW_Tile *tilex = GetTile(tnum);
     if(tilex)
     {
         if( tilex->GetType() != EWTILE_SINGLE )
             return ((EW_TabTile*)tilex)->GetTabSelected();
     }
     return -1;
}
EW_MotifEditor *EW_TileZone::GetEditorTab( int tnum, int page ) // returns a tile from the TZ
{
    EW_Tile *tilex = GetTile(tnum);
    if(tilex)
    {
        if( tilex->GetType() != EWTILE_SINGLE )
            return((EW_TabTile*)tilex)->GetTabEditor(page);
    }
    return(NULL);
}

void EW_TileZone::DeleteTile ( int tnum ) // deletes a tile, slot into the TZ
{
  int num = GetNum();
  if(num == 0 || tnum < 0 || tnum > num) return;  // OI! stl deth!
  tiles.remove_pointer_address(tnum);
  tiles.compress_pointer_address();
}

void EW_TileZone::DeleteTab ( int tnum, int page ) // deletes a tile, slot into the TZ
{
  EW_Tile *tilex = GetTile(tnum);
  if(tilex)
    {
      if( tilex->GetType() != EWTILE_SINGLE )
	((EW_TabTile*)tilex)->DeleteTabEditor(page);
    }
}

EW_AXIS EW_TileZone::GetAxis() // returns TZ axis direction
{
  return(orientation);
}

int EW_TileZone::GetResize() // returns if TZ should have resizes
{
  return(enable_resize);
} 

int EW_TileZone::GetTileResize() // returns if TZ tiles have resizers
{
  return(enable_tile_resize);
} 


void EW_TileZone::FixSize ( int sizex ) // layouting, may push user value into want value
{
  size_pixel = sizex; 
}


void EW_TileZone::SetSize ( int sizex ) // geolocationing
{
  // fprintf ( stderr, "SetSize ( %d ) %s, %d\n", sizex, EwAxisChar(orientation), size_pixel );
  if( sizex < 6 ) size_pixel = 6;  // cap it, so there is a reziser visible and a little editor
  else    // otherwise the layout then goes to hell in a handbasket.
    size_pixel = sizex;
}

int EW_TileZone::GetSize()
{
  return(size_pixel);
}

void EW_TileZone::SetBest ( int sizex ) // geolocationing
{
  //  fprintf ( stderr, "SetBest (%d) %s, %d\n", sizex, EwAxisChar(orientation), size_pixel ); 
  size_best = sizex;
}

int EW_TileZone::GetBest()
{
  return(size_best);
}

void EW_TileZone::SetInout ( int ionum ) // hack axis ordering
{
  inout_number = ionum;
}

int EW_TileZone::GetInout()
{
  return(inout_number); 
} 


/***********************************************************************************************
 *
 *
*                               EW_MotifLayout
*
*
************************************************************************************************/
#define NoDir       0 //  ie it is inside the target rectangle
#define North       1  
#define NorthEast   9   
#define NorthWest   5   
#define South       2
#define SouthEast   10   
#define SouthWest   6   
#define East        8
#define West        4


EW_MotifLayout::EW_MotifLayout( EW_Element *parent, Widget Pwidget ) 
  : EW_LayoutManager ( parent), 
    LayoutForm(0), 
    tilezones(),
    NWvertex(EW_WEST),
    SWvertex(EW_WEST),
    SEvertex(EW_SOUTH),
    NEvertex(EW_NORTH),
    tz_mover(-1),
    RCursor(0L),
    CCursor(0L),
    grippm(None),
    nowCursor(EW_CENTER)
{
  if(Pwidget)
    {
    //      fprintf ( stderr, "EW_MotifLayout parent = %s, is form = %s\n",
    //          XtName(Pwidget), XmIsForm (Pwidget) ? "Yes":"No" );

      LayoutForm = XtVaCreateManagedWidget("LayoutManager", xmFormWidgetClass, Pwidget,
					   XmNtopAttachment, XmATTACH_FORM,
					   XmNrightAttachment, XmATTACH_FORM,
					   XmNleftAttachment, XmATTACH_FORM,
					   XmNbottomAttachment, XmATTACH_FORM,
					   XmNresizePolicy, XmRESIZE_GROW,
					   XmNborderWidth, 0, 
					   NULL);
      XtAddEventHandler ( LayoutForm, 
			  StructureNotifyMask
			  | ExposureMask
			  | PointerMotionMask
			  | LeaveWindowMask 
			  | ButtonPressMask 
			  | MotionNotify 
			  | Button1MotionMask, False, (XtEventHandler)lm_event_handler, this ); 
      
    }
  else
    {
      fprintf( stderr, "Can not create EW_MotifLayout, NULL is passed in as its parent\n" );
    }
}

EW_MotifLayout::~EW_MotifLayout() 
{
  if( RCursor != 0L ) { XFreeCursor(XtDisplay(LayoutForm), RCursor ); RCursor = 0L; }
  if( CCursor != 0L ) { XFreeCursor(XtDisplay(LayoutForm), CCursor ); CCursor = 0L; }
  if (grippm) XFreePixmap ( XtDisplay(LayoutForm), grippm );
  
  tilezones.remove_all_pointers();
  tilezones.compress_pointer_address();
  
  if(LayoutForm)
    {
      XtDestroyWidget (LayoutForm);
      LayoutForm = NULL;
    }
}

int EW_MotifLayout::in_rect( XRectangle rn, int xx, int yy ) // cosu, again.
{
  int xmin=rn.x;
  int ymin=rn.y;
  int xmax=rn.x+rn.width+1; // add 1 for "good measure"
  int ymax=rn.y+rn.height+1;
  
  int nn = 0;
  // It returns position of x,y relative
  if ( ymax - yy < 0 ) nn = 1;      // to the rectangle specified.
  if ( yy - ymin < 0 ) nn += 2;
  if ( xmax - xx < 0 ) nn += 4;
  if ( xx - xmin < 0 ) nn += 8;
  return ( nn ); 
}

void EW_MotifLayout::lm_event_handler ( Widget lmw, XtPointer lmptr, XEvent *event )
{
  EW_MotifLayout *lmo = (EW_MotifLayout*) lmptr;
  switch ( event->type ) 
    {
    case ConfigureNotify:
      lmo->CheckConstraints();
      lmo->RedrawHandles();
      break;
    case Expose :     
      while ( XCheckWindowEvent( XtDisplay(lmw), XtWindow(lmw), ExposureMask, event) )
	; // compress expose events
      lmo->RedrawHandles();
      break;
    case ButtonPress:
      if ( event->xbutton.button == 1 )
	{
	  int bz = lmo->check_rects (event->xbutton.x, event->xbutton.y );
	  if( bz != -1 )
	    {
	      lmo->resizer_arm ( bz, event->xbutton.x, event->xbutton.y );
	      lmo->RedrawHandles(); // double click causes grips to disappear :(
	    }
	}
      break;
    case MotionNotify:
      lmo->check_rects (event->xmotion.x, event->xmotion.y );
      break;
    case LeaveNotify:
      lmo->set_lm_cursor (EW_CENTER ); //reset cursor when leaving the lm form window
      break;
    default :
      break;
    }
}

void EW_MotifLayout::EraseHandles()
{
  if ( XtWindow(LayoutForm) == 0L ) return;
  if ( GetNum() > 0 ) 
    {
      Display *dpy = XtDisplay(LayoutForm);
      Window win = XtWindow(LayoutForm);
      int nn = 0;
      for(nn=0; nn<GetNum(); nn++)
	{
	  XClearArea( dpy, win, 
		      tilezones[nn]->get_window().x,
		      tilezones[nn]->get_window().y,
		      tilezones[nn]->get_window().width,
		      tilezones[nn]->get_window().height, 
		      False );
	}
    }
}

void EW_MotifLayout::RedrawHandles()
{
  if ( XtWindow(LayoutForm) == 0L ) return;
  if ( GetNum()) 
    {
      GC gcx = 0;
      XGCValues gcv; 
      Pixel fg = 0,ts=0, bs=0; 
      Display *dpy = XtDisplay(LayoutForm);
      Window win = XtWindow(LayoutForm);
      unsigned int valuemask = GCForeground  | GCFunction | GCLineWidth; // | GCSubwindowMode;
      XtVaGetValues (LayoutForm,  // fish some values out of the parent
		     XmNtopShadowColor, &ts,  
		     XmNbottomShadowColor, &bs, 
             XmNforeground, &fg,
		     NULL );
      
      gcv.function = GXcopy;                 // configuration for the GC
      gcv.foreground = fg;
      gcv.line_width = 0;
      //  gcv.subwindow_mode = IncludeInferiors; // ie can draw over widgets
      gcx = XCreateGC(dpy, win, valuemask, &gcv );

      for (int nn = 0; nn < GetNum(); nn++)
      {
          if(tilezones[nn]->GetAxis() == EW_CENTER)
          {
              // don't draw the center handles. This matches the cursor change code
              continue;
          }
          int x1 = tilezones[nn]->get_window().x;
          int y1 = tilezones[nn]->get_window().y;
          int x2 = tilezones[nn]->get_window().x + tilezones[nn]->get_window().width;
          int y2 = tilezones[nn]->get_window().y + tilezones[nn]->get_window().height;

     //     fprintf (stderr, "RedrawHandles tilezones[%d] of axis (%s) (%d, %d) by (%d, %d)\n",
     //              nn, EwAxisName(tilezones[nn]->GetAxis()), x1, y1, x2, y2);

          XSetForeground ( dpy, gcx, bs );    
          XDrawLine( dpy, win, gcx, x1+2, y2-2, x2-2, y2-2);
          XDrawLine( dpy, win, gcx, x1+2, y2-3, x2-2, y2-3);

          XDrawLine( dpy, win, gcx, x2-2, y1+2, x2-2, y2-2);
          XDrawLine( dpy, win, gcx, x2-3, y1+2, x2-3, y2-2);

          XSetForeground ( dpy, gcx, ts );   

          XDrawLine( dpy, win, gcx, x1+2, y1+2, x2-3, y1+2);
          XDrawLine( dpy, win, gcx, x1+2, y1+3, x2-4, y1+3);

          XDrawLine( dpy, win, gcx, x1+2, y1+2, x1+2, y2-3);
          XDrawLine( dpy, win, gcx, x1+3, y1+2, x1+3, y2-4);
	  }
      XSetFillStyle(dpy, gcx, FillSolid);
      XFreeGC( dpy, gcx);  // clean up GC
    }
}


/// if you change the behavior here, you may need to change the 
/// RedrawHandles code to match
void EW_MotifLayout::set_lm_cursor ( EW_AXIS incoming )
{
  if ( incoming != nowCursor ) // change cursor
    {
      if (RCursor == 0L)
	RCursor = XCreateFontCursor( XtDisplay(LayoutForm), XC_sb_h_double_arrow );
      if (CCursor == 0L)
	CCursor = XCreateFontCursor( XtDisplay(LayoutForm), XC_sb_v_double_arrow );

      if (incoming == EW_NORTH || incoming == EW_SOUTH )
	XDefineCursor( XtDisplay(LayoutForm),XtWindow(LayoutForm), CCursor );
      else if (incoming ==EW_EAST || incoming == EW_WEST )
	XDefineCursor( XtDisplay(LayoutForm),XtWindow(LayoutForm), RCursor );
      else
	XUndefineCursor( XtDisplay(LayoutForm),XtWindow(LayoutForm) );
      nowCursor = incoming;
    }
}

int EW_MotifLayout::check_rects ( int xx, int yy )
{
  if ( GetNum() >0 ) 
    {
      int nn = 0;
      for(nn=0; nn<GetNum(); nn++)
	{
	  if ( in_rect( tilezones[nn]->get_window(), xx,yy ) == 0 )
	    {
	      set_lm_cursor ( tilezones[nn]->GetAxis() ); // set cursor
	      return nn;
	    }
	}
    }
  set_lm_cursor ( EW_CENTER );
  return -1;
}

static int last_pixel = -1;

/// draw xor on evm_pane_manager, with limiting to pane form
void EW_MotifLayout::XorLine ( Widget widget, int nn ) 
{
  if ( nn == -1 ) return; // the drawing mode is off
  if ( nn == last_pixel ) return; // no movement, ignore it
  if ( tz_mover == -1 ) return; // no tilezone, ignore it
 
  GC gcx = 0;
  XGCValues gcv; 
  Dimension width=0, height=0;
  Pixel fg = 0, bg = 0; 
  Display *dpy = XtDisplay(widget);
  Window win = XtWindow(XtParent(widget));
  unsigned int valuemask = GCForeground | GCSubwindowMode | GCFunction | GCLineWidth;
  
  XtVaGetValues (XtParent(widget),  // fish some values out of the parent
		 XmNwidth, &width, XmNheight, &height,    // extents
		 XmNforeground, &fg,  XmNbackground, &bg, // colors
		 NULL );
  
  gcv.function = GXxor;                 // configuration for the GC
  gcv.foreground = bg^fg;
  gcv.line_width = 0;                   // EVM_PANE_SIZE;
  gcv.subwindow_mode = IncludeInferiors;
  gcx = XCreateGC(dpy, win, valuemask, &gcv );

  EW_AXIS ax = EW_CENTER;
  XRectangle ar;
  EW_TileZone *zx = getZone ( tz_mover );
  if ( zx )
    { ax = zx->GetAxis();
      ar = zx->get_window();
    }
  if ( last_pixel > -1) // xor erase old line
    {
      if ( ax == EW_WEST || ax == EW_EAST )
	XDrawLine(dpy, win, gcx, last_pixel, ar.y, last_pixel, ar.y+ar.height );
      else if ( ax == EW_NORTH || ax == EW_SOUTH )
	XDrawLine(dpy, win, gcx, ar.x, last_pixel, ar.x+ar.width, last_pixel );
    }
  if ( nn > -1 )  // xor draw new line
    {
      if ( ax == EW_WEST || ax == EW_EAST )
	XDrawLine(dpy, win, gcx, nn,  ar.y,  nn, ar.y+ar.height);
      else if ( ax == EW_NORTH || ax == EW_SOUTH )
       	XDrawLine(dpy, win, gcx, ar.x, nn, ar.x+ar.width, nn );
    }
  last_pixel = nn; // prepare for next time thru
  
  XFreeGC( dpy, gcx);  // clean up GC
}


EW_AXIS EW_MotifLayout::get_tz_axis ()
{
  EW_TileZone* tzx = getZone(tz_mover);
  if (tzx)
    return tzx->GetAxis();
  return EW_CENTER;
}

/// there are some differences in the behavior of this code between linux and solaris. 
/// if you make changes, be sure to test on both OSs.
void EW_MotifLayout::resizer_arm (int tz, int srtx, int srty ) 
{
  set_tz_mover(tz); // find out which tilezone called this callback

  EW_AXIS ax = get_tz_axis ();
  EW_TileZone *tztz = getZone ( get_tz_mover() ); // returns TZ for any axis
  Widget paren = GetLayoutWidget();
  Display *dp = XtDisplay(paren);
  Window rW=0, cW = 0;
  int xx=0, yy=0, rx=0, ry=0, rval=0, inval=0, mover = 0;
  unsigned int mask=Button1Mask;   // 117743 2007-12-05
  Dimension width=0, height=0;
  XtVaGetValues (paren, XmNwidth, &width, XmNheight, &height, NULL);

  XQueryPointer(dp, XtWindow(paren),  // move the mouse - old school! 
		&rW,&cW,&rx,&ry,&xx,&yy,&mask); //get initial setting to calc base offset
  while ( mask & Button1Mask ) // 117743 2007-12-05 while the button is down, 
    {
      XQueryPointer(dp, XtWindow(paren), 
		    &rW, // root_return
		    &cW, // child_return
		    &rx, // root_x_return
		    &ry, // root_y_return
		    &xx,  // win_x_return 
		    &yy,  // win_y_return
		    &mask); // mask_return
      
      if ( ax == EW_WEST || ax == EW_EAST ) mover = xx;
      else if ( ax == EW_NORTH || ax == EW_SOUTH ) mover = yy;
      
      XorLine (paren, check_mouse_value(mover, (int)width, (int)height) );
    }
  XorLine (paren, -2); // 117743 2007-12-05
  last_pixel = -1;
  int new_value = 0, mse = 0;
  if ( ax == EW_WEST)
    {
      mse = check_mouse_value(xx, (int)width, (int)height);
      new_value = srtx - mse;
      if (tztz) 
	{
	  //fprintf ( stderr, "resizer_arm west orig:%d f:%d srt:%d nv:%d = %d\n", xx,mse,srtx,new_value, tztz->GetSize() - new_value );
	  tztz->SetBest( tztz->GetSize() - new_value ); // set user requested size
	  tztz->SetSize( tztz->GetSize() - new_value ); // set current layout size
	}
    }
  else if ( ax == EW_EAST )
    {
      mse = check_mouse_value(xx, (int)width, (int)height);
      new_value = srtx - mse;
      if (tztz)
	{
	  //fprintf ( stderr, "resizer_arm east orig:%d f:%d srt:%d nv:%d = %d\n", xx,mse,srtx,new_value,  tztz->GetSize() + new_value);
	tztz->SetBest( tztz->GetSize() + new_value ); // set user requested size
	tztz->SetSize( tztz->GetSize() + new_value ); // set current layout size
	}
    }
  else if ( ax == EW_NORTH)
    {
      mse = check_mouse_value(yy, (int)width, (int)height);
      new_value = srty - mse;
      if (tztz)
	{ 
	  //fprintf ( stderr, "resizer_arm north orig:%d f:%d srt:%d nv:%d = %d \n", yy,mse,srty,new_value,  tztz->GetSize() - new_value);
	tztz->SetBest( tztz->GetSize() - new_value ); // set user requested size
	tztz->SetSize( tztz->GetSize() - new_value ); // set current layout size
	}
    }
  else if ( ax == EW_SOUTH )
    {
      mse = check_mouse_value(yy, (int)width, (int)height);
      new_value = srty - mse;
      if (tztz)
	{ 
	  //fprintf ( stderr, "resizer_arm north orig:%d f:%d srt:%d nv:%d = %d \n", yy,mse,srty,new_value, tztz->GetSize() + new_value );
	tztz->SetBest( tztz->GetSize() + new_value ); // set user requested size
	tztz->SetSize( tztz->GetSize() + new_value ); // set current layout size
	}
    }

  CheckConstraints();

  set_tz_mover(-1);
  XmUpdateDisplay(paren);
}

/// check where the interactive movement goes to, it takes into account 
/// the range of the current tilezone (based on evm_pane_manager code)
int EW_MotifLayout::check_mouse_value( int value, int lmwidth, int lmheight ) 
{  
  EW_TileZone *hltz = NULL;
  int minval=0, maxval=6000; // range of motion
  int ionum=0; // inout number
  int tz = get_tz_mover(); // which tz are we interactively moving? 
  EW_AXIS ax = get_tz_axis(); // axis we are moving
  if ( tz >= 0 )
    {
      EW_TileZone *tztz = getZone ( tz ); // get moving TZ 
      if (tztz)
	{
	  switch (ax)
	    {
	    case EW_WEST:
	      hltz = GetZone ( ax, tztz->GetInout()-1 ); //min - see if there is a lower tz
	      if(hltz) // there is a lower tz, get its abs pixel right edge value
		minval = hltz->get_window().x + hltz->get_window().width+1;
	      else // no lower tz, use min edge value
		minval = 1;
	      hltz = GetZone ( ax, tztz->GetInout()+1 ); //max - see if there is a higher tz
	      if(hltz) // there is a higher tz, get its abs pixel left edge value
		maxval = hltz->get_window().x-1;
	      else // no higher tz, check  opposite side tz, opposite edge
		{
		  hltz = GetZone ( EW_EAST, GetNumZones(EW_EAST)-1 ); // opposite side higest num tz
		  if (hltz) // found an eastward tz, get its abs pixel left edge value
		    maxval = hltz->get_window().x-1;
		  else // max is right edge
		    maxval = lmwidth-1;
		}	      
	      if ( value < minval ) return minval;
	      if ( value > maxval ) return maxval;
	      break;
	    case EW_SOUTH:
	      hltz = GetZone ( ax, tztz->GetInout()-1 ); //min - see if there is a lower tz
	      if(hltz) // there is a lower tz, get its abs pixel top value
		minval = hltz->get_window().y-1;
	      else // no lower tz, use min edge value
		minval = lmheight-1;
	      hltz = GetZone ( ax, tztz->GetInout()+1 ); //max - see if there is a higher tz
	      if(hltz) // there is a higher tz, get its abs pixel bottom edge value
		maxval = hltz->get_window().y +  hltz->get_window().height+1;
	      else // no higher tz, check  opposite side tz, opposite edge
		{
		  hltz = GetZone ( EW_NORTH, GetNumZones(EW_NORTH)-1 ); // opposite side higest num tz
		  if (hltz) // found an northward tz, get its abs pixel bottom edge value
		    maxval = hltz->get_window().y +  hltz->get_window().height+1;
		  else // max is right edge
		    maxval = 1;
		}	      
	      if ( value > minval ) return minval; // goes up
	      if ( value < maxval ) return maxval;
	      break;
	    case EW_EAST:
	      hltz = GetZone ( ax, tztz->GetInout()-1 ); //min - see if there is a lower tz
	      if(hltz) // there is a lower tz, get its abs pixel left edge value
		minval = hltz->get_window().x+1;
	      else // no lower tz, use min edge value
		minval = lmwidth-1;
	      hltz = GetZone ( ax, tztz->GetInout()+1 ); //max - see if there is a higher tz
	      if(hltz) // there is a higher tz, get its abs pixel right edge value
		maxval = hltz->get_window().x + hltz->get_window().width-1;
	      else // no higher tz, check  opposite side tz, opposite edge
		{
		  hltz = GetZone ( EW_WEST, GetNumZones(EW_WEST)-1 ); // opposite side higest num tz
		  if (hltz) // found an eastward tz, get its abs pixel right edge value
		    maxval = hltz->get_window().x + hltz->get_window().width - 1;
		  else // max is right edge
		    maxval = 1;
		}	      
	      if ( value > minval ) return minval; // goes left
	      if ( value < maxval ) return maxval;
	      break;
	    case EW_NORTH:
	      hltz = GetZone ( ax, tztz->GetInout()-1 ); //min - see if there is a lower tz
	      if(hltz) // there is a lower tz, get its abs pixel bottom value
		minval = hltz->get_window().y + hltz->get_window().height - 1;
	      else // no lower tz, use min edge value
		minval = 0;
	      hltz = GetZone ( ax, tztz->GetInout()+1 ); //max - see if there is a higher tz
	      if(hltz) // there is a higher tz, get its abs pixel top edge value
		maxval = hltz->get_window().y-1;
	      else // no higher tz, check  opposite side tz, opposite edge
		{
		  hltz = GetZone ( EW_SOUTH, GetNumZones(EW_SOUTH)-1 ); // opposite side higest num tz
		  if (hltz) // found an southward tz, get its abs pixel bottom edge value
		    maxval = hltz->get_window().y-1;
		  else // max is right edge
		    maxval = lmheight-1;
		}	      
	      if ( value < minval ) return minval;
	      if ( value > maxval ) return maxval;
	      break;
	    default : // bad input?! just get out
	      return value;
	    }
	}
    }
  return value;
}

Widget EW_MotifLayout::GetLayoutWidget()
{
    return(LayoutForm);
}

int EW_MotifLayout::ReloadContext( EW_AXIS axis, int tznum, int )
{       
  int nn = 0, num = GetNum();
  for(nn=0; nn< num; nn++)
    {
      EW_TileZone * zone = GetZone(axis, nn);
      if(zone && zone->GetAxis() == axis && zone->GetInout() == tznum )
	  CheckConstraints();
    }

  // HEY - isnt there suppose to be some code here ???

  return false;
}

/** InsertContext
@param axis 
@param tz
@param tile
@param context
@return returns false on failure
*/
int EW_MotifLayout::InsertContext ( EW_AXIS axis, int tz, int tile, EW_Context *context )
{
  EW_EditorFactory *edfactory = ((EW_Application*)GetParent(EW_APPLICATION_FTYPE))->GetEditorFactory(); 

  if ( tz > 3 ) // we dont do this no more...
    {
      /// dont annoy the programmer ... just return a status and let them handle it... 
      //fprintf ( stderr, "Can not insert into layout zone %d, the maximum is 3.\n", tz );
      return false;
    } 

  //  fprintf ( stderr, "InsertContext ( %s, %d, %d, 0x%X) 0x%X\n", EwAxisChar(axis), tz, tile, context, edfactory);

  if(context && edfactory) // just do it, the LM is the parent
    {
      TR_DEBUG4(SPEC_TOOL,BIT_15 ,0,  "InsertContext ( %s, %d, %d, 0x%X )\n", EwAxisChar(axis), tz, tile, context );
      
      // if(GetNum() == 0) // were REAL empty...
      //    InsertZone ( axis, tz, new EW_TileZone( this, this, axis) );
      
      if( GetZone ( axis, tz ) == NULL ) // doesnt exist, make a zone
	InsertZone ( axis, tz, new EW_TileZone( this, this, axis) );
      
      int nn = 0;
      int num = GetNum();
      for(nn=0; nn< num; nn++)
        {
	  EW_TileZone * zone = GetZone(axis, nn);
	  if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
            {
	      zone->InsertEditor(tile, (EW_MotifEditor*)edfactory->MakeEditor(this, (void*)GetLayoutWidget(), context) );
	      if(zone->GetEditor(tile) == NULL)
                {
		  // factory failed to make the editor
		  /// \todo this failed, so how do we back this out?
		  return false; // like this....
                }                
	      else 
                {
		  CheckConstraints();
		  return true;
                }
            }
        }
    }
  return false;
}


int EW_MotifLayout::AppendTabContext ( EW_AXIS axis, int tz, int tile, EW_Context *context )
{
  if(context)
    {
      if ( tz > 3 ) // we dont do this no more...
	{
	  // fprintf ( stderr, "Can not append into layout zone %d, the maximum is 3.\n", tz );
	  return false;
	} 
      
      int num_tabs = GetNumZoneTilePages(axis, tz, tile);
      if(num_tabs >= 0 )
        {
	  return InsertTabContext ( axis, tz, tile, num_tabs, context );
        }
    }
  return false;
}

int EW_MotifLayout::ReloadTabContext(EW_AXIS axis, int tz, int tile, int page )
{
  int nn = 0;
  int num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      EW_TileZone * zone = GetZone(axis, nn);
      if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
        {
	  EW_TabTile *tabby = (EW_TabTile *)zone->GetTile( tile ); // exist ?
	  if( tabby ) // yes
            {
	      if(tabby->GetType() != EWTILE_SINGLE )
		{
		 tabby->ReloadTabContext( page );
		 return true;
		}
            }
        }
    }
  return false;
}

// returns true on success, false on failure
int EW_MotifLayout::InsertTabContext ( EW_AXIS axis, int tz, int tile, int page, EW_Context *context )
{
  if (tz > 3 ) // we dont do this no more...
    {
      // no annoying messages!
      //fprintf ( stderr, "Can not insert into layout zone %d, the maximum is 3.\n", tz );
      return false;
    } 

    EW_EditorFactory *edfactory = ((EW_Application*)GetParent(EW_APPLICATION_FTYPE))->GetEditorFactory(); 
    if(context && edfactory) // just do it, the LM is the parent
    {
        TR_DEBUG4(SPEC_TOOL,BIT_15 ,0, "InsertTabContext ( %s, %d, %d, 0x%X )\n", EwAxisChar(axis), tz, tile, context );
        //fprintf ( stderr, "InsertTabContext ( %s, %d, %d, 0x%X )\n", EwAxisChar(axis), tz, tile, context );

        if(GetNum() == 0) // were REAL empty...
            /// \todo the first this is the layout manager, the second this is for EW_Element which is to go
            InsertZone ( axis, tz, new EW_TileZone( this, this, axis) );

        if( GetZone ( axis, tz )  == NULL )
            /// \todo the first this is the layout manager, the second this is for EW_Element which is to go
            InsertZone ( axis, tz, new EW_TileZone( this, this, axis) );

        int nn = 0;
        int num = GetNum();
        for(nn=0; nn<num; nn++)
        {
            EW_TileZone * zone = GetZone(axis, nn);
            if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
            {
                EW_TabTile *tabby = (EW_TabTile *)zone->GetTile( tile ); // exist ?
                if( tabby ) // yes
                {
                    if(tabby->GetType() != EWTILE_SINGLE )
                    {
                        tabby->SetTabEditor ( page, (EW_MotifEditor*)edfactory->MakeEditor(this, (void*)tabby->TabParent(), context) );
                        tabby->SetTabSelect(page);
                     }
                }
                else // no, create it  
                {
                    /// \todo the first this is the layout manager, the second this is for EW_Element which is to go
                    tabby = new EW_TabTile (this, zone );
                    zone->InsertTile ( tile, tabby );
                    tabby->SetTabEditor ( page, (EW_MotifEditor*)edfactory->MakeEditor(this, (void*)tabby->TabParent(), context) );
                }
                CheckConstraints();
            }
        }
    }
    return true;
}

void EW_MotifLayout::DebugDump()
{
  fprintf( stderr, "EW_MotifLayout 0x%tX widget=0x%tX\n", (uintptr_t)this, (uintptr_t)LayoutForm ); // 32_to_64_porting
  int count = 0;
  int num = GetNum();
  for(int nn=0; nn<num; nn++)
    {
      EW_TileZone * zone = getZone(nn);
      fprintf( stderr, "tilezone[%d] = ", count++ );
      if (zone) zone->DebugDump();
    }
}

void EW_MotifLayout::SetAnchor( int corner, EW_AXIS axis ) // sets vertex priority 
{
  if( corner == 0 ) NWvertex = axis;
  else if( corner == 1) SWvertex = axis;
  else if( corner == 2) SEvertex = axis;
  else NEvertex = axis; 
  CheckConstraints(); 
}

EW_AXIS EW_MotifLayout::GetAnchor( int corner ) // returns TZ min anchor 
{
  if( corner == 0 ) return(NWvertex);
  else if( corner == 1 ) return(SWvertex);
  else if( corner == 2 ) return(SEvertex);
  else return(NEvertex); 
}

// returns the cumulative size of TZs on an axis if index == -1
// otherwise a valid index will return a specific best size.
int EW_MotifLayout::GetZoneBest( EW_AXIS axis, int index ) 
{
  if(GetNum() == 0) return(0);
  
  int sizeb = 0;
  int nn = 0;
  int num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      EW_TileZone *zone = getZone(nn);
      if( zone && zone->GetAxis() == axis )
	{
	  if ( index == -1 ) // do all 
	    sizeb += zone->GetBest();
	  else if ( index == zone->GetInout() ) // do an index
	    sizeb += zone->GetBest();
	}
    }
  return(sizeb);
}

void EW_MotifLayout::FixAxis ( EW_AXIS axis, int index, int maxv ) // layout an axis  
{
  int nn = 0;
  int num = GetNum();
  EW_TileZone *zone = NULL;
  for(nn=0; nn<num; nn++)
    {
      zone = getZone(nn);
      if( zone && zone->GetAxis() == axis )
	{
	  if ( index == -1 ) // do all 
	    {
	      if (maxv > -1 )  //we'll set a value with the size limiter
		zone->SetSize(maxv); 
	      else zone->FixSize(0);  // we really want to clear the value.
	    }
	  else if ( index == zone->GetInout() ) // do an index
	    {
	      if (maxv > -1 ) 
		zone->SetSize(maxv); 
	      else zone->FixSize(0); 
	    }  
	}
    }
}

void EW_MotifLayout::CheckConstraints()
{
  Dimension width=0, height=0;
  XtVaGetValues (LayoutForm, XmNwidth, &width, XmNheight, &height, NULL);
  
  FixAxis(EW_WEST, -1, -1);  // clear everything
  FixAxis(EW_EAST, -1, -1);
  FixAxis(EW_NORTH, -1, -1);
  FixAxis(EW_SOUTH, -1, -1);

  int nn = 0, numtz = 0, size1 = 0, size2 = 0; 
  EW_TileZone *tzx = NULL;
  
  // bestsize should be 0 if unmanaged ? 
  size2 = width;  
  size1 = GetZoneBest(EW_WEST, 0);
  if ( size1 > size2 && size1 > 0 )  // oi, cant do best size
    {
      FixAxis(EW_WEST, 0, size2 ); // this zone takes up remaining space
    }
  else // got more room, continue
    {
      if (size1 > 0) FixAxis( EW_WEST, 0, size1 );     // ok with best size 
      size2 = size2 - size1;            // chop down availabe size
      size1 = GetZoneBest(EW_WEST, 1);  // next...
      if (size1 > size2 && size1 > 0 )  // oi, cant do best size
	{
	  FixAxis(EW_WEST, 1, size2 ); // this zone takes up remaining space 
	}
      else // got more room, continue
	{
	  if (size1 > 0) FixAxis( EW_WEST, 1, size1 ); // ok with best size 
	  size2 = size2 - size1;            // chop down availabe size
	  size1 = GetZoneBest(EW_WEST, 2);  // next...
	  if (size1 > size2 && size1 > 0 )  // oi, cant do best size
	    {
	      FixAxis(EW_WEST, 2, size2 ); // this zone takes up remaining space 
	    }
	  else // got more room, continue
	    {
	      if (size1 > 0) FixAxis( EW_WEST, 2, size1 ); // ok with best size 
	      size2 = size2 - size1;            // chop down availabe size
	      size1 = GetZoneBest(EW_WEST, 3);  // next...
	      if (size1 > size2 && size1 > 0 )  // oi, cant do best size
		{
		  FixAxis(EW_WEST, 3, size2 ); // this zone takes up remaining space 
		}
	      else // got more room, continue
		{
		  if (size1 > 0) FixAxis( EW_WEST, 3, size1 ); // ok with best size 
		  size2 = size2 - size1;            // chop down availabe size
		  size1 = GetZoneBest(EW_EAST, 0);  // next...
		  if (size1 > size2 && size1 > 0 )  // oi, cant do best size
		    {
		      FixAxis(EW_EAST, 0, size2 ); // this zone takes up remaining space 
		    }
		  else // got more room, continue
		    {
		      if (size1 > 0) FixAxis( EW_EAST, 0, size1 ); // ok with best size 
		      size2 = size2 - size1;            // chop down availabe size
		      size1 = GetZoneBest(EW_EAST, 1);  // next...
		      if (size1 > size2 && size1 > 0 )  // oi, cant do best size
			{
			  FixAxis(EW_EAST, 1, size2 ); // this zone takes up remaining space 
			}
		      else // got more room, continue
			{
			  if (size1 > 0) FixAxis( EW_EAST, 1, size1 ); // ok with best size 
			  size2 = size2 - size1;            // chop down availabe size
			  size1 = GetZoneBest(EW_EAST, 2);  // next...
			  if (size1 > size2 && size1 > 0 )  // oi, cant do best size
			    {
			      FixAxis(EW_EAST, 2, size2 ); // this zone takes up remaining space 
			    }
			  else // got more room, continue
			    {
			      if (size1 > 0) FixAxis( EW_EAST, 2, size1 ); // ok with best size 
			      size2 = size2 - size1;            // chop down availabe size
			      size1 = GetZoneBest(EW_EAST, 3);  // next...
			      if (size1 > size2 && size1 > 0 )  // oi, cant do best size
				{
				  FixAxis(EW_EAST, 3, size2 ); // this zone takes up remaining space 
				}
			    }
			}
		    }
		}
	    }
	}      
    } 

  size2 = height;
  size1 = GetZoneBest(EW_NORTH, 0);
  if ( size1 > size2 && size1 > 0 )  // oi, cant do best size
    {
      FixAxis(EW_NORTH, 0, size2 ); // this zone takes up remaining space
    }
  else // got more room, continue
    {
      if (size1 > 0) FixAxis( EW_NORTH, 0, size1 );     // ok with best size 
      size2 = size2 - size1;            // chop down availabe size
      size1 = GetZoneBest(EW_NORTH, 1);  // next...
      if (size1 > size2 && size1 > 0 )  // oi, cant do best size
	{
	  FixAxis(EW_NORTH, 1, size2 ); // this zone takes up remaining space 
	}
      else // got more room, continue
	{
	  if (size1 > 0) FixAxis( EW_NORTH, 1, size1 ); // ok with best size 
	  size2 = size2 - size1;            // chop down availabe size
	  size1 = GetZoneBest(EW_NORTH, 2);  // next...
	  if (size1 > size2 && size1 > 0 )  // oi, cant do best size
	    {
	      FixAxis(EW_NORTH, 2, size2 ); // this zone takes up remaining space 
	    }
	  else // got more room, continue
	    {
	      if (size1 > 0) FixAxis( EW_NORTH, 2, size1 ); // ok with best size 
	      size2 = size2 - size1;            // chop down availabe size
	      size1 = GetZoneBest(EW_NORTH, 3);  // next...
	      if (size1 > size2 && size1 > 0 )  // oi, cant do best size
		{
		  FixAxis(EW_NORTH, 3, size2 ); // this zone takes up remaining space 
		}
	      else // got more room, continue
		{
		  if (size1 > 0) FixAxis( EW_NORTH, 3, size1 ); // ok with best size 
		  size2 = size2 - size1;            // chop down availabe size
		  size1 = GetZoneBest(EW_SOUTH, 0);  // next...
		  if (size1 > size2 && size1 > 0 )  // oi, cant do best size
		    {
		      FixAxis(EW_SOUTH, 0, size2 ); // this zone takes up remaining space 
		    }
		  else // got more room, continue
		    {
		      if (size1 > 0) FixAxis( EW_SOUTH, 0, size1 ); // ok with best size 
		      size2 = size2 - size1;            // chop down availabe size
		      size1 = GetZoneBest(EW_SOUTH, 1);  // next...
		      if (size1 > size2 && size1 > 0 )  // oi, cant do best size
			{
			  FixAxis(EW_SOUTH, 1, size2 ); // this zone takes up remaining space 
			}
		      else // got more room, continue
			{
			  if (size1 > 0) FixAxis( EW_SOUTH, 1, size1 ); // ok with best size 
			  size2 = size2 - size1;            // chop down availabe size
			  size1 = GetZoneBest(EW_SOUTH, 2);  // next...
			  if (size1 > size2 && size1 > 0 )  // oi, cant do best size
			    {
			      FixAxis(EW_SOUTH, 2, size2 ); // this zone takes up remaining space 
			    }
			  else // got more room, continue
			    {
			      if (size1 > 0) FixAxis( EW_SOUTH, 2, size1 ); // ok with best size 
			      size2 = size2 - size1;            // chop down availabe size
			      size1 = GetZoneBest(EW_SOUTH, 3);  // next...
			      if (size1 > size2 && size1 > 0 )  // oi, cant do best size
				{
				  FixAxis(EW_SOUTH, 3, size2 ); // this zone takes up remaining space 
				}
			    }
			}
		    }
		}
	    }
	}      
    } 

  // map winding order is W-S-E-N
  int sizeN = GetZoneSize(EW_NORTH);
  int sizeW = GetZoneSize(EW_WEST);
  int sizeS = GetZoneSize(EW_SOUTH);
  int sizeE = GetZoneSize(EW_EAST);

  int startW=-1, endW=-1, startS=-1, endS=-1, startE=-1, endE=-1, startN=-1, endN=-1;
  
  if ( NWvertex == EW_WEST ) startW = 0;    //ok EW_WEST is a Y axis dimension
  else startW = sizeN; // NTZ0..NTZn        //ok
  if ( SWvertex == EW_WEST ) endW = height; //ok 
  else endW = height-sizeS;                 //ok STZ0..STZn
  
  if ( SWvertex == EW_SOUTH ) startS = 0;   //ok EW_SOUTH is a X axis dimension
  else startS = sizeW;                      //ok WTZ0..WTZn
  if ( SEvertex == EW_SOUTH ) endS = width; //ok height; 
  else endS = width - sizeE;                //ok ETZ0..ETZn
  
  if ( SEvertex == EW_EAST ) endE = height; //ok EW_EAST is a Y axis dimension
  else endE = height-sizeS;                 //ok (STZ0..STZn)
  if ( NEvertex == EW_EAST ) startE = 0;    //ok
  else startE = sizeN;                      //ok NTZ0..NTZn
  
  if ( NEvertex == EW_NORTH ) endN = width; //ok EW_NORTH is a X axis dimension
  else endN = width-sizeE;                  //ok (ETZ0..ETZn)
  if ( NWvertex == EW_NORTH ) startN = 0;   //ok 
  else startN = sizeW;                      //ok WTZ0..WTZn

//     fprintf ( stderr, "CheckConstraints() %dx%d, N%d S%d E%d w%d\n",
//  	    width,height, sizeN,sizeS,sizeE,sizeW );
//   fprintf ( stderr, "CheckConstraints() Vertexes= NW%s SW%s SE%s NE%s\n",
//              EwAxisChar(NWvertex),EwAxisChar(SWvertex),EwAxisChar(SEvertex), EwAxisChar(NEvertex) );
  
  //   TR_DEBUG4(SPEC_TOOL,BIT_16 ,0, "CheckConstraints() Vertexes= NW%s SW%s SE%s NE%s\n",
  //              EwAxisChar(NWvertex),EwAxisChar(SWvertex),EwAxisChar(SEvertex), EwAxisChar(NEvertex) );
  
  //   TR_DEBUG3(SPEC_TOOL,BIT_16 ,0, "CheckConstraints() EW_WEST   %d..%d total size= %d\n", startW,endW, sizeW );
//    fprintf ( stderr, "CheckConstraints() EW_WEST   %d..%d total size= %d\n", startW,endW, sizeW );
  
  //    TR_DEBUG3(SPEC_TOOL,BIT_16 ,0, "CheckConstraints() EW_SOUTH  %d..%d total size= %d\n", startS,endS, sizeS );
//    fprintf ( stderr, "CheckConstraints() EW_SOUTH  %d..%d total size= %d\n", startS,endS, sizeS );
  
  //    TR_DEBUG3(SPEC_TOOL,BIT_16 ,0, "CheckConstraints() EW_EAST   %d..%d total size= %d\n", startE,endE, sizeE );
//    fprintf ( stderr, "CheckConstraints() EW_EAST   %d..%d total size= %d\n", startE,endE, sizeE );
  
  //    TR_DEBUG3(SPEC_TOOL,BIT_16 ,0,"CheckConstraints() EW_NORTH  %d..%d total size= %d\n", startN,endN, sizeN );
//    fprintf ( stderr, "CheckConstraints() EW_NORTH  %d..%d total size= %d\n", startN,endN, sizeN );
  
  //    TR_DEBUG4(SPEC_TOOL,BIT_16 ,0, "CheckConstraints() EW_CENTER  %d %d %d %d \n", endW, endN, endE, endS  );
//    fprintf ( stderr, "CheckConstraints() EW_CENTER  %d %d %d %d \n", endW, endN, endE, endS  );

  EraseHandles(); // clear the old handle graphics
  
  // now, unleash it on the TZs and Ts! eeek
 
  numtz=GetNumZones(EW_WEST); //ok EW_WEST is a Y axis dimension
  int incrw = 0, incrn = 0, incre = 0, incrs = 0;
  for ( nn=0; nn<numtz; nn++ )
    {
      tzx = GetZone ( EW_WEST, nn );
      if ( tzx ) // west goes from 0..n
	{
	  tzx->MapZones (incrw, startW, incrw+tzx->GetSize(), endW );
	  incrw+=tzx->GetSize(); // add tz width to incr
	}
    }

  numtz=GetNumZones(EW_SOUTH);  //ok EW_SOUTH is a X axis dimension
  for ( nn=0; nn<numtz; nn++ )
    {
      tzx = GetZone ( EW_SOUTH, nn );
      if ( tzx ) // south goes from height-(0..n)
	{
	  tzx->MapZones ( startS, height-(incrs+tzx->GetSize()), endS, height-incrs ); 
	  incrs+=tzx->GetSize();
	}
    }

  numtz=GetNumZones(EW_EAST); //ok EW_EAST is a Y axis dimension
  for ( nn=0; nn<numtz; nn++ )
    { 
      tzx = GetZone ( EW_EAST, nn );
      if ( tzx ) // ease goes from width-(0..n)
	{
	  tzx->MapZones ( width-(incre+tzx->GetSize()), startE, width-incre, endE ); 
	  //	  tzx->MapZones ( incre+tzx->GetSize(), startE, incre, endE ); 
	  incre+=tzx->GetSize();
	}
    }

  numtz=GetNumZones(EW_NORTH);//ok EW_NORTH is a X axis dimension
  for ( nn=0; nn<numtz; nn++ )
    {
      tzx = GetZone ( EW_NORTH, nn );
      if ( tzx ) // ease goes from height-(0..n)
	{
	  tzx->MapZones ( startN, incrn, endN, incrn+tzx->GetSize() ); 
	  incrn+=tzx->GetSize();
	}
    }

  tzx = GetZone ( EW_CENTER, 0 );//ok EW_CENTER is a special dimension
  if ( tzx ) // ease goes from 100-(0..n)
    {
      /// @warn if you have annoying empty space under the center zone, 
      /// it can be fixed here (CENTER_FIX).
      tzx->MapZones ( incrw, incrn, width-incre, (height-incrs)+CENTER_FIX ); 
    }

}

int EW_MotifLayout::GetNum() // number of TZs total
{
    return(tilezones.total_pointer_address());
}

int EW_MotifLayout::GetNumZones( EW_AXIS axis ) //returns the number of TZ on an axis
{
    if(GetNum() == 0) return(0);

    int nn = 0, count = 0;
    int num = GetNum();
    for(nn=0; nn<num; nn++)
    {
        EW_TileZone * zone = getZone(nn);
        if(zone && zone->GetAxis() == axis) count++;
    }
    return(count);
}

int EW_MotifLayout::GetZoneSize( EW_AXIS axis ) // returns the cumulative size of TZs on an axis
{
  if(GetNum() == 0) return(0);
  
  int sizee = 0;
  int nn = 0;
  int num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      EW_TileZone * zone = getZone(nn);
      if(zone && zone->GetAxis() == axis )
	{
	  sizee += zone->GetSize();
	}      
    }
  //   fprintf(stderr, "GetZoneSize(%d) = %d\n", axis, sizee );
  return(sizee);
}
 

int EW_MotifLayout::GetNumZoneTiles( EW_AXIS axis, int tznum ) //returns the number of tiles in a specific TZ
{
    if(GetNum() == 0) return(0);

    int nn = 0;
    int num = GetNum();
    for(nn=0; nn<num; nn++)
    {
        EW_TileZone * zone = getZone(nn);
        if(zone && zone->GetAxis() == axis && zone->GetInout() == tznum )
            return(zone->GetNum());
    }
    return(0);
}

int EW_MotifLayout::GetNumZoneTilePages( EW_AXIS axis, int tznum, int tnum ) //returns the number of tabs in a specific TZ's tile
{
    if(GetNum() == 0) return(0);

    int nn = 0;
    int num = GetNum();
    for(nn=0; nn<num; nn++)
    {
        EW_TileZone * zone = getZone(nn);
        if(zone && zone->GetAxis() == axis && zone->GetInout() == tznum )
            return(zone->GetTileTabs(tnum));
    }

    return(0);
}

EW_TileZone* EW_MotifLayout::getZone ( int num ) // returns TZ for any axis
{
    if(GetNum() == 0) return(NULL);
    return tilezones.get_pointer_address(num);
}

EW_TileZone* EW_MotifLayout::GetZone ( EW_AXIS axis, int tz ) // returns TZ for axis's TZ
{
  if(GetNum() == 0) return(NULL);
  
  EW_TileZone * zone = NULL;
  int nn = 0, num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      zone = getZone(nn);
      if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
	return(zone);
    }
  return(NULL);
}

EW_Tile* EW_MotifLayout::GetZoneTile ( EW_AXIS axis, int tz, int tile ) // returns tile for axis's TZ's tile
{
  if(GetNum() == 0) return(NULL);
  EW_TileZone * zone = NULL;
  int nn = 0, num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      zone = getZone(nn);
      if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
	return(zone->GetTile(tile));
    }  
  return(NULL);
}

EW_MotifEditor* EW_MotifLayout::GetZoneEditor ( EW_AXIS axis, int tz, int tile ) // returns editor for axis's TZ's tile tab
{
  if(GetNum() == 0) return(NULL);
  EW_TileZone * zone = NULL;
  int nn = 0, num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      zone = getZone(nn);
      if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
	return(zone->GetEditor(tile));
    }  
  return(NULL);
}

void EW_MotifLayout::SetZoneTabSelect(EW_AXIS axis, int tz, int tile, int page)
{
  if(GetNum() == 0) return;
  EW_TileZone * zone = NULL;
  int nn = 0, num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      zone = getZone(nn);
      if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
	{
	  zone->SetTabSelect(tile, page);
	}
  
  }
}
int EW_MotifLayout::GetZoneTabSelected( EW_AXIS axis, int tz, int tile) // returns the number of the axis's TZ's tile tab, -1 if error
{
  if(GetNum() == 0) return(-1);
  EW_TileZone * zone = NULL;
  int nn = 0, num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      zone = getZone(nn);
      if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
        {
	  TR_DEBUG1(SPEC_TOOL,BIT_15 ,0, "EW_MotifLayout::GetZoneTabSelected returning %d\n",
                    zone->GetTabSelected(tile));
	  // fprintf(stderr, "EW_MotifLayout::GetZoneTabSelected returning %d\n",
	  //        zone->GetTabSelected(tile));
	  return (zone->GetTabSelected(tile));
        }
    }
  return(-1);
}


EW_MotifEditor* EW_MotifLayout::GetZoneTabEditor ( EW_AXIS axis, int tz, int tile, int page ) // returns edito for axis's TZ's tile tab
{
  if(GetNum() == 0) return(NULL);
  EW_TileZone * zone = NULL;
  int nn = 0, num = GetNum();
  for(nn=0; nn<num; nn++)
    {
      zone = getZone(nn);
      if(zone && zone->GetAxis() == axis && zone->GetInout() == tz )
	return(zone->GetEditorTab(tile, page));
    } 
  return(NULL);
}

void EW_MotifLayout::InsertZone ( EW_AXIS axis, int tz, EW_TileZone* tzx )
{
  int real_tz = GetNumZones(axis);
  if ( tz <= real_tz ) real_tz = tz; // dont  
  if( tzx )
    {
      tzx->SetSize(DEFAULT_PIXEL); // autosize
      tzx->SetBest(DEFAULT_PIXEL); // set user requested value
      tzx->SetInout (real_tz);  // fake inner to outer ordering :(
      tilezones.add_pointer_address(tzx); //  tilezones.push_back( tzx); 
      // fprintf( stderr, "-->InsertZone ( %d, %d, %X )\n", axis, real_tz, tzx );
    }
}

/// returns context for axis's TZ's tile tab
EW_Context* EW_MotifLayout::GetZoneContext ( EW_AXIS, int, int ) 
{
    return(NULL);
} 
/// returns context for axis's TZ's tile tab
EW_Context* EW_MotifLayout::GetZoneTabContext ( EW_AXIS axis, int tznum, int tnum, int page) 
{
    EW_MotifEditor* ed = GetZoneTabEditor ( axis, tznum, tnum, page ); // returns edito for axis's TZ's tile tab
    if(ed)
    {
        return ed->GetContext();
    }
    return NULL;
}

void EW_MotifLayout::DeleteZone ( EW_AXIS axis, int tznum )
{
    if(GetNum() == 0) return;

    // here we get to remove a tz, we go and renumber the higher tzs 
    // down to cover the removed tz.

    int nn = 0;
    int num = GetNum();
    for(nn=0; nn<num; nn++)
    {
        EW_TileZone * zone = getZone(nn);
        if(zone && zone->GetAxis() == axis && zone->GetInout() == tznum )
        {
	  tilezones.remove_pointer_address(nn);    // remove offender
	  tilezones.compress_pointer_address();
        }
    }
    num = GetNum();
    for(nn=0; nn<num; nn++)
    {
        EW_TileZone * zone = getZone(nn);
        if(zone && zone->GetAxis() == axis && zone->GetInout() > tznum )
        {
	  zone->SetInout ( zone->GetInout() - 1 ); // fix remainders
        }
    }

    CheckConstraints();
}

void EW_MotifLayout::DeleteEditor ( EW_AXIS axis, int tznum, int tnum )
{
    if(GetNum() == 0) return;

    int nn = 0;
    int num = GetNum();
    for(nn=0; nn<num; nn++)
    {
        EW_TileZone * zone = getZone(nn);
        if(zone && zone->GetAxis() == axis && zone->GetInout() == tznum )
            zone->DeleteTile(tnum);
    }

    num = GetNumZoneTiles(axis,tznum);
    if( num==0) // unless its reserved, dump it
        DeleteZone(axis,tznum);// fix remaining zone numbering too. 
    else
        CheckConstraints();
}

void EW_MotifLayout::DeleteEditorTab ( EW_AXIS axis, int tznum, int tnum, int page )
{
    if(GetNum() == 0) return;

    int nn = 0;
    int num = GetNum();
    for(nn=0; nn<num; nn++)
    {
        EW_TileZone * zone = getZone(nn);
        if(zone && zone->GetAxis() == axis && zone->GetInout() == tznum )
            zone->DeleteTab(tnum, page);
    }
    num = GetNumZoneTiles(axis,tznum);
    if( num==0) // unless its reserved, dump it
        DeleteZone(axis,tznum); // fix remaining zone numbering too. 
    else
        CheckConstraints();
}

void EW_MotifLayout::RemoveTitleBarEvents(Widget titlebar)
{
  if(titlebar)
    {
      XtRemoveEventHandler( titlebar, ButtonPressMask | PointerMotionMask 
			    | Button1MotionMask| Button2MotionMask
			    | ButtonReleaseMask| LeaveWindowMask | KeyPressMask  | ExposureMask
			    | StructureNotifyMask | OwnerGrabButtonMask,
			    False, (XtEventHandler) TitleBarEvents, this ); 
    }
}

/// creates the title bar within the editorwid. It then sets the title bar widget's userdata
/// to hold the passed in editor. Returns NULL if error
Widget EW_MotifLayout::MakeTitleBar(Widget editorWid, const char * widName, EW_MotifEditor * moed)
{
  if(editorWid == NULL || widName == NULL || moed == NULL){return NULL;}
  
  Widget titlebar = XtVaCreateManagedWidget(widName, xmDrawnButtonWidgetClass,
					    editorWid,XmNborderWidth, 0,
					    XmNuserData,moed,
					    XmNhighlightThickness, 0,
					    XmNrightAttachment, XmATTACH_FORM,
					    XmNleftAttachment, XmATTACH_FORM, 
					    XmNtopAttachment, XmATTACH_FORM, 
					    XmNbottomAttachment, XmATTACH_NONE,
					    XmNheight, TITLE_BAR_HEIGHT,
					    NULL );
  
  XtAddEventHandler ( titlebar, ButtonPressMask | PointerMotionMask | Button1MotionMask| Button2MotionMask
		      | ButtonReleaseMask| LeaveWindowMask| KeyPressMask | ExposureMask
		      | StructureNotifyMask | OwnerGrabButtonMask,
		      False, (XtEventHandler) TitleBarEvents, this ); 
  
  return titlebar;
}

/// gets the titleBar widget's userdata and casts it to EW_MotifEditor
/// Returns NULL if error
EW_MotifEditor *EW_MotifLayout::GetTitleBarEditor(Widget titleBar)
{
  if(titleBar == NULL){return NULL;}
  EW_MotifEditor * moed = NULL;
  XtVaGetValues(titleBar, XmNuserData, &moed, NULL);
  return moed;
}

void EW_MotifLayout::TitleBarEvents( Widget widget, XtPointer client, XtPointer data )  
{
  EW_MotifLayout *molo = (EW_MotifLayout*)client;
  XEvent *event = (XEvent *) data;
  Dimension width = 0;
  //static Time oldtime;
  
  EW_MotifEditor * moed = molo->GetTitleBarEditor(widget);
  EW_MotifApplication * app = (EW_MotifApplication*)molo->GetApplication();
  
  if(molo == NULL || event == NULL || widget == NULL || moed == NULL|| app== NULL) return; // not in context
  switch( event->type )
    {
    case Expose :
      do 
	moed->DrawTitleBar();
      while( XCheckWindowEvent( XtDisplay(widget), XtWindow(widget), ExposureMask, event) );
      break;      
    case ButtonPress:
      if ( event->xbutton.button == 1 ) 
	{
	  if(moed->HasCloseService())
	    {
	      int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
	      moed->GetCloseArea(from_x,  from_y,  to_x, to_y);
	      if(is_inside(from_x, from_y, to_x, to_y, event->xbutton.x, event->xbutton.y))
		{
		  // fprintf( stderr, "ButtonPress inside our close box\n");  
		  TR_DEBUG0(SPEC_TOOL,BIT_15 ,0, "ButtonPress inside our close box");		  
		  app->CloseEditor(moed);
		}
	    }
	}
      else if( event->xbutton.button == 3 )
	{
	}
      //oldtime = event->xbutton.time;  // collect double click info.
      break;      
    case LeaveNotify: // handle leaving the window gracefully
      {             
	// what about crossing?
	if(moed->CheckArmChange(0, 0))
	  {
	    moed->DrawTitleBar();
	  }
      }
      break;      
    case ButtonRelease: // complete click
      if( event->xbutton.button == 1)
	{
	}
      else // convert to tab number
	{
	}
      break;
      
    case MotionNotify: // move stuff
      {             
	if(moed->CheckArmChange(event->xmotion.x, event->xmotion.y))
	  {
	    moed->DrawTitleBar();
	  }
      }
      break;      
    default :
      break;
    }
}


/// \todo I'm cheating! I haven't decided whether this representation will change or
/// or not. it is here to make the entry definition table driven
EW_EntryConfig * MakeCopy(EW_EntryConfig *config)
{
    EW_EntryConfig * m_config = new EW_EntryConfig;
    memset(m_config, 0, sizeof(EW_EntryConfig));

    m_config->_entry_type = config->_entry_type;
    m_config->_container_id = config->_container_id;

    m_config->_entry_id = config->_entry_id;

    m_config->_mneumonic = config->_mneumonic;

	// if this becomes a problem we may need to actually make a copy
	m_config->_pixmap_data = config->_pixmap_data;

    if(config->_name) m_config->_name = SHStrDup(config->_name);
    if(config->_display_string) m_config->_display_string = SHStrDup(config->_display_string);
    if(config->_accelerator) m_config->_accelerator = SHStrDup(config->_accelerator);
    if(config->_acceleratorText) m_config->_acceleratorText = SHStrDup(config->_acceleratorText);


    return(m_config);
}

void DestroyCopy(EW_EntryConfig * config)
{
    if(config->_display_string) delete [] config->_display_string;
    if(config->_accelerator) delete [] config->_accelerator;
    if(config->_acceleratorText) delete [] config->_acceleratorText;
    if(config->_name) delete [] config->_name;

	// we didn;t copy the data, we are just pointing to the data
	// so don't delete it!
	config->_pixmap_data = NULL;

    delete config;
}


EW_LayoutManager * EW_MotifApplication::createLayoutManager()
{
    return(new EW_MotifLayout(this, GetParentWid() ));
}

EW_MotifApplication::EW_MotifApplication(Widget mainForm, Widget editorForm, Widget mainWindow )
: EW_Application(), _mainWindow(mainWindow), _mainForm(mainForm), _parentWid(editorForm)
{

}

Widget EW_MotifApplication::GetMainWindowWidget() 
{
    return(_mainWindow);
}

/// create the dashboard
EW_StatusbarManager * EW_MotifApplication::createStatusbarManager()
{
    return new EW_MotifStatusbarManager(this);
}

/// create the command text widget
EW_FormulabarManager * EW_MotifApplication::createFormulabarManager()
{   
    return new EW_MotifForumlabarManager(this);
}

EW_ToolbarManager * EW_MotifApplication::createToolbarManager()
{
    EW_MotifToolbarManager *manager =  new EW_MotifToolbarManager(this, new EW_MotifToolbarFactory() );
    EW_EntryConfig * config = NULL;
    int num_config = 0;

   // the application defines the bars that go into the manager so we have to ask
   // what goes here
   getToolbarConfig(&config, &num_config);

   EW_MotifToolbarFactory * entryFactory = (EW_MotifToolbarFactory*)manager->GetEntryFactory();
   EW_BarFillStrategy * entry_bar_filler = GetEntryFillStrategy();
   if(config && entryFactory  && entry_bar_filler)
     {
       manager->FillToolbar(config, num_config);
       
       // once the bars are created and in position, we have to ask the app for the
       // contents of each of its bars.
       int num_bars = manager->GetNumBars();        
       
       for(int bb = 0; bb < num_bars; bb++)
	 {
           EW_MotifToolbarComposite * holder = (EW_MotifToolbarComposite *)manager->GetMotifComposite(bb);
           if(holder)
	     {
	       EW_EntryConfig *entryArray = NULL;
	       int num_entries = 0;
	       
	       // get the entires for the bar. we have to ask the application right now.
	       EW_ENTRY_ID bar_id = holder->GetEntryId();
	       getToolbarEntryConfig(bar_id, &entryArray, &num_entries);
	       
	       // use the application's fill strategy to define how to fill in the holder
	       entry_bar_filler->FillBarComposite(manager, holder, entryArray, num_entries, entryFactory);
	       
	     }
	 }
       manager->finalize();
     }
   return manager;
}  



EW_MenubarManager * EW_MotifApplication::createMenuManager()
{
  EW_MotifMenubarManager *manager =  new EW_MotifMenubarManager(this, new EW_MotifMenubarFactory() );
  EW_EntryConfig * config = NULL;
  int num_config = 0;

  // the application defines the bars that go into the manager so we have to ask
  // what goes here
  getMenubarConfig(&config, &num_config);
  
  EW_MotifMenubarFactory * entryFactory = (EW_MotifMenubarFactory*)manager->GetEntryFactory();
  EW_BarFillStrategy * entry_bar_filler = GetEntryFillStrategy();
  if(config && entryFactory  && entry_bar_filler)
    {
      manager->FillMenubar(config, num_config);
      
      // once the bars are created and in position, we have to ask the app for the
      // contents of each of its bars.
      int num_bars = manager->GetNumBars();        
      
      for(int bb = 0; bb < num_bars; bb++)
        {
	  EW_MotifMenubarComposite * holder = (EW_MotifMenubarComposite *)manager->GetMotifComposite(bb);
	  if(holder)
            {
	      EW_EntryConfig *entryArray = NULL;
	      int num_entries = 0;
	      
	      // get the entires for the bar. we have to ask the application right now.
	      EW_ENTRY_ID bar_id = holder->GetEntryId();
	      getMenubarEntryConfig(bar_id, &entryArray, &num_entries);
	      
	      // use the application's fill strategy to define how to fill in the holder
	      entry_bar_filler->FillBarComposite(manager, holder, entryArray, num_entries, entryFactory);
            }
        }
    }
  
  // manager->DebugDump();
  return(EW_MenubarManager*)manager;
}   

void EW_MotifApplication::DebugDump()
{
  EW_Application::DebugDump();
  fprintf( stderr, "EW_MotifApplication::DebugDump\n");
  fprintf( stderr, "_mainWindow = 0x%0*tX \n", int(sizeof(uintptr_t)<<1), (uintptr_t)_mainWindow); // 32_to_64_porting
}


/***********************************************************************************************
*
*
*                               EW_MotifToolbarManager
*
*
************************************************************************************************/
EW_MotifToolbarManager::EW_MotifToolbarManager(EW_MotifApplication * app, 
                                               EW_MotifToolbarFactory * entryFactory)
  : EW_ToolbarManager(app, entryFactory), m_toolbar(NULL), m_evm_toolbar(NULL), m_icons(NULL)
{
  Widget mainForm = app->GetMainFormWidget();
  if(mainForm == NULL){return;}
  
  m_icons = new pm_cache(mainForm);
}

int EW_MotifToolbarManager::AddPixMap(const char ** pixmap_data)
{
  if(m_icons && pixmap_data)
    {
      int last = m_icons->get_num()+1;
      m_icons->load_xpm_data((char**) pixmap_data, last );
      return last;
    }
  return -1;
}

Pixmap EW_MotifToolbarManager::GetPixMap(int index)
{
  if(m_icons)
    {
      return m_icons->get_pm_at(index);
    }
  return None;
}

EW_MotifToolbarManager::~EW_MotifToolbarManager()
{
  if(m_evm_toolbar)
    {
      delete m_evm_toolbar;
      m_evm_toolbar = NULL;
    }
  if(m_icons)
    {
      delete m_icons;
      m_icons = NULL;
    }
}

/// this isn't really here to be changing the framework element. It is here to
/// allow us to keep the get and set methodology in sync
void EW_MotifToolbarManager::setElement(Widget menuWidget, EW_Element *element)
{
  if(menuWidget)
    {
      XtVaSetValues(menuWidget, XmNuserData, element, NULL);
    }
}

EW_Element *EW_MotifToolbarManager::getElement(Widget menuWidget)
{   
  EW_Element *element = NULL;
  if(menuWidget)
    {
      XtVaGetValues(menuWidget, XmNuserData, &element, NULL);
    }
  return element;
}

/// This is the static xt callback so turn it into a framework event
void EW_MotifToolbarManager::selectEvent_cb(Widget menuWidget, XtPointer client_data, XtPointer)
{
  EW_MotifToolbarManager * manager = (EW_MotifToolbarManager *)client_data;
  if(manager && menuWidget)
    {
      EW_BarEntry *barEntry = (EW_BarEntry*)manager->getElement(menuWidget);
      if (barEntry)
        {
	  int menu_id = barEntry->GetEntryId();
	  EW_Event * event = new EW_Event(EW_Event::EW_TOOLBAR_SELECT_ID, EW_BAR_ENTRY, (void*)barEntry);
	  manager->selectEvent(event);
	  
	  delete event;
	  event = NULL;
        }
    }
}
void EW_MotifToolbarManager::SetToolbar(EW_ENTRY_ID bar_id, EW_TOOLBAR_VISIBILITY value)
{
  int num = numHolders();
  for(int bb = 0; bb < num; bb++)
    {
      EW_MotifToolbarComposite * holder = (EW_MotifToolbarComposite*)getHolder(bb);
      if(holder && holder->GetEntryId() == bar_id)
        {
	  if(value == EW_TOOLBAR_MIN)
            {                
	      m_evm_toolbar->min_toolbar(bb);
            }
	  else if(value == EW_TOOLBAR_HIDDEN)
	    {
	      m_evm_toolbar->hide_toolbar(bb);
	    }
	  else if(value == EW_TOOLBAR_MAX)
	    {
	      m_evm_toolbar->max_toolbar(bb);
	    }
	  return;
        }
    }
}

void EW_MotifToolbarManager::finalize()
{
  if(m_evm_toolbar)
    {
      m_evm_toolbar->finalize();
      
      //print_widget_tree ( stderr, m_toolbar, 0 );
      
      // index of the sub menu we're looking for
      int menu_index = 0;

      //once we truely have widgets, we have to go back in and match them up!
      int num = numHolders();
      for(int bb = 0; bb < num; bb++)
	{
	  EW_MotifToolbarComposite * holder = (EW_MotifToolbarComposite*)getHolder(bb);
	  evm_shadow_bar *shadow = m_evm_toolbar->get_toolbar ( bb ); // gets the toolbar recipe 
	  if(shadow && holder)
	    {
	      int num_entries = shadow->get_num_entries();
	      int num_children = holder->NumChildren();
	      
	      // only if every one matches and we actually have children
	      if( num_entries == num_children)
                {
		  // for each entry, match it
		  for(int ee = 0; ee < num_entries; ee++)
                    {
		      Widget wid =  m_evm_toolbar->get_toolbar_widget(bb, ee);
		      EW_BarEntry * child = holder->GetChild(ee);
		      
		      if( wid && child && !XtIsSubclass(wid, xmSeparatorWidgetClass))
                        {
			  TR_DEBUG2(SPEC_TOOL,BIT_15 ,0, "EW_MotifToolbarManager::finalize child(%s or %d)\n",
                                    EV_NS(XtName(wid)), ee);
			  
			  //fprintf(stderr, "EW_MotifToolbarManager::finalize child(%s or %d)\n",
			  //         EV_NS(XtName(wid)), ee);
			  
			  // look for the option menus
			  if(!XtIsSubclass(wid, xmRowColumnWidgetClass)
			     && !child->IsComposite())
                            {
			      // one setElement to bind them
			      setElement(wid, child);
			      EW_MotifToolbarLeaf* childLeaf = (EW_MotifToolbarLeaf*)child;
			      childLeaf->SetWidget(wid);
                              if (child->GetEntryType() != BAR_ENTRY_LABEL)
			        XtAddCallback(wid, XmNactivateCallback, 
					    EW_MotifToolbarManager::selectEvent_cb, 
					    (XtPointer)this);
                            }
			  else
                            {
			      TR_DEBUG0(SPEC_TOOL,BIT_15 ,0, "Is RowColumn and Composite\n");
			      //fprintf(stderr, "Is RowColumn and Composite\n" );
			      
			      // yo dawg, the menus are stored in the poups not as a regular child...
			      if(menu_index >=0 && menu_index < m_toolbar->core.num_popups)
                                {
				  Widget menu_shell = m_toolbar->core.popup_list[menu_index];
                                  
				  
				  //Is Realized - 0,0 (0,0) 5x5 XmMenuShell popup_Display Mode - <untitled> - <no label str>
				  // Is Realized - 0,0 (0,0) 78x92 XmRowColumn Display Mode - <no label str>
				  // Is Realized - 2,2 (2,2) 74x22 XmPushButton Value - Value
				  // Is Realized - 2,24 (2,24) 74x22 XmPushButton Expression - Expression
				  // Is Realized - 2,46 (2,46) 74x22 XmPushButton MultiValue - MultiValue
				  // Is Realized - 2,68 (2,68) 74x22 XmPushButton MultiRange - MultiRange
				  
				  if(menu_shell && XtIsSubclass(menu_shell, xmMenuShellWidgetClass))
                                    {                                         
				      // one setElement to bind them
				      setElement(wid, child);
				      EW_MotifToolbarComposite* childComposite = (EW_MotifToolbarComposite*)child;
				      childComposite->SetWidget(wid);
				      
				      Widget *shell_widgets = NULL;
				      int num_shell_wids = 0;
				      XtVaGetValues ( menu_shell, XmNchildren, &shell_widgets,
						      XmNnumChildren, &num_shell_wids, NULL );
				      if(shell_widgets != NULL && XtIsSubclass(shell_widgets[0], xmRowColumnWidgetClass))
					{
					  int leafs = child->NumChildren();
					  
					  Widget *menu_widgets = NULL;
					  int num_menu_wids = 0;
					  XtVaGetValues ( shell_widgets[0], XmNchildren, &menu_widgets,
							  XmNnumChildren, &num_menu_wids, NULL );
					  
					  if(menu_widgets != NULL && num_menu_wids == leafs)
					    {
					      for(int ii = 0; ii < num_menu_wids; ii++)
						{
						  EW_BarEntry * entry = child->GetChild(ii);
						  Widget item = menu_widgets[ii];
						  if(item && entry && !entry->IsComposite())
						    {
						      EW_ENTRY_ID childId = entry->GetEntryId();
						      TR_DEBUG2(SPEC_TOOL,BIT_15 ,0, "Binding %s to child %d\n",
								EV_NS(XtName(item)), childId );
						      //  fprintf(stderr, "Binding %s to child %d\n", EV_NS(XtName(item)), childId );
						      
						      // one setElement to bind them
						      setElement(item, entry);
						      
						      EW_MotifToolbarLeaf* entryLeaf = (EW_MotifToolbarLeaf*)entry;
						      entryLeaf->SetWidget(item);
						      XtAddCallback(item, XmNactivateCallback, 
								    EW_MotifToolbarManager::selectEvent_cb, 
								    (XtPointer)this);
						    }
						}
					    }
                                        }
                                    }
                                }
			      menu_index++;
                            }
			}
		    }
		}
	    }
	}
      SetToolbar(EW_STANDARD_BAR, EW_TOOLBAR_MIN);
      SetToolbar(EW_OBJECT_BAR, EW_TOOLBAR_MIN);
    }
}

/// returns the widget associated w/ the bar_id and entry_id. for getting the undo/redo buttons
Widget EW_MotifToolbarManager::GetEntryWidget(EW_ENTRY_ID bar_id, EW_ENTRY_ID entry_id)
{
  EW_BarEntryComposite * bar = FindHolder(bar_id);
  if(bar == NULL){return NULL;}
  
  EW_BarEntry * entry = bar->FindChild(entry_id);
  if(entry  == NULL|| entry->IsComposite()){return NULL;}
  
  EW_MotifToolbarLeaf * moentry = (EW_MotifToolbarLeaf*)entry;
  return moentry->GetWidget();
}

void EW_MotifToolbarManager::FillToolbar(EW_EntryConfig * config, int num_records)
{
  EW_MotifApplication *app = (EW_MotifApplication*)GetApplication();
  if(app == NULL){return;}
  
  Widget mainForm = app->GetMainFormWidget();
  if(mainForm == NULL){return;}
  
  EW_BarEntryFactory * entryFactory = (EW_BarEntryFactory*)GetEntryFactory();
  if(entryFactory == NULL){return;}
  
  if(config == NULL || num_records <= 0)  {return;}
  
  // we only do fill in once
  if(m_toolbar != NULL || m_evm_toolbar != NULL){return;}
  
  // here we create the tool bar itself
  Cardinal ac = 0;
  Arg      args[256];
  ac = 0;
  XtSetArg(args[ac], XmNresizeWidth, True); ac++;
  XtSetArg(args[ac], XmNspacing, 0); ac++;
  XtSetArg(args[ac], XmNmarginHeight, 0); ac++;
  XtSetArg(args[ac], XmNisAligned, False); ac++;
  XtSetArg(args[ac], XmNorientation, XmVERTICAL); ac++;
  XtSetArg(args[ac], XmNmarginWidth, 0); ac++;
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
  XtSetArg(args[ac], XmNleftOffset, 0); ac++;
  XtSetArg(args[ac], XmNrightOffset, 0); ac++;
  XtSetArg(args[ac], XmNtopOffset, 0); ac++;
  XtSetArg(args[ac], XmNwidth, 773); ac++;
  XtSetArg(args[ac], XmNheight, 16); ac++;
  m_toolbar = XmCreateRowColumn(mainForm, (String)"toolbar",  args,  ac);
  // if the toolbar is complete, then go ahead and manage it
  XtManageChild(m_toolbar);
  
  // DON'T MANAGE THE TOOLBAR YET! It's a RowColumn which is squirly w/ the size of things. 
  // before you manage a rowcolumn, get your largest thing in it!
  
  m_evm_toolbar = new evm_toolbar(m_toolbar);
  
  for(int bar = 0; bar < num_records; bar++)
    {
      EW_BarEntry *   holder = entryFactory->CreateBarEntry(this, NULL, &config[bar]);
      if(holder && holder->IsComposite())
        {
	  addHolder((EW_BarEntryComposite*)holder);
        }
    }
}

void EW_MotifToolbarManager::DebugDump()
{
    EW_MotifApplication * app = (EW_MotifApplication*)GetApplication();
    EW_ToolbarManager::DebugDump();
    fprintf( stderr, "EW_MotifToolbarManager::DebugDump\n");
    if(app) app->DebugDump();
}

/***********************************************************************************************
*
*
*                               EW_MotifMenubarManager
*
*
************************************************************************************************/
EW_MotifMenubarManager::EW_MotifMenubarManager(EW_MotifApplication * app, 
                                               EW_MotifMenubarFactory * entryFactory)
: EW_MenubarManager(app, entryFactory), m_menu_bar(NULL)
{
    // DebugDump();
}


void EW_MotifMenubarManager::DebugDump()
{
    EW_MotifApplication * app = (EW_MotifApplication*)GetApplication();
    EW_MenubarManager::DebugDump();
    fprintf( stderr, "EW_MotifMenubarManager::DebugDump\n");
    fprintf( stderr, "m_menu_bar: 0x%0*tX app: 0x%0*tX\n", int(sizeof(uintptr_t)<<1), (uintptr_t)m_menu_bar, int(sizeof(uintptr_t)<<1), (uintptr_t)app); // 32_to_64_porting
    if(app) app->DebugDump();
}

/// This is the static xt callback so turn it into a framework event
void EW_MotifMenubarManager::popupEvent_cb(Widget menuWidget, XtPointer client_data, XtPointer)
{
    EW_MotifMenubarManager * manager = (EW_MotifMenubarManager *)client_data;
    if(manager && menuWidget)
    {
        EW_BarEntry *barEntry = (EW_BarEntry*)manager->getElement(menuWidget);

        EW_Event * event = new EW_Event(EW_Event::EW_MENU_POPUP_ID,EW_BAR_ENTRY, barEntry);

        manager->popUpEvent(event);

        delete event;
        event = NULL;
    }
}


/// This is the static xt callback so turn it into a framework event
void EW_MotifMenubarManager::selectEvent_cb(Widget menuWidget, XtPointer client_data, XtPointer)
{
    EW_MotifMenubarManager * manager = (EW_MotifMenubarManager *)client_data;
    if(manager && menuWidget)
    {
        EW_BarEntry *barEntry = (EW_BarEntry*)manager->getElement(menuWidget);
        if (barEntry)
        {
            int menu_id = barEntry->GetEntryId();
            EW_Event * event = new EW_Event(EW_Event::EW_MENU_SELECT_ID, EW_BAR_ENTRY, (void*)barEntry);
            manager->selectEvent(event);

            delete event;
            event = NULL;
        }
    }
}


/// \todo getElement and setElment aren't in the same class -- ugh FIXME
EW_Element * EW_MotifMenubarManager::getElement(Widget menuWidget)
{
    EW_Element * element = NULL;
    if(menuWidget)
    {
        XtVaGetValues(menuWidget, XmNuserData, &element, NULL);
    }
    return(element);
}

/// returns the widget associated w/ the bar_id and entry_id. for getting the undo/redo buttons
Widget EW_MotifMenubarManager::GetEntryWidget(EW_ENTRY_ID bar_id, EW_ENTRY_ID entry_id)
{
    EW_BarEntryComposite * bar = FindHolder(bar_id);
    if(bar == NULL){return NULL;}

    EW_BarEntry * entry = bar->FindChild(entry_id);
    if(entry == NULL || entry->IsComposite()){return NULL;}

    EW_MotifMenubarLeaf * moentry = (EW_MotifMenubarLeaf*)entry;
    return moentry->GetWidget();
}

void EW_MotifMenubarManager::FillMenubar(EW_EntryConfig * config, int num_records)
{
    EW_MotifApplication *app = (EW_MotifApplication*)GetApplication();
    if(app == NULL){return;}

    Widget mainWindow = app->GetMainWindowWidget();
    if(mainWindow == NULL){return;}

    EW_BarEntryFactory * entryFactory = (EW_BarEntryFactory*)GetEntryFactory();
    if(entryFactory == NULL){return;}

    if(config == NULL || num_records <= 0 || m_menu_bar != NULL)
    {
        return;
    }

    // here we create the menu bar itself
    Cardinal ac = 0;
    Arg      args[256];
    ac = 0;
    XtSetArg(args[ac], XmNwidth, 668); ac++;
    XtSetArg(args[ac], XmNheight, 35); ac++;
    m_menu_bar = XmCreateMenuBar(mainWindow, (String)"menuBar", args,  ac);

    ac = 0;
    XtSetArg(args[ac], XmNmenuBar, m_menu_bar); ac++;
    XtSetValues(mainWindow, args, ac);

    // DON'T MANAGE THE MENUBUR YET! It's a RowColumn which is squirly w/ the size of things. 
    // before you manage a rowcolumn, get your largest thing in it!

    for(int bar = 0; bar < num_records; bar++)
    {
        EW_BarEntry *   holder = entryFactory->CreateBarEntry(this, NULL,  &config[bar]);
        if(holder && holder->IsComposite())
        {
            addHolder((EW_BarEntryComposite*)holder);
        }
    }

    /// by default the EW_HELP_BAR will be made to be the menus help widget
    EW_MotifMenubarComposite * menuHolder = (EW_MotifMenubarComposite*)FindHolder(EW_HELP_BAR);
    if(menuHolder && menuHolder->GetMenuButton())
    {
        ac = 0;
        XtSetArg(args[ac], XmNmenuHelpWidget, menuHolder->GetMenuButton()); ac++;
        XtSetValues(m_menu_bar, args, ac);
    }
    // if the menu is complete, then go ahead and manage it
    XtManageChild(m_menu_bar);
}

/***********************************************************************************************
*
*
*                               EW_MotifMenubarComposite
*
*
************************************************************************************************/
EW_MotifMenubarComposite::EW_MotifMenubarComposite( EW_BarBase * parent,  EW_ENTRY_ID bar_id, EW_EntryConfig * config)
: EW_BarEntryComposite(parent, EW_MENUBAR_FTYPE, bar_id), m_pullDownMenu(NULL), m_menuButton(NULL)
{
    m_config = MakeCopy(config);
    createMotifMenu();
}

EW_MotifMenubarComposite::EW_MotifMenubarComposite( EW_MotifMenubarComposite * parent,  EW_ENTRY_ID bar_id, EW_EntryConfig * config)
: EW_BarEntryComposite(parent, EW_MENUSUB_FTYPE, bar_id), m_pullDownMenu(NULL), m_menuButton(NULL)
{
    m_config = MakeCopy(config);
    createMotifMenu();
}

void EW_MotifMenubarComposite::SetEntry(Boolean setSensitive, Boolean setToggle)
{
    if (m_menuButton) 
    {
        XtSetSensitive(m_menuButton, setSensitive);
        if (GetEntryType() == BAR_ENTRY_TOGGLE)
        {
            XmToggleButtonSetState(m_menuButton, setToggle, False);
        }
    }
}

void EW_MotifMenubarComposite::GetEntry(Boolean *setSensitive, Boolean *setToggle)
{
    if (m_menuButton) 
    {
        *setToggle = IsSet();
        *setSensitive = IsSensitive();
    }
}

Boolean EW_MotifMenubarComposite::IsSensitive()
{
    if(m_menuButton) { return XtIsSensitive(m_menuButton);}
    return False;
}
Boolean EW_MotifMenubarComposite::IsSet()
{
    if (m_menuButton && GetEntryType() == BAR_ENTRY_TOGGLE)
    {
        return XmToggleButtonGetState(m_menuButton);
    }
    return False;
}

EW_MotifMenubarManager *  EW_MotifMenubarComposite::GetMotifMenubarManager()
{
    return(EW_MotifMenubarManager *)GetBarBase(EW_MENUMANAGER_FTYPE);
}

Widget EW_MotifMenubarComposite::getMenuBarWidget()
{
    // if this is a nested menu, then manager will be NULL, what we
    // will want then is the pulldown widget 
    EW_MotifMenubarManager * manager = GetMotifMenubarManager();
    if(manager)
    {
        return(manager->GetMenuBarWidget());
    }
    return(NULL);
}

/**
 * getContainerWidget returns the pulldown widget of this
 * entry's parent or the menu bar widget if the parent is the
 * EW_MenubarManager
 * 
 * @return Widget
 */
Widget EW_MotifMenubarComposite::getContainerWidget()
{
    EW_MotifMenubarComposite * holder = GetMotifHolder();
    if(holder)
    {
        return(holder->GetPullDown());
    }
    return(getMenuBarWidget());
}
/// this isn't really here to be changing the framework element. It is here to
/// allow us to keep the get and set methodology in sync
void EW_MotifMenubarComposite::setElement(Widget menuWidget, EW_Element *element)
{
    if(menuWidget)
    {
        XtVaSetValues(menuWidget, XmNuserData, element, NULL);
    }
}

void  EW_MotifMenubarComposite::createMotifMenu()
{
    Cardinal ac = 0;
    Arg      args[256];
    Boolean  argok = False;
    EW_MotifMenubarManager * manager = GetMotifMenubarManager();
    EW_MotifMenubarComposite * holder = GetMotifHolder();

    ac = 0;
    // this can be a pulldown from the main menu or the menu bar from the
    // menubar manager
    Widget pulldownMenu = getContainerWidget();
    if(m_config && pulldownMenu && m_config->_name)
    {
        // create an observer instance for this bar holder 
        XmString    tmp0;
        if(m_config->_display_string && *(m_config->_display_string))
        {
        tmp0 = (XmString) BX_CONVERT(pulldownMenu, m_config->_display_string,XmRXmString, 0, &argok);
        XtSetArg(args[ac], XmNlabelString, tmp0); if(argok) ac++;
        }
        XtSetArg(args[ac], XmNuserData, NULL); ac++;
        if(m_config->_mneumonic) XtSetArg(args[ac], XmNmnemonic, m_config->_mneumonic);
        ac++;
        XtSetArg(args[ac], XmNwidth, 42); ac++;
        XtSetArg(args[ac], XmNheight, 25); ac++;
        m_menuButton = XmCreateCascadeButton(pulldownMenu, (char*)m_config->_name, args, ac);
        XtManageChild(m_menuButton);
        /*
         * Free any memory allocated for resources.
         */
        XmStringFree((XmString)tmp0);
        ac = 0;
        if(m_config->_entry_type == BAR_ENTRY_TEAR_OFF_CASCADE)
        {
            XtSetArg(args[ac], XmNtearOffModel, XmTEAR_OFF_ENABLED); ac++;
        }
        char * pdmenu_name = new char[strlen(m_config->_name)+100];
        sprintf(pdmenu_name, "%s_menu", m_config->_name);
        m_pullDownMenu = XmCreatePulldownMenu(XtParent(m_menuButton),(char*)pdmenu_name,args, ac);
        delete [] pdmenu_name;
        pdmenu_name = NULL;

        ac = 0;
        XtSetArg(args[ac], XmNsubMenuId, m_pullDownMenu); ac++;
        XtSetValues(m_menuButton, args, ac);

        setElement(m_menuButton, this);
        XtAddCallback(m_menuButton, XmNcascadingCallback, EW_MotifMenubarManager::popupEvent_cb, 
                      (XtPointer)manager);
    }
}

int ToolbarEntryId2Submenu(EW_ENTRY_ID entry_id)
{
	if(entry_id == DISPLAY_MENU_ID)
	{
		return 0;
	}
    return -1;
}

int ToolbarEntryId2Index(EW_ENTRY_ID entry_id)
{
	if(entry_id == EW_STANDARD_BAR)
	{
		return 0;
	}
	else 
	{
		return 1;
	}
}

/***********************************************************************************************
*
*
*                               EW_MotifToolbarLeaf
*
*
************************************************************************************************/

/// takes care of the button and separator
void EW_MotifToolbarLeaf::initButton(int xmType)
{
	EW_MotifToolbarComposite * holder = GetMotifHolder();
	evm_toolbar *tbar = NULL;
	Pixmap pm = None;

	if(holder)
	{
		EW_MotifToolbarManager * manager = holder->GetMotifToolbarManager();
		if (manager) tbar =  manager->GetToolbar();
		if(m_config->_pixmap_data)
		{
			// add it to the cache
			_cache_index = manager->AddPixMap(m_config->_pixmap_data);
			pm = manager->GetPixMap(_cache_index);
		}

        int menu_id = ToolbarEntryId2Submenu(m_config->_container_id);
        if(tbar && menu_id >= 0)
        {
            tbar->add_menu_entry(menu_id,xmType, True, True, -1, pm == None?0:pm, 
                                 (char*)m_config->_display_string );
            return;
        }
	}
	if(tbar)
	{
		int bar_number = ToolbarEntryId2Index(m_config->_container_id);
		tbar->create_toolbar_entry( bar_number, xmType, True, True, -1, 
									pm == None?0:pm, (char*)m_config->_display_string ); 
	}
}

void EW_MotifToolbarLeaf::initText()
{
    EW_MotifToolbarComposite * holder = GetMotifHolder();
    evm_toolbar *tbar = NULL;
    if(holder)
    {
         EW_MotifToolbarManager * manager = holder->GetMotifToolbarManager();
         if (manager) tbar =  manager->GetToolbar();
    }
    if(tbar)
    {
         int bar_number = ToolbarEntryId2Index(m_config->_container_id);
         tbar->create_toolbar_entry( bar_number, XmValTEXTFIELD, True, True, -1,0, 
                                     (char*)m_config->_display_string ); 
    }
}

EW_MotifToolbarLeaf::EW_MotifToolbarLeaf(EW_BarEntryComposite *holder, EW_FRAME_TYPE ftype, EW_EntryConfig *config)
: EW_BarEntryLeaf(holder,ftype, config->_entry_type, config->_entry_id), _widget(NULL), _cache_index(-1)
{
    m_config = MakeCopy(config);	
    switch(m_config->_entry_type)
    {
		case BAR_ENTRY_BUTTON: { initButton(XmPUSHBUTTON);}break;
        case BAR_ENTRY_SEPARATOR: {initButton(XmSEPARATOR);} break;
        case BAR_ENTRY_TEXT: { initText();}break;
        case BAR_ENTRY_LABEL: initButton(XmTITLE); break;
    }
}

EW_MotifToolbarLeaf::~EW_MotifToolbarLeaf()
{
    if(m_config)
    {
        DestroyCopy(m_config);
        m_config = NULL;
    }
}

void EW_MotifToolbarLeaf::SetEntry(const char * valueString)
{
     Widget text = GetWidget();
     if(text && XmIsTextField(text))
     {
         XmTextFieldSetString(text, (char*)valueString?(char*)valueString:(char*)"");
     }
}

/// caller is responsible for calling XtFree on the returned memory
char * EW_MotifToolbarLeaf::GetEntry()
{
    Widget text = GetWidget();
    if(text && XmIsTextField(text))
    {
        return XmTextFieldGetString(text);
    }
    return NULL;
}

/***********************************************************************************************
*
*
*                               EW_MotifToolbarComposite
*
*
************************************************************************************************/

EW_MotifToolbarManager *  EW_MotifToolbarComposite::GetMotifToolbarManager()
{
    return(EW_MotifToolbarManager *)GetBarBase(EW_TOOLBAR_MANAGER_FTYPE);
}
void  EW_MotifToolbarComposite::SetEntry(EW_ENTRY_ID entry_id)
{
    int index = FindChildIndex(entry_id);
    if(index >= 0)
    {
        Widget omb = GetWidget();
        if(omb)
        {
            EVM_set_option(omb, index);
        }
    }
}

/// create a menu and attach it to the menu bar
EW_MotifToolbarComposite::EW_MotifToolbarComposite( EW_BarBase * parent,  EW_ENTRY_ID bar_id, 
													EW_EntryConfig * config )
: EW_BarEntryComposite(parent, EW_TOOLBAR_FTYPE, bar_id)
{
    m_config = MakeCopy(config);

	EW_MotifToolbarManager * manager = (EW_MotifToolbarManager*)parent;
	evm_toolbar *tbar =  manager->GetToolbar();

	    // create our standard toolbar.
	int bar_number = ToolbarEntryId2Index(m_config->_entry_id);
    tbar->create_toolbar (bar_number, (char*)m_config->_display_string, (XtCallbackProc)NULL );
}

/// create a menu and attach it to the provided composite
EW_MotifToolbarComposite::EW_MotifToolbarComposite( EW_MotifToolbarComposite * holder,  
													EW_ENTRY_ID bar_id, EW_EntryConfig * config)
: EW_BarEntryComposite(holder, EW_TOOLBARSUB_FTYPE, bar_id)
{
    m_config = MakeCopy(config);

	EW_MotifToolbarManager * manager = (EW_MotifToolbarManager*)holder->GetMotifToolbarManager();
	evm_toolbar *tbar =  manager->GetToolbar();

    int menu_id = ToolbarEntryId2Submenu(m_config->_entry_id);
    int bar_index = ToolbarEntryId2Index(bar_id);
    if(tbar && menu_id >= 0)
    {
        // create the entry firs
        tbar->create_toolbar_entry( bar_index, XmValOPTIONMENU, True, True, menu_id, 0,
                              (char*)(char*)m_config->_display_string); 

        // create our option menu for the display setting
        tbar->add_menu( menu_id, (char*)m_config->_display_string, NULL); 
    }
}



/***********************************************************************************************
*
*
*                               EW_MotifToolbarFactory
*
*
************************************************************************************************/

/**
*   \todo EW_MotifToolbarFactory::CreateBarEntry should check
*    that the entry isn't already inserted. If it is, then it
*    should increment it's usage count.
*/
EW_BarEntry * EW_MotifToolbarFactory::createBarEntry(EW_ToolbarManager * toolbarManager, EW_BarEntryComposite *composite, 
                                                     EW_EntryConfig * config)
{

    if(config && toolbarManager && config->_entry_type == BAR_ENTRY_CASCADE )
    {
        if(composite && composite->GetEntryId() == config->_container_id)
        {
            return(new EW_MotifToolbarComposite((EW_MotifToolbarComposite*)composite, config->_entry_id, config));
        }
        return(new EW_MotifToolbarComposite(toolbarManager, config->_entry_id, config));
    }
    else if(config)
    {
        return(new  EW_MotifToolbarLeaf(composite,EW_Element::EW_TOOLBARENTRY_FTYPE, config)); 
    }
    return(NULL);
}

EW_BarEntry * EW_MotifToolbarFactory::CreateBarEntry( EW_BarBase * toolManager, EW_BarEntryComposite *composite, 
                                                      EW_EntryConfig * config)
{
	return createBarEntry( (EW_ToolbarManager *)toolManager, composite, config);
}

/***********************************************************************************************
*
*
*                               EW_MotifMenubarFactory
*
*
************************************************************************************************/

/**
*   \todo EW_MotifMenubarFactory::CreateBarEntry should check
*    that the entry isn't already inserted. If it is, then it
*    should increment it's usage count.
*/
EW_BarEntry * EW_MotifMenubarFactory::createBarEntry( EW_MenubarManager * menuManager, EW_BarEntryComposite *composite, 
                                                     EW_EntryConfig * config)
{
    if(config && menuManager && 
       (config->_entry_type == BAR_ENTRY_CASCADE || config->_entry_type == BAR_ENTRY_TEAR_OFF_CASCADE))
    {
        if(composite && composite->GetEntryId() == config->_container_id)
        {
            return(new EW_MotifMenubarComposite((EW_MotifMenubarComposite*)composite, config->_entry_id, config));
        }
        return(new EW_MotifMenubarComposite(menuManager, config->_entry_id, config));
    }
    else if(config)
    {
        return(new  EW_MotifMenubarLeaf(composite,EW_Element::EW_MENUENTRY_FTYPE, config)); 
    }
    return(NULL);
}

EW_BarEntry * EW_MotifMenubarFactory::CreateBarEntry( EW_BarBase * menuManager, EW_BarEntryComposite *composite, 
                                                      EW_EntryConfig * config)
{
	return createBarEntry( (EW_MenubarManager *) menuManager, composite, config);
}
	 
/***********************************************************************************************
*
*
*                               EW_MotifMenubarLeaf
*
*
************************************************************************************************/

void EW_MotifMenubarLeaf::makeButton()
{
    Cardinal ac = 0;
    Arg      args[256];

    XmString    tmp0 = NULL;
    XmString    tmp1 = NULL;
    Boolean  argok = False;

    EW_MotifMenubarComposite * holder = GetMotifHolder();

    if(holder && holder->GetPullDown())
    {
        Widget pulldownMenu = holder->GetPullDown();
        ac = 0;

        if(m_config->_acceleratorText && *(m_config->_acceleratorText))
        {
            tmp0 = (XmString) BX_CONVERT(pulldownMenu, m_config->_acceleratorText, 
                                         XmRXmString, 0, &argok);
            XtSetArg(args[ac], XmNacceleratorText, tmp0); if(argok) ac++;
        }
        if(m_config->_accelerator && *(m_config->_accelerator))
        {
            XtSetArg(args[ac], XmNaccelerator, (char*)m_config->_accelerator); ac++;
        }
        if(m_config->_mneumonic)
        {
            XtSetArg(args[ac], XmNmnemonic, m_config->_mneumonic); ac++;
        }
        if(m_config->_name && *(m_config->_name))
        { 
            if (m_config->_display_string && *(m_config->_display_string))
            {
                tmp1 = (XmString) BX_CONVERT(pulldownMenu, m_config->_display_string, XmRXmString, 0, &argok);
                XtSetArg(args[ac], XmNlabelString, tmp1); if(argok) ac++;
            }
            XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
            _widget = XmCreatePushButton(pulldownMenu,  (char*)m_config->_name, args, ac);
        }
        if(_widget) XtManageChild(_widget);

        /*
         * Free any memory allocated for resources.
         */
        if(tmp0) XmStringFree((XmString)tmp0);
        if(tmp1) XmStringFree((XmString)tmp1);

        EW_MotifMenubarManager * manager = holder->GetMotifMenubarManager();
        setElement(_widget, this);
        XtAddCallback(_widget, XmNactivateCallback, EW_MotifMenubarManager::selectEvent_cb, 
                      (XtPointer)manager);

    }
}

void EW_MotifMenubarLeaf::makeToggle()
{
    Cardinal ac = 0;
    Arg      args[256];

    XmString    tmp0 = NULL;
    XmString    tmp1 = NULL;
    Boolean  argok = False;

    EW_MotifMenubarComposite * holder = GetMotifHolder();

    if(holder && holder->GetPullDown())
    {
        Widget pulldownMenu = holder->GetPullDown();
        ac = 0;

        if(m_config->_acceleratorText && *(m_config->_acceleratorText))
        {
            tmp0 = (XmString) BX_CONVERT(pulldownMenu, m_config->_acceleratorText, 
                                         XmRXmString, 0, &argok);
            XtSetArg(args[ac], XmNacceleratorText, tmp0); if(argok) ac++;
        }
        if(m_config->_accelerator && *(m_config->_accelerator))
        {
            XtSetArg(args[ac], XmNaccelerator, (char*)m_config->_accelerator); ac++;
        }
        if(m_config->_mneumonic)
        {
            XtSetArg(args[ac], XmNmnemonic, m_config->_mneumonic); ac++;
        }
        if(m_config->_name && *(m_config->_name))
        {
            if( m_config->_display_string && *(m_config->_display_string))
            {
                tmp1 = (XmString) BX_CONVERT(pulldownMenu, m_config->_display_string, XmRXmString, 0, &argok);
            }
            XtSetArg(args[ac], XmNlabelString, tmp1); if(argok) ac++;
            XtSetArg(args[ac], XmNrecomputeSize, False); ac++;
            XtSetArg(args[ac], XmNindicatorSize, 15); ac++;
            XtSetArg(args[ac], XmNvisibleWhenOff, True); ac++;

            _widget = XmCreateToggleButton(pulldownMenu,  (char*)m_config->_name, args, ac);
        }
        if(_widget) XtManageChild(_widget);

        /*
         * Free any memory allocated for resources.
         */
        if(tmp0) XmStringFree((XmString)tmp0);
        if(tmp1) XmStringFree((XmString)tmp1);

        EW_MotifMenubarManager * manager = holder->GetMotifMenubarManager();
        setElement(_widget, this);
        XtAddCallback(_widget, XmNvalueChangedCallback, EW_MotifMenubarManager::selectEvent_cb, 
                      (XtPointer)manager);
    }
}

void EW_MotifMenubarLeaf::makeSeparator()
{
    Cardinal ac = 0;
    Arg      args[256];

    EW_MotifMenubarComposite * holder = GetMotifHolder();

    if(holder && holder->GetPullDown())
    {
        Widget pulldownMenu = holder->GetPullDown();

        if(m_config->_name && *(m_config->_name))
        {
            ac = 0;
            _widget = XmCreateSeparator(pulldownMenu,(char*)m_config->_name, args, ac);
        }
        if(_widget) XtManageChild(_widget);
        setElement(_widget, this);
    }
}


/// this isn't really here to be changing the framework element. It is here to
/// allow us to keep the get and set methodology in sync
void EW_MotifMenubarLeaf::setElement(Widget menuWidget, EW_Element *element)
{
    if(menuWidget)
    {
        XtVaSetValues(menuWidget, XmNuserData, element, NULL);
    }
}

void EW_MotifMenubarLeaf::SetEntry(Boolean setSensitive, Boolean setToggle)
{
    if (_widget) 
    {
        TR_DEBUG2(SPEC_TOOL,BIT_15 ,0, "EW_MotifMenubarLeaf::SetEntry %s to %s\n",
                  EV_NS(XtName(_widget)), setSensitive?"True":"False");
       // fprintf(stderr, "EW_MotifMenubarLeaf::SetEntry %s to %s\n",
       //         EV_NS(XtName(_widget)), setSensitive?"True":"False");

        XtSetSensitive(_widget, setSensitive);
        if (GetEntryType() == BAR_ENTRY_TOGGLE)
        {
            XmToggleButtonSetState(_widget,setToggle, False);
        }
    }
}
void EW_MotifMenubarLeaf::GetEntry(Boolean *setSensitive, Boolean *setToggle)
{
    if (_widget) 
    {
        *setToggle = IsSet();
        *setSensitive = IsSensitive();
    }
}
Boolean EW_MotifMenubarLeaf::IsSensitive()
{
    if(_widget) { return XtIsSensitive(_widget);}
    return False;
}
Boolean EW_MotifMenubarLeaf::IsSet()
{
    if (_widget && GetEntryType() == BAR_ENTRY_TOGGLE)
    {
        return XmToggleButtonGetState(_widget);
    }
    return False;
}


EW_MotifMenubarLeaf::EW_MotifMenubarLeaf(EW_BarEntryComposite *holder, EW_FRAME_TYPE ftype, EW_EntryConfig *config)
  : EW_BarEntryLeaf(holder,ftype, config->_entry_type, config->_entry_id), _widget(NULL)
{
  m_config = MakeCopy(config);
  switch(m_config->_entry_type)
    {
    case BAR_ENTRY_LABEL:
      break;
    case BAR_ENTRY_SEPARATOR:
      {
	makeSeparator();
      }
      break;
    case BAR_ENTRY_BUTTON:
      {
	makeButton();
      }
      break;
    case BAR_ENTRY_TOGGLE:
      {
	makeToggle();
      }
      break;
    }
}

EW_MotifMenubarLeaf::~EW_MotifMenubarLeaf()
{
  if(m_config)
    {
      DestroyCopy(m_config);
      m_config = NULL;
    }
}


/***********************************************************************************************
*
*
*                               EW_MotifStatusbarManager
*
*
************************************************************************************************/


EW_MotifStatusbarManager::EW_MotifStatusbarManager(EW_MotifApplication * app)
: EW_StatusbarManager(app), m_idashboard(NULL)
{
    Widget main_window = app->GetMainWindowWidget();
    if(main_window)
    {
        m_idashboard = new evm_dashboard( main_window, "ltx.bm" ); // 86643
        m_idashboard->SetWatermarkFile(app->GetWatermarkFile());

        XtVaSetValues( main_window, XmNmessageWindow, 
                       m_idashboard->GetWidget(EMV_D_CONTAINER),NULL);
    }
}

EW_MotifStatusbarManager::~EW_MotifStatusbarManager()
{
    if(m_idashboard)
    {
        delete m_idashboard;
        m_idashboard = NULL;
    }
}

void EW_MotifStatusbarManager::AlertStatus (const char* string )
{
    if(m_idashboard == NULL){return;}
    m_idashboard->SetAlertMessage ( string );   
}

void EW_MotifStatusbarManager::UpdateStatus( const char *string )
{
    if(m_idashboard == NULL){return;}
    int enqueue = ( string == NULL || *string == '\0')? 0:1; 
    m_idashboard->SetMessage( string, enqueue );   
}

void EW_MotifStatusbarManager::ShowStatus(Boolean viewIt)
{
    if(m_idashboard == NULL){return;}

    if ( viewIt ) {
        XtManageChild( m_idashboard->GetWidget(EMV_D_CONTAINER) );
    }
    else {
        XtUnmanageChild( m_idashboard->GetWidget(EMV_D_CONTAINER) );
    }
}


/***********************************************************************************************
*
*
*                               EW_MotifForumlabarManager
*
*
************************************************************************************************/

EW_MotifForumlabarManager::EW_MotifForumlabarManager(EW_MotifApplication * app)
  : EW_FormulabarManager(app), _commandText(NULL)
{
  Widget mainForm = app->GetMainFormWidget();
  if(mainForm)
    {
      Cardinal ac = 0;
      Arg      args[256];
      
      ac = 0;
      XtSetArg(args[ac], XmNcursorPositionVisible, True); ac++;
      XtSetArg(args[ac], XmNcolumns, 78); ac++;
      XtSetArg(args[ac], XmNmarginHeight, 2); ac++;
      XtSetArg(args[ac], XmNeditable, True); ac++;
      XtSetArg(args[ac], XmNx, 0); ac++;
      XtSetArg(args[ac], XmNy, 16); ac++;
      XtSetArg(args[ac], XmNheight, 28); ac++;
      
      // start w/ these attachments we'll fix up the top attachment later
      XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM); ac++;
      XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM); ac++;
      XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM); ac++;
      XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_NONE); ac++;
      XtSetArg(args[ac], XmNbottomOffset, 0); ac++;
      XtSetArg(args[ac], XmNleftOffset, 0); ac++;
      XtSetArg(args[ac], XmNrightOffset, 50); ac++;
      XtSetArg(args[ac], XmNtopOffset, 0); ac++;
      
      _commandText = XmCreateText(mainForm,(String)"commandText",args, ac);
      
      XtManageChild(_commandText); 
      //   XtAddCallback(_commandText, XmNvalueChangedCallback, commandTextField_cb, (XtPointer)app);
      //    XtAddCallback(_commandText, XmNactivateCallback, commandTextField_cb, (XtPointer)app);
    }
}

EW_MotifForumlabarManager::~EW_MotifForumlabarManager()
{
    if(_commandText)
    {
        XtUnrealizeWidget(_commandText);
    }
}

Boolean EW_MotifForumlabarManager::IsVisible()
{
    if(_commandText == NULL) {return False;}
    return XtIsManaged(_commandText);
}

EW_MotifEditor::EW_MotifEditor( EW_LayoutManager* lo, const char ** icon_data_ptr,  EW_Context *cxt, EW_TYPE etype)
:EW_Editor( lo, icon_data_ptr,cxt, etype), _titleBarWid(NULL), _editorWid(NULL), m_armed(False), m_has_close(False)
{
}

EW_MotifEditor::~EW_MotifEditor()
{
    EW_MotifLayout *molo = (EW_MotifLayout *)GetLayoutManager();
    if(molo && _titleBarWid)
    {
        molo->RemoveTitleBarEvents(_titleBarWid);
    }
}

void EW_MotifEditor::GetCloseArea(int& from_x, int& from_y, int & to_x, int & to_y)
{
    if ( _titleBarWid == (Widget)NULL ) return;
    if ( !XtIsRealized(_titleBarWid) )  return; 

    Dimension width=0, height=0, stk = 0;

    // get the values from the titleBar
    XtVaGetValues ( _titleBarWid,  /* collect widget values to use */
                   XmNwidth, &width, 
                   XmNheight, &height,
                   XmNshadowThickness, &stk, // XmStringDraw don't work right w/o this
                   NULL );
    // for XDrawString, the x and y are the origins which is essentiallay at the
    // cross point of the "X"
    from_x = width-20;
    from_y = height-18;

    to_x = width-4;
    to_y = height-2;
}

/* the function that implements the drawing display in the DrawnButton. */
void EW_MotifEditor::DrawTitleBar()
{
   if ( _titleBarWid == (Widget)NULL) return;
   if ( !XtIsRealized(_titleBarWid) || !HasTitle())  return; 

   Display *dpy = XtDisplay(_titleBarWid);
   if ( dpy == ( Display*)NULL ) return;
   Window wid = XtWindow(_titleBarWid);
   if ( wid == 0 ) return;

   GC gcnorm = 0;
   XGCValues gcv; 
   gcv.function = GXcopy; 
   gcnorm = XCreateGC(dpy, wid, GCFunction, &gcv );
   XmFontList fontlist = NULL; /* do not free */ 
   Dimension width=0, height=0, stk = 0;
   Pixel fg = 0, bg = 0,topShadow = 0, bottomShadow =0;

   // get the values from the titleBar
   XtVaGetValues ( _titleBarWid,  /* collect widget values to use */
                  XmNwidth, &width, 
                  XmNheight, &height,
                  XmNshadowThickness, &stk, // XmStringDraw don't work right w/o this
                  XmNforeground, &fg,
                  XmNbackground, &bg,
                  XmNtopShadowColor, &topShadow,
                  XmNbottomShadowColor, &bottomShadow,
                  XmNfontList, &fontlist,
                  NULL );
   XSetForeground (dpy, gcnorm, bg ); /* clear area because of xor text */

   XmString xstr = XmStringCreateSimple( (char*)(GetTitleString()?GetTitleString():"") ); /* make xmstring */
   XSetForeground (dpy, gcnorm, fg );
   XmStringDraw ( dpy, wid, fontlist, xstr, gcnorm,  /* draw xmstring */
                 stk+3, ((height - 21)/2) + stk+ 2, /* assumes normal geometry fonts */
                 width -16 - 2*stk,
                 XmALIGNMENT_BEGINNING,
                 XmSTRING_DIRECTION_L_TO_R,
                 NULL );
   XmStringFree(xstr);        /* clean up */
   if (HasCloseService() ) //  closer area width-16
   {
       int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;
       GetCloseArea(from_x,  from_y,  to_x, to_y);

       // for XDrawString, the x and y are the origins which is essentiallay at the
       // cross point of the "X"
       XDrawString(dpy,wid,gcnorm, to_x-12, (to_y -1 - 2*stk), "X", strlen("X") );
       XDrawString(dpy,wid,gcnorm, to_x-13, (to_y -1 - 2*stk), "X", strlen("X") );

       XSetLineAttributes ( dpy, gcnorm, 2, LineSolid, CapProjecting, JoinMiter );

       Pixel upper = fg;
       Pixel lower = bg;
       if(IsArmed())
       {
          // fprintf(stderr, "is armed\n");
           TR_DEBUG0 ( SPEC_TOOL, BIT_6, 0,"is armed");
           lower = bottomShadow;
           upper = topShadow;
       }
       else
       {
          // fprintf(stderr, "not armed\n");
           TR_DEBUG0 ( SPEC_TOOL, BIT_6, 0,"not armed");
           upper = bg;
       }
       XSetForeground (dpy, gcnorm, upper );
       XDrawLine ( dpy,wid,gcnorm, from_x, from_y, from_x+16, from_y); // top
       XDrawLine ( dpy,wid,gcnorm, from_x, from_y, from_x, to_y-2); // left

       XSetForeground (dpy, gcnorm, lower );
       XDrawLine ( dpy,wid,gcnorm, from_x, to_y-2, from_x+16, to_y-2); // bottom
       XDrawLine ( dpy,wid,gcnorm, from_x+16, from_y, from_x+16, to_y-2);   // right
   } 

    XFreeGC( dpy, gcnorm);
    XmUpdateDisplay( _titleBarWid );
}

Boolean EW_MotifEditor::CheckArmChange(int x, int y)
{
    int  from_x = 0,  from_y = 0,  to_x = 0, to_y=0;

    GetCloseArea(from_x,  from_y,  to_x, to_y);

    // if we were armed and are no longer in this area, then clearArmed and
    // return True.
    if (IsArmed() && !is_inside(from_x, from_y, to_x, to_y, x, y))
    {
        //fprintf( stderr, "CheckArmChange(was True is False);\n");
     //   TR_DEBUG0 ( SPEC_TOOL, BIT_6, 0,"CheckArmChange(was True is False)");
        SetArmed(False);
        return True;
    }
    // 
    // if we were not armed and now we are in the area, then setArmed and 
    // return True
    if(!IsArmed() && is_inside(from_x, from_y, to_x, to_y, x, y))
    {
        //fprintf( stderr, "CheckArmChange(was False is True);\n");
    //    TR_DEBUG0 ( SPEC_TOOL, BIT_6, 0,"CheckArmChange(was False is True)");
        SetArmed(True);
        return True;
    }
    // otherwise we didn't change armed state so return False
 //   fprintf( stderr, "No Change in CheckArmChange(%d, %d) %s;\n", x, y,
  //           IsArmed()?"Is Armed":"Not Armed");
   // TR_DEBUG3 ( SPEC_TOOL, BIT_6, 0,"No Change in CheckArmChange(%d, %d) %s",
    //            x, y, IsArmed()?"Is Armed":"Not Armed");
    return False;
}
