#include "PatternSetupImpl.h"
#include "PatSetup.hxx"
#include "TestProg.hxx"
#include "UBIBaseSymbolCommon.h"

using namespace LTXC::UBI;


namespace
{

//
// This class is an abstract interface for UBIBaseSymbolLookupImpl
class UBIPatternSetupImplFactory : public UBIBaseSymbolFactory
{
public:
    UBIPatternSetupImplFactory()
        : UBIBaseSymbolFactory("PatternSetup", EV_PAT_SETUP, UBIPatternSetup::uipcClassId) // registers with UBIBaseSymbolLookupImpl
    {
    }
    ~UBIPatternSetupImplFactory() {}

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateImplClass(BaseSymbol* symbol)
    {
        return (std::shared_ptr<LTXC::Uipc::Servant>(new UBIPatternSetupImpl(symbol)));
    }

    virtual std::shared_ptr<LTXC::Uipc::Servant> CreateBaseSymbol(const std::string& name, const std::string& existingName)
    {
        BaseSymbol* newBaseSymbol = NULL;
        //
        // if existingName is filled in, duplicate object
        if (!existingName.empty())
        {
            const EVO_PatSetup* existingPatSetup = static_cast<const EVO_PatSetup*>(TR_FindSymbol(existingName.c_str(), EV_PAT_SETUP));
            if (existingPatSetup)
                newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_PatSetup(*existingPatSetup);
            if (newBaseSymbol)
                newBaseSymbol->Rename(name.c_str());
        }
        else
        {
            newBaseSymbol = new (BASE_SHARED_SHMINFO) EVO_PatSetup(name.c_str());
        }
        if (!newBaseSymbol)
            throw runtime_error("CreatePatternSetup allocation error");

        return (CreateImplClass(newBaseSymbol));
    }

    // static initialization will create and register this class upon library load
} factoryObject;
}

UBIPatternSetupImpl::UBIPatternSetupImpl(BaseSymbol* symbol)
    : UBIBaseSymbolImpl(symbol)
{
    if (!symbol || symbol->GetType() != EV_PAT_SETUP)
    {
        ostringstream errMsg;
        errMsg << __PRETTY_FUNCTION__ << " " << symbol->GetName() << "-" << symbol->GetType() << " is not EV_PAT_SETUP" << endl;
        throw runtime_error(errMsg.str());
    }
}

UBIPatternSetupImpl::~UBIPatternSetupImpl()
{
}

// Utility function
EVO_PatSetup* UBIPatternSetupImpl::GetPatSetup()
{
    EVO_PatSetup* ptr = static_cast<EVO_PatSetup*>(getPtr());
    if (ptr == nullptr)
        throw runtime_error("PatSetup object not found");
    if (EV_CURTP->GetProtectedProgram())
        throw runtime_error(std::string("PatSetup object ") + ptr->GetFullName() + " is not allowed to access.");
    return ptr;
}

