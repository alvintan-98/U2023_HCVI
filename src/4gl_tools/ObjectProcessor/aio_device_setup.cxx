#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/DeviceSetup.h"
#include "UNO_DeviceSetup.h"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetDeviceSetup function (which takes a DeviceSetup BaseSymbol object as input and
// outputs a ProgramData::DeviceSetup object) with the central dispatcher.
std::shared_ptr<ProgramData::DeviceSetup> GetDeviceSetup(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerDeviceSetup(EV_DEVICE_SETUP, GetDeviceSetup);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::DeviceSetup& programDataObject)
{
    if (object->GetType() != EV_DEVICE_SETUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    if (object->IsLoaded())
        return;

    UNO_DeviceSetup* setup = static_cast<UNO_DeviceSetup*>(object);
    setup->SetLoaded();
    LoadBaseSymbol(programDataObject, setup);

    int idx = 0;
    for (auto& row : programDataObject.rows)
    {
        if (!row || !row->tag)
            continue;

        setup->insertRow();
        setup->setCell(idx, UNO_DeviceSetupRowField::Tag, *row->tag);
        if (row->task)
            setup->setCell(idx, UNO_DeviceSetupRowField::Task, *row->task);
        if (row->comment)
            setup->setCell(idx, UNO_DeviceSetupRowField::Comment, *row->comment);
        if (row->pins)
            LoadExpression(setup->createRowPinsExpr(idx), *row->pins);
        if (row->value)
        {
            LoadExpression(setup->createRowValueExpr(idx), *row->value);
            setup->processRowObject(idx); // for DeviceSetup task
        }
        ++idx;
    }
}

std::shared_ptr<ProgramData::DeviceSetup> GetDeviceSetup(const BaseSymbol* object)
{
    tr_check_shm_sem_c                     CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::DeviceSetup> rval = std::shared_ptr<ProgramData::DeviceSetup>(new ProgramData::DeviceSetup());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_DEVICE_SETUP)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    const UNO_DeviceSetup* setup = static_cast<const UNO_DeviceSetup*>(object);

    int numRows = setup->getNumRows();
    for (int idx = 0; idx < numRows; ++idx)
    {
        ProgramData::DeviceSetup_Row row;

        string tag = setup->getCell(idx, UNO_DeviceSetupRowField::Tag);
        if (tag.empty())
            continue;
        row.tag = tag;

        string task = setup->getCell(idx, UNO_DeviceSetupRowField::Task);
        if (!task.empty())
            row.task = task;

        string comment = setup->getCell(idx, UNO_DeviceSetupRowField::Comment);
        if (!comment.empty())
            row.comment = comment;

        Expr* pins = setup->getCellExpr(idx, UNO_DeviceSetupRowField::Pins);
        if (pins && !pins->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            row.pins = GetExpression(pins);

        Expr* value = setup->getCellExpr(idx, UNO_DeviceSetupRowField::Value);
        if (value && !value->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            row.value = GetExpression(value);

        rval->rows.push_back(row);
    }

    return rval;
}
