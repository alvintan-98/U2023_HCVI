
#ifndef IOCTLDEVICE_H
#define IOCTLDEVICE_H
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
 * @(#)$RCSfile: ioctldevice.h,v $ $Revision: 1.31.2.25.2.13 $ (StarGen) $Date: 2004/04/15 23:32:26 $
 */

#include <errno.h> 
#include <qthread.h> 
#include <qtimer.h>
#include <qtextstream.h>
#include <qvector.h>
#include <qdialog.h>
#include <qguardedptr.h> 

#include "sgdeva.h"
#include "sgdevb.h"

#include "sf_ioctl.h"

//MAUI defines
#define MAUI_DID 4
/*
 * SG3010 Specific ELP IDs (all other ELP ID's def'd in sgdevgen)
 */
#define M_SPC_ELPID_SGF  0x80000000
/*
 * Register Base Offets
 */
#define M_SFR_BS         0x1000  /* starfabric function regs */

/* LED Control */
#define M_LEDCNTRL       M_SFR_BS + 0x2600 


class QWidgetStack;
class QSocket;

#define SV_SG_EDGE               1 
#define SV_SG_SWITCH             2
#define ELP_INFO                32
#define TURN_PATH_ID            33
#define OLD_SVAGENT_VERSION      1
#define NEW_SVAGENT_VERSION      2
#define DEBUG_PRINT              0

#define SVAGENT_VERSION_MAJOR    1
#define SVAGENT_VERSION_MINOR    2 
#define SVAGENT_VERSION_SUBMINOR 3
#define SV_AGENT_VERSION (SVAGENT_VERSION_MAJOR | SVAGENT_VERSION_MINOR << 8 | SVAGENT_VERSION_SUBMINOR << 16)


#define DRIVER_VERSION_MAJOR_SHIFT 0
#define DRIVER_VERSION_MINOR_SHIFT 8
#define DRIVER_VERSION_SUBMINOR_SHIFT 16
#define DRIVER_VERSION_MAJOR  (1 << DRIVER_VERSION_MAJOR_SHIFT)
#define DRIVER_VERSION_MINOR  (2 << DRIVER_VERSION_MINOR_SHIFT)
#define DRIVER_VERSION_SUBMINOR (2 << DRIVER_VERSION_SUBMINOR_SHIFT)
#define DRIVER_VERSION (DRIVER_VERSION_MAJOR | DRIVER_VERSION_MINOR | DRIVER_VERSION_SUBMINOR)


enum io_commands
{ 
     INIT_FABRIC,   /*0*/
     CLOSE_SERVER,
     OPEN_STARGEN_DEVICE, 
     CLOSE_STARGEN_DEVICE, /*3*/

     NOD_ID,        
     SHOW_GRAPH,    
     REG_READ_ID,   /*6*/
     REG_WRITE_ID,  
     LFD_ID,        
     LINK_STATE,    /*9*/

     GET_CONN,      
     SHOW_CONN,     
     MAKE_CONN,    /*12*/
     REMOVE_CONN,   
     GET_PATH,     
     GET_ALL_PATHS,/*15*/

     COMMAND_LINE, 
     GET_CREDITS,
     SROM_COMMAND, /*18*/
     FLASH_COMMAND, 
     GET_BYTE_ORDER,
     GET_PORT_PATH, /*21*/
     MAKE_MCAST,
     REMOVE_MCAST,
     MCAST_GROUP_NUM,/*24*/
     MCAST_GROUP,
     MCAST_GROUP_MEMBER,
     CLOSE_SVAGENT, /*27*/
     DRIVER_VER_ID,
     SVAGENT_VERSION, 

     SV_REG_LOOP_READ_ID, /*30*/
     SV_SEND_WR_MSG,
     SV_MAKE_CONN_WR_MSG,
     SV_REMOVE_CONN_WR_MSG,
     SV_READ_ACCESS_CONN,
     SV_WRITE_ACCESS_CONN,

     SV_FAB_EV_SUBSCRIBE, /*36*/
     SV_FAB_EV_UNSUBSCRIBE,
     SV_FAB_GET_NEXT_EVENT,
     SV_ALLOC_DST_CH,     /*39*/
     SV_DEALLOC_DST_CH,
     SV_IOCTL_DEBUG,   
     SV_SET_DEBUG,        /*42*/
     SV_BW_ALLOC,
     SV_BW_DEALLOC,
     SV_CONN_READ,       /*45*/
     SV_CONN_WRITE,
     SV_AGENT_GET_OS
};

class Blink : public QTimer
{ 
     Q_OBJECT

public:
     int  ven_id, dev_id, revision, link, link_offset; 
     int max_link_number, led_num;
     U32  mode_value, reg_offset, leds_state;
     U8   mask;
     sg_reg_val_ioctl_t * reg;

     Blink(QWidget * parent = 0, const char * name = 0);
     ~Blink();
};

class ParseFID
{ 
public:
 	
     ParseFID();
     ~ParseFID();

     S8 parse_FID(QString sFID,PU32 pu32FID);

private:
     S8 CheckMinLength();                     //check if FID string is minimum length m/n/o
     S8 CheckDelim();                         //check if delimiters are correct and in correct spot
     S8 CheckValues();                        //verify numbers are 0-7, R, N accordingly
     U32 ToOct(U8 u8Octet, U8 u8Position);   //convert digit to octal and shift to given bit position in U32
     QString sUserInput;
     U8 PFN;
     U8 TC;
     U8 Turns[7];
     U8 RootFID;
};

typedef QVector<sg_get_nxt_conn_ioctl_t> Connections;

class ModalDialog : public QDialog
{ 
    Q_OBJECT
public:
    ModalDialog(QWidget * parent=0, const char * name=0, bool modal=FALSE, WFlags f=0);
public slots:

void modalaccept(); 

void modaldone( int resultCode );
void set_WFlags(WFlags f );
};

class SvClient : public QWidget, public QThread
{ 
    Q_OBJECT
private:
    QSocket      * socket;
    QWidgetStack * m_stack;
    ModalDialog  * modalDialog;
    QTimer       * readyReadTimeout;

    bool isReadyRead;
    int m_command_id, delayTime, byte_order;

public:
    static bool isOnlySocketBlocking;
    static U32  svagent_version;
    QString     peeraddressStr;
    bool        isSockConn;
    U32         status;

    SvClient( const QString &host ="localhost", Q_UINT16 port = 4243);
    virtual ~SvClient();
    	virtual void run();

signals:
    void clientSocketHostFound();
    void clientSocketConnected();
    void clientCloseConnection();
    void clientReadyRead();
    void clientSocketError(int);

public slots:

    void socketConnected();
    void socketHostFound();
    void closeConnection();
    void socketReadyRead();
    void disconnectSocket(const QObject * receiver);
    void sendToServer(QString s);
    void sendToServer();
    void socketClosed();
    void setByteOrder();
    void socketError( int );
    void clSleep(U32 secs);    
    void write4bytes(U32 value);
    void read4bytes(U32 *value);
    void read4bytes(int *value);

    int m_open();
    int m_close();
    int m_close_server_socket();
    int m_close_server_svagent();

    int m_flush();
    void read_elp(sg_spc_elp_t * elp);
    void write_reg(sg_reg_val_ioctl_t * reg);
    void write_reg_buffer(sg_reg_val_ioctl_t * reg);
    void read_reg_buffer(sg_reg_val_ioctl_t * reg);
    void read_node(sg_get_nxt_node_ioctl_t * node);
    void read_driver_version(sf_get_drvr_version_ioctl_t * driver_version);
    void read_local_node(sg_get_lfid_ioctl_t * lnode);
    void read_conn(sg_get_nxt_conn_ioctl_t * co);
    void write_make_conn(sg_make_conn_ioctl_t * co);
    void read_make_conn(sg_make_conn_ioctl_t * co);
    void write_drop_conn(sg_remove_conn_ioctl_t * co);
    void read_drop_conn(sg_remove_conn_ioctl_t * co);

    void write_path(sg_get_path_ioctl_t * path);
    void read_path(sg_remove_conn_ioctl_t * path);
    void write_paths(sf_get_path_list_ioctl_t * paths);
    void read_path_list(sf_get_path_list_ioctl_t * paths);
    void write_path_spec_src_dst_fid(sg_path_spec_t * path_spec);
    void read_port_path(sf_get_port_path_ioctl_t * path);

    void write_mcast_group(sf_get_nxt_mcast_group_ioctl_t *mcast_group);
    void read_mcast_group(sf_get_nxt_mcast_group_ioctl_t *mcast_group);
    void write_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t *mcast_group_member);
    void read_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t *mcast_group_member);

    void write_make_mcast(sg_make_mcast_ioctl_t *mcast);
    void read_remove_mcast(sg_remove_mcast_ioctl_t *mcast);
    void read_make_mcast(sg_make_mcast_ioctl_t *mcast);
    void write_remove_mcast(sg_remove_mcast_ioctl_t *mcast);

    int m_ioctl_reg_write(sg_reg_val_ioctl_t * reg);
    int m_ioctl_reg_read(sg_reg_val_ioctl_t * reg);    
    int m_get_ioctl_node(sg_get_nxt_node_ioctl_t * node);
    int m_get_ioctl_driver_version(sf_get_drvr_version_ioctl_t * driver_version);
    int m_get_ioctl_lnode(sg_get_lfid_ioctl_t * lnode);

    int m_get_ioctl_conn(Connections * conn, U32 &connCount, U32 &thepath, 
			 U32 fid_src, U32 fid_dst,
			 sg_conn_handle_t conn_handle = (sg_conn_handle_t)(-1));
    int m_make_ioctl_conn(sg_make_conn_ioctl_t * co);
    int m_drop_ioctl_conn(sg_remove_conn_ioctl_t * co);

    int m_get_ioctl_path(sg_get_path_ioctl_t * path);
    int m_get_ioctl_paths(sf_get_path_list_ioctl_t * paths);
    int m_get_ioctl_port_path(sf_get_port_path_ioctl_t * path);

    int m_ioctl_mcast_group_num(sf_get_max_mcast_num_ioctl_t *mcast_group_num);
    int m_get_ioctl_mcast_group(sf_get_nxt_mcast_group_ioctl_t *mcast_group);
    int m_get_ioctl_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t *mcast_member);
    int m_make_ioctl_mcast(sg_make_mcast_ioctl_t *mcast);
    int m_remove_ioctl_mcast(sg_remove_mcast_ioctl_t *mcast);

    U32 getSocketSize();
    int getSocketState();
    int is_svagent_version_supported();
    bool isConnectionState();
    U64 sg_ntohll(U64 value);
    U64 sg_htonll(U64 value);
    QString getErrorInfo(int e);
    QString getSocketPeerAddress();
    QString getSocketPeerName();  
};


