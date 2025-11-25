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
static char  *id 
#ifdef __GNUC__ 
__attribute__ ((unused)) 
#endif
= "@(#) $Id: chip.cpp,v 1.23.2.13.2.3 2003/11/19 18:28:07 abidor Exp $";
/*
 * @(#)$RCSfile: chip.cpp,v $ $Revision: 1.23.2.13.2.3 $ (StarGen) $Date: 2003/11/19 18:28:07 $
 */
#include <qfile.h>
#include "chip.h"


extern QString show_FID(U32 fid1);
//---------------------------------------------------------------SvDevice::SvDevice
int SvDevice::D    = 80;  //Diameter 
int SvDevice::FONT = 8;
U32 SvDevice::root = 0xFFFFF800;
bool SvDevice::isAliasName = false;
bool SvDevice::isRootHeadTree = false;
bool SvDevice::showFragileLinks = false;
bool SvDevice::isDrawMaxPorts = true;
bool SvDevice::isRotate = true;

SvDevice::SvDevice(){}
SvDevice::SvDevice(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 count_Num, 
	   U32 max_PortNum, U32 current_max_PortNum)
{    
     fid_type    = node->fid_type;
     graph_state = node->graph_state;
     version     = node->version;
     fid         = node->curr_fid & 0xffffffe0;
     turnPath    = turn_Path & 0xffffffe0;
     parentFid   = turnPath;
     svDeviceNum = count_Num;
     colNum      = 0;
     rotate      = Turn::up;
     portFids    = NULL; 
     adjFids     = NULL; 
     adjCountNum = NULL;
     readPortFids= NULL;
     portTurnPaths = NULL;
     readParentFid = fid;
     maxPortNum    = max_PortNum;
     currentMaxPortNum = current_max_PortNum;

     selected    = false;
     rotated     = false;
     positionSet = false;
     readFail    = false;
     connectionBroken = false;
     memset(&spc_header, 0, sizeof(sg_spc_hdr_t));
     memset(&elp_lst,    0, sizeof(sg_spc_elp_t));
     memset(&elp_pst,    0, sizeof(sg_spc_elp_t));
     memset(link,      -1, sizeof(int)*(SG_GRAPH_COMP_PORT_MAX + 1));
     memset(bundledLink, -1, sizeof(int)*(SG_GRAPH_COMP_PORT_MAX + 1));

     if( SG_GET_TC(fid) == 0 )
     {
	  if( SG_GET_TURNS(fid) == 07777777 )
	  {
	       root = fid;
	       readParentFid = 0xFFFFFFFF;
	  }	  
     }
     if(turnPath == 0xffffffe0)
	  turnPath = fid;

     setDstPorts( node );
     setAliasName( show_FID(fid) );
}
//-------------------------SvSG2010::SvSG2010()-SvSG1010::SvSG1010()-SvSG3010::SvSG3010()
SvSG2010::SvSG2010() : SvDevice(){}
SvSG2010::SvSG2010(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum, 
	  U32 max_PortNum, U32 current_max_PortNum) : 
SvDevice(node, turn_Path, countNum, max_PortNum, current_max_PortNum)
{}
SvSG1010::SvSG1010() : SvDevice(){}
SvSG1010::SvSG1010(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum, 
	  U32 max_PortNum, U32 current_max_PortNum) : 
SvDevice(node, turn_Path, countNum, max_PortNum, current_max_PortNum)
{}
SvSG3010::SvSG3010() : SvDevice(){}
SvSG3010::SvSG3010(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum, 
	  U32 max_PortNum, U32 current_max_PortNum) : 
SvDevice(node, turn_Path, countNum, max_PortNum, current_max_PortNum)
{}
SvSGBridge::SvSGBridge() : SvSG2010(){}
SvSGBridge::SvSGBridge(sg_get_nxt_node_ioctl_t * node, U32 turn_Path, U32 countNum, 
	  U32 max_PortNum, U32 current_max_PortNum) : 
