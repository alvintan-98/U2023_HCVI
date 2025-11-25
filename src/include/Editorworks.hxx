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

#ifndef EDITOR_WORKS_HXX
#define EDITOR_WORKS_HXX

#include <TagAttribute.hxx>



#ifndef DO_SAUILIB
#include <symtab.hxx>
#include <Mid.hxx>
#else
#endif


/** TileZone axis/direction, in a mapping way */
enum EW_AXIS
{
  EW_NORTH,
  EW_WEST,
  EW_SOUTH,
  EW_EAST,
  EW_CENTER
};

const char* EwAxisName(EW_AXIS);
const char* EwAxisChar(EW_AXIS);
extern Boolean is_inside(int from_x, int from_y, int to_x, int to_y,
                         int target_x, int target_y);

// this enum should have an enum for each editor that will be in the frameworks
typedef int EW_TYPE;
extern EW_TYPE EW_BLANK_EDITOR;

// Forwards
#define EW_Widget Widget
class EditorBuilder;
class EW_Application;
class EW_EditorFactory;
class EW_Context;
class EW_Editor;
class EW_Observer;
class EW_LayoutManager;
class EW_Listener;
class EW_MenubarManager;
class EW_ToolbarManager;
class EW_BarEntryComposite;
class EW_BarEntryFactory;
class EW_BarBase;

enum EW_EVENT_DATA_TYPE {
    EW_NULL_DATA_TYPE = 0,
    EW_BAR_ENTRY
};

/**
 * \todo FIXME: EW_ENTRY_ID needs rethinking. We need a way to
 * see if the menu items are duplicates, but what this really
 * means is display string + widget type bar... perhaps what
 * this is really the menu trigger id. but there is still the
 * issue of the display string -- and how to deal w/ multiple
 * triggers from the same entry as in the text toolbar entry!
 *  */
enum  EW_ENTRY_ID {

    EW_MENU_BAR = 0,

    SEPARATOR_MENU_ID,

    EW_FILE_BAR = 500,
    NEW_MENU_ID = 510,
    OPEN_MENU_ID = 525,
    CLOSE_MENU_ID = 550,
    CLOSE_ALL_MENU_ID = 555,
    RENAME_MENU_ID = 570,
    CLONE_MENU_ID = 590,
    DELETE_MENU_ID = 610,
    INHERIT_MENU_ID = 640,
    DISINHERIT_MENU_ID = 650,
    LOAD_MENU_ID = 670,
    SAVE_MENU_ID = 690,
    PRINT_MENU_ID = 710,

    EXIT_MENU_ID = 990,


    EW_EDIT_BAR = 1000,
    UNDO_MENU_ID = 1005,
    REDO_MENU_ID = 1010,
    CUT_MENU_ID = 1030,
    COPY_MENU_ID = 1035,
    PASTE_MENU_ID = 1040,
    FIND_MENU_ID = 1070,

    COMMENTS_MENU_ID = 1450,

    EW_VIEW_BAR = 1500,
    DISPLAY_MENU_ID = 1505,
    VALUE_MENU_ID = 1506,
    EXPR_MENU_ID = 1507,
    MVALUE_MENU_ID = 1508,
    MRANGE_MENU_ID = 1509,

    TOOLBAR_MENU_ID = 1520,
    STANDARD_MENU_ID = 1525,
    OBJECT_MENU_ID = 1530,
    FORMULA_MENU_ID = 1540,
    STATUS_MENU_ID = 1550,
    ENABLE_TIPS_MENU_ID = 1560,
    UNHIDE_MENU_ID = 1650,
    EXPAND_ALL_MENU_ID = 1660,
    COLLAPSE_ALL_MENU_ID = 1665,

    SITES_MENU_ID = 1900,

    EW_SETUP_BAR = 2000,

    EW_OPTIONS_BAR = 2500,
    XDEFAULTS_MENU_ID = 2550,
    SAVE_GEO_MENU_ID = 2560,

    EW_HELP_BAR = 3000,
    ON_TOOL_MENU_ID = 3020,
    ON_ENVISION_MENU_ID = 3030,
    WHATS_THIS_MENU_ID = 3040,
    VERSION_MENU_ID = 3060,


    // begin tool bar defines here
    EW_TOOL_BAR = 10000,
    EW_TOOL_BAR_SEPARATOR,

    EW_STANDARD_BAR = 10100,

	ZOOMOUT_ID = 10120,
	ZOOMIN_ID = 10125,

