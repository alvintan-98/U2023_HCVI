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

#include <Editorworks.hxx>

// globals
EW_TYPE EW_BLANK_EDITOR = 0;

// helper functions
Boolean is_inside(int from_x, int from_y, int to_x, int to_y,
                  int target_x, int target_y)
{
    return (from_x <= target_x && to_x >= target_x
            && from_y <= target_y && to_y >= target_y);
}
const char * FType2String(EW_Element::EW_FRAME_TYPE ftype)
{
    switch(ftype)
    {
        case  EW_Element::EW_UNDEFINED_FTYPE: return("EW_UNDEFINED_FTYPE");
        case  EW_Element::EW_APPLICATION_FTYPE: return("EW_APPLICATION_FTYPE");
        case  EW_Element::EW_MENUMANAGER_FTYPE: return("EW_MENUMANAGER_FTYPE");
        case  EW_Element::EW_MENUBAR_FTYPE: return("EW_MENUBAR_FTYPE");
        case  EW_Element::EW_MENUENTRY_FTYPE: return("EW_MENUENTRY_FTYPE");
        case  EW_Element::EW_TOOLBAR_FTYPE: return("EW_TOOLBAR_FTYPE");
        case  EW_Element::EW_STATUSBAR_FTYPE: return("EW_STATUSBAR_FTYPE");
        case  EW_Element::EW_FORMULABAR_FTYPE: return("EW_FORMULABAR_FTYPE");
        case  EW_Element::EW_TILE_FTYPE: return("EW_TILE_FTYPE");
        case  EW_Element::EW_TILEZONE_FTYPE: return("EW_TILEZONE_FTYPE");
        case  EW_Element::EW_LAYOUTMAN_FTYPE: return("EW_LAYOUTMAN_FTYPE");
        case  EW_Element::EW_EDITOR_FTYPE: return("EW_EDITOR_FTYPE");

        default:
            return("unknown");
    }
}


unsigned int EW_Element::_nextId = 0;
EW_Element::EW_Element(EW_FRAME_TYPE ftype, EW_Element *parent)//, EW_Listener * listener)
:_parent(parent),m_frame_type(ftype),m_listener(NULL) //(listener)
{
    m_element_id = ++_nextId;
    m_listener = new EW_Listener(this);
}

/**
 * EW_Element destructor that goes through its list of
 * obeservers and sends the EW_DESTROY_PENDING event to each
 * observer
 */
EW_Element::~EW_Element()
{
    if(m_listener)
    {
        // go through the listeners and tell them to remove this guy
        m_listener->SendEvent(EW_Event::EW_DESTROY_PENDING);
        delete m_listener;
        m_listener = NULL;
    }
}

void EW_Element::HandleEvent(EW_Event * event, EW_Element * from_element )
{
    if(event && event->GetEventId() == EW_Event::EW_DESTROY_PENDING)
    {
       clearBackChannel(from_element);
    }
}

void EW_Element::HandleEvent(EW_Event::EW_EVENT_ID eventId, EW_Element * from_element)
{
    if(eventId == EW_Event::EW_DESTROY_PENDING)
    {
       clearBackChannel(from_element);
    }
}

/// remove the observer which is about to go away
void EW_Element::clearBackChannel(EW_Element * from_element)
{
    EW_Listener * listener = GetListener();
    if(listener)
    {
        listener->removeListener(from_element);
    }
}


/// add the observer to the list w/o doing the back channel
/// I'm listening tooo
void EW_Element::setBackChannel(EW_Observer *obs)
{
    EW_Listener * listener = GetListener();
    if(listener)
    {
        listener->addListener(obs);
    }
}
void EW_Element::addListener(EW_Observer *obs)
{
    EW_Listener * listener = GetListener();
    if(listener && obs)
    {
        EW_Element * element = obs->GetElement();
        if(element)
        {
            listener->addListener(obs);

            // make sure the observer knows it's listening to us
            element->setBackChannel(new EW_Observer(EW_Event::EW_DESTROY_PENDING, this));
        }
    }
}
void EW_Element::sendEvent(EW_Event * event)
{
    if(event)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_14 ,0, "EW_Element::sendEvent got an event\n" );

        EW_Listener * listener = GetListener();
        if (listener)
        {
            listener->SendEvent(event);
        }
    }
}


EW_Element * EW_Element::GetParent(EW_FRAME_TYPE ftype)
{
    if(ftype == EW_UNDEFINED_FTYPE ||
       (_parent && _parent->GetFrameType() == ftype ))
    {
        return(_parent);
    }
    return(NULL);
}


// conversions
EW_MenubarManager * EW_Element::ToMenubarManager()
{
   if(GetFrameType() == EW_MENUMANAGER_FTYPE) { return (EW_MenubarManager*)this;}
   return NULL;
}


EW_ToolbarManager * EW_Element::ToToolbarManager()
{
   if(GetFrameType() == EW_TOOLBAR_MANAGER_FTYPE) { return (EW_ToolbarManager*)this;}
   return NULL;
}


