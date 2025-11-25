/*
 * Copyright 1999-2004 StarGen, Inc. All rights reserved.
 * 
 * This  source code ("Original  Source Code")  is furnished  by StarGen,
 * Inc.  ("StarGen") under this license agreement ("License"), and may be
 * used and  copied only  in accordance with  the terms of  this License.
 * Any  use or  copying  of  the Original  Source  Code constitutes  your
 * agreement to be bound by the terms of this License.
 * 
 * License Grant.  Subject  to the terms of this  License, StarGen hereby
 * grants  to you  a non-exclusive,  non-transferable, non-sublicensable,
 * royalty-free license:
 * 
 * (i)  to internally  reproduce, display,  modify and  create derivative
 * works from the Original Source  Code ("Derivative Works") for the sole
 * purpose of creating your products (Original Source Code and Derivative
 * Works hereinafter referred to collectively as "Source Code");
 * 
 * (ii) to  internally create, reproduce and distribute  object code from
 * the Source Code ("Object Code")  for the sole purpose of creating your
 * products;
 * 
 * (iii) to externally distribute copies of the Object Code solely to end
 * users of  your products  ("End Users") and  only in bundled  form with
 * your products; and
 * 
 * (iv) to modify the documentation and other materials or items provided
 * with the  Original Source Code ("Documentation") and  to reproduce and
 * distribute internally such modified documentation in any form;
 * 
 * provided that  all such End Users agree  to be bound by  a written end
 * user  software  licensing agreement  containing  terms and  conditions
 * consistent with  this License and  no less restrictive than  those set
 * forth in your  standard End User software licensing  agreement.  In no
 * event  may  you  distribute  externally  any of  the  Source  Code  or
 * Documentation.   You are  permitted  to make  a  reasonable number  of
 * copies of  the Source Code  and Object Code  (collectively "Software")
 * and Documentation, provided that all such copies are for your internal
 * use and provided  further that you include all  of StarGen's copyright
 * and other proprietary notices on  each copy.  You may use the Software
 * solely on  systems with  StarFabric attached consisting  of components
 * designed  and manufactured  for StarFabric  topologies.   This license
 * grant is limited  to StarGen's intellectual property rights  in and to
 * the  Software  and  Documentation  and  does  not  include  any  other
 * copyright, patent or intellectual  property rights.  All copies of the
 * Software and  Documentation are subject  to this License.   All rights
 * not expressly granted herein are reserved.
 * 
 * Proprietary Rights. The Software and Documentation are the property of
 * StarGen or its licensors and are protected by copyright, patent and/or
 * other applicable laws.  No title or ownership in or to the Software or
 * Documentation is transferred to you.  All intellectual property rights
 * associated with  the Derivative  Works and any  modified documentation
 * created by you (but not the products developed by you using the Source
 * Code) shall be owned by StarGen; provided, however, that StarGen shall
 * have no  rights independently to distribute any  such Derivative Works
 * externally  to any  third parties.   Your right  to use  and  copy the
 * Derivative  Works is subject  to the  terms of  the license  grant set
 * forth in  this License.  To  the extent you  may acquire any  right or
 * interest in the Derivative Works  by operation of law, you irrevocably
 * assign all such right and  interest exclusively to StarGen.  You agree
 * to  maintain all  portions of  the  Source Code,  and the  algorithms,
 * technology and know-how embodied therein and all documentation and any
 * other materials  or items related  thereto ("Proprietary Information")
 * in  confidence as  you  would your  own  confidential and  proprietary
 * material.  You shall not cause or permit disclosure of any Proprietary
 * Information to  any person other  than your employees  and consultants
 * whose  responsibilities require  access to  such material  without the
 * prior  written  consent  of  StarGen.   You  may  not  use  the  name,
 * trademark, trade name  or logo of StarGen in  advertising or publicity
 * pertaining to distribution of  the Software without the specific prior
 * written permission of StarGen.  You must prominently mark, as not part
 * of the original and not provided by StarGen, all modifications made to
 * the Software.
 * 
 * Restrictions. You shall not:
 * 
 * 1) Copy  the  Software or  Documentation  in  any  manner or  for  any
 * purpose, except as permitted in this License;
 * 
 * 2) Resell  or  distribute the  Software,  or  any  copy, by  transfer,
 * lease,loan or any other means, or  make it available for use by others
 * in  any time-sharing,  service  bureau or  other similar  arrangement,
 * except as permitted in this License; or
 * 
 * 3) Disclose  or use  and  Proprietary Information  of  StarGen in  any
 * manner other than as expressly authorized in this License.
 * 
 * Term and Termination. This License is effective until terminated. Your
 * rights under this License  will terminate automatically without notice
 * from  StarGen if you  fail to  comply with  any of  the terms  of this
 * License, and  upon termination of  this License, you will  destroy all
 * copies of the  Software and Documentation in your  possession or under
 * your control.
 * 
 * Disclaimer of  Warranties. THE  SOFTWARE IS LICENSED  TO YOU  "AS IS",
 * WITH NO  GUARANTY OR WARRANTY  OF ANY KIND.  STARGEN  HEREBY DISCLAIMS
 * ALL   REPRESENTATIONS  AND   WARRANTIES   WHATSOEVER,  WHETHER   ORAL,
 * EXPRESSED,  IMPLIED,  STATUTORY  OR  OTHERWISE, WITH  RESPECT  TO  THE
 * SOFTWARE, DOCUMENTATION  AND ANY OTHER MATERIALS OR  ITEMS PROVIDED IN
 * CONNECTION  WITH  THIS  LICENSE,  INCLUDING, WITHOUT  LIMITATION,  ALL
 * IMPLIED  WARRANTIES  OF  MERCHANTABILITY,  FITNESS  FOR  A  PARTICULAR
 * PURPOSE, TITLE, AND  NON-INFRINGEMENT OF INTELLECTUAL PROPERTY RIGHTS,
 * OR  ARISING FROM  COURSE OF  DEALING, COURSE  OF USAGE,  OR  COURSE OF
 * PERFORMANCE.  YOUR USE OF  AND RELIANCE ON THE SOFTWARE, DOCUMENTATION
 * AND ANY OTHER SUCH MATERIALS OR ITEMS IS SOLELY AT YOUR OWN RISK.  THE
 * SOFTWARE, DOCUMENTATION AND ANY OTHER  SUCH MATERIALS OR ITEMS ARE NOT
 * ERROR FREE.  THE ENTIRE RISK AS  TO THE QUALITY AND PERFORMANCE OF THE
 * SOFTWARE  IS   WITH  YOU.   THE   INFORMATION  IN  THE   SOFTWARE  AND
 * DOCUMENTATION IS  SUBJECT TO CHANGE WITHOUT NOTICE  AND CONSTITUTES NO
 * COMMITMENT BY STARGEN TO PROVIDE ANY SUPPORT OR DEVELOPMENT, EXCEPT AS
 * OTHERWISE EXPLICITLY SET FORTH IN  A SUPPORT AGREEMENT BETWEEN YOU AND
 * STARGEN WITH RESPECT TO THE SOFTWARE.  EXCEPT AS OTHERWISE PROVIDED IN
 * ANY SUCH  SUPPORT AGREEMENT, SHOULD THE SOFTWARE  PROVE DEFECTIVE, YOU
 * ASSUME THE COST OF ALL NECESSARY SERVICING, REPAIR OR CORRECTION.
 * 
 * Limitation of  Liability. IN  NO EVENT SHALL  STARGEN OR  ITS PARENTS,
 * SUBSIDIARIES, AFFILIATES, SHAREHOLDERS, DIRECTORS, OFFICERS, EMPLOYEES
 * OR AGENTS  (COLLECTIVELY, "LICENSOR")  BE LIABLE TO  YOU OR  ANY THIRD
 * PARTY  FOR ANY  DAMAGES OF  ANY NATURE  WHATSOEVER  INCLUDING, WITHOUT
 * LIMITATION,    ANY    INDIRECT,    SPECIAL,   INCIDENTAL,    PUNITIVE,
 * CONSEQUENTIAL,  EXEMPLARY  OR  SIMILAR  DAMAGES,  INCLUDING,  BUT  NOT
 * LIMITED  TO, DAMGAGES FOR  LOSS OF  PROFITS, REVENUES,  SAVINGS, DATA,
 * COVER,  LOSS OF  OR  INTERRUPTION OF  BUSINESS  ARISING OUT  OF OR  IN
 * CONNECTION  WITH THIS  LICENSE  OR THE  USE  OR INABILITY  TO USE  THE
 * SOFTWARE, DOCUMENTATION  OR ANY OTHER  MATERIALS OR ITEMS  PROVIDED IN
 * CONNECTION  WITH THIS  LICENSE.   THIS LIMITATION  OF LIABILITY  SHALL
 * APPLY EVEN  IF: (I)  LICENSOR WAS ADVISED  OF THE POSSIBILITY  OF SUCH
 * DAMAGES AND/OR SUCH DAMAGES WERE  FORESEEABLE; (II) THERE IS A FAILURE
 * OF ESSENTIAL PURPOSE OF A LIMITED REMEDY; OR (III) LICENSOR ENGAGED IN
 * NEGLIGENCE  OR GROSS  NEGLIGENCE, AND  IRRESPECTIVE OF  THE  THEORY OF
 * LIABILITY.   IN NO  EVENT SHALL  THE AGGREGATE  LIABILITY  OF LICENSOR
 * EXCEED THE AMOUNT PAID TO STARGEN FOR THE SOFTWARE.
 * 
 * Indemnification. You will indemnify, defend and hold Licensor harmless
 * from and against  any and all losses resulting from  or arising out of
 * any  action brought  by any  third party  against  Licensor, including
 * costs  and reasonable  attorneys' fees,  in connection  with  the use,
 * modification or  distribution of the Software or  any derivative works
 * thereof or any breach of the terms of this License.
 * 
 * Trademarks.   STARGEN  and  STARFABRIC  are registered  trademarks  of
 * StarGen, Inc.
 * 
 * General.  This License is governed  by the laws of the Commonwealth of
 * Massachusetts  and  the  United   States.   You  understand  that  the
 * Software, the  information contained therein and  in the Documentation
 * may be subject  to restrictions on export, including,  but not limited
 * to, under the Export Administration  Regulations of the U.S. Bureau of
 * Export  Administration, in  addition to  restrictions imposed  by this
 * License.   You agree  to  comply  with all  such  restrictions at  all
 * times. If any provision of  this agreement is determined to be invalid
 * under any applicable  statute or rule of law, it is  to that extent to
 * be  deemed omitted,  and the  balance  of the  agreement shall  remain
 * enforceable.
 * 
 * This License constitutes the entire agreement between the parties with
 * respect to  the Software licensed hereunder and  the Documentation and
 * supersedes all prior  or contemporaneous understandings regarding such
 * subject  matter.  Any  amendments must  be  in writing  and signed  by
 * StarGen.
 * 
 *
 */
