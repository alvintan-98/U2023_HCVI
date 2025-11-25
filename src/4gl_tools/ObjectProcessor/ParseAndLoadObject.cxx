#include "include/object_load.hxx"
#include "include/symtab.hxx"
#include "include/PatternMap.hxx"
#include "include/EV_Comm.hxx"
#include "include/TestProg.hxx"
#include "4gl_tools/ObjectProcessor/BaseSymbolLoadVisitor.h"
/* Parse and Load Objects

  Description:

    This program is compiled in two different contexts to implement two different parsers.
    One context is EV_TOOLS in which the ObjectProcessor's parser is created.  The other
    context is EXEC_TOOLS in which the parser that lives in the executive tools is
    created.

  History:

    3/12/04   rrvt  Added a keyword hash table to the parse process so that error logic will
                    be able to find the actual source strings for keywords and descriptive
                    text for lexical tokens.

                    Modified the functions that parse the objects to do initialization and
                    reporting of errors in a different manner, see the ErrorMgmt module for
                    details.

*/
#if LEGACY_ASCII
#include <yy_errst.h>
#include <aio_yy_err.tbl>

#include <PatternMap.hxx>

int aio_lineno;

#if defined(PHASE_EV_TOOLS)
#include "yy_object_ref.hxx"
#elif defined(PHASE_EXEC_TOOLS)
#include "yy_extRef_lexer.hxx"
#include "yy_extRef_parser.hxx"
#endif

#include "aioKeywordTable.hxx"
#include "ev_resource_kw.hxx"
#include "UTL_ApplicationLibrary.h"
#include "SourceInfo.hxx"
#include "4gl_tools/ObjectProcessor/BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "program_data/BaseObject.h"


// Local Functions


static boolean LoadingObject(BaseSymbol* the_obj, boolean the_useAioWrapper,
                             const EV_RefString& the_name, ev_type the_type, boolean the_partial);


#include <PatternExtRef.hxx>

//------------------------------------------------------------------------------
boolean LoadingObject(BaseSymbol*         the_obj,
                      boolean             the_useAioWrapper,
                      const EV_RefString& the_name,
                      ev_type             the_type,
                      boolean             the_partial)
{
    // This should be temporary for those objects not yet converted to
    // remove the aio wrapper. This is controlled by a column in ev_type.info.
    if (the_useAioWrapper)
    {
#if defined(PHASE_EV_TOOLS)
        // if anonymous utest/ctest, use its flow node name because named utest/ctest
        // became anonymous and their name is used as the flow node name
        const char* name = (the_name.isEmpty() && (the_type == EV_UTEST || the_type == EV_CTEST)
                                ? the_obj->GetDisplayName()
                                : (const char*)the_name);

        EVA_Object* obj  = EVA_ObjectList::instance()->Find(name);
        boolean     stat = FALSE;
        ErrorMgmt   errorMgmt("Loading Object");
        if (obj)
        {
            if (the_partial)
                switch (the_type)
                {
                case EV_TEST_PROG:
                    stat = ((EVA_TestProg*)obj)->LoadAdapterBoard(the_partial);
                    // setup search paths
                    ((EVA_TestProg*)obj)->SetupSearchPaths();
                    break;

                case EV_UTEST:
                    stat = ((UNA_UTest*)obj)->SetExecObj(the_obj);
                    break;
                }
            else
            {
                ErrorMgmt::SetFileName(obj->GetAsciiFile());
                ErrorMgmt::SetLineNumber(obj->GetAsciiLineNo());
                std::shared_ptr<ProgramData::BaseObject> baseObject = stgcore::ObjectProcessor::GetBaseObjectForBaseSymbol(the_obj);
                if (!the_obj->IsLoaded() && baseObject)
                {
                    stgcore::ObjectProcessor::BaseSymbolLoadVisitor visitor(the_obj);
                    baseObject->accept(visitor);
                }
                if (!the_obj->IsLoaded())
                    stat = obj->Load();
            }
        }

        // check to see if there were loading errors
        if (errorMgmt.errorCount())
        {
            the_obj->SetParsedWithErrors();
            stat = FALSE;
        }
        return stat;
#endif
    }

    return the_obj->ParseAndLoad();
}