void EW_Element::DebugDump()
{
    fprintf( stderr, "======================================================\n");
    fprintf( stderr, "EW_Element::DebugDump: \n");
    fprintf( stderr, "ID: %u  type:%s(%d) address: 0x%0*tX\n",
             GetElementId(), FType2String(GetFrameType()), GetFrameType(), int(sizeof(uintptr_t)<<1), (uintptr_t)this); // 32_to_64_porting

    EW_Element * eParent = GetParent(EW_UNDEFINED_FTYPE);
    fprintf(  stderr, "___Parent___\n");
    if(eParent)
    {
        fprintf( stderr, "\tparent ID: %u  type:%s(%d) address: 0x%0*tX \n",
                 eParent->GetElementId(), FType2String(eParent->GetFrameType()), eParent->GetFrameType(), int(sizeof(uintptr_t)<<1), (uintptr_t)eParent); // 32_to_64_porting
    }
    else
    {
        fprintf( stderr, "\tNO PARENT\n");
    }

    EW_Listener * listener = GetListener();
    fprintf(  stderr, "___Listener___\n");
    if(listener)
    {
        listener->DebugDump();
    }
    else
    {
        fprintf( stderr, "\tNO Listener defined.\n");
    }
}

#ifndef DO_SAUILIB
BaseSymbol * EW_Context::GetEnvisionObject()
{
    SharedMemory::lock shmLock;
    BaseSymbol *bs = NULL;
    if(m_name)
    {
        bs = TR_FindSymbol(m_name,m_envision_type );
    }
    return(bs);
}
#endif
EW_Context::EW_Context(const char * name, ev_type type, EW_TYPE ed_type)
: m_envision_type(type), m_editor_type(ed_type), m_name(NULL), m_session(NULL)
{
    m_name = SHStrDup(name);
    m_session = new AttributeArray();
}

void EW_Context::DebugDump()
{
    fprintf( stderr, "================== EW_Context::DebugDump: ======================\n");
    fprintf( stderr, "name: %s  ev_type:%s(%d) address: %p\n",
                m_name?m_name:"NULL", (char*)m_envision_type, m_editor_type, this);
}

void EW_Context::Rename(const char * newName)
{
    if(m_name)
    {
        delete [] m_name;
        m_name = NULL;
    }
    m_name =  SHStrDup(newName);
}

EW_Context::~EW_Context()
{
    if(m_name)
    {
        delete [] m_name;
        m_name = NULL;
    }
    m_editor_type = EW_BLANK_EDITOR;
    if(m_session)
    {
        delete m_session;
        m_session = NULL;
    }
}

EW_Context::EW_Context(EW_Context *other)
: m_name(NULL), m_editor_type(EW_BLANK_EDITOR), m_envision_type(EV_NOTHING), m_session(NULL)
{
    if(other)
    {
        m_name = SHStrDup(other->m_name);
        m_editor_type = other->m_editor_type;
        m_envision_type = other->m_envision_type;
        m_session = other->m_session;
    }
}

// Matches - matches the currently viewed contexts. We don't compare the session data
Boolean EW_Context::Matches(EW_Context* other)
{
    if(other)
    {
        return(m_envision_type == other->m_envision_type
               && m_editor_type == other->m_editor_type && m_name
               && other->m_name && strcmp(m_name, other->m_name) == 0);
    }
    return(False);
}

void EW_Context::AddSessionData(TaggedAttr* tagged)
{
    if(m_session)
    {
        m_session->SetAttribute(tagged);
    }
}

TaggedAttr* EW_Context::GetSessionData(int tag)
{
    if(m_session)
    {
        return(m_session->GetAttribute(tag));
    }
    return(NULL);
}


EW_Editor::EW_Editor(EW_LayoutManager *parent, const char ** icon_data_ptr,
                     EW_Context * ctx, EW_TYPE etype)
: EW_Element(EW_EDITOR_FTYPE, parent),
_context(ctx),
m_editior_type(etype),
_icon_data(icon_data_ptr),
m_has_title(0),
m_title_string(NULL),
#ifndef DO_SAUILIB
m_display_mode(ev_ShowValue),
#endif
m_has_resize(0)
{
}

EW_Editor::~EW_Editor()
{
    m_editior_type = EW_BLANK_EDITOR;
    _context = NULL;
}

void EW_Editor::SetTitleString(const char * str)
{
    if(m_title_string)
    {
        delete [] m_title_string;
        m_title_string = NULL;
    }
    if (str) m_title_string = SHStrDup(str);
}


EW_LayoutManager *EW_Editor::GetLayoutManager()
{
    return (EW_LayoutManager*)GetParent(EW_LAYOUTMAN_FTYPE);
}
EW_Application *  EW_Editor::GetApplication()
{
    EW_LayoutManager * lo = GetLayoutManager();
    if(lo){ return lo->GetApplication();}
    return NULL;
}


/********************************************************************************************************
*                                                 EW_FileDataSource
********************************************************************************************************/
EW_BaseDataSource::EW_BaseDataSource(const char * object_name, ev_type object_type)
: EW_DataSource(EW_BASE_SYMBOL_SOURCE), m_object_name(NULL), m_object_type(object_type)
{
    if(object_name){m_object_name = SHStrDup(object_name);}

#ifndef DO_SAUILIB
    SharedMemory::lock shmLock;
    _bs = NULL;
    if(m_object_name)
    {
        _bs = TR_FindSymbol(m_object_name,m_object_type );
    }
#endif

}

