////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Henk Zantman
// Module:      aio_patsetup.cxx
// Created:     Wednesday November 01, 2006
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              11/01/06       Initial implementation, zantman_DMSD_110965
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// #include "aio.tab.h"
// #include "aio_patsetup.hxx"
// #include "CodedString.hxx"
// #include "SourceInfo.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/PatternSetup.h"
#include "include/PinModes.hxx"
#include "include/PatSetup.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetPatternSetup function (which takes a PatternSetup BaseSymbol object as input and
// outputs a ProgramData::PatternSetup object) with the central dispatcher.
std::shared_ptr<ProgramData::PatternSetup> GetPatternSetup(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerPatternSetup(EV_PAT_SETUP, GetPatternSetup);


    void LoadCols(ProgramData::PatternSetup_PinModesRow& pinMode, EVM_PinModesRow* PMRow)
    {
        if (pinMode.mux)
            LoadExpression((Expr*)(PMRow->GetMuxExpr(TRUE)), *pinMode.mux);
        if (pinMode.diff)
            LoadExpression((Expr*)(PMRow->GetDiffExpr(TRUE)), *pinMode.diff);
        if (pinMode.drive)
            LoadExpression((Expr*)(PMRow->GetDriveExpr(TRUE)), *pinMode.drive);
        if (pinMode.compare)
            LoadExpression((Expr*)(PMRow->GetCompareExpr(TRUE)), *pinMode.compare);
        if (pinMode.termination)
            LoadExpression((Expr*)(PMRow->GetTerminationExpr(TRUE)), *pinMode.termination);
        if (pinMode.clockSource)
            LoadExpression((Expr*)(PMRow->GetClockSourceExpr(TRUE)), *pinMode.clockSource);
        if (pinMode.sourceSyncClockPin)
            LoadExpression((Expr*)(PMRow->GetSourceSyncClkPinExpr(TRUE)), *pinMode.sourceSyncClockPin);

        for (auto instrumentMode : pinMode.instrumentModes)
        {
            if (instrumentMode && instrumentMode->inputString)
            {
                Expr* expr = PMRow->FindInstrModeExpr(instrumentMode->inputString->c_str());
                if (expr)
                    LoadExpression(expr, *instrumentMode);
            }
        }
    }
}

void BaseSymbolLoadVisitor::visit(const ProgramData::PatternSetup& programDataPatternSetup)
{
    if (object->GetType() != EV_PAT_SETUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_PatSetup* patternSetup = static_cast<EVO_PatSetup*>(object);

    if (patternSetup == nullptr || patternSetup->IsLoaded())
        return;

    patternSetup->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataPatternSetup, patternSetup);

    if (programDataPatternSetup.name && programDataPatternSetup.namespaceName)
        patternSetup->SetNamespace(programDataPatternSetup.namespaceName->c_str());

    if (programDataPatternSetup.defaultSourcePath)
        patternSetup->SetDefaultSourcePath(programDataPatternSetup.defaultSourcePath->c_str());
    if (programDataPatternSetup.defaultBinaryPath)
        patternSetup->SetDefaultBinaryPath(programDataPatternSetup.defaultBinaryPath->c_str());

    int i = -1;
    for (auto row : programDataPatternSetup.patternListRows)
    {
        ++i;
        if ((!row->inherit || row->inherit->empty()) && (!row->patternName || row->patternName->empty()))
            continue;

        if (row->inherit)
        {
            std::size_t dotLocation = row->inherit->find('.');
            if (dotLocation != std::string::npos)
                patternSetup->SetPatternListRow(i, row->inherit->substr(dotLocation + 1).c_str(), false);
        }
        else
        {
            ProgramData::ObjectReference ref;
            ref.name = row->patternName;
            patternSetup->SetPatternListRow(*GetReferencedObject(ref, true, true), i,
                                            (row->fileName ? (row->fileName->inputString ? row->fileName->inputString->c_str() : nullptr) : nullptr),
                                            (row->sourcePath ? (row->sourcePath->inputString ? row->sourcePath->inputString->c_str() : nullptr) : nullptr),
                                            (row->binaryPath ? (row->binaryPath->inputString ? row->binaryPath->inputString->c_str() : nullptr) : nullptr));
            patternSetup->SetHardwareMultisiteFlag(i, row->hardwareMultisiteFlag ? *row->hardwareMultisiteFlag : false);

            int j = 0;
            for (auto subRow : row->subRows)
            {
                patternSetup->SetPatternListSubRow(i, j,
                                                   (subRow->file ? subRow->file->c_str() : nullptr),
                                                   (subRow->path ? subRow->path->c_str() : nullptr),
                                                   (subRow->cachePath ? subRow->cachePath->c_str() : nullptr));
                ++j;
            }
        }
    }

    for (auto patternBurst : programDataPatternSetup.patternBursts)
    {
        if ((!patternBurst->inherit || patternBurst->inherit->empty()) && (!patternBurst->patternBurstName || patternBurst->patternBurstName->empty()))
            continue;
        const std::string burstName = *patternBurst->patternBurstName;

        if (patternBurst->inherit)
        {
            std::size_t dotLocation = patternBurst->inherit->find('.');
            if (dotLocation != std::string::npos)
                patternSetup->AddPatternBurst(patternBurst->inherit->substr(dotLocation + 1).c_str());
        }
        else
        {
            patternSetup->AddPatternBurst(burstName.c_str(),
                                          (patternBurst->patternRow ? (patternBurst->patternRow->inputString ? patternBurst->patternRow->inputString->c_str() : nullptr) : nullptr),
                                          (patternBurst->stopCount ? (patternBurst->stopCount->inputString ? patternBurst->stopCount->inputString->c_str() : nullptr) : nullptr),
                                          (patternBurst->ignoreCount ? (patternBurst->ignoreCount->inputString ? patternBurst->ignoreCount->inputString->c_str() : nullptr) : nullptr));
            int i = 0;
            for (auto row : patternBurst->rows)
            {
                std::string action = (row->action && row->action->inputString ? row->action->inputString.value() : "");
                if (!action.empty() && (action == "Burst:Start" || action == "Burst:End" || action == "Burst:Continue"))
                    action = "Burst:Execute";

                ProgramData::ObjectReference ref;
                if (row->pattern)
                    ref.name = row->pattern;

                patternSetup->SetPatternBurstRow(burstName.c_str(), i,
                                                 (row->rowName ? row->rowName->c_str() : nullptr), *GetReferencedObject(ref, true, true), action.c_str(),
                                                 (row->startLabel ? (row->startLabel->inputString ? row->startLabel->inputString->c_str() : nullptr) : nullptr),
                                                 (row->endLabel ? (row->endLabel->inputString ? row->endLabel->inputString->c_str() : nullptr) : nullptr));
                ++i;
            }
        }
    }

    EVM_PinModes* PM            = patternSetup->GetPinModesControl();
    EV_Pgid       patsetup_pgid = patternSetup->GetPatSetupPgid();
    i                           = 0;
    for (auto pinMode : programDataPatternSetup.pinModes)
    {
        if (!PM)
            break;
        EVM_PinModesRow* PMRow = PM->ObtainRow(i);
        if (pinMode->pins && PMRow != NULL)
        {
            if (pinMode->pins)
            {
                Expr* PMRowPinExpr = (Expr*)(PMRow->GetPinExpr(TRUE));
                if (PMRowPinExpr != NULL)
                {
                    LoadExpression(PMRowPinExpr, *pinMode->pins);
                    const char* pmrow_str = PMRowPinExpr->GetString();
                    if (pinMode->pins->inputString)
                    {
                        PMRow->SetCell(EV_PM_BUSPIN, pinMode->pins->inputString->c_str());
                        patsetup_pgid += PMRowPinExpr->GetPgid();
                    }
                }
            }
            LoadCols(*pinMode, PMRow);

            for (auto subRow : pinMode->subRows)
            {
                if (subRow && subRow->pins && subRow->pins->inputString)
                {
                    bool pinFound = false;
                    // Find the PMRow SubRow for the current Pin
                    int pmrow_num_subrows = PMRow->NumSubRows();
                    for (int pmrow_sub_row_index = 0; ((pmrow_sub_row_index < pmrow_num_subrows) && (pinFound == false)); pmrow_sub_row_index++)
                    {
                        EVM_PinModesRow* PMSubRow = PMRow->GetSubRow(pmrow_sub_row_index);
                        if (PMSubRow != NULL)
                        {
                            // Get the pin name of the PMSubRow and compare it with eva_SubPinModesRow
                            EV_Pgid PMSubRowPgid = PMSubRow->GetPgid();
                            if (PMSubRowPgid.Valid() && PMSubRowPgid.IsPin())
                            {
                                const char* PMSubRowPgidName = PMSubRowPgid.GetName();
                                if (PMSubRowPgidName != NULL && *subRow->pins->inputString == PMSubRowPgidName)
                                {
                                    pinFound = true;
                                    LoadCols(*subRow, PMSubRow);
                                }
                            }
                        }
                    }
                    if (pinFound == false)
                    {
                        const char* PMRowName = PMRow->GetPgid().GetName();
                        if (programDataPatternSetup.name && PMRowName)
                        {
                            ObjectProcessorError("Internal error loading %s: Could not find subrow named %s in PinModesRow %s",
                                                 (programDataPatternSetup.name ? programDataPatternSetup.name->c_str() : ""),
                                                 (subRow->pins ? (subRow->pins->inputString ? subRow->pins->inputString->c_str() : "") : ""),
                                                 EV_NS(PMRowName));
                        }
                    }
                }
            }
            for (int column = (int)EV_PM_FIRST; column < (int)EV_PM_LAST; column++)
                PM->UpdateAllCellStatus((evPM_pin_modes_col)column);
        }
        ++i;
    }

    int j = -1;
    for (auto timeSetRow : programDataPatternSetup.timeSetRows)
    {
        ++j;
        if (!timeSetRow || !timeSetRow->name)
            continue;

        patternSetup->SetWaveformRef(j, timeSetRow->name->c_str());
        for (int clock = 0; clock < Clocking::MaxClock; clock++)
        {
            auto it = std::find_if(timeSetRow->primaryPeriods.begin(), timeSetRow->primaryPeriods.end(),
                                   [&](const ProgramData::Field<ProgramData::PatternSetup_Clock>& x) { return x ? *x == static_cast<ProgramData::PatternSetup_Clock>(clock) : false; });
            patternSetup->SetClockPrimaryPeriod((Clocking::Clock)clock, j, it != timeSetRow->primaryPeriods.end());
        }
        patternSetup->SetDisableCompression(j, timeSetRow->disableCompression ? *timeSetRow->disableCompression : false);
        int k = -1;
        for (auto waveformTable : timeSetRow->waveformTables)
        {
            ++k;
            if (!waveformTable)
                continue;

            BaseSymbol* obj = GetReferencedObject(*waveformTable);
            if (obj)
                patternSetup->SetWaveformTable(j, k, obj->GetName());
            else
                ObjectProcessorError("Undefined WaveformTable %s in PatternSetup %s",
                                     waveformTable->name ? waveformTable->name->c_str() : "", patternSetup->GetFullName());
        }
    }

    j = -1;
    for (auto instrumentRow : programDataPatternSetup.instrumentRows)
    {
        ++j;
        if (!instrumentRow || !instrumentRow->name)
            continue;

        patternSetup->SetInstrumentRowCell(j, EV_IR_TAG, instrumentRow->name->c_str());
        if (instrumentRow->pin)
        {
            Expr* obj_ee = patternSetup->ObtainInstrumentRowCellExpr(j, EV_IR_PINS);
            if (obj_ee != NULL)
                LoadExpression(obj_ee, *instrumentRow->pin);
        }
        if (instrumentRow->t0)
        {
            Expr* obj_ee = patternSetup->ObtainInstrumentRowCellExpr(j, EV_IR_T0_USER);
            if (obj_ee != NULL)
                LoadExpression(obj_ee, *instrumentRow->t0);
        }
        patternSetup->SetInstrumentRowCell(j, EV_IR_PRIMARY, instrumentRow->t0PrimaryPeriod ? *instrumentRow->t0PrimaryPeriod : false);
    }

    j = -1;
    for (auto syncTimeSetRow : programDataPatternSetup.syncTimeSetRows)
    {
        ++j;
        if (!syncTimeSetRow || !syncTimeSetRow->name)
            continue;
        patternSetup->SetSyncTimeSet(j, syncTimeSetRow->name->c_str());
        if (syncTimeSetRow->userExpr)
        {
            const Expr* UserA0Expr = NULL;
            patternSetup->GetSyncTimeSetUserExpr(j, UserA0Expr);
            if (UserA0Expr != NULL)
                LoadExpression(const_cast<Expr*>(UserA0Expr), *syncTimeSetRow->userExpr);
        }
        patternSetup->SetA0PrimaryPeriod(j, syncTimeSetRow->primaryPeriod ? *syncTimeSetRow->primaryPeriod : false);
    }
    if (programDataPatternSetup.autoBasePeriod && *programDataPatternSetup.autoBasePeriod == true)
        patternSetup->SetAutoComputeBasePeriod(true);
    patternSetup->SetClockingDisplayMode(programDataPatternSetup.displayModePeriod ? *programDataPatternSetup.displayModePeriod : false);

    // By period adder is the default mode (when neither AutoBasePeriod nor PrimaryPeriod defined)
    EV_Clocking*        ClockingPtr         = patternSetup->GetClockingControl();
    EVs_BasePeriodModes FinalBasePeriodMode = EVs_PeriodAddrMode;
    // if AutoBasePeriod is defined, take that as the mode
    if (programDataPatternSetup.autoBasePeriod && *programDataPatternSetup.autoBasePeriod == true)
        FinalBasePeriodMode = EVs_AutoConfigMode;
    // else if any primary period is defined, take that as the mode
    else if ((ClockingPtr != NULL) && (ClockingPtr->HasAnyPrimaryPeriodDefined() == true))
        FinalBasePeriodMode = EVs_PrimaryPerMode;
    if (ClockingPtr != NULL)
    {
        // Force the resolve of various period expressions
        ClockingPtr->ResolvePeriodExprs();
        // Force the base period mode
        ClockingPtr->ConfigActualBase(FinalBasePeriodMode, TRUE);
    }
}