/*
 * @(#)$RCSfile: usergui.cpp,v $ $Revision: 1.94.2.27.2.37 $ (StarGen) $Date: 2004/01/08 20:30:25 $
 */

#include <qtabwidget.h>
#include <qinputdialog.h> 

#include "cmdline.h" 
#include "usergui.h" 

extern QString show_Fid(U32 _fid);
extern QString showVersion(int version);
extern int  sg_instance;
extern U32  sg_driver_version;
extern U32  sg_starview_version;
extern bool sg_isDriverOpen;
extern bool sg_isAgentOpen;


////////////////////////////////////////////////////////////////////SvFabricGUI::SvFabricGUI
/* 
 *  Constructs a SvFabricGUI which is a child of 'parent', with the 
 *  name 'name' 
 *
 */
SvFabricGUI::SvFabricGUI( QWidget* parent,  const char* name) : QWidget( parent, name )
{     
     isHostRead     = false;
     write_to_file  = false;
     rotateSvDevices= false;
     waitShowFabric = false;
     showMessage    = true;
     isRestoreLayout= true;
     isTimeForResize= true;
     fabricClient   = (SvClient *)0;
     remoteHost     = (RemoteHostWindow *)0;
     drInfoMgBox    = (QMessageBox *)0;
     fabric         = 0;
     old_fabric     = 0;

     if ( !name )
	  setName( "SvFabricGUI" );

     QFont f( font() );
     f.setBold( TRUE );
     f.setPointSize(9);
     setFont( f ); 

     setCaption( tr( "StarView" ) );
     svFabricGUILayout = new QHBoxLayout( this ); 
     QVBoxLayout *comLayout = new QVBoxLayout( svFabricGUILayout ); 
     CHECK_PTR( svFabricGUILayout );
     svFabricGUILayout->setSpacing( 3 );
     svFabricGUILayout->setMargin( 2 );

     svFabricTabWidget = new QTabWidget( this, "svFabricTabWidget" );
     CHECK_PTR( svFabricTabWidget );
     QFont svFabricTabWidget_font(  svFabricTabWidget->font() );
     svFabricTabWidget_font.setFamily( "Arial" );
     svFabricTabWidget_font.setPointSize( 9 );
     svFabricTabWidget->setFont( svFabricTabWidget_font ); 

     svFrameTab = new QWidget( svFabricTabWidget, "svFrameTab" );
     CHECK_PTR( svFrameTab );
     svFrameTabLayout = new QHBoxLayout( svFrameTab ); 
     CHECK_PTR( svFrameTabLayout );
     svFrameTabLayout->setSpacing( 3 );
     svFrameTabLayout->setMargin( 2 );

     showDataTab = new QWidget( svFabricTabWidget, "showDataTab" );
     CHECK_PTR( showDataTab );
     showDataTabLayout = new QHBoxLayout( showDataTab ); 
     showDataTabLayout->setSpacing( 3 );
     showDataTabLayout->setMargin( 2 );

     showData = new QMultiLineEdit( showDataTab, "showData" );
     CHECK_PTR( showData );

     showData->setAlignment(Qt::AlignLeft);
     showData->setFont( QFont( "courier", 11, QFont::Normal ) );

     showDataTabLayout->addWidget( showData );
    
     svFrame = new QScrollView( svFrameTab, "svFrame" );
     CHECK_PTR( svFrame );
     svFrame->setFrameShape( QFrame::StyledPanel );
     svFrame->setFrameShadow( QFrame::Raised );

     fabricLabel = new QLabel(" StarView ",this);
     fabricLabel->setFont(QFont("Helvetica", 12, QFont::Bold));
     fabricLabel->setAlignment ( AlignHCenter ); 
     fabricLabel->setMinimumWidth(5);

     //fread_file = "file";//open fabric from the file
     fread_file = "";//open fabric from the driver

     svFrameTabLayout->addWidget( svFrame );
            
     com = new SvCommandLine( this, "command" );
     CHECK_PTR( com );

     svFabricTabWidget->insertTab( svFrameTab, tr( "&Graph" ) );
     svFabricTabWidget->insertTab( showDataTab, tr( "&Data" ) );

     comLayout->addWidget( svFabricTabWidget );
     comLayout->addWidget( com );
     comLayout->addWidget( fabricLabel );
     com->hide();    
     com->setFixedHeight (310); 

     svFabricGroupBox = new QGroupBox( this, "svFabricGroupBox" );
     CHECK_PTR( svFabricGroupBox );

     QFont svFabricGroupBox_font(  svFabricGroupBox->font() );
     svFabricGroupBox_font.setFamily( "Arial" );
     svFabricGroupBox_font.setPointSize( 9 );
     svFabricGroupBox->setFont( svFabricGroupBox_font ); 
     svFabricGroupBox->setTitle( tr( "Graph Buttons" ) );
     svFabricGroupBox->setFixedWidth(100); 

     clear_button = new QToolButton( svFabricGroupBox, "clear_button" );
     CHECK_PTR( clear_button );
     clear_button->setGeometry( QRect( 10, 30, 80, 30 ) ); 
     clear_button->setText( tr( "C&lear" ) );

     readFromFile_button = new QToolButton( svFabricGroupBox, "readFromFile_button" );
     CHECK_PTR( readFromFile_button );
     readFromFile_button->setGeometry( QRect( 10, 70, 80, 30 ) ); 
     readFromFile_button->setText( tr( "R&ead File" ) );

     svDeviceInfo_button = new QToolButton( svFabricGroupBox, "svDeviceInfo_button" );
     CHECK_PTR( svDeviceInfo_button );
     svDeviceInfo_button->setGeometry( QRect( 10, 110, 80, 30 ) ); 
     svDeviceInfo_button->setText( tr( "Device &Info" ) );

     tcConn_button = new QToolButton( svFabricGroupBox, "tcConn_button" );
     CHECK_PTR( tcConn_button );
     tcConn_button->setGeometry( QRect( 10, 149, 80, 30 ) ); 
     tcConn_button->setText( tr( "Sho&wTcCon" ) );

     colorSameTC_button = new QToolButton( svFabricGroupBox, "colorSameTC_button" );
     CHECK_PTR( colorSameTC_button );
     colorSameTC_button->setGeometry( QRect( 10, 190, 80, 30 ) ); 
     colorSameTC_button->setText( tr( "C&olorTC" ) );

     showLines_button = new QToolButton( svFabricGroupBox, "showLines_button" );
     CHECK_PTR( showLines_button );
     showLines_button->setGeometry( QRect( 10, 230, 80, 30 ) ); 
     showLines_button->setText( tr( "HideCo&n" ) );

     quit = new QPushButton( svFabricGroupBox, "quit" );
     CHECK_PTR( quit );
     quit->setGeometry( QRect( 10, 190, 80, 30 ) );  
     quit->setText( tr( "&Quit" ) );

     command = new QPushButton( svFabricGroupBox, "command" );
     CHECK_PTR( command );
     command->setGeometry( QRect( 10, 149, 80, 30 ) ); 
     command->setText( tr( "&Command" ) );

     showLegend_button = new QToolButton( svFabricGroupBox, "showLegend_button" );
     CHECK_PTR( showLegend_button );
     showLegend_button->setGeometry( QRect( 10, 230, 80, 30 ) ); 
     showLegend_button->setText( tr( "HideLegend" ) );
     showLegend_button->hide(); 

     svFabricGUILayout->addWidget( svFabricGroupBox );

     connect( clear_button, SIGNAL( clicked() ), showData, SLOT( clear() ) );
     connect( readFromFile_button, SIGNAL( clicked() ), this, SLOT( readFromFile()));
     connect( svDeviceInfo_button, SIGNAL( clicked() ), this, SLOT( svDeviceInfo() ) );

     connect( tcConn_button, SIGNAL( clicked() ), this, SLOT(tcConn() ) );
     connect( colorSameTC_button, SIGNAL( clicked() ), this, SLOT( colorSameTC() ) );
     connect( showLines_button, SIGNAL( clicked() ), this, SLOT( ShowHideConnections() ));

     connect( showLegend_button, SIGNAL( clicked() ), this, SLOT(showLegend() ) );

     connect( command, SIGNAL( clicked() ), this, SLOT( command_Line() ) );
     connect( quit, SIGNAL( clicked() ), parent, SLOT( closingSvMainWindow() ) );
     connect( svFabricTabWidget, SIGNAL( currentChanged(QWidget *) ), 
	      this, SLOT( reconnect(QWidget *) ) );   

     connect( this, SIGNAL(fabric_changed_signal()), parent, SLOT(fabric_changed())); 
     connect( this, SIGNAL(setReadFormat_signal()), parent, SLOT(setReadFormat())); 
     connect( command, SIGNAL(released()), this, SLOT(zoomDefault())); 
}//--------------------------------------------------------------end SvFabricGUI::SvFabricGUI
void SvFabricGUI::showRemoteHostWindow()
{
     if(isHostRead) return;
     QString home = "localhost";
     remoteHost   = new RemoteHostWindow( home, 0, " Remote Agent Window");
     remoteHost->show();
     remoteHost->resize(remoteHost->win_width + 30, 100);
 
     remoteHost->move(this->height()/3, this->width()/3);
      
     remoteHost->connect->setFocus();
     connect( remoteHost->connect, SIGNAL( clicked() ), this, SLOT(connectToHost()));
     connect(remoteHost->hostCombo, SIGNAL(activated(int)), 
	     remoteHost, SLOT( showAddress(int) ) );
}
void SvFabricGUI::connectToHost()
{
     if(!remoteHost || isHostRead) 
     {
	  infoMessageBox("Socket Info","Closing Socket ... ");
	  return;
     }
     bool ok;
     if(fabricClient)
     {
	  if(com->isExecutingFlash || com->isExecutingSrom || 
	     com->isExecutingLoop) return;
	  fabricClient->socketReadyRead();
	  if(fabric)
	  {
	       if(fabric->before_destroyed() == SG_ERROR || waitShowFabric)
	       {
		    QTimer::singleShot( 10, this, SLOT(connectToHost()) ); 
		    if(remoteHost) 
		    remoteHost->statusBar()->message( "Preparing for connection..." );
		    return;
	       }
	       fabricClient->disconnectSocket( (const QObject *)this );
	       fabric->m_command_id = -1;
	  }
	  if(fabricClient)
	  {
	       if(fabricClient->isConnectionState()) 
	       {
		    fabricClient->m_close_server_socket();
		    fabricClient->closeConnection();
		    while(fabricClient && fabricClient->isSockConn == true)
			 qApp->processEvents();
	       }
	       if(fabricClient)
	       {
		    sg_isDriverOpen = false; 
		    delete fabricClient;     
		    fabricClient = (SvClient *)0; 
	       }     
	  }  
     }
     if(!remoteHost) return;
     U16 port = remoteHost->portCombo->currentText().toUShort(&ok, 10);
     QString address; 
      if ( ! remoteHost->DNSdict[remoteHost->hostCombo->currentText()] )
	   address = remoteHost->hostCombo->currentText();
      else
	   address = remoteHost->DNSdict[remoteHost->hostCombo->currentText()];
      
     fabricClient  = new SvClient( address, port );

     if(remoteHost->modeCombo->currentText() == "Component")
	  SvClient::isOnlySocketBlocking = false;
     else
	  SvClient::isOnlySocketBlocking = true;
	
     connect( fabricClient, SIGNAL(clientSocketHostFound()),
	      this, SLOT(socketHostFound()) );

     connect( fabricClient, SIGNAL(clientSocketConnected()),
	      this, SLOT(socketConnected()) );

     connect( fabricClient, SIGNAL(clientCloseConnection()),
	      this, SLOT(socketConnectionClosed())); 

     connect( fabricClient, SIGNAL(clientSocketError(int)),
	      this, SLOT(socketError(int)) );

     remoteHost->statusBar()->message( "Trying to connect to Agent" );
}
void SvFabricGUI::socketConnectionClosed()
{
     isHostRead = false;
     if(fabricClient == (const SvClient *)0)
     {
	  fabricLabel->setText( tr("StarView") );
	  qWarning("in SvFabricGUI::socketConnectionClosed() fabricClient == 0");
     }
     else
     {
	fabricLabel->setText( tr("StarView: Connection closed by the host") );
	fabricClient->socketReadyRead();
	  if(fabric)
	  {
	       if(fabric->before_destroyed() == SG_ERROR)
	       {
		    QTimer::singleShot( 10, this, SLOT(socketConnectionClosed()) ); 
		    return;
	       }
	       fabricClient->disconnectSocket( (const QObject *)this );
	       fabric->m_command_id = -1;
	  }     
	  sg_isDriverOpen = false;
	  
	  delete fabricClient;     
	  fabricClient = (SvClient *)0;
     }
}
void SvFabricGUI::socketError( int e )
{
     isHostRead = false;     
     if(fabricClient == (const SvClient *)0)
     {
	  fabricLabel->setText( tr("StarView") );
	  qWarning("SvFabricGUI::socketError( int e ): fabricClient == 0");
     }
     else
     {
	QString error_message = fabricClient->getErrorInfo(e);
	fabricLabel->setText( tr("StarView: Error number %1 occurred - ").arg(e) + error_message );
	fabricClient->socketReadyRead();

	if(fabric)
	{
	     if(fabric->before_destroyed() == SG_ERROR)
	     {
		    QTimer::singleShot( 10, this, SLOT(socketError(int)) ); 
		    return;
	     }
	     fabricClient->disconnectSocket( (const QObject *)this );
	     fabric->m_command_id = -1;
	}     
	sg_isDriverOpen = false;
	
	delete fabricClient;     
	fabricClient = (SvClient *)0;
	if(remoteHost)
	{
	     remoteHost->close();
	     remoteHost = (RemoteHostWindow *)0;
	} 
	infoMessageBox("Socket Error", fabricLabel->text());
     }
}
void SvFabricGUI::socketHostFound()
{
     if(!remoteHost || !fabricClient) return;
     remoteHost->statusBar()->message( tr("Host Found") );      
}
void SvFabricGUI::socketConnected()
{
     if(!remoteHost || !fabricClient) return;
     fread_file = "";
     remoteHost->statusBar()->message( tr("Connected to Agent\n") );
     
     fabricClient->peeraddressStr = fabricClient->getSocketPeerAddress();

     if(fabricClient->getSocketPeerName() != fabricClient->getSocketPeerAddress())
	  fabricClient->peeraddressStr = fabricClient->getSocketPeerName() + " - " + fabricClient->peeraddressStr;
     else if(remoteHost->hostCombo->currentText() != fabricClient->getSocketPeerAddress())
	  fabricClient->peeraddressStr = remoteHost->hostCombo->currentText() + " - " + fabricClient->peeraddressStr;

     fabricLabel->setText( tr("StarView Connected to agent: " + fabricClient->peeraddressStr )); 

     if(remoteHost)
     {
	  remoteHost->close();
	  remoteHost = (RemoteHostWindow *)0;
     }
     changeSvFabric();
}
void SvFabricGUI::createLocalSvFabric()
{
     svFrame->hide();
     if(createSvFabric() == true)
     {
	  fabric->polish(); 
	  svFrame->addChild(fabric);
     }
     setLabelName();
     resizeFabric();
     svFrame->repaint();  
     svFrame->show();	
     if(fabric && fabric->getDevCount() && !fabricClient)
     {
	  if(fabric->max_col < 4)    
	       svFrame->center( fabric->centerX, fabric->centerY );
	  else
	       ensureVisiblePicture(0.1);	  
	  ShowConnections();
     }
}
void SvFabricGUI::resizeFabric()
{
     if(fabric == 0) return;
     fabric->frameWidth = (int)(svFrame->width() - 2*svFrame->frameWidth());
     fabric->frameHeight = (int)(svFrame->height()- 2*svFrame->frameWidth());
     if(fabric->frameWidth > fabric->resizeX)
     {
	  fabric->resizeX = fabric->frameWidth; 
     } 
     if(fabric->frameHeight > fabric->resizeY)
     {
	  fabric->resizeY = fabric->frameHeight;	
     }  
     fabric->resize(fabric->resizeX, fabric->resizeY);  
}
void SvFabricGUI::isHeightChanged()
{
     if(fabric->frameWidth != (int)(svFrame->width() - 2*svFrame->frameWidth()) ||
	fabric->frameHeight != (int)(svFrame->height()- 2*svFrame->frameWidth()))
	  zoomDefault();
     isTimeForResize = true;
}
void SvFabricGUI::resizeEvent( QResizeEvent * e)
{   
     QWidget::resizeEvent(e);
     if(isTimeForResize)
     {
	  QTimer::singleShot( 500, this, SLOT(isHeightChanged()) ); 
	  isTimeForResize = false;
     }
}

