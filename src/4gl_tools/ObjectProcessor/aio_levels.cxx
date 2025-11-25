#include "program_data/Levels.h"
#include "Levels.hxx"
// #include "include/object_load.hxx"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetLevels function (which takes a Levels BaseSymbol object as input and
// outputs a ProgramData::Levels object) with the central dispatcher.
std::shared_ptr<ProgramData::Levels> GetLevels(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerLevels(EV_LEVELS, GetLevels);
}

ProgramData::Levels_ColumnType convert(LevelsColumnType columnType)
{
    switch (columnType)
    {
    case evDigitalType: return ProgramData::Levels_ColumnType::DigitalType; break;
    case evSeqPowerType: return ProgramData::Levels_ColumnType::SeqPowerType; break;
    case evDCTestType: return ProgramData::Levels_ColumnType::DCTestType; break;
    case evDCRefType: return ProgramData::Levels_ColumnType::VIType; break;
    case evCalibrationType: return ProgramData::Levels_ColumnType::CalibrationType; break;
    case evSerDesType: return ProgramData::Levels_ColumnType::SerDesType; break;
    }
    throw runtime_error(string(__FUNCTION__) + " unknown enum type");
    return ProgramData::Levels_ColumnType::DigitalType;
}

LevelsColumnType convert(ProgramData::Levels_ColumnType columnType)
{
    switch (columnType)
    {
    case ProgramData::Levels_ColumnType::DigitalType: return evDigitalType; break;
    case ProgramData::Levels_ColumnType::SeqPowerType: return evSeqPowerType; break;
    case ProgramData::Levels_ColumnType::DCTestType: return evDCTestType; break;
    case ProgramData::Levels_ColumnType::VIType: return evDCRefType; break;
    case ProgramData::Levels_ColumnType::CalibrationType: return evCalibrationType; break;
    case ProgramData::Levels_ColumnType::SerDesType: return evSerDesType; break;
    }
    // shouldn't happen, we have all cases covered
    return evDigitalType;
}

// Each column type has it's own set of parameters. Currently we are stoing them by name.
// This function dereferences the name using the correnct enum and changes the enum index to an int.
// This index of the parameter enum is what gets passed to the levels column BaseSymbol object
int paramNameToEnumIndex(ProgramData::Levels_ColumnType columnType, const std::string& name)
{
    switch (columnType)
    {
    case ProgramData::Levels_ColumnType::DigitalType: return (int)ProgramData::from_string<ProgramData::EVLevelsColumnDigitalType>(name);
    case ProgramData::Levels_ColumnType::SeqPowerType: return (int)ProgramData::from_string<ProgramData::EVLevelsColumnSeqPowerType>(name);
    case ProgramData::Levels_ColumnType::DCTestType: return (int)ProgramData::from_string<ProgramData::EVLevelsColumnDCTestType>(name);
    case ProgramData::Levels_ColumnType::VIType: return (int)ProgramData::from_string<ProgramData::EVLevelsColumnDCRefType>(name);
    case ProgramData::Levels_ColumnType::CalibrationType: return (int)ProgramData::from_string<ProgramData::EVLevelsColumnCalibrationType>(name);
    case ProgramData::Levels_ColumnType::SerDesType: return (int)ProgramData::from_string<ProgramData::EVLevelsColumnSerdesType>(name);
    }
    return -1;
}

std::string paramIndexToEnumName(ProgramData::Levels_ColumnType columnType, int index)
{
    switch (columnType)
    {
    case ProgramData::Levels_ColumnType::DigitalType: return ProgramData::to_string(static_cast<ProgramData::EVLevelsColumnDigitalType>(index));
    case ProgramData::Levels_ColumnType::SeqPowerType: return ProgramData::to_string(static_cast<ProgramData::EVLevelsColumnSeqPowerType>(index));
    case ProgramData::Levels_ColumnType::DCTestType: return ProgramData::to_string(static_cast<ProgramData::EVLevelsColumnDCTestType>(index));
    case ProgramData::Levels_ColumnType::VIType: return ProgramData::to_string(static_cast<ProgramData::EVLevelsColumnDCRefType>(index));
    case ProgramData::Levels_ColumnType::CalibrationType: return ProgramData::to_string(static_cast<ProgramData::EVLevelsColumnCalibrationType>(index));
    case ProgramData::Levels_ColumnType::SerDesType: return ProgramData::to_string(static_cast<ProgramData::EVLevelsColumnSerdesType>(index));
    }
    return "";
}

