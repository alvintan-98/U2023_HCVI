#include "PatternSetupPinModesTreeModel.h"

#include <QBrush>
#include <sstream>
#include <memory>
#include <QComboBox>
#include "color_themes/ColorThemeManager.h"
#include <QDebug>
#include <QMimeData>
#include "general/Profile.h"

using namespace LTXC::UBI;

const int COLUMN_COUNT = 13;
using namespace std;



////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////

ComboBoxItemDelegate::ComboBoxItemDelegate(QObject* parent)
    : QStyledItemDelegate(parent)
{
}

ComboBoxItemDelegate::~ComboBoxItemDelegate()
{
}


void ComboBoxItemDelegate::slotApplyPinModeSelections(const QMap<int, QStringList>& selections)
{
    m_selections = selections;
}

QWidget* ComboBoxItemDelegate::createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const
{
     if (m_selections.contains(index.column()))
    {
        // Create the combobox and populate it
        QComboBox* cb = new QComboBox(parent);
        cb->addItems(m_selections[index.column()]);

        return cb;
    }
    return QStyledItemDelegate::createEditor(parent, option, index);
}

void ComboBoxItemDelegate::setEditorData(QWidget* editor, const QModelIndex& index) const
{
    if (QComboBox* cb = qobject_cast<QComboBox*>(editor))
    {
        // get the index of the text in the combobox that matches the current value of the itenm
        QString currentText = index.data(Qt::EditRole).toString();
        int     cbIndex     = cb->findText(currentText);
        // if it is valid, adjust the combobox
        if (cbIndex >= 0)
            cb->setCurrentIndex(cbIndex);
    }
    else
    {
        QStyledItemDelegate::setEditorData(editor, index);
    }
}


void ComboBoxItemDelegate::setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const
{
    if (QComboBox* cb = qobject_cast<QComboBox*>(editor))
        // save the current text of the combo box as the current value of the item
        model->setData(index, cb->currentText(), Qt::EditRole);
    else
        QStyledItemDelegate::setModelData(editor, model, index);
}


////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////

PatternSetupPinModesTreeModel::PatternSetupPinModesTreeModel(QUndoStack* undoStack, QObject *parent)
    : XAbstractItemModel(undoStack, parent)
{
    qRegisterMetaType<LTXC::UBI::AllPinModesData>("LTXC::UBI::AllPinModesData");
    qRegisterMetaType<LTXC::Uipc::Object>("LTXC::Uipc::Object");
}

PatternSetupPinModesTreeModel::PatternSetupPinModesTreeModel(const PatternSetupPinModesTreeModel& other)
: XAbstractItemModel(other)
, m_data(other.m_data)
, m_object(other.m_object)
{
    qRegisterMetaType<LTXC::UBI::AllPinModesData>("LTXC::UBI::AllPinModesData");
    qRegisterMetaType<LTXC::Uipc::Object>("LTXC::Uipc::Object");
}

PatternSetupPinModesTreeModel::~PatternSetupPinModesTreeModel()
{
}

bool PatternSetupPinModesTreeModel::isSameRow(const QModelIndex& index, const QModelIndex& oldIndex)
{
    // The row identity is determined by the contents of the BUSPIN column, which is column 1.
    return (index.sibling(index.row(), 1).data() == oldIndex.sibling(oldIndex.row(), 1).data());
}

void PatternSetupPinModesTreeModel::slotApplyNewData(const LTXC::Uipc::Object& object, const LTXC::UBI::AllPinModesData& newData)
{
    ProfileTime time(__FUNCTION__);
    // Make sure that the object passed in matches the object that we are supposed to be displaying
    if (object == m_object.object)
    {
        // If the name has changed, either this is a new object or we are displaying an object
        // for the first time.
        if (newData.name != m_data.name)
        {
            m_data = newData;                      // Assign new data into the model
            initialize();                          // Initialize the model by calling begin/end reset model

            // resize columns to fit
            for (int i = 0; i < COLUMN_COUNT; ++i)
                emit signalResizeColumnToContents(i);
        }
        else
        {
            PatternSetupPinModesTreeModel saveModel(*this); // construct a model from the existing data
            m_data = newData;                               // assign new data into the model
            compareAndEmitSignals (saveModel);              // compare new data to previous data and emit appropriate signals
        }
    }
}

void PatternSetupPinModesTreeModel::slotApplyPinModesColumnHeaders(const QStringList& columnHeaders)
{
    ProfileTime time(__FUNCTION__);
    m_columnHeaders = columnHeaders;

    // resize columns to fit
    for (int i = 0; i < COLUMN_COUNT; ++i)
    emit signalResizeColumnToContents(i);
}