//---------------------------------------------------------------createSvFabric
bool SvFabricGUI::createSvFabric()
{
   if ( fabricClient && fabricClient->isConnectionState() == false ) {
      if(fabricClient->getSocketSize() != 0)
	 fabricClient->m_flush();
      qWarning("*** isConnectionState() == false " );
      return false;
   }
     if(fabric != 0)
     {
	  CHECK_PTR( fabric );
	  delete fabric;
	  fabric = 0;
     }    
     fread_reg = "";
     SvClient * client;
     if(fread_file == "file")
     {
	  sg_isDriverOpen = false;
	  sg_isAgentOpen  = false;
	  client = (SvClient *)0;
	  QDir d = QDir::current();
	  if( d.exists("read_reg.txt") )
	       fread_reg  = "read_reg.txt";
     }
     else
     {
	  client = fabricClient;
	  fread_fab = "";
     }	  
     fabric = new SvFabric(this, "editor", fread_fab, fread_reg, fread_file, 
		       (int)(svFrame->width() - 2*svFrame->frameWidth()),
		       (int)(svFrame->height() - 2*svFrame->frameWidth()), 
		       write_to_file, rotateSvDevices , client);   
     CHECK_PTR( fabric );

     if(fabric == 0)
     {
	  qWarning("if(fabric == NULL)");  
	  return false;
     }
     if(fabricClient && waitShowFabric == false)
     {
	  if(SvClient::isOnlySocketBlocking == false)
	  {
	       isHostRead = true;
	       QTimer::singleShot( 3000, this, SLOT(isReadSuccessful()) );
	  } 
     }
     return true;
}
void SvFabricGUI::isReadSuccessful()
{
     if(isHostRead && fabric && fabric->client && fabricClient && !fabric->getDevCount())
     {
	  if( fabric->m_command_id == SVAGENT_VERSION && fabricClient->isSockConn)
	  {
	     if(fabricClient)
	     {
		if(fabricClient->isConnectionState()) 
		{
		   fabricClient->closeConnection();
		   while(fabricClient && fabricClient->isSockConn == true)
		      qApp->processEvents();
		}
		if(fabricClient)
		{
		   sg_isDriverOpen = false; 
		   delete fabricClient;     
		   fabricClient = (SvClient *)0; 
		}     
	     }  
	     QMessageBox::warning( this, "Remote connection failure",
				   "Agent not responding"	
				   "\n\n", "Ok", 0, 0, 0, 1 );
	  }
	  isHostRead  = false;
	  showMessage = false;
	  waitShowFabric = true;
	  showLocalFabric();
	  waitShowFabric = false;
     }
}
bool SvFabricGUI::restoreOldLayout()
{
     if(!fabric->getDevCount() || !old_fabric->getDevCount()) return false; 
     if(fabric->svDevices->count() != old_fabric->svDevices->count()) return false;
     if(!fabric->deviceMatrix || !old_fabric->deviceMatrix) return false;
     if(fabric->deviceMatrix->count() != old_fabric->deviceMatrix->count()) return false;
     if(fabric->getLocalFID() != old_fabric->getLocalFID()) return false;
     U32 i, ii;
     for(i = 0; i < fabric->svDevices->count(); i++)
     {	
	  if(fabric->svDevices->at(i)->getFID() != old_fabric->svDevices->at(i)->getFID())
	  {
#if 0
	       for(ii = 0; ii < fabric->svDevices->count(); ii++)
	       {	
		    if(fabric->svDevices->at(i)->getFID() == 
		       old_fabric->svDevices->at(ii)->getFID())
			 break;
	       }
	       if(ii == fabric->svDevices->count())
#endif
		    return false;
	  }
     }
     fabric->resizeX = old_fabric->resizeX; 
     fabric->resizeY = old_fabric->resizeY; 
     
     fabric->STEP = old_fabric->STEP;
     SvDevice::D = (int)((int)fabric->STEP/fabric->scaleSize);
     if(SvDevice::D < 60)
	  SvDevice::FONT = 7;
     else
	  SvDevice::FONT = 8;     

     for(i = 0; i < fabric->svDevices->count(); i++)
     {	
	  if(fabric->svDevices->at(i)->getFID() ==
	     old_fabric->svDevices->at(i)->getFID())
	  {
	       int x = old_fabric->svDevices->at(i)->rect.topLeft().x();
	       int y = old_fabric->svDevices->at(i)->rect.topLeft().y();
	       fabric->svDevices->at(i)->set_Geomety(x, y);
	       fabric->svDevices->at(i)->rotate = 
		    old_fabric->svDevices->at(i)->rotate;
	       if(fabric->svDevices->at(i)->fid_type ==
		  old_fabric->svDevices->at(i)->fid_type)
		    fabric->svDevices->at(i)->setAliasName
		    (old_fabric->svDevices->at(i)->getAliasName());
	  }
	  else 
	  {
	       for(ii = 0; ii < fabric->svDevices->count(); ii++)
	       {	
		    if(fabric->svDevices->at(i)->getFID() == 
		       old_fabric->svDevices->at(ii)->getFID())
		    {
			 int x = old_fabric->svDevices->at(i)->rect.topLeft().x();
			 int y = old_fabric->svDevices->at(i)->rect.topLeft().y();
			 fabric->svDevices->at(i)->set_Geomety(x, y);
			 fabric->svDevices->at(i)->rotate = 
			      old_fabric->svDevices->at(ii)->rotate;
			 if(fabric->svDevices->at(i)->fid_type ==
			    old_fabric->svDevices->at(ii)->fid_type)
			      fabric->svDevices->at(i)->setAliasName
				   (old_fabric->svDevices->at(ii)->getAliasName());
		    }
	       }
	  }
     }
     return true;
}
//------------------------------------------------------------------changeView-
bool SvFabricGUI::changeSvFabric()
{
     svFrame->hide();
     svFrame->setUpdatesEnabled( false );
     if(fabric != 0)
     {
	  old_fabric = fabric;
	  fabric = 0;
     }    
     if(createSvFabric() == false)
     {
	  if(old_fabric != 0)
	  {
	       delete old_fabric;
	       old_fabric = 0;
	  }
	  // svFrame->repaint(); 
	  // svFrame->show();	
	  return false;
     }    
     if(fabricClient)
     { 
	  if(SvClient::isOnlySocketBlocking)
	       showRemoteFabric();
	  return true;
     }
     emit fabric_changed_signal(); //run parent fabric_changed() 

     if(old_fabric != 0 && fabric != 0)
     {
	  SvDevice::isRotate = true;

	  if(isRestoreLayout)
	  {
	       if(restoreOldLayout())
		    SvDevice::isRotate = false;
	  }
	  delete old_fabric;
	  old_fabric = 0;
     }
     tcConn_button->setText( tr( "Sho&wTcCon" ) );
     colorSameTC_button->setText( tr( "C&olorTC" ) );
     showLines_button->setText( tr( "HideCo&n" ) );

     fabric->polish(); 
     svFrame->addChild(fabric);
     svFrame->setUpdatesEnabled( true );
     svFrame->update();
     fabric->setUpdatesEnabled( true );

     resizeFabric();  

     svFrame->repaint(); 
     svFrame->show();

     if(fabric->max_col < 4)    
	  svFrame->center( fabric->centerX, fabric->centerY );
     else
	  ensureVisiblePicture(0.1); 
     resizeFabric(); 
 	
     ShowConnections();
     MessageBoxesCheck(); 
     return true;
}
void SvFabricGUI::updateLinkPortState()
{
     if(fabric && fabric->getDevCount() && fread_file == "")
     {
	  fabric->updateLinkPortState();
	  
	  if(fabric->isShowLegend && 
	     fabric->getDevCount())
	  {
	       showLegend_button->setText( tr( "HideLegend" ) );
	       if(showLegend_button->isHidden())
		    showLegend_button->show();
	  }
	  else
	  {
	       if(showLegend_button->isVisible())
		    showLegend_button->hide(); 
	  }	
     }	  
}
void SvFabricGUI::showRemoteFabric() //called from fabric object
{
     bool oldFrame = false;
     QString svagent_ver;

     isHostRead = false;
#if 0
     if(SvClient::svagent_version == OLD_SVAGENT_VERSION)
     {
	  infoMessageBox("Old Agent Version Detected",
			 "Please, Run New Agent Version");

	  if(SvClient::isOnlySocketBlocking == false)
	  {
	       SvClient::isOnlySocketBlocking = true;
	       showFabric();
	       return;
	  }
     }
#endif
#ifdef SV_TEST_LINKS
     fabric->updatePortFidsState();
#endif
     if(old_fabric != 0 && fabric != 0)
     {
	  SvDevice::isRotate = true;

	  if(isRestoreLayout)
	  {
	       if(restoreOldLayout())
	       {
		    SvDevice::isRotate = false;
		    oldFrame = true;
	       }
	  }
	  delete old_fabric;
	  old_fabric = 0;
     }
     svagent_ver = showVersion(SvClient::svagent_version);

     if(fabricClient)
	fabricLabel->setText(tr("StarView Connected to Agent " +
				fabricClient->peeraddressStr + 
				" (V" + svagent_ver + ")"));
     emit fabric_changed_signal();  

     tcConn_button->setText( tr( "Sho&wTcCon" ) );
     colorSameTC_button->setText( tr( "C&olorTC" ) );
     showLines_button->setText( tr( "HideCo&n" ) );
     fabric->polish(); 
     svFrame->addChild(fabric);
     svFrame->setUpdatesEnabled( true );
     svFrame->update();
     fabric->setUpdatesEnabled( true );
     resizeFabric();
     svFrame->repaint(); 
     svFrame->show();

     if(fabric->max_col < 4)    
	  svFrame->center( fabric->centerX, fabric->centerY );
     else
	  ensureVisiblePicture(0.1); 
     resizeFabric(); 
	
     ShowConnections();
     MessageBoxesCheck(); 
}
//------------------------------------------------------------------showFabric-
void SvFabricGUI::showFabric()
{
     if(isHostRead || waitShowFabric) return;
     if(com->blink)
     {
	  qWarning("showFabric: com->blink != 0");
	  com->stop_blink_command();
	  if(com->blink)
	  {
	       QTimer::singleShot( 3, this, SLOT(showFabric()) ); 
	       return;
	  }
     }
     if(fabric && fabric->blink)
     {
	  qWarning("showFabric: fabric->blink != 0");
	  fabric->stop_blink_command();
	  if(fabric->blink)
	  {
	       QTimer::singleShot( 3, this, SLOT(showFabric()) ); 
	       return;
	  }
     }
     waitShowFabric = true;
     if(fread_file == "file")
     {
	  sg_isDriverOpen = false;
	  sg_isAgentOpen  = false;
	  new_file();
	  fabric->repaint();
	  return;
     }
     changeSvFabric();
}
void SvFabricGUI::closeRemoteConnection()
{
     if(com->blink)
     {
	  qWarning("com->blink != 0");
	  com->stop_blink_command();
	  if(com->blink)
	  {
	       QTimer::singleShot( 3, this, SLOT(showLocalFabric()) ); 
	       return;
	  }
     }
     if(fabric && fabric->blink)
     {
	  qWarning("showFabric: fabric->blink != 0");
	  fabric->stop_blink_command();
	  if(fabric->blink)
	  {
	       QTimer::singleShot( 3, this, SLOT(showLocalFabric()) ); 
	       return;
	  }
     }
     fread_file = "";
     if(fabricClient)
     {
	   if(fabricClient->m_close_server_socket() == SG_ERROR)
	        return;
	  sg_isDriverOpen = false;

	  delete fabricClient;     
	  fabricClient = (SvClient *)0;
     }
     fabricLabel->setText("StarView - remote connection closed");
}