    EW_OBJECT_BAR = 101500,

	OBJECT_BUTTON_ID = 101520,
	OBJECT_TEXT_ID = 101530,
	OBJECT_PRIVACY_ID = 101540
};


enum EW_BAR_ENTRY_TYPE {
    BAR_ENTRY_LABEL,
    BAR_ENTRY_SEPARATOR,
    BAR_ENTRY_BUTTON,
    BAR_ENTRY_CASCADE,
    BAR_ENTRY_TEAR_OFF_CASCADE,
    BAR_ENTRY_TEXT,
    BAR_ENTRY_TOGGLE,
    BAR_ENTRY_COMBO
};

/// \todo the EW_EntryConfig structure needs more items. Shortcut while I flesh this out.
/// \todo this will become a union... toolbar vs menu
typedef struct EW_EntryConfig {
    EW_ENTRY_ID _container_id;
    EW_ENTRY_ID _entry_id;
    EW_BAR_ENTRY_TYPE _entry_type;
    char            _mneumonic;
    const char *   _name;
    const char *   _display_string;
    const char *   _accelerator;
    const char *   _acceleratorText;
    const char **   _pixmap_data;           // data for the embedded PIXMAP, for our button when armed
}EW_EntryConfig;


typedef struct EW_EntryValue {
    EW_ENTRY_ID _entry_id;
    EW_BAR_ENTRY_TYPE _entry_type;
    Boolean _sensistive;
    Boolean _setToggle;
}EW_EntryValue;


/**
 * Generic event class which is used as the basis of the messaging system
 */
class EW_Event
{
    public:
        enum EW_EVENT_ID {
            EW_EVENT_NONE_ID = 0,
            EW_SITE_CHANGED_ID,
            EW_MENU_POPUP_ID,
            EW_MENU_SELECT_ID,
			EW_TOOLBAR_SELECT_ID,
            EW_DESTROY_PENDING,
            EW_TAB_DELETE_ID,
            EW_TAB_SELECT_ID,
            EW_TAB_POPUP_ID,
            EW_TAB_DCLICK_ID,
            EW_TAB_COMMENTS,
            EW_TAB_RENAME,
            EW_TAB_CLONE,
            EW_TAB_CLOSE,
            EW_TAB_CLOSE_ALL,
            EW_NEW_ID,
			EW_REFRESH_NEEDED,
            EW_EVENT_END_ID
        };

        /**
         * Creates a new EW_EVENT
         *
         * @param eventId
         * @param custom
         */
        EW_Event(EW_EVENT_ID eventId, EW_EVENT_DATA_TYPE dataType, void * data)
        : m_id(eventId), m_data_type(dataType), _data(data){}

        ~EW_Event(){};
        /**
         * Returns the EW_EVENT_ID
         *
         * @return
         */
        EW_EVENT_ID GetEventId() {return m_id;}
        EW_EVENT_DATA_TYPE GetDataType() {return m_data_type;}
        void * GetData() {return _data;}

    protected:
        /**
         * One of a handful of defined EW_EVENT_IDs.
         */
        EW_EVENT_ID m_id;

        EW_EVENT_DATA_TYPE m_data_type;

        void * _data;
};

/**
 * All EditorWorks UI elements derive from this -- editors,
 * tiles, managers. Listeners and Events do not. Listeners will
 * use this to locate the registered observers etc.
 */
class EW_Element
{
    public:

        /// Framework base types are defined here
        enum EW_FRAME_TYPE {
            EW_UNDEFINED_FTYPE = 0,
            EW_APPLICATION_FTYPE,

            EW_MENUMANAGER_FTYPE,  // EW_MenubarManager
            EW_MENUBAR_FTYPE,	   // menu == composite
            EW_MENUSUB_FTYPE,	   // nested menu == composite
            EW_MENUENTRY_FTYPE,	   // menu leaf

            EW_REPOSITORY_FTYPE,
            EW_EVFEATURE_FTYPE,
            EW_PERSPECTIVE_FTYPE,

            EW_TOOLBAR_MANAGER_FTYPE, // EW_ToolbarManager
            EW_TOOLBAR_FTYPE,		  // toolbar == composite
            EW_TOOLBARSUB_FTYPE,	  // option menu == composite
			EW_TOOLBARENTRY_FTYPE,	  // toolbar leaf