#ifndef DO_SAUILIB
EW_BaseDataSource::EW_BaseDataSource(BaseSymbol* bs)
: EW_DataSource(EW_BASE_SYMBOL_SOURCE), m_object_name(NULL), _bs(bs), m_object_type(EV_NOTHING)
{
    SharedMemory::lock shmLock;
    if(_bs)
    {
        m_object_name = SHStrDup(bs->GetName());
        m_object_type = bs->GetType();
    }
}
#endif

EW_BaseDataSource::~EW_BaseDataSource()
{
    if(m_object_name)
    {
        delete [] m_object_name;
        m_object_name = NULL;
    }
    m_object_type = EV_NOTHING;
#ifndef DO_SAUILIB
    _bs = NULL;
#endif
}

Boolean EW_BaseDataSource::Equals(EW_DataSource& other)
{
    if(other.instanceOf(EW_BASE_SYMBOL_SOURCE))
    {
        EW_BaseDataSource * bs = (EW_BaseDataSource*)&other;
        const char * other_bs_name = bs->GetName();
        ev_type other_type = bs->GetEvType();
        if(other_bs_name != NULL && m_object_name != NULL
           && other_type == m_object_type)
        {
            return(strcmp(other_bs_name, m_object_name) == 0);
        }
    }
    return(False);
}

/********************************************************************************************************
*                                                 EW_FileDataSource
********************************************************************************************************/

Boolean EW_FileDataSource::Equals(EW_DataSource& other)
{
    if(other.instanceOf(EW_FILENAME_SOURCE))
    {
        EW_FileDataSource * fs = (EW_FileDataSource*)&other;
        const char * other_file_name = fs->GetName();
        if(other_file_name != NULL && m_filename != NULL)
        {
            return(strcmp(other_file_name, m_filename) == 0);
        }
    }
    return(False);
}


EW_FileDataSource::EW_FileDataSource(const char * filename)
: EW_DataSource(EW_FILENAME_SOURCE), m_filename(NULL)
{
    m_filename = SHStrDup(filename);
}

EW_FileDataSource::~EW_FileDataSource()
{
    if(m_filename)
    {
        delete m_filename;
        m_filename = NULL;
    }
}


/********************************************************************************************************
*                                                 EW_Observer
********************************************************************************************************/

void EW_Observer::DebugDump()
{
    fprintf( stderr, "EW_Observer::DebugDump:\n");
    fprintf( stderr, "\tElement = 0x%0*tX\n", int(sizeof(uintptr_t)<<1), (uintptr_t)GetElement()); // 32_to_64_porting
    if(GetElement())
    {
        GetElement()->DebugDump();
    }
}
/////////////////////////////////////////// EW_Listener /////////////////////////////////////////

void EW_Listener::appendObserver(EW_Observer* ed)
{
    if(ed == NULL){return;}
    _observers.add_pointer_address(ed);
}

void EW_Listener::deleteObserver(int at)
{
    int num = NumObservers();
    if(at < 0 || num <= 0) return;
    if( at >= num) return;
    _observers.remove_pointer_address(at);
}

int EW_Listener::findObserver(EW_Observer* ob)
{
    int num = NumObservers();
    if(ob == NULL || num <= 0){return(-1);}

    for(int ii = 0; ii < num; ii++ )
    {
        EW_Observer * source = getObserver(ii);
        if(source == ob)
        {
            return(ii);
        }
    }
    return(-1);
}

EW_Observer * EW_Listener::getObserver(int at)
{
    int num = NumObservers();
    if(at < 0 || num <= 0) return(NULL);
    if( at >= num) return(NULL);
    return(_observers.get_pointer_address(at));
}
int EW_Listener::NumObservers()
{
    int num = _observers.get_last();
    // if last index was num, then return num+1
    // else return 0
    return(num>=0?num+1:0);
}

EW_Listener::EW_Listener(EW_Element * owner)
: _element(owner), _observers()
{
}

EW_Listener::~EW_Listener()
{
    /**
    *   \todo FIXME: call observers?
    */
    _observers.remove_all_pointers();
}


void EW_Listener::SendEvent(EW_Event * event)
{
    int num = NumObservers();
    EW_Element* from_element = GetOwner();
    for(int ii = 0; ii < num; ii++)
    {
        EW_Observer * ob = getObserver(ii);
        if(ob &&
           (ob->GetEventId() == event->GetEventId()
           || event->GetEventId() == EW_Event::EW_DESTROY_PENDING))
        {
            EW_Element * to_element = ob->GetElement();
            if (to_element) to_element->HandleEvent(event, from_element);
        }
    }
}

void EW_Listener::SendEvent(EW_Event::EW_EVENT_ID eventId)
{
    int num = NumObservers();
    EW_Element* from_element = GetOwner();

    for(int ii = 0; ii < num; ii++)
    {
        EW_Observer * ob = getObserver(ii);
        if(ob &&
           ( ob->GetEventId() == eventId
           || eventId == EW_Event::EW_DESTROY_PENDING))
        {
            EW_Element * to_element = ob->GetElement();
            if (to_element) to_element->HandleEvent(eventId, from_element);
        }
    }
}


//! adds or removes the first matching listener from the array
void EW_Listener::addListener( EW_Observer * ob )
{
    if(ob)
    {
        appendObserver(ob);
    }
}
void EW_Listener::removeListener( EW_Observer * ob)
{
    if(ob)
    {
        int at = findObserver(ob);
        deleteObserver(at);
    }
}