namespace {
    void GetPatternList(EV_PatternList* patternList, std::vector<ProgramData::Field<ProgramData::PatternSetup_PatternListRow>>& rows)
    {
        if (!patternList)
            return;
        int num_rows = patternList->GetNumRows();
        for (int row_idx = 0; row_idx < num_rows; row_idx++)
        {
            ProgramData::PatternSetup_PatternListRow rvalRow;
            const EV_PatternListRow*                 row = patternList->GetPatternListRow(row_idx);
            if (row->IsInherited())
                rvalRow.inherit = std::string(row->GetInheritedParent() ?: "") + "." + (row->m_parentPattern.dref() ?: "");
            else
            {
                const BaseSymbol* object                   = row->Get();
                bool              hwms_flag                = row->GetHardwareMultisiteFlag();
                const char*       pattern_file_name        = NULL;
                const char*       pattern_source_path      = NULL;
                const char*       pattern_binary_path      = NULL;
                const Expr*       pattern_file_name_expr   = row->GetPatternFileNameExpr(pattern_file_name);
                const Expr*       pattern_source_path_expr = row->GetPatternSourcePathExpr(pattern_source_path);
                const Expr*       pattern_binary_path_expr = row->GetPatternBinaryPathExpr(pattern_binary_path);
                const char*       name                     = (object) ? object->GetName() : NULL;
                if (!name)
                    continue;

                rvalRow.patternName = name;

                if (hwms_flag)
                    rvalRow.hardwareMultisiteFlag = true;

                if (pattern_file_name || (pattern_file_name_expr && !pattern_file_name_expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
                    if (pattern_file_name_expr)
                        rvalRow.fileName = GetExpression(pattern_file_name_expr);
                    else
                        rvalRow.fileName->inputString = pattern_file_name;

                if (pattern_source_path || (pattern_source_path_expr && !pattern_source_path_expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
                    if (pattern_source_path_expr)
                        rvalRow.sourcePath = GetExpression(pattern_source_path_expr);
                    else
                        rvalRow.sourcePath->inputString = pattern_source_path;

                if (pattern_binary_path || (pattern_binary_path_expr && !pattern_binary_path_expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
                    if (pattern_binary_path_expr)
                        rvalRow.binaryPath = GetExpression(pattern_binary_path_expr);
                    else
                        rvalRow.binaryPath->inputString = pattern_binary_path;

                // save sub rows
                int num_sub_rows = row->GetNumSubRows();
                for (int sub_row_idx = 0; sub_row_idx < num_sub_rows; sub_row_idx++)
                {
                    const char* sub_row_fileName  = row->GetPatternFileName(sub_row_idx);
                    const char* sub_row_path      = row->GetPatternSourcePath(sub_row_idx, false);
                    const char* sub_row_cachepath = row->GetPatternBinaryPath(sub_row_idx, false);
                    if ((sub_row_fileName == NULL) && (sub_row_path == NULL) && (sub_row_cachepath == NULL))
                        continue;
                    ProgramData::PatternSetup_PatternListSubRow rvalSubRow;
                    if (sub_row_fileName)
                        rvalSubRow.file = sub_row_fileName;
                    if (sub_row_path)
                        rvalSubRow.path = sub_row_path;
                    if (sub_row_cachepath)
                        rvalSubRow.cachePath = sub_row_cachepath;
                    rvalRow.subRows.push_back(rvalSubRow);
                }
            }
            rows.push_back(rvalRow);
        }
    }

    void GetPatternBurstRow(const EV_PatternBurstRow* patternBurstRow, std::vector<ProgramData::Field<ProgramData::PatternSetup_PatternBurstRow>>& rows)
    {
        const Expr*       actionExpr  = patternBurstRow->GetActionExpr();
        const BaseSymbol* object      = patternBurstRow->GetPattern();
        const char*       patternName = (object) ? object->GetName() : NULL;
        if (!actionExpr || !patternName)
            return;

        ProgramData::PatternSetup_PatternBurstRow rvalPatternBurstRow;
        const std::string                         rowName = patternBurstRow->GetName() ?: "";
        if (!rowName.empty())
            rvalPatternBurstRow.rowName = rowName;

        rvalPatternBurstRow.pattern = patternName;
        rvalPatternBurstRow.action  = GetExpression(actionExpr);

        // Optional fields
        UTL::BURST_ACTION action         = patternBurstRow->GetAction();
        const Expr*       startLabelExpr = patternBurstRow->GetStartLabelExpr();
        const std::string startLabelStr  = startLabelExpr ? startLabelExpr->GetString() ?: "" : "";
        if (action != UTL::ACTION_REFERENCE && !startLabelStr.empty())
            rvalPatternBurstRow.startLabel = GetExpression(startLabelExpr);

        const Expr*       endLabelExpr = patternBurstRow->GetEndLabelExpr();
        const std::string endLabelStr  = endLabelExpr ? endLabelExpr->GetString() ?: "" : "";
        if (action != UTL::ACTION_REFERENCE && !endLabelStr.empty())
            rvalPatternBurstRow.endLabel = GetExpression(endLabelExpr);

        rows.push_back(rvalPatternBurstRow);
    }

    void GetPatternBursts(EV_PatternBurstArray& patternBursts, std::vector<ProgramData::Field<ProgramData::PatternSetup_PatternBurst>>& rows)
    {
        if (patternBursts.LargestDefined() >= 0)
        {
            for (int ii = 0; ii < patternBursts.LargestDefined() + 1; ii++)
            {
                auto*       patternBurst = patternBursts[ii].dref();
                const char* name         = patternBurst->GetName();
                if (!name || !*name)
                    return;
                ProgramData::PatternSetup_PatternBurst rvalPatternBurst;
                if (patternBurst->IsInherited())
                    rvalPatternBurst.inherit = std::string(patternBurst->GetInheritedParent() ?: "") + "." + (patternBurst->m_parentBurst.dref() ?: "");
                else
                {
                    rvalPatternBurst.patternBurstName = patternBurst->GetName();
                    int num_rows                      = patternBurst->GetNumRows();
                    for (int row_idx = 0; row_idx < num_rows; row_idx++)
                        GetPatternBurstRow(patternBurst->GetRow(row_idx), rvalPatternBurst.rows);

                    const Expr* singleRowExecutionExpr = patternBurst->GetSingleRowExecutionExpr();
                    if (singleRowExecutionExpr && singleRowExecutionExpr->GetString())
                        rvalPatternBurst.patternRow = GetExpression(singleRowExecutionExpr);

                    const Expr* ignoreCount = patternBurst->GetIgnoreCountExpr();
                    if (ignoreCount && ignoreCount->GetString())
                        rvalPatternBurst.ignoreCount = GetExpression(ignoreCount);

                    const Expr* stopCount = patternBurst->GetStopCountExpr();
                    if (stopCount && stopCount->GetString())
                        rvalPatternBurst.stopCount = GetExpression(stopCount);
                }
                rows.push_back(rvalPatternBurst);
            }
        }
    }

    void GetPinModesRow(const EVM_PinModesRow* PMRowPtr, std::vector<ProgramData::Field<ProgramData::PatternSetup_PinModesRow>>& rows)
    {
        ProgramData::PatternSetup_PinModesRow rvalPinModesRow;
        bool                                  is_main_row = (PMRowPtr->GetParentRowIndex() < 0) ? true : false;

        const Expr* ee = PMRowPtr->GetPinExpr(false, false);
        if (ee || is_main_row && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rvalPinModesRow.pins = GetExpression(ee);

        ee = PMRowPtr->GetDriveExpr(false, false);
        if (ee || is_main_row && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rvalPinModesRow.drive = GetExpression(ee);

        ee = PMRowPtr->GetCompareExpr(false, false);
        if (ee || is_main_row && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rvalPinModesRow.compare = GetExpression(ee);

        ee = PMRowPtr->GetTerminationExpr(false, false);
        if (ee || is_main_row && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rvalPinModesRow.termination = GetExpression(ee);

        ee = PMRowPtr->GetMuxExpr(false, false);
        if (ee || is_main_row && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rvalPinModesRow.mux = GetExpression(ee);

        ee = PMRowPtr->GetDiffExpr(false, false);
        if (ee || is_main_row && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rvalPinModesRow.diff = GetExpression(ee);

        ee = PMRowPtr->GetSourceSyncClkPinExpr(false, false);
        if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rvalPinModesRow.sourceSyncClockPin = GetExpression(ee);

        ee = PMRowPtr->GetClockSourceExpr(false, false);
        if (ee || is_main_row && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rvalPinModesRow.clockSource = GetExpression(ee);

        // Save Instrument Modes
        if (is_main_row || (PMRowPtr->GetCellStatus(EV_PM_INSTR_MODE) & EV_PS_CELL_USER_DEFINED))
        {
            int numModes = PMRowPtr->GetNumInstrModeLocalExprs();
            for (int idx = 0; idx < numModes; ++idx)
            {
                Expr* expr = PMRowPtr->GetInstrModeLocalExpr(idx);
                if (expr && expr->GetString() && (is_main_row || !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
                    rvalPinModesRow.instrumentModes.push_back(GetExpression(expr));
            }
        }

        // Save SubRows (if user had defined)
        int num_sub_rows = PMRowPtr->SubRows.LargestDefined() + 1;
        for (int sub_row_index = 0; sub_row_index < num_sub_rows; sub_row_index++)
        {
            const EVM_PinModesRow* sub_row_ptr = PMRowPtr->GetSubRow(sub_row_index);
            for (int column = (int)EV_PM_DRIVE; column < (int)EV_PM_LAST; column++)
            {
                if (sub_row_ptr->GetCellStatus((evPM_pin_modes_col)column) & EV_PS_CELL_USER_DEFINED)
                {
                    GetPinModesRow(sub_row_ptr, rvalPinModesRow.subRows);
                    break;
                }
            }
        }
        rows.push_back(rvalPinModesRow);
    }

    void GetPinModes(EVM_PinModes* pinModes, std::vector<ProgramData::Field<ProgramData::PatternSetup_PinModesRow>>& rows)
    {
        int numPMRows = pinModes->NumRows();
        if (numPMRows > 0)
        {
            for (int row = 0; row < numPMRows; row++)
            {
                const EVM_PinModesRow* PMRowPtr = pinModes->GetRow(row);
                const Expr*            ee       = PMRowPtr->GetPinExpr();
                if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                    GetPinModesRow(PMRowPtr, rows);
            }
        }
    }

    void GetClocking(EV_Clocking* clocking, std::shared_ptr<ProgramData::PatternSetup> rows)
    {
        if (clocking->AutoComputeBasePeriod == true)
            rows->autoBasePeriod = true;

        if (clocking->DisplayModePeriod == true)
            rows->displayModePeriod = true;

        int num_wftrefs = clocking->GetNumWaveformRefs();
        for (int wftref_idx = 0; wftref_idx < num_wftrefs; wftref_idx++)
        {
            const EV_TimeSetData* TSDataPtr = clocking->GetTimeSetData(wftref_idx);
            if (TSDataPtr != NULL)
            {
                // check if null or blank name
                const char* wref = clocking->GetWaveformRef(wftref_idx);
                if (!wref || !*wref || strspn(wref, " ") == strlen(wref))
                    continue;

                ProgramData::PatternSetup_TimeSetRow rvalTimeSetRows;
                rvalTimeSetRows.name = wref;
                for (int clock = 0; clock < Clocking::MaxClock; clock++)
                {
                    if (TSDataPtr->GetClockPrimaryPeriod((Clocking::Clock)clock))
                    {
                        ProgramData::PatternSetup_Clock clockValue;
                        switch (clock)
                        {
                        case Clocking::T0: rvalTimeSetRows.primaryPeriods.push_back(ProgramData::PatternSetup_Clock::T0); break;
                        case Clocking::C0: rvalTimeSetRows.primaryPeriods.push_back(ProgramData::PatternSetup_Clock::C0); break;
                        case Clocking::C1: rvalTimeSetRows.primaryPeriods.push_back(ProgramData::PatternSetup_Clock::C1); break;
                        case Clocking::C2: rvalTimeSetRows.primaryPeriods.push_back(ProgramData::PatternSetup_Clock::C2); break;
                        case Clocking::C3: rvalTimeSetRows.primaryPeriods.push_back(ProgramData::PatternSetup_Clock::C3); break;
                        default: rvalTimeSetRows.primaryPeriods.push_back(ProgramData::PatternSetup_Clock::T0); break;
                        }
                    }
                }
                bool disable_comp = TSDataPtr->GetDisableCompression();
                if (disable_comp)
                    rvalTimeSetRows.disableCompression = true;

                int num_wftables = clocking->GetNumWaveformTables(wftref_idx);
                for (int wftable_idx = 0; wftable_idx < num_wftables; wftable_idx++)
                {
                    const char* wftbl = clocking->GetWaveformTable(wftref_idx, wftable_idx);
                    if (!wftbl || !*wftbl)
                        continue;

                    ProgramData::WaveformTable_Reference ref;
                    ref.name = wftbl;
                    rvalTimeSetRows.waveformTables.push_back(ref);
                }
                rows->timeSetRows.push_back(rvalTimeSetRows);
            }
        }

        // Save the Instrument rows
        int num_instr_rows = clocking->GetNumInstrumentRows();
        for (int instr_index = 0; instr_index < num_instr_rows; instr_index++)
        {
            const EV_InstrumentRowData* InstRowDataPtr = clocking->GetInstrumentRowData(instr_index);
            if (InstRowDataPtr != NULL)
            {
                ProgramData::PatternSetup_InstrumentRow rvalInstrumentRow;
                rvalInstrumentRow.name = InstRowDataPtr->GetCell(EV_IR_TAG) ?: "";

                const Expr* ee = InstRowDataPtr->GetCellExpr(EV_IR_PINS);
                if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                    rvalInstrumentRow.pin = GetExpression(ee);

                ee = InstRowDataPtr->GetCellExpr(EV_IR_T0_USER);
                if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                    rvalInstrumentRow.t0 = GetExpression(ee);

                if (InstRowDataPtr->GetCellBool(EV_IR_PRIMARY))
                    rvalInstrumentRow.t0PrimaryPeriod = true;

                rows->instrumentRows.push_back(rvalInstrumentRow);
            }
        }

        // Save the SyncTimeSet rows
        int num_sync_timesets = clocking->NumSyncTimeSets();
        for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++)
        {
            const EV_SyncTimeSetData* SyncTSDataPtr = clocking->GetSyncTimeSetData(sync_ts_index);
            if (SyncTSDataPtr != NULL)
            {
                const char* sync_ts_name = SyncTSDataPtr->GetSyncTimeSetName();
                if (sync_ts_name != NULL)
                {
                    ProgramData::PatternSetup_SyncTimeSetRow rvalSyncTimeSet;
                    rvalSyncTimeSet.name = sync_ts_name;
                    Expr* a0_user_ee     = SyncTSDataPtr->GetA0UserExpr();
                    if (a0_user_ee != NULL)
                        rvalSyncTimeSet.userExpr = GetExpression(a0_user_ee);

                    if (SyncTSDataPtr->GetA0PrimaryPeriod())
                        rvalSyncTimeSet.primaryPeriod = true;
                    rows->syncTimeSetRows.push_back(rvalSyncTimeSet);
                }
            }
        }
    }
}

std::shared_ptr<ProgramData::PatternSetup> GetPatternSetup(const BaseSymbol* object)
{
    tr_check_shm_sem_c                         CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::PatternSetup> rval = std::shared_ptr<ProgramData::PatternSetup>(new ProgramData::PatternSetup());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_PAT_SETUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_PatSetup* patSetup = static_cast<EVO_PatSetup*>(const_cast<BaseSymbol*>(object));

    if (!patSetup->m_namespace.IsNull() && strlen(patSetup->m_namespace.GetStringSafe()))
        rval->namespaceName = patSetup->GetNamespace() ?: "";

    int num_rows = patSetup->GetNumPatternListRows();

    rval->defaultSourcePath = patSetup->GetDefaultSourcePath() ?: "";
    rval->defaultBinaryPath = patSetup->GetDefaultBinaryPath() ?: "";

    if (num_rows)
        GetPatternList(patSetup->GetPatternList(), rval->patternListRows);

    GetPatternBursts(patSetup->PatternBursts, rval->patternBursts);
    GetPinModes(patSetup->GetPinModesControl(), rval->pinModes);
    GetClocking(patSetup->GetClockingControl(), rval);
    return rval;
}
#ifdef LEGACY_ASCII

using namespace std;

void EVM_PinModesRow::
    Save(FILE* obj_file_ptr, int indent) const
{
    EVResource KeyWord(EV_KEYWORD);
    bool is_main_row = (GetParentRowIndex() < 0) ? true : false;

    // Save Pins
    const Expr* ee = GetPinExpr(FALSE, FALSE);
    if ((ee != NULL) && ((is_main_row == true) || (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PINS_USED)));
        ee->Save(obj_file_ptr, indent);
    }
    // Save Drive
    ee = GetDriveExpr(FALSE, FALSE);
    if ((ee != NULL) && ((is_main_row == true) || (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_DRIVE)));
        ee->Save(obj_file_ptr, indent);
    }
    // Save Compare
    ee = GetCompareExpr(FALSE, FALSE);
    if ((ee != NULL) && ((is_main_row == true) || (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COMPARE)));
        ee->Save(obj_file_ptr, indent);
    }
    // Save Term
    ee = GetTerminationExpr(FALSE, FALSE);
    if ((ee != NULL) && ((is_main_row == true) || (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PM_TERMINATION)));
        ee->Save(obj_file_ptr, indent);
    }
    // Save Mux
    ee = GetMuxExpr(FALSE, FALSE);
    if ((ee != NULL) && ((is_main_row == true) || (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_MUX)));
        ee->Save(obj_file_ptr, indent);
    }
    // Save Diff
    ee = GetDiffExpr(FALSE, FALSE);
    if ((ee != NULL) && ((is_main_row == true) || (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PM_DIFFERENTIAL)));
        ee->Save(obj_file_ptr, indent);
    }
    // Save Source Sync Clock pin
    ee = GetSourceSyncClkPinExpr(FALSE, FALSE);
    if ((ee != NULL) && (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
    { // do not save the SS Clk pin unless defined by the user
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PM_SOURCE_SYNC_CLOCK_PIN)));
        ee->Save(obj_file_ptr, indent);
    }
    // Save Clock source
    ee = GetClockSourceExpr(FALSE, FALSE);
    if ((ee != NULL) && ((is_main_row == true) || (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PM_CLOCK_SOURCE)));
        ee->Save(obj_file_ptr, indent);
    }

    // Save Instrument Modes
    if (is_main_row || (GetCellStatus(EV_PM_INSTR_MODE) & EV_PS_CELL_USER_DEFINED))
    {
        int numModes  = GetNumInstrModeLocalExprs();
        for (int idx = 0; idx < numModes; ++idx)
        {
            Expr* expr = GetInstrModeLocalExpr(idx);
            if (expr && expr->GetString() && (is_main_row || !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE)))
            {
                fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)),
                        EV_NS(MAKE_KEYWORD(UNA_INSTRUMENTMODE)));
                expr->Save(obj_file_ptr, indent);
            }
        }
    }

    // Save SubRows (if user had defined)
    boolean FirstSubRow = TRUE;
    int     num_sub_rows = SubRows.LargestDefined() + 1;
    for (int sub_row_index = 0; sub_row_index < num_sub_rows; sub_row_index++)
    {
        boolean SaveSubRow = FALSE;
        const EVM_PinModesRow* sub_row_ptr = GetSubRow(sub_row_index);
        // Note: Look at all the SubRow expression, except the EV_PM_BUSPIN to determine whether to save the SubRow or not
        for (int column = (int)EV_PM_DRIVE; column < (int)EV_PM_LAST; column++)
        {
            if (sub_row_ptr->GetCellStatus((evPM_pin_modes_col)column) & EV_PS_CELL_USER_DEFINED)
            {
                SaveSubRow = TRUE;
                break;	// out of for (int column = (int)EV_PM_DRIVE; ...) loop
            } // if ((ee != NULL) && ...)
        } // for (int column = (int)EV_PM_DRIVE; ...)
        if (SaveSubRow == TRUE)
        {
            fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_SUB_ROW)));
            sub_row_ptr->Save(obj_file_ptr, indent + 1);
            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
        } // if (SaveSubRow == TRUE)
    } // for (int sub_row_index = 0; ...)
}