int PatternSetupPinModesTreeModel::rowCount(const QModelIndex& index) const
{
    ProfileTime time(__FUNCTION__);
    int rval = 0;
    // this is only a 2 level tree, so if the parent is valid
    // we are in the 2nd level and there are no sub rows
    if (!index.parent().isValid())
    {
        // row is -1, this is the root of the tree
        // return the number of main rows
        if (index.row() == -1)
        {
            if (!m_data.Rows.empty())
            {
                // extra + 1 is for the magic row
                rval = m_data.Rows.back().MainRowIndx + 1 + 1;
            }
        }
        // row > -1, this is one of main rows, return the number of sub rows
        else
        {
            for (auto iter = m_data.Rows.rbegin(); iter != m_data.Rows.rend(); ++iter)
                if (iter->MainRowIndx == index.row())
                    return iter->SubRowIndx + 1;
        }
    }
    return rval;
}

int PatternSetupPinModesTreeModel::columnCount(const QModelIndex& /*parent*/) const
{
    return COLUMN_COUNT;
}

QVariant PatternSetupPinModesTreeModel::data(const QModelIndex& index, int role) const
{
    ProfileTime time(__FUNCTION__);
    if (!index.isValid())
        return QVariant();

    int row         = (index.internalId() == NO_PARENT) ? index.row() : index.internalId();
    int subRow      = (index.internalId() == NO_PARENT) ? -1 : index.row();
    int column      = index.column();
    int physicalRow = -1;
    convertSubRow(row, subRow, physicalRow);

    const vector<PinModesRow>& rows = m_data.Rows;

    if (physicalRow >= 0 && physicalRow < (int)rows.size())
    {
        if (column < (int)rows[physicalRow].Cells.size())
        {
            if (role == Qt::DisplayRole)
            {
                // Format expression contents based on the expression display type
                return expressionData(rows[physicalRow].Cells[column].CellExpr);
            }
            else if (role == Qt::ForegroundRole)
            {
                if (rows[physicalRow].Cells[column].CellStatus & LTXC::UBI::PS_CELL_NONHOMOGENEOUS)
                    return QBrush(QColor(0, 0x22, 0x88));
                else if (rows[physicalRow].Cells[column].CellStatus & LTXC::UBI::PS_CELL_USER_DEFINED)
                    return QBrush(ColorThemeManager::getInstance()->getActiveColorTheme().getTextColor());
                else
                    return QBrush(QColor(0, 0x88, 0x22));
            }
            else if (role == Qt::ToolTipRole)
            {
                return expressionToolTip(rows[physicalRow].Cells[column].CellExpr);
            }
        }
    }
    return QVariant();
}

bool PatternSetupPinModesTreeModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
    ProfileTime time(__FUNCTION__);
    if (role == Qt::EditRole)
    {
        int  row    = (index.internalId() == NO_PARENT) ? index.row() : index.internalId();
        int  subRow = (index.internalId() == NO_PARENT) ? -1 : index.row();
        emit signalSetPinModesRowCell(row, subRow, index.column(), value.toString());
        return true;
    }
    return false;
}

QVariant PatternSetupPinModesTreeModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    ProfileTime time(__FUNCTION__);
    if (role == Qt::DisplayRole)
    {
        if (orientation == Qt::Horizontal && section < m_columnHeaders.size())
            return m_columnHeaders[section];
    }
    return QVariant();
}

Qt::ItemFlags PatternSetupPinModesTreeModel::flags(const QModelIndex& index) const
{
    Qt::ItemFlags rval = XAbstractItemModel::flags(index);

    if (index.column() > 0)
        rval |= Qt::ItemIsEditable;
    return rval;
}

QModelIndex PatternSetupPinModesTreeModel::index(int row, int subRow, int column)
{
    ProfileTime time(__FUNCTION__);
    if (subRow == -1)
        return createIndex(row, column, NO_PARENT);
    else
        return createIndex(subRow, column, row);
}

QModelIndex PatternSetupPinModesTreeModel::index(int row, int column,
                                                 const QModelIndex& parent) const
{
    ProfileTime time(__FUNCTION__);
    if (parent.isValid())
        return createIndex(row, column, parent.row());
    else
        return createIndex(row, column, NO_PARENT);
}

QModelIndex PatternSetupPinModesTreeModel::parent(const QModelIndex& mi) const
{
    ProfileTime time(__FUNCTION__);
    if (mi.isValid() && mi.internalId() != NO_PARENT)
        return index((int)mi.internalId(), 0, QModelIndex());

    return QModelIndex();
}

void PatternSetupPinModesTreeModel::convertPhysicalRow(int physicalRow, int& row, int& subrow) const
{
    ProfileTime time(__FUNCTION__);
    row    = m_data.Rows[physicalRow].MainRowIndx;
    subrow = m_data.Rows[physicalRow].SubRowIndx;
}

void PatternSetupPinModesTreeModel::convertSubRow(int row, int subrow, int& physicalRow) const
{
    ProfileTime time(__FUNCTION__);
    const vector<PinModesRow>& rows = m_data.Rows;
    for (physicalRow = 0; physicalRow < (int)rows.size(); physicalRow++)
    {
        if (m_data.Rows[physicalRow].MainRowIndx == row && m_data.Rows[physicalRow].SubRowIndx == subrow)
            return;
    }
    physicalRow = -1;
}

void PatternSetupPinModesTreeModel::slotSetObject(const LTXC::UBI::UBIReference& ref)
{
    m_object = ref;
}
