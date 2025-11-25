////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
// #include "aio.tab.h"
// #include "aio_waveformtable.hxx"
// #include "CodedString.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/WaveformTable.h"
#include "include/UNO_WaveformTable.h"
using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetWaveformTable function (which takes a WaveformTable BaseSymbol object as input and
// outputs a ProgramData::WaveformTable object) with the central dispatcher.
std::shared_ptr<ProgramData::WaveformTable> GetWaveformTable(const BaseSymbol* object);
void                                        PostLoadWaveformTable();

namespace {
    RegisterFactoryFunction  registerWaveformTable(EV_UWAVEFORM_TABLE, GetWaveformTable);
    RegisterPostLoadFunction registerWaveformTablePostLoad(EV_UWAVEFORM_TABLE, PostLoadWaveformTable);
}

// in aio_formatset.cxx
extern UTL_StateType                    convert(const ProgramData::Field<ProgramData::FormatSet_EventType>&);
extern ProgramData::FormatSet_EventType convert(UTL_StateType);

namespace {
    struct PostInheritData
    {
        UNO_WaveformTable* waveformtable;
        int                mainRow;
        std::string        waveformtableName;
        std::string        rowName;
    };
    std::vector<PostInheritData> postLoadWaveformTables;

    inline const char* getcstr(const ProgramData::Field<std::string>& str) { return (str ? str->c_str() : ""); }

    void loadObjectPins(const ProgramData::WaveformTable_ObjectPins& objPins, UNO_WaveformTable& waveformtable, bool aliasMap)
    {
        if (!objPins.object)
            return;

        BaseSymbol* obj = stgcore::ObjectProcessor::GetReferencedObject(*objPins.object);
        if (!obj || aliasMap && obj->GetType() != EV_ALIAS_MAP || !aliasMap && obj->GetType() != EV_FORMAT_SET)
        {
            ObjectProcessorError("Undefined %s %s in WaveformTable %s", (aliasMap ? "AliasMap" : "FormatSet"),
                                 getcstr(objPins.object->name), waveformtable.GetName());
            return;
        }

        if (aliasMap)
        { // AliasMap
            if (objPins.pins && objPins.pins->inputString && waveformtable.InAliasMapPins(getcstr(objPins.pins->inputString)))
            {
                ObjectProcessorAdvisory("Cannot add AliasMap %s Pins %s to WaveformTable %s due to duplicate pins",
                                        getcstr(objPins.object->name), getcstr(objPins.pins->inputString), waveformtable.GetName());
                return;
            }

            Expr* expr = waveformtable.AppendAliasMap((UNO_AliasMap*)obj);
            if (expr)
                stgcore::ObjectProcessor::LoadExpression(expr, objPins.pins);
        }
        else
        { // FormatSet
            if (objPins.pins && objPins.pins->inputString && waveformtable.InFormatSetPins(getcstr(objPins.pins->inputString)))
            {
                ObjectProcessorAdvisory("Cannot add FormatSet %s Pins %s to WaveformTable %s due to duplicate pins",
                                        getcstr(objPins.object->name), getcstr(objPins.pins->inputString), waveformtable.GetName());
                return;
            }

            Expr* expr = waveformtable.AppendFormatSet((UNO_FormatSet*)obj);
            if (expr)
                stgcore::ObjectProcessor::LoadExpression(expr, objPins.pins);
        }
    }

    void loadEdge(const ProgramData::WaveformTable_Edge& edge, UNO_WaveformRow::WSSection& section, int edgeIdx)
    {
        auto event = convert(edge.event);
        if (event != UTL_FIRST_STATE)
            section.SetTimingEvent(edgeIdx, event);

        if (edge.timing)
        {
            // expr is ignored if not needed for the format/iovar
            int internalIdx = section.GetFormatEdgeIndex(edgeIdx);
            if (internalIdx >= 0)
                LoadExpression(section.ObtainTimingExpr(edgeIdx), *edge.timing);
        }
    }

    void loadSection(const ProgramData::WaveformTable_Section& sectData, UNO_WaveformRow& waveformRow, UNO_WaveformRow::WS_Component sect)
    {
        UNO_WaveformRow::WSSection* section = waveformRow.ObtainSection(sect);
        if (!section)
            return;

        if (sectData.format)
        {                                                                 // format based
            if (!section->SetFormatName(sectData.format->c_str(), false)) // invalid format name
                return;

            int idx = 0;
            for (auto& edge : sectData.edges)
            {
                if (edge)
                    loadEdge(*edge, *section, idx);
                ++idx;
            }
        }
        else // event based
        {
            // set format to Events and init entry state
            section->SetFormatName(waveformRow.EventBasedFormat());

            // EventNames defined
            if (!sectData.eventNames.empty())
            {
                int numNames = sectData.eventNames.size();

                // check the first event name is Entry
                int nameIdx = 1;
                if (sectData.eventNames.front() && strcmp(sectData.eventNames.front()->c_str(), UNO_WaveformRow::EntryEvent()) != 0)
                {
                    nameIdx = 0;
                    ++numNames;
                    ObjectProcessorAdvisory("WaveformTable %s Row %s Section %s: "
                                            "the first EventNames should be %s",
                                            waveformRow.GetWaveformTable().GetName(), waveformRow.GetRowName(),
                                            (sect == UNO_WaveformRow::WSC_CMP ? "Compare" : "Drive"),
                                            UNO_WaveformRow::EntryEvent());
                }

                // add rest of event names
                for (int idx = 1; idx < numNames; ++idx, ++nameIdx)
                    if (sectData.eventNames[nameIdx])
                        section->SetTimingLabel(idx, sectData.eventNames[nameIdx]->c_str());
            }

            // add events
            int edgeIdx = 0;
            for (auto itr = sectData.edges.begin(); itr != sectData.edges.end(); ++itr, ++edgeIdx)
            {
                auto edge = *itr;
                if (!edge)
                    continue;

                // if the first edge has a timing expr push it as the second edge expr
                // entry should have no timing expr
                if (itr == sectData.edges.begin() && edge->timing)
                    ++edgeIdx;

                loadEdge(*edge, *section, edgeIdx);
            }
        }
    }

    void loadSubRow(const ProgramData::WaveformTable_Row& subrow, UNO_WaveformTable& waveformtable, UNO_WaveformRow& main)
    {
        if (!subrow.pins || !subrow.pins->inputString)
        {
            ObjectProcessorAdvisory("Ignored WaveformTable %s SubRow %s due to missing Pins",
                                    waveformtable.GetName(), getcstr(subrow.name));
            return;
        }

        // add the subrow
        UNO_WaveformRow* sub = waveformtable.AppendSubRow(main, getcstr(subrow.pins->inputString));

        if (sub)
        {
            sub->SetRowName(getcstr(subrow.name));
            LoadExpression(sub->ObtainPinExpr(), *subrow.pins);

            // subrow can not have different alias

            if (subrow.ioType)
                sub->SetIOFormat(to_string(subrow.ioType.value()).c_str());

            if (subrow.drive)
                loadSection(*subrow.drive, *sub, UNO_WaveformRow::WSC_DRV);

            if (subrow.compare)
                loadSection(*subrow.compare, *sub, UNO_WaveformRow::WSC_CMP);
        }
        else // pins not found in the main row pins
            ObjectProcessorAdvisory("Ignored WaveformTable %s SubRow %s because Pins %s is not part of the main row pins",
                                    waveformtable.GetName(), getcstr(subrow.name), getcstr(subrow.pins->inputString));
    }

    void loadRow(const ProgramData::WaveformTable_Row& mainRow, UNO_WaveformTable& waveformtable)
    {
        // add to process after all waveform tables are loaded
        if (mainRow.inheritedWaveformTable)
        {
            postLoadWaveformTables.emplace_back(
                PostInheritData {&waveformtable, waveformtable.GetNumMainRows(), *mainRow.inheritedWaveformTable, getcstr(mainRow.name)});
            return;
        }

        UNO_WaveformRow* row = waveformtable.AppendMainRow();
        if (!row)
            return;

        row->SetRowName(getcstr(mainRow.name));

        if (mainRow.pins)
            stgcore::ObjectProcessor::LoadExpression(row->ObtainPinExpr(), *mainRow.pins);

        if (mainRow.aliases)
            row->SetAliasChars(mainRow.aliases->c_str(), false); // false to validate later

        if (mainRow.drive && mainRow.compare)
        {
            auto& dFormat = mainRow.drive->format;
            auto& cFormat = mainRow.compare->format;
            if (dFormat && !cFormat || !dFormat && cFormat)
            {
                ObjectProcessorAdvisory("Cannot load the Drive and Compare sections of "
                                        "WaveformTable %s Row %s due to incompatible formats."
                                        "Drive is %s-based and Compare is %s-based.",
                                        waveformtable.GetName(), getcstr(mainRow.name),
                                        (dFormat ? "format" : "event"), (cFormat ? "format" : "event"));
                return;
            }
        }

        // set ioType if format based
        if (mainRow.ioType && (!mainRow.drive && !mainRow.compare || mainRow.drive && mainRow.drive->format || mainRow.compare && mainRow.compare->format))
            row->SetIOFormat(to_string(mainRow.ioType.value()).c_str());

        if (mainRow.drive)
            loadSection(*mainRow.drive, *row, UNO_WaveformRow::WSC_DRV);

        if (mainRow.compare)
            loadSection(*mainRow.compare, *row, UNO_WaveformRow::WSC_CMP);

        for (auto& subrow : mainRow.subrows)
            if (subrow)
                loadSubRow(*subrow, waveformtable, *row);
    }
}

void BaseSymbolLoadVisitor::visit(const ProgramData::WaveformTable& programDataObject)
{
    if (object->GetType() != EV_UWAVEFORM_TABLE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    if (object->IsLoaded())
        return;

    UNO_WaveformTable* waveformTable = static_cast<UNO_WaveformTable*>(object);
    waveformTable->SetLoaded();
    LoadBaseSymbol(programDataObject, waveformTable);

    if (programDataObject.t0)
        LoadExpression(const_cast<Expr*>(waveformTable->ObtainT0Period().GetCellExpr(UNO_WaveformTable::PeriodInfo::Base, 0)), *programDataObject.t0);

    for (auto& clock : programDataObject.clocks)
    {
        if (!clock)
            continue;

        Clocking::Clock clk;
        switch (*clock->name)
        {
        case ProgramData::WaveformTableClockName::C0: clk = Clocking::Clock::C0; break;
        case ProgramData::WaveformTableClockName::C1: clk = Clocking::Clock::C1; break;
        case ProgramData::WaveformTableClockName::C2: clk = Clocking::Clock::C2; break;
        case ProgramData::WaveformTableClockName::C3: clk = Clocking::Clock::C3; break;
        }
        if (clock->timing)
            LoadExpression(const_cast<Expr*>(waveformTable->ObtainPeriod(clk).GetCellExpr(UNO_WaveformTable::PeriodInfo::Base, 0)), *clock->timing);
    }

    // default FormatSet
    if (programDataObject.defaultFormatSet)
    {
        BaseSymbol* obj = ObjectProcessor::GetReferencedObject(*programDataObject.defaultFormatSet);
        if (obj && obj->GetType() == EV_FORMAT_SET)
            waveformTable->SetDefaultFormatSet((UNO_FormatSet*)obj, false);
        else
            ObjectProcessorError("Undefined FormatSet %s in WaveformTable %s", getcstr(programDataObject.defaultFormatSet->name), getcstr(programDataObject.name));
    }

    // FormatSet list
    for (auto& entry : programDataObject.formatSets)
        if (entry)
            loadObjectPins(*entry, *waveformTable, false);

    // default AliasMap
    if (programDataObject.defaultAliasMap)
    {
        BaseSymbol* obj = ObjectProcessor::GetReferencedObject(*programDataObject.defaultAliasMap);
        if (obj && obj->GetType() == EV_ALIAS_MAP)
            waveformTable->SetDefaultAliasMap((UNO_AliasMap*)obj, false);
        else
            ObjectProcessorError("Undefined AliasMap %s in WaveformTable %s", getcstr(programDataObject.defaultAliasMap->name), getcstr(programDataObject.name));
    }

    // AliasMap list
    for (auto& entry : programDataObject.aliasMaps)
        if (entry)
            loadObjectPins(*entry, *waveformTable, true);

    // rows
    for (auto& row : programDataObject.rows)
        if (row)
            loadRow(*row, *waveformTable);

    waveformTable->ResolveLoad();
}

void PostLoadWaveformTable()
{
    int                inserted = 0;
    UNO_WaveformTable* table    = 0;
    for (auto& inherit : postLoadWaveformTables)
    {
        if (table != inherit.waveformtable)
        {
            table    = inherit.waveformtable;
            inserted = 0;
        }

        if (inherit.waveformtable->InsertInherit(inherit.mainRow + inserted,
                                                 inherit.waveformtableName.c_str(),
                                                 inherit.rowName.c_str()))
            ++inserted;
    }

    postLoadWaveformTables.clear();
}

namespace {
    bool emptyStr(const char* str) { return (!str || !*str); }

    void saveSection(const UNO_WaveformRow::WSSection& section, ProgramData::WaveformTable_Section& pdSection)
    {
        if (!section.Used() || !section.ContainsLocalData(false))
            return;

        bool            hasEdge   = false;
        int             numEvents = section.GetNumTimingEvents();
        evPS_CellStatus stat;

        if (section.FormatBased()) // format based
        {
            const char* format = section.GetFormatName();
            if (format)
                pdSection.format = format;

            int num = section.GetNumMarkerEvents();
            for (int idx = 0; idx < num; ++idx)
            {
                int edge = section.GetFormatEdgeIndex(idx);
                if (edge >= numEvents) // no more timing exprs
                    break;

                ProgramData::WaveformTable_Edge pdEdge;
                const Expr*                     expr = section.GetTimingExpr(edge, &stat);
                if (expr && (stat & EV_PS_CELL_USER_DEFINED))
                    pdEdge.timing = GetExpression(expr);
                pdSection.edges.emplace_back(pdEdge);
            }
        }
        else // event based
        {
            if (numEvents > 0)
            {
                // event names
                if (section.ContainsLocalLabel())
                {
                    for (int edge = 0; edge < numEvents; ++edge)
                    {
                        const char* label = section.GetTimingLabel(edge);
                        if (!label || !*label)
                        {
                            const_cast<UNO_WaveformRow::WSSection&>(section).SetNewTimingLabel(edge);
                            label = section.GetTimingLabel(edge);
                        }
                        pdSection.eventNames.push_back(label);
                    }
                }

                // events
                for (int edge = 0; edge < numEvents; ++edge)
                {
                    UTL_StateType event = section.GetEdgeEvent(edge);
                    const Expr*   expr  = section.GetTimingExpr(edge, &stat);
                    if (expr && !(stat & EV_PS_CELL_USER_DEFINED))
                        expr = 0;

                    if (edge == 0 && event == UTL_LAST_STATE && !expr) // no entry state
                        continue;

                    ProgramData::WaveformTable_Edge pdEdge;
                    try
                    {
                        pdEdge.event = convert(event);
                    }
                    catch (exception&)
                    {
                    }
                    if (expr)
                        pdEdge.timing = GetExpression(expr);
                    pdSection.edges.emplace_back(pdEdge);
                }
            }
        }
    }

    ProgramData::WaveformTable_Row saveRow(const UNO_WaveformRow& row, int rowIndex)
    {
        ProgramData::WaveformTable_Row ret;

        if (!row.IsLocal()) // inherited
        {
            const UNO_WaveformRow* from = row.GetInheritsFrom();
            if (from)
            {
                ret.inheritedWaveformTable = from->GetWaveformTable().GetName();
                ret.name                   = from->GetRowName();
            }
            return ret;
        }

        ret.name = row.GetRowName();

        if (rowIndex >= 0) // only main row has alias
        {
            const char* alias = row.GetAliasChars();
            if (alias)
                ret.aliases = alias;
        }

        const Expr* pins = row.GetPinsExpr();
        if (pins && !pins->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            ret.pins = GetExpression(pins);

        // output iotype only if format based
        if (row.ValidIOFormat())
        {
            const char* ioType = row.GetIOFormat();
            if (ioType)
                ret.ioType = ioType;
        }

        const UNO_WaveformRow::WSSection* drv = row.GetSection(UNO_WaveformRow::WSC_DRV);
        const UNO_WaveformRow::WSSection* cmp = row.GetSection(UNO_WaveformRow::WSC_CMP);

        if (drv && drv->Used() && drv->ContainsLocalData(false))
            saveSection(*drv, *ret.drive);

        if (cmp && cmp->Used() && cmp->ContainsLocalData(false))
            saveSection(*cmp, *ret.compare);

        if (rowIndex >= 0)
        {
            const UNO_WaveformTable& parent     = row.GetWaveformTable();
            int                      numSubRows = parent.GetNumSubRows(rowIndex);
            for (int idx = 0; idx < numSubRows; ++idx)
            {
                const UNO_WaveformRow* subrow = parent.GetWaveformRow(rowIndex, idx);
                if (subrow && subrow->ContainsLocalData(false))
                    ret.subrows.emplace_back(saveRow(*subrow, -1));
            }
        }

        return ret;
    }
}

std::shared_ptr<ProgramData::WaveformTable> GetWaveformTable(const BaseSymbol* object)
{
    tr_check_shm_sem_c                          CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::WaveformTable> rval = std::shared_ptr<ProgramData::WaveformTable>(new ProgramData::WaveformTable());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_UWAVEFORM_TABLE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const UNO_WaveformTable* waveformTable = static_cast<const UNO_WaveformTable*>(object);

    const char* formatSet = waveformTable->GetDefaultFormatSetName();
    if (formatSet)
        rval->defaultFormatSet->name = formatSet;

    int numFormatSets = waveformTable->GetNumFormatSets();
    for (int idx = 0; idx < numFormatSets; ++idx)
    {
        formatSet        = waveformTable->GetFormatSetName(idx);
        const Expr* pins = waveformTable->GetFormatSetPinsExpr(idx);
        if (formatSet && pins && !pins->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
            ProgramData::WaveformTable_ObjectPins objpins;
            objpins.object->name = formatSet;
            objpins.pins         = GetExpression(pins);
            rval->formatSets.emplace_back(objpins);
        }
    }

    const char* aliasMap = waveformTable->GetDefaultAliasMapName();
    if (aliasMap)
        rval->defaultAliasMap->name = aliasMap;

    int numAliasMaps = waveformTable->GetNumAliasMaps();
    for (int idx = 0; idx < numAliasMaps; ++idx)
    {
        aliasMap         = waveformTable->GetAliasMapName(idx);
        const Expr* pins = waveformTable->GetAliasMapPinsExpr(idx);
        if (aliasMap && pins && !pins->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
            ProgramData::WaveformTable_ObjectPins objpins;
            objpins.object->name = aliasMap;
            objpins.pins         = GetExpression(pins);
            rval->aliasMaps.emplace_back(objpins);
        }
    }

    const Expr* t0 = waveformTable->GetT0Period().GetCellExpr(UNO_WaveformTable::PeriodInfo::Base, 0);
    if (t0 && !emptyStr(t0->GetString()))
        rval->t0 = GetExpression(t0);

    int numClks = waveformTable->GetNumClocks();
    for (int idx = 0; idx < numClks; ++idx)
    {
        const UNO_WaveformTable::PeriodInfo* per = waveformTable->GetPeriod(idx);
        if (!per)
            continue;

        const Expr* c0 = per->GetCellExpr(UNO_WaveformTable::PeriodInfo::Base, 0);
        if (!c0 || emptyStr(c0->GetString())) // no value
            continue;

        ProgramData::WaveformTable_Clock clk;
        switch (per->GetClkType())
        {
        case Clocking::C0: clk.name = ProgramData::WaveformTableClockName::C0; break;
        case Clocking::C1: clk.name = ProgramData::WaveformTableClockName::C1; break;
        case Clocking::C2: clk.name = ProgramData::WaveformTableClockName::C2; break;
        case Clocking::C3: clk.name = ProgramData::WaveformTableClockName::C3; break;
        default: continue;
        }
        clk.timing = GetExpression(c0);
        rval->clocks.emplace_back(clk);
    }

    int numRows = waveformTable->GetNumMainRows();
    for (int rowIdx = 0; rowIdx < numRows; ++rowIdx)
    {
        const UNO_WaveformRow* row = waveformTable->GetWaveformRow(rowIdx);
        if (row)
        {
            auto pdRow = saveRow(*row, rowIdx);
            rval->rows.emplace_back(pdRow);
        }
    }

    return rval;
}

#ifdef LEGACY_ASCII

////////////////////////////////////////////////////////////////////////////////
//  Class UNA_WaveformEdge
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNA_WaveformEdge::load(UNO_WaveformRow::WSSection& section, int edgeIdx)
{
  if (_event != UTL_FIRST_STATE)
    section.SetTimingEvent(edgeIdx, _event);

    if (_timing)
    {
    // expr is ignored if not needed for the format/iovar
    int internalIdx = section.GetFormatEdgeIndex(edgeIdx);
    if (internalIdx >= 0)
      _timing->Load(section.ObtainTimingExpr(edgeIdx));
  }
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_WaveformSection
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNA_WaveformSection::load(UNO_WaveformRow&              waveformRow,
                               UNO_WaveformRow::WS_Component sect)
{
    UNO_WaveformRow::WSSection* section = waveformRow.ObtainSection(sect);
  if (!section)
    return;

    if (_format)
    {                                                // format based
    if (!section->SetFormatName(_format, false)) // invalid format name
      return;

    int numEdges = _edges.get_last();
        for (int idx = 0; idx <= numEdges; ++idx)
        {
            UNA_WaveformEdge* edge = _edges[idx];
      if (edge)
        edge->load(*section, idx);
    }
  }
    else
    { // event based
    // set format to Events and init entry state
    section->SetFormatName(waveformRow.EventBasedFormat());

    // EventNames defined
    int numNames = _eventNames.get_last();
        if (numNames >= 0)
        {
            // check the first event name is Entry
            int nameIdx = 1;
            if (strcmp(_eventNames[0], UNO_WaveformRow::EntryEvent()) != 0)
            {
        nameIdx = 0;
        ++numNames;
        EV_AIO_Advisory_4("WaveformTable %s Row %s Section %s: "
                          "the first EventNames should be %s",
                          waveformRow.GetWaveformTable().GetName(), waveformRow.GetRowName(),
                          (sect == UNO_WaveformRow::WSC_CMP ? "Compare" : "Drive"),
                          UNO_WaveformRow::EntryEvent());
      }

      // add rest of event names
      for (int idx = 1; idx <= numNames; ++idx, ++nameIdx)
        section->SetTimingLabel(idx, _eventNames[nameIdx]);
    }

    // add events
    int numEdges = _edges.get_last();
        for (int idx = 0, edgeIdx = 0; idx <= numEdges; ++idx, ++edgeIdx)
        {
            UNA_WaveformEdge* edge = _edges[idx];
      if (!edge)
        continue;

      // if the first edge has a timing expr push it as the second edge expr
      // entry should have no timing expr
      if (idx == 0 && edge->_timing)
        ++edgeIdx;

      edge->load(*section, edgeIdx);
    }
  }
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_WaveformRow
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNA_WaveformRow::load(UNO_WaveformTable& waveformtable)
{
    if (_inheritedWaveformTable)
    { // add to process after all waveform tables are loaded
    ObjectProcess::add_for_PostLoadProcess(&waveformtable, waveformtable.GetNumMainRows(),
                                           _inheritedWaveformTable, _name);
    return;
  }

    UNO_WaveformRow* row = waveformtable.AppendMainRow();
  if (!row)
    return;

  row->SetRowName(_name);

  if (_pins)
    _pins->Load(row->ObtainPinExpr());

  if (!_aliases.empty())
    row->SetAliasChars(_aliases.c_str(), false); // false to validate later

    if (_drive && _compare)
    {
        const char* dFormat = _drive->getFormat();
        const char* cFormat = _compare->getFormat();
        if (dFormat && !cFormat || !dFormat && cFormat)
        {
      EV_AIO_Advisory_4("Cannot load the Drive and Compare sections of "
                        "WaveformTable %s Row %s due to incompatible formats."
                        "Drive is %s-based and Compare is %s-based.",
                        waveformtable.GetName(), _name,
                        (dFormat ? "format" : "event"), (cFormat ? "format" : "event"));
      return;
    }
  }

  // set ioType if format based
    if (_ioType && (!_drive && !_compare || _drive && _drive->getFormat() || _compare && _compare->getFormat()))
    row->SetIOFormat(_ioType);

  if (_drive)
    _drive->load(*row, UNO_WaveformRow::WSC_DRV);

  if (_compare)
    _compare->load(*row, UNO_WaveformRow::WSC_CMP);

  int num = _subrows.get_last();
    for (int idx = 0; idx <= num; ++idx)
    {
        UNA_WaveformRow* subrow = _subrows[idx];
    if (subrow)
      subrow->loadSubRow(waveformtable, *row);
  }
}

//------------------------------------------------------------------------------
void UNA_WaveformRow::loadSubRow(UNO_WaveformTable& waveformtable, UNO_WaveformRow& main)
{
    if (!_pins)
    {
    EV_AIO_Advisory_2("Ignored WaveformTable %s SubRow %s due to missing Pins",
                      waveformtable.GetName(), _name);
    return;
  }

  // add the subrow
    UNO_WaveformRow* sub = waveformtable.AppendSubRow(main, _pins->GetString());

    if (sub)
    {
      sub->SetRowName(_name);
      _pins->Load(sub->ObtainPinExpr());

      // subrow can not have different alias

      if (_ioType)
        sub->SetIOFormat(_ioType);

      if (_drive)
        _drive->load(*sub, UNO_WaveformRow::WSC_DRV);

      if (_compare)
        _compare->load(*sub, UNO_WaveformRow::WSC_CMP);
  }
  else // pins not found in the main row pins
      EV_AIO_Advisory_3("Ignored WaveformTable %s SubRow %s because Pins %s is not "
                        "part of the main row pins",
                        waveformtable.GetName(), _name, _pins->GetString());
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_WaveformObjPins
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNA_WaveformObjPins::load(UNO_WaveformTable& waveformtable, bool aliasMap)
{
  _object.SetOperationFlag();
    BaseSymbol* obj = _object.GetObjAndLoad();
    if (!obj || aliasMap && obj->GetType() != EV_ALIAS_MAP || !aliasMap && obj->GetType() != EV_FORMAT_SET)
    {
    EV_AIO_ERR_3("Undefined %s %s in WaveformTable %s", (aliasMap ? "AliasMap" : "FormatSet"),
                 _object.GetObjName(), waveformtable.GetName());
    return;
  }

    if (aliasMap)
    { // AliasMap
        if (_pins && waveformtable.InAliasMapPins(_pins->GetString()))
        {
      EV_AIO_Advisory_3("Cannot add AliasMap %s Pins %s to WaveformTable %s"
                              " due to duplicate pins",
                              _object.GetObjName(),
                        _pins->GetString(), waveformtable.GetName());
      return;
    }

        Expr* expr = waveformtable.AppendAliasMap((UNO_AliasMap*)obj);
    if (expr)
      _pins->Load(expr);
  }
    else
    { // FormatSet
        if (_pins && waveformtable.InFormatSetPins(_pins->GetString()))
        {
      EV_AIO_Advisory_3("Cannot add FormatSet %s Pins %s to WaveformTable %s"
                              " due to duplicate pins",
                              _object.GetObjName(),
                        _pins->GetString(), waveformtable.GetName());
      return;
    }

        Expr* expr = waveformtable.AppendFormatSet((UNO_FormatSet*)obj);
    if (expr)
      _pins->Load(expr);
  }
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNA_WaveformTable
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
boolean UNA_WaveformTable::Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr())
        return TRUE; // Already loaded

    UNO_WaveformTable* waveformtable = 0;
    if (GetName())
    {
        UNO_WaveformTable* obj = (UNO_WaveformTable*)TR_FindSymbol(GetName(), GetObjType());
        if (!obj)
            return FALSE;

    boolean request = FALSE;
    boolean overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(obj, request, overlay);

    // if requested and then confirmed by user to do overlay
        if (request && overlay)
        {
       obj->Destruct(TRUE);
            obj = new (BASE_SHMINFO) UNO_WaveformTable(GetName());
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
    waveformtable = obj;
  }
  else
        waveformtable = new (BASE_SHMINFO) UNO_WaveformTable();

  EV_ASSERT2(waveformtable, "Unable to create %s, %s",
             EV_NS(ev_GetAsciiTypeStr(GetObjType())), EV_NS(GetName()));
  SetShmAddr(waveformtable);

    if (GetComment())
    {
    CodedString buf;
    waveformtable->PutComment(buf.GetDecodeString(GetComment()));
  }

  if (GetFlavorFilter())
    waveformtable->PutFlavorFilter(GetFlavorFilter());

  waveformtable -> SetUserPrivacy(GetPrivacy());   

  // load WaveformTable specific parameters

  if (_t0)
        _t0->Load(const_cast<Expr*>(waveformtable->ObtainT0Period().GetCellExpr(UNO_WaveformTable::PeriodInfo::Base, 0)));

  int num = _clocks.get_last();
    for (int idx = 0; idx <= num; ++idx)
    {
        EVA_Expr* expr = _clocks[idx];
        if (expr)
            expr->Load(const_cast<Expr*>(waveformtable->ObtainPeriod(Clocking::Clock(idx + 1)).GetCellExpr(UNO_WaveformTable::PeriodInfo::Base, 0)));
    }

    // default FormatSet
    if (_defaultFormatSet.IsValid())
    {
    _defaultFormatSet.SetOperationFlag();
        BaseSymbol* obj = _defaultFormatSet.GetObjAndLoad();
    if (obj && obj->GetType() == EV_FORMAT_SET)
            waveformtable->SetDefaultFormatSet((UNO_FormatSet*)obj, false);
    else
      EV_AIO_ERR_2("Undefined FormatSet %s in WaveformTable %s",
                   _defaultFormatSet.GetObjName(), GetName());
  }

  // FormatSet list
  int numFormatSets = _formatSets.get_last();
    for (int idx = 0; idx <= numFormatSets; ++idx)
    {
        UNA_WaveformObjPins* entry = _formatSets[idx];
    if (entry)
      entry->load(*waveformtable, false);
  }

  // default AliasMap
    if (_defaultAliasMap.IsValid())
    {
    _defaultAliasMap.SetOperationFlag();
        BaseSymbol* obj = _defaultAliasMap.GetObjAndLoad();
    if (obj && obj->GetType() == EV_ALIAS_MAP)
            waveformtable->SetDefaultAliasMap((UNO_AliasMap*)obj, false);
    else
      EV_AIO_ERR_2("Undefined AliasMap %s in WaveformTable %s",
                   _defaultAliasMap.GetObjName(), GetName());
  }

  // AliasMap list
  int numAliasMaps = _aliasMaps.get_last();
    for (int idx = 0; idx <= numAliasMaps; ++idx)
    {
        UNA_WaveformObjPins* entry = _aliasMaps[idx];
    if (entry)
      entry->load(*waveformtable, true);
  }

  // rows
  int numRows = _rows.get_last();
    for (int idx = 0; idx <= numRows; ++idx)
    {
        UNA_WaveformRow* row = _rows[idx];
    if (row)
      row->load(*waveformtable);
  }

  waveformtable->ResolveLoad();


  return TRUE;
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNO_WaveformTable
////////////////////////////////////////////////////////////////////////////////

//------------------------------------------------------------------------------
void UNO_WaveformTable::Save__vtl(FILE* file, int indent)
{

  if (!file || Status_NeedSave() == FALSE)
     return;

    const char* indentStr = EV_NS(Indent(indent + 1));
  EVResource KeyWord(EV_KEYWORD);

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

    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (file, "%s%s = %s;\n", indentStr, EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

  // WaveformTable specific paramters

  // Syntax: __FormatSet <FormatSetName>;
    const char* formatSet = GetDefaultFormatSetName();
  if (formatSet)
    fprintf(file, "%s%s %s;\n", indentStr, EV_NS((ev_GetAsciiTypeStr(EV_FORMAT_SET))),
                                EV_NS(formatSet));

  // Syntax: __FormatSet <FormatSetName> = Expression { "<pin_expression>" }
  int numFormatSets = GetNumFormatSets();
    for (int idx = 0; idx < numFormatSets; ++idx)
    {
    formatSet = GetFormatSetName(idx);
        const Expr* pins = GetFormatSetPinsExpr(idx);
        if (formatSet && pins && !pins->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
      fprintf(file, "%s%s %s = ", indentStr, EV_NS((ev_GetAsciiTypeStr(EV_FORMAT_SET))),
                                  EV_NS(formatSet));
      pins->Save(file);
    }
  }

  // Syntax: __AliasMap <AliasMapName>;
    const char* aliasMap = GetDefaultAliasMapName();
  if (aliasMap)
    fprintf(file, "%s%s %s;\n", indentStr, EV_NS((ev_GetAsciiTypeStr(EV_ALIAS_MAP))),
                                EV_NS(aliasMap));

  // Syntax: __AliasMap <AliasMapName> = Expression { "<pin_expression>" }
  int numAliasMaps = GetNumAliasMaps();
    for (int idx = 0; idx < numAliasMaps; ++idx)
    {
    aliasMap = GetAliasMapName(idx);
        const Expr* pins = GetAliasMapPinsExpr(idx);
        if (aliasMap && pins && !pins->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
      fprintf(file, "%s%s %s = ", indentStr, EV_NS((ev_GetAsciiTypeStr(EV_ALIAS_MAP))),
                                  EV_NS(aliasMap));
      pins->Save(file);
    }
  }

    const Expr* t0 = GetT0Period().GetCellExpr(UNO_WaveformTable::PeriodInfo::Base, 0);
    if (t0 && !emptyStr(t0->GetString()))
    {
    fprintf(file, "%s%s = ", indentStr, EV_NS(MAKE_KEYWORD(EVA_TS_T0)));
    t0->Save(file);
  }

  int numClks = GetNumClocks();
    for (int idx = 0; idx < numClks; ++idx)
    {
        const PeriodInfo* per = GetPeriod(idx);
        if (!per)
            continue;

        const Expr* c0 = per->GetCellExpr(UNO_WaveformTable::PeriodInfo::Base, 0);
        if (!c0 || emptyStr(c0->GetString())) // no value
            continue;

        switch (per->GetClkType())
        {
      case Clocking::C0:
            fprintf(file, "%s%s = ", indentStr, EV_NS(MAKE_KEYWORD(EVA_TS_C0)));
            break;
      case Clocking::C1:
            fprintf(file, "%s%s = ", indentStr, EV_NS(MAKE_KEYWORD(UNA_TS_C1)));
            break;
      case Clocking::C2:
            fprintf(file, "%s%s = ", indentStr, EV_NS(MAKE_KEYWORD(UNA_TS_C2)));
            break;
      case Clocking::C3:
            fprintf(file, "%s%s = ", indentStr, EV_NS(MAKE_KEYWORD(UNA_TS_C3)));
            break;
      default: continue;
    }
    c0->Save(file);
  }

  int numRows = GetNumMainRows();
    for (int rowIdx = 0; rowIdx < numRows; ++rowIdx)
    {
        const UNO_WaveformRow* row = GetWaveformRow(rowIdx);
    if (row)
      row->Save(file, indent + 1, rowIdx);
  }

  fprintf(file, "}\n");
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNO_WaveformRow
////////////////////////////////////////////////////////////////////////////////

void UNO_WaveformRow::Save(FILE* file, int indent, int rowIndex) const
{
  EVResource KeyWord(EV_KEYWORD);

    if (!IsLocal())
    { // inherited
    fprintf(file, "%s%s %s;\n", EV_NS(Indent(indent)),
            EV_NS(MAKE_KEYWORD(EVA_Inherit)), GetFullRowName());
    return;
  }

  fprintf(file, "%s%s %s {\n", EV_NS(Indent(indent)),
          (IsMainRow() ? EV_NS(MAKE_KEYWORD(EVA_ROW)) : EV_NS(MAKE_KEYWORD(EVA_SUB_ROW))),
           GetRowName());

    if (rowIndex >= 0)
    { // only main row has alias
        const char* alias = GetAliasChars();
    int         len   = alias ? strlen(alias) : 0;
        if (len > 0)
        {
      fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)),
              EV_NS(MAKE_KEYWORD(EVA_PM_DEFAULT_ALIAS)));

      for (int idx = 0; idx < len; ++idx)
        fprintf(file, "%c%s", alias[idx], (idx < len - 1 ? ", " : ";\n"));
    }
  }

    const Expr* pins = GetPinsExpr();
    if (pins && !pins->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
    {
    fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_PINS_USED)));
    pins->Save(file);
  }

  // output iotype only if format based
    if (_iofmtRef != UNWF_IO_INVALID)
    {
        const char* ioType = GetIOFormat();
    if (ioType)
      fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)),
              EV_NS(MAKE_KEYWORD(UNA_IOTYPE)), ioType);
  }

    const UNO_WaveformRow::WSSection* drv = GetSection(UNO_WaveformRow::WSC_DRV);
    const UNO_WaveformRow::WSSection* cmp = GetSection(UNO_WaveformRow::WSC_CMP);

  if (drv)
    drv->Save(file, indent + 1);

  if (cmp)
    cmp->Save(file, indent + 1);

    if (rowIndex >= 0)
    {
    int numSubRows = _parent->GetNumSubRows(rowIndex);
        for (int idx = 0; idx < numSubRows; ++idx)
        {
            const UNO_WaveformRow* subrow = _parent->GetWaveformRow(rowIndex, idx);
      if (subrow && subrow->ContainsLocalData(false))
        subrow->Save(file, indent + 1, -1);
    }
  }

  fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}


////////////////////////////////////////////////////////////////////////////////
//  Class UNO_WaveformRow::WSSection
////////////////////////////////////////////////////////////////////////////////

void UNO_WaveformRow::WSSection::Save(FILE* file, int indent) const
{
  if (!_used || !ContainsLocalData(false))
    return;

  EVResource KeyWord(EV_KEYWORD);

  fprintf(file, "%s%s ", EV_NS(Indent(indent)),
          _sectionType == UNO_WaveformRow::WSC_DRV ? EV_NS(MAKE_KEYWORD(EVA_DRIVE))
                                                   : EV_NS(MAKE_KEYWORD(EVA_COMPARE)));

  bool hasEdge   = false;
  int  numEvents = GetNumTimingEvents();
  evPS_CellStatus stat;

    if (FormatBased())
    { // format based
        const char* format = GetFormatName();
    if (format)
      fprintf(file, "%s {\n", format);

    int num = GetNumMarkerEvents();
        for (int idx = 0; idx < num; ++idx)
        {
      int edge = GetFormatEdgeIndex(idx);
      if (edge >= numEvents) // no more timing exprs
        break;

      hasEdge = true;
      if (idx > 0 && idx < num)
        fprintf(file, ",\n");

      fprintf(file, "%s", EV_NS(Indent(indent + 1)));
            const Expr* expr = GetTimingExpr(edge, &stat);
      if (expr && (stat & EV_PS_CELL_USER_DEFINED))
        expr->Save(file, 0, false); // without new line
    }
    if (hasEdge)
      fprintf(file, "\n");
  }
    else
    { // event based
    fprintf(file, "{\n");

        if (numEvents > 0)
        {
            // event names
            if (ContainsLocalLabel())
            {
        fprintf(file, "%s%s { ", EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(UNA_EVENT_NAMES)));
                for (int edge = 0; edge < numEvents; ++edge)
                {
                    const char* label = GetTimingLabel(edge);
                    if (!label || !*label)
                    {
                        const_cast<WSSection*>(this)->SetNewTimingLabel(edge);
            label = GetTimingLabel(edge);
          }
                    if (edge > 0)
                        fprintf(file, ", ");
          fprintf(file, "%s", label);
        }
        fprintf(file, " }\n");
      }

      // events
      fprintf(file, "%s%s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(UNA_EVENTS)));
            for (int edge = 0; edge < numEvents; ++edge)
            {
                if (hasEdge)
                    fprintf(file, ",\n");

        UTL_StateType event = GetEdgeEvent(edge);
                const Expr*   expr  = GetTimingExpr(edge, &stat);
        if (expr && !(stat & EV_PS_CELL_USER_DEFINED))
          expr = 0;

        if (edge == 0 && event == UTL_LAST_STATE && !expr) // no entry state
          continue;

        hasEdge = true;
        fprintf(file, "%s", EV_NS(Indent(indent + 2)));

        int keyword = UNO_WaveformFormat::GetKeyword(event);
                if (keyword >= 0)
                {
          fprintf(file, "%s", EV_NS(MAKE_KEYWORD(keyword)));
                    if (expr)
                    {
            fprintf(file, " = ");
            expr->Save(file, 0, false); // without new line
          }
        }
      }

            if (hasEdge)
                fprintf(file, "\n");
      fprintf(file, "%s}\n", EV_NS(Indent(indent + 1)));
    }
  }

  fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}
#endif