void EVM_PinModes::
    Save(FILE* obj_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    TR_DEBUG0(EV_OBJLOAD, BIT_26, FALSE, "ENTER EVM_PinModes::Save()");

    int numPMRows = NumRows();
    if (numPMRows > 0)
    {
        EVResource KeyWord(EV_KEYWORD);
	boolean FirstRowSave = TRUE;
        for (int row = 0; row < numPMRows; row++)
        {
            const EVM_PinModesRow* PMRowPtr = GetRow(row);
            if (PMRowPtr != NULL)
            {
		// Save the Row only if Pins are defined
                const Expr* ee = PMRowPtr->GetPinExpr();
                if ((ee != NULL) && (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
		{
                    if (FirstRowSave == TRUE)
                    {
			FirstRowSave = FALSE;
                        const EV_DigitalBase* digital_base_ptr = GetParent();
                        if (digital_base_ptr->GetType() == EV_PAT_SETUP)
                        {
                            fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PIN_CONFIG)));
                        }
                        else
                        {
                            fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PIN_MODES)));
                        }
                    }
                    fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_ROW)));
		    // Save the PinModesRow object
                    PMRowPtr->Save(obj_file_ptr, indent + 2);
                    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent + 1)));
		}
	    }
	}
        if (FirstRowSave == FALSE)
        {
            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
        }
    }

    TR_DEBUG0(EV_OBJLOAD, BIT_26, FALSE, "EXIT  EVM_PinModes::Save()");
}

