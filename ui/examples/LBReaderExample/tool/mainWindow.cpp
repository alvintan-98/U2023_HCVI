
/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include "include/mainWindow.h"
#include "ToolInterface.h"
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QtWidgets/QMenu>
#include <QMenuBar>
#include <QtWidgets/QAction>
#include <QToolBar>
#include <QStatusBar>
#include <QSettings>
#include <QTextStream>
#include <QtWidgets/QApplication>
#include <QMetaObject>
#include <iostream>

using namespace LTXC;
using namespace Uipc;
using namespace Demo;

extern MainWindow *mainWin;
extern QApplication *myApp;
QLabel *statusLabel;

// Listener function that receives the status events from the plugin.
void ToolCallbackImpl::sendEvent(const std::string& name)
{
  // sendEvent is handled in the UIPC thread. Using Qt's postEvent and invokeMethod
  // to send the information over to the Qt main GUI thread that handles all of the GUI updates.
  
  QCoreApplication::postEvent(mainWin, new QEvent(QEvent::UpdateRequest), Qt::LowEventPriority);
  QMetaObject::invokeMethod(statusLabel, "setText", Qt::QueuedConnection,
                            Q_ARG(QString, QString(name.c_str())));
}

// MainWindow constructor is where all of the GUI objects are created and connected.
// Additionally, the connections to the plugin are created here
MainWindow::MainWindow()
{
  // setting up the Qt GUI
  setupUi(this);
  resize(600, 400);
  connect(closeButton, SIGNAL(clicked()), this, SLOT(close()));

  actionExit->setShortcut(tr("Alt+F4"));
  actionExit->setStatusTip(tr("Exit Tool"));
  connect(actionExit, SIGNAL(triggered()), this, SLOT(close()));

  setUnifiedTitleAndToolBarOnMac(true);

  statusLabel = new QLabel(this);
  statusbar->addPermanentWidget(statusLabel, 1);
  statusLabel->setText("");

  // Setting up the UIPC 
  try
  {
        // the RemoteServer is responsible for asking the plugin for all the
    // information the tool wants to know/show.
    my_server = new Uipc::RemoteServer("LoadboardTool");
    lbintf  = new LBReaderInterface(*my_server, "top");
  }
  catch (std::exception& exceptionEvent)
  {
    std::cout << "Connection exception: " << exceptionEvent.what() << " exiting." << std::endl;
    exit(1);
  }

  try
  {
    // calling the plugin to get the Prefix, PartNumber, and Revision from the load board hardware
    // if hardware is not found, this will return 0's and an empty string
    Loadboard LBData = lbintf->ReadLoadboard();

    // update the appropriate Qt widgets with the data received from the plugin
    loadboardPartNumberLineEdit->setText(QString::number(LBData.Prefix, 10));
    loadboardPartNumberLineEdit->setText(QString::number(LBData.PartNumber, 10));
    loadbaordRevisionLineEdit->setText(LBData.Revision.c_str());
  }
  catch (std::exception& exceptionEvent)
  {
    std::cout << "ReadLoadboard exception" << exceptionEvent.what() << std::endl;
  }

  try
  {
    // calling the plugin to get the TesterName and OS
    TesterDetails TDData = lbintf->ReadTesterDetails();
  
    // update the appropriate Qt widgets with the data received from the plugin
    testerNameLineEdit->setText(TDData.TesterName.c_str());
    testerOSLineEdit->setText(TDData.TesterOSName.c_str());
  }
  catch (std::exception& exceptionEvent)
  {
    std::cout << "ReadTesterDetails exception" << exceptionEvent.what() << std::endl;
  }

  try
  {
    // calling the plugin to get the Program name from the plugin
    std::string ProgramFileName = lbintf->ReadProgramFileName();

    // update the appropriate Qt widgets with the data received from the plugin
    programFileNameLineEdit->setText(ProgramFileName.c_str());
  }
  catch (std::exception& exceptionEvent)
  {
    std::cout << "ReadProgramFileName exception" << exceptionEvent.what() << std::endl;
  }

  tool = new ToolCallbackImpl();
  try
  {
    // create a LocalServer that will watch for messages being sent from the plugin
    Uipc::LocalServer *localServer = new Uipc::LocalServer("LoadboardToolCallback");
    localServer->serve(tool, "top");
  }
  catch (std::exception& exceptionEvent)
  {
    std::cout << "Connection exception: " << exceptionEvent.what() << std::endl;
    exit(1);
  }

  try
  {
    // send a copy of the messaging object over to the plugin
    lbintf->Subscribe(*tool);
  }
  catch (std::exception& exceptionEvent)
  {
    std::cout << "Callback service connection exception: " << exceptionEvent.what() << " exiting." << std::endl;
    exit(1);
  }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
  // Tell the plugin that the tool is closing and to release the messaging object
  lbintf->Unsubscribe(*tool); // tell the plugin we're leaving
  
  event->accept();
}
