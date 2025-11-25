#pragma once

/// \file
/// \brief Example Plugin main GUI
/// \ingroup PluginExample

#include "uipc/lib/UipcObject.h"        // for LTXC::Uipc::Object
#include "forms/PluginExample_ui.h"     // for Ui_PluginExample
#include "idl/CommonInterface.h"        // for LTXC::UBI::UBIReference
#include <QWidget>
#include <QPointer>
#include <QThread>

class PatternSetupPinModesTreeModel;
class PatternSetupGetData;
class ObjectListModel;
class BaseSymbolLookupGetData;
class ComboBoxItemDelegate;

///
/// This is the GUI object for the PluginExample
class PinModes : public QWidget, public Ui_PluginExample
{
    Q_OBJECT

public:
    PinModes(const QString& organizationName, const QString& panelName, QWidget* parent);
    virtual ~PinModes();

    // Setup tester communications
    void connectToTester(std::shared_ptr<LTXC::Uipc::RemoteServer> remoteServer); // initialize the getData thread to establish communications
    void disconnectFromTester();
    
    // Update icons (if any) when the color theme changes
    void setWindowIcons(bool useDarkIcons);
    // Select the object to be displayed by this GUI
    void setObject(const LTXC::UBI::UBIReference& ref);

signals:
    // Tell the getData thread to get the given object and also
    // subscribe to events concerning that object
    void signalGetAndSubscribe(const LTXC::Uipc::Object& reference);
    void signalGetTypeAndSubscribe(unsigned int typeId);
    void signalGetPinModesColumnHeaders();
    void signalGetPinModeSelections();

public slots:
    
private:
    void initializeGetDataThread(); // initialize the getData object and thread
    void restoreSettings(int num);  // restore user settings
    void saveSettings(int num);     // save user settings

    LTXC::UBI::UBIReference        m_objectReference;
    PatternSetupPinModesTreeModel* m_treeModel;        // The data container and model for tree view
    ObjectListModel*               m_listModel;
    QPointer<PatternSetupGetData>  m_getData;          // The communications object
    QPointer<BaseSymbolLookupGetData> m_baseSymbolLookupGetData;
    QThread                        m_getDataThread;    // The communications thread
    QString                        m_organizationName; // for save/load settings
    QString                        m_panelName;

    QPointer<ComboBoxItemDelegate> m_cbd;
};