boolean ParseOnly(BaseSymbol* obj)
{
    if ((obj == NULL) || obj->IsLoaded())
        return TRUE;
    if (obj->ParsedWithErrors())
        return FALSE;

    string  name     = obj->GetName() ?: "";
    ev_type type_val = obj->GetType();
    int     line     = obj->GetEvaLineNumber();

    if (type_val == EV_NULL_SYMBOL)
        type_val = ((EVO_NullSymbol*)obj)->GetOldType();
    if (type_val == EV_TEST_PROG)
        name = EV_CURTP->GetProgName() ?: "";

    boolean stat = TRUE;

    if (stat)
    {
        if (!obj->IsParsed())
        {
            if ((obj->GetType() == EV_APPL_LIB) && obj->IsRequestOverlay() && obj->IsToOverlay())
                ((UTL_ApplicationLibrary*)obj)->destroy4overlay();

            bool err = false;

            // TODO: Move this check somewhere useful
            if (err && ObjectProcess::get_revision_number() != atof(ObjectProcess::SyntaxVersion))
            {
                char rev[32];
                snprintf(rev, 32, "%g", ObjectProcess::get_revision_number());
                if (!strchr(rev, '.'))
                    strcat(rev, ".0");
                char buf[512];
                snprintf(buf, 512, "The test program you are loading is at ASCII "
                                   "syntax revision %s but the current syntax revision is %s. "
                                   "The previous parse error for object '%s' may be due to using "
                                   "syntax that is not supported in this syntax revision.",
                         rev, ObjectProcess::SyntaxVersion, obj->GetFullName());
                tr_error_handler(EVERROR, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                                 __FILE__, __LINE__, buf);
            }
        }
        return stat; // Parsing only so don't load
    }
    return stat;
}

//------------------------------------------------------------------------------
boolean ParseAndLoad(BaseSymbol* obj, boolean useAioWrapper,
                     boolean the_parse_only, boolean the_partial)
{
    if ((obj == NULL) || obj->IsLoaded())
        return TRUE;

    if (obj->ParsedWithErrors())
        return FALSE;

    if (the_parse_only || ObjectProcess::is_parse_only())
    {
        return FALSE;
    }

    if ((obj->GetType() == EV_APPL_LIB) && obj->IsRequestOverlay() && obj->IsToOverlay())
        ((UTL_ApplicationLibrary*)obj)->destroy4overlay();

    EV_RefString name(obj->GetName());
    ev_type      type_val = obj->GetType();
    // EV_RefString file(obj->GetAioLoadFromFilename());

    if (type_val == EV_NULL_SYMBOL)
        type_val = ((EVO_NullSymbol*)obj)->GetOldType();
    if (type_val == EV_TEST_PROG)
        name = EV_CURTP->GetProgName();

    if (!the_partial && type_val != EV_EXTERNAL_REF)
    {
        static int total_loaded = 0;
        total_loaded++;
        notify_load_progression(name, type_val, total_loaded,
                                ObjectProcess::get_total_objects());
    }

    boolean stat = TRUE;
    // For pattern, need ExternalRef for the information.
    if ((type_val == EV_TI_PATTERN) && (obj->GetExternalRef() == NULL))
    {
        tr_error_handler(EVERROR, EV_OBJLOAD, TR, "LOAD_PATTERN_MISS_EXTREF", 0,
                         __FILE__, __LINE__, name.getSafeString());
        obj->SetLoaded();
        stat = FALSE;
    }

    // If a syntax check, Pattern will not be loaded unless request is made, this
    // is done to reduce the check time.
    // boolean do_loading = TRUE;

    if (((type_val == EV_TI_PATTERN) || ((type_val == EV_NULL_SYMBOL) && (((EVO_NullSymbol*)obj)->GetOldType() == EV_TI_PATTERN))) && (ObjectProcess::is_syntax_checked() && !ObjectProcess::is_syntaxNpattern_checked()))
    {
        // do_loading = FALSE;
        stat = FALSE;
    }

    if (stat)
    {
        if (stat && !obj->IsLoaded())
            stat = LoadingObject(obj, useAioWrapper, name, type_val,
                                 the_partial)
                   && stat;
    }

    return stat;
}

bool PreTranslationError::ignoreErrs     = false;
bool PreTranslationError::hasIgnoredErrs = false;

