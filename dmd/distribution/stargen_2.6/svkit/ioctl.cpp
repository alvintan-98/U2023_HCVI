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
 * @(#)$RCSfile: ioctl.cpp,v $ $Revision: 1.91.2.51.2.25 $ (StarGen) $Date: 2004/04/15 23:32:26 $
 */


#include "ioctldevice.h"

#define SV_AGENT_VXWORKS   0x1
#define SV_AGENT_INTEGRITY 0x2
#define SV_AGENT_LINUX     0x4
#define SV_AGENT_WIN32     0x8

QString show_FID(U32 _fid);
int sv_get_os();
bool isWinOS();

#if (defined(_WIN32) || defined(_WS_WIN_))

#include <winsock2.h>

#else

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#endif 

#include <qwidgetstack.h>
#include <qsocket.h>

int  sg_instance = 0;
U32  sg_driver_version = 0;
bool sg_isAgentOpen = false;
//---------------------------------------------Blink
Blink::Blink( QWidget* parent,  const char* name) : QTimer( parent, name )
{
     link = -1; dev_id = 0; ven_id = 0; revision = 0; mask = 0; link_offset = 0;
     mode_value = 0; led_num = 4; max_link_number = SG_SvSG2010_CURRENT_PORT_MAX;//2;
     reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t));
}
Blink::~Blink()
{
     if(reg)
	  delete reg;
}
//--------------------------------------------ParseFID
ParseFID::ParseFID()
{
     RootFID=0;
     for(U8 i=0;i<7;i++)
	  Turns[i]=0;
     TC=0;
     PFN=0;
}

ParseFID::~ParseFID()
{}

S8
ParseFID::parse_FID(QString sFID,PU32 pu32FID)
{
     U8 u8NumTurns;
     QString wr;

     sUserInput = sFID;
     // initialize private variables each time
     for (int x=0;x<7;x++) Turns[x]=0;

     if (CheckMinLength() == MSG_FAILURE)
          return(MSG_FAILURE);

     if (CheckDelim() == MSG_FAILURE)
          return(MSG_FAILURE);

     if (CheckValues() == MSG_FAILURE)
          return(MSG_FAILURE);

     *(pu32FID) = 0;
     *(pu32FID) |= ToOct(PFN,5);
     *(pu32FID) |= ToOct(TC,8);

     // set number of turns to maximum possible value
     if(RootFID == 1)
          u8NumTurns=7;
     else
          u8NumTurns=TC;

     for (U8 i=0;i<u8NumTurns;i++)
          *(pu32FID) |= ToOct(Turns[i],11+(i*3));

     return (MSG_SUCCESS);
}       


//////////////////////////////////////////////////////////////////////
// Private Methods
//////////////////////////////////////////////////////////////////////

S8
ParseFID::CheckMinLength()
{
     QString wr;
     if ( sUserInput.isEmpty() )
     {
          return (MSG_FAILURE);
     }
     if ( sUserInput.length() < 5)
     {
          return (MSG_FAILURE);
     }
     return(MSG_SUCCESS);
}

S8
ParseFID::CheckDelim()
{
     QString wr;
     if ((sUserInput.at(1) != '/') || (sUserInput.at(3) != '/'))
     {
          return (MSG_FAILURE);
     }
     return(MSG_SUCCESS);
}

S8
ParseFID::CheckValues()
{
     QString sPathEntered;
     QString wr;
     QChar cPFN, cTC, cLeftMost;
     U8 i;

     cPFN = sUserInput.at(0);

     if ((cPFN > '7') || (cPFN < '0'))
     {
          return (MSG_FAILURE);
     }
     else
     {
          PFN = U8(cPFN)-48;
     }

     cTC = sUserInput.at(2);
     if ((cTC > '7') || (cTC < '0'))
     {
          return (MSG_FAILURE);
     }
     else
     {
          TC = U8(cTC)-48;
     }

     if (cTC == '0')
     {
          cLeftMost = (sUserInput.at(4)).upper();

          if((cLeftMost != 'R') && (cLeftMost != 'N') && (cLeftMost != 'L'))
          {
               return (MSG_FAILURE);
          }
          else
          {
               if (cLeftMost == 'R')
               {
                    RootFID=1;
                    for(i=0;i<7;i++)
                         Turns[i]=7;
               }
	       if (cLeftMost == 'L')
	       {
		    /* not really a root FID, but the display needs this */
		    RootFID=1;
		    for(i=0;i<7;i++)
			 Turns[i]=6;
	       }
          }
     }
     else
     {
          sPathEntered = sUserInput.mid(4);

          if (sPathEntered.length() < TC)
          {
               return(MSG_FAILURE);
          }

          for (i=0; i < TC;i++)
          {
               QChar cTurn=sPathEntered.at(i);
               if ((cTurn > '7') || (cTurn < '0'))
               {
                    return(MSG_FAILURE);
               }
               else
               {
                    Turns[(TC-i)-1] = U8(cTurn)-48;
               }
          }
     }
     return(MSG_SUCCESS);
}

U32
ParseFID::ToOct(U8 u8Octet, U8 u8Position)
{
     U32 u32FinalValue;

     u32FinalValue = u8Octet;
     u32FinalValue <<= u8Position;
     return(u32FinalValue);
}
//-------------------------------------------------ModalDialog

ModalDialog::ModalDialog( QWidget * parent, const char * name, bool modal, WFlags f)
     : QDialog( parent, name, modal, f)
{
     setGeometry(-1,-1,-1,-1);
     hide();      
}
void ModalDialog::modalaccept() 
{
     accept(); 
}
void ModalDialog::modaldone( int resultCode ) 
{
     done ( resultCode ) ;
}
void ModalDialog::set_WFlags(WFlags f )
{
     setWFlags(f);
}
//------------------------------------------------SvClient

bool SvClient::isOnlySocketBlocking = false;
U32  SvClient::svagent_version = 0;
//------------------------------------------
SvClient::SvClient( const QString &host, Q_UINT16 port)
{
     isSockConn  = false;
     isReadyRead = false;
     socket = new QSocket();
     modalDialog = 0;
     delayTime = 2000;
     m_command_id = status = (U32)(-1);
     // create the socket and connect various of its signals
       
     connect( socket, SIGNAL(hostFound()),
	      SLOT(socketHostFound()) );
     connect( socket, SIGNAL(connected()),
	      SLOT(socketConnected()) );
     connect( socket, SIGNAL(connectionClosed()),
	      SLOT(closeConnection()) );
     connect( socket, SIGNAL(readyRead()),
	      SLOT(socketReadyRead()) );
     connect( socket, SIGNAL(error(int)),
	      SLOT(socketError(int)) );

     connect( socket, SIGNAL(hostFound()),
	      SIGNAL(clientSocketHostFound()) );
     connect( socket, SIGNAL(connected()),
	      SIGNAL(clientSocketConnected()) );
     connect( socket, SIGNAL(connectionClosed()),
	      SIGNAL(clientCloseConnection()) );
     connect( socket, SIGNAL(readyRead()),
	      SIGNAL(clientReadyRead()) );
     connect( socket, SIGNAL(error(int)),
	      SIGNAL(clientSocketError(int)) );

     // connect to the server
     socket->connectToHost( host, port );
     modalDialog = new ModalDialog
	  (this, "modal", true, QDialog::WType_Modal | QDialog::WType_Popup);      
     m_stack = new QWidgetStack(this);

     // m_stack reparent and hide top Widget modalDialog in the Widget stack 
     //while modalDialog still modal and will be used for socket's blocking read   
     m_stack->addWidget(modalDialog, 0);
     modalDialog->set_WFlags(QDialog::WType_Modal | QDialog::WType_Popup );
     readyReadTimeout   = new QTimer( this ); 
	
     connect(readyReadTimeout, SIGNAL(timeout()),this,SLOT(socketReadyRead()));
}
SvClient::~SvClient()
{
     sg_isAgentOpen = false;
     if(m_stack)
	  delete m_stack;
}
void SvClient::run()
{}
int SvClient::is_svagent_version_supported()
{
     int starview_version_not_supported = 0x1000000;

     if(svagent_version == 1)// old version
     {
	  svagent_version = 0x000101;
	  return SG_ERROR;
     }
     if(svagent_version == 2)// old version
     {
	  svagent_version = 0x010201;
	  return SG_ERROR;
     }
     if(svagent_version & starview_version_not_supported)
	return SG_ERROR;

     if((S8)svagent_version < (S8)SVAGENT_VERSION_MAJOR)
	return SG_ERROR;
     else if((S8)svagent_version > (S8)SVAGENT_VERSION_MAJOR)
	return SG_SUCCESS;

     if((S8)((svagent_version & 0xff00) >> 8) < SVAGENT_VERSION_MINOR)
	return SG_ERROR;
     else if((S8)((svagent_version & 0xff00) >> 8) > SVAGENT_VERSION_MINOR)
	return SG_SUCCESS;

     if((S8)((svagent_version & 0xff0000) >> 16) < SVAGENT_VERSION_SUBMINOR)
	return SG_ERROR;
     return SG_SUCCESS;
}

void SvClient::sendToServer()
{
     // write to the server
     QTextStream os(socket);
     os << "Client"<<"\n";
}
void SvClient::sendToServer(QString s)
{
     // write to the server
     QTextStream os(socket);
     os << s << "\n";
}
void SvClient::clSleep(U32 secs)
{
     sleep(secs);     
}
void SvClient::socketReadyRead()
{
     modalDialog->modalaccept();
     if(readyReadTimeout->isActive())
     {
	  readyReadTimeout->stop();
	  isReadyRead = true;
     }
     else
	  isReadyRead = false;
}
void SvClient::socketConnected()
{
     isSockConn = true;
}
void SvClient::socketHostFound()
{
}
void SvClient::socketClosed()
{
     isSockConn = false;
}
void SvClient::socketError( int )
{
     isSockConn = false;
}
void SvClient::closeConnection()
{
     socket->close();
     if ( socket->state() == QSocket::Closing ) {
	  // We have a delayed close.
	  connect( socket, SIGNAL(delayedCloseFinished()),
		   SLOT(socketClosed()) );
     } else {
	  // The socket is closed.
	  socketClosed();
     }
}
int SvClient::m_close_server_socket()
{
     m_flush();
     if( isSockConn != false )
     {
	  m_command_id = CLOSE_SERVER;
	  write4bytes(m_command_id);
	  // readyReadTimeout->start( 2*delayTime, true);
	  // modalDialog->exec();
     }
     return SG_SUCCESS;
}
int SvClient::m_close_server_svagent()
{
     m_flush();
     if( isSockConn != false )
     {
	  m_command_id = CLOSE_SVAGENT;
	  write4bytes(m_command_id);
	  readyReadTimeout->start( 2*delayTime, true);
	  modalDialog->exec();
     }
     return SG_SUCCESS;
}