#define MAX_REG              13
#define SG_MAX_CONN_FIELD    22

#define SG_SvSG2010_PORT_MAX 2
#define SG_SvSG3010_PORT_MAX 2
#define SG_SvSG1010_PORT_MAX SG_GRAPH_COMP_PORT_MAX //9

#define SG_SvSG2010_SGF_SIZE 0xA8
#define SG_SvSG3010_SGF_SIZE 0x10
#define SG_SvSG1010_SGF_SIZE 0x10

#define SG_SvSG2010_EV_SIZE  0x2e4
#define SG_SvSG3010_EV_SIZE  0x120
#define SG_SvSG1010_EV_SIZE  0x1e4

#define SG_SvSG2010_CURRENT_PORT_MAX 2
#define SG_SvSG3010_CURRENT_PORT_MAX 2
#define SG_SvSG1010_CURRENT_PORT_MAX 6

#define SG_SET_BIT(u8val, bit) (U8)( u8val | ( (U8)1 << bit ) )
#define SG_CLEAR_BIT(u8val, bit) (U8)( u8val & (~( (U8)1 << bit ) ) )


//----------------------------------------------------------class IOdevice
class SvIOCTL
{ 
protected:
     U8   m_fabric_version;
     U32  m_reg_offset;
     U32  m_turn_path; 
     S32  m_path_list_entries;