void LoadLevels_Column(Levels* level, int index, const ProgramData::Levels_Column& programDataLevels_Column)
{
    if (programDataLevels_Column.type)
        level->InsertColumn(index, convert(*programDataLevels_Column.type));
    else
        throw std::runtime_error(string(__FUNCTION__) + " levels column type not specified.");

    if (programDataLevels_Column.title)
        level->ChangeColumn(index, programDataLevels_Column.title->c_str());

    if (programDataLevels_Column.group)
    {
        Expr* expr = level->GetColumnExprPtr(index);
        LoadExpression(expr, *programDataLevels_Column.group);
    }

    for (auto parameter : programDataLevels_Column.parameters)
    {
        if (!parameter)
            continue;
        int parameterIndex = paramNameToEnumIndex(*programDataLevels_Column.type, parameter->name->c_str());
        level->SetCell(index, parameterIndex, parameter->value->inputString ? parameter->value->inputString->c_str() : "");
    }

    if (programDataLevels_Column.stepSize)
    {
        Expr* expr = level->get_StepSizeExpr(index);
        LoadExpression(expr, *programDataLevels_Column.stepSize);
    }

    if (programDataLevels_Column.stepDelay)
    {
        Expr* expr = level->get_StepDelayExpr(index);
        LoadExpression(expr, *programDataLevels_Column.stepDelay);
    }
}

void BaseSymbolLoadVisitor::visit(const ProgramData::Levels& programDataLevels)
{
    if (object->GetType() != EV_LEVELS)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    Levels* levels = static_cast<Levels*>(object);
    if (levels == nullptr || levels->IsLoaded())
        return;

    levels->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataLevels, levels);

    if (programDataLevels.alwaysExec && programDataLevels.alwaysExec->inputString)
        levels->SetAlwaysExec(programDataLevels.alwaysExec->inputString->c_str());
    else
        levels->SetAlwaysExec("TRUE"); // If AlwaysExec is not in .una, initialize it to true

    // since the column index is specified in the syntax, it's possible that they could be out of order
    // with missing or duplicate columns. I don't know if that really happens, but the legacy code handled it
    // so first lets sort the columns to get them in the right order.
    auto levelsColumns = programDataLevels.columns;
    sort(levelsColumns.begin(), levelsColumns.end(),
         [](const ProgramData::Field<ProgramData::Levels_Column>& cola, const ProgramData::Field<ProgramData::Levels_Column>& colb) { return cola && colb && cola->number.value_or(-1) < colb->number.value_or(-1); });
    int      currentColumn  = 0;
    int      insertionCount = 0;
    set<int> insertedColumns;
    for (auto col : levelsColumns)
    {
        if (!col)
            continue;
        int number = *col->number;
        // if there are duplicate column indices, they shift everything one to the right
        if (insertedColumns.count(number)) // we already did this one
            ++insertionCount;              // add one to every column index after this
        insertedColumns.insert(number);
        int newIndex = number + insertionCount;
        LoadLevels_Column(levels, newIndex, *col);
    }
}

