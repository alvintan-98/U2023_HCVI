////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// #include "aio.tab.h"
// #include "aio_limittable.hxx"
// #include "CodedString.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/LimitTable.h"
#include "converters/convertLimitTable.h"
#include "converters/convertBaseObject.h"


using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetLimitTable function (which takes a LimitTable BaseSymbol object as input and
// outputs a ProgramData::LimitTable object) with the central dispatcher.
std::shared_ptr<ProgramData::LimitTable> GetLimitTable(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerLimitTable(EV_LIMIT_TABLE, GetLimitTable);

    void LoadLimitSet(UTL_LimitStruct* limitStruct, const ProgramData::LimitTable_LimitSet& limitSet, int testNum, int limitSetIndex)
    {
        if (limitSet.lowLimit)
            LoadExpression(limitStruct->AllocLowLimitExpr(limitSetIndex), *limitSet.lowLimit);

        if (limitSet.highLimit)
            LoadExpression(limitStruct->AllocHighLimitExpr(limitSetIndex), *limitSet.highLimit);

        if (limitSet.bin)
        {
            BaseSymbol* obj = GetReferencedObject(*limitSet.bin, true, true);
            if (obj && obj->GetType() == EV_BIN)
                limitStruct->SetFailBin((EVO_Bin*)obj, limitSetIndex);
            else
                ObjectProcessorError("Undefined Bin '%s' in LimitStruct %d", limitSet.bin->name.value_or("").c_str(), testNum);
        }
    }

    void LoadQALimitSet(UTL_LimitStruct* limitStruct, const ProgramData::LimitTable_LimitSet& limitSet, int testNum)
    {
        if (limitSet.lowLimit)
            LoadExpression(limitStruct->AllocQALowLimitExpr(), *limitSet.lowLimit);

        if (limitSet.highLimit)
            LoadExpression(limitStruct->AllocQAHighLimitExpr(), *limitSet.highLimit);

        if (limitSet.bin)
        {
            BaseSymbol* obj = GetReferencedObject(*limitSet.bin, true, true);
            if (obj && obj->GetType() == EV_BIN)
                limitStruct->SetQABin((EVO_Bin*)obj);
            else
                ObjectProcessorError("Undefined Bin '%s' in LimitStruct %d QALimits", limitSet.bin->name.value_or("").c_str(), testNum);
        }
    }

    vector<double> ConvertGBArray(const std::vector<ProgramData::Field<double>>& pdArr)
    {
        vector<double> arr;
        arr.reserve(pdArr.size());
        for (auto&val : pdArr)
        {
            if (val)
                arr.push_back(*val);
        }
        return arr;
    }

    void LoadLimitStruct(UTL_LimitStruct* limitStruct, UTL_LimitTable* limitTable, const ProgramData::LimitTable_LimitStruct& pdLimitStruct)
    {
        if (!limitStruct)
            return;

        if (pdLimitStruct.testNumber)
            limitStruct->SetTestNumber(*pdLimitStruct.testNumber);

        if (pdLimitStruct.increment)
            limitStruct->SetIncrement(convert(*pdLimitStruct.increment));

        if (pdLimitStruct.arrayEnd)
            limitStruct->SetArrayEnd(*pdLimitStruct.arrayEnd);

        if (pdLimitStruct.name)
            limitStruct->SetName(pdLimitStruct.name->c_str());

        int lastSet = pdLimitStruct.limitSets.size();
        for (int index = 0; index < lastSet; ++index)
        {
            auto limitSetField = pdLimitStruct.limitSets[index];
            if (limitSetField)
                LoadLimitSet(limitStruct, *limitSetField, pdLimitStruct.testNumber.value_or(-1), index);
            else if (index != (lastSet - 1) && index == limitTable->GetMaxNumLimitSets())
                limitTable->AddLimitSet(); // put an empty to make space
        }

        if (pdLimitStruct.qaLimitSet)
            LoadQALimitSet(limitStruct, *pdLimitStruct.qaLimitSet, pdLimitStruct.testNumber.value_or(-1));

        if (pdLimitStruct.simValue)
            LoadExpression(limitStruct->AllocSimValueExpr(), *pdLimitStruct.simValue);

        if (pdLimitStruct.units)
            limitStruct->SetUnits(pdLimitStruct.units->c_str());

        if (pdLimitStruct.datalogText)
            limitStruct->SetDlogText(pdLimitStruct.datalogText->c_str());

        if (pdLimitStruct.skipEnable)
            limitStruct->SetSkippingEnable(*pdLimitStruct.skipEnable);

        if (pdLimitStruct.sampleEnable)
            limitStruct->SetSamplingEnable(*pdLimitStruct.sampleEnable);

        if (pdLimitStruct.sampleStartAfter)
            limitStruct->SetSamplingStartAfter(*pdLimitStruct.sampleStartAfter);

        if (pdLimitStruct.sampleInterval)
            limitStruct->SetSamplingInterval(*pdLimitStruct.sampleInterval);

        limitStruct->SetUserPrivacy(ProgramData::convert(pdLimitStruct.privacy.value_or(ProgramData::BaseObject_Privacy::Inherit)));

        // for csv file only
        if (!pdLimitStruct.lowGuardband.empty())
            limitStruct->SetLowGuardBand(ConvertGBArray(pdLimitStruct.lowGuardband));
        if (!pdLimitStruct.highGuardband.empty())
            limitStruct->SetHighGuardBand(ConvertGBArray(pdLimitStruct.highGuardband));
    }

    void LoadLimitStruct(UTL_LimitTable* limitTable, const ProgramData::LimitTable_LimitStruct& limitStruct)
    {
        if (limitTable && limitStruct.testNumber)
            LoadLimitStruct(limitTable->AddLimit(), limitTable, limitStruct);
    }

    void LoadFileHeader(LimitTableFileHeader* fileHeader, const ProgramData::LimitTable_FileHeader& limitTable_fileHeader)
    {
        if (!fileHeader)
            return;

        if (limitTable_fileHeader.name)
            fileHeader->SetName(limitTable_fileHeader.name->c_str());

        if (limitTable_fileHeader.limitType)
            fileHeader->SetLimitType(limitTable_fileHeader.limitType->c_str());

        if (limitTable_fileHeader.revision)
            fileHeader->SetRevision(limitTable_fileHeader.revision->c_str());

        if (limitTable_fileHeader.date)
            fileHeader->SetDate(limitTable_fileHeader.date->c_str());

        if (limitTable_fileHeader.comment)
            fileHeader->SetComment(limitTable_fileHeader.comment->c_str());

        fileHeader->SetQAEnable(limitTable_fileHeader.qaEnable.value_or(false));

        if (limitTable_fileHeader.qaSubFlow)
        {
            BaseSymbol* obj = GetReferencedObject(*limitTable_fileHeader.qaSubFlow);
            if (obj && obj->GetType() == EV_SHARED_SUBFLOW)
                fileHeader->SetQASubFlow(static_cast<EVO_SharedSubFlow*>(obj)->GetSubFlow(0));
            else
                ObjectProcessorError("Undefined SubFlow '%s' in FileHeader", limitTable_fileHeader.qaSubFlow->name.value_or("").c_str());
        }

        if (limitTable_fileHeader.qaBin)
        {
            BaseSymbol* obj = GetReferencedObject(*limitTable_fileHeader.qaBin);
            if (obj && obj->GetType() == EV_BIN)
                fileHeader->SetQABin((EVO_Bin*)obj);
            else
                ObjectProcessorError("Undefined Bin '%s' in FileHeader", limitTable_fileHeader.qaBin->name.value_or("").c_str());
        }

        if (limitTable_fileHeader.qaSampleBin)
        {
            BaseSymbol* obj = GetReferencedObject(*limitTable_fileHeader.qaSampleBin);
            if (obj && obj->GetType() == EV_BIN)
                fileHeader->SetQASampleBin((EVO_Bin*)obj);
            else
                ObjectProcessorError("Undefined Bin '%s' in FileHeader", limitTable_fileHeader.qaSampleBin->name.value_or("").c_str());
        }

        if (limitTable_fileHeader.qaStartAfter)
            fileHeader->SetQAStartAfter(*limitTable_fileHeader.qaStartAfter);
        if (limitTable_fileHeader.qaInterval)
            fileHeader->SetQAInterval(*limitTable_fileHeader.qaInterval);
        if (limitTable_fileHeader.qaStopAfter)
            fileHeader->SetQAStopAfter(*limitTable_fileHeader.qaStopAfter);
        if (limitTable_fileHeader.qaRetestCount)
            fileHeader->SetQARetestCount(*limitTable_fileHeader.qaRetestCount);

        fileHeader->SetQAKeepProductionPassBin(limitTable_fileHeader.qaKeepProductionPassBin.value_or(true));
        fileHeader->SetQALimitsRequired(limitTable_fileHeader.qaLimitsRequired.value_or(false));
        fileHeader->SetQASampleAllSites(limitTable_fileHeader.qaSampleAllSites.value_or(false));

        fileHeader->SetDowngradingEnable(limitTable_fileHeader.downgradingEnable.value_or(false));
        fileHeader->SetSkippingEnable(limitTable_fileHeader.skippingEnable.value_or(false));
        fileHeader->SetSamplingEnable(limitTable_fileHeader.samplingEnable.value_or(false));
        fileHeader->SetImprovedScaling(limitTable_fileHeader.improvedScaling.value_or(false));

        // set the default to ExecutionOrder if not defined
        fileHeader->SetBinPriority(convert(limitTable_fileHeader.binPriority.value_or(ProgramData::LimitTable_BinPriority::ExecutionOrder)));
    }
} // anonymous namespace

void BaseSymbolLoadVisitor::visit(const ProgramData::LimitTable& programDataObject)
{
    if (object->GetType() != EV_LIMIT_TABLE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    UTL_LimitTable* limitTable = static_cast<UTL_LimitTable*>(object);

    if (limitTable == nullptr)
        return;

    LoadBaseSymbol(programDataObject, object);

    limitTable->SetLoaded();

    limitTable->SetOriginalObject(true); // indicates this object was already existing
    if (programDataObject.csvFileStr)
        limitTable->SetCSVFile(programDataObject.csvFileStr->c_str(), false);
    else if (programDataObject.csvFile)
        LoadExpression(limitTable->AllocCSVFileExpr(), *programDataObject.csvFile);

    limitTable->SetGuardBandOption(convert(programDataObject.guardBandOption.value_or(ProgramData::LimitTable_GuardBandOption::Off)));

    if (programDataObject.limitDefault)
        LoadLimitStruct(limitTable->AddLimitDefault(), limitTable, *programDataObject.limitDefault);

    if (programDataObject.fileHeader)
        LoadFileHeader(limitTable->AddFileHeader(), *programDataObject.fileHeader);

    // load limits of no group
    for (auto noGroupLimit : programDataObject.noGroupLimits)
        if (noGroupLimit)
            LoadLimitStruct(limitTable, *noGroupLimit);

    for (auto groupField : programDataObject.groups)
    {
        if (groupField)
        {
            const ProgramData::LimitTable_Group group(*groupField);
            if (group.name)
            {
                limitTable->AddGroup(group.name->c_str());
                for (auto limitStructField : group.limits)
                    if (limitStructField)
                        LoadLimitStruct(limitTable, *limitStructField);
            }
        }
    }
}

ProgramData::LimitTable_LimitSet GetLimitSet(const Expr* low, const Expr* high, const EVO_Bin* bin)
{
    ProgramData::LimitTable_LimitSet rval;
    if (low)
        rval.lowLimit = GetExpression(low);
    if (high)
        rval.highLimit = GetExpression(high);
    if (bin)
    {
        auto reference = GetReferenceToBaseSymbol(bin);
        rval.bin       = static_cast<ProgramData::Bin_Reference*>(&reference);
    }
    return rval;
}

ProgramData::LimitTable_LimitStruct GetLimitStruct(const UTL_LimitStruct* limitStruct)
{
    ProgramData::LimitTable_LimitStruct rval;
    // Field<int>                              testNumber;
    // Field<std::string>                      name;
    // Field<Expression>                       simValue;
    // Field<std::string>                      units;
    // Field<std::string>                      datalogText;
    // Field<LimitTable_Increment>             increment;
    // Field<bool>                             arrayEnd;
    // std::vector<Field<LimitTable_LimitSet>> limitSets;
    // Field<LimitTable_LimitSet>              qaLimitSet;
    // Field<bool>                             skipEnable;
    // Field<bool>                             sampleEnable;
    // Field<int>                              sampleStartAfter;
    // Field<int>                              sampleInterval;
    // Field<BaseObject_Privacy>               privacy; // Controls whether data is visible in a secure program.

    bool isDefault = limitStruct->IsDefault(); // is the limitDefault member of the parent table

    rval.units       = limitStruct->GetUnits();
    rval.datalogText = limitStruct->GetDlogText();

    if (!isDefault)
    {
        rval.name       = limitStruct->GetName();
        rval.testNumber = limitStruct->GetTestNumber();
    }

    const Expr* simValue = limitStruct->GetSimValue();
    if (simValue)
        rval.simValue = GetExpression(simValue);

    UTL_LimitStruct::IncrementType inc = limitStruct->GetIncrement();
    if (inc != UTL_LimitStruct::NoInc) // default is NoInc
        rval.increment = ProgramData::convert(inc);

    if (limitStruct->GetArrayEnd()) // default is false
        rval.arrayEnd = true;

    if (limitStruct->GetSkippingEnable()) // default is false
        rval.skipEnable = true;

    if (limitStruct->GetSamplingEnable()) // default is false
        rval.sampleEnable = true;

    int samplingStartAfter = limitStruct->GetSamplingStartAfter();
    if (samplingStartAfter >= 0)
        rval.sampleStartAfter = samplingStartAfter;

    int samplingInterval = limitStruct->GetSamplingInterval();
    if (samplingInterval >= 0)
        rval.sampleInterval = samplingInterval;

    const UTL_LimitTable* parent = limitStruct->GetParent();
    int                   max    = parent ? parent->GetMaxNumLimitSets() : 0;
    rval.limitSets.resize(max);
    for (int setIdx = 0; setIdx < max; ++setIdx)
        if (limitStruct->GetLowLimit(setIdx) || limitStruct->GetHighLimit(setIdx) || limitStruct->GetFailBin(setIdx))
            rval.limitSets[setIdx] = GetLimitSet(limitStruct->GetLowLimit(setIdx), limitStruct->GetHighLimit(setIdx), limitStruct->GetFailBin(setIdx));

    if (limitStruct->GetQALowLimit() || limitStruct->GetQAHighLimit() || limitStruct->GetQABin())
        rval.qaLimitSet = GetLimitSet(limitStruct->GetQALowLimit(), limitStruct->GetQAHighLimit(), limitStruct->GetQABin());

    stgcore::Privacy privacy = limitStruct->GetUserPrivacy();
    if (privacy != stgcore::Privacy::Inherit)
        rval.privacy = ProgramData::convert(privacy);

    // for csv file only
    auto lowGB = limitStruct->GetLowGBPtr();
    if (lowGB)
    {
        int num = limitStruct->GetNumLowGB();
        for (int idx = 0; idx < num; ++idx)
            rval.lowGuardband.push_back(lowGB->GetData(idx));
    }
    auto highGB = limitStruct->GetHighGBPtr();
    if (highGB)
    {
        int num = limitStruct->GetNumHighGB();
        for (int idx = 0; idx < num; ++idx)
            rval.highGuardband.push_back(highGB->GetData(idx));
    }

    return rval;
}

ProgramData::LimitTable_Group GetGroup(const LimitTableGroup* group)
{
    ProgramData::LimitTable_Group rval;

    if (!group)
        return rval;

    rval.name = group->GetName();

    int numLimits = group->GetNumLimits();
    rval.limits.resize(numLimits);
    for (int idx = 0; idx < numLimits; ++idx)
    {
        UTL_LimitStruct* limit = group->GetParent()->GetLimitById(group->GetLimitId(idx));
        if (limit && !limit->ByObjAccess()) // save if not created by object access
            rval.limits[idx] = GetLimitStruct(limit);
    }
    return rval;
}

ProgramData::LimitTable_FileHeader GetFileHeader(const LimitTableFileHeader* fileHeader)
{
    ProgramData::LimitTable_FileHeader rval;

    if (!fileHeader)
        return rval;

    rval.name      = fileHeader->GetName();
    rval.limitType = fileHeader->GetLimitType();
    rval.revision  = fileHeader->GetRevision();
    rval.date      = fileHeader->GetDate();
    rval.comment   = fileHeader->GetComment();
    if (fileHeader->GetDowngradingEnable())
        rval.downgradingEnable = true;

    LimitTableFileHeader::BinPriority binPriority = fileHeader->GetBinPriority();
    if (binPriority != LimitTableFileHeader::Undefined)
        rval.binPriority = ProgramData::convert(binPriority);

    if (fileHeader->GetSamplingEnable())
        rval.samplingEnable = true;

    if (fileHeader->GetSkippingEnable())
        rval.skippingEnable = true;

    if (fileHeader->GetQAEnable())
        rval.qaEnable = true;

    const EVO_SubFlow* qaSubFlow = fileHeader->GetQASubFlow();
    if (qaSubFlow)
    {
        const EVO_SharedSubFlow* sharedSubFlow = const_cast<EVO_SubFlow*>(qaSubFlow)->GetSharedSubFlow();
        auto                     reference     = GetReferenceToBaseSymbol(sharedSubFlow);
        rval.qaSubFlow                         = static_cast<ProgramData::SubFlow_Reference*>(&reference);
    }
    const EVO_Bin* bin = fileHeader->GetQABin();
    if (bin)
    {
        auto reference = GetReferenceToBaseSymbol(bin);
        rval.qaBin     = static_cast<ProgramData::Bin_Reference*>(&reference);
    }

    const EVO_Bin* sampleBin = fileHeader->GetQASampleBin();
    if (sampleBin)
    {
        auto reference   = GetReferenceToBaseSymbol(sampleBin);
        rval.qaSampleBin = static_cast<ProgramData::Bin_Reference*>(&reference);
    }

    int qaStartAfter = fileHeader->GetQAStartAfter();
    if (qaStartAfter >= 0)
        rval.qaStartAfter = qaStartAfter;

    int qaInterval = fileHeader->GetQAInterval();
    if (qaInterval >= 0)
        rval.qaInterval = qaInterval;

    int qaStopAfter = fileHeader->GetQAStopAfter();
    if (qaStopAfter >= 0)
        rval.qaStopAfter = qaStopAfter;

    int qaRetestCount = fileHeader->GetQARetestCount();
    if (qaRetestCount > 0)
        rval.qaRetestCount = qaRetestCount;

    rval.qaKeepProductionPassBin = fileHeader->GetQAKeepProductionPassBin();
    rval.qaLimitsRequired        = fileHeader->GetQALimitsRequired();
    rval.qaSampleAllSites        = fileHeader->GetQASampleAllSites();
    if (fileHeader->GetImprovedScaling())
        rval.improvedScaling = true;

    return rval;
}


std::shared_ptr<ProgramData::LimitTable> GetLimitTable(const BaseSymbol* object, bool ignoreCsvFile)
{
    tr_check_shm_sem_c                       CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::LimitTable> rval = std::shared_ptr<ProgramData::LimitTable>(new ProgramData::LimitTable());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_LIMIT_TABLE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const UTL_LimitTable* limitTable = static_cast<const UTL_LimitTable*>(object);

    const Expr* csvFile = limitTable->GetCSVFile();
    if (!ignoreCsvFile && csvFile && !csvFile->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        if (csvFile->IsSingleStringLiteral())
            rval->csvFileStr = csvFile->GetValue(NATURAL_FORMAT);
        else
            rval->csvFile = GetExpression(csvFile);
    }
    else
    {
        const LimitTableFileHeader* fileHeader = limitTable->GetFileHeader();
        if (fileHeader)
            rval->fileHeader = GetFileHeader(fileHeader);

        // save groups
        int numGroups = limitTable->GetNumGroups();
        for (int idx = 0; idx < numGroups; ++idx)
        {
            ProgramData::LimitTable_Group group = GetGroup(limitTable->GetGroup(idx));
            if (group.name)
                rval->groups.push_back(group);
            else
                for (auto limitField : group.limits)
                    rval->noGroupLimits.push_back(limitField);
        }
    }
    rval->guardBandOption = ProgramData::convert(limitTable->GetGuardBandOption());

    if (limitTable->GetLimitDefault())
        rval->limitDefault = GetLimitStruct(limitTable->GetLimitDefault());

    return rval;
}

std::shared_ptr<ProgramData::LimitTable> GetLimitTable(const BaseSymbol* object)
{
    return GetLimitTable(object, false);
}

////////////////////////////////////////////////////////////////////////////////
//  Class UNA_LimitSet
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
#ifdef LEGACY_ASCII
void UNA_LimitSet::load(UTL_LimitStruct* limit, int index, int testNum)
{
    if (_lowLimit)
        _lowLimit->Load(limit->AllocLowLimitExpr(index));

    if (_highLimit)
        _highLimit->Load(limit->AllocHighLimitExpr(index));

    if (_bin.IsValid())
    {
        _bin.SetOperationFlag();
        BaseSymbol* obj = _bin.GetObjAndLoad();
        if (!obj)
            obj = _bin.GetForwardRef();
        if (obj && obj->GetType() == EV_BIN)
            limit->SetFailBin((EVO_Bin*)obj, index);
        else
            EV_AIO_ERR_2("Undefined Bin '%s' in LimitStruct %d", _bin.GetObjName(), testNum);
    }
}

//------------------------------------------------------------------------------
void UNA_LimitSet::loadQA(UTL_LimitStruct* limit, int testNum)
{
    if (_lowLimit)
        _lowLimit->Load(limit->AllocQALowLimitExpr());

    if (_highLimit)
        _highLimit->Load(limit->AllocQAHighLimitExpr());

    if (_bin.IsValid())
    {
        _bin.SetOperationFlag();
        BaseSymbol* obj = _bin.GetObjAndLoad();
        if (obj && obj->GetType() == EV_BIN)
            limit->SetQABin((EVO_Bin*)obj);
        else
            EV_AIO_ERR_2("Undefined Bin '%s' in LimitStruct %d QALimits", _bin.GetObjName(), testNum);
    }
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_LimitStruct
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNA_LimitStruct::load(UTL_LimitTable& limitTable)
{
    if (_testNumber > 0)
        load(limitTable.AddLimit(), limitTable);
}

//------------------------------------------------------------------------------
void UNA_LimitStruct::load(UTL_LimitStruct* limit, UTL_LimitTable& limitTable)
{
    if (!limit)
        return;

    if (_testNumber > 0)
        limit->SetTestNumber(_testNumber);

    if (_inc != -1)
        limit->SetIncrement(static_cast<UTL_LimitStruct::IncrementType>(_inc));
    if (_arrEnd > 0)
        limit->SetArrayEnd(_arrEnd != 0);

    if (_name)
        limit->SetName(_name);

    if (_lowLimit || _highLimit || _failBin.IsValid())
    { // translate to limit set 0
        // this also destructs _lowLimit/_highLimit
        UNA_LimitSet limitSet(_lowLimit, _highLimit, _failBin);
        limitSet.load(limit, 0, _testNumber);
    }

    int lastSet = _limitSets.get_last();
    for (int idx = 0; idx <= lastSet; ++idx)
    {
        UNA_LimitSet* limitSet = _limitSets[idx];
        if (limitSet)
            limitSet->load(limit, idx, _testNumber);
        else if (idx != lastSet && idx == limitTable.GetMaxNumLimitSets())
            limitTable.AddLimitSet(); // put an empty to make space
    }

    if (_qaLimitSet)
        _qaLimitSet->loadQA(limit, _testNumber);

    if (_simValue)
        _simValue->Load(limit->AllocSimValueExpr());

    if (_units)
        limit->SetUnits(_units);
    if (_dlogText)
        limit->SetDlogText(_dlogText);

    if (_skipEnable > 0)
        limit->SetSkippingEnable(_skipEnable != 0);

    if (_sampleEnable >= 0)
        limit->SetSamplingEnable(_sampleEnable != 0);
    if (_sampleStartAfter >= 0)
        limit->SetSamplingStartAfter(_sampleStartAfter);
    if (_sampleInterval >= 0)
        limit->SetSamplingInterval(_sampleInterval);
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_LimitTableGroup
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNA_LimitTableGroup::load(UTL_LimitTable& limitTable)
{
    int lastLimit = _limits.get_last();
    for (int idx = 0; idx <= lastLimit; ++idx)
    {
        UNA_LimitStruct* limit = _limits[idx];
        if (limit)
            limit->load(limitTable);
    }
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_LimitFileHeader
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNA_LimitFileHeader::load(LimitTableFileHeader* fileHeader)
{
    if (!fileHeader)
        return;

    if (_name)
        fileHeader->SetName(_name);

    if (_limitType)
        fileHeader->SetLimitType(_limitType);

    if (_revision)
        fileHeader->SetRevision(_revision);

    if (_date)
        fileHeader->SetDate(_date);

    if (_comment)
    {
        CodedString buf;
        fileHeader->SetComment(buf.GetDecodeString(_comment));
    }

    fileHeader->SetQAEnable(_qaEnable);

    if (_qaSubFlow.IsValid())
    {
        _qaSubFlow.SetOperationFlag();
        BaseSymbol* obj = _qaSubFlow.GetObjAndLoad();
        if (obj && obj->GetType() == EV_SHARED_SUBFLOW)
            fileHeader->SetQASubFlow(static_cast<EVO_SharedSubFlow*>(obj)->GetSubFlow(0));
        else
            EV_AIO_ERR_1("Undefined SubFlow '%s' in FileHeader", _qaSubFlow.GetObjName());
    }

    if (_qaBin.IsValid())
    {
        _qaBin.SetOperationFlag();
        BaseSymbol* obj = _qaBin.GetObjAndLoad();
        if (obj && obj->GetType() == EV_BIN)
            fileHeader->SetQABin((EVO_Bin*)obj);
        else
            EV_AIO_ERR_1("Undefined Bin '%s' in FileHeader", _qaBin.GetObjName());
    }

    if (_qaSampleBin.IsValid())
    {
        _qaSampleBin.SetOperationFlag();
        BaseSymbol* obj = _qaSampleBin.GetObjAndLoad();
        if (obj && obj->GetType() == EV_BIN)
            fileHeader->SetQASampleBin((EVO_Bin*)obj);
        else
            EV_AIO_ERR_1("Undefined Bin '%s' in FileHeader", _qaSampleBin.GetObjName());
    }

    if (_qaStartAfter >= 0)
        fileHeader->SetQAStartAfter(_qaStartAfter);
    if (_qaInterval >= 0)
        fileHeader->SetQAInterval(_qaInterval);
    if (_qaStopAfter >= 0)
        fileHeader->SetQAStopAfter(_qaStopAfter);
    if (_qaRetestCount >= 0)
        fileHeader->SetQARetestCount(_qaRetestCount);

    fileHeader->SetQAKeepProductionPassBin(_qaKeepProdPassBin);
    fileHeader->SetQALimitsRequired(_qaLimitsRequired);
    fileHeader->SetQASampleAllSites(_qaSampleAllSites);

    fileHeader->SetDowngradingEnable(_downgradingEnable);
    fileHeader->SetSkippingEnable(_skippingEnable);
    fileHeader->SetSamplingEnable(_samplingEnable);
    fileHeader->SetImprovedScaling(_improvedScaling);

    // set the default to ExecutionOrder if not defined
    fileHeader->SetBinPriority(_binPriority == LimitTableFileHeader::Undefined ? LimitTableFileHeader::ExecutionOrder : _binPriority);
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_LimitTable
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
boolean UNA_LimitTable::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr())
        return TRUE; // Already loaded

    UTL_LimitTable* limitTable = 0;
    bool            setActive  = false;

    if (GetName())
    {
        UTL_LimitTable* obj = (UTL_LimitTable*)TR_FindSymbol(GetName(), GetObjType());
        if (!obj)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(obj, request, overlay);

        // if requested and then confirmed to do overlay
        if (request && overlay)
        {
            setActive = (EV_CURTP->GetActiveLimitTable() == obj);
            obj->Destruct(TRUE);
            obj = new (BASE_SHMINFO) UTL_LimitTable(GetName());
            if (iov)
                iov->set_internal_value(obj);
        }

        if (iov)
            delete iov;
        obj->ResetOverlay();
        if (obj->IsLoaded())
            return TRUE;
        obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
        limitTable = obj;
    }
    else
        limitTable = new (BASE_SHMINFO) UTL_LimitTable();

    EV_ASSERT2(limitTable, "Unable to create %s, %s",
               EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()));
    SetShmAddr(limitTable);

    if (GetAioPath())
        limitTable->PutAioPathName(GetAioPath());
    if (GetAioFile())
        limitTable->PutAioFileName(GetAioFile());

    if (GetComment())
    {
        CodedString buf;
        limitTable->PutComment(buf.GetDecodeString(GetComment()));
    }

    if (GetFlavorFilter())
        limitTable->PutFlavorFilter(GetFlavorFilter());

    limitTable->SetUserPrivacy(GetPrivacy());

    // load LimitTable specific parameters
    load(*limitTable);

    // reset active limit table if overlaid
    if (setActive)
        EV_CURTP->SetActiveLimitTable(limitTable);


    return TRUE;
}


//------------------------------------------------------------------------------
void UNA_LimitTable::load(UTL_LimitTable& limitTable)
{
    limitTable.SetOriginalObject(true); // indicates this object was already existing
    if (_csvFileStr)
        limitTable.SetCSVFile(_csvFileStr, false);
    else if (_csvFile)
        _csvFile->Load(limitTable.AllocCSVFileExpr());

    limitTable.SetGuardBandOption(_GBSetting);

    if (_limitDefault)
        _limitDefault->load(limitTable.AddLimitDefault(), limitTable);

    if (_fileHeader)
        _fileHeader->load(limitTable.AddFileHeader());

    // load limits of no group
    int lastLimit = _limits.get_last();
    for (int idx = 0; idx <= lastLimit; ++idx)
    {
        UNA_LimitStruct* limit = _limits[idx];
        if (limit)
            limit->load(limitTable);
    }

    // load limits in group
    int lastGroup = _groups.get_last();
    for (int idx = 0; idx <= lastGroup; ++idx)
    {
        UNA_LimitTableGroup* group = _groups[idx];
        if (group)
        {
            limitTable.AddGroup(group->name());
            group->load(limitTable);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//  Class UTL_LimitTable
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UTL_LimitTable::Save__vtl(FILE* file, int indent)
{

    if (!file && Status_NeedSave() == FALSE)
        return;

    const char* indentStr = EV_NS(Indent(indent + 1));
    EVResource  KeyWord(EV_KEYWORD);

    fprintf(file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS(GetName()));

    const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
        CodedString buf;
        fprintf(file, "%s%s = \"%s\";\n", indentStr,
                EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
                EV_NS(buf.GetEncodeString(comment)));
    }
    if (GetFlavorFilter())
        fprintf(file, "%s%s = \"%s\";\n", indentStr,
                EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)),
                EV_NS(GetFlavorFilter()));

    if (GetUserPrivacy() != stgcore::Privacy::Inherit)
        fprintf(file, "%s%s = %s;\n", indentStr, EV_NS(MAKE_KEYWORD(UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

    // LimitTable specific parameters

    bool        hasCsv  = false;
    const Expr* csvFile = GetCSVFile();
    if (csvFile && !csvFile->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
        hasCsv = true;
        fprintf(file, "%s%s = ", indentStr, EV_NS(MAKE_KEYWORD(EVA_CSV_FILE)));
        if (csvFile->IsSingleStringLiteral())
            fprintf(file, "\"%s\";\n", csvFile->GetValue(NATURAL_FORMAT));
        else
            csvFile->Save(file);
    }

    const char* gbSetting;
    switch (_GBSetting)
    {
    case NotApplied: gbSetting = MAKE_KEYWORD(EVA_NOTAPPLIED); break;
    case Applied: gbSetting = MAKE_KEYWORD(EVA_APPLIED); break;
    default: gbSetting = MAKE_KEYWORD(EVA_OFF); break;
    }
    fprintf(file, "%s%s = %s;\n", indentStr, EV_NS(MAKE_KEYWORD(EVA_GBSETTING)), gbSetting);

    if (GetLimitDefault())
        GetLimitDefault()->Save(file, indent + 1, true);

    // save file header & limits only to csv file if defined
    if (!hasCsv)
    {
        GetFileHeader()->Save(file, indent + 1, GetLimitScaleLevel());

        // save groups
        int numGroups = GetNumGroups();
        for (int idx = 0; idx < numGroups; ++idx)
            SaveGroup(file, indent + 1, GetGroup(idx));
    }

    fprintf(file, "}\n");

    // save to csv file after load from path is updated
    //SaveCSVFile();
}

//------------------------------------------------------------------------------
void UTL_LimitTable::SaveGroup(FILE* file, int indent, LimitTableGroup* group) const
{
    if (!group)
        return;

    EVResource KeyWord(EV_KEYWORD);

    int         indent2 = indent;
    const char* name    = group->GetName();
    if (name)
    {
        fprintf(file, "%s%s \"%s\" {\n", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_GROUP)), name);
        ++indent2;
    }

    int numLimits = group->GetNumLimits();
    for (int idx = 0; idx < numLimits; ++idx)
    {
        UTL_LimitStruct* limit = GetLimitById(group->GetLimitId(idx));
        if (limit && !limit->ByObjAccess()) // save if not created by object access
            limit->Save(file, indent2);
    }

    if (name)
        fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}


////////////////////////////////////////////////////////////////////////////////
//  Class UTL_LimitStruct
////////////////////////////////////////////////////////////////////////////////

void UTL_LimitStruct::Save(FILE* file, int indent, bool isDefault) const
{
    EVResource  KeyWord(EV_KEYWORD);
    const char* indentStr = EV_NS(Indent(indent + 1));

    if (isDefault)
        fprintf(file, "%s%s {\n", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_LIMIT_DEFAULT)));
    else if (_testNumber > 0)
        fprintf(file, "%s%s %d {\n", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_LIMIT_STRUCT)), _testNumber);
    else // invalid test number
        return;

    if (GetUnits())
        fprintf(file, "%s%s = \"%s\";\n", indentStr,
                EV_NS(MAKE_KEYWORD(EVA_UNITS)), GetUnits());

    if (GetDlogText())
        fprintf(file, "%s%s = \"%s\";\n", indentStr,
                EV_NS(MAKE_KEYWORD(EVA_DLOG_TEXT)), GetDlogText());

    if (!isDefault && GetName())
        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(EVA_NAME)), EV_NS(GetName()));

    if (GetSimValue())
    {
        fprintf(file, "%s%s = ", indentStr, EV_NS(MAKE_KEYWORD(EVA_SIMULATE_VALUE)));
        GetSimValue()->Save(file);
    }

    if (_inc != NoInc) // default is NoInc
        fprintf(file, "%s%s = %s;\n", indentStr, EV_NS(MAKE_KEYWORD(EVA_INC)),
                (_inc == IncByTestNum ? MAKE_KEYWORD(EVA_TEST_NUMBER)
                                      : MAKE_KEYWORD(EVA_LIMIT_STRUCT)));

    if (_arrayEnd) // default is false
        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(EVA_ARRAY_END)), EV_NS(MAKE_KEYWORD(EVA_True)));

    if (_skippingEnable) // default is false
        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_SKIPPING_ENABLE)), EV_NS(MAKE_KEYWORD(EVA_True)));

    if (_samplingEnable) // default is false
        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_SAMPLING_ENABLE)), EV_NS(MAKE_KEYWORD(EVA_True)));

    if (_samplingStartAfter >= 0)
        fprintf(file, "%s%s = %d;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_SAMPLING_STARTAFTER)), _samplingStartAfter);

    if (_samplingInterval >= 0)
        fprintf(file, "%s%s = %d;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_SAMPLING_INTERVAL)), _samplingInterval);

    if (GetPrivacy() != stgcore::Privacy::Inherit)
        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_PRIVACY)), BaseSymbol::to_string(GetPrivacy()).c_str());

    int max = _parent->GetMaxNumLimitSets();
    for (int setIdx = 0; setIdx < max; ++setIdx)
    {
        Expr*    low  = GetLowLimit(setIdx);
        Expr*    high = GetHighLimit(setIdx);
        EVO_Bin* bin  = GetFailBin(setIdx);
        if (!low && !high && !bin)
            continue;

        fprintf(file, "%s%s[%d] {\n", indentStr, EV_NS(MAKE_KEYWORD(UNA_LIMITS)), setIdx);
        SaveLimitSet(file, indent + 2, low, high, bin);
        fprintf(file, "%s}\n", indentStr);
    }

    Expr*    low  = GetQALowLimit();
    Expr*    high = GetQAHighLimit();
    EVO_Bin* bin  = GetQABin();
    if (low || high || bin)
    {
        fprintf(file, "%s%s {\n", indentStr, EV_NS(MAKE_KEYWORD(UNA_QA_LIMITS)));
        SaveLimitSet(file, indent + 2, low, high, bin);
        fprintf(file, "%s}\n", indentStr);
    }

    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}

