#include "PinModes.h"
#include "color_themes/ColorThemeManager.h"
#include "PatternSetupPinModesTreeModel.h"
#include "uipc_qt_wrappers/PatternSetupGetData.h"
#include "idl/CommonInterface.h"        // for LTXC::UBI::UBIReference
#include "idl/PatternSetupInterface.h"
#include "ObjectListModel.h"
#include "uipc_qt_wrappers/BaseSymbolLookupGetData.h"
#include "components/Spreadsheet/XAbstractItemModel.h"
#include <QtWidgets/QtWidgets>
#include <vector>
#include "general/Profile.h"
using namespace std;



using namespace std;

PinModes::PinModes(const QString& organizationName, const QString& panelName, QWidget* parent)
    : QWidget(parent)
    , m_organizationName(organizationName)
    , m_panelName(panelName)
{
    setupUi(this); // initialize the Qt gui
    //
    // setup pin modes model
    m_treeModel = new PatternSetupPinModesTreeModel();
    m_treeView->setModel(m_treeModel);
    m_treeView->setFormulaBar(m_formulaBar);
    m_treeView->setExpressionDisplayTypeComboBox(m_expressionDisplayTypeComboBox);
        
    m_cbd = new ComboBoxItemDelegate(m_treeModel);
    m_treeView->setItemDelegate(m_cbd);
    m_listModel = new ObjectListModel();
    m_objectSelectComboBox->setModel(m_listModel);

    ProfileTime::addShortcut(this);
    restoreSettings(0);
}

PinModes::~PinModes()
{
    saveSettings(0);
    m_getDataThread.exit();
}

void PinModes::restoreSettings(int num)
{
    QSettings settings(m_organizationName, m_panelName);
    if (settings.contains("geometry"))
        restoreGeometry(settings.value("geometry" + QString::number(num)).toByteArray());
}

void PinModes::saveSettings(int num)
{
    QSettings settings(m_organizationName, m_panelName);
    settings.setValue("geometry" + QString::number(num), saveGeometry());
}

//
// Create the getData thread and hook up its signals and slots
void PinModes::connectToTester(std::shared_ptr<LTXC::Uipc::RemoteServer> remoteServer)
{
    // only start the thread if it's not already running
    if (!m_getDataThread.isRunning() && remoteServer)
    {
        // Register std::vector<LTXC::UBI::UBIReference> so that Qt will let us pass it as a parameter to a signal
        qRegisterMetaType<std::vector<LTXC::UBI::UBIReference> >("std::vector<LTXC::UBI::UBIReference>");
        qRegisterMetaType<LTXC::UBI::UBIReference>("LTXC::UBI::UBIReference");
        qRegisterMetaType<QMap<int, QStringList>>("QMap<int, QStringList>");
        
        //
        // Instantiate communications class and move it into its own thread
        m_getData = new PatternSetupGetData(*remoteServer);
        m_getData->moveToThread(&m_getDataThread);

        m_baseSymbolLookupGetData = new BaseSymbolLookupGetData(*remoteServer);
        m_baseSymbolLookupGetData->moveToThread(&m_getDataThread);

        // Begin communications thread
        m_getDataThread.start();

        // Connect signals and slots
        connect(this, &PinModes::signalGetAndSubscribe, m_getData.data(), &PatternSetupGetData::slotGetAndSubscribe);
        connect(this, &PinModes::signalGetPinModesColumnHeaders, m_getData.data(), &PatternSetupGetData::slotGetPinModesColumnHeaders);
        connect(this, &PinModes::signalGetPinModeSelections, m_getData.data(), &PatternSetupGetData::slotGetPinModeSelections);
        connect(m_treeModel, &PatternSetupPinModesTreeModel::signalSetPinModesRowCell, m_getData.data(), &PatternSetupGetData::slotSetPinModesRowCell);
        connect(m_getData.data(), &PatternSetupGetData::signalApplyNewData, m_treeModel, &PatternSetupPinModesTreeModel::slotApplyNewData);
        connect(m_getData.data(), &PatternSetupGetData::signalApplyPinModesColumnHeaders, m_treeModel, &PatternSetupPinModesTreeModel::slotApplyPinModesColumnHeaders);
        connect(m_getData.data(), &PatternSetupGetData::signalApplyPinModeSelections, m_cbd.data(), &ComboBoxItemDelegate::slotApplyPinModeSelections);
        connect(m_treeModel, &PatternSetupPinModesTreeModel::signalResizeColumnToContents, m_treeView, &LTXC::QT::XTreeView::resizeColumnToContents);
        
        connect(this, &PinModes::signalGetTypeAndSubscribe, m_baseSymbolLookupGetData.data(), &BaseSymbolLookupGetData::slotGetAndSubscribe);
        connect(m_baseSymbolLookupGetData.data(), &BaseSymbolLookupGetData::signalSetData, m_listModel, &ObjectListModel::slotSetData);
        connect(m_baseSymbolLookupGetData.data(), &BaseSymbolLookupGetData::signalSetTypeName, m_listModel, &ObjectListModel::slotSetTypeName);

        connect(&m_getDataThread, &QThread::finished, m_getData.data(), &QObject::deleteLater);
        connect(&m_getDataThread, &QThread::finished, m_baseSymbolLookupGetData.data(), &QObject::deleteLater);
    }
    emit signalGetPinModesColumnHeaders();
    emit signalGetPinModeSelections();
    emit signalGetTypeAndSubscribe((unsigned int)LTXC::UBI::UBIPatternSetup::uipcClassId);

    // If we already have a selected object, fetch it.
    if (m_objectReference.object)
        emit signalGetAndSubscribe(m_objectReference.object);
}

void PinModes::disconnectFromTester()
{
    m_getDataThread.exit();
}

void PinModes::setObject(const LTXC::UBI::UBIReference& ref)
{
    m_objectReference = ref;
    m_treeModel->slotSetObject(m_objectReference);

    emit signalGetAndSubscribe(ref.object);
}

    