ProgramData::Levels_Column GetLevels_Column(LevelsColumn* col)
{
    ProgramData::Levels_Column rval;

    //
    // convert the BaseSymbol LevelsColumnType to the ProgramData version
    rval.type         = convert(col->GetColumnType());
    const char* title = col->GetTitle();
    if (title && title[0])
        rval.title = title;

    const Expr* expr = col->GetPinGroupExprPtr();
    if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        rval.group = GetExpression(expr);

    int num_of_cells = col->NumLabels() + 1;
    for (int ii = 0; ii < num_of_cells; ii++)
    {
        const Expr* cell = col->GetCell(ii);
        if (cell != NULL)
        {
            if (!cell->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            {
                ProgramData::Levels_Parameter param;
                param.name  = paramIndexToEnumName(convert(col->GetColumnType()), ii);
                param.value = GetExpression(cell);
                rval.parameters.push_back(param);
            }
        }
    }
    Expr* stepSizeExpr = col->get_StepSizeExpr();
    if (stepSizeExpr)
        rval.stepSize = GetExpression(stepSizeExpr);

    Expr* StepDelayExpr = col->get_StepDelayExpr();
    if (StepDelayExpr)
        rval.stepDelay = GetExpression(col->get_StepDelayExpr());

    return rval;
};

std::shared_ptr<ProgramData::Levels> GetLevels(const BaseSymbol* object)
{
    tr_check_shm_sem_c                   CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::Levels> rval = std::shared_ptr<ProgramData::Levels>(new ProgramData::Levels());

    // verify passed in object is levels
    if (!object || object->GetType() != EV_LEVELS)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const Levels* levels = static_cast<const Levels*>(object);
    const Expr*   ee     = levels->GetAlwaysExecExpr();
    if (ee != nullptr)
        rval->alwaysExec = GetExpression(ee);

    int num_of_cols = const_cast<Levels*>(levels)->GetNumOfColumns();
    for (int ii = 0; ii < num_of_cols; ii++)
    {
        LevelsColumn* col = const_cast<Levels*>(levels)->GetColumn(ii);
        // There is a possibility that you can have column indexes that go from [0, 1, 3]
        // because of this, if column is null, simply continue on to the next column
        if (col == nullptr)
            continue;

        ProgramData::Levels_Column column = GetLevels_Column(col);
        column.number                     = ii;
        rval->columns.push_back(column);
    }
    return rval;
}
#ifdef LEGACY_ASCII

/////////////////////////////////////////////////////////////////////////////////////
// Legacy Load/Save code
// #include "CodedString.hxx"
#include <stdio.h>
#include "aio.hxx"
#include "aio.tab.h"
// #include "CodedString.hxx"

int EVA_LevelsColumn::
    NumValidColumns() const
{
    if (GetColType() != MAX_LEVELS_COL_TYPE)
    {
		return (1);
	}
    else
    {
		int return_value = 0;
        for (int type = (int)evCalibrationType; type >= (int)evDigitalType; type--)
        {
            int col_type = type;
            if (IsColumnTypeFound(col_type) == TRUE)
            {
				return_value++;
			}
		}
		return (return_value);
	}
}

boolean EVA_LevelsColumn::
    IsColumnTypeFound(int col_type) const
{
    if (GetColType() != col_type)
    {
		return (ColumnTypeFound[(int)col_type] == TRUE);
	}
	return TRUE;
}

int EVA_LevelsColumn::
    GetDefaultColType()
{
    int ret_value = GetColType();
    if (ret_value != MAX_LEVELS_COL_TYPE)
    {
        return ret_value;
    }
    Loadboard* lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
	// Findout about the ColumnType from the PinGroup expression
    if ((Group != NULL) && (lb != NULL))
    {
		// Allocate new expression in order to covert EVA_Expr to Expr object
		// in order to get the pgid out of it.
        Expr* expr = new (BASE_SHMINFO) Expr();
        tr_assert(expr != NULL);
        Group->Load(expr);
        EV_Pgid pgid = expr->GetPgid();
        if (pgid.Valid())
        {
			int num_pins = pgid.NumPins();
            for (int ii = 0; ((ii < num_pins) && (ret_value == MAX_LEVELS_COL_TYPE)); ii++)
            {
				// What to do with this Pin??? Help!!!
				// Need to get the current active AdapterBoard object and get information about this pin
				EV_Pgid pin  = pgid.GetPgid(ii);
                if ((pin != EV_Pgid::NIL) && (pin.IsPin()))
                {
                    PackagePin* package_pin = lb->GetPin(pin);
                    if (package_pin != NULL)
                    {
                        EVO_PinType* pt = (EVO_PinType*)(package_pin->GetPinTypePtr());
                        if (pt != NULL)
                        {
                            ev_RTLS_pin_type pin_type = pt->GetType();
                            switch (pin_type)
                            {
							case POWER_PIN:
							case GROUND_PIN:
								ret_value = evPowerType;
								break;
							case SERDES_PIN:
							        ret_value = evSerDesType;
								break;
							case NORMAL_PIN:
							default:	// For any other type, consider it as DigitalType pin.
								ret_value = evDigitalType;
								break;
							}
						}
					}
				}
			}
		}
		// Release the temp. expression created
		delete expr;
	}
	// If still not determined, which type of LevelsColumn it is,
	// go through all Columns to find which has max number of entries defined.
    if (ret_value == MAX_LEVELS_COL_TYPE)
    {
		int NumParamDefined[MAX_LEVELS_COL_TYPE];
		// Findout from current context, first valid ColumnType
		int jj = 0;
        for (jj = (int)evDigitalType; jj < (int)MAX_LEVELS_COL_TYPE; jj++)
        {
			NumParamDefined[jj] = 0;
            for (int ii = 0; ii < NUM_OF_LEVELS_PARMS; ii++)
            {
                if (Reg[ii][jj] != NULL)
                {
					NumParamDefined[jj]++;
				}
			}
		}
		int max_param_per_type = -1;
        for (jj = (int)evDigitalType; jj < (int)MAX_LEVELS_COL_TYPE; jj++)
        {
            if (NumParamDefined[jj] > max_param_per_type)
            {
				max_param_per_type = NumParamDefined[jj];
                ret_value          = jj;
			}
		}
	}
	// Enough of trying to be good and find LevelsColumnType. Hardcode it to DigitalType.
    if (ret_value == MAX_LEVELS_COL_TYPE)
    {
		ret_value = evDigitalType;
	}
	return ret_value;
}

void EVA_Levels::
    InsertLevelsColumn(Levels* level, int ii, int where, int col_type)
{
    level->InsertColumn(where, (LevelsColumnType)col_type);
    const char* orig_col_title = Col[ii]->GetTitle();
    EV_String   new_col_title(orig_col_title);
    if (new_col_title != NULL)
    {
		boolean lFreeTitleMemory = FALSE;
		// Need to change the title name only if there are more than one columns due to splitting
        if ((Col[ii]->NumValidColumns() > 1) && (col_type != evDigitalType))
        {
            switch (col_type)
            {
			case evCalibrationType:
                new_col_title.sprintf("%s__%s", orig_col_title, "evCal");
				break;
			case evPowerType:
                new_col_title.sprintf("%s__%s", orig_col_title, "evPS");
				break;
			case evSerDesType:
                new_col_title.sprintf("%s__%s", orig_col_title, "evSerdes");
				break;
			default:
                new_col_title.sprintf("%s__%s", orig_col_title, "Invalid");
				break;
			}
		}
        TR_DEBUG1(EV_OBJLOAD, BIT_15, FALSE, "\t\t\tSetting Title to %s", new_col_title.getSafeString());
        level->ChangeColumn(where, new_col_title);
	}
    EVA_Expr* group = Col[ii]->GetGroup();
    if (group != NULL)
    {
        Expr* expr = level->GetColumnExprPtr(where);
        tr_assert(expr != NULL);
        TR_DEBUG0(EV_OBJLOAD, BIT_15, FALSE, "\t\t\tSetting Group");
        group->Load(expr);
    }
    for (int jj = NUM_OF_LEVELS_PARMS - 1; jj >= 0; jj--)
    {
        EVA_Expr* reg = Col[ii]->GetReg(jj, col_type);
        if (reg != NULL)
        {
            TR_DEBUG1(EV_OBJLOAD, BIT_15, FALSE, "\t\t\tSetting Register %d", jj);
            level->SetCell(where, jj, reg->GetString());
		}
	}

	EVA_Expr* step_size = Col[ii]->get_StepSize();
    if (step_size)
	{
        Expr* expr = level->get_StepSizeExpr(where);
        if (expr)
            step_size->Load(expr);
	}

	EVA_Expr* step_delay = Col[ii]->get_StepDelay();
    if (step_delay)
	{
        Expr* expr = level->get_StepDelayExpr(where);
        if (expr)
            step_delay->Load(expr);
    }
}


struct SplittedColumnsInfo
{
	int col_number;
	int additional_column_added;
};

boolean EVA_Levels::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);
    TR_DEBUG0(EV_OBJLOAD, BIT_12, FALSE, "ENTER EVA_Levels::Load()");
	if (GetShmAddr() != NULL)
		return TRUE;

    Levels* level = NULL;

    if (GetName() != NULL)
    {
        Levels* an_obj = (Levels*)TR_FindSymbol(GetName(), GetObjType());
        if (an_obj == NULL)
            return FALSE;

           boolean request = FALSE;
           boolean overlay = FALSE;
           InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
           {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) Levels(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
           } // if request overlay and do overlay

        if (iov)
            delete iov;
           an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
           an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
           level = an_obj;
	}
    else
    {
        TR_DEBUG0(EV_OBJLOAD, BIT_13, FALSE, "\tMaking new Levels");
        level = new (BASE_SHMINFO) Levels();
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tNew name is %s", GetName());
    }
    tr_assert(level != NULL);
	SetShmAddr(level);

	if (GetAioPath() != NULL)
        level->PutAioPathName(GetAioPath());
	if (GetAioFile() != NULL)
        level->PutAioFileName(GetAioFile());

	CodedString	buf;
    if (GetComment() != NULL)
    {
        TR_DEBUG1(EV_OBJLOAD, BIT_13, FALSE, "\tPuting in comment %s", GetComment());
        level->PutComment(buf.GetDecodeString(GetComment()));
    }

    if (GetFlavorFilter() != NULL)
        level->PutFlavorFilter(GetFlavorFilter());
    if (AlwaysExec == NULL)
        level->SetAlwaysExec("TRUE"); // If AlwaysExec is not in .una, initialize it to true
    else
    {
        Expr* ee = level->AlwaysExec.dref();
        if (ee != NULL)
            AlwaysExec->Load(ee);
        }
	// Declare SplitInfo structure which will be used to map the old column numbers from the EVA file to new ones (after splitting)
	// This structure is required since we donot want to restrict the end-user to define the levels column in order.
    struct SplittedColumnsInfo* SplitInfo = new struct SplittedColumnsInfo[last_col + 1];
    memset(SplitInfo, 0, sizeof(struct SplittedColumnsInfo) * (last_col + 1));
    TR_DEBUG0(EV_OBJLOAD, BIT_13, FALSE, "\tGoing to load the columns");
    for (int ii = 0; ii <= last_col; ii++)
    {
		int where = 0;
        if ((where = Col[ii]->GetNumber()) >= 0)
        {
			// Save the col_number before it gets modified
			SplitInfo[ii].col_number = where;
			// Findout all the columns which have been added before current column and add how many of them got splitted
            for (int sIndex = 0; sIndex < ii; sIndex++)
            {
                if (SplitInfo[sIndex].col_number < where)
                {
					where += SplitInfo[sIndex].additional_column_added;
				}
			}
		}
        else
        {
            where = level->GetNumOfColumns();
			// For columns which didn't have number specified, use current valye of NumOfColumns as their number
			SplitInfo[ii].col_number = where;
		}
        tr_assert(where >= 0);
		int columns_created = 0;
		char ColumnsCreated[200];
		ColumnsCreated[0] = '\0';
        for (int type = (int)evCalibrationType; type >= (int)evDigitalType; type--)
        {
		    /* Feature added after the split filter. Should
		       only be accessable via setting the type directly. */
            if ((type != evSeqPowerType) && (type != evDCTestType) && (type != evDCRefType))
            {
                int col_type = type;
                if (Col[ii]->IsColumnTypeFound(col_type))
                {
				columns_created++;
				// Build-up the ColumnType names for display purpose
                    if (columns_created > 1)
                    {
				    strcat(ColumnsCreated, ", ");
				}
                    strcat(ColumnsCreated, EV_NS(LevelsColumn::LevelsColumnTypeName((LevelsColumnType)col_type)));
                    TR_DEBUG2(EV_OBJLOAD, BIT_14, FALSE, "\t\tLoading Column %d of Type %s", where, EV_NS(LevelsColumn::LevelsColumnTypeName((LevelsColumnType)col_type)));
                    InsertLevelsColumn(level, ii, where, col_type);
			}
		    }
		}
		// Update the SplitInfo structure for current column processed
        if (columns_created > 1)
        {
			SplitInfo[ii].additional_column_added = columns_created - 1;
		}
        if (columns_created == 0)
        {
            int default_col_type = Col[ii]->GetDefaultColType();
            InsertLevelsColumn(level, ii, where, default_col_type);
		}
	}
	delete[] SplitInfo;
    TR_DEBUG0(EV_OBJLOAD, BIT_12, FALSE, "EXIT  EVA_Levels::Load()");
	return TRUE;
}