     Connections             * conn;
     sg_get_lfid_ioctl_t     * lnode;
     sg_get_nxt_node_ioctl_t * node; 
     sg_reg_val_ioctl_t      * reg;
     sg_turn_path_t          * path_list;

public:
     static U32 m_maxTC;
     int  m_command_id;
     bool isFFFFFFE0;
     bool isClient;

     QGuardedPtr<SvClient>     client; //save Ptr
     Blink      * blink;

     SvIOCTL(){};
     ~SvIOCTL(){};

     //OS Specific
     int  m_open();
     void m_close();
     int  m_ioctl_loop_reg_read(U32 start_busy_r_w, U32 * pvalue);

     //ioctls
     int m_ioctl_reg_read(sg_reg_val_ioctl_t * reg);
     int m_ioctl_reg_write(sg_reg_val_ioctl_t * reg);
     int m_get_ioctl_node(sg_get_nxt_node_ioctl_t * node);
     int m_get_ioctl_driver_version();
     int m_get_ioctl_lnode(sg_get_lfid_ioctl_t * lnode);
     void m_get_ioctl_conn(U32 fid_src, U32 fid_dst = (U32)(-1), 
			   sg_conn_handle_t conn_handle = (sg_conn_handle_t)(-1));
     int m_make_ioctl_conn(sg_make_conn_ioctl_t* co);
     int m_drop_ioctl_conn(sg_remove_conn_ioctl_t* co);