            EW_STATUSBAR_FTYPE,
            EW_FORMULABAR_FTYPE,
            EW_TILE_FTYPE,
            EW_TILEZONE_FTYPE,
            EW_LAYOUTMAN_FTYPE,
            EW_EDITOR_FTYPE
        };

        EW_Element(EW_FRAME_TYPE ftype, EW_Element *parent);
        virtual ~EW_Element();

        unsigned int GetElementId(){return m_element_id;}
        EW_FRAME_TYPE GetFrameType() { return m_frame_type;}

        /// EW_Application's _parent is NULL. It is the ONLY one that should be NULL!
        EW_Element * GetParent(EW_FRAME_TYPE ftype);
        EW_Listener * GetListener() {return m_listener;}

        virtual void HandleEvent(EW_Event *, EW_Element * );
        virtual void HandleEvent(EW_Event::EW_EVENT_ID, EW_Element * );

        void addListener(EW_Observer *obs);
        void setBackChannel(EW_Observer *obs);
        void clearBackChannel(EW_Element * from_element);
		void sendEvent(EW_Event * event);
        void DebugDump();
        virtual void Dump() { DebugDump();}


        // conversions
        EW_MenubarManager * ToMenubarManager();
        EW_ToolbarManager * ToToolbarManager();


    protected:
    private:

        static unsigned int _nextId;
        unsigned int m_element_id;
        EW_FRAME_TYPE m_frame_type;
        EW_Element * _parent;
        EW_Listener * m_listener;
};


/**
 * EW_Observer wraps the event id w/ the element that is
 * listeneing
 */
class EW_Observer
{
    protected:
        EW_Element * _el;
        EW_Event::EW_EVENT_ID _event_id;

    public:
        EW_Observer(EW_Event::EW_EVENT_ID event_id, EW_Element* element)
            :_el(element), _event_id(event_id) {}
        ~EW_Observer(){};

        EW_Element * GetElement() {return _el;}
        EW_Event::EW_EVENT_ID GetEventId() {return _event_id;}
        void DebugDump();
        virtual void Dump() {DebugDump();}
};


/**
 * EW_Listener is an array of observers.
 */
class EW_Listener
{
    protected:

        EW_Element* _element;
        PointerKeeper <EW_Observer>_observers;

        void appendObserver(EW_Observer* ed);
        void deleteObserver(int at);
        int findObserver(EW_Observer* ed);
        EW_Observer * getObserver(int at);

        EW_Element * GetOwner() {return _element;}

    public:
        EW_Listener(EW_Element * owner);
        ~EW_Listener();

        /// send the event to all of elements in the observer list
        virtual void SendEvent(EW_Event * event);

        /// send the event id to all elements in the observer list
        virtual void SendEvent(EW_Event::EW_EVENT_ID eventId);

        //! wrapper for the get last,If get_last returns -1, then NumObservers returns 0
        virtual int NumObservers();
        //! adds or removes the first matching listener from the array
        virtual void addListener( EW_Observer * ob );
        virtual void removeListener( EW_Observer * ob);
        virtual void removeListener(EW_Element * element);

        void DebugDump();
        virtual void Dump() {DebugDump();}
};

/**
 * EW_Context is the generic object which contains attributes. These attributes
 * specify what enVision context and session context can be used by the editor
 * to display its data.
 */
class EW_Context
{
/**
*     not storing the base symbol so if the object goes away we
*     don't have // to go out and find it....
*/
/**
*     \todo FIXME: ok, for now I've opend this wide, but when I
*     make up my mind about the context going into an
*     AttributeArray, then this should be resolved.
*/
    public:
        ev_type             m_envision_type;
        char *              m_name;
        EW_TYPE             m_editor_type;
        AttributeArray      * m_session;

        /**
        *   \todo FIXME: what about flownode??? and other things? sheesh
        *  this is starting to look like an // infinite list??
        */

    public:
      //  EW_Context(BaseSymbol *bs, EW_TYPE ed = EW_BLANK_EDITOR);/// \todo FIXME: do we need this?
        EW_Context(const char * name, ev_type type, EW_TYPE ed = EW_BLANK_EDITOR);
        EW_Context(EW_Context *other);
        virtual ~EW_Context();

        /**
         * Replaces the name in the context. This is used when the
         * editor needs to change the context name --- mainly when the
         * tab string is changed
         *
         * @param newName
         */
        virtual void Rename(const char * newName);
        /**
         * The envision type matches, the editor type matches, and the names match.
         *
         * @param cxt
         *
         * @return
         */
        virtual Boolean Matches(EW_Context* cxt);
        /**
         * Add tagged data to the session data array
         *
         * @param data
         */
        virtual void AddSessionData(TaggedAttr*data);
        /**
         * Get the tagged attribute from the session data array
         *
         * @param tag
         */
        virtual TaggedAttr* GetSessionData(int tag);

