#include "ObjectProcessorUtils.h"
#include "program_data/Field.h"
#include "program_data/ObjectReference.h"
#include "program_data/BaseObject.h"
#include "converters/convertEvType.h"
#include "converters/convertBaseObject.h"
#include "ProgramDataObjectFactory.h"
#include "BaseSymbolLoadVisitor.h"
#include "symtab.hxx"
#include "include/PrivacyEnum.h"
#include <sstream>
#include "include/UTLErrorHandler.hxx"

using namespace std;

namespace stgcore { namespace ObjectProcessor {
//
// Load the common members of a BaseSymbol from the BaseObject structure
void LoadBaseSymbol(const ProgramData::BaseObject& programDataBaseObject, BaseSymbol* baseSymbol)
{
    if (programDataBaseObject.sourceLocation)
        ErrorMgmt::SetSourceLocation(*programDataBaseObject.sourceLocation);

    if (programDataBaseObject.comment)
        baseSymbol->PutComment(programDataBaseObject.comment->c_str());

    if (programDataBaseObject.privacy)
        baseSymbol->SetUserPrivacy(ProgramData::convert(*programDataBaseObject.privacy));

    if (programDataBaseObject.metadata)
        baseSymbol->SetSyntaxString(programDataBaseObject.metadata->c_str());

    if (programDataBaseObject.sourceFile)
        baseSymbol->PutAioLoadFromFile(programDataBaseObject.sourceFile->c_str());
}

//
// Copy the common members of a BaseSymbol into a BaseObject structure
void SaveBaseSymbol(const BaseSymbol* baseSymbol, ProgramData::BaseObject& programDataBaseObject)
{
    const char* name = baseSymbol->GetName();
    if (name != nullptr)
        programDataBaseObject.name = name;

    const char* comment = baseSymbol->GetComment();
    if (comment != nullptr)
        programDataBaseObject.comment = comment;

    // Only write if not set to the default value of Inherit
    if (baseSymbol->GetUserPrivacy() != stgcore::Privacy::Inherit)
        programDataBaseObject.privacy = ProgramData::convert(baseSymbol->GetUserPrivacy());

    const char* metadata = baseSymbol->GetSyntaxString();
    if (metadata != nullptr)
        programDataBaseObject.metadata = metadata;
}

BaseSymbol* GetReferencedObject(const ProgramData::ObjectReference& reference, bool optionallyLoad, bool optionallyCreateForwardReference)
{
    BaseSymbol* rval           = nullptr;
    ev_type     reference_type = EV_NOTHING;

    if (reference.unisonType)
        reference_type = ProgramData::convertToEvType(*reference.unisonType);

    if (reference.name)
    {
        rval = TR_FindSymbol(reference.name->c_str(), reference_type);

        if (rval == nullptr && optionallyCreateForwardReference)
        {
            // Check for the name under all ev_types. It may already have been created as a ForwardRef
            rval = TR_FindSymbol(reference.name->c_str());

            // TODO: Remove this exception or replace it with a legit error message.
            // if (rval && rval->GetType() != EV_NOTHING)
            //     throw runtime_error("GetReferencedObject warning: " + *reference.name + " already exists as an object of the wrong type. " + ev_type_to_string(reference_type) + " != " + ev_type_to_string(rval->GetType()));

            if (rval == nullptr)
                rval = (BaseSymbol*)new (BASE_SHMINFO) EVO_NullSymbol(reference.name->c_str(), EV_NOTHING);
        }
    }
    else if (reference.reference)
        rval = AsciiIOObjectRegistry::instance().getAndOptionallyCreateBaseSymbol(*reference.reference);

    // Load the BaseSymbol object if requested
    if (optionallyLoad && rval && !rval->IsLoaded())
    {
        std::shared_ptr<ProgramData::BaseObject> baseObject = AsciiIOObjectRegistry::instance().getBaseObject(rval);
        if (baseObject)
        {
            BaseSymbolLoadVisitor visitor(rval);
            baseObject->accept(visitor);
        }
    }
    return rval;
}

BaseSymbol* GetReferencedObject(const std::shared_ptr<ProgramData::BaseObject>& baseObject)
{
    return AsciiIOObjectRegistry::instance().getBaseSymbol(baseObject);
}

std::shared_ptr<ProgramData::BaseObject> GetBaseObjectForBaseSymbol(const BaseSymbol* baseSymbol)
{
    return AsciiIOObjectRegistry::instance().getBaseObject(baseSymbol);
}

std::shared_ptr<ProgramData::BaseObject> GetBaseObjectFromName(const std::string& name)
{
    return AsciiIOObjectRegistry::instance().getBaseObject(name);
}

ProgramData::ObjectReference GetReferenceToBaseSymbol(const BaseSymbol* baseSymbol, bool setReference)
{
    ProgramData::ObjectReference reference;
    if (baseSymbol)
    {
        try
        {
            reference.unisonType = ProgramData::convertToUnisonType(baseSymbol->GetType());
        }
        catch (std::exception&)
        {
        }
        const char* name = baseSymbol->GetName();
        if (!setReference && name)
            reference.name = name;
        else
            reference.reference = ProgramDataObjectFactory::instance().GetProgramDataObject(baseSymbol);
    }
    return reference;
}

void ObjectProcessorAdvisory(const char* formatString, ...)
{

    static char buffer[1024];
    buffer[0] = '\0';
    va_list args;
    va_start(args, formatString);
    vsnprintf(buffer, 1024, formatString, args);
    va_end(args);

    std::string rval = "Warning: ";
    rval += buffer;

    UTL_ReportError(UTL_ERR_GENERIC_WARNING, buffer);
}

void ObjectProcessorError(const char* formatString, ...)
{

    static char buffer[1024];
    buffer[0] = '\0';
    va_list args;
    va_start(args, formatString);
    vsnprintf(buffer, 1024, formatString, args);
    va_end(args);

    std::string rval = "Error: ";
    rval += buffer;

    UTL_ReportError(UTL_ERR_GENERIC_WARNING, buffer);
}


std::string ev_type_to_string(ev_type type)
{
    static std::map<ev_type, std::string> typeToString = {
        {EV_LOADBOARD, "EV_LOADBOARD"},         /* Loadboard object */
        {EV_PIN_GROUP, "EV_PIN_GROUP"},         /* PinGroup object */
        {EV_LEVELS, "EV_LEVELS"},               /* Levels object */
        {EV_PATTERN_GROUP, "EV_PATTERN_GROUP"}, /* PatternGroup */
        {EV_SPEC, "EV_SPEC"},                   /* Spec object */
        {EV_FLOW, "EV_FLOW"},                   /* Flow object */
        {EV_PARAM, "EV_PARAM"},                 /* Param object */
        {EV_PIN_TYPE, "EV_PIN_TYPE"},           /* PinType object */
        {EV_TEST_OPTIONS, "EV_TEST_OPTIONS"},
        {EV_PLOT, "EV_PLOT"},                   /* EVO_Plot object */
        {EV_RESERVED_WORD, "EV_RESERVED_WORD"}, /* EVO_SymbolTable reserved word */
        {EV_MID_TEST_METHOD, "EV_MID_TEST_METHOD"},
        {EV_MASK, "EV_MASK"},       /* EVO_Mask object */
        {EV_TRIGGER, "EV_TRIGGER"}, /* Trigger object */
        {EV_PIN, "EV_PIN"},         /* EVO_Pin object */
        {EV_ICON, "EV_ICON"},
        {EV_LOG, "EV_LOG"},
        {EV_PAT_SEQ, "EV_PAT_SEQ"},     /* EVO_PSeq object */
        {EV_TEST_PROG, "EV_TEST_PROG"}, /* TestProg object */
        {EV_AXIS, "EV_AXIS"},           /* EVO_Axis object */
        {EV_WFCAPTURE, "EV_WFCAPTURE"}, /* EVO_WFCapture object */
        {EV_THREAD, "EV_THREAD"},       /* EVO_Thread object */
        {EV_ZIPPER, "EV_ZIPPER"},       /* evz_ZipperTable object */
        {EV_HARDWARE, "EV_HARDWARE"},   /* EVO_Hardware object */
        {EV_SEARCH, "EV_SEARCH"},       /* EVO_Search object */
        {EV_MID_USER_FUNC, "EV_MID_USER_FUNC"},
        {EV_MID_DLOG_FORMAT, "EV_MID_DLOG_FORMAT"},
        {EV_MID_EXT_INTF, "EV_MID_EXT_INTF"},
        {EV_NULL_SYMBOL, "EV_NULL_SYMBOL"},           /* ev_type for object that is used only as a place holder in the symbol table */
        {EV_TI_PATTERN, "EV_TI_PATTERN"},             /* ev_type for the pattern object (D1/Q1).  */
        {EV_PATTERN_LV, "EV_PATTERN_LV"},             /* pattern load variation */
        {EV_WAVEFORM_TABLE, "EV_WAVEFORM_TABLE"},     /* EVO_WFTable object */
        {EV_MICRO_FLOW, "EV_MICRO_FLOW"},             /* EVO_MicroFlow object */
        {EV_SIGNAL_HEADER, "EV_SIGNAL_HEADER"},       /* EVO_SignalHeader class */
        {EV_WFC_TABLE, "EV_WFC_TABLE"},               /* EVO_WFTable for WFCapture */
        {EV_EXTINTF, "EV_EXTINTF"},                   /* EVO_ExtIntf object */
        {EV_WAFER_DESCRIPTOR, "EV_WAFER_DESCRIPTOR"}, /* EVO_WaferDescriptor */
        {EV_NEW_FLOW, "EV_NEW_FLOW"},                 /* ev_type for the redesign flow object */
        {EV_SUBFLOW, "EV_SUBFLOW"},                   /* ev_type for the subflow object */
        {EV_SHARED_SUBFLOW, "EV_SHARED_SUBFLOW"},     /* ev_type for the shared subflow object */
        {EV_FLOWNODE, "EV_FLOWNODE"},                 /* ev_type for the flownode object */
        {EV_SHARED_FLOWNODE, "EV_SHARED_FLOWNODE"},   /* ev_type for the shared flownode object */
        {EV_BIN, "EV_BIN"},                           /* ev_type for the bin object */
        {EV_PIN_STATE, "EV_PIN_STATE"},               /* EVO_PinState object */
        {EV_BIN_MAP, "EV_BIN_MAP"},                   /* EVO_BinMap object */
        {EV_SUSPEND, "EV_SUSPEND"},                   /* EVO_Suspend object */
        {EV_MARGIN, "EV_MARGIN"},                     /* EVO_Margin object */
        {EV_EXPR_CONTEXT, "EV_EXPR_CONTEXT"},         /* EVO_ExprContext object */
        {EV_CALIBRATION, "EV_CALIBRATION"},
        {EV_MEMORY_DESCRIPTOR, "EV_MEMORY_DESCRIPTOR"},
        {EV_MEMORY_BITMAP, "EV_MEMORY_BITMAP"},
        {EV_CONNECTION_SETUP, "EV_CONNECTION_SETUP"},
        {EV_EXPR_OBJECT, "EV_EXPR_OBJECT"},                 /* EVO_ExprObject object JT 12-03-98 */
        {EV_EXTERNAL_REF, "EV_EXTERNAL_REF"},               /* EVO_ExternalRef object RT 05-03-00 */
        {EV_PATTERN_MAP, "EV_PATTERN_MAP"},                 /* EVO_PatternMap object */
        {EV_ETEST, "EV_ETEST"},                             /* EVO_ETest (enhanced test) object, jhj 2-9-01 */
        {EV_PATTERN_DEBUG, "EV_PATTERN_DEBUG"},             /* EVO_PatternDebug, brianp on 4-23-3 */
        {EV_MSD_OBJ, "EV_MSD_OBJ"},                         /* EVO_MSD object, panop 0n 11-29-4 */
        {EV_GDT, "EV_GDT"},                                 /* class EVO_GDT, added on Mar 30, 2006; val_PMOS_107227 */
        {EV_CTEST, "EV_CTEST"},                             /* class EVO_CTest, added on Nov 29, 2005; diana_PMOS_105201 */
        {EV_PAT_SETUP, "EV_PAT_SETUP"},                     /* class EVO_PatSetup, added on Oct 18, 2006; zantman_DMSD_110631 */
        {EV_TIMESET, "EV_TIMESET"},                         /* class EVO_TimeSet, added on Nov 01, 2006; zantman_DMSD_110965 */
        {EV_WAVEFORM_FORMAT, "EV_WAVEFORM_FORMAT"},         /* class EVO_WaveformFormat, added on Jan 15, 2007; niraj_DMSD_112081 */
        {EV_ALIAS_MAP, "EV_ALIAS_MAP"},                     /* class EVO_AliasMap, added on Feb 02, 2007; tel_PMOS_111603 */
        {EV_SYNC_REFERENCE, "EV_SYNC_REFERENCE"},           /* class EVO_SyncReference, added on Oct 04, 2007;  */
        {EV_UTEST, "EV_UTEST"},                             /* class UTL_UTest, added on Jun 22, 2007; diana_UTL_114520 */
        {EV_MID_TM_FAMILY, "EV_MID_TM_FAMILY"},             /* class UTL_TMFamily, added Aug 15, 2007; diana_UTL_115408 */
        {EV_MID_FUNC_DESCRIPTOR, "EV_MID_FUNC_DESCRIPTOR"}, /* class UTL_FuncDescriptor, added Aug 15, 2007; diana_UTL_115408 */
        {EV_MID_DATALOG_METHOD, "EV_MID_DATALOG_METHOD"},   /* class UTL_DatalogMethod, added Mar 26, 2009; cgavin_UTL_122435 */
        {EV_FUNCTION_CALL, "EV_FUNCTION_CALL"},             /* class UTL_FunctionCall, added on Mar 10, 2008; diana_UTL_119293 */
        {EV_APPL_LIB, "EV_APPL_LIB"},                       /* class UTL_ApplicationLibrary, added on Feb 26, 2008; rajanee_UTL_118978 */
        {EV_BREAKPOINT, "EV_BREAKPOINT"},                   /* class UTL_Breakpoint, added on Jun 30, 2009; jpanopul_UTL_125949 */
        {EV_LIMIT_TABLE, "EV_LIMIT_TABLE"},                 // class UTL_LimitTable
        {EV_LIMIT_STRUCT, "EV_LIMIT_STRUCT"},               // class UTL_LimitStructBaseSymbol
        {EV_SERMAP, "EV_SERMAP"},                           // class UTL_SerMapBaseSymbol
        {EV_TESTGROUP, "EV_TESTGROUP"},                     // class UNO_TestGroup
        {EV_CTESTGROUP, "EV_CTESTGROUP"},                   // class UNO_CTestGroup
        {EV_UWAVEFORM_TABLE, "EV_UWAVEFORM_TABLE"},         // class UNO_WaveformTable
        {EV_FORMAT_SET, "EV_FORMAT_SET"},                   // class UNO_FormatSet
        {EV_IMM_MODE, "EV_IMM_MODE"},                       // class UTL_ImmediateMode
        {EV_SHMOO, "EV_SHMOO"},                             // class UNO_Shmoo
        {EV_DEVICE_SETUP, "EV_DEVICE_SETUP"},                       // class UNO_DeviceSetup
        {EV_END_TYPES, "EV_END_TYPES"},
        {EV_WAVEFORM_CELL, "EV_WAVEFORM_CELL"}, /* EVW_WFCell object */
        {EV_END_VALUES, "EV_END_VALUES"}};

    auto iter = typeToString.find(type);
    if (iter != typeToString.end())
        return iter->second;
    return "";
}

}}
