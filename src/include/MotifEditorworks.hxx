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

#ifndef MOTIF_EDITOR_WORKS_HXX
#define MOTIF_EDITOR_WORKS_HXX
#ifndef EDITOR_WORKS_HXX
#endif
#ifndef EVM_TAB_MANAGER_HXX
#include <evm_tab_manager.hxx>
#endif
#include <evm_toolbar.hxx>
#include <evm_dashboard.hxx>

#ifndef DO_SAUILIB
#else
#endif


class EW_MotifMenubarFactory;
class EW_MotifBarEntryFactory;
class EW_MotifMenubarManager;
class EW_MotifMenubarComposite;
class EW_MotifToolbarFactory;
class EW_MotifToolbarComposite;
class EW_MotifToolbarManager;
class EW_MotifLayout;
class EW_TileZone;

/** types of tiles to use */
enum EW_TILE_TYPE
{
    EWTILE_SINGLE,
    EWTILE_TABTOP,
    EWTILE_TABBOTTOM,
    EWTILELAST
};


/** TileZone anchor locations */
enum EW_ANCHOR
{
  EW_ANCHOR_NW,
  EW_ANCHOR_NE,
  EW_ANCHOR_SE,
  EW_ANCHOR_SW,
  EW_ANCHOR_NONE
};

extern const char* comment_xpm[]; 
extern const char * copy_xpm[]; 
extern const char * cut_xpm[]; 
extern const char * find_xpm[]; 
extern const char * func_xpm[]; 
extern const char * open_xpm[]; 
extern const char * paste_xpm[]; 
extern const char * printer_xpm[]; 
extern const char * redo_xpm[]; 
extern const char * ev_savegeo_xpm[]; 
extern const char* ufunc_xpm[];
extern const char * undo_xpm[];
extern const char * zoomin_xpm[];
extern const char * zoomout_xpm[];
extern const char * blankdoc_xpm[];
extern const char * display_menu_strings[];

//#define DEFAULT_PERCENT 15  //default size, around 100/7
#define TITLE_BAR_HEIGHT 22  
#define DEFAULT_PIXEL 150  //default size

/**
 * Defines the Motif version of the editor. It contains the
 * information necessary to deal with a Motif editor
 */
class EW_MotifEditor : public EW_Editor
{
    protected:
        /**
         * Top most widget in the editor
         */
        Widget  _editorWid;     // EW_Editor may not own it
        Widget  _titleBarWid; 
        Boolean m_armed;
        Boolean m_has_close;

    public:
        /**
         * Creates the editor
         * 
         * @param parent - which holds the editor
         * @param icon_data_ptr - xpm icon data pointer
         * @param cxt - context containing what editor type, envision
         *            context, and session data context
         * @param etype - what editor type
         */
        EW_MotifEditor( EW_LayoutManager* parent, const char ** icon_data_ptr,  EW_Context *cxt,
                        EW_TYPE etype = EW_BLANK_EDITOR);
        virtual ~EW_MotifEditor();
    
        /**
         * Pointer to the editor components
         */
        virtual Widget GetWidget() { return _editorWid;}
        virtual Widget GetTitleBWidget() { return _titleBarWid;}

        virtual void GetCloseArea(int& from_x, int& from_y, int & to_x, int & to_y);
        virtual void DrawTitleBar();
        virtual Boolean CheckArmChange(int x, int y);

        // UI handling for the Close box
        virtual Boolean IsArmed() {return m_armed;}
        virtual void SetArmed(Boolean value) {m_armed = value;}

        virtual Boolean HasCloseService(){return m_has_close;}
        virtual void SetCloseService(Boolean value){ m_has_close = value;}
};




/** EW_Tile is the object that defines an area used by 
    an Editor on the screen
    Note in this iteration, the EW_Editor holds the base Widget.
 */
class EW_Tile : public EW_Element
{
 protected :
  EW_TILE_TYPE type;  // what type tile it is
  EW_MotifEditor *editor;  // pointer to the editor
  int size_pixel;   // geometry width ( or height depending on axis)
  int size_best; // bested size, if user changes it
  EW_MotifLayout * _layoutManager;