void SvClient::setByteOrder()
{
     byte_order = 1;
     byte_order = htonl(byte_order);               

     if(byte_order == 1)
	  byte_order = 0;  /* BigEndian */
     else
	  byte_order = 1;  /* LittleEndian */
}
QString SvClient::getErrorInfo(int error)
{
     QString error_message = "UnnownError";
     switch (error) {
	  
     case QSocket::ErrConnectionRefused:
	  error_message = "ErrConnectionRefused";
	  break;
     case QSocket::ErrHostNotFound :
	  error_message = "ErrHostNotFound";
	  break;
     case QSocket::ErrSocketRead :
	  error_message = "ErrSocketRead";
	  break;
     }
     return error_message;
}
void SvClient::disconnectSocket(const QObject * receiver)
{
     socket->disconnect( receiver );
}
U64 SvClient::sg_ntohll(U64 value)
{
     if(byte_order)
     {
	  int i;
	  U64 temp; 
	  for(i = 0; i <= 7; i++)
	       ((char *)&temp)[7 - i] = ((char *)&value)[i];
	  return temp;
     }
     else
	  return value;
}
U64 SvClient::sg_htonll(U64 value)
{
     if(byte_order)
     {
	  int i;
	  U64 temp; 
	  for(i = 0; i <= 7; i++)
	       ((char *)&temp)[7 - i] = ((char *)&value)[i];
	  return temp;
     }
     else
	  return value;
}
bool SvClient::isConnectionState()
{
     if(getSocketState() == QSocket::Connection) 
	  return true;
     if(getSocketState() == QSocket::Idle) 
	  isSockConn = false;
     return false;
}
//--------------------------------------SvClient::get
int SvClient::getSocketState()
{
     return socket->state();
}
QString SvClient::getSocketPeerAddress()
{
     return socket->peerAddress().toString();
}
QString SvClient::getSocketPeerName()
{
     return socket->peerName();
}
U32 SvClient::getSocketSize()
{
     return socket->size();
}
//--------------------------------------SvClient::write SvClient::read
void SvClient::write4bytes(U32 value)
{
     value = htonl(value);
     socket->writeBlock((const char * )&value, sizeof(U32));  
}
void SvClient::read4bytes(U32 *value)
{
     socket->readBlock((char * )value, sizeof(U32)); 
     *value = ntohl(*value);
}
void SvClient::read4bytes(int *value)
{
     socket->readBlock((char * )value, sizeof(int)); 
     *value = ntohl(*value);
}
//---------------------------------------------------m_open() 
int SvClient::m_open()
{   
     m_flush();
     m_command_id = OPEN_STARGEN_DEVICE;
     write4bytes(m_command_id);
     if(isOnlySocketBlocking)
     {
	  status = SG_ERROR;
	  readyReadTimeout->start( 1000, true);
	  modalDialog->exec();
	  
	  if(socket->size() < sizeof(U32))
	  {
	     if ( isConnectionState() == false ) {
		if(socket->size() != 0)
		   m_flush();
		qWarning("*** isConnectionState() == false " );
		return SG_ERROR;
	     }
	     readyReadTimeout->start( delayTime, true);
	     modalDialog->exec();
	     qWarning("*** SvClient::m_open() socket->size() is %d", socket->size() );
	     
	       if(socket->size() < sizeof(U32))
	       {
		  if ( isConnectionState() == false ) {
		     if(socket->size() != 0)
			m_flush();
		     qWarning("*** isConnectionState() == false " );
		     return SG_ERROR;
		  }
		  readyReadTimeout->start( delayTime, true);
		  modalDialog->exec();
		    
		    if(socket->size() < sizeof(U32))
		    {
			 m_command_id = -1;
			 qWarning("**SvClient::m_open socket->size() < sizeof(U32)");
			 if(socket->size() != 0)
			      m_flush();
			 return SG_ERROR;
		    }  	      
	       } 
	  }
	  read4bytes(&status);
	  if(status == 0)
	  {
	       return SG_ERROR;
	  }     
     }
     return SG_SUCCESS;
}
//---------------------------------------------------m_close() 
int SvClient::m_close()
{
     m_flush();
     m_command_id = CLOSE_STARGEN_DEVICE;
     write4bytes(m_command_id);
     return SG_SUCCESS;
}
//---------------------------------------------------m_flush 
int SvClient::m_flush()
{
     if(socket->size())
     {
	  char * buf = new char[socket->size()];
	  socket->readBlock(buf, socket->size());
	  delete buf;
     }
     if(socket->size())
     {
	  qWarning("can't flush");
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
void SvClient::read_elp(sg_spc_elp_t * elp)
{
     socket->readBlock((char * )elp, sizeof(sg_spc_elp_t)); 
     elp->id       = ntohl(elp->id);
     elp->next     = ntohl(elp->next);
     elp->rev      = ntohl(elp->rev);
     elp->offset   = ntohl(elp->offset);
     elp->num_ents = ntohl(elp->num_ents);
     elp->ent_size = ntohl(elp->ent_size);
} 
void SvClient::write_reg(sg_reg_val_ioctl_t * reg)
{
     sg_reg_val_ioctl_t temp_reg;
     memset(&temp_reg, 0, sizeof(sg_reg_val_ioctl_t));
     temp_reg.version      = htonl(reg->version);
     temp_reg.num_regs     = htonl(reg->num_regs);		
     temp_reg.per_reg_size = htonl(reg->per_reg_size);
     temp_reg.offset       = htonl(reg->offset);
     temp_reg.fid          = htonl(reg->fid);
     socket->writeBlock((const char * )&temp_reg, sizeof(sg_reg_val_ioctl_t));
}
int SvClient::m_ioctl_reg_read(sg_reg_val_ioctl_t * reg)
{
     status = SG_ERROR;
     m_command_id = REG_READ_ID;

     write4bytes(m_command_id);
     write_reg(reg);

     readyReadTimeout->start(delayTime, true);
     modalDialog->exec();

     if(socket->size() < (U32)(reg->per_reg_size*reg->num_regs))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   qWarning("m_ioctl_reg_read: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();

	  if(socket->size() < (U32)(reg->per_reg_size*reg->num_regs))
	  {
	     if ( isConnectionState() == false ) {
		if(socket->size() != 0)
		   m_flush();
		qWarning("m_ioctl_reg_read: isConnectionState() == false " );
		return SG_ERROR;
	     }
	       readyReadTimeout->start( delayTime, true);
	       modalDialog->exec();
	       	 			 			 			 
	       if(socket->size() < (U32)(reg->per_reg_size*reg->num_regs))
	       {
		    m_command_id = -1;
		    qWarning("m_ioctl_reg_read: socket->size()1  %d"
			     "< reg->per_reg_size*reg->num_regs %d",
			     socket->size(),reg->per_reg_size*reg->num_regs);
		    if(socket->size() != 0)
			 m_flush();
		    return SG_ERROR;
	       }  
	  }
     }
     read_reg_buffer(reg);
     if(socket->size() < sizeof(U32))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   qWarning("m_ioctl_reg_read: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();

	  if(socket->size() < sizeof(U32))
	  {
	     if ( isConnectionState() == false ) {
		if(socket->size() != 0)
		   m_flush();
		qWarning("m_ioctl_reg_read: isConnectionState() == false " );
		return SG_ERROR;
	     }
	     readyReadTimeout->start( delayTime, true);
	     modalDialog->exec();

	       if(socket->size() < sizeof(U32))
	       {
		    m_command_id = -1;
		    qWarning("m_ioctl_reg_read: socket->size()"
			     " < sizeof(U32)");
		    if(socket->size() != 0)
			 m_flush();
		    return SG_ERROR;
	       }  	      
	  } 
     }
     read4bytes(&status);
     if(status == SG_ERROR)
     {
	  qWarning("m_ioctl_reg_read: remote ioctl_reg_read failed");	
	  return SG_ERROR;
     }	          
     m_command_id = -1;
     return SG_SUCCESS; 
} 
void SvClient::read_reg_buffer(sg_reg_val_ioctl_t *reg)
{
     socket->readBlock((char * )reg->buf, reg->per_reg_size*reg->num_regs);
     if (reg->per_reg_size == 1) return;
     for(int i = 0; i < reg->num_regs ; i++)
     {	  
	   if (reg->per_reg_size == sizeof(U32))
	   {
		((U32 *)reg->buf)[i] = ntohl(((U32 *)reg->buf)[i]);
	   }
	   else
	   {
		((U16 *)reg->buf)[i] = ntohs(((U16 *)reg->buf)[i]);
	   }
     }
}
void SvClient::write_reg_buffer(sg_reg_val_ioctl_t *reg)
{   
     char * buf = new char[reg->per_reg_size*reg->num_regs];
     memset(buf, 0, sizeof(char)*(reg->per_reg_size*reg->num_regs));

     for(int i = 0; i < reg->num_regs ; i++)
     {	  
	  if (reg->per_reg_size == sizeof(U32))
	  {
	       ((U32 *)buf)[i] = htonl(((U32 *)reg->buf)[i]);
	  }
	  else if(reg->per_reg_size == sizeof(U16))
	  {
	       ((U16 *)buf)[i] = htons(((U16 *)reg->buf)[i]);
	  }
	  else 
	       ((U8 *)buf)[i] = ((U8 *)reg->buf)[i];
     }
     socket->writeBlock((const char * )buf, reg->per_reg_size*reg->num_regs);
     delete buf;
}
//-----------------------------------------------m_ioctl_reg_write() 
int SvClient::m_ioctl_reg_write(sg_reg_val_ioctl_t * reg)
{   
     status = SG_ERROR;
     m_command_id = REG_WRITE_ID;
     write4bytes(m_command_id);
     write_reg(reg);
     write_reg_buffer(reg);

     readyReadTimeout->start( delayTime, true);
     modalDialog->exec();
     if(socket->size() < (U32)(reg->per_reg_size*reg->num_regs))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   qWarning("m_ioctl_reg_write: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();

	  if(socket->size() < (U32)(reg->per_reg_size*reg->num_regs))
	  {
	       m_command_id = -1;
	       qWarning("m_ioctl_reg_write socket->size() < reg->per_reg_size*reg->num_regs");
	       if(socket->size() != 0)
		    m_flush();
	       return SG_ERROR;
	  }  	      
     }
    read_reg_buffer(reg);

    if(socket->size() < sizeof(U32))
    {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   qWarning("m_ioctl_reg_write: isConnectionState() == false " );
	   return SG_ERROR;
	}
	 readyReadTimeout->start( delayTime, true);
	 modalDialog->exec();
	 
	 if(socket->size() < sizeof(U32))
	 {
	      m_command_id = -1;
	      qWarning("m_ioctl_reg_write: socket->size() <sizeof(U32)");
	      if(socket->size() != 0)
		   m_flush();
		    return SG_ERROR;
	 }  	      
    } 
    read4bytes(&status);

     if(status == SG_ERROR)
     {
	  qWarning("m_ioctl_reg_write: remote octl_reg_write failed");	
	  return SG_ERROR;
     }
     m_command_id = -1; 
     return SG_SUCCESS;    
}
void SvClient::read_node(sg_get_nxt_node_ioctl_t *node)
{
     socket->readBlock((char * )node, sizeof(sg_get_nxt_node_ioctl_t)); 
     node->version     = ntohl(node->version);
     node->graph_state = ntohl(node->graph_state);
     node->prev_fid    = ntohl(node->prev_fid);
     node->curr_fid    = ntohl(node->curr_fid);     
     node->fid_type    = ntohl(node->fid_type);

     for(int i = 0; i < SG_GRAPH_COMP_PORT_MAX; i++)
     {	  
	  node->adj_fid_port[i] = ntohl(node->adj_fid_port[i]);
     }
}
//---------------------------------------------m_get_ioctl_node
int SvClient::m_get_ioctl_node(sg_get_nxt_node_ioctl_t * node)
{
     status = SG_ERROR;
     m_command_id = NOD_ID;
     write4bytes(m_command_id);

     readyReadTimeout->start( 1000, true);
     modalDialog->exec();

     if(socket->size() < sizeof(sg_get_nxt_node_ioctl_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   qWarning("m_get_ioctl_node: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();

	  if(socket->size() < sizeof(sg_get_nxt_node_ioctl_t))
	  {
	       m_command_id = -1;
	       qWarning("m_get_ioctl_node: socket->size() < sizeof(sg_get_nxt_node_ioctl_t)");
	       if(socket->size() != 0)
		    m_flush();
	       return SG_ERROR;
	  }
     } 
     read_node(node);

     if(node->prev_fid != (U32 )(-2))
	  status = SG_SUCCESS;	

     if(status == SG_ERROR)
     {
	  qWarning("m_get_ioctl_node: remote node IOCTL_FABRIC_GET_NODE failed");	
	  return SG_ERROR;
     }
     return SG_SUCCESS; 
}
int SvClient::m_get_ioctl_driver_version(sf_get_drvr_version_ioctl_t * driver_version)
{
     status = SG_ERROR;
     m_command_id = DRIVER_VER_ID;
     write4bytes(m_command_id);

     readyReadTimeout->start( 1000, true);
     modalDialog->exec();

     if(socket->size() < sizeof(sf_get_drvr_version_ioctl_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   qWarning("m_get_ioctl_driver_version: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();

	  if(socket->size() == 0)
	  {
	       m_command_id = -1;
	       qWarning("m_get_ioctl_driver_version: can't read, socket->size() == 0");	
	       return SG_ERROR;
	  }  
     } 
     read_driver_version(driver_version);
     if( driver_version->drvr_version != (U32)(-1))
	  status = SG_SUCCESS;	

     if(status == SG_ERROR)
     {
	  qWarning("m_get_ioctl_driver_version: remote driver_version failed");	
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}

void SvClient::read_driver_version(sf_get_drvr_version_ioctl_t * driver_version)
{
     socket->readBlock((char * )driver_version, sizeof(sf_get_drvr_version_ioctl_t)); 

     driver_version->version      = ntohl(driver_version->version);
     driver_version->drvr_version = ntohl(driver_version->drvr_version);
}
int SvClient::m_get_ioctl_lnode(sg_get_lfid_ioctl_t * lnode)
{
     status = SG_ERROR;
     m_command_id = LFD_ID;
     write4bytes(m_command_id);

     readyReadTimeout->start( 1000, true);
     modalDialog->exec();

     if(socket->size() < sizeof(sg_get_lfid_ioctl_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   qWarning("m_get_ioctl_lnode: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();

	  if(socket->size() == 0)
	  {
	       m_command_id = -1;
	       qWarning("m_get_ioctl_lnode: can't read, socket->size() == 0");	
	       return SG_ERROR;
	  }  
     } 
     read_local_node(lnode);
     if(lnode->local_fid != (U32)(-1))
	  status = SG_SUCCESS;	

     if(status == SG_ERROR)
     {
	  qWarning("m_get_ioctl_lnode: remote local node failed");	
	  return SG_ERROR;
     }
     return SG_SUCCESS; 
}
void SvClient::read_local_node(sg_get_lfid_ioctl_t *lnode)
{
     socket->readBlock((char * )lnode, sizeof(sg_get_lfid_ioctl_t)); 

     lnode->version = ntohl(lnode->version);
     lnode->local_fid = ntohl(lnode->local_fid);
}
///////////////////// socket net sructs ////////////////////////////


/* Source spec 20 -> 24*/
typedef struct _net_sg_src_ch_info {
     U64           trans_addr;
     void*         sg_dev; /* See "SGDEV_NOTE" below */
     sg_fid_t      fid;
     U8            flags;
     U8            channel;
     U16           pred_rd_amt; 
     U16           mcast_group;  /* from spec */
     U16           num_paths;    /* from spec   24*/
} net_sg_src_ch_info_t; /* 24 */
/* Destination spec 28 -> 32*/

typedef 
struct _net_sg_dst_ch_info {
     U64           trans_addr;     /* translated address           */
     void*         sg_dev;         /* See "SGDEV_NOTE" below       */
     sg_fid_t      fid;            /* this fid                     */
     U16           channel;        /* channel for segment table    */
     U16           flags;          /* dest. ch. related flags      */
     U32           path_prot[MAX_PROT_PATH]; /* accept. paths if prot. on */ 
     U32           status; 
} net_sg_dst_ch_info_t; /* 32 */

/* Path Spec */
typedef 
struct _net_sg_path_spec {
     /* *** IF *** !=0, then valid conn_handle */
     /* *** IF *** ch255 dch, than points to sg_dev_t's SPC header base  */
     sg_conn_handle_t      conn_handle;  /*8*/
     net_sg_src_ch_info_t  src;          /*24*/
     net_sg_dst_ch_info_t  dst;          /*32*/
     U64                   size;
     U64                   ms_bits; 
     U8                    CoS;
     U8                    version;
     U16                   flags;
  /* U16                   mcast_group; */
  /* U16                   num_paths;   */
     U32                   gen_param[4];
     union {
          sg_turn_path_t         turn_path;
          sg_fid_path_element_t* fid_path_element;
     } u0;    /*40*/
} net_sg_path_spec_t;  /*104*/

/* sf_get_nxt_conn_ioctl_t Spec */
typedef
struct _net_sf_get_nxt_conn_ioctl_t {
     int		version;
     int		conn_state;	/* user check against prev. call */
   /*sg_fid_t	        src_fid;*/
     sg_conn_handle_t	prev_conn;	/* conn-id of prev. get-nxt-conn */
     sg_conn_handle_t	curr_conn;	/* conn-id for this get-nxt-conn */
     net_sg_path_spec_t	path_spec;	/* attributes of this connection */
} net_sf_get_nxt_conn_ioctl_t;
/* sf_get_port_path_ioctl_t Spec */
typedef 
struct _net_sf_get_port_path_ioctl_t {
     int		version;
     S8			num_entries;
     S8			reserved;
     S8			reserved1;
     S8			reserved2;
   /*net_sg_path_spec_t *path_spec;*/
     sg_port_path_t	port_path[SG_MAX_PORT_PATH_LENGTH];
} net_sf_get_port_path_ioctl_t;

//mcast struct

typedef 
struct _net_sg_mcast_spec {
     int                version;
     sg_fid_t           src_fid;
     U32                mcast_group_num;
     U32                member_count;
     sg_mcast_handle_t  mcast_handle;
     U16                bandwidth;
     U16                dest_channel;
     U32                flags;
     U64                size;
} net_sg_mcast_spec_t;

typedef
struct _net_sg_mcast_dest {
     U64        trans_addr;
     sg_fid_t   fid;
     U16        rsvd;
     U16        flags;
     U32        path_prot[2];
     U32        status;
     sg_turn_path_t turn_path;
     U32        reserved;
     void*      resp_frame_bufp;  /* ptr to buf to copy response frame to */
} net_sg_mcast_dest_t;

typedef
struct _net_sf_get_nxt_mcast_group_ioctl_input_t {
     int              version;
     int	      flags;
     U32              prev_mcast_group_num;  /* conn-id of prev. get-nxt-conn */
     int              reserved;
} net_sf_get_nxt_mcast_group_ioctl_input_t;

typedef
struct _net_sf_get_nxt_mcast_group_ioctl_output_t {
     U32               mcast_group_num;  /* conn-id of prev. get-nxt-conn */
     sg_fid_t          src_fid;
     int	       group_state_stamp;     /* user check against prev. call */
     int               member_count;   
     U64               size;
     sg_mcast_handle_t mcast_handle;
     U16               dest_channel;
     U16               bandwidth;
     int	       version;
} net_sf_get_nxt_mcast_group_ioctl_output_t;

typedef
struct _net_sf_get_nxt_mcast_group_ioctl_member_input_t {
     int               version;
     int	       flags;
     U32               mcast_group_num;
     sg_fid_t          prev_member_fid;
} net_sf_get_nxt_mcast_group_ioctl_member_input_t;

typedef
struct _net_sf_get_nxt_mcast_group_member_ioctl_output_t {
     U32               mcast_group_num;  /* conn-id of prev. get-nxt-conn */
     int	       flags;
     int	       member_state_stamp;     /* user check against prev. call */
     sg_fid_t          src_fid;
     U16               dest_channel;
     U16               bandwidth;
     int	       version;
     U64               trans_addr;
     sg_fid_t          fid;
     U16               status;
     U16               dstflags;
     U32               path_prot[2];
     sg_turn_path_t    turn_path;
     U32               reserved;
} net_sf_get_nxt_mcast_group_member_ioctl_output_t;

///////////////////// end socket sructs ////////////////////////////

//----------------------------------------------------------m_get_ioctl_conn
int SvClient::m_get_ioctl_conn(Connections * conn, U32 &connCount, U32 &thepath, U32 fid_src, U32 fid_dst,
			       sg_conn_handle_t conn_handle)
{       
     if(!connCount || fid_dst != (U32)(-1))
	  m_flush();
     m_command_id = GET_CONN;
     write4bytes(m_command_id);
     write4bytes(fid_src);
     
     while (1)
     {
	  if(socket->size() < sizeof(net_sf_get_nxt_conn_ioctl_t))
	  {
	     if ( isConnectionState() == false ) {
		if(socket->size() != 0)
		   m_flush();
		qWarning("m_get_ioctl_conn: isConnectionState() == false " );
		SG_PRINT("Error: get next connection unsuccessful, connection lost\n");
		return SG_ERROR;
	     }
	     readyReadTimeout->start( delayTime, true);
	     modalDialog->exec();
	     if(socket->size() < sizeof(net_sf_get_nxt_conn_ioctl_t))
	     {
		if ( isConnectionState() == false ) {
		   if(socket->size() != 0)
		      m_flush();
		   qWarning("m_get_ioctl_conn: isConnectionState() == false " );
		   SG_PRINT("Error: get next connection unsuccessful, connection lost\n");
		   return SG_ERROR;
		}
		    readyReadTimeout->start( delayTime, true);
		    modalDialog->exec();
		    qWarning("m_get_ioctl_conn: socket->size() is %d", socket->size() );
		    if(socket->size() < sizeof(net_sf_get_nxt_conn_ioctl_t))
		    {
			 m_command_id = -1;
			 qWarning("m_get_ioctl_conn: 2 socket->size() < sizeof(net_sf_get_nxt_conn_ioctl_t)");
			 if(socket->size() != 0)
			      m_flush();
			 return SG_ERROR;
		    }  	      
	       }  	       
	  }
	  sg_get_nxt_conn_ioctl_t  *c_ioctl_arg = new sg_get_nxt_conn_ioctl_t;
	  memset(c_ioctl_arg, 0, sizeof(sg_get_nxt_conn_ioctl_t));
		  
	  read_conn(c_ioctl_arg);
	  if(c_ioctl_arg->conn_state == -1)
	  {
	       qWarning("m_get_ioctl_conn: ioctl get_nxt_conn failed \n");
	       delete c_ioctl_arg;
	       return SG_ERROR;
	  }
	  if(c_ioctl_arg->curr_conn == (sg_conn_handle_t)(-1)) //last conn
	  {
	       delete c_ioctl_arg;
	       m_command_id = -1;
	       break;
	  }
	  conn->resize(connCount+1);
	  conn->insert(connCount, c_ioctl_arg);
	  
	  if(fid_dst == conn->at(connCount)->path_spec.dst.fid)
		    if(conn_handle == (sg_conn_handle_t)(-1))
			      thepath = connCount;
		    else
			 if(conn_handle == conn->at(connCount)->curr_conn)
			      thepath = connCount;
	  connCount++;
     }
     return SG_SUCCESS;
}
void SvClient::read_conn(sg_get_nxt_conn_ioctl_t * co)
{
     net_sf_get_nxt_conn_ioctl_t conn;
     socket->readBlock((char * )&conn, sizeof(net_sf_get_nxt_conn_ioctl_t));
     co->path_spec.conn_handle = sg_ntohll(conn.path_spec.conn_handle);/*64*/
     co->curr_conn             = sg_ntohll(conn.curr_conn);/*64*/

     co->conn_state            = ntohl(conn.conn_state);
     co->src_fid               = ntohl(conn.path_spec.src.fid);//
     co->path_spec.dst.fid     = ntohl(conn.path_spec.dst.fid);
     co->path_spec.size        = sg_ntohll(conn.path_spec.size);/*64*/
     co->path_spec.CoS         = conn.path_spec.CoS; //U8

     co->path_spec.gen_param[0] = ntohl(conn.path_spec.gen_param[0]);
     co->path_spec.gen_param[1] = ntohl(conn.path_spec.gen_param[1]);
     co->path_spec.gen_param[2] = ntohl(conn.path_spec.gen_param[2]);
     co->path_spec.gen_param[3] = ntohl(conn.path_spec.gen_param[3]);
     
     co->path_spec.version     = conn.path_spec.version;//U8
     co->path_spec.flags       = ntohs(conn.path_spec.flags);//U16
     co->path_spec.num_paths   = ntohs(conn.path_spec.src.num_paths);//U16//
     co->path_spec.ms_bits     = sg_ntohll(conn.path_spec.ms_bits);/*64*/
     
     co->path_spec.dst.channel = ntohs(conn.path_spec.dst.channel);//U16
     co->path_spec.src.channel = co->path_spec.src.channel;//U8
     co->path_spec.dst.flags   = ntohs(conn.path_spec.dst.flags);//U16
     co->path_spec.src.flags   =  co->path_spec.src.flags;//U8
     
     co->path_spec.u0.turn_path     = ntohl(conn.path_spec.u0.turn_path);
     co->path_spec.mcast_group      = ntohs(conn.path_spec.src.mcast_group);//U16//
     
     co->path_spec.src.pred_rd_amt  = ntohs(conn.path_spec.src.pred_rd_amt);//U16
     co->path_spec.dst.path_prot[0] = ntohl(conn.path_spec.dst.path_prot[0]);
     co->path_spec.dst.path_prot[1] = ntohl(conn.path_spec.dst.path_prot[1]);

     co->path_spec.dst.trans_addr   = sg_ntohll(conn.path_spec.dst.trans_addr);/*64*/
     co->path_spec.src.trans_addr   = sg_ntohll(conn.path_spec.src.trans_addr);/*64*/
}

void SvClient::write_make_conn(sg_make_conn_ioctl_t * co)
{
     net_sg_path_spec_t temp_co;
     memset(&temp_co, 0, sizeof(net_sg_path_spec_t));

     temp_co.flags           = htons(co->path_spec.flags);       //U16
     temp_co.conn_handle     = sg_htonll(co->path_spec.conn_handle);/*64*/
     temp_co.size            = sg_htonll(co->path_spec.size);    /*64*/
     temp_co.src.fid         = htonl(co->path_spec.src.fid);
     temp_co.dst.fid         = htonl(co->path_spec.dst.fid);
     temp_co.CoS             = co->path_spec.CoS;                //U8
     temp_co.src.flags       = co->path_spec.src.flags;          //U8
     temp_co.dst.flags       = htons(co->path_spec.dst.flags);   //16
     temp_co.dst.channel     = htons(co->path_spec.dst.channel); 
     temp_co.src.mcast_group = htons(co->path_spec.mcast_group); //U16
     temp_co.u0.turn_path    = htonl(co->path_spec.u0.turn_path);
     temp_co.dst.trans_addr  = sg_htonll(co->path_spec.dst.trans_addr);/*64*/

     socket->writeBlock((const char * )&temp_co, sizeof(net_sg_path_spec_t));
     co->version = htonl(co->version);
     socket->writeBlock((char * )&co->version, sizeof(int));
}
//---------------------------------------------------------SvClient::make_ioctl_conn 
int SvClient::m_make_ioctl_conn(sg_make_conn_ioctl_t * co)
{
     m_command_id = MAKE_CONN;
     write4bytes(m_command_id);
     write_make_conn(co); 

     readyReadTimeout->start( delayTime, true);
     modalDialog->exec();

     if(socket->size() < sizeof(net_sg_path_spec_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   co->path_spec.u0.turn_path = 0xFFFFFFFF;
	    qWarning("m_make_ioctl_conn: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();
	  qWarning("m_make_ioctl_conn: socket->size() is %d", socket->size() );
	  if(socket->size() < sizeof(net_sg_path_spec_t))
	  {
	       m_command_id = -1;
	       qWarning("m_make_ioctl_conn: socket->size() < sizeof(net_sg_path_spec_t)");
	       if(socket->size() != 0)
		    m_flush();
	       return SG_ERROR;
	  }  	      
     }  	            
     read_make_conn(co);
     if(socket->size() < sizeof(int))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   co->path_spec.u0.turn_path = 0xFFFFFFFF;
	   qWarning("m_make_ioctl_conn: isConnectionState() == false " );
	   return SG_ERROR;
	}
	readyReadTimeout->start( delayTime, true);
	modalDialog->exec();
	if(socket->size() < sizeof(int))
	{
	   if ( isConnectionState() == false ) {
	      if(socket->size() != 0)
		 m_flush();
	      co->path_spec.u0.turn_path = 0xFFFFFFFF;
	      qWarning("m_make_ioctl_conn: isConnectionState() == false " );
	      return SG_ERROR;
	   }
	   readyReadTimeout->start( delayTime, true);
	   modalDialog->exec();
	   qWarning("m_make_ioctl_conn: socket->size() is %d", socket->size() );
	   if(socket->size() < sizeof(int))
	   {
	      m_command_id = -1;
	      qWarning("m_make_ioctl_conn: co->version < sizeof(int)");
	      if(socket->size() != 0)
		 m_flush();
	      return SG_ERROR;
	   }  	      
	}
     }  	
     read4bytes(&co->version);

     if(co->path_spec.conn_handle == 0xffffffff)
     {
	qWarning("m_make_ioctl_conn: remote make_ioctl_conn failed ");	
	return SG_ERROR;
     }  
     m_command_id = -1;
     return SG_SUCCESS;
}
void SvClient::read_make_conn(sg_make_conn_ioctl_t * co)
{
     net_sg_path_spec_t temp_co;
     memset(&temp_co, 0, sizeof(net_sg_path_spec_t));

     socket->readBlock((char * )&temp_co, sizeof(net_sg_path_spec_t));

     co->path_spec.flags       = ntohs(temp_co.flags);//U16
     co->path_spec.conn_handle = sg_ntohll(temp_co.conn_handle);/*64*/
     co->path_spec.size        = sg_htonll(temp_co.size);/*64*/
     co->path_spec.src.fid     = ntohl(temp_co.src.fid);
     co->path_spec.CoS         = temp_co.CoS;         //U8
     co->path_spec.src.flags   = temp_co.src.flags;   //U8
     co->path_spec.dst.flags   = ntohs(temp_co.dst.flags);   //U16
     co->path_spec.dst.channel = ntohs(temp_co.dst.channel); //U16

     co->path_spec.mcast_group = ntohs(temp_co.src.mcast_group);//U16
     co->path_spec.dst.fid     = ntohl(temp_co.dst.fid);
     co->path_spec.dst.trans_addr = sg_ntohll(temp_co.dst.trans_addr);/*64*/
}

void SvClient::write_drop_conn(sg_remove_conn_ioctl_t * co)
{
   net_sg_path_spec_t temp_co;
   memset(&temp_co, 0, sizeof(net_sg_path_spec_t));
   temp_co.flags   = htons(co->path_spec.flags);//U16
   temp_co.src.fid = htonl(co->path_spec.src.fid);
   temp_co.conn_handle = sg_htonll(co->path_spec.conn_handle);/*64*/

   socket->writeBlock((const char * )&temp_co, sizeof(net_sg_path_spec_t));
   co->version = htonl(co->version);
   socket->writeBlock((char * )&co->version, sizeof(int));
}
//-----------------------------------------------------------Client:-drop_ioctl_conn 
int SvClient::m_drop_ioctl_conn(sg_remove_conn_ioctl_t * co)
{
   m_command_id = REMOVE_CONN;
   write4bytes(m_command_id);
   write_drop_conn(co);

   readyReadTimeout->start( delayTime, true);
   modalDialog->exec();

   if(socket->size() < sizeof(net_sg_path_spec_t))
   {
      if ( isConnectionState() == false ) {
	 if(socket->size() != 0)
	    m_flush();
	 co->path_spec.u0.turn_path = 0xFFFFFFFF;
	 qWarning("m_drop_ioctl_conn: isConnectionState() == false " );
	 return SG_ERROR;
      }
      readyReadTimeout->start( delayTime, true);
      modalDialog->exec();
      qWarning("m_drop_ioctl_conn: m_drop_ioctl_conn socket->size() is %d", socket->size() );
      if(socket->size() < sizeof(net_sg_path_spec_t))
      {
	 m_command_id = -1;
	 qWarning("m_drop_ioctl_conn: socket->size() < sizeof(net_sg_path_spec_t)");
	 if(socket->size() != 0)
	    m_flush();
	 return SG_ERROR;
      }  	      
   }  	            
   read_drop_conn(co);
   if(socket->size() < sizeof(int))
   {
      if ( isConnectionState() == false ) {
	 if(socket->size() != 0)
	    m_flush();
	 co->path_spec.u0.turn_path = 0xFFFFFFFF;
	 qWarning("m_drop_ioctl_conn: isConnectionState() == false " );
	 return SG_ERROR;
      }
      readyReadTimeout->start( delayTime, true);
      modalDialog->exec();
      if(socket->size() < sizeof(int))
      {
	 if ( isConnectionState() == false ) {
	    if(socket->size() != 0)
	       m_flush();
	    co->path_spec.u0.turn_path = 0xFFFFFFFF;
	    qWarning("m_drop_ioctl_conn: isConnectionState() == false " );
	    return SG_ERROR;
	 }
	 readyReadTimeout->start( delayTime, true);
	 modalDialog->exec();
	 qWarning("m_drop_ioctl_conn: socket->size() is %d", socket->size() );
	 if(socket->size() < sizeof(int))
	 {
	    m_command_id = -1;
	    qWarning("m_drop_ioctl_conn: co->version < sizeof(int)");
	    if(socket->size() != 0)
	       m_flush();
	    return SG_ERROR;
	 }  	      
      }
   }  	
   read4bytes(&co->version);
   if(co->path_spec.conn_handle == 0xffffffff)
   {
      qWarning("m_drop_ioctl_conn: remote drop_ioctl_conn failed ");	
      return SG_ERROR;
   } 
   m_command_id = -1;
   return SG_SUCCESS;
}
void SvClient::read_drop_conn(sg_remove_conn_ioctl_t * co)
{
   net_sg_path_spec_t temp_co;
   memset(&temp_co, 0, sizeof(net_sg_path_spec_t));

   socket->readBlock((char * )&temp_co, sizeof(net_sg_path_spec_t));

   co->path_spec.flags = ntohs(temp_co.flags);//U16
   co->path_spec.src.fid = ntohl(temp_co.src.fid);
   co->path_spec.conn_handle = sg_ntohll(temp_co.conn_handle);/*64*/
}

void SvClient::write_path(sg_get_path_ioctl_t * path)
{
   net_sg_path_spec_t temp_path;
   memset(&temp_path, 0, sizeof(net_sg_path_spec_t));

   temp_path.flags   = htons(path->path_spec.flags);//U16
   temp_path.src.fid = htonl(path->path_spec.src.fid);
   temp_path.dst.fid = htonl(path->path_spec.dst.fid);

   path->version = htonl(path->version);

   socket->writeBlock((const char * )&temp_path, sizeof(net_sg_path_spec_t));
   socket->writeBlock((char * )&path->version, sizeof(int));
}
//---------------------------------------------------------SvClient::m_get_ioctl_path 
int SvClient::m_get_ioctl_path(sg_get_path_ioctl_t * path)
{
   m_flush();
   m_command_id = GET_PATH;

   write4bytes(m_command_id);
   write_path(path);

   readyReadTimeout->start( delayTime, true);
   modalDialog->exec();

   if(socket->size() < sizeof(net_sg_path_spec_t))
   {
      if ( isConnectionState() == false ) {
	 if(socket->size() != 0)
	    m_flush();
	 qWarning("m_get_ioctl_path: isConnectionState() == false " );
	 return SG_ERROR;
      }
      readyReadTimeout->start( delayTime, true);
      modalDialog->exec();

      qWarning("m_get_ioctl_path: socket->size() is %d", socket->size() );
      if(socket->size() < sizeof(net_sg_path_spec_t))
      {
	 m_command_id = -1;
	 qWarning("m_get_ioctl_path: socket->size() < sizeof(net_sg_path_spec_t)");
	 if(socket->size() != 0)
	    m_flush();
	 return SG_ERROR;
      }  	      
   }  	            
   read_path(path);
   if(socket->size() < sizeof(int))
   {
      if ( isConnectionState() == false ) {
	 if(socket->size() != 0)
	    m_flush();
	 qWarning("m_get_ioctl_path: isConnectionState() == false " );
	 return SG_ERROR;
      }
      readyReadTimeout->start( delayTime, true);
      modalDialog->exec();
      if(socket->size() < sizeof(int))
      {
	 if ( isConnectionState() == false ) {
	    if(socket->size() != 0)
	       m_flush();
	    qWarning("m_get_ioctl_path: isConnectionState() == false " );
	    return SG_ERROR;
	 }
	 readyReadTimeout->start( delayTime, true);
	 modalDialog->exec();
	 qWarning("m_get_ioctl_path: socket->size() is %d", socket->size() );
	 if(socket->size() < sizeof(int))
	 {
	    m_command_id = -1;
	    qWarning("m_get_ioctl_path: path->version < sizeof(int)");
	    if(socket->size() != 0)
	       m_flush();
	    return SG_ERROR;
	 }  	      
      }
   }  	
   read4bytes(&path->version);

   m_command_id = -1;
   if(path->path_spec.u0.turn_path == (U32)(-1))
   {
      qWarning("m_get_ioctl_path: remote get_path_ioctl failed ");
      return SG_ERROR;
   }  
   return SG_SUCCESS;
}
void SvClient::read_path(sg_remove_conn_ioctl_t * path)
{
   net_sg_path_spec_t temp_path;
   memset(&temp_path, 0, sizeof(net_sg_path_spec_t));

   socket->readBlock((char * )&temp_path, sizeof(net_sg_path_spec_t)); 
   path->path_spec.flags   = ntohs(temp_path.flags);//U16
   path->path_spec.src.fid = ntohl(temp_path.src.fid);
   path->path_spec.dst.fid = ntohl(temp_path.dst.fid);

   path->path_spec.u0.turn_path = ntohl(temp_path.u0.turn_path);
} 
void SvClient::write_paths(sf_get_path_list_ioctl_t * paths)
{
   S32 i, num_path_list_entries;
   paths->version = htonl(paths->version);
   socket->writeBlock((const char * )paths, sizeof(sf_get_path_list_ioctl_t));

   num_path_list_entries = htonl(*paths->num_path_list_entries);
   socket->writeBlock((const char * )&num_path_list_entries, sizeof(S32));

   for(i = 0; i < *paths->num_path_list_entries; i++)
      paths->path_list[i] = htonl(paths->path_list[i]);
   socket->writeBlock((const char * )paths->path_list, 
		      sizeof(sg_turn_path_t)*(*(paths->num_path_list_entries)));

   write_path_spec_src_dst_fid(paths->path_spec);
}
//---------------------------------------------------------SvClient::m_get_ioctl_paths 
int SvClient::m_get_ioctl_paths(sf_get_path_list_ioctl_t* paths)
{
   m_flush();
   m_command_id = GET_ALL_PATHS;

   write4bytes(m_command_id);
   write_paths( paths);

   *paths->num_path_list_entries = -1;
   paths->path_list[0] = (sg_turn_path_t)(-1);

   readyReadTimeout->start( delayTime, true);
   modalDialog->exec();

   if(socket->size() < sizeof(U32))
   {
      if ( isConnectionState() == false ) {
	 if(socket->size() != 0)
	    m_flush();
	 qWarning("m_get_ioctl_paths: isConnectionState() == false " );
	 return SG_ERROR;
      }
      readyReadTimeout->start( delayTime, true);
      modalDialog->exec();
	  
      if(socket->size() < sizeof(U32))
      {
	 m_command_id = -1;
	 qWarning("m_get_ioctl_paths:  socket->size() < sizeof(U32)");
	 if(socket->size() != 0)
	    m_flush();
	 return SG_ERROR;
      }  	      
   } 
   read4bytes((U32 *)paths->num_path_list_entries);
   if(*paths->num_path_list_entries == -1)
   {
      m_command_id = -1;
      qWarning("m_get_ioctl_paths: remote ioctl get_path_list_ioctl failed path_list_entries == -1");
      return SG_ERROR;
   }  
   else if(*paths->num_path_list_entries == 0)
   {
      m_command_id = -1;
      return SG_SUCCESS;
   } 
   if(socket->size() < sizeof(sg_turn_path_t)*(*(paths->num_path_list_entries)))
   {
      if ( isConnectionState() == false ) {
	 if(socket->size() != 0)
	    m_flush();
	 qWarning("m_get_ioctl_paths: isConnectionState() == false " );
	 return SG_ERROR;
      }
      readyReadTimeout->start( delayTime, true);
      modalDialog->exec();

      if(socket->size() < sizeof(sg_turn_path_t)*(*(paths->num_path_list_entries)))
      {
	 if ( isConnectionState() == false ) {
	    if(socket->size() != 0)
	       m_flush();
	    qWarning("m_get_ioctl_paths: isConnectionState() == false " );
	    return SG_ERROR;
	 }
	 readyReadTimeout->start( delayTime, true);
	 modalDialog->exec();
	  
	 if(socket->size() < sizeof(sg_turn_path_t)*(*(paths->num_path_list_entries)))
	 {
	    m_command_id = -1;
	    qWarning("m_get_ioctl_paths: socket->size() < sizeof(U32)");
	    if(socket->size() != 0)
	       m_flush();
	    return SG_ERROR;
	 }  	      
      } 
   }
   read_path_list(paths);
   m_command_id = -1;
   if(paths->path_list[0] == (U32)(-1))
   {
      qWarning("m_get_ioctl_paths: remote get_path_list_ioctl failed ");	
      return SG_ERROR;
   }  
   return SG_SUCCESS;
}  
void SvClient::read_path_list(sf_get_path_list_ioctl_t * paths)
{
   S32 i;
   socket->readBlock((char * )paths->path_list, 
		     sizeof(sg_turn_path_t)*(*(paths->num_path_list_entries)));
   for(i = 0; i < *paths->num_path_list_entries; i++)
      paths->path_list[i] = ntohl(paths->path_list[i]);
}

void SvClient::write_path_spec_src_dst_fid(sg_path_spec_t * path_spec)
{
   net_sg_path_spec_t temp_path;
   memset(&temp_path, 0, sizeof(net_sg_path_spec_t));

   temp_path.flags   = htons(path_spec->flags);//U16
   temp_path.src.fid = htonl(path_spec->src.fid);
   temp_path.dst.fid = htonl(path_spec->dst.fid);

   socket->writeBlock((const char * )&temp_path, sizeof(net_sg_path_spec_t));
}
//---------------------------------------------------------SvClient::m_get_ioctl_port_path 
int SvClient::m_get_ioctl_port_path(sf_get_port_path_ioctl_t * path)
{
   m_flush();
   m_command_id = GET_PORT_PATH;

   write4bytes(m_command_id);
   write4bytes(path->version);
   write_path_spec_src_dst_fid(path->path_spec);

   readyReadTimeout->start( delayTime, true);
   modalDialog->exec();

   if(socket->size() < sizeof(net_sf_get_port_path_ioctl_t))
   {
      if ( isConnectionState() == false ) {
	 if(socket->size() != 0)
	    m_flush();
	 qWarning("m_get_ioctl_port_path: isConnectionState() == false " );
	 return SG_ERROR;
      }
      readyReadTimeout->start( delayTime, true);
      modalDialog->exec();

      qWarning("m_get_ioctl_port_path socket->size() is %d", socket->size() );
      if(socket->size() < sizeof(net_sf_get_port_path_ioctl_t))
      {
	 m_command_id = -1;
	 qWarning("m_get_ioctl_port_path socket->size() < sizeof(net_sf_get_port_path_ioctl_t)");
	 if(socket->size() != 0)
	    m_flush();
	 return SG_ERROR;
      }  	      
   }  	            
   read_port_path(path);
   m_command_id = -1;
   if(path->num_entries == -1)
   {
      qWarning("m_get_ioctl_port_path remote get_port_path_ioctl failed ");
      return SG_ERROR;
   }  
   return SG_SUCCESS;
}
void SvClient::read_port_path(sf_get_port_path_ioctl_t * path)
{
   net_sf_get_port_path_ioctl_t temp_path;
   memset(&temp_path, 0, sizeof(net_sf_get_port_path_ioctl_t));

   socket->readBlock((char * )&temp_path, sizeof(net_sf_get_port_path_ioctl_t)); 
          
   path->version = ntohl(temp_path.version);
   path->num_entries = temp_path.num_entries; //S8
     
   for (int i = 0; i < temp_path.num_entries; i++) {
      path->port_path[i].input_port = ntohs(temp_path.port_path[i].input_port);
      path->port_path[i].exit_port  = ntohs(temp_path.port_path[i].exit_port);
      path->port_path[i].fid        = ntohl(temp_path.port_path[i].fid);
   }     
}
int SvClient::m_ioctl_mcast_group_num(sf_get_max_mcast_num_ioctl_t *mcast_group_num)
{
     m_command_id = MCAST_GROUP_NUM;

     write4bytes(m_command_id);
 
     if ( isSockConn == false || isConnectionState() == false ) {
	if(socket->size() != 0)
	   m_flush();
	mcast_group_num->version = 0xffffffff;
	qWarning("m_ioctl_mcast_group_num: isConnectionState() == false");
	return SG_ERROR;
     }
     readyReadTimeout->start( delayTime, true);
     modalDialog->exec();
     if(socket->size() < sizeof(sf_get_max_mcast_num_ioctl_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   mcast_group_num->version = 0xffffffff;
	   qWarning("m_ioctl_mcast_group_num: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();
	  if(socket->size() < sizeof(sf_get_max_mcast_num_ioctl_t))
	  {
	       m_command_id = -1;
	       qWarning("m_ioctl_mcast_group_num: socket->size() <"
			" sizeof(sf_get_max_mcast_num_ioctl_t)");
	       if(socket->size() != 0)
		    m_flush();
	       return SG_ERROR;
	  }  	      
     }  	            
     read4bytes(&mcast_group_num->version);
     read4bytes(&mcast_group_num->max_mcast_num);

     if(mcast_group_num->max_mcast_num == 0xffffffff)
     {
	  qWarning("m_ioctl_mcast_group_num: remote ioctl_mcast_group_num failed ");	
	  return SG_ERROR;
     }  
     m_command_id = -1;
     return SG_SUCCESS;
}
void SvClient::write_mcast_group(sf_get_nxt_mcast_group_ioctl_t *mcast_group)
{
     net_sf_get_nxt_mcast_group_ioctl_input_t temp_mcast;
     memset(&temp_mcast, 0, sizeof(net_sf_get_nxt_mcast_group_ioctl_input_t));

     temp_mcast.version              = htonl(mcast_group->version);
     temp_mcast.flags                = htonl(mcast_group->mcast_spec.flags); 
     temp_mcast.prev_mcast_group_num = htonl(mcast_group->prev_mcast_group_num);
     if(DEBUG_PRINT)
     fprintf( stderr, "write_mcast_group: write MCAST_GROUP_MEMBER: previous_group_num %d\n", 
	      mcast_group->prev_mcast_group_num);
     socket->writeBlock((const char * )&temp_mcast, 
			sizeof(net_sf_get_nxt_mcast_group_ioctl_input_t));
}
int SvClient::m_get_ioctl_mcast_group(sf_get_nxt_mcast_group_ioctl_t *mcast_group)
{
     m_command_id = MCAST_GROUP;

     write4bytes(m_command_id);
     write_mcast_group(mcast_group); 

     if ( isSockConn == false || isConnectionState() == false ) {
	if(socket->size() != 0)
	   m_flush();
	mcast_group->mcast_spec.bandwidth = 0xFFFF;
	qWarning("m_get_ioctl_mcast_group: isConnectionState() == false" );
	return SG_ERROR;
     }
     readyReadTimeout->start( delayTime, true);
     modalDialog->exec();
     if(socket->size() < sizeof(net_sf_get_nxt_mcast_group_ioctl_output_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   mcast_group->mcast_spec.bandwidth = 0xFFFF;
	   qWarning("m_get_ioctl_mcast_group: isConnectionState() == false" );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();
	  if(socket->size() < sizeof(net_sf_get_nxt_mcast_group_ioctl_output_t))
	  {
	       m_command_id = -1;
	       qWarning("m_ioctl_mcast_group: socket->size() < sizeof"
			"(net_sf_get_nxt_mcast_group_ioctl_output_t)");
	       if(socket->size() != 0)
		    m_flush();
	       return SG_ERROR;
	  }  	      
     }  	            
     read_mcast_group(mcast_group);
     if(mcast_group->mcast_spec.mcast_group_num == 0xfffffff0)
     {
	  qWarning("m_get_ioctl_mcast_group: remote ioctl_mcast_group failed ");	
	  return SG_ERROR;
     }  
     m_command_id = -1;
     return SG_SUCCESS;
}
void SvClient::read_mcast_group(sf_get_nxt_mcast_group_ioctl_t *mcast_group)
{
     net_sf_get_nxt_mcast_group_ioctl_output_t temp_mcast;
     memset(&temp_mcast, 0, sizeof(net_sf_get_nxt_mcast_group_ioctl_output_t));

     socket->readBlock((char * )&temp_mcast, 
		       sizeof(net_sf_get_nxt_mcast_group_ioctl_output_t));

     mcast_group->mcast_spec.mcast_group_num = ntohl(temp_mcast.mcast_group_num);
     mcast_group->mcast_spec.src_fid         = ntohl(temp_mcast.src_fid);
     mcast_group->group_state_stamp          = ntohl(temp_mcast.group_state_stamp);
     mcast_group->mcast_spec.member_count    = ntohl(temp_mcast.member_count);  
     mcast_group->mcast_spec.size            = sg_ntohll(temp_mcast.size);    /*64*/
     mcast_group->mcast_spec.mcast_handle    = sg_ntohll(temp_mcast.mcast_handle);
     mcast_group->mcast_spec.dest_channel    = ntohs(temp_mcast.dest_channel); 
     mcast_group->mcast_spec.bandwidth       = ntohs(temp_mcast.bandwidth);  
     mcast_group->version                    = ntohl(temp_mcast.version);    
     if(DEBUG_PRINT)
     fprintf( stderr, "read_mcast_group: srcFID %08X mcast_group_num %d\n", 
	      mcast_group->mcast_spec.src_fid, mcast_group->mcast_spec.mcast_group_num);
}

void SvClient::write_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t *mcast_group_member)
{
     net_sf_get_nxt_mcast_group_ioctl_member_input_t temp_mcast;
     memset(&temp_mcast, 0, sizeof(net_sf_get_nxt_mcast_group_ioctl_member_input_t));

     temp_mcast.version         = htonl(mcast_group_member->version);
     temp_mcast.flags           = htonl(mcast_group_member->mcast_spec.flags);       
     temp_mcast.mcast_group_num = htonl(mcast_group_member->mcast_spec.mcast_group_num);
     temp_mcast.prev_member_fid = htonl(mcast_group_member->prev_member_fid);   
     if(DEBUG_PRINT)
     fprintf( stderr, "write_mcast_group_member: previousMemberFID %08X mcast_group_num %d\n", 
	      mcast_group_member->prev_member_fid, mcast_group_member->mcast_spec.mcast_group_num);

     socket->writeBlock((const char * )&temp_mcast, 
			sizeof(net_sf_get_nxt_mcast_group_ioctl_member_input_t));
}
int SvClient::m_get_ioctl_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t *mcast_group_member)
{
     m_command_id = MCAST_GROUP_MEMBER;

     write4bytes(m_command_id);
     write_mcast_group_member(mcast_group_member); 

     if ( isSockConn == false || isConnectionState() == false ) {
	if(socket->size() != 0)
	   m_flush();
	mcast_group_member->mcast_spec.bandwidth = 0xFFFF;
	qWarning("m_get_ioctl_mcast_group_member: isConnectionState() == false" );
	return SG_ERROR;
     }
     readyReadTimeout->start( delayTime, true);
     modalDialog->exec();
     if(socket->size() < sizeof(net_sf_get_nxt_mcast_group_member_ioctl_output_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   mcast_group_member->mcast_spec.bandwidth = 0xFFFF;
	   qWarning("m_get_ioctl_mcast_group_member: isConnectionState() == false" );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();
	  if(socket->size() < sizeof(net_sf_get_nxt_mcast_group_member_ioctl_output_t))
	  {
	       m_command_id = -1;
	       qWarning("m_ioctl_mcast_group_member: socket->size() < sizeof"
			"(net_sf_get_nxt_mcast_group_member_ioctl_output_t)");
	       if(socket->size() != 0)
		    m_flush();
	       return SG_ERROR;
	  }  	      
     }  	            
     read_mcast_group_member(mcast_group_member);
     if(mcast_group_member->mcast_spec.mcast_group_num == 0xfffffff0)
     {
	  qWarning("m_get_ioctl_mcast_group_member: remote ioctl_mcast_group_member failed");	
	  return SG_ERROR;
     }  
     m_command_id = -1;
     return SG_SUCCESS;
}
void SvClient::read_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t *mcast_group_member)
{
     net_sf_get_nxt_mcast_group_member_ioctl_output_t temp_mcast;
     memset(&temp_mcast, 0, sizeof(net_sf_get_nxt_mcast_group_member_ioctl_output_t));

     socket->readBlock((char * )&temp_mcast, 
		       sizeof(net_sf_get_nxt_mcast_group_member_ioctl_output_t));

     mcast_group_member->mcast_spec.mcast_group_num = ntohl(temp_mcast.mcast_group_num);
     mcast_group_member->member_state_stamp         = ntohl(temp_mcast.member_state_stamp);   
     mcast_group_member->mcast_spec.flags           = ntohl(temp_mcast.flags);       
     mcast_group_member->mcast_spec.src_fid         = ntohl(temp_mcast.src_fid);
     mcast_group_member->mcast_spec.dest_channel    = ntohs(temp_mcast.dest_channel);       
     mcast_group_member->mcast_spec.bandwidth       = ntohs(temp_mcast.bandwidth);       
     mcast_group_member->version                    = ntohl(temp_mcast.version);  

     mcast_group_member->mcast_spec.members[0].trans_addr   = sg_ntohll(temp_mcast.trans_addr);
     mcast_group_member->mcast_spec.members[0].fid          = ntohl(temp_mcast.fid);
     mcast_group_member->mcast_spec.members[0].status       = ntohs(temp_mcast.status);   
     mcast_group_member->mcast_spec.members[0].flags        = ntohs(temp_mcast.dstflags);
     mcast_group_member->mcast_spec.members[0].path_prot[0] = ntohl(temp_mcast.path_prot[0]);
     mcast_group_member->mcast_spec.members[0].path_prot[1] = ntohl(temp_mcast.path_prot[1]);
     if(DEBUG_PRINT)
     fprintf( stderr, "read_mcast_group_member: dstFID %08X mcast_group_num %d\n", 
   mcast_group_member->mcast_spec.members[0].fid, mcast_group_member->mcast_spec.mcast_group_num);
}

void SvClient::write_make_mcast(sg_make_mcast_ioctl_t *mcast)
{
     U32 i;
     net_sg_mcast_spec_t temp_mcast;
     net_sg_mcast_dest_t temp_mcast_dest;
     memset(&temp_mcast, 0, sizeof(net_sg_mcast_spec_t));

     mcast->version             = htonl(mcast->version);
     temp_mcast.src_fid         = htonl(mcast->mcast_spec.src_fid);
     temp_mcast.mcast_group_num = htonl(mcast->mcast_spec.mcast_group_num);       
     temp_mcast.member_count    = htonl(mcast->mcast_spec.member_count);       
     temp_mcast.bandwidth       = htons(mcast->mcast_spec.bandwidth);       
     temp_mcast.dest_channel    = htons(mcast->mcast_spec.dest_channel);       
     temp_mcast.flags           = htonl(mcast->mcast_spec.flags);       
     temp_mcast.size            = sg_htonll(mcast->mcast_spec.size);    /*64*/

     socket->writeBlock((const char * )&temp_mcast, sizeof(net_sg_mcast_spec_t));
     socket->writeBlock((char * )&mcast->version, sizeof(int));

     for (i = 0; i < mcast->mcast_spec.member_count; i++) {
	memset(&temp_mcast_dest, 0, sizeof(net_sg_mcast_dest_t));

	temp_mcast_dest.trans_addr   = sg_htonll(mcast->mcast_spec.members[i].trans_addr);
	temp_mcast_dest.fid          = htonl(mcast->mcast_spec.members[i].fid);
	temp_mcast_dest.flags        = htons(mcast->mcast_spec.members[i].flags);
	temp_mcast_dest.path_prot[0] = htonl(mcast->mcast_spec.members[i].path_prot[0]);
	temp_mcast_dest.path_prot[1] = htonl(mcast->mcast_spec.members[i].path_prot[1]);
	temp_mcast_dest.status       = htonl(mcast->mcast_spec.members[i].status);
	temp_mcast_dest.turn_path    = htonl(mcast->mcast_spec.members[i].turn_path);

	socket->writeBlock((const char * )&temp_mcast_dest, sizeof(net_sg_mcast_dest_t));
     }	 
}
int SvClient::m_make_ioctl_mcast(sg_make_mcast_ioctl_t *mcast)
{
     m_command_id = MAKE_MCAST;

     write4bytes(m_command_id);
     write_make_mcast(mcast); 
 
     if ( isSockConn == false || isConnectionState() == false ) {
	if(socket->size() != 0)
	   m_flush();
	mcast->mcast_spec.bandwidth = 0xFFFF;
	qWarning("m_make_ioctl_mcast: isConnectionState() == false" );
	return SG_ERROR;
     }
     readyReadTimeout->start( delayTime, true);
     //qWarning("after write_make_mcast" );
     modalDialog->exec();
     //qWarning("after write_make_mcast modalDialog->exec()" );

     if(socket->size() < sizeof(net_sg_mcast_spec_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   mcast->mcast_spec.bandwidth = 0xFFFF;
	   qWarning("m_make_ioctl_mcast: isConnectionState() == false " );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  if(DEBUG_PRINT)
	       qWarning("m_make_ioctl_mcast: after write_make_mcast" );
	  modalDialog->exec();
	  if(DEBUG_PRINT)
	       qWarning("m_make_ioctl_mcast: after modalDialog->exec()" );
	  if(socket->size() < sizeof(net_sg_mcast_spec_t))
	  {
	       m_command_id = -1;
	       qWarning("m_make_ioctl_mcast: socket->size() < sizeof(net_sg_mcast_spec_t)");
	       if(socket->size() != 0)
		    m_flush();
	       return SG_ERROR;
	  }  	      
     }  	            
     read_make_mcast(mcast);
     if(socket->size() < sizeof(int))     
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   mcast->mcast_spec.bandwidth = 0xFFFF;
	   qWarning("m_make_ioctl_mcast: isConnectionState() == false " );
	   return SG_ERROR;
	}
	readyReadTimeout->start( delayTime, true);
	modalDialog->exec();
	if(socket->size() < sizeof(int))
	{
	   m_command_id = -1;
	   qWarning("m_make_ioctl_mcast: version < sizeof(int)");
	   if(socket->size() != 0)
	      m_flush();
	   return SG_ERROR;
	}  	      
     }  	
     read4bytes(&mcast->version);
     if(mcast->mcast_spec.mcast_group_num == 0xffffffff)
     {
	  qWarning("m_make_ioctl_mcast: remote make_ioctl_mcast failed ");	
	  return SG_ERROR;
     }  
     m_command_id = -1;
     return SG_SUCCESS;
}
void SvClient::read_make_mcast(sg_make_mcast_ioctl_t *mcast)
{
     net_sg_mcast_spec_t temp_mcast;
     memset(&temp_mcast, 0, sizeof(net_sg_mcast_spec_t));

     socket->readBlock((char * )&temp_mcast, sizeof(net_sg_mcast_spec_t));

     mcast->mcast_spec.mcast_group_num = ntohl(temp_mcast.mcast_group_num);
     mcast->mcast_spec.dest_channel    = ntohs(temp_mcast.dest_channel);
     mcast->mcast_spec.mcast_handle    = sg_ntohll(temp_mcast.mcast_handle);
}
void SvClient::write_remove_mcast(sg_remove_mcast_ioctl_t *mcast)
{
     net_sg_mcast_spec_t temp_mcast;
     memset(&temp_mcast, 0, sizeof(net_sg_mcast_spec_t));

     mcast->version             = htonl(mcast->version);
     temp_mcast.flags           = htonl(mcast->mcast_spec.flags);       
     temp_mcast.src_fid         = htonl(mcast->mcast_spec.src_fid);       
     temp_mcast.mcast_group_num = htonl(mcast->mcast_spec.mcast_group_num );

     socket->writeBlock((const char * )&temp_mcast, sizeof(net_sg_mcast_spec_t));
     socket->writeBlock((char * )&mcast->version, sizeof(int));
}
int SvClient::m_remove_ioctl_mcast(sg_remove_mcast_ioctl_t *mcast)
{
     m_command_id = REMOVE_MCAST;

     write4bytes(m_command_id);
     write_remove_mcast(mcast);

	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   mcast->mcast_spec.bandwidth = 0xFFFF;
	   qWarning("m_remove_ioctl_mcast: isConnectionState() == false" );
	   return SG_ERROR;
	}
     readyReadTimeout->start( delayTime, true);
     modalDialog->exec();

     if(socket->size() < sizeof(net_sg_mcast_spec_t))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   mcast->mcast_spec.bandwidth = 0xFFFF;
	   qWarning("m_remove_ioctl_mcast: isConnectionState() == false" );
	   return SG_ERROR;
	}
	  readyReadTimeout->start( delayTime, true);
	  modalDialog->exec();
	  qWarning("m_remove_ioctl_mcast: size() is %d", socket->size() );
	  if(socket->size() < sizeof(net_sg_mcast_spec_t))
	  {
	       m_command_id = -1;
	       qWarning("m_remove_ioctl_mcast: socket->size() < sizeof(net_sg_mcast_spec_t)");
	       if(socket->size() != 0)
		    m_flush();
	       return SG_ERROR;
	  }  	      
     }  	            
     read_remove_mcast(mcast);
     if(socket->size() < sizeof(int))
     {
	if ( isConnectionState() == false ) {
	   if(socket->size() != 0)
	      m_flush();
	   mcast->mcast_spec.bandwidth = 0xFFFF;
	   qWarning("m_remove_ioctl_mcast: isConnectionState() == false" );
	   return SG_ERROR;
	}
	readyReadTimeout->start( delayTime, true);
	modalDialog->exec();
	if(socket->size() < sizeof(int))
	{
	   m_command_id = -1;
	   qWarning("m_remove_ioctl_mcast: version < sizeof(int)");
	   if(socket->size() != 0)
	      m_flush();
	   return SG_ERROR;
	}  	      
     }  	
     read4bytes(&mcast->version);
     if(mcast->mcast_spec.mcast_group_num == 0xffffffff)
     {
	  qWarning("m_remove_ioctl_mcast: remote ioctl remove_ioctl_mcast failed");
	  return SG_ERROR;
     }  
     m_command_id = -1;
     return SG_SUCCESS;
}
void SvClient::read_remove_mcast(sg_remove_mcast_ioctl_t *mcast)
{
     net_sg_mcast_spec_t temp_mcast;
     memset(&temp_mcast, 0, sizeof(net_sg_mcast_spec_t));

     socket->readBlock((char * )&temp_mcast, sizeof(net_sg_mcast_spec_t));

     mcast->mcast_spec.mcast_group_num = ntohl(temp_mcast.mcast_group_num);
     mcast->mcast_spec.dest_channel    = ntohs(temp_mcast.dest_channel);
}

//////////////////////////////////////////////////////////////////////////
//-------------------------------------------------------------------------SvIOCTL
#define ROM_DONE_MASK 0x80000000 // from svrom.h

U32  SvIOCTL::m_maxTC = 0;
int  sg_fd = -1;
bool sg_isDriverOpen = false;

#if (defined(Q_WS_WIN) || defined(_WIN32) || defined(_WS_WIN_))

#include <setupapi.h> 
#include <malloc.h>
#include <winioctl.h>
#include <initguid.h>

#include "guid.h"
#include "public.h"

void * sg_handle = 0;

//------------------------------------------------------------m_ioctl_loop_reg_read W

int SvIOCTL::m_ioctl_loop_reg_read(U32 start_busy_r_w, U32 * pvalue) 
{  
   BOOLEAN isOk;
   DWORD retSz;

   STARGEN_READ_WRITE_REGISTERS_INPUT Input;

   Input.Version    = reg->version;
   Input.NumRegs    = reg->num_regs;		
   Input.PerRegSize = reg->per_reg_size;
   Input.Offset     = reg->offset;
   Input.Fid        = reg->fid;
   do {
      isOk = DeviceIoControl(sg_handle, IOCTL_FABRIC_READ_REGISTERS, &Input, sizeof(Input), 
			     pvalue,Input.PerRegSize, &retSz, NULL ); 
      if( !isOk ) {	 
	 return SG_ERROR;
      }	 
   } while ((*pvalue & ROM_DONE_MASK) == start_busy_r_w);  
   return SG_SUCCESS;    
}
//----------------------------------------------------------------ioctl
int ioctl(int fd, int id_command, void * ioctl_arg)
{     
     BOOLEAN isOk = fd;

     switch ( id_command ) {
     case SF_IOCG_REG_VAL :   
     {
	  DWORD retSz; 
	  sg_reg_val_ioctl_t * reg = (sg_reg_val_ioctl_t * )ioctl_arg;
	  STARGEN_READ_WRITE_REGISTERS_INPUT Input;
	  memset(&Input, 0, sizeof(STARGEN_READ_WRITE_REGISTERS_INPUT));  
	 
	  Input.Version    = reg->version;
	  Input.Flags      = 0;
	  Input.NumRegs    = reg->num_regs;		
	  Input.PerRegSize = reg->per_reg_size;
	  Input.Offset     = reg->offset;
	  Input.Fid        = reg->fid;

	  isOk = DeviceIoControl(sg_handle, IOCTL_FABRIC_READ_REGISTERS, &Input, sizeof(Input), 
				 reg->buf, Input.NumRegs*Input.PerRegSize, &retSz, NULL ); 
	  if( !isOk ) {	 
	       return SG_ERROR;
	  }
	  break;
     }
     case SF_IOCS_REG_VAL :  
     {
	  DWORD retSz; 
	  sg_reg_val_ioctl_t * reg = (sg_reg_val_ioctl_t * )ioctl_arg;	
	  STARGEN_READ_WRITE_REGISTERS_INPUT * pInput;                /*void *_alloca( size_t size );*/
	  int size = reg->num_regs*reg->per_reg_size - sizeof(UCHAR); /*using last UCHAR */
	                                                              /*in STARGEN_READ_WRITE_REGISTERS_INPUT*/
	  pInput = (STARGEN_READ_WRITE_REGISTERS_INPUT *) _alloca  /*Allocate Contiguous chunk of data on the stack*/  
	       ( sizeof(STARGEN_READ_WRITE_REGISTERS_INPUT) + size);
	  memset(pInput, 0, sizeof(STARGEN_READ_WRITE_REGISTERS_INPUT) + size);  
	   
	  pInput->Version    = reg->version;
	  pInput->Flags      = 0;
	  pInput->NumRegs    = reg->num_regs;		
	  pInput->PerRegSize = reg->per_reg_size;
	  pInput->Offset     = reg->offset;
	  pInput->Fid        = reg->fid;

	  memcpy( pInput->Data, reg->buf, reg->num_regs*reg->per_reg_size ); 
	 
	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_WRITE_REGISTERS, pInput, 
				  sizeof(STARGEN_READ_WRITE_REGISTERS_INPUT) + size, 
				  reg->buf, size, &retSz, NULL ); 
	  if( !isOk ) {	  
	       return SG_ERROR;
	  }
	  break;
     }
     case SF_IOCG_NXT_NODE :     
     {
	  DWORD retSz; 
	  int index;
	  sg_get_nxt_node_ioctl_t * node = (sg_get_nxt_node_ioctl_t * )ioctl_arg;

	  STARGEN_GET_NEXT_NODE_INPUT Input;
	  STARGEN_GET_NEXT_NODE_OUTPUT NextNode;
	  memset(&Input, 0, sizeof(STARGEN_GET_NEXT_NODE_INPUT));  
	  memset(&NextNode, 0, sizeof(STARGEN_GET_NEXT_NODE_OUTPUT));

	  Input.Version     = node->version;
	  Input.Flags       = 0;
	  Input.PreviousFid = node->prev_fid;
	
	  if( isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_GET_NEXT_NODE, &Input, sizeof(Input), 
				      &NextNode, sizeof(NextNode), &retSz, NULL ) )
	  {   	
	       node->fid_type = NextNode.SwitchDevice;
	       node->graph_state = NextNode.GraphState;     
	       node->curr_fid = NextNode.CurrentFid;
	
	       for( index = 0; index < 9; index++ )
	       {		     		   
		    node->adj_fid_port[index] = NextNode.Adjacencies[index];
	       }
	  }
	  else if( GetLastError() == ERROR_NO_MORE_ITEMS )
	  {    /* end of list*/
	       node->curr_fid = -1;
	  }
	  else
	     return SG_ERROR;
	  break;
     }
     case SF_IOCG_DRVR_VERSION :     
     {	
	  DWORD retSz; 
	  DWORD drvr_version; 
	  sf_get_drvr_version_ioctl_t *driver_version = (sf_get_drvr_version_ioctl_t * )ioctl_arg;
		
	  isOk = DeviceIoControl(sg_handle, IOCTL_FABRIC_GET_DRIVER_VERSION, NULL, 0, &drvr_version, sizeof(ULONG), &retSz, NULL );

	  if( !isOk ) {
	       fprintf( stderr, "IOCTL_FABRIC_GET_DRIVER_VERSION failed, error code %d\n", GetLastError() );
	       return SG_ERROR;
	  }
	  driver_version->drvr_version = drvr_version;
	  break;
     }	
      case SF_IOCG_LFID :     
     {		  		  
	  DWORD retSz; 
	  DWORD localFid = 0;
	  sg_get_lfid_ioctl_t * lnode = (sg_get_lfid_ioctl_t * )ioctl_arg;
		
	  isOk = DeviceIoControl(sg_handle, IOCTL_FABRIC_GET_LOCAL_FID, NULL, 0, &localFid, sizeof(ULONG), &retSz, NULL );

	  if( !isOk ) {
	       fprintf( stderr, "IOCTL_FABRIC_GET_LOCAL_FID failed, error code %d\n", GetLastError() );
	       return SG_ERROR;
	  }
	  lnode->local_fid = localFid;
	  break;
     }	
     case SF_IOCG_NXT_CONN : /* GET_CONN */
     {	  
	  DWORD retSz; 
	  char dbgbuf[256];
	  sg_get_nxt_conn_ioctl_t * co = (sg_get_nxt_conn_ioctl_t * )ioctl_arg;
	  STARGEN_GET_NEXT_CONNECTION_INPUT Input;
	  
	  STARGEN_GET_NEXT_CONNECTION_OUTPUT NextConn;
	  memset(&Input, 0, sizeof(STARGEN_GET_NEXT_CONNECTION_INPUT));  
	  memset(&NextConn, 0, sizeof(STARGEN_GET_NEXT_CONNECTION_OUTPUT));
	  
	  Input.Version   = co->version;
	  Input.Flags     = co->path_spec.flags;
	  Input.SourceFid = co->src_fid;
	  Input.PreviousConnHandle = co->prev_conn;

	  OutputDebugString( dbgbuf );
	  
	  if( isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_GET_NEXT_CONNECTION, &Input, sizeof(Input),
				      &NextConn, sizeof(NextConn), &retSz, NULL ) )
	  {   /*  Print the next connection buffer */       	
	       co->path_spec.conn_handle = NextConn.ConnectionHandle;
	       co->conn_state            = NextConn.ConnState;
	       co->src_fid               = NextConn.SourceFid;
	       co->path_spec.dst.fid     = NextConn.DestinationFid;
	       co->path_spec.size        = NextConn.Size;
	       co->path_spec.CoS         = NextConn.CoS;
	       co->path_spec.gen_param[ARUBA_STE_AND_PTE_INDEX]= NextConn.SteIndex;
	       co->path_spec.gen_param[ARUBA_BAR_INDEX]= NextConn.BarIndex;
	       
	       co->path_spec.version     = 0;
	       co->path_spec.flags       = NextConn.PathFlags;
	       co->path_spec.num_paths   = NextConn.NumPaths;
	       co->path_spec.ms_bits     = NextConn.MsBits;
	       
	       co->path_spec.dst.channel = NextConn.DestinationChannel;
	       co->path_spec.src.channel = NextConn.SourceChannel;
	       co->path_spec.dst.flags   = NextConn.DestinationFlags;
	       co->path_spec.src.flags   = NextConn.SourceFlags;
	       
	       co->path_spec.u0.turn_path= NextConn.TurnPath;
	       co->path_spec.mcast_group = NextConn.McastGroup;	
	       
	       co->path_spec.src.pred_rd_amt  = NextConn.PredReadAmount;
	       co->path_spec.dst.path_prot[0] = NextConn.PathProtection[0];
	       co->path_spec.dst.path_prot[1] = NextConn.PathProtection[1];
	       co->path_spec.dst.trans_addr   = NextConn.DestinationTranslationAddress;
	       co->path_spec.src.trans_addr   = NextConn.SourceTranslationAddress;	

	       co->curr_conn = NextConn.ConnectionHandle;
	  }
	  else
	  {
	       if( GetLastError() == ERROR_NO_MORE_ITEMS ) 
		    co->curr_conn = (sg_conn_handle_t)(-1);
	       else
	       {
		    co->conn_state = (U32)(-1);
		    fprintf( stderr, "IOCTL_FABRIC_GET_NEXT_CONNECTION failed, error code %d\n", 
			     GetLastError() );	
		    return SG_ERROR;
	       }
	  }
	  break;
     }
     case SF_IOCS_MAKE_CONN :      
     { 
	  DWORD retSz; 
	  sg_make_conn_ioctl_t* co = (sg_make_conn_ioctl_t* )ioctl_arg;
	  char dbgbuf[256];   
   
	  STARGEN_MAKE_CONNECTION_INPUT Input;
	  STARGEN_MAKE_CONNECTION_OUTPUT Output;
	  memset(&Input, 0, sizeof(STARGEN_MAKE_CONNECTION_INPUT));
	  memset(&Output, 0, sizeof(STARGEN_MAKE_CONNECTION_OUTPUT));
    
	  Input.Version         = co->version;
	  Input.Flags           = co->path_spec.flags;
	  Input.Flags          |= (co->path_spec.src.flags << 8);
	  Input.Flags          |= (co->path_spec.dst.flags << 16);
	  Input.SourceBase      = (ULONGLONG)0;
	  Input.SourceSize      = 0;
	  Input.DestinationSize = 0;
	  Input.DestinationBase = co->path_spec.dst.trans_addr;
	  Input.SourceFID       = co->path_spec.src.fid;    
	  Input.Size            = co->path_spec.size;
	  Input.CoS             = co->path_spec.CoS;
	  Input.DestChannel     = co->path_spec.dst.channel;

	  if (co->path_spec.flags & SG_ALTERNATE_PATH) {
	       Input.Path = co->path_spec.u0.turn_path;
	       Input.AlternatePathConnHandle = co->path_spec.conn_handle;
	  }
	  if (co->path_spec.flags & SG_FIXED_PATH) {
	       Input.Path = co->path_spec.u0.turn_path;
	  }

	  if( Input.CoS == 3 )   
	  { 
	       Input.MulticastGroup = 0;
	  }
	  else
	       Input.DestinationFID = co->path_spec.dst.fid;
	  
	  OutputDebugString( dbgbuf );

	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_MAKE_CONNECTION, &Input, sizeof(Input), 
				  &Output, sizeof(Output), &retSz, NULL );
    
	  co->path_spec.conn_handle = Output.ConnHandle;
     
	  if( !isOk )/*&& GetLastError() != ERROR_NO_MORE_ITEMS )*/
	  {
	       co->path_spec.conn_handle = 0xffffffff;
	       fprintf( stderr, "IOCTL_FABRIC_MAKE_CONNECTION failed, error code %d\n", GetLastError() );
	       return SG_ERROR;
	  }
	  break;
     }  
     case SF_IOCD_REMOVE_CONN :    
     {        
	  DWORD retSz; 
	  sg_remove_conn_ioctl_t* co = (sg_remove_conn_ioctl_t* )ioctl_arg;
	  char dbgbuf[256];
   
	  STARGEN_REMOVE_CONNECTION_INPUT Input;
	  memset(&Input, 0, sizeof(STARGEN_REMOVE_CONNECTION_INPUT));  
	  Input.Version     = co->version;
	  Input.Flags       = co->path_spec.flags;
	  Input.SourceFID   = co->path_spec.src.fid;
	  Input.ConnAddress = co->path_spec.conn_handle;   

	  sprintf( dbgbuf, "SourceFid = %x\n", Input.SourceFID );
	  OutputDebugString( dbgbuf );
   
	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_REMOVE_CONNECTION, &Input, sizeof(Input), 
				  NULL, (U64)NULL, &retSz, NULL );
     
	  if( !isOk ) 
	  {
	       co->path_spec.conn_handle = 0xffffffff;
	       fprintf( stderr, "IOCTL_FABRIC_REMOVE_CONNECTION failed, error code %d\n", GetLastError() );
	       return SG_ERROR;
	  }
	  break;
     }	  
     case SF_IOCG_PATH :  
     {
	  DWORD retSz; 
	  sg_get_path_ioctl_t * path = (sg_get_path_ioctl_t* )ioctl_arg;
  
	  STARGEN_GET_PATH_INPUT Input;
	  STARGEN_GET_PATH_OUTPUT Output;    
	  memset(&Input, 0, sizeof(STARGEN_GET_PATH_INPUT));  
	  memset(&Output, 0, sizeof(STARGEN_GET_PATH_OUTPUT));  
    
	  Input.Version        = path->version;
	  Input.Flags          = path->path_spec.flags;
	  Input.SourceFid      = path->path_spec.src.fid;    
	  Input.DestinationFid = path->path_spec.dst.fid;

	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_GET_PATH, &Input, sizeof(Input), 
				  &Output, sizeof(Output), &retSz, NULL );
    
	  path->path_spec.u0.turn_path = Output.Path;
	  if( !isOk || path->path_spec.u0.turn_path == 0xffffffe0)
	  {
	       path->path_spec.u0.turn_path = (U32)(-1);
	       fprintf( stderr, "IOCTL_FABRIC_GET_PATH failed, error code %d\n", GetLastError() );
	       return SG_ERROR;
	  }		 
	  break;
     }
     case SF_IOCG_PATH_LIST :  
     {
	  DWORD retSz; 
	  sf_get_path_list_ioctl_t * paths = (sf_get_path_list_ioctl_t* )ioctl_arg;
   
	  STARGEN_GET_PATH_LIST_INPUT Input;
	  memset(&Input, 0, sizeof(STARGEN_GET_PATH_LIST_INPUT));  
	  retSz = sizeof(sg_turn_path_t);

	  Input.Version        = paths->version;
	  Input.Flags          = paths->path_spec->flags;
	  Input.SourceFid      = paths->path_spec->src.fid;    
	  Input.DestinationFid = paths->path_spec->dst.fid;

	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_GET_PATH_LIST, &Input, sizeof(Input), 
				  paths->path_list, *paths->num_path_list_entries*sizeof(sg_turn_path_t), 
				  &retSz, NULL );

	  *paths->num_path_list_entries = retSz/sizeof(sg_turn_path_t);

	  if( !isOk || paths->path_list[0] == 0xffffffe0 || paths->path_list[0] == 0xffffffff )
	  {
	       paths->path_list[0] = 0xffffffff;
	       fprintf( stderr, "IOCTL_FABRIC_GET_LIST_PATH failed, error code %d\n", GetLastError() );
	       return SG_ERROR;
	  }		 
	  break;
     }
     case SF_IOCG_PORT_PATH :  
     {
	  DWORD retSz; 
	  sf_get_port_path_ioctl_t * path = (sf_get_port_path_ioctl_t* )ioctl_arg;
	  int i = 0;
   
	  STARGEN_GET_PORT_PATH_INPUT  Input;
	  STARGEN_GET_PORT_PATH_OUTPUT Output;    
	  memset(&Input, 0, sizeof(STARGEN_GET_PORT_PATH_INPUT));  
	  memset(&Output, 0, sizeof(STARGEN_GET_PORT_PATH_OUTPUT));  
    
	  Input.Version   = path->version;
	  Input.Flags     = path->path_spec->flags;
	  Input.SourceFid = path->path_spec->src.fid;    
	  Input.DestinationFid = path->path_spec->dst.fid;

	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_GET_PORT_PATH, &Input, sizeof(Input), 
				  &Output, sizeof(Output), &retSz, NULL );
    
	  path->num_entries = (S8)Output.EntryCount;
	  if(path->num_entries > SG_MAX_PORT_PATH_LENGTH)
	  {
	       path->num_entries = SG_MAX_PORT_PATH_LENGTH;
               fprintf( stderr, 
			"IOCTL_FABRIC_GET_PORT_PATH: path->num_entries(%d) > SG_MAX_PORT_PATH_LENGTH\n",
			path->num_entries);
	  }
	  if( !isOk || path->num_entries == -1)
	  {
	       path->num_entries = -1;
	       fprintf( stderr, "IOCTL_FABRIC_GET_PORT_PATH failed, error code %d\n", GetLastError() );
	       return SG_ERROR;
	  }		
	  for (i=0; i<path->num_entries; i++) {
	       path->port_path[i].input_port = Output.PortPaths[i].EntryPort;
	       path->port_path[i].exit_port  = Output.PortPaths[i].ExitPort;
	       path->port_path[i].fid        = Output.PortPaths[i].Fid;
	  }     
	  break;
     } 
     case SF_IOCG_NXT_MCAST_GROUP :  
     {
	  DWORD retSz; 
	  sf_get_nxt_mcast_group_ioctl_t *mcast_group = (sf_get_nxt_mcast_group_ioctl_t *)ioctl_arg;
	  STARGEN_GET_NEXT_MULTICAST_GROUP_INPUT Input;
	  STARGEN_GET_NEXT_MULTICAST_GROUP_OUTPUT Output;
	  memset(&Input, 0, sizeof(STARGEN_GET_NEXT_MULTICAST_GROUP_INPUT));  
	  memset(&Output, 0, sizeof(STARGEN_GET_NEXT_MULTICAST_GROUP_OUTPUT));  
	  
	  Input.Version          = mcast_group->version;
	  Input.Flags            = mcast_group->mcast_spec.flags;
	  Input.PreviousGroupNum = mcast_group->prev_mcast_group_num;
	  if(DEBUG_PRINT)	
	       fprintf( stderr, "w2k MCAST_GROUP input: PreviousGroupNum %d \n", Input.PreviousGroupNum);
	  
	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_GET_NEXT_MULTICAST_GROUP, 
				  &Input,  sizeof(STARGEN_GET_NEXT_MULTICAST_GROUP_INPUT), 
				  &Output, sizeof(STARGEN_GET_NEXT_MULTICAST_GROUP_OUTPUT), 
				  &retSz, NULL ); 
	  if( !isOk ) {	  
	       fprintf(stderr, "IOCTL_FABRIC_GET_NEXT_MULTICAST_GROUP, error code %d\n",
			GetLastError());
	       return SG_ERROR;
	  }
	  if(DEBUG_PRINT)
	  {
	  fprintf( stderr, "MCAST_GROUP output: MulticastGroup %d, ", Output.MulticastGroup);
	  fprintf( stderr, "SourceFID %08X, ", Output.SourceFID);
	  fprintf( stderr, "McastHandle %LX\n", Output.McastHandle);
	  }
	  mcast_group->mcast_spec.mcast_group_num = Output.MulticastGroup;
	  mcast_group->mcast_spec.src_fid         = Output.SourceFID;
	  mcast_group->group_state_stamp          = Output.McastGroupStateStamp;
	  mcast_group->mcast_spec.size            = Output.Size;
	  mcast_group->mcast_spec.member_count    = Output.MemberCount;
	  mcast_group->mcast_spec.mcast_handle    = Output.McastHandle;
	  mcast_group->mcast_spec.dest_channel    = Output.DestChannel;
	  break;
     }
     case SF_IOCG_NXT_MCAST_GROUP_MEMBER :  
     {
	  DWORD retSz; 
	  sf_get_nxt_mcast_group_ioctl_t *mcast_group = (sf_get_nxt_mcast_group_ioctl_t *)ioctl_arg;
	  STARGEN_GET_NEXT_MULTICAST_GROUP_MEMBER_INPUT Input;
	  STARGEN_GET_NEXT_MULTICAST_GROUP_MEMBER_OUTPUT Output;
	  memset(&Input, 0, sizeof(STARGEN_GET_NEXT_MULTICAST_GROUP_MEMBER_INPUT));  
	  memset(&Output, 0, sizeof(STARGEN_GET_NEXT_MULTICAST_GROUP_MEMBER_OUTPUT));  
	  
	  Input.Version           = mcast_group->version;
	  Input.Flags             = mcast_group->mcast_spec.flags;	
	  Input.MulticastGroup    = mcast_group->mcast_spec.mcast_group_num;
	  Input.PreviousMemberFID = mcast_group->prev_member_fid;
	  
	  if(DEBUG_PRINT)
	       fprintf( stderr, "w2k MCAST_GROUP_MEMBER input: previousMemberFID %08X Input.MulticastGroup %d\n",
			Input.PreviousMemberFID, Input.MulticastGroup );
	  
	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_GET_NEXT_MULTICAST_GROUP_MEMBER, 
				  &Input,  sizeof(STARGEN_GET_NEXT_MULTICAST_GROUP_MEMBER_INPUT), 
				  &Output, sizeof(STARGEN_GET_NEXT_MULTICAST_GROUP_MEMBER_OUTPUT),
				  &retSz, NULL ); 
	  if( !isOk ) {	  
	       fprintf(stderr, "IOCTL_FABRIC_GET_NEXT_MULTICAST_GROUP_MEMBER, error code %d\n",
			GetLastError() );
	       return SG_ERROR;
	  }
	  if(DEBUG_PRINT)
	  {
	  fprintf( stderr, "MCAST_GROUP_MEMBER output: dstFID %08X, ", Output.Destinations[0].FID);
	  fprintf( stderr, "path %08X, ", Output.Destinations[0].Path);
	  fprintf( stderr, "trans_addr %LX\n", Output.Destinations[0].Base);
	  }
	  mcast_group->mcast_spec.mcast_group_num         = Output.MulticastGroup;
	  mcast_group->mcast_spec.flags                   = Output.Flags;
	  mcast_group->member_state_stamp                 = Output.McastGroupMemberStateStamp;
	  mcast_group->mcast_spec.dest_channel            = Output.DestChannel;
	  mcast_group->mcast_spec.src_fid                 = Output.SourceFID;
	  mcast_group->mcast_spec.members[0].trans_addr   = Output.Destinations[0].Base;
	  mcast_group->mcast_spec.members[0].flags        = (U16)Output.Destinations[0].Flags;
	  mcast_group->mcast_spec.members[0].fid          = Output.Destinations[0].FID;
	  mcast_group->mcast_spec.members[0].path_prot[0] = Output.Destinations[0].PathProtection0;
	  mcast_group->mcast_spec.members[0].path_prot[1] = Output.Destinations[0].PathProtection1;
	  mcast_group->mcast_spec.members[0].turn_path    = Output.Destinations[0].Path;
	  break;
     }
      case SF_IOCS_MAKE_MCAST :  
     {
	  DWORD retSz; 
	  U32 i;
	  sg_make_mcast_ioctl_t * mcast = (sg_make_mcast_ioctl_t * )ioctl_arg;	
	  STARGEN_MAKE_MULTICAST_INPUT *pInput;
	  STARGEN_MAKE_MULTICAST_OUTPUT Output;
	  int size = sizeof(STARGEN_MULTICAST_DESTINATION)*(mcast->mcast_spec.member_count - 1);

	  pInput = (STARGEN_MAKE_MULTICAST_INPUT *) _alloca //Allocate Contiguous chunk of data on the stack  
	       ( sizeof(STARGEN_MAKE_MULTICAST_INPUT) + size );
	  memset(pInput, 0, sizeof(STARGEN_MAKE_MULTICAST_INPUT) + size);  
	   
	  pInput->Version          = mcast->version;
	  pInput->Flags            = mcast->mcast_spec.flags;
	  pInput->Size             = mcast->mcast_spec.size;
	  pInput->SourceFID        = mcast->mcast_spec.src_fid;
	  pInput->DestinationCount = mcast->mcast_spec.member_count;	
	  pInput->GroupNum         = mcast->mcast_spec.mcast_group_num;
	
	  if(DEBUG_PRINT)
	  {
	      fprintf( stderr, "w2k MAKE_MCAST input: srcFid %08x DestCount %d  mcast_group_num %d Flags %d \n",
		   pInput->SourceFID, pInput->DestinationCount, pInput->GroupNum, pInput->Flags);
	      fprintf( stderr, " Size %LX\n", pInput->Size);
	  }
	  for (i = 0; i < mcast->mcast_spec.member_count; i++) {
	       pInput->Destinations[i].Flags = mcast->mcast_spec.members[i].flags;
	       pInput->Destinations[i].FID   = mcast->mcast_spec.members[i].fid;
	       pInput->Destinations[i].Path  = mcast->mcast_spec.members[i].turn_path;
	       pInput->Destinations[i].Base  = mcast->mcast_spec.members[i].trans_addr;

	       pInput->Destinations[i].PathProtection0 = mcast->mcast_spec.members[i].path_prot[0];
	       pInput->Destinations[i].PathProtection1 = mcast->mcast_spec.members[i].path_prot[1];

	       if(DEBUG_PRINT)
	       {
	       fprintf( stderr, "w2k MAKE_MCAST output: FID %08X, Path %08X", 
			pInput->Destinations[i].FID, pInput->Destinations[i].Path);
	       fprintf( stderr, " Base %LX\n", pInput->Destinations[i].Base);
	       }
	  }	 
	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_MAKE_MULTICAST, pInput, 
				  sizeof(STARGEN_MAKE_MULTICAST_INPUT) + size, 
				  &Output, sizeof(Output), &retSz, NULL ); 
	  if( !isOk ) {	  
	       fprintf( stderr, "IOCTL_FABRIC_MAKE_MULTICAST, error code %d\n", GetLastError() );
	       return SG_ERROR;
	  }
	  if(DEBUG_PRINT)
	  {
	  fprintf( stderr, "Output.MulticastGroup %d, ", Output.MulticastGroup);
	  fprintf( stderr, "DestChannel %d, ", Output.DestChannel);
	  fprintf( stderr, "McastHandle %LX\n", Output.McastHandle);
	  }
	  mcast->mcast_spec.mcast_group_num = Output.MulticastGroup;
	  mcast->mcast_spec.dest_channel    = Output.DestChannel;
	  mcast->mcast_spec.mcast_handle    = Output.McastHandle;
	  break;
     }
     case SF_IOCD_REMOVE_MCAST :  
     {
	  DWORD retSz; 
	  sg_remove_mcast_ioctl_t * mcast = (sg_remove_mcast_ioctl_t * )ioctl_arg;	
	  STARGEN_REMOVE_MULTICAST_INPUT Input;
	  memset(&Input, 0, sizeof(STARGEN_REMOVE_MULTICAST_INPUT));  
	   
	  Input.Version        = mcast->version;
	  Input.Flags          = mcast->mcast_spec.flags;
	  Input.SourceFID      = mcast->mcast_spec.src_fid;
	  Input.MulticastGroup = mcast->mcast_spec.mcast_group_num;		

	  if(DEBUG_PRINT)
	  fprintf( stderr, "w2k REMOVE_MCAST input: Version %d src_fid %08X mcast_group_num %d\n",
		   Input.Version, Input.SourceFID, Input.MulticastGroup);

	  isOk = DeviceIoControl( sg_handle, IOCTL_FABRIC_REMOVE_MULTICAST, &Input, 
				  sizeof(STARGEN_REMOVE_MULTICAST_INPUT), 
				  NULL, (U64)NULL, &retSz, NULL );
     
	  if( !isOk ) {	  
	       fprintf(stderr, "IOCTL_FABRIC_REMOVE_MULTICAST, error code %d\n",
		       GetLastError());
	       return SG_ERROR;
	  }
	  break;
     }
    default:
     {    
	  fprintf( stderr, "win2k id for ioctl failed id %08X\n", id_command);
	  return SG_ERROR;		
     }     	
     }
     return SG_SUCCESS;
}
//  Function: 
//      OpenStargenDevice 
//  Synopsis: 
//      Initializes the connection to the hot swap driver, obtains the 
//      file handle to use in subsequent calls 
//  Arguments: 
//      pHandle - where the handle will be placed 
//  Return value: 
//      Win32 Error code 
// 
//--------------------------------------------------------------------OpenStargenDevice W