void EW_Listener::removeListener( EW_Element * element)
{
    if(element)
    {
        int num_observers = NumObservers();
        for(int ii = 0; ii < num_observers; ii++)
        {
            EW_Element * obs_element = NULL;
            EW_Observer * obs = getObserver(ii);
            if(obs && obs->GetElement() == element)
            {
                removeListener(obs);
            }
        }
    }
}



void EW_Listener::DebugDump()
{
    int num = NumObservers();
    fprintf( stderr, "=====================Begin observers=====================\n");
    fprintf( stderr, "EW_Listener::DebugDump: NumObservers = %d\n", num);
    for(int ii = 0; ii < num; ii++)
    {
        EW_Observer * obs = getObserver(ii);
        if(obs && obs->GetEventId() != EW_Event::EW_DESTROY_PENDING)
        {
            obs->DebugDump();
        }
    }
    fprintf( stderr, "=====================END observers=====================\n");
}

/********************************************************************************************************
*                                                 EW_BarEntry
********************************************************************************************************/
EW_BarEntry::~EW_BarEntry()
{
    _children.remove_all_pointers();
}

void EW_BarEntry::AddChild(EW_BarEntry * entry)
{
    if(entry == NULL){return;}
    _children.add_pointer_address(entry);
}
EW_BarEntry * EW_BarEntry::GetChild(int index)
{
    int num = NumChildren();
    if(index < 0 ||  num == 0 ) return(NULL);
    if( index >= num) return(NULL);
    return(_children.get_pointer_address(index));
}
int EW_BarEntry::NumChildren()
{
    return(_children.total_pointer_address());
}
void EW_BarEntry::DebugDump()
{
    EW_Element::DebugDump();
    fprintf( stderr, "EW_BarEntry::DebugDump\n");
}

// composite
EW_BarEntry::EW_BarEntry(EW_BarBase * parent, EW_FRAME_TYPE ftype, EW_BAR_ENTRY_TYPE entry_type, EW_ENTRY_ID entry_id)
: EW_Element(ftype, parent), _children(), m_entry_type(entry_type), m_entry_id(entry_id),m_usage(1)
{
}

// leaf
EW_BarEntry::EW_BarEntry(EW_BarEntry * parent, EW_FRAME_TYPE ftype, EW_BAR_ENTRY_TYPE entry_type, EW_ENTRY_ID entry_id)
: EW_Element(ftype, parent), _children(), m_entry_type(entry_type), m_usage(1), m_entry_id(entry_id)
{
}

void EW_BarEntry::GetEntryValues(EW_EntryValue **values, int *num_values)
{
    *values = NULL;
    *num_values = 0;
    if(IsComposite())
    {
        *num_values = NumChildren();
        EW_EntryValue* vptr = *values = new EW_EntryValue[*num_values];
        memset(vptr, 0, (*num_values) * sizeof(EW_EntryValue));

        for(int ii = 0 ; ii < (*num_values) ; ii++)
        {
            EW_BarEntry * entry  = GetChild(ii);
            if(entry)
            {
                Boolean sensitive = False;
                Boolean toggleSet = False;

                entry->GetEntry(&sensitive, &toggleSet);

                vptr[ii]._entry_id = entry->GetEntryId();
                vptr[ii]._entry_type = entry->GetEntryType();
                vptr[ii]._sensistive = sensitive;
                vptr[ii]._setToggle = toggleSet;
            }
        }
    }
}
void EW_BarEntry::SetEntryValues(EW_EntryValue *values, int num_values)
{
    int num = NumChildren();
    if(values && num_values > 0 && IsComposite() && num == num_values)
    {
        for(int ii = 0 ; ii < num; ii++)
        {
            EW_BarEntry * entry  = GetChild(ii);
            if(entry && entry->GetEntryId()==values[ii]._entry_id )
            {
                entry->SetEntry(values[ii]._sensistive, values[ii]._setToggle);

            }
        }
    }
}

int EW_BarEntry::FindChildIndex(EW_ENTRY_ID entry_id)
{
    int num = NumChildren();
    for(int ii = 0 ; ii < num ; ii++)
    {
        EW_BarEntry * entry  = GetChild(ii);
        if(entry && entry->GetEntryId() == entry_id)
        {
            return(ii);
        }
    }
    return(-1);
}


EW_BarEntry * EW_BarEntry::FindChild(EW_ENTRY_ID entry_id)
{
    int num = NumChildren();
    for(int ii = 0 ; ii < num ; ii++)
    {
        EW_BarEntry * entry  = GetChild(ii);
        if(entry && entry->GetEntryId() == entry_id)
        {
            return(entry);
        }
        if(entry->IsComposite())
        {
            EW_BarEntry * childEntry = entry->FindChild(entry_id);
            if(childEntry){return childEntry;}
        }
    }
    return(NULL);
}

// there are 4 types of composites
EW_BarEntryComposite * EW_BarEntry::GetHolder()
{
    EW_BarEntryComposite * composite = (EW_BarEntryComposite*)GetParent(EW_Element::EW_MENUSUB_FTYPE);
    if(composite == NULL)
    {
        composite = (EW_BarEntryComposite*)GetParent(EW_Element::EW_MENUBAR_FTYPE);
    }

	if(composite == NULL)
	{
		composite = (EW_BarEntryComposite*)GetParent(EW_Element::EW_TOOLBARSUB_FTYPE);
		if(composite == NULL)
		 {
			 composite = (EW_BarEntryComposite*)GetParent(EW_Element::EW_TOOLBAR_FTYPE);
		 }
	}
    return(composite);
}