 public :
  EW_Tile( EW_MotifLayout * layout, EW_TileZone *, EW_MotifEditor *);
  virtual ~EW_Tile();
  virtual void SetType (EW_TILE_TYPE );
  virtual EW_TILE_TYPE GetType();
  virtual void Reparent( EW_Element* ); // not allowed!
  virtual void SetEditor ( EW_MotifEditor* );
  virtual EW_MotifEditor *GetEditor();
  virtual void UnEditor();
  virtual void DebugDump();
  virtual void SetSize ( int ); // geolocationing
  virtual int GetSize();
  virtual void SetBest ( int ); // geolocationing
  virtual int GetBest();
  virtual void SetTitleString( const char* );

  virtual void MapTile ( int x1, int y1, int x2, int y2 ); // fix tile positions in percentages

  virtual EW_MotifLayout * GetLayoutManager() {return _layoutManager;}
};




/** EW_TabTile is an abstract class that incorporates a tab
 *  manager functionality to hold Editors on the screen
 * 
 *  It is highly abstract b/c it is exposing the operations on
 *  the tab manager
 */ 
class EW_TabTile : public EW_Tile
{
 protected :
     evm_tab_manager *tman;
     evm_multimenu * m_popup_menu;

     void postTabMenu(XEvent * xevent);
 
 public :
  EW_TabTile(EW_MotifLayout * layout, EW_TileZone * );
  virtual ~EW_TabTile();

  virtual int NumTabs();  
  virtual void SetTabEditor (int, EW_MotifEditor* );
  virtual void DeleteTabEditor (int );
  virtual EW_MotifEditor *GetEditor();
  virtual EW_MotifEditor *GetTabEditor(int);
  virtual int GetTabSelected();
  virtual void SetTabSelect(int page);

  virtual void UnTabEditor(int);
  virtual Widget TabParent();
  virtual Widget GetTabDrawingWidget();
  virtual void ReloadTabContext(int page);
  
  virtual void MapTile ( int x1, int y1, int x2, int y2 ); // fix tile positions in percentages

  virtual evm_tab_manager* GetTabManager() {return tman;}

  /// catch the pop-up menu selection and pass it on to the manager
  static void doTabMenu(Widget w, XtPointer client_data, XtPointer);


  static void delete_tab_cb(Widget widget, XtPointer client_data, XtPointer call_data);

    // so we know what the new page is
  static void select_tab_cb(Widget widget, XtPointer client_data, XtPointer call_data);

    // so we know when a tab menu is requested
  static void menu_tab_cb(Widget widget, XtPointer client_data, XtPointer call_data);

    // so we know when a double click occurs
  static void dclick_tab_cb(Widget widget, XtPointer client_data, XtPointer call_data);
};





/** EW_TileZone is a collection of tiles that have control
    screen organization and behavior. this class does not
    do widget stuff, just geometry stuff */
class EW_TileZone : public EW_Element
{
 protected :
  EW_AXIS orientation;  // which way it is going
  EW_ANCHOR anchor_min; // is it anchored
  EW_ANCHOR anchor_max; // is it anchored
  int enable_resize;       // enable inner side resizer;
  int enable_tile_resize;  // enable between editer resizers
  int inout_number;  // hack to establish an order for an axis 
  int size_pixel;   // geometry width ( or height depending on axis)
  int size_best; // size if user changes it
  PointerKeeper <EW_Tile> tiles;  // vector of tiles in the zone.
  XRectangle sizer; ///< embedded resize handle area

  EW_MotifLayout * _layoutManager;

 public:
  EW_TileZone( EW_MotifLayout * layout, EW_Element *parent, EW_AXIS orient );
  virtual ~EW_TileZone();
  virtual int GetNum(); // number of tiles total
  virtual int GetTileTabs(int); // returns num tabs in a tile
  virtual void InsertTile ( int at, EW_Tile* ); // inserts a tile into the TZ
  virtual void InsertEditor ( int at, EW_MotifEditor* ); // inserts a tile into the TZ
  virtual void InsertEditorTab ( int at, int tab,  EW_MotifEditor* ); // inserts a tile into the TZ
  virtual EW_Tile *GetTile( int ); // returns a tile from the TZ
  virtual EW_MotifEditor *GetEditor( int ); // returns a tile from the TZ
  virtual EW_MotifEditor *GetEditorTab( int, int ); // returns a tile from the TZ
  virtual int GetTabSelected(int tnum); // returns the selected tab from the TZ
  virtual void SetTabSelect(int tnum, int page); // selects the tab in the TZ

