#include "ObjectListModel.h"
#include "idl/CommonInterface.h"        // for LTXC::UBI::UBIReference
#include <QDebug>
#include <sstream>

using namespace std;
using namespace LTXC::UBI;

//
// This implements QAbstractListModel for our data
ObjectListModel::ObjectListModel(QObject* parent)
    : QAbstractListModel(parent)
{
}

// Destructor
ObjectListModel::~ObjectListModel()
{
}

//
// Define some custom operators for the updateAndEmitSignals function
bool operator==(const UBIReference& a, const UBIReference& b)
{
    return (a.object == b.object && a.name == b.name);
}

template <class T>
bool operator==(const std::vector<T>& a, const std::vector<T>& b)
{
    if (a.size() != b.size())
        return false;
    for (auto iter = a.begin(), iter2 = b.begin();
         iter != a.end() && iter2 != b.end();
         ++iter, ++iter2)
        if (!(*iter == *iter2))
            return false;
    return true;
}

template <class T>
bool operator!=(const std::vector<T>& a, const std::vector<T>& b)
{
    return (!operator==(a, b));
}

//
// This function compares the two input arrays and makes the first array (the previous data)
// match the second array (the new data) and emits appropriate signals to the Qt framework
// so that it can appropriately update the GUI display
template <class T>
void ObjectListModel::updateAndEmitSignals(std::vector<T>& data, const std::vector<T>& newData, const QModelIndex& parent)
{
    ostringstream errorDebug;
    int           newRowIndex = 0, rowIndex = 0;
    size_t        newRowCount = newData.size();
    while (newRowIndex < newRowCount || rowIndex < data.size())
    {
        // we have reached the end of the new data, delete the rest of the old data
        if (newRowIndex == newRowCount)
        {
            errorDebug << "a delete rows " << rowIndex << " - " << data.size() << endl;
            emit beginRemoveRows(parent, rowIndex, (int)data.size() - 1);
            data.erase(data.begin() + rowIndex, data.end());
            emit endRemoveRows();
        }
        // we have reached the end of the old data, insert the rest of the new data
        else if (rowIndex == data.size())
        {
            int additionalRows = (int)newRowCount - newRowIndex;
            errorDebug << "a insert rows " << rowIndex << " - " << (rowIndex + additionalRows - 1) << endl;
            emit beginInsertRows(parent, rowIndex, rowIndex + additionalRows - 1);
            data.insert(data.end(), newData.begin() + newRowIndex, newData.end());
            emit endInsertRows();
        }
        // if the items are the same, just advance one
        else if (data[rowIndex] == newData[newRowIndex])
        {
            ++rowIndex;
            ++newRowIndex;
        }
        // the two items are different
        else
        {
            // see if the newItem shows up later in the old list
            // (i.e. items have been deleted)
            for (int iter = rowIndex + 1; iter < data.size(); ++iter)
            {
                if (data[iter] == newData[newRowIndex])
                {
                    errorDebug << "b remove rows " << rowIndex << " - " << (iter - 1) << endl;
                    emit beginRemoveRows(parent, rowIndex, iter - 1);
                    data.erase(data.begin() + rowIndex, data.begin() + iter);
                    emit endRemoveRows();
                    break;
                }
            }
            if (data[rowIndex] == newData[newRowIndex])
                continue;

            // see if the oldItem shows up later in the new list
            // (i.e. items have been added)
            for (int iter = newRowIndex + 1; iter < newRowCount; ++iter)
                if (data[rowIndex] == newData[iter])
                {
                    auto insertPosition  = data.begin() + rowIndex;
                    auto insertDataStart = newData.begin() + newRowIndex;
                    auto insertDataEnd   = newData.begin() + iter;
                    emit beginInsertRows(parent, rowIndex, rowIndex + iter - newRowIndex - 1);
                    errorDebug << "inserting " << insertDataStart->name
                               << " - " << insertDataEnd->name << " before " << insertPosition->name << endl;
                    errorDebug << "emit insert rows " << rowIndex << " - " << (rowIndex + iter - newRowIndex - 1) << endl;
                    data.insert(insertPosition, insertDataStart, insertDataEnd);
                    emit endInsertRows();
                    rowIndex = newRowIndex = iter;
                    break;
                }

            if (data[rowIndex] == newData[newRowIndex])
                continue;

            // If we are here, the two items are just differnt
            data[rowIndex] = newData[newRowIndex];
            errorDebug << "data changed " << rowIndex << endl;
            emit dataChanged(index(rowIndex, 0, parent), index(rowIndex, 0, parent));
        }
    }
    // output debug information if the two arrays don't match
    // This is just some unit testing in case there are bugs in
    // this function.
    if (data != newData)
    {
        if (data != newData)
            cout << __FUNCTION__ << " data and newData don't match" << endl
                 << "data:" << endl;
        cout << errorDebug.str();

        int index = 0;
        for (auto iter = data.begin(); iter != data.end(); ++iter)
            cout << "[" << index++ << "] " << iter->name << endl;
        cout << endl
             << "newData:" << endl;
        index = 0;
        for (auto iter = newData.begin(); iter != newData.end(); ++iter)
            cout << "[" << index++ << "] " << iter->name << endl;
        cout << endl;
    }
}

// Callback to apply new data to the model
void ObjectListModel::slotSetData(unsigned int , std::vector<LTXC::UBI::UBIReference> const& newData)
{
    updateAndEmitSignals(m_data, newData, QModelIndex());
}

void ObjectListModel::slotSetTypeName(unsigned int , const QString& typeName)
{
    m_typeName = typeName;
}

// Overide of QAbstractListModel::rowCount
int ObjectListModel::rowCount(const QModelIndex& ) const
{
    return (int)m_data.size();
}

// Override of QAbstractListModel::data
QVariant ObjectListModel::data(const QModelIndex& index, int role) const
{
    if (role == Qt::DisplayRole && index.row() < m_data.size())
    {
        return m_data[index.row()].name.c_str();
    }
    return QVariant();
}

//
// Add a new type to monitor
void ObjectListModel::setType(uint32_t type)
{
    m_type = type;
}