EW_BarBase * EW_BarEntry::GetBarBase(EW_Element::EW_FRAME_TYPE ftype)
{
    EW_BarEntry * entry = this;
    EW_BarBase * base = (EW_BarBase*) entry->GetParent(ftype);
    while(base == NULL)
    {
        EW_BarEntry * parent_entry = (EW_BarEntry*) entry->GetParent(EW_UNDEFINED_FTYPE);
        if(parent_entry == NULL)
        {
            break;
        }
        entry = parent_entry;
        base = (EW_BarBase*) entry->GetParent(ftype);
    }
    return(base);
}

/********************************************************************************************************
*                                                 EW_BarEntryLeaf
********************************************************************************************************/

void EW_BarEntryLeaf::DebugDump()
{
    EW_BarEntry::DebugDump();
    fprintf( stderr, "EW_BarEntryLeaf::DebugDump: usageCount = %d\n", GetUsageCount());
    fprintf( stderr, "\tEntryId = %d, EntryType = %d, IsSensitive = %s\n",
             GetEntryId(), GetEntryType(), (IsSensitive()?"TRUE":"FALSE"));
}

EW_BarEntryLeaf::EW_BarEntryLeaf(EW_BarEntryComposite * holder, EW_FRAME_TYPE ftype, EW_BAR_ENTRY_TYPE entry_type,
                                 EW_ENTRY_ID entry_id)
: EW_BarEntry(holder, ftype, entry_type, entry_id)
{
}

/********************************************************************************************************
*                                                 EW_BarEntryComposite
********************************************************************************************************/
EW_BarEntryComposite::EW_BarEntryComposite(EW_BarBase * barBase, EW_FRAME_TYPE ftype,EW_ENTRY_ID bar_id)
: EW_BarEntry(barBase, ftype, BAR_ENTRY_CASCADE, bar_id)
{
}

// submenu
EW_BarEntryComposite::EW_BarEntryComposite(EW_BarEntryComposite * composite, EW_FRAME_TYPE ftype, EW_ENTRY_ID bar_id)
: EW_BarEntry(composite, ftype, BAR_ENTRY_CASCADE, bar_id)
{
}

EW_BarEntryComposite::~EW_BarEntryComposite()
{
}
void EW_BarEntryComposite::DebugDump()
{
    EW_BarEntry::DebugDump();
    int num = NumChildren();
    fprintf( stderr, "EW_BarEntryComposite::DebugDump: usageCount = %d NumChildren = %d\n",GetUsageCount(), num);
    fprintf( stderr, "\tEntryId = %d, EntryType = %d, IsSensitive = %s\n",
             GetEntryId(), GetEntryType(), (IsSensitive()?"TRUE":"FALSE"));

    for(int ii = 0; ii < num; ii++)
    {
        EW_BarEntry * entry = GetChild(ii);
        if(entry)
        {
            entry->DebugDump();
        }
    }
}

/********************************************************************************************************
*                                                 EW_BarBase
********************************************************************************************************/
EW_BarBase::EW_BarBase(EW_FRAME_TYPE ftype, EW_Application * parent)
:EW_Element(ftype, (EW_Element*)parent)
{

    //DebugDump();
}

void EW_BarBase::SetEntry(EW_ENTRY_ID container_id, EW_ENTRY_ID entry_id, Boolean setSensitive, Boolean setToggle)
{
    EW_BarEntryComposite *comp = FindHolder(container_id);
    if(comp)
    {
        EW_BarEntry * entry = comp->FindChild(entry_id);
        if(entry)
        {
            entry->SetEntry(setSensitive, setToggle);
        }
    }
}

void EW_BarBase::GetEntry( EW_ENTRY_ID container_id, EW_ENTRY_ID entry_id,
                               Boolean *setSensitive, Boolean *setToggle)
{
    EW_BarEntryComposite *comp = FindHolder(container_id);
    if(comp)
    {
        EW_BarEntry * entry = comp->FindChild(entry_id);
        if(entry)
        {
            entry->GetEntry(setSensitive, setToggle);
        }
    }
}

void EW_BarBase::SetEntry(EW_ENTRY_ID container_id, EW_ENTRY_ID entry_id, const char * valueString)
{
    EW_BarEntryComposite *comp = FindHolder(container_id);

     if(comp)
     {
         EW_BarEntry * entry = comp->FindChild(entry_id);
         if(entry)
         {
             entry->SetEntry(valueString);
         }
     }
}

void EW_BarBase::SetEntry(EW_ENTRY_ID container_id, EW_ENTRY_ID omb_id, EW_ENTRY_ID entry_id)
{
    EW_BarEntryComposite *comp = FindHolder(container_id);

    if(comp)
    {
        EW_BarEntry * entry = comp->FindChild(omb_id);
        if(entry)
        {
            entry->SetEntry(entry_id);
        }
    }
}
char * EW_BarBase::GetEntry(EW_ENTRY_ID container_id, EW_ENTRY_ID entry_id)
{
    EW_BarEntryComposite *comp = FindHolder(container_id);

    if(comp)
    {
        EW_BarEntry * entry = comp->FindChild(entry_id);
        if(entry)
        {
            return entry->GetEntry();
        }
    }
    return NULL;
}