  virtual void DeleteTile ( int ); // deletes a tile, slot into the TZ
  virtual void DeleteTab ( int, int ); // deletes a tile, slot into the TZ
  virtual EW_AXIS GetAxis(); // returns TZ axis direction
  virtual int GetResize(); // returns if TZ should have resizes
  virtual int GetTileResize(); // returns if TZ tiles have resizers
  virtual void SetInout ( int ); // hack axis ordering
  virtual int GetInout();
  virtual void FixSize ( int ); // layouting, may push user value
  virtual void SetSize ( int ); // geolocationing
  virtual int GetSize();
  virtual void SetBest (int); // geolocationing
  virtual int GetBest();
  virtual void DebugDump();

  virtual void MapZones ( int x1, int y1, int x2, int y2 );  // fix tile positions in percentages
  virtual int GetTilesSize(); // cumulative size of tiles

  virtual EW_MotifLayout * GetLayoutManager() {return _layoutManager;}

  virtual XRectangle get_window() { return sizer; }
  virtual int is_window( XRectangle ww );
};

const int EW_TAB_MENU=0;

/**
 * EW_MotifLayout realizes teh EW_LayoutManager. In addition, it
 * connects the framework to Motif
 */
class EW_MotifLayout : public EW_LayoutManager
{
    protected:
      Widget LayoutForm; // the form that is the layout manager
      PointerKeeper <EW_TileZone> tilezones; // vector of tilezones.
      EW_AXIS NWvertex;
      EW_AXIS SWvertex;
      EW_AXIS SEvertex;
      EW_AXIS NEvertex;
      int tz_mover; // for resizing
      Cursor RCursor, CCursor; // prealloced cursors
      Pixmap grippm; // pixmap for the resizer grips
      EW_AXIS nowCursor;

      virtual EW_Tile* GetZoneTile ( EW_AXIS, int, int ); // returns tile for axis's TZ's tile
      virtual EW_TileZone* GetZone ( EW_AXIS, int ); // returns TZ for axis's TZ
      virtual void InsertZone ( EW_AXIS, int, EW_TileZone* );
      virtual void DeleteZone ( EW_AXIS, int );
       // this is here for the debug dump
      virtual EW_TileZone* getZone ( int ); // returns TZ for any axis
      virtual int GetZoneBest( EW_AXIS, int index = -1 ); // returns the cumulative best size of TZs on an axis
      virtual void FixAxis ( EW_AXIS, int, int ); // layout   

    public:
        /// construct a motif ew layout manager
        EW_MotifLayout(EW_Element *parent, Widget Pwidget);
        ~EW_MotifLayout();  

        /// get the layout form widget that we created and stored in
        /// the constructor
        virtual Widget GetLayoutWidget();
        virtual void CheckConstraints();
        virtual int GetNum(); // number of TZs total
        virtual int GetNumZones( EW_AXIS ); //returns the number of TZ on an axis
        virtual int GetNumZoneTiles( EW_AXIS, int ); //returns the number of tiles in a specific TZ
        virtual int GetNumZoneTilePages( EW_AXIS, int, int ); //returns the number of tabs in a specific TZ's tile
        virtual EW_MotifEditor* GetZoneEditor ( EW_AXIS, int, int ); // returns editor for axis's TZ's tile tab
        virtual EW_MotifEditor* GetZoneTabEditor ( EW_AXIS, int, int,int ); // returns edito for axis's TZ's tile tab
        virtual int GetZoneTabSelected( EW_AXIS, int, int ); // returns the number of the axis's TZ's tile tab, -1 if error
        virtual EW_Context* GetZoneContext ( EW_AXIS, int, int ); // returns editor for axis's TZ's tile tab
        virtual EW_Context* GetZoneTabContext ( EW_AXIS, int, int,int ); // returns edito for axis's TZ's tile tab

        /// selects the TZ's tab page
        virtual void SetZoneTabSelect(EW_AXIS, int, int, int);

        virtual void DeleteEditor ( EW_AXIS, int, int );
        virtual void DeleteEditorTab ( EW_AXIS, int, int, int );
        virtual void DebugDump();