        void DebugDump();
        virtual void Dump() {DebugDump();}

#ifndef DO_SAUILIB
        /**
         * Converts the context contents into an appropriate base sysmbol
         *
         * @return
         */
        BaseSymbol * GetEnvisionObject();
#endif
};

/**
 * Defines an editor
 */
class EW_Editor : public EW_Element
{
    protected:
        /**
         * What is the type of this editor?
         */
        EW_TYPE m_editior_type;
        /**
         * Title string to show if editor wants a title otherwise it's
         * null
         */
        const char *  m_title_string;

        /**
         * generic decoration for the editor
         */
        int m_has_title; // not what the title is, but if it wants a titlebar!
        int m_has_resize;


        /**
         * Icon data for this editor. This will be shown in the tab if
         * the containing editor manager is a tab manaager
         */
        const char**  _icon_data;      // EW_Editor doesn't own it

        /**
         * Pointer to the editor's context data EW_Editor doesn't own it
         */
        EW_Context * _context;

#ifndef DO_SAUILIB
        ev_ExprDisplayMode m_display_mode;
#endif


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
        EW_Editor( EW_LayoutManager* parent, const char ** icon_data_ptr,  EW_Context *cxt, EW_TYPE etype = EW_BLANK_EDITOR);
        virtual ~EW_Editor();

        /**
         * Returns the enum defining the editor type
         */
        EW_TYPE GetEditorType() { return m_editior_type;}

        /**
         * Pointer to the editor components
         */

        virtual EW_Context * GetContext() { return _context;}
        virtual int HasTitle() { return m_has_title; }
        virtual int HasResize() { return m_has_resize; }
        virtual void SetTitle ( int value ) {m_has_title = value;}
        virtual void SetResize ( int value ) { m_has_resize = value; }

        const char ** GetPixmapData() {return _icon_data;}
        virtual const char * GetTitleString() {return m_title_string;}
        virtual void SetTitleString(const char * str);

        virtual void FlushContents(Boolean suppressRedraw = False) = 0;

        // can be overridden, but this is the only way to set the context of the editor
        void SetContext(EW_Context* ctx){_context = ctx;}

#ifndef DO_SAUILIB
        virtual void SetDisplayMode(ev_ExprDisplayMode dmode){m_display_mode=dmode; FlushContents();}
        virtual ev_ExprDisplayMode GetDisplayMode(){return m_display_mode;}
#endif
        /// sets up the menu based on its current status
        virtual void SetEditorMenus(EW_EntryValue * ) {}

        EW_LayoutManager *GetLayoutManager();
        EW_Application *  GetApplication();
};

class EW_DataSource
{
    public:
        enum EW_SOURCE_TYPE {
            EW_FILENAME_SOURCE,
            EW_BASE_SYMBOL_SOURCE,
            EW_CUSTOM_BEGIN_SOURCE
        };

        EW_DataSource(EW_SOURCE_TYPE ds_type){m_ds_type = ds_type;}
        ~EW_DataSource(){};

        EW_SOURCE_TYPE GetDataSourceType() {return m_ds_type;}
        virtual Boolean instanceOf(EW_SOURCE_TYPE test_type) {return m_ds_type==test_type;}

        virtual const char * GetName() = 0;
        virtual Boolean Equals(EW_DataSource& other)=0;
        virtual Boolean IsValid() = 0;

        virtual void addObserver(EW_Event::EW_EVENT_ID, EW_Element*){};
        virtual void removeObserver(EW_Event::EW_EVENT_ID, EW_Element*){};

    protected:

        EW_SOURCE_TYPE m_ds_type;

};


class EW_FileDataSource : public EW_DataSource
{
    const char *m_filename;
    public:
        EW_FileDataSource(const char * filename);
        ~EW_FileDataSource();

        virtual const char * GetName() {return m_filename;}

        virtual Boolean Equals(EW_DataSource& other);
        /**
        *  \todo FIXME: this needs to be fleshed out. returning False
        *  for now b/c when I want to use it, I'll rediscover this needs
        *  work
         */
        virtual Boolean IsValid(){return False;}
};