void SvFabricGUI::showLocalFabric()
{
     if(com->blink)
     {
	  qWarning("com->blink != 0");
	  com->stop_blink_command();
	  if(com->blink)
	  {
	       QTimer::singleShot( 3, this, SLOT(showLocalFabric()) ); 
	       return;
	  }
     }
     if(fabric && fabric->blink)
     {
	  qWarning("fabric->blink != 0");
	  fabric->stop_blink_command();
	  if(fabric->blink)
	  {
	       QTimer::singleShot( 3, this, SLOT(showLocalFabric()) ); 
	       return;
	  }
     }
     fread_file = "";
     if(fabricClient)
     {
	  if(fabricClient->m_close_server_socket() == SG_ERROR)
	       return;
	  sg_isDriverOpen = false;

	  delete fabricClient;     
	  fabricClient = (SvClient *)0;
     }
     setLabelName();
     changeSvFabric();
}
//------------------------------------------setLabelName
void SvFabricGUI::setLabelName(QString layout)
{
     if(fread_file == "")
     {
	  fabricLabel->setText( "StarView ( local hardware " + layout  + ")" ); 
     }
     else
     {	  
	  fabricLabel->setText( "StarView (file - " + 
				relativeFileName(fread_fab) + layout + ")" );
     }
}
void SvFabricGUI::MessageBoxesCheck()
{
   if(!fabric) return;
   if( !sg_isDriverOpen )  
   { 
	if(fread_file != "file")
	{
	     if(sg_isAgentOpen && fabricClient && fabric->m_command_id == SVAGENT_VERSION)
	     {
		  int starview_version_not_supported = 0x1000000;
		  fabric->m_command_id = CLOSE_SERVER;
		  fabric->client->write4bytes(fabric->m_command_id);

		  if(SvClient::svagent_version == 0)
		  {
		       if(showMessage)
			    noConnectionWithTheDriver();
		  }
		  else if(SvClient::svagent_version & starview_version_not_supported)
		       infoMessageBox("Update Starview Version",
				      "SvAgent not supported current Starview Version");
		  else if(SvClient::svagent_version == (U16)(-1))
		       infoMessageBox("SvAgent Version Mismatch",
				      "Update to SvAgent Version: 1.2.2 or greater");
		  else 
		       infoMessageBox("SvAgent Version Mismatch",
				      "\nFound SvAgent Version: " + showVersion(SvClient::svagent_version) + 
				      "\nMinimum Supported Version: " + showVersion(SV_AGENT_VERSION));
	     }
	     else
	     {
		  if(sg_driver_version == 0)
		  {
		       if(showMessage)
			    noConnectionWithTheDriver();
		  }
		  else if(sg_driver_version == (U16)(-1))
		       infoMessageBox("Driver Version Mismatch",
				      "Update to Driver Version: 1.2.2 or greater");
		  else 
		       infoMessageBox("Driver Version Mismatch",
				      "\nFound Driver Version: " + showVersion(sg_driver_version) + 
				      "\nMinimum Supported Version: " + showVersion(DRIVER_VERSION));
	     }
	}
	if(fabric->isShowLegend && fabric->getDevCount())
	{
	   showLegend_button->setText( tr( "HideLegend" ) );
	   showLegend_button->show();
	}
	else
	{
	   showLegend_button->hide(); 
	}	
   }
   else
   {    
#if 0  
      infoMessageBox("Driver Version", QString("Driver Version: %1\n").arg(DRIVER_VERSION, 9, 16));
      if(showMessage)
      {	  
	   if( fabric->wrongSvDevice == true )	      	      
		infoMessageBox("fid type failure",
			       QString("Illegal fid_type of the SvDevice - %1 \nThis program can't function correctly.").arg(
				    fabric->brknSvDevice));	
	   if( fabric->wrongSvDeviceID == true )	      	      
		infoMessageBox("Read Failure",
			       QString("Illegal DeviceID of the SvDevice - %1 \nThis program can't function correctly.").arg(
				    fabric->brknSvDevice));	
      }
#endif  
	  if(fabric->getDevCount() && sg_isDriverOpen)
	  {
	       if(fabric->client)
	       {
		    com->client = fabric->client;
	       }
	       if(fabric->isShowLegend)
	       {
		    if(showLegend_button->text() == "ShowLegend")
		    {
				showLegend_button->setText( tr("HideLegend" ) );
		    }
		    showLegend_button->show();
	       }
	       else
	       {
		    showLegend_button->hide(); 
	       }
	  }
     }
   if( fabric->isFFFFFFE0 == true )
	infoMessageBox("fid failure",
		       "current fid is: 0xFFFFFFE0 (7/7/7777777)."); 
   if( fabric->error_message != "" )
   {
	if(fabric->error_message.contains("\n")  < 33)
	     infoMessageBox("Fabric Error Message",fabric->error_message);
	else
	{
	     int pos = 0;
	     for(int i = 0; i < 33; i++)
		  pos = fabric->error_message.find("\n", pos) + 2;

	     infoMessageBox("Fabric Error Message",fabric->error_message.left(pos));
	     infoMessageBox("Fabric Error Message",fabric->error_message.mid(pos));
	}
   }   
   showMessage = true;
   waitShowFabric = false;
   fabric->repaint();
}
//-------------------------------------------------aveFabricFile
void  SvFabricGUI::saveFabricFile()
{
     if(!fabric || !fabric->getDevCount()) return;
     fabric->fileFabric_hex = QFileDialog::getSaveFileName
	  (QString::null, "StarViewFiles (*.svf)",  this,
	   "SaveFile", "Save StarView File");
     if ( !fabric->fileFabric_hex.isEmpty() )    
     {
	  QRegExp r("\\.");               // matches  point
	       
	  if( r.find( fabric->fileFabric_hex, 0) == -1 )		 
	       fabric->fileFabric_hex = fabric->fileFabric_hex + ".svf";
	  fread_fab = fabric->fileFabric_hex;
	  fabric->save_Fabric();
	  return;
     }
}
void  SvFabricGUI::loadFabricFile()
{    
     if(!fabric) return;
     fread_fab = QFileDialog::getOpenFileName
	  (QString::null, "StarViewFiles (*.svf)", this ,//"default.svf"
	   "OpenFile", "Open StarView File");
     if ( fread_fab.isEmpty() )
	  return;    
     QFileInfo fi(fread_fab);
     if(!fi.isFile()) return;
     // fread_fab = QDir::cleanDirPath(fread_fab);
     // isRestoreLayout = false;
     new_file();
     // isRestoreLayout = true;
     if( fabric != 0 &&  
	 (fabric->error_message != "" || fabric->getDevCount() == 0) )
     {
	  infoMessageBox("Corrupted file.",
			 "Corrupted or wrong file. ");
	  return;
     }
     fabric->base  = 0;
     fabric->wSize = 12;

     emit setReadFormat_signal(); //run parent setReadFormat()
}
//-----------------------------------------------------------new_file
void SvFabricGUI::new_file()
{
     if(isHostRead) return;
     fread_file = "file";  
     if(com->blink)
     {
	  com->stop_blink_command();
	  if(com->blink)
	  {
	       QTimer::singleShot( 3, this, SLOT(new_file()) ); 
	       return;
	  }
     }
     if(fabric && fabric->blink)
     {
	  qWarning("new_file: fabric->blink != 0");
	  fabric->stop_blink_command();
	  if(fabric->blink)
	  {
	       QTimer::singleShot( 3, this, SLOT(new_file()) ); 
	       return;
	  }
     }
     if(fabricClient)
     {
	  if(fabricClient->m_close_server_socket() == SG_ERROR)
	       return;
	  delete fabricClient;     
	  fabricClient = (SvClient *)0;
     }
     setLabelName();
     changeSvFabric();
}