        virtual void SetAnchor(int,EW_AXIS); // sets TZ vertex anchor 
        virtual EW_AXIS GetAnchor(int); // returns TZ vertex anchor 
        virtual int GetZoneSize( EW_AXIS ); // returns the cumulative size of TZs on an axis


        // titlebar support
        static void TitleBarEvents( Widget widget, XtPointer client, XtPointer data );

        /// creates the title bar on the behalf of the editor and attaches an event handler on it
        /// the event handler uses the editor to do the drawing and checking, but the layout manager
        /// will need to do the closing if the editor was closed
        Widget MakeTitleBar(Widget editorWid, const char * widName, EW_MotifEditor * moed);

        /// remove the event handler
        void RemoveTitleBarEvents(Widget titlebar);

        /// gets the titleBar widget's userdata and casts it to EW_MotifEditor
        /// Returns NULL if error
        EW_MotifEditor *GetTitleBarEditor(Widget titleBar);


        /// these methods return false on failure

        /// insert the context into an appropriate editor using the application's
        /// editor factory. The function uses GetLayoutWidget to pass the motif
        /// widget parent to the builder 
        virtual int InsertContext(EW_AXIS, int, int, EW_Context *);

        /// set the context of the editor to what is passed in and then re-read everything.
        /// re-read the contained hookup for updating the title bars
        virtual int ReloadContext(EW_AXIS, int, int);

        /// insert the context into an appropriate editor using the application's
         /// editor factory. The function uses tab_tile->TabParent to pass the motif
         /// widget parent to the builder 
        virtual int InsertTabContext(EW_AXIS, int, int, int, EW_Context *);

        /// The function gets the number of pages currently in the
        /// tile's tab manager and uses that to a call to InsertTabContext.
        virtual int AppendTabContext(EW_AXIS, int, int, EW_Context *);

        /// re-read the contained hookup for updating the tabs... and title bars
        virtual int ReloadTabContext(EW_AXIS, int, int, int );


  static void lm_event_handler ( Widget, XtPointer, XEvent * ); ///< event handler         
  Cursor GetC1() { return RCursor; } ///< return resizer cursor
  Cursor GetC2() { return CCursor; } ///< return resizer cursor
  int in_rect( XRectangle, int, int ); ///< detect if mouse is in a resize rect (cosu algorithm)
  void set_lm_cursor ( EW_AXIS );  ///< return resizer cursor that is in effect
  int check_rects ( int, int ); ///< is mouse in a resize handle, set cursor
  void EraseHandles(); ///< clears the old resizer handles
  void RedrawHandles(); ///< draws the resizer handles
  void resizer_arm (int, int, int );  // performs resizer function
  void set_tz_mover ( int tzm ) { tz_mover = tzm; } /// number of the tz that is being resized
  int get_tz_mover () { return tz_mover; } ///< returns resize tz number
  EW_AXIS get_tz_axis (); ///< returns the axis of the resize tz
  void XorLine ( Widget, int );  ///< draws xor resizing line 
  int check_mouse_value( int value, int lmwidth, int lmheight ); 
};


/**
 * EW_MotifApplication binds the framework EW_Application to
 * motif. It is an abstract class requiring the application to
 * define various data and behavior specific to the application
 */
class EW_MotifApplication : public EW_Application
{
    Widget _mainWindow;
    Widget _mainForm;
    Widget _parentWid;
    std::string _watermarkFile;

    protected:

        /// virtualized version of the EW_Application class's createMenuManager.
        /// to make our motif specific derived classes for use in the menubar
        virtual EW_MenubarManager * createMenuManager();

        /// virtualized version of the EW_Application class's createToolBarManager.
         /// to make our motif specific derived classes for use in the toolbar
         virtual EW_ToolbarManager * createToolbarManager();

        /// real version of the EW_Application's abstract method to create
        /// the layout manager.
        virtual EW_LayoutManager * createLayoutManager();

        /// create the dashboard
        virtual EW_StatusbarManager * createStatusbarManager();

        /// create the command text widget
        virtual EW_FormulabarManager * createFormulabarManager();

        /// derived class must define this to get the menubar created. The
        /// menu bars must be created before the entries can be added
        virtual void getMenubarConfig(EW_EntryConfig ** config, int * num_config) = 0;