void EV_PatternBurstRow::
    Save(FILE* file, int indent) const
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    TR_DEBUG0(EV_OBJLOAD, BIT_26, FALSE, "ENTER EV_PatternBurstRow::Save()");

    const Expr* actionExpr = GetActionExpr();
    const BaseSymbol* object      = GetPattern();
    const char*       patternName = (object) ? object->GetName() : NULL;
    //
    // these fields are mandatory
    if (!actionExpr || !patternName)
        return;

    EVResource KeyWord(EV_KEYWORD);
    fprintf(file, "%s%s ", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_ROW)));
    const char* rowName = GetName();
    if (rowName && strlen(rowName) > 0)
        fprintf(file, "%s ", EV_NS(rowName));
    fprintf(file, "{\n");
    fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(ev_GetAsciiTypeStr(EV_TI_PATTERN)), EV_NS(patternName));
    fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_ACTION)));
    actionExpr->Save(file);
    //
    // Optional fields
    UTL::BURST_ACTION action = GetAction();
    const Expr* startLabelExpr = GetStartLabelExpr();
    const char*       startLabelStr  = startLabelExpr ? startLabelExpr->GetString() : NULL;
    if (action != UTL::ACTION_REFERENCE && startLabelStr && strlen(startLabelStr))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(UNA_START_LABEL)));
        startLabelExpr->Save(file);
    }
    const Expr* endLabelExpr = GetEndLabelExpr();
    const char* endLabelStr  = endLabelExpr ? endLabelExpr->GetString() : NULL;
    if (action != UTL::ACTION_REFERENCE && endLabelStr && strlen(endLabelStr))
    {
        fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(UNA_END_LABEL)));
        endLabelExpr->Save(file);
    }
    fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}