//-------------------------------------------------saveLayout
void  SvFabricGUI::saveLayout()
{
     if(!fabric || !fabric->getDevCount()) return;
     fabric->file_layout = QFileDialog::getSaveFileName
	  (QString::null, "StarViewLayout (*.svl)",  this,
	   "SaveLayout", "Save StarView Layout File");
     if ( !fabric->file_layout.isEmpty() )    
     {
	  QRegExp r("\\.");               // matches  point
	       
	  if( r.find( fabric->file_layout, 0) == -1 )		 
	       fabric->file_layout = fabric->file_layout + ".svl";

	  fabric->saveLayout();
	  return;
     }
}
//------------------------------------------------loadLayout
void  SvFabricGUI::loadLayout()
{    
     if(!fabric || !fabric->getDevCount()) return;
     fabric->file_layout = QFileDialog::getOpenFileName
	  (QString::null, "StarViewLayout (*.svl)",  this,
	   "OpenLayout", "Open StarView Layout File" );

     if ( !fabric->file_layout.isEmpty() )
     {
	  QFileInfo fi(fabric->file_layout);
	  if(!fi.isFile()) return;
	 
	  fabric->file_layout = QDir::cleanDirPath(fabric->file_layout);
	  fabric->draw_Picture = false;  
	  if(!fabric->loadLayout()) return;
	  fabric->readyRotate();

	  setLabelName(", layout - " +
			     relativeFileName(fabric->file_layout));
     }
}
//-------------------------------------------------saveAliasNames
void  SvFabricGUI::saveAliasNames()
{
     if(!fabric || !fabric->getDevCount()) return;
     fabric->aliasNamesFile = QFileDialog::getSaveFileName
	  (QString::null, "StarViewAliasNames (*.sva)",  this,
	   "SaveAliasNames", "Save StarView Alias Names File");
     if ( !fabric->aliasNamesFile.isEmpty() )    
     {
	  QRegExp r("\\.");               // matches  point
	       
	  if( r.find( fabric->aliasNamesFile, 0) == -1 )		 
	       fabric->aliasNamesFile = fabric->aliasNamesFile + ".sva";

	  fabric->saveAliasNames();
	  return;
     }
}
//------------------------------------------------loadAliasNames
void  SvFabricGUI::loadAliasNames()
{    
     if(!fabric || !fabric->getDevCount()) return;
     fabric->aliasNamesFile = QFileDialog::getOpenFileName
	  (QString::null, "StarViewAliasNames (*.sva)",  this,
	   "OpenAliasNames", "Open StarView Alias Names File" );

     if ( !fabric->aliasNamesFile.isEmpty() )
     {
	  QFileInfo fi(fabric->aliasNamesFile);
	  if(!fi.isFile()) return;
	 
	  fabric->aliasNamesFile = QDir::cleanDirPath(fabric->aliasNamesFile);
	  fabric->draw_Picture = false;  
	  if(!fabric->loadAliasNames()) return;
	  fabric->readyRotate();

	  setLabelName(", Alias Names - " +
			     relativeFileName(fabric->aliasNamesFile));
     }
}