     int m_get_ioctl_path(sg_get_path_ioctl_t * path);
     int m_get_ioctl_paths(sf_get_path_list_ioctl_t* paths);
     int m_get_ioctl_port_path(sf_get_port_path_ioctl_t * path);

     int m_ioctl_mcast_group_num(sf_get_max_mcast_num_ioctl_t *mcast_group_num);
     int m_get_ioctl_mcast_group(sf_get_nxt_mcast_group_ioctl_t *mcast_group); 
     int m_get_ioctl_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t *mcast_member);
     int m_make_ioctl_mcast(sg_make_mcast_ioctl_t *mcast);
     int m_remove_ioctl_mcast(sg_remove_mcast_ioctl_t *mcast);

     //read write
     S32  elp_get_info(sg_spc_elp_t * elp);
     S32  elp_lst_pst_get_info(U32 offset, sg_spc_elp_t * elp_lst, sg_spc_elp_t * elp_pst);
     void m_read_reg(int offset, U32 * value, int per_reg_size);
     void m_write_reg(int offset, U32 * value, int per_reg_size);
     int  read_OneReg(sg_reg_val_ioctl_t * reg, int offset, U32 * value1, int per_reg_size);
     void read_in_loop_reg(int offset, U32 start_busy_r_w, U32 *pvalue, int per_reg_size);   

     //utilitis functions
     int  m_getConnNum();    
     bool m_create_new_sg_node_reg_lfid_ioctl();
     void m_delete_new_sg_node_reg_lfid_ioctl();
     void m_create_new_sg_one_reg_ioctl(U32 fid);      
     int  is_driver_version_supported();
     int  getShortestPath(U32 fid_src, U32 fid_dst, U32 *shortestPath);
     int  calcRealShortestPath(U32 fid_src, U32 fid_dst);
     int  getShortestPaths(U32 fid_src, U32 fid_dst, U32 *path_list, int *path_list_entries);
     int  calcRealShortestPaths(U32 fid_src, U32 fid_dst);
     QTextStream & m_print_conn(QTextStream &s, U32 i, int verb_flag, int flag = QTextStream::hex);
     U32 leftU32(U64 u64);
     QString u64toString(U64 u64);
};
//---------------------------------------------------------end class IOdevice
#endif // IOCTLDEVICE_H

/*
 */
