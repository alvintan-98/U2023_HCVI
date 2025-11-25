
//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: UTL_BaseMid.cpp
// Created: Aug 14, 2007
// Description:
//

#include <sstream>

#include <UTL_BaseMid.h>
#include <ExprFinderMetaData.h>
#include <boost/algorithm/string.hpp>
#include <DatalogMethod.h>
#include <VarSupport.h>
#include "EnumSupport.h"

#include <TestProg.hxx>

using namespace std;

using namespace UTL;
static const char* specialChars = "'::'";

////////////////////////////////////////////////////////////////////////////////
//
//  Helpers for UTL_MidParam constructor
//
////////////////////////////////////////////////////////////////////////////////
void ProcessRestrictedTypes(const char* paramName, const char* restrictedTypeStr,
                            ExprTypeArray& exprTypes)
{
    // The constructor should be putting the first type into the exprTypes list
    // make sure there is something there -- if not something is wrong, just return
    if (exprTypes[0].IsNull())
        return;

    // need to store a copy of this because this will be changed the first time
    // through the loop
    ExprFundementalType firstFundementalType = exprTypes[0]->GetType();

    const char* commaChar = strchr(restrictedTypeStr, ',');
    int         commaPos  = (commaChar != NULL) ? (commaChar - restrictedTypeStr) : -1;
    EV_String   restrictedTypeEVString;
    restrictedTypeEVString.copy(restrictedTypeStr, commaPos);
    const char* startOfNextType = restrictedTypeEVString.getString();
    int         lastCommaPos    = -1;
    int         numTypes        = 0;
    ExprType*   newType         = exprTypes[0].dref();
    bool        done            = false;
    while (!done)
    {

        if (commaPos == -1)
            done = true; // this iteration will process the last entry

        if (firstFundementalType == EXPR_ANY_OBJECT_REF)
        {
            // make sure the object type is supported and then add it to the list
            if (UTL_MidUtil::IsSupportedObjectType(startOfNextType))
            {
                ev_type objType = UTL_MidUtil::ObjectTypeToEvType(startOfNextType);
                if (numTypes > 0)
                {
                    // make sure this is not a duplicate
                    bool skipType = false;
                    for (int t = 0; t < numTypes && !skipType; t++)
                    {
                        if (exprTypes[t]->GetObjectGroupType() == objType)
                            skipType = true;
                    }
                    if (skipType)
                        // just silently ignore this -- I don't think an error message is necessary
                        continue;
                    else
                        newType = new (BASE_SHARED_SHMINFO) ExprType();
                }

                newType->SetType(EXPR_OBJECT_REF);
                newType->SetObjectGroupType(objType);

                exprTypes[numTypes++] = newType;
            }
            else
            {
                EV_String msg;
                msg.sprintf("The restricted-type entry, %s, requested for parameter %s\n",
                            startOfNextType, paramName);
                msg.concatSprintf("is not currently a supported Object Type ");
                msg.concatSprintf("for use as a TestMethod parameter.\n");
                tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                                 __FILE__, __LINE__, msg.getString());
            }
        }
        else if (firstFundementalType == EXPR_ANY_REAL)
        {
            // make sure the type is a known unit -- I am not going to support user units
            // in this context until someone asks for it
            if (ExprType::isNextWordValidUnit(startOfNextType))
            {
                if (numTypes > 0)
                {
                    // make sure this is not a duplicate
                    bool skipType = false;
                    for (int t = 0; t < numTypes && !skipType; t++)
                    {
                        if (strcmp(exprTypes[t]->PrintUnit(), startOfNextType) == 0)
                            skipType = true;
                    }
                    if (skipType)
                        // just silently ignore this -- I don't think an error message is necessary
                        continue;
                    else
                        newType = new (BASE_SHARED_SHMINFO) ExprType();
                }

                newType->SetType(EXPR_REAL);
                newType->SetUnits(startOfNextType);

                exprTypes[numTypes++] = newType;
            }
            else
            {
                EV_String msg;
                msg.sprintf("The restricted-type entry, %s, requested for parameter %s\n",
                            startOfNextType, paramName);
                msg.concatSprintf("is not a valid expression unit type.\n");
                tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                                 __FILE__, __LINE__, msg.getString());
            }
        }

        // find the next comma
        if (commaPos > 0)
        {
            lastCommaPos = commaPos;
            commaChar    = strchr(restrictedTypeStr + lastCommaPos + 1, ',');
            commaPos     = (commaChar != NULL) ? (commaChar - restrictedTypeStr) : -1;

            // the next type to process is the one after the last comma
            restrictedTypeEVString.copy(restrictedTypeStr, commaPos - lastCommaPos - 1,
                                        lastCommaPos + 1);
            startOfNextType = restrictedTypeEVString.getString();

            // advance past any white space
            while (*startOfNextType == ' ')
                startOfNextType++;
        }
    }
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_MidParam
//
////////////////////////////////////////////////////////////////////////////////
UTL_MidParam::UTL_MidParam(const char* nm, SV_TYPE svt, SV_CONFIG svc,
                           const char*                 tStr,
                           UTL_MidData::ParamDirection dir,
                           const char* defVal, const std::string& unit, const char* displayIf,
                           const char* tooltip_str, const char* description_str,
                           const char* restrictedTypeStr, const char* finderTypeStr,
                           bool initMinorId, bool isRTVariant, int fixedArrayLength)
    : name(nm, BASE_SHARED_SHMINFO)
    , exprTypes(BASE_SHARED_SHMINFO)
    , finderTypes(BASE_SHARED_SHMINFO, -1)
    , svType(svt)
    , svConfig(svc)
    , svArrOfType(SV_TYPE_NONE)
    , svArrOfConfig(SV_CONFIG_NONE)
    , typeStr(tStr, BASE_SHARED_SHMINFO)
    , isPlainBasicVar(false)
    , direction(dir)
    , defaultValue()
    , displayIfStr()
    , tooltipStr()
    , descriptionStr()
    , needsMinorIdInit(initMinorId)
    , isRTVariant(isRTVariant)
    , fixedArrayLength(fixedArrayLength)
{
    ExprType* firstType = new (BASE_SHARED_SHMINFO) ExprType();
    exprTypes[0]        = firstType;
    if (svType == SV_TYPE_NONE && svConfig == SV_CONFIG_NONE && strcmp(tStr, "BasicVar") == 0)
    {
        firstType->SetType(EXPR_ANY);
        isPlainBasicVar = true;
    }
    else
        UTL_MidUtil::SVTypeToExprType(*firstType, svArrOfType, svArrOfConfig, svt, svc, tStr);

    // I don't want to pass these into their respective constructors above, because the
    // sm_chrptr ctor set the string to an empty string if NULL is passed in.
    if (defVal != NULL && *defVal != '\0')
        defaultValue.strcpy(defVal, BASE_SHARED_SHMINFO);
    if (displayIf != NULL && *displayIf != '\0')
        displayIfStr.strcpy(displayIf, BASE_SHARED_SHMINFO);
    if (tooltip_str != NULL && *tooltip_str != '\0')
        tooltipStr.strcpy(tooltip_str, BASE_SHARED_SHMINFO);
    if (description_str != NULL && *description_str != '\0')
        descriptionStr.strcpy(description_str, BASE_SHARED_SHMINFO);

    // if the type is a non-integer scalar, and if there is a default value, then use
    // it to set the type (we want to pick up the units from there if there are any)
    if (firstType->IsScalar() && firstType->GetType() != EXPR_INTEGER && firstType->GetType() != EXPR_UNSIGNED)
    {
        if (defVal && *defVal != '\0')
        {
            Expr            temp(defVal);
            const ExprType& defType = temp.GetExprType();
            // if default is scalar (scalars have no units), user can enter any type so don't change it
            if (!defType.IsScalar())
                *firstType = defType;
        }
        else if (!unit.empty())
        { // set the type using unit if defined
            ExprType type(unit.c_str());
            if (type.GetType() == EXPR_REAL)
                *firstType = type;
        }
    }
    else if (firstType->GetType() == EXPR_ARRAY)
    {
        if (defVal && *defVal != '\0')
        {
            Expr            temp(defVal);
            const ExprType& defType = temp.GetExprType();
            // if default is scalar (scalars have no units), user can enter any type so don't change it
            const ExprType* arrType = defType.GetIndirectType();
            if (arrType && !arrType->IsScalar())
                *firstType = defType;
        }
        else if (!unit.empty())
        { // set the type using unit if defined
            ostringstream strm;
            strm << unit << "[INTEGER]";
            ExprType        type(strm.str().c_str());
            const ExprType* arrType = type.GetIndirectType();
            if (arrType && arrType->GetType() == EXPR_REAL)
                *firstType = type;
        }
    }

    // Process restricted type list for Objects and for EXPR_ANY_REALs.
    if (restrictedTypeStr != NULL && *restrictedTypeStr != '\0' && strchr(restrictedTypeStr, ',') != NULL && direction == UTL_MidData::OUTPUT)
    {
        // Don't allow multiple types on outputs  -- that would be messy because of the
        // JamType and how would I be able to determine the result if there were a list
        // of JamTypes
        EV_String msg;
        msg.sprintf("The restricted-type attribute was requested for parameter %s\n", nm);
        msg.concatSprintf("containing the following types: %s\n", restrictedTypeStr);
        msg.concatSprintf("This attribute is only supported on an output parameter ");
        msg.concatSprintf("when it contains a single type.");
        tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                         __FILE__, __LINE__, msg.getString());
    }
    else if (restrictedTypeStr != NULL && *restrictedTypeStr != '\0' && (firstType->GetType() == EXPR_ANY_OBJECT_REF || firstType->GetType() == EXPR_ANY_REAL))
    {
        ProcessRestrictedTypes(nm, restrictedTypeStr, exprTypes);
    }

    // Process use-finders attribute only for EXPR_STRING, so if the type is anything
    // else then ignore this.
    if (finderTypeStr != NULL && *finderTypeStr != '\0')
    {
        if (firstType->GetType() != EXPR_STRING)
        {
            EV_String msg;
            msg.sprintf("The use-finders attribute was requested for parameter %s\n", nm);
            msg.concatSprintf("containing the following types: %s\n", finderTypeStr);
            msg.concatSprintf("This attribute is only supported on parameters that are "
                              "one of the String types.");
            tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, msg.getString());
        }
        else if (direction == UTL_MidData::OUTPUT)
        {
            // for now I don't want to support this on output expressions
            // I want to make them ask for it
            EV_String msg;
            msg.sprintf("The use-finders attribute was requested for parameter %s\n", nm);
            msg.concatSprintf("containing the following types: %s\n", finderTypeStr);
            msg.concatSprintf("This attribute is not supported on output parameters.");
            tr_error_handler(EVERROR, MID_BASE, ERR_TR, "ERROR_1_STR", 0,
                             __FILE__, __LINE__, msg.getString());
        }
        else
            UTL_MidUtil::ProcessFinderTypes(nm, finderTypeStr, finderTypes);
    }
    else if (firstType->GetType() == EXPR_STRING && direction == UTL_MidData::INPUT)
    {
        // if we did not have the finder type attribute and this is an input parameter
        // that is a string, then put in the Spec finder as the only default
        // SPR147308 - no longer put a finder on output parameters
        finderTypes[0] = ExprFinderMetaData::SPEC;
    }
}