EW_BarEntryComposite * EW_BarBase::FindHolder(EW_ENTRY_ID entry_id)
{
    int numBars = GetNumBars();
    for(int bar = 0; bar < numBars; bar++)
    {
        EW_BarEntryComposite * entry = GetHolder(bar);
        if(entry && entry->GetEntryId() == entry_id)
        {
            return(entry);
        }
    }
    return(NULL);
}


void EW_BarBase::addHolder(EW_BarEntryComposite * holder)
{
    if(holder == NULL){return;}
    _holders.add_pointer_address(holder);
}
EW_BarEntryComposite * EW_BarBase::getHolder(int index)
{
    int num = numHolders();
    if(index < 0 || num == 0) return(NULL);
    if( index >= num) return(NULL);
    return(_holders.get_pointer_address(index));
}
int EW_BarBase::numHolders()
{
    return(_holders.total_pointer_address());
}
EW_BarBase::~EW_BarBase()
{
    _holders.remove_all_pointers();
}
void EW_BarBase::DebugDump()
{
    EW_Element::DebugDump();
    int num = numHolders();

    fprintf( stderr, "EW_BarBase::DebugDump: numHolders = %d\n", num);

    for(int ii = 0; ii < num; ii++)
    {
        EW_BarEntryComposite * holder = getHolder(ii);
        if(holder)
        {
            holder->DebugDump();
        }
    }
}
/********************************************************************************************************
*                                                 EW_BarEntryFactory
********************************************************************************************************/
void EW_BarEntryFactory::DebugDump()
{
    fprintf( stderr, "\t\tEW_BarEntryFactory::DebugDump: \n");
}

/********************************************************************************************************
*                                                 Entry Fill Strategies
********************************************************************************************************/

void EW_FillByOrderStrategy::FillBarComposite(EW_BarBase * base, EW_BarEntryComposite * composite,
                                              EW_EntryConfig * configs, int num_entries,
                                              EW_BarEntryFactory * entryFactory)
{
    if(composite == NULL || configs == NULL || entryFactory == NULL)
    {
        return;
    }

    for(int entry=0; entry < num_entries; entry++)
    {
        if(configs[entry]._container_id == composite->GetEntryId())
        {
            EW_BarEntry * barEntry = entryFactory->CreateBarEntry(base, composite, &configs[entry]);
            composite->AddChild(barEntry);
        }
        else
        {
            // this is coded such that the child doesn't have to appear right after the nested cascade
            // in the config list
            EW_BarEntryComposite * nested = (EW_BarEntryComposite*)composite->FindChild(configs[entry]._container_id );
            if(nested && nested->IsComposite())
            {
                EW_BarEntry * barEntry = entryFactory->CreateBarEntry(base, nested, &configs[entry]);
                nested->AddChild(barEntry);
            }
        }
    }
}



/********************************************************************************************************
*                                                 EW_MenubarManager
********************************************************************************************************/
EW_MenubarManager::EW_MenubarManager( EW_Application * app, EW_BarEntryFactory * entryFactory )
: EW_BarBase(EW_MENUMANAGER_FTYPE, app),  m_entryFactory(entryFactory)
{
}

void EW_MenubarManager::DebugDump()
{
    EW_BarBase::DebugDump();
    fprintf( stderr, "EW_MenubarManager::DebugDump: \n");
    fprintf( stderr, "m_entryFactory(0x%0*tX)\n", int(sizeof(uintptr_t)<<1), (uintptr_t)m_entryFactory); // 32_to_64_porting

    if(m_entryFactory)
    {
        m_entryFactory->DebugDump();
    }
}

EW_MenubarManager::~EW_MenubarManager()
{
    if(m_entryFactory)
    {
        delete m_entryFactory;
        m_entryFactory = NULL;
    }
}



// menu bar was requested to popup a menu. Before popping it up,
// the menu bar must set all of the menu's sensitivity and value
// (if entry is a toggle). To do this, it must asks the application
void EW_MenubarManager::popUpEvent(EW_Event * event)
{
    if(event && event->GetEventId() == EW_Event::EW_MENU_POPUP_ID
       && event->GetDataType() == EW_BAR_ENTRY && event->GetData())
    {
        EW_BarEntry *barEntry = (EW_BarEntry *)event->GetData();
        EW_Application * app = (EW_Application*)GetApplication();
        if(app && barEntry && barEntry->IsComposite())
        {
            EW_EntryValue * values = NULL;
            int num_values = 0;

            // create a recordset for the bar's entry
            barEntry->GetEntryValues(&values, &num_values);
            if(values && num_values > 0)
            {
                // this is where the app decides what the values will be
               app->UpdateValues(values, num_values);

               // this is where the values get fed back to the widget toolkits
               barEntry->SetEntryValues(values, num_values);

               delete [] values;
               values = NULL;
            }
        }
    }
}

void EW_MenubarManager::selectEvent(EW_Event * event)
{
    if(event)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_14 ,0, "EW_MenubarManager::selectEvent got an event\n" );

        // fprintf(stderr, "EW_MenubarManager::selectEvent got an event\n");

        EW_Listener * listener = GetListener();
        if (listener)
        {
            listener->SendEvent(event);
        }
    }
}