void EV_PatternBurst::
    Save(FILE* file, int indent) const
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    TR_DEBUG0(EV_OBJLOAD, BIT_26, FALSE, "ENTER EV_PatternBurst::Save()");
    EVResource KeyWord(EV_KEYWORD);

    const char* name = GetName();
    if (!name || !*name)
        return;

    if (IsInherited())
    {
        fprintf(file, "%s%s %s.%s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_Inherit)),
                 EV_NS(GetInheritedParent()), EV_NS(m_parentBurst.dref()));
    }
    else
    {
        fprintf(file, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(UNA_PATTERN_BURST)), EV_NS(GetName()));
        int num_rows = GetNumRows();
        for (int row_idx = 0; row_idx < num_rows; row_idx++)
        {
            const EV_PatternBurstRow* row = GetRow(row_idx);
            if (row)
                row->Save(file, indent + 1);
        }
        const Expr* singleRowExecutionExpr = GetSingleRowExecutionExpr();
        if (singleRowExecutionExpr && singleRowExecutionExpr->GetString())
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_PATTERN_ROW)));
            singleRowExecutionExpr->Save(file);
        }
        const Expr* ignoreCount = GetIgnoreCountExpr();
        if (ignoreCount && ignoreCount->GetString())
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_IGNORE_COUNT)));
            ignoreCount->Save(file);
        }
        const Expr* stopCount = GetStopCountExpr();
        if (stopCount && stopCount->GetString())
        {
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_STOP_ON_COUNT)));
            stopCount->Save(file);
        }
        fprintf(file, "%s}\n", EV_NS(Indent(indent)));
    }
}

//------------------------------------------------------------------------------