UTL_MidParam::~UTL_MidParam()
{
    typeStr.free();
    defaultValue.free();
    tooltipStr.free();
    descriptionStr.free();
}


int UTL_MidParam::GetNumExprTypes() const
{
    return exprTypes.LargestDefined() + 1;
}


const ExprType& UTL_MidParam::GetExprType(int which) const
{
    if (which >= 0 && which < GetNumExprTypes())
    {
        ExprType* theType = exprTypes[which].dref();
        if (theType != NULL)
            return *theType;
        else
            return ExprType::NIL;
    }
    else
        return ExprType::NIL;
}


int UTL_MidParam::GetNumFinderTypes() const
{
    return finderTypes.LargestDefined() + 1;
}


int UTL_MidParam::GetFinderType(int which) const
{
    if (which >= 0 && which < GetNumFinderTypes())
    {
        return finderTypes[which];
    }

    return (int)ExprFinderMetaData::GetInvalidFinderType();
}


bool UTL_MidParam::IsEqual(const UTL_MidParam* other) const
{
    bool isEqual = false;
    if (other != NULL && strcmp(name.GetString(), other->name.GetString()) == 0 && svType == other->svType && svConfig == other->svConfig && svArrOfType == other->svArrOfType && svArrOfConfig == other->svArrOfConfig && direction == other->direction)
    {

        if (GetNumExprTypes() == 1 && other->GetNumExprTypes() == 1)
        {
            ExprType* myType    = exprTypes[0].dref();
            ExprType* otherType = other->exprTypes[0].dref();
            if (myType != NULL && otherType != NULL && myType->Identical(*otherType))
                isEqual = true;
        }
        else
        {
            // They should be able to remove/add types to the list without losing their value
            // so long as the type of the current value in other (the old one) is in the
            // current type list (the new one), but at this layer I don't have the current
            // value. So for now consider them equal if everything in the old list is still
            // in the new list.  That will at least maintain their value when they add types.
            int oldNumTypes = other->GetNumExprTypes();
            int newNumTypes = GetNumExprTypes();
            isEqual         = true;
            for (int old = 0; old < oldNumTypes && isEqual; old++)
            {
                ExprType* otherType = other->exprTypes[old].dref();
                if (otherType != NULL)
                {
                    bool found = false;
                    for (int newType = 0; newType < newNumTypes && !found; newType++)
                    {
                        ExprType* myType = exprTypes[newType].dref();
                        if (myType != NULL && myType->Identical(*otherType))
                            found = true;
                    }
                    if (!found)
                        isEqual = false;
                }
            }
        }
    }

    return isEqual;
}

void UTL_MidParam::DebugDump(FILE* file, int indent, int myParamIndex) const
{
    fprintf(file, "%sUTL_MidParam::DebugDump(), name = %s, paramIndex = %d\n",
            Indent(indent), GetName(), myParamIndex);

    int numTypes = GetNumExprTypes();
    fprintf(file, "%sThere are %d ExprTypes:\n", Indent(indent + 1), numTypes);
    for (int t = 0; t < numTypes; t++)
    {
        fprintf(file, "%sExprType[%d]:\n", Indent(indent + 2), t);
        exprTypes[t]->DebugDump(file, indent + 3);
    }

    int numFinders = GetNumFinderTypes();
    fprintf(file, "%sThere are %d FinderTypes:\n", Indent(indent + 1), numFinders);
    for (int t = 0; t < numFinders; t++)
    {
        ExprFinderMetaData::FinderType fType = ExprFinderMetaData::IntToFinderType(t);
        fprintf(file, "%sFinderType[%d]: %s", Indent(indent + 2), t,
                ExprFinderMetaData::FinderTypeToString(fType));
    }
    fprintf(file, "\n");

    const char* directionStr = "INPUT";
    if (direction == UTL_MidData::OUTPUT)
        directionStr = "OUTPUT";

    fprintf(file, "%stypeStr = %s, isPlainBasicVar = %s, direction = %s\n",
            Indent(indent + 1), GetTypeStr(),
            (isPlainBasicVar ? "true" : "false"), directionStr);
    fprintf(file, "%ssvType = %s, svConfig = %s, svArrOfType = %s, svArrOfConfig = %s\n",
            Indent(indent + 1), UTL_SV_Helpers::TypeName(svType), UTL_SV_Helpers::ConfigName(svConfig),
            UTL_SV_Helpers::TypeName(svArrOfType), UTL_SV_Helpers::ConfigName(svArrOfConfig));
    fprintf(file, "%sdefaultValue = %s, displayIfStr = %s\n",
            Indent(indent + 1), GetDefaultValue(), GetDisplayIfStr());
    fprintf(file, "%stooltipStr = %s\n", Indent(indent + 1), GetTooltipStr());
    fprintf(file, "%sdescriptionStr = %s\n", Indent(indent + 1), GetDescriptionStr());

    fprintf(file, "%send of UTL_MidParam::DebugDump()\n", Indent(indent));
}

////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_MidParamGroup
//
////////////////////////////////////////////////////////////////////////////////

UTL_MidParamGroup::UTL_MidParamGroup(int n, const char* nm)
    : number(n)
    , name(nm, BASE_SHARED_SHMINFO)
    , numParamsInGroup(0)
    , paramIndices(BASE_SHARED_SHMINFO)
    , arrayOfGroupBegIndex(BASE_SHARED_SHMINFO)
    , arrayOfGroupEndIndex(BASE_SHARED_SHMINFO)
{
}