        /// derived class must define this to get the toolbar created. The
         /// tool bars must be created before the entries can be added
         virtual void getToolbarConfig(EW_EntryConfig ** config, int * num_config) = 0;

        /// derived class must define this to get the menu bar entries.  The
        /// menu bars must be created before the entries can be added. Cascading menu
        /// items must be created before their entries and must appear be continguous locations
        /// in the entry array.
        virtual void getMenubarEntryConfig(EW_ENTRY_ID bar_id, EW_EntryConfig ** entryArray, int * num_entries) =0;                

        /// derived class must define this to get the tool bar entries.  The
        /// tool bars must be created before the entries can be added. 
        virtual void getToolbarEntryConfig(EW_ENTRY_ID bar_id, EW_EntryConfig ** entryArray, int * num_entries) =0;                

    public:
        /// create a motif application
        EW_MotifApplication(Widget mainForm,Widget editorForm, Widget mainWindow);
        virtual ~EW_MotifApplication(){};

        /// returns the widget provided as the main window
        Widget GetMainWindowWidget();
        Widget GetMainFormWidget() {return _mainForm;}
        virtual Widget GetParentWid() { return _parentWid;}

        /// let the final application decide what it means to close an editor
        /// menus may need updating etc.
        virtual void CloseEditor(EW_Editor *) = 0;

        void DebugDump();

        void              SetWatermarkFile(const std::string& file) { _watermarkFile = file; }
        const std::string GetWatermarkFile() const                  { return _watermarkFile; }
};

/**
 * EW_MotifToolbarLeaf represents an leaf in the bar composite
 * pattern. It binds the motif representation to the framework
 * Most of the functions deal with making the motif portion of
 * this element.
 */
class EW_MotifToolbarLeaf : public EW_BarEntryLeaf
{
    Widget _widget;
	int _cache_index;

    protected:
        /// \todo should derive a button class instead?
        void initButton(int xmType);
        void initText();
        /// This binds the widget to the framework via the motif userData 
       // virtual void setElement(Widget widget, EW_Element *);

    public:
        /// creates a leaf entry
        EW_MotifToolbarLeaf( EW_BarEntryComposite * parent,  EW_FRAME_TYPE type, EW_EntryConfig * config); 
        virtual ~EW_MotifToolbarLeaf();

        /// returns the copy of the config used to create this leaf
        EW_EntryConfig * GetConfig() {return m_config;}

        /// returns the widget associated with this leaf
        Widget GetWidget() { return _widget;}
        /// b/c of the 2 phase create of the toolbar widgets, we need this
        /// to attach the widget
        void SetWidget(Widget wid) {_widget = wid;}
        /// return the composite that holds this leaf
        virtual EW_MotifToolbarComposite * GetMotifHolder() 
                    {return (EW_MotifToolbarComposite*) GetHolder();}

        virtual void GetEntry(Boolean *setSensitive, Boolean *setToggle){}
        virtual char * GetEntry();

        virtual void SetEntry(Boolean setSensitive, Boolean setToggle){}
        virtual void SetEntry(const char * valueString);

        ////////////////////////////////////////////////////////////////////////////////
        // here b/c EW_BarEntry is an abstract and we want some of the Get/SetEntry's but 
        // not this one...under workshop, you get a warning that it hides the function
        // so, to shut up the stupid compiler...
        virtual void SetEntry(EW_ENTRY_ID){}
        ////////////////////////////////////////////////////////////////////////////////

        Boolean IsSensitive(){return True;}
        Boolean IsSet(){return False;}
};

/**
 * EW_MotifToolbarComposite represents an composite in the bar
 * composite pattern. It binds the motif representation to the
 * framework. Most of the functions deal with making the motif
 * portion of this element or finding where to put it.
 */
class EW_MotifToolbarComposite : public EW_BarEntryComposite
{
    Widget _widget;

    protected:
        /// This binds the widget to the framework via the motif userData 
   //     virtual void setElement(Widget widget, EW_Element *);

    public:
        /// create a menu and attach it to the menu bar
        EW_MotifToolbarComposite( EW_BarBase * parent,  EW_ENTRY_ID bar_id, EW_EntryConfig * config ); 