SvSG2010(node, turn_Path, countNum, max_PortNum, current_max_PortNum)
{}
//---------------------------------------------------------------SvDevice::setDstPorts
void SvDevice::setDstPorts(sg_get_nxt_node_ioctl_t * node)
{
     QString x, s;
     portFids = new PortFids(getMAX());
     CHECK_PTR( portFids ); 
     portFids->setAutoDelete(true);

     portTurnPaths = new PortTurnPaths(getMAX());
     CHECK_PTR( portTurnPaths ); 
     portTurnPaths->setAutoDelete(true);

     adjCountNum = new AdjCountNum(getMAX());
     CHECK_PTR( adjCountNum ); 
     adjCountNum->setAutoDelete(true);

     adjFids = new AdjFids();
     CHECK_PTR( adjFids );
     adjFids->setAutoDelete(true);

     portN = 0;
     childNum = 0;
     sameTcNum = 0;
     for(int i = 0; i < getMAX(); i++)
     {
	  portFids->insert(i, new U32(node->adj_fid_port[i]));	 
 	  
	  if(node->adj_fid_port[i]!=(U32)(-1))
	  {
	       portN++;
	       adjFids->resize(portN);
	       adjFids->insert(portN-1, portFids->at(i));
	  }
	  trafficEnabled[i] = true;
	  linkSync[i]       = true;
	  bundledPort[i]    = false;
	  linkFragile[i]    = false;
     }
       //for inconsistent adjacency
     trafficEnabled[getMAX()] = false;
     linkSync[getMAX()]       = false;
     bundledPort[getMAX()]    = false;
     linkFragile[getMAX()]    = true;

}
void SvDevice::setChildParent()
{
     if(isRootHeadTree)
	  parentFid = fid;
     childNum = 0;
     sameTcNum = 0;
     for(int i = 0; i < getMAX(); i++)
     {
	  if(getAdjFID(i)!=(U32)(-1))
	  {
	     if(((isRootHeadTree || 
		  (!isRootHeadTree && 
		   (SG_GET_PFN(getAdjTurnPaths(i)) == SG_GET_PFN(getTurnPath())))) &&
		 (( getTC() > getAdjTC(i) ) && 
		  ( getAdjTURNS(i) == ( getTURNS() & (0xffffffff >> (4*8 -3*getAdjTC(i)))) ))) || 
		( (getAdjTC(i) == 0) && (getTC() == 0) ) ||
		( (getAdjTURNS(i) == 0) && (getAdjTC(i) == 0) && 		   
		  ( (!isRootHeadTree && 
		     (SG_GET_PFN(getAdjTurnPaths(i)) == SG_GET_PFN(getTurnPath()))) || 
		    (isRootHeadTree && (parentFid > getAdjFID(i)))) ))  
	       {
		    parentFid = getAdjFID(i);
		    if(readParentFid == fid || readParentFid == 0xffffffe0 || 
		       readParentFid == 0xffffffff || (isRootHeadTree && (readParentFid == turnPath)))
			 readParentFid = parentFid;
	       }
	       if( (getTC() == getAdjTC( i ) - 1) ||
		    fid == root)
		    childNum++;
	       if( getTC() == getAdjTC( i ) )
		    sameTcNum++;
	  }
     }
}
void SvDevice::set_spc_header(U32 * p_spc_header)
{
     for(U32 i = 0; i < sizeof(sg_spc_hdr_t)/sizeof(U32); i++)
	  (&(spc_header.vid))[i] = p_spc_header[i];
}
//--------------------------------------------------SvDevice::isRootHeadTree 
U32 SvDevice::getTC()
{
     return SG_GET_TC((isRootHeadTree ? fid : turnPath));
}
U32 SvDevice::getTURNS()
{
     return SG_GET_TURNS((isRootHeadTree ? fid : turnPath));
}
U32 SvDevice::getAdjTC(U32 i)
{
     return SG_GET_TC((isRootHeadTree ? getAdjFID(i) : getAdjTurnPaths(i)));
}
U32 SvDevice::getAdjTURNS(U32 i)
{
     return SG_GET_TURNS((isRootHeadTree ? getAdjFID(i) : getAdjTurnPaths(i)));
}
U32 SvDevice::getParentFID()
{
     return (isRootHeadTree ? readParentFid : parentFid);
}
//----------------------------------------------------------------getFID
U32 SvDevice::getFID()
{
     return fid;
}
U32 SvDevice::getAdjFID(U32 i)
{
     return *(portFids->at(i));
}
//-------------------------------------------SvDevice::isAdjFID
bool SvDevice::isAdjFID(U32 adj_fid)
{    
     for(int i = 0; i < getMAX(); i++)
	  if(getAdjFID(i) == adj_fid)
	     return true;
     return false;  
}
U32 SvDevice::getAdjFIDonly(U32 i)
{
     return *(adjFids->at(i));
}

U32 SvDevice::getTurnPath()
{
     return turnPath;
}
void SvDevice::setFID(U32 fid1)
{
     fid = fid1;
}
void SvDevice::setAliasName(QString aliasName)
{
     alias_name = aliasName;
}
QString SvDevice::getAliasName()
{
     return alias_name;
}
U32 SvDevice::getPFN()
{
     return SG_GET_PFN(fid);
}
//----------------------------------------------------------------setAdjTurnPaths

void SvDevice::setAdjTurnPaths(U32 adj, U32 turn_Path)
{
     portTurnPaths->insert(adj, new U32(turn_Path));	
}
U32 SvDevice::getAdjTurnPaths(U32 i)
{
      return *(portTurnPaths->at(i));
}
void SvDevice::setAdjCountNum(U32 adj, U32 adjCount_Num)
{
     adjCountNum->insert(adj, new U32(adjCount_Num));	
}
U32 SvDevice::getAdjCountNum(U32 i)
{
      return *(adjCountNum->at(i));
}
//---------------------------------------------------------------SvDevice::getMAX
int SvDevice::getMAX()
{
     return maxPortNum;
}
int SvDevice::getCurrentPortMAX()
{
     return currentMaxPortNum;
}
int SvDevice::getDrawPortMAX() 
{
     return (isDrawMaxPorts ? maxPortNum : currentMaxPortNum);
}
//----------------------------------------------------------------SvDevice::setNoConn