//------------------------------------------------------savePicture
void  SvFabricGUI::savePicture()
{
     fabric->pictureFile  = QFileDialog::getSaveFileName
	  (QString::null, "StarViewPicture (*.svp)",  this,
	   "SavePicture", "Save StarView Picture File");
     if ( !fabric->pictureFile.isEmpty() )    
     {
	  QRegExp r("\\.");               // matches  point
	       
	  if( r.find( fabric->pictureFile, 0) == -1 )		 
	       fabric->pictureFile = fabric->pictureFile + ".svp";	 
	  
	  fabric->savePicture();
	  return;
     }     
     fabric->pictureFile = "fabric.svp";
}
//------------------------------------------------------------loadPicture
void SvFabricGUI::loadPicture()
{
     fabric->pictureFile = QFileDialog::getOpenFileName
	  (QString::null, "StarViewPicture (*.svp)",  this,
	   "OpenPicture", "Open StarView Picture File");
     
     if ( !fabric->pictureFile.isEmpty() )
     {
	  QFileInfo fi(fabric->pictureFile);
	  if(!fi.isFile()) return;

     	  fabric->pictureFile = QDir::cleanDirPath(fabric->pictureFile);
	  fabric->showPicture();
	 
	  fabricLabel->setText( "Starview (picture - " + 
				relativeFileName(fabric->pictureFile) + ")" );
     }
}
//-------------------------------------------------ensureVisiblePicture
void SvFabricGUI::ensureVisiblePicture(double step)
{
     if(fabric->STEP >= 330) return;
     svFrame->center( fabric->centerX, fabric->centerY );
     if(fabric->resizeX  > svFrame->width())
	  svFrame->ensureVisible( (int)(fabric->resizeX-step), 0 );
}