#ifndef CLIENT_ONLY
DWORD OpenStargenDevice( HANDLE *pHandle, int finstance ) 
{ 
   struct SP_DEVICE_INTERFACE_DETAIL_DATA_BUFFER { 
      SP_DEVICE_INTERFACE_DETAIL_DATA m_Data; 
      TCHAR m_Buffer[ MAX_PATH ]; 
   } devIntfDetailData; 
 
   SP_DEVICE_INTERFACE_DATA devIntfData = { sizeof(SP_DEVICE_INTERFACE_DATA) }; 
   HDEVINFO devInfo; 
   BOOL ret; 
   DWORD outSize; 
   HANDLE hf; 
     
   devInfo = SetupDiGetClassDevs( (GUID *)&GUID_STARGEN_BUS_ENUMERATOR_INTERFACE_CLASS, 
				  NULL, NULL, DIGCF_DEVICEINTERFACE|DIGCF_PRESENT ); 
   if( devInfo == NULL ) 
   {   // SetupDiGetClassDevs Failed 
      return( GetLastError() ); 
   } 
   ret = SetupDiEnumDeviceInterfaces
      ( devInfo, NULL, (GUID *)&GUID_STARGEN_BUS_ENUMERATOR_INTERFACE_CLASS,
	finstance, &devIntfData ); 
   if( !ret ) 
   {   // SetupDiEnumDeviceInterfaces Failed 
      return( GetLastError() ); 
   } 
   //  Allocate the detail data buffer 
   devIntfDetailData.m_Data.cbSize = sizeof( SP_DEVICE_INTERFACE_DETAIL_DATA ); 
   ret = SetupDiGetDeviceInterfaceDetail( devInfo, &devIntfData, &devIntfDetailData.m_Data,  
					  sizeof(devIntfDetailData), &outSize, NULL ); 
   if( !ret ) 
   {   // SetupDiEnumDeviceInterfaces Failed 
      return( GetLastError() ); 
   } 
   //  Create the file 
   hf = CreateFile( devIntfDetailData.m_Data.DevicePath, GENERIC_READ, 0, NULL,  
		    OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL ); 
   *pHandle = hf; 
   return( hf == INVALID_HANDLE_VALUE ? GetLastError() : ERROR_SUCCESS ); 
} 
#endif
//-----------------------------------------open_stargen_device() W
int open_stargen_device()
{
     if(sg_fd == 0)
	  return SG_SUCCESS;
     static char dbgbuf[256];
     sg_handle = 0;
     sg_fd = -1;
#ifndef CLIENT_ONLY
     sg_fd = OpenStargenDevice( &sg_handle, sg_instance );
#endif
     if( sg_fd ) {
          sprintf( dbgbuf, "Failed to open Stargen control device, error code %d\n", sg_fd );
          OutputDebugString( dbgbuf );
          return SG_ERROR;
     }
     return SG_SUCCESS;
}
//---------------------------------------------------close_stargen_device W
void close_stargen_device()
{
   if(sg_fd == 0)
      CloseHandle( sg_handle );	
   sg_fd = -1;
}