void SvDevice::setReadFail( bool setreadFail)
{    
     readFail = setreadFail; 
}
//----------------------------------------------------------------SvDevice::isNoConn
bool SvDevice::isReadFail()
{    
     return readFail; 
}
//------------------------------------------------------------SvDevice::setTrafficEnable
void SvDevice::setTrafficEnable(int portNum, bool setEnable)
{    
     trafficEnabled[portNum] = setEnable; 
}
//----------------------------------------------------------------SvDevice::setLinkSync
void SvDevice::setLinkSync(int portNum, bool setLinkSync)
{    
     linkSync[portNum] = setLinkSync; 
}
//-------------------------------------------------------------SvDevice::setLinkFragile
void SvDevice::setLinkFragile(int portNum, bool setLinkFragile)
{    
     linkFragile[portNum] = setLinkFragile; 
}
//--------------------------------------------------------------SvDevice::isLinkFragile
bool SvDevice::isLinkFragile(int portNum)
{    
     return linkFragile[portNum]; 
}
//-------------------------------------------------------------SvDevice::setPortBundled
void SvDevice::setPortBundled(int portNum, bool setBundle)
{    
     bundledPort[portNum] = setBundle; 
}
//------------------------------------------------------------SvDevice::isTrafficEnable
bool SvDevice::isTrafficEnable(int portNum)
{    
     return trafficEnabled[portNum]; 
}
//----------------------------------------------------------------SvDevice::isLinkSync
bool SvDevice::isLinkSync(int portNum)
{    
     return linkSync[portNum]; 
}
//----------------------------------------------------------------SvDevice::isBundled
bool SvDevice::isPortBundled(int portNum)
{    
     return bundledPort[portNum]; 
}
//--------------------------------------------------------------getchildNum()
U32 SvDevice::getchildNum()
{
     return childNum; 
}
U32 SvDevice::getsameTcNum()
{
     return sameTcNum; 
}
U32 SvDevice::getMaxAdj()
{
     return adjFids->count(); //portN;
}
void SvDevice::setSvDeviceNum(U32 countNum)
{
    svDeviceNum = countNum;
}
U32  SvDevice::getSvDeviceNum()
{
     return svDeviceNum;
}
void SvDevice::setColNum(U32 colNum1)
{
     colNum = colNum1;
}
U32  SvDevice::getColNum()
{
     return colNum;
}
//////////////////////////////////////////////////////////////////////
bool SvDevice::isConnectionBroken()
{
     return true;
}
bool SvDevice::isAdjFIDChanged(U32 i)
{
     getAdjFID( i);
     return true;
}
//----------------------------------------------------------------SvDevice::updateSvDevice
U32 SvDevice::updateSvDevice(sg_get_nxt_node_ioctl_t * node, U32 countNum)
{
     U32 num = 0, notOk;

     if(fid_type != node->fid_type)
     {
	  qWarning("fid_type is changed!");
	  num++;
	  fid_type = node->fid_type;         
     }
     if(graph_state != node->graph_state)
     {
	  qWarning("graph_state is changed!");
	  num++;
	  graph_state = node->graph_state;
     }
     if(version != node->version)
     {
	  qWarning("version is changed!");
	  num++;
	  version = node->version;
     }
     if(fid != node->curr_fid)
     {
	  qWarning("fid is changed!");
	  num++;
	  fid = node->curr_fid;
     }
     if(svDeviceNum != countNum)
     {
	  qWarning("cntNum is changed!");
	  num++;
     }

     notOk = updateDstPorts(node);

     if(notOk != 9)
     {
	  // qWarning("adj OK!");
	  return notOk;		
     }      
     if(num) 
     {
	  qWarning("SvDevice NOT OK!");
	  return 10;
     }		          
     return 9;
}
//--------------------------------------------------SvDevice::updateDstPorts
U32 SvDevice::updateDstPorts(sg_get_nxt_node_ioctl_t * node)
{    
     for(int i = 0; i < getMAX(); i++)
     {
	  if( getAdjFID(i) == node->adj_fid_port[i]);
	  // qWarning("adj OK!");
	  else
	  {
	       qWarning("adj NOT OK!");
		
	       portFids->insert(i, new U32(node->adj_fid_port[i]));
	       if(getAdjFID(i) == 0xffffffff)
	       {
		    connectionBroken = true;
		    qWarning("conn broken!");
	       }
	       return i;
	  }
     }
     return 9;  
}
//----------------------------------------------------------isPortBroken()
U32 SvDevice::isPortBroken()
{
     return 1;//brokenPort.size();
}
U32 SvDevice::getBrokenPort(int i)
{
     return i;//brokenPort.at(i);
}
//----------------------------------------------------------------isPositionSet
bool SvDevice::isPositionSet()
{
     return positionSet;
}
//----------------------------------------------------------------setPosition
void SvDevice::setPosition( bool showPic )
{
     positionSet= showPic;
}
//----------------------------------------------------------------SvDevice::showFID()
QString  SvDevice::showFID(U32 fid1)
{    
     if(fid1 == U32(-2))
     {
	  if(isAliasName)
	       return getAliasName();
	  fid1 = fid;  
     }   
     return show_FID( fid1 );
}
//-----------------------------------------------------writeToFile
bool SvDevice::writeToFile(U32 count, QString flename, int fieldMax, int flag, int w)
{
     QFile f(flename);
     if ( !f.open( IO_ReadWrite | IO_Append | IO_Translate ) ) {
	  qWarning(QString("Could not write to %1").arg(flename));
	  return false;
     }
     QTextStream s( &f );

     print_node(s, count, fieldMax, flag, w);

     f.close();

     return true; 
}
//---------------------------------------------------------SvDevice::writeRegToFile
bool SvDevice::writeRegToFile(U32 count, QString flename, int flag, int w)
{
     QFile f(flename);
     if ( !f.open( IO_ReadWrite | IO_Append | IO_Translate ) ) {
	  qWarning(QString("Could not write to %1").arg(flename));
	  return false;
     }
     QTextStream s( &f );

     print_reg(s, count, flag, w);

     f.close(); 
     return true; 
}
//-------------------------------------------------------SvDevice::writeLayoutToFile
bool SvDevice::writeLayoutToFile(U32 count, QString flename, int flag, int w)
{
     QFile f(flename);
     if ( !f.open( IO_ReadWrite | IO_Append | IO_Translate ) ) {
	  qWarning(QString("Could not write to %1").arg(flename));
	  return false;
     }
     QTextStream s( &f );

     print_layout(s, count, flag, w);

     f.close(); 
     return true; 
}
//-------------------------------------------------------SvDevice::writeAliasNamesToFile
bool SvDevice::writeAliasNamesToFile(U32 count, QString flename, int flag, int w)
{
     QFile f(flename);
     if ( !f.open( IO_ReadWrite | IO_Append | IO_Translate ) ) {
	  qWarning(QString("Could not write to %1").arg(flename));
	  return false;
     }
     QTextStream s( &f );

     print_aliasNames(s, count, flag, w);

     f.close(); 
     return true; 
}