void UTL_LimitStruct::SaveLimitSet(FILE* file, int indent,
                                   const Expr* low, const Expr* high, const EVO_Bin* bin) const
{
    EVResource KeyWord(EV_KEYWORD);

    if (low)
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_LOW_LIMIT)));
        low->Save(file);
    }

    if (high)
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_HIGH_LIMIT)));
        high->Save(file);
    }

    if (bin)
        fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent)),
                EV_NS(ev_GetAsciiTypeStr(EV_BIN)), EV_NS(bin->GetFullName()));
}


////////////////////////////////////////////////////////////////////////////////
//  Class LimitTableFileHeader
////////////////////////////////////////////////////////////////////////////////

void LimitTableFileHeader::Save(FILE* file, int indent, int improve_level) const
{
    if ((this == NULL) && (improve_level < 1))
        return;

    EVResource  KeyWord(EV_KEYWORD);
    const char* indentStr = EV_NS(Indent(indent + 1));

    fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_FILE_HEADER)));

    if (this != NULL)
    {

        if (GetName())
            fprintf(file, "%s%s = \"%s\";\n", indentStr,
                    EV_NS(MAKE_KEYWORD(EVA_NAME)), GetName());

        if (GetLimitType())
            fprintf(file, "%s%s = \"%s\";\n", indentStr,
                    EV_NS(MAKE_KEYWORD(EVA_LIMIT_TYPE)), GetLimitType());

        if (GetRevision())
            fprintf(file, "%s%s = \"%s\";\n", indentStr,
                    EV_NS(MAKE_KEYWORD(EVA_REVISION)), GetRevision());

        if (GetDate())
            fprintf(file, "%s%s = \"%s\";\n", indentStr,
                    EV_NS(MAKE_KEYWORD(EVA_DATE)), GetDate());

        if (GetComment())
        {
            CodedString buf;
            fprintf(file, "%s%s = \"%s\";\n", indentStr,
                    EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(GetComment())));
        }

        if (_downgradingEnable)
            fprintf(file, "%s%s = %s;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_DOWNGRADING_ENABLE)), EV_NS(MAKE_KEYWORD(EVA_True)));

        if (_binPriority != LimitTableFileHeader::Undefined)
            fprintf(file, "%s%s = %s;\n", indentStr, EV_NS(MAKE_KEYWORD(UNA_BINPRIORITY)),
                    _binPriority == LimitTableFileHeader::SoftBin ? EV_NS(MAKE_KEYWORD(UNA_SOFTBIN)) : EV_NS(MAKE_KEYWORD(UNA_EXECORDER)));

        if (_samplingEnable)
            fprintf(file, "%s%s = %s;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_SAMPLING_ENABLE)), EV_NS(MAKE_KEYWORD(EVA_True)));

        if (_skippingEnable)
            fprintf(file, "%s%s = %s;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_SKIPPING_ENABLE)), EV_NS(MAKE_KEYWORD(EVA_True)));

        if (_qaEnable)
            fprintf(file, "%s%s = %s;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_QA_ENABLE)), EV_NS(MAKE_KEYWORD(EVA_True)));

        const EVO_SubFlow* flow = GetQASubFlow();
        if (flow)
            fprintf(file, "%s%s = %s;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_QA_SUBFLOW)), EV_NS(flow->GetDisplayName()));

        const EVO_Bin* bin = GetQABin();
        if (bin)
            fprintf(file, "%s%s = %s;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_QA_DEFAULTBIN)), EV_NS(bin->GetFullName()));

        const EVO_Bin* sampleBin = GetQASampleBin();
        if (sampleBin)
            fprintf(file, "%s%s = %s;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_QA_SAMPLEBIN)), EV_NS(sampleBin->GetFullName()));

        if (_qaStartAfter >= 0)
            fprintf(file, "%s%s = %d;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_QA_STARTAFTER)), _qaStartAfter);

        if (_qaInterval >= 0)
            fprintf(file, "%s%s = %d;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_QA_INTERVAL)), _qaInterval);

        if (_qaStopAfter >= 0)
            fprintf(file, "%s%s = %d;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_QA_STOPAFTER)), _qaStopAfter);

        if (_qaRetestCount > 0)
            fprintf(file, "%s%s = %d;\n", indentStr,
                    EV_NS(MAKE_KEYWORD(UNA_QA_RETESTCOUNT)), _qaRetestCount);

        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_QA_KEEPPRODPASSBIN)), (_qaKeepProdPassBin ? EV_NS(MAKE_KEYWORD(EVA_True)) : EV_NS(MAKE_KEYWORD(EVA_False))));

        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_QA_LIMITSREQUIRED)), (_qaLimitsRequired ? EV_NS(MAKE_KEYWORD(EVA_True)) : EV_NS(MAKE_KEYWORD(EVA_False))));

        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_QA_SAMPLEALLSITES)), (_qaSampleAllSites ? EV_NS(MAKE_KEYWORD(EVA_True)) : EV_NS(MAKE_KEYWORD(EVA_False))));
    }

    if (((this != NULL) && _improvedLimitScaling) || (improve_level > 0))
        fprintf(file, "%s%s = %s;\n", indentStr,
                EV_NS(MAKE_KEYWORD(UNA_IMPROVED_SCALING)), EV_NS(MAKE_KEYWORD(EVA_True)));

    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}
#endif