//------------------------------------------------------------------------------
void ParseAndLoadPreTranslation(BaseSymbol* obj, bool useAioWrapper)
{
    // to ignore errors during the first loading of SubFlow/TestGroup
    PreTranslationError ignore;

    ParseAndLoad(obj, useAioWrapper, false, false);

    // clear the parsed flag if any errors are ignored
    // so it can be reparsed to generate errors when no translation is done
    if (PreTranslationError::hasIgnoredErrors() && obj->IsParsed())
        obj->ResetParsed();
}

//------------------------------------------------------------------------------
void DeleteUNAObject(const char* name)
{
    EVA_Object* obj = EVA_ObjectList::instance()->Find(name);
    if (!obj)
        return;

    // delete flow nodes as well
    if (obj->GetObjType() == EV_SHARED_SUBFLOW)
        ((EVA_SubFlow*)obj)->DeleteNodes();

    delete obj;
}
//------------------------------------------------------------------------------
bool PostLoadCTestGroup(BaseSymbol* subflow, void* evaSubflow)
{
    return ((EVA_SubFlow*)evaSubflow)->LoadCTestGroup((EVO_SubFlow*)subflow);
}

//------------------------------------------------------------------------------
bool PostLoadUTest(BaseSymbol* flownode, void* evaFlownode)
{
    return ((EVA_FlowNode*)evaFlownode)->ProcessUTest((EVO_FlowNode*)flownode);
}
//------------------------------------------------------------------------------
bool PostLoadSerMap(BaseSymbol* loadboard, void* evaLoadboard)
{
    return ((EVA_Loadboard*)evaLoadboard)->LoadSerialMap((Loadboard*)loadboard);
}

//------------------------------------------------------------------------------
bool PostLoadTestGroup(void* objMap)
{
    return EVA_SubFlow::LoadInheritedTestGroups(objMap);
}
#if defined(PHASE_EV_TOOLS)
// use this version as a temporary replacement for
//   EVA_Object *EVA_InfoEntry::GetAsciiEvaPtr(int do_cpp)
EVA_Object* ParseAndLoad(const char* name, boolean the_parse)
{
    BaseSymbol* obj = TR_FindSymbol(name);
    if (obj)
        ParseAndLoad(obj, TRUE, the_parse, FALSE);

    return EVA_ObjectList::instance()->Find(name);
}
#endif

// CLASS IMPLEMENTATION ********************************************************
#endif  //LEGACY_ASCII
class AutoGenerateSubFlow
{
public:
    AutoGenerateSubFlow(void);
    ~AutoGenerateSubFlow(void);

    void create_OnReset(void);
    void create_OnRunTimeError(void);
    void create_DefaultBin(void);

private:
    BaseSymbol* get_bin(const char the_name[]);
    BaseSymbol* get_subflow(const char the_name[], BaseSymbol* the_bin);
    int         get_subflow(evo_flow_entry_point the_entry,
                            VIntArray&           the_flow_index);
    void        create_subflow(const char           the_bin_name[],
                               const char           the_flow_name[],
                               evo_flow_entry_point the_entry);

    BaseSymbol** my_flows;
    int          my_total;
}; // class AutoGenerateSubFlow */
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void CreateSubFlow(boolean the_production)
{
    AutoGenerateSubFlow generate;
    generate.create_OnReset();
    if (the_production)
        generate.create_OnRunTimeError();
    generate.create_DefaultBin();
} // CreateSubFlow */
// CLASS IMPLEMENTATION ********************************************************
AutoGenerateSubFlow::AutoGenerateSubFlow(void)
    : my_flows(0)
    , my_total(0)
{
    SharedMemory::lock shmLock;

    // get number of EVO_FLOW in the test program.
    int num_of_flows = TR_GetNumOfNames(EV_NEW_FLOW);
    if (num_of_flows <= 0)
        return;

    // get a list of EVO_FLOW objects to check for OnReset subflow
    my_flows = new BaseSymbol*[num_of_flows];
    memset(my_flows, 0, sizeof(BaseSymbol*) * num_of_flows);
    my_total = EV_GetObjectPtrList(my_flows, num_of_flows, EV_NEW_FLOW);
} // AutoGenerateSubFlow::AutoGenerateSubFlow */