        /// create a menu and attach it to the provided composite
        EW_MotifToolbarComposite( EW_MotifToolbarComposite * parent,  EW_ENTRY_ID bar_id, EW_EntryConfig * config);

        virtual ~EW_MotifToolbarComposite(){}

        /// digs into the nesting to locate the tool bar manager
       virtual EW_MotifToolbarManager *  GetMotifToolbarManager();

       virtual void GetEntry(Boolean *setSensitive, Boolean *setToggle){}
       virtual void SetEntry(Boolean setSensitive, Boolean setToggle){}
       virtual void SetEntry(EW_ENTRY_ID entry_id);

       ////////////////////////////////////////////////////////////////////////////////
       // here b/c EW_BarEntry is an abstract and we want some of the Get/SetEntry's but 
       // not these...under workshop, you get a warning that it hides the function
       // so, to shut up the stupid compiler...
       virtual void SetEntry(const char *){}
       virtual char * GetEntry(){return NULL;}
       ////////////////////////////////////////////////////////////////////////////////


        /// returns the widget associated with this composit
        Widget GetWidget() { return _widget;}
        /// b/c of the 2 phase create of the toolbar widgets, we need this
        /// to attach the widget
        void SetWidget(Widget wid) {_widget = wid;}

        Boolean IsSensitive(){return True;}
        Boolean IsSet(){return False;}

        /// returns the containing composite
        virtual EW_MotifToolbarComposite * GetMotifHolder() {return (EW_MotifToolbarComposite*) GetHolder();}
};

/**
 * EW_MotifMenubarLeaf represents an leaf in the bar composite
 * pattern. It binds the motif representation to the framework
 * Most of the functions deal with making the motif portion of
 * this element.
 */
class EW_MotifMenubarLeaf : public EW_BarEntryLeaf
{
    Widget _widget;

    protected:
        /// \todo should derive a button class instead?
        void makeButton();
        void makeToggle();
        void makeSeparator();
        void makeCascade();

        /// This binds the widget to the framework via the motif userData 
        virtual void setElement(Widget widget, EW_Element *);

    public:
        /// creates a leaf entry
        EW_MotifMenubarLeaf( EW_BarEntryComposite * parent,  EW_FRAME_TYPE type, EW_EntryConfig * config); 
        virtual ~EW_MotifMenubarLeaf();

        /// returns the copy of the config used to create this leaf
        EW_EntryConfig * GetConfig() {return m_config;}

        /// returns the widget associated with this leaf
        Widget GetWidget() { return _widget;}

        /// return the composite that holds this leaf
        virtual EW_MotifMenubarComposite * GetMotifHolder() 
                    {return (EW_MotifMenubarComposite*) GetHolder();}

        virtual void SetEntry(Boolean setSensitive, Boolean setToggle);
        virtual void GetEntry(Boolean *setSensitive, Boolean *setToggle);

        ////////////////////////////////////////////////////////////////////////////////
        // here b/c EW_BarEntry is an abstract and we want some of the Get/SetEntry's but 
        // not these...under workshop, you get a warning that it hides the function
        // so, to shut up the stupid compiler...
        virtual void SetEntry(const char *){}
        virtual char * GetEntry(){return NULL;}
        virtual void SetEntry(EW_ENTRY_ID){}
        ////////////////////////////////////////////////////////////////////////////////


        Boolean IsSensitive();
        Boolean IsSet();
};

/**
 * EW_MotifMenubarComposite represents an composite in the bar
 * composite pattern. It binds the motif representation to the
 * framework. Most of the functions deal with making the motif
 * portion of this element or finding where to put it.
 */
class EW_MotifMenubarComposite : public EW_BarEntryComposite
{
    Widget m_menuButton; 
    Widget m_pullDownMenu;

    protected:
        /// This binds the widget to the framework via the motif userData 
        virtual void setElement(Widget widget, EW_Element *);

        /// digs into the nesting and locates the menu bar
        virtual Widget getMenuBarWidget();

        /// digs into the nesting and locates the pulldown widget
        /// or the menu bar depending upon where the item is being added
        virtual Widget getContainerWidget();

        /// creates a motif cascading menu and inserts into the motif
        /// hierarchy
        virtual void  createMotifMenu();

    public:
        /// create a menu and attach it to the menu bar
        EW_MotifMenubarComposite( EW_BarBase * parent,  EW_ENTRY_ID bar_id, EW_EntryConfig * config ); 

