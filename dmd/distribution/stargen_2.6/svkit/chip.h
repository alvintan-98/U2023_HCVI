
#ifndef CHIP_H
#define CHIP_H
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
 * @(#)$RCSfile: chip.h,v $ $Revision: 1.12.2.7.2.2 $ (StarGen) $Date: 2003/09/30 16:14:52 $
 */

#include <math.h>
#include <qvector.h>
#include <qpainter.h>
#include <qpointarray.h>
#include <qtextstream.h>

#include "sf_ioctl.h"

class QFile;

#define ROTATE 0  
#define PI     3.14159265

namespace Turn
{enum turns {up, right, down, left};}

typedef QVector<U32> AdjCountNum;
typedef QVector<U32> PortTurnPaths;
typedef QVector<U32> PortFids;
typedef QVector<U32> AdjFids;
typedef QArray<U32> BrokenPort;
//--------------------------------------------------------------class SvDevice
class SvDevice 
{
private:
     int  portN, version;
     int  currentMaxPortNum, maxPortNum;
     int  sameTcNum;
     U32  svDeviceNum, colNum;
     bool selected, connectionBroken;
     bool adjFidChanged, positionSet;
     bool trafficEnabled[SG_GRAPH_COMP_PORT_MAX + 1];
     bool linkSync[SG_GRAPH_COMP_PORT_MAX + 1]; 
     bool linkFragile[SG_GRAPH_COMP_PORT_MAX + 1];
     bool bundledPort[SG_GRAPH_COMP_PORT_MAX + 1];
     bool readFail;

     AdjCountNum   * adjCountNum;
     PortTurnPaths * portTurnPaths;
     AdjFids       * adjFids;
     BrokenPort      brokenPort();
     QString         alias_name;

public:
     static int  D, FONT;
     static U32  root;
     static bool isAliasName;
     static bool isRootHeadTree;
     static bool showFragileLinks;
     static bool isDrawMaxPorts;
     static bool isRotate;

     int link[SG_GRAPH_COMP_PORT_MAX + 1];
     int bundledLink[SG_GRAPH_COMP_PORT_MAX + 1];
     int childNum, rotate;
     int graph_state, fid_type;

     U32 turnPath;
     U32 fid, parentFid, readParentFid;


     bool rotated;

     PortFids      * portFids;
     PortFids      * readPortFids;
     QRect           rect;
     QPoint          port[SG_GRAPH_COMP_PORT_MAX + 1];

     sg_spc_hdr_t    spc_header;
     sg_spc_elp_t    elp_lst;
     sg_spc_elp_t    elp_pst;

     SvDevice(); 
     SvDevice(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum,
	  U32 max_PortNum, U32 current_max_PortNum);
     virtual ~SvDevice();

     int  getMAX();    
     int  getCurrentPortMAX();
     int  getDrawPortMAX();     
     U32  isPortBroken();
     U32  getBrokenPort(int i);
     void set_spc_header(U32 * p_spc_header);
    
     void showFIDIn(QPainter *p, QRect rect1);
     void setSelected(bool select = true);
     bool isSelected();
     void setReadFail(bool setNoConn);
     bool isReadFail();
     void setTrafficEnable(int portNum, bool setEnable);
     bool isTrafficEnable(int portNum);
     void setLinkSync(int portNum, bool setLinkSync);
     bool isLinkSync(int portNum);
     void setLinkFragile(int portNum, bool setLinkFragile);
     bool isLinkFragile(int portNum);
     void setPortBundled(int portNum, bool setBundle);
     bool isPortBundled(int portNum);
     bool isPositionSet();
     void setPosition( bool showPic = true);
     bool isConnectionBroken();
     bool isAdjFIDChanged(U32 i);
     void setRect(int x, int y);
     void setRect(QPoint * point); 
     void setAliasName(QString aliasName);
     QString getAliasName();
     U32  getFID();
     U32  getTurnPath();
     U32  getParentFID();
     U32  getPFN();
     U32  getTC();
     U32  getTURNS();
     void setFID(U32 fid1);
     U32  getAdjFID(U32 i);
     bool isAdjFID(U32 adj_fid);     
     U32  getAdjFIDonly(U32 i);
     U32  getAdjTC(U32 i);
     U32  getAdjTURNS(U32 i);
     U32  getMaxAdj();
     U32  getchildNum();
     U32  getsameTcNum();
     void setSvDeviceNum(U32 countNum);
     U32  getSvDeviceNum();
     void setColNum(U32 colNum1);
     U32  getColNum();
     void setDstPorts(sg_get_nxt_node_ioctl_t * node);
     U32  updateDstPorts(sg_get_nxt_node_ioctl_t * node);
     U32  updateSvDevice(sg_get_nxt_node_ioctl_t * node, U32 countNum);
     void setAdjTurnPaths(U32 adj, U32 TurnPath);
     U32  getAdjTurnPaths(U32 i);
     void setAdjCountNum(U32 adj, U32 adjCountNum);
     U32  getAdjCountNum(U32 i);
     void setChildParent();
     void set_Geomety(QPoint * point);
     void eraseShape( QPainter *p);
     virtual void set_Geomety(int x, int y) = 0;
     virtual void draw( QPainter *p, int rotate = 0, bool showPic = true ) = 0;	
     virtual void drawShape( QPainter *p) = 0;
     virtual QString getName() = 0;
     virtual QString getDeviceName() = 0;
     QString showFID(U32 fid1 = U32(-2));
     QString showDstPort(U32 i);
     bool writeToFile(U32 count, QString filename, int fieldMax, int flag, int w);
     QTextStream & print_node(QTextStream &s, U32 count, int fieldMax, int flag, int w);

     bool writeRegToFile(U32 count, QString flename, 
			 int flag = QTextStream::hex, int w = 10);
     QTextStream & print_reg(QTextStream &s, U32 count, 
			     int flag = QTextStream::hex, int w = 10);     
    
     bool writeLayoutToFile(U32 count, QString flename, 
			    int flag = QTextStream::hex, int w = 10);
     bool writeAliasNamesToFile(U32 count, QString flename, 
			    int flag = QTextStream::hex, int w = 10);
     QTextStream & print_layout(QTextStream &s, U32 count, 
				int flag = QTextStream::hex, int w = 10);
     QTextStream & print_aliasNames(QTextStream &s, U32 count, 
				int flag = QTextStream::hex, int w = 10);
};
//------------------------------------------------------class SvSG2010 : public SvDevices 
class SvSG2010 : public SvDevice
{
public:
     SvSG2010();
     SvSG2010(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum, 
	  U32 max_PortNum, U32 current_max_PortNum);

     void set_Geomety(int x, int y);
     void draw( QPainter *p, int rotate = 0, bool showPic = true );	
     void drawShape( QPainter *p);
     QString getName();
     QString getDeviceName();
};
//-----------------------------------------------------class SvSG1010 : public SvDevice
class SvSG1010 : public SvDevice
{
public:
     SvSG1010();
     SvSG1010(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum,
	  U32 max_PortNum, U32 current_max_PortNum);

     void set_Geomety(int x, int y);
     void draw( QPainter *p, int rotate = 0, bool showPic = true );	
     void drawShape( QPainter *p);
     QString getName();
     QString getDeviceName();
};
//-----------------------------------------------------  class SvSG3010 : public SvDevice
class SvSG3010 : public SvDevice
{
private:
     QPointArray SvSG3010Shape;

public:
     SvSG3010();
     SvSG3010(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum,
	  U32 max_PortNum, U32 current_max_PortNum);

     void set_Geomety(int x, int y);
     void draw( QPainter *p, int rotate = 0, bool showPic = true );	
     void drawShape( QPainter *p);
     QString getName();
     QString getDeviceName();
};
class SvSGBridge : public SvSG2010
{
public:
     SvSGBridge();
     SvSGBridge(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum, 
	  U32 max_PortNum, U32 current_max_PortNum);

     void draw( QPainter *p, int rotate = 0, bool showPic = true );	
     QString getName();
     QString getDeviceName();
};
#endif // CHIP_H

/*
 */