class EW_BaseDataSource : public EW_DataSource
{
    const char *m_object_name;
    ev_type m_object_type;

#ifndef DO_SAUILIB
    BaseSymbol * _bs;
#endif

    public:
        EW_BaseDataSource(const char * object_name, ev_type object_type);

#ifndef DO_SAUILIB
        EW_BaseDataSource(BaseSymbol* bs);
#endif

        ~EW_BaseDataSource();

        virtual const char * GetName() {return m_object_name;}
        virtual ev_type GetEvType() {return m_object_type;}

        virtual Boolean Equals(EW_DataSource& other);

        /**
        * \todo FIXME: this needs to be fleshed out. returning False for
        * now  b/c when I want to use it, I'll rediscover this needs
        * work
        */
        virtual Boolean IsValid(){return False;}
};



/**
 * EW_BarEntry is an abstract class that is the basis of the
 * Composite pattern. It is used to represent the menu or
 * toolbar elements.
 */
class EW_BarEntry : public EW_Element
{
    private:
        PointerKeeper <EW_BarEntry> _children;
        EW_BAR_ENTRY_TYPE m_entry_type;
        int m_usage;
        EW_ENTRY_ID m_entry_id;

    protected:

        EW_EntryConfig * m_config;

        void incUsage() {m_usage++;}
        void decUsage() {m_usage--;}

    public:
        /// base for an entry in the main base
        EW_BarEntry(EW_BarBase * parent, EW_FRAME_TYPE ftype,
                    EW_BAR_ENTRY_TYPE entry_type, EW_ENTRY_ID entry_id);

        /// base for an entry nested in a composite. this can be a plain entry type or a hybrid
        /// entry + holder
        EW_BarEntry(EW_BarEntry * parent, EW_FRAME_TYPE ftype,
                    EW_BAR_ENTRY_TYPE entry_type, EW_ENTRY_ID entry_id);

        virtual ~EW_BarEntry();

        virtual Boolean IsComposite() = 0;

        int NumChildren();

        int FindChildIndex(EW_ENTRY_ID entry_id);
        EW_BarEntry * GetChild(int index);
        void AddChild(EW_BarEntry * entry);
        EW_BarEntry * FindChild(EW_ENTRY_ID entry_id);

        //! gets for the entry type and the entry id
        EW_BAR_ENTRY_TYPE GetEntryType() { return m_entry_type;}
        EW_ENTRY_ID GetEntryId() { return m_entry_id;}


        EW_BarEntryComposite * GetHolder();
        virtual EW_BarBase * GetBarBase(EW_Element::EW_FRAME_TYPE ftype);

        /// returns the number of menu entry users. If this is 0, then is should have
        /// been removed and that's an error!
        int GetUsageCount() { return m_usage;}

        virtual void GetEntryValues(EW_EntryValue ** values, int *num_values);
        virtual void SetEntryValues(EW_EntryValue * values, int num_values);

        virtual char * GetEntry() {return NULL;}
        virtual void GetEntry(Boolean *setSensitive, Boolean *setToggle) = 0;
        virtual void SetEntry(Boolean setSensitive, Boolean setToggle) = 0;
        virtual void SetEntry(EW_ENTRY_ID){}
        virtual void SetEntry(const char * valueString){}

        virtual Boolean IsSensitive() = 0;
        virtual Boolean IsSet() = 0;

        void DebugDump();
};


/**
 * EW_BarEntryLeaf is basically an abstract class. It is from which
 * all bar entries are derived. The class itself doesn't trigger
 * any events. Entries are enabled at instantiation by the
 * EW_BarEntryComposite.
 *
 * The EW_BarEntryComposite is responsible for incrementing and
 * decrementing the entry's usage count. When the count reaches
 * 0, the EW_BarEntryComposite deletes the entry.
 */
class EW_BarEntryLeaf : public EW_BarEntry
{
    protected:

    public:

        EW_BarEntryLeaf(EW_BarEntryComposite * parent,EW_FRAME_TYPE ftype,
                        EW_BAR_ENTRY_TYPE entry_type, EW_ENTRY_ID entry_id);
        virtual ~EW_BarEntryLeaf(){}

        virtual Boolean IsComposite() {return False;}

        void DebugDump();
};


class EW_BarEntryComposite : public EW_BarEntry
{
    protected:

    public:
        EW_BarEntryComposite(EW_BarBase * parent, EW_FRAME_TYPE ftype, EW_ENTRY_ID bar_id);
        EW_BarEntryComposite(EW_BarEntryComposite * parent, EW_FRAME_TYPE ftype, EW_ENTRY_ID bar_id);
        virtual ~EW_BarEntryComposite();

        virtual Boolean IsComposite() {return True;}

        void DebugDump();
};

/**
 * EW_BarBase is the common class for the MenuManager and
 * ToolbarManager (although I'm not convinced the status and
 * Formula bars can't be done like this too)
 *
 * The class contains an array of holders. Each holder
 * represents a menu in the menu system. Menus (holders) are
 * created during the Menubar finalization and are never
 * added or removed after that.
 */
class EW_BarBase : public EW_Element
{
    PointerKeeper <EW_BarEntryComposite> _holders;

    // void removeHolder(int index);
    protected:

        /// how many holders are there
        int numHolders();

        /// returns the bar holder found at index
        EW_BarEntryComposite * getHolder(int index);
        /// appends a holder
        void addHolder(EW_BarEntryComposite * holder);

    public:
        /// ftype - either a EW_MENUMANAGER_FTYPE or EW_TOOLBAR_FTYPE
        EW_BarBase(EW_FRAME_TYPE ftype, EW_Application * parent);
        virtual ~EW_BarBase();

        EW_Application * GetApplication() {return (EW_Application *)GetParent(EW_APPLICATION_FTYPE);}

        int GetNumBars() { return numHolders();}
        EW_BarEntryComposite * GetHolder(int index) { return getHolder(index);}
        EW_BarEntryComposite * FindHolder(EW_ENTRY_ID entry_id);

        virtual void SetEntry(EW_ENTRY_ID container_id, EW_ENTRY_ID entry_id, Boolean setSensitive, Boolean setToggle);
        virtual void SetEntry(EW_ENTRY_ID container_id, EW_ENTRY_ID omb_id, EW_ENTRY_ID entry_id);
        virtual void SetEntry(EW_ENTRY_ID container_id, EW_ENTRY_ID entry_id, const char * valueString);

        virtual char * GetEntry(EW_ENTRY_ID container_id, EW_ENTRY_ID entry_id);
        virtual void GetEntry( EW_ENTRY_ID container_id, EW_ENTRY_ID entry_id,
                               Boolean *setSensitive, Boolean *setToggle);

        /**
        * \todo I would like to find a way for DebugDump to help us do
        * more unit testing print your internals
        */
        void DebugDump();
};

class EW_MenubarManager;
class EW_ToolbarManager;
/**
 * EW_BarEntryFactory is the abstract class that creates the
 * menu entries or the tool bar entries. Users should use the
 * drived EW_MotifBarEntryFactory or EW_WxBarEntryFactory.
 */
class EW_BarEntryFactory
{
    public:
        EW_BarEntryFactory(){};
        ~EW_BarEntryFactory(){};

        /// pure function to create a single entry in the bar holder
        virtual EW_BarEntry * CreateBarEntry(EW_BarBase * menuManager, EW_BarEntryComposite *composite,
                                                       EW_EntryConfig * config) = 0;

        void DebugDump();
};

/**
 * EW_BarFillStrategy is an abstract class that holds no data
 * itself. It simply defines how a particular bar is filled
 * given the list of entry specifications provided.
 */
class EW_BarFillStrategy
{
    public:

        EW_BarFillStrategy(){};
        virtual ~EW_BarFillStrategy(){};

        /// a pure function that uses the entry factory to put the specification into the entry
        /// container and then into the bar holder
        virtual void FillBarComposite(EW_BarBase * base, EW_BarEntryComposite * holder, EW_EntryConfig * configs,
                                      int num_specs, EW_BarEntryFactory * entryFactory) = 0;
};

/**
 * EW_FillByOrderStrategy inputs the specfication list in the
 * order as they appear in the list.
 */
class EW_FillByOrderStrategy : public EW_BarFillStrategy
{
    public:
        EW_FillByOrderStrategy(){};
        virtual ~EW_FillByOrderStrategy(){};

        virtual void FillBarComposite(EW_BarBase * base, EW_BarEntryComposite * holder, EW_EntryConfig * configs,
                                      int num_specs, EW_BarEntryFactory * entryFactory);
};



/**
 * The Main Menu manager is created with the toolkit specific
 * EW_BarHolderFactory which creates both the framework data
 * structures and the toolkit representation of the menu
 *
 * The passed in EW_BarHolderFactory and EW_BarEntryFactory now
 * belong to the menubar manager and should not be used by the
 * supplier here after
 *
 */