//------------------------------------------------------------------------------
AutoGenerateSubFlow::~AutoGenerateSubFlow(void)
{
    if (my_flows)
        delete[] my_flows; // delete the temp flow list
    my_flows = 0;
    my_total = 0;
} // AutoGenerateSubFlow::~AutoGenerateSubFlow */

//------------------------------------------------------------------------------
void AutoGenerateSubFlow::create_OnReset(void)
{
    const char*          BIN_NAME  = "evResetBin";
    const char*          FLOW_NAME = "evDefaultReset";
    evo_flow_entry_point ENTRY_PT  = EVOF_ON_RESET;

    create_subflow(BIN_NAME, FLOW_NAME, ENTRY_PT);
} // AutoGenerateSubFlow::create_OnReset */

//------------------------------------------------------------------------------
void AutoGenerateSubFlow::create_OnRunTimeError(void)
{
    const char*          BIN_NAME  = "evRunTimeErrorBin";
    const char*          FLOW_NAME = "evDefaultRunTimeErrorFlow";
    evo_flow_entry_point ENTRY_PT  = EVOF_ON_RUNTIME_ERROR;

    create_subflow(BIN_NAME, FLOW_NAME, ENTRY_PT);
} // AutoGenerateSubFlow::create_OnRunTimeError */

//------------------------------------------------------------------------------
void AutoGenerateSubFlow::create_DefaultBin(void)
{
    const char* BIN_NAME = "evDefaultBin";
    get_bin(BIN_NAME);
}

//------------------------------------------------------------------------------
BaseSymbol* AutoGenerateSubFlow::get_bin(const char the_name[])
{
    EVO_Bin* bin = (EVO_Bin*)TR_FindSymbol(the_name, EV_BIN);

    if (bin == NULL) // bin is not yet created
    {
        // diana, spr103167 - if there was a reference to this auto-generated
        // evResetBin in the eva file, then there is a EVO_NullSymbol with that name
        // whose old type is EV_NOTHING. We need to change the old type to EV_BIN if we
        // want the ancestors to treat this like an overlay and replace their
        // references with the new one.
        EVO_NullSymbol* nullSym = (EVO_NullSymbol*)TR_FindSymbol(the_name, EV_NULL_SYMBOL);
        if (nullSym != NULL && nullSym->GetOldType() == EV_NOTHING)
            nullSym->SetOldType(EV_BIN);

        bin = new (BASE_SHMINFO) EVO_Bin(the_name);
        EV_CURTP->AppendObjectInEva(bin);
        bin->PutHWBin(0);
        bin->SetBinType(EVB_FAIL);
        bin->PutXColorMapIndex(2); // make the bin 'red'
    }                              // if bin

    return ((BaseSymbol*)bin);
} // AutoGenerateSubFlow::get_bin */

//------------------------------------------------------------------------------
BaseSymbol* AutoGenerateSubFlow::get_subflow(const char  the_name[],
                                             BaseSymbol* the_bin)
{
    EVO_SharedSubFlow* shared  = (EVO_SharedSubFlow*)TR_FindSymbol(the_name,
                                                                  EV_SHARED_SUBFLOW);
    EVO_SubFlow*       subflow = (shared ? shared->GetSubFlow(0) : NULL);
    if (subflow == NULL)
    {
        subflow = new (BASE_SHMINFO) EVO_SubFlow(the_name);
        EV_CURTP->AppendObjectInEva(subflow->GetSharedSubFlow());
    }

    if (subflow && (subflow->GetNumberOfNodes() <= 0))
    {
        EVO_FlowNode* flownode = new (BASE_SHMINFO) EVO_FlowNode;
        flownode->UpdateName();
        flownode->PutExecuteObj(the_bin);
        subflow->PutFlowNode(flownode);
        subflow->SetStartState(0);
    }
    return ((BaseSymbol*)subflow);
} // AutoGenerateSubFlow::get_subflow */

//------------------------------------------------------------------------------
int AutoGenerateSubFlow::get_subflow(evo_flow_entry_point the_entry,
                                     VIntArray&           the_flow_index)
{
    int index = 0;
    for (int ii = 0; ii < my_total; ii++)
    {
        EVO_SubFlow* subflow
            = ((EVO_Flow*)my_flows[ii])->GetEntryPoint(the_entry);
        if (subflow == NULL)
        {
            the_flow_index[index] = ii;
            index++;
        } // if
    }     // for
    return index;
} // AutoGenerateSubFlow::get_subflow */