boolean EVA_PatSetup::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);

    if (GetShmAddr())
        return TRUE; // Already loaded

   EVO_PatSetup* patsetup_ptr = NULL;
    if (GetName())
   {
        EVO_PatSetup* an_obj = (EVO_PatSetup*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

      boolean request = FALSE;
      boolean overlay = FALSE;
      InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
      {
            an_obj->Destruct(TRUE);
            an_obj = new (BASE_SHMINFO) EVO_PatSetup(GetName(), GetNamespace());
            if (iov)
                iov->set_internal_value(an_obj);
      } // if request overlay and do overlay

        const char* namespace_name = GetNamespace();
      if (namespace_name)
            an_obj->SetNamespace(namespace_name);
        if (iov)
            delete iov;
      an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
      an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
      patsetup_ptr = an_obj;
   } // if the object has name
   else
        patsetup_ptr = new (BASE_SHMINFO) EVO_PatSetup();

   if (GetAioPath() != NULL)
        patsetup_ptr->PutAioPathName(GetAioPath());
   if (GetAioFile() != NULL)
        patsetup_ptr->PutAioFileName(GetAioFile());

    EV_ASSERT2(patsetup_ptr, "Unable to create %s, %s",
               EV_NS(ev_GetAsciiTypeStr(GetObjType())),
               EV_NS(GetName()));
    SetShmAddr(patsetup_ptr);

    if (GetComment())
    {
      CodedString buf;
      patsetup_ptr->PutComment(buf.GetDecodeString(GetComment()));
   }

   patsetup_ptr -> SetUserPrivacy(GetPrivacy());
   
   if (default_source_path != NULL)
       patsetup_ptr->SetDefaultSourcePath(default_source_path);
   if (default_binary_path != NULL)
      patsetup_ptr->SetDefaultBinaryPath(default_binary_path);


   // Implement on the loading of the rest of member data.
   // Please revise the above on the creation

   // Load the Pattern List
    if (!PatListRows.empty())
    {
        int row = 0;
        for (auto itr = PatListRows.begin(); itr != PatListRows.end(); ++itr, ++row)
        {
            PatternListRow* pat_list_row = *itr;
            const char*     pattern_name = pat_list_row ? pat_list_row->GetPatternName() : NULL;
            if (!pattern_name)
                continue;

            if (strncmp(pattern_name, "Inherited:", 9) == 0)
            {
                std::string patSetupDotPattern = pattern_name + strlen("Inherited:");
                std::size_t dotLocation = patSetupDotPattern.find('.');
                if (dotLocation != std::string::npos)
                {
                    std::string patSetupName = patSetupDotPattern.substr(0, dotLocation);
                    std::string patternName  = patSetupDotPattern.substr(dotLocation + 1);
                    patsetup_ptr->SetPatternListRow(row, patternName.c_str(), false);
                }
            }
            else
            {
                EVA_ObjectRef patref(pattern_name);
                const BaseSymbol* symb = patref.GetObjAndLoad();
                if (symb == NULL)
                    symb = patref.GetForwardRef();

                // process the FileName
                EVA_Expr* filename_expr = pat_list_row->GetFileName();
                const char* filename_string = filename_expr ? filename_expr->GetString() : NULL;

                // process the Evo_Path
                EVA_Expr* evopath_expr = pat_list_row->GetSourcePath();
                const char* evo_path = evopath_expr ? evopath_expr->GetString() : NULL;

                // process the EpfPath
                EVA_Expr* epfpath_expr = pat_list_row->GetBinaryPath();
                const char* epf_path = epfpath_expr ? epfpath_expr->GetString() : NULL;

                patsetup_ptr->SetPatternListRow(*symb, row, filename_string, evo_path, epf_path);

                // Load the HardwareMultisite flag from PatternListRow
                patsetup_ptr->SetHardwareMultisiteFlag(row, pat_list_row->GetHardwareMultisiteFlag());

                // Add Sub-rows
                int num_sub_rows = pat_list_row->GetNumPatternListSubRow();
                for (int sub_row = 0; sub_row < num_sub_rows; sub_row++)
                {
                    PatternListSubRow* pat_list_sub_row = pat_list_row->GetPatternListSubRow(sub_row);
                    patsetup_ptr->SetPatternListSubRow(row, sub_row,
                                                        pat_list_sub_row->GetFile(),
                                                        pat_list_sub_row->GetPath(),
                                                        pat_list_sub_row->GetCachePath());
                }
            }
        }
    }

   // Load the Pattern Bursts
    for (auto itr = PatternBursts.begin(); itr != PatternBursts.end(); ++itr)
    {
        PatternBurst* burst_ptr = *itr;
        if (!burst_ptr)
            continue;
        const char* burstName = burst_ptr->GetPatternBurstName();
        if (strncmp(burstName, "Inherited:", 9) == 0)
        {
            std::string patSetupDotBurst = burstName + strlen("Inherited:");
            std::size_t dotLocation = patSetupDotBurst.find('.');
            if (dotLocation != std::string::npos)
            {
                std::string patSetupName = patSetupDotBurst.substr(0, dotLocation);
                std::string burstName    = patSetupDotBurst.substr(dotLocation + 1);
                patsetup_ptr->AddPatternBurst(burstName.c_str());
            }
        }
        else
        {
            EVA_Expr*   row_expr         = burst_ptr->GetPatternRowExpr();
            const char* row = row_expr ? row_expr->GetString() : NULL;
            EVA_Expr*   stopCount_expr   = burst_ptr->GetStopCountExpr();
            const char* stopCount = stopCount_expr ? stopCount_expr->GetString() : NULL;
            EVA_Expr*   ignoreCount_expr = burst_ptr->GetIgnoreCountExpr();
            const char* ignoreCount = ignoreCount_expr ? ignoreCount_expr->GetString() : NULL;
            patsetup_ptr->AddPatternBurst(burstName, row, stopCount, ignoreCount);
            int num_rows = burst_ptr->GetNumPatternBurstRow();
            for (int row_idx = 0; row_idx < num_rows; row_idx++)
            {
                PatternBurstRow* burst_row_ptr = burst_ptr->GetPatternBurstRow(row_idx);
                if (!burst_row_ptr)
                    continue;
                const char* burstRowName = burst_row_ptr->GetRowName();
                EVA_Expr*   action_expr  = burst_row_ptr->GetActionExpr();
                const char* action       = action_expr ? action_expr->GetString() : NULL;
                //
                // Start, End and Continue are no longer valid. Map them onto Execute
                if (action && (!strcmp(action, "Burst:Start") || !strcmp(action, "Burst:End") || !strcmp(action, "Burst:Continue")))
                    action = "Burst:Execute";

                const char* patternName = burst_row_ptr->GetPattern();
		if (!patternName)
			patternName = "";
                const BaseSymbol* pattern = NULL;
                if (patternName)
                {
                    EVA_ObjectRef patref(patternName);
                    pattern = patref.GetObjAndLoad();
                    if (pattern == NULL)
                        pattern = patref.GetForwardRef();
                }
                EVA_Expr*   startLabelExpr = burst_row_ptr->GetStartLabelExpr();
                const char* startLabel     = startLabelExpr ? startLabelExpr->GetString() : NULL;
                EVA_Expr*   endLabelExpr   = burst_row_ptr->GetEndLabelExpr();
                const char* endLabel       = endLabelExpr ? endLabelExpr->GetString() : NULL;
                patsetup_ptr->SetPatternBurstRow(burstName, row_idx, burstRowName, *pattern, action, startLabel, endLabel);
            }
        }
    }

   // Load the PinModes (PinConfig)
    if (PinModes != NULL)
    {
        EVM_PinModes* PM            = patsetup_ptr->GetPinModesControl();
	EV_Pgid patsetup_pgid = patsetup_ptr->GetPatSetupPgid();
        if (PM != NULL)
        {
            int NumRows = PinModes->GetNumRows();
            for (int row = 0; row < NumRows; row++)
            {
                EVA_PinModesRow* eva_PinModesRow = PinModes->GetPinModesRow(row);
                if (eva_PinModesRow != NULL)
                {
                    EVM_PinModesRow* PMRow = PM->ObtainRow(row);
                    if (PMRow != NULL)
                    {
                        EVA_Expr* Aee = eva_PinModesRow->GetPins();
                        if (Aee != NULL)
                        {
			    // Exception for loading Pins as compared with other members.
			    // Since the SubRows needs to be created in case input is PinGroup, we should
			    // be calling SetCell (...), as Load (...) directly updates the expression.
                            Expr* PMRowPinExpr = (Expr*)(PMRow->GetPinExpr(TRUE));
                            if (PMRowPinExpr != NULL)
                            {
				// Step 1: Load the expression using EVA_Expr::Load (...) method
                                Aee->Load(PMRowPinExpr);
				// Step 2: Get the string out of the expression and call it for SetCell (...)
				// Note: Since GetString() returns the live pointer, we make a copy of it,
				//       and use that copy for SetCell (...).
				char pmrow_str_copy_buffer[1024];
                                const char* pmrow_str = PMRowPinExpr->GetString();
                                if (pmrow_str != NULL)
                                {
                                    strcpy(pmrow_str_copy_buffer, pmrow_str);
                                    PMRow->SetCell(EV_PM_BUSPIN, pmrow_str_copy_buffer);
				    patsetup_pgid += PMRowPinExpr->GetPgid();
				} // if (pmrow_str != NULL)
			    } // if (PMRowPinExpr != NULL)
			} // if (Aee != NULL)

                        eva_PinModesRow->LoadCols(PMRow); // load other columns

                        int eva_num_sub_row = eva_PinModesRow->GetNumSubRows();
                        for (int eva_sub_row_index = 0; eva_sub_row_index < eva_num_sub_row; eva_sub_row_index++)
                        {
                            EVA_PinModesRow* eva_SubPinModesRow = eva_PinModesRow->GetSubPinModesRow(eva_sub_row_index);
                            if (eva_SubPinModesRow != NULL)
                            {
                                EVA_Expr* AeeSubRow = eva_SubPinModesRow->GetPins();
                                if (AeeSubRow != NULL)
                                {
                                    const char* eva_SubPinModesRow_PinName = AeeSubRow->GetString();
                                    if (eva_SubPinModesRow_PinName != NULL)
                                    {
					bool pin_found = false;
					// Find the PMRow SubRow for the current Pin
                                        int pmrow_num_subrows = PMRow->NumSubRows();
                                        for (int pmrow_sub_row_index = 0; ((pmrow_sub_row_index < pmrow_num_subrows) && (pin_found == false)); pmrow_sub_row_index++)
                                        {
                                            EVM_PinModesRow* PMSubRow = PMRow->GetSubRow(pmrow_sub_row_index);
                                            if (PMSubRow != NULL)
                                            {
                                                // Get the pin name of the PMSubRow and compare it with eva_SubPinModesRow
                                                EV_Pgid PMSubRowPgid = PMSubRow->GetPgid();
                                                if (PMSubRowPgid.Valid() && PMSubRowPgid.IsPin())
                                                {
                                                    const char* PMSubRowPgidName = PMSubRowPgid.GetName();
                                                    if (PMSubRowPgidName != NULL)
                                                    {
                                                        if (strcmp(eva_SubPinModesRow_PinName, PMSubRowPgidName) == 0)
                                                        {
							    pin_found = true;
                                                            eva_SubPinModesRow->LoadCols(PMSubRow);
							} // if (strcmp (eva_SubPinModesRow_PinName, PMSubRowPgidName) == 0)
						    } // if (PMSubRowPgidName != NULL)
						} // if (PMSubRowPgid.Valid () && PMSubRowPgid.IsPin ())
					    } // if (PMSubRow != NULL)
					} // for (int pmrow_sub_row_index = 0; ...)
                                        if (pin_found == false)
                                        {
                                            const char* PMName    = GetName();
                                            const char* PMRowName = PMRow->GetPgid().GetName();
                                            if (PMName && PMRowName)
                                            {
                                                EV_AIO_ERR_3("Internal error loading %s: Could not find subrow named %s in PinModesRow %s",
                                                              EV_NS(PMName), EV_NS(eva_SubPinModesRow_PinName), EV_NS(PMRowName));
                                            }
					}
				    } // if (eva_SubPinModesRow_PinName != NULL)
				} // if (AeeSubRow != NULL)
			    } // if (eva_SubPinModesRow != NULL)
			} // for (int eva_sub_row_index = 0; ...)
		    } // if (PMRow != NULL)
		} // if (eva_PinModesRow != NULL)
	    } // for (int row = 0; ...)
            for (int column = (int)EV_PM_FIRST; column < (int)EV_PM_LAST; column++)
                 PM->UpdateAllCellStatus((evPM_pin_modes_col)column);
	} // if (PM != NULL)
   } // if (PinModes != NULL)

   // Load the Clocking - TimeSetRows
   int ts_index = 0;
    for (auto itr = TimeSetRows.begin(); itr != TimeSetRows.end(); ++itr, ++ts_index)
    {
        EVA_TimeSetRow* TSRowPtr = *itr;
        if (TSRowPtr != NULL)
        {
            const char* ts_name = TSRowPtr->GetTimeSetName();
            if (ts_name != NULL)
            {
                patsetup_ptr->SetWaveformRef(ts_index, ts_name);
                for (int clock = 0; clock < Clocking::MaxClock; clock++)
                    patsetup_ptr->SetClockPrimaryPeriod((Clocking::Clock)clock, ts_index,
                                                        TSRowPtr->HasClockPrimaryPeriod((Clocking::Clock)clock));
                patsetup_ptr->SetDisableCompression(ts_index, TSRowPtr->GetDisableCompression());
                int num_wftables = TSRowPtr->GetNumWaveformTables();
                for (int wft_idx = 0; wft_idx < num_wftables; wft_idx++)
                {
                    EVA_ObjectRef* ref = TSRowPtr->GetWaveformTable(wft_idx);
                   if (!ref || !ref->IsValid())
                       continue;

                   ref->SetOperationFlag();
                    BaseSymbol* obj = ref->GetObjAndLoad();
                   if (obj)
                        patsetup_ptr->SetWaveformTable(ts_index, wft_idx, obj->GetName());
                   else
                       EV_AIO_ERR_2("Undefined WaveformTable %s in PatternSetup %s",
                                    ref->GetObjName(), patsetup_ptr->GetFullName());
               }
	   } // if (ts_name != NULL)
       } // if (TSRowPtr != NULL)
   } // for (int ts_index = 0; ...)

   // Load the Clocking - InstrumentRows
   int instr_index = 0;
    for (auto itr = InstrumentRows.begin(); itr != InstrumentRows.end(); ++itr, ++instr_index)
    {
        EVA_ClockingInstrumentRow* InstrRowPtr = *itr;
        if (InstrRowPtr != NULL)
        {
            const char* tag_name = InstrRowPtr->GetTagName();
            if (tag_name != NULL)
            {
                patsetup_ptr->SetInstrumentRowCell(instr_index, EV_IR_TAG, tag_name);
                EVA_Expr* eva_ee = InstrRowPtr->GetPins();
                if (eva_ee != NULL)
                {
                    Expr* obj_ee = patsetup_ptr->ObtainInstrumentRowCellExpr(instr_index, EV_IR_PINS);
                    if (obj_ee != NULL)
                        eva_ee->Load(obj_ee);
	   }
	   eva_ee = InstrRowPtr->GetT0Expression();
                if (eva_ee != NULL)
                {
                    Expr* obj_ee = patsetup_ptr->ObtainInstrumentRowCellExpr(instr_index, EV_IR_T0_USER);
                    if (obj_ee != NULL)
                        eva_ee->Load(obj_ee);
                }
                patsetup_ptr->SetInstrumentRowCell(instr_index, EV_IR_PRIMARY, InstrRowPtr->GetT0PrimaryPeriod());
       }
   }
   }

   // Load the Clocking - SyncTimeSetRows
   int sync_ts_index = 0;
    for (auto itr = SyncTimeSetRows.begin(); itr != SyncTimeSetRows.end(); ++itr, ++sync_ts_index)
    {
        EVA_SyncTimeSetRow* SyncTSRowPtr = *itr;
        if (SyncTSRowPtr != NULL)
        {
            const char* sync_ts_name = SyncTSRowPtr->GetSyncTimeSetName();
            if (sync_ts_name != NULL)
            {
                patsetup_ptr->SetSyncTimeSet(sync_ts_index, sync_ts_name);
                EVA_Expr* eva_UserA0Expr = SyncTSRowPtr->GetUserExpression();
                if (eva_UserA0Expr != NULL)
                {
                    const Expr* UserA0Expr = NULL;
                    patsetup_ptr->GetSyncTimeSetUserExpr(sync_ts_index, UserA0Expr);
                    if (UserA0Expr != NULL)
                    {
                        eva_UserA0Expr->Load((Expr*)UserA0Expr);
		   } // if (UserA0Expr != NULL)
	       } // if (eva_UserA0Expr != NULL)
                patsetup_ptr->SetA0PrimaryPeriod(sync_ts_index, SyncTSRowPtr->HasPrimaryPeriod());
	   } // if (sync_ts_name != NULL)
       } // if (SyncTSRowPtr != NULL)
   } // for (int sync_ts_index = 0; ...)
   // Load the AutoComputeBasePeriod selection (if found)
    if (AutoBasePeriod == true)
    {
        patsetup_ptr->SetAutoComputeBasePeriod(true);
   }
   // Load the DisplayModePeriod
    patsetup_ptr->SetClockingDisplayMode(DisplayModePeriod);

    EV_Clocking* ClockingPtr = patsetup_ptr->GetClockingControl();
   // By period adder is the default mode (when neither AutoBasePeriod nor PrimaryPeriod defined)
   EVs_BasePeriodModes FinalBasePeriodMode = EVs_PeriodAddrMode;
   // if AutoBasePeriod is defined, take that as the mode
    if (AutoBasePeriod == TRUE)
    {
       FinalBasePeriodMode = EVs_AutoConfigMode;
   }
   // else if any primary period is defined, take that as the mode
    else if ((ClockingPtr != NULL) && (ClockingPtr->HasAnyPrimaryPeriodDefined() == true))
    {
        FinalBasePeriodMode = EVs_PrimaryPerMode;
    }
    if (ClockingPtr != NULL)
    {
        // Force the resolve of various period expressions
        ClockingPtr->ResolvePeriodExprs();
        // Force the base period mode
        ClockingPtr->ConfigActualBase(FinalBasePeriodMode, TRUE);
    }
    TR_DEBUG0(EV_OBJLOAD, BIT_26, FALSE, "EXIT  EVA_PatSetup::Load()");
   return TRUE;
} // EVA_PatSetup::Load */