class EW_MenubarManager : public EW_BarBase
{
    EW_BarEntryFactory *     m_entryFactory;

    protected:
        virtual void popUpEvent(EW_Event * event);
        virtual void selectEvent(EW_Event * event);

    public:
        EW_MenubarManager( EW_Application * app,  EW_BarEntryFactory * entryFactory );
        virtual ~EW_MenubarManager();

        virtual void FillMenuBar(EW_EntryConfig *, int) {}
         EW_BarEntryFactory *    GetEntryFactory() { return  m_entryFactory;}

         void DebugDump();
};

class    EW_ToolbarManager : public EW_BarBase
{
    EW_BarEntryFactory *     m_entryFactory;

	protected:
		virtual void selectEvent(EW_Event * event);

    public:
        EW_ToolbarManager(EW_Application * app,  EW_BarEntryFactory * entryFactory) ;
        ~EW_ToolbarManager();

        virtual void FillMenuBar(EW_EntryConfig *, int) {}
        EW_BarEntryFactory *    GetEntryFactory() { return  m_entryFactory;}
};

class    EW_StatusbarManager : public EW_Element
{
    public:
        EW_StatusbarManager(EW_Application * app);
        virtual ~EW_StatusbarManager(){}

        EW_Application * GetApplication() {return (EW_Application *)GetParent(EW_APPLICATION_FTYPE);}
        virtual void UpdateStatus(const char *) = 0;
        virtual void AlertStatus(const char *) = 0;
        virtual void ShowStatus(Boolean viewIt) = 0;
};

class    EW_FormulabarManager : public EW_Element
{
    public:
        EW_FormulabarManager(EW_Application * app);
        ~EW_FormulabarManager(){}

        EW_Application * GetApplication() {return (EW_Application *)GetParent(EW_APPLICATION_FTYPE);}
};

class EW_Perspective : public EW_Element
{
    public:
        EW_Perspective(EW_Application* app);
        ~EW_Perspective(){};
        EW_Application * GetApplication() {return (EW_Application *)GetParent(EW_APPLICATION_FTYPE);}
};

class EW_Repository : public EW_Element
{
    protected:
        PointerKeeper<EW_DataSource>_sources;
        PointerKeeper<EW_Observer > _observers;

        void insertSource(EW_DataSource* ds, int at);
        void appendSource(EW_DataSource* ds);
        void deleteSource(int at);
        int findSource(EW_DataSource* ds);
        EW_DataSource * getSource(int at);
        int num_sources();

    public:
        EW_Repository(EW_Application* app);
        ~EW_Repository();
        EW_Application * GetApplication() {return (EW_Application *)GetParent(EW_APPLICATION_FTYPE);}

        virtual EW_DataSource * GetDataSource(AttributeArray *);
        virtual void SetDataSource(EW_DataSource*);

        void addObserver(EW_Event::EW_EVENT_ID, EW_Element*);
        void removeObserver(EW_Event::EW_EVENT_ID, EW_Element*);
};


class EW_EvFeatureMap : public EW_Element
{
    public:
        EW_EvFeatureMap(EW_Application* app);
        ~EW_EvFeatureMap(){};

        EW_Repository * GetRepository();
        EW_Application * GetApplication() {return (EW_Application *)GetParent(EW_APPLICATION_FTYPE);}


        virtual EW_DataSource * CreateDataSource(AttributeArray *){return NULL;}
        virtual EW_DataSource * GetDataSource(AttributeArray *){return NULL;}
};


/** this is  the class that manages the work window for
    the abstract arrangement of editors */
class EW_LayoutManager : public EW_Element
{
 protected :

 public:
  EW_LayoutManager( EW_Element *parent);
  virtual ~EW_LayoutManager();


  EW_Application * GetApplication() {return (EW_Application *)GetParent(EW_APPLICATION_FTYPE);}

  virtual void deleteTabEvent(EW_Element * element, EW_Event * event);
  virtual void selectTabEvent(EW_Element * element, EW_Event * event);
  virtual void menuTabEvent(EW_Element * element, EW_Event * event);
  virtual void dclickTabEvent(EW_Element * element, EW_Event * event);
  virtual void tabEvent(EW_Element * element, EW_Event * event);

  /// re-read the contained hookup for updating the tabs... and title bars
  /// returns true on success
  virtual int ReloadTabContext(EW_AXIS, int, int, int ) = 0;