/********************************************************************************************************
*                                                 EW_ToolbarManager
********************************************************************************************************/
EW_ToolbarManager::EW_ToolbarManager(EW_Application * app,  EW_BarEntryFactory * entryFactory)
: EW_BarBase(EW_TOOLBAR_MANAGER_FTYPE, app),  m_entryFactory(entryFactory)
{
}

EW_ToolbarManager::~EW_ToolbarManager()
{
    if(m_entryFactory)
    {
        delete m_entryFactory;
        m_entryFactory = NULL;
    }
}

void EW_ToolbarManager::selectEvent(EW_Event * event)
{
    if(event)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_14 ,0, "EW_ToolbarManager::selectEvent got an event\n" );
        //fprintf(stderr, "EW_ToolbarManager::selectEvent got an event\n");

        EW_Listener * listener = GetListener();
        if (listener)
        {
            listener->SendEvent(event);
        }
    }
}


/********************************************************************************************************
*                                                 EW_StatusbarManager
********************************************************************************************************/
EW_StatusbarManager::EW_StatusbarManager(EW_Application * app)
: EW_Element(EW_STATUSBAR_FTYPE, (EW_Element *)app)
{
    /// DebugDump();
}



/********************************************************************************************************
*                                                 EW_FormulabarManager
********************************************************************************************************/
EW_FormulabarManager::EW_FormulabarManager(EW_Application * app)
: EW_Element(EW_FORMULABAR_FTYPE, (EW_Element *)app)
{
    //DebugDump();
}



/// \todo can't we get rid of the parentWid at this level and move it to the EW_MotifApplication or EW_WxApplication?
EW_Application::EW_Application()
: EW_Element(EW_APPLICATION_FTYPE, NULL),
m_menubar_manager(NULL),
m_toolbar_manager(NULL),
m_statusbar_manager(NULL),
m_formulabar_manager(NULL),
m_layout(NULL),
m_editorfactory (NULL),
m_is_initialized(False)
{
    // DebugDump();
}
/// this function allow the application to define who gets to set and make
/// available the entry items
void EW_Application::UpdateStatus(const char * string)
{
    EW_StatusbarManager * statusbarManager = GetStatusbarManager();
    if(statusbarManager == NULL){return;}
    statusbarManager->UpdateStatus(string);
}

/// wrapper to the status bar's AlertStatus
void EW_Application::AlertStatus(const char * string)
{
    EW_StatusbarManager * statusbarManager = GetStatusbarManager();
    if(statusbarManager == NULL){return;}
    statusbarManager->AlertStatus(string);
}

EW_BarFillStrategy* EW_Application::createEntryFillStrategy()
{
    return(new EW_FillByOrderStrategy());
}


void EW_Application::finalize()
{
    if(m_is_initialized == False)
    {
        m_statusbar_manager = createStatusbarManager();
        m_formulabar_manager = createFormulabarManager();

        m_entry_bar_filler = createEntryFillStrategy();
        m_menubar_manager = createMenuManager();
        m_toolbar_manager = createToolbarManager();
        m_layout = createLayoutManager();

        m_is_initialized = True;
    }
}

void EW_Application::DebugDump()
{
    EW_Element::DebugDump();
    fprintf(stderr, "EW_Application::DebugDump  m_is_initialized = %d \n", m_is_initialized);

    fprintf(stderr, "m_menubar_manager(0x%0*tX) m_toolbar_manager(0x%0*tX) m_statusbar_manager(0x%0*tX) \n",
           int(sizeof(uintptr_t)<<1), (uintptr_t)m_menubar_manager, int(sizeof(uintptr_t)<<1), (uintptr_t)m_toolbar_manager, int(sizeof(uintptr_t)<<1),  (uintptr_t)m_statusbar_manager); // 32_to_64_porting

    fprintf(stderr, "m_formulabar_manager(0x%0*tX) \n",
            int(sizeof(uintptr_t)<<1), (uintptr_t)m_formulabar_manager); // 32_to_64_porting

    fprintf(stderr, "           ------------------   \n");
}

EW_Application::~EW_Application()
{
    if(m_menubar_manager)
    {
        delete m_menubar_manager;
        m_menubar_manager = NULL;
    }
    if(m_toolbar_manager)
    {
        delete m_toolbar_manager;
        m_toolbar_manager = NULL;
    }
    if(m_entry_bar_filler)
    {
        delete m_entry_bar_filler;
        m_entry_bar_filler = NULL;
    }
    if(m_statusbar_manager)
    {
        delete m_statusbar_manager;
        m_statusbar_manager = NULL;
    }
    if(m_formulabar_manager)
    {
        delete m_formulabar_manager;
        m_formulabar_manager = NULL;
    }
}

/**************************************************************************
*                       EW_EditorBuilder
**************************************************************************/
EW_EditorBuilder::EW_EditorBuilder(EDITOR_BUILDER_FUNC funcptr)
: m_build_function(funcptr)
{
}

EW_Editor * EW_EditorBuilder::run(EW_LayoutManager * lo, void * toolkit_data, EW_Context* context)
{
    EW_Editor* editor = NULL;
    if(m_build_function && context)
    {
        editor = (*m_build_function)(lo, toolkit_data, context);
    }
    return(editor);
}
/**************************************************************************
*                       EW_EditorFactory
**************************************************************************/