PinModesRow GetPinModesRow(EVO_PatSetup* ptr, GetDataContext const& context,
                           int main_row, int sub_row = -1)
{
    PinModesRow ret = PinModesRow();
    // Temp.
    // We should have: const Expr * EVO_PatSetup::GetPinModesRowCell(int row_index, int sub_row_index, evPM_pin_modes_col column)
    EVM_PinModes* ptrPinModes = ptr->GetPinModesControl();
    if (ptrPinModes == NULL)
    {
        return (ret);
    }
    EVM_PinModesRow* ptrPinModesRow = ptrPinModes->GetRow(main_row, sub_row);
    if (ptrPinModesRow == NULL)
    {
        return (ret);
    }

    ret.MainRowIndx = main_row;
    ret.SubRowIndx  = sub_row;

    evPS_CellStatus cellStatus = EV_PS_CELL_VIRGIN;

    ret.Cells.resize((int)PMODE_COL_TYPE::PS_PM_IOTYPE + 1); //??size
    const char* hashName                                           = ptr->GetPinModesRowCellChar(main_row, sub_row, EV_PM_HASH_NAME);
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_HASH_NAME].CellExpr.Valid = true;
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_HASH_NAME].CellExpr.Name  = hashName;
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_HASH_NAME].CellExpr.Expr  = hashName;
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_HASH_NAME].CellExpr.Range = hashName;
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_HASH_NAME].CellStatus     = (int)PS_CELL_STATUS::PS_CELL_NONEDITABLE;

    const Expr* cellExpr                                  = ptrPinModesRow->GetCellExpr(EV_PM_BUSPIN);
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_BUSPIN].CellExpr = GetExpressionValues(cellExpr, context);
    ptr->GetPinModesRowCellChar(main_row, sub_row, EV_PM_BUSPIN, &cellStatus);
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_BUSPIN].CellStatus = cellStatus;

    evPM_pin_modes_col evColType = EV_PM_LAST;

    for (int col = (int)PMODE_COL_TYPE::PS_PM_DRIVE; col <= EV_PM_CLK_SOURCE; ++col)
    {
        cellExpr                = ptrPinModesRow->GetCellExpr((evPM_pin_modes_col)col);
        ret.Cells[col].CellExpr = GetExpressionValues(cellExpr, context);
        const char* str         = ptr->GetPinModesRowCellCharWithoutPrefix(main_row, sub_row, (evPM_pin_modes_col)col, &cellStatus);
        if (str)
        {
            ret.Cells[col].CellExpr.Range = str;
        }
        ret.Cells[col].CellStatus = cellStatus;
    }

    // PS_PM_SS_CLK_PIN
    cellExpr                                                  = ptrPinModesRow->GetCellExpr(EV_PM_SS_CLK_PIN);
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_SS_CLK_PIN].CellExpr = GetExpressionValues(cellExpr, context);
    if (ptr->GetPinModesRowCellChar(main_row, sub_row, EV_PM_SS_CLK_PIN, &cellStatus) == NULL)
    {
        ret.Cells[(int)PMODE_COL_TYPE::PS_PM_SS_CLK_PIN].CellExpr.Range = "";
    }
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_SS_CLK_PIN].CellStatus = cellStatus;

    // PS_PM_INSTR_MODE
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_INSTR_MODE].CellExpr.Expr  = ptr->GetPinModesRowCell(main_row, sub_row, EV_PM_INSTR_MODE, ev_ShowExpr) ?: "";
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_INSTR_MODE].CellExpr.Range = ptr->GetPinModesRowCellCharWithoutPrefix(main_row, sub_row, EV_PM_INSTR_MODE, &cellStatus) ?: "";
    ret.Cells[(int)PMODE_COL_TYPE::PS_PM_INSTR_MODE].CellStatus     = cellStatus;

    for (int col = (int)PMODE_COL_TYPE::PS_PM_DEFAULT_DRV_FORMAT; col <= (int)PMODE_COL_TYPE::PS_PM_IOTYPE; ++col)
    {
        ret.Cells[col].CellExpr.Expr = ret.Cells[col].CellExpr.Range = ptr->GetPinModesRowCellCharWithoutPrefix(main_row, sub_row, (evPM_pin_modes_col)col, &cellStatus) ?: "";
        ret.Cells[col].CellStatus                                    = cellStatus;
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
                if (ptr->GetPinModesInstrModeValOptions(index, options))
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

    return (ret);
}

// Implementation of the interface API
LTXC::UBI::AllPinModesData UBIPatternSetupImpl::GetPinModes(GetDataContext&& context)
{
    SharedMemory::lock shmLock;

    AllPinModesData ret = AllPinModesData();

    EVO_PatSetup* ptr = GetPatSetup();

    auto mainRowCount = ptr->GetNumPinModesRows();
    for (decltype(mainRowCount) it = 0; it < mainRowCount; ++it)
    {
        // 1. insert MainRow
        ret.Rows.push_back(GetPinModesRow(ptr, context, it));

        // 2. insert SubRows
        auto subRowCount = ptr->GetNumPinModesSubRows(it);
        for (decltype(subRowCount) sub_it = 0; sub_it < subRowCount; ++sub_it)
        {
            ret.Rows.push_back(GetPinModesRow(ptr, context, it, sub_it));
        }
    }

    // Put this last so that transactionId gets populated after all of the other calls
    getBaseData(ret);
    return (ret);
}


/// Checks to see if the input string is one of the non-qualified (e.g. doesn't need the prefix)
/// strings. Returns true if it is, otherwise, it returns false.
bool IsStandardPinModesString(evPM_pin_modes_col col, const std::string& str)
{
    if (!str.empty())
    {
        const int size = EVM_PinModes::GetNumTokens(col);
        for (int i = 0; i < size; ++i)
        {
            const char* token = NULL;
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
                return (true);
            }
        }
    }

    return (false);
}