        /// create a menu and attach it to the provided composite
        EW_MotifMenubarComposite( EW_MotifMenubarComposite * parent,  EW_ENTRY_ID bar_id, EW_EntryConfig * config);

        virtual ~EW_MotifMenubarComposite(){}

        /// digs into the nesting to locate the menu bar manager
        virtual EW_MotifMenubarManager *  GetMotifMenubarManager();

        /// returns the containing composite
        virtual EW_MotifMenubarComposite * GetMotifHolder() {return (EW_MotifMenubarComposite*) GetHolder();}

        /// returns this composite's menu button widget
        Widget GetMenuButton() {return m_menuButton;}

        /// returns this composite's pulldown widget
        Widget GetPullDown() {return m_pullDownMenu;}

        virtual void SetEntry(Boolean setSensitive, Boolean setToggle);
        virtual void GetEntry(Boolean *setSensitive, Boolean *setToggle);

        ////////////////////////////////////////////////////////////////////////////////
        // here b/c EW_BarEntry is an abstract and we want some of the Get/SetEntry's but 
        // not these...under workshop, you get a warning that it hides the function
        // so, to shut up the stupid compiler...
        virtual char * GetEntry(){return NULL;}
        virtual void SetEntry(const char *){}
        virtual void SetEntry(EW_ENTRY_ID){}
        ////////////////////////////////////////////////////////////////////////////////
        
        Boolean IsSensitive();
        Boolean IsSet();
};

enum EW_TOOLBAR_VISIBILITY {
    EW_TOOLBAR_MIN = -1,
    EW_TOOLBAR_HIDDEN = 0,
    EW_TOOLBAR_MAX = 1
};

/**
 * EW_MotifToolbarManager is the realization of the Motif
 * toolbar and framework menu support
 */
class EW_MotifToolbarManager : public EW_ToolbarManager
{
    Widget 			m_toolbar;
    evm_toolbar *	m_evm_toolbar;
	pm_cache * 		m_icons;

    protected:  
        /// returns the pointer in the widget's motif userData resource
        virtual EW_Element * getElement(Widget toolbarWidget);
		virtual void setElement(Widget widget, EW_Element *);

    public:

        /// create a motif bound menu bar manager you must also provide
        /// the menu bar factory.
        EW_MotifToolbarManager( EW_MotifApplication * app,  EW_MotifToolbarFactory * entryFactory );
        ~EW_MotifToolbarManager();

        /// returns the motif menu bar widget
        Widget GetToolBarWidget() {return m_toolbar;}
		evm_toolbar * GetToolbar() {return m_evm_toolbar;}
		int AddPixMap(const char ** pixmap_data);
		Pixmap GetPixMap(int index);

        /// returns the composite in the list of holders at index. Note that composites
        /// can also be nested and won't show up in this search
        EW_MotifToolbarComposite * GetMotifComposite(int index) {return (EW_MotifToolbarComposite*)GetHolder(index);}

        /// fills the tool bar with the entries. These are the entries define the tool
        /// bars NOT the tool bar entries
        virtual void FillToolbar(EW_EntryConfig * config, int num_records);
        /// returns the widget associated w/ the bar_id and entry_id. for getting the undo/redo buttons
        virtual Widget GetEntryWidget(EW_ENTRY_ID bar_id, EW_ENTRY_ID entry_id);

		void finalize();
        void DebugDump();

        void SetToolbar(EW_ENTRY_ID bar_id, EW_TOOLBAR_VISIBILITY value);

        /// all non-cascade menu entries have the activate callback assosicated with them.
		static void selectEvent_cb(Widget menuWidget, XtPointer client_data, XtPointer);
};


/**
 * EW_MotifMenubarManager is the realization of the Motif
 * menubar and framework menu support
 */
class EW_MotifMenubarManager : public EW_MenubarManager
{
    Widget m_menu_bar;

    protected:

        /// returns the pointer in the widget's motif userData resource
        virtual EW_Element * getElement(Widget menuWidget);

    public:
        /// create a motif bound menu bar manager you must also provide
        /// the menu bar factory.
        EW_MotifMenubarManager( EW_MotifApplication * app,  EW_MotifMenubarFactory * entryFactory );
        ~EW_MotifMenubarManager(){};