//------------------------------------------------------------------------------
void AutoGenerateSubFlow::create_subflow(const char           the_bin_name[],
                                         const char           the_flow_name[],
                                         evo_flow_entry_point the_entry)
{
    SharedMemory::lock shmLock;
    VIntArray          index;
    int                total = get_subflow(the_entry, index);
    if (total <= 0)
        return;

    EVO_SubFlow* subflow = (EVO_SubFlow*)get_subflow(the_flow_name, get_bin(the_bin_name));

    for (int ii = 0; ii < total; ii++)
        ((EVO_Flow*)my_flows[index[ii]])->PutEntryPoint(subflow, the_entry);
} // AutoGenerateSubFlow::create_subflow */


//------------------------------------------------------------------------------
void ObjectProcessorCleanup(int the_tr_cleanup, int the_show_summary,
                            int the_show_extref, int the_crash)
{
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    if (the_crash != 0 && tryShmLock) // shared memory is viable
    {
        EV_Comm_Container* commholder = EV_CURTP->GetCommContainer(); // 88214 10/8/04 VG
        if (commholder)
            commholder->broadcast(EV_DISCONNECT, EV_END_ACTIONS, -1, -1);
    }
    ObjectProcess::done(the_show_summary, the_show_extref);
} // ObjectProcessorCleanup */

//------------------------------------------------------------------------------
boolean NullSymbolLookupWarning(void)
{
    int total = TR_GetNumOfNames(EV_NULL_SYMBOL);
    if (total > 0)
    {
        BaseSymbol** nodes = new BaseSymbol*[total];
        memset(nodes, 0, sizeof(BaseSymbol*) * total);
        int          result = EV_GetObjectPtrList(nodes, total, EV_NULL_SYMBOL);
        EV_RefString err;

        //
        // Get list of pattern maps
        int num_of_pattern_maps = TR_GetNumOfNames(EV_PATTERN_MAP);
        if (num_of_pattern_maps <= 0)
        {
            if (nodes)
                delete[] nodes;
            return 0;
        }
        BaseSymbol** my_pattern_maps = new BaseSymbol*[num_of_pattern_maps];
        memset(my_pattern_maps, 0, sizeof(BaseSymbol*) * num_of_pattern_maps);
        int my_total = EV_GetObjectPtrList(my_pattern_maps, num_of_pattern_maps, EV_PATTERN_MAP);

        for (int ii = 0; ii < result; ii++)
        {
            //
            // Some pattern objects may still be null at this point because expression-based
            // patterns won't be resolved until utlrt. Search the pattern maps to see whether
            // this symbol exists in any of them.
            EVO_NullSymbol* sym          = (EVO_NullSymbol*)nodes[ii];
            bool            foundPattern = false;
            for (int patmap_idx = 0; patmap_idx < num_of_pattern_maps; patmap_idx++)
            {
                EVO_PatternMap* pattern_map = static_cast<EVO_PatternMap*>(my_pattern_maps[patmap_idx]);
                if (pattern_map->FindPattern(sym->GetFullName()) != -1)
                {
                    foundPattern = true;
                    break;
                }
            }
            if (foundPattern == true)
                continue;

            // Hack. As part of PatternSetup load I create and
            // later destroy pattern map objects. Since there doesn't
            // seem to be any way to remove them entirely from
            // the symbol table, the deleted objects show up as
            // null symbols. Just ignore them here.
            if (sym && sym->GetOldType() == EV_PATTERN_MAP)
                continue;
            err.concatSprintf("\t%s\n", sym->GetFullName());
        }
        if (nodes)
            delete[] nodes;

        delete[] my_pattern_maps;

        if (!err.isEmpty())
            tr_error_handler(ERR_ADVISORY, EV_OBJLOAD, TR, "ERROR_2_STR",
                             0, __FILE__, __LINE__,
                             "The following objects are used in the program but no definition:",
                             (const char*)err);
    }

    return TRUE;
} // NullSymbolLookupWarning */

//==============================================================================
