
#ifndef VIEW_H
#define VIEW_H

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
 * @(#)$RCSfile: view.h,v $ $Revision: 1.29.2.18.2.8 $ (StarGen) $Date: 2004/04/14 23:38:23 $
 */

#include <qsplitter.h>
#include <qgroupbox.h>
#include <qpicture.h>

#include "application.h"
#include "chip.h"
#include "ioctldevice.h"

enum popup_node_commands
{ 
     SV_SHOW_PORTS,  
     SV_SHOW_SFC_HEADER,
     SV_MAKE_CONNECTION,
     SV_MAKE_RED_CONNECTION,
     SV_SHOW_CONNECTION,
     SV_MAKE_MULTICAST,
     SV_SHOW_MULTICAST,
     SV_SHOW_CREDITS,
     SV_TUNE_BIT,
     SV_SHOW_REG,
     SV_SHOW_ELP,
     SV_FLASH_LEDS
};

class SvLink{
public:
     U32 src;
     U32 port_from;
     U32 dst;
     U32 port_to;
     SvLink( U32 _src, U32 _port_from, U32 _dst, U32 _port_to);
};

class SetClearBitWindow : public QMainWindow
{
    Q_OBJECT
private:
    QComboBox     *bitComboBox;
    QGroupBox	  *buttonGroupBox;
    QLabel        *offsetLabel, *bitLabel;
    QDict<QString> offsetDict;

public:
    U32 svDeviceNum;
    QComboBox     *offsetComboBox;
    QPushButton   *clearBitButton; 
    QPushButton   *setBitButton;

    SetClearBitWindow( SvDevice * SvDevice, 
		      QWidget* parent = 0, const char *name=0 );
    ~SetClearBitWindow();
public slots:
    void showOffset(int);
    void showOffset(const QString & text );
    U32 getOffset();
    U8 getValue(U8 * u8value, bool set_bit);
};
//------------------------------------------SvCalcShortestPaths
class SvCalcShortestPaths : public QWidget
{
      Q_OBJECT
public:  
     U32  pathNode[SG_GRAPH_COMP_PORT_MAX];
     U32  adjPort[SG_GRAPH_COMP_PORT_MAX];
     U32  turn[SG_GRAPH_COMP_PORT_MAX]; 
     U32  dst, TC, maxTC, path_count;
     bool shortestPath1, shortestPath2;

     SvCalcShortestPaths(U32 _dst, 
			 QWidget *parent = 0, const char *name = 0);
     ~SvCalcShortestPaths();
     void setCalcShortPath(U32 _dst);
};

//------------------------------------------------------------Elp
class ElpFolder : public QObject
{
    Q_OBJECT
public:
    U32           entryNum;
    QString       elpName;
    sg_spc_elp_t *elp; 

    ElpFolder( ElpFolder *parent, const QString &name );
    ElpFolder( ElpFolder *parent, const QString &name, U32 num );
    ~ElpFolder(){}
    QString getElpName() { return elpName; }
};
// -----------------------------------------------------------------
class ElpFolderListItem : public QListViewItem
{
public:
    ElpFolderListItem( QListView *parent, ElpFolder *f );
    ElpFolderListItem( ElpFolderListItem *parent, ElpFolder *f );

    void insertElpSubFolders( const QObjectList *lst );
    ElpFolder *folder() { return elpFolder; }

protected:
    ElpFolder *elpFolder;
};
// -----------------------------------------------------------------
class SvElpListViews : public QSplitter
{
    Q_OBJECT
private:
     QSplitter   * elpsplitter;

public:
     U32 svDeviceNum;
     QListView   * elpListView;
     QList<ElpFolder> * lstElp;
     SvTableWindow    * elpWin;

    SvElpListViews( QWidget *parent = 0, const char *name = 0 );
    ~SvElpListViews()
    {}
     void populateElpTable(); 
     void setupElpFolders();
     void setupElpFoldersInBackOrder();
};

class SvMakeMCastWindow;

typedef QVector<SvDevice>       SvDevices;
typedef QVector<QPoint>		RowOfPoints;
typedef QVector<SvDevice>       RowOfSvDevices;
typedef QVector<RowOfSvDevices> SvDeviceMatrix;
typedef QVector<SvTableWindow>  Tables;  
typedef QVector<SvLink>         SvLinks;  
   
//------------------------------------------------------------------------SvFabric
//create view of the fabric
class SvFabric : public QWidget, public SvIOCTL 
{
     Q_OBJECT
private:
     QGuardedPtr<SvElpListViews>    elpView; //save Ptr
     QGuardedPtr<SvTableWindow>     mdiWin;
     QGuardedPtr<SvMakeConnWindow>  makeConnWin;
     QGuardedPtr<SvMakeMCastWindow> makeMCastWin;
     SetClearBitWindow * setClearBitWindow;
     SvMDIWindow   * display;    
     QPushButton   * windows;
     QPoint          point;
     QPointArray     line; 
     QPopupMenu    * CSR;
     QPicture      * pict;
     QPrinter      * printer;    
     QPainter      * painter;
     QTimer        * updateCreditTimer;
     QTimer        * allNodesCreditTimer;            

     U32  bridgeCount;
     U32  origin, terminus; 
     U32  local_fid, local_num;
     U32  redrawIt, brknPort;
     int  rotate, clrCnt; 

     bool showAllShortPaths;
     bool showCalcShortPaths;
     bool showCreditCounters;
     bool display_destroyed; 
     bool isPaintShortPath;
     bool isAliasNameUpdated;
     bool isPaintRealShortPath;
     bool isPaintRealShortPaths;
     bool showPic, showConnPath;    
     bool eraseLane, moved, linkBroken; 
     bool bool_initSvDevices, write_to_file;
     
     QString fileFabric_oct;
     QString fileFabric_dec;
     QString fileFabric_fidFormat;     
     QString fwrite_reg;
     QString read_fabric;
     QString fread_reg;
     QString fread_conn;
     QString fwrite_conn;
     QString vfile_fab;  //read from file or from fabric ( = "" )     
     QString read_file;     
public:  
     SvLinks        * mismatchLinks;
     SvDevices      * svDevices;
     SvDeviceMatrix * deviceMatrix;
     QGuardedPtr<SvTableWindow> Win;
     QGuardedPtr<SvCalcShortestPaths> calcShortPath;
 
     U32  deviceNumCount, drawNodeLinesNum;
     U32  max_col, rWith_max_col;
     U32  brknSvDevice;
     int  base, wSize, STEP; 
     int  frameWidth, frameHeight;
     int  centerX, centerY, resizeX, resizeY;
     double zoom, coef, scaleSize;
 
     bool rotateSvDevices; 
     bool draw_Picture;
     bool showMismatchLinks;
     bool isReverseOrder, isShowLegend;
     bool showConnection, showColorTC, showTreeCon;   

     QString fileFabric_hex; 
     QString file_layout;
     QString aliasNamesFile;
     QString pictureFile;
     QString error_message;

     SvFabric( QWidget * parent = 0, const char * name = 0, 
	   QString read_fabric = "", QString flename_reg = "", 
	   QString file_fab = "", int frame_width = 4*SvDevice::D, int frame_height = 4*SvDevice::D,
	   bool write_to_file = false, bool rotateSvDevices = false, SvClient * clientSocket = 0 );
     ~SvFabric();
     void showCreditsTable(void (SvFabric::*f)(), SvTableWindow *Win, QTimer *allNodesCreditTimer);

signals:
     void signalFabricInitialized();

public slots:     

      //init from a Driver block

  //init Fabric common block
     void setInitSvDevices(bool inSvDevices = true);
     U32  getDevCount();
     U32  getLocalFID();
     void setDevCount(U32 devNum);

     //init Fabric
     void initSvDevices(QString file_fab = "");
     void ioctl_nodes();	 
     bool processNode();
     U32  updateNode();
     void initNode();
     int  setPortsBundled(SvDevice * SvDevice);
     int  setPorts(SvDevice * svDevice, U32 *lstCSR, U32 *portToLinkMap,
		   U32 *linkPartnerTEN, U32 *pstCSR, U32 *linkDiffPair);
     int  updateLinkPortState();
     bool isInitSvDevices();
     void initSvFabric();

     int  updatePortFidsState();
     int  getReadPortFids(SvDevice * svDevice);
     int  setReadPortFids(SvDevice * svDevice, U32 *lstCSR, U32 *portToLinkMap,
			 U32 *linkPartnerTEN, U32 *pstCSR, U32 *linkDiffPair);
     U32  getSvDeviceNum(U32 checking_fid);
     void paintMismatchLinks();
     void paintMismatchLink(U32 link);

     //init Remote Fabric
     void remoteInitSvDevices();
     void readyInitFromSocket();
     int  setRemoteElpInfo(SvDevice * SvDevice);
     int  setRemotePortsBundled(SvDevice * SvDevice);
     void fabricInitialized();

     int  before_destroyed();
     virtual void run();

      //Layout block
     U32  setAdjTurnPathsParentInfo();
     void svDeviceLayout(U32 countSvDevice); 
     void putSvDevicesInOrder();
     void fitInTheFrame();
     void fitInFabricGraph();
     void adjustFabricSize(int *fabricSize, int *right_edge, 
			   int *left_edge, int *bottom_edge);
     void treeLayout();
     void putSvDevicesInReverseOrder();
     void ReversetreeLayout();
     void readyRotate();
     void rotateEdgesUp();
     void changeTreeHead();

     bool isSameTCconnected(SvDevice * SvDevice);
     void setAllSvDevicesSelected( bool selected = true);

     int  getSizes(int *right_edge,int *left_edge, int *bottom_edge);    
     void centerTheFabric();
     int  findRightFabricEdge();
     int  findLeftFabricEdge();
     int  findBottomFabricEdge();
     void printFabric();

     //Paint, move, rotate, show block 
     void zoomGen(double z); 
     void turnRight();
     void turnLeft();

	  //init from and save to a File block
     void initFromFile(QString flename, QString flename1, int base = 16);
     void initNodeFromString(QString s, int base = 16);
     void initRegFromFile(QString flename);    
     void initRegFromString( QString s );     
     void initConnFromFile(QString flename);
     void initConnFromString( QString s, int connCount );
     bool writeConnToFile(U32 count, QString flename, int flag = QTextStream::hex);
     QTextStream & print_conn(QTextStream &s, U32 count, int flag, int w);
     bool save_Fabric();
     bool saveLayout();
     bool loadLayout();
     bool initLayoutFromString( QString s, int base = 16);
     void savePicture();
     void showPicture();
     //Alias block
     void setAliasName();
     bool initAliasNamesFromString( QString s, int base = 16);
     bool saveAliasNames();
     bool loadAliasNames();


      // write 2 Head lines to the files
     void writeHead( QString filename, int w);
     void writeHeadGen(int w, QTextStream &s);
     void writeRegHead(QString flename, int w = 10);
     void writeRegHeadGen( QTextStream &s, int w = 10);
     void writeConnHead(QString flename, QString * connName, int w);
     void writeLayuotHead(QString flename, int w);
     void writeAliasNamesHead(QString flename, int w);

      
       //calculation block
     int  findShortDist(U32 from, U32 portFrom, U32 to, U32 portTo);//Between 2 ports
     int  calcShortestPath(U32 dst);
     void setShortestPath(U32 calc_path);
     bool thePath();
     bool isDeviceUnique();
     bool nextStep();
     int  numOfChildren(SvDevice * SvDevice);
     U32  findSvDeviceNum(U32 fid1);
     U32  getDstSvDevice(U32 i, U32 portFrom);

     // Popup MDI Window
     void showPopup(U32 i);     
     void showClickedPorts();
     void showPorts(U32 i);
     void showClickedSFC();
     void showSFC(U32 i);
     void showClickedCredits();
     void showSetClearBitWindow();
     void setBit();
     void clearBit();
     int  updateBit(bool set_bit);
     void showIOCTLShortPath();
     void showAllPaths();
     void showAllPathsWin();
     void showAllshortestPaths();
     void showCalcShortestPaths();
     void showConnectionPath();
     void populateClickedCredits();
     int  populateNodeCredits(sg_reg_val_ioctl_t * reg,  
			     SvTableWindow* Win, int nodeNum, int countRow = 0);
     void populateNodesCredits();
     void showCredits();
     void stopTimers();
     bool stopTimersForCredits();
     bool stopTimersForClickedCredits();
     bool stopTimersFor8B10B();
     bool stopTimersForFrames();
     bool stopTimersForAnyReg();
     void showElpReg( QListViewItem* lVItem );
     void populateElpEntry(ElpFolder *elpfold, QString *fieldName, U32 max);

     void showConn();
     bool isTableExist(QString fid_util);
     void showFabricPorts();
     void populateFabricPorts(SvTableWindow *Win);
     void show8B10B();
     void populate8B10Breg();
     int  populateNode8B10Breg(sg_reg_val_ioctl_t * reg, 
			       SvTableWindow* mdiWin, int nodeNum, int countRow);
     void updateCell(SvTableWindow* mdiWin, U32 ii, int &j, int value);
     void showFrames();
     void showLines();
     void updateKbMb();
     void populateFrames();
     void populateLineK_MBperSec(SvTableWindow* mdiWin, int link, int col, 
				 int countRow, U32 value, U32 frame_range);
     int  populateNodeFrames(sg_reg_val_ioctl_t * reg, 
			       SvTableWindow* mdiWin, int nodeNum, int countRow);
     void setAnyReg();
     void showAnyReg();
     void populateAnyReg();
     int  populateNodeAnyReg(sg_reg_val_ioctl_t * reg, 
			       SvTableWindow* mdiWin, int nodeNum, int countRow);
     void showElpReg();
     void initElpListView();
     void isDisplayNull();
     void active_Window();
     void blinkCommand();
     void blinkTheLid();
     void stop_blink_command();
     void quit_Blink_Command();

     //Make conn commands
     void showMakePrimConnWin();
     void showMakeConnWin(int win_type = 0);
     void makeConnCommand();
     void showTurnPathsCommand();
     void updateTurnPathsCombo();
     void paintTheFixedConnPath(int index);
     void paintTheAltFixedConnPath(int index);
     void showMakeRedConnWin();

     void deleteConnection(int row, int col, int button);
     void deleteConnCommand();
     void setConnWinCaption();
     void setMcastWinCaption();  
     void makeMCastCommand();
     void deleteMCastButtonCommand();
     void showMCastWin();
     void showMcastGroup();
     void populateMcastWin(SvTableWindow* Win, U32 srcFid);
     void active_MCastWindow();
     void deleteMcastGroupCommand();
protected slots:

     // paint
     U32  getDstPort(U32 src, U32 dst);     
     void paintPortConnection(U32 i, bool rotateAndPaint);
     void paintPortConnections(bool rotateAndPaint);
     void paintPortConnByTC(bool rotateAndPaint);    
     void paintShortPath(U32 path_count = 0);
     void paintAllShortPaths();
     QString paintTurnPath(U32 src, U32 dst, U32 turn_path);
     QString paintRealShortPath();
     void paintThePath(int, int, int, const QPoint &);
     void paintTheAllPaths(int );
     void paintRealShortPaths();
     void paintConnectionPath();
     void paintView();
     void paintingFabric();

     void showLocalFID();

     void moveSvDevice();
     void moveShape();
     
     void connectNode(U32 src, U32 portFrom, U32 dst, U32 portTo, bool rotateAndPaint);
     void drawConnection(U32 src, U32 portFrom, U32 dst, U32 portTo);
     void drawConnection(U32 src, U32 portFrom, U32 dst, U32 portTo, int Bundle);
     void eraseConnection(U32 src, U32 portFrom, U32 dst, U32 portTo);
     void setLinesFromOneSvDevice(U32 src, U32 portFrom);

     //for next version  
     bool setLinkBroken(bool linkBroken1 = true); 
     void paintBrokenLine();
     bool isLinkBroken();  
     
protected:
     //Events
     void timerEvent(QTimerEvent *);
     void paintEvent( QPaintEvent * );
     void mousePressEvent( QMouseEvent * );
     void mouseReleaseEvent(QMouseEvent * );
     void mouseDoubleClickEvent ( QMouseEvent * e ); 
     void mouseMoveEvent( QMouseEvent * );
     void keyPressEvent( QKeyEvent *  );        
};
//----------------------------------------------------------------end SvFabric
class MCastDst : public QPushButton
{  
  Q_OBJECT

public:
    static int count;
    U32  dst_fid;
    bool add_node;
    QLabel    *dst_fid_str_label;
    QLabel    *dst_fid_label;
    QComboBox *dst_trans_addr_combo;

    MCastDst(QWidget* parent = 0, const char* name = 0);
    ~MCastDst();
signals:
     void signalSetMakeButton(bool);
public slots:
    void updateMCastDstNode();
};

typedef QVector<MCastDst> MCastDstArr;

class MakeMCastWidget : public QGroupBox
{
    Q_OBJECT

public:
    QLabel      *src_fid_label;
    QComboBox   *size_combo;
    QComboBox   *group_num_combo;
    MCastDstArr *mCastDstArr;
    QPushButton *removeMCastButton;
    QPushButton *makeMCastButton;
    QLabel      *show_info_label;

    MakeMCastWidget( U32 _terminus, SvDevices * svDevices, 
		      QWidget *parent = 0, const char *name = 0 );
    ~MakeMCastWidget();

    int  setMCastDstInfo(sg_make_mcast_ioctl_t *mcast);
    void updateMCastWin(U32 _terminus, U32 old_terminus, SvDevices * svDevices);
public slots:
    void updateRemMCastButtonState( const QString & );
};

//---------------------------------------------------------------SvMakeConnWWindow
class SvMakeMCastWindow : public QMainWindow
{
     Q_OBJECT

public:
     bool isMakingMcastGroup;
     U32  terminus; 
     QString name;
     MakeMCastWidget * makeMCastWidget;
     SvMakeMCastWindow( U32 _terminus, SvDevices * svDevices, 
			QWidget* parent, const char* name, int wflags );
     ~SvMakeMCastWindow();
};

#endif // VIEW_H

/*
 */
