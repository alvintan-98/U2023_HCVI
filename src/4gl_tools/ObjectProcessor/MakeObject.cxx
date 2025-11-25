// History:
//              08/31/06   JT  Rename Decision Table to Limit Table

#include <HPObj4Shm.hxx>
#include <object_load.hxx>
#include <EVO_ExternalRef.hxx>
#include <Levels.hxx>
#include <EVO_ExtIntf.hxx>
#include <PinState.hxx>
#include <SuspendState.hxx>
#include <WaferDescriptor.hxx>
#include <EVO_Search.hxx>
#include <EVO_ExprContext.hxx>
#include <HWT_Support.hxx>
#include <MemoryBitMap.hxx>
#include <PatternDebug.hxx>
#include <EVO_GDT.hxx>
#include <EVO_CTest.hxx>
#include <UTL_ApplicationLibrary.h>
#include <UTL_UTest.h>
#include <Log.hxx>
#include <UTL_Breakpoint.h>
#include <UTL_LimitTable.h>
#include <UNO_WaveformTable.h>
#include <UTL_ImmediateMode.h>
#include <UNO_Margin.h>
#include <UNO_DeviceSetup.h>
#include "ev_resource_kw.hxx"

using namespace std;

//------------------------------------------------------------------------------
BaseSymbol* MakeObject(HP_ObjectNode* node)
{
    if (node == NULL)
        return NULL;

    int     numNames = node->GetNumNames();
    string  names    = node->GetNames();
    int     line     = node->GetLineNumber();
    ev_type type     = node->GetEvType();
    string  body     = node->GetFullSyntaxString();

    if (type == EV_TI_PATTERN)
        body.clear();
    else if (node->HasInternalComments())
        body = node->GetFullObjectStringWithoutComments();

    // See if we already have an object with this name.
    // If there is more than one name, then we don't really know how the object
    // uses the names, so don't do the check.
    int            overlay = 1;
    ObjectProcess* op      = ObjectProcess::instance();
    BaseSymbol*    newObj  = op->chk_N_make_object(names.c_str(), numNames, type, line, node,
                                               overlay);

    // Set the base symbol pointer in the object node, and set the NextEvaObject link
    // in the previously created base symbol to point to the base symbol we just made.
    // This assume that the base symbols should be linked together in the order created by
    // this routine, with no link being set whenever this is the first object in the
    // object node list. Rather than storing the previous base symbol here as a static
    // local variable, I could retrieve it from the previous node in the ObjectList,
    // but if there is something wrong with that node that prevented us from creating
    // its base symbol, we would lose our link thread.
    static BaseSymbol* prevObject = NULL;

    // This is temporary so we can incrementally update each object to properly
    // maintain its dirty bit - as each object is completed the default for NeedsSave
    // in ev_type.info should be updated.
    if (overlay && newObj)
    {
        // Will set syntax if, and only if, newly created object (no request of
        // overlay) or RequestOverlay but must overlay.
        if (!newObj->IsRequestOverlay() || newObj->IsToOverlay())
        {
            newObj->SetSyntaxInfo(node->GetComment().c_str(), node->GetComment().size(),
                                  nullptr, 0, -1);

            ((HPObj4Shm*)node)->SetObjectPointer(newObj);
            if (node->GetPrevious() && prevObject)
            {
                prevObject->SetNextEvaObject(newObj);
                newObj->SetPrevEvaObject(prevObject);
            }
            prevObject = newObj;
        }
        else
            ((HPObj4Shm*)node)->SetObjectPointer(newObj);
    }
    return (newObj);
}

//==============================================================================
BaseSymbol* ObjectProcess::chk_N_make_object(const char*    the_names,
                                             int            the_num_names,
                                             ev_type        the_type,
                                             int            the_line,
                                             HP_ObjectNode* the_node,
                                             int&           the_overlay,
                                             const char*    the_filename)
{
    // can not create an applib object if the same name lib file is found
    // in search path due to file name conflict
    // this can happen when a new applib is added after test program is loaded
    if (the_type == EV_APPL_LIB && UTL_ApplicationLibrary::foundInSearchPath(the_names))
        return 0;

    BaseSymbol* obj = Lookup4DupObject(the_names, the_num_names, the_type,
                                       the_line, the_overlay, the_filename);

    if (obj == NULL)
    {
        if (!isLibraryLoadingOnly())
            obj = MakingObject(the_names, the_num_names, the_type, the_node);
        else
        {
            if ((the_type == EV_EXTERNAL_REF) || (the_type == EV_APPL_LIB))
                obj = MakingObject(the_names, the_num_names, the_type, the_node);
        }
        if (obj)
            obj->PutAioLoadFromFile(the_node->GetFilename().c_str());
    }
    else if ((the_type == EV_APPL_LIB || the_type == EV_LIMIT_TABLE)
             && obj->IsRequestOverlay() && obj->IsToOverlay())
        obj->PutAioLoadFromFile(the_node->GetFilename().c_str());
    else if ((obj->GetType() == EV_NULL_SYMBOL) && my_process && my_process->get_obj_load())
        my_process->AddingForRemake(the_node, obj, the_type,
                                    the_num_names, the_names);
    return obj;
} // ObjectProcess::chk_N_make_object */

//==============================================================================
ObjectProcess::NeedRemakeObject::NeedRemakeObject(void)
    : my_object(0)
    , my_ev_type(EV_NOTHING)
    , my_node(0)
    , my_num_names(0)
    , my_names(0)
{
} // ObjectProcess::NeedRemakeObject::NeedRemakeObject */