//------------------------------------------------------------------------------
void EVA_PinModesRow::LoadCols(EVM_PinModesRow* pmRow)
{
    EVA_Expr* Aee = GetMux();
    if (Aee != NULL)
    {
        Aee->Load((Expr*)(pmRow->GetMuxExpr(TRUE)));
    }
    Aee = GetDiff();
    if (Aee != NULL)
    {
        Aee->Load((Expr*)(pmRow->GetDiffExpr(TRUE)));
    }
    Aee = GetDrive();
    if (Aee != NULL)
    {
        Aee->Load((Expr*)(pmRow->GetDriveExpr(TRUE)));
    }
    Aee = GetCompare();
    if (Aee != NULL)
    {
        Aee->Load((Expr*)(pmRow->GetCompareExpr(TRUE)));
    }
    Aee = GetTermination();
    if (Aee != NULL)
    {
        Aee->Load((Expr*)(pmRow->GetTerminationExpr(TRUE)));
    }
    Aee = GetClockSource();
    if (Aee != NULL)
    {
        Aee->Load((Expr*)(pmRow->GetClockSourceExpr(TRUE)));
    }
    Aee = GetSourceSyncClockPin();
    if (Aee != NULL)
    {
        Aee->Load((Expr*)(pmRow->GetSourceSyncClkPinExpr(TRUE)));
   }

   int numModes = GetNumInstrModes();
    for (int idx = 0; idx < numModes; ++idx)
    {
        EVA_Expr* aExpr = InstrModes[idx];
        if (aExpr && aExpr->GetString())
        {
         bool changed = false;
         std::string str(aExpr->GetString());
            if (str.size() > 0)
            {
		// This logic is here to fix an issue previous to U5.1.B1. This can be
		// removed by U5.1.0.
                if (str == "'GX1:PowerMode:HighSpeed'")
                {
                 str = "'GX1:PWRMODE:HISPEED'";
                 changed = true;
             }
                else if (str == "'GX1:PowerMode:HighVoltage'")
                {
                 str = "'GX1:PWRMODE:HIVOLTAGE'";
                 changed = true;
             }
         }
            Expr* expr = pmRow->FindInstrModeExpr(str.c_str());
            if (expr)
            {
             aExpr->Load(expr);
             if (changed)
                 expr->Change(str.c_str());
         }
      }
   }
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void EV_PatternList::
    Save(FILE* file, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    TR_DEBUG0(EV_OBJLOAD, BIT_26, FALSE, "ENTER EV_PatternList::Save()");

    int         num_rows          = GetNumRows();
    const char* defaultSourcePath = GetParent()->GetDefaultSourcePath();
    const char* defaultBinaryPath = GetParent()->GetDefaultBinaryPath();
    if (num_rows > 0 || defaultSourcePath || defaultBinaryPath)
    {
        EVResource KeyWord(EV_KEYWORD);

        fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_PATTERN_LIST)));

        if (defaultSourcePath)
            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_DEFAULT_SOURCE_PATH)),
                    EV_NS(defaultSourcePath));

        if (defaultBinaryPath)
            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_DEFAULT_BINARY_PATH)),
                    EV_NS(defaultBinaryPath));

        for (int row_idx = 0; row_idx < num_rows; row_idx++)
        {
            const EV_PatternListRow* row = GetPatternListRow(row_idx);
            if (row->IsInherited())
            {
                fprintf(file, "%s%s %s.%s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_Inherit)),
                         EV_NS(row->GetInheritedParent()), EV_NS(row->m_parentPattern.dref()));
            }
            else
            {
                const BaseSymbol* object                   = row->Get();
                bool hwms_flag = row->GetHardwareMultisiteFlag();
                const char* pattern_file_name = NULL;
                const char* pattern_source_path = NULL;
                const char* pattern_binary_path = NULL;
                const Expr*       pattern_file_name_expr   = row->GetPatternFileNameExpr(pattern_file_name);
                const Expr*       pattern_source_path_expr = row->GetPatternSourcePathExpr(pattern_source_path);
                const Expr*       pattern_binary_path_expr = row->GetPatternBinaryPathExpr(pattern_binary_path);
                const char*       name                     = (object) ? object->GetName() : NULL;
                if (!name)
                    continue;

                fprintf(file, "%s%s %s", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_ROW)), EV_NS(name));

                if (hwms_flag == false && pattern_file_name == NULL && pattern_source_path == NULL && pattern_binary_path == NULL && pattern_file_name_expr == NULL && pattern_source_path_expr == NULL && pattern_binary_path_expr == NULL)
                {
                    fprintf(file, ";\n");
                }
                else
                {
                    fprintf(file, " {\n");
                    if (hwms_flag)
                        fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_EV_PERSITE)), MAKE_BOOL_STR(true));
                    if (pattern_file_name || (pattern_file_name_expr && (pattern_file_name_expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
                    {
                        fprintf(file, "%s%s = ", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_FILE)));
                        if (pattern_file_name_expr == NULL)
                            fprintf(file, "\"%s\";\n", pattern_file_name);
                        else
                            pattern_file_name_expr->Save(file);
                    }
                    if (pattern_source_path || (pattern_source_path_expr && (pattern_source_path_expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
                    {
                        fprintf(file, "%s%s = ", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_PATH)));
                        if (pattern_source_path_expr == NULL)
                            fprintf(file, "\"%s\";\n", pattern_source_path);
                        else
                            pattern_source_path_expr->Save(file);
                    }
                    if (pattern_binary_path || (pattern_binary_path_expr && (pattern_binary_path_expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE)))
                    {
                        fprintf(file, "%s%s = ", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_CACHEPATH)));
                        if (pattern_binary_path_expr == NULL)
                            fprintf(file, "\"%s\";\n", pattern_binary_path);
                        else
                            pattern_binary_path_expr->Save(file);
                    }
                    // save sub rows
                    int num_sub_rows = row->GetNumSubRows();
                    for (int sub_row_idx = 0; sub_row_idx < num_sub_rows; sub_row_idx++)
                    {
                        const char* sub_row_fileName  = row->GetPatternFileName(sub_row_idx);
                        const char* sub_row_path      = row->GetPatternSourcePath(sub_row_idx, false);
                        const char* sub_row_cachepath = row->GetPatternBinaryPath(sub_row_idx, false);
                        if ((sub_row_fileName == NULL) &&  (sub_row_path == NULL) && (sub_row_cachepath == NULL))
                            continue;
                        fprintf(file, "%s%s {\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_SUB_ROW)));
                        if (sub_row_fileName)
                        {
                            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 3)), EV_NS(MAKE_KEYWORD(EVA_FILE)), EV_NS(sub_row_fileName));
                        }
                        if (sub_row_path)
                        {
                            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 3)), EV_NS(MAKE_KEYWORD(EVA_PATH)), EV_NS(sub_row_path));
                        }
                        if (sub_row_cachepath)
                        {
                            fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 3)), EV_NS(MAKE_KEYWORD(EVA_CACHEPATH)), EV_NS(sub_row_cachepath));
                        }
                        fprintf(file, "%s}\n", EV_NS(Indent(indent + 2)));
                    }
                    fprintf(file, "%s}\n", EV_NS(Indent(indent + 1)));
                }
            }
        }
        fprintf(file, "%s}\n", EV_NS(Indent(indent)));
    }
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