//-------------------------------------------------------------------ShowConnections-
void SvFabricGUI::ShowConnections()
{
     if(!fabric->getDevCount())
	  return;

     fabric->showConnection = true;
     showLines_button->setText( tr( "HideCo&n" ) );
     fabric->repaint();
}
//-------------------------------------------------------------------ShowConnections-
void SvFabricGUI::ShowHideConnections()
{
     if(!fabric->getDevCount())
	  return;

     fabric->setAllSvDevicesSelected( false );

     if(fabric->showTreeCon)
     {
	  fabric->showTreeCon = false; 
	  tcConn_button->setText( tr(  "Sho&wTcCon" ) );
	  fabric->drawNodeLinesNum = fabric->getDevCount();
     }
     if(fabric->showConnection)
     {	  
	  fabric->showConnection = false; 
	  showLines_button->setText( tr( "ShowCo&n" ) );
	  fabric->drawNodeLinesNum = fabric->getDevCount();
     }
     else
     {
	  fabric->showConnection = true;
	  showLines_button->setText( tr( "HideCo&n" ) );
     }
     fabric->repaint();
}
//---------------------------------------------------------------------------
void SvFabricGUI::show8B10B()
{
     if(fabric != 0)
	  fabric->show8B10B();
}
void SvFabricGUI::showCredits()
{
     if(fabric != 0)
	  fabric->showCredits();
}
void SvFabricGUI::showFrames()
{
     if(fabric != 0)
	  fabric->showFrames();
}
void SvFabricGUI::showLines()
{
     if(fabric != 0)
	  fabric->showLines();
}
//-----------------------------------------------------------noConnectionWithTheDriver
void SvFabricGUI::noConnectionWithTheDriver()
{
     drInfoMgBox = new QMessageBox( "Driver failed to open",
		     QString("StarView failed to open a connection \nwith the StarFabric driver.")
		     + QString("\n\nMake sure that StarFabric driver is loaded.\n\n"
		     "Do you want to make a remote connection?"),	
		     QMessageBox::Information,
		     QMessageBox::Yes | QMessageBox::Default, QMessageBox::No, 0, this);
     //0, true, WDestructiveClose);

     drInfoMgBox->setFont(QFont("Helvetica", 12, QFont::Bold));//0, true, WDestructiveClose

     drInfoMgBox->adjustSize();
     switch( drInfoMgBox->exec() ) {
     case QMessageBox::Yes:
	  showRemoteHostWindow();
	  break;
     case QMessageBox::No:
	  // exit 
	  break;
     }
     if(drInfoMgBox)
     {
	  delete drInfoMgBox;
	  drInfoMgBox = (QMessageBox *)0;
     }     
}
//-------------------------------------------------------------infoMessageBox
void SvFabricGUI::infoMessageBox(QString name, QString info)
{
     QMessageBox mb( name, info, QMessageBox::Information,
		     QMessageBox::Ok | QMessageBox::Default, 0, 0,this);

     mb.setFont(QFont("Helvetica", 12, QFont::Bold));
     mb.move(height()/3, width()/3);
     mb.exec();   
     mb.adjustSize();
}
//------------------------------------------------------------------turnRightGen()-
void SvFabricGUI::turnRightGen()
{
     fabric->turnRight();
}
//------------------------------------------------------------------turnLeftGen()-
void SvFabricGUI::turnLeftGen()
{
     fabric->turnLeft();
}
//-------------------------------------------------relativeFileName
QString  SvFabricGUI::relativeFileName(QString file_Name)
{
     QFileInfo fi( file_Name );
     
     return fi.fileName();
}
//------------------------------------------------------------------load-
void SvFabricGUI::load( const char *fleName )
{
     QString s;
     QFile f( fleName );
     if ( !f.open( IO_ReadOnly ) )
     {
	  showData->insertLine
	       ( s.sprintf( "Can't open \"%s\" file.", fleName ));
	  com->insertAt
	       ( s.sprintf( "Can't open \"%s\" file.", fleName ), com->line, 3);
	  return;
     }

     showData->setAutoUpdate( FALSE );
     showData->clear();

     QTextStream t(&f);
     while ( !t.eof() ) {
	  showData->append( t.readLine() );
     }
     f.close();

     showData->setAutoUpdate( TRUE );
     showData->repaint();
     showData->setEdited( FALSE );
     setCaption( fleName );
    
     s.sprintf( "Loaded document %s", fleName );
}
//-------------------------------------------------------------------reconnect-
void SvFabricGUI::reconnect(QWidget * tab1)
{
     if( svFabricTabWidget->tabLabel( tab1 ) == "&Data" )
     {
	  svFabricGroupBox->setTitle( tr( "Data Buttons" ) );
	  clear_button->show();
	  readFromFile_button->show();
	  svDeviceInfo_button->show();

	  tcConn_button->hide();
	  colorSameTC_button->hide();
	  showLines_button->hide();	  
     }
     else
     { 
	  svFabricGroupBox->setTitle( tr( "Graph Buttons" ) );
	  clear_button ->hide();
	  readFromFile_button->hide();
	  svDeviceInfo_button->hide();

	  tcConn_button->setGeometry(clear_button->geometry());
	  tcConn_button->show();
	  colorSameTC_button->setGeometry(readFromFile_button->geometry());
	  colorSameTC_button->show();
	  showLines_button->setGeometry(svDeviceInfo_button->geometry());
	  showLines_button->show();	  
	  if(fabric)
	       isHeightChanged();  // resizeFabric
     }
}
//-------------------------------------------------------------------treeConn-
void SvFabricGUI::tcConn()
{
     if(!fabric->getDevCount())
	  return;
    
     fabric->setAllSvDevicesSelected( false );

     if(fabric->showConnection)
     {
	  fabric->showConnection = false; 	  
	  showLines_button->setText( tr( "ShowCo&n" ) );
	  fabric->drawNodeLinesNum = fabric->getDevCount();
     }
     if(fabric->getDevCount() != 0)
     {
	  if(fabric->showTreeCon == false)
	  {
	       fabric->showTreeCon = true;
	       tcConn_button->setText( tr("H&ideTcCon" ) );
	  }    
	  else
	  {
	       fabric->showTreeCon = false;
	       tcConn_button->setText( tr(  "Sho&wTcCon" ) );
	       fabric->drawNodeLinesNum = fabric->getDevCount();
	  }
	  fabric->repaint();
     }    
}
void SvFabricGUI::showLegend()
{
     if(!fabric->getDevCount()) return;
     if(fabric->isShowLegend == false)
     {
	  fabric->isShowLegend = true;
	  showLegend_button->setText( tr("HideLegend" ) );
     }    
     else
     {
	  fabric->isShowLegend = false;
	  showLegend_button->setText( tr(  "ShowLegend" ) );
     }
     fabric->repaint();
}
//-------------------------------------------------------------------ShowLines-
void SvFabricGUI::colorSameTC()
{
     if(!fabric->getDevCount())
	  return;

     if(fabric->showColorTC)
     {	 	  
	  fabric->showColorTC = false; 
	  fabric->repaint();
	  colorSameTC_button->setText( tr( "C&olorTc" ) );
     }
     else
     {
	  fabric->showColorTC = true;
	  fabric->repaint();
	  colorSameTC_button->setText( tr( "Unc&olorTc" ) );
     }
}
//-------------------------------------------------------------------readFromFile-
void SvFabricGUI::readFromFile()
{
     if(fabric)
	  readFile(fread_fab, fabric->wSize);
}
//-------------------------------------------------------------------readFile-
void SvFabricGUI::readFile(QString flename, int w)
{
     if(flename == "")
     {
	  infoMessageBox("File failure", "Save fabric to a file."); 
	  return;
     }
     QFile f(flename); w=0;

     if ( !f.open(IO_ReadOnly) ) {    // file NOT opened successfully	  
	  // qWarning(QString("Could not write to %1").arg(flename));
	  return;
     }
     QTextStream t( &f );        // use a text stream
     QString  s;
    
     while ( !t.eof() ) {        // until end of file...

	        // line of text excluding '\n'	  	  
	  showData->insertLine(t.readLine());
     }
     showData->insertLine("");	 
     f.close();    
}	
//-------------------------------------------------------------------~SvFabricGUI()
/*  
 *  Destroys the object and frees any allocated resources
 */
