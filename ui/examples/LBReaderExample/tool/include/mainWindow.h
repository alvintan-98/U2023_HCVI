/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtWidgets/QMainWindow>
#include <QPlainTextEdit>
#include "include/ui_LBReader.h"
#include "LBReaderInterface.h"
#include "ToolInterface.h"


namespace LTXC
{
  
  /// Implements the ToolCallbackServer 
  class ToolCallbackImpl : public Demo::ToolCallbackServant
  {
  public:
	  ToolCallbackImpl() : ToolCallbackServant() {}
	  
	  /// Receives the message from the plugin
	  virtual void sendEvent(const std::string &name);

  private:
  };
}

/// Qt main window class to handle all of the GUI for LBReader
class MainWindow : public Ui_MainWindow, public QMainWindow
{
  LTXC::Uipc::RemoteServer *my_server;
  LTXC::Demo::LBReaderInterface *lbintf;

  LTXC::ToolCallbackImpl *tool;

public: 
  MainWindow();
protected:
protected:
    void closeEvent(QCloseEvent *event);

private slots:
  

private:


};

#endif//MAINWINDOW_H