void EV_Clocking::
    Save(FILE* file, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
    TR_DEBUG0(EV_OBJLOAD, BIT_26, FALSE, "ENTER EV_Clocking::Save ()");

    EVResource KeyWord(EV_KEYWORD);
    bool clocking_started = false;
    // Save the AutoBasePeriod
    if (AutoComputeBasePeriod == true)
    {
        if (clocking_started == false)
        {
            fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_CLOCKING)));
            clocking_started = true;
        }
        fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_AUTO_BASE_PERIOD)), MAKE_BOOL_STR(true));
    }
    // Save the DisplayModePeriod
    if (DisplayModePeriod == true)
    {
        if (clocking_started == false)
        {
            fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_CLOCKING)));
            clocking_started = true;
        }
        fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_DISPLAY_PERIOD)), MAKE_BOOL_STR(true));
    }

    // Save the waveform table rows
    int num_wftrefs = GetNumWaveformRefs();
    for (int wftref_idx = 0; wftref_idx < num_wftrefs; wftref_idx++)
    {
        const EV_TimeSetData* TSDataPtr = GetTimeSetData(wftref_idx);
        if (TSDataPtr != NULL)
        {
            if (clocking_started == false)
            {
                fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_CLOCKING)));
                clocking_started = true;
            }

            // check if null or blank name
            const char* wref = GetWaveformRef(wftref_idx);
            if (!wref || !*wref || strspn(wref, " ") == strlen(wref))
                continue;

            fprintf(file, "%s%s %s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_ROW)), wref);
            bool firstPrimaryPeriod = true;
            for (int clock = 0; clock < Clocking::MaxClock; clock++)
            {
                if (TSDataPtr->GetClockPrimaryPeriod((Clocking::Clock)clock))
                {
                    if (firstPrimaryPeriod)
                    {
                        fprintf(file, "%s%s", EV_NS(Indent(indent + 2)),
                                 EV_NS(MAKE_KEYWORD(EVA_PRIMARY_PERIOD)));
                        firstPrimaryPeriod = false;
                    }
                    int keyword = EVA_TS_T0;
                    switch (clock)
                    {
                    case Clocking::T0: keyword = EVA_TS_T0; break;
                    case Clocking::C0: keyword = EVA_TS_C0; break;
                    case Clocking::C1: keyword = UNA_TS_C1; break;
                    case Clocking::C2: keyword = UNA_TS_C2; break;
                    case Clocking::C3: keyword = UNA_TS_C3; break;
                    }
                    fprintf(file, " %s", EV_NS(MAKE_KEYWORD(keyword)));
                }
            }
            if (firstPrimaryPeriod == false)
                fprintf(file, ";\n");
            bool disable_comp = TSDataPtr->GetDisableCompression();
            if (disable_comp)
                fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_DISABLE_COMPRESSION)), MAKE_BOOL_STR(disable_comp));
            // print comma separated list of waveform tables
            bool hasWFTable = false;
            int  num_wftables = GetNumWaveformTables(wftref_idx);
            for (int wftable_idx = 0; wftable_idx < num_wftables; wftable_idx++)
            {
                const char* wftbl = GetWaveformTable(wftref_idx, wftable_idx);
                if (!wftbl || !*wftbl)
                    continue;

                if (!hasWFTable)
                {
                    fprintf(file, "%s%s", EV_NS(Indent(indent + 2)), wftbl);
                    hasWFTable = true;
                }
                else
                    fprintf(file, ", %s", wftbl);
            }
            if (hasWFTable)
                fprintf(file, ";\n");

            fprintf(file, "%s}\n", EV_NS(Indent(indent + 1)));
	}
    }

    // Save the Instrument rows
    int num_instr_rows = GetNumInstrumentRows();
    for (int instr_index = 0; instr_index < num_instr_rows; instr_index++)
    {
        const EV_InstrumentRowData* InstRowDataPtr = GetInstrumentRowData(instr_index);
        if (InstRowDataPtr != NULL)
        {
            if (clocking_started == false)
            {
                fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_CLOCKING)));
                clocking_started = true;
            }
            fprintf(file, "%s%s %s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_EV_INSTR_ROW)), InstRowDataPtr->GetCell(EV_IR_TAG));
            const Expr* ee = InstRowDataPtr->GetCellExpr(EV_IR_PINS);
            if ((ee != NULL) && (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
            {
                fprintf(file, "%s%s = ", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_PINS_USED)));
                ee->Save(file);
            }
            ee = InstRowDataPtr->GetCellExpr(EV_IR_T0_USER);
            if ((ee != NULL) && /* (ee->GetValue() != TR_NO_FLOAT) && */ (ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE) != TRUE))
            {
                fprintf(file, "%s%s = ", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_TS_T0)));
                ee->Save(file);
            }
            if (InstRowDataPtr->GetCellBool(EV_IR_PRIMARY) == true)
            {
                fprintf(file, "%s%s %s;\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_PRIMARY_PERIOD)), EV_NS(MAKE_KEYWORD(EVA_TS_T0)));
            }
            fprintf(file, "%s}\n", EV_NS(Indent(indent + 1)));
        }
    }

    // Save the SyncTimeSet rows
    int num_sync_timesets = NumSyncTimeSets();
    for (int sync_ts_index = 0; sync_ts_index < num_sync_timesets; sync_ts_index++)
    {
        const EV_SyncTimeSetData* SyncTSDataPtr = GetSyncTimeSetData(sync_ts_index);
        if (SyncTSDataPtr != NULL)
        {
            const char* sync_ts_name = SyncTSDataPtr->GetSyncTimeSetName();
            if (sync_ts_name != NULL)
            {
                if (clocking_started == false)
                {
                    fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_CLOCKING)));
                    clocking_started = true;
                }
                fprintf(file, "%s%s %s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_EV_SYNC_ROW)), sync_ts_name);
                Expr* a0_user_ee = SyncTSDataPtr->GetA0UserExpr();
                if (a0_user_ee != NULL)
                {
                    fprintf(file, "%s%s = ", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_SYNC_TS_A0)));
                    a0_user_ee->Save(file, (indent + 2));
                }
                if (SyncTSDataPtr->GetA0PrimaryPeriod() == true)
                {
                    fprintf(file, "%s%s %s;\n", EV_NS(Indent(indent + 2)), EV_NS(MAKE_KEYWORD(EVA_PRIMARY_PERIOD)), EV_NS(MAKE_KEYWORD(EVA_SYNC_TS_A0)));
                }
                fprintf(file, "%s}\n", EV_NS(Indent(indent + 1)));
            }
        }
    }
    if (clocking_started == true)
    {
        fprintf(file, "%s}\n", EV_NS(Indent(indent)));
    }
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------

void EVO_PatSetup::
    Save__vtl(FILE* file, int indent)
{

   if ((file == NULL) && (Status_NeedSave() == FALSE))
      return;

    EVResource KeyWord(EV_KEYWORD);

    fprintf(file, "%s %s {\n", EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS(GetName()));

   const char* comment = BaseSymbol::GetComment();
    if (comment && comment[0])
    {
        CodedString buf;
        fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)),
               EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
   }
    if (GetUserPrivacy() != BaseSymbol::Privacy::Inherit)
        fprintf (file, "%s%s = %s;\n", EV_NS(Indent (indent + 1)), EV_NS(MAKE_KEYWORD (UNA_PRIVACY)), BaseSymbol::to_string(GetUserPrivacy()).c_str());

   // Save the context
    const char* name = GetName(); // the patsetup name
   // if we have a namespace save the namespace entry
   // Syntax: __Namespace = "<NamespaceName>;
   if (!m_namespace.IsNull() && strlen(m_namespace.GetStringSafe()))
        fprintf(file, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(UNA_NAMESPACE)), EV_NS(m_namespace.dref()));

    PatternList.Save(file, indent + 1);

    // Save pattern bursts
    if (PatternBursts.LargestDefined() >= 0)
    {
        fprintf(file, "%s%s {\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(UNA_PATTERNBURST_LIST)));
        for (int ii = 0; ii < PatternBursts.LargestDefined() + 1; ii++)
            PatternBursts[ii].dref()->Save(file, indent + 2);
        fprintf(file, "%s}\n", EV_NS(Indent(indent + 1)));
    }

   // Save the PinModes (PinConfig) object
    PinModes.Save(file, indent + 1);
   // Save the Clocking object
    Clocking.Save(file, indent + 1);

    fprintf(file, "}\n");
}
#endif