#define SV_AGENT_OS SV_AGENT_WIN32

/////////////////////////////////////////////////////////////////////////////////////////
#else//--LINUX--use Q_WS_X11, _WS_X11_ for X11 and _WS_QWS_, Q_WS_QWS for Embedded platform Q_WS_MACX for Mac

#include <fcntl.h>
/* driver, applic-level h-file */
#include <linux/ioctl.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define SV_AGENT_OS SV_AGENT_LINUX

int open_stargen_device()
{     
     if (sg_fd > 0) 
	  return SG_SUCCESS;
     char sg_devname[80]; 
     sprintf(sg_devname, "%s%d", "/dev/starfabric", sg_instance );
     sg_fd = -1;
     sg_fd = open(sg_devname, O_RDWR, 0644);

     if (sg_fd <= 0) {
#if defined(DEBUG)
	qWarning("Failed to open %s, exiting program. sg_fd = %d\n",
		 sg_devname, sg_fd);
#endif
	  return SG_ERROR;
     }     
     return SG_SUCCESS;
}
void close_stargen_device()
{
   if(sg_fd > 0)
      close(sg_fd);
   sg_fd = -1;
}
//---------------------------------------------m_ioctl_loop_reg_read L
int SvIOCTL::m_ioctl_loop_reg_read(U32 start_busy_r_w, U32 * pvalue)
{          
   do {	    
      if (ioctl(sg_fd, SF_IOCG_REG_VAL, reg) != 0) {
	 SG_PRINT("ioctl_loop_reg_read failed \n");
	 return SG_ERROR;		
      }     	  
   } while ((*pvalue & ROM_DONE_MASK) == start_busy_r_w);  
   return SG_SUCCESS;    
}
#endif //#ifdef  _LINUX (defined(Linux))