UTL_MidParamGroup::~UTL_MidParamGroup()
{
    name.free();
}

const char* UTL_MidParamGroup::GetName() const
{
    return name.dref();
}

int UTL_MidParamGroup::GetNumParams()
{
    return numParamsInGroup;
}

int UTL_MidParamGroup::GetParamIndex(int whichParam) const
{
    int index = -1;
    if (whichParam >= 0 && whichParam < numParamsInGroup)
        index = paramIndices[whichParam];
    return index;
}

void UTL_MidParamGroup::AddParam(int index)
{
    paramIndices[numParamsInGroup++] = index;
}


// UTL126731 == array of tag name

bool UTL_MidParamGroup::InitArrayOfGroupBoundaryIndex()
{
    for (int i = 0; i < numParamsInGroup; i++)
    {
        arrayOfGroupBegIndex[i] = -1;
        arrayOfGroupEndIndex[i] = -1;
    }
    return true;
}


bool UTL_MidParamGroup::AddArrayOfGroupIndex(int whichParam, int bIndex, int eIndex)
{
    bool status = false;

    if (whichParam >= 0 && whichParam < numParamsInGroup)
    {
        arrayOfGroupBegIndex[whichParam] = bIndex;
        arrayOfGroupEndIndex[whichParam] = eIndex;
        status                           = true;
    }
    return status;
}

bool UTL_MidParamGroup::GetArrayOfGroupIndex(int whichParam, int& bIndex, int& eIndex) const
{
    bool status = false;
    bIndex      = -1;
    eIndex      = -1;
    if (whichParam >= 0 && whichParam < numParamsInGroup)
    {
        bIndex = arrayOfGroupBegIndex[whichParam];
        eIndex = arrayOfGroupEndIndex[whichParam];
        status = true;
    }
    return status;
}

