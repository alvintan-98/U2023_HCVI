#pragma once

#include <QStyledItemDelegate>
#include "idl/PatternSetupInterface.h" // for LTXC::UBI::AllPinModesData
#include "components/Spreadsheet/XAbstractItemModel.h"

//
// This is an edit box that gets placed in any cell of the spreadsheet that the user selects.
class ComboBoxItemDelegate : public QStyledItemDelegate
{
    Q_OBJECT
 
public slots:
    void slotApplyPinModeSelections(const QMap<int, QStringList>& selections);

public:
    ComboBoxItemDelegate(QObject* parent=0);
    virtual ~ComboBoxItemDelegate();

    QWidget* createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const;
    void setEditorData(QWidget* editor, const QModelIndex& index) const;
    void setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const;

private:
    QMap<int, QStringList> m_selections;
};

//
// QAbstractItemModel implementation for displaying the PatternSetup Pin Modes
class PatternSetupPinModesTreeModel : public LTXC::QT::XAbstractItemModel
{
    Q_OBJECT
public:

signals:
    void signalSetPinModesRowCell(int row, int subRow, int col, QString value);
    void signalResizeColumnToContents(int column);

public slots:
    void slotApplyNewData(const LTXC::Uipc::Object& object, const LTXC::UBI::AllPinModesData& newData);
    void slotApplyPinModesColumnHeaders(const QStringList& columnHeaders);
    void slotSetObject(const LTXC::UBI::UBIReference& ref); // Select displayed object

public:
    static const quint32 NO_PARENT = 0xffff; // special flag for the internalId of a QModelIndex

    PatternSetupPinModesTreeModel(QUndoStack* undoStack = Q_NULLPTR, QObject *parent = Q_NULLPTR);
    PatternSetupPinModesTreeModel(const PatternSetupPinModesTreeModel& other); // copy constructor
    ~PatternSetupPinModesTreeModel();

    // QAbstractItemModel function overrides
    virtual int rowCount(const QModelIndex & parent = QModelIndex()) const override;
    virtual int columnCount(const QModelIndex & parent = QModelIndex()) const override;
    virtual Qt::ItemFlags flags(const QModelIndex &index) const override;
    virtual QModelIndex index(int row, int column,
                      const QModelIndex &parent = QModelIndex()) const override;
    virtual QModelIndex parent(const QModelIndex &index) const override;
    virtual QVariant data(const QModelIndex & index, int role = Qt::DisplayRole) const override;
    virtual QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    virtual bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
    virtual bool isSameRow(const QModelIndex& index, const QModelIndex& oldIndex) override;

private:
    // Helper functions, the PinModes rows are stored as a flag array, but there are
    // actually rows and subrows. These functions help convert back and forth
    QModelIndex index(int row, int subRow, int column);
    void convertPhysicalRow (int physicalRow, int &row, int &subrow) const;
    void convertSubRow (int row, int subrow, int& physicalRow) const;

    LTXC::UBI::AllPinModesData m_data; // the data to be displayed in the table
    QStringList m_columnHeaders;
    LTXC::UBI::UBIReference m_object;  // the displayed object
};
