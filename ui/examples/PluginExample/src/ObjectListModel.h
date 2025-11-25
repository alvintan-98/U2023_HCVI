#pragma once
#include <QAbstractListModel>

namespace LTXC { namespace UBI { struct UBIReference; }}
//
// This is an abstract list model
class ObjectListModel : public QAbstractListModel
{
    Q_OBJECT

signals:

public slots:
    // slot for signals from the communications object
    void slotSetData(unsigned int type, std::vector<LTXC::UBI::UBIReference> const& newData);
    void slotSetTypeName(unsigned int type, const QString& typeName);

public:
    ObjectListModel(QObject* parent = NULL);
    ~ObjectListModel();

    // Add a new type to the browser
    void setType(uint32_t type);

    // The model API inherited from QAbstractItemModel
    virtual int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    virtual QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;

private:
    template <class T>
    void updateAndEmitSignals(std::vector<T>& data, const std::vector<T>& newData, const QModelIndex& parent);

    // This array defines the list of types being displayed and the order in which
    // they appear in the model
    uint32_t m_type;
    // This is the cached data that we are displaying, a list of objects per type
    std::vector<LTXC::UBI::UBIReference> m_data;
    QString m_typeName;
};