void UTL_MidParamGroup::DebugDump(FILE* file, int indent) const
{
    fprintf(file, "%sUTL_MidParamGroup::DebugDump(), name = %s, groupNumber = %d\n",
            Indent(indent), GetName(), number);

    fprintf(file, "%snumParamsInGroup = %d, at indices: ", Indent(indent + 1),
            numParamsInGroup);
    for (int i = 0; i < numParamsInGroup; i++)
        fprintf(file, "%d ", paramIndices[i]);
    fprintf(file, "\n");

    // WHY ARE THESE VARIABLE HERE -- for now don't debug dump them until I figure that
    // out... shouldn't this be a single int for beg and end
    //IntArray arrayOfGroupBegIndex;
    //IntArray arrayOfGroupEndIndex;

    fprintf(file, "%send of UTL_MidParamGroup::DebugDump()\n", Indent(indent));
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_BaseMid
//
////////////////////////////////////////////////////////////////////////////////
UTL_BaseMid::UTL_BaseMid(const char* nm, ev_type type)
    : ShmBaseMid(nm, type, specialChars)
    , hasBeenLoaded(false)
    , midData(NULL)
    , formalArgs(BASE_SYMBOL_SHMINFO)
    , numParamGroups(0)
    , paramGroups(BASE_SYMBOL_SHMINFO)
    , hasArrayOfGroupIndexBeenBuilt(false)
    , paramNeedsMinorIdInit(false)
    , isSureTest(false)
{
}


UTL_BaseMid::UTL_BaseMid(UTL_MidData& mid, ev_type type)
    : ShmBaseMid(mid.GetName(), type, specialChars)
    , hasBeenLoaded(true)
    , midData(&mid)
    , formalArgs(BASE_SYMBOL_SHMINFO)
    , numParamGroups(0)
    , paramGroups(BASE_SYMBOL_SHMINFO)
    , hasArrayOfGroupIndexBeenBuilt(false)
    , paramNeedsMinorIdInit(false)
    , isSureTest(false)
{
    SetArgMidData();
}


UTL_BaseMid::~UTL_BaseMid()
{
    CleanMidData();
}


UTL_MidData* UTL_BaseMid::GetMidData() const
{
    UTL_MidData* midDataPtr = NULL;

#ifdef PHASE_EXEC_LIB
    midDataPtr = midData;
#endif

    return midDataPtr;
}


void UTL_BaseMid::SetMidData(UTL_MidData* mid)
{
    if (mid == NULL)
        CleanMidData();
    else if (midData == mid)
        return; // midData has been build, don't need to redo it again
    else
    {
        SetVPtr();
        SetMidData__vtl(mid);
    }
}


void UTL_BaseMid::SetMidData__vtl(UTL_MidData* mid)
{
    // mid cannot be null -- UTL_BaseMid::SetMidData doesn't call the __vtl in that case
    CleanMidData();

    midData       = mid;
    hasBeenLoaded = true;

    SetArgMidData();
}


void UTL_BaseMid::SetArgMidData()
{
    UTL_MidData* mid = GetMidData();
    if (mid == NULL)
        return;

    isSureTest  = mid->GetIsSureTest();
    int numArgs = mid->GetNumParams();
    for (int i = 0; i < numArgs; i++)
    {
        // see if this param has a display-if
        // if there's more than one, the first one wins
        const char* displayIfStr      = NULL;
        const char* tooltipStr        = NULL;
        const char* descriptionStr    = NULL;
        const char* restrictedTypeStr = NULL;
        const char* finderTypeStr     = NULL;
        bool        needsMinorIdInit  = false;
        bool        isRTVariant       = false;
        int         fixedArrayLength  = 0;
        int         numAttr           = mid->GetNumParamAttributes(i);
        for (int attr = 0; attr < numAttr; attr++)
        {
            if (displayIfStr == NULL)
            {
                if (mid->GetParamAttribute(i, attr) == UTL_MidData::DISPLAY_IF)
                    displayIfStr = mid->GetParamAttributeValue(i, attr);
            }
            if (tooltipStr == NULL)
            {
                if (mid->GetParamAttribute(i, attr) == UTL_MidData::TOOLTIP)
                    tooltipStr = mid->GetParamAttributeValue(i, attr);
            }
            if (descriptionStr == NULL)
            {
                if (mid->GetParamAttribute(i, attr) == UTL_MidData::DESCRIPTION)
                    descriptionStr = mid->GetParamAttributeValue(i, attr);
            }
            if (needsMinorIdInit == false)
            {
                if (mid->GetParamAttribute(i, attr) == UTL_MidData::MINOR_ID_INIT)
                {
                    needsMinorIdInit      = true;
                    paramNeedsMinorIdInit = true;
                }
            }
            if (restrictedTypeStr == NULL)
            {
                if (mid->GetParamAttribute(i, attr) == UTL_MidData::RESTRICT_TYPE)
                    restrictedTypeStr = mid->GetParamAttributeValue(i, attr);
            }
            if (finderTypeStr == NULL)
            {
                if (mid->GetParamAttribute(i, attr) == UTL_MidData::USE_FINDERS)
                    finderTypeStr = mid->GetParamAttributeValue(i, attr);
            }
            if (isRTVariant == false)
            {
                if (mid->GetParamAttribute(i, attr) == UTL_MidData::IS_RUNTIME_VARIANT)
                    isRTVariant = true;
            }
            if (fixedArrayLength == 0)
            {
                if (mid->GetParamAttribute(i, attr) == UTL_MidData::FIXED_ARRAY_LENGTH)
                {
                    const char* sizeStr = mid->GetParamAttributeValue(i, attr);
                    if (sizeStr != NULL && *sizeStr != '\0')
                    {
                        fixedArrayLength = atoi(sizeStr);
                        if (fixedArrayLength < 0)
                            fixedArrayLength = 0; // negative size is not allowed
                    }
                }
            }
        }
        UTL_MidParam* param = new (BASE_SYMBOL_SHMINFO) UTL_MidParam(mid->GetParamName(i),
                                                                     mid->GetParamType(i),
                                                                     mid->GetParamConfig(i),
                                                                     mid->GetParamTypeStr(i),
                                                                     mid->GetParamDirection(i),
                                                                     mid->GetParamDefaultValue(i),
                                                                     mid->GetParamUnit(i),
                                                                     displayIfStr,
                                                                     tooltipStr,
                                                                     descriptionStr,
                                                                     restrictedTypeStr,
                                                                     finderTypeStr,
                                                                     needsMinorIdInit,
                                                                     isRTVariant,
                                                                     fixedArrayLength);
        formalArgs[i]       = param;
    }

    numParamGroups = mid->GetNumParamGroups();
    for (int g = 0; g < numParamGroups; g++)
    {
        UTL_MidParamGroup* group = new (BASE_SYMBOL_SHMINFO) UTL_MidParamGroup(g, mid->GetParamGroupName(g));

        int numInGroup = mid->GetNumParamsInGroup(g);
        for (int p = 0; p < numInGroup; p++)
            group->AddParam(mid->GetGroupParamIndex(g, p));
        paramGroups[g] = group;
    }
}

bool UTL_BaseMid::InitArrayOfGroupBoundaryIndex(int whichGroup)
{
    bool status = false;
    if (whichGroup >= 0)
    {
        UTL_MidParamGroup* group = paramGroups[whichGroup].dref();
        if (group != NULL)
            status = group->InitArrayOfGroupBoundaryIndex();
    }
    return status;
}

bool UTL_BaseMid::AddArrayOfGroupIndex(int whichGroup, int whichParam, int beginIndex, int endIndex)
{
    bool status = false;
    if (whichGroup >= 0 && whichParam >= 0)
    {
        UTL_MidParamGroup* group = paramGroups[whichGroup].dref();
        if (group != NULL)
            status = group->AddArrayOfGroupIndex(whichParam, beginIndex, endIndex);
    }
    return status;
}

bool UTL_BaseMid::GetArrayOfGroupIndex(int whichGroup, int whichParam,
                                       int& begIndex, int& endIndex) const
{
    begIndex = endIndex = -1;
    bool found          = false;
    if (whichGroup >= 0 && whichParam >= 0)
    {
        UTL_MidParamGroup* group = paramGroups[whichGroup].dref();

        if (group != NULL)
        {
            int bIdx = -1;
            int eIdx = -1;
            found    = group->GetArrayOfGroupIndex(whichParam, bIdx, eIdx);
            if (found && bIdx >= 0 && eIdx >= 0)
            {
                begIndex = bIdx;
                endIndex = eIdx;
                found    = true;
            }
            else
                found = false;
        }
    }
    return found;
}


void UTL_BaseMid::ZapMidData()
{
    // This function is called from ~UTL_MidData and that gets called from the static
    // destructor of the MethodInterface classes when the shared libraries are dlclosed.
    // When that happens at shutdown time shared memory is already gone, so the
    // cleaning of the param info cannot be done here. Made separate function for that.
    midData = NULL;
}


void UTL_BaseMid::CleanMidData()
{
    int numParams = GetNumParameters();
    for (int i = 0; i < numParams; i++)
    {
        delete formalArgs[i].dref();
        formalArgs[i].SetNull();
    }
    int numGroups = numParamGroups;
    for (int j = 0; j < numGroups; j++)
    {
        delete paramGroups[j].dref();
        paramGroups[j].SetNull();
    }
    numParamGroups        = 0;
    paramNeedsMinorIdInit = false;

    ZapMidData();
}


bool UTL_BaseMid::ValidParamIndex(int which) const
{
    return (which >= 0 && which <= formalArgs.LargestDefined());
}


const UTL_MidParam* UTL_BaseMid::GetParam(int which) const
{
    const UTL_MidParam* param = NULL;

    if (ValidParamIndex(which))
        param = formalArgs[which].dref();

    return param;
}


const char* UTL_BaseMid::GetParamName(int which) const
{
    const char*         nm    = NULL;
    const UTL_MidParam* param = GetParam(which);

    if (param != NULL)
        nm = param->GetName();

    return nm;
}

const SharedString* UTL_BaseMid::GetParamSharedName(int which) const
{
    const SharedString* nm    = NULL;
    const UTL_MidParam* param = GetParam(which);

    if (param != NULL)
        nm = param->GetSharedName();

    return nm;
}

const ExprType& UTL_BaseMid::GetParamExprType(int whichParam, int whichType) const
{
    const UTL_MidParam* param = GetParam(whichParam);

    if (param != NULL)
        return param->GetExprType(whichType);
    else
        return ExprType::NIL;
}

const ExprTypeArray* UTL_BaseMid::GetParamExprTypes(int whichParam) const
{
    const UTL_MidParam* param = GetParam(whichParam);

    if (param != NULL)
    {
        const ExprTypeArray& etypes = param->GetExprTypes();
        return &etypes;
    }
    else
        return NULL;
}

int UTL_BaseMid::GetNumParamFinderTypes(int which) const
{
    const UTL_MidParam* param = GetParam(which);

    if (param != NULL)
        return param->GetNumFinderTypes();
    else
        return 0;
}

int UTL_BaseMid::GetParamFinderType(int whichParam, int whichType) const
{
    const UTL_MidParam* param = GetParam(whichParam);

    if (param != NULL)
        return param->GetFinderType(whichType);
    else
        return (int)ExprFinderMetaData::GetInvalidFinderType();
}

const IntArray* UTL_BaseMid::GetParamFinderTypes(int which) const
{
    const UTL_MidParam* param = GetParam(which);

    if (param != NULL)
    {
        const IntArray& ftypes = param->GetFinderTypes();
        return &ftypes;
    }
    else
        return NULL;
}

SV_TYPE UTL_BaseMid::GetParamSVType(int which) const
{
    SV_TYPE             type  = SV_TYPE_NONE;
    const UTL_MidParam* param = GetParam(which);

    if (param != NULL)
        type = param->GetSVType();

    return type;
}


SV_CONFIG UTL_BaseMid::GetParamSVConfig(int which) const
{
    SV_CONFIG           config = SV_CONFIG_NONE;
    const UTL_MidParam* param  = GetParam(which);

    if (param != NULL)
        config = param->GetSVConfig();

    return config;
}


SV_TYPE UTL_BaseMid::GetParamSVArrOfType(int which) const
{
    SV_TYPE             type  = SV_TYPE_NONE;
    const UTL_MidParam* param = GetParam(which);

    if (param != NULL)
        type = param->GetSVArrOfType();

    return type;
}


SV_CONFIG UTL_BaseMid::GetParamSVArrOfConfig(int which) const
{
    SV_CONFIG           config = SV_CONFIG_NONE;
    const UTL_MidParam* param  = GetParam(which);

    if (param != NULL)
        config = param->GetSVArrOfConfig();

    return config;
}


const char* UTL_BaseMid::GetParamTypeStr(int which) const
{
    const char*         typeStr = NULL;
    const UTL_MidParam* param   = GetParam(which);

    if (param != NULL)
        typeStr = param->GetTypeStr();

    return typeStr;
}


bool UTL_BaseMid::ParamIsPlainBasicVar(int which) const
{
    bool                isBasic = false;
    const UTL_MidParam* param   = GetParam(which);

    if (param != NULL)
        isBasic = param->IsPlainBasicVar();

    return isBasic;
}


UTL_MidData::ParamDirection UTL_BaseMid::GetParamDirection(int which) const
{
    UTL_MidData::ParamDirection dir   = UTL_MidData::NO_DIRECTION;
    const UTL_MidParam*         param = GetParam(which);

    if (param != NULL)
        dir = param->GetDirection();

    return dir;
}


const char* UTL_BaseMid::GetParamDefaultValue(int which) const
{
    const char*         defValue = NULL;
    const UTL_MidParam* param    = GetParam(which);

    if (param != NULL)
        defValue = param->GetDefaultValue();

    return defValue;
}


const char* UTL_BaseMid::GetParamDisplayIfStr(int which) const
{
    const char*         displayIf = NULL;
    const UTL_MidParam* param     = GetParam(which);

    if (param != NULL)
        displayIf = param->GetDisplayIfStr();

    return displayIf;
}


const char* UTL_BaseMid::GetParamTooltipStr(int which) const
{
    const char*         tooltip = NULL;
    const UTL_MidParam* param   = GetParam(which);

    if (param != NULL)
        tooltip = param->GetTooltipStr();

    return tooltip;
}


const char* UTL_BaseMid::GetParamDescriptionStr(int which) const
{
    const char*         description = NULL;
    const UTL_MidParam* param       = GetParam(which);

    if (param != NULL)
        description = param->GetDescriptionStr();

    return description;
}

int UTL_BaseMid::GetParamFixedArrayLength(int which) const
{
    int fixedArrayLength = 0;
    int groupIndex = -1;
    int indexInGroup = -1;
    if (ParamIndexToGroup(which, groupIndex, indexInGroup))
    {
        // If the parameter is in a group, then the array length is the
        // maximum array length of the parameters in the group
        UTL_MidParamGroup* group = paramGroups[groupIndex].dref();
        if (group != NULL)
        {
            int numParamsInGroup = group->GetNumParams();
            for (int i = 0; i < numParamsInGroup; i++)
            {
                int paramIndex = group->GetParamIndex(i);
                const UTL_MidParam* param           = GetParam(paramIndex);
                if (param != NULL)
                {
                    int size = param->GetFixedArrayLength();
                    fixedArrayLength = std::max(fixedArrayLength, size);
                }
            }
            
        }
    }
    else
    {
        const UTL_MidParam* param           = GetParam(which);

        if (param != NULL)
            fixedArrayLength = param->GetFixedArrayLength();
    }
    return fixedArrayLength;
}

int UTL_BaseMid::ParamHasExtraRow(int which) const
{
    return (GetParamFixedArrayLength(which) == 0) ? 1 : 0;
}

const type_info* UTL_BaseMid::GetParamTypeInfo(int which) const
{
    const type_info* typeInfo = NULL;

    UTL_MidData* midPtr = GetMidData();

    // I do not want to store the type_info pointer in the UTL_MidParam
    // It is only valid in the utlrt process and I am already storing the mid data
    // pointer here which is also only valid in the utlrt process. Note that
    // GetMidData will return NULL if not EXEC_LIB
    if (midPtr != NULL)
    {
        typeInfo = midPtr->GetParamTypeInfo(which);
    }

    return typeInfo;
}


bool UTL_BaseMid::ParamIsObject(int which) const
{
    bool                isObject = false;
    const UTL_MidParam* param    = GetParam(which);

    if (param != NULL)
        isObject = param->IsObject();

    return isObject;
}


bool UTL_BaseMid::ParamNeedsMinorIdInit(int which) const
{
    bool                needsMinorIdInit = false;
    const UTL_MidParam* param            = GetParam(which);

    if (param != NULL)
        needsMinorIdInit = param->NeedsMinorIdInit();

    return needsMinorIdInit;
}

bool UTL_BaseMid::HasRTVariantParameter() const
{
    int numParams = GetNumParameters();
    for (int ii = 0; ii < numParams; ++ii)
    {
        const UTL_MidParam* param = GetParam(ii);
        // Once we found a parameter that has the attribute "is-runtime-variant"
        // just return true because we only need to find one
        if (param && param->GetIsRTVariant())
            return true;
    }

    return false;
}


int UTL_BaseMid::GetNumParamGroups() const
{
    return numParamGroups;
}


const char* UTL_BaseMid::GetParamGroupName(int whichGroup) const
{
    const char* gName = NULL;
    if (whichGroup >= 0 && whichGroup < numParamGroups)
    {
        UTL_MidParamGroup* group = paramGroups[whichGroup].dref();
        if (group != NULL)
            gName = group->GetName();
    }

    return gName;
}


int UTL_BaseMid::GetNumParamsInGroup(int whichGroup)
{
    int numParamsInGroup = 0;
    if (whichGroup >= 0 && whichGroup < numParamGroups)
    {
        UTL_MidParamGroup* group = paramGroups[whichGroup].dref();
        if (group != NULL)
            numParamsInGroup = group->GetNumParams();
    }

    return numParamsInGroup;
}


int UTL_BaseMid::GetGroupParamIndex(int whichGroup, int whichParam) const
{
    int pIndex = 0;
    if (whichGroup >= 0 && whichGroup < numParamGroups)
    {
        UTL_MidParamGroup* group = paramGroups[whichGroup].dref();
        if (group != NULL)
            pIndex = group->GetParamIndex(whichParam);
    }

    return pIndex;
}


bool UTL_BaseMid::ParamIndexToGroup(int paramIndex, int& groupIndex,
                                    int& indexInGroup) const
{
    bool status = false;
    bool found  = false; // not found yet

    for (int g = 0; g < numParamGroups && !found; g++)
    {
        UTL_MidParamGroup* group = paramGroups[g].dref();
        if (!group)
            continue;

        int numParamsInGroup = group->GetNumParams();
        for (int p = 0; p < numParamsInGroup && !found; p++)
            if (group->GetParamIndex(p) == paramIndex)
            {
                groupIndex   = g;
                indexInGroup = p;
                status       = true;
                found        = true;
            }
    }

    return status;
}


bool UTL_BaseMid::IsSameParam(int                paramIndex,
                              const UTL_BaseMid& otherMid, int otherIndex) const
{
    bool isSame = false;

    if (ValidParamIndex(paramIndex) && otherMid.ValidParamIndex(otherIndex))
        isSame = formalArgs[paramIndex]->IsEqual(otherMid.formalArgs[otherIndex].dref());

    return isSame;
}

std::string processString(std::string const& input)
{
    std::string rval = input;
    // replace all newlines with escaped newlines
    boost::replace_all(rval, "\n", "\\n");
    // replace quotes with escaped quotes
    boost::replace_all(rval, "\"", "\\\"");
    return rval;
}

std::string UTL_BaseMid::GetConfigYAMLHeader()
{
    std::string   rval;
    ostringstream out;
    out << "ComposerFile:" << endl;
    out << "    type: TestMethodConfig" << endl;
    out << "    version: 1.0" << endl;
    out << "    format: yaml" << endl;
    out << endl;
    rval = out.str();
    return rval;
}

std::string UTL_BaseMid::GetConfigAsYAML(int indent) const
{
    ostringstream out;
    std::string   rval;
    out << Indent(indent) << GetName() << ":" << endl;
    out << Indent(indent + 1) << "exec_type: ";
    if (GetType() == EV_MID_FUNC_DESCRIPTOR)
        out << "user_func";
    else if (GetType() == EV_MID_TM_FAMILY)
        out << (isSureTest ? "sure_test" : "test_method");
    else
        out << "unsupported";
    out << endl;

    int numParam = GetNumParameters();
    for (int i = 0; i < numParam; i++)
    {
        const char* param_name = GetParamName(i);
        if (!param_name || !param_name[0])
            continue;
        out << Indent(indent + 1) << GetParamName(i) << ":" << endl;
        const char* type = GetParamTypeStr(i);
        if (type && type[0])
            out << Indent(indent + 2) << "type: " << type << endl;
        const type_info* type_info = GetParamTypeInfo(i);
        if (type_info)
        {
            LTXC::SVEnumMap::data_ptr_type data_ptr = LTXC::SVEnumMap::GetData(type_info);
            if (data_ptr)
            {
                out << Indent(indent + 2) << "enum: [";
                int index = 0;
                for (auto value : data_ptr->values)
                    out << (index++ ? ", \"" : "\"") << data_ptr->name << ":" << value.left << "\"";
                out << "]" << endl;
            }
        }
        int groupIndex, dummy;
        if (ParamIndexToGroup(i, groupIndex, dummy))
        {
            const char* parameter_group = GetParamGroupName(groupIndex);
            if (parameter_group && parameter_group[0])
                out << Indent(indent + 2) << "parameter-group: " << processString(parameter_group) << endl;
        }
        // const char* display_if = GetParamDisplayIfStr(i);
        // if (display_if && display_if[0])
        //     out << Indent(indent+2) << "display-if: \"" << display_if << "\"" << endl;
        const char* tooltip = GetParamTooltipStr(i);
        if (tooltip && tooltip[0])
            out << Indent(indent + 2) << "tooltip: \"" << processString(tooltip) << "\"" << endl;
        const char* description = GetParamDescriptionStr(i);
        if (description && description[0])
            out << Indent(indent + 2) << "description: \"" << processString(description) << "\"" << endl;
        bool needs_minor_id_init = ParamNeedsMinorIdInit(i);
        if (needs_minor_id_init)
            out << Indent(indent + 2) << "needs-minor-id-init: true" << endl;
        UTL_MidData::ParamDirection direction = GetParamDirection(i);
        if (direction != UTL_MidData::NO_DIRECTION)
            out << Indent(indent + 2) << "direction: " << (direction == UTL_MidData::INPUT ? "input" : "output") << endl;
        const char* default_value = GetParamDefaultValue(i);
        if (default_value && default_value[0])
            out << Indent(indent + 2) << "default-value: \"" << processString(default_value) << "\"" << endl;
        int num_finder_types = GetNumParamFinderTypes(i);
        if (num_finder_types > 0)
        {
            out << Indent(indent + 2) << "finder-types: ";
            for (int finder_type_idx = 0; finder_type_idx < num_finder_types; ++finder_type_idx)
            {
                ExprFinderMetaData::FinderType finder_type = (ExprFinderMetaData::FinderType)GetParamFinderType(i, finder_type_idx);
                out << (finder_type_idx ? "," : "") << ExprFinderMetaData::FinderTypeToString(finder_type);
            }
            out << endl;
        }
    }
    out << endl;
    rval = out.str();
    return rval;
}

void UTL_BaseMid::DebugDump__vtl(FILE* file, unsigned int indent,
                                 const char* select) const
{
    ShmBaseMid::DebugDump(file, indent);
    BaseSymbol::DebugDump__vtl(file, indent);

    fprintf(file, "%sUTL_BaseMid::DebugDump\n", Indent(indent));

    fprintf(file, "%shasBeenLoaded = %s\n", Indent(indent + 1), BooleanName(hasBeenLoaded));
    fprintf(file, "%snumParamGroups = %d\n", Indent(indent + 1), numParamGroups);

    int numParam = GetNumParameters();
    for (int i = 0; i < numParam; i++)
        GetParam(i)->DebugDump(file, indent + 1, i);

    for (int j = 0; j < numParamGroups; j++)
        paramGroups[j]->DebugDump(file, indent + 1);


    // Note we cannot dump the midData as that pointer is only valid in utlrt
    // but I think we have all the same information in our arg and group info
    std::string yaml = GetConfigAsYAML();
    fprintf(file, "%s\n", yaml.c_str());
    fprintf(file, "%sEnd of UTL_BaseMid::DebugDump\n", Indent(indent));
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_TMFamily
//
////////////////////////////////////////////////////////////////////////////////
UTL_TMFamily::UTL_TMFamily(const char* nm)
    : UTL_BaseMid(nm, EV_MID_TM_FAMILY)
    , numPhases(0)
    , globalBreakpoints(BASE_SHMINFO)
    , localBreakpoints(BASE_SHMINFO)
{
}

UTL_TMFamily::UTL_TMFamily(UTL_TMMidData& mid)
    : UTL_BaseMid(mid, EV_MID_TM_FAMILY)
    , numPhases(mid.GetNumPhases())
    , globalBreakpoints(BASE_SYMBOL_SHMINFO)
    , localBreakpoints(BASE_SYMBOL_SHMINFO)
{
    // initialize the return expression type
    const BasicVar* retType = mid.GetReturnType();
    if (retType != NULL)
    {
        SV_TYPE   svType   = retType->GetType();
        SV_CONFIG svConfig = retType->GetConfig();

        // note: they can't have an ArrayOf return value
        if (svType != SV_TYPE_NONE && svConfig != SV_CONFIG_NONE && svType != SV_ARRAY_OF)
        {
            const type_info* tInfo;
            string           typeStr;
            UTL_MidUtil::BasicVarTypeToString(*retType, typeStr, svType, svConfig, tInfo);

            SV_TYPE   dummyArrOfType;
            SV_CONFIG dummyArrOfConfig;
            UTL_MidUtil::SVTypeToExprType(returnType, dummyArrOfType, dummyArrOfConfig,
                                          svType, svConfig, typeStr.c_str());
        }
    }

    StoreLocalBreakpoints();
    StoreGlobalBreakpoints();
}


UTL_TMFamily::~UTL_TMFamily()
{
}


TMFamily* UTL_TMFamily::CreateFamilyInstance(evm_MethodPtrRec* parent)
{
    TMFamily* newInstance = NULL;

    UTL_MidData*   midPtr    = GetMidData();
    UTL_TMMidData* tmMidData = (UTL_TMMidData*)midPtr;

    if (tmMidData != NULL)
        newInstance = tmMidData->CreateFamilyInstance(parent);

    return newInstance;
}


void UTL_TMFamily::DeleteFamilyInstance(TMFamily* family)
{
    UTL_MidData*   midPtr    = GetMidData();
    UTL_TMMidData* tmMidData = (UTL_TMMidData*)midPtr;

    if (tmMidData != NULL)
        tmMidData->DeleteFamilyInstance(family);
}


void UTL_TMFamily::DebugDump__vtl(FILE* file, unsigned int indent,
                                  const char* select) const
{
    UTL_BaseMid::DebugDump__vtl(file, indent);

    fprintf(file, "%sUTL_TMFamily::DebugDump\n", Indent(indent));

    // Add breakpoint information
    fprintf(file, "%sLocalBreakpoints: ", Indent(indent + 1));
    int numloc = NumLocalBreakpoints();
    if (numloc < 1)
    {
        fprintf(file, "None\n");
    }
    else
    {
        fprintf(file, "[%d](%s", numloc, GetLocalBreakpoint(0));
        for (int jj = 1; jj < numloc; jj++)
        {
            fprintf(file, "|%s\n", GetLocalBreakpoint(jj));
        }
        fprintf(file, ")\n");
    }
    fprintf(file, "%sGlobalBreakpoints: ", Indent(indent + 1));
    int numglob = NumGlobalBreakpoints();
    if (numglob < 1)
    {
        fprintf(file, "None\n");
    }
    else
    {
        fprintf(file, "[%d](%s", numglob, GetGlobalBreakpoint(0));
        for (int jj = 1; jj < numglob; jj++)
        {
            fprintf(file, "|%s", GetGlobalBreakpoint(jj));
        }
        fprintf(file, ")\n");
    }


    fprintf(file, "%sEnd of UTL_TMFamily::DebugDump\n", Indent(indent));
}


void UTL_TMFamily::SetMidData__vtl(UTL_MidData* mid)
{
    // mid cannot be null -- UTL_BaseMid::SetMidData doesn't call the __vtl in that case
    if (mid->GetMidType() == UTL_MidData::METHOD_MID_DATA)
    {
        UTL_BaseMid::SetMidData__vtl(mid);
    }
}

bool UTL_TMFamily::StoreLocalBreakpoints()
{
    UTL_MidData*   midPtr    = GetMidData();
    UTL_TMMidData* tmMidData = (UTL_TMMidData*)midPtr;
    if (tmMidData == NULL)
        return false;

    int last = tmMidData->NumLocalBreakpoints();
    for (int ii = 0; ii < last; ii++)
    {
        const char* bpname = tmMidData->GetLocalBreakpoint(ii);
        if (bpname != NULL)
            localBreakpoints[ii].strcpy(bpname, BASE_SYMBOL_SHMINFO);
    }
    return true;
}

bool UTL_TMFamily::StoreGlobalBreakpoints()
{
    UTL_MidData*   midPtr    = GetMidData();
    UTL_TMMidData* tmMidData = (UTL_TMMidData*)midPtr;
    if (tmMidData == NULL)
        return false;

    int last = tmMidData->NumGlobalBreakpoints();
    for (int ii = 0; ii < last; ii++)
    {
        const char* bpname = tmMidData->GetGlobalBreakpoint(ii);
        globalBreakpoints[ii].strcpy(bpname, BASE_SYMBOL_SHMINFO);
    }
    return true;
}

const int UTL_TMFamily::NumLocalBreakpoints() const
{
    return localBreakpoints.LargestDefined() + 1;
}

const int UTL_TMFamily::NumGlobalBreakpoints() const
{
    return globalBreakpoints.LargestDefined() + 1;
}


const char* UTL_TMFamily::GetLocalBreakpoint(const int which) const
{
    if ((which < 0) || (which >= NumLocalBreakpoints()))
        return NULL;

    return localBreakpoints[which].GetStringSafe();
}


const char* UTL_TMFamily::GetGlobalBreakpoint(const int which) const
{
    if ((which < 0) || (which >= NumGlobalBreakpoints()))
        return NULL;

    return globalBreakpoints[which].GetStringSafe();
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_FuncDescriptor
//
////////////////////////////////////////////////////////////////////////////////
UTL_FuncDescriptor::UTL_FuncDescriptor(const char* nm)
    : UTL_BaseMid(nm, EV_MID_FUNC_DESCRIPTOR)
    , returnType()
    , returnSVType(SV_TYPE_NONE)
    , returnSVConfig(SV_CONFIG_NONE)
    , retArrOfType(SV_TYPE_NONE)
    , retArrOfConfig(SV_CONFIG_NONE)
    , returnTypeStr()
    , retTypeIsPlainBasicVar(false)
    , validForUserFunction(false)
    , clientExpressions(BASE_SYMBOL_SHMINFO)
{
}


UTL_FuncDescriptor::UTL_FuncDescriptor(UTL_FDMidData& mid)
    : UTL_BaseMid(mid, EV_MID_FUNC_DESCRIPTOR)
    , returnType()
    , returnSVType(SV_TYPE_NONE)
    , returnSVConfig(SV_CONFIG_NONE)
    , retArrOfType(SV_TYPE_NONE)
    , retArrOfConfig(SV_CONFIG_NONE)
    , returnTypeStr()
    , retTypeIsPlainBasicVar(false)
    , validForUserFunction(false)
    , clientExpressions(BASE_SYMBOL_SHMINFO)
{
    SetReturnMidData(&mid);
}


UTL_FuncDescriptor::~UTL_FuncDescriptor()
{
    int listLen = clientExpressions.GetSize();
    for (int i = listLen - 1; i >= 0; i--)
    {
        if (!clientExpressions[i].IsNull())
        {
            Expr* expr = clientExpressions[i].dref();
            // Note that the legacy EVO_UFMid destructor called Expr::Reset, which does all
            // the NEEDS_PARSE/NEEDS_EVAL stuff we want, reset type/value and
            // and destroys the rpn list (note that destroying the rpn list is going to
            // result in removing this expr from the list, so when we return from this
            // call, this slot in the list is now NULL). But reset also does some stuff I
            // don't want it to do like freeing the input string and setting
            // SYSTEM_DEFAULTED_VALUE  -- I don't think we should reset the string -- I
            // just want it to reparse when it is needed next and error at that point if it
            // doesn't find the function...
            //
            // So I added the new function that does what I want here.
            expr->ClearRpn();
        }
    }
}


void UTL_FuncDescriptor::SetMidData__vtl(UTL_MidData* mid)
{
    // mid cannot be null -- UTL_BaseMid::SetMidData doesn't call the __vtl in that case
    if (mid->GetMidType() == UTL_MidData::FUNCTION_MID_DATA)
    {
        UTL_BaseMid::SetMidData__vtl(mid);
        SetReturnMidData((UTL_FDMidData*)mid);
    }
}


static bool typeOkForUserFunc(SV_TYPE svType, SV_CONFIG svConfig)
{
    bool ok = false;

    // user function args and return types must be single site because of how calling
    // them works from Expr::evaluate except for PinM and PinML that aren't really M's
    // no array_of
    // also no struct or list because I don't have support for them anywhere yet
    if ((svType == SV_PIN && (svConfig == SV_SCALAR_M || svConfig == SV_LIST_M))
        || (svType == SV_INT || svType == SV_UINT || svType == SV_FLOAT || svType == SV_BOOL || svType == SV_STRING || svType == SV_PIN || svType == SV_OBJECT || svType == SV_ENUM)
               && (svConfig == SV_SCALAR_S || svConfig == SV_ARRAY_S1D || svConfig == SV_LIST_S || svConfig == SV_ARRAY_S2D || svConfig == SV_ARRAY_S3D))
        ok = true;
    else if (svType == SV_OBJECT && svConfig == SV_CONFIG_NONE)
        // this is my indicator that we have an Object
        ok = true;

    return ok;
}


void UTL_FuncDescriptor::SetReturnMidData(UTL_FDMidData* mid)
{
    returnSVType   = mid->GetReturnType();
    returnSVConfig = mid->GetReturnConfig();

    const char* retTStr = mid->GetRetTypeStr();
    returnTypeStr.strcpy(retTStr, BASE_SYMBOL_SHMINFO);
    retTypeIsPlainBasicVar = (strcmp(retTStr, "BasicVar") == 0);

    if (returnSVType == SV_TYPE_NONE && returnSVConfig == SV_CONFIG_NONE && strcmp(returnTypeStr, "BasicVar") == 0)
    {
        returnType.SetType(EXPR_ANY);
    }
    else
        UTL_MidUtil::SVTypeToExprType(returnType, retArrOfType, retArrOfConfig,
                                      mid->GetReturnType(), mid->GetReturnConfig(),
                                      returnTypeStr);

    // check return type and arg types for user function validity
    // note that plain BasicVar as either arguments or return types is not supported yet.
    bool retTypeOkForUF = false;
    if (!retTypeIsPlainBasicVar)
        retTypeOkForUF = typeOkForUserFunc(returnSVType, returnSVConfig);
    if (retTypeOkForUF)
    {
        bool argsOk    = true;
        int  numParams = GetNumParameters();
        for (int i = 0; i < numParams && argsOk; i++)
        {
            UTL_MidParam* param = formalArgs[i].dref();
            if (param->GetDirection() != UTL_MidData::INPUT) // only input args
                argsOk = false;
            else
                argsOk = typeOkForUserFunc(param->GetSVType(), param->GetSVConfig());
        }
        if (argsOk)
            validForUserFunction = true;
    }
}


const ExprType& UTL_FuncDescriptor::GetReturnExprType() const
{
    return returnType;
}


SV_TYPE UTL_FuncDescriptor::GetReturnSVType() const
{
    return returnSVType;
}


SV_CONFIG UTL_FuncDescriptor::GetReturnSVConfig() const
{
    return returnSVConfig;
}


const char* UTL_FuncDescriptor::GetReturnTypeStr() const
{
    return returnTypeStr.dref();
}


bool UTL_FuncDescriptor::ReturnTypeIsPlainBasicVar() const
{
    return retTypeIsPlainBasicVar;
}


const type_info* UTL_FuncDescriptor::GetReturnTypeInfo() const
{
    const type_info* typeInfo = NULL;

    UTL_MidData* midPtr = GetMidData();

    // I do not want to store this pointer -- it is only valid in the utlrt process
    // I am already storing the mid data pointer here which is also only valid in the
    // utlrt process, so use it to get the type info. Note that GetMidData will return
    // NULL if not EXEC_LIB
    if (midPtr != NULL)
    {
        typeInfo = ((UTL_FDMidData*)midPtr)->GetReturnTypeInfo();
    }

    return typeInfo;
}


bool UTL_FuncDescriptor::ValidForUserFunction() const
{
    return validForUserFunction;
}


void UTL_FuncDescriptor::AddClientExpression(Expr* expr)
{
    if (expr == NULL)
        return;
    int index                = clientExpressions.FindEmpty();
    clientExpressions[index] = *expr;
}


void UTL_FuncDescriptor::RemoveClientExpression(Expr* expr)
{
    if (expr == NULL)
        return;

    int listLen = clientExpressions.GetSize();
    for (int i = listLen - 1; i >= 0; i--)
    {
        // If the slot is empty, the dref will return NULL
        // but we already know expr is not NULL, so this check is sufficient
        if (clientExpressions[i].dref() == expr)
        {
            clientExpressions[i].SetNull();
            break;
        }
    }
}


BasicVar UTL_FuncDescriptor::Execute(BasicVar* params, int numActualParams)
{
    UTL_MidData* midPtr = GetMidData();
    if (midPtr != NULL)
        return ((UTL_FDMidData*)midPtr)->Execute(params, numActualParams);
    else
        return BasicVar();
}


void UTL_FuncDescriptor::DebugDump__vtl(FILE* file, unsigned int indent,
                                        const char* select) const
{
    UTL_BaseMid::DebugDump__vtl(file, indent);

    fprintf(file, "%sUTL_FuncDescriptor::DebugDump\n", Indent(indent));

    fprintf(file, "%sReturn ExprType:\n", Indent(indent + 1));
    returnType.DebugDump(file, indent + 1);

    fprintf(file, "%sreturnSVType = %s, returnSVConfig = %s\n", Indent(indent + 1),
            UTL_SV_Helpers::TypeName(returnSVType), UTL_SV_Helpers::ConfigName(returnSVConfig));
    fprintf(file, "%sretArrOfType = %s, retArrOfConfig = %s\n", Indent(indent + 1),
            UTL_SV_Helpers::TypeName(retArrOfType), UTL_SV_Helpers::ConfigName(retArrOfConfig));
    fprintf(file, "%sreturnTypeStr = %s, retTypeIsPlainBasicVar = %s\n", Indent(indent + 1),
            (char*)returnTypeStr, (retTypeIsPlainBasicVar ? "true" : "false"));
    fprintf(file, "%svalidForUserFunction = %s, clientExpr: ", Indent(indent + 1),
            (validForUserFunction ? "true" : "false"));
    for (int i = 0; i < clientExpressions.LargestDefined() + 1; i++)
    {
        if (!clientExpressions[i].IsNull())
            fprintf(file, "%s ", clientExpressions[i]->to_cmd_line());
    }
    fprintf(file, "\n");


    fprintf(file, "%sEnd of UTL_FuncDescriptor::DebugDump\n", Indent(indent));
}


////////////////////////////////////////////////////////////////////////////////
//
//  class UTL_DatalogMethod
//
////////////////////////////////////////////////////////////////////////////////
UTL_DatalogMethod::UTL_DatalogMethod(const char* nm)
    : UTL_BaseMid(nm, EV_MID_DATALOG_METHOD)
    , NumFormats(0)
    , FormatNames(BASE_SHMINFO)
    , AttributeNames(BASE_SHMINFO)
    , AttributeValues(BASE_SHMINFO)
    , DestinationDisables(BASE_SHMINFO)
{
#if defined(PHASE_EXEC_LIB)
    // SPR148615 delete instance after we're done using it
    // CreateInstance() creates an instance of the DatalogMethod then uses it to fill out the member variables on UTL_DatalogMethod
    // This instance is not used against afterward and can be deleted
    delete CreateInstance();
#endif
}

UTL_DatalogMethod::UTL_DatalogMethod(UTL_DatalogMethodMidData& mid)
    : UTL_BaseMid(mid, EV_MID_DATALOG_METHOD)
    , NumFormats(0)
    , FormatNames(BASE_SHMINFO)
    , AttributeNames(BASE_SHMINFO)
    , AttributeValues(BASE_SHMINFO)
    , DestinationDisables(BASE_SHMINFO)
{
#if defined(PHASE_EXEC_LIB)
    // SPR148615 delete instance after we're done using it
    // CreateInstance() creates an instance of the DatalogMethod then uses it to fill out the member variables on UTL_DatalogMethod
    // This instance is not used against afterward and can be deleted
    delete CreateInstance();
#endif
}

#if defined(PHASE_EXEC_LIB)
// SPR148615 - zaps any datalogs matching 'dlog' from the Arr
// Also clears the recs for these datalogs
void RemoveDatalog(UTL_DLMethod1D& Arr, evm_MethodPtrRecArray& Recs, const UTL_DatalogMethod* dlog)
{
    int alen = Arr.LargestDefined() + 1;
    Recs.PreSize(alen);

    for (int ii = 0; ii < alen; ii++)
    {
        if (Arr[ii].dref() == dlog)
        {
            evm_MethodPtrRec* rec = Recs[ii].dref();
            if (rec)
                rec->ClearUtlDatalogMethodPtr();
            Arr[ii].Zap();
        }
    }
}

// SPR148615 - update any entries in Arr that match 'old_dlog' to instead point to 'new_dlog'
void DoUpdateTestProg(UTL_DLMethod1D& Arr, evm_MethodPtrRecArray& Recs, const UTL_DatalogMethod* new_dlog, const UTL_DatalogMethod* old_dlog)
{
    int alen = Arr.LargestDefined() + 1;
    Recs.PreSize(alen);

    for (int ii = 0; ii < alen; ii++)
    {
        if (Arr[ii].dref() == old_dlog)
        {
            Arr[ii]               = new_dlog;
            evm_MethodPtrRec* rec = Recs[ii].dref();
            if (rec)
                rec->PutUtlDatalogPtr(*new_dlog);
        }
    }
}
#endif

UTL_DatalogMethod::~UTL_DatalogMethod()
{
#if defined(PHASE_EXEC_LIB)
    RemoveDatalog(EV_CURTP->GetUTLDlogImmediate(), EV_CURTP->GetUTLDlogImmediateRecs(), this);
    RemoveDatalog(EV_CURTP->GetUTLDlogBuffered(), EV_CURTP->GetUTLDlogBufferedRecs(), this);
#endif
}


void UTL_DatalogMethod::UpdateTestProg(const UTL_DatalogMethod* oldPtr) const
{
#if defined(PHASE_EXEC_LIB)
    DoUpdateTestProg(EV_CURTP->GetUTLDlogImmediate(), EV_CURTP->GetUTLDlogImmediateRecs(), this, oldPtr);
    DoUpdateTestProg(EV_CURTP->GetUTLDlogBuffered(), EV_CURTP->GetUTLDlogBufferedRecs(), this, oldPtr);
#endif
}

int UTL_DatalogMethod::
    GetNumFormats() const
{
    return NumFormats;
}

const char* UTL_DatalogMethod::
    GetFormatName(int index) const
{
    if ((index >= 0) && (index < NumFormats))
        return FormatNames[index].dref();
    return NULL;
}

int UTL_DatalogMethod::
    GetNumAttributes() const
{
    return AttributeNames.LargestDefined() + 1;
}

const char* UTL_DatalogMethod::
    GetAttributeName(int index) const
{
    if ((index >= 0) && (index < AttributeNames.GetSize()))
        return AttributeNames[index].dref();
    return NULL;
}

bool UTL_DatalogMethod::
    GetAttributeValue(int index) const
{
    if ((index >= 0) && (index < AttributeValues.GetSize()))
        return (AttributeValues[index] != 0) ? true : false;
    return false;
}

bool UTL_DatalogMethod::
    GetDestinationDisable(const char* format, int which) const
{
    if ((which >= 0) && (which < 32) && (format != NULL) && (strlen(format) > 0))
    { // This is a bitfield
        for (int ii = 0; ii < FormatNames.LargestDefined() + 1; ii++)
        {
            const char* format_n = FormatNames[ii].dref();
            if ((format_n != NULL) && (strcmp(format, format_n) == 0))
                return (DestinationDisables[ii] & (1 << which)) ? true : false;
        }
    }
    return false;
}

DatalogMethod* UTL_DatalogMethod::CreateInstance()
{
    DatalogMethod* newInstance = NULL;

    UTL_MidData*              midPtr    = GetMidData();
    UTL_DatalogMethodMidData* tmMidData = (UTL_DatalogMethodMidData*)midPtr;

    if (tmMidData != NULL)
        newInstance = tmMidData->CreateInstance();

#ifdef PHASE_EXEC_LIB
    if (newInstance != NULL)
    {
        NumFormats = newInstance->GetNumFormats();
        int ii     = 0;
        for (ii = 0; ii < NumFormats; ii++)
        {
            FormatNames[ii].strcpy(newInstance->GetFormatName(ii), BASE_SHMINFO);
            DestinationDisables[ii] = ~(newInstance->GetValidDestinations(newInstance->GetFormatName(ii)));
        }
        int nattrs = newInstance->GetNumAttributes();
        int cnt    = 0;
        for (ii = 0; ii < nattrs; ii++)
        {
            const char* attr_name = newInstance->GetAttributeName(ii);
            if (attr_name != NULL)
            {
                AttributeNames[cnt].strcpy(attr_name, BASE_SHMINFO);
                AttributeValues[cnt++] = newInstance->GetAttributeValue(ii);
            }
        }
    }
#endif

    return newInstance;
}


void UTL_DatalogMethod::DebugDump__vtl(FILE* file, unsigned int indent,
                                       const char* select) const
{
    fprintf(file, "%sDebugDump of %s, %s:\n", Indent(indent),
            ev_GetTypeStr(GetType()), GetFullName());

    UTL_BaseMid::DebugDump__vtl(file, indent);

    fprintf(file, "%sNumFormats = %d\n", Indent(indent + 1), GetNumFormats());
    for (int ii = 0; ii < NumFormats; ii++)
        fprintf(file, "%sFormat[%d] = %s, Disables = 0x%X\n", Indent(indent + 2), ii, EV_NS(GetFormatName(ii)), DestinationDisables[ii]);

    fprintf(file, "%sEnd of DebugDump of %s, %s\n", Indent(indent),
            ev_GetTypeStr(GetType()), GetFullName());
}


void UTL_DatalogMethod::SetMidData__vtl(UTL_MidData* mid)
{
    // mid cannot be null -- UTL_BaseMid::SetMidData doesn't call the __vtl in that case
    if (mid->GetMidType() == UTL_MidData::DATALOG_METHOD_MID_DATA)
    {
        UTL_BaseMid::SetMidData__vtl(mid);
    }
}