int  starview_os = SV_AGENT_OS;

int sv_get_os()
{
     return SV_AGENT_OS;
}
bool isWinOS()
{
   if(starview_os == SV_AGENT_WIN32)
      return true;
   return false;
}

//---------------------------------------------------m_open()
int SvIOCTL::m_open()
{
     sg_driver_version = 0;
     sg_isDriverOpen = false;
     if(sg_isAgentOpen == true)
     {
	  if(client && client->m_open() == SG_ERROR)
	       return SG_ERROR;
     }
     else
     {
	  if(open_stargen_device() != SG_SUCCESS)
	       return SG_ERROR;
     }
     if(m_get_ioctl_driver_version() != SG_SUCCESS)
	return SG_ERROR;
     sg_isDriverOpen = true;
     return SG_SUCCESS;
}
void SvIOCTL::m_close()
{
   close_stargen_device();
   sg_isDriverOpen = false;
}
///////////////////////////////  SvIOCTL file  /////////-ioctls
int SvIOCTL::m_ioctl_reg_read(sg_reg_val_ioctl_t * reg)
{
     if(sg_isAgentOpen == true)
     {
	  if(client->m_ioctl_reg_read(reg) == SG_ERROR)	       	 
	       return SG_ERROR;
	  return SG_SUCCESS;     
     }
     int reg_status = ioctl(sg_fd, SF_IOCG_REG_VAL, reg);
     if (reg_status != 0) {
	  fprintf( stderr,"m_ioctl_reg_read failed status %08X\n",
		   reg_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS; 
} 
//-----------------------------------------------m_ioctl_reg_write() 
int SvIOCTL::m_ioctl_reg_write(sg_reg_val_ioctl_t * reg)
{      
     if(sg_isAgentOpen == true)
     {
	  if(client->m_ioctl_reg_write(reg) == SG_ERROR)
	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int reg_status = ioctl(sg_fd, SF_IOCS_REG_VAL, reg);
     if (reg_status != 0) {
	  fprintf( stderr,"m_ioctl_reg_write failed status %08X\n",
		   reg_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;    
}
int SvIOCTL::m_get_ioctl_driver_version()
{
     sf_get_drvr_version_ioctl_t driver_version;
     memset(&driver_version, 0, sizeof(sf_get_drvr_version_ioctl_t));  
     if(sg_isAgentOpen == true)
     {
	  if(client->m_get_ioctl_driver_version(&driver_version) == SG_ERROR)	       	 
	       return SG_ERROR;
     }	  
     else
     {
	  int driver_version_status = ioctl(sg_fd, SF_IOCG_DRVR_VERSION, &driver_version);
	  if (driver_version_status != 0) {
	       fprintf( stderr,"get_ioctl_driver_version not supported status %08X\n", 
			driver_version_status);
	       sg_driver_version = (U16)(-1);
	       return SG_ERROR;
	  }
     }
     sg_driver_version = driver_version.drvr_version;
     if(is_driver_version_supported() == SG_ERROR)
	return SG_ERROR;
     return SG_SUCCESS;
}
int SvIOCTL::is_driver_version_supported()
{
     sg_driver_version = sg_driver_version & 0xffffff;

     if((S8)sg_driver_version < (S8)DRIVER_VERSION_MAJOR)
	return SG_ERROR;
     else if((S8)sg_driver_version > (S8)DRIVER_VERSION_MAJOR)
	return SG_SUCCESS;

     if((S16)(sg_driver_version & 0xff00) < (S16)DRIVER_VERSION_MINOR)
	return SG_ERROR;
     else if((S16)(sg_driver_version & 0xff00) > (S16)DRIVER_VERSION_MINOR)
	return SG_SUCCESS;

     if((S32)(sg_driver_version & 0xff0000) < (S32)DRIVER_VERSION_SUBMINOR)
	return SG_ERROR;
     return SG_SUCCESS;
}

int SvIOCTL::m_get_ioctl_lnode(sg_get_lfid_ioctl_t * lnode)
{
     if(sg_isAgentOpen == true)
     {
	  if(client->m_get_ioctl_lnode(lnode) == SG_ERROR)	       	 
	       return SG_ERROR;
	  return SG_SUCCESS;     
     }	  
     int lnode_status = ioctl(sg_fd, SF_IOCG_LFID, lnode);
     if (lnode_status != 0) {
	  fprintf( stderr,"get_ioctl_lnode failed status %08X\n", lnode_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
//---------------------------------------------:m_get_ioctl_node
int SvIOCTL::m_get_ioctl_node(sg_get_nxt_node_ioctl_t * node)
{
     if(sg_isAgentOpen == true)
     {
	  if(client->m_get_ioctl_node(node) == SG_ERROR)	       	 
	       return SG_ERROR;
	  return SG_SUCCESS;     
     } 
     int node_status = ioctl(sg_fd, SF_IOCG_NXT_NODE, node);
     if (node_status != 0) {
	  fprintf( stderr,"get_ioctl_node failed status %08X\n", node_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
//---------------------------------------------------------SvIOCTL::m_get_ioctl_conn 
void SvIOCTL::m_get_ioctl_conn(U32 fid_src, U32 fid_dst, sg_conn_handle_t conn_handle)
{
   if(conn != 0)
   {
      delete conn;
      conn = 0;
   }
   U32 connCount = 0;
   conn = new Connections(); 
   CHECK_PTR( conn );
   conn->setAutoDelete(true);
   m_turn_path = (U32)(-1);

   if(sg_isAgentOpen == true)
   {
      if(client)
	 client->m_get_ioctl_conn(conn, connCount, m_turn_path, fid_src, fid_dst,
				  conn_handle);
      return;
   }    
   int conn_status;
   sg_get_nxt_conn_ioctl_t * c_ioctl_arg = new sg_get_nxt_conn_ioctl_t;
   memset(c_ioctl_arg, 0, sizeof(sg_get_nxt_conn_ioctl_t));

   /* first prev_conn must be set to -1 */
   c_ioctl_arg->prev_conn = (sg_conn_handle_t)-1;
   /* loop through all connections per node */
   c_ioctl_arg->src_fid = fid_src;
   c_ioctl_arg->curr_conn = (sg_conn_handle_t)0;

   while (c_ioctl_arg->curr_conn != (sg_conn_handle_t)-1) 
   {
	  conn_status = ioctl(sg_fd, SF_IOCG_NXT_CONN, c_ioctl_arg);
	  if(conn_status != 0) {
	       fprintf( stderr,"get_ioctl_conn nxt failed status %08X\n", conn_status);
	       delete c_ioctl_arg;
	       return;
	  }	  	  
	  /* if not last connection src'd by this fid... */
      if (c_ioctl_arg->curr_conn != (sg_conn_handle_t)-1) 
      {	       
	 conn->resize(++connCount);
	 conn->insert(connCount-1, c_ioctl_arg);
		       		
	 if(fid_dst == conn->at(connCount-1)->path_spec.dst.fid)
	    if(conn_handle == (sg_conn_handle_t)(-1))
	       m_turn_path = connCount-1;
	    else
	       if(conn_handle == conn->at(connCount-1)->curr_conn)
		  m_turn_path = connCount-1;

	 c_ioctl_arg = new sg_get_nxt_conn_ioctl_t;
	 memset(c_ioctl_arg, 0, sizeof(sg_get_nxt_conn_ioctl_t));
      }		
      if(connCount == 300)
      {
	 fprintf( stderr," connCount == 300 ???\n");	
	 return;
      }	
      if (connCount == 0)
      {
      // fprintf(stderr,"None connections - fid %s",(const char *)show_FID(c_ioctl_arg->src_fid));
      }
      else
      {
	 c_ioctl_arg->prev_conn = conn->at(connCount-1)->curr_conn;
	 c_ioctl_arg->src_fid = conn->at(connCount-1)->src_fid;
      }
   }     
   return;
}
//----------------------------------SvIOCTL::make_ioctl_conn 
int SvIOCTL::m_make_ioctl_conn(sg_make_conn_ioctl_t * co)
{
     if(sg_isAgentOpen == true)
     {
	  if(client->m_make_ioctl_conn(co) == SG_ERROR)
    	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int make_status = ioctl(sg_fd, SF_IOCS_MAKE_CONN, co);
     if (make_status != 0) {
	  fprintf( stderr,"make_ioctl_conn make_conn failed status %08X\n", make_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
//---------------------------------------IOdevice:drop_ioctl_conn 
int SvIOCTL::m_drop_ioctl_conn(sg_remove_conn_ioctl_t * co)
{
     if(sg_isAgentOpen == true)
     {
	  if(client->m_drop_ioctl_conn(co) == SG_ERROR)
	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int remove_status = ioctl(sg_fd, SF_IOCD_REMOVE_CONN, co);
     if (remove_status != 0) {
	  fprintf( stderr,"drop_ioctl_conn failed status %08X\n", remove_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
//-------------------------------------------------------SvIOCTL::m_get_ioctl_path 
int SvIOCTL::m_get_ioctl_path(sg_get_path_ioctl_t * path)
{
     if(sg_isAgentOpen == true)     
     {
	  if(client->m_get_ioctl_path(path) == SG_ERROR){
	       return SG_ERROR;
	  }      
     }
     else
     {
	  int path_status = ioctl(sg_fd, SF_IOCG_PATH, path);
	  if (path_status != 0) {
	       fprintf( stderr,"get_ioctl_path failed status %08X\n", path_status);
	       return SG_ERROR;
	  }
     }
     return SG_SUCCESS;
}
//------------------------------------SvIOCTL::m_get_ioctl_paths
int SvIOCTL::m_get_ioctl_paths(sf_get_path_list_ioctl_t* paths)
{
     if(sg_isAgentOpen == true)
     {
	  if(client->m_get_ioctl_paths( paths) == SG_ERROR)
	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int path_list_status = ioctl(sg_fd, SF_IOCG_PATH_LIST, paths);
     if (path_list_status != 0) {
	  fprintf( stderr,"get_ioctl_paths failed status %08X\n", path_list_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
//-------------------------------------SvIOCTL::m_get_ioctl_path 
int SvIOCTL::m_get_ioctl_port_path(sf_get_port_path_ioctl_t * path)
{
     if(sg_isAgentOpen == true)     
     {
	  if(client->m_get_ioctl_port_path(path) == SG_ERROR){
	       return SG_ERROR;
	  }      
     }
     else
     {
	  int port_path_status = ioctl(sg_fd, SF_IOCG_PORT_PATH, path);
	  if (port_path_status != 0) {
	       fprintf( stderr,"get_ioctl_port_path failed status %08X\n", port_path_status);
	       return SG_ERROR;
	  }
     }
     return SG_SUCCESS;
}
//--------------------------------------------------------------------------------ioctl_mcasts 
int SvIOCTL::m_ioctl_mcast_group_num(sf_get_max_mcast_num_ioctl_t *mcast_group_num)
{
     if(sg_isAgentOpen == true)
     {
	   if(client->m_ioctl_mcast_group_num(mcast_group_num) == SG_ERROR)
    	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int group_num_status = ioctl(sg_fd, SF_IOCG_MAX_MCAST_NUM, mcast_group_num);
     if (group_num_status != 0) {
	  fprintf( stderr,"ioctl_mcast_group_num  failed status %08X\n", group_num_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
int SvIOCTL::m_get_ioctl_mcast_group(sf_get_nxt_mcast_group_ioctl_t *mcast_group)
{
     if(sg_isAgentOpen == true)
     {
	   if(client->m_get_ioctl_mcast_group(mcast_group) == SG_ERROR)
    	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int group_status = ioctl(sg_fd, SF_IOCG_NXT_MCAST_GROUP, mcast_group);
     if (group_status != 0) {
	  fprintf( stderr,"ioctl_mcast_group failed status %08X\n",
		   group_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
int SvIOCTL::m_get_ioctl_mcast_group_member(sf_get_nxt_mcast_group_ioctl_t *mcast_group_member)
{
     if(sg_isAgentOpen == true)
     {
	   if(client->m_get_ioctl_mcast_group_member(mcast_group_member) == SG_ERROR)
    	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int group_member_status = ioctl(sg_fd, SF_IOCG_NXT_MCAST_GROUP_MEMBER, mcast_group_member);
     if (group_member_status != 0) {
	  fprintf( stderr,"ioctl_mcast_group_member failed status %08X\n",
		   group_member_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
int SvIOCTL::m_make_ioctl_mcast(sg_make_mcast_ioctl_t *mcast)
{
     if(sg_isAgentOpen == true)
     {
	   if(client->m_make_ioctl_mcast(mcast) == SG_ERROR)
    	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int make_status = ioctl(sg_fd, SF_IOCS_MAKE_MCAST, mcast);
     if (make_status != 0) {
	  fprintf( stderr,"ioctl make_mcast failed status %08X\n", make_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
int SvIOCTL::m_remove_ioctl_mcast(sg_remove_mcast_ioctl_t *mcast)
{
     if(sg_isAgentOpen == true)
     {
	   if(client->m_remove_ioctl_mcast(mcast) == SG_ERROR)
    	       return SG_ERROR;
	  return SG_SUCCESS;
     }
     int remove_status = ioctl(sg_fd, SF_IOCD_REMOVE_MCAST, mcast);
     if (remove_status != 0) {
	  fprintf( stderr,"ioctl remove_mcast failed status %08X\n", remove_status);
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}

//-----------------------------------------------end ioctls
//-------------------------------------------------------read_in_loop_reg
void SvIOCTL::read_in_loop_reg(int offset, U32 start_busy_r_w, U32 *pvalue, int per_reg_size)
{  
   reg->offset       = offset;         
   reg->per_reg_size = per_reg_size;      
   reg->buf          = pvalue; 

   if(sg_isAgentOpen == true)
   {
      do {	    
	 if(client && client->m_ioctl_reg_read(reg) == SG_ERROR)	  
	    return;
       	  
      } while ((*pvalue & ROM_DONE_MASK) == start_busy_r_w);  	 
   }
   else
   {
      if( m_ioctl_loop_reg_read(start_busy_r_w, pvalue) )    
	 qWarning("IOCTL_FABRIC_ioctl_loop_reg_read failed.");	  
   }
}
S32 SvIOCTL::elp_lst_pst_get_info(U32 offset, sg_spc_elp_t * elp_lst, sg_spc_elp_t * elp_pst)
{
   U32 current_id = (U32)(-1), count = 0;
   reg->num_regs = 1;
 
   while (offset != 0 && offset != 0xffffffff) {
	  
      m_read_reg(offset, &current_id, sizeof(U32));
      if( current_id == (U32)(-1))
	 break;
	  
      if (current_id == SG_SPC_ELPID_LST) {
	 reg->offset = offset;         
	 reg->buf    = elp_lst; 
	 reg->num_regs = sizeof(sg_spc_elp_t)/sizeof(U32);
             
	 if( m_ioctl_reg_read( reg ) )
	 {
	    qWarning("elp_lst_pst_get_info: IOCTL_FABRIC_read_one_reg failed."); 
	 }
	 reg->num_regs = 1; 
	 if(count++)
	    break;
      }
      if (current_id == SG_SPC_ELPID_PST) {
	 reg->offset = offset;         
	 reg->buf    = elp_pst; 
	 reg->num_regs = sizeof(sg_spc_elp_t)/sizeof(U32);
 	             
	 if( m_ioctl_reg_read( reg ) )
	 {
	    qWarning("elp_lst_pst_get_info: current_id == SG_SPC_ELPID_PST"
		     "\nIOCTL_FABRIC_read_one_reg failed.");     
	 }
	 reg->num_regs = 1; 
	 if(count++)
	    break;
      }
      if (offset != 0) {
	 m_read_reg(offset + SG_SPC_ELP_NEXT, &offset, sizeof(U32));
      }	  
   }
   return SG_SUCCESS;
}
S32 SvIOCTL::elp_get_info(sg_spc_elp_t * elp)
{
   U32 current_id = (U32)(-1);
   while (elp->next != 0 && elp->next != 0xffffffff) {

      m_read_reg(elp->next, &current_id, sizeof(U32));
	        
      if( current_id == (U32)(-1))
	 return SG_ERROR;
      elp->rev = (U32)(-1);
      if (current_id == elp->id) {
	 m_read_reg(elp->next + SG_SPC_ELP_REV, &elp->rev, sizeof(U32));
	 m_read_reg(elp->next + SG_SPC_ELP_OFFSET, &elp->offset, sizeof(U32));
	 if(elp->offset == 0xffffffff)
	    return SG_ERROR;

	 switch(elp->id) {
	 case SG_SPC_ELPID_DCT:
	 case SG_SPC_ELPID_LST:
	 case SG_SPC_ELPID_MCGT: 
	 case SG_SPC_ELPID_PST:
	 case SG_SPC_ELPID_PMT:
	 case SG_SPC_ELPID_ST: 
	 case SG_SPC_ELPID_PT:
	 case SG_SPC_ELPID_SCT:
	 case SG_SPC_ELPID_CSR:
	 case SG_SPC_ELPID_SP:
	    m_read_reg(elp->next + SG_SPC_ELP_NUM_ENTS, &elp->num_ents, sizeof(U32));
	    m_read_reg(elp->next + SG_SPC_ELP_ENT_SIZE, &elp->ent_size, sizeof(U32));
	    break;
	 case SG_SPC_ELPID_SEM:
	    m_read_reg(elp->next + SG_SPC_ELP_NUM_ENTS, &elp->num_ents, sizeof(U32));
	    elp->ent_size = 0x20;
	    break;
	 case SG_SPC_ELPID_REGPP:
	    m_read_reg(elp->next + SG_SPC_ELP_NUM_ENTS, &elp->num_ents, sizeof(U32));
	    elp->ent_size = sizeof(U32);
	    break;
	 case SG_SPC_ELPID_EV: 
	    elp->num_ents = 1;
	    elp->ent_size = 0;
	    break;
	 case SG_SPC_ELPID_SGF:
	    elp->num_ents = 1;
	    elp->ent_size = 0;
	    break;
	 case SG_SPC_ELPID_VPD:
	    elp->num_ents = 1;
	    elp->ent_size = 8;
	    break;
	 }
	 m_read_reg(elp->next + SG_SPC_ELP_NEXT, &elp->next, sizeof(U32));
	 break;
      }	  
      else
	   m_read_reg(elp->next + SG_SPC_ELP_NEXT, &elp->next, sizeof(U32));
   }
   return SG_SUCCESS;
}
//-------------------------------------------------------read_OneReg
int SvIOCTL::read_OneReg(sg_reg_val_ioctl_t * reg, int offset, U32 * pvalue, int per_reg_size)
{  
   reg->num_regs     = 1;  
   reg->offset       = offset;         
   reg->per_reg_size = per_reg_size;     
   reg->buf          = pvalue; 
	        	             
   if( m_ioctl_reg_read( reg ) )
   {
      qWarning("read_OneReg: IOCTL_FABRIC_REG_READ failed.");
      return SG_ERROR;
   }
   return SG_SUCCESS;
}
//-------------------------------------------------------m_read_reg
void SvIOCTL::m_read_reg(int offset, U32 * pvalue, int per_reg_size)
{  
   reg->offset       = offset;         
   reg->per_reg_size = per_reg_size;     
   reg->buf          = pvalue; 
	        	             
   if( m_ioctl_reg_read( reg ) )
   {
      qWarning("m_read_reg: IOCTL_FABRIC_read_one_reg failed.");	       
   }
}
void SvIOCTL::m_write_reg(int offset, U32 * pvalue, int per_reg_size)
{  
   reg->offset       = offset;         
   reg->per_reg_size = per_reg_size;     
   reg->buf          = pvalue; 
	        	             
   if( m_ioctl_reg_write( reg ) )
   {
      qWarning("m_write_reg: IOCTL_FABRIC_write_one_reg failed.");	       
   }
}
//-----------------------m_create_new_sg_node_reg_lfid_ioctl()
bool SvIOCTL::m_create_new_sg_node_reg_lfid_ioctl()	  
{     
   node  = new sg_get_nxt_node_ioctl_t;
   reg   = new sg_reg_val_ioctl_t;
   lnode = new sg_get_lfid_ioctl_t;
     
   if (node == 0 || reg == 0 || lnode == 0) {
      qWarning("Error: unable to node_reg_lfid_ioctl");
      return false;
   }	           
   memset(node, 0, sizeof(sg_get_nxt_node_ioctl_t));
   memset(reg, 0, sizeof(sg_reg_val_ioctl_t));
   memset(lnode, 0, sizeof(sg_get_lfid_ioctl_t));

   reg->buf = 0;

   /* first one needs prev_fid set to -1 */
   node->prev_fid =(U32)( -1);

   reg->offset = 0;
   reg->version = 0;
   return true;
}
//---------------------- m_delete_new_sg_node_reg_lfid_ioctl()
void SvIOCTL::m_delete_new_sg_node_reg_lfid_ioctl()
{
   if(node)
      delete node;
   if(reg)
      delete reg;
   if(lnode)
      delete lnode;
   node   = 0; 
   reg    = 0;
   lnode  = 0;
}	
//------------------------------m_create_new_sg_one_reg_ioctl(U32 fid)
void SvIOCTL::m_create_new_sg_one_reg_ioctl(U32 fid)
{
   reg = new sg_reg_val_ioctl_t;
   memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
   reg->version      = 0;
   reg->fid          = fid;                
   reg->num_regs     = 1;     
}
//------------------------------------:m_getConnNum()
int SvIOCTL::m_getConnNum()
{
   return (int)conn->count();
}
//--------------------------------------------calcRealShortestPath
int SvIOCTL::getShortestPath(U32 fid_src, U32 fid_dst, U32 *shortestPath)
{
   if(fid_src == fid_dst)
   {
      *shortestPath = 0;
      return SG_SUCCESS;
   }
   S32 status = SG_ERROR;    
   sg_get_path_ioctl_t * path = new sg_get_path_ioctl_t;
      
   memset(path, 0, sizeof(sg_get_path_ioctl_t));

   path->version           = 0;
   path->path_spec.flags   = 0;
   path->path_spec.src.fid = fid_src;
   path->path_spec.dst.fid = fid_dst;
   status = m_get_ioctl_path( path );

   if (status != SG_SUCCESS) {
      qWarning("Error: get_path_ioctl unsuccessful");
      *shortestPath = (U32)(-1);
      delete path;
      return SG_ERROR;
   }
   else
      *shortestPath = path->path_spec.u0.turn_path;

   delete path;
   if(*shortestPath == (U32)(-1) || *shortestPath == 0xffffffe0)
   {
      qWarning("No path exists.");
      return SG_ERROR;
   }
   return SG_SUCCESS;
}

//--------------------------------------------calcRealShortestPath
int SvIOCTL::calcRealShortestPath(U32 fid_src, U32 fid_dst)
{
   if(fid_src == fid_dst)
   {
      m_turn_path = 0;
      return SG_SUCCESS;
   }
   S32 status = SG_ERROR;    
   sg_get_path_ioctl_t * path = new sg_get_path_ioctl_t;
      
   memset(path, 0, sizeof(sg_get_path_ioctl_t));

   path->version           = 0;
   path->path_spec.flags   = 0;
   path->path_spec.src.fid = fid_src;
   path->path_spec.dst.fid = fid_dst;
   status = m_get_ioctl_path( path );

   if (status != SG_SUCCESS) {
      qWarning("Error: get_path_ioctl unsuccessful");
      m_turn_path = (U32)(-1);
      delete path;
      return SG_ERROR;
   }
   else
      m_turn_path = path->path_spec.u0.turn_path;

   delete path;
   if(m_turn_path == (U32)(-1) || m_turn_path == 0xffffffe0)
   {
      qWarning("No path exists.");
      return SG_ERROR;
   }
   return SG_SUCCESS;
}
//--------------------------------------------calcRealShortestPaths
int SvIOCTL::getShortestPaths(U32 fid_src, U32 fid_dst, U32 *path_list, int *path_list_entries)
{
   S32 status = SG_ERROR;
   *path_list_entries=100;

   if(path_list)
   {
      delete path_list;                   
      path_list = 0;
      m_turn_path = (U32)(-1);
   }
   path_list = new sg_turn_path_t[*path_list_entries];
   if (path_list == 0) {
      qWarning("Error: unable to allocate path_list");	   
      return SG_ERROR;
   }  
   SG_MEMSET(path_list, 0, sizeof(sg_turn_path_t)*(*path_list_entries));

   sf_get_path_list_ioctl_t * paths = new sf_get_path_list_ioctl_t;
               
   if (paths == 0) {
      qWarning("Error: unable to allocate sf_get_path_list_ioctl_t");
      delete path_list;
      path_list = 0;
      return SG_ERROR;
   }               
   SG_MEMSET(paths, 0, sizeof(sf_get_path_list_ioctl_t));

   paths->path_spec = new sg_path_spec_t;

   if (paths->path_spec == 0) {
      qWarning("ouch ! unable to allocate path_spec in sf_get_path_list_ioctl_t");
      delete path_list;
      delete paths;
      path_list = 0;
      paths = 0;
      return SG_ERROR;
   }
   SG_MEMSET(paths->path_spec, 0, sizeof(sg_path_spec_t));

   paths->version            = 0;
   paths->path_spec->flags   = 0;
   paths->path_spec->src.fid = fid_src;
   paths->path_spec->dst.fid = fid_dst;

   paths->path_list = path_list;

   paths->num_path_list_entries = path_list_entries;

   status = m_get_ioctl_paths( paths );

   if (status != SG_SUCCESS) {
      qWarning("Error: get_path_list_ioctl_t unsuccessful");
      *path_list_entries = (U32)(-1);
      delete paths->path_spec;
      delete path_list;
      path_list = 0;
      delete paths; 
      paths = 0;
      return SG_ERROR;
   }
   delete paths->path_spec;
   delete paths;
   paths = 0;
   return SG_SUCCESS;
}

//--------------------------------------------calcRealShortestPaths
int SvIOCTL::calcRealShortestPaths(U32 fid_src, U32 fid_dst)
{
   S32 status = SG_ERROR;
   m_path_list_entries=100;

   if(path_list)
   {
      delete path_list;                   
      path_list = 0;
      m_turn_path = (U32)(-1);
   }
   path_list = new sg_turn_path_t[m_path_list_entries];
   if (path_list == 0) {
      qWarning("Error: unable to allocate path_list");	   
      return SG_ERROR;
   }  
   SG_MEMSET(path_list, 0, sizeof(sg_turn_path_t)*m_path_list_entries);

   sf_get_path_list_ioctl_t * paths = new sf_get_path_list_ioctl_t;
               
   if (paths == 0) {
      qWarning("Error: unable to allocate sf_get_path_list_ioctl_t");
      delete path_list;
      path_list = 0;
      return SG_ERROR;
   }               
   SG_MEMSET(paths, 0, sizeof(sf_get_path_list_ioctl_t));

   paths->path_spec = new sg_path_spec_t;

   if (paths->path_spec == 0) {
      qWarning("ouch ! unable to allocate path_spec in sf_get_path_list_ioctl_t");
      delete path_list;
      delete paths;
      path_list = 0;
      paths = 0;
      return SG_ERROR;
   }
   SG_MEMSET(paths->path_spec, 0, sizeof(sg_path_spec_t));

   paths->version            = 0;
   paths->path_spec->flags   = 0;
   paths->path_spec->src.fid = fid_src;
   paths->path_spec->dst.fid = fid_dst;

   paths->path_list = path_list;

   paths->num_path_list_entries = &m_path_list_entries;

   status = m_get_ioctl_paths( paths );

   if (status != SG_SUCCESS) {
      qWarning("Error: get_path_list_ioctl_t unsuccessful");
      m_turn_path = (U32)(-1);
      delete paths->path_spec;
      delete path_list;
      path_list = 0;
      delete paths; 
      paths = 0;
      return SG_ERROR;
   }
   delete paths->path_spec;
   delete paths;
   paths = 0;
   return SG_SUCCESS;
}
//----------------------------------------------------------------print_conn
QTextStream & SvIOCTL::m_print_conn(QTextStream &s, U32 i, int verb_flag, int flag)
{
   QString src, dst;
   int w = 9, fid_w = 5 + SvIOCTL::m_maxTC;
   if(SvIOCTL::m_maxTC == 0)
      fid_w = 6;

   s.setf(flag, QTextStream::basefield);

   s << " hndl" << setw(w) << u64toString(conn->at(i)->path_spec.conn_handle) << ", "
     << "size" << setw(w) << u64toString(conn->at(i)->path_spec.size) << ", "	
     << "dstFid" << setw(fid_w)<<(const char *)show_FID(conn->at(i)->path_spec.dst.fid)<< ", "
     << "srcChn "<< setw(w - 7) << src.sprintf("0x%02X",conn->at(i)->path_spec.src.channel) << ", " 	   
     << "dstChn "<< setw(w - 7) <<  dst.sprintf("0x%02X", conn->at(i)->path_spec.dst.channel) << ", "       
     << "CoS " << setw(w - 8) << conn->at(i)->path_spec.CoS << ", "   
     << "path"<< setw(fid_w) <<(const char *)show_FID(conn->at(i)->path_spec.u0.turn_path & 0xffffffe0);
   if(verb_flag)
   {
      s << ", steIndx "<< setw(w) << conn->at(i)->path_spec.gen_param[ARUBA_STE_AND_PTE_INDEX] << ", " 
	<< "\nbarIndx "<< setw(w) << conn->at(i)->path_spec.gen_param[ARUBA_BAR_INDEX] << ", " 
	<< "numPath "<< setw(w - 2) << conn->at(i)->path_spec.num_paths << ", " 
	<< "src.flgs "<< setw(w - 2) << conn->at(i)->path_spec.src.flags << ", " 
	<< "dstFlgs "<< setw(w - 2) << conn->at(i)->path_spec.dst.flags << ",  " 	       
	<< "srcFid" << setw(fid_w)<<(const char *)show_FID(conn->at(i)->src_fid) << ", " 
	<< "msBits  "<< setw(w) << u64toString(conn->at(i)->path_spec.ms_bits) << ",  "  
	<< "pRdAmt "<< setw(w - 2) << conn->at(i)->path_spec.src.pred_rd_amt << ",\n  " 
	<< "pthP[0] "<< setw(w) << conn->at(i)->path_spec.dst.path_prot[0] << ", " 
	<< "pthP[1] "<< setw(w) << conn->at(i)->path_spec.dst.path_prot[1] << ", " 
	<< "mcGroup "<< setw(w - 2) << conn->at(i)->path_spec.mcast_group << ", " 
	<< "pathFlg "<< setw(w - 2) << conn->at(i)->path_spec.flags << ", "
	<< "dsTrAd"<< setw(w) << u64toString(conn->at(i)->path_spec.dst.trans_addr)<< ", "
	<< "srTrAd"<< setw(w) << u64toString(conn->at(i)->path_spec.src.trans_addr)<< ", "
	<< "st "<< setw(w - 7) << conn->at(i)->conn_state;
   }	       	      
   return s;
}

//--------------------------------------------leftU32(U64 u64)
U32 SvIOCTL::leftU32(U64 u64)
{
   U64 temp_u64 = u64;    
   return (U32)(temp_u64>>32);
}
//----------------------------------------u64toString(U64 u64)
QString SvIOCTL::u64toString(U64 u64)
{
   QString x;
   U64 temp_u64 = u64;
   temp_u64 = temp_u64 & 0xffffffff;
   if(leftU32(u64))
      return  x.sprintf( " 0x%X%08X", leftU32(u64), (U32)temp_u64 );
   else
      return  x.sprintf( " 0x%08X", (U32)temp_u64 );	  
}
//-----------------------------------------print_connQString show_FID(U32 _fid)
QString show_FID(U32 _fid)
{
   QString s = " ";
   if(_fid == U32(-1))
      return s;
   if(SG_GET_TC(_fid) == 0)
   {
      if(SG_GET_TURNS(_fid) == 07777777)
	 return s.sprintf( "%o/0/R", SG_GET_PFN(_fid));
      if(SG_GET_TURNS(_fid) == 06666666)
	 return s.sprintf( "%o/0/L", SG_GET_PFN(_fid));
      if(SG_GET_TURNS(_fid) == 0)
	 return s.sprintf( "%o/0/N", SG_GET_PFN(_fid));
      return s.sprintf("Invalid");
   }	             
   return s.sprintf("%o/%o/%s", 
		    SG_GET_PFN(_fid), SG_GET_TC(_fid), (const char *)s.sprintf
		    ("%07o", SG_GET_TURNS(_fid)).right(SG_GET_TC(_fid)));
} 
//---------------------------------------------------------------------

/*
 */



