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
 * @(#)$RCSfile: application.cpp,v $ $Revision: 1.45.2.15.2.14 $ (StarGen) $Date: 2004/04/15 23:32:25 $
 */
#include <qvbox.h>
#include <qtextstream.h>
#include <qsimplerichtext.h>
#include <qpaintdevicemetrics.h>

#include "application.h"

#define DEFAULT_PORT "4243"


#define STARVIEW_VERSION_MAJOR_SHIFT 0
#define STARVIEW_VERSION_MINOR_SHIFT 8
#define STARVIEW_VERSION_SUBMINOR_SHIFT 16
#define STARVIEW_VERSION_MAJOR  (1 << STARVIEW_VERSION_MAJOR_SHIFT)
#define STARVIEW_VERSION_MINOR  (2 << STARVIEW_VERSION_MINOR_SHIFT)
#define STARVIEW_VERSION_SUBMINOR (3 << STARVIEW_VERSION_SUBMINOR_SHIFT)
#define STARVIEW_VERSION (STARVIEW_VERSION_MAJOR | STARVIEW_VERSION_MINOR | STARVIEW_VERSION_SUBMINOR)

QString showVersion(int version);
extern bool isWinOS();

     // __DATE__ predefined ANCI C macro: compilation date of the file
QString comp_date = __DATE__;
U32 sg_starview_version = STARVIEW_VERSION;

//----------------------------------------------------SvMDIWindow::SvMDIWindow
SvMDIWindow::SvMDIWindow( QWidget* parent, const char* name)
     : QMainWindow( parent, name, WDestructiveClose ) //"StarView show  window"
{
     QPopupMenu * file = new QPopupMenu( this );
     menuBar()->insertItem( "&File", file);
     file->insertItem( "&Close", this, SLOT(closeWindow()), CTRL+Key_C );
     windowsMenu = new QPopupMenu( this );
     windowsMenu->setCheckable( TRUE );
     connect( windowsMenu, SIGNAL( aboutToShow() ),
	      this, SLOT( windowsMenuAboutToShow() ) );
     menuBar()->insertItem( "&Windows", windowsMenu );
     QVBox* vb = new QVBox( this );
     vb->setFrameStyle( QFrame::StyledPanel | QFrame::Sunken );
     ws = new QWorkspace( vb );
     setCentralWidget( vb );
   
     setMaximumSize(875,380); 
     resize(380,346);
     setMinimumSize(333,90);
}
SvMDIWindow::~SvMDIWindow()
{    
}
void SvMDIWindow::windowsMenuAboutToShow()
{
     windowsMenu->clear();

     QWidgetList windows = ws->windowList();

     for ( int i = 0; i < int(windows.count()); ++i ) 
     {	 	 	 
	  int id = windowsMenu->insertItem(windows.at(i)->caption(),
					   this, SLOT( windowsMenuActivated( int ) ) );
	  windowsMenu->setItemParameter( id, i );	     
	  windowsMenu->setItemChecked( id, ws->activeWindow() == windows.at(i) );  	      
     }
}
int SvMDIWindow::isWindowOpen(QString caption)
{
     int i;
     QWidgetList windows = ws->windowList();
     for ( i = 0; i < int(windows.count()); ++i ) 
     {	 
	  if( windows.at(i)->caption() == caption )
	       break;
     }
     return i;
}
void SvMDIWindow::windowsMenuActivated( int id )
{      
     QWidget* w = ws->windowList().at( id );
     if ( w ) {
	  w->showNormal();
	  w->setFocus();
     }
}
void SvMDIWindow::closeWindow()
{
     SvTableWindow* m = (SvTableWindow*)ws->activeWindow();
     if ( m )
	  m->close();
}
void SvMDIWindow::newDoc()
{
     SvMDIWindow *ed = new SvMDIWindow(this, "newDoc");
     CHECK_PTR( ed );
     ed->show();
}
void SvMDIWindow::showDoc(QWidget * q)
{  
     setCentralWidget(q );
     show();
}
SvTableWindow* SvMDIWindow::mdiDoc()
{
     SvTableWindow* w = new SvTableWindow( ws, 0, WDestructiveClose );
     w->setCaption("unnamed document");
     if ( ws->windowList().isEmpty() )
	  w->showMaximized();
     else
	  w->show();
     return w;
}
//------------------------------------------------------------SvTableWindow
SvTableWindow::SvTableWindow( QWidget* parent, const char* name, int wflags )
     : QMainWindow( parent, name, wflags )
{
     table = new MyTable( numRows, numCols, this, "Chip"  );
     CHECK_PTR( table );
     table->setFont( QFont::defaultFont() );
     firstTable  = false;
     svDeviceNum = 0;
     prevValue   = 0;
     saveTableAccel  = 0;   
     frame_prevValue = 0;
     deleteConnPopup = 0;
     deleteMcastPopup= 0;
     m_currentRow = -1;
     setFocusProxy( table );
     setCentralWidget( table );
     setMaximumSize(875,380); 
     isUpdatingTable = false;
     QWidget::setEnabled (true);
    
     // create accels for myWindow, adds CTRL + Key_S accelerator
    saveTableAccel = new QAccel( this );        
    saveTableAccel->connectItem(saveTableAccel->insertItem(CTRL + Key_S), 
                     this,SLOT(writeTableToFile()) );
     QWidget::setMouseTracking(true);
}
//------  static members
QString SvTableWindow::k_mb = "M"; //"Kb"
int SvTableWindow::DIVIDSER = 0x10000; //0x10 //

SvTableWindow::~SvTableWindow()
{
     if(prevValue)
	  delete prevValue;
     if(frame_prevValue)
	  delete frame_prevValue;
     if(deleteConnPopup)
	  delete deleteConnPopup;
     if(deleteMcastPopup)
	  delete deleteMcastPopup;
}
void SvTableWindow::quitWindow()
{
     if(isUpdatingTable)	
	  QTimer::singleShot( 10, this, SLOT(closeWindow()) ); 
     else
	  close();
}
void SvTableWindow::closeWindow()
{
     if(isUpdatingTable)	
	  QTimer::singleShot( 10, this, SLOT(quitWindow()) ); 
     else
	  close();
}
void SvTableWindow::closeEvent( QCloseEvent* ce)
{
     if(isUpdatingTable)	
	  QTimer::singleShot( 30, this, SLOT(quitWindow()) ); 
     else
	  ce->accept();    
}
void SvTableWindow::resizeWin(int colNumber)
{
     for(int ii = 0; ii < table->numCols(); ii++) 
     {
	  table->adjustColumn( ii );
     } 
     table->setCurrentCell(-1, -1);

     int y = (int)(table->rowHeight(0)*(table->numRows() + 1.23));
     int x = (int)(table->cellGeometry(0,table->numCols() - 1).topRight().x() + 
		   table->columnWidth(colNumber));
     
     if( table->numRows() > 21)
     {
	  x += 10; 
	  setMaximumSize(x, y + 20);
	  y = (int)(table->rowHeight(0)*22.9);
     }
     else
	  setMaximumSize(x, y + 20);

     show();
     resize(x, y); 
}
//----------------------------------------------------------------writeConnToFile
void SvTableWindow::writeTableToFile()
{
     int w = 10, count, printNumCols; 
     QString fileName = "table_" + name + "_at_" + QString("%1").arg(QTime::currentTime().hour()) + 
	  "_" + QString("%1").arg(QTime::currentTime().minute()) + ".txt";
     QFile f(fileName);
     if ( !f.open(IO_WriteOnly | IO_Translate)){   //IO_ReadWrite IO_Raw
	  qWarning(QString("Could not write to %1").arg(fileName));
	  return ;
     }
     QString str_name = name.right(w);

     if(str_name == "Connection")
	  w = 13;
     else if(str_name == "ShowCredit")
     {
	  str_name = "Credits";
	  w = 8;
     }
     else
	  w = 10;

     QTextStream sh( &f );
     if(str_name != "ShowPorts")
     {
	  sh << setw(w) << (const char *)str_name;
	  for(count = 0; count < table->numCols(); count++)
	  {
	       if(!table->horizontalHeader()->label(count).stripWhiteSpace().isEmpty())
	       {
		    if(count == 0 && table->horizontalHeader()->label(0) == " FID ")
			 sh << setw(11) << (const char *)(table->horizontalHeader()->label(count));
		    else
			 sh << setw(w) << (const char *)(table->horizontalHeader()->label(count));
		    
	       }
	       else
		    break;
	  }	
	  sh << endl; 
	  printNumCols = count;
	  for(count = 0; count < table->numRows(); count++) 
	  {		
	       print_Table(sh, count, printNumCols, w);
	  }
     }
     else
     {
	  sh << "Arubas " << range[0] << endl;
	  sh << "Root " << svDeviceNum << endl;
	  sh << "Bahamas " << range[1] << endl;
	  for(count = 0; count < table->numCols(); count++)
	  {
	       if(table->horizontalHeader()->label(count).stripWhiteSpace().isEmpty())
		    break;
	  }	
	  printNumCols = count;
	  for(count = 0; count < table->numRows(); count++) 
	  {
	       for(int i = 0; i < printNumCols; i++)
	       {
		    sh << (const char *)(table->text( count, i)).stripWhiteSpace() << " ";	
	       }	
	       sh << endl;    
	  }
	  sh << "z" << endl;
     }     
     f.close();     
}
//---------------------------------------------------------------Chip::print_node
QTextStream & SvTableWindow::print_Table(QTextStream &s, U32 countRow, int printNumCols, int w)
{
     s << setw(w) <<(const char *)(table->verticalHeader()->label(countRow));
     for(int i = 0; i < printNumCols; i++)
     {
	  if(i == 0 && table->horizontalHeader()->label(0) == " FID ")
	       s << setw(11) << (const char *)(table->text( countRow, i));	
	  else
	       s << setw(w) << (const char *)(table->text( countRow, i));	
     }	
     s << endl;    

     return s;
}
//------------------------------TableItem::TableItem
TableItem::TableItem( QTable *t, EditType et, const QString &txt, bool align) 
     : QTableItem( t, et, txt ), isRightAlignment (align)
{}
void TableItem::paint( QPainter *p,  const QColorGroup &cg, const QRect &cr, bool selected )
{
     QColorGroup temp(cg);
     QTableItem::paint( p, g, cr, selected );
}
int TableItem::alignment() const { 
    return ( isRightAlignment ? (AlignRight | AlignVCenter) : QTableItem::alignment()) ;
}
//------------------------------MyTable::MyTable
MyTable::MyTable(int numRows, int numCols, QWidget* parent, const char* name)
     : QTable( numRows, numCols, parent, name )
{}
void MyTable::mousePressEvent( QMouseEvent *  )
{}
//----------------------------------------------------------------SvTableWindow
SvMakeConnWindow::SvMakeConnWindow(QString fid_info_str, int win_type, QWidget* parent, const char* name, int wflags )
     : QMainWindow( parent, name, wflags )
{
     origin = terminus = alt_terminus = 0;
     alt_path_list = 0;
     path_list_entries = 0;
     isMakingConn = false;
     win_conn_type = win_type;
     makeConnWidget = new MakeConnWidget( fid_info_str, win_type, this, "MakeConn" );
     CHECK_PTR( makeConnWidget );
     makeConnWidget->setFont( QFont::defaultFont() );
     setFocusProxy( makeConnWidget );
     setCentralWidget( makeConnWidget );
     setMaximumSize(275,380); 
     QWidget::setEnabled (true);
    
     QWidget::setMouseTracking(true);
}
SvMakeConnWindow::~ SvMakeConnWindow()
{
   if(alt_path_list)
      delete []alt_path_list;
}

//----------------------------------------------------------- MakeConnWidget
MakeConnWidget::MakeConnWidget(QString fid_info_str, int win_type, QWidget *parent, const char *name)
    : QGroupBox( 0, Horizontal, "", parent, name )
{
    setMargin( 10 );

    QVBoxLayout* box = new QVBoxLayout( layout() );  

    // widget which is used for layouting
    QHBoxLayout *row0 = new QHBoxLayout( box );
    row0->setMargin( 5 );

    fid_info_label = new QLabel(fid_info_str, this);
    row0->addWidget( fid_info_label );

    QHBoxLayout *row01 = new QHBoxLayout( box );
    row01->setMargin( 5 );

    // Create a Label
    dstFID_label = new QLabel( "Alternate FID: ", this);
    row01->addWidget( dstFID_label );

    // Create a Combobox 
    dstFID_combo = new QComboBox( TRUE, this );
    dstFID_combo->setSizeLimit(16);

    row01->addWidget( dstFID_combo );
    dstFID_combo->insertItem( "", -1);
  
    QHBoxLayout *row1 = new QHBoxLayout( box );
    row1->setMargin( 5 );

    // Create a Label
    alt_dst_trans_addr_label = new QLabel( "Alt Trans address: ", this);
    row1->addWidget( alt_dst_trans_addr_label );

    // Create a Combobox 
    alt_dst_trans_addr_combo = new QComboBox( TRUE, this );
    alt_dst_trans_addr_combo->setSizeLimit(16);

    row1->addWidget( alt_dst_trans_addr_combo );
    alt_dst_trans_addr_combo->insertItem( "0");
    alt_dst_trans_addr_combo->insertItem( "8000", -1 );
    alt_dst_trans_addr_combo->insertItem( "10000", -1 );
    alt_dst_trans_addr_combo->insertItem( "20000", -1 );
    alt_dst_trans_addr_combo->insertItem( "40000", -1 );
    alt_dst_trans_addr_combo->insertItem( "80000", -1 );

    changeDstFIDButton = new QPushButton( this, "changeDstFIDButton" );
    CHECK_PTR( changeDstFIDButton );
    changeDstFIDButton->setText( tr( "&Change Dstination FID" ) );
    row01->addWidget( changeDstFIDButton );

    if(win_type == SV_SHOW_PRIM_CONN_WIN)
    {
       changeDstFIDButton->hide();
    }
    dstFID_label->hide();      
    dstFID_combo->hide();
    alt_dst_trans_addr_label->hide();      
    alt_dst_trans_addr_combo->hide();

    QHBoxLayout *row12 = new QHBoxLayout( box );
    row12->setMargin( 5 );

    // Create a Label
    QLabel* label = new QLabel( "Translation address: ", this);
    row12->addWidget( label );

    // Create a Combobox 
    dst_trans_addr_combo = new QComboBox( TRUE, this );
    dst_trans_addr_combo->setSizeLimit(16);

    row12->addWidget( dst_trans_addr_combo );
    dst_trans_addr_combo->insertItem( "0");
    dst_trans_addr_combo->insertItem( "8000", -1 );
    dst_trans_addr_combo->insertItem( "10000", -1 );
    dst_trans_addr_combo->insertItem( "20000", -1 );
    dst_trans_addr_combo->insertItem( "40000", -1 );
    dst_trans_addr_combo->insertItem( "80000", -1 );

    QHBoxLayout *row2 = new QHBoxLayout( box );
    row2->setMargin( 5 );

    label = new QLabel( "Size: ", this );
    row2->addWidget( label );

    size_combo = new QComboBox( TRUE, this );
    size_combo->setSizeLimit(16);
    row2->addWidget( size_combo );
    size_combo->insertItem( "8000", -1 );
    size_combo->insertItem( "1000", -1 );
    size_combo->insertItem( "2000", -1 );
    size_combo->insertItem( "4000", -1 );
    size_combo->insertItem( "10000", -1 );

    QHBoxLayout *row3 = new QHBoxLayout( box );
    row3->setMargin( 5 );

    label = new QLabel( "CoS: ", this );
    row3->addWidget( label );

    CoS_combo = new QComboBox( TRUE, this );
    row3->addWidget( CoS_combo );
    CoS_combo->insertItem( "6", -1 );
    CoS_combo->insertItem( "0", -1 );
    CoS_combo->insertItem( "1", -1 );
    CoS_combo->insertItem( "2", -1 );
    // CoS_combo->insertItem( "4", -1 );
    // CoS_combo->insertItem( "3", -1 );
    CoS_combo->insertItem( "5", -1 );
    CoS_combo->insertItem( "7", -1 );

    QHBoxLayout *row4 = new QHBoxLayout( box );
    row4->setMargin( 5 );

    label = new QLabel( "Channel 255: ", this);
    row4->addWidget( label );

    channel_255_combo = new QComboBox( FALSE, this );
    row4->addWidget( channel_255_combo );

    channel_255_combo->insertItem( "True", 0);
    channel_255_combo->insertItem( "False", 1);

    QHBoxLayout *row5 = new QHBoxLayout( box );
    row5->setMargin( 5 );

    if(win_type == SV_SHOW_RED_CONN_WIN)
       turn_path_label = new QLabel( "Primary path: ", this );
    else
       turn_path_label = new QLabel( "Turn path: ", this );

    row5->addWidget( turn_path_label );

    turn_path_combo = new QComboBox( TRUE, this );
    row5->addWidget( turn_path_combo );
    turn_path_combo->insertItem( "", -1 );

    QHBoxLayout *row51 = new QHBoxLayout( box );
    row51->setMargin( 5 );

    alt_turn_path_label = new QLabel( "Alternate path: ", this );

    row51->addWidget( alt_turn_path_label );

    alt_turn_path_combo = new QComboBox( TRUE, this );
    row51->addWidget( alt_turn_path_combo );
    alt_turn_path_combo->insertItem( "", -1 );

    QHBoxLayout *row6 = new QHBoxLayout( box );
    row6->setMargin( 5 );

    conn_handle_label = new QLabel( "Conn handle: ", this );
    row6->addWidget( conn_handle_label );

    conn_handle_combo = new QComboBox( TRUE, this );
    conn_handle_combo->setSizeLimit(16);
    row6->addWidget( conn_handle_combo );
    conn_handle_combo->insertItem( "", -1 );

//
     QHBoxLayout *checkBoxRow = new QHBoxLayout( box );
     checkBoxRow->setMargin( 5 );

     virtFlagCheckBox = new QCheckBox( this, "virtFlagCheckBox" );
     CHECK_PTR( virtFlagCheckBox );
     virtFlagCheckBox->setText( tr("Virtual") );
     virtFlagCheckBox->setChecked(false);
     if( isWinOS() )
	virtFlagCheckBox->setEnabled(false);

     checkBoxRow->addWidget( virtFlagCheckBox );

     primAltCheckBox = new QCheckBox( this, "primAltCheckBox" );
     CHECK_PTR( primAltCheckBox );
     primAltCheckBox->setText( tr("PrimAlt") );
     primAltCheckBox->setChecked(false);
     checkBoxRow->addWidget( primAltCheckBox );

     prefetchableCheckBox = new QCheckBox( this, "prefetchableCheckBox" );
     CHECK_PTR( prefetchableCheckBox);
     prefetchableCheckBox->setText( tr("Prefetch") );
     prefetchableCheckBox->setChecked(false);
     checkBoxRow->addWidget( prefetchableCheckBox );

#if 0
     dstShareableCheckBox = new QCheckBox( this, "dstShareableCheckBox" );
     CHECK_PTR( dstShareableCheckBox );
     dstShareableCheckBox->setText( tr("Shareable") );
     dstShareableCheckBox->setChecked(false);
     checkBoxRow->addWidget( dstShareableCheckBox );

     dstExclusiveCheckBox = new QCheckBox( this, "dstExclusiveCheckBox" );
     CHECK_PTR( dstExclusiveCheckBox );
     dstExclusiveCheckBox->setText( tr("Exclusive") );
     dstExclusiveCheckBox->setChecked(false);
     checkBoxRow->addWidget( dstExclusiveCheckBox );

//
     QHBoxLayout *checkBoxRow2 = new QHBoxLayout( box );
     checkBoxRow2->setMargin( 5 );

     dstSetParamsCheckBox = new QCheckBox( this, "dstSetParamsCheckBox" );
     CHECK_PTR( dstSetParamsCheckBox );
     dstSetParamsCheckBox->setText( tr("Params") );
     dstSetParamsCheckBox->setChecked(false);
     checkBoxRow2->addWidget( dstSetParamsCheckBox );

     dstUseChannelCheckBox = new QCheckBox( this, "dstUseChannelCheckBox" );
     CHECK_PTR( dstUseChannelCheckBox );
     dstUseChannelCheckBox->setText( tr("UseChannel") );
     dstUseChannelCheckBox->setChecked(false);
     checkBoxRow2->addWidget( dstUseChannelCheckBox );

     dstGetChannelCheckBox = new QCheckBox( this, "dstGetChannelCheckBox" );
     CHECK_PTR( dstGetChannelCheckBox );
     dstGetChannelCheckBox->setText( tr("GetChannel") );
     dstGetChannelCheckBox->setChecked(false);
     checkBoxRow2->addWidget( dstGetChannelCheckBox );

    dst_channel_combo = new QComboBox( TRUE, this );
    checkBoxRow2->addWidget( dst_channel_combo );
    dst_channel_combo->insertItem( "0", -1 );
    dst_channel_combo->insertItem( "1", -1 );
    dst_channel_combo->insertItem( "2", -1 );
    dst_channel_combo->insertItem( "4", -1 );
    dst_channel_combo->insertItem( "3", -1 );
    dst_channel_combo->insertItem( "5", -1 );
    dst_channel_combo->insertItem( "6", -1 );
    dst_channel_combo->insertItem( "7", -1 );

    // connect( virtFlagCheckBox, SIGNAL(clicked()), SLOT(virtFlagChanged()) );
#endif
    QHBoxLayout *row7 = new QHBoxLayout( box );
    row7->setMargin( 5 );

    showTurnPathButton = new QPushButton( this, "showTurnPathButton" );
    CHECK_PTR( showTurnPathButton );
    showTurnPathButton->setText( tr( "&Show TurnPath" ) );
    row7->addWidget( showTurnPathButton );

    if(win_type == SV_SHOW_RED_CONN_WIN)
    {
       //qWarning("SV_SHOW_RED_CONN_WIN");
       conn_handle_label->hide();
       conn_handle_combo->hide();
       primAltCheckBox->hide();
       showTurnPathButton->hide();
   }
    else
    {
       alt_turn_path_label->hide();
       alt_turn_path_combo->hide();

       label = new QLabel( "  ", this );
       row7->addWidget( label );
    }

    makeConnButton = new QPushButton( this, "makeConnButton" );
    CHECK_PTR( makeConnButton );
    if(win_type == SV_SHOW_RED_CONN_WIN)
       makeConnButton->setText( tr( "&Make Redundant Connection" ) );
    else
       makeConnButton->setText( tr( "&Make Connection" ) );
    row7->addWidget( makeConnButton );

    QHBoxLayout *row8 = new QHBoxLayout( box );
    row8->setMargin( 5 );

    show_handle_label = new QLabel( " ", this);
    row8->addWidget( show_handle_label );
}
//-----------------------------------------SvUtilWindow::SvUtilWindow()
SvUtilWindow::SvUtilWindow()
     : QMainWindow( 0, "application main window", WDestructiveClose )
{
     setFont( QFont("Arial", 10)); 

     file = new QPopupMenu( this );
     menuBar()->insertItem( "&File", file);    
     
     setup = new QPopupMenu( this );
     menuBar()->insertItem( "&Setup", setup );

     tools = new QPopupMenu( this );
     menuBar()->insertSeparator();
     menuBar()->insertItem( "&Tools", tools );

     help = new QPopupMenu( this );
     menuBar()->insertSeparator();
     menuBar()->insertItem( "&Help", help );

     help->insertItem( "Starview Help",  this, SLOT(about()),              Key_F1);
     help->insertItem( "About StarView", this, SLOT(aboutStarView()), CTRL+Key_F1);
     help->insertSeparator();
     connect( qApp, SIGNAL( lastWindowClosed() ), qApp, SLOT( quit() ) );

     helpWin = 0;
     statusBar()->message( "Ready", 2000 );
     resize( 350, 350 );     
}
SvUtilWindow::~SvUtilWindow()
{
}
void SvUtilWindow::closeEvent( QCloseEvent* ce )
{
     ce->accept();
     return;
}
void SvUtilWindow::about()
{
     QString  home = "starview_tutorial.txt";
    
     helpWin = new SvHelpWindow( home, ".", 0, " Starview help viewer");

     if ( QApplication::desktop()->width() > 400
	  && QApplication::desktop()->height() > 500 )
	  helpWin->show();
     else
	  helpWin->showMaximized();
     helpWin->resize( 790, 960 ); 
}
void SvUtilWindow::aboutStarView()
{    
     QMessageBox mb( "StarView",
		     "StarView V" + showVersion(sg_starview_version) + comp_date +
		     "\n\n StarView is a graphical tool providing diagnostic and" 
		     "\n analytical functions for components within a StarFabric.", 
		     QMessageBox::Information,
		     QMessageBox::Ok | QMessageBox::Default, 0, 0, this);   
     mb.setFont(QFont("Helvetica", 12, QFont::Bold));
     mb.exec();   
     mb.move(height()/3, width()/3);
     mb.adjustSize();    
}
//------------------------------------------------------------

/////////////////////////// SvHelpWindow  /////////////////////////////////


/* XPM */
static char*back[]={
     "16 16 5 1",
     "# c #000000",
     "a c #ffffff",
     "c c #808080",
     "b c #c0c0c0",
     ". c None",
     "................",
     ".......#........",
     "......##........",
     ".....#a#........",
     "....#aa########.",
     "...#aabaaaaaaa#.",
     "..#aabbbbbbbbb#.",
     "...#abbbbbbbbb#.",
     "...c#ab########.",
     "....c#a#ccccccc.",
     ".....c##c.......",
     "......c#c.......",
     ".......cc.......",
     "........c.......",
     "................",
     "......................"};

/* XPM */
static char*forward[]={
     "16 16 5 1",
     "# c #000000",
     "a c #ffffff",
     "c c #808080",
     "b c #c0c0c0",
     ". c None",
     "................",
     "................",
     ".........#......",
     ".........##.....",
     ".........#a#....",
     "..########aa#...",
     "..#aaaaaaabaa#..",
     "..#bbbbbbbbbaa#.",
     "..#bbbbbbbbba#..",
     "..########ba#c..",
     "..ccccccc#a#c...",
     "........c##c....",
     "........c#c.....",
     "........cc......",
     "........c.......",
     "................",
     "................"};

/* XPM */
static char*home[]={
     "16 16 4 1",
     "# c #000000",
     "a c #ffffff",
     "b c #c0c0c0",
     ". c None",
     "........... ....",
     "   ....##.......",
     "..#...####......",
     "..#..#aabb#.....",
     "..#.#aaaabb#....",
     "..##aaaaaabb#...",
     "..#aaaaaaaabb#..",
     ".#aaaaaaaaabbb#.",
     "###aaaaaaaabb###",
     "..#aaaaaaaabb#..",
     "..#aaa###aabb#..",
     "..#aaa#.#aabb#..",
     "..#aaa#.#aabb#..",
     "..#aaa#.#aabb#..",
     "..#aaa#.#aabb#..",
     "..#####.######..",
     "................"};

SvHelpWindow::SvHelpWindow( const QString& home_, const QString& _path,
			QWidget* parent, const char *name )
     : QMainWindow( parent, name, WDestructiveClose ),
       pathCombo( 0 ), selectedURL()
{
     readHistory();
     readBookmarks();
     setFont( QFont( "courier", 9) );
     browser = new QTextBrowser( this );
    
     browser->mimeSourceFactory()->setFilePath( _path );
     browser->setFrameStyle( QFrame::Panel | QFrame::Sunken );
     connect( browser, SIGNAL( textChanged() ),
	      this, SLOT( textChanged() ) );

     setCentralWidget( browser );

     if ( !home_.isEmpty() )
	  browser->setSource( home_ );

     connect( browser, SIGNAL( highlighted( const QString&) ),
	      statusBar(), SLOT( message( const QString&)) );

     resize( 640,700 );

     QPopupMenu* file = new QPopupMenu( this );
     file->insertItem( tr("&New Window"), this, SLOT( newWindow() ), ALT | Key_N );
     file->insertItem( tr("&Open File"), this, SLOT( openFile() ), ALT | Key_O );
#if 0
     file->insertItem( tr("&Print"), this, SLOT( print() ), ALT | Key_P );
#endif
     file->insertSeparator();
     file->insertItem( tr("&Close"), this, SLOT( close() ), ALT | Key_Q );
     file->insertItem( tr("E&xit"), qApp, SLOT( closeAllWindows() ), ALT | Key_X );

     QIconSet icon_back( QPixmap( (const char ** )back ) );
     QIconSet icon_forward( QPixmap( (const char ** )forward ) );
     QIconSet icon_home( QPixmap( (const char ** )home ) );

     QPopupMenu* go = new QPopupMenu( this );
     backwardId = go->insertItem( icon_back,
				  tr("Backward"), browser, SLOT( backward() ),
				  ALT | Key_Left );
     forwardId = go->insertItem( icon_forward,
				 tr("Forward"), browser, SLOT( forward() ),
				 ALT | Key_Right );
     go->insertItem( icon_home, tr("Ho&me"), browser, SLOT( home() ), ALT | Key_M );

     QPopupMenu* help = new QPopupMenu( this );
#if 0
      help->insertItem( tr("Starview &Glossary"), this, SLOT( glossary() ), ALT | Key_G );
      help->insertItem( tr("Starview Short Cut &Keys"), this, SLOT( shortcutKeys() ), ALT | Key_K );
      help->insertItem( tr("Starview &Command Line"), this, SLOT( commandLine() ), ALT | Key_C );
#endif
     help->insertItem( tr("&Install Qt"), this, SLOT( aboutQt() ), ALT | Key_I );

     hist = new QPopupMenu( this );
     QStringList::Iterator it = history.begin();
     for ( ; it != history.end(); ++it )
	  mHistory[ hist->insertItem( *it ) ] = *it;
     connect( hist, SIGNAL( activated( int ) ),
	      this, SLOT( histChosen( int ) ) );

     bookm = new QPopupMenu( this );
     bookm->insertItem( tr( "Add Bookmark" ), this, SLOT( addBookmark() ) );
     bookm->insertSeparator();

     QStringList::Iterator it2 = bookmarks.begin();
     for ( ; it2 != bookmarks.end(); ++it2 )
	  mBookmarks[ bookm->insertItem( *it2 ) ] = *it2;
     connect( bookm, SIGNAL( activated( int ) ),
	      this, SLOT( bookmChosen( int ) ) );

     menuBar()->insertItem( tr("&File"), file );
     menuBar()->insertItem( tr("&Go"), go );
     menuBar()->insertItem( tr( "History" ), hist );
     menuBar()->insertItem( tr( "Bookmarks" ), bookm );
     menuBar()->insertSeparator();
     menuBar()->insertItem( tr("&Help"), help );

     menuBar()->setItemEnabled( forwardId, FALSE);
     menuBar()->setItemEnabled( backwardId, FALSE);
     connect( browser, SIGNAL( backwardAvailable( bool ) ),
	      this, SLOT( setBackwardAvailable( bool ) ) );
     connect( browser, SIGNAL( forwardAvailable( bool ) ),
	      this, SLOT( setForwardAvailable( bool ) ) );


     QToolBar* toolbar = new QToolBar( this );
     addToolBar( toolbar, "Toolbar");
     QToolButton* button;

     button = new QToolButton( icon_back, tr("Backward"), "", browser, SLOT(backward()), toolbar );
     connect( browser, SIGNAL( backwardAvailable(bool) ), button, SLOT( setEnabled(bool) ) );
     button->setEnabled( FALSE );
     button = new QToolButton( icon_forward, tr("Forward"), "", browser, SLOT(forward()), toolbar );
     connect( browser, SIGNAL( forwardAvailable(bool) ), button, SLOT( setEnabled(bool) ) );
     button->setEnabled( FALSE );
     button = new QToolButton( icon_home, tr("Home"), "", browser, SLOT(home()), toolbar );

     toolbar->addSeparator();

     pathCombo = new QComboBox( TRUE, toolbar );
     connect( pathCombo, SIGNAL( activated( const QString & ) ),
	      this, SLOT( pathSelected( const QString & ) ) );
     toolbar->setStretchableWidget( pathCombo );
     setRightJustification( TRUE );
     setDockEnabled( Left, FALSE );
     setDockEnabled( Right, FALSE );

     pathCombo->insertItem( home_ );

     browser->setFocus();
}

void SvHelpWindow::setBackwardAvailable( bool b)
{
     menuBar()->setItemEnabled( backwardId, b);
}

void SvHelpWindow::setForwardAvailable( bool b)
{
     menuBar()->setItemEnabled( forwardId, b);
}

void SvHelpWindow::textChanged()
{
     if ( browser->documentTitle().isNull() )
	  setCaption( browser->context() );
     else
	  setCaption( browser->documentTitle() ) ;

     selectedURL = caption();
     if ( !selectedURL.isEmpty() && pathCombo ) {
	  bool exists = FALSE;
	  int i;
	  for ( i = 0; i < pathCombo->count(); ++i ) {
	       if ( pathCombo->text( i ) == selectedURL ) {
		    exists = TRUE;
		    break;
	       }
	  }
	  if ( !exists ) {
	       pathCombo->insertItem( selectedURL, 0 );
	       pathCombo->setCurrentItem( 0 );
	       mHistory[ hist->insertItem( selectedURL ) ] = selectedURL;
	  } else
	       pathCombo->setCurrentItem( i );
	  selectedURL = QString::null;
     }
}

SvHelpWindow::~SvHelpWindow()
{
     if(!mHistory.isEmpty()) 
     {
	  history.clear();
	  QMap<int, QString>::Iterator it = mHistory.begin();
	  for ( ; it != mHistory.end(); ++it )
	       history.append( *it );
	  
	  QFile f( QDir::currentDirPath() + "/.history" );
	  if ( f.open( IO_WriteOnly | IO_Translate )) {
	       QDataStream s( &f );
	       s << history;
	       f.close();
	  }
     }
     if(!mBookmarks.isEmpty()) 
     {
	  bookmarks.clear();
	  QMap<int, QString>::Iterator it2 = mBookmarks.begin();
	  for ( ; it2 != mBookmarks.end(); ++it2 )
	       bookmarks.append( *it2 );
	  
	  QFile f2( QDir::currentDirPath() + "/.bookmarks" );
	  if ( f2.open( IO_WriteOnly | IO_Translate )) {
	       QDataStream s2( &f2 );
	       s2 << bookmarks;
	       f2.close();
	  }
     }
}

void SvHelpWindow::glossary()
{
     pathSelected( "starview_glossary.txt" );
}

void SvHelpWindow::shortcutKeys()
{
     QFont temp = browser->font();
     browser->setFont( QFont( "courier" ) );
     pathSelected( "starview_keys.txt" );
     browser->setFont( temp );
}

void SvHelpWindow::commandLine()
{
     pathSelected( "starview_comline.txt" );
}

void SvHelpWindow::aboutQt()
{
     pathSelected( "starview_build.txt" );
}

void SvHelpWindow::openFile()
{
#ifndef QT_NO_FILEDIALOG
     QString fn = QFileDialog::getOpenFileName( QString::null, QString::null, this );
     if ( !fn.isEmpty() )
	  browser->setSource( fn );
#endif
}

void SvHelpWindow::newWindow()
{
     ( new SvHelpWindow(browser->source(), "qbrowser") )->show();
}

void SvHelpWindow::print()
{
#ifndef QT_NO_PRINTER
     QPrinter printer;
     printer.setFullPage(TRUE);
     if ( printer.setup() ) {
	  QPainter p( &printer );
	  QPaintDeviceMetrics metrics(p.device());
	  int dpix = metrics.logicalDpiX();
	  int dpiy = metrics.logicalDpiY();
	  const int margin = 72; // pt
	  QRect body(margin*dpix/72, margin*dpiy/72,
		     metrics.width()-margin*dpix/72*2,
		     metrics.height()-margin*dpiy/72*2 );
	  QFont font("times", 10);
	  QSimpleRichText richText( browser->text(), font, browser->context(), browser->styleSheet(),
				    browser->mimeSourceFactory(), body.height() );
	  richText.setWidth( &p, body.width() );
	  QRect view( body );
	  int page = 1;
	  do {
	       p.setClipRect( body );
	       richText.draw( &p, body.left(), body.top(), view, colorGroup() );
	       p.setClipping( FALSE );
	       view.moveBy( 0, body.height() );
	       p.translate( 0 , -body.height() );
	       p.setFont( font );
	       p.drawText( view.right() - p.fontMetrics().width( QString::number(page) ),
			   view.bottom() + p.fontMetrics().ascent() + 5, QString::number(page) );
	       if ( view.top()  >= richText.height() )
		    break;
	       printer.newPage();
	       page++;
	  } while (TRUE);
     }
#endif
}

void SvHelpWindow::pathSelected( const QString &_path )
{
     browser->setSource( _path );
     QMap<int, QString>::Iterator it = mHistory.begin();
     bool exists = FALSE;
     for ( ; it != mHistory.end(); ++it ) {
	  if ( *it == _path ) {
	       exists = TRUE;
	       break;
	  }
     }
     if ( !exists )
	  mHistory[ hist->insertItem( _path ) ] = _path;
}

void SvHelpWindow::readHistory()
{
     if ( QFile::exists( QDir::currentDirPath() + "/.history" ) ) {
	  QFile f( QDir::currentDirPath() + "/.history" );
	  f.open( IO_ReadOnly );
	  QDataStream s( &f );
	  s >> history;
	  f.close();
	  while ( history.count() > 20 )
	       history.remove( history.begin() );
     }
}

void SvHelpWindow::readBookmarks()
{
     if ( QFile::exists( QDir::currentDirPath() + "/.bookmarks" ) ) {
	  QFile f( QDir::currentDirPath() + "/.bookmarks" );
	  f.open( IO_ReadOnly );
	  QDataStream s( &f );
	  s >> bookmarks;
	  f.close();
     }
}

void SvHelpWindow::histChosen( int i )
{
     if ( mHistory.contains( i ) )
	  browser->setSource( mHistory[ i ] );
}

void SvHelpWindow::bookmChosen( int i )
{
     if ( mBookmarks.contains( i ) )
	  browser->setSource( mBookmarks[ i ] );
}

void SvHelpWindow::addBookmark()
{
     mBookmarks[ bookm->insertItem( caption() ) ] = caption();
}
//----------------------------------------RemoteHostWindow
RemoteHostWindow::RemoteHostWindow( const QString& home_,
				    QWidget* parent, const char *name )
     : QMainWindow( parent, name, WDestructiveClose ),
       hostCombo( 0 )
{
     QToolBar* toolbar = new QToolBar( this );
     addToolBar( toolbar, "Toolbar");
     connect = new QPushButton( this, "Open" );
     CHECK_PTR( connect );
     connect->setText( tr( "&Open Remote Fabric" ) );

     setCentralWidget( connect );
     setCaption( tr( "Open Remote Fabric" ) );
     hostLabel = new QLabel( tr( "Remote Fabric: " ), toolbar );
     hostLabel->setAlignment( AlignRight | AlignVCenter ); 
     hostLabel->adjustSize();
     hostCombo = new QComboBox( TRUE, toolbar );
     hostCombo->setAutoCompletion(true);
     hostCombo->setDuplicatesEnabled(false);
 
     portLabel = new QLabel( tr( "  Port: " ), toolbar );
     portLabel->setAlignment( AlignRight | AlignVCenter ); 
     portLabel->adjustSize();
     portCombo = new QComboBox( TRUE, toolbar );
     portCombo->setSizeLimit(4);
 
     portCombo->setAutoCompletion(true);
     portCombo->setDuplicatesEnabled(false);

     modeLabel = new QLabel( tr( "  Mode: " ), toolbar );
     modeLabel->setAlignment( AlignRight | AlignVCenter ); 
     //modeLabel->adjustSize();
     modeCombo = new QComboBox( TRUE, toolbar );
     modeCombo->setSizeLimit(8);

     modeCombo->setAutoCompletion(true);
     modeCombo->setDuplicatesEnabled(false);

     setRightJustification( TRUE );
     setDockEnabled( Left, FALSE );
     setDockEnabled( Right, FALSE );
          
     DNSdict.insert( home_, home_ );

     hostCombo->insertItem( home_ );

     portCombo->insertItem( DEFAULT_PORT );
     portCombo->insertItem( "4244" );
     portCombo->insertItem( "4245" );
     portCombo->adjustSize();

     modeCombo->insertItem( "Component" );
     modeCombo->insertItem( "Universal" );
     //modeCombo->adjustSize(); 
     modeCombo->hide();
     modeLabel->hide(); 
	if ( QFile::exists( ".hosthistory" ) ) {
	  QFile f( ".hosthistory" );
	  if ( f.open( IO_ReadOnly) ) {
	       QTextStream ts( &f );

	       while ( (!ts.eof()) )      // until end of file...
		    hostCombo->insertItem(ts.readLine());
	       f.close();
	  }
     }
     QAccel *a = new QAccel( this);        // create accels for myWindow
     a->connectItem( a->insertItem( Key_Delete ), // adds Key_Delete  accelerator
                     this,                  // to delete hostCombo entry
                     SLOT(deleteItem()) ); 

     hostCombo->adjustSize();
      
     win_width = 
	  hostLabel->width() + hostCombo->width() + 
	  portLabel->width() + portCombo->width();
     //+ 	  modeLabel->width() + modeCombo->width();

     setMaximumSize( win_width + 30, 100 ); 
}
void RemoteHostWindow::deleteItem()
{
     if(hostCombo->currentItem() <= hostCombo->count() && 
	hostCombo->currentItem() != 0)
     {
	  hostCombo->removeItem( hostCombo->currentItem() );
     }
}
void RemoteHostWindow::showAddress(int index)
{
      if ( DNSdict[hostCombo->text(index)] )
	   setCaption( "Open Remote Fabric - " + (QString)DNSdict[hostCombo->text(index)] );
      else
	   setCaption( "Open Remote Fabric ");
      connect->setFocus();
}
RemoteHostWindow::~RemoteHostWindow()
{

     if ( hostCombo->count() > 1 ) {
      QFile f(".hosthistory");

     if ( f.open( IO_WriteOnly | IO_Translate) ) {

	       QTextStream ts( &f );
	       for (int i = 1; i < hostCombo->count(); i++ )
		    ts << hostCombo->text(i) << endl;	 
	       f.close();
	  } 
	  else
	  {
	       QFile::remove(".hosthistory");
	       QFile f(".hosthistory");
	       
	       if ( f.open( IO_WriteOnly | IO_Translate) ) {
		    
		    QTextStream ts( &f );
		    for (int i = 1; i < hostCombo->count(); i++ )
			 ts << hostCombo->text(i) << endl;	 
		    f.close();
	       }
	  }
     }
}
QString showVersion(int version)
{
   QString str;
   U8 b3 = (version & 0xFF0000)>>16;
   if(b3)
      return str.sprintf( "%d.%d.%d ", version & 0xFF,(version & 0xFF00)>>8, b3);
   else
      return str.sprintf( "%d.%d ", version & 0xFF,(version & 0xFF00)>>8);
}

///////////////////////////////////////////////////////////////////

/*
 */
