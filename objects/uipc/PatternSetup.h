/**
 * PatternSetup.h
 *
 * (C) Copyright 2015 Xcerra Corp, LTX-Credence division, All 
 *  rights reserved. "Measured by your success"
 */

#pragma once
#include "Object.h"
#include "client_lib/PatternSetupInterface.h"
#include "client_lib/Common.h"

namespace UTL { class PatternSetup; }
class EVO_PatSetup;

namespace LTXC
{
    namespace ObjectAccess
    {
        class PatternSetupServantImpl : virtual public LTXC::ObjectAccess::UipcPatternSetupServant, virtual public ObjectServantImpl
        {
        public:
            PatternSetupServantImpl(BaseSymbol * ptr);
            virtual ~PatternSetupServantImpl() {}

            // Get
            virtual AllPatternSetupData GetData(GetDataContext const &);
            std::vector<std::string> GetUniqueWaveformTables();
            virtual std::vector<std::string> GetPinModesColumns();
            virtual std::vector<std::string> GetPinModesSelections(PMODE_COL_TYPE colType);
            virtual std::vector<std::string> GetPinModesFormatSelections(WAVEFORM_FORMAT_TYPE type, FORMAT_FILTER filter);

            // Set
            virtual void SetExecModiffiersIgnorCount(int burstIndex, const std::string &value);
            virtual void SetExecModiffiersStopCount(int burstIndex, const std::string &value);
            virtual void SetExecModiffiersSingleRowExec(int burstIndex, const std::string &value);
            virtual void SetPinModesRowCell(int mainRow, int subRow, PMODE_COL_TYPE colType, const std::string &value);
            virtual void InsertPinModesRow(int row, const std::string &pinName);
            virtual void DeletePinModesRow(int row);
            virtual void PinModesDeepPaste(int mainRow, const std::string &pinName, const std::vector<std::string> &values);
            virtual void SetAutoComputeBasePeriod(bool state);
            virtual void SetClockingDisplayMode(bool isPeriod);
            virtual void SetWaveformRef(int row, const std::string &refName);
            virtual void SetClockPrimaryPeriod(int row, int subRow, bool state);
            virtual void InsertWaveformRef(int row);
            virtual void RemoveWaveformRef(int row);
            virtual void SetWaveformTable(int row, int tableIndex, const std::string &wftName);
            virtual void InsertWaveformTable(int row, int tableIndex);
            virtual void RemoveWaveformTable(int row, int tableIndex);
            virtual void SetInstrCell(int row, TIMING_COL_TYPE type, const std::string &value);
            virtual void SetInstrPrimary(int row, bool state);
            virtual void InsertInstrRow(int row);
            virtual void DeleteInstrRow(int row);
            virtual void SetSyncNameCell(int row, TIMING_COL_TYPE type, const std::string &value);
            virtual void SetSyncNamePrimary(int row, bool state);
            virtual void InsertSyncNameRow(int row);
            virtual void DeleteSyncNameRow(int row);
            virtual bool InsertPatternBurstRow(int burstIdx, int burstRow);
            virtual bool RemovePatternBurstRow(int burstIdx, int burstRow);
            virtual void SetPatternBurstRowName(int burstIdx, int burstRow, const std::string &rowName);
            virtual void SetPatternBurstRowPatternName(int burstIdx, int burstRow, const std::string &patternName);
            virtual void SetPatternBurstRowAction(int burstIdx, int burstRow, const std::string &action);
            virtual void SetPatternBurstRowStartLabel(int burstIdx, int burstRow, const std::string &value);
            virtual void SetPatternBurstRowEndLabel(int burstIdx, int burstRow, const std::string &value);
            virtual void SetPatternBurstName(int row, const std::string& burstName, bool inherit);
            virtual void SetPatternBurstRow(int burstIdx, int burstRow, const std::string &patternName, const std::string &actionName, const std::string &startLabel, const std::string &endLabel);
            virtual void InsertPatternBurstListRow(int row);
            virtual void DeletePatternBurstListRow(int row);

            EVO_PatSetup * GetPatternSetup();
        };
    }
}