/// converts the entry string into a complete exprssion string acceptable for
/// the pin modes
std::string ConvertPinModesEntry(evPM_pin_modes_col col, const std::string& str)
{
    std::string fullString;

    if (!str.empty())
    {
        const char* prefix = EVM_PinModes::GetPrefixTokenString(col);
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

    return (fullString);
}

void UBIPatternSetupImpl::SetPinModesRowCell(int mainRow, int subRow, PMODE_COL_TYPE colType, std::string&& value)
{
    SharedMemory::lock shmLock;
    EVO_PatSetup*      ptr = GetPatSetup();

    // remove row with empty pinName
    if (colType == PMODE_COL_TYPE::PS_PM_BUSPIN && value.empty())
    {
        ptr->DeletePinModesRow(mainRow);
        return;
    }

    evPM_pin_modes_col evColType = (evPM_pin_modes_col)colType;

    std::string fullString = value;

    if ((colType >= PMODE_COL_TYPE::PS_PM_DRIVE && colType <= PMODE_COL_TYPE::PS_PM_INSTR_MODE) || colType == PMODE_COL_TYPE::PS_PM_IOTYPE)
    {
        fullString = ConvertPinModesEntry(evColType, value);
    }

    if (!ptr->SetPinModesRowCell(mainRow, subRow, evColType, fullString.c_str()))
    {
        throw std::runtime_error("Failed to set PinModes value");
    }
}

std::vector<std::string> UBIPatternSetupImpl::GetPinModesColumns()
{
    std::vector<std::string> columnLabels;

    const int size = (int)PMODE_COL_TYPE::PS_PM_IOTYPE + 1;
    columnLabels.reserve(size);
    for (int col = 0; col < size; ++col)
    {
        columnLabels.push_back(EVM_PinModes::GetPMColumnName((evPM_pin_modes_col)col));
    }

    return columnLabels;
}

std::vector<std::string> UBIPatternSetupImpl::GetPinModesSelections(LTXC::UBI::PMODE_COL_TYPE colType)
{
    std::vector<std::string> selections;

    evPM_pin_modes_col evType = (evPM_pin_modes_col)colType;
    const int          size   = EVM_PinModes::GetNumTokens(evType);
    if (size > 0)
    {
        for (int i = 0; i < size; ++i)
        {
            const char* token = NULL;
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

void UBIPatternSetupImpl::InsertPinModesRow(int32_t row, std::string&& pinName)
{
    SharedMemory::lock shmLock;

    EVO_PatSetup* ptr = GetPatSetup();
    ptr->InsertPinModesRow(row);
}

void UBIPatternSetupImpl::DeletePinModesRow(int32_t row)
{
    SharedMemory::lock shmLock;

    EVO_PatSetup* ptr = GetPatSetup();
    ptr->DeletePinModesRow(row);
}

void UBIPatternSetupImpl::PinModesDeepPaste(int32_t mainRow, std::string&& pinName, std::vector<std::string>&& values)
{
    SharedMemory::lock shmLock;

    EVO_PatSetup* ptr = GetPatSetup();

    // first set pin
    if (!ptr->SetPinModesRowCell(mainRow, -1, EV_PM_BUSPIN, pinName.c_str()))
    {
        throw std::runtime_error("Failed to set PinName.");
    }

    int valuesSize = values.size();
    if (valuesSize > 0)
    {
        bool status = true;

        int numSubRows  = valuesSize / ((int)PMODE_COL_TYPE::PS_PM_IOTYPE - (int)PMODE_COL_TYPE::PS_PM_BUSPIN) - 1; // except main row
        int valuesIndex = 0;
        for (int subRow = -1; subRow < numSubRows; ++subRow) // "subRow == -1" for mainRow
        {
            for (int colType = (int)PMODE_COL_TYPE::PS_PM_DRIVE; colType <= (int)PMODE_COL_TYPE::PS_PM_IOTYPE; ++colType)
            {
                evPM_pin_modes_col evColType = (evPM_pin_modes_col)colType;

                std::string fullString = values[valuesIndex];

                if ((colType >= (int)PMODE_COL_TYPE::PS_PM_DRIVE && colType <= (int)PMODE_COL_TYPE::PS_PM_INSTR_MODE) || colType == (int)PMODE_COL_TYPE::PS_PM_IOTYPE)
                {
                    fullString = ConvertPinModesEntry(evColType, values[valuesIndex]);
                }

                if (!ptr->SetPinModesRowCell(mainRow, subRow, evColType, fullString.c_str()))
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