//------------------------------------------------------------------------------
ObjectProcess::NeedRemakeObject::NeedRemakeObject(HP_ObjectNode* the_node,
                                                  BaseSymbol*    the_object,
                                                  ev_type        the_type,
                                                  int            the_num_name,
                                                  const char*    the_names)
    : my_object(the_object)
    , my_ev_type(the_type)
    , my_node(the_node)
    , my_num_names(the_num_name)
    , my_names((the_names && the_names[0]) ? strdup(the_names) : 0)
{
} // ObjectProcess::NeedRemakeObject::NeedRemakeObject */

//------------------------------------------------------------------------------
ObjectProcess::NeedRemakeObject::~NeedRemakeObject(void)
{
    if (my_names)
        free(my_names);
    my_object    = 0;
    my_ev_type   = EV_NOTHING;
    my_node      = 0;
    my_num_names = 0;
    my_names     = 0;
} // ObjectProcess::NeedRemakeObject::~NeedRemakeObject */

//------------------------------------------------------------------------------
void ObjectProcess::RemakeObject(void)
{
    int total = my_object_list.get_last();
    for (int ii = total; ii >= 0; ii--)
    {
        NeedRemakeObject* obj = my_object_list[ii];
        if ((obj != NULL) && (obj->my_object && (obj->my_object->GetType() == EV_NULL_SYMBOL)))
        {
            InternalObjectValue iov(obj->my_object, obj->my_node,
                                    (obj->my_object)->GetExternalRef());
            BaseSymbol*         sym = MakingObject(obj->my_names, obj->my_num_names,
                                           obj->my_ev_type, obj->my_node, 1);
            iov.set_internal_value(sym);
        }
    }

    if (my_object_list.get_last() > total)
        cerr << "Hey, the list is growing" << endl;
} // ObjectProcess::RemakeObject */

//------------------------------------------------------------------------------
void ObjectProcess::AddingForRemake(HP_ObjectNode* the_node,
                                    BaseSymbol*    the_object,
                                    ev_type        the_type,
                                    int            the_num_names,
                                    const char*    the_names)
{
    NeedRemakeObject* obj = new NeedRemakeObject(the_node, the_object,
                                                 the_type, the_num_names,
                                                 the_names);
    if (obj)
        my_object_list.add_pointer_address(obj);
} // ObjectProcess::AddingForRemake */

//------------------------------------------------------------------------------
BaseSymbol* ObjectProcess::Lookup4DupObject(const char* the_names,
                                            int         the_num_names,
                                            ev_type     the_type,
                                            int         the_line,
                                            int&        the_overlay,
                                            const char* the_filename)
{
    switch (the_type)
    {

    case EV_APPL_LIB:
    {
        // During syntax check and not the loading of all libraries
        if (!isLibraryLoadingOnly() && is_syntax_checked())
        {
            return NULL;
        }
    }
    } // switch

    return Lookup4Duplicate(the_names, the_type, the_line, the_overlay,
                            the_filename);
} // ObjectProcess::Lookup4SpecialObject */

//------------------------------------------------------------------------------
BaseSymbol* ObjectProcess::MakingSpecialObject(const char*    the_names,
                                               int            the_num_names,
                                               ev_type        the_type,
                                               HP_ObjectNode* the_node,
                                               int            the_remake)
{
    TR_DEBUG5(EXTERNAL_REF, BIT_8, 0, "MakingSpecialObject( Name<%s>, Num<%d>, "
                                      "Type<%s>, Node<%x>, Remake<%d> )",
              EV_NS(the_names),
              the_num_names, EV_NS(ev_GetTypeStr(the_type)), the_node,
              the_remake);

    switch (the_type)
    {
    case EV_TEST_PROG:
    {
        // I don't really need to do this, but it let's me retrieve it for
        // later for debug purposes.
        if (the_names)
            EV_CURTP->SetProgName(the_names);
        return (EVO_ExternalRef::removing_object(TR_FindSymbol(EVO_TestProgData::TestProgDataName,
                                                               EV_TEST_PROG)));
    }


    case EV_SHARED_SUBFLOW:
    {
        EVO_SubFlow* subflow = new (BASE_SHMINFO) EVO_SubFlow(the_names);
        // this is the object that carries the name
        return (subflow->GetSharedSubFlow());
    }

    case EV_TESTGROUP:
    case EV_CTESTGROUP:
    {
        EVO_FlowNode* flownode = new (BASE_SHMINFO) EVO_FlowNode(the_type, the_names);
        return (flownode->GetSharedFlowNode());
    }

    case EV_EXTERNAL_REF:
        return (new (BASE_SHMINFO) EVO_ExternalRef());

    case EV_APPL_LIB:
        return (new (BASE_SHMINFO) UTL_ApplicationLibrary(the_names, the_node->GetFilename().c_str() ));

    default: // not a top-level type or not yet supported
        break;
    } // switch

    return NULL;
} // ObjetProcess::MakingSpecialObject */

//------------------------------------------------------------------------------
BaseSymbol* ObjectProcess::creatingObject(const char* the_names,
                                          ev_type     the_type)
{
    switch (the_type)
    {
    case EV_LOG:
        return (new (BASE_SHMINFO) EVO_Log((char*)the_names));
    case EV_SEARCH:
        return (new (BASE_SHMINFO) EVO_Search((char*)the_names));
    }

    return ObjectProcess::ObjectCreation(the_names, the_type);
}

#include "MakeObjectCase.hxx"
//==============================================================================