//------------------------------------------------SvDevice::print_AliasNames
QTextStream & SvDevice::print_aliasNames(QTextStream &s, U32 count, int flag, int w)
{
     s << setw(3) << count + 1;
     
     s.setf(flag, QTextStream::basefield);
	 
     s << setw(w) << fid_type  
       << setw(w) << graph_state
       << setw(w) << version     
       << setw(w) << getFID()
       << setw(w + 2) << (const char *)getAliasName() 
       << endl; 
     return s;
}

//------------------------------------------------SvDevice::print_layout
QTextStream & SvDevice::print_layout(QTextStream &s, U32 count, int flag, int w)
{
     s << setw(3) << count + 1;
     
     s.setf(flag, QTextStream::basefield);
	 
     s << setw(w) << fid_type  
       << setw(w) << graph_state
       << setw(w) << version     
       << setw(w) << getFID()     
       << setw(w + 2) << (const char *)getAliasName(); 

     s.setf(QTextStream::dec, QTextStream::basefield);    
     s << setw(w) << rect.topLeft().x()
       << setw(w) << rect.topLeft().y()
       << setw(w) << rotate;
     if(count == 0)
	  s << setw(w) << SvDevice::D;
     s << endl; 
     return s;
}
//----------------------------------------------------------------SvDevice::print_reg
QTextStream & SvDevice::print_reg(QTextStream &s, U32 count, int flag, int w)
{
     s << setw(3) << count + 1;
     
     s.setf(flag, QTextStream::basefield);
	 
     for(U32 i = 0; i < sizeof(spc_header)/sizeof(U32) - 3; i++)
     {
	  s << setw(w) << ((U32 *)(&spc_header))[i]; 
     }	
     s << endl;
     
     return s;
}
//---------------------------------------------------------------SvDevice::print_node
QTextStream & SvDevice::print_node(QTextStream &s, U32 count, int fieldMax, int flag, int w)
{
     s << setw(3) << count + 1;

     if(flag == 0)
     {
	  s << setw(8) << QString("%1").arg(getName().right(6), 8)  
	    << setw(w) << QString("%1").arg(showFID(), w)         
	    << setw(w) << QString("%1").arg(showFID(getParentFID()), w);

	  for(int i = 0; i < fieldMax; i++)
	  {
	        if(getMAX() > i)
		     s << setw(w) << QString("%1").arg(showFID(getAdjFID(i)), w);
		else
		     s << setw(w) << " ";
	  }	
	  s << setw(6) << QString("%1").arg(graph_state, 6, 16)
	    << setw(5) << version 
	    << setw(w) << QString("%1").arg(showFID(getTurnPath()), w)         
	    << endl;    
     }
     else
     {
	  s.setf(flag, QTextStream::basefield);

	  s << setw(8) << fid_type  
	    << setw(w) << getFID()         
	    << setw(w) << getParentFID();

	  for(int i = 0; i < fieldMax; i++)
	  {
	       if(getMAX() > i)
		    s << setw(w) << getAdjFID(i); 
	       else
		    s << setw(w) << "ffffffff";
	  }	
	  s << setw(6) << graph_state
	    << setw(5) << version   
	    << setw(w) << getTurnPath()         
	    << endl;
     }
     return s;
}
//----------------------------------------------------------------SvDevice::showFIDIn
void SvDevice::showFIDIn(QPainter *p, QRect rect1)
{
     QFont f("arial narrow", FONT);  
     p->setFont( f );
     p->setPen(Qt::blue);
     if( fid == 0xFFFFFFE0)
	  p->setPen(Qt::red);
     p->drawText(rect1,  Qt::AlignCenter, showFID());  
     p->setBrush(Qt::black);
     p->setPen(Qt::black);
}
void SvDevice::setSelected(bool select)
{
     selected = select;
}
//---------------------------------------------------------------SvDevice::isSelected
bool SvDevice::isSelected()
{
     return selected;
}
//----------------------------------------------------------------SvDevice::getRect
void SvDevice::setRect(int x, int y)
{
     rect = QRect(x, y ,D ,D);
     setPosition();
}
//-------------------------------------------------------------SvDevice::setRect
void  SvDevice::setRect(QPoint * point)
{
     setRect(point->x(), point->y());
}
//---------------------------------------------------------------SvDevice::showDstPort
QString SvDevice::showDstPort(U32 i)
{
     return showFID(getAdjFID(i));
}
//---------------------------------------------------------------SvDevice::set_Geomety
void SvDevice::set_Geomety(QPoint * point)
{
     set_Geomety(point->x(), point->y());
}
//---------------------------------------------------------------SvDevice::eraseShape
void SvDevice::eraseShape( QPainter *p)
{
     p->setBrush(p->backgroundColor() );
     p->eraseRect( rect );
}
//----------------------------------------------------------------SvDevice::~SvDevice()
SvDevice::~SvDevice()
{
     if(portFids != NULL)
	  delete portFids;
     if(adjCountNum != NULL)
	  delete adjCountNum;
     if(portTurnPaths != NULL)
	  delete portTurnPaths;
}
//----------------------------------------------------------------SvDevice::~SvDevice()
//----------------------------------------------------------------SvSG2010::getName
QString SvSG2010::getName()
{
     return "SvSG2010";
}
//---------------------------------------------------------------SvSG1010::getName
QString SvSG1010::getName()
{
     return "SvSG1010";
}
//---------------------------------------------------------------SvSG3010::getName
QString SvSG3010::getName()
{
     return "SvSG3010";
}
QString SvSGBridge::getName()
{
     return "SvSGBridge";
}
QString SvSG2010::getDeviceName()
{
     return "SG2010";
}
//---------------------------------------------------------------SvSG1010::getName
QString SvSG1010::getDeviceName()
{
     return "SG1010";
}
//---------------------------------------------------------------SvSG3010::getName
QString SvSG3010::getDeviceName()
{
     return "SG3010";
}
QString SvSGBridge::getDeviceName()
{
     return "SGBridge";
}