/*************************************************************************
	Levels object save stuff
*************************************************************************/


void LevelsColumn::
    Save(int number, FILE* file, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource KeyWord(EV_KEYWORD);
	boolean field_found = FALSE;
    int        col_type    = GetColumnType();
    if (col_type != MAX_LEVELS_COL_TYPE)
    {
        if (!field_found)
        {
            fprintf(file, "%s%s[%d] {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COLUMN)), number);
            field_found = TRUE;
        }
        fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_LEVELS_COL_TYPE)), EV_NS(LevelsColumn::LevelsColumnTypeName((LevelsColumnType)col_type)));
    }
    const char* title = GetTitle();
    if (title != NULL)
    {
        if (!field_found)
        {
            fprintf(file, "%s%s[%d] {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COLUMN)), number);
            field_found = TRUE;
        }
        if (strlen(title) > 0)
        {
            fprintf(file, "%s%s = %s;\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_TITLE)), EV_NS(title));
        }
    }
    EVO_PinGroupExpr* group = GetPinGroupExprPtr();
    if (group != NULL)
    {
        if (!group->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
            if (!field_found)
            {
                fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COLUMN)));
                field_found = TRUE;
            }
            fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_GROUP)));
            group->Save(file);
        }
    }

    if (col_type != MAX_LEVELS_COL_TYPE)
    {
        EVResource evr((EVResource::EVResourceTypes)col_type);
        int        num_of_cells = Cell.LargestDefined() + 1;

        for (int ii = 0; ii < num_of_cells; ii++)
        {
            Expr* cell = Cell[ii].dref();

            if (cell != NULL)
            {
                if (!cell->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                {
                    if (!field_found)
                    {
                        fprintf(file, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COLUMN)));
                        field_found = TRUE;
                    }
                    fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(evr.GetResourceLabel(ii)));
                    cell->Save(file);
				}
			}
		}
	}

	const Expr* expr = get_StepSizeExpr();
    if (expr)
	{
        if (!field_found)
            fprintf(file, "%s%s {\n", EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_COLUMN)));
        field_found = TRUE;
        fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_SIZE)));
        expr->Save(file);
	}

	expr = get_StepDelayExpr();
    if (expr)
	{
        if (!field_found)
            fprintf(file, "%s%s {\n", EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_COLUMN)));
        field_found = TRUE;
        fprintf(file, "%s%s = ", EV_NS(Indent(indent + 1)),
                EV_NS(MAKE_KEYWORD(EVA_DELAY)));
        expr->Save(file);
	}

	if (field_found)
        fprintf(file, "%s}\n", EV_NS(Indent(indent)));
}


void Levels::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource  KeyWord(EV_KEYWORD);
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
      return;

    /* second, save the specific object's fields */

    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));
	CodedString	buf;
    const char* comment = BaseSymbol::GetComment();
	if (comment != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
			EV_NS(buf.GetEncodeString(comment)));
	if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));
    Expr* ee = AlwaysExec.dref();
    if (ee != NULL)
    {
        fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(UNA_ALWAYS_EXEC)));
        ee->Save(obj_file_ptr);
    }
    int num_of_cols = Column.LargestDefined() + 1;
    for (int ii = 0; ii < num_of_cols; ii++)
    {
        LevelsColumn* lc = Column[ii].dref();
		if (lc != NULL)
            lc->Save(ii, obj_file_ptr, indent + 1);
	}
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif
