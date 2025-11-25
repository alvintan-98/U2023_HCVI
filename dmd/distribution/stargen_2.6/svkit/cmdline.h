
#ifndef CMDLINE_H
#define CMDLINE_H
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
 * @(#)$RCSfile: cmdline.h,v $ $Revision: 1.13.2.4.2.4 $ (StarGen) $Date: 2003/10/21 20:53:50 $
 */

#include <qmultilineedit.h>

#include "ioctldevice.h"
#include "svrom.h"

class QFile;

#define MAX_PAR 1

class LogFile
{ 
public:
     int     text_lendth;    
     QString log_file_name;
     QFile * log_file;
     LogFile( QString logFileName);
     ~LogFile();
};

typedef QVector<QString> Parameters;
typedef QVector<QString> Commands;
//------------------------------------------------------------------------SvCommandLine
class SvCommandLine : public QMultiLineEdit, public SvIOCTL 
{ 
     Q_OBJECT
private:
     U32  m_fid, m_value, count_adr;
     bool c_move, c_inCommand; 
     bool cmd_found;  
     bool debug_on, num_reg_on, ok;
     bool returnPressed, controlPressed;
     bool isDone;
     int  col, cmdNum, numGoback, numOfCommands; 
     int  m_height;    
     U8   mask;
     PU8  f_ptr;
     QPoint       point;
     QString      lastCmmand;
     QString      marked_text;
     Parameters * param;
     LogFile    * logFile;
     QTimer     * loopTimer;
     QTimer     * flashTimer;
     rom_info_t * flash;     

public:
     bool isExecutingGoback;
     bool isExecutingFlash, isExecutingSrom, isExecutingLoop; 
     int  line; 
     int  num_comm_in_hist;    

     Commands   * cmds;
    
     SvCommandLine( QWidget* parent = 0, const char* name = 0);
     ~SvCommandLine();

signals:   
     void loop_signal(int id, int offset, int num_reg, int per_reg_size = 4);
     void height_Changed_signal();

     public slots:

	  // set commands
     const QString getParameter(int i);
     const QString getCommand(int i);
     const QString getArgument(const QString Switch, int iIdx);
     bool isSwitch(const QString parameter);
     void setParameters();
     void initCommands();
     void parseParameters( QString  s );
     int  numParameters();
     int  numCommand();

           // events
     void keyPressEvent( QKeyEvent * e );    
     void mousePressEvent( QMouseEvent * e  );
     void mouseMoveEvent( QMouseEvent * e );
     void mouseReleaseEvent( QMouseEvent * e );
     void keyReleaseEvent( QKeyEvent * e ) ;
     void windowUp();
     void windowDown();
     void cursor_back();

     // works with files
     void readScript( const char *fleName );
     void load( const char *fleName );
     void readFile(QString flename, int w);
     void saveText ( QString flename = "savedText.txt" );

     // process commands
     QString * getStringLine(int line);
     bool kbhit();
     bool ifKnownDevice(QString &dev_type);
     void setDeviceInfo(int *ven_id, int *dev_id, int *revision);
     void processComLine();
     void printParameters();
     void reg_command();
     void read_write_reg(int id, int offset, int num_reg, int per_reg_size);
     void ioctl_read_write_reg(int id, int offset, int num_reg, int per_reg_size, 
			       U32 * buffer, int version = 0);    
     void getOffsetAndValue();
     void conn_command();
     void mcast_command();
     void graph_command();
     bool isFidInTheGraph(U32 fid);
     void elp_command();
     void showElpEntry(U32 num_entry, sg_spc_elp_t * elp, QString dev_type);
     void showSTElpTable(int blockNum, sg_spc_elp_t * elp);
     void showElpTable(sg_spc_elp_t * elp, QString dev_type);
     void showElpTables(QTextStream &s, sg_spc_elp_t * elp, QString dev_type);
     void blink_command();
     void stop_blink_command();
     void quit_Blink_Command();
     void blinkTheLid();
     int  execute_goback();
     void loop_command();
     void stopLoopCommand();
     void quitLoopCommand();
     void flash_command();
     void flash_image();
     int  flash_erase();
     int  flash_erase_block(U32 address);
     int  flash_read_vendor();
     int  flash_write_byte( U32 address, U8 data);  
     U8   aruba_flash_read( U32 address);
     void aruba_flash_write(U32 address, U8 data);
     void setAddress(U32 &address, U32 &r_address);

     void srom_command();
     void usage();
     void srom_verify(rom_info_t* srom);
     void srom_write(rom_info_t* srom);
     void srom_erase(rom_info_t* srom);
     void srom_read();
     U32  aruba_srom_read(U32 address);
     void aruba_srom_write(U32 address, U32 data);  
     void aruba_srom_erase(U32 address, U32 data); 
     void loop_bw_read();
     void loop_sw_read();
     void loop_dw_read();

     void loop_bw_write();
     void loop_sw_write();
     void loop_dw_write();

     void loop_bw_test();
     void loop_sw_test();
     void loop_dw_test();
    
     void aruba_flash_read_timer();   
     void aruba_flash_write_timer();
     void flash_write_byte_timer();
     void flash_erase_block_timer();

     S8 ParseFID(QString sFID,PU32 pu32FID);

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

#endif // CMDLINE_H

/*
 */