SvFabricGUI::~SvFabricGUI()
{ 
     // no need to delete child widgets, Qt does it all for us
}
//-------------------------------------------------------------------svDeviceInfo-
void SvFabricGUI::svDeviceInfo()
{
     QString s;

     QTextStream ts( &s, IO_WriteOnly | IO_Translate);
     fabric->writeHeadGen(fabric->wSize, ts);
     s = s.left(s.length() - 1);    
     showData->insertLine(s); 
     s = "";

     for(U32 i=0; i<fabric->getDevCount(); i++)
     {
	  QTextStream ts( &s, IO_WriteOnly | IO_Translate);

	  fabric->svDevices ->at(i)->print_node(ts, i, SG_SvSG1010_CURRENT_PORT_MAX, 
						fabric->base, fabric->wSize);
	  s +="\b\b";
	  s.replace( QRegExp("\n"), "" );        
	  showData->insertLine(s);
	  s = "";	
     }
     showData->insertLine("");
     showData->setCursorPosition( showData->numLines(),0); 
}
//----------------------------------------------------------------zoom50() 
void SvFabricGUI::zoom50() 
{
     fabric->zoomGen(0.5); 
     resizeFabric();
     ensureVisiblePicture(1.35);
     fabric->repaint();
}
//----------------------------------------------------------------zoom70
void SvFabricGUI::zoom70() 
{
     fabric->zoomGen(0.7);   
     resizeFabric();
     ensureVisiblePicture(1.35);
     fabric->repaint();
}
//----------------------------------------------------------------zoom85
void SvFabricGUI::zoom85() 
{
     fabric->zoomGen(0.85);
     resizeFabric();
     ensureVisiblePicture(1.35);     
     fabric->repaint();
}
//----------------------------------------------------------------zoom120
void SvFabricGUI::zoom120() 
{
     fabric->zoomGen(1.2);  
     resizeFabric();
     ensureVisiblePicture(1.35); 
     fabric->repaint();
}
//----------------------------------------------------------------zoom135
void SvFabricGUI::zoom135() 
{
     fabric->zoomGen(1.35);  
     resizeFabric();
     ensureVisiblePicture(1.35);
     fabric->repaint();
}
//----------------------------------------------------------------zoom200
void SvFabricGUI::zoom200() 
{
     fabric->zoomGen(2);  
     resizeFabric();
     ensureVisiblePicture(1.35);
     fabric->repaint();
}//----------------------------------------------------------------zoomDefault
void SvFabricGUI::zoomDefault() 
{
     if(fabric)
     {
	  resizeFabric();
	  fabric->fitInFabricGraph();
	  if(fabric->frameWidth < fabric->resizeX ||
	     fabric->frameHeight < fabric->resizeY)
	       resizeFabric();
	  fabric->repaint();
     }
}
//------------------------------------------------------printFabric
void  SvFabricGUI::printFabric()
{
     fabric->printFabric();
}
bool SvFabricGUI::closingCommandLine()
{
     if(com->isExecutingLoop || com->isExecutingGoback)	//for loop_command
     {
	  com->stopLoopCommand();
	  if(com->isExecutingLoop || com->isExecutingGoback)	//for loop_command
	       return false;
     }
     return true;
}
bool SvFabricGUI::stopingBlinkCommand()
{
     if(com->blink)
     {
	  com->stop_blink_command();
	  if(com->blink)
	       return false;
     }
     if(fabric && fabric->blink)
     {
	  fabric->stop_blink_command();
	  if(fabric->blink)
	       return false;
     }
     return true;
}
void SvFabricGUI::setCommandLineFont(const QFont & new_font)
{
     com->setFont( new_font ); 
}

//==============================================================================
bool SvFabricGUI::event( QEvent* ev)
{
     bool ret = QWidget::event( ev ); 

     if ( ev->type() == QEvent::ApplicationFontChange ) {
	  QFont svFabricTabWidget_font(  svFabricTabWidget->font() );
	  svFabricTabWidget_font.setFamily( "Arial" );
	  svFabricTabWidget_font.setPointSize( 10 );
	  svFabricTabWidget->setFont( svFabricTabWidget_font ); 
	  QFont ToolButton1_font(  clear_button->font() );
	  ToolButton1_font.setFamily( "Arial" );
	  ToolButton1_font.setPointSize( 10 );
	  clear_button->setFont( ToolButton1_font ); 
	  QFont ToolButton2_font(  readFromFile_button->font() );
	  ToolButton2_font.setFamily( "Arial" );
	  ToolButton2_font.setPointSize( 10 );
	  readFromFile_button->setFont( ToolButton2_font ); 
	  QFont quit_font(  quit->font() );
	  quit_font.setFamily( "Arial" );
	  quit_font.setPointSize( 10 );
	  quit->setFont( quit_font ); 
     }
     return ret;
}
void SvFabricGUI::closingSvFabricGUI()
{
     if(fabricClient)
     {
	  if(fabricClient->isConnectionState()) 
	  {
	       fabricClient->m_close_server_socket();
	       fabricClient->closeConnection();
	        while(fabricClient && fabricClient->isSockConn == true)
	          qApp->processEvents();
	  }
	  if(fabricClient)
	  {
	       sg_isDriverOpen = false; 
	       delete fabricClient;     
	       fabricClient = (SvClient *)0; 
	  }       
     }
     if(com != 0 && com->cmds != 0 && com->numCommand() > 0)
     {
	  QFile f(".commandhistory");
	  if (f.open( IO_WriteOnly | IO_Translate) ) {

	       QTextStream ts( &f );
	       int i;
	       if(com->numCommand() > com->num_comm_in_hist)
		    i = com->numCommand() - com->num_comm_in_hist;
	       else
		    i = 0;
	       for ( ; i < com->numCommand(); i++ )
		    ts << com->getCommand(i) << endl;	 
	       f.close();
	  }
	  else
	  {
	       QFile::remove(".commandhistory");
	       QFile f(".commandhistory");
	       if (f.open( IO_WriteOnly | IO_Translate) ) {
		    
		    QTextStream ts( &f );
		    int i;
		    if(com->numCommand() > com->num_comm_in_hist)
			 i = com->numCommand() - com->num_comm_in_hist;
		    else
			 i = 0;
		    for ( ; i < com->numCommand(); i++ )
			 ts << com->getCommand(i) << endl;	 
		    f.close();
	       }	       
	  }
     }
}
//-------------------------------------------------------------------commandLane-
void SvFabricGUI::command_Line()
{
     if( com->isVisible() )
     {
	  com->hide();
	  command->setText( tr("&Command") );
	  if(fabric)
	       fabric->frameHeight = (int)(svFrame->height()- 2*svFrame->frameWidth() + com->height());//*0.996);// 
     }
     else
     {
	  com->show();
	  command->setText( tr("Hide&Comm" ) );	 
	  com->setCursorPosition(com->line, 3);
	  com->setFocus();
	  com->initCommands();
	  if(fabric)
	       fabric->frameHeight = (int)(svFrame->height()- 2*svFrame->frameWidth() - com->height());//*0.996);// 
     }
     if(fabric)
     {
	  if(fabric->getDevCount())
	       fabric->fitInFabricGraph();
	  else
	       fabric->resizeY = fabric->frameHeight;
	  fabric->resize(fabric->resizeX, fabric->resizeY);
	  fabric->repaint();
     }
}

/*
 */
 
