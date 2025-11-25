/**
 * PatternSetup.cpp
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#include <sstream>
#include <string>
#include <algorithm>
#include "PatternSetup.h"
#include "UTL_OA_PatternSetup.h"
#include "TIPattern.hxx"
#include "PatSetup.hxx"
#include "SetupEnumsSupport.h"


namespace LTXC
{
    namespace ObjectAccess
    {
        template<>
        ServantPointerType Helper<PATTERN_SETUP_OBJECT>::CreateServant(BaseSymbol * ptr)
        {
            return std::make_shared<PatternSetupServantImpl>(ptr);
        }

        template<>
        BaseSymbol* Helper<PATTERN_SETUP_OBJECT>::CreateObject(std::string const & name)
        {
            return new(BASE_SHMINFO) EVO_PatSetup(name.c_str());
        }

        PatternSetupServantImpl::PatternSetupServantImpl(BaseSymbol * ptr) : ObjectServantImpl(ptr)
        {

        }

        namespace
        {
#if 0 // TBD
            PS_CELL_STATUS ConvertType(evPS_CellStatus type)
            {
                switch (type)
                {
                    case EV_PS_CELL_VIRGIN:
                        return PS_CELL_VIRGIN;
                    case EV_PS_CELL_USER_DEFINED:
                        return PS_CELL_USER_DEFINED;
                    case EV_PS_CELL_NONHOMOGENEOUS:
                        return PS_CELL_NONHOMOGENEOUS;
                    case EV_PS_CELL_NONEDITABLE:
                        return PS_CELL_NONEDITABLE;
                    case EV_PS_CELL_ERROR:
                        return PS_CELL_ERROR;
                    case EV_PS_CELL_MATCH:
                        return PS_CELL_MATCH;

                    default: break;
                }

                // throw std::runtime_error("Unknown evPS_CellStatus value");
                return PS_CELL_NO_STATUS;
            }
#endif
            evPM_pin_modes_col ConvertType(PMODE_COL_TYPE type)
            {
                switch (type)
                {
                    case PS_PM_HASH_NAME:
                        return EV_PM_HASH_NAME;
                    case PS_PM_BUSPIN:
                        return EV_PM_BUSPIN;
                    case PS_PM_DRIVE:
                        return EV_PM_DRIVE;
                    case PS_PM_COMPARE:
                        return EV_PM_COMPARE;
                    case PS_PM_TERMINATION:
                        return EV_PM_TERMINATION;
                    case PS_PM_MUX:
                        return EV_PM_MUX;
                    case PS_PM_DIFF:
                        return EV_PM_DIFF;
                    case PS_PM_CLK_SOURCE:
                        return EV_PM_CLK_SOURCE;
                    case PS_PM_SS_CLK_PIN:
                        return EV_PM_SS_CLK_PIN;
                    case PS_PM_INSTR_MODE:
                        return EV_PM_INSTR_MODE;
                    case PS_PM_DEFAULT_DRV_FORMAT:
                        return EV_PM_DEFAULT_DRV_FORMAT;
                    case PS_PM_DEFAULT_CMP_FORMAT:
                        return EV_PM_DEFAULT_CMP_FORMAT;
                    case PS_PM_IOTYPE:
                        return EV_PM_IOTYPE;

                    default: break;
                }

                throw std::runtime_error("Unknown PMODE_COL_TYPE value");
            }

            PS_BURST_ACTION ConvertBurstActionType(UTL::BURST_ACTION burstAction)
            {
                switch(burstAction)
                {
                    case UTL::ACTION_NOACTION:
                        return PS_ACTION_NOACTION;
                    case UTL::ACTION_ENTER:
                        return PS_ACTION_ENTER;
                    case UTL::ACTION_EXIT:
                        return PS_ACTION_EXIT;
                    case UTL::ACTION_ENTER_EXIT:
                        return PS_ACTION_ENTER_EXIT;
                    case UTL::ACTION_CONTINUE:
                        return PS_ACTION_CONTINUE;
                    case UTL::ACTION_REFERENCE:
                        return PS_ACTION_REFERENCE;
                    case UTL::ACTION_ERROR:
                        return PS_ACTION_ERROR;

                    default: break;
                }

                throw std::runtime_error("Unknown BURST_ACTION value");
            }

            /// Checks to see if the input string is one of the non-qualified (e.g. doesn't need the prefix)
            /// strings. Returns true if it is, otherwise, it returns false.
            bool IsStandardPinModesString(evPM_pin_modes_col col, const std::string &str)
            {
                if (!str.empty())
                {
                    const int size = EVM_PinModes::GetNumTokens(col);
                    for(int i = 0; i < size; ++i)
                    {
                        const char *token = NULL;
                        if (col == EV_PM_IOTYPE)
                        {
                            token = EVM_PinModes::GetIOTypeStringToDisplay(i);
                        }
                        else
                        {
                            token = EVM_PinModes::GetTokenString(col, i);
                        }

                        if (token && strcmp(token, str.c_str()) == 0)
                        {
                            return true;
                        }
                    }
                }

                return false;
            }

            /// converts the entry string into a complete exprssion string acceptable for
            /// the pin modes
            std::string ConvertPinModesEntry(evPM_pin_modes_col col, const std::string &str)
            {
                std::string fullString;

                if (!str.empty())
                {
                    const char *prefix = EVM_PinModes::GetPrefixTokenString(col);
                    // if this is a standard entry, then prefix it with the appropriate
                    // expression type
                    if (prefix != NULL && strncmp(prefix, str.c_str(), strlen(prefix)) != 0
                        && IsStandardPinModesString(col, str))
                    {
                        fullString = std::string(prefix) + ":" + str;
                    }
                    else
                    {
                        // otherwise, this is a pin or an expression
                        fullString = str;
                    }
                }

                return fullString;
            }

            PinModesRow GetPinModesRow(EVO_PatSetup *ptr, GetDataContext const & context,
                                       int main_row, int sub_row = -1)
            {
                PinModesRow ret = PinModesRow();
                // Temp.
                // We should have: const Expr * EVO_PatSetup::GetPinModesRowCell(int row_index, int sub_row_index, evPM_pin_modes_col column)
                EVM_PinModes *ptrPinModes = ptr->GetPinModesControl();
                if (ptrPinModes == NULL)
                {
                    return ret;
                }
                EVM_PinModesRow *ptrPinModesRow = ptrPinModes->GetRow(main_row, sub_row);
                if (ptrPinModesRow == NULL)
                {
                    return ret;
                }

                ret.MainRowIndx = main_row;
                ret.SubRowIndx = sub_row;

                evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;

                ret.Cells.push_back(PinModesCell());
                ret.Cells[PS_PM_HASH_NAME].CellExpr.Expr = ret.Cells[PS_PM_HASH_NAME].CellExpr.Range = ptr->GetPinModesRowCellChar( main_row, sub_row, EV_PM_HASH_NAME )?:"";
                ret.Cells[PS_PM_HASH_NAME].CellStatus = PS_CELL_NONEDITABLE;
                

                ret.Cells.push_back(PinModesCell());
                const Expr *cellExpr = ptrPinModesRow->GetCellExpr(EV_PM_BUSPIN);
                ret.Cells[PS_PM_BUSPIN].CellExpr = GetExpressionValues(cellExpr, context);
                ptr->GetPinModesRowCellChar(main_row, sub_row, EV_PM_BUSPIN, &cellStatus);
                ret.Cells[PS_PM_BUSPIN].CellStatus = cellStatus;

                evPM_pin_modes_col evColType = EV_PM_LAST;

                for (int col = PS_PM_DRIVE; col <= EV_PM_CLK_SOURCE; ++col)
                {
                    ret.Cells.push_back(PinModesCell());
                    evColType = ConvertType(PMODE_COL_TYPE(col));
                    cellExpr = ptrPinModesRow->GetCellExpr(evColType);
                    ret.Cells[col].CellExpr = GetExpressionValues(cellExpr, context);
                    const char* str = ptr->GetPinModesRowCellCharWithoutPrefix(main_row, sub_row, evColType, &cellStatus);
                    if(str)
                    {
                        ret.Cells[col].CellExpr.Range = str;
                    }
                    ret.Cells[col].CellStatus = cellStatus;
                }

                // PS_PM_SS_CLK_PIN
                ret.Cells.push_back(PinModesCell());
                cellExpr = ptrPinModesRow->GetCellExpr(EV_PM_SS_CLK_PIN);
                ret.Cells[PS_PM_SS_CLK_PIN].CellExpr = GetExpressionValues(cellExpr, context);
                if(ptr->GetPinModesRowCellChar(main_row, sub_row, EV_PM_SS_CLK_PIN, &cellStatus) == NULL)
                {
                    ret.Cells[PS_PM_SS_CLK_PIN].CellExpr.Range = "";
                }
                ret.Cells[PS_PM_SS_CLK_PIN].CellStatus = cellStatus;

                // PS_PM_INSTR_MODE
                ret.Cells.push_back(PinModesCell());
                ret.Cells[PS_PM_INSTR_MODE].CellExpr.Expr = ptr->GetPinModesRowCell(main_row, sub_row, EV_PM_INSTR_MODE, ev_ShowExpr)?:"";
                ret.Cells[PS_PM_INSTR_MODE].CellExpr.Range = ptr->GetPinModesRowCellCharWithoutPrefix(main_row, sub_row, EV_PM_INSTR_MODE, &cellStatus)?:"";
                ret.Cells[PS_PM_INSTR_MODE].CellStatus = cellStatus;

                for (int col = PS_PM_DEFAULT_DRV_FORMAT; col <= PS_PM_IOTYPE; ++col)
                {
                    ret.Cells.push_back(PinModesCell());
                    evColType = ConvertType(PMODE_COL_TYPE(col));
                    ret.Cells[col].CellExpr.Expr = ret.Cells[col].CellExpr.Range = ptr->GetPinModesRowCellCharWithoutPrefix(main_row, sub_row, evColType, &cellStatus)?:"";
                    ret.Cells[col].CellStatus = cellStatus;
                }

                // InstrModes data
                PMStrArray modes;
                if (ptr->GetPinModesInstrModes(main_row, sub_row, modes))
                {
                    int modesSize = modes.size();
                    for (int index = 0; index < modesSize; index++)
                    {
                        PinModesInstrModes intrModes = PinModesInstrModes();

                        if (UTL_InstrumentMode::ParseFullStr(modes[index], intrModes.Instrument, intrModes.Field, intrModes.Value))
                        {
                            PMStrArray options;
                            if(ptr->GetPinModesInstrModeValOptions(index, options))
                            {
                                int optionsSize = options.size();
                                for (int i = 0; i < optionsSize; i++)
                                {
                                    if (options[i] && *options[i])
                                    {
                                        intrModes.InstrModesValOptions.push_back(options[i]);
                                    }
                                }
                            }
                            ret.InstrModes.push_back(intrModes);
                        }
                    }
                }

                return ret;
            }

            // AllPinModesData
            AllPinModesData GetPinModesData(EVO_PatSetup *ptr, GetDataContext const & context)
            {
                AllPinModesData ret = AllPinModesData();

                auto mainRowCount = ptr->GetNumPinModesRows();
                for(decltype(mainRowCount) it = 0; it < mainRowCount; ++it)
                {
                    // 1. insert MainRow
                    ret.Rows.push_back(GetPinModesRow(ptr, context, it));

                    // 2. insert SubRows
                    auto subRowCount = ptr->GetNumPinModesSubRows(it);
                    for(decltype(subRowCount) sub_it = 0; sub_it < subRowCount; ++sub_it)
                    {
                        ret.Rows.push_back(GetPinModesRow(ptr, context, it, sub_it));
                    }
                }

                return ret;
            }

            WaveformRefRowData GetWaveformRefRowData(EVO_PatSetup *ptr, GetDataContext const & context, int row, int & MaxWFTables)
            {
                WaveformRefRowData ret = WaveformRefRowData();
                ret.WaveformRef = ptr->GetWaveformRef(row)?:"";
                
                ret.Rows.reserve(Clocking::MaxClock);
                for (int clk = Clocking::Clock(Clocking::T0); clk < Clocking::Clock(Clocking::MaxClock); clk++)
                {
                    ret.Rows.push_back(WfRefSubRowData());

                    ret.Rows.at(clk).Primary = ptr->GetClockPrimaryPeriod((Clocking::Clock)clk, row);

                    bool period = ptr->GetClockingDisplayMode(); // Frequency (false) or Period (true).

                    const Expr *cellExpr = ptr->GetWaveformRefExpr(row, (Clocking::Clock)clk, EV_TS_USER, !period);
                    ret.Rows.at(clk).UserValue = GetExpressionValues(cellExpr, context);

                    cellExpr = ptr->GetWaveformRefExpr(row, (Clocking::Clock)clk, EV_TS_ACTUAL, !period);
                    ret.Rows.at(clk).Actual = GetExpressionValues(cellExpr, context);

                    cellExpr = ptr->GetWaveformRefExpr(row, (Clocking::Clock)clk, EV_TS_ERROR, !period);
                    ret.Rows.at(clk).Error = GetExpressionValues(cellExpr, context);

                    ret.Rows.at(clk).WaveformTableName = ptr->GetWaveformTableByClock(row, (Clocking::Clock)clk)?:"";
                }

                auto numWfTables = ptr->GetNumWaveformTables(row);
                if (numWfTables != -1)
                {
                    ret.WFRefTables.reserve(numWfTables);
                    for(decltype(numWfTables) it = 0; it < numWfTables; ++it)
                    {
                        ret.WFRefTables.push_back(ptr->GetWaveformTable(row, it)?:"");
                    }

                    if (MaxWFTables < numWfTables)
                    {
                        MaxWFTables = numWfTables;
                    }
                }

                return ret;
            }

            // AllWaveformRefData
            AllWaveformRefData GetWaveformRefData(EVO_PatSetup *ptr, GetDataContext const & context)
            {
                AllWaveformRefData ret = AllWaveformRefData();

                ret.MaxWFTables = 0;

                auto count = ptr->GetNumWaveformRefs();
                ret.Rows.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    ret.Rows.push_back(GetWaveformRefRowData(ptr, context, it, ret.MaxWFTables));
                }

                return ret;
            }

            InstrumentPinsRow GetInstrumentRow(EVO_PatSetup *ptr, GetDataContext const & context, int row)
            {
                InstrumentPinsRow ret = InstrumentPinsRow();

                const Expr *cellExpr = ptr->GetInstrumentRowCellExpr(row, EV_IR_PINS);
                ret.Pins = GetExpressionValues(cellExpr, context);

                ret.Primary = ptr->GetInstrumentRowCellBool(row, EV_IR_PRIMARY);

                cellExpr = ptr->GetInstrumentRowCellExpr(row, EV_IR_T0_USER);
                ret.UserValue = GetExpressionValues(cellExpr, context);

                cellExpr = ptr->GetInstrumentRowCellExpr(row, EV_IR_T0_ACTUAL);
                ret.Actual = GetExpressionValues(cellExpr, context);

                cellExpr = ptr->GetInstrumentRowCellExpr(row, EV_IR_T0_ERROR);
                ret.Error = GetExpressionValues(cellExpr, context);

                return ret;
            }

            // AllInstrumentPinsData
            AllInstrumentPinsData GetInstrumentPinsData(EVO_PatSetup *ptr, GetDataContext const & context)
            {
                AllInstrumentPinsData ret = AllInstrumentPinsData();
                auto count = ptr->GetNumInstrumentRows ();
                ret.Rows.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    ret.Rows.push_back(GetInstrumentRow(ptr, context, it));
                }

                return ret;
            }

            SyncNameRow GetSyncNameRow(EVO_PatSetup *ptr, GetDataContext const & context, int row)
            {
                SyncNameRow ret = SyncNameRow();

                ret.SyncName = ptr->GetSyncTimeSetName(row)?:"";
                ret.Primary = ptr->GetA0PrimaryPeriod(row);

                bool period = ptr->GetClockingDisplayMode(); // Frequency (false) or Period (true).

                const Expr *cellExpr = ptr->GetSyncTimeSetExpr(row, EV_TS_USER, !period);
                ret.UserValue = GetExpressionValues(cellExpr, context);

                cellExpr = ptr->GetSyncTimeSetExpr(row, EV_TS_ACTUAL, !period);
                ret.Actual = GetExpressionValues(cellExpr, context);

                cellExpr = ptr->GetSyncTimeSetExpr(row, EV_TS_ERROR, !period);
                ret.Error = GetExpressionValues(cellExpr, context);

                return ret;
            }

            AllSyncNameData GetSyncNameData(EVO_PatSetup *ptr, GetDataContext const & context)
            {
                AllSyncNameData ret = AllSyncNameData();
                auto count = ptr->GetNumSyncTimeSets();
                ret.Rows.reserve(count);
                for(decltype(count) it = 0; it < count; ++it)
                {
                    ret.Rows.push_back(GetSyncNameRow(ptr, context, it));
                }

                return ret;
            }

            // AllTimingData
            AllTimingData GetTimingData(EVO_PatSetup *ptr, GetDataContext const & context)
            {
                AllTimingData ret = AllTimingData();

                ret.AutoComputeBase = ptr->GetAutoComputeBasePeriod();
                ret.Period = ptr->GetClockingDisplayMode();

                ret.WFRefData = GetWaveformRefData(ptr, context);
                ret.InstrPinsData = GetInstrumentPinsData(ptr, context);
                ret.SyncNameData = GetSyncNameData(ptr, context);

                return ret;
            }

            //Pattern LebelsList
            std::vector<std::string> GetPatternLebelsList(const char * patName)
            {
                std::vector<std::string> lebelsList;

                EVO_TIPattern *patPtr = ( EVO_TIPattern*)TR_FindSymbol(patName, EV_TI_PATTERN);
                if (patPtr)
                {
                    int lebelsCount = patPtr->GetNumLabels();
                    if(lebelsCount > 0)
                    {
                        lebelsList.reserve(lebelsCount);
                        string strLebel;
                        for(int entry = 0; entry < lebelsCount; entry++)
                        {
                            const char* labelName = NULL;
                            int startAddr, startCount, endAddr, endCount, lStatus;

                            patPtr->GetLabelInfo(entry, labelName, startAddr, startCount, endAddr, endCount, lStatus);

                            string strName = patPtr->GetName() ? : "";
                            string strLabelName = labelName ? : "";
                            if (!strName.empty() && !strLabelName.empty())
                            {
                                strLebel =  strName + "." +strLabelName;
                                lebelsList.push_back(strLebel);
                            }
                        }
                    }
                }

                std::sort(lebelsList.begin(), lebelsList.end());

                return lebelsList;
            }
            //AllLebelsList
            std::vector<std::string> GetLebelsList(EVO_PatSetup *ptr, int bursIndx, int rowIndx)
            {
                std::vector<std::string> lebelsList;

                const char * patName = ptr->GetPatternBurstRowPatternName(bursIndx, rowIndx);
                if(patName)
                {
                    return GetPatternLebelsList(patName);
                }
                else
                {
                    int  numPatterns = ptr->GetNumPatternListRows();
                    for(int patIndx = 0; patIndx < numPatterns; patIndx++)
                    {
                        const char * patName = ptr->GetPatternListRowObjectName(patIndx);
                        if(patName)
                        {
                            std::vector<std::string> patLebelsList = GetPatternLebelsList(patName);
                            lebelsList.insert(lebelsList.end(), patLebelsList.begin(), patLebelsList.end());
                        }
                    }
                }

                std::sort(lebelsList.begin(), lebelsList.end());

                return lebelsList;
            }

            //PatternsList
            std::vector<std::string> GetPatternsList(EVO_PatSetup *ptr)
            {
                std::vector<std::string> patternsList;
                int  numPatterns = ptr->GetNumPatternListRows();

                if(numPatterns > 0)
                {
                    patternsList.reserve(numPatterns);
                    int counter = 0;

                    for(int patIndx = 0; patIndx < numPatterns; patIndx++)
                    {
                        std::string patName = ptr->GetPatternListRowObjectName(patIndx) ? : "";
                        if(!patName.empty())
                        {
                            patternsList.push_back(patName);
                            counter++;
                        }
                    }

                    // remove excess entries
                    for (int exIndx = counter; exIndx < numPatterns; exIndx++)
                    {
                        patternsList.pop_back();
                    }
                }

                std::sort(patternsList.begin(), patternsList.end());

                return patternsList;
            }

            //Burst Data Row
            BurstDataRow GetBurstDataRow(EVO_PatSetup *ptr, GetDataContext const & context, int bursIndx, int rowIndx)
            {
                BurstDataRow data = BurstDataRow();

                UTL_PatBurstRowFlags CellStatus = (UTL_PatBurstRowFlags) ptr->GetPatternBurstRowStatusFlags(bursIndx, rowIndx);

                //Status Message
                data.StatusMessage = ptr->GetPatternBurstRowStatusMessage (bursIndx,rowIndx) ? : "";
                //Burst row name
                data.RowName = ptr->GetPatternBurstRowTag(bursIndx, rowIndx) ? : "";
                //Pattern name
                data.PatternName.Value  = ptr->GetPatternBurstRowPatternName(bursIndx, rowIndx) ? : "";
                data.PatternName.Readonly = (CellStatus & EV_PBR_PatReadOnly);
                data.PatternName.Error = (CellStatus & EV_PBR_PatErr);
                //Row Action
                data.Action.ExpValue = GetExpressionValues(ptr->GetPatternBurstRowActionExpr(bursIndx, rowIndx), context);
                data.Action.Readonly = (CellStatus & EV_PBR_ActionReadOnly);
                data.Action.Error = (CellStatus & EV_PBR_ActionErr);
                //Row Executable
                data.RowExec.Value = ptr->GetPatternBurstRowExecutableTag(bursIndx, rowIndx) ? : "";
                data.RowExec.Readonly = (CellStatus & EV_PBR_ExecuteRowReadOnly);
                //Start Lebel
                data.StartLabel.ExpValue = GetExpressionValues(ptr->GetPatternBurstRowStartLabelExpr(bursIndx, rowIndx), context);
                data.StartLabel.ExpValue.Range = ptr->GetPatternBurstRowStartLabel(bursIndx, rowIndx, ev_ShowValue) ? : "";
                data.StartLabel.Readonly = (CellStatus & EV_PBR_StartLabelReadOnly);
                data.StartLabel.Error = (CellStatus & EV_PBR_StartLabelErr);
                //End Lebel
                data.EndLabel.ExpValue = GetExpressionValues(ptr->GetPatternBurstRowEndLabelExpr(bursIndx, rowIndx), context);
                data.EndLabel.ExpValue.Range = ptr->GetPatternBurstRowEndLabel(bursIndx, rowIndx, ev_ShowValue) ? : "";
                data.EndLabel.Readonly = (CellStatus & EV_PBR_EndLabelReadOnly);
                data.EndLabel.Error = (CellStatus & EV_PBR_EndLabelErr);
                //Grafical Column
                data.Grafic = ConvertBurstActionType(ptr->GetPatternBurstRowAction(bursIndx, rowIndx));

                data.LebelsList = GetLebelsList(ptr, bursIndx, rowIndx);
                        
                return data;
            }
            
            ExecModiffiersData GetExecModiffiersData(EVO_PatSetup *ptr, GetDataContext const & context, int bursList_index )
            {
                ExecModiffiersData Modif = ExecModiffiersData();

                Modif.ExecRows = ptr->GetPatternBurstNumExecutableRows(bursList_index);

                const Expr *cellExpr  = ptr->GetPatternBurstIgnoreCount(bursList_index);
                Modif.IgnorCount = GetExpressionValues(cellExpr, context);

                cellExpr = ptr->GetPatternBurstSingleRowExecution(bursList_index);
                Modif.SingleRowExec = GetExpressionValues(cellExpr, context);

                cellExpr = ptr->GetPatternBurstStopCount(bursList_index);
                Modif.StopCount = GetExpressionValues(cellExpr, context);

                return Modif;
            }

            //AllBusrtData
            AllBurstData GetBurstData(EVO_PatSetup *ptr, GetDataContext const & context)
            {
                AllBurstData ret = AllBurstData();

                auto bursCountInList = ptr->GetNumPatternBursts();
                ret.Data.reserve(bursCountInList);

                for (decltype(bursCountInList) bursIndx = 0; bursIndx < bursCountInList; ++bursIndx)
                {
                    BurstData retBD = BurstData();
                    auto burstRowCount = ptr->GetPatternBurstNumRows(bursIndx);

                    retBD.Name = ptr->GetPatternBurstName(bursIndx) ? : "";
                    retBD.Inherited = ptr->PatternBurstIsInherited(bursIndx);

                    retBD.BurstRows.reserve(burstRowCount);

                    for (decltype(burstRowCount) rowIndx = 0; rowIndx < burstRowCount; ++rowIndx)
                    {
                        retBD.BurstRows.push_back(GetBurstDataRow(ptr, context, bursIndx, rowIndx));
                    }
                    retBD.ExecModif =  GetExecModiffiersData(ptr, context, bursIndx);

                    ret.Data.push_back(retBD);
                }

                return ret;
            }
        }

        PatternBurstListRow GetPatternBurstListRow(EVO_PatSetup* ptr, GetDataContext const & context, int row)
        {
            PatternBurstListRow ret = PatternBurstListRow();

            ret.BurstName = ptr->GetPatternBurstName(row) ? : "";
            ret.PerSiteExecute = ptr->GetPatternBurstHardwareMultisiteFlag(row);
            ret.IsInherited = ptr->PatternBurstIsInherited(row);

            return ret;
        }

        // AllPatternBurstListData
        AllPatternBurstListData GetPatternBurstListData(EVO_PatSetup* ptr, GetDataContext const & context)
        {
            AllPatternBurstListData ret = AllPatternBurstListData();

            int count = ptr->GetNumPatternBursts();
            if(count > 0)
            {
                ret.Rows.reserve(count);
                for(int row = 0; row < count; ++row)
                {
                    ret.Rows.push_back(GetPatternBurstListRow(ptr, context, row));
                }
            }

            std::vector<std::string> burstsArray = ptr->GetNamespacePatternBursts(true);
            int burstsCount = burstsArray.size();
            if(burstsCount > 0)
            {
                ret.NamespaceBursts.reserve(burstsCount);
                for(int i = 0; i < burstsCount; ++i)
                {
                    if(!burstsArray[i].empty())
                    {
                        ret.NamespaceBursts.push_back(burstsArray[i]);
                    }
                }
            }

            return ret;
        }

        AllPatternSetupData PatternSetupServantImpl::GetData(GetDataContext const & context)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            AllPatternSetupData ret = AllPatternSetupData();

            ret.Name = obj.GetName().operator const char *();
            ret.PinModes = GetPinModesData(ptr, context);
            ret.Timing = GetTimingData(ptr, context);
            ret.Burst               = GetBurstData(ptr, context);

            ret.PatternsList        = GetPatternsList(ptr);
            // Add new initialisations here(befor TransactionId)
            ret.PatternBurstList = GetPatternBurstListData(ptr, context);
            ret.TransactionId = ptr->GetTransactionId();

            return ret;
        }
        void PatternSetupServantImpl::SetExecModiffiersIgnorCount(int burstIndex, const std::string &value)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            ptr->SetPatternBurstIgnoreCount(burstIndex, value.c_str());
        }
        void PatternSetupServantImpl::SetExecModiffiersStopCount(int burstIndex, const std::string &value)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            ptr->SetPatternBurstStopCount(burstIndex, value.c_str());
        }
        void PatternSetupServantImpl::SetExecModiffiersSingleRowExec(int burstIndex, const std::string &value)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            ptr->SetPatternBurstSingleRowExecution(burstIndex, value.c_str());
        }

        std::vector<std::string> PatternSetupServantImpl::GetUniqueWaveformTables()
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            return ptr->GetUniqueWaveformTables();
        }

        std::vector<std::string> PatternSetupServantImpl::GetPinModesColumns()
        {
            std::vector<std::string> columnLabels;

            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            const int size = PS_PM_IOTYPE + 1;
            columnLabels.reserve(size);
            for (int col = 0; col < size; ++col)
            {
                columnLabels.push_back(EVM_PinModes::GetPMColumnName(ConvertType(PMODE_COL_TYPE(col))));
            }

            return columnLabels;
        }

        std::vector<std::string> PatternSetupServantImpl::GetPinModesSelections(PMODE_COL_TYPE colType)
        {
            std::vector<std::string> selections;
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");

            SetProcessTypeAsUI ui;

            evPM_pin_modes_col evType = ConvertType(colType);
            const int size = EVM_PinModes::GetNumTokens(evType);
            if (size > 0)
            {
                for(int i = 0; i < size; ++i)
                {
                    const char *token = NULL;
                    if (evType == EV_PM_IOTYPE)
                    {
                        token = EVM_PinModes::GetIOTypeStringToDisplay(i);
                    }
                    else
                    {
                        token = EVM_PinModes::GetTokenString(evType, i);
                    }

                    if (token && *token != '\0')
                    {
                        selections.push_back(token);
                    }
                }
            }

            return selections;
        }

        std::vector<std::string> PatternSetupServantImpl::GetPinModesFormatSelections(WAVEFORM_FORMAT_TYPE type, FORMAT_FILTER filter)
        {
            std::vector<std::string> formatSelections;

            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            
            ConstCharPtrArray formatNames;
            ptr->GetFormatSelections (ConvertType(type), ConvertType(filter), formatNames);

            int size = formatNames.LargestDefined() + 1;

            if (size > 0)
            {
                formatSelections.reserve(size);
                for(int idx = 0; idx < size; ++idx)
                {
                    if(formatNames[idx] && *formatNames[idx] != '\0')
                    {
                        formatSelections.push_back(formatNames[idx]);
                    }
                }
            }

            if(filter == ALL_FORMATS)
            {
                sort(formatSelections.begin(), formatSelections.end());
            }

            return formatSelections;
        }

        void PatternSetupServantImpl::SetPinModesRowCell(int mainRow, int subRow, PMODE_COL_TYPE colType, const std::string& value)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            // remove row with empty pinName
            if (colType == PS_PM_BUSPIN && value.empty())
            {
                ptr->DeletePinModesRow(mainRow);
                return;
            }

            evPM_pin_modes_col evColType = ConvertType(colType);

            std::string fullString = value;

            if((colType >= PS_PM_DRIVE  &&  colType <= PS_PM_INSTR_MODE) ||
                    colType == PS_PM_IOTYPE)
            {
                fullString = ConvertPinModesEntry(evColType, value);
            }

            if(!ptr->SetPinModesRowCell (mainRow, subRow, evColType, fullString.c_str()))
            {
                throw std::runtime_error("Failed to set PinModes value");
            }
        }

        void PatternSetupServantImpl::InsertPinModesRow(int row, const std::string& pinName)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->InsertPinModesRow(row);
        }

        void PatternSetupServantImpl::DeletePinModesRow(int row)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->DeletePinModesRow(row);
        }

        void PatternSetupServantImpl::PinModesDeepPaste(int mainRow, const std::string& pinName, const std::vector<std::string>& values)
        {
            ShmSemaphore sem(true);
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            // first set pin
            if(!ptr->SetPinModesRowCell(mainRow, -1, EV_PM_BUSPIN, pinName.c_str()))
            {
                throw std::runtime_error("Failed to set PinName.");
            }

            int valuesSize = values.size();
            if (valuesSize > 0)
            {
                bool status = true;

                int numSubRows = valuesSize / (PS_PM_IOTYPE - PS_PM_BUSPIN) - 1; // except main row
                int valuesIndex = 0;
                for(int subRow = -1; subRow < numSubRows; ++subRow) // "subRow == -1" for mainRow
                {
                    for (int colType = PS_PM_DRIVE; colType <= PS_PM_IOTYPE; ++colType)
                    {
                        evPM_pin_modes_col evColType = ConvertType(PMODE_COL_TYPE(colType));

                        std::string fullString = values[valuesIndex];

                        if((colType >= PS_PM_DRIVE  &&  colType <= PS_PM_INSTR_MODE) ||
                                colType == PS_PM_IOTYPE)
                        {
                            fullString = ConvertPinModesEntry(evColType, values[valuesIndex]);
                        }

                        if(!ptr->SetPinModesRowCell (mainRow, subRow, evColType, fullString.c_str()))
                        {
                            status = false;
                        }

                        ++valuesIndex;
                    }

                    if (status == false)
                    {
                        throw std::runtime_error("Paste failed.");
                    }
                }
            }
        }

        void PatternSetupServantImpl::SetAutoComputeBasePeriod(bool state)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->SetAutoComputeBasePeriod(state);
        }

        void PatternSetupServantImpl::SetClockingDisplayMode(bool isPeriod)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->SetClockingDisplayMode(isPeriod);
        }

        void PatternSetupServantImpl::SetWaveformRef(int row, const std::string &refName)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            // check the name
            if (!refName.empty())
            {
                auto count = ptr->GetNumWaveformRefs();
                for(decltype(count) it = 0; it < count; ++it)
                {
                    const char *name = ptr->GetWaveformRef(it);
                    if(name && strcmp(name, refName.c_str()) == 0)
                    {
                        throw std::runtime_error(std::string("The Waveform Ref with that name already exists: ") + name);
                    }
                }
            }
            else
            {
                ptr->RemoveWaveformRef(row);
                return;
            }

            ptr->SetWaveformRef(row, refName.c_str());
            // SPR159053
            if (TR_FindSymbol(refName.c_str(), EV_UWAVEFORM_TABLE) == NULL)
            {
                ptr->SetWaveformTable(row, 0, refName.c_str());
            }
        }

        void PatternSetupServantImpl::SetClockPrimaryPeriod(int row, int subRow, bool state)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->SetClockPrimaryPeriod(Clocking::Clock(Clocking::T0 + subRow), row, state);
        }

        void PatternSetupServantImpl::InsertWaveformRef(int row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->InsertWaveformRef(row);
        }

        void PatternSetupServantImpl::RemoveWaveformRef(int row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->RemoveWaveformRef(row);
        }

        void PatternSetupServantImpl::SetWaveformTable(int row, int tableIndex, const std::string &wftName)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            if (!wftName.empty())
            {
                ptr->SetWaveformTable(row, tableIndex, wftName.c_str());
            }
            else
            {
                ptr->RemoveWaveformTable(row, tableIndex);
            }
        }

        void PatternSetupServantImpl::InsertWaveformTable(int row, int tableIndex)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->InsertWaveformTable(row, tableIndex);
        }

        void PatternSetupServantImpl::RemoveWaveformTable(int row, int tableIndex)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->RemoveWaveformTable(row, tableIndex);
        }

        void PatternSetupServantImpl::SetInstrCell(int row, TIMING_COL_TYPE type, const std::string &value)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            if (type == CLOCK_NAME_COL)
            {
                if (!value.empty())
                {
                    ptr->SetInstrumentRowCell(row, EV_IR_PINS, value.c_str());
                }
                else
                {
                    ptr->RemoveInstrumentRow(row);
                }
            }
            else if (type == CLOCK_USER_VALUE_COL)
            {
                ptr->SetInstrumentRowCell(row, EV_IR_T0_USER, value.c_str());
            }
        }

        void PatternSetupServantImpl::SetInstrPrimary(int row, bool state)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->SetInstrumentRowCell(row, EV_IR_PRIMARY, state);
        }

        void PatternSetupServantImpl::InsertInstrRow(int row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->InsertInstrumentRow(row);
        }

        void PatternSetupServantImpl::DeleteInstrRow(int row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->RemoveInstrumentRow(row);
        }

        void PatternSetupServantImpl::SetSyncNameCell(int row, TIMING_COL_TYPE type, const std::string &value)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            if (type == CLOCK_NAME_COL)
            {
                if (!value.empty())
                {
                    ptr->SetSyncTimeSet(row, value.c_str());
                }
                else
                {
                    ptr->RemoveSyncTimeSet(row);
                }
            }
            else if (type == CLOCK_USER_VALUE_COL)
            {
                ptr->SetSyncTimeSetA0UserString(row, value.c_str());
            }
        }

        void PatternSetupServantImpl::SetSyncNamePrimary(int row, bool state)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->SetA0PrimaryPeriod(row, state);
        }

        void PatternSetupServantImpl::InsertSyncNameRow(int row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->InsertSyncTimeSet(row);
        }

        void PatternSetupServantImpl::DeleteSyncNameRow(int row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;
            ptr->RemoveSyncTimeSet(row);
        }

        //Pattern Burst
        bool PatternSetupServantImpl::InsertPatternBurstRow(int burstIdx, int burstRow)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            return ptr->InsertPatternBurstRow (burstIdx, burstRow);
        }

        bool PatternSetupServantImpl::RemovePatternBurstRow(int burstIdx, int burstRow)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            return ptr->RemovePatternBurstRow (burstIdx, burstRow);
        }

        void PatternSetupServantImpl::SetPatternBurstRowName(int burstIdx, int burstRow, const std::string &rowName)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            ptr->SetPatternBurstRowName(burstIdx, burstRow, rowName.c_str());
        }

        void PatternSetupServantImpl::SetPatternBurstRowPatternName(int burstIdx, int burstRow, const std::string &patternName)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            if (patternName.empty())
            {
                ptr->RemovePatternBurstRow(burstIdx, burstRow);
                return;
            }

            bool isNewRow = (burstRow >= ptr->GetPatternBurstNumRows(burstIdx));

            bool succeeded = true;

            if (isNewRow)
            {
                succeeded = ptr->InsertPatternBurstRow(burstIdx, burstRow);
            }
            
            if (!succeeded)
            {
                throw std::runtime_error("Failed to insert burst row.");
            }

            ptr->SetPatternBurstRowPatternName (burstIdx, burstRow, patternName.c_str());

            const char *newPatName = ptr->GetPatternBurstRowPatternName(burstIdx, burstRow);
            bool isSuccess = (newPatName && (strcmp(patternName.c_str(), newPatName) == 0));

            if(!isSuccess)
            {
                if (isNewRow)
                {
                    ptr->RemovePatternBurstRow(burstIdx, burstRow);
                    throw std::runtime_error("Failed to insert and set burst row.");
                }
                
                throw std::runtime_error("Failed to set burst row.");
            }
        }
 
        void PatternSetupServantImpl::SetPatternBurstRowAction(int burstIdx, int burstRow, const std::string &action)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            ptr->SetPatternBurstRowAction (burstIdx, burstRow, action.c_str());
        }


        void PatternSetupServantImpl::SetPatternBurstRowStartLabel(int burstIdx, int burstRow, const std::string &value)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            ptr->SetPatternBurstRowStartLabel(burstIdx, burstRow, value.c_str());
        }

        void PatternSetupServantImpl::SetPatternBurstRowEndLabel(int burstIdx, int burstRow, const std::string &value)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");
            
            auto * ptr = GetPatternSetup();
            auto & obj = get();

            SetProcessTypeAsUI ui;

            ptr->SetPatternBurstRowEndLabel(burstIdx, burstRow, value.c_str());
        }

        void PatternSetupServantImpl::SetPatternBurstName(int row, const std::string& burstName, bool inherit)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto* ptr = GetPatternSetup();
            auto& obj = get();

            SetProcessTypeAsUI ui;
            if(!burstName.empty())
            {
                bool setBurstSucceed = true;
                bool isLastRow = row == ptr->GetNumPatternBursts();
                if(isLastRow)
                {
                    if(!ptr->InsertPatternBurst(row))
                    {
                        throw std::runtime_error("Failed to add magic row.");
                    }
                }

                if(inherit)
                {
                    setBurstSucceed = ptr->SetPatternBurst(row, burstName.c_str());
                }
                else
                {
                    setBurstSucceed = ptr->SetPatternBurstName(row, burstName.c_str());
                }

                if(isLastRow && !setBurstSucceed)
                {
                    ptr->RemovePatternBurst(row);
                }
            }
            else
            {
                ptr->RemovePatternBurst(row);
            }
        }

        void PatternSetupServantImpl::SetPatternBurstRow(int burstIdx, int burstRow, const std::string &patternName, 
                                                        const std::string &actionName, const std::string &startLabel, const std::string &endLabel)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto* ptr = GetPatternSetup();
            auto& obj = get();

            SetProcessTypeAsUI ui;

            bool isNewRow = (burstRow >= ptr->GetPatternBurstNumRows(burstIdx));

            bool succeeded = true;

            if (isNewRow)
            {
                succeeded = ptr->InsertPatternBurstRow(burstIdx, burstRow);
            }

            if (!succeeded)
            {
                throw std::runtime_error("Failed to insert burst row.");
            }

            if (patternName.empty())
            {
                ptr->RemovePatternBurstRow(burstIdx, burstRow);
                return;
            }

            ptr->SetPatternBurstRowPatternName(burstIdx, burstRow, patternName.c_str());

            const char *newPatName = ptr->GetPatternBurstRowPatternName(burstIdx, burstRow);
            succeeded = (newPatName && (strcmp(patternName.c_str(), newPatName) == 0));

            if(!succeeded)
            {
                if (isNewRow)
                {
                    ptr->RemovePatternBurstRow(burstIdx, burstRow);
                    throw std::runtime_error("Failed to insert and set burst row.");
                }

                throw std::runtime_error("Failed to set burst row pattern name.");
            }

            ptr->SetPatternBurstRowAction (burstIdx, burstRow, actionName.c_str());

            ptr->SetPatternBurstRowStartLabel(burstIdx, burstRow, startLabel.c_str());

            ptr->SetPatternBurstRowEndLabel(burstIdx, burstRow, endLabel.c_str());
        }

        void PatternSetupServantImpl::InsertPatternBurstListRow(int row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto* ptr = GetPatternSetup();
            auto& obj = get();

            SetProcessTypeAsUI ui;
            ptr->InsertPatternBurst(row);
        }

        void PatternSetupServantImpl::DeletePatternBurstListRow(int row)
        {
            ShmSemaphore sem;
            if (!valid())
                throw std::runtime_error("Invalid object");

            auto* ptr = GetPatternSetup();
            auto& obj = get();

            SetProcessTypeAsUI ui;
            ptr->RemovePatternBurst(row);
        }

        EVO_PatSetup * PatternSetupServantImpl::GetPatternSetup()
        {
            EVO_PatSetup * patternSetup = static_cast<EVO_PatSetup*>(getBaseSymbol());
            if (!patternSetup)
                throw std::runtime_error("Invalid object");
            return patternSetup;
        }
    }
}
