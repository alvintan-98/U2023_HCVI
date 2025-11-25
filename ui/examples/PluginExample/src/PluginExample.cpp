#include "PluginExample.h"
#include "PinModes.h"
#include "general/TileInterface.h"
#include "general/WorkspaceInterface.h"
#include "idl/PatternSetupInterface.h"
#include <QDebug>
#include <QPainter>

/// \file
/// \brief Example Plugin for WorkspaceTool
/// \ingroup PluginExample
/// This is the implementation of the PluginExample class

using namespace LTXC::UBI;
using namespace std;

/**
 * Constructor / Destructor
 */
PluginExample::PluginExample()
    : m_organizationName("Xcerra")
    , m_panelName("Plugin Example")
{
}

PluginExample::~PluginExample()
{
}

/**
 *
 * @param workspaceInterface - The plugin uses this to communicate with the workspace
 */
void PluginExample::initialize(LTXC::QT::WorkspaceInterface* workspaceInterface)
{
    const float SCALE_FACTOR = 0.5;
    m_workspaceInterface = workspaceInterface;

    // Load the panel icon
    QPixmap pixmap;
    pixmap.load(":/example_icon.png");
    QPixmap scaledIcon = pixmap.scaled((int) (pixmap.width() * SCALE_FACTOR), (int) (pixmap.height() * SCALE_FACTOR));

    // Create the tile interface
    LTXC::QT::TileInterface* tileInterface = new LTXC::QT::TileInterface(m_panelName,
                                                                         "This text describes the panel",
                                                                         "This is the panel tool tip",
                                                                         scaledIcon);
    // Register this plugin with the Workspace
    QStringList searchKeywords;
    searchKeywords << "pattern";
    searchKeywords << "setup";
    searchKeywords << "pin";
    searchKeywords << "modes";
    searchKeywords << "object";
    workspaceInterface->registerBrowserPanel(
        qobject_cast<LTXC::QT::PanelInterface*>(this), // Handle to this plugin
        tileInterface,                                 // Handle to the TileInterface
        "/",
        LTXC::QT::ENGINEERING,                         // The directory path in the App browser
        LTXC::QT::NO_FLAGS,                           // Which roles will show this plugin in the app browser
        searchKeywords);

    // Register this plugin as a viewer for the PatternSetup uipc interface with the subtype PinModes
    workspaceInterface->registerObjectViewer(this, UBIPatternSetup::uipcClassId, "PinModes");
}

/**
 * PanelInterface API function, open the panel displaying no object.
 */
QPointer<QDockWidget> PluginExample::open()
{
    UBIReference dummy;
    return open(dummy);
}

/**
 * PanelInterface API function, open the panel displaying the give object
 */
QPointer<QDockWidget> PluginExample::open(const LTXC::UBI::UBIReference& ref)
{
    QString windowTitle = "PatternSetup PinModes";
    if (ref.object)
        windowTitle = "PinModes - PatternSetup: " + QString(ref.name.c_str());

    // Only build once
    if (m_panel.isNull())
    {
        // Create an empty QDockWidget
        m_panel = new QDockWidget(m_panelName);

        // Create the main GUI
        m_pinModes = new PinModes(m_organizationName, m_panelName, m_panel);

        // If we were called with an object, select that object
        if (ref.object)
            m_pinModes->setObject(ref);

        // Set the panel (QDockWidget) to display that widget
        m_panel->setWidget(m_pinModes);
        m_panel->setWindowTitle(windowTitle);
        m_panel->setObjectName(m_panelName);
        m_panel->setAllowedAreas(Qt::AllDockWidgetAreas);
        m_panel->setFocusPolicy(Qt::StrongFocus);
    }

    // If the panel has already been created and open was called with a
    // parameter, switch to display that object
    if (ref.object)
    {
        m_panel->setWindowTitle(windowTitle);
        m_pinModes->setObject(ref);
    }

    // Connect to tester and update with data
    m_pinModes->connectToTester(m_workspaceInterface->getServer(LTXC::QT::UBI_SERVER));

    // Show it and give it focus
    m_panel->show();
    m_panel->raise();

    // Emit signal here to tell the main window?
    return m_panel;
}


void PluginExample::runTimeSystemEvent(LTXC::QT::SYSTEM_EVENT )
{
}   


void PluginExample::remoteServerAvailable(LTXC::QT::TesterServers serverType, const std::string& service)
{
    if (m_pinModes && serverType == LTXC::QT::UBI_SERVER)
        m_pinModes->connectToTester(service);
}

void PluginExample::remoteServerDisconnected(LTXC::QT::TesterServers serverType)
{
    if (m_pinModes && serverType == LTXC::QT::UBI_SERVER)
        m_pinModes->disconnectFromTester();
}

void PluginExample::toolExit()
{
    if (m_pinModes)
        m_pinModes->disconnectFromTester();
}