  /// re-read the contained hookup for updating the titlebar
  virtual int ReloadContext(EW_AXIS, int, int) = 0;

  // adding stuff
  virtual int InsertContext ( EW_AXIS, int, int, EW_Context* ) = 0;
  virtual int InsertTabContext ( EW_AXIS, int, int, int, EW_Context* ) = 0;
  virtual int AppendTabContext ( EW_AXIS, int, int, EW_Context* ) = 0;
};

/**
 * All Editorworks programs start with the EW_Application. This brings everything
 * together under one roof. It contains the managers for the dynamic menus, the toolbars,
 * status bar, formula bar, the management part and the editor part.
 *
 * EW_Application uses the Template pattern
 */
class EW_Application : public EW_Element
{
    // UI pieces
    EW_MenubarManager * m_menubar_manager;
    EW_ToolbarManager * m_toolbar_manager;
    EW_StatusbarManager * m_statusbar_manager;
    EW_FormulabarManager * m_formulabar_manager;

    // strategies
    EW_BarFillStrategy * m_entry_bar_filler;

    Boolean m_is_initialized;

    protected:

        EW_LayoutManager* m_layout;
        EW_EditorFactory *m_editorfactory;

       /**
        * Derived classed can define their own creation routines to place their derived
        * managers into the application's parts and bar managers. These
        * calls are made during the constructor
        *
        * @return
        */

       virtual EW_MenubarManager * createMenuManager()= 0;
       virtual EW_ToolbarManager * createToolbarManager() = 0;
       virtual EW_StatusbarManager * createStatusbarManager() = 0;
       virtual EW_FormulabarManager * createFormulabarManager() = 0;

       virtual EW_BarFillStrategy* createEntryFillStrategy();
       virtual EW_LayoutManager * createLayoutManager() = 0;

    public:
        /**
         * Create our application framework.
         *
         */
        EW_Application();
        ~EW_Application();

        /// needed so the derived classes can get their virtual contructions made
        /// in the constructor
        void finalize();

        virtual EW_MenubarManager * GetMenubarManager() { return m_menubar_manager;}
        virtual EW_ToolbarManager * GetToolbarManager() { return m_toolbar_manager;}
        virtual EW_StatusbarManager * GetStatusbarManager() { return m_statusbar_manager;}
        virtual EW_FormulabarManager * GetFormulabarManager() { return m_formulabar_manager;}

        virtual EW_LayoutManager* GetLayoutManager() {return m_layout;}

        virtual void SetEditorFactory(EW_EditorFactory *ef ){ m_editorfactory = ef;}
        virtual EW_EditorFactory *GetEditorFactory(){ return m_editorfactory;}

        virtual EW_BarFillStrategy* GetEntryFillStrategy() { return m_entry_bar_filler;}

        /// this function allow the application to define who gets to set and make
        /// available the entry items
        virtual void UpdateValues(EW_EntryValue * values, int num_values) = 0;


        /// wrapper to the status bar's UpdateStatus
        virtual void UpdateStatus(const char *);

        /// wrapper to the status bar's AlertStatus
        virtual void AlertStatus(const char *);

        virtual void CloseEditor(EW_Editor *) = 0;

        void DebugDump();
};

typedef  EW_Editor* (*EDITOR_BUILDER_FUNC)(EW_LayoutManager*,void *, EW_Context *);
class EW_EditorBuilder {

    public:
        EDITOR_BUILDER_FUNC m_build_function;
        EW_EditorBuilder(EDITOR_BUILDER_FUNC funcptr);
        ~EW_EditorBuilder() {};

        EW_Editor * run(EW_LayoutManager * lo, void * toolkit_data,  EW_Context * context);
};

class EW_EditorFactory : public Builder
{

  PointerKeeper <EW_EditorBuilder> _builders;

  protected:
      void appendBuilder(EW_EditorBuilder* builder);
      EW_EditorBuilder * getBuilder(int at);
      int numBuilders();

  public:

    // unlike CacheCellBuilder, there are no default editor builders
    EW_EditorFactory(int num_builders, EDITOR_BUILDER_FUNC* builder_list ); // allocate the number of builder types
    ~EW_EditorFactory();

    virtual EW_Editor * MakeEditor(EW_LayoutManager* lo, void * toolkit_data, EW_Context *context); // iterates through the builders
    virtual void DebugDump();
};


#endif //  EDITOR_WORKS_HXX