void EW_EditorFactory::appendBuilder(EW_EditorBuilder* builder)
{
    if(builder == NULL){return;}
    _builders.add_pointer_address(builder);
}

EW_EditorBuilder * EW_EditorFactory::getBuilder(int at)
{
    int num = numBuilders();
    if(at < 0 || num == 0 || at >= num) return(NULL);
    return(_builders.get_pointer_address(at));
}
int EW_EditorFactory::numBuilders()
{
    return(_builders.total_pointer_address());
}

EW_EditorFactory::EW_EditorFactory(int num_builders, EDITOR_BUILDER_FUNC* func_array)
: _builders()
{
    if(num_builders && func_array)
    {
        for(int ii = 0; ii < num_builders; ii++)
        {
            appendBuilder(new EW_EditorBuilder(func_array[ii]));
        }
    }
}

EW_EditorFactory::~EW_EditorFactory()
{
    _builders.remove_all_pointers();
}

void EW_EditorFactory::DebugDump()
{
    int num = numBuilders();

    fprintf( stderr, "\t\tEW_EditorFactory::DebugDump : numBuilders = %d\n", num);
}

EW_Editor *EW_EditorFactory::MakeEditor(EW_LayoutManager * lo, void * toolkit_data, EW_Context *context)
{
    // iterate through the builders. First one to return an editor wins
    if(context && numBuilders() > 0 && lo)
    {
        int max_builder = numBuilders();
        for(int ii = 0; ii < max_builder; ii++)
        {
            EW_EditorBuilder * builder = getBuilder(ii);
            if(builder)
            {
                EW_Editor * editor = builder->run(lo, toolkit_data, context);
                if(editor)
                {
                    return(editor);
                }
            }
        }
    }
    return(NULL);
}


const char* EwAxisName(EW_AXIS axis)
{
  switch (axis)
    {
    default:
    case EW_NORTH: return "North";
    case EW_WEST: return "West";
    case EW_SOUTH: return "South";
    case EW_EAST: return "East";
    case EW_CENTER: return "Center";
    }
}

const char* EwAxisChar(EW_AXIS axis)
{
  switch (axis)
    {
    default:
    case EW_NORTH: return "N";
    case EW_WEST: return "W";
    case EW_SOUTH: return "S";
    case EW_EAST: return "E";
    case EW_CENTER: return "C";
    }
}


// ####### #     #         #                                               #     #
// #       #  #  #         #          ##     #   #   ####   #    #   ##### ##   ##
// #       #  #  #         #         #  #     # #   #    #  #    #     #   # # # #
// #####   #  #  #         #        #    #     #    #    #  #    #     #   #  #  #
// #       #  #  #         #        ######     #    #    #  #    #     #   #     #
// #       #  #  #         #        #    #     #    #    #  #    #     #   #     #
// #######  ## ##  ####### #######  #    #     #     ####    ####      #   #     #ANAGER


EW_LayoutManager::EW_LayoutManager( EW_Element *parent )
  : EW_Element ( EW_LAYOUTMAN_FTYPE, parent)
{
}

EW_LayoutManager::~EW_LayoutManager()
{
}



void EW_LayoutManager::deleteTabEvent(EW_Element * element, EW_Event * event)
{
    if(event && element)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_14 ,0,"EW_LayoutManager::deleteTabEvent got an event\n");
       // fprintf(stderr, "EW_LayoutManager::deleteTabEvent got an event\n");

        EW_Listener * listener = GetListener();
        if (listener)
        {
            listener->SendEvent(event);
        }
    }
}
void EW_LayoutManager::selectTabEvent(EW_Element * element, EW_Event * event)
{
    if(event && element)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_14 ,0,"EW_LayoutManager::selectTabEvent got an event\n");
        //fprintf(stderr, "EW_LayoutManager::selectTabEvent got an event\n");

        EW_Listener * listener = GetListener();
        if (listener)
        {
            listener->SendEvent(event);
        }
    }
}
void EW_LayoutManager::menuTabEvent(EW_Element * element, EW_Event * event)
{
    if(event && element)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_14 ,0,"EW_LayoutManager::menuTabEvent got an event\n");
        //fprintf(stderr, "EW_LayoutManager::menuTabEvent got an event\n");

        EW_Listener * listener = GetListener();
        if (listener)
        {
            listener->SendEvent(event);
        }
    }
}

void EW_LayoutManager::dclickTabEvent(EW_Element * element, EW_Event * event)
{
    if(event && element)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_14 ,0,"EW_LayoutManager::dclickTabEvent got an event\n");
        //fprintf(stderr, "EW_LayoutManager::dclickTabEvent got an event\n");

        EW_Listener * listener = GetListener();
        if (listener)
        {
            listener->SendEvent(event);
        }
    }
}

void EW_LayoutManager::tabEvent(EW_Element * element, EW_Event * event)
{
    if(event && element)
    {
        TR_DEBUG0(SPEC_TOOL,BIT_14 ,0,"EW_LayoutManager::tabEvent got an event\n");
        //fprintf(stderr, "EW_LayoutManager::tabEvent got an event\n");

        EW_Listener * listener = GetListener();
        if (listener)
        {
            listener->SendEvent(event);
        }
    }
}