        /// returns the motif menu bar widget
        Widget GetMenuBarWidget() {return m_menu_bar;}

        /// returns the composite in the list of holders at index. Note that composites
        /// can also be nested and won't show up in this search
        EW_MotifMenubarComposite * GetMotifComposite(int index) {return (EW_MotifMenubarComposite*)GetHolder(index);}

        /// fills the menu bar with the entries. These are the entries define the menu
        /// bars NOT the menu bar entries
        virtual void FillMenubar(EW_EntryConfig * config, int num_records);

        /// returns the widget associated w/ the bar_id and entry_id. for getting the undo/redo buttons
        virtual Widget GetEntryWidget(EW_ENTRY_ID bar_id, EW_ENTRY_ID entry_id);

        void DebugDump();

        /// cascade buttons have the popup event associated with them
        static void popupEvent_cb(Widget menuWidget, XtPointer client_data, XtPointer);

        /// all non-cascade menu entries have the activate callback assosicated with them.
        static void selectEvent_cb(Widget menuWidget, XtPointer client_data, XtPointer);
};


class EW_MotifStatusbarManager : public  EW_StatusbarManager
{
    evm_dashboard *m_idashboard;

    public:
    EW_MotifStatusbarManager(EW_MotifApplication * app);
    ~EW_MotifStatusbarManager();

    evm_dashboard * GetDashboard() {return m_idashboard;}

    virtual void UpdateStatus(const char *);
    virtual void AlertStatus(const char *);
    virtual void ShowStatus(Boolean viewIt);
};

class EW_MotifForumlabarManager : public EW_FormulabarManager
{
    Widget _commandText;

    public:
    EW_MotifForumlabarManager(EW_MotifApplication * app);
    ~EW_MotifForumlabarManager();

    Widget GetFormulaWidget() {return _commandText;}
    Boolean IsVisible();
};



/**
 *  EW_MotifBarEntryFactory is the motif concreate bar/entry
 *  factory
 */
class EW_MotifBarEntryFactory : public EW_BarEntryFactory
{
    public:
        EW_MotifBarEntryFactory(){};
        ~EW_MotifBarEntryFactory(){};

        /// derive your own
        virtual EW_BarEntry * CreateBarEntry(EW_BarBase *, EW_BarEntryComposite *, 
                                              EW_EntryConfig *) {return NULL;}
};


/**
 *  EW_MotifToolbarFactory is the motif tool bar factory
 */
class EW_MotifToolbarFactory : public EW_MotifBarEntryFactory
{
	virtual EW_BarEntry * createBarEntry(EW_ToolbarManager * toolbarManager, EW_BarEntryComposite *composite,
											   EW_EntryConfig * config);
    public:
        EW_MotifToolbarFactory(){};
        ~EW_MotifToolbarFactory(){};

     virtual EW_BarEntry * CreateBarEntry(EW_BarBase * toolbarManager, EW_BarEntryComposite *composite,
										  EW_EntryConfig * config);
	 virtual void DebugDump(){};
};

/**
 * EW_MotifMenubarFactory creates the menu bar entries It knows
 * how to deal with the menu's composite pattern.
 *
 * Given an entry composite (which internally it assumes is a
 * EW_MotifMenubarComposite, it reads the config record. If the
 * config defines a cascade button, then the factory makes a
 * nested EW_MotifMenubarComposite. Otherwise, it makes a
 * EW_MotifMenubarLeaf.
 *
 * Either way, the entry is added into the provided composite
 */
class EW_MotifMenubarFactory : public EW_MotifBarEntryFactory
{

	/// create the entry defiend by config and puts it in composite.
	 virtual EW_BarEntry * createBarEntry( EW_MenubarManager * menuManager, EW_BarEntryComposite *composite, 
										   EW_EntryConfig * config);
    public:
        EW_MotifMenubarFactory(){};
        ~EW_MotifMenubarFactory(){};
    
        /// create the entry defiend by config and puts it in composite.
        virtual EW_BarEntry * CreateBarEntry( EW_BarBase * menuManager, EW_BarEntryComposite *composite, 
                                              EW_EntryConfig * config);

        virtual void DebugDump(){};
};

#endif //  MOTIF_EDITOR_WORKS_HXX
