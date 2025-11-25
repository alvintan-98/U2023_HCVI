
#ifndef APPLICATION_H
#define APPLICATION_H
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
 * @(#)$RCSfile: application.h,v $ $Revision: 1.32.2.12.2.6 $ (StarGen) $Date: 2004/04/15 23:32:25 $
 */

#include <qapplication.h>
#include <qlayout.h>
#include <qtable.h>
#include <qmenubar.h>
#include <qtoolbar.h>
#include <qstatusbar.h>
#include <qmultilineedit.h>
#include <qfiledialog.h>
#include <qmessagebox.h>
#include <qworkspace.h> 
#include <qaccel.h>
#include <qpushbutton.h>
#include <qtoolbutton.h>
#include <qlabel.h>
#include <qcombobox.h>
#include <qprinter.h>
#include <qmap.h>
#include <qtextbrowser.h>
#include <qgroupbox.h>
#include <qcheckbox.h>

#include "sgcommon.h"

class QTextStream;

#define TEXTFILEDIR "" //"c:\\code\\starview"


const int numRows = 13;		      // Tablesize: number of rows
const int numCols = 30;		      // Tablesize: number of columns

enum conn_win_types
{ 
     SV_SHOW_PRIM_CONN_WIN,  
     SV_SHOW_ALT_CONN_WIN,  
     SV_SHOW_RED_CONN_WIN,  
};

class RemoteHostWindow : public QMainWindow
{
    Q_OBJECT
private:
    QLabel *hostLabel, *portLabel, *modeLabel;

public:
    int win_width;
    QPushButton *connect;    
    QComboBox   *hostCombo;
    QComboBox   *portCombo;
    QComboBox   *modeCombo;
    QDict<char> DNSdict;

    RemoteHostWindow( const QString& home_, 
		      QWidget* parent = 0, const char *name=0 );
    ~RemoteHostWindow();
public slots:
    void showAddress(int);
    void deleteItem();
};
//-------------------------------------------SvHelpWindow
class SvHelpWindow : public QMainWindow
{
    Q_OBJECT
public:
    SvHelpWindow( const QString& home_,  const QString& path, QWidget* parent = 0, const char *name=0);
    ~SvHelpWindow();

private slots:
    void setBackwardAvailable( bool );
    void setForwardAvailable( bool );

    void textChanged();
    void glossary();
    void shortcutKeys();
    void commandLine();
    void aboutQt();
    void openFile();
    void newWindow();
    void print();

    void pathSelected( const QString & );
    void histChosen( int );
    void bookmChosen( int );
    void addBookmark();
    
private:
    void readHistory();
    void readBookmarks();
    
    QTextBrowser* browser;
    QComboBox *pathCombo;
    int backwardId, forwardId;
    QString selectedURL;
    QStringList history, bookmarks;
    QMap<int, QString> mHistory, mBookmarks;
    QPopupMenu *hist, *bookm;    
};

///////////////////  /class SvUtilWindow  //////////////


//-------------------------------------------SvUtilWindow
class SvUtilWindow : public QMainWindow
{
     Q_OBJECT

public:
     SvUtilWindow();
     ~SvUtilWindow();
    
protected:
     int id;
     QPopupMenu * file;
     QPopupMenu * help;
     QPopupMenu * setup;
     QPopupMenu * tools;
     QToolBar   * fileTools;    
     QString      filename;
     QGuardedPtr<SvHelpWindow> helpWin;
     void closeEvent( QCloseEvent* );

private slots:
     void about();
     void aboutStarView(); 
};
class MyTable : public QTable
{
     Q_OBJECT

public:
     MyTable( int numRows, int numCols, QWidget * parent = 0, const char * name = 0 );

public slots:

	  void mousePressEvent( QMouseEvent * );
};
typedef QArray<U32> PrevValue;
typedef QVector<PrevValue> PrevValueArr;
//---------------------------------------------------------------SvTableWindow
class SvTableWindow : public QMainWindow
{
     Q_OBJECT

public:
     static QString k_mb;
     static int DIVIDSER;
     int m_currentRow;
     U32 range[3];
     U32 svDeviceNum;
     bool isUpdatingTable;
     PrevValueArr *prevValue;
     PrevValueArr *frame_prevValue;
     MyTable *table;
     QAccel  *saveTableAccel;
     QPopupMenu *deleteConnPopup;
     QPopupMenu *deleteMcastPopup;
     QString name;
     bool firstTable;
     SvTableWindow( QWidget* parent, const char* name, int wflags );
     ~ SvTableWindow();
     QTextStream & print_Table(QTextStream &s, U32 countRow, int printNumCols, int w);

public slots:
     void quitWindow();
     void closeWindow();
     void writeTableToFile();
     void resizeWin(int colNumber);
     void closeEvent( QCloseEvent* );
};
//---------------------------------------------------------------TableItem 
class TableItem : public QTableItem
{
private:
     bool isRightAlignment;

public:
     QColorGroup g;

     TableItem( QTable *t, EditType et, const QString &txt, bool align = false);
     void paint( QPainter *p, const QColorGroup &cg, const QRect &cr, bool selected);
     int  alignment() const;
};
//---------------------------------------------------------------SvMDIWindow
class SvMDIWindow : public QMainWindow
{
     Q_OBJECT
private:
     QPopupMenu* windowsMenu;

public:
     QWorkspace* ws;
     SvMDIWindow(QWidget* parent, const char* name);
     ~ SvMDIWindow();
     public slots:
     SvTableWindow* mdiDoc();
     void windowsMenuAboutToShow();
     void windowsMenuActivated( int id );
     int isWindowOpen(QString caption);
     void closeWindow();
     void showDoc(QWidget * q);
     virtual void newDoc();
};
//---------------------------------------------------------------end SvMDIWindow
//---------------------------------------------------------------MakeConnWidget

class MakeConnWidget : public QGroupBox
{
    Q_OBJECT

public:
    QLabel      *fid_info_label;
    QLabel      *dstFID_label;
    QLabel      *turn_path_label;
    QLabel      *alt_turn_path_label;
    QLabel      *conn_handle_label;
    QLabel      *show_handle_label;

    QLabel      *alt_dst_trans_addr_label;
    QComboBox   *alt_dst_trans_addr_combo;

    QComboBox   *dst_trans_addr_combo;
    QComboBox   *dstFID_combo;
    QComboBox   *size_combo;
    QComboBox   *CoS_combo;
    QComboBox   *channel_255_combo;
    QComboBox   *turn_path_combo;
    QComboBox   *alt_turn_path_combo;
    QComboBox   *conn_handle_combo;

    QCheckBox   *virtFlagCheckBox;           
    QCheckBox   *primAltCheckBox;           
    QCheckBox   *prefetchableCheckBox;           
    QCheckBox   *dstShareableCheckBox;           
    QCheckBox   *dstExclusiveCheckBox; 
  
    QCheckBox   *dstSetParamsCheckBox;  
    QCheckBox   *dstUseChannelCheckBox;   

    QCheckBox   *dstGetChannelCheckBox;   
    QComboBox   *dst_channel_combo;

    QPushButton *changeDstFIDButton;
    QPushButton *showTurnPathButton;
    QPushButton *makeConnButton;

    MakeConnWidget( QString fid_info_str, int win_type, QWidget *parent = 0, const char *name = 0 );
};

//---------------------------------------------------------------SvMakeConnWWindow
class SvMakeConnWindow : public QMainWindow
{
     Q_OBJECT

public:
     bool isMakingConn;
     U32  origin, terminus, alt_terminus; 
     int win_conn_type;
     int path_list_entries;
     QString name;
     U32 * alt_path_list;
     MakeConnWidget * makeConnWidget;
     SvMakeConnWindow( QString fid_info_str, int win_type, QWidget* parent, const char* name, int wflags );
     ~ SvMakeConnWindow();
public slots:
     void showDstFidCombo();

};

#endif  //APPLICATION_H

/*
 */
