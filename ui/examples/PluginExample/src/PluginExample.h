#pragma once

#include <QtPlugin>
#include <QObject>
#include <QDockWidget>
#include "general/PanelInterface.h"

/// \file
/// \brief Example Plugin for WorkspaceTool
/// \ingroup PluginExample
///
/// This is the main object for a plugin.
/// this class implements LTXC::QT::PanelInterface
/// This class interfaces with WorkspaceTool using LTXC::QT::WorkspaceInterface
/// The actual GUI for this Plugin is found in PinModes, this is just an interface
/// class in betwee the GUI and the tool
namespace LTXC
{
    namespace QT
    {
        class WorkspaceInterface;
    }
}
class PinModes;

class PluginExample : public QObject, public LTXC::QT::PanelInterface /// Must inherit from LTXC::QT::PanelInterface
{
    /// Qt declarations for Q_PLUGIN interface
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "com.xcerra.plugins.PluginExample")
    Q_INTERFACES(LTXC::QT::PanelInterface)

public:
    /// Constructors / Destructors
    PluginExample();
    virtual ~PluginExample();

    /// Overloaded virtual functions from PanelInterface

    /// Register the plugin with the workspace interface
    virtual void initialize(LTXC::QT::WorkspaceInterface* workspaceInterface) override;
    /// Open the panel
    virtual QPointer<QDockWidget> open() override;
    /// Open the panel to view the given object
    virtual QPointer<QDockWidget> open(const LTXC::UBI::UBIReference& ref) override;
    /// Handle system events
    virtual void runTimeSystemEvent(LTXC::QT::SYSTEM_EVENT event) override;
    virtual void remoteServerAvailable(LTXC::QT::TesterServers serverType, const std::string& service) override;
    virtual void remoteServerDisconnected(LTXC::QT::TesterServers serverType) override;
    virtual void toolExit();

public slots:

private:
    QPointer<QDockWidget> m_panel;            /// This is the QDockWidget we are handing back to the tool
    QString               m_organizationName; /// These strings are used as QSettings parameters
    QString               m_panelName;        ///  if we have any settings to store
    QPointer<PinModes>    m_pinModes;         /// This is the actual GUI
    QPointer<LTXC::QT::WorkspaceInterface> m_workspaceInterface;
};