void SvSGBridge::draw( QPainter *p, int rotate, bool showPic )	
{
       int posY = 0, k = -4, radius = D/2;
    
     if(rotate == Turn::up)
     {
	  posY = rect.topLeft().y()-2;
	  k = -3*k + 2;
     }
     if(rotate == Turn::down)
	  posY = rect.topLeft().y() + D-2;
     if(rotate == Turn::left)
     {
	  posY = rect.topLeft().x()-2;
	  k = -3*k;
     }
     if(rotate == Turn::right)
	  posY = rect.topLeft().x() + D-2;

     if(!showPic) //show border of the SvDevice
     {
	  p->setBrush(p->backgroundColor() );
	  if((rotate == Turn::down) || (rotate == Turn::up))
	  {
	       for(int i = 0; i < getMAX(); i++){

		    port[i].setX((int)(rect.topLeft().x() + radius - pow(-1, i)*6 - 2));
		    port[i].setY(posY);
		    p->eraseRect(port[i].x(), port[i].y(), 4,4);	       
	       }
	  }
	  if((rotate == Turn::right) || (rotate == Turn::left)) //ports on sides
	  {
	       for(int i = 0; i < getMAX(); i++){

		    port[i].setY((int)(rect.topLeft().y() + radius - pow(-1, i)*6 - 2));
		    port[i].setX(posY);
		    p->eraseRect(port[i].x(), port[i].y(), 4,4);	       
	       }
	  }
	  port[getMAX()].setX((int)(rect.center().x()));
	  port[getMAX()].setY((int)(rect.center().y() - 5));	  
	  p->eraseRect( rect );
	  p->setBrush(Qt::white);
	  return;
     }    
     if( isSelected() ) //SvDevice is Selected
	  p->setBrush(Qt::cyan );
        
      p->drawRect( rect );

     QFont f("arial narrow", FONT);  
     p->setFont( f );
     p->setPen(Qt::red);
     p->drawText(rect,  Qt::AlignCenter, showFID() + "\nUnknown \nEdge node");  
     p->setBrush(Qt::black);
     p->setPen(Qt::black);      
     
     if((rotate == Turn::down) || (rotate == Turn::up))  //ports up or down
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setX((int)(rect.topLeft().x() + radius - pow(-1, i)*6 - 2));
	       port[i].setY(posY);
	       p->drawEllipse(port[i].x(), port[i].y(), 4,4);

	       p->drawText( (int)(port[i].x() + 0.025*D - 1.2), port[i].y() + k, 
			    QString("%1").arg(i));
	  }
     }
     if((rotate == Turn::right) || (rotate == Turn::left))
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setY((int)(rect.topLeft().y() + radius - pow(-1, i)*6 - 2));
	       port[i].setX(posY);
	       p->drawEllipse(port[i].x(), port[i].y(), 4,4);

	       p->drawText( (int)(port[i].x() + k - 5), port[i].y() + 6, QString("%1").arg(i));
	  }
     }
     port[getMAX()].setX((int)(rect.center().x()));
     port[getMAX()].setY((int)(rect.center().y() - 5));	  
     p->setBrush(Qt::white);
}
//---------------------------------------------------------------SvSG2010::drawShape
void SvSG2010::drawShape( QPainter *p )
{
     p->setBrush( p->backgroundColor() );
     p->drawRect( rect );
}
//---------------------------------------------------------------SvSG2010::draw
void SvSG2010::draw( QPainter *p, int rotate, bool  showPic )
{
     int posY = 0, k = -4, radius = D/2;
    
     if(rotate == Turn::up)
     {
	  posY = rect.topLeft().y()-2;
	  k = -3*k + 2;
     }
     if(rotate == Turn::down)
	  posY = rect.topLeft().y() + D-2;
     if(rotate == Turn::left)
     {
	  posY = rect.topLeft().x()-2;
	  k = -3*k;
     }
     if(rotate == Turn::right)
	  posY = rect.topLeft().x() + D-2;

     if(!showPic) //show border of the SvDevice
     {
	  p->setBrush(p->backgroundColor() );
	  if((rotate == Turn::down) || (rotate == Turn::up))
	  {
	       for(int i = 0; i < getMAX(); i++){

		    port[i].setX((int)(rect.topLeft().x() + radius - pow(-1, i)*6 - 2));
		    port[i].setY(posY);
		    p->eraseRect(port[i].x(), port[i].y(), 4,4);	       
	       }
	  }
	  if((rotate == Turn::left) || (rotate == Turn::right)) //ports on sides
	  {
	       for(int i = 0; i < getMAX(); i++){

		    port[i].setY((int)(rect.topLeft().y() + radius - pow(-1, i)*6 - 2));
		    port[i].setX(posY);
		    p->eraseRect(port[i].x(), port[i].y(), 4,4);	       
	       }
	  }
	  port[getMAX()].setX((int)(rect.center().x()));
	  port[getMAX()].setY((int)(rect.center().y() - 5));	  
	  p->eraseRect( rect );
	  p->setBrush(Qt::white);
	  return;
     }    
     if( isSelected() ) //SvDevice is Selected
	  p->setBrush(Qt::cyan );
        
      p->drawRect( rect );

      showFIDIn(p, rect);
     
     if((rotate == Turn::down) || (rotate == Turn::up))  //ports up or down
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setX((int)(rect.topLeft().x() + radius - pow(-1, i)*6 - 2));
	       port[i].setY(posY);
	       p->drawEllipse(port[i].x(), port[i].y(), 4,4);

	       p->drawText( (int)(port[i].x() + 0.025*D - 1.2), port[i].y() + k, 
			    QString("%1").arg(i));
	  }
     }
     if((rotate == Turn::left) || (rotate == Turn::right))
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setY((int)(rect.topLeft().y() + radius - pow(-1, i)*6 - 2));
	       port[i].setX(posY);
	       p->drawEllipse(port[i].x(), port[i].y(), 4,4);

	       p->drawText( (int)(port[i].x() + k - 5), port[i].y() + 5, QString("%1").arg(i));
	  }
     }
     port[getMAX()].setX((int)(rect.center().x()));
     port[getMAX()].setY((int)(rect.center().y() - 5));	  
     p->setBrush(Qt::white);
}
//---------------------------------------------------------------SvSG2010::drawShape
void SvSG3010::drawShape( QPainter *p )
{
     p->setBrush( p->backgroundColor() );
     p->drawPolygon(SvSG3010Shape, true);
}
//---------------------------------------------------------------SvSG2010::draw
void SvSG3010::draw( QPainter *p, int rotate, bool  showPic )
{
     int posY = 0, k = -4, radius = D/2;
     QRect adjust_rect(rect.topLeft().x(), rect.topLeft().y(), D,D);
     if(rotate == Turn::up)
    {
	  SvSG3010Shape.setPoints( 4, rect.topLeft().x(), rect.topLeft().y(), 
			       rect.topRight().x(), rect.topRight().y(), 
			       rect.center().x(), rect.center().y() + radius, 
			       rect.topLeft().x(), rect.topLeft().y());
		  
	  posY = rect.topLeft().y()-2;
	  k = -3*k + 2;
	  adjust_rect.setHeight((int)(0.65*D));
     }
     if(rotate == Turn::down)
     {
	  SvSG3010Shape.setPoints( 4, rect.bottomLeft().x(), rect.bottomLeft().y(), 
			       rect.bottomRight().x(), rect.bottomRight().y(), 
			       rect.center().x(), rect.center().y() - (radius -2), 
			       rect.bottomLeft().x(), rect.bottomLeft().y());

	  posY = rect.topLeft().y() + D-2;
	  adjust_rect.setHeight((int)(1.4*D));
     }
     if(rotate == Turn::left)
     {
	  SvSG3010Shape.setPoints( 4, rect.topLeft().x(), rect.topLeft().y(), 
			       rect.bottomLeft().x(), rect.bottomLeft().y(), 
			       rect.center().x() + (radius - 1), rect.center().y(),
			       rect.topLeft().x(), rect.topLeft().y());

	  posY = rect.topLeft().x()-2;
	  k = -3*k;
     }
     if(rotate == Turn::right)
     {
	  SvSG3010Shape.setPoints( 4, rect.topRight().x(), rect.topRight().y(), 
			       rect.bottomRight().x(), rect.bottomRight().y(), 
			       rect.center().x() - (radius - 1), rect.center().y(),
			       rect.topRight().x(), rect.topRight().y());
	  posY = rect.topLeft().x() + D-2;
     }
     if(!showPic) //show border of the SvDevice
     {
	  p->setBrush(p->backgroundColor() );
	  if((rotate == Turn::down) || (rotate == Turn::up))
	  {
	       for(int i = 0; i < getMAX(); i++){

		    port[i].setX((int)(rect.topLeft().x() + radius - pow(-1, i)*6 - 2));
		    port[i].setY(posY);
		    p->eraseRect(port[i].x(), port[i].y(), 4,4);	       
	       }
	  }
	  if((rotate == Turn::left) || (rotate == Turn::right)) //ports on sides
	  {
	       for(int i = 0; i < getMAX(); i++){

		    port[i].setY((int)(rect.topLeft().y() + radius - pow(-1, i)*6 - 2));
		    port[i].setX(posY);
		    p->eraseRect(port[i].x(), port[i].y(), 4,4);	       
	       }
	  }
	  port[getMAX()].setX((int)(rect.center().x()));
	  port[getMAX()].setY((int)(rect.center().y() - 5));	  
	  p->eraseRect( rect );
	  p->setBrush(Qt::white);
	  return;
     }    
     if( isSelected() ) //SvDevice is Selected
	  p->setBrush(Qt::cyan );
        
     p->drawPolygon(SvSG3010Shape, true);
     showFIDIn(p, adjust_rect);
     if((rotate == Turn::down) || (rotate == Turn::up))  //ports up or down
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setX((int)(rect.topLeft().x() + radius - pow(-1, i)*6 - 2));
	       port[i].setY(posY);
	       p->drawEllipse(port[i].x(), port[i].y(), 4,4);

	       p->drawText( (int)(port[i].x() + 0.025*D - 1.2), port[i].y() + k, 
			    QString("%1").arg(i));
	  }
     }
     if((rotate == Turn::left) || (rotate == Turn::right))
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setY((int)(rect.topLeft().y() + radius - pow(-1, i)*6 - 2));
	       port[i].setX(posY);
	       p->drawEllipse(port[i].x(), port[i].y(), 4,4);

	       p->drawText( (int)(port[i].x() + k - 5), port[i].y() + 6, QString("%1").arg(i));
	  }
     }
     port[getMAX()].setX((int)(rect.center().x()));
     port[getMAX()].setY((int)(rect.center().y() - 5));	  
    p->setBrush(Qt::white);
}
//--------------------------------------------------------------------drawShape
void SvSG1010::drawShape( QPainter *p )
{
     p->setBrush( p->backgroundColor() );
     p->drawEllipse(rect);
}
void SvSG1010::draw( QPainter *p, int rotate, bool  showPic )   // paint SvSG1010
{
     int radius = D/2;
     double n, radians;
     n = 2*PI/getDrawPortMAX(); 
 
     if(!showPic)  //show border of the SvDevice
     {	  
	  p->setBrush( p->backgroundColor() );
	  for(int i = 0; i < getDrawPortMAX(); i++){

	       radians = (i+rotate)*n; 
    
	       port[i].setX((int)(rect.center().x() + cos(radians)*radius));
	       port[i].setY((int)(rect.center().y() + sin(radians)*radius));
	       p->eraseRect(port[i].x(), port[i].y(), 4,4);  
	  }
	  port[getMAX()].setX((int)(rect.center().x()));
	  port[getMAX()].setY((int)(rect.center().y() - 5));	  
	  p->eraseRect( rect );
	  return;
     }     
     if( isSelected() )      //SvDevice is Selected
	  p->setBrush( Qt::cyan );
      
     p->drawEllipse(rect);
    
     showFIDIn(p, rect);
    
     for(int i = 0; i < getDrawPortMAX(); i++){

	  radians = (i+rotate)*n; 
    
	  port[i].setX((int)(rect.center().x() + cos(radians)*radius));
	  port[i].setY((int)(rect.center().y() + sin(radians)*radius));
	  p->drawEllipse(port[i].x(), port[i].y(), 4,4);

	  p->drawText( (int)(port[i].x() - cos(radians)*7 + 0.02*radius - 0.5), 
		       (int)(port[i].y() - sin(radians)*7 + 0.02*radius + 5.2), QString("%1").arg(i) );
     }
     port[getMAX()].setX((int)(rect.center().x()));
     port[getMAX()].setY((int)(rect.center().y() - 5));	  
     p->setBrush(Qt::white);
}
//----------------------------------------------------------------SvSG2010::set_Geomety
void SvSG2010::set_Geomety(int x, int y)
{
     int posY =0, k = -5, radius = D/2;

     rect = QRect(x, y ,D ,D);     

     if(rotate == Turn::up)
     {
	  posY = rect.topLeft().y()-2;
	  k = -3*k;
     }
     if(rotate == Turn::down)
	  posY = rect.topLeft().y() + D-2;
     if(rotate == Turn::left)
     {
	  posY = rect.topLeft().x()-2;
	  k = -3*k;
     }
     if(rotate == Turn::right)
	  posY = rect.topLeft().x() + D-2;

     if((rotate == Turn::down) || (rotate == Turn::up))
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setX((int)(rect.topLeft().x() + radius - pow(-1, i)*6 - 2));
	       port[i].setY(posY);      
	  }
     }
     if((rotate == Turn::right) || (rotate == Turn::left))
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setY((int)(rect.topLeft().y() + radius - pow(-1, i)*6 - 2));
	       port[i].setX(posY);       
	  }
     }
     port[getMAX()].setX((int)(rect.center().x()));
     port[getMAX()].setY((int)(rect.center().y() - 5));	  
}
void SvSG3010::set_Geomety(int x, int y)
{
     int posY =0, k = -5, radius = D/2;

     rect = QRect(x, y ,D ,D);     

     if(rotate == Turn::up)
     {
	  SvSG3010Shape.setPoints( 4, rect.topLeft().x(), rect.topLeft().y(), 
			       rect.topRight().x(), rect.topRight().y(), 
			       rect.center().x(), rect.center().y() + radius, 
			       rect.topLeft().x(), rect.topLeft().y());
	  posY = rect.topLeft().y()-2;
	  k = -3*k;
     }
     if(rotate == Turn::down)
     {
	  SvSG3010Shape.setPoints( 4, rect.bottomLeft().x(), rect.bottomLeft().y(), 
			       rect.bottomRight().x(), rect.bottomRight().y(), 
			       rect.center().x(), rect.center().y() - (radius-2), 
			       rect.bottomLeft().x(), rect.bottomLeft().y());
	  posY = rect.topLeft().y() + D-2;
     }
     if(rotate == Turn::left)
     {
	  SvSG3010Shape.setPoints( 4, rect.topLeft().x(), rect.topLeft().y(), 
			       rect.bottomLeft().x(), rect.bottomLeft().y(), 
			       rect.center().x() + (radius - 1), rect.center().y(),
			       rect.topLeft().x(), rect.topLeft().y());
	  posY = rect.topLeft().x()-2;
	  k = -3*k;
     }
     if(rotate == Turn::right)
     {
	  SvSG3010Shape.setPoints( 4, rect.topRight().x(), rect.topRight().y(), 
			       rect.bottomRight().x(), rect.bottomRight().y(), 
			       rect.center().x() - (radius - 1), rect.center().y(),
			       rect.topRight().x(), rect.topRight().y());
	  posY = rect.topLeft().x() + D-2;
     }

     if((rotate == Turn::down) || (rotate == Turn::up))
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setX((int)(rect.topLeft().x() + radius - pow(-1, i)*6 - 2));
	       port[i].setY(posY);      
	  }
     }
     if((rotate == Turn::right) || (rotate == Turn::left))
     {
	  for(int i = 0; i < getMAX(); i++){

	       port[i].setY((int)(rect.topLeft().y() + radius - pow(-1, i)*6 - 2));
	       port[i].setX(posY);       
	  }
     }
     port[getMAX()].setX((int)(rect.center().x()));
     port[getMAX()].setY((int)(rect.center().y() - 5));	  
}
//-------------------------------------------------------------SvSG1010::set_Geomety
void SvSG1010::set_Geomety(int x, int y)
{
     int radius = D/2;
     double n, radians;
     rect = QRect(x, y, D ,D);

     n = 2*PI/getDrawPortMAX();  
     for(int i = 0; i < getDrawPortMAX(); i++){
	 
	  radians = (i + rotate)*n;
    
	  port[i].setX((int)(rect.center().x() + cos(radians)*radius));
	  port[i].setY((int)(rect.center().y() + sin(radians)*radius));	  
     }
     port[getMAX()].setX((int)(rect.center().x()));
     port[getMAX()].setY((int)(rect.center().y() - 5));	  
}
////////////////////////////////////////////////////////////
/*
 */
