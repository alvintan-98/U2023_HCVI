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
 * @(#)$RCSfile: initchips.cpp,v $ $Revision: 1.159.2.82.2.75 $ (StarGen) $Date: 2004/04/27 16:00:37 $
 */

#include <qinputdialog.h> 
#include <qobjectlist.h>
#include <ctype.h>
#include "view.h"

#define BRIDGE_ID 22

extern QString show_FID(U32 _fid);
extern int sv_get_os();
extern bool isWinOS();

extern U32  sg_driver_version;
extern U32  sg_starview_version;
extern bool sg_isDriverOpen;
extern bool sg_isAgentOpen;
extern int  starview_os;

//----------------------------------------------------ElpFolder::ElpFolder
ElpFolder::ElpFolder( ElpFolder *parent, const QString &name )
     : QObject( parent, name ), elpName( name )
{
     entryNum = 0;
}
ElpFolder::ElpFolder( ElpFolder *parent, const QString &name, U32 num )
     : QObject( parent, name ), entryNum ( num ), elpName( name )
{}
// -----------------------------------------ElpFolderListItem::ElpFolderListItem
ElpFolderListItem::ElpFolderListItem( QListView *parent, ElpFolder *f )
    : QListViewItem( parent )
{
    elpFolder = f;
    setText( 0, f->getElpName() );

    if ( elpFolder->children() )
	insertElpSubFolders( elpFolder->children() );
}

ElpFolderListItem::ElpFolderListItem( ElpFolderListItem *parent, ElpFolder *f )
    : QListViewItem( parent )
{
    elpFolder = f;

    setText( 0, f->getElpName() );

    if ( elpFolder->children() )
	insertElpSubFolders( elpFolder->children() );
}

void ElpFolderListItem::insertElpSubFolders( const QObjectList *lst )
{
    ElpFolder *f;
//    for ( f = ( ElpFolder* )( ( QObjectList* )lst )->first(); f; f = ( ElpFolder* )( ( QObjectList* )lst )->next() )
    for ( f = ( ElpFolder* )( ( QObjectList* )lst )->last(); f; f = ( ElpFolder* )( ( QObjectList* )lst )->prev() )
	(void)new ElpFolderListItem( this, f );
}
// -------------------------------------------SvElpListViews::SvElpListViews
SvElpListViews::SvElpListViews( QWidget *parent, const char *name )
    : QSplitter( Qt::Horizontal, parent, name )
{
     lstElp = new QList<ElpFolder>;
     lstElp->setAutoDelete( TRUE );

     elpListView = new QListView( this );
     elpListView->setSorting(-1);
     elpListView->header()->setClickEnabled( FALSE );
     elpListView->addColumn( "ELP" );
     elpListView->setRootIsDecorated( TRUE );

     elpsplitter = new QSplitter( Qt::Vertical, this);
     elpWin      = new SvTableWindow( elpsplitter, "SvDeviceinfo", WDestructiveClose );
}
void SvElpListViews::setupElpFoldersInBackOrder()
{

    elpListView->clear();
    for ( ElpFolder* f0 = lstElp->last(); f0; f0 = lstElp->prev() )
	(void)new ElpFolderListItem( elpListView, f0 );
}
void SvElpListViews::setupElpFolders()
{

    elpListView->clear();
    for ( ElpFolder* f0 = lstElp->first(); f0; f0 = lstElp->next() )
	(void)new ElpFolderListItem( elpListView, f0 );
}

void SvElpListViews::populateElpTable()
{
     U32 ii, j;
     QString str;

     QString elpName[7] =
	  { " Function Name       ", " ELPID       ", " NextOffset  ", " Version     ",  
	    " ELPOffset   ", " NumEntries  ", " EntrySize "};
     elpWin->table->setNumCols( 7 );

     if( elpWin->table->numRows() <= (int)lstElp->count() )
	  elpWin->table->setNumRows( lstElp->count() );
                   
     for(ii = 0; ii < (U32)elpWin->table->numRows(); ii++) 
     {	
	  elpWin->table->verticalHeader()->setLabel(ii, "");
	  for(j = 0; j < (U32)elpWin->table->numCols(); j++) 
	       elpWin->table->clearCell(ii, j);
     }
     for(ii = 0; ii < (U32)elpWin->table->numCols(); ii++) 
	  elpWin->table->horizontalHeader()->setLabel(ii, elpName[ii]);

     for(ii = 0; ii < lstElp->count(); ii++) 
     {	  
	  // elpWin->table->verticalHeader()->setLabel(ii, str.sprintf("# %2d",ii+1) );
	  elpWin->table->setText( ii, 0, (const char *)lstElp->at(ii)->getElpName() );

	  for(j = 0; j < 6; j++) 
	       elpWin->table->setText
		    (ii, j+1, str.sprintf(" 0x%08X  ",((U32 *)lstElp->at(ii)->elp)[j]));
     }    
     elpWin->table->setCurrentCell(-1, -1);
     for(ii = 0; ii < (U32)elpWin->table->numCols(); ii++) 
	  elpWin->table->adjustColumn ( ii );

     int y = (int)(elpWin->table->rowHeight(0)*(elpWin->table->numRows() + 1.3));
     int x = (int)(elpWin->table->cellGeometry(0,6).topRight().x() + 195);
     elpWin->setMaximumSize(x + 100, y + 520);
     elpWin->resize(x,  y);
     setMaximumSize(999, 1300);
     showNormal();
     show();
     elpListView->setColumnWidth(0,140);
     resize(x + elpListView->columnWidth(0) + 20, y);
}
//-------------------------------------SvFabric::initElpListView()
void SvFabric::initElpListView()
{
     U32 next_elp_offset;
     sg_reg_val_ioctl_t *reg;
     if(elpView)
	  delete (SvElpListViews *)elpView;
     elpView = new SvElpListViews;
     if(sg_isAgentOpen && client)
     {
	  if(client->m_flush() == SG_ERROR)
	       qWarning("can't flush");
     }
     if(Win){ stopTimers(); } 

     elpView->svDeviceNum = terminus;

     next_elp_offset = svDevices->at(elpView->svDeviceNum)->spc_header.elp_offset;

     reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
     reg->version      = 0;
     reg->fid          = svDevices->at(elpView->svDeviceNum)->getFID();                
     reg->num_regs     = 1;     
     //m_create_new_sg_one_reg_ioctl(svDevices->at(elpView->svDeviceNum)->getFID());
     reg->num_regs = sizeof(sg_spc_elp_t)/sizeof(U32);
     reg->per_reg_size = sizeof(U32);

     while (next_elp_offset != 0 && next_elp_offset != 0xffffffff) {

	  ElpFolder *elpfold  = new ElpFolder(0, "elp");// 0, "SegmentTable" );
	  elpfold->elp = new sg_spc_elp_t;
	  memset(elpfold->elp, 0, sizeof(sg_spc_elp_t)); 

	  reg->offset = next_elp_offset; 
	  reg->buf    = (U32 *)(elpfold->elp); 
	  if( m_ioctl_reg_read( reg ) )
	  {
	       qWarning("initElpListView(): IOCTL_FABRIC_read_one_reg failed.");
	       delete elpfold;
	       break;
	  }
	  else
	  {
	       if(elpfold->elp->id == SG_SPC_ELPID_ST && 
		  svDevices->at(elpView->svDeviceNum)->getName() == "SvSG2010")
	       {
		    int blockSize = 0x100, size = elpfold->elp->num_ents*elpfold->elp->ent_size;
		    reg->num_regs = blockSize*elpfold->elp->ent_size/sizeof(U32);
		    reg->buf      = new U32[reg->num_regs];

		    for(int i = 0; (int)(i*blockSize*elpfold->elp->ent_size) < size; i++)
		    {
			 reg->offset = elpfold->elp->offset + i*blockSize*elpfold->elp->ent_size;
			 memset(reg->buf, 0, reg->num_regs*sizeof(U32)); 
			 if( m_ioctl_reg_read( reg ) )
			 {
			      qWarning("elpfold->elp->id == SG_SPC_ELPID_ST "
				       "IOCTL_FABRIC_read_one_reg failed.");
			      delete elpfold;
			      delete (U32 *)(reg->buf);
			      break;
			 }
			 for(U32 entry = 0; entry < (U32)blockSize; entry++)
			 {
			      if( ((U32 *)reg->buf)[2*entry] == 0x00000800 && 
				  ((U32 *)reg->buf)[2*entry + 1] == 0x00008000)
			      {
				   continue;
			      }
			      else
			      {
				   new ElpFolder( elpfold, QString( "Entry %1" ).arg
						  ( entry + i*blockSize, 3), entry + i*blockSize);
			      }		    
			 }
		    }
		    delete []((U32 *)(reg->buf));
		    reg->num_regs = sizeof(sg_spc_elp_t)/sizeof(U32);
		    reg->offset   = next_elp_offset; 
		    reg->buf      = (U32 *)(elpfold->elp); 
	       }
	       else
	       {	   
		    if(elpfold->elp->id == SG_SPC_ELPID_PT && 
		       svDevices->at(elpView->svDeviceNum)->getName() == "SvSG3010")// or M_SPC_ELPID_SROM ELP ID 0x80000002
		    {
			 elpfold->elp->num_ents = 1;
			 elpfold->elp->ent_size = 8;
		    }
		    for(U32 entry = 0; entry < elpfold->elp->num_ents; entry++)
			 new ElpFolder( elpfold, QString( "Entry %1" ).arg( entry, 3), entry);
	       }
	       switch(elpfold->elp->id) {
	       case SG_SPC_ELPID_SEM:
	       {
		    elpfold->elpName = "Semaphore Table      ";
		    elpfold->elp->ent_size = 0x20;
		    QString fieldName[8] = 
			 { "[Clear]", "[Set]", "[Decrement]",
			   "[Increment]", "[Reserved0]", 
			   "[Increment if0]", "[Reserved1]", "[Incrt if not0]"};
		    populateElpEntry(elpfold, fieldName, 8);
	       }
	       break;
	       case SG_SPC_ELPID_SGF:
	       {
		    elpfold->elpName = "Software Gen Frame   ";
		    elpfold->elp->num_ents = 1;
		    if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG1010")
			 elpfold->elp->ent_size = SG_SvSG1010_SGF_SIZE;//0x10;
		    else if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG2010")
			 elpfold->elp->ent_size = SG_SvSG2010_SGF_SIZE;//0xA8;
		    else
			 elpfold->elp->ent_size = SG_SvSG3010_SGF_SIZE;//0x10;
		    new ElpFolder( elpfold,"Entry 0", 0 );

		    if(!( ElpFolder* )( ( QObjectList* )elpfold->children() ))
			 break;

		    ElpFolder *f;
		    for ( f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->first(); f; 
			  f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->next())
		    {
			 for(U32 field = 0; field < elpfold->elp->ent_size/sizeof(U32); field++)	
			      //  new ElpFolder(f, QString("field %1").arg(field,2), field);
			      new ElpFolder(f, QString("offset 0x%1").arg(elpfold->elp->offset + 4*field,2,16), 
					    field);
		    }
		    break;
	       }
	       case SG_SPC_ELPID_PST:
	       {
		    elpfold->elpName = "Port State Table     ";
		    QString fieldName[2] = { "[Link Map]", "[Control and Status]"};
		    populateElpEntry(elpfold, fieldName, 2);
	       }
	       break;
	       case SG_SPC_ELPID_LST:
	       {
		    elpfold->elpName = "Link State Table     ";
		    QString fieldName[14] =
			 {"[Control and Status]", "[Link Partner FID]",
			  "[Error Counters]", "[Frames]", "[Lines]","[Empty Frame]",
			  "[Asyn Write Cr Count]", "[Addr-Routed Wr Cr Count]",
			  "[Turn N Write Cr Count]", "[Asyn/Iso Request Cr Count]",
			  "[Turn N Request Cr Count]", "[Default CoS Credit1]", 
			  "[Default CoS Credit2]", "[Default CoS Credit]"};
		    populateElpEntry(elpfold, fieldName, 14);
	       }
	       break;
	       case SG_SPC_ELPID_EV: 
	       {
		    elpfold->elpName = "Event Table          ";		    
		    elpfold->elp->num_ents = 1;
		    if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG1010")
			 elpfold->elp->ent_size = SG_SvSG1010_EV_SIZE;//0x124;
		    else if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG2010")
			 elpfold->elp->ent_size = SG_SvSG2010_EV_SIZE;//0x2e4;
		    else
			 elpfold->elp->ent_size = SG_SvSG3010_EV_SIZE;//    0x120;
		    new ElpFolder( elpfold,"Entry 0", 0 );

		    if(!( ElpFolder* )( ( QObjectList* )elpfold->children() ))
			 break;

		    ElpFolder *f;
		    for ( f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->first(); f; 
			  f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->next())
		    {
			 for(U32 field = 0; field < elpfold->elp->ent_size/sizeof(U32); field++)	
			      new ElpFolder(f, QString("offset 0x%1").arg(elpfold->elp->offset + 4*field,3,16),
					   field);
		    }
		    break;
	       }
	       case SG_SPC_ELPID_PMT:
	       {
		    elpfold->elpName = "Port Map Table       ";
		    QString fieldName[8] =
			 { "[Port Map Com and Bridge Control]", 
			   "[Port Map Bus Numbers]", 
			   "[Port Map I/O Base and Limit]",
			   "[Port Map Memory Base and Limit]",
			   "[Port Map Pref Mem Base and Limit]",
			   "[Port Map Pref Mem Base Up 32 Bits]",
			   "[Port Map Pref Mem Limit Up 32 Bits]",
			   "[Port Map I/O Base and Limit Up 16B]"};
		    populateElpEntry(elpfold, fieldName, 8);
	       break;
	       }
	       case SG_SPC_ELPID_MCGT: 
	       {
		    elpfold->elpName = "MultiCast Table      ";
		    QString fieldName[1] = {"[MultiCast Reg]"};
		    populateElpEntry(elpfold, fieldName, 1);
	       break;
	       }
	       case SG_SPC_ELPID_ST: // or M_SPC_ELPID_TDMPLT ELP ID 0x80000001
	       {
		   if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG2010")
		   {
			elpfold->elpName = "Segment Table        ";
			QString fieldName[2] = 
			     { "[Path Index/Multicast ID]", 
			       "[Sourse Channel ID]", 
			     };
			populateElpEntry(elpfold, fieldName, 2);
		   }
		   else if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG3010")
		   {
			elpfold->elpName = "TDM Path Lookup Table ";
			QString fieldName[4] =
			     {"[Channel Buffer Primary Control]", 
			      "[Channel Buffer Primary Path]",
			      "[Channel Buffer Secondary Control]", 
			      "[Channel Buffer Secondary Path]"};
			populateElpEntry(elpfold, fieldName, 4);
		   }
		   break;
	       }
	       case SG_SPC_ELPID_PT: // or M_SPC_ELPID_SROM ELP ID 0x80000002
	       {
		    if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG2010")
		    {
			 QString fieldName[1] = { "[PATH]"};
			 elpfold->elpName = "Path Table           ";
			 populateElpEntry(elpfold, fieldName, 1);
		    }
		    else if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG3010")
		    {
			 elpfold->elpName = "SROM Access Table    ";
			 QString fieldName[2] =
			      {"[SROM Access Control and Status]", "[SROM Data]"};
			 populateElpEntry(elpfold, fieldName, 2);
		    }
		    break;
	       }
	       case SG_SPC_ELPID_DCT:
	       {
		    elpfold->elpName = "Destination Channels ";
		    QString fieldName[6] 
			 = { "[Translation Adress1]", "[Translation Adress2]", 
			     "[Offset Range]", "[Control]", 
			     "[Path Protection 0]", "[Path Protection 1]"};
		    populateElpEntry(elpfold, fieldName, 6);
		    break;
	       }
	       case SG_SPC_ELPID_SCT:
	       {
		    elpfold->elpName = "Source Channels      ";
		    QString fieldName[4] 

			 = { "[Translation Adress1]", "[Translation Adress2]", 
			     "[Address Range]", "[Control]"};
		    populateElpEntry(elpfold, fieldName, 4);
		    break;
	       }
	       case SG_SPC_ELPID_REGPP:
	       {
	       	    elpfold->elpName = "CH255 Path Protection";
		    elpfold->elp->ent_size = sizeof(U32);
		    QString fieldName[1] = { "[REG Path Protection]"};
		    populateElpEntry(elpfold, fieldName, 1);
		    break;
	       }
	       case SG_SPC_ELPID_SP:
	       {
		    elpfold->elpName = "Scratchpad           ";
		    QString fieldName[1] = { "[Scratchpad Reg]"};
		    populateElpEntry(elpfold, fieldName, 1);
		    break;
	       }
	       case SG_SPC_ELPID_CSR:
	       {
		    elpfold->elpName = "Channel 255 Registers";
		    if(!( ElpFolder* )( ( QObjectList* )elpfold->children() ))
			 break;
		    
		    ElpFolder *f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->first();

		    if( f )
			 new ElpFolder(f, QString("").sprintf("offset 0x%08x - 0x%08x",
			       elpfold->elp->offset, elpfold->elp->offset + elpfold->elp->ent_size));
		    break;
	       }
	       case SG_SPC_ELPID_VPD:
	       {
		    elpfold->elpName = "Vital Product Data   ";
		    elpfold->elp->num_ents = 1;
		    elpfold->elp->ent_size = 8;
		    new ElpFolder( elpfold,"Entry 0", 0 );

		    QString fieldName[2] = { "[VPD Reg]", "[VPD DATA]"};
		    populateElpEntry(elpfold, fieldName, 2);
		    break;
	       }
	       case M_SPC_ELPID_SGF:
	       {
		    elpfold->elpName = "Software Gen Frame   ";
		    elpfold->elp->num_ents = 1;
		    if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG3010")
			 elpfold->elp->ent_size = SG_SvSG1010_SGF_SIZE;//0x10;
		    else if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG2010")
			 elpfold->elp->ent_size = SG_SvSG2010_SGF_SIZE;//0xA8;
		    else if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG1010")
			 elpfold->elp->ent_size = SG_SvSG3010_SGF_SIZE;//0x10;
		    else 
			 elpfold->elp->ent_size = SG_SvSG1010_SGF_SIZE;//0x10;

		    new ElpFolder( elpfold,"Entry 0", 0 );

		    ElpFolder *f;
		    for ( f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->first(); f; 
			  f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->next())
		    {
			 for(U32 field = 0; field < elpfold->elp->ent_size/sizeof(U32); field++)	
			      //  new ElpFolder(f, QString("field %1").arg(field,2), field);
			      new ElpFolder(f, QString("offset 0x%1").arg(elpfold->elp->offset + 4*field,2,16), 
					    field);
		    }
		    break;
	       }
	       }
	       next_elp_offset = elpfold->elp->next;
	       elpView->setupElpFolders();
	       elpView->lstElp->append( elpfold );
	  }
     } 
     elpView->setupElpFoldersInBackOrder();
     delete reg;
     reg = 0;

     connect( elpView->elpListView, SIGNAL(doubleClicked( QListViewItem* ) ),// clicked
	      this, SLOT( showElpReg( QListViewItem* ) ) );
}
void SvFabric::showElpReg( QListViewItem* lVItem )
{
     ElpFolder * elpField = ((ElpFolderListItem *)lVItem)->folder();
     if(elpField->parent() == NULL || elpField->parent()->parent() == NULL ) return;

     if(((ElpFolder *)(elpField->parent()->parent()))->elpName == "Channel 255 Registers")
     {
	  terminus = elpView->svDeviceNum;
	  setAnyReg();
	  return;
     }
     m_reg_offset = ((ElpFolder *)(elpField->parent()->parent()))->elp->offset + 
	  ((ElpFolder *)(elpField->parent()))->entryNum*
	  ((ElpFolder *)(elpField->parent()->parent()))->elp->ent_size
	  + sizeof(U32)*elpField->entryNum;

     if(svDevices->at(elpView->svDeviceNum)->getName() == "SvSG2010" && m_reg_offset >= 0x10000)
     {
	  QMessageBox::warning( this, "Register Info",
				"Register offset more then 0x10000"	
				"\n\n", "Ok", 0, 0, 0, 1 );
     }
     else
     {
	  terminus = elpView->svDeviceNum;
	  showAnyReg();
     }
} 
void SvFabric::populateElpEntry(ElpFolder *elpfold, QString *fieldName, U32 max)
{
     if(!( ElpFolder* )( ( QObjectList* )elpfold->children() ))
	  return;

     ElpFolder *f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->first();

     for ( ; f; f = ( ElpFolder* )( ( QObjectList* )elpfold->children() )->next())
     {
	  for(U32 field = 0; field < max; field++)	
	  {

	       new ElpFolder(f, QString("%1 ").arg(field,2) + fieldName[field], field);
	  }
     }
}

void SvFabric::showElpReg()
{
     if(terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          
     if(svDevices->at(terminus)->spc_header.elp_offset == 0xffffffff) 
     {
	  QMessageBox::warning( this, "Register Info",
				"Read Failure"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }
     initElpListView();
     elpView->populateElpTable();
     elpView->setCaption( svDevices->at(elpView->svDeviceNum)->showFID() + " " + 
			  svDevices->at(elpView->svDeviceNum)->getDeviceName() + "_Show_ELP_Registers" );
     elpView->elpWin->name = "0x" + QString::number(svDevices->at(elpView->svDeviceNum)->getFID(),16) + 
	  "_Show_ELPs";
}
//------------------------------------------View - SetClearBitWindow
void SvFabric::setBit()
{
     bool set_bit = true;
     updateBit(set_bit);
}
void SvFabric::clearBit()
{
     bool set_bit = false;
     updateBit(set_bit);
}
int SvFabric::updateBit(bool set_bit)
{
     U8 u8value = 0,  u8old_value = 0;
     sg_reg_val_ioctl_t reg;

     reg.num_regs     = 1;  
     reg.fid          = svDevices->at(setClearBitWindow->svDeviceNum)->getFID();
     reg.offset       = setClearBitWindow->getOffset();         
     reg.per_reg_size = 1;     
     reg.buf          = &u8value; 
     if( m_ioctl_reg_read( &reg ) )
     {
	  qWarning("IOCTL_FABRIC_REG_READ failed.");
	  setClearBitWindow->setCaption("IOCTL_REG_READ failed");
	  return SG_ERROR;
     }
     u8old_value = u8value;
     setClearBitWindow->getValue(&u8value, set_bit);

     if( m_ioctl_reg_write( &reg ) )
     {
	  qWarning("IOCTL_FABRIC_DUMP_REG_READ failed.");
	  setClearBitWindow->setCaption("IOCTL_REG_WRITE failed");
	  return SG_ERROR;
     }
     if( m_ioctl_reg_read( &reg ) )
     {
	  qWarning("IOCTL_FABRIC_DUMP_REG_READ failed.");
	  return SG_ERROR;
     }
     setClearBitWindow->setCaption(QString("value before: %1 and now: %2").arg
				   (u8old_value,2,16).arg(u8value,2,16));
     return SG_SUCCESS;
}
void SvFabric::showSetClearBitWindow()
{
     if(terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          
     if(svDevices->at(terminus)->spc_header.elp_offset == 0xffffffff) 
     {
	  	  QMessageBox::warning( this, "Register Info",
				"Read Failure"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
	  return;
     }
     setClearBitWindow = new SetClearBitWindow(svDevices->at(terminus), 0, " Set/Clear Bit(s) Window");
     setClearBitWindow->show();
     setClearBitWindow->resize( 470, 100 );
 
     setClearBitWindow->move(this->height()/3, this->width()/3);
      
     setClearBitWindow->offsetComboBox->setFocus();
     connect( setClearBitWindow->setBitButton, SIGNAL( clicked() ), this, SLOT(setBit()));
     connect( setClearBitWindow->clearBitButton, SIGNAL( clicked() ), this, SLOT(clearBit()));
     connect(setClearBitWindow->offsetComboBox, SIGNAL(activated(int)), 
        setClearBitWindow, SLOT( showOffset(int) ) );
}
//create view of the fabric
/////////////////////////////////////////////////////////////SvFabric::SvFabric//////////
SvFabric::SvFabric( QWidget * parent, const char * name, 
	    QString fabric_file, QString flename_reg, QString file_fab, 
	    int frame_width, int frame_height,
	    bool write_to_file_command, bool rotateSvDevices_command, SvClient *clientSocket) 
     : QWidget( parent, name )
{
     setGeometry(5,5, 900,500);
     setMinimumSize(900, 500);

     //from svIOCTL
     m_reg_offset = 0;
     m_command_id = -1;
     m_fabric_version = 0;
     m_path_list_entries = 0;
     m_turn_path = (U32)(-1);
     SvIOCTL::m_maxTC= 0;

     conn     = 0;          
     lnode    = 0;
     node     = 0; 
     reg      = 0;
     path_list= 0;
     blink    = 0;

     isFFFFFFE0  = false;
     
     if(clientSocket)
     {
	  client = clientSocket;
	  sg_isAgentOpen = true;
	  SvClient::svagent_version = 0;

	  if(SvClient::isOnlySocketBlocking == false)
	  {	  
	       connect( this, SIGNAL(signalFabricInitialized()),
			parent, SLOT(showRemoteFabric())); 
	       connect( client, SIGNAL(clientReadyRead()),
			this,SLOT(readyInitFromSocket()) );
	  }
     }
     else
     {
	  client = (SvClient *)0;
	  sg_isAgentOpen = false;
     }
     //from SvFabric
     calcShortPath = (SvCalcShortestPaths *)0;
     makeMCastWin  = (SvMakeMCastWindow *)0;
     makeConnWin   = (SvMakeConnWindow *)0;
     elpView       = (SvElpListViews *)0;
     mdiWin        = (SvTableWindow *)0;
     Win           = (SvTableWindow *)0;

     display  = 0;
     windows  = 0;
     line     = 0;
     CSR      = 0;
     svDevices= 0;
     deviceMatrix = 0;       
     mismatchLinks = 0;
     setClearBitWindow = 0;

     vfile_fab  = file_fab;    //init from file
     read_fabric= fabric_file; //read fabric
     
     read_file      = fileFabric_hex;
     fread_reg      = flename_reg;
     fread_conn     = "read_conn.txt";
     file_layout    = "layout.svl";
     aliasNamesFile = "aliasNames.svp";
     pictureFile    = "fabric.svp";

     fileFabric_fidFormat = "inout_r.txt";
     fileFabric_oct = "inout_o.txt";
     fileFabric_dec = "inout_d.txt";
     fileFabric_hex = "inout_h.txt";
     fwrite_reg     = "inout_reg.txt";
     fwrite_conn    = "inout_conn.txt";
     error_message  = "";
     setDevCount( 0 );

     bridgeCount    = 0;
     deviceNumCount = 0;
     SvDevice::FONT = 8;
     SvDevice::D    = 80;
     scaleSize = 2;
     STEP    = (int)(scaleSize*SvDevice::D);//160;
     resizeX = centerX = 3*STEP;
     resizeY = centerY = 3*STEP; 

     coef     = 0;
     zoom     = 1;
     clrCnt   = 0;
     brknPort = 0;
     local_num= 0;
     local_fid= 0;
     base     = 0;
     wSize    = 12;
     max_col       = 0;
     rWith_max_col = 0;
     brknSvDevice  = 5;

     frameWidth  = frame_width;
     frameHeight = frame_height;

     rotateSvDevices = rotateSvDevices_command;
     write_to_file = write_to_file_command;

     showPic         = true;
     draw_Picture    = false; 
     moved           = false;
     eraseLane       = false;  
     linkBroken      = false;
     showColorTC     = false;
     showTreeCon     = false;
     isShowLegend    = false;
     isReverseOrder  = false;

     showConnPath      = false;   
     showConnection    = false;
     showMismatchLinks = false;
     showAllShortPaths = false;
     display_destroyed = true; 
     showCreditCounters= false;
     showCalcShortPaths= false;
     isPaintShortPath  = false;
     isAliasNameUpdated = false;
     isPaintRealShortPath = false;
     isPaintRealShortPaths = false;
  
     svDevices = new SvDevices(); 
     CHECK_PTR( svDevices );
     svDevices->setAutoDelete(true);
     
     deviceMatrix = new SvDeviceMatrix(); 
     CHECK_PTR( deviceMatrix );
     deviceMatrix->setAutoDelete(true);
     
     painter = new QPainter();
     CHECK_PTR( painter );

     pict = new QPicture;
     CHECK_PTR( pict );

     printer = new QPrinter;
     CHECK_PTR( printer );
     printer->setFullPage(true);
     printer->setOrientation(QPrinter::Landscape);
     setInitSvDevices (false);
//-----------------------------------
     if(client && SvClient::isOnlySocketBlocking == false)
	  remoteInitSvDevices ();
     else
	  initSvDevices (file_fab);
}//-------------------------------------end SvFabric::View
U32 SvFabric::getDevCount()
{
     return deviceNumCount;
}
U32 SvFabric::getLocalFID()
{
     return local_fid;
}

void SvFabric::setDevCount(U32 devNum)
{
     deviceNumCount = devNum;
}
void SvFabric::remoteInitSvDevices()
{
     if(sg_isAgentOpen && client)
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }
     if( !m_create_new_sg_node_reg_lfid_ioctl() )
	  return;

     reg->per_reg_size = sizeof(U32);
     sg_driver_version = 0;
     client->setByteOrder();
     m_command_id = SVAGENT_VERSION;
     client->write4bytes(m_command_id);
     client->write4bytes(sg_starview_version);
}
void SvFabric::readyInitFromSocket()
{
     switch(m_command_id) {     
     case SVAGENT_VERSION:
     {
	  if(!client)
	  {
	       sg_isDriverOpen = false;
	       initSvFabric();		
	       return;
	  }	  
	  if(client->getSocketSize() < sizeof(U32))
	  {
	     if ( client->isConnectionState() == false ) {
		if(client->getSocketSize() != 0)
		   client->m_flush();
		qWarning("*** isConnectionState() == false " );
		initSvFabric();		
		return;
	     }
	     break;
	  }
	  SvClient::svagent_version = 0;
	  client->read4bytes(&(SvClient::svagent_version));
	  if(client->is_svagent_version_supported() == SG_ERROR)
	  {
	       sg_isDriverOpen = false;
	       initSvFabric();		
	       return;
	  }	  
	  m_command_id = OPEN_STARGEN_DEVICE;
	  client->write4bytes(m_command_id);
	  break;
     }
     case OPEN_STARGEN_DEVICE:
     {
	U32 is_sg_device_open = 0;
	if(SvClient::svagent_version == OLD_SVAGENT_VERSION) 
	{	
	   is_sg_device_open = SvClient::svagent_version;
	}
	else
	{
	   if(client->getSocketSize() < sizeof(U32))
	   {
	      if ( client->isConnectionState() == false ) {
		 if(client->getSocketSize() != 0)
		 client->m_flush();
		 qWarning("*** isConnectionState() == false " );
		 initSvFabric();		
		 return;
	      }
	      return;
	   }
	   client->read4bytes(&is_sg_device_open);
	}	
	if(is_sg_device_open == 1)	
	{  
	   sg_isDriverOpen = true;
	   m_command_id = DRIVER_VER_ID;
	   client->write4bytes(m_command_id);
	}
	else
	{//failed to open driver
	   sg_isDriverOpen = false;
	   initSvFabric();		
	}
	break;
     }	
     case DRIVER_VER_ID: 
     {
	  if(!client)
	  {
	       sg_isDriverOpen = false;
	       initSvFabric();		
	       return;
	  }	  
	  if(client->getSocketSize() < sizeof(sf_get_drvr_version_ioctl_t))
	  {
	     if ( client->isConnectionState() == false ) {
		if(client->getSocketSize() != 0)
		   client->m_flush();
		qWarning("*** isConnectionState() == false " );
		initSvFabric();		
		return;
	     }
	     break;
	  }
	  sf_get_drvr_version_ioctl_t driver_version;
	  client->read_driver_version(&driver_version);
	  sg_driver_version = driver_version.drvr_version;
	  if(is_driver_version_supported() == SG_ERROR)
	  {
	     qWarning("readyInitFromSocket: get_ioctl_driver_version failed");
	     m_command_id = CLOSE_SERVER;
	     client->write4bytes(m_command_id);
	     sg_isDriverOpen = false;
	     initSvFabric();		
	     return;
	  }
	  if(SvClient::svagent_version == SV_AGENT_VERSION)
	     m_command_id = SV_AGENT_GET_OS;
	  else
	     m_command_id = INIT_FABRIC;
	  client->write4bytes(m_command_id);
	  break;
     }
     case SV_AGENT_GET_OS:
     {
	  if(client->getSocketSize() < sizeof(U32))
	  {
	     if ( client->isConnectionState() == false ) {
		if(client->getSocketSize() != 0)
		   client->m_flush();
		qWarning("*** isConnectionState() == false " );
		initSvFabric();		
		return;
	     }
	     break;
	  }
	  starview_os = 0;
	  client->read4bytes(&starview_os);
	  m_command_id = INIT_FABRIC;
	  client->write4bytes(m_command_id);
	  break;
     }
      case INIT_FABRIC: 
     {
	if(!client)
	  {
	     sg_isDriverOpen = false;
	     initSvFabric();		
	     return;
	  }	  
	  if(client->getSocketSize() < sizeof(sg_get_lfid_ioctl_t))
	  {
	     if ( client->isConnectionState() == false ) {
		if(client->getSocketSize() != 0)
		   client->m_flush();
		qWarning("readyInitFromSocket: isConnectionState() == false" );
		initSvFabric();		
		return;
	     }
	     break;
	  }
	    client->read_local_node(lnode);
	    if( lnode->local_fid == (U32)(-1) )
	    {
		 qWarning("readyInitFromSocket: IOCTL_FABRIC_GET_LOCAL_FID failed");
		 initSvFabric();		
		 return;
	    }
	    m_command_id = NOD_ID;
	    if(client->getSocketSize())
		 readyInitFromSocket();     
	    break;
     }
     case NOD_ID:
     {
	  if(!client)
	  {
	       sg_isDriverOpen = false;
	       local_num = findSvDeviceNum(lnode->local_fid);
	       local_fid = lnode->local_fid;
	       initSvFabric();		
	       return;
	  }	  
	  if(client->getSocketSize() < sizeof(sg_get_nxt_node_ioctl_t))
	  {
	     if ( client->isConnectionState() == false ) {
		if(client->getSocketSize() != 0)
		   client->m_flush();
		qWarning("*** isConnectionState() == false " );
		initSvFabric();		
		return;
	     }
	     break;
	  }
	  node->fid_type = -1;
	  node->curr_fid = (U32)( -1);

	  client->read_node(node);

	  if(node->curr_fid == (U32)( -1) || (node->prev_fid == (U32 )(-2)))	
	  {
	       local_num = findSvDeviceNum(lnode->local_fid);
	       local_fid = lnode->local_fid;
	       initSvFabric();
	       return;
	  }	
	  if((node->fid_type != SV_SG_EDGE) && (node->fid_type != SV_SG_SWITCH))
	  {	
	       error_message += QString("Illegal Class ID %1 detected on FID " + 
				       show_FID( node->curr_fid ) +
				       "\nFatal Error: Unable to continue.\n").arg(node->fid_type);	
	       qWarning("readyInitFromSocket: " + error_message);
	       initSvFabric();
	       return;
	  }  
	  if(node->curr_fid == 0xFFFFFFE0)
	  {		       
	       qWarning("node->curr_fid == 0xFFFFFFE0 (7/7/7777777) ");
	       isFFFFFFE0 = true;
	       if(getDevCount()) 
	       {
		    node->prev_fid = node->curr_fid; 
		     break;
	       }
	       else
		    lnode->local_fid = 0xFFFFFFE0;
	  }
	  m_command_id = TURN_PATH_ID;
	   if(client->getSocketSize())
	       readyInitFromSocket();	  
	  break;
     }
     case TURN_PATH_ID:
     {
	  if(client->getSocketSize() < sizeof(U32))
	  {
	     if ( client->isConnectionState() == false ) {
		if(client->getSocketSize() != 0)
		   client->m_flush();
		qWarning("*** isConnectionState() == false " );
		initSvFabric();		
		return;
	     }
	     break;
	  }
	  client->read4bytes(&m_turn_path);
	  m_command_id = REG_READ_ID;
	  if(client->getSocketSize())
	       readyInitFromSocket();	  
	  break;
     }
     case REG_READ_ID:          
     {
	  if(client->getSocketSize() < sizeof(sg_spc_hdr_t) - 2*sizeof(U32))
	  {
	     if ( client->isConnectionState() == false ) {
		if(client->getSocketSize() != 0)
		   client->m_flush();
		qWarning("*** isConnectionState() == false " );
		initSvFabric();		
		return;
	     }
	     break;
	  }
	  sg_spc_hdr_t spc_header;
	  memset(&spc_header, 0, sizeof(sg_spc_hdr_t));

	  reg->offset   = 0;
	  reg->num_regs = sizeof(sg_spc_hdr_t)/sizeof(U32) - 3;
	  reg->buf      = &(spc_header.vid);

	  client->status = SG_ERROR;
	  client->read_reg_buffer(reg);
	  client->read4bytes(&client->status);
	  if(client->status == SG_ERROR)
	  {
	     error_message += QString("Read Failure: FID  " + 
				      show_FID( node->curr_fid ) +
				      ", Class ID %1\n").arg(node->fid_type);	
	     qWarning("readyInitFromSocket: REG_READ SG_ERROR offset %08X, spc_header.vid %08X",
		      reg->offset, spc_header.vid);
	     qWarning("readyInitFromSocket: Error: Fid_type is %d Fid is %08X ",
		      node->fid_type, node->curr_fid);
	     if(node->fid_type == SV_SG_EDGE)
		node->fid_type = BRIDGE_ID;
	  }
	  else
	  {
	  if((spc_header.did != ARUBA_DID) && 
	     (spc_header.did != BAHAMA_DID) && 
	     (spc_header.did != MAUI_DID) &&
	     (spc_header.did != 3) && 
	     (spc_header.did != 5) && 
	     (spc_header.did != 6))
	  {	
	       if((int)spc_header.did != -1)
	       {
		    error_message += QString("Illegal Device ID %1 detected on FID " + 
					     show_FID( node->curr_fid ) +
					     " \n").arg((int)spc_header.did);	
		    qWarning("readyInitFromSocket:"+ error_message);
	       }
	       if(node->fid_type == SV_SG_EDGE)
		    node->fid_type = BRIDGE_ID;
	  } 
	  else
	       node->fid_type = spc_header.did;
	  }
	  processNode();
	  node->prev_fid = node->curr_fid;

	   m_command_id = ELP_INFO;	
	  if(client->getSocketSize())
	       readyInitFromSocket();
	  break;
     }
     case ELP_INFO: 
     {
	  if(getDevCount() && 
	     setRemoteElpInfo(svDevices->at(getDevCount()-1)) == SG_SUCCESS)
	  {
	       m_command_id = LINK_STATE;	  
	       if(client->getSocketSize())
		     readyInitFromSocket();
	  }
	  break;
     } 
     case LINK_STATE: 
     {
	  if(getDevCount() && 
	     setRemotePortsBundled(svDevices->at(getDevCount()-1)) == SG_SUCCESS)
	  {
	       m_command_id = NOD_ID;	  
	       if(client->getSocketSize())
		     readyInitFromSocket();
	  }
	  if(getDevCount() > 500)
	  {
	       qWarning("More then 500 nodes!");	
	       initSvFabric();		
	       return;
	  }	   
	  break;
     }
     }     
}
void SvFabric::initSvFabric()
{
   m_delete_new_sg_node_reg_lfid_ioctl();
    if(getDevCount())
     {
	  if(!isInitSvDevices())
	  {
	       if(setAdjTurnPathsParentInfo() == SG_SUCCESS)
	       {
		    putSvDevicesInOrder(); //inside the row
		    fitInTheFrame();
		    treeLayout();
	       }
	  }
	  setInitSvDevices();
	  if(conn != 0)
	  {
	       delete conn;
	       conn = 0;
	  }
	  terminus = svDevices->count();
	  origin   = svDevices->count();    
	  drawNodeLinesNum = svDevices->count();
	  redrawIt = svDevices->count();
	  windows = new QPushButton( this, "windows" );
	  CHECK_PTR( windows );
	  windows->setGeometry( QRect( 5, 5, 80, 30 ) );   
	  windows->setText( tr( "&Windows" ) );
	  windows->hide();
	  connect( windows, SIGNAL( clicked() ), this, SLOT( active_Window() ) );
     }
     else
     {
	  terminus = 0;
	  origin   = 0;    
	  drawNodeLinesNum = 0;
	  redrawIt = 0;
     }   
     CSR = new QPopupMenu( this );
     CHECK_PTR( CSR );
     CSR->insertTearOffHandle();
     if(getDevCount())
     {

	  CSR->insertItem( "Show Ports", this, SLOT(showClickedPorts()), 0, SV_SHOW_PORTS );
	  CSR->insertItem( "Show SFC Header", this, SLOT(showClickedSFC()), 0, SV_SHOW_SFC_HEADER);
	  if(getDevCount() > 1)
	  {
	     CSR->insertItem( "Make Connection", this, SLOT(showMakePrimConnWin()), 0, SV_MAKE_CONNECTION);
	     CSR->insertItem( "Make Redundant Connection", this, SLOT(showMakeRedConnWin()), 0, SV_MAKE_RED_CONNECTION); 
 
	  }
	  CSR->insertItem( "Show/Remove Connection", this, SLOT(showConn()), 0, SV_SHOW_CONNECTION);
	  if(getDevCount() > 1)
	  {
	       CSR->insertItem( "Make Multicast", this, SLOT(showMCastWin()), 0, SV_MAKE_MULTICAST);
	  } 
	  CSR->insertItem( "Show/Remove Multicast", this, SLOT(showMcastGroup()), 0, SV_SHOW_MULTICAST);
	  CSR->insertItem( "Show Credits", this, SLOT(showClickedCredits()), 0, SV_SHOW_CREDITS); 
	  CSR->insertItem( "Tune Bit", this, SLOT(showSetClearBitWindow()), 0, SV_TUNE_BIT); 
	  CSR->insertItem( "Show Register", this, SLOT(setAnyReg()), 0, SV_SHOW_REG); 
	  CSR->insertItem( "Show ELP Registers", this, SLOT(showElpReg()), 0, SV_SHOW_ELP);  
	  CSR->insertItem( "Flash LEDs", this, SLOT(blinkCommand()),0, SV_FLASH_LEDS); 
	  CSR->insertItem( "Set Alias", this, SLOT(setAliasName()));
	  if(getDevCount() > 1)
	  {
	       CSR->insertItem( "Show All Shortest Paths CTRL+RMB", this, SLOT(showAllshortestPaths()));
	       CSR->insertItem( "Show All Paths CTRL+SHIFT+RMB", this, SLOT(showAllPaths()));
	       CSR->insertItem( "Show Shortest Path SHIFT+LMB", this, SLOT(showIOCTLShortPath()));
	       CSR->insertItem( "Show Connection Path CTRL+LMB", this, SLOT(showConnectionPath()));
	       CSR->insertItem( "Show Calculated Shortest Paths", this, SLOT(showCalcShortestPaths()));
	  }
     }
     updateCreditTimer   = new QTimer( this );  
     allNodesCreditTimer = new QTimer( this );  
     if(client)
     {
	if(sg_isAgentOpen == true)
	   if(SvClient::isOnlySocketBlocking == false)
	   {
	      disconnect( client, SIGNAL(clientReadyRead()),
			  this,SLOT(readyInitFromSocket()) );
	      QTimer::singleShot( 1, this, SLOT(fabricInitialized()) ); 
	   }
     }  
     else
     {
#ifdef SV_TEST_LINKS
	if(vfile_fab == "")
	   updatePortFidsState();
#endif
     }
}
void SvFabric::fabricInitialized()
{
     emit signalFabricInitialized();
}
//----------------------------------------------------------------initSvDevices 
/////////////////////////////////////////////////////////////////
void SvFabric::initSvDevices (QString file_fab )
{
     if( !m_create_new_sg_node_reg_lfid_ioctl() )
	  return;

     starview_os = sv_get_os();
     reg->per_reg_size = sizeof(U32);
     
     if(file_fab == "file")
	  initFromFile(read_fabric, fread_reg);	
     else
	  ioctl_nodes(); //initFromDriver
     initSvFabric();
}
//---------------------------------------------------------------isInitSvDevices 
bool SvFabric::isInitSvDevices ()
{
     return bool_initSvDevices ;
}
//----------------------------------------------------------------setInitSvDevices 
void SvFabric::setInitSvDevices (bool init_SvDevices )
{
     bool_initSvDevices = init_SvDevices ; 
}
//----------------------------------------------------------------ioctl_nodes
void SvFabric::ioctl_nodes() //initFromDriver
{
     if( m_open() != SG_SUCCESS )
	  return;    
     if( m_get_ioctl_lnode(lnode) )
     {	    
	  qWarning("IOCTL_FABRIC_GET_LOCAL_FID failed !");
	  return;
     }
     sg_spc_hdr_t spc_header;

     while( !m_get_ioctl_node(node) ) 
     {
	  if(node->curr_fid == (U32)( -1))	
	  {
	       local_num = findSvDeviceNum(lnode->local_fid);
	       local_fid = lnode->local_fid;
	       return;
	  }
	  if((node->fid_type != SV_SG_EDGE) && (node->fid_type != SV_SG_SWITCH))
	  {	
	       error_message += QString("Illegal Class ID %1 detected on FID " + 
				       show_FID( node->curr_fid ) +
				       "\nFatal Error: Unable to continue.\n").arg(node->fid_type);	
	       qWarning("ioctl_nodes(): " + error_message);
	       local_num = findSvDeviceNum(lnode->local_fid);
	       local_fid = lnode->local_fid;
	       return;
	  }  
	  if(node->curr_fid == 0xFFFFFFE0)
	  {		       
	       qWarning("node->curr_fid == 0xFFFFFFE0 (7/7/7777777) ");
	       isFFFFFFE0 = true;
	       if(getDevCount()) 
	       {
		    node->prev_fid = node->curr_fid; 
		    continue;
	       }
	       else
		    lnode->local_fid = 0xFFFFFFE0;
	  }
	  node->prev_fid = node->curr_fid;

	  memset(&spc_header, 0xff, sizeof(sg_spc_hdr_t));
	  reg->fid      = node->curr_fid;  
	  reg->offset   = 0;
	  reg->num_regs = sizeof(sg_spc_hdr_t)/sizeof(U32);
	  reg->buf = &(spc_header.vid);
	  
	  if( m_ioctl_reg_read(reg) )
	  {
	       error_message += QString("Read Failure: FID  " + 
				       show_FID( node->curr_fid ) +
				       ", Class ID %1\n").arg(node->fid_type);	
	       qWarning(QString("Read Failure: FID  " + 
				show_FID( node->curr_fid ) +
				", Class ID %1\n").arg(node->fid_type));
	       if(node->fid_type == SV_SG_EDGE)
		    node->fid_type = BRIDGE_ID;
	  }
	  else
	  {	
	       if((spc_header.did != ARUBA_DID) && 
		  (spc_header.did != BAHAMA_DID) && 
		  (spc_header.did != MAUI_DID) &&
		  (spc_header.did != 3) && 
		  (spc_header.did != 5) && 
		  (spc_header.did != 6))
	       {
		    if((int)spc_header.did != -1)
		    {
			 error_message += QString("Illegal Device ID %1 detected on FID " + 
					     show_FID( node->curr_fid ) +
					     " \n").arg((int)spc_header.did);	

			 qWarning("ioctl_nodes(): wrong device id" + error_message);
		    }
		    if(node->fid_type == SV_SG_EDGE)
			 node->fid_type = BRIDGE_ID;
	       }
	       else
		    node->fid_type = spc_header.did;
	  }	  
	  calcRealShortestPath(lnode->local_fid, node->curr_fid);

	  processNode();


	  if(getDevCount())
	  {
	     reg->num_regs = 1;
	       setPortsBundled(svDevices->at(getDevCount()-1));

	       if(write_to_file)
		    svDevices->at(getDevCount()-1)->writeRegToFile
			 (getDevCount()-1, fwrite_reg);
	  }
	  if(getDevCount()>500)
	  {
	       qWarning("More then 500 nodes!");	
	       return;
	  }	   
	  node->fid_type = -1;
	  node->curr_fid = (U32)( -1);
     }
}
//----------------------------------------------------------------processNode
bool SvFabric::processNode()
{
     if(!isInitSvDevices())
     {
	  initNode();

	  if(getDevCount() && write_to_file)//node info
	  {
	       if(!svDevices->at(getDevCount()-1)->writeToFile
		  (getDevCount()-1, fileFabric_hex, SG_SvSG1010_CURRENT_PORT_MAX, QTextStream::hex, 10))
		    return false;
	       if(!svDevices->at(getDevCount()-1)->writeToFile
		  (getDevCount()-1, fileFabric_oct, SG_SvSG1010_CURRENT_PORT_MAX, QTextStream::oct, 13))
		    return false;
	       if(!svDevices->at(getDevCount()-1)->writeToFile
		  (getDevCount()-1, fileFabric_dec, SG_SvSG1010_CURRENT_PORT_MAX, QTextStream::dec, 12))
		    return false;
	       if(!svDevices->at(getDevCount()-1)->writeToFile
		  (getDevCount()-1, fileFabric_fidFormat, SG_SvSG1010_CURRENT_PORT_MAX, 0, 13))	 
		    return false;
	  }
     }
     else
     {
	  if( updateNode() == 9 )		 //SvDevice check up	   	
	       qWarning("SvDevices OK!");
	  else
	  {
	       qWarning("SvDevices     not OK!");
	  }
     }
     if(getDevCount() == 0)
     {
	  qWarning("qWarning empty file!/No connections witw driver!");
     }
     return true;
}
//----------------------------------------------------------------initNode
///////////////////////////////////////////////////////////////////////////////
void SvFabric::initNode()
{
     if(node->curr_fid !=(U32)( -1))	 	       
	  svDevices->resize(svDevices->size() + 1);
	 
     if(node->fid_type == ARUBA_DID || node->fid_type == 3 || node->fid_type == 5 || node->fid_type == 6)
     {	    	 
	  svDevices->insert(svDevices->size() - 1, new SvSG2010
			    (node, m_turn_path, svDevices->size() - 1, SG_SvSG2010_PORT_MAX, SG_SvSG2010_CURRENT_PORT_MAX));
	  CHECK_PTR( svDevices->at(svDevices->size() - 1) );
	  bridgeCount++;
     }
     else if(node->fid_type == BAHAMA_DID)
     {		    
	  svDevices->insert(svDevices->size() - 1, new SvSG1010
			    (node, m_turn_path, svDevices->size() - 1, SG_SvSG1010_PORT_MAX, SG_SvSG1010_CURRENT_PORT_MAX));
	  CHECK_PTR( svDevices->at(svDevices->size() - 1) );
     }
     else if(node->fid_type == MAUI_DID)
     {		
	  svDevices->insert(svDevices->size() - 1, new SvSG3010
			    (node, m_turn_path, svDevices->size() - 1, SG_SvSG3010_PORT_MAX, SG_SvSG3010_CURRENT_PORT_MAX));
	  CHECK_PTR( svDevices->at(svDevices->size() - 1) );
	  bridgeCount++;
     }
     else if(node->fid_type == BRIDGE_ID)
     {	 
	  node->fid_type = SV_SG_EDGE;
	  svDevices->insert(svDevices->size() - 1, new SvSGBridge
			    (node, m_turn_path, svDevices->size() - 1, SG_SvSG2010_PORT_MAX, SG_SvSG2010_CURRENT_PORT_MAX));
	  CHECK_PTR( svDevices->at(svDevices->size() - 1) );
	  bridgeCount++;
     }
     else
     {
	  qWarning("initNode Error: DeviceID is %d Fid is %08X",node->fid_type,node->curr_fid);
	  return;
     }
     setDevCount(getDevCount() + 1);
     svDevices->at(getDevCount() - 1)->set_spc_header((U32 *)(reg->buf));
     if(node->graph_state)
	  if(svDevices->at(getDevCount() - 1)->graph_state != node->graph_state)
	       qWarning("State is changed!");	  
     
     svDeviceLayout(getDevCount() - 1);   	   //sort svDevices in rows by TC
     if(!isInitSvDevices () && (getDevCount() == 1) && write_to_file)
     {               // write 2 Head lines to the file
	  writeHead(fileFabric_hex, 10);      
	  writeHead(fileFabric_oct, 13);
	  writeHead(fileFabric_dec, 12);
	  writeHead(fileFabric_fidFormat, 13);

	  writeRegHead(fwrite_reg);
     }
}
//----------------------------------------------------------------updateNode
U32  SvFabric::updateNode() //SvDevice check up
{
     if((node->curr_fid) != 0xffffffff)
     {
	  brknSvDevice= findSvDeviceNum(node->curr_fid);
	  if( brknSvDevice == svDevices->count() )
	  {
	       qWarning("fid not found!");
	       return 11;
	  }
	  else
	  {
	       brknPort = svDevices->at(brknSvDevice)->updateSvDevice(node, brknSvDevice);//?
	       if(brknSvDevice == 10)
	       {		   
		    qWarning("problem with fid !");
		    return 10;
	       }
	       else
	       {
		    if(0)//( (brknPort) < 9 )//link down not impl. yet
		    { 			
			 setLinkBroken();
			 repaint(false);
			 
			 qWarning("adj fid not found!");
			 			 
			 return brknPort;
		    }		    
	       }
	  }
     }
     else
     {
	  qWarning("node->curr_fid) == 0xffffffff");
	  return 12;
     }
     return 9;
}
int SvFabric::setRemoteElpInfo(SvDevice * svDevice)
{
     if(SvClient::svagent_version == OLD_SVAGENT_VERSION) 
     {	
	  if(svDevice->getName() == "SvSG1010")
	  {	  
	       svDevice->elp_lst.offset   = 0x200; 
	       svDevice->elp_lst.ent_size = 0x40;
	       svDevice->elp_lst.num_ents = 0x6;
	       svDevice->elp_pst.offset   = 0x380;
	       svDevice->elp_pst.ent_size = 0x8;
	       svDevice->elp_pst.num_ents = 0x6;
	  }
	  else
	  {
	       if(svDevice->getName() == "SvSG2010")
	       {
		    svDevice->elp_lst.offset   = 0x4f80; 
		    svDevice->elp_pst.offset   = 0x4f20;
	       }
	       else
	       {
		    svDevice->elp_lst.offset   = 0x1800; 
		    svDevice->elp_pst.offset   = 0x1E00;
	       }
	       svDevice->elp_lst.ent_size = 0x40;
	       svDevice->elp_lst.num_ents = 0x2;
	       svDevice->elp_pst.ent_size = 0x8;
	       svDevice->elp_pst.num_ents = 0x2;
	  }
     }
     else
     {
	  if(svDevice->spc_header.elp_offset == 0xffffffff)
	  {
	       return SG_SUCCESS;
	  }
	  if(client->getSocketSize() < (sizeof(sg_spc_elp_t) + sizeof(U32))*2)
	  {
	     if ( client->isConnectionState() == false ) {
		if(client->getSocketSize() != 0)
		   client->m_flush();
		qWarning("*** isConnectionState() == false " );
		initSvFabric();		
	     }
	     return SG_ERROR;
	  }	  
	  client->read_elp(&svDevice->elp_lst);
	  client->read4bytes(&client->status);
	  if(client->status == SG_ERROR)
	       qWarning("SvFabric::setRemotePortsBundled elp_lst read error");	
	  
	  client->read_elp(&svDevice->elp_pst);
	  client->read4bytes(&client->status);
	  if(client->status == SG_ERROR)
	       qWarning("SvFabric::setRemotePortsBundled elp_pst read error");	
     }  
     return SG_SUCCESS;
}

//-------------------------------------------------setRemotePortsBundled
int SvFabric::setRemotePortsBundled(SvDevice * svDevice)
{
     U32 lstCSR[2*SG_GRAPH_COMP_PORT_MAX];
     U32 pstCSR[SG_GRAPH_COMP_PORT_MAX];
     U32 portToLinkMap[SG_GRAPH_COMP_PORT_MAX];
     U32 linkPartnerTEN[2*SG_GRAPH_COMP_PORT_MAX];
     U32 linkDiffPair[2*SG_GRAPH_COMP_PORT_MAX];
     U32 defaultCoSCredit[2*SG_GRAPH_COMP_PORT_MAX];
     U32 i, reg_offset;

     memset(lstCSR, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);
     memset(pstCSR, 0, sizeof(U32)*SG_GRAPH_COMP_PORT_MAX);
     memset(portToLinkMap, 0, sizeof(U32)*SG_GRAPH_COMP_PORT_MAX);
     memset(linkPartnerTEN, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);
     memset(linkDiffPair, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);
     memset(defaultCoSCredit, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);

     if(SvClient::svagent_version != OLD_SVAGENT_VERSION) 
     {
	  if(svDevice->spc_header.elp_offset == 0xffffffff) 
	  {
	       lstCSR[0] = 0xffffffff;
	       setPorts(svDevice, lstCSR, portToLinkMap, linkPartnerTEN, pstCSR, linkDiffPair);
	       return SG_SUCCESS;
	  }
	  if(svDevice->elp_lst.num_ents > 2*SG_GRAPH_COMP_PORT_MAX)
	       svDevice->elp_lst.num_ents = 2*SG_GRAPH_COMP_PORT_MAX;
	  if(svDevice->elp_pst.num_ents > SG_GRAPH_COMP_PORT_MAX)
	       svDevice->elp_pst.num_ents = SG_GRAPH_COMP_PORT_MAX;	  
	  if(svDevice->elp_pst.next == 0xffffffff || svDevice->elp_pst.next == 0xffffffff)
	       return SG_SUCCESS;
     }
     if(client->getSocketSize() < 
	(U32)(svDevice->elp_lst.num_ents*6*sizeof(U32) + svDevice->elp_pst.num_ents*3*sizeof(U32)))
	  return SG_ERROR;

     i = svDevice->elp_lst.num_ents - 1;
     
     for(reg_offset=svDevice->elp_lst.offset + i*svDevice->elp_lst.ent_size; reg_offset >= svDevice->elp_lst.offset; 
	 reg_offset=reg_offset - svDevice->elp_lst.ent_size, --i)
     {	     
	if(i == (U32)(-1))
	{       
	   qWarning( "in setRemotePortsBundled elp_lst.offset error");
	   return SG_ERROR;
	}	       
	  client->status = SG_ERROR;
	  client->read4bytes(&lstCSR[i]);
	  client->read4bytes(&linkPartnerTEN[i]);
	  client->read4bytes(&client->status);
	  if(client->status == SG_ERROR)
	       qWarning("SvFabric::setRemotePortsBundled elp_lst read error");	
	  
	  client->read4bytes(&linkDiffPair[i]);
	  client->read4bytes(&defaultCoSCredit[i]);
	  client->read4bytes(&client->status);
	  if(client->status == SG_ERROR)
	       qWarning("SvFabric::setRemotePortsBundled elp_lst linkDiffPair read error");	

	  if((lstCSR[i] != 0xffffffff) && (lstCSR[i]&0x20)>>5) //is parent
	       if(svDevice->getAdjFID(i) != 0xffffffff)
		    svDevice->readParentFid = svDevice->getAdjFID(i);
     }
     i = svDevice->elp_pst.num_ents - 1;
     for(reg_offset=svDevice->elp_pst.offset + i*svDevice->elp_pst.ent_size; reg_offset >= svDevice->elp_pst.offset; 
	 reg_offset=reg_offset - svDevice->elp_pst.ent_size, --i) 
     {	   
	if(i == (U32)(-1))
	{       
	   qWarning( "in setRemotePortsBundled elp_pst.offset error");
	   return SG_ERROR;
	}	       
	  client->status = SG_ERROR;
	  client->read4bytes(&portToLinkMap[i]);
	  client->read4bytes(&pstCSR[i]);
	  client->read4bytes(&client->status);
	  
	  if(client->status == SG_ERROR)
	       qWarning("SvFabric::setRemotePortsBundled elp_pst read error");	
     }
     setPorts(svDevice, lstCSR, portToLinkMap, linkPartnerTEN, pstCSR, linkDiffPair);
     return SG_SUCCESS;
}
int SvFabric::setPorts(SvDevice * svDevice, U32 *lstCSR, U32 *portToLinkMap, U32 *linkPartnerTEN, U32 *pstCSR, U32 *linkDiffPair)
{
     U32 port, link;
     int numberOfTheLinks;

     if(lstCSR[0] == 0xffffffff)
     {
	  svDevice->setReadFail(true);
	  isShowLegend = true;
	  return SG_SUCCESS;
     }
     for(port = 0; port < svDevice->elp_pst.num_ents; port++)
     {
	  if(svDevice->getAdjFID(port) != (U32)(-1))
	  {
	       numberOfTheLinks = 0;
	       for(link = 0; link < svDevice->elp_lst.num_ents; link++)
	       {
		    if (portToLinkMap[port]&(1<<link) || //is Port Up
			(svDevice->getName() == "SvSG3010" && (svDevice->spc_header.hwrev == 1) && portToLinkMap[port]&(1<<4*link)))
		    {
		       linkDiffPair[link] = linkDiffPair[link]&0xff0000; //SG_LNK_DIFF_PAIR_MASK
		       if (linkDiffPair[link]) //is diff pair
		       {
			  if ((lstCSR[link]&0xff00) == 0xff00 ) //is LinkSync
			  {
			     numberOfTheLinks++;
			     if(numberOfTheLinks == 1)
				svDevice->link[port] = link;
			     if ((lstCSR[link]&0x1000000) == 0 || //is LinkEna bit: 24
				 (linkPartnerTEN[link]&8) == 0 ||
				 pstCSR[port]&1 == 0)                   //is port Up
			     {
				svDevice->setTrafficEnable(port, false);
				isShowLegend = true;
			     }
			     else 
			     {
				if(numberOfTheLinks == 2)
				{
				   svDevice->setPortBundled(port, true);
				   svDevice->bundledLink[port] = link;
				   isShowLegend = true;
				}
				if(numberOfTheLinks == 3)
				   qWarning("Bundled error: numberOfTheLinks == 3");
			     }
			     if (linkDiffPair[link] != 0xff0000) //is diff pair
			     {
				 svDevice->setLinkFragile(port, true);
#ifdef SV_TEST_LINKS
				 isShowLegend = true;
#endif
			     }
			     else
			     {
				 svDevice->setLinkFragile(port, false);
			     }
			  } //is LinkSync
		       }
		       else
		       {
			  svDevice->setLinkFragile(port, true);
			  isShowLegend = true;
		       }
		    }
	       } //link loop
	       if(!numberOfTheLinks)
	       {
		    svDevice->setLinkSync(port, false);
		    isShowLegend = true;
	       }
	  }
     } //port loop
     return SG_SUCCESS;
}
//-------------------------------------------------updatePortFidsState
int SvFabric::updatePortFidsState()
{
     if(mismatchLinks)
     {
	  showMismatchLinks = false;
	  delete mismatchLinks;
	  mismatchLinks = 0;
     }
     if(reg)
	  delete reg;
     reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
     reg->version  = 0;
     reg->num_regs = 1;     
     for(U32 i = 0; i < svDevices->count(); i++)
     {	
	  reg->fid = svDevices->at(i)->getFID();  
	  getReadPortFids(svDevices->at(i));
     }
     if(reg)
	  delete reg;
     reg = 0;
     if(mismatchLinks)
	  showMismatchLinks = true;

     return SG_SUCCESS;
}

//-------------------------------------------------getReadPortFids
int SvFabric::getReadPortFids(SvDevice * svDevice)
{
     U32 lstCSR[2*SG_GRAPH_COMP_PORT_MAX];
     U32 pstCSR[SG_GRAPH_COMP_PORT_MAX];
     U32 portToLinkMap[SG_GRAPH_COMP_PORT_MAX];
     U32 linkPartnerTEN[2*SG_GRAPH_COMP_PORT_MAX];
     U32 linkDiffPair[2*SG_GRAPH_COMP_PORT_MAX];
     U32 i, reg_offset;

     memset(lstCSR, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);
     memset(pstCSR, 0, sizeof(U32)*SG_GRAPH_COMP_PORT_MAX);
     memset(portToLinkMap, 0, sizeof(U32)*SG_GRAPH_COMP_PORT_MAX);
     memset(linkPartnerTEN, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);
     memset(linkDiffPair, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);
     
     if(svDevice->spc_header.elp_offset != 0xffffffff)
     {
	  elp_lst_pst_get_info(svDevice->spc_header.elp_offset, &(svDevice->elp_lst), &(svDevice->elp_pst));

	  if(svDevice->elp_lst.num_ents > 2*SG_GRAPH_COMP_PORT_MAX)
	       svDevice->elp_lst.num_ents = 2*SG_GRAPH_COMP_PORT_MAX;
	  if(svDevice->elp_pst.num_ents > SG_GRAPH_COMP_PORT_MAX)
	       svDevice->elp_pst.num_ents = SG_GRAPH_COMP_PORT_MAX;	  
	  i = svDevice->elp_lst.num_ents - 1;
	  for(reg_offset=svDevice->elp_lst.offset + i*svDevice->elp_lst.ent_size; reg_offset >= svDevice->elp_lst.offset; 
	      reg_offset=reg_offset - svDevice->elp_lst.ent_size, --i)
	  {	     
	     m_read_reg(reg_offset, &lstCSR[i], sizeof(U32));
	     m_read_reg(reg_offset + sizeof(U32), &linkPartnerTEN[i], sizeof(U32));
	     m_read_reg(reg_offset + SG_LSTDPSBCNT, &linkDiffPair[i], sizeof(U32));

	       if((lstCSR[i] != 0xffffffff) && (lstCSR[i]&0x20)>>5) //is parent
		     if(svDevice->getAdjFID(i) != 0xffffffff)
			  svDevice->readParentFid = svDevice->getAdjFID(i);
	  }
	  i = svDevice->elp_pst.num_ents - 1;
	  for(reg_offset=svDevice->elp_pst.offset + i*svDevice->elp_pst.ent_size; reg_offset >= svDevice->elp_pst.offset; 
	      reg_offset=reg_offset - svDevice->elp_pst.ent_size, --i) 
	  {	    
	       m_read_reg(reg_offset, &portToLinkMap[i], sizeof(U32));
	       m_read_reg(reg_offset + sizeof(U32), &pstCSR[i], sizeof(U32));
	  }
     }
     else
	  lstCSR[0] = 0xffffffff;

     setReadPortFids(svDevice, lstCSR, portToLinkMap, linkPartnerTEN, pstCSR, linkDiffPair);
     return SG_SUCCESS;
}

int SvFabric::setReadPortFids(SvDevice * svDevice, U32 *lstCSR, U32 *portToLinkMap, U32 *linkPartnerTEN, U32 *pstCSR, U32 *linkDiffPair)
{
     U32 port, link;
     int numberOfTheLinks;
     
     if(lstCSR[0] == 0xffffffff)
     {
	  svDevice->setReadFail(true);
	  isShowLegend = true;
	  return SG_SUCCESS;
     }
     for(port = 0; port < svDevice->elp_pst.num_ents; port++)
     {
	  numberOfTheLinks = 0;
	  for(link = 0; link < svDevice->elp_lst.num_ents; link++)
	  {
	       if (portToLinkMap[port]&(1<<link) || //is Port Up
		   (svDevice->getName() == "SvSG3010" && (svDevice->spc_header.hwrev == 1) && portToLinkMap[port]&(1<<4*link)))
	       {
		    linkDiffPair[link] = linkDiffPair[link]&0xff0000; //SG_LNK_DIFF_PAIR_MASK
		    if (linkDiffPair[link]) //is diff pair
		    {
			 if ((lstCSR[link]&0xff00) == 0xff00 ) //is LinkSync
			 {
			      if ((lstCSR[link]&0x1000000) == 0 || //is LinkEna bit: 24
				  (linkPartnerTEN[link]&8) == 0 ||
				  pstCSR[port]&1 == 0)                   //is port Up
			      {					   //	svDevice->setTrafficEnable(port, false);
				   if(svDevice->getAdjFID(port) == (U32)(-1))
					continue;
				   else
				   {
					if(svDevice->getAdjFID(port) != (linkPartnerTEN[link]&0xffffffe0))
					   error_message += QString("FID " + show_FID(svDevice->getFID()) + " adjacency FID " + 
								    show_FID(svDevice->getAdjFID(port)) +
								    "  -  Port %1/Link %2 inconsistent adjacency :" 
								    "\n       Detected adjacency to"
						  ).arg(port).arg(link);
				      else
					 continue;
				   }
			      }
			      else 
			      {
				   if(svDevice->getAdjFID(port) != (U32)(-1))
				   	continue;
				   
				   numberOfTheLinks++;
				   
				   if(numberOfTheLinks == 2)
				   {                          // svDevice->setPortBundled(port, true);
					error_message += QString("FID " + show_FID(svDevice->getFID()) +
							  "  -  Port %1/Link %2 bundled link \n"
					     ).arg(port).arg(link);
				   }
				   if(numberOfTheLinks == 3)
					error_message += QString("FID " + show_FID(svDevice->getFID()) +
								 "  -  Port %1/Link %2 bundled link(s 3) error\n"
					     ).arg(port).arg(link);

				   error_message += QString("FID " + show_FID(svDevice->getFID()) +
							    "  -  Port %1/Link %2 inconsistent adjacency:"
							    "\n    Detected adjacency to"
					).arg(port).arg(link);	
			      }
			      U32 dstNum = getSvDeviceNum(linkPartnerTEN[link]&0xffffffe0);
			      if( dstNum == svDevices->count())
				   error_message += " unknown FID ";
			      else
			      {
				   error_message += " known FID ";
				   if(!mismatchLinks)
				   {
				        mismatchLinks = new SvLinks(); 
					CHECK_PTR( mismatchLinks );
					mismatchLinks->setAutoDelete(true);
				   }
				   U32 srcNum = svDevice->getSvDeviceNum();
				   U32 mislink, portTo = getDstPort(srcNum, dstNum);
				   for(mislink = 0; mislink < mismatchLinks->count(); mislink++)
				   {	
					if(mismatchLinks->at(mislink)->src == dstNum &&
					     mismatchLinks->at(mislink)->dst == srcNum)
					{
					     if((int)mismatchLinks->at(mislink)->port_to == 
						svDevices->at(mismatchLinks->at(mislink)->dst)->getMAX())
						  mismatchLinks->at(mislink)->port_to = port;
					     break;
					}
				   }
				   if(mislink == mismatchLinks->count())
				   {
					mismatchLinks->resize(mismatchLinks->size() + 1);
					mismatchLinks->insert(mismatchLinks->size() - 1, 
							      new SvLink(srcNum, port, dstNum, portTo));
				   }
			      }
			      error_message += show_FID(linkPartnerTEN[link]&0xffffffe0) + " \n";	   
			      if (linkDiffPair[link] != 0xff0000) //is diff pair
			      {                                   // svDevice->setLinkFragile(port, true)
				 error_message += QString("FID " + show_FID(svDevice->getFID()) +
							  "  -  Port %1/Link %2 fragile link \n"
				      ).arg(port).arg(link);
			      }
			 } //is LinkSync
		    } //is diff pair
	       }
	  } //link loop
     } // port loop
     return SG_SUCCESS;
}
SvLink::SvLink( U32 _src, U32 _port_from, U32 _dst, U32 _port_to)
{
     src = _src;
     port_from = _port_from;
     dst = _dst;
     port_to = _port_to;
}
void SvFabric::paintMismatchLinks()
{
     if(!mismatchLinks) return;

     QPen pen;
     pen.setWidth(1);
    
     if(moved == false)
     {
	  QFont fabric_font( painter->font());
	  fabric_font.setPointSize( fabric_font.pointSize()+2 );
	  fabric_font.setBold(true);
	  painter->setFont( fabric_font);
	  painter->drawText( QPoint(35, 145), " inconsistent adjacency");     
	  
	  fabric_font.setPointSize( fabric_font.pointSize()-2 ); 
	  fabric_font.setBold(false);
	  painter->setFont( fabric_font);
	  pen.setColor(Qt::magenta); 
     }
     pen.setStyle(DashLine);
     painter->setPen(pen);

     if(moved == false)
     {
	  line.setPoints( 2,  5, 140,  32, 140 );
	  painter->drawPolyline((const QPointArray &)line);
     }
     for(U32 link = 0; link < mismatchLinks->count(); link++)
     {				    
	  paintMismatchLink(link);
     }
}
void SvFabric::paintMismatchLink(U32 link)
{
     drawConnection(mismatchLinks->at(link)->src,
		    mismatchLinks->at(link)->port_from,
		    mismatchLinks->at(link)->dst,
		    mismatchLinks->at(link)->port_to);
}

int SvFabric::updateLinkPortState()
{
   reg = new sg_reg_val_ioctl_t;
   memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
   reg->version  = 0;
   reg->num_regs = 1;     
   for(U32 i = 0; i < svDevices->count(); i++)
   {	
      reg->fid = svDevices->at(i)->getFID();  
      setPortsBundled(svDevices->at(i));
   }
   if(reg)
      delete reg;
   reg = 0;
   return SG_SUCCESS;
}
//-------------------------------------------------setPortsBundled
int SvFabric::setPortsBundled(SvDevice * svDevice)
{
     U32 lstCSR[2*SG_GRAPH_COMP_PORT_MAX];
     U32 pstCSR[SG_GRAPH_COMP_PORT_MAX];
     U32 portToLinkMap[SG_GRAPH_COMP_PORT_MAX];
     U32 linkPartnerTEN[2*SG_GRAPH_COMP_PORT_MAX];
     U32 linkDiffPair[2*SG_GRAPH_COMP_PORT_MAX];
     U32 i, reg_offset;

     memset(lstCSR, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);
     memset(pstCSR, 0, sizeof(U32)*SG_GRAPH_COMP_PORT_MAX);
     memset(portToLinkMap, 0, sizeof(U32)*SG_GRAPH_COMP_PORT_MAX);
     memset(linkPartnerTEN, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);
     memset(linkDiffPair, 0, sizeof(U32)*2*SG_GRAPH_COMP_PORT_MAX);

     reg->num_regs = 1;
     if(svDevice->spc_header.elp_offset != 0xffffffff)
     {
	  elp_lst_pst_get_info(svDevice->spc_header.elp_offset, &(svDevice->elp_lst), &(svDevice->elp_pst));

	  if(svDevice->elp_lst.num_ents > 2*SG_GRAPH_COMP_PORT_MAX)
	       svDevice->elp_lst.num_ents = 2*SG_GRAPH_COMP_PORT_MAX;
	  if(svDevice->elp_pst.num_ents > SG_GRAPH_COMP_PORT_MAX)
	       svDevice->elp_pst.num_ents = SG_GRAPH_COMP_PORT_MAX;	  
	  i = svDevice->elp_lst.num_ents - 1;
	  for(reg_offset=svDevice->elp_lst.offset + i*svDevice->elp_lst.ent_size; reg_offset >= svDevice->elp_lst.offset; 
	      reg_offset=reg_offset - svDevice->elp_lst.ent_size, --i)
	  {	     
	     m_read_reg(reg_offset, &lstCSR[i], sizeof(U32));
	     m_read_reg(reg_offset + sizeof(U32), &linkPartnerTEN[i], sizeof(U32));
	     m_read_reg(reg_offset + SG_LSTDPSBCNT, &linkDiffPair[i], sizeof(U32));

	       if((lstCSR[i] != 0xffffffff) && (lstCSR[i]&0x20)>>5) //is parent
		     if(svDevice->getAdjFID(i) != 0xffffffff)
			  svDevice->readParentFid = svDevice->getAdjFID(i);
	  }
	  i = svDevice->elp_pst.num_ents - 1;
	  for(reg_offset=svDevice->elp_pst.offset + i*svDevice->elp_pst.ent_size; reg_offset >= svDevice->elp_pst.offset; 
	      reg_offset=reg_offset - svDevice->elp_pst.ent_size, --i) 
	  {	    
	       m_read_reg(reg_offset, &portToLinkMap[i], sizeof(U32));
	       m_read_reg(reg_offset + sizeof(U32), &pstCSR[i], sizeof(U32));
	  }
     }
     else
	  lstCSR[0] = 0xffffffff;

     setPorts(svDevice, lstCSR, portToLinkMap, linkPartnerTEN, pstCSR, linkDiffPair);
     return SG_SUCCESS;
}
bool SvFabric::saveAliasNames()
{
     if(!getDevCount()) return false;
     writeAliasNamesHead(aliasNamesFile, 10);

     for(U32 i = 0; i < svDevices->count(); i++)
     {	
	  if(!svDevices->at(i)->writeAliasNamesToFile
	     (i, aliasNamesFile, QTextStream::hex, 10))
	       return false;    
     }
     return true;
}
//-------------------------------------------------loadAliasName
bool SvFabric::loadAliasNames()
{
     if(!getDevCount()) return false;
    
     QFile f(aliasNamesFile);
     if ( !f.open( IO_ReadOnly) ) {
	  //qWarning(QString("Could not read from %1").arg(file_layout));
	  return false;
     }         
     QTextStream ts( &f );
     ts.setf(QTextStream::hex, QTextStream::basefield);          
     QString  s;

     U32 i=0;
    
     while ( (!ts.eof()) )      // until end of file...
     {
	  s = ts.readLine(); 
	 
	  if(i>1)
	  {	
	       if(getDevCount() <= i - 2 ) 
	       {
		    QMessageBox::warning( this, "About Layout",
					  "Extra nodes in the layout"	
					  "\n\n", "Ok", 0, 0, 0, 1 );
		    return false;
	       }
	       if(!initAliasNamesFromString(s, 16)) return false;
	  } 	  
	  i++;
     }	  
     f.close();
     repaint();          
     show();
     return true;
}
//-------------------------------------initAliasNamesFromString
bool SvFabric::initAliasNamesFromString( QString s, int base)
{
     U32 num;
     QString nde[15];
     bool ok;
     QTextIStream iStream ( &s ); 
    
     for(U32 i = 0; i < 6; i++)
     {
	  iStream >> nde[i];	   	 
     }		
     num = nde[0].toUInt(&ok, 10);

     if(num > getDevCount())return false;

     if(svDevices->at(num - 1)->getFID() == nde[4].toUInt(&ok, base))
     {
	  if(svDevices->at(num - 1)->fid_type == nde[1].toInt(&ok, base))
	  {
	       svDevices->at(num-1)->setAliasName( nde[5] );
	       return true;
	  }
     }
     else 
     {
	  for(U32 i = 0; i < svDevices->count(); i++)
	  {	
	       if(svDevices->at(i)->getFID() == nde[4].toUInt(&ok, base))
	       {
		    if(svDevices->at(i)->fid_type == nde[1].toInt(&ok, base))
		    {
			 svDevices->at(i)->setAliasName( nde[5] );
			 return true;
		    }
	       }
	  }
     }	  
     QMessageBox::warning( this, "Wrong Alias Names", "This Alias Names '" + 
			   aliasNamesFile + "' from different fabric."	
			   "\n\n", "Ok", 0, 0, 0, 1 );
     return false;
}

//-------------------------------------------------saveLayout
bool SvFabric::save_Fabric()
{
     if(!getDevCount()) return false;

     writeHead(fileFabric_hex, 10); 

     for(U32 i = 0; i < svDevices->count(); i++)
     {	
	  if(!svDevices->at(i)->writeToFile //node info
	     (i, fileFabric_hex, SG_SvSG1010_CURRENT_PORT_MAX, QTextStream::hex, 10))
	       return false;
     }
     return true;
}
//----------------------------------------saveLayout
bool SvFabric::saveLayout()
{
     if(!getDevCount()) return false;

     writeLayuotHead(file_layout, 10);

     for(U32 i = 0; i < svDevices->count(); i++)
     {	
	  if(!svDevices->at(i)->writeLayoutToFile
	     (i, file_layout, QTextStream::hex, 10))
	       return false;    
     }
     return true;
}

//-------------------------------------------------loadLayout
bool SvFabric::loadLayout()
{
     if(!getDevCount()) return false;
    
     QFile f(file_layout);
     if ( !f.open( IO_ReadOnly) ) {
	  //qWarning(QString("Could not read from %1").arg(file_layout));
	  return false;
     }         
     QTextStream ts( &f );
     ts.setf(QTextStream::hex, QTextStream::basefield);          
     QString  s;

     U32 i=0;
    
     while ( (!ts.eof()) )      // until end of file...
     {
	  s = ts.readLine(); 
	 
	  if(i>1)
	  {	
	       if(getDevCount() <= i - 2 ) 
	       {
		    QMessageBox::warning( this, "About Layout",
					  "Extra nodes in the layout"	
					  "\n\n", "Ok", 0, 0, 0, 1 );
		    return false;
	       }
	       if(!initLayoutFromString(s, 16)) return false;
	  } 	  
	  i++;
     }	  
     f.close();
     repaint();          
     show();
     return true;
}
//-----------------------------------------------------------initRegFromString
bool SvFabric::initLayoutFromString( QString s, int base)
{
     U32 num;
     QString nde[15];
     bool ok;
     QTextIStream iStream ( &s ); 
    
     for(U32 i = 0; i < 9; i++)
     {
	  iStream >> nde[i];	   	 
     }		
     num = nde[0].toUInt(&ok, 10);

     if(num > getDevCount())return false;
     if(num == 1)
     {
	  iStream >> nde[9];
	  SvDevice::D = nde[9].toInt(&ok, 10);
	  STEP = (int)(scaleSize*SvDevice::D);
     }
     if(svDevices->at(num-1)->fid == nde[4].toUInt(&ok, base) &&
	svDevices->at(num-1)->fid_type == nde[1].toInt(&ok, base))
     {
	  int x, y;
	  base = 10;
	  svDevices->at(num-1)->setAliasName( nde[5] );
	  svDevices->at(num-1)->rotate = nde[8].toInt(&ok, base);
	  
	  x = nde[6].toInt(&ok, base);  
	  y = nde[7].toInt(&ok, base);
	  
	  svDevices->at(num-1)->set_Geomety(x, y);
	  return true;
     }
     else 
     {
	  for(U32 i = 0; i < svDevices->count(); i++)
	  {	
	       if(svDevices->at(i)->fid == nde[4].toUInt(&ok, base) &&
		  svDevices->at(i)->fid_type == nde[1].toInt(&ok, base))
	       {
		    int x, y;
		    base = 10;
		    svDevices->at(num-1)->setAliasName( nde[5] );
		    svDevices->at(num-1)->rotate = nde[8].toInt(&ok, base);
		    
		    x = nde[6].toInt(&ok, base);  
		    y = nde[7].toInt(&ok, base);
		    
		    svDevices->at(i)->set_Geomety(x, y);
		    return true;
	       }    
	  }
     }	  
     QMessageBox::warning( this, "Wrong Layout", "This Layout '" + 
			   file_layout + "' from different fabric."	
			   "\n\n", "Ok", 0, 0, 0, 1 );
     return false;
}
//----------------------------------------------------------------initFromFile
/////////////////////////////////////////////////////////////////////////////////////
void SvFabric::initFromFile(QString readFabric, QString  freadReg, int base)
{    
//     qWarning(QString(" read from  %1").arg(readFabric));
     QFile f(readFabric);
     if ( !f.open( IO_ReadOnly) ) {
	  //qWarning(QString("Could not read from %1").arg(readFabric));
	  return;
     }          
     QTextStream ts( &f );
     ts.setf(QTextStream::hex, QTextStream::basefield);          
     QString  s;
     sg_spc_hdr_t spc_header;

     U32 i=0;

     local_fid = 0xffffffff;

     if(freadReg == "")
     {
	  while ( (!ts.eof()) )      // until end of file...
	  {
	       s = ts.readLine(); 
	 
	       if(i>1)
	       {	
		    initNodeFromString(s, base);

		    if((node->fid_type != 1) && (node->fid_type != 2) && (node->fid_type != 4) && (node->fid_type != BRIDGE_ID) &&
		       (node->fid_type != 3) && (node->fid_type != 5) && (node->fid_type != 6) )
		    {	
			    error_message += QString("Illegal Device ID %1 detected on FID " + 
					     show_FID( node->curr_fid ) +
					     "\nFatal Error: Unable to continue.\n").arg(node->fid_type);	
			 qWarning("initFromFile(): " + error_message);
			 f.close();
			 return;
		    } 
		    if(node->curr_fid == 0xFFFFFFE0)
		    {		       
			 qWarning("node->curr_fid == 0xFFFFFFE0 (7/7/7777777) ");
			 isFFFFFFE0 = true;
			 if(getDevCount()) 
			 {
			      node->prev_fid = node->curr_fid;    
			      continue;
			 }
			 else
			      lnode->local_fid = 0xFFFFFFE0;
		    }
		    memset(&spc_header, 0xff, sizeof(sg_spc_hdr_t));
		    reg->fid      = node->curr_fid; 
		    reg->offset   = 0;
		    reg->num_regs = sizeof(sg_spc_hdr_t)/sizeof(U32);
		    reg->buf = &(spc_header.vid);

		    if(!processNode())
		    {
			 f.close(); 		   
			 return;
		    }
		    if(getDevCount())
		    {
			 if(m_turn_path == 0 && node->fid_type == 1)
			      local_fid = node->curr_fid;  
			 svDevices->at(getDevCount() - 1)->readParentFid = 
			      svDevices->at(getDevCount() - 1)->parentFid;
		    }
	       } 	  
	       i++;
	  }
	  if(isInitSvDevices ())
	       qWarning("SvDevices OK!");
	  
	  f.close(); 
     }
//--------------------------------------------------------------------
     else
     {
	  QFile f1(freadReg);	   
	  if ( !f1.open( IO_ReadOnly) ) {
	       //qWarning(QString("Could not read from  %1").arg(freadReg));
	       f.close(); 
	       return;
	  }
	  QTextStream ts1( &f1 );
	  ts1.setf(QTextStream::hex, QTextStream::basefield);
     
	  QString s1;
      
	  while ( (!ts.eof()) )      // until end of file...
	  {
	       s = ts.readLine(); 
	       s1 = ts1.readLine();   // line of text excluding '\n'
	       if(i>1)
	       {	
		    initNodeFromString(s, base);

		    if((node->fid_type != 1) && (node->fid_type != 2) && (node->fid_type != 4) && (node->fid_type != BRIDGE_ID) &&
		       (node->fid_type != 3) && (node->fid_type != 5) && (node->fid_type != 6) )
		    {	
			    error_message += QString("Illegal Device ID %1 detected on FID " + 
					     show_FID( node->curr_fid ) +
					     "\nFatal Error: Unable to continue.\n").arg(node->fid_type);	
			 qWarning("initFromFile(): " + error_message);
			 f.close();
			 return;
		    } 
		    if(node->curr_fid == 0xFFFFFFE0)
		    {		       
			 qWarning("node->curr_fid == 0xFFFFFFE0 (7/7/7777777) ");
			 isFFFFFFE0 = true;
			 if(getDevCount()) 
			 {
			      node->prev_fid = node->curr_fid;    
			 }
			 else
			      lnode->local_fid = 0xFFFFFFE0;
		    }
		    memset(&spc_header, 0xff, sizeof(sg_spc_hdr_t));
		    reg->fid      = node->curr_fid;  
		    reg->offset   = 0;
		    reg->num_regs = sizeof(sg_spc_hdr_t)/sizeof(U32);
		    reg->buf = &(spc_header.vid);

		    if(!processNode())
		    {
			 f.close(); 
			 f1.close();
			 return;
		    }
		    if(getDevCount())
		    {
			 if(m_turn_path == 0 && node->fid_type == 1)
			      local_fid = node->curr_fid;  
			 svDevices->at(getDevCount() - 1)->readParentFid = 
			      svDevices->at(getDevCount() - 1)->parentFid;

			 initRegFromString( s1 );

			 if(write_to_file)
			      if(!svDevices->at(getDevCount()-1)->writeRegToFile
				 (getDevCount()-1, fwrite_reg))
			      {
				   f.close(); 
				   f1.close();
				   return;
			      }
		    }
	       } 	  
	       i++;
	  }
	  if(isInitSvDevices ())
	       qWarning("SvDevices OK!");
	  
	  f.close(); 
	  f1.close(); 
     }
//---------------------------------------------------------
     if(local_fid == 0xffffffff)
	  local_fid = SvDevice::root;  
     local_num = findSvDeviceNum(local_fid);
}
//-----------------------------------------------------------initRegFromString
void SvFabric::initRegFromString( QString s )
{
     QString nde[MAX_REG];
     bool ok;

     QTextIStream iStream ( &s ); 
     iStream >> nde[0];  
	
     if(reg->buf != 0)
	  for(U32 i = 0; i < MAX_REG; i++)
	  {
	       iStream >>  nde[i]; 	 
	       ((U32 *)(reg->buf))[i] = nde[i].toUInt(&ok, 16);	  
	  }		    
}
//----------------------------------------------------------initFromFile
void SvFabric::initRegFromFile(QString flename)
{
     QFile f1(flename);
	   
     if ( !f1.open( IO_ReadOnly) ) {
	  //qWarning(QString("Could not read from  %1").arg(flename));
	  //return;
     }
     QTextStream ts1( &f1 );

     QString  s1;
    
     U32 ii=0;
     while ( (!ts1.eof()) )        // until end of file...
     {
	  s1 = ts1.readLine();
	  if(ii>1)
	  { 	       
	       if(getDevCount())
	       {	
		    if(ii-2>=svDevices->count())
			 break;
		    initRegFromString( s1 );

		    svDevices->at(ii-2)->writeRegToFile
			 (ii-2, fwrite_reg);
		    s1="";
	       }
	  }	              
	  ii++;
     } 
     f1.close();
}
//-----------------------------------------------------------initNodeFromString
void SvFabric::initNodeFromString(QString s, int base)
{
     U32 i,  num;
     QString nde[16];
     bool ok;
     QTextIStream iStream ( &s ); 
    
     for(i = 0; i < SG_SvSG1010_CURRENT_PORT_MAX + 7; i++)
     {
	  iStream >> nde[i];
	   
	  if(i > 3 && i < SG_SvSG1010_CURRENT_PORT_MAX + 4)
	       node->adj_fid_port[i-4] = nde[i].toUInt(&ok, base);   
     }		
     num               = nde[0].toUInt(&ok, base);
     node->fid_type    = nde[1].toUInt(&ok, base);

     node->curr_fid    = nde[2].toUInt(&ok, base);
     node->prev_fid    = nde[3].toUInt(&ok, base);

     node->graph_state = nde[SG_SvSG1010_CURRENT_PORT_MAX + 4].toUInt(&ok, base);
     node->version     = nde[SG_SvSG1010_CURRENT_PORT_MAX + 5].toUInt(&ok, base);

     if(nde[SG_SvSG1010_CURRENT_PORT_MAX + 6] != "")
	  m_turn_path  = nde[SG_SvSG1010_CURRENT_PORT_MAX + 6].toUInt(&ok, base);
     else
	  m_turn_path  = node->curr_fid;

     if(SG_SvSG1010_CURRENT_PORT_MAX == 6)
	  for(i = 0; i < 3; i++)
	  {	 	   	  
	       node->adj_fid_port[i+6] = (U32)(-1);   
	  }	
}
//----------------------------------------------------------initFromFile2-
void SvFabric::initConnFromFile(QString flename)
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
   
     QFile f(flename);
	   
     if ( !f.open( IO_ReadOnly) ) {
	  qWarning(QString("Could not read to %1").arg(flename));
	  return;
     }         
     QTextStream ts( &f );
     QString  s;
   
     U32 ii=0;
     while ( (!ts.eof()) )        // until end of file...
     {
	  s = ts.readLine();
	  if(ii>1)
	  {			      
	       conn->resize(connCount+1);
	       conn->insert(connCount, new sg_get_nxt_conn_ioctl_t);
	       initConnFromString( s, connCount);		     
	       connCount++;
	       s="";		     	    
	  }	              
	  ii++;
     } 
     f.close(); 
}
//-----------------------------------------------------------initRegFromString
void SvFabric::initConnFromString( QString s, int connCount )
{
     QString nde[ SG_MAX_CONN_FIELD + 1];
     bool ok;
     U32 i;
     QTextIStream iStream ( &s ); 
     iStream >> nde[0]; 
	     
     for( i = 0; i < SG_MAX_CONN_FIELD + 1; i++)
     {
	  iStream >>  nde[i]; 	 
     }		
     i = 0;
     conn->at(connCount)->path_spec.conn_handle = nde[i++].toULong(&ok, 16);
     conn->at(connCount)->path_spec.size        = nde[i++].toULong(&ok, 16);
     conn->at(connCount)->src_fid               = nde[i++].toULong(&ok, 16);
     conn->at(connCount)->path_spec.dst.fid     = nde[i++].toULong(&ok, 16);
     conn->at(connCount)->path_spec.src.channel = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.dst.channel = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.CoS         = nde[i++].toUShort(&ok, 16);	
     conn->at(connCount)->path_spec.u0.turn_path= nde[i++].toULong(&ok, 16);
     //if(verb_flag) option
     conn->at(connCount)->path_spec.gen_param[ARUBA_STE_AND_PTE_INDEX] = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.gen_param[ARUBA_BAR_INDEX] = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.num_paths        = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.src.flags        = nde[i++].toUShort(&ok, 16);
     conn->at(connCount)->path_spec.dst.flags        = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.ms_bits          = nde[i++].toULong(&ok, 16);
     conn->at(connCount)->path_spec.src.pred_rd_amt  = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.dst.path_prot[0] = nde[i++].toULong(&ok, 16);
     conn->at(connCount)->path_spec.dst.path_prot[1] = nde[i++].toULong(&ok, 16);
     conn->at(connCount)->path_spec.mcast_group      = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.flags            = nde[i++].toUInt(&ok, 16);
     conn->at(connCount)->path_spec.dst.trans_addr   = nde[i++].toULong(&ok, 16);
     conn->at(connCount)->path_spec.src.trans_addr   = nde[i++].toULong(&ok, 16); 
     conn->at(connCount)->conn_state                 = nde[i++].toUInt(&ok, 16);

     conn->at(connCount)->path_spec.version          = m_fabric_version;

     if( terminus < svDevices->count() )
	  if(svDevices->at(terminus)->getFID() == conn->at(connCount)->path_spec.dst.fid)
	       m_turn_path = connCount;
     i = 0;
}
void SvFabric::fitInTheFrame()
{
     int D_limit;
     if(deviceMatrix->count() > 4 || max_col > 9) 
     {
	  scaleSize = 1.7;
     }
     if(getDevCount() == 1)
	  D_limit = (int)(frameHeight/(2*(deviceMatrix->count()+0.5)));
     else if(deviceMatrix->count() == 1)
	  D_limit = (int)(frameHeight/(2*(deviceMatrix->count()+2.3)));
     else
     {
	  D_limit = (int)(frameHeight/(scaleSize*(deviceMatrix->count()+0.8)));
     }

     if( D_limit > 80)
	  SvDevice::D = 80;
     else if( D_limit < 40)
     {
	if(max_col > 15)
	{
	   if( D_limit < 33)
	      SvDevice::D = 33;
	}
	else
	   SvDevice::D = 40;
     }
     else
	  SvDevice::D = D_limit;
          
     STEP = (int)(scaleSize*SvDevice::D);
     
     if(SvDevice::D < 60)
	  SvDevice::FONT = 7;
     else
	  SvDevice::FONT = 8;     
}

//----------------------------------------------------------------svDeviceLayout
void SvFabric::svDeviceLayout(U32 countSvDevice)//sort svDevices in rows by TC
{
     U32 col = 0;
     U32 row = svDevices->at(countSvDevice)->getTC();
     if(SvIOCTL::m_maxTC < SG_GET_TC(svDevices->at(countSvDevice)->getFID()))
	  SvIOCTL::m_maxTC = SG_GET_TC(svDevices->at(countSvDevice)->getFID());

     if(countSvDevice == 0)
	   rWith_max_col = row;

     if((((svDevices->at(countSvDevice)->getTURNS() == 07777777) || 
	  (svDevices->at(countSvDevice)->getTURNS() == 07777767) || 
	  (svDevices->at(countSvDevice)->getTURNS() == 07777757)) && 
	 (svDevices->at(countSvDevice)->getTC() == 07)) || 
	( svDevices->at(countSvDevice)->getMaxAdj() == 0))
     {
	  if(deviceMatrix->size() < 2)
	  {
	     if(row || (svDevices->at(countSvDevice)->getMaxAdj() == 0 && countSvDevice != local_num))
		rWith_max_col = row = 1;
	     max_col = col;
	  }
	  else
	       row = deviceMatrix->size() - 1;		   
     }
     if(row >= deviceMatrix->size())
     {
	  deviceMatrix->resize(row+1);
	  for(U32 ii = 0; ii < deviceMatrix->size(); ii++) 
	       if(deviceMatrix->at(ii) == 0)
	       {
		    deviceMatrix->insert(ii, new RowOfSvDevices ());
		    CHECK_PTR( deviceMatrix->at(ii) );
	       }
     }
     col = deviceMatrix->at(row)->count();
     deviceMatrix->at(row)->resize(col+1);
     deviceMatrix->at(row)->insert(col, svDevices->at(countSvDevice));

     QPoint *point = new QPoint( (1 + col)*STEP, (1 + row)*STEP );
     CHECK_PTR( point );

     deviceMatrix->at(row)->at(col)->set_Geomety( point );

     if(max_col < col)
     {
	  max_col = col;
	  rWith_max_col = row;
     }
}
//------------------------------------------------------------------putSvDevicesInOrder
void SvFabric::putSvDevicesInOrder()  //inside the row
{	  
     U32 colCount = 0, col = 0, row = 0;

     if(deviceMatrix->count() && deviceMatrix->at(0) && deviceMatrix->at(0)->count() > 2)
     {
	for(col = 0; col < deviceMatrix->at(0)->count(); col++)
	{  
	   if(svDevices->at(local_num)->getAdjFID(0) == deviceMatrix->at(0)->at(col)->getFID())
	   {
	      if(col == 0)
		 break;
	      else if(col == 1)
	      {
		 if(svDevices->at(local_num)->getFID() == deviceMatrix->at(0)->at(0)->getFID())
		    break;
	      }
	      //sort row					
	      SvDevice * tSvDevice;
	      tSvDevice = deviceMatrix->at(0)->at(0);
	      deviceMatrix->at(0)->insert(0, deviceMatrix->at(0)->at(col));
	      deviceMatrix->at(0)->at(0)->setColNum(0);
	      deviceMatrix->at(0)->insert(col, tSvDevice);
	      deviceMatrix->at(0)->at(col)->setColNum(col);
	      break;
	   }	     
	}     
     }
       for(row = 0; row < deviceMatrix->count()-1; row++)
     {
	  colCount = 0;
	  for(col = 0; col < deviceMatrix->at(row)->count(); col++)
	  {  
	       if(deviceMatrix->at(row)->at(col)->getTC()==0)
	       {
		    if(deviceMatrix->at(row)->at(col)->getFID() ==  svDevices->at(local_num)->getFID())//local_fid)
			 continue;					 
	       }
	       for(U32 adj = 0; adj<deviceMatrix->at(row)->at(col)->portFids->count(); adj++)
	       {
		    if(deviceMatrix->at(row)->at(col)->getAdjFID(adj) !=
		       ((U32)(-1) || (deviceMatrix->at(row)->at(col)->getParentFID())))
		    {
			 for(U32 isadj = 0; isadj < deviceMatrix->at(row+1)->count(); isadj++)
			 {
			      if(deviceMatrix->at(row)->at(col)->getAdjFID(adj) ==
				 deviceMatrix->at(row+1)->at(isadj)->getFID() )
			      {
				    if(deviceMatrix->at(row+1)->at(isadj)->getParentFID() != 
				      deviceMatrix->at(row)->at(col)->getFID())
				    {
					if(!isInitSvDevices ())
					     deviceMatrix->at(row)->at(col)->childNum--;
					continue;
				    }
				   //sort row					
				   SvDevice * tSvDevice;
				   tSvDevice = deviceMatrix->at(row + 1)->at(colCount);
				   deviceMatrix->at(row + 1)->insert(colCount, deviceMatrix->at(row + 1)->at(isadj));
				   deviceMatrix->at(row + 1)->at(colCount)->setColNum(colCount);
				   deviceMatrix->at(row + 1)->insert(isadj, tSvDevice);
				   deviceMatrix->at(row + 1)->at(isadj)->setColNum(isadj);
				   colCount++;
			      }				   
			 }	       			
		    }			 
	       }		 	       	       	  
	  }
     }
}
//----------------------------------------------------------------treeLayout
/////////////////////////////////////////////////////////////////////////////////////
void SvFabric::treeLayout()
{    
     if(!getDevCount()) return;

     readyRotate();

     U32 colCount = 0, col = 0, row = 0;

     if(deviceMatrix->count() == 1)
     {
	  U32 temp = 0;

	  col = local_num;

	  if( col == svDevices->count() )
	  {
	       qWarning("SvFabric::treeLayout() FID not found!");
	       return;
	  }
	  svDevices->at(col)->set_Geomety( (int)((max_col/2 + 3)*STEP),(int)(0.7*STEP) );
	  for(U32 adj = 0; adj < svDevices->at(col)->portFids->count(); adj++)
	  {			
	       if(svDevices->at(col)->getAdjFID(adj) !=
		  ((U32)(-1) ))
	       {				      
		    temp = findSvDeviceNum
			 ( svDevices->at(col)->getAdjFID(adj) );

		    if( temp == svDevices->count() )
		    {
			 qWarning("SvFabric::treeLayout() FID not found!");
			 return;
		    }    			     
		    colCount++;
		    if(getDevCount() <= 2)
		    {
			 svDevices->at(temp)->set_Geomety
			      	 ( (int)((max_col/2 + 3)*STEP),
				(int)((2.5 + row)*STEP ));
		    }
		    else
		    {
		    svDevices->at(temp)->set_Geomety
			 ( (int)((max_col/2 + 3)*STEP +  
				 pow(-1, colCount)*STEP),
			   (int)((2.5 + row)*STEP ));

		    if(svDevices->at(temp)->getName() != "SvSG1010")
			 svDevices->at(temp)->rotate = 1 + 2*(colCount -1);
		    }
	       }
	  }
     }
     else
     {
	  int jump = 0, numConn, prx, pry, topLeftX;
	  int numAdj = 0, numAdjWithSameTC = 0, adjOfTCzero = 1;
	  double widthForOne;
//----------------------------------------------------------------
	  for(row = 0; row < deviceMatrix->count()-1; row++)
	  {
	       colCount = 0;
	       for(col = 0; col < deviceMatrix->at(row)->count(); col++)
	       {
		    numAdj = 0;
		    numAdjWithSameTC = 0;		    
		    if(deviceMatrix->at(row)->at(col)->getTC()==0)
		    {
			 double adjustment;
			 if(deviceMatrix->count() > 3 && max_col > 3 && deviceMatrix->at(rWith_max_col)->count() > 4)
			      adjustment = 1 + 1.5*(deviceMatrix->count()/7);
			 else
			 {
			      if(getDevCount() > 5)
				   adjustment = 2;
			      else
				   adjustment = 3;
			 }
			 if(deviceMatrix->at(row)->at(col)->getFID() ==  svDevices->at(local_num)->getFID())
			 {		 
			      deviceMatrix->at(row)->at(col)->set_Geomety  //for root
				   ( (int)((max_col/deviceMatrix->at(row)->count()+adjustment)*STEP), 
				     (int)((0.1 + row)*STEP ));
			      continue;
			 }
			 if(deviceMatrix->at(row)->at(col)->getTURNS()==0)
			 {
			      deviceMatrix->at(row)->at(col)->set_Geomety  //for 0/0/N
				   ( (int)(max_col*adjOfTCzero/deviceMatrix->at(row)->count()+adjustment)*STEP, 
				     (1 + row)*STEP );
			      adjOfTCzero++;
			 }
		    }
//adj--------------------------------------------------------------------------------
		    for(U32 adj = 0; adj<deviceMatrix->at(row)->at(col)->portFids->count(); adj++)
		    {		
			 if(deviceMatrix->at(row)->at(col)->getAdjFID(adj) !=
			    ((U32)(-1) || (deviceMatrix->at(row)->at(col)->getParentFID())))
			 {
//isadj------------------------------------------------------------------------------
			      for(U32 isadj = 0; isadj < deviceMatrix->at(row+1)->count(); isadj++)
			      {
				   if(deviceMatrix->at(row)->at(col)->getAdjFID(adj) ==
				      deviceMatrix->at(row+1)->at(isadj)->getFID() && 
				      ((deviceMatrix->at(row+1)->at(isadj)->getParentFID() == 
				       deviceMatrix->at(row)->at(col)->getFID() )))
#if 0
					//||
					//deviceMatrix->at(row+1)->at(isadj)->getParentFID() ==
					//deviceMatrix->at(row+1)->at(isadj)->getFID() )))
#endif	
				   {

					numAdj++;	
					if(deviceMatrix->at(row+1)->count() < deviceMatrix->at(row)->count())
					     widthForOne=((1+max_col)*2/deviceMatrix->at(row+1)->count())*STEP;
					else
					     widthForOne=((1+max_col)*3/deviceMatrix->at(row+1)->count())*STEP;

					if(row == 0 && max_col > 7)
					{
					     if(deviceMatrix->at(row + 1)->at(isadj)->getchildNum() == 0)
						  widthForOne = (int)(widthForOne*0.5);
					     else if(deviceMatrix->at(row + 1)->at(isadj)->getchildNum() == 1)
						widthForOne = (int)(widthForOne*0.6);
					     else if(deviceMatrix->at(row + 1)->at(isadj)->getchildNum() == 2)
						widthForOne = (int)(widthForOne*0.8);
					}
					numConn=(deviceMatrix->at(row)->at(col)->getchildNum() + 1);  
					topLeftX=deviceMatrix->at(row)->at(col)->rect.topLeft().x();
					prx=(int)((numAdj*widthForOne/numConn) + 
						  (topLeftX - 0.5*widthForOne));

					if(isSameTCconnected(deviceMatrix->at(row+1)->at(isadj)))
					{
					     jump = 1; 
					     numAdjWithSameTC++;
					}
					pry = (int)((1 + row + 1)*STEP + 
						    (double)(jump*coef*STEP*(pow(-1, numAdjWithSameTC))));//jump
	
					if(deviceMatrix->at(row)->at(col)->getchildNum() == 1)
					{
					     prx = topLeftX;
					}
					deviceMatrix->at(row + 1)->at(isadj)->set_Geomety
					     (prx, pry);			

					if( colCount > 0 && ((row + 1) < deviceMatrix->count()) && 
					    colCount < deviceMatrix->at(row + 1)->count()) 
					{
					     if( (int)(deviceMatrix->at(row + 1)->at(colCount-1)->rect.topLeft().x() +
						 STEP*0.7) > deviceMatrix->at(row + 1)->at(colCount)->rect.topLeft().x() )
					     {
						  prx = (int)(deviceMatrix->at(row + 1)->at
							      (colCount-1)->rect.topLeft().x() + STEP* 0.7);
						  deviceMatrix->at(row + 1)->at(colCount)->set_Geomety
						       (prx, pry);
					     }
					}
					colCount++;
					jump = 0;
				   }				   
			      }	// isadj loop
			 }
		    } // adj loop
		    if( row > 0 && col > 0 ) 
		    {
			 if( (int)(deviceMatrix->at(row)->at(col-1)->rect.topLeft().x() + STEP*0.7) > 
			     deviceMatrix->at(row)->at(col)->rect.topLeft().x() )
			 {
			      deviceMatrix->at(row)->at(col)->set_Geomety
				   ((int)(deviceMatrix->at(row)->at(col-1)->rect.topLeft().x() + STEP*0.7), 
				    deviceMatrix->at(row)->at(col-1)->rect.topLeft().y());
			 } 
		    } 
	       }// col loop
	       if( (colCount > 0) && (colCount < deviceMatrix->at(row + 1)->count()) )
	       {		    // set halh-duplex(not a child) and ... nodes
		    for(U32 ckcol = 0; ckcol < deviceMatrix->at(row + 1)->count() - colCount; ckcol++)
		    {
			 if( ((int)(deviceMatrix->at(row + 1)->at(colCount-1+ckcol)->rect.topLeft().x() + STEP*0.7) > 
			      deviceMatrix->at(row + 1)->at(colCount+ckcol)->rect.topLeft().x()) ||
			     (deviceMatrix->at(row + 1)->at(colCount-1+ckcol)->rect.topLeft().x() < 
			      (int)(deviceMatrix->at(row + 1)->at(colCount+ckcol)->rect.topLeft().x() + STEP*0.8)) )
			 {
			      deviceMatrix->at(row + 1)->at(colCount+ckcol)->set_Geomety
				   ((int)(deviceMatrix->at(row + 1)->at(colCount-1+ckcol)->rect.topLeft().x() + STEP*0.7), 
				    deviceMatrix->at(row + 1)->at(colCount-1+ckcol)->rect.topLeft().y());
			 }  
		    }
	       }
	  }  // row loop
	  if( row < deviceMatrix->count() ) //last row
	  {
	       for(col = 1; col < deviceMatrix->at(row)->count(); col++)
	       {
		    if( (int)(deviceMatrix->at(row)->at(col-1)->rect.topRight().x() + STEP*0.2) > 
			deviceMatrix->at(row)->at(col)->rect.topLeft().x() )
		    {
			 deviceMatrix->at(row)->at(col)->set_Geomety
			      ((int)(deviceMatrix->at(row)->at(col-1)->rect.topRight().x() + STEP*0.2), 
			       deviceMatrix->at(row)->at(col-1)->rect.topLeft().y());
		    } 
	       }
	  } 
     } 
     centerTheFabric();
     isReverseOrder  = false;
}//----------------------------------------------------------------end treeLayout
//------------------------------------------------------------------putSvDevicesInOrder
void SvFabric::putSvDevicesInReverseOrder()  //inside the row
{	  
     U32 colCount = 0, col = 0, row = 0;

     if(deviceMatrix->count() && deviceMatrix->at(0) && deviceMatrix->at(0)->count() > 2)
     {
	for(col = 0; col < deviceMatrix->at(0)->count(); col++)
	{  
	   if(svDevices->at(local_num)->getAdjFID(1) == deviceMatrix->at(0)->at(col)->getFID())
	   {
	      if(col == 0)
		 break;
	      else if(col == 1)
	      {
		 if(svDevices->at(local_num)->getFID() == deviceMatrix->at(0)->at(0)->getFID())
		    break;
	      }
	      //sort row					
	      SvDevice * tSvDevice;
	      tSvDevice = deviceMatrix->at(0)->at(0);
	      deviceMatrix->at(0)->insert(0, deviceMatrix->at(0)->at(col));
	      deviceMatrix->at(0)->at(0)->setColNum(0);
	      deviceMatrix->at(0)->insert(col, tSvDevice);
	      deviceMatrix->at(0)->at(col)->setColNum(col);
	      break;
	   }	     
	}     
     }
     for(row = 0; row < deviceMatrix->count()-1; row++)
     {
	  colCount = 0;
	  for(col = 0; col < deviceMatrix->at(row)->count(); col++)
	  {  
	       if(deviceMatrix->at(row)->at(col)->getTC()==0)
	       {
		    if(deviceMatrix->at(row)->at(col)->getFID() ==  svDevices->at(local_num)->getFID())
			 continue;					 
	       }
	       for(int adj = deviceMatrix->at(row)->at(col)->portFids->count()-1; adj >= 0; adj--)
	       {		
		    if(deviceMatrix->at(row)->at(col)->getAdjFID(adj) !=
		       ((U32)(-1) || (deviceMatrix->at(row)->at(col)->getParentFID())))
		    {
			 for(U32 isadj = 0; isadj < deviceMatrix->at(row+1)->count(); isadj++)
			 {
			      if(deviceMatrix->at(row)->at(col)->getAdjFID(adj) ==
				 deviceMatrix->at(row+1)->at(isadj)->getFID() )
			      {
				   if(deviceMatrix->at(row+1)->at(isadj)->getParentFID() != 
				      deviceMatrix->at(row)->at(col)->getFID())
				   {
					if(!isInitSvDevices ())
					     deviceMatrix->at(row)->at(col)->childNum--;
					     continue;
				   }
				   //sort row					 
				   SvDevice * tSvDevice;
				   tSvDevice = deviceMatrix->at(row + 1)->at(colCount);
				   tSvDevice = deviceMatrix->at(row + 1)->at(colCount);
				   deviceMatrix->at(row + 1)->insert(colCount, deviceMatrix->at(row + 1)->at(isadj));
				   deviceMatrix->at(row + 1)->at(colCount)->setColNum(colCount);			
				   deviceMatrix->at(row + 1)->insert(isadj, tSvDevice);
				   deviceMatrix->at(row + 1)->at(isadj)->setColNum(isadj);
				   colCount++;
			      }				   
			 }	       			
		    }			 
	       }		 	       	       	  
	  }
     }
}
//----------------------------------------------------------------treeLayout
/////////////////////////////////////////////////////////////////////////////////////
void SvFabric::ReversetreeLayout()
{    
     if(!getDevCount()) return;

     readyRotate();

     U32 colCount = 0, col = 0, row = 0;

     if(deviceMatrix->count() == 1)
     {
	  U32 temp = 0;

	  col = local_num;	

	  if( col == svDevices->count() )
	  {
	       qWarning("SvFabric::ReversetreeLayout() FID not found!");
	       return;
	  }
	  svDevices->at(col)->set_Geomety( (int)((max_col/2 + 3)*STEP), (int)(0.7*STEP) );
	  for(U32 adj = 0; adj < svDevices->at(col)->portFids->count(); adj++)
	  {			
	       if(svDevices->at(col)->getAdjFID(adj) !=
		  ((U32)(-1) ))
	       {				      
		    temp = findSvDeviceNum
			 ( svDevices->at(col)->getAdjFID(adj) );

		    if( temp == svDevices->count() )
		    {
			 qWarning("SvFabric::ReversetreeLayout() FID not found!");
			 return;
		    }    			     
		    colCount++;
		    if(getDevCount() <= 2)
		    {
			 svDevices->at(temp)->set_Geomety
			      ( (int)((max_col/2 + 3)*STEP),
				(int)((2.5 + row)*STEP ));
		    }
		    else
		    {
		    svDevices->at(temp)->set_Geomety
			 ( (int)((max_col/2 + 3)*STEP +  
				 pow(-1, colCount)*STEP),
			   (int)((2.5 + row)*STEP ));

		    if(svDevices->at(temp)->getName() == "SvSG2010")
			 svDevices->at(temp)->rotate = 1 + 2*(colCount - 1);
		    }
	       }
	  }
     }
     else
     {
	  int jump = 0, numConn, prx, pry, topLeftX;
	  int numAdj = 0, numAdjWithSameTC = 0, adjOfTCzero = 1;
	  double widthForOne;
//----------------------------------------------------------------
	  for(row = 0; row < deviceMatrix->count()-1; row++)
	  {
	       colCount = 0;
	       for(col = 0; col < deviceMatrix->at(row)->count(); col++)
	       {
		    numAdj = 0;
		    numAdjWithSameTC = 0;		    
		    if(deviceMatrix->at(row)->at(col)->getTC()==0)
		    {
			 double adjustment;
			 if(deviceMatrix->count() > 3 && max_col > 3 && deviceMatrix->at(rWith_max_col)->count() > 4)
			      adjustment = 1 + 1.5*(deviceMatrix->count()/7);
			 else
			 {
			      if(getDevCount() > 5)
				   adjustment = 2;
			      else
				   adjustment = 3;
			 }					    
			 if(deviceMatrix->at(row)->at(col)->getFID() == svDevices->at(local_num)->getFID())
			 {		 
			      deviceMatrix->at(row)->at(col)->set_Geomety  //for root
				   ( (int)((max_col/deviceMatrix->at(row)->count()+adjustment)*STEP), 
				     (int)((0.1 + row)*STEP) );
			      continue;
			 }
			 if(deviceMatrix->at(row)->at(col)->getTURNS()==0)
			 {
			      deviceMatrix->at(row)->at(col)->set_Geomety  //for 0/0/N
				   ( (int)(max_col*adjOfTCzero/deviceMatrix->at(row)->count()+adjustment)*STEP, 
				     (1 + row)*STEP );
			      adjOfTCzero++;
			 }
		    }
//adj--------------------------------------------------------------------------------
		    for(int adj = deviceMatrix->at(row)->at(col)->portFids->count()-1; adj >= 0; adj--)
		    {		
			 if(deviceMatrix->at(row)->at(col)->getAdjFID(adj) !=
			    ((U32)(-1) || (deviceMatrix->at(row)->at(col)->getParentFID())))
			 {
//isadj------------------------------------------------------------------------------
			      for(U32 isadj = 0; isadj < deviceMatrix->at(row+1)->count(); isadj++)
			      {
				   if(deviceMatrix->at(row)->at(col)->getAdjFID(adj) ==
				      deviceMatrix->at(row+1)->at(isadj)->getFID() && 
				      ((deviceMatrix->at(row+1)->at(isadj)->getParentFID() == 
					deviceMatrix->at(row)->at(col)->getFID() )))
#if 0
					||
					deviceMatrix->at(row+1)->at(isadj)->getParentFID() ==
					deviceMatrix->at(row+1)->at(isadj)->getFID() )))
#endif	
				   {
					numAdj++;	
					if(deviceMatrix->at(row+1)->count() < deviceMatrix->at(row)->count())
					     widthForOne=((1+max_col)*2/deviceMatrix->at(row+1)->count())*STEP;
					else
					     widthForOne=((1+max_col)*3/deviceMatrix->at(row+1)->count())*STEP;

					if(row == 0 && max_col > 7)
					{
					     if(deviceMatrix->at(row + 1)->at(isadj)->getchildNum() == 0)
						  widthForOne = (int)(widthForOne*0.5);
					     else if(deviceMatrix->at(row + 1)->at(isadj)->getchildNum() == 1)
						widthForOne = (int)(widthForOne*0.6);
					     else if(deviceMatrix->at(row + 1)->at(isadj)->getchildNum() == 2)
						widthForOne = (int)(widthForOne*0.8);
					}
					numConn=(deviceMatrix->at(row)->at(col)->getchildNum() + 1);  
					topLeftX=deviceMatrix->at(row)->at(col)->rect.topLeft().x();
					prx=(int)((numAdj*widthForOne/numConn) + 
						  (topLeftX - 0.5*widthForOne));
					if(isSameTCconnected(deviceMatrix->at(row+1)->at(isadj)))
					{
					     jump = 1; 
					     numAdjWithSameTC++;
					}
					pry = (int)((1 + row + 1)*STEP + 
						    (double)(jump*coef*STEP*pow(-1, numAdjWithSameTC)));//jump

					if(deviceMatrix->at(row)->at(col)->getchildNum() == 1)
					{
					     prx = topLeftX;
					}
					deviceMatrix->at(row + 1)->at(isadj)->set_Geomety
					     (prx, pry);			
					
				       if( colCount > 0 && ((row + 1) < deviceMatrix->count()) && 
					   colCount < deviceMatrix->at(row + 1)->count()) 
				       {
					     if( (int)(deviceMatrix->at(row + 1)->at
						 (colCount-1)->rect.topLeft().x() + STEP*0.7) > 
						 deviceMatrix->at(row + 1)->at(colCount)->rect.topLeft().x() )
					     {
						  prx = (int)(deviceMatrix->at(row + 1)->at
							      (colCount-1)->rect.topLeft().x() + STEP*0.7);
						  deviceMatrix->at(row + 1)->at(colCount)->set_Geomety
						       (prx, pry);
					     }
				       }
				       colCount++;
				       jump = 0;
				   }				   
			      }	
//isadj----------------------------------------------------------------------------
			 }
		    }
		    if( row > 0 && col > 0 ) 
			 if( (int)(deviceMatrix->at(row)->at(col-1)->rect.topLeft().x() + STEP*0.7) > 
			     deviceMatrix->at(row)->at(col)->rect.topLeft().x() )
			 {
			      deviceMatrix->at(row)->at(col)->set_Geomety
				   ((int)(deviceMatrix->at(row)->at(col-1)->rect.topLeft().x() + STEP*0.7), 
				    deviceMatrix->at(row)->at(col-1)->rect.topLeft().y());
			 }  
//adj------------------------------------------------------------------------------
	       }
	       if( (colCount > 0) && (colCount < deviceMatrix->at(row + 1)->count()) )
	       {		    
		    for(U32 ckcol = 0; ckcol < deviceMatrix->at(row + 1)->count() - colCount; ckcol++)
		    {
			 if( ((int)(deviceMatrix->at(row + 1)->at(colCount-1+ckcol)->rect.topLeft().x() + STEP*0.7) > 
			      deviceMatrix->at(row + 1)->at(colCount+ckcol)->rect.topLeft().x()) ||
			     (deviceMatrix->at(row + 1)->at(colCount-1+ckcol)->rect.topLeft().x() < 
			      (int)(deviceMatrix->at(row + 1)->at(colCount+ckcol)->rect.topLeft().x() + STEP*0.8)) )
			 {
			      deviceMatrix->at(row + 1)->at(colCount+ckcol)->set_Geomety
				   ((int)(deviceMatrix->at(row + 1)->at(colCount-1+ckcol)->rect.topLeft().x() + STEP*0.7), 
				    deviceMatrix->at(row + 1)->at(colCount-1+ckcol)->rect.topLeft().y());
			 }  
		    }
	       }
	  }  
	  if( row < deviceMatrix->count() ) //last row
	  {
	       for(col = 1; col < deviceMatrix->at(row)->count(); col++)
	       {
		    if( (int)(deviceMatrix->at(row)->at(col-1)->rect.topRight().x() + STEP*0.2) > 
			deviceMatrix->at(row)->at(col)->rect.topLeft().x() )
		    {
			 deviceMatrix->at(row)->at(col)->set_Geomety
			      ((int)(deviceMatrix->at(row)->at(col-1)->rect.topRight().x() + STEP*0.2), 
			       deviceMatrix->at(row)->at(col-1)->rect.topLeft().y());
		    } 
	       }
	  } 
     } 
     centerTheFabric();
     isReverseOrder  = true;
}//----------------------------------------------------------------end treeLayout
void SvFabric::run()
{
}
int SvFabric::findRightFabricEdge()
{
   if( !getDevCount() || !deviceMatrix->at(rWith_max_col)->count()) return 0;
     int maxCol = deviceMatrix->at(rWith_max_col)->count() - 1;
     int right_edge = (int)(deviceMatrix->at(rWith_max_col)->at(maxCol)->rect.topRight().x() + STEP/5);
     
     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  if( right_edge < (int)(svDevices->at(i)->rect.topRight().x() + STEP/5) )
	       right_edge = (int)(svDevices->at(i)->rect.topRight().x() + STEP/5);
     }    
     return right_edge;
}

int SvFabric::findLeftFabricEdge()
{
     if( !getDevCount() ) return 0;
     int left_edge = (int)(deviceMatrix->at(rWith_max_col)->at(0)->rect.topLeft().x() - STEP/5);
     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  if((int)(svDevices->at(i)->rect.topLeft().x() - STEP/5) < left_edge)
	       left_edge = (int)(svDevices->at(i)->rect.topLeft().x() - STEP/5);
     }	
     return left_edge;
}
int SvFabric::findBottomFabricEdge()
{
     if( !getDevCount() ) return 0;
     int bottom_edge = (int)(deviceMatrix->at(deviceMatrix->count()-1)->at(0)->rect.bottomRight().y() + STEP/5);
     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  if((int)(svDevices->at(i)->rect.bottomRight().y() + STEP/5) > bottom_edge)
	       bottom_edge = (int)(svDevices->at(i)->rect.bottomRight().y() + STEP/5);
     }	
     return bottom_edge;
}
int SvFabric::getSizes(int *right_edge,int *left_edge, int *bottom_edge)
{
   if( !getDevCount() || !deviceMatrix->at(rWith_max_col)->count()) return 0;
     int maxCol = deviceMatrix->at(rWith_max_col)->count() - 1;
     *right_edge  = (int)(deviceMatrix->at(rWith_max_col)->at(maxCol)->rect.topRight().x() + STEP/5);
     *left_edge   = (int)(deviceMatrix->at(rWith_max_col)->at(0)->rect.topLeft().x()) - STEP/5;
     *bottom_edge = (int)(deviceMatrix->at(deviceMatrix->count()-1)->at(0)->rect.bottomRight().y() + STEP/5);

     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  if( *right_edge < (int)(svDevices->at(i)->rect.topRight().x() + STEP/5) )
	       *right_edge = (int)(svDevices->at(i)->rect.topRight().x() + STEP/5);

	  if((int)(svDevices->at(i)->rect.topLeft().x() - STEP/5) < *left_edge)
	       *left_edge = (int)(svDevices->at(i)->rect.topLeft().x() - STEP/5);

	  if((int)(svDevices->at(i)->rect.bottomRight().y() + STEP/5) > *bottom_edge)
	       *bottom_edge = (int)(svDevices->at(i)->rect.bottomRight().y() + STEP/5);
     }	
     return *right_edge - *left_edge ;
}
void SvFabric::centerTheFabric()
{
     if(!getDevCount()) return;
     int left_edge, bottom_edge, right_edge;
     int fabricSize  = getSizes(&right_edge,&left_edge, &bottom_edge);

     if(!isInitSvDevices() ||  zoom < 1)
	  if(frameWidth < fabricSize)
	  {
	       setInitSvDevices();
	       zoom = 1.1;
	       SvDevice::D = (int)((SvDevice::D*frameWidth)/(fabricSize - STEP*0.1));
	       STEP = (int)(scaleSize*SvDevice::D);

	       if(SvDevice::D < 60)
		    SvDevice::FONT = 7;
	       else
		    SvDevice::FONT = 8;   
	       if(isReverseOrder)
	       {
		    ReversetreeLayout();
	       }
	       else
	       {
		    treeLayout();
	       }     
	  }
     fabricSize = getSizes(&right_edge,&left_edge, &bottom_edge);
     
     if(frameWidth > fabricSize)
	  left_edge = (int)(left_edge - (frameWidth - fabricSize)/2);
     
    for(U32 i = 0; i < svDevices->count(); i++)
     {
	  svDevices->at(i)->set_Geomety
	       (svDevices->at(i)->rect.topLeft().x() - left_edge, svDevices->at(i)->rect.topLeft().y());
     }	
     if(frameWidth < fabricSize)
     {
	  resizeX = fabricSize;
     }
     else
     {
	  resizeX = frameWidth;
     }
     if(frameHeight < bottom_edge)
     {
	  resizeY = bottom_edge;
     }
     else
     {
	  resizeY = frameHeight;
     }
     centerX = (int)(frameWidth/2);
     centerY = 0; 
}
void SvFabric::adjustFabricSize(int *fabricSize, int *right_edge, 
				int *left_edge, int *bottom_edge)
{
     if(!getDevCount()) return;
     int height_D = (int)((SvDevice::D*frameHeight)/(*bottom_edge + STEP*0.1));
     int width_D = (int)((SvDevice::D*frameWidth)/(*fabricSize + STEP*0.1));

     if(height_D >= width_D)	
	  SvDevice::D = width_D;
     else
	  SvDevice::D = height_D;
     
     if( SvDevice::D > 80)
	  SvDevice::D = 80;
     else if( SvDevice::D < 40)
     {
	if(max_col > 15)
	{
	   if( SvDevice::D < 33)
	      SvDevice::D = 33;
	}
	else
	   SvDevice::D = 40;
     }     
     if(SvDevice::D < 60)
	  SvDevice::FONT = 7;
     else
	  SvDevice::FONT = 8;  

     zoom = SvDevice::D*scaleSize/STEP;
     STEP = (int)(scaleSize*SvDevice::D);

     if(zoom > 0.995 && zoom < 1.003)
	  zoom = 1;
     else
     {
	  for(U32 ii = 0; ii < svDevices->count(); ii++) 
	  {
	       QPoint temp = svDevices->at(ii)->rect.topLeft()*zoom; 
	       svDevices->at(ii)->set_Geomety( &(temp) );
	  }    
     }
     *fabricSize = getSizes(right_edge, left_edge, bottom_edge);
}
void SvFabric::fitInFabricGraph()
{
     if(!getDevCount()) return;
     int left_edge, bottom_edge, right_edge;
     int fabricSize = getSizes(&right_edge,&left_edge, &bottom_edge);

     if(frameHeight < bottom_edge || frameWidth < fabricSize)
	  adjustFabricSize(&fabricSize, &right_edge, &left_edge, &bottom_edge);	  
     else
     {
	  if(SvDevice::D < 80)
	       adjustFabricSize(&fabricSize, &right_edge, &left_edge, &bottom_edge);
     }
     if(frameWidth > fabricSize)
     {
	  left_edge = (int)(left_edge - (frameWidth - fabricSize)/2);
     }
     
     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  svDevices->at(i)->set_Geomety
	       (svDevices->at(i)->rect.topLeft().x() - left_edge, 
		svDevices->at(i)->rect.topLeft().y());
     }	
     if(frameWidth < fabricSize)
     {
	  resizeX = fabricSize;
     }
     else
     {
	  resizeX = frameWidth;
     }
     if(frameHeight < bottom_edge)
     {
	  resizeY = bottom_edge;
     }
     else
     {
	  resizeY = frameHeight;
     }
     centerX = (int)(frameWidth/2);
     centerY = 0; 
}

//----------------------------------------------------------------~View()
SvFabric::~SvFabric()
{
     if(Win)
     {
	  Win->setCaption( Win->caption() + " - " + QTime::currentTime().toString() + " stopped time." );
	  stopTimers();
     }
#ifndef QT_NO_PRINTER
     delete printer;
#endif
     delete svDevices;	   
     delete pict;
     delete painter;
     delete deviceMatrix;
     if(conn)
	  delete conn;
     if(reg)
	  delete reg;
     if(display)
	  delete display;
     if(CSR)
          delete CSR;
     if(getDevCount() && windows)
	  delete windows;
}
/////////////////////////////////////////////////////////////////// -painting
void SvFabric::printFabric()
{
     if( !getDevCount() )
     {
	  QMessageBox::warning( this, "Print info",
				"No nodes in the fabric!"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  return;
     }

#ifndef QT_NO_PRINTER
     if ( printer->setup( this ) ) {
	  QPainter * paint = painter;
	  painter = new QPainter;
	  if ( !painter->begin( printer ) )
	       return;
	  double coeff = 1;
	  int top = -13;
	  int left_edge, bottom_edge, right_edge;
	  int fabricSize  = getSizes(&right_edge,&left_edge, &bottom_edge);
	  int frame_width = 944;
	  int frame_height= 800;
	  	  
	  if((double)bottom_edge/fabricSize < (double)frame_height/frame_width)
	  {
	       if(fabricSize > frame_width)
	       {
		    coeff = (double)frame_width/(fabricSize + 3*STEP/5);
		    left_edge = (int)(left_edge*coeff - 5);
	       }
	  }
	  else
	  {
	       if(bottom_edge > frame_height)
	       {
		    coeff = (double)frame_height/(bottom_edge + 3*STEP/5);
		    left_edge = (int)(left_edge*coeff + (frame_width - fabricSize*coeff)/2);
		    if(frame_width - fabricSize*coeff > 0 &&  (frameWidth - frame_width > 0))
		    {
			 left_edge = (int)((frameWidth - frame_width)*coeff/2);
		    }
		    else
			 left_edge = (int)(left_edge*coeff);
	       }
	  }
	  painter->scale(coeff, coeff);

	  if((frame_width - fabricSize*coeff) > STEP)// && (frameWidth - frame_width > STEP)
	  {
	       left_edge = (int)((frameWidth - frame_width)*coeff/2);
	  }
	  else
	       left_edge = (int)(left_edge*coeff);
	  painter->setWindow( left_edge, top, frame_width, frame_height );      
	  paintingFabric();
	  delete painter;
	  painter = paint;
     }
#else
	  QMessageBox::warning( this, "Print info",
				"No QT Printer"	
				"\n\n", "Ok", 0, 0, 0, 1 );

#endif
}
////////////////////////////////  connect file  ///////////////////////////
//----------------------------------------------------------------showPopup
void SvFabric::showPopup(U32 i)
{
     CSR->setCaption( svDevices->at(i)->showFID() + " " + svDevices->at(i)->getDeviceName());
     if(svDevices->at(i)->getDeviceName() == "SG1010")
     {
	  if(CSR->isItemEnabled(SV_MAKE_MULTICAST))
	  {
	       CSR->setItemEnabled(SV_SHOW_CONNECTION, false);
	       CSR->setItemEnabled(SV_MAKE_MULTICAST,  false);
	       CSR->setItemEnabled(SV_SHOW_MULTICAST,  false);
	  }
     }
     else
     {
	  if(CSR->isItemEnabled(SV_MAKE_MULTICAST) == false)
	  {
	       CSR->setItemEnabled(SV_SHOW_CONNECTION, true);
	       CSR->setItemEnabled(SV_MAKE_MULTICAST,  true);
	       CSR->setItemEnabled(SV_SHOW_MULTICAST,  true);
	       
	  }
     }
     repaint(false);
     CSR->exec(QCursor::pos());
}
void SvFabric::mouseDoubleClickEvent ( QMouseEvent * e )
{
     if( !getDevCount() ) return;
     QWidget::mouseDoubleClickEvent( e );
     drawNodeLinesNum  = svDevices->count();
     moved = false;
     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  svDevices->at(i)->setSelected(false);
	  if( svDevices->at(i)->rect.contains( e->pos() )) 
	  {	      
	       drawNodeLinesNum = i;
	  }
     }
     showConnPath  = false;	     
     isPaintShortPath= false;
     showAllShortPaths = false;
     showCalcShortPaths= false;
     isPaintRealShortPath= false;
     isPaintRealShortPaths = false;
     showMismatchLinks = false;

     if(mismatchLinks)
     {
	  delete mismatchLinks;
	  mismatchLinks = 0;
     }
     if(path_list)
     {
	  delete path_list;                   
	  path_list = 0;
	  m_path_list_entries = 0;
	  m_turn_path = (U32)(-1);
     }
     repaint();
} 
//-----------------------------------------------------showPicture
void SvFabric::showPicture()
{
     draw_Picture = true; 
     repaint();   
     show();
}
//-----------------------------------------------------savePicture
void SvFabric::savePicture()
{
     painter->begin(pict);

     QBrush brush=Qt::white;
     painter->setBrush( brush);

     double coeff = 1;
     int top = -5;
     int left_edge, bottom_edge, right_edge;
     int fabricSize  = getSizes(&right_edge,&left_edge, &bottom_edge);
     
     if((double)bottom_edge/fabricSize < (double)frameHeight/frameWidth)
     {
	  if(fabricSize > frameWidth)
	  {
	       coeff = (double)frameWidth/(fabricSize + 3*STEP/5);
	  }
     }
     else
     {
	  if(bottom_edge > frameHeight)
	  {
	       coeff = (double)frameHeight/(bottom_edge + 3*STEP/5);
	  }
     }
     if(coeff < 1)
     {
	  painter->scale(coeff, coeff);
	  left_edge = (int)(left_edge*coeff);	  
	  painter->setWindow( left_edge, top, frameWidth, frameHeight );      
     }
     paintingFabric();
     
     painter->end();  
     pict->save( pictureFile );
}
//----------------------------------------------------------------paintEvent
/////////////////////////////////////////////////////////////////////////////////////////////////////
void SvFabric::paintEvent( QPaintEvent * )
{    
     painter->begin(this);

     QBrush brush = Qt::white;
     painter->setBrush( brush);

     if(draw_Picture)
     {
	  pict->load( pictureFile );
	  painter->drawPicture(*pict);
     }
     else
     {	 
	  paintingFabric();
     } 
     painter->end();
}
//-------------------------------------------------paintingFabric()
void SvFabric::paintingFabric()
{
     if(!getDevCount()) return;
	 
     if(moved)
     {
	  moveShape();
     }
     else
     {
	  paintPortConnByTC(false);// rotate nodes
	  paintView();              //paint fabric
	  showLocalFID(); 	 
     }
     if(showTreeCon || showConnection || (drawNodeLinesNum < getDevCount()))         
	  paintPortConnByTC(true);  //paint links 
    
     if(isPaintRealShortPaths)   //show IOCTL all Paths
       paintRealShortPaths(); 

     if(showConnPath)	         //show IOCTL onnection Path
	  paintConnectionPath();	

     if(showCalcShortPaths)    //show All Calc Shortest Paths up to 2
	  paintShortPath();       

     if(showAllShortPaths)     //show All Calc Shortest Paths to all nodes
	  paintAllShortPaths();

     if(isPaintRealShortPath) 	 //show IOCTL Shortest Path	       
	  paintRealShortPath();    

     if(showMismatchLinks) 	 //show IOCTL Mismatch Links	       
	  paintMismatchLinks();    
}
//--------------------------------------------------mousePressEvent
void SvFabric::mousePressEvent( QMouseEvent * e )    
{
     if(!getDevCount()) return;
     if(display) 
	  if(display->isActiveWindow())
	       display->hide();	 

     QWidget::mousePressEvent( e );	 
     point = QPoint( e->pos());
     moved = false;

     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  if( svDevices->at(i)->rect.contains( e->pos() )) 
	  {     	
	       if(terminus >= svDevices->count())
		    terminus = i;
	       origin = terminus; 		
	       terminus = i; 
	       svDevices->at(i)->setSelected();

	       showConnPath = false; 
	       isPaintShortPath = false;
	       isPaintRealShortPath = false;
	       isPaintRealShortPaths = false;
	       showAllShortPaths = false;
	       showCalcShortPaths = false;
	       showMismatchLinks = false;	       
	       if(mismatchLinks)
	       {
		    delete mismatchLinks;
		    mismatchLinks = 0;
	       }
	       if(path_list)
	       {
		    delete path_list;                   
		    path_list = 0;
		    m_path_list_entries = 0;
		    m_turn_path = (U32)(-1);
	       }
	       if( e->button() & LeftButton)
	       {		   
		    redrawIt = i;			   
		    if( e->state() & ShiftButton )
		    {
			 if(vfile_fab == "")
			 {
			      showIOCTLShortPath();			 

			      if(e->state() & ControlButton)
				   showCalcShortestPaths();
			 }
			 else
			      showCalcShortestPaths();
		    }
		    else
			 if( e->state() & ControlButton )	
			       if(vfile_fab == "")
				    showConnectionPath();	
	       }
	       if( e->button() & RightButton )
	       {	
		    if( e->state() & ControlButton)
		    {	
			 if( e->state() & ShiftButton )
			 {
			      if(vfile_fab == "")
				   showAllPaths();	
			 }		      
			 else
			      showAllshortestPaths();
		    }
		    else
			 showPopup(i);
	       }     	       
	  }
     }        
     if(showAllShortPaths && terminus < svDevices->count())
	  svDevices->at(terminus)->setSelected();
     if(eraseLane)
	  erase(); 

      repaint(false);
}//------------------------------------------------------------------- end mousePressEvent
void SvFabric::showIOCTLShortPath()
{		
     if(origin >= svDevices->count() || terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(origin)->setSelected(false);
	  svDevices->at(terminus)->setSelected(false);
	  return;
     }               
     if( terminus == origin ){
	  QMessageBox::warning( this, "Starview info",
				"Operation requires two nodes selected"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }	
     if(Win) stopTimers();
     if(calcRealShortestPath(svDevices->at(origin)->getFID(), 
			     svDevices->at(terminus)->getFID()) == SG_SUCCESS)
	  isPaintRealShortPath = true;
     else
     {
	  isPaintRealShortPath = false;
	  if( m_turn_path == (U32)(-1))
	       QMessageBox::about( 0, "Shortest Path Status ",
				   "Error: get_path_ioctl unsuccessful." );
	  if( m_turn_path == 0xffffffe0)
	       QMessageBox::warning( 0, "path Status",		  
				     "No path exists.",		
				     "OK", 0, 0, 0, 1);	  
     }
}
void SvFabric::showConnectionPath()
{	
     if(origin < svDevices->count() &&
	terminus < svDevices->count())		
     {
	  if( !sg_isDriverOpen ){
	       QMessageBox::warning( this, "Driver info",
				     "StarView failed to open connection with the driver."	
				     "\n\n", "Ok", 0, 0, 0, 1 );
	       svDevices->at(origin)->setSelected(false);
	       svDevices->at(terminus)->setSelected(false);
	       return;
	  }               
	  if( terminus == origin ){
	       QMessageBox::warning( this, "Starview info",
				"Operation requires two nodes selected"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	       svDevices->at(terminus)->setSelected(false);
	       return;
	  }
	  m_get_ioctl_conn( svDevices->at(origin)->getFID(),
			    svDevices->at(terminus)->getFID());
	  showConnPath = true;	
     }
     else
	  showConnPath = false; 	
}
void SvFabric::showAllPaths()
{
     if(origin < svDevices->count() && terminus < svDevices->count())		
     {  
	  if( !sg_isDriverOpen ){
	       QMessageBox::warning( this, "Driver info",
				     "StarView failed to open connection with the driver."	
				     "\n\n", "Ok", 0, 0, 0, 1 );
	       svDevices->at(origin)->setSelected(false);
	       svDevices->at(terminus)->setSelected(false);
	       return;
	  }          
	  if( terminus == origin ){
	       QMessageBox::warning( this, "Starview info",
				     "Operation requires two nodes selected"	
				     "\n\n", "Ok", 0, 0, 0, 1 );
	       svDevices->at(terminus)->setSelected(false);
	       return;
	  }
	  if(vfile_fab == "")
	  {
	       if(calcRealShortestPaths(svDevices->at(origin)->getFID(), 
					svDevices->at(terminus)->getFID())==SG_SUCCESS)
	       {
		    if(m_path_list_entries)
		    {
			 showAllPathsWin();
			 isPaintRealShortPaths = true;
			 moved = false;
		    }
		    else
		    {
			 isPaintRealShortPaths = false;
			 QMessageBox::warning( this,  "Path List Status",
					       "Error: Zero paths",
					       "OK", 0, 0, 0, 1);
		    }
	       }
	       else
	       {
		    isPaintRealShortPaths = false;
		    QMessageBox::warning( this,  "Path List Status",
					  "Error: sf_get_path_list_ioctl_t \n unsuccessful.",
					  "OK", 0, 0, 0, 1);	
	       }
	  }    				
     }
}
void SvFabric::paintThePath(int row, int col, int button, const QPoint & mousePos)
{
     QPoint temp;
     col = 0;button = 0; temp = mousePos;
     if(path_list == 0) return;

     origin      = ((SvTableWindow *)(display->ws->activeWindow()))->range[0];
     terminus    = ((SvTableWindow *)(display->ws->activeWindow()))->range[1];
     m_turn_path = path_list[row];

     isPaintRealShortPath = true;
     isPaintRealShortPaths = false;
     repaint();
}
void SvFabric::paintTheAllPaths(int col)
{
     if(path_list == 0 || col != 0) return;

     origin   = ((SvTableWindow *)(display->ws->activeWindow()))->range[0];
     terminus = ((SvTableWindow *)(display->ws->activeWindow()))->range[1];

     isPaintRealShortPath  = false;
     isPaintRealShortPaths = true;
     repaint();
}
void SvFabric::showAllPathsWin()
{
     if(!getDevCount() || !path_list || 
	terminus >= svDevices->count() )return;

     int size, entry = 0;
     QString str;
     clrCnt = 0;
     isTableExist("_All_Paths");
     
     mdiWin->table->setNumRows( m_path_list_entries );
     mdiWin->table->setNumCols( 1 );

     mdiWin->range[0] = origin;
     mdiWin->range[1] = terminus;
     mdiWin->table->horizontalHeader()->setLabel(0,"   Paths         ");

     for(entry = 0; entry < m_path_list_entries; entry++)
     {
	  m_turn_path = path_list[entry];
	  str = paintRealShortPath();
	  if(str == " ")
	  {
	       TableItem * item = new TableItem(mdiWin->table,QTableItem::Never, "   ");
	       item->g.setColor( QColorGroup::Base, red);
	       mdiWin->table->setItem(entry, 0, item ); 	       
	       str = str.sprintf(" %s",(const char *)show_FID( m_turn_path));
	  }
	  mdiWin->table->setText(entry, 0, str );
     }
     mdiWin->table->adjustColumn( 0 );

     mdiWin->table->setCurrentCell(-1, -1);
     if( mdiWin->table->numRows() < 10)
	  size = (int)(mdiWin->table->rowHeight(0)*(mdiWin->table->numRows() + 1.3));
     else
	   size = (int)(mdiWin->table->rowHeight(0)*11.3);
     display->menuBar()->hide();
     display->show();
     display->showNormal();           
     mdiWin->showMaximized();
     display->resize((int)(2.3*mdiWin->table->columnWidth(0)), size );
     connect( mdiWin->table, SIGNAL(clicked( int, int, int, const QPoint & )), 
	      this,SLOT(paintThePath(int, int, int, const QPoint &)) );
     connect( mdiWin->table->horizontalHeader(), SIGNAL(clicked(int )), 
	      this,SLOT(paintTheAllPaths(int )) );
}
void SvFabric::paintRealShortPaths()
{     
     if(!path_list)return;
     clrCnt = 0;
     for(int entry = 0; entry < m_path_list_entries; entry++)
     {
	  m_turn_path = path_list[entry];
	  paintRealShortPath();
     }
}
//---------------------------------------------------------paintRealShortPath
QString SvFabric::paintRealShortPath()
{
     QString s = " "; 

     if( origin < svDevices->count() && terminus < svDevices->count() && 
	 terminus != origin && m_turn_path != (U32)(-1) && m_turn_path != 0xffffffe0)
     {     	  
	  svDevices->at(origin)->setSelected();
	  svDevices->at(terminus)->setSelected();
	  U32 portTo, dst = terminus, src = origin;
	  U32 portFrom = SG_GET_PFN( m_turn_path );
	  U32 ctTURNS  = SG_GET_TC( m_turn_path );

	  if(svDevices->at(src)->getMAX() <= (int)portFrom || 
	     svDevices->at(src)->getAdjFID(portFrom) == (U32)(-1))
	        return s;

	  int y;
	  if(SvDevice::D < 60)
	       y = 8; 
	  else
	       y = 12; 
 
	  U32 sPath[7] = {SG_GET_TURN0( m_turn_path ),
			  SG_GET_TURN1( m_turn_path ),
			  SG_GET_TURN2( m_turn_path ),
			  SG_GET_TURN3( m_turn_path ),
			  SG_GET_TURN4( m_turn_path ),
			  SG_GET_TURN5( m_turn_path ),
			  SG_GET_TURN6( m_turn_path )};

	  if(isPaintRealShortPaths || isPaintRealShortPath)
	  {
	       QPen pen;
	       pen.setWidth(1); 
	       if(isPaintRealShortPaths)
	       {
		    QColor clr[7] = 
		    { Qt::red, Qt::blue, 
		      Qt::cyan, Qt::green, Qt::darkGreen, Qt::red, Qt::blue,};
		    pen.setColor( clr[ clrCnt%7 ] ); 
		    
		    pen.setStyle((Qt::PenStyle)(2+(clrCnt++)%4));//DashLines
	       }		    
	       if(isPaintRealShortPath)
		    pen.setColor(Qt::blue); 

	       painter->setPen(pen);	      
	  }
	  for(U32 i = 0; i <= ctTURNS; i++)
	  {      
	       dst = getDstSvDevice(src, portFrom);

	       if( dst == svDevices->count() )
		    return s.sprintf( " " );
	  
	       portTo = getDstPort(src, dst);
#if 0
	       if( (int)portTo == svDevices->at(dst)->getMAX() )
	       {
		    painter->drawText( svDevices->at(terminus)->rect.bottomLeft() + 
				       QPoint(-2, y), s.sprintf
				       ("adjacency FID %s not found on FID %s", 
					(const char *)show_FID(svDevices->at(src)->getFID()), 
					(const char *)show_FID(svDevices->at(dst)->getFID()) ) );
		    return s.sprintf( " " );
	       }
#endif	  
	       if(isPaintRealShortPaths || isPaintRealShortPath)
		    drawConnection(src, portFrom, dst, portTo);	

	       src = dst;

	       portFrom = (portTo + sPath[i] + 1)%svDevices->at(dst)->getMAX();   

	       if(i < ctTURNS)
		    s.prepend((const QString& )QString("%1").setNum(sPath[i]));
	  }	
	  if( s == " " )
	  {
	       if(svDevices->at(dst)->getFID() != svDevices->at(terminus)->getFID())
		    return s;
	       else
		    s = "N";
	  }
	  s = s.sprintf(" %d/%d/%s", SG_GET_PFN( m_turn_path ), ctTURNS, (const char *)(s));

	  if(isPaintRealShortPath)
	       painter->drawText( svDevices->at(terminus)->rect.bottomLeft() + 
				  QPoint(-2, y), " Path" + s);
     }
     return s;
}
//---------------------------------------------------------paintConnectionPath
void SvFabric::paintConnectionPath()
{
     if(origin >= svDevices->count() && terminus >= svDevices->count()) return;
     if( conn->count()== 0 || m_turn_path >= conn->count() ||
	 m_turn_path == (U32)(-1) || m_turn_path == 0xffffffe0)
     {
	  showConnPath = false;
	  QMessageBox::warning( this, "Connection Status",		  
				"No connection exists.",		
				"OK", 0, 0, 0, 1);	  
	  return;
     }
     svDevices->at(origin)->setSelected();
     svDevices->at(terminus)->setSelected();

     QString strTURNS = " "; 
     U32 portTo, dst = terminus, src = origin;
     U32 portFrom = SG_GET_PFN( conn->at(m_turn_path)->path_spec.u0.turn_path );
     U32 ctTURNS = SG_GET_TC( conn->at(m_turn_path)->path_spec.u0.turn_path );
     int y;
     if(SvDevice::D < 60)
	  y = 8; 
     else
	  y = 12; 
     
     U32 connPath[7] ={SG_GET_TURN0( conn->at(m_turn_path)->path_spec.u0.turn_path ),
		       SG_GET_TURN1( conn->at(m_turn_path)->path_spec.u0.turn_path ),
		       SG_GET_TURN2( conn->at(m_turn_path)->path_spec.u0.turn_path ),
		       SG_GET_TURN3( conn->at(m_turn_path)->path_spec.u0.turn_path ),
		       SG_GET_TURN4( conn->at(m_turn_path)->path_spec.u0.turn_path ),
		       SG_GET_TURN5( conn->at(m_turn_path)->path_spec.u0.turn_path ),
		       SG_GET_TURN6( conn->at(m_turn_path)->path_spec.u0.turn_path )};
     QPen pen;
     pen.setWidth(1); 
     pen.setColor(Qt::blue); 
     painter->setPen(pen);

     for(U32 i = 0; i <= ctTURNS; i++)
     {    
	  dst = getDstSvDevice(src, portFrom);
	  if( dst == svDevices->count() )
	       return;
	  
	  portTo = getDstPort(src, dst);
#if 0
	  if( (int)portTo == svDevices->at(dst)->getMAX() )
	  {
	       painter->drawText( svDevices->at(terminus)->rect.bottomLeft() + 
				  QPoint(-6, y), strTURNS.sprintf
				  ("adjacency FID %s not found on FID %s", 
				   (const char *)show_FID(svDevices->at(src)->getFID()), 
				   (const char *)show_FID(svDevices->at(dst)->getFID()) ) );      
	       return;
	  }
#endif	  
	  drawConnection(src, portFrom, dst, portTo);	

	  src = dst;
  
	  portFrom = (portTo + connPath[i] + 1)%svDevices->at(dst)->getMAX();   

	  if(i < ctTURNS)
	       strTURNS.prepend((const QString& )QString("%1").setNum(connPath[i]));
     }	
     if( strTURNS == " " )
	  strTURNS = "N";
     
     painter->drawText( svDevices->at(terminus)->rect.bottomLeft() + 
			QPoint(-6, y), strTURNS.sprintf
			("conn path %d/%d/%s", 
			 SG_GET_PFN( conn->at(m_turn_path)->path_spec.u0.turn_path ), 
			 ctTURNS, (const char *)(strTURNS)));      
}
/////////////////////////// viewpic file  ////////////////////////////////////////
//---------------------------------------------------showAllshortestPaths()
void SvFabric::showAllshortestPaths()
{
     if( terminus >= svDevices->count()) return;
     origin = terminus;	
     for(U32 ii = 0; ii < svDevices->count(); ii++)
     {
	  if(ii != origin)
	       svDevices->at(ii)->setSelected(false);
     }
     if(path_list)
     {
	  delete path_list;                   
	  path_list = 0;
	  m_path_list_entries = 0;
	  m_turn_path = (U32)(-1);
     }
     path_list = new sg_turn_path_t[2*svDevices->count()];
     CHECK_PTR( path_list );
     memset(path_list, 0xff, sizeof(sg_turn_path_t)*2*svDevices->count());

     if(!calcShortPath.isNull())
     {
	  showAllShortPaths = false;
	  showCalcShortPaths = false;
	  delete calcShortPath; 
	  calcShortPath = (SvCalcShortestPaths *)0;
     }
     calcShortPath = new SvCalcShortestPaths(terminus);

     for( U32 dst = 0; dst < svDevices->count(); dst++)
     {				    
	  if( terminus != dst )
	  {
	       calcShortPath->TC = 0;
	       calcShortPath->pathNode[0] = origin;
	       calcShortestPath(dst);
	  }
	  calcShortPath->path_count += 2;
     }
     if(!calcShortPath.isNull())
     {
	  delete calcShortPath; 
	  calcShortPath = (SvCalcShortestPaths *)0;
     }
     showAllShortPaths = true;
}
//---------------------------------------------------paintAllShortPaths()
void SvFabric::paintAllShortPaths()
{
     origin = terminus;
     for( terminus = 0; terminus < svDevices->count(); terminus++)
     {	
	  if( terminus != origin )	  
	       paintShortPath(2*terminus);
     }
     terminus = origin;
}
void SvFabric::showCalcShortestPaths()
{
     if(origin >= svDevices->count() || terminus >= svDevices->count()) return;
     if( terminus == origin ){
	  QMessageBox::warning( this, "Starview info",
				"Operation requires two nodes selected"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }
     if(path_list)
     {
	  delete path_list;                   
	  path_list = 0;
	  m_path_list_entries = 0;
	  m_turn_path = (U32)(-1);
     }
     m_path_list_entries = 2;
     path_list = new sg_turn_path_t[m_path_list_entries];
     CHECK_PTR( path_list );
     memset(path_list, 0xff, sizeof(sg_turn_path_t)*m_path_list_entries);

     if(!calcShortPath.isNull())
     {
	  showAllShortPaths = false;
	  showCalcShortPaths = false;
	  delete calcShortPath; 
	 calcShortPath = (SvCalcShortestPaths *)0;
     }
     calcShortPath = new SvCalcShortestPaths(terminus);

     calcShortPath->TC = 0;
     calcShortPath->pathNode[0] = origin;

     int status = calcShortestPath(terminus);

     if(!calcShortPath.isNull())
     {
	  delete calcShortPath; 
	  calcShortPath = (SvCalcShortestPaths *)0;
     }
     if(status == SG_SUCCESS)
	  showCalcShortPaths = true;
     else
     {
	  showCalcShortPaths = false;
	  QMessageBox::warning( 0, "path Status",		  
				"No path exists.",		
				"OK", 0, 0, 0, 1);	  
     }
}
SvCalcShortestPaths::SvCalcShortestPaths(U32 _dst, QWidget * parent, const char * name)
     : QWidget( parent, name )    
{
     dst = _dst;
     maxTC = 0;
     path_count = 0;
     TC = 0;
     shortestPath1 = shortestPath2 = false;

     memset(pathNode,0, SG_GRAPH_COMP_PORT_MAX*sizeof(U32));
     memset(adjPort, 0, SG_GRAPH_COMP_PORT_MAX*sizeof(U32));
     memset(turn,    0, SG_GRAPH_COMP_PORT_MAX*sizeof(U32));

     pathNode[TC] = 0;

}
SvCalcShortestPaths::~SvCalcShortestPaths()
{}
void SvCalcShortestPaths::setCalcShortPath(U32 _dst)
{
     dst = _dst;
     maxTC = 0;
     path_count = 0;
     TC = 0;
     shortestPath1 = shortestPath2 = false;

     memset(pathNode,0, SG_GRAPH_COMP_PORT_MAX*sizeof(U32));
     memset(adjPort, 0, SG_GRAPH_COMP_PORT_MAX*sizeof(U32));
     memset(turn,    0, SG_GRAPH_COMP_PORT_MAX*sizeof(U32));

     pathNode[TC] = 0;
}
QString SvFabric::paintTurnPath(U32 src, U32 dst, U32 turn_path)
{
     QString s = " "; 
     U32 portTo;
     U32 portFrom = SG_GET_PFN( turn_path );
     U32 ctTURNS  = SG_GET_TC( turn_path );

     if(svDevices->at(src)->getMAX() <= (int)portFrom || 
	svDevices->at(src)->getAdjFID(portFrom) == (U32)(-1))
	  return s;
     
     U32 sPath[7] = {SG_GET_TURN0( turn_path ),
		     SG_GET_TURN1( turn_path ),
		     SG_GET_TURN2( turn_path ),
		     SG_GET_TURN3( turn_path ),
		     SG_GET_TURN4( turn_path ),
		     SG_GET_TURN5( turn_path ),
		     SG_GET_TURN6( turn_path )};

     for(U32 i = 0; i <= ctTURNS; i++)
     {      
	  dst = getDstSvDevice(src, portFrom);
	  
	  if( dst == svDevices->count() )
	       return s.sprintf( " " );
	  
	  portTo = getDstPort(src, dst);               // not a second path
	  if(showAllShortPaths && painter->pen().style() != DashLine )
	  {
	       QColor clr[7] = 
		    { Qt::red, Qt::blue, Qt::darkMagenta, 
		     Qt::darkGreen, Qt::magenta, Qt::cyan, Qt::red };
	       painter->setPen((const QColor & )clr[ clrCnt%7 ]);     
	       clrCnt++;
	  }	  
	  drawConnection(src, portFrom, dst, portTo);	
	  
	  src = dst;
	  
	  portFrom = (portTo + sPath[i] + 1)%svDevices->at(dst)->getMAX();   
	  
	  if(i < ctTURNS)
	      s.prepend((const QString& )QString("%1").setNum(sPath[i]));
     }	
     if( s == " " )
     {
	  if(svDevices->at(dst)->getFID() != svDevices->at(terminus)->getFID())
	       return s;
	  else
	       s = "N";
     }
     s = s.sprintf(" %d/%d/%s", SG_GET_PFN( turn_path ), ctTURNS, (const char *)(s));
     
     return s;
}
void SvFabric::paintShortPath(U32 path_count)
{
     if(!path_list)return;

     if( origin < svDevices->count() && terminus < svDevices->count() && 
	 terminus != origin )
     {     	  
	  int y;
	  if(SvDevice::D < 60)
	       y = 8; 
	  else
	       y = 12; 
	  svDevices->at(origin)->setSelected();
	  if(showAllShortPaths)
	       clrCnt = 0; //start from red when color links
	  else
	       svDevices->at(terminus)->setSelected();

	  QPen pen;
	  pen.setWidth(1);
	  if(path_list[path_count] != (U32)(-1) && path_list[path_count] != 0xffffffe0)
	  {
	       pen.setColor(Qt::red); 
	       pen.setStyle(SolidLine);
	       painter->setPen(pen);
	       
	       QString s = paintTurnPath(origin, terminus, path_list[path_count]);
	       
	       pen.setWidth(1); 
	       pen.setColor(Qt::black); 
	       pen.setStyle(SolidLine);
	       painter->setPen(pen); 
	       
	       painter->drawText( svDevices->at(terminus)->rect.bottomLeft() + 
				  QPoint(0, 2*y), s);
	  }
	  if(path_list[path_count + 1] != (U32)(-1) && path_list[path_count + 1] != 0xffffffe0)
	  {
	       pen.setColor(Qt::green); 
	       pen.setStyle(DashLine);
	       painter->setPen(pen);
	       
	        QString s = paintTurnPath(origin, terminus, path_list[path_count + 1]);
	       
	       pen.setWidth(1); 
	       pen.setColor(Qt::black); 
	       pen.setStyle(SolidLine);
	       painter->setPen(pen); 
	       
	       painter->drawText( svDevices->at(terminus)->rect.topLeft() + 
				  QPoint(-2, -y + 4), " Path #2 " + s); 
	  }
     }
}
////////////////////////////////////////////////////////calcShortestPath block
void SvFabric::setShortestPath(U32 calc_path)
{
     if(!calcShortPath) return;
     if(origin >= svDevices->count() && 
	calcShortPath->pathNode[calcShortPath->TC+1] >= svDevices->count())
	  return;
     U32 i, portTo = 0;
     path_list[calc_path] = 0;
     for(i = 0; i <= calcShortPath->TC; i++)
     {                    
	  if((calcShortPath->pathNode[i+1] < svDevices->count() && 
	      (calcShortPath->pathNode[i] != calcShortPath->pathNode[i+1])  && 
	      (svDevices->at(calcShortPath->pathNode[i+1]) != 0)))
	  {
	       portTo = getDstPort(calcShortPath->pathNode[i], calcShortPath->pathNode[i+1]);
	       
	       calcShortPath->turn[i] =  calcShortPath->adjPort[i + 1] - 1 - portTo;  
	       
	       if( ( svDevices->at(calcShortPath->pathNode[i+1])->getMAX() + calcShortPath->turn[i] ) < 
		   (U32)svDevices->at(calcShortPath->pathNode[i+1])->getMAX() )
		    calcShortPath->turn[i] += svDevices->at(calcShortPath->pathNode[i+1])->getMAX();
	       if(i < calcShortPath->TC)
	       {
		    path_list[calc_path] |= (calcShortPath->turn[i] << (SG_TURN0_SHIFT + 3*i));
	       }
	  }
	  else
	  {
	       path_list[calc_path] = (U32)(-1);
	       return;
	  }
     }
     path_list[calc_path] |= (calcShortPath->TC << SG_TC_SHIFT);
     path_list[calc_path] |= (calcShortPath->adjPort[0] << SG_PFN_SHIFT);
}
//----------------------------------------------------------------thePath
bool SvFabric::thePath()  // support 2 paths
{                                              
     for(calcShortPath->adjPort[calcShortPath->TC] = 0; calcShortPath->adjPort[calcShortPath->TC] < 
	      svDevices->at(calcShortPath->pathNode[calcShortPath->TC])->portFids->count(); 
	 calcShortPath->adjPort[calcShortPath->TC]++)
     { 	 	  
	  if(svDevices->at(calcShortPath->pathNode[calcShortPath->TC])->
	     getAdjFID(calcShortPath->adjPort[calcShortPath->TC]) ==
	     svDevices->at(calcShortPath->dst)->getFID()) 
	  {
	       calcShortPath->pathNode[calcShortPath->TC + 1] = calcShortPath->dst;

	       if(calcShortPath->shortestPath1 == false)
	       {
		    calcShortPath->shortestPath1 = true;
		    setShortestPath(calcShortPath->path_count); //even paths for shortestPath 1
	       }                                               //calcShortPath->path_count is even
	       else
	       {
		    calcShortPath->shortestPath2 = true;
		    setShortestPath(calcShortPath->path_count + 1); //odd paths for shortestPath 2
		    return true;
	       }
	  }
     }
     return false;	
}
bool SvFabric::isDeviceUnique()
{
     U32 turn;
     for(turn = 0; turn < calcShortPath->TC; turn++) //check for same node in the path
	  if(calcShortPath->pathNode[calcShortPath->TC] == calcShortPath->pathNode[turn])
	       break;

     if(turn == calcShortPath->TC)                 //can't route trough edge node
	  return true;
     else
	  return false;	  
}

//----------------------------------------------------------nextStep
bool SvFabric::nextStep()
{
     for(calcShortPath->adjPort[calcShortPath->TC] = 0; calcShortPath->adjPort[calcShortPath->TC] < 
	      svDevices->at(calcShortPath->pathNode[calcShortPath->TC])->portFids->count(); 
	 calcShortPath->adjPort[calcShortPath->TC]++)
     {
	  if(svDevices->at(calcShortPath->pathNode[calcShortPath->TC])->
	     getAdjFID(calcShortPath->adjPort[calcShortPath->TC]) != 0xffffffff)
	  {	
	       /* Linux comp. way comp
               	srcSvDevice[++ctTURNS] = findSvDeviceNum
		(svDevices->at(srcSvDevice[ctTURNS])->getAdjFID(adjSvDevice[ctTURNS]));
		MV6Windows comp. way */
	       {
		    U32 temp = findSvDeviceNum
			 (svDevices->at(calcShortPath->pathNode[calcShortPath->TC])->
			  getAdjFID(calcShortPath->adjPort[calcShortPath->TC]));
		    calcShortPath->pathNode[++calcShortPath->TC] = temp;
	       }
	       if(isDeviceUnique() &&                 //can't route trough edge node
		  svDevices->at(calcShortPath->pathNode[calcShortPath->TC])->getDeviceName() == "SG1010")
		    if(calcShortPath->TC < calcShortPath->maxTC)
		    {
			 if( nextStep() )  //recursive call up to maxTC
			      return true;
		    }
		    else
			 if( thePath() )
			      return true;	
	       calcShortPath->TC--;
	  }	 
     }
     return false;
}
//-----------------------------------------------------------calcShortestPath
int SvFabric::calcShortestPath(U32 dst)
{
     if(!calcShortPath) return SG_ERROR;
     calcShortPath->shortestPath1 = calcShortPath->shortestPath2 = false;
     if(origin >= svDevices->count() || terminus >= svDevices->count() || dst >= svDevices->count())
	  return SG_ERROR;
     
     calcShortPath->dst = dst;
     
     if( thePath() || calcShortPath->shortestPath1 )  // 0 TC
	  return SG_SUCCESS;   	
     
     for(calcShortPath->maxTC = 0; calcShortPath->maxTC <= 7; calcShortPath->maxTC++)
	  if( nextStep() || calcShortPath->shortestPath1) 
	       return SG_SUCCESS; 
     return SG_ERROR;
}
////////////////////////////////////////////////////////calcShortestPath block end
//---------------------------------------------------------showLocalFID-
void SvFabric::showLocalFID()
{
     if(getSvDeviceNum(local_fid) == svDevices->count())
        return;
     U32 localNum = findSvDeviceNum(local_fid);
     QString localNodeStr = " Local Node ";
     QPoint temp = QPoint(2, -6);

     if(svDevices->at(localNum)->rotate == Turn::down)//Depend on the where ports : up or down 
	  temp = QPoint(2, -SvDevice::D +14);

     if(SvDevice::D < 60)
     {
	  if(SvDevice::D < 46)
	     localNodeStr = " Local";
	  QFont fabric_font( painter->font());
	  fabric_font.setPointSize( fabric_font.pointSize()-1 );
	  painter->setFont( fabric_font);

	  painter->drawText
	       ( svDevices->at(localNum)->rect.bottomLeft() + 
		 temp, localNodeStr);

	  fabric_font.setPointSize( fabric_font.pointSize()+1 ); 
	  painter->setFont( fabric_font);
     }
     else
	  painter->drawText
	       ( svDevices->at(localNum)->rect.bottomLeft() + 
		 temp, localNodeStr);
}
//----------------------------------------------------------------isSameTCconnected
bool SvFabric::isSameTCconnected(SvDevice * svDevice)
{
     for(U32 i = 0; i < svDevice->portFids->count(); i++)
     {
	  if(svDevice->getAdjFID(i) != 0xffffffff)
	       if( svDevice->getTC() == svDevice->getAdjTC(i))
		    return true;
     }
     return false;
}
//----------------------------------------------------------------numOfChildren
int SvFabric::numOfChildren(SvDevice * svDevice)
{
     int num = 0;
     for(U32 i = 0; i < svDevice->portFids->count(); i++)
     {
	  if( svDevice->getTC() == svDevice->getAdjTC(i) - 1 )
	       num++;
     }
     return num;
}
//---------------------------------------------------------setAllSvDevicesSelected
void SvFabric::setAllSvDevicesSelected( bool selected )
{
     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  svDevices->at(i)->setSelected(selected);
     }
}
//------------------------------------------------------------turnRight
void SvFabric::turnRight()
{
     if(!getDevCount()) return;
     if( terminus < svDevices->count() ) 
     {
	  svDevices->at(terminus)->rotate++;

	  if(svDevices->at(terminus)->getName() == "SvSG1010")
	       svDevices->at(terminus)->rotate %= svDevices->at(terminus)->getMAX();
	  else
	       svDevices->at(terminus)->rotate %= 4;
	  repaint();
     }
}
//------------------------------------------------------------turnLeft
void SvFabric::turnLeft()
{
     if(!getDevCount()) return;
     if( terminus < svDevices->count() ) 
     {
	  svDevices->at(terminus)->rotate--;

	  if(svDevices->at(terminus)->rotate < 0)
	       if(svDevices->at(terminus)->getName() == "SvSG1010")
		    svDevices->at(terminus)->rotate += svDevices->at(terminus)->getMAX();
	       else
		    svDevices->at(terminus)->rotate += 4;
	  repaint();
     }
}
//------------------------------------------------------------turnRight
void SvFabric::keyPressEvent( QKeyEvent * e )
{
     if( !getDevCount() || terminus >= svDevices->count()) return;
     setFocusPolicy(QWidget::StrongFocus);

     switch ( e->key() ) {
     case Key_Control:                              
	  // svDevices->at(terminus)->rotate++;
	  svDevices->at(terminus)->setSelected(false);
	  repaint();
	  break;
     case LeftArrow:                              
	  // svDevices->at(terminus)->rotate--;
	  svDevices->at(terminus)->setSelected(true);
	  repaint();
	  break;
     }
     switch ( tolower(e->ascii()) ) {
     case 'r':                               
	  // svDevices->at(1)->rotate++;
	  svDevices->at(1)->setSelected(false);
           
	  repaint();
	  break;
     case 'q':                               // quit
	  //  svDevices->at(terminus)->rotate--;
	  svDevices->at(terminus)->setSelected(true);
	  repaint();
	  break;
     }
} 
//----------------------------------------------------------------moveSvDevice
void SvFabric::moveSvDevice()
{
     if(terminus >= svDevices->count()) return;

     for(U32 i = 0; i < svDevices->count(); i++)
     {	 
	  svDevices->at(terminus)->draw(painter, rotate);
     }
}
//---------------------------------------------------------paintView-
void SvFabric::paintView()
{
     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  rotate = svDevices->at(i)->rotate; //ROTATE;

	  svDevices->at(i)->draw(painter, rotate);
     }      
}
//------------------------------------------------------------moveShape
void SvFabric::moveShape()
{
     for(U32 i = 0; i < svDevices->count(); i++)
     {
	  if(showPic)
	       svDevices->at(i)->drawShape(painter);
	  else
	       svDevices->at(redrawIt)->draw(painter, svDevices->at(redrawIt)->rotate,  false);	
     }      
}
//------------------------------------------------------------mouseReleaseEvent
void SvFabric::mouseMoveEvent ( QMouseEvent * e) 
{
     if( !getDevCount() )
	  return;

     QWidget::mouseMoveEvent( e );

     QPoint temp =  point - e->pos();
	       
     if( temp.x() > 1 || temp.y() > 1 ||
	 temp.x() < -1 || temp.y() < -1 )
     {
     showConnPath  = false;	

     moved = true;
     if( redrawIt < svDevices->count() ) 
     {
	  showPic = false;
	  repaint(false);
	  showPic = true;
	  
	  if( temp.x() > 19 || temp.y() > 19 ||
	      temp.x() < -19 || temp.y() < -19 )
	  {
	       QPoint temp1 = QPoint(e->pos()) + QPoint(-SvDevice::D/2, 0);
	       svDevices->at(redrawIt)->set_Geomety(&temp1);
	  }
	  repaint(false);
     }
     }
}
//------------------------------------------------------------mouseReleaseEvent
void SvFabric::mouseReleaseEvent(QMouseEvent* e)
{
     if( !getDevCount() )
	  return;
     QWidget::mouseReleaseEvent( e );

     if( redrawIt < svDevices->count() ) 
     {
	  if( moved )
	  { 
	       QPoint temp =  point - e->pos() ;
	       if( temp.x() > 3 || temp.y() > 3 ||
		   temp.x() < -3 || temp.y() < -3 )
	       {
		    QPoint temp1 = QPoint(e->pos()) + QPoint(-SvDevice::D/2, 0);
		    svDevices->at(redrawIt)->set_Geomety(&temp1);
	       }		    
	       moved = false;
	       repaint();
	  }
     }
     redrawIt  = svDevices->count();
     moved = false;
}
/////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------findSvDeviceNum
U32 SvFabric::findSvDeviceNum(U32 checking_fid)
{
     if(svDevices == 0 || getDevCount() == 0) return 0;	
     U32 i;
     for(i = 0; i < svDevices->count(); i++)
     {	
	  if(checking_fid == svDevices->at(i)->getFID())	 
	       return i;	    
     }
     qWarning("SvFabric::findSvDeviceNum: FID %x not found in the fabric",checking_fid);
     return 0;	
}
U32 SvFabric::getSvDeviceNum(U32 checking_fid)
{
     if(svDevices == 0 || getDevCount() == 0) return 0;	
     U32 i;
     for(i = 0; i < svDevices->count(); i++)
     {	
	  if(checking_fid == svDevices->at(i)->getFID())	 
	       break;	    
     }
     return i;	
}
U32 SvFabric::setAdjTurnPathsParentInfo()
{
     if(svDevices == 0 || getDevCount() == 0) return 0;	
     U32 i, turn_path, linkPartner, devNum = 0;
     int adj;
     for(i = 0; i < svDevices->count(); i++)
     {	
	  for(adj = 0; adj < svDevices->at(i)->getMAX(); adj++)
	  {
	       if(svDevices->at(i)->getAdjFID(adj) == 0xffffffff)
		    linkPartner = turn_path = 0xffffffff;
	       else
	       {
		    linkPartner = findSvDeviceNum(svDevices->at(i)->getAdjFID(adj));
		    turn_path = svDevices->at(linkPartner)->getTurnPath();
		    if(svDevices->at(i)->isPortBundled(adj))
		    {
			 bool portBundled = false;
			 
			 for(int linkadj = 0; linkadj < svDevices->at(linkPartner)->getMAX(); linkadj++)
			 {
			      if(svDevices->at(linkPartner)->isPortBundled(linkadj))
				   if(svDevices->at(i)->getFID() == 
				      svDevices->at(linkPartner)->getAdjFID(linkadj))
					portBundled = true;
			 }
			 if(portBundled == false)
			      error_message = error_message + show_FID(svDevices->at(i)->getFID())+ 
				   QString("Port %1 is bundled, but link partner is not bundled.\n"
					   "Link partner FID " + 
					   show_FID(svDevices->at(linkPartner)->getFID()) + " \n").arg(adj);
		    }
		    devNum = getDstSvDevice(i, adj);
		    if(devNum == svDevices->count())
		    {
			 error_message += QString("FID " + show_FID(svDevices->at(i)->getFID()) +
						  "  -  Port %1 adjacency not found:\nUnknown FID " + 
						  show_FID(svDevices->at(i)->getAdjFID(adj)) +
						  "\nUnable to continue.\n").arg(adj);	
			 return SG_ERROR;
		    }
		    if( !svDevices->at(devNum)->
			isAdjFID( svDevices->at(i)->getFID() ) )
		    {
		       //for inconsistent adjacency half-duplex link
		       isShowLegend = true;
		       //qWarning("for inconsistent adjacency");
		    }	  
	       }
	       svDevices->at(i)->setAdjTurnPaths(adj, turn_path);
	       svDevices->at(i)->setAdjCountNum(adj, linkPartner);  
	  }
	  svDevices->at(i)->setChildParent();
     }
     if(SvDevice::isRootHeadTree)
	  local_num = findSvDeviceNum(SvDevice::root);
     else
	  local_num = findSvDeviceNum(local_fid);

     svDevices->at(local_num)->readParentFid = 0xFFFFFFFF;
     svDevices->at(local_num)->parentFid = 0xFFFFFFFF;
     svDevices->at(local_num)->rotate = Turn::down;

     if(SvDevice::isRootHeadTree)
     {
	   for(i = 0; i < svDevices->count(); i++)
	   {	
		if(SG_GET_TURNS(svDevices->at(i)->parentFid) != 
		   SG_GET_TURNS(svDevices->at(i)->readParentFid))	
		{ 
		     svDevices->at(i)->setSelected(true);   
		}
	   }	   
     }
     return SG_SUCCESS;	
}
void SvFabric::changeTreeHead()
{
     if(SvDevice::isRootHeadTree)
	  SvDevice::isRootHeadTree = false;
     else
	  SvDevice::isRootHeadTree = true;
     deviceMatrix->clear();
     max_col = 0;
     rWith_max_col = 0;

     setInitSvDevices(false);
     for(U32 i = 0; i < svDevices->count(); i++)
     {	
	  svDevices->at(i)->rotate  = Turn::up;
	  svDevices->at(i)->rotated = false;
	  svDeviceLayout(i);
     }
     if(setAdjTurnPathsParentInfo() == SG_SUCCESS)
     {
     if(isReverseOrder)
     {
	  putSvDevicesInReverseOrder();
	  fitInTheFrame();
	  ReversetreeLayout();
     }
     else
     {
	  putSvDevicesInOrder(); //inside the row
	  fitInTheFrame();
	  treeLayout();
     }
     }
     setInitSvDevices();
     repaint();
}
//////////////////////////////////////////////////////////////////connections/////////////////////////////
//------------------------------------------------------------getDstSvDevice
U32 SvFabric::getDstSvDevice(U32 src, U32 portFrom)
{
     U32 dst = 0;    

     if(svDevices->at(src)->getMAX() <= (int)portFrom) 
	  return dst;

     for(dst = 0; dst < svDevices->count(); dst++)
     {
	  if(svDevices->at(src)->getAdjFID(portFrom) == svDevices->at(dst)->getFID())
	  {
	       return dst;
	  }
     }     
     return dst;
}
//-----------------------------------------------------------findShortPath 
int SvFabric::findShortDist(U32 from, U32 portFrom, U32 to, U32 portTo)//Between 2 ports
{
     double x, y, exponent = 2.0, distance, minDist = 20*STEP;
     U32 portNum = 0;
     for(U32 i = 0; i < svDevices->at(to)->portFids->count(); i++)
     {	  
	  x =  svDevices->at(from)->port[portFrom].x() - svDevices->at(to)->port[i].x();
	  y =  svDevices->at(from)->port[portFrom].y() - svDevices->at(to)->port[i].y();
	  distance = sqrt( pow(x, exponent) + pow(y, exponent));
	  if(distance < 0)
	       distance = -distance;
	  if(minDist > distance)
	  {
	       minDist = distance;
	       portNum = i;
	  }	
     }
     if(portNum >= portTo)
	  return portNum - portTo;
     else
	  return 9 - (portNum - portTo);
}
//--------------------------------------------------------------readyRotate
void SvFabric::readyRotate()
{
     if(!getDevCount() || !rotateSvDevices ) return;

     for(U32 i = 0; i < svDevices->count(); i++)
     {	
	  if(svDevices->at(i)->getName() == "SvSG1010")
	       svDevices->at(i)->rotated = false;
	  else
	  {
	       if(svDevices->at(i)->getFID() == svDevices->at(local_num)->getFID())
		    svDevices->at(i)->rotate = Turn::down;
	       else
		    svDevices->at(i)->rotate = Turn::up;   
	  }
     }
}   
//--------------------------------------------------------------readyRotate
void SvFabric::rotateEdgesUp()
{
     if(!getDevCount()) return;

     for(U32 i = 0; i < svDevices->count(); i++)
     {	
	  if(svDevices->at(i)->getName() != "SvSG1010")
	  {
	       if(svDevices->at(i)->getFID() == svDevices->at(local_num)->getFID())
		    svDevices->at(i)->rotate = Turn::down;
	       else
		    svDevices->at(i)->rotate = Turn::up;   
	  }
     }
}   

//-----------------------------------------------------------connectNode
void SvFabric::connectNode(U32 src, U32 portFrom, U32 dst, U32 portTo, bool rotateAndPaint)
{
     QPen pen;     
         
     if(svDevices->at(dst)->getName() == "SvSG1010" && SvDevice::isRotate)
     {
	  if(!svDevices->at(dst)->rotated )          
	       svDevices->at(dst)->rotate = 
		    findShortDist(src, portFrom, dst, portTo);//Between 2 ports
     }
     svDevices->at(dst)->rotated = true;
     if(!rotateAndPaint)
     {
	  return;
     }
     if( ((showConnection || showCalcShortPaths) 
#if 0  
	  &&   // draw from parent to child only 
	  (svDevices->at(dst)->getMAX() == (int)portTo || 
	   ( (svDevices->at(src)->getName() == "SvSG1010" && 
	      ((svDevices->at(dst)->getName() == "SvSG1010" && 
		(svDevices->at(dst)->getTC() >= svDevices->at(src)->getTC())) || 
	       (svDevices->at(dst)->getName() != "SvSG1010" && 
		svDevices->at(dst)->getFID() != svDevices->at(local_num)->getFID()))) || 
	     svDevices->at(src)->getFID() == svDevices->at(local_num)->getFID() || 
	     (svDevices->at(src)->getName() != "SvSG1010" && svDevices->at(dst)->getName() != "SvSG1010") ))
#endif
	      ) || // first "or"
	 drawNodeLinesNum == src ||	// second "or"	 
	 (showTreeCon && 
	  ( ( svDevices->at(dst)->getTC() ==    //connect with different TC
	      svDevices->at(src)->getTC() + 1 ) || 
	    ( svDevices->at(src)->getFID() ==  svDevices->at(local_num)->getFID()) )) )
     {	  
	  if( !showPic && ((redrawIt == src) || (redrawIt == dst)) )
	  {  
	       pen.setWidth(1);
	       pen.setColor(painter->backgroundColor());	
	       painter->setPen(pen);
	  }
	  if(showColorTC)  //color links
	       if( ( svDevices->at(dst)->getTC() == 
		     svDevices->at(src)->getTC()) && 
		   ( !((svDevices->at(dst)->getTC() == 0) && 
		       (svDevices->at(src)->getTC() == 0) ) ) && 
		   (!showCalcShortPaths) )
	       {
		    pen.setWidth(2);

		    if(moved == false)
		    {
		    
			 QColor clr[7] = 
			 {Qt::green, Qt::red, Qt::darkGreen, Qt::black, Qt::blue, Qt::darkMagenta, Qt::cyan};
			 pen.setColor( clr[ clrCnt%7 ] ); 
		    }
		    painter->setPen(pen);
		    clrCnt++;
	       }
	  if (svDevices->at(src)->isReadFail() == true)
	  {  
	     if( (svDevices->at(src)->getName() == "SvSG1010" && // draw from parent to child only 
		  ((svDevices->at(dst)->getName() == "SvSG1010" && 
		    (svDevices->at(dst)->getTC() >= svDevices->at(src)->getTC())) || 
		   (svDevices->at(dst)->getName() != "SvSG1010" && 
		    svDevices->at(dst)->getFID() != svDevices->at(local_num)->getFID()))) || 
		 svDevices->at(src)->getFID() == svDevices->at(local_num)->getFID() || 
		 (svDevices->at(src)->getName() != "SvSG1010" && svDevices->at(dst)->getName() != "SvSG1010") )
	     {
		pen.setWidth(1);	 

	       if(moved == false)
	       {
		    if(isShowLegend)
		    {
			 QFont fabric_font( painter->font());
			 fabric_font.setPointSize( fabric_font.pointSize()+2 );
			 fabric_font.setBold(true);
			 painter->setFont( fabric_font);
			 
			 painter->drawText( QPoint(35, 50), " read failure." );
			 
			 fabric_font.setPointSize( fabric_font.pointSize()-2 ); 
			 fabric_font.setBold(false);
			 painter->setFont( fabric_font);
		    }
		    pen.setColor(Qt::red);  
	       }
	       pen.setStyle(DashDotLine);    	
	       painter->setPen(pen);

	       if(moved == false && isShowLegend)
	       {			 			      
		    line.setPoints( 2,  5, 45,  32, 45 );
		    painter->drawPolyline((const QPointArray &)line);
	       }
	     }
	     else
	     {
		pen.setWidth(1); 
		pen.setColor(Qt::black); 
		pen.setStyle(SolidLine);
		painter->setPen(pen); 
		return;	
	     }	
	  } 
	  else {
	       if (svDevices->at(src)->isLinkSync(portFrom) == false || 
		   svDevices->at(dst)->isLinkSync(portTo) == false)
	       {  		    
		    if (svDevices->at(src)->getMAX() == (int)portFrom || 
			svDevices->at(dst)->getMAX() == (int)portTo)
		    {
			 pen.setWidth(1);	 			 
			 if(moved == false)
			 {
			      if(isShowLegend)
			      {
				   QFont fabric_font( painter->font());
				   fabric_font.setPointSize( fabric_font.pointSize()+2 );
				   fabric_font.setBold(true);
				   painter->setFont( fabric_font);
				   painter->drawText( QPoint(35, 130), " half-duplex link ");//inconsistent adjacency mismatch     
				   
				   fabric_font.setPointSize( fabric_font.pointSize()-2 ); 
				   fabric_font.setBold(false);
				   painter->setFont( fabric_font);
			      }
			      pen.setColor(Qt::magenta); 			 
			 }
			 pen.setStyle(SolidLine);    	//DashDotDotLine
			 painter->setPen(pen);
			 
			 if(moved == false && isShowLegend)
			 {			 			      
			      line.setPoints( 2,  5, 125,  32, 125 );
			      painter->drawPolyline((const QPointArray &)line);
			 }
		    }
		    else
		    {
			 pen.setWidth(2);	 			 
			 if(moved == false)
			 {
			      if(isShowLegend)
			      {
				   QFont fabric_font( painter->font());
				   fabric_font.setPointSize( fabric_font.pointSize()+2 );
				   fabric_font.setBold(true);
				   painter->setFont( fabric_font);
#if 0
				   if (svDevices->at(src)->isLinkFragile(portFrom) == true || 
				       svDevices->at(dst)->isLinkFragile(portTo) == true)
					painter->drawText( QPoint(35, 85), " not synchronized diff pair error state." );
				   else
#endif
					painter->drawText( QPoint(35, 85), " not synchronized " );     
				   
				   fabric_font.setPointSize( fabric_font.pointSize()-2 ); 
				   fabric_font.setBold(false);
				   painter->setFont( fabric_font);
			      }
			      pen.setColor(Qt::red); 			 
			 }
			 pen.setStyle(DotLine);    	
			 painter->setPen(pen);
			 
			 if(moved == false && isShowLegend)
			 {			 			      
			      line.setPoints( 2,  5, 80,  32, 80 );
			      painter->drawPolyline((const QPointArray &)line);
			 }
		    }
	       } 
	       else {
		    if(svDevices->at(src)->isTrafficEnable(portFrom) == false)
		    {  
			 pen.setWidth(2);	 
			 if(moved == false)
			 {
			      if(isShowLegend)
			      {
				   QFont fabric_font( painter->font());
				   fabric_font.setPointSize( fabric_font.pointSize()+2 );
				   fabric_font.setBold(true);
				   painter->setFont( fabric_font);
				   
				   painter->drawText( QPoint(35, 100), " not traffic enabled." );
				   
				   fabric_font.setPointSize( fabric_font.pointSize()-2 ); 
				   fabric_font.setBold(false);
				   painter->setFont( fabric_font);
			      }
			      pen.setColor(Qt::yellow);
			 }
			 pen.setStyle(DotLine);
			 painter->setPen(pen);

			 if(moved == false && isShowLegend)
			 {			 			      
			      line.setPoints( 2,  5, 95,  32, 95 );
			      painter->drawPolyline((const QPointArray &)line);
			 }
		    } 
		    else if(svDevices->at(src)->isPortBundled(portFrom))
		    {  
			 if(moved == false)
			 {
			    if(isShowLegend)
			    {
			      QFont fabric_font( painter->font());
			      fabric_font.setPointSize( fabric_font.pointSize()+2 );
			      fabric_font.setBold(true);
			      painter->setFont( fabric_font);
			      
			      painter->drawText( QPoint(35, 65), " bundled link." ); 
			      
			      fabric_font.setPointSize( fabric_font.pointSize()-2 ); 
			      fabric_font.setBold(false);
			      painter->setFont( fabric_font);
			    }
			 }
			 pen.setWidth(3);	
			 pen.setStyle(SolidLine); //DotLine);
			 painter->setPen(pen);
			 
			 if(moved == false && isShowLegend)
			 {			 			      
			      line.setPoints( 2,  5, 60,  32, 60 );
			      painter->drawPolyline((const QPointArray &)line);
			 }
		    }
		    else if (svDevices->at(dst)->isReadFail() == true)
		    {  
		       if( (svDevices->at(src)->getName() == "SvSG1010" && // draw from parent to child only 
			    ((svDevices->at(dst)->getName() == "SvSG1010" && 
			      (svDevices->at(dst)->getTC() >= svDevices->at(src)->getTC())) || 
			     (svDevices->at(dst)->getName() != "SvSG1010" && 
			      svDevices->at(dst)->getFID() != svDevices->at(local_num)->getFID()))) || 
			   svDevices->at(src)->getFID() == svDevices->at(local_num)->getFID() || 
				 (svDevices->at(src)->getName() != "SvSG1010" && svDevices->at(dst)->getName() != "SvSG1010") )
		       {			 
			  pen.setWidth(1); 
			 if(moved == false)
			 {
			      if(isShowLegend)
			      {
				   QFont fabric_font( painter->font());
				   fabric_font.setPointSize( fabric_font.pointSize()+2 );
				   fabric_font.setBold(true);
				   painter->setFont( fabric_font);
				   
				   painter->drawText( QPoint(35, 50), " read failure." ); 
				   
				   fabric_font.setPointSize( fabric_font.pointSize()-2 ); 
				   fabric_font.setBold(false);
				   painter->setFont( fabric_font);
			      }   
			      pen.setColor(Qt::red);  
			 }
			 pen.setStyle(DashDotLine);    	
			 painter->setPen(pen);
			 
			 if(moved == false && isShowLegend)
			 {			 			      
			      line.setPoints( 2,  5, 45,  32, 45 );
			      painter->drawPolyline((const QPointArray &)line);
			 }
		       }
		       else
		       {
			  pen.setWidth(1); 
			  pen.setColor(Qt::black); 
			  pen.setStyle(SolidLine);
			  painter->setPen(pen); 
			  return;	
		       }	
		       pen.setWidth(2);	 

		    } 
	       if (SvDevice::showFragileLinks &&
		   (svDevices->at(src)->isLinkFragile(portFrom) == true || 
		   svDevices->at(dst)->isLinkFragile(portTo) == true))
	       {  
		    pen.setWidth(1);	 			 
		    
		    if(moved == false)
		    {
			 if(isShowLegend)
			 {
			      QFont fabric_font( painter->font());
			      fabric_font.setPointSize( fabric_font.pointSize()+2 );
			      fabric_font.setBold(true);
			      painter->setFont( fabric_font);
			      
			      painter->drawText( QPoint(35, 115), " link fragile." ); 	    
			      
			      fabric_font.setPointSize( fabric_font.pointSize()-2 ); 
			      fabric_font.setBold(false);
			      painter->setFont( fabric_font);
			 }
			 pen.setColor(Qt::blue); 			 
		    }
		    pen.setStyle(DashLine);    	
		    painter->setPen(pen);

		    if(moved == false && isShowLegend)
		    {			 			      
			 line.setPoints( 2,  5, 110,  32, 110 );
			 painter->drawPolyline((const QPointArray &)line);
		    }
	       } 
	       }
	  }
	  drawConnection(src, portFrom, dst, portTo);		
     }
     pen.setWidth(1); 
     pen.setColor(Qt::black); 
     pen.setStyle(SolidLine);
     painter->setPen(pen); 
}
//-----------------------------------------------------------drawConnection
void SvFabric::drawConnection(U32 src, U32 portFrom, U32 dst, U32 portTo, int Bundle)
{
     line.setPoints
	  ( 2, 
	    svDevices->at(src)->port[portFrom].x() + Bundle,
	    svDevices->at(src)->port[portFrom].y() + Bundle,
	    svDevices->at(dst)->port[portTo].x() - Bundle, 
	    svDevices->at(dst)->port[portTo].y() + Bundle);

     painter->drawPolyline((const QPointArray &)line);
}
//-----------------------------------------------------------drawConnection
void SvFabric::drawConnection(U32 src, U32 portFrom, U32 dst, U32 portTo)
{
     line.setPoints
	  ( 2, 
	    svDevices->at(src)->port[portFrom].x(), 
	    svDevices->at(src)->port[portFrom].y(),
	    svDevices->at(dst)->port[portTo].x(), 
	    svDevices->at(dst)->port[portTo].y() );

     painter->drawPolyline((const QPointArray &)line);
}
//-------------------------------------------------------setLinesFromOneSvDevice
void SvFabric::setLinesFromOneSvDevice(U32 src, U32 portFrom)
{
     U32 dst, portTo; 
     dst =  getDstSvDevice( src, portFrom);
     if(dst == svDevices->count())
     {
	  dst = src;
	  portTo = portFrom;
     }
     else
	  portTo = getDstPort(src, dst);

     line.setPoints( 2, 
		     svDevices->at(src)->port[portFrom].x(), 
		     svDevices->at(src)->port[portFrom].y(),
		     svDevices->at(dst)->port[portTo].x(), 
		     svDevices->at(dst)->port[portTo].y() );
}
//--------------------------------------------------------eraseConnection
void SvFabric::eraseConnection(U32 src, U32 portFrom, U32 dst, U32 portTo)
{
     QPointArray line;

     line.setPoints
	  ( 2, 
	    svDevices->at(src)->port[portFrom].x(), 
	    svDevices->at(src)->port[portFrom].y(),
	    svDevices->at(dst)->port[portTo].x(), 
	    svDevices->at(dst)->port[portTo].y() );

     painter->drawPolyline(line);
}
//--------------------------------------------------------getDstPort
U32 SvFabric::getDstPort(U32 src, U32 dst)
{
     U32 portTo = 0; 
     if(svDevices->at(dst)->getMAX() <= (int)portTo)  
	  return portTo;

     if((svDevices->at(dst) != 0) && (src != dst) && (dst < svDevices->count())) 
     {			    
	  for( portTo = 0; portTo < svDevices->at(dst)->portFids->count(); portTo++)
	  {
	       if(svDevices->at(dst)->getAdjFID(portTo) == svDevices->at(src)->getFID())
	       {
		    return portTo;
	       }
	  }	  
     }
     else
     {
	  qWarning("getDstPort: !((svDevices->at(dst) != 0) && (dst < svDevices->count()))");
     } 
     return portTo;
}
//----------------------------------------------------paintPortConnection
void SvFabric::paintPortConnection(U32 src, bool rotateAndPaint)
{
     for(U32 portFrom = 0; portFrom < svDevices->at(src)->portFids->count(); portFrom++)
     {       
	  U32 dst = getDstSvDevice(src, portFrom);
	  
	  if((dst < svDevices->count()) && (svDevices->at(dst) != 0) && (src != dst))
	  {
	       // if(svDevices->at(dst)->isAdjFID( svDevices->at(src)->getFID() ) )
		    connectNode(src, portFrom, dst, getDstPort(src,dst), rotateAndPaint);
	  }	  
     }
}
//-------------------------------------------------paintPortConnections
void SvFabric::paintPortConnections( bool rotateAndPaint)
{
     clrCnt = 0; //start from red when color links
     for(U32 i = 0; i < svDevices->count(); i++)
     {	
	  paintPortConnection(i, rotateAndPaint);	    
     }
}
//-------------------------------------------------paintPortConnByTC
void SvFabric::paintPortConnByTC(bool rotateAndPaint)
{
     clrCnt = 0; //start from red when color links
     U32 col = 0;
     U32 row = 0;

     for(row = 0; row < deviceMatrix->count(); row++)
     {
	  for(col = 0; col < deviceMatrix->at(row)->count(); col++)
	  {
	       paintPortConnection(svDevices->find(deviceMatrix->at(row)->at(col)), rotateAndPaint);
	  }
     }
}
////////////////////////////////////////////////////////end connections///////////

//------------------------------------------------paintBrokenLine for next version 
void SvFabric::paintBrokenLine()//for next version 
{
     QPen pen; 
     U32 portTo, svDeviceTo;
      
     if( isLinkBroken() )
     {
	  pen.setWidth(3); 
	  pen.setColor(Qt::red); 
	  pen.setStyle(DashLine);
	  painter->setPen(pen);
     }
     else
     {
	  pen.setWidth(3); 
	  pen.setColor(painter->backgroundColor()); 
	  pen.setStyle(SolidLine);
	  painter->setPen(pen); 
     }     
     svDeviceTo = getDstSvDevice( brknSvDevice, brknPort);
     if( svDeviceTo == svDevices->count() )
	  return;
     portTo = getDstPort(brknSvDevice, svDeviceTo);
     if( (int)portTo == svDevices->at(svDeviceTo)->getMAX() )
	  return;
     drawConnection(brknSvDevice, brknPort, svDeviceTo, portTo);

     pen.setWidth(1); 
     pen.setColor(Qt::black); 
     pen.setStyle(SolidLine);
     painter->setPen(pen); 
}
//-----------------------------------------------------------timerEvent
void SvFabric::timerEvent(QTimerEvent *)
{      
     if( isLinkBroken() )//for next version 
     {
	  setLinkBroken(false);    
     }
     else
     {
	  setLinkBroken();
	  brknSvDevice = 5;
	  brknPort = 0;	     
     }
     repaint(false);
}
//--------------------------------------------------------------isLinkBroken
bool  SvFabric::isLinkBroken()//for next version 
{
     return linkBroken;
}
//---------------------------------------------------------------setLinkBroken
bool  SvFabric::setLinkBroken(bool linkBroken1)//for next version 
{
     return linkBroken = linkBroken1;
}
//-------------------------------------------

/////////////////////////////////// view file  //////////////////////////////////

/* XPM */
static const char * const document_xpm[] = {
     "12 16 6 1",
     " 	c #040404",
     ".	c None",
     "X	c white",
     "o	c #808304",
     "O	c black",
     "+	c #f3f7f3",
     "       .....",
     " XXXXX  ....",
     " XXXXX X ...",
     " XXXXX XX ..",
     " XooXX    O.",
     " X+XXX+XXXO.",
     " XXXXXXXXXO.",
     " XoooXooXXO.",
     " XXXXXXXXXO.",
     " XXXXXXXXXO.",
     " XoXXoooXXO.",
     " XXXXXXXXXO.",
     "OXXXXXXXXXO.",
     "OXXXXXXXXXO.",
     "OOOOOOOOOOO.",
     "............"};

//----------------------------------------------------------------writeConnToFile
bool SvFabric::writeConnToFile(U32 count, QString flename, int flag)
{
     QFile f(flename);
     if ( !f.open( IO_ReadWrite  | IO_Translate | IO_Append ) ) {
	  qWarning(QString("Could not write to %1").arg(flename));
	  return false;
     }
     QTextStream s( &f );

     print_conn(s, count, flag, 20);

     f.close(); 
     return true; 
}
//----------------------------------------------------------------print_conn
QTextStream & SvFabric::print_conn(QTextStream &s, U32 i, int flag, int w)
{
     QString x;
     s << setw(3) << i + 1 << "  ";
     
     s.setf(flag, QTextStream::basefield);

     s << setw(w - 9) << u64toString(conn->at(i)->path_spec.conn_handle) << setw(8) << " "
       << setw(w - 9) << u64toString(conn->at(i)->path_spec.size) << setw(8) << " "
       << setw(w - 9) << conn->at(i)->path_spec.dst.fid << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.src.channel << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.dst.channel << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.CoS << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.u0.turn_path << setw(6) << " " 	  
  
       << setw(w - 9) << conn->at(i)->path_spec.gen_param[ARUBA_STE_AND_PTE_INDEX] << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.gen_param[ARUBA_BAR_INDEX] << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.num_paths << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.src.flags << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.dst.flags << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->src_fid << setw(8) << " " 
       << setw(w - 9) << u64toString(conn->at(i)->path_spec.ms_bits) << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.src.pred_rd_amt << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.dst.path_prot[0] << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.dst.path_prot[1] << setw(8) << " " 
       << setw(w - 9) << conn->at(i)->path_spec.mcast_group << setw(6) << " "       
       << setw(w - 9) << conn->at(i)->path_spec.flags << setw(8) << " "
       << setw(w - 9) << u64toString(conn->at(i)->path_spec.dst.trans_addr) <<setw(6)<<" "
       << setw(w - 9) << u64toString(conn->at(i)->path_spec.src.trans_addr) <<setw(8)<<" "
       << setw(w - 9) << conn->at(i)->conn_state  << setw(8) << " ";	       

     s << endl;
     
     return s;
}
int SvFabric::before_destroyed()
{
     if(!getDevCount()) return SG_SUCCESS;
     updateCreditTimer->disconnect(this);
     allNodesCreditTimer->disconnect(this);
     if(Win)
	  if(Win->isUpdatingTable)
	       return SG_ERROR;
     return SG_SUCCESS;
}
void SvFabric::setAliasName()
{
     if(terminus >= svDevices->count()) return;
     bool ok = false;
     int svDevice_num = terminus;
     QString aliasName = QInputDialog::getText
	  (svDevices->at(svDevice_num)->showFID() + " " + svDevices->at(svDevice_num)->getDeviceName() + 
	   " Set Alias ", "Enter Alias Name",
	   svDevices->at(svDevice_num)->showFID(svDevices->at(svDevice_num)->getFID()), &ok);
    if ( ok && !aliasName.isEmpty() )
    { 
	  svDevices->at(svDevice_num)->setAliasName(aliasName);	
	  isAliasNameUpdated = true;
    }
    else
	 svDevices->at(svDevice_num)->setSelected(false);

}
void SvFabric::setAnyReg()
{
     if(terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          
     if(svDevices->at(terminus)->spc_header.elp_offset == 0xffffffff) 
     {
	  QMessageBox::warning( this, "Register Info",
				"Read Failure"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
	  return;
     }
     bool ok = false;
     QString offset;
     U32 svDevice_num = terminus;
#if 0
     if(svDevices->at(svDevice_num)->getName() == "SvSG1010")
	  offset = "f10";
     else if(svDevices->at(svDevice_num)->getName() == "SvSG2010")
	   offset = "56b4";
     else
	  offset = QString::null;
#else
     offset = "0";
#endif
     QString strOffset = QInputDialog::getText
	  (svDevices->at(svDevice_num)->showFID() + " " + svDevices->at(svDevice_num)->getDeviceName() + 
	   " Show Register ","Enter Register offset", offset, &ok); 
    if ( ok && !strOffset.isEmpty()  )
    { 
	 m_reg_offset   = strOffset.toUInt(&ok, 16);
	 if(svDevices->at(svDevice_num)->getName() == "SvSG2010" && m_reg_offset >= 0x10000)
	 {
	      QMessageBox::warning( this, "Register Info",
					  "Register offset more then 0x10000"	
				    "\n\n", "Ok", 0, 0, 0, 1 );
	      svDevices->at(terminus)->setSelected(false);
	 }
	 else
	 {
	      terminus = svDevice_num;
	      showAnyReg();
	 }
    }
}
void SvFabric::showAnyReg()
{
     if(!getDevCount() || (terminus >= svDevices->count())) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          	
     if(svDevices->at(terminus)->spc_header.elp_offset == 0xffffffff) 
     {
	  QMessageBox::warning( this, "Register Info",
				"Read Failure"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
	  return;
     }
     if(Win) 
	  if(stopTimersForAnyReg() == true) 
	       return;
     Win = new SvTableWindow( 0, 0, WDestructiveClose );
     Win->svDeviceNum = terminus;
     Win->setCaption( svDevices->at(Win->svDeviceNum)->showFID() +
		      QString(" Reg at offset: %1").arg(m_reg_offset, 8, 16)); 

     Win->name =  "0x" + QString::number(svDevices->at(Win->svDeviceNum)->getFID(),16) + 
	  "_Show_Reg" + QString("_offset0x%1").arg(m_reg_offset, 0, 16);
     Win->firstTable = false;
     if(sg_isAgentOpen && client)
	  connect( Win, SIGNAL( destroyed() ), client, SLOT( m_flush() ) );
     int ii, j;

     QString creditName[7] =  
     {" FID ", " RegValue  ", " num/s", " ", " ", "Legend"};
     Win->table->setNumCols( 6 );
     Win->table->setNumRows( 5 );
     Win->table->verticalHeader()->setOrientation(QHeader::Vertical);
     Win->table->horizontalHeader()->setOrientation(QHeader::Horizontal);
     for(ii = 0; ii < Win->table->numRows(); ii++) 
     {	  
	  Win->table->verticalHeader()->setLabel(ii, " ");
	  for(j = 0; j < Win->table->numCols(); j++) 
	  {		  
	       Win->table->clearCell(ii, j);
	  }
     }
     for(ii = 0; ii < Win->table->numCols(); ii++) //30
     {
	  Win->table->horizontalHeader()->setLabel(ii,creditName[ii]);
     }
     connect( allNodesCreditTimer, SIGNAL(timeout()), this,SLOT(populateAnyReg()) );
     populateAnyReg();
     if(Win)
     {
	  Win->table->adjustColumn ( 0 );
	  Win->table->adjustColumn ( 1 );
	  Win->table->adjustColumn ( 2 );
	  Win->firstTable = true;
	  Win->resizeWin(2);
     }
}
void SvFabric::populateAnyReg()
{
     if(sg_isAgentOpen && client)
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }
     if(!Win){ stopTimers(); return; } 

     Win->isUpdatingTable = true;
     int countRow = 0;
     sg_reg_val_ioctl_t * reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
     reg->version = m_fabric_version;

     if( Win->firstTable == false )	
     {
	  bool ok;
	  QString range[3] = {"100", "200", "300"};

	  if ( QFile::exists( "reg_range.txt" ) ) {
	       QFile f( "reg_range.txt" );
	       if ( f.open( IO_ReadOnly) ) {
		    int ii = 0;
		    QTextStream ts( &f );
		    
		    while ( (!ts.eof()) && ii < 3)      // until end of file...
		    {
			 range[ii] = ts.readLine();
			 if(range[ii] != "")
			      ii++;
		    }		    
		    f.close();
	       }
	  } 
	  U32 i = 4;
	  QString strNum = " num";// "byte";// MB

	  TableItem * item = new TableItem(Win->table,QTableItem::Never, "   ");
	  item->g.setColor( QColorGroup::Base, lightGray);
	  Win->table->setItem( 0, i, item ); 
	  Win->table->setText(  0, i + 1, "more them 0" + strNum );

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, green);
	  Win->table->setItem( 1, i, item ); 
	  Win->table->setText(  1, i + 1, "0 - " + range[0] + strNum + " per sec");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, yellow);
	  Win->table->setItem( 2, i, item ); 
	  Win->table->setText(  2, i + 1, range[0] + " - " + range[1] + strNum + " per sec");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, magenta);
	  Win->table->setItem( 3, i, item ); 
	  Win->table->setText(  3, i + 1, range[1] + " - " + range[2] + strNum + " per sec");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, red); 
	  Win->table->setItem( 4, i, item );
	  Win->table->setText(  4, i + 1, "more than " + range[2] + strNum + " per sec");

	  Win->range[0] = range[0].toUInt(&ok);
	  Win->range[1] = range[1].toUInt(&ok);
	  Win->range[2] = range[2].toUInt(&ok);
     }    
     if(sg_isAgentOpen && (!Win))
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
	  delete reg;
	  reg = 0;
	  Win->isUpdatingTable = false;
	  return;
     }
     countRow = populateNodeAnyReg(reg,  Win, Win->svDeviceNum, countRow);

     delete reg;
     reg = 0;
     if(Win)
     {
	  Win->isUpdatingTable = false;
	  if(countRow)
	       allNodesCreditTimer->start( 1000, true);
	  else
	       stopTimersForAnyReg();
     }
} 
int SvFabric::populateNodeAnyReg(sg_reg_val_ioctl_t * reg, SvTableWindow* mdiWin, int nodeNum, int countRow )
{
     U32  ii,  ent_size = 0, value = 0, per_reg_size = sizeof(U32);
     QString x;
     bool ok;
     reg->fid = svDevices->at(nodeNum)->getFID();  
     ent_size = sizeof(U32);
     if(sg_isAgentOpen && (!mdiWin))
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
	  return 0;
     }
     value = 0;
     if( mdiWin->firstTable == false )	
     {
	  mdiWin->table->verticalHeader()->setLabel(countRow,x.sprintf("# %d",nodeNum+1) );
	  mdiWin->table->setText( countRow, 0, " " + svDevices->at(nodeNum)->showFID() );
     }
     reg->num_regs     = 1;  
     reg->offset       = m_reg_offset;         
     reg->per_reg_size = per_reg_size;     
     reg->buf          = &value; 

     if(m_ioctl_reg_read(reg))
     {	
	  if(allNodesCreditTimer->isActive())	
	  {
	       allNodesCreditTimer->stop();
	       allNodesCreditTimer->disconnect( this );
	  }
	  qWarning(" SvFabric::populateNodeAnyReg read failure.");
	  mdiWin->table->setText( 0, 1, " read" );
	  mdiWin->table->setText( 0, 2, "failure" );
	  return 0;
     }
     ii = 1;
     if( mdiWin->firstTable == false )	
     {	       	      
	  TableItem * item = new TableItem(mdiWin->table,QTableItem::Never, x.sprintf( "%X ", value));
	  mdiWin->table->setItem( countRow, ii, item ); 	       
     }
     else
     {
	  U32 range, prev_value = mdiWin->table->text( countRow, ii).toUInt(&ok, 16);	
	      
	  if(value)       //lightGray, red, green, blue, cyan, magenta
	  {		   
	       if(value >= prev_value )  //MB
		    range = value - prev_value;
	       else
		    range = prev_value - value;
	       
	       if(range)
	       {			
		    if(range > mdiWin->range[0])
		    {
			 if(range > mdiWin->range[1])
			 {
			      if(range > mdiWin->range[2])
			      {
				   if(((TableItem * )(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != red)
				   {
					((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, red);
				   }
			      }
			      else if(((TableItem * )(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != magenta)
				   ((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, magenta);
			 }			      
			 else	if(((TableItem * )(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != yellow)
			      ((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, yellow);
		    }
		    else if(((TableItem * )(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != green)
			 ((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, green);
		    
		    mdiWin->table->setText( countRow, ii, x.sprintf( "%08X ",value ));	
		    mdiWin->table->setText( countRow, ++ii, x.sprintf( "%u ",range ));	
	       }
	       else	
	       {
		    if(((TableItem *)(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != lightGray)
		    {		   
			 ((TableItem *)(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, lightGray);

			 mdiWin->table->setText( countRow, ii, x.sprintf( "%08X ",value ));
			 mdiWin->table->setText( countRow, ++ii, x.sprintf( "%u ",range));				      
		    }
	       }
	  }
	  else
	  {	   
	       if(prev_value)
		    mdiWin->table->setText( countRow, ii, x.sprintf( "%x ",value ));	
	       if(((TableItem *)(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != white)	
	       {
		    ((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, white);
		    mdiWin->table->setText( countRow, ++ii, x.sprintf( "%u ",value ));	
	       }
	  }
     }	
     return countRow+1;
}
void SvFabric::showFrames()
{
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
          return;
     }          	
     if(!getDevCount()) return;
     if(Win) 
	  if(stopTimersForFrames() == true) 
	       return;
     Win = new SvTableWindow( 0, 0, WDestructiveClose );
     Win->setCaption( "Show Frames/Lines" ); 
     Win->name = "ShowFrames";
     Win->firstTable = false;
     if(sg_isAgentOpen && client)
	  connect( Win, SIGNAL( destroyed() ), client, SLOT( m_flush() ) );
     
     int ii, j;
     QString k_mb = SvTableWindow::k_mb;
     
     QString creditName[27] =  
	  {" FID ", 
	   "L0 Fr(" + k_mb + ")", "L0 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
	   "L1 Fr(" + k_mb + ")", "L1 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
	   "L2 Fr(" + k_mb + ")", "L2 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
	   "L3 Fr(" + k_mb + ")", "L3 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
	   "L4 Fr(" + k_mb + ")", "L4 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
	   "L5 Fr(" + k_mb + ")", "L5 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", "", "Legend"};	       
     
     Win->table->setNumRows( svDevices->count() + 1); 
     Win->table->setNumCols(27);
     if(Win->table->numRows() < 5)
	  Win->table->setNumRows( 5 );
     Win->table->verticalHeader()->setOrientation(QHeader::Vertical);
     Win->table->horizontalHeader()->setOrientation(QHeader::Horizontal);

     Win->prevValue = new PrevValueArr(Win->table->numRows());
     Win->frame_prevValue = new PrevValueArr(Win->table->numRows());

     for(ii = 0; ii < Win->table->numRows(); ii++) 
     {	  
	  Win->table->verticalHeader()->setLabel(ii, "");
	  for(j = 0; j < Win->table->numCols(); j++) 
	  {		  
	       Win->table->clearCell(ii, j);
	  }
	  Win->prevValue->insert(ii, new PrevValue(SG_GRAPH_COMP_PORT_MAX));	
	  Win->frame_prevValue->insert(ii, new PrevValue(SG_GRAPH_COMP_PORT_MAX));	
     }
     for(ii = 0; ii < Win->table->numCols(); ii++) //27
     {
	  Win->table->horizontalHeader()->setLabel(ii,creditName[ii]);
     }	       
     connect( allNodesCreditTimer, SIGNAL(timeout()), this,SLOT(populateFrames()) );
     populateFrames();	  	       
     if(Win)
     {	       
	  Win->firstTable = true;
	  Win->resizeWin(0);
     }
}
void SvFabric::updateKbMb()
{
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
          return;
     }          	
     if(!getDevCount()) return;
     if(!Win) return;
     int ii, col;
     QString k_mb = SvTableWindow::k_mb;

     if(Win->name == "ShowLines")
     {
	  col = 9;
	  QString creditName[12] =  
	       {" FID ", 
		"L0 " + k_mb + "b/s ", 
		"L1 " + k_mb + "b/s ", 
		"L2 " + k_mb + "b/s ",   
		"L3 " + k_mb + "b/s ", 
		"L4 " + k_mb + "b/s ", 
		"L5 " + k_mb + "b/s ",  " ", " ", "Legend"};

	  for(ii = 0; ii < Win->table->numCols(); ii++) //10
	  {
	       Win->table->horizontalHeader()->setLabel(ii,creditName[ii]);
	  }	       	  	  
     }
     else if(Win->name == "ShowFrames")
     {
	  col = 25;
	  QString creditName[27] =  
	       {" FID ", 
		"L0 Fr(" + k_mb + ")", "L0 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
		"L1 Fr(" + k_mb + ")", "L1 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
		"L2 Fr(" + k_mb + ")", "L2 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
		"L3 Fr(" + k_mb + ")", "L3 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
		"L4 Fr(" + k_mb + ")", "L4 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", 
		"L5 Fr(" + k_mb + ")", "L5 Ln(" + k_mb + ")", "L/F", k_mb + "b/s  ", "", "Legend"};	       
	  
	  for(ii = 0; ii < Win->table->numCols(); ii++) //27
	  {
	       Win->table->horizontalHeader()->setLabel(ii,creditName[ii]);
	  }	       
     }
     else
	  return;

     QString range[3] = {QString("%1").arg(Win->range[0]),
			 QString("%1").arg(Win->range[1]),
			 QString("%1").arg(Win->range[2])};

     TableItem * item = new TableItem(Win->table,QTableItem::Never, "   ");
     item->g.setColor( QColorGroup::Base, lightGray);
     Win->table->setItem( 0, col, item ); 
     Win->table->setText( 0, col + 1, "0 " + SvTableWindow::k_mb + "b");
     
     item = new TableItem(Win->table,QTableItem::Never, "  ");	
     item->g.setColor( QColorGroup::Base, green);
     Win->table->setItem( 1, col, item ); 
     Win->table->setText( 1, col + 1, "1 - " + range[0] + " " + SvTableWindow::k_mb + "b/s");
     
     item = new TableItem(Win->table,QTableItem::Never, "  ");	
     item->g.setColor( QColorGroup::Base, yellow);
     Win->table->setItem( 2, col, item ); 
     Win->table->setText( 2, col + 1, range[0] + " - " + range[1] + " " + SvTableWindow::k_mb + "b/s");
     
     item = new TableItem(Win->table,QTableItem::Never, "  ");	
     item->g.setColor( QColorGroup::Base, magenta);
     Win->table->setItem( 3, col, item ); 
     Win->table->setText(  3, col + 1, range[1] + " - " + range[2] + " " + SvTableWindow::k_mb + "b/s");
     
     item = new TableItem(Win->table,QTableItem::Never, "  ");	
     item->g.setColor( QColorGroup::Base, red); 
     Win->table->setItem( 4, col, item );
     Win->table->setText( 4, col + 1, "> " + range[2] + " " + SvTableWindow::k_mb + "b/s");
     
     if( Win->isMinimized() )
     {
	Win->show();  //MDI Window to show conn, ports, reg
	Win->showNormal();	  	    
     }
     else
     {            
	if( !Win->isActiveWindow() || !Win->isVisible() || Win->isHidden() )
	{	  
	   Win->setActiveWindow(); 	 
	   Win->raise();
	   Win->show();
	   return;
	}
	Win->hide();
	  Win->showMinimized();
	  Win->showNormal();
     }          
}
void SvFabric::showLines()
{
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
          return;
     }          	
     if(!getDevCount()) return;
     if(Win) 
	  if(stopTimersForFrames() == true) 
	       return;
     Win = new SvTableWindow( 0, 0, WDestructiveClose );
     Win->setCaption( "Show Lines MB/sec" ); 
     Win->name = "ShowLines";
     Win->firstTable = false;
     if(sg_isAgentOpen && client)
	  connect( Win, SIGNAL( destroyed() ), client, SLOT( m_flush() ) );
     int ii, j;
     QString k_mb = SvTableWindow::k_mb;
     QString creditName[12] =  
	  {" FID ", "L0 " + k_mb + "b/s ", "L1 " + k_mb + "b/s ", "L2 " + k_mb + "b/s ",   
	   "L3 " + k_mb + "b/s ", "L4 " + k_mb + "b/s ", "L5 " + k_mb + "b/s ",  " ", " ", "Legend"};
 
     Win->table->setNumRows( svDevices->count() + 1); 
     Win->table->setNumCols(11);
     if(Win->table->numRows() < 5)
	  Win->table->setNumRows( 5 );

     Win->table->verticalHeader()->setOrientation(QHeader::Vertical);
     Win->table->horizontalHeader()->setOrientation(QHeader::Horizontal);

     Win->prevValue = new PrevValueArr(Win->table->numRows());
     Win->frame_prevValue = new PrevValueArr(Win->table->numRows());

     for(ii = 0; ii < Win->table->numRows(); ii++) 
     {	  
	  Win->table->verticalHeader()->setLabel(ii, "");
	  for(j = 0; j < Win->table->numCols(); j++) 
	  {		  
	       Win->table->clearCell(ii, j);
	  }
	  Win->prevValue->insert(ii, new PrevValue(SG_GRAPH_COMP_PORT_MAX));	
	  Win->frame_prevValue->insert(ii, new PrevValue(SG_GRAPH_COMP_PORT_MAX));	
     }
     for(ii = 0; ii < Win->table->numCols(); ii++) //10
     {
	  Win->table->horizontalHeader()->setLabel(ii,creditName[ii]);
     }	       
     connect( allNodesCreditTimer, SIGNAL(timeout()), this,SLOT(populateFrames()) );
     populateFrames();	  	       
     if(Win)
     {	       
	  Win->firstTable = true;
	  Win->resizeWin(2);
     }
}

void SvFabric::populateFrames()
{
     if(sg_isAgentOpen && client)
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }
     if(!Win){ stopTimers(); return; } 

     Win->isUpdatingTable = true;
     int countRow = 0;
     int ii;
     sg_reg_val_ioctl_t * reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
     reg->version = m_fabric_version;

     if( Win->firstTable == false )	
     {
	  bool ok;
	  QString range[3] = {"10", "20", "30"};

	  if ( QFile::exists( "line_range.txt" ) ) {
	       QFile f( "line_range.txt" );
	       if ( f.open( IO_ReadOnly) ) {
		    int i = 0;
		    QTextStream ts( &f );
		    
		    while ( (!ts.eof()) && i < 3)      // until end of file...
		    {
			 range[i] = ts.readLine();
			 if(range[i] != "")
			      i++;
		    }		    
		    f.close();
	       }
	  } 
	  int col;

	  if(Win->name == "ShowLines")
	  {
	       col = 9;
	  }
	  else
	  {
	       col = 25;
	  }
	  
	  TableItem * item = new TableItem(Win->table,QTableItem::Never, "   ");
	  item->g.setColor( QColorGroup::Base, lightGray);
	  Win->table->setItem( 0, col, item ); 
	  Win->table->setText( 0, col + 1, "0 " + SvTableWindow::k_mb + "b");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, green);
	  Win->table->setItem( 1, col, item ); 
	  Win->table->setText( 1, col + 1, "1 - " + range[0] + " " + SvTableWindow::k_mb + "b/s");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, yellow);
	  Win->table->setItem( 2, col, item ); 
	  Win->table->setText( 2, col + 1, range[0] + " - " + range[1] + " " + SvTableWindow::k_mb + "b/s");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, magenta);
	  Win->table->setItem( 3, col, item ); 
	  Win->table->setText(  3, col + 1, range[1] + " - " + range[2] + " " + SvTableWindow::k_mb + "b/s");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, red); 
	  Win->table->setItem( 4, col, item );
	  Win->table->setText( 4, col + 1, "> " + range[2] + " " + SvTableWindow::k_mb + "b/s");

	  Win->range[0] = range[0].toUInt(&ok);
	  Win->range[1] = range[1].toUInt(&ok);
	  Win->range[2] = range[2].toUInt(&ok);
     }          
     for(ii = 0; ii < (int)svDevices->count(); ii++)
     {
	  if(sg_isAgentOpen && (!Win))
	  {
	       if(client->m_flush()== SG_ERROR)
		    qWarning("can't flush");
	       delete reg;
	       reg = 0;
	       Win->isUpdatingTable = false;
	       return;
	  }
	  countRow = populateNodeFrames(reg, Win, ii, countRow);

	  if(countRow == 0)
	       break;
     }
     delete reg;
     reg = 0;
     if(Win)
     {
	  Win->isUpdatingTable = false;
	  if(countRow)
	       allNodesCreditTimer->start(1000, true);
	  else
	       stopTimersForFrames();
     }
} 
//---------------------------------------------------------------------------populateNode8B10Breg
int SvFabric::populateNodeFrames(sg_reg_val_ioctl_t * reg, SvTableWindow* mdiWin, int nodeNum, int countRow )
{
     if(sg_isAgentOpen && (!mdiWin))
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
	  return 0;
     }
     if( mdiWin->firstTable == false )	
     {
	  QString x;
	  mdiWin->table->verticalHeader()->setLabel(countRow,x.sprintf("%2d",nodeNum+1) );
	  mdiWin->table->setText( countRow, 0, svDevices->at(nodeNum)->showFID() );
	  if(svDevices->at(nodeNum)->spc_header.elp_offset == 0xffffffff) 
	  {
	        mdiWin->table->setText( countRow, 1, " read" );
		mdiWin->table->setText( countRow, 2, "failure" );
	  }
     }
     if(svDevices->at(nodeNum)->spc_header.elp_offset != 0xffffffff) 
     {
     U32  max, link, col, offset = 0, ent_size = 0, value = 0, per_reg_size = sizeof(U32);
     U32 buffer[2];
     QString x;

     value = 0;
     max = svDevices->at(nodeNum)->getCurrentPortMAX();
     offset = svDevices->at(nodeNum)->elp_lst.offset + 0xc;
     ent_size = svDevices->at(nodeNum)->elp_lst.ent_size;

     reg->fid = svDevices->at(nodeNum)->getFID();  
     reg->num_regs     = 2;  
     reg->offset       = offset;         
     reg->per_reg_size = per_reg_size;     
     reg->buf          = buffer; 

     if(m_ioctl_reg_read(reg))
     {	
	  if(allNodesCreditTimer->isActive())	
	  {
	       allNodesCreditTimer->stop();
	       allNodesCreditTimer->disconnect( this );
	  }
	  qWarning("populateNodeFrames: ioctl_reg_read failed.");
	  return 0;
     }
     for(link = 1; link <= max; link++) 
     {	   
	  U32 frame_range = 0;
	  value = 0;	 	 
	  buffer[0] = buffer[1] = 0;
	  reg->num_regs     = 2;  
	  reg->offset       = offset;         
	  reg->per_reg_size = per_reg_size;     
	  reg->buf          = buffer; 
	  
	  if(m_ioctl_reg_read(reg))
	  {	
	       qWarning("populateNodeFrames: ioctl_reg_read failed.");
	  }
	  if(mdiWin->name == "ShowLines")
	  {
	       U32 frame_value = buffer[0]; //frames
	       frame_value = frame_value/SvTableWindow::DIVIDSER;
	       value = buffer[1]; //lines
	       value = value/SvTableWindow::DIVIDSER;
	       
	       col = link;
	       if( mdiWin->firstTable == false )	
	       {	       	                                               
		    mdiWin->frame_prevValue->at(countRow)->at(link - 1) = frame_value;
		    mdiWin->prevValue->at(countRow)->at(link - 1) = value;
		    TableItem * item = new TableItem(mdiWin->table,QTableItem::Never, x.sprintf( "%u ", 0) );
		    mdiWin->table->setItem( countRow, col, item ); 	       
	       }
	       else
	       {
		    U32 frame_prev_value = mdiWin->frame_prevValue->at(countRow)->at(link - 1);
		    
		    if(frame_value >= frame_prev_value )  //MB
			 frame_range = frame_value - frame_prev_value;
		    else
			 frame_range = frame_value + (0xffffffff - frame_prev_value);
		    mdiWin->frame_prevValue->at(countRow)->at(link - 1) = frame_value;  
		    
		    populateLineK_MBperSec(mdiWin, link, col, countRow, value, frame_range);
	       }	
	  }
	  else 
	  {
	       value = buffer[0]; //frames
	       value = value/SvTableWindow::DIVIDSER;
	       
	       //for(col = 3*link - 2; col < 3*link; col++) 
	       for(col = 4*link - 3; col < 4*link; col++) 
	       {	
		    bool show_mb_per_sec = false;
		     
		    // if(col - (3*link - 2) == 1) 
		    if(col - (4*link - 3) == 1) 
			 show_mb_per_sec = true;
		    
	  if( mdiWin->firstTable == false )	
	  {
	       TableItem * item = new TableItem(mdiWin->table,QTableItem::Never, x.sprintf( "%u ", value/0x10 ));// Frames/Lines(M)	
	       mdiWin->table->setItem( countRow, col, item ); 
	       ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, white);

	       if(show_mb_per_sec) 
	       {
		    col++;
		    mdiWin->frame_prevValue->at(countRow)->at(link - 1) = value;
		    TableItem * item = new TableItem(mdiWin->table,QTableItem::Never, x.sprintf( "%u ", 0 ));
		    mdiWin->table->setItem( countRow, col, item ); 
		    ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, white);

		    col++;
		    mdiWin->prevValue->at(countRow)->at(link - 1) = value;
		    item = new TableItem(mdiWin->table,QTableItem::Never, x.sprintf( "%u ", 0 ));
		    mdiWin->table->setItem( countRow, col, item ); 
	       }
	  }
	  else
	  {
	       bool ok;

	       if(value/0x10 != mdiWin->table->text(countRow, col).toUInt(&ok))
		    mdiWin->table->setText( countRow, col, x.sprintf( "%u ", value/0x10 )); // Frames/Lines(M)	

	       if(show_mb_per_sec) //lightGray, red, green, blue, cyan, magenta
	       {
		    col++;
		    if(value)      
		    {		   
			 U32 lines_per_frame = 0;
			 U32 range, prev_value = mdiWin->prevValue->at(countRow)->at(link - 1);

			 if(value >= prev_value)  //MB
			      range = value - prev_value;
			 else
			      range = value + (0xffffffff - prev_value);

			 if(frame_range)
			 {			 
			      if(range > frame_range)
			      {
				   lines_per_frame = (U32)(range/frame_range + 0.5);
				   range = range - frame_range; // (U32)(frame_range *3/4);
			      }
			      else
			      {
				   lines_per_frame = 1;
				   range = 0;
			      }
			 }
			 else
			 {
			      lines_per_frame = 0;
			      range = 0;
			 }			 
			 if(lines_per_frame != mdiWin->table->text(countRow, col).toUInt(&ok))
			      mdiWin->table->setText( countRow, col, x.sprintf( "%u ", lines_per_frame )); // Frames/Lines(M)
			 col++;
			 if(range)
			 {			
			      if(range > mdiWin->range[0])
			      {
				   if(range > mdiWin->range[1])
				   {
					if(range > mdiWin->range[2])
					{
					     if(((TableItem * )(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != red)
					     {
						  ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, red);
					     }
					}
					else if(((TableItem * )(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != magenta)
					     ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, magenta);
				   }			      
				   else	if(((TableItem * )(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != yellow)
					((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, yellow);
			      }
			      else if(((TableItem * )(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != green)
				   ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, green);
			      
			      mdiWin->table->setText( countRow, col, x.sprintf( "%u ",range ));	
			 }
			 else	
			 {
			      if(((TableItem *)(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != white )
			      {		   
				   if(((TableItem *)(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != lightGray)
				   {
					((TableItem *)(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, lightGray);
					 mdiWin->table->setText( countRow, col, x.sprintf( "%u ",range));
				   }
				   else if(range != mdiWin->table->text( countRow, col).toUInt(&ok))
					mdiWin->table->setText( countRow, col, x.sprintf( "%u ",range));

			      }
			      else if(range != mdiWin->table->text( countRow, col).toUInt(&ok))
				   mdiWin->table->setText( countRow, col, x.sprintf( "%u ",range));
			 }
		    }
		    else
		    {	   
			 if(mdiWin->table->text( countRow, col).toUInt(&ok))
			      mdiWin->table->setText( countRow, col, x.sprintf( "%u ",value ));	
			 col++;
			 if(((TableItem *)(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != white)	
			 {
			      ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, white);
			      mdiWin->table->setText( countRow, col, x.sprintf( "%u ",value ));	
			 }
		    }
		    mdiWin->prevValue->at(countRow)->at(link - 1) = value;
	       }
	       else
	       {
		    U32 frame_prev_value = mdiWin->frame_prevValue->at(countRow)->at(link - 1);

		    if(value >= frame_prev_value )  //MB
			 frame_range = value - frame_prev_value;
		    else
			 frame_range = value + (0xffffffff - frame_prev_value);
		    mdiWin->frame_prevValue->at(countRow)->at(link - 1) = value;  
	       }
	  }	
	  value = buffer[1]; //Lines
	  value = value/SvTableWindow::DIVIDSER; //16)/0x100000
	       }//for loop
	  }
	  offset = offset + ent_size; //0x40;
     }
     }
     return countRow+1;
}
void SvFabric::populateLineK_MBperSec(SvTableWindow* mdiWin, int link, int col, int countRow, U32 value, U32 frame_range)
{
     QString x;
     
     if(value)      
     {	
	  bool ok;
	  U32 range, prev_value = mdiWin->prevValue->at(countRow)->at(link - 1);

	  	  
	  if(value >= prev_value)  //MB
	       range = value - prev_value;
	  else
	       range = value + (0xffffffff - prev_value);
	  
	  if(frame_range)
	  {			 
	       if(range > frame_range)
		    range = range - frame_range; // (U32)(frame_range *3/4);
	       else
		    range = 0;
	  }
	  else
	       range = 0;

	  if(range)
	  {			
	       if(range > mdiWin->range[0])
	       {
		    if(range > mdiWin->range[1])
		    {
			 if(range > mdiWin->range[2])
			 {
			      if(((TableItem * )(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != red)
			      {
				   ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, red);
			      }
			 }
			 else if(((TableItem * )(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != magenta)
			      ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, magenta);
		    }			      
		    else	if(((TableItem * )(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != yellow)
			 ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, yellow);
	       }
	       else if(((TableItem * )(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != green)
		    ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, green);
	       
	       mdiWin->table->setText( countRow, col, x.sprintf( "%u ", range));	
	  }
	  else	
	  {
	       if(((TableItem *)(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != white )
	       {		   
		    if(((TableItem *)(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != lightGray)
		    {
			 ((TableItem *)(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, lightGray);	
			 mdiWin->table->setText( countRow, col, x.sprintf( "%u ",range));
		    }
		    else if(range != mdiWin->table->text( countRow, col).toUInt(&ok))
			 mdiWin->table->setText( countRow, col, x.sprintf( "%u ",range));
		    
	       }
	       else if(range != mdiWin->table->text( countRow, col).toUInt(&ok))
		    mdiWin->table->setText( countRow, col, x.sprintf( "%u ",range));
	  }
     }
     else
     {	   
	  if(((TableItem *)(mdiWin->table->item( countRow, col)))->g.color( QColorGroup::Base) != white)	
	  {
	       ((TableItem * )(mdiWin->table->item( countRow, col)))->g.setColor( QColorGroup::Base, white);
	       mdiWin->table->setText( countRow, col, x.sprintf( "%u ", value));	
	  }
     }
     mdiWin->prevValue->at(countRow)->at(link - 1) = value;
}
//-------------------------------------------show8B10B()
void SvFabric::show8B10B()
{
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
          return;
     }          	
     if(!getDevCount()) return;
     if(Win) 
	  if(stopTimersFor8B10B() == true) 
	       return;
     Win = new SvTableWindow( 0, 0, WDestructiveClose );
     Win->setCaption( "Show Status (8B10B errors) registers" ); 
     Win->name = "Show8B10B";
     Win->firstTable = false;
     if(sg_isAgentOpen && client)
	  connect( Win, SIGNAL( destroyed() ), client, SLOT( m_flush() ) );
     int ii, j;
     QString creditName[10] =  
     {" FID", "Link 0", "Link 1", "Link 2", "Link 3", "Link 4", "Link 5", " ", " ", "Legend"}; 

     Win->table->setNumRows(svDevices->count() + 1); 
     Win->table->setNumCols(10);
     if(Win->table->numRows() < 6)
	  Win->table->setNumRows( 6 );
     Win->table->verticalHeader()->setOrientation(QHeader::Vertical);
     Win->table->horizontalHeader()->setOrientation(QHeader::Horizontal);
     for(ii = 0; ii < Win->table->numRows(); ii++) 
     {	  
	  Win->table->verticalHeader()->setLabel(ii, " ");
	  for(j = 0; j < Win->table->numCols(); j++) 
	  {		  
	       Win->table->clearCell(ii, j);
	  }
     }
     for(ii = 0; ii < Win->table->numCols(); ii++) //30
     {
	  Win->table->horizontalHeader()->setLabel(ii,creditName[ii]);
     }
     connect( allNodesCreditTimer, SIGNAL(timeout()), this,SLOT(populate8B10Breg()) );
     populate8B10Breg();	  	  
     if(Win)
     {	       
	  Win->firstTable = true;
	  Win->resizeWin(1);
     }
}
void SvFabric::populate8B10Breg()
{
     if(sg_isAgentOpen && client)
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }
     if(!Win){ stopTimers(); return; } 

     Win->isUpdatingTable = true;
     int countRow = 0;
     U32 ii;
     sg_reg_val_ioctl_t * reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
     reg->version = m_fabric_version;
     for(ii = 0; ii < svDevices->count(); ii++)
     {
	  if(sg_isAgentOpen && (!Win))
	  {
	       if(client->m_flush()== SG_ERROR)
		    qWarning("can't flush");
	       delete reg;
	       reg = 0;
	       return;
	  }
	  countRow = populateNode8B10Breg(reg,  Win, ii, countRow);
	  if(countRow == 0)
	       break;
     }
     if( Win->firstTable == false )	
     {
	  bool ok;
	  QString range[3] = {"10", "100", "400"};

	  if ( QFile::exists( "8b10b_range.txt" ) ) {
	       QFile f( "8b10b_range.txt" );
	       if ( f.open( IO_ReadOnly) ) {
		    int i = 0;
		    QTextStream ts( &f );
		    
		    while ( (!ts.eof()) && i < 3)      // until end of file...
		    {
			 range[i] = ts.readLine();
			 if(range[i] != "")
			      i++;
		    }		    
		    f.close();
	       }
	  } 
	  TableItem * item = new TableItem(Win->table,QTableItem::Never, "   ");
	  item->g.setColor( QColorGroup::Base, lightGray);
	  Win->table->setItem( 0, 8, item ); 
	  Win->table->setText(  0, 9, " 1 - 100 errors ");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, cyan);
	  Win->table->setItem( 1, 8, item ); 
	  Win->table->setText(  1, 9, " more than 100  errors ");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, green);
	  Win->table->setItem( 2, 8, item ); 
	  Win->table->setText(  2, 9, " 0 - " + range[0] + " errors per sec");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, yellow);
	  Win->table->setItem( 3, 8, item ); 
	  Win->table->setText(  3, 9, " " + range[0] + " - " + range[1] + " errors per sec");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, magenta);
	  Win->table->setItem( 4, 8, item ); 
	  Win->table->setText(  4, 9, " " + range[1] + " - " + range[2] + " errors per sec");

	  item = new TableItem(Win->table,QTableItem::Never, "  ");	
	  item->g.setColor( QColorGroup::Base, red);
	  Win->table->setItem( 5, 8, item ); 
	  Win->table->setText(  5, 9, " more than " + range[2] + " errors per sec"); 

	  Win->range[0] = range[0].toUInt(&ok);
	  Win->range[1] = range[1].toUInt(&ok);
	  Win->range[2] = range[2].toUInt(&ok);
     }          
     delete reg;
     reg = 0;
     if(Win)
     {
	  Win->isUpdatingTable = false;
	  if(countRow)
	       allNodesCreditTimer->start( 1000, true);
	  else
	       stopTimersFor8B10B();
     }
} 
void SvFabric::showFabricPorts()
{
     int ii, j;
     SvTableWindow *Win = new SvTableWindow( 0, 0, WDestructiveClose );
     Win->setCaption( "Show Ports" ); 
     Win->name = "ShowPorts";
     QString fabricPorts[4] = {"srcFID", "srcPort", "dstFID", "dstPort"}; 

     Win->table->setNumRows(svDevices->count()); 
     Win->table->setNumCols(4);
     Win->table->verticalHeader()->setOrientation(QHeader::Vertical);
     Win->table->horizontalHeader()->setOrientation(QHeader::Horizontal);
     for(ii = 0; ii < Win->table->numRows(); ii++) 
     {	  
	  Win->table->verticalHeader()->setLabel(ii, " ");
	  for(j = 0; j < Win->table->numCols(); j++) 
	  {		  
	       Win->table->clearCell(ii, j);
	  }
     }
     for(ii = 0; ii < Win->table->numCols(); ii++) //4
     {
	  Win->table->horizontalHeader()->setLabel(ii,fabricPorts[ii]);
     }
     populateFabricPorts(Win);	  	  
     Win->resizeWin(1);
}
void SvFabric::populateFabricPorts(SvTableWindow *Win)
{
     if(local_num >=svDevices->count()) return;
     U32 i, src, adj, adjnum; 
     int checkrow, sg2010Count = 0, sg1010Count = 0, row = -1, col = 0;
     QString * strNode = new QString[svDevices->count()];
     QString str;
     Win->svDeviceNum = 0;

     for(i = 0; i < svDevices->count(); i++)
     {	  
	  if(svDevices->at(i)->getDeviceName() == "SG2010")
	  {
	       if(svDevices->at(i)->getSvDeviceNum() == local_num)
		    Win->svDeviceNum = sg2010Count; 
	       
	       strNode[i] = QString("  a%1").arg(sg2010Count++);
	       }
	  else
	       strNode[i] = QString("  b%1").arg(sg1010Count++);
     }
     Win->range[0] = sg2010Count;
     Win->range[1] = sg1010Count;

     for(adj = 0; adj < svDevices->at(local_num)->portFids->count(); adj++) 
     {		   
	  if(svDevices->at(local_num)->getAdjFID(adj) != (U32)(-1))
	  {
		    col = 0;
		    row++;
	       Win->table->verticalHeader()->setLabel(row, " ");
	       Win->table->setText(row, col++, QString("  a%1").arg(Win->svDeviceNum));
	       Win->table->setText(row, col++, str.sprintf(" %-d        ", adj));

	       adjnum = findSvDeviceNum(svDevices->at(local_num)->getAdjFID(adj));
	       for(src = 0; src < svDevices->at(adjnum)->portFids->count(); src++) 
	       {		   
		    if(svDevices->at(adjnum)->getAdjFID(src) != (U32)(-1))
		    {
			 if(svDevices->at(adjnum)->getAdjFID(src) == svDevices->at(local_num)->getFID())
			 {
			      Win->table->setText(row, col++, strNode[adjnum]);
			      Win->table->setText(row, col, str.sprintf(" %d        ", src));
			 }			      
		    }
	       }		    
	  }    
     }
     for(i = 0; i < svDevices->count(); i++)
     {	  
	  if(svDevices->at(i)->getFID() == svDevices->at(local_num)->getFID())
	       continue;
	  for(adj = 0; adj < svDevices->at(i)->portFids->count(); adj++) 
	  {		   
	       if(svDevices->at(i)->getAdjFID(adj) != (U32)(-1))
	       {
		    for(checkrow = 0; checkrow < Win->table->numRows(); checkrow++)
		    {
			 if( Win->table->text(checkrow, 2) == strNode[i] &&
			     Win->table->text(checkrow, 3).stripWhiteSpace() == QString("%1").arg(adj) )
			      break;
		    }
		    if(checkrow < Win->table->numRows()) continue;
		    col = 0;
		    row++;
		    
		    if(Win->table->numRows() <= row)
		    {
			 Win->table->setNumRows( row + 1);
			 Win->table->verticalHeader()->setLabel(row, " ");
		    }
		    Win->table->setText(row, col++, strNode[i]);
		    Win->table->setText(row, col++, str.sprintf(" %-d        ", adj));
		    adjnum = findSvDeviceNum(svDevices->at(i)->getAdjFID(adj));
		    for(src = 0; src < svDevices->at(adjnum)->portFids->count(); src++) 
		    {	
			 if(svDevices->at(adjnum)->getAdjFID(src) != (U32)(-1))
			 {
			      if(svDevices->at(adjnum)->getAdjFID(src) == svDevices->at(i)->getFID())
			      {
				   Win->table->setText(row, col++, strNode[adjnum]);
				   Win->table->setText(row, col, str.sprintf(" %d        ", src));
			      }			      
			 }
		    }		    
	       }	       
	  }
     }
     delete[] strNode;
     
     for(col = 0; col < Win->table->numCols(); col++) //4
     {
	  Win->table->adjustColumn(col + 1);
     }
     Win->table->setCurrentCell(-1, -1);
}
//---------------------------------------------------------------------------populateNode8B10Breg
int SvFabric::populateNode8B10Breg(sg_reg_val_ioctl_t * reg, SvTableWindow* mdiWin, int nodeNum, int countRow )
{
     if(sg_isAgentOpen && (!mdiWin))
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
	  return 0;
     }
     if( mdiWin->firstTable == false )	
     {
	  QString x;
	  mdiWin->table->verticalHeader()->setLabel(countRow,x.sprintf("# %2d",nodeNum+1) );
	  mdiWin->table->setText( countRow, 0,  " " + svDevices->at(nodeNum)->showFID() );
	  if(svDevices->at(nodeNum)->spc_header.elp_offset == 0xffffffff) 
	  {
	        mdiWin->table->setText( countRow, 1, " read" );
		mdiWin->table->setText( countRow, 2, "failure" );
	  }
     }
     if(svDevices->at(nodeNum)->spc_header.elp_offset != 0xffffffff) 
     {
     U32  max, ii, offset = 0, ent_size = 0, value = 0, per_reg_size = sizeof(U32);
     QString x;
     bool ok;

     value = 0; 
     max = svDevices->at(nodeNum)->getCurrentPortMAX();
     offset = svDevices->at(nodeNum)->elp_lst.offset + 0x8;
     ent_size = svDevices->at(nodeNum)->elp_lst.ent_size;

     reg->fid = svDevices->at(nodeNum)->getFID();    

     if(read_OneReg(reg, offset, &value, per_reg_size))
     {	
	  if(allNodesCreditTimer->isActive())	
	  {
	       allNodesCreditTimer->stop();
	       allNodesCreditTimer->disconnect( this );
	  }		      	      
	  return 0;
     }
     for(ii = 1; ii <= max; ii++) 
     {	   
	  value = 0;
	  read_OneReg(reg, offset, &value, per_reg_size);

	  value = (value&0xFFFF0000)>>16;
	  if( mdiWin->firstTable == false )	
	  {	       	      
	       TableItem * item = new TableItem(mdiWin->table,QTableItem::Never, x.sprintf( "%u ",value));
	       if(value == 0)
		    item->g.setColor( QColorGroup::Base, white);
	       else if(value  < 100 )
		    item->g.setColor( QColorGroup::Base, lightGray);
	       else
		    item->g.setColor( QColorGroup::Base, cyan );

	       mdiWin->table->setItem( countRow, ii, item ); 	       
	  }
	  else
	  {
	       if( value )       //lightGray, red, green, blue, cyan, magenta
	       { 
		    U32 range, prev_value = mdiWin->table->text( countRow, ii).toUInt(&ok);

		    if(value >= prev_value )  
			 range = value - prev_value;
		    else
			 range = value + (0xffff - prev_value);

		    if( range )
		    {
			 if( range > mdiWin->range[0] )
			 {
			      if( range > mdiWin->range[1] )
			      {
				   if( range > mdiWin->range[2] )
				   {
					if(((TableItem * )(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != red)
					     ((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, red);
				   }
				   else if(((TableItem * )(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != magenta)
					((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, magenta);
			      }			      
			      else	if(((TableItem * )(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != yellow)
				   ((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, yellow);
			 }
			 else if(((TableItem * )(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != green)
			      ((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, green);
			 mdiWin->table->setText( countRow, ii, x.sprintf( "%u ",value ));	   	
		    }
		    else	
		    {
			 if( value < 100 )	
			 {	    		   
			      if(((TableItem *)(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != lightGray)
			      {		   
				   ((TableItem *)(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, lightGray);
				   mdiWin->table->setText( countRow, ii, x.sprintf( "%u ",value ));
			      }
			 }
			 else 
			 {
			      if(((TableItem *)(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != cyan)	
			      {	   
				   ((TableItem *)(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, cyan);
				   mdiWin->table->setText( countRow, ii, x.sprintf( "%u ",value ));
			      }		 
			 }  		    
		    }
	       }
	       else
	       {	   
		    if(((TableItem *)(mdiWin->table->item( countRow, ii)))->g.color( QColorGroup::Base) != white)	
		    {
			 ((TableItem * )(mdiWin->table->item( countRow, ii)))->g.setColor( QColorGroup::Base, white);
			 mdiWin->table->setText( countRow, ii, x.sprintf( "%u ",value ) );
		    }
	       }
	  }	      	
	  offset = offset + ent_size; //0x40;
     }
     }
     return countRow+1;
}
//----------------------------------------------------------------showClicked
//////////////////////////////////////////////////////////////////////
//--------------------------------------------------------------active_Window()
void SvFabric::active_Window()
{     
     if( !display ) return;
      
     if( display->isMinimized() )
     {
	  display->show();  //MDI Window to show conn, ports, reg
	  display->showNormal();	  	    
     }
     else
     {            
	  if( !display->isActiveWindow() || !display->isVisible() || display->isHidden() )
	  {	  
	       display->setActiveWindow(); 	 
	       display->raise();
	       display->show();
	       return;
	  }
	  display->hide();
	  display->showMinimized();
	  display->showNormal();
     }     
}
//-------------------------------------------------------------isewnull
void SvFabric::isDisplayNull()// (the MDI Window)
{     
     display_destroyed = true;
     showCreditCounters = false;
    
     updateCreditTimer->disconnect( this );
     updateCreditTimer->stop();
     windows->hide();
     mdiWin  = 0;
     display = 0;
}
//////////////////////////////////////////////////////////////////////
void SvFabric::stopTimers()
{         
     allNodesCreditTimer->disconnect( this );
     allNodesCreditTimer->stop();
     updateCreditTimer->disconnect( this );
     updateCreditTimer->stop();
}
bool SvFabric::stopTimersForCredits()
{
     stopTimers();
     if(Win->isUpdatingTable)	
     {
	  QTimer::singleShot( 50, this, SLOT(showCredits()) ); 
	  return true;
     }
     else
	  Win->setCaption( Win->caption() + " - " + QTime::currentTime().toString() + " stopped time." );
     return false;
}
bool SvFabric::stopTimersForClickedCredits()
{
     stopTimers();
     if(Win->isUpdatingTable)	
     {
	  QTimer::singleShot( 50, this, SLOT(showClickedCredits()) ); 
	  return true;
     }
     else
	  Win->setCaption( Win->caption() + " - " + QTime::currentTime().toString() + " stopped time." );
     return false;
}
bool SvFabric::stopTimersFor8B10B()
{
     stopTimers();
     if(Win->isUpdatingTable)	
     {
	  QTimer::singleShot( 50, this, SLOT(show8B10B()) ); 
	  return true;
     }
     else
	  Win->setCaption( Win->caption() + " - " + QTime::currentTime().toString() + " stopped time." );
     return false;
}
bool SvFabric::stopTimersForFrames()
{
     stopTimers();
     if(Win->isUpdatingTable)	
     {
	  QTimer::singleShot( 50, this, SLOT(showFrames()) ); 
	  return true;
     }
     else
	  Win->setCaption( Win->caption() + " - " + QTime::currentTime().toString() + " stopped time." );
     return false;
}
bool SvFabric::stopTimersForAnyReg()
{
     stopTimers();
     if(Win->isUpdatingTable)	
     {
	  QTimer::singleShot( 50, this, SLOT(showAnyReg()) ); 
	  return true;
     }
     else
	  Win->setCaption( Win->caption() + " - " + QTime::currentTime().toString() + " stopped time." );
     return false;
}
//---------------------------------------------------------showCredits
void SvFabric::showCredits()
{
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
          return;
     }          	
     if(!getDevCount()) return;
     if(Win) 
	  if(stopTimersForCredits() == true) 
	       return;
     Win = new SvTableWindow( 0, 0, WDestructiveClose );
     Win->setCaption( "Show Credit Counters (decimal)                " 
		      "   Write credit           -           Request credits");
     Win->name = "ShowCredit";
     Win->table->setNumRows( 3*bridgeCount + (svDevices->count() - bridgeCount)*7 + 1 );

     showCreditsTable(&SvFabric::populateNodesCredits, Win, allNodesCreditTimer);
     if(Win)
     {	          
	  Win->firstTable = true;
	  Win->resizeWin(0);
     }
}
//---------------------------------------------------------showCredits
void SvFabric::showCreditsTable(void (SvFabric::*func_p)(), SvTableWindow *Win, QTimer *allNodesTimer)
{
     int ii, j;

     QString creditName[numCols] =  //30
     { "wr: asy", "iso", "hpa", "mlt", "adr", "hpi", "prv",  	  
       "tn0", "1 ", "2 ", "3 ", "4 ", "5 ", "6 ", "7 ", 
       "rq: asy", "iso", "hpa", "mlt", "adr", "hpi", "prv",  	  
       "tn0", "1 ", "2 ", "3 ", "4 ", "5 ", "6 ", "7 "};
 
     if(sg_isAgentOpen && client)
	  connect( Win, SIGNAL( destroyed() ), client, SLOT( m_flush() ) );
     Win->table->verticalHeader()->setOrientation(QHeader::Vertical);
     Win->table->horizontalHeader()->setOrientation(QHeader::Horizontal);
     for(ii = 0; ii < Win->table->numRows(); ii++) 
     {	  
	  Win->table->verticalHeader()->setLabel(ii, " ");
	  for(j = 0; j < Win->table->numCols(); j++) 
	  {		  
	       Win->table->clearCell(ii, j);
	  }
     }
     for(ii = 0; ii < Win->table->numCols(); ii++) 
     {
	  Win->table->horizontalHeader()->setLabel(ii,creditName[ii]);
     }
     Win->firstTable = false;

     if(func_p == &SvFabric::populateNodesCredits)
	  connect(allNodesTimer, SIGNAL(timeout()), this,SLOT(populateNodesCredits()));
     else
	  connect(allNodesTimer, SIGNAL(timeout()), this,SLOT(populateCredits()));
     
     (this->*func_p)();
}
//---------------------------------------------------------showClickedCredits
void SvFabric::showClickedCredits()
{
     if(!getDevCount() || (terminus >= svDevices->count())) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          	
     if(svDevices->at(terminus)->spc_header.elp_offset == 0xffffffff) 
     {
	  QMessageBox::warning( this, "Register Info",
				"Read Failure"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
	  return;
     }
     if(Win) 
	  if(stopTimersForClickedCredits() == true) 
	       return;
     Win = new SvTableWindow( 0, 0, WDestructiveClose );

     Win->setCaption(svDevices->at(terminus)->showFID() + " " + svDevices->at(terminus)->getDeviceName() + 
		     " Credit Counters (decimal) " 
		     + " Write credits - Request credits" );
     Win->name = "ShowCredit";
     if(svDevices->at(terminus)->getName() == "SvSG1010")
	   Win->table->setNumRows( SG_SvSG1010_CURRENT_PORT_MAX );
     else
	  Win->table->setNumRows( svDevices->at(terminus)->getMAX()); 
     Win->svDeviceNum = terminus;
     showCreditsTable(&SvFabric::populateClickedCredits, Win, updateCreditTimer);
     if(Win)
     {	       
	  Win->firstTable = true;
	  Win->resizeWin(0);
     }
}
//------------------------------------------populateNodesCredits
void SvFabric::populateNodesCredits()
{  
     if(sg_isAgentOpen && client)
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }
     if(!Win){ stopTimers(); return; } 

     Win->isUpdatingTable = true;
     int countRow = 1;
     U32 ii;  
     sg_reg_val_ioctl_t * reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
     reg->version = m_fabric_version;
     
     for(ii = 0; ii < svDevices->count(); ii++)
     {
	  if(sg_isAgentOpen && (!Win))
	  {
	       if(client->m_flush()== SG_ERROR)
		    qWarning("can't flush");
	       delete reg;
	       reg = 0;	     
	       Win->isUpdatingTable = false;
	       return;
	  }
	  countRow = populateNodeCredits(reg,  Win, ii, countRow);
	  if(countRow == 0)
	       break;
     }
     delete reg;
     reg = 0;
     if(Win)
     {
	  Win->isUpdatingTable = false;
	  if(countRow)
	       allNodesCreditTimer->start( 1000, true);
	  else
	       stopTimersForCredits();
     }
}  
//-----------------------------------------------------------populateCredits
void SvFabric::populateClickedCredits()
{
     if(sg_isAgentOpen && client)
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }
     if(!Win){ stopTimers(); return; } 

     Win->isUpdatingTable = true;
     int countRow = 1;
     sg_reg_val_ioctl_t * reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 
     reg->version = m_fabric_version;

     if(sg_isAgentOpen && (!Win))
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
	  delete reg;
	  reg = 0;	
	  Win->isUpdatingTable = false;
	  return;
     }                                         //terminus
     countRow = populateNodeCredits(reg,  Win, Win->svDeviceNum);

     delete reg;
     reg = 0;
     if(Win)
     {
	  Win->isUpdatingTable = false;
	  if(countRow)
	       updateCreditTimer->start( 1000, true);
	  else
	       stopTimersForClickedCredits();
     }
}
void SvFabric::updateCell(SvTableWindow* mdiWin, U32 ii, int &j, int value)
{
     bool ok;
     QString x;
    
     if(value)
     {	       
	  if(mdiWin->table->text(ii, j).toInt(&ok) != value)
	  {
	       ((TableItem * )(mdiWin->table->item( ii, j)))->g.setColor( QColorGroup::Base, yellow);
	       mdiWin->table->setText( ii, j,  x.sprintf( "%02d ",value )); 
	  }
     }	
     else
     {
	  if(mdiWin->table->text(ii, j) != x.sprintf( "%01d ",0 ))
	  {
	       ((TableItem * )(mdiWin->table->item( ii, j)))->g.setColor( QColorGroup::Base, white);
	       mdiWin->table->setText( ii, j,  x.sprintf( "%01d ",value )); 
	  }
     }  
     j++;
}
//-----------------------------------------------------------populateCredits
int SvFabric::populateNodeCredits(sg_reg_val_ioctl_t * reg, SvTableWindow* mdiWin, int nodeNum, int countRow )
{
     if(sg_isAgentOpen && (!mdiWin))
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
	  return 0;
     }
     if( mdiWin->firstTable == false )	
     {	       	
	  if(countRow)
	  {
	       QString x;
	       mdiWin->table->verticalHeader()->setLabel(countRow-1,x.sprintf( "# %2d", nodeNum + 1 ));
	       mdiWin->table->setText(countRow-1, 15, svDevices->at(nodeNum)->showFID() ); 
	       if(svDevices->at(nodeNum)->spc_header.elp_offset == 0xffffffff) 
	       {
		    mdiWin->table->setText( countRow-1, 0, "read" );
		    TableItem * item = 
			 new TableItem(mdiWin->table, QTableItem::Never, "fail", true);
		    mdiWin->table->setItem( countRow-1, 1, item );
		    item = 
			 new TableItem(mdiWin->table, QTableItem::Never, "ure");
		    mdiWin->table->setItem( countRow-1, 2, item );
	       }
	  }
     }
     if(svDevices->at(nodeNum)->spc_header.elp_offset != 0xffffffff) 
     {
     int  j;
     U32  max, ii, offset = 0, ent_size = 0, value = 0, per_reg_size = sizeof(U32);
     QString x;
     max = svDevices->at(nodeNum)->getCurrentPortMAX();
     offset = svDevices->at(nodeNum)->elp_lst.offset; //0x200 0x4f80 
     ent_size = svDevices->at(nodeNum)->elp_lst.ent_size;

     reg->fid = svDevices->at(nodeNum)->getFID();
//-------------------------------------------------------------
     if( mdiWin->firstTable == false )	
     {	       	
	  TableItem * item;
	  for(ii = countRow; ii < max+countRow; ii++) 
	  {	   
	       j=0;
	       value = 0;
	       mdiWin->table->verticalHeader()->setLabel(ii,x.sprintf( "lnk%d", ii-countRow ));

	       if(read_OneReg(reg, offset, &value, per_reg_size))
	       {
		    if(allNodesCreditTimer->isActive())	
		    {
			 allNodesCreditTimer->disconnect( this );
			 allNodesCreditTimer->stop();			
		    }
		      
		    if(updateCreditTimer->isActive())	
		    {
			 updateCreditTimer->disconnect( this );  	
			 updateCreditTimer->stop();
		    }  
		    return 0;
	       }
	       value = 0;
	       read_OneReg(reg, offset+0x18, &value, per_reg_size);

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    value&0xFF != 0 ? x.sprintf( "%02d ",value&0xFF) : x.sprintf( "%01d ",value&0xFF) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); //async

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF00)>>8  != 0 ? x.sprintf( "%02d ",(value&0xFF00)>>8 ) : x.sprintf( "%01d ",(value&0xFF00)>>8) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF0000)>>16  != 0 ? x.sprintf( "%02d ",(value&0xFF0000)>>16 ) : x.sprintf( "%01d ",(value&0xFF0000)>>16));	   
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); //hp-a

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF000000)>>24  != 0 ? x.sprintf( "%02d ",(value&0xFF000000)>>24 ) : x.sprintf("%01d ",(value&0xFF000000)>>24));
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 
	     
	       value = 0;
	       read_OneReg(reg, offset+0x1C, &value, per_reg_size);

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF) != 0 ? x.sprintf( "%02d ",(value&0xFF) ) : x.sprintf( "%01d ",(value&0xFF)) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); //addr

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF00)>>8  != 0 ? x.sprintf( "%02d ",(value&0xFF00)>>8 ) : x.sprintf( "%01d ",(value&0xFF00)>>8) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF0000)>>16  != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF0000)>>16 ) : x.sprintf( "%01d ",(value&0xFF0000)>>16) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 
	   	
	       value = 0;
	       read_OneReg(reg, offset+0x20, &value, per_reg_size);

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF)  != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF) ) : x.sprintf( "%01d ",(value&0xFF)) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF00)>>8 != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF00)>>8 ) : x.sprintf( "%01d ",(value&0xFF00)>>8) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF0000)>>16 != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF0000)>>16 ) : x.sprintf( "%01d ",(value&0xFF0000)>>16) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF000000)>>24 != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF000000)>>24 ) : x.sprintf( "%01d ",(value&0xFF000000)>>24));
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       value = 0;
	       read_OneReg(reg, offset+0x24, &value, per_reg_size);

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF) != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF) ) : x.sprintf( "%01d ",(value&0xFF)) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 
	       	 	 	 	 
	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF00)>>8 != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF00)>>8 ) : x.sprintf( "%01d ",(value&0xFF00)>>8) ); 
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF0000)>>16 != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF0000)>>16 ) : x.sprintf( "%01d ",(value&0xFF0000)>>16) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF000000)>>24 != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF000000)>>24 ) : x.sprintf( "%01d ",(value&0xFF000000)>>24));
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       value = 0;
	       read_OneReg(reg, offset+0x28, &value, per_reg_size);

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF)  != 0 ? x.sprintf( "%02d ",(value&0xF) ) : x.sprintf( "%01d ",(value&0xF)) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); //async

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF0)>>4 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF0)>>4 ) : x.sprintf( "%01d ",(value&0xF0)>>4) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF00)>>8  != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF00)>>8 ) : x.sprintf( "%01d ",(value&0xFF00)>>8) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); //hp-a

	       mdiWin->table->setText( ii, j++, " na");

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF0000)>>16 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF0000)>>16 ) : x.sprintf( "%01d ",(value&0xF0000)>>16) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); //addr

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF00000)>>20 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF00000)>>20 ) : x.sprintf( "%01d ",(value&0xF00000)>>20) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xFF000000)>>24 != 0 ? x.sprintf
				    ( "%02d ",(value&0xFF000000)>>24 ) : x.sprintf
				    ( "%01d ",(value&0xFF000000)>>24) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       value = 0;
	       read_OneReg(reg, offset+0x2C, &value, per_reg_size);

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF)  != 0 ? x.sprintf( "%02d ",(value&0xF) ) : x.sprintf( "%01d ",(value&0xF)) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF0)>>4 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF0)>>4 ) : x.sprintf( "%01d ",(value&0xF0)>>4) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF00)>>8 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF00)>>8 ) : x.sprintf( "%01d ",(value&0xF00)>>8) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF000)>>12 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF000)>>12 ) : x.sprintf( "%01d ",(value&0xF000)>>12) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF0000)>>16 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF0000)>>16 ) : x.sprintf( "%01d ",(value&0xF0000)>>16) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF00000)>>20 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF00000)>>20 ) : x.sprintf( "%01d ",(value&0xF00000)>>20) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, 
				    (value&0xF000000)>>24 != 0 ? x.sprintf
				    ( "%02d ",(value&0xF000000)>>24 ) : x.sprintf
				    ( "%01d ",(value&0xF000000)>>24) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item ); 

	       item = new TableItem(mdiWin->table,QTableItem::Never, (int)((value&0xF0000000)>>28) != 0 ? x.sprintf( 
		    "%02d ",(int)((value&0xF0000000)>>28 )) : x.sprintf( "%01d ",(int)((value&0xF0000000)>>28)) );
	       item->g.setColor( QColorGroup::Base, white);		    	      
	       mdiWin->table->setItem( ii, j++, item );
	      
	       offset = offset + ent_size; //0x40
	  }	  
	  return ii+1;
     }
//----------------------------------------------------------------
     for(ii = countRow; ii < max+countRow; ii++) 
     {	   
	  j=0;
	  value = 0;

	  if(read_OneReg(reg, offset, &value, per_reg_size))
	  {
	       if(allNodesCreditTimer->isActive())	
	       {
		    allNodesCreditTimer->stop();
		    allNodesCreditTimer->disconnect( this );
	       }
		      
	       if(updateCreditTimer->isActive())	
	       {
		    updateCreditTimer->stop();
		    updateCreditTimer->disconnect( this );  
	       }  
	       return 0;
	  }
	  value = 0;
	  read_OneReg(reg, offset+0x18, &value, per_reg_size);

	  updateCell(mdiWin, ii, j, value&0xFF);//async
	  updateCell(mdiWin, ii, j, (value&0xFF00)>>8);
	  updateCell(mdiWin, ii, j, (value&0xFF0000)>>16 );//hp-a
	  updateCell(mdiWin, ii, j, (value&0xFF000000)>>24 );
	  value = 0;
	  read_OneReg(reg, offset+0x1C, &value, per_reg_size);

	  updateCell(mdiWin, ii, j, value&0xFF);//addr
	  updateCell(mdiWin, ii, j, (value&0xFF00)>>8);
	  updateCell(mdiWin, ii, j, (value&0xFF0000)>>16);

	  value = 0;
	  read_OneReg(reg, offset+0x20, &value, per_reg_size);

	  updateCell(mdiWin, ii, j, value&0xFF);
	  updateCell(mdiWin, ii, j, (value&0xFF00)>>8);
	  updateCell(mdiWin, ii, j, (value&0xFF0000)>>16);
	  updateCell(mdiWin, ii, j, (value&0xFF000000)>>24);	  
	  value = 0;
	  read_OneReg(reg, offset+0x24, &value, per_reg_size);

	  updateCell(mdiWin, ii, j, value&0xFF);
	  updateCell(mdiWin, ii, j, (value&0xFF00)>>8);
	  updateCell(mdiWin, ii, j, (value&0xFF0000)>>16);
	  updateCell(mdiWin, ii, j, (value&0xFF000000)>>24);

	  value = 0;
	  read_OneReg(reg, offset+0x28, &value, per_reg_size);

	  updateCell(mdiWin, ii, j, value&0xF);//async
	  updateCell(mdiWin, ii, j, (value&0xF0)>>4);
	  updateCell(mdiWin, ii, j, (value&0xFF00)>>8);//hp-a

	  j++;    //  mdiWin->table->setText( ii, j-1, " na");
	 
	  updateCell(mdiWin, ii, j, (value&0xF0000)>>16);//addr
	  updateCell(mdiWin, ii, j, (value&0xF00000)>>20);
	  updateCell(mdiWin, ii, j, (value&0xFF000000)>>24);

	  value = 0;
	  read_OneReg(reg, offset+0x2C, &value, per_reg_size);

	  updateCell(mdiWin, ii, j, value&0xF);
	  updateCell(mdiWin, ii, j, (value&0xF0)>>4);
	  updateCell(mdiWin, ii, j, (value&0xF00)>>8);
	  updateCell(mdiWin, ii, j, (value&0xF000)>>12);
	  updateCell(mdiWin, ii, j, (value&0xF0000)>>16);
	  updateCell(mdiWin, ii, j, (value&0xF00000)>>20);
	  updateCell(mdiWin, ii, j, (value&0xF000000)>>24);
	  updateCell(mdiWin, ii, j, (int)((value&0xF0000000)>>28));

	  offset = offset + ent_size; //0x40
     }
     countRow = ii;
     }
     if(sg_isAgentOpen && client)
     {
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }	  	
     return countRow+1;
}
//----------------------------------------------------------------zoomGen
//////////////////////////////////////////////////////////////////////////////////////////
void SvFabric::zoomGen(double z) 
{ 
     if(!getDevCount()) return;

     zoom = z;
     if(163 < (int)(SvDevice::D*zoom) || (int)(SvDevice::D*zoom) < 22)
	  return;
     SvDevice::D = (int)(SvDevice::D*zoom); 
     STEP = (int)(scaleSize*SvDevice::D);
    
     for(U32 ii = 0; ii < svDevices->count(); ii++) 
     {
	  QPoint temp = svDevices->at(ii)->rect.topLeft()*zoom; 
	  svDevices->at(ii)->set_Geomety( &(temp) );
     }   
     centerX = 0;
     if(SvDevice::D < 60)
	  SvDevice::FONT = 7;
     else
	  SvDevice::FONT = 8;
     centerTheFabric();
}
//----------------------------------------------------------------writeHead
/////////////////////////////////////////////////////////////////////////////////////
void SvFabric::writeHead(QString flename, int w) // write 2 Head lines to the file
{   
     QFile f(flename);
     if ( !f.open( IO_WriteOnly | IO_Translate) ) {
	  return;
     }
     QTextStream s( &f );

     writeHeadGen(w, s);

     f.close();
}
//----------------------------------------------------------------writeRegHead
void SvFabric::writeRegHead(QString flename, int w) // write 2 Head lines to the file
{   
     QFile f(flename);
     if ( !f.open( IO_WriteOnly | IO_Translate) ) {
	  return;
     }
     QTextStream s( &f );

     writeRegHeadGen( s, w );

     f.close();
}
//----------------------------------------------------------------writeRegHead
void SvFabric::writeConnHead(QString flename, QString * connName, int w)
{    // write 2 Head lines to the file
     QFile f(flename);
     if ( !f.open( IO_WriteOnly | IO_Translate) ) {
	  return;
     }
     QTextStream s( &f );

     U32 i;     
    
     s << setw(3) <<" #";
       
     for(i = 0; i <  SG_MAX_CONN_FIELD - 1; i++)
     {
	  s << "  " << connName[i+1] ; 
     }	
     s << endl;

     s << "---" ; 
     
     for(i = 0; i < SG_MAX_CONN_FIELD - 1; i++)
     {
	  s << "  " ;
	  for(int ii = 0; ii < w - 2; ii++)
	  {
	       s << "-" ; 
	  }	
     }	
     s << endl;

     f.close();
}
//-----------------------------------------------writeLayuotHead
void SvFabric::writeAliasNamesHead(QString flename, int w)
{    // write 2 Head lines to the file
     QFile f(flename);
     if ( !f.open( IO_WriteOnly | IO_Translate ) ) {
	  return;
     }
     QTextStream s( &f );

     s << setw(3) << "#"
       << setw(w) << "devID"  
       << setw(w) << "gh_state"
       << setw(w) << "version"     
       << setw(w) << "fid"         
       << setw(w + 2) << "alias"; 

     s << endl;

     s << "---" ; 
     
     for(int i = 0; i < 5; i++)
     {
	  s << "  " ;
	  for(int ii = 0; ii < w - 2; ii++)
	  {
	       s << "-" ; 
	  }	
     }	
     s << "--" << endl;

     f.close();
}

//-----------------------------------------------writeLayuotHead
void SvFabric::writeLayuotHead(QString flename, int w)
{    // write 2 Head lines to the file
     QFile f(flename);
     if ( !f.open( IO_WriteOnly | IO_Translate ) ) {
	  return;
     }
     QTextStream s( &f );

     s << setw(3) << "#"
       << setw(w) << "fid_type"  
       << setw(w) << "gh_state"
       << setw(w) << "version"     
       << setw(w) << "fid"    
       << setw(w + 2) << "alias"      
       << setw(w) << "topL.x()" 
       << setw(w) << "topL.y()"
       << setw(w) << "rotate" 
       << setw(w) << "stepsize";

     s << endl;

     s << "---" ; 
     
     for(int i = 0; i < 9; i++)
     {
	  s << "  " ;
	  for(int ii = 0; ii < w - 2; ii++)
	  {
	       s << "-" ; 
	  }	
	  if(i == 4) //"alias" 
	     s << "--" ; 
     }	
     s << endl;

     f.close();
}
//----------------------------------------------------------------writeRegHeadGen
void SvFabric::writeRegHeadGen( QTextStream &s, int w)
{ // write 2 Head lines to the file
     U32 i;     
    
     s << setw(3) << "#";
       
     for(i = 0; i <  MAX_REG; i++)
     {
	  s << setw(w-2) << "reg_" << setw(2) << i ; 
     }	
     s << endl;

     s << "---" ; 
     
     for(i = 0; i < MAX_REG; i++)
     {
	  s << "  " ;
	  for(int ii = 0; ii < w - 2; ii++)
	  {
	       s << "-" ; 
	  }	
     }	
     s << endl;
}
//----------------------------------------------------------------writeHeadGen
void SvFabric::writeHeadGen(int w, QTextStream &s)
{ // write 2 Head lines to the file 
     U32 i;     
    
     s << setw(3) << "#"
       << setw(8) << "devID"  
       << setw(w) << "fid"         
       << setw(w) << "parntFid" ;

     for(i = 0; i < SG_SvSG1010_CURRENT_PORT_MAX; i++)
     {
	  s << setw(w-1) << "  Port " << setw(1) << i ; 
     }	
     s  << setw(6) << "ste"
	<< setw(5) << "ver" 
	<< setw(w) << "turnPath" 
	<< endl;

     s << "---  ------"; 
     
     for(i = 0; i < SG_SvSG1010_CURRENT_PORT_MAX + 2; i++)
     {
	  s << "  ";
	  for(int ii = 0; ii < w - 2; ii++)
	  {
	       s << "-"; 
	  }	
     }
	
     s << "  ----  ---  ";
     for(int ii = 0; ii < w - 2; ii++)
     {
	  s << "-"; 
     }	
     s << endl;
}
void SvFabric::blinkCommand()
{
     if(blink) 
     {
	  stop_blink_command();
	  return;
     }
     if(terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          
   blink = new Blink();
   if(!blink || !blink->reg) return;
   blink->reg->version      = 0;
   blink->reg->num_regs     = 1;     
   blink->reg->fid          = svDevices->at(terminus)->getFID();       
   blink->reg->per_reg_size = 1;     
   blink->reg->buf          = &blink->mode_value; 

   blink->dev_id = svDevices->at(terminus)->fid_type;

   if(blink->dev_id == ARUBA_DID)
      blink->reg_offset = ARUBA_CHAN_255_CSR_OFFSET + ALEDCNTRL;   /* 0x4000 + 8 LED Control */
   else  if(blink->dev_id == BAHAMA_DID) 
   {
      blink->reg_offset = BLEDCNTRL; /* 0x0930 LED Control */
      blink->max_link_number = SG_SvSG1010_CURRENT_PORT_MAX; //6
   }
   else if(blink->dev_id == MAUI_DID)
   {
      blink->reg_offset = M_LEDCNTRL;   /*  LED Control M_SFR_BS + 0x2600 = 0x3600 */
      blink->led_num = 2;
   }
    //read LEDx  
   blink->leds_state = 0;
   blink->reg->per_reg_size = 4;     
   blink->reg->buf          = &blink->leds_state; 
   blink->reg->offset       = blink->reg_offset;         
	        	             
   if( m_ioctl_reg_read( blink->reg ) )
   {
      qWarning("blinkCommand: m_ioctl_reg_read IOCTL_FABRIC failed.");       
      delete blink;
      blink = 0;
      QMessageBox::warning( this, "Device Info",
			    "Read Failure"	
			    "\n\n", "Ok", 0, 0, 0, 1 );
      svDevices->at(terminus)->setSelected(false);
      return;
   }
     //read LEDx Control mode 
   blink->mode_value = 0;
   blink->reg->per_reg_size = 1;     
   blink->reg->buf          = &blink->mode_value; 
   blink->reg->offset = blink->reg_offset + 0x3;         
	        	             
   if( m_ioctl_reg_read( blink->reg ) )
   {
      qWarning("blinkCommand: m_ioctl_reg_read IOCTL_FABRIC failed.");       
      delete blink;
      blink = 0;
      QMessageBox::warning( this, "Device Info",
			    "Read Failure"	
			    "\n\n", "Ok", 0, 0, 0, 1 );
      svDevices->at(terminus)->setSelected(false);
      return;
   }
   for(int i = 0; i < blink->max_link_number; i++)
	blink->mode_value = SG_SET_BIT((U8)blink->mode_value, i);
     //set LEDx Control mode to software state
   
   if( m_ioctl_reg_write( blink->reg ) )
   {
	qWarning("blinkCommand: IOCTL_FABRIC_write_one_reg failed.");      
   }      
   blink->link_offset = 3;
   
   blink->mode_value = (blink->mode_value | 0xFF)<<24;
   connect( blink, SIGNAL(timeout()), this,SLOT(blinkTheLid()) );
   blink->start(1, true);
   QMessageBox::warning( this, "Flash Command",
			 "Restore LEDs, FID: " + show_FID(blink->reg->fid) +	
			 "\n\n", "OK", 0, 0, 0, 1 );
   svDevices->at(terminus)->setSelected(false);
   if(blink) 
	stop_blink_command();

     // CSR->changeItem(SV_FLASH_LEDS, "Restore LEDs");
}
void SvFabric::blinkTheLid()
{
     U32 reg_value = 0;

     blink->reg->offset       = 0;         
     blink->reg->per_reg_size = sizeof(U32);     
     blink->reg->buf          = &reg_value; 
     
     if( m_ioctl_reg_read( blink->reg ) || reg_value != 1 )
     {
	  qWarning("blinkTheLid: m_ioctl_reg_read IOCTL_FABRIC failed.");     
	  blink->stop();
	  blink->disconnect( this );
	  delete blink;
	  blink = 0;
	  CSR->changeItem(SV_FLASH_LEDS, "Flash LEDs");
	  QMessageBox::warning( this, "Device Info",
				"Read Failure"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  return;
     }     	
     blink->reg->per_reg_size = 1;     
     blink->reg->offset       = blink->reg_offset;         

     if(blink->led_num == 4)
	  reg_value = 0xf;
     else
	  reg_value = 0x3;
     
     U32 byte_value = blink->mode_value + (reg_value << (blink->led_num*(blink->mask)++)); 
     
     reg_value = byte_value & 0xFF;
          
     if( m_ioctl_reg_write( blink->reg ) )
     {
	  qWarning("blinkTheLid: IOCTL_FABRIC_write_one_reg failed.");     
     }      
     if(blink->dev_id == BAHAMA_DID)
     {
	  reg_value = (byte_value & 0xFF00)>>8;
	  blink->reg->offset = blink->reg_offset + 1;         
	  
	  if( m_ioctl_reg_write( blink->reg ) )
	  {
	       qWarning("blinkTheLid: IOCTL_FABRIC_write_one_reg failed.");      
	  }      
	  reg_value = (byte_value & 0xFF0000)>>16;
	  blink->reg->offset = blink->reg_offset + 2;         
	  
	  if( m_ioctl_reg_write( blink->reg ) )
	  {
	       qWarning("blinkTheLid: IOCTL_FABRIC_write_one_reg failed.");	       
	  }      
     }
     if(blink->mask%blink->max_link_number == 0)
	  blink->mask = 0;
     blink->start(120, true);
} 
void SvFabric::stop_blink_command()
{
   if(!blink) return;
     if(!blink->isActive())
     {
	  QTimer::singleShot( 5, this, SLOT(quit_Blink_Command()) ); 
	  return;	  
     }	  
     blink->stop();
     blink->disconnect( this );

     //set LEDx Control mode to hardware state
     if( blink->leds_state == 0xc0000000)
     {
	blink->mode_value  = 1;
	blink->mode_value = blink->mode_value  << 30;
     }
     else
	blink->mode_value  = 0;
     blink->reg->buf    = &blink->mode_value; 
     blink->reg->offset = blink->reg_offset;
     blink->reg->per_reg_size = 4;     

     if( m_ioctl_reg_write( blink->reg ) )
     {
	  qWarning("stop_blink_command: IOCTL_FABRIC_write_one_reg failed.");	       
     }      
     delete blink;
     blink = 0;
     CSR->changeItem(SV_FLASH_LEDS, "Flash LEDs");
}
void SvFabric::quit_Blink_Command()
{
   if(!blink) return;
     if(!blink->isActive())
     {
	  QTimer::singleShot( 4, this, SLOT(stop_blink_command()) ); 
	  return;	  
     }	  
     blink->stop();
     blink->disconnect( this );

     //set LEDx Control mode to hardware state
     if( blink->leds_state == 0xc0000000)
     {
	blink->mode_value  = 1;
	blink->mode_value = blink->mode_value  << 30;
     }
     else
	blink->mode_value  = 0;
     blink->reg->buf    = &blink->mode_value; 
     blink->reg->offset = blink->reg_offset;
     blink->reg->per_reg_size = 4;     

     if( m_ioctl_reg_write( blink->reg ) )
     {
	  qWarning("quit_Blink_Command: IOCTL_FABRIC_write_one_reg failed.");	       
     }      
     delete blink;
     blink = 0;
     CSR->changeItem(SV_FLASH_LEDS, "Flash LEDs");
}
void SvFabric::showMakePrimConnWin()
{
   showMakeConnWin(SV_SHOW_PRIM_CONN_WIN);
}
//-------------------------------------------------showMakeConnWin()
void SvFabric::showMakeConnWin(int win_type)
{
     if(origin >= svDevices->count() || terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(origin)->setSelected(false);
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          
     if(!getDevCount() || (vfile_fab == "file")) return;
     if( terminus == origin ){
	  QMessageBox::warning( this, "Starview info",
				"Operation requires two nodes selected"	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }
     QString fid_info_str = "Source: " + svDevices->at(origin)->showFID() + 
	  " Destination: " + svDevices->at(terminus)->showFID();

     if(makeConnWin && (makeConnWin->win_conn_type != win_type || 
			makeConnWin->win_conn_type == SV_SHOW_RED_CONN_WIN)) 
     {
	delete makeConnWin;
	makeConnWin = 0;
     }
     if(!makeConnWin) 
     {
	  makeConnWin = new SvMakeConnWindow(fid_info_str, win_type, 0, 0, WDestructiveClose );
	  makeConnWin->name = "MakeConn";
	  makeConnWin->setCaption( "Make Connection" ); 
	  connect(makeConnWin->makeConnWidget->makeConnButton, SIGNAL( clicked() ), 
		  this, SLOT(makeConnCommand()));
	  connect(makeConnWin->makeConnWidget->showTurnPathButton, SIGNAL( clicked() ), 
		  this, SLOT(showTurnPathsCommand()));
	  connect(makeConnWin->makeConnWidget->changeDstFIDButton, SIGNAL( clicked() ), 
		  makeConnWin, SLOT(showDstFidCombo()));
	  connect(makeConnWin->makeConnWidget->turn_path_combo, SIGNAL(activated(int)), 
		  this, SLOT(paintTheFixedConnPath(int)));
	  connect(makeConnWin->makeConnWidget->alt_turn_path_combo, SIGNAL(activated(int)), 
		  this, SLOT(paintTheAltFixedConnPath(int)));
     }
     else
     {
	  if(makeConnWin->makeConnWidget)
	  {
	       makeConnWin->makeConnWidget->fid_info_label->setText(tr(fid_info_str));
	       makeConnWin->makeConnWidget->show_handle_label->setText(tr(""));
	       if(!makeConnWin->makeConnWidget->dstFID_combo->currentText().isEmpty() )
		    makeConnWin->makeConnWidget->dstFID_combo->clearEdit();
	       if(!makeConnWin->makeConnWidget->turn_path_combo->currentText().isEmpty() )
		    makeConnWin->makeConnWidget->turn_path_combo->clearEdit();
	       if(!makeConnWin->makeConnWidget->alt_turn_path_combo->currentText().isEmpty() )
		    makeConnWin->makeConnWidget->alt_turn_path_combo->clearEdit();
	       if(!makeConnWin->makeConnWidget->conn_handle_combo->currentText().isEmpty() )
		    makeConnWin->makeConnWidget->conn_handle_combo->clearEdit();
	  }
     }
     makeConnWin->origin   = origin;
     makeConnWin->terminus = makeConnWin->alt_terminus = terminus;
     makeConnWin->setActiveWindow(); 	 
     makeConnWin->raise();
     makeConnWin->show();
}
void SvMakeConnWindow::showDstFidCombo()
{
     makeConnWidget->changeDstFIDButton->hide();
     makeConnWidget->dstFID_label->show();
     makeConnWidget->dstFID_combo->show();
     makeConnWidget->alt_dst_trans_addr_label->show();      
     makeConnWidget->alt_dst_trans_addr_combo->show();

     if(win_conn_type != SV_SHOW_RED_CONN_WIN)
     {
	int pos = 0;
	pos = makeConnWidget->fid_info_label->text().find("D", pos);
	makeConnWidget->fid_info_label->setText
	   (makeConnWidget->fid_info_label->text().left(pos));
     }
     else
     {
	makeConnWidget->alt_turn_path_combo->clear();
 	makeConnWidget->alt_turn_path_combo->insertItem("", -1);
    }
}
void SvFabric::showTurnPathsCommand()
{
     if(!makeConnWin) return;
     if(vfile_fab != "file")
     {
	if(makeConnWin->terminus != makeConnWin->alt_terminus)
	{
	   if(getShortestPaths(svDevices->at(makeConnWin->origin)->getFID(), 
			    svDevices->at(makeConnWin->alt_terminus)->getFID(), 
			    makeConnWin->alt_path_list, &makeConnWin->path_list_entries)!=SG_SUCCESS)
	   {
	       isPaintRealShortPaths = false;
	       if(!makeConnWin->alt_path_list)
		    QMessageBox::warning( this,  "Alt Path List Status",
					  "Error: unable to allocate path_list\n unsuccessful.",
					  "OK", 0, 0, 0, 1);
	       else
		    QMessageBox::warning( this,  "Alt Path List Status",
					  "Error: get_path_list_ioctl \n unsuccessful.",
					  "OK", 0, 0, 0, 1);	
	       return;
	   }

	}	
	if(path_list)
	{
	   delete path_list;                   
	   path_list = 0;
	   m_path_list_entries = 0;
	   m_turn_path = (U32)(-1);
	}
	if(calcRealShortestPaths(svDevices->at(makeConnWin->origin)->getFID(), 
				 svDevices->at(makeConnWin->terminus)->getFID())==SG_SUCCESS)
	{
	       if(m_path_list_entries)
	       {
		    updateTurnPathsCombo();
		    // isPaintRealShortPaths = true;
		    //	 moved = false;
	       }
	       else
	       {
		    isPaintRealShortPaths = false;
		    QMessageBox::warning( this,  "Path List Status",
					  "Error: Zero paths",
					  "OK", 0, 0, 0, 1);
	       }
	  }
	  else
	  {
	       isPaintRealShortPaths = false;
	       if(!path_list)
		    QMessageBox::warning( this,  "Path List Status",
					  "Error: unable to allocate path_list\n unsuccessful.",
					  "OK", 0, 0, 0, 1);
	       else
		    QMessageBox::warning( this,  "Path List Status",
					  "Error: get_path_list_ioctl \n unsuccessful.",
					  "OK", 0, 0, 0, 1);	
	  }
     }    				
}
void SvFabric::updateTurnPathsCombo()
{
    int entry = 0;
    U32 shortestPath = (U32)(-1);
    if(getShortestPath(svDevices->at(makeConnWin->origin)->getFID(), 
			    svDevices->at(makeConnWin->terminus)->getFID(), &shortestPath)==SG_SUCCESS)
    {
       if(shortestPath == (U32)(-1))
       {
	  isPaintRealShortPaths = false;
	  isPaintRealShortPath = false;

	  QMessageBox::warning( this,  "Path Status",
					  "Error: No path exists",
					  "OK", 0, 0, 0, 1);
	  return;
       }
    }
    else
    {
       isPaintRealShortPaths = false;
       isPaintRealShortPath  = false;

       QMessageBox::warning( this,  "Path Status",
			     "Error: get_path_ioctl \n unsuccessful.",
			     "OK", 0, 0, 0, 1);
       return;	
    }
    makeConnWin->makeConnWidget->turn_path_combo->clear();
    // makeConnWin->makeConnWidget->turn_path_combo->insertItem(show_FID(shortestPath), -1);
    int currentPathEntry = 0;
    for(entry = 0; entry < m_path_list_entries; entry++)
     {
	if(shortestPath == path_list[entry])
	   currentPathEntry = entry;
	  makeConnWin->makeConnWidget->turn_path_combo->insertItem(show_FID(path_list[entry]), -1);
     }
     makeConnWin->makeConnWidget->turn_path_combo->insertItem("", entry);
     makeConnWin->makeConnWidget->turn_path_combo->setCurrentItem(currentPathEntry);
     if(makeConnWin->win_conn_type == SV_SHOW_RED_CONN_WIN)
     {
	makeConnWin->makeConnWidget->alt_turn_path_combo->clear();

	if(makeConnWin->terminus != makeConnWin->alt_terminus && makeConnWin->alt_path_list)
	{
	for(entry = 0; entry < makeConnWin->path_list_entries; entry++)
	{
	    if(shortestPath != makeConnWin->alt_path_list[entry])
	       currentPathEntry = entry;
	    makeConnWin->makeConnWidget->alt_turn_path_combo->insertItem(show_FID(makeConnWin->alt_path_list[entry]), -1);
	}
	makeConnWin->makeConnWidget->alt_turn_path_combo->insertItem("", -1);
 	makeConnWin->makeConnWidget->alt_turn_path_combo->setCurrentItem(currentPathEntry);
	}
	else
	{
	for(entry = 0; entry < m_path_list_entries; entry++)
	{
	    if(shortestPath != path_list[entry])
	       currentPathEntry = entry;
	    makeConnWin->makeConnWidget->alt_turn_path_combo->insertItem(show_FID(path_list[entry]), -1);
	}
	makeConnWin->makeConnWidget->alt_turn_path_combo->insertItem("", -1);
 	makeConnWin->makeConnWidget->alt_turn_path_combo->setCurrentItem(currentPathEntry);
	}
    }
}
void SvFabric::paintTheFixedConnPath(int index)
{
     if(!makeConnWin || index < 0)
     {
	  isPaintRealShortPath = false;
	  return;
     }
     ParseFID pf;
     QString turnPathStr = 
	  makeConnWin->makeConnWidget->turn_path_combo->text(index).stripWhiteSpace();

     if (pf.parse_FID(turnPathStr, &m_turn_path) != MSG_SUCCESS) {
	  SG_PRINT("Error: bad Turn Path %s",(const char *)turnPathStr);
	  isPaintRealShortPath = false;
	  return;
     }
     origin   = makeConnWin->origin;
     terminus = makeConnWin->terminus;

     isPaintRealShortPath = true;
     isPaintRealShortPaths = false;
     repaint();
}
void SvFabric::paintTheAltFixedConnPath(int index)
{
     if(!makeConnWin || index < 0)
     {
	  isPaintRealShortPath = false;
	  return;
     }
     ParseFID pf;
     QString turnPathStr = 
	  makeConnWin->makeConnWidget->turn_path_combo->text(index).stripWhiteSpace();

     if (pf.parse_FID(turnPathStr, &m_turn_path) != MSG_SUCCESS) {
	  SG_PRINT("Error: bad Turn Path %s",(const char *)turnPathStr);
	  isPaintRealShortPath = false;
	  return;
     }
     origin   = makeConnWin->origin;
     terminus = makeConnWin->terminus;

     isPaintRealShortPath = true;
     isPaintRealShortPaths = false;
     repaint();
}

void SvFabric::showMakeRedConnWin()
{
   showMakeConnWin(SV_SHOW_RED_CONN_WIN);
   showTurnPathsCommand();
}
void SvFabric::makeConnCommand()
{
     if( makeConnWin->terminus == makeConnWin->origin ) return;
     if(makeConnWin->origin >= svDevices->count() || 
	makeConnWin->terminus >= svDevices->count()) return;
     if(makeConnWin->isMakingConn) return;
     showConnPath = false;	

     S32 status = SG_ERROR;
     bool ok;
     U32 alt_dst_fid = 0;
     U64 alt_trans_addr = 0;
     sg_make_conn_ioctl_t * co;
     co = new sg_make_conn_ioctl_t;
     if (co == 0) {
	  SG_PRINT("Error: unable to allocate connection opctl\n");
	  makeConnWin->makeConnWidget->show_handle_label->setText
	       (tr("Error: connection unsuccessful,\nunable to allocate connection opctl"));
	  return;
     }
     memset(co, 0, sizeof(sg_make_conn_ioctl_t));

     co->version = 0;
          
     co->path_spec.src.fid = svDevices->at(makeConnWin->origin)->getFID();
     ParseFID pf;

     if(makeConnWin->makeConnWidget->dstFID_combo->isVisible()) 
     {
	if(makeConnWin->win_conn_type == SV_SHOW_ALT_CONN_WIN)
	{
	   if(makeConnWin->makeConnWidget->dstFID_combo->currentText().stripWhiteSpace() != "") {
	      if (pf.parse_FID(makeConnWin->makeConnWidget->dstFID_combo->currentText().stripWhiteSpace(),
			       &co->path_spec.dst.fid) != MSG_SUCCESS) {
		 SG_PRINT("Error: bad FID %s",(const char *)
			  makeConnWin->makeConnWidget->dstFID_combo->currentText());
		 makeConnWin->makeConnWidget->show_handle_label->setText
		    (tr("Error: connection unsuccessful,\n bad FID" + 
			makeConnWin->makeConnWidget->dstFID_combo->currentText()));
		 makeConnWin->isMakingConn = false;
		 delete co;
		 return;
	      }
	      makeConnWin->terminus = getSvDeviceNum(co->path_spec.dst.fid);
	      if(  makeConnWin->terminus >= svDevices->count() ||  
		   makeConnWin->terminus ==  makeConnWin->origin )
	      {	
		 makeConnWin->makeConnWidget->show_handle_label->setText
		    (tr("Error: bad FID l,\n " + 
			makeConnWin->makeConnWidget->dstFID_combo->currentText()));
		 delete co;
		 return;
	      }
	   }
	   else
	   {	
	      makeConnWin->makeConnWidget->show_handle_label->setText
		 (tr("Error: Enter FID,\n"));
	      delete co;
	      return;
	   }
	}
	else if(makeConnWin->win_conn_type == SV_SHOW_RED_CONN_WIN)
	{
		if(makeConnWin->makeConnWidget->dstFID_combo->currentText().stripWhiteSpace() != "") {
	       if (pf.parse_FID(makeConnWin->makeConnWidget->dstFID_combo->currentText().stripWhiteSpace(),
				&alt_dst_fid ) != MSG_SUCCESS) {
		    SG_PRINT("Error: bad FID %s",(const char *)
			     makeConnWin->makeConnWidget->dstFID_combo->currentText());
		    makeConnWin->makeConnWidget->show_handle_label->setText
			 (tr("Error: connection unsuccessful,\n bad FID" + 
			     makeConnWin->makeConnWidget->dstFID_combo->currentText()));
		    makeConnWin->isMakingConn = false;
		    delete co;
		    return;
	       }
	       makeConnWin->alt_terminus = getSvDeviceNum(alt_dst_fid);
	       if( makeConnWin->alt_terminus >= svDevices->count() ||  
		    makeConnWin->alt_terminus == makeConnWin->origin )
	       {	
		    makeConnWin->makeConnWidget->show_handle_label->setText
			 (tr("Error: bad FID l,\n bad FID" + 
			     makeConnWin->makeConnWidget->dstFID_combo->currentText()));
		    makeConnWin->isMakingConn = false;
		    delete co;
		    return;
	       }
	      co->path_spec.dst.fid = svDevices->at(makeConnWin->terminus)->getFID();	       
	  }
	  else
	  {	
	       makeConnWin->makeConnWidget->show_handle_label->setText
		    (tr("Error: Enter FID,\n"));
		    makeConnWin->isMakingConn = false;
	       delete co;
	       return;
	  }
     if(makeConnWin->makeConnWidget->alt_dst_trans_addr_combo->currentText().stripWhiteSpace().length() > 8)
     {
	  QString addr_str = makeConnWin->makeConnWidget->alt_dst_trans_addr_combo->currentText().stripWhiteSpace();
	  alt_trans_addr = 
	       addr_str.left( addr_str.length() - 8 ).toULong(&ok, 16); 
	  alt_trans_addr = alt_trans_addr << 32;
	  alt_trans_addr |= addr_str.right( 8 ).toULong(&ok, 16); 	  
     }
     else
	  alt_trans_addr = 
	       makeConnWin->makeConnWidget->alt_dst_trans_addr_combo->currentText().stripWhiteSpace().toULong(&ok, 16);
     if(!ok)
     {
	makeConnWin->makeConnWidget->show_handle_label->setText
	   (tr("Error: bad st_trans_addr\n "));
	makeConnWin->isMakingConn = false;
	delete co;
	return;
     }
	} //  if(makeConnWin->win_conn_type == SV_SHOW_RED_CONN_WIN)
     }//if(makeConnWin->makeConnWidget->dstFID_combo->isVisible()) 
     else
	  co->path_spec.dst.fid = svDevices->at(makeConnWin->terminus)->getFID();

     makeConnWin->isMakingConn = true;

     if(makeConnWin->makeConnWidget->dst_trans_addr_combo->currentText().stripWhiteSpace().length() > 8)
     {
	  QString addr_str = makeConnWin->makeConnWidget->dst_trans_addr_combo->currentText().stripWhiteSpace();
	  co->path_spec.dst.trans_addr = 
	       addr_str.left( addr_str.length() - 8 ).toULong(&ok, 16); 
	  co->path_spec.dst.trans_addr = co->path_spec.dst.trans_addr << 32;
	  co->path_spec.dst.trans_addr |= addr_str.right( 8 ).toULong(&ok, 16); 	  
     }
     else
	  co->path_spec.dst.trans_addr = 
	       makeConnWin->makeConnWidget->dst_trans_addr_combo->currentText().stripWhiteSpace().toULong(&ok, 16);
     if(!ok)
     {
	makeConnWin->makeConnWidget->show_handle_label->setText
	   (tr("Error: bad st_trans_addr\n "));
	makeConnWin->isMakingConn = false;
	delete co;
	return;
     }
     if(makeConnWin->makeConnWidget->size_combo->currentText().stripWhiteSpace().length() > 8)
     {
	  QString size_str = makeConnWin->makeConnWidget->size_combo->currentText().stripWhiteSpace();
	       co->path_spec.size = 
	       size_str.left( size_str.length() - 8 ).toULong(&ok, 16);
	  co->path_spec.size = co->path_spec.size << 32;
	  co->path_spec.size |= size_str.right( 8 ).toULong(&ok, 16);
     }
     else
	  co->path_spec.size = 
	       makeConnWin->makeConnWidget->size_combo->currentText().stripWhiteSpace().toULong(&ok, 16);
     if(!ok)
     {
	makeConnWin->makeConnWidget->show_handle_label->setText
	   (tr("Error: bad size\n "));
	makeConnWin->isMakingConn = false;
	delete co;
	return;
     }
     co->path_spec.CoS = makeConnWin->makeConnWidget->CoS_combo->currentText().stripWhiteSpace().toUShort(&ok, 16);
     if(!ok)
     {
	makeConnWin->makeConnWidget->show_handle_label->setText
	   (tr("Error: bad CoS\n "));
	makeConnWin->isMakingConn = false;
	delete co;
	return;
     }
     co->path_spec.dst.flags   = 0;
     co->path_spec.dst.channel = 0; 
     if(makeConnWin->makeConnWidget->channel_255_combo->currentText() == "True") {
	  // co->path_spec->dst.flags       |= SG_DST_USE_CHANNEL;
	  co->path_spec.dst.channel = 255; 
	  co->path_spec.CoS         = SG_CONN_CH255_CLASS;
     }  
     else
     {	
#if 0
	  if(co->path_spec.CoS == 3 || co->path_spec.CoS == 4)
	  {
	       SG_PRINT("Error: Wrong CoS");
	       makeConnWin->makeConnWidget->show_handle_label->setText
		    (tr("Error: connection unsuccessful,\n Wrong CoS"));
	       makeConnWin->isMakingConn = false;
	       delete co;
	       return;
	  }
#endif
     }   
     if(makeConnWin->makeConnWidget->turn_path_combo->currentText().stripWhiteSpace() != "") {
	  co->path_spec.flags = SG_FIXED_PATH;
	  if (pf.parse_FID(makeConnWin->makeConnWidget->turn_path_combo->currentText().stripWhiteSpace(),
		       &co->path_spec.u0.turn_path) != MSG_SUCCESS) {
	       SG_PRINT("Error: bad Path %s",(const char *)
			makeConnWin->makeConnWidget->turn_path_combo->currentText());
	       makeConnWin->makeConnWidget->show_handle_label->setText
		    (tr("Error: connection unsuccessful,\n bad Path" + 
			makeConnWin->makeConnWidget->turn_path_combo->currentText()));
	       makeConnWin->isMakingConn = false;
	       delete co;
	       return;
	  }
     }
     if(makeConnWin->win_conn_type != SV_SHOW_RED_CONN_WIN && 
	makeConnWin->makeConnWidget->conn_handle_combo->currentText().stripWhiteSpace() != "") {
	  co->path_spec.flags = SG_ALTERNATE_PATH;
	  if(makeConnWin->makeConnWidget->conn_handle_combo->currentText().length() > 8)
	  {
	       QString handle_str = makeConnWin->makeConnWidget->conn_handle_combo->currentText().stripWhiteSpace();

	       co->path_spec.conn_handle = 
		    handle_str.left( handle_str.length() - 8 ).toULong(&ok, 16); 
	       co->path_spec.conn_handle = (sg_conn_handle_t)(co->path_spec.conn_handle << 32);
	       co->path_spec.conn_handle |= (sg_conn_handle_t)handle_str.right( 8 ).toULong(&ok, 16);
	  }
	  else
	       co->path_spec.conn_handle = 
		    (sg_conn_handle_t)makeConnWin->makeConnWidget->conn_handle_combo->currentText().stripWhiteSpace().toULong(&ok, 16);
	  if(!ok)
	  {
	     makeConnWin->makeConnWidget->show_handle_label->setText
	       (tr("Error: bad conn_handle,\n "));
	     makeConnWin->isMakingConn = false;
	     delete co;
	     return;
	  }
     }
#if 0 
     if( makeConnWin->makeConnWidget->dstShareableCheckBox->isChecked() )
	co->path_spec.dst.flags |= SG_DST_SHAREABLE;
     else
	co->path_spec.dst.flags &= ~SG_DST_SHAREABLE;
     if( makeConnWin->makeConnWidget->dstExclusiveCheckBox->isChecked() )
	co->path_spec.dst.flags |= SG_DST_EXCLUSIVE;
     else
	co->path_spec.dst.flags &= ~SG_DST_EXCLUSIVE;
     if( makeConnWin->makeConnWidget->dstSetParamsCheckBox->isChecked() )
	co->path_spec.dst.flags |= SG_DST_SET_PARAMS;
     else
	co->path_spec.dst.flags &= ~SG_DST_SET_PARAMS;
     if( makeConnWin->makeConnWidget->dstUseChannelCheckBox->isChecked() )
     {
	co->path_spec.dst.flags |= SG_DST_USE_CHANNEL;
	co->path_spec.dst.channel = 
	   makeConnWin->makeConnWidget->dst_channel_combo->currentText().toULong(&ok, 10);
	  if(!ok)
	  {
	     makeConnWin->isMakingConn = false;
	     delete co;
	       return;
	  }
     }
     else
     {
	co->path_spec.dst.flags &= ~SG_DST_USE_CHANNEL;
	co->path_spec.dst.channel = 0;
     }
     if( makeConnWin->makeConnWidget->dstGetChannelCheckBox->isChecked() )
     {
	co->path_spec.dst.flags |= SG_DST_GET_CHANNEL;
	co->path_spec.dst.channel = 
	   makeConnWin->makeConnWidget->dst_channel_combo->currentText().toULong(&ok, 10);
	  if(!ok)
	  {
	     makeConnWin->isMakingConn = false;
	     delete co;
	       return;
	  }
     }
     else
     {
	co->path_spec.dst.flags &= ~SG_DST_GET_CHANNEL;
	co->path_spec.dst.channel = 0;
     }
#endif      
     if( makeConnWin->makeConnWidget->virtFlagCheckBox->isChecked() )
	co->path_spec.flags |= SG_VIRTUAL_CONN_HANDLE;
     else
	co->path_spec.flags &= ~SG_VIRTUAL_CONN_HANDLE;

     if( makeConnWin->win_conn_type == SV_SHOW_RED_CONN_WIN || 
	 makeConnWin->makeConnWidget->primAltCheckBox->isChecked() )
	co->path_spec.flags |= SG_PRIMARY_ALTERNATE_PATH;
     else
	co->path_spec.flags &= ~SG_PRIMARY_ALTERNATE_PATH;

     if( makeConnWin->makeConnWidget->prefetchableCheckBox->isChecked() )
	co->path_spec.src.flags |= SG_SRC_REQUEST_PREFETCHABLE;
     else
	co->path_spec.src.flags &= ~SG_SRC_REQUEST_PREFETCHABLE;

// m_make_ioctl_conn(
     status = m_make_ioctl_conn(co);
     
     if (status != SG_SUCCESS) {
	if(co->path_spec.u0.turn_path == 0xFFFFFFFF)
	{
	  SG_PRINT("Error: connection unsuccessful, connection lost\n");
	  makeConnWin->makeConnWidget->show_handle_label->setText
	       (tr("Error: connection unsuccessful,\n connection lost"));
	}
	else
	{
	  SG_PRINT("Error: connection unsuccessful\n");
	  if(makeConnWin)
	       makeConnWin->makeConnWidget->show_handle_label->setText
		    (tr("Error: connection unsuccessful\n"));
	}
	if(makeConnWin)
	   makeConnWin->isMakingConn = false;
	delete co;
	return;
     }
     else {
	  if(makeConnWin && makeConnWin->makeConnWidget)
	       makeConnWin->makeConnWidget->show_handle_label->setText
		    ( tr( "New connection: Source Fid: " + svDevices->at(makeConnWin->origin)->showFID() 
			  + "\n conn handle: " + u64toString(co->path_spec.conn_handle) )); 
	  else
	       SG_PRINT( "srcFid: %s conn handle: %s",
			 (const char *)svDevices->at(makeConnWin->origin)->showFID(),         
			 (const char *)u64toString(co->path_spec.conn_handle) ); 

	  if(makeConnWin && makeConnWin->win_conn_type == SV_SHOW_RED_CONN_WIN) 
	  {
	     if(makeConnWin->makeConnWidget->alt_turn_path_combo->currentText().stripWhiteSpace() != "") {
		//co->path_spec.flags = SG_FIXED_PATH;
		if (pf.parse_FID(makeConnWin->makeConnWidget->alt_turn_path_combo->currentText().stripWhiteSpace(),
				 &co->path_spec.u0.turn_path) != MSG_SUCCESS) {
		   SG_PRINT("Error: bad Path %s",(const char *)
			    makeConnWin->makeConnWidget->alt_turn_path_combo->currentText());
		   makeConnWin->makeConnWidget->show_handle_label->setText
		      (tr("Error: redundant connection \nunsuccessful, bad Path" + 
			  makeConnWin->makeConnWidget->alt_turn_path_combo->currentText()));
		   makeConnWin->isMakingConn = false;
		   delete co;
		   return;
		}
	     }
#if 1
	     if(makeConnWin->makeConnWidget->dstFID_combo->isVisible())
	     {
		co->path_spec.dst.fid = alt_dst_fid;
		co->path_spec.dst.trans_addr = alt_trans_addr;
	     }
#endif	     
	     co->path_spec.flags &= ~SG_PRIMARY_ALTERNATE_PATH;
	     co->path_spec.flags &= ~SG_FIXED_PATH;

	     co->path_spec.flags |= SG_ALTERNATE_PATH;

	     // alt m_make_ioctl_conn(
	     status = m_make_ioctl_conn(co);

	     if (status != SG_SUCCESS) {
		if(co->path_spec.u0.turn_path == 0xFFFFFFFF)
		{
		   SG_PRINT("Error: redundant connection unsuccessful, connection lost\n");
		   makeConnWin->makeConnWidget->show_handle_label->setText
		      (tr("Error: redundant connection \nunsuccessful, connection lost"));
		}
		else
		{
		   SG_PRINT("Error: redundant connection unsuccessful\n");
		   if(makeConnWin)
		      makeConnWin->makeConnWidget->show_handle_label->setText
			 (tr("Error: \nredundant connection unsuccessful"));
		}
		if(makeConnWin)
		   makeConnWin->isMakingConn = false;
		delete co;
		return;
	     }
	     else {
		if(makeConnWin && makeConnWin->makeConnWidget)
		   makeConnWin->makeConnWidget->show_handle_label->setText
		      ( tr( "Redundant connection: Fid: " + svDevices->at(makeConnWin->origin)->showFID() 
			    + "\n conn handle: " + u64toString(co->path_spec.conn_handle) )); 
		else
		   SG_PRINT( "redundant conn srcFid: %s conn handle: %s",
			     (const char *)svDevices->at(makeConnWin->origin)->showFID(),         
			     (const char *)u64toString(co->path_spec.conn_handle) ); 
		
	     }
	  }
	  
	  if(!co->path_spec.conn_handle)
	  {
	     if(makeConnWin)
	     {
		m_get_ioctl_conn(svDevices->at(makeConnWin->origin)->getFID(),
				 svDevices->at(makeConnWin->terminus)->getFID(), co->path_spec.conn_handle);
		
		origin   = makeConnWin->origin;
		terminus = makeConnWin->terminus;
		showConnPath = true;	
		repaint();
	     }
	  }
     } 
     if(makeConnWin)
	makeConnWin->isMakingConn = false;
     delete co;
}
//----------------------------------------------------------------------------isTableExist
bool SvFabric::isTableExist(QString fid_util)
{
     QString caption;
     int x, y;

     y = QCursor::pos().y();
     x = QCursor::pos().x() + 10;

     if(display) 
     {
	  display->hide();
	  display->setGeometry(x, y, 100, 120);
	  display->showMinimized();
	  display->showNormal();
     }
     else
     {
	  display = new SvMDIWindow(0, "SvDeviceinfo");//MDI Window to show conn, ports, reg
	  display->setGeometry(x, y, 100, 110);
	  display_destroyed = false;
	  connect( display, SIGNAL( destroyed() ), this, SLOT( isDisplayNull() ) );
	  display->setCaption( "" );	
	  windows->show();
     }
     if(fid_util == "_All_Paths")
	  caption = svDevices->at(origin)->showFID() + "-" +
	       svDevices->at(terminus)->showFID();
     else
	  caption = svDevices->at(terminus)->showFID() + " " + 
	       svDevices->at(terminus)->getDeviceName() + fid_util;

     QWidgetList windowsList = display->ws->windowList();

     for ( int i = 0; i < (int)windowsList.count(); i++ ) 
     {	 
	  if( windowsList.at(i)->caption() == caption )
	  {
	       if(mdiWin)
		    mdiWin->saveTableAccel->setEnabled(false);
	       mdiWin = (SvTableWindow *)windowsList.at(i);
	       if(mdiWin)
		    mdiWin->saveTableAccel->setEnabled(true);
	       return true;
	  }
     }
     mdiWin = display->mdiDoc();
	  
     CHECK_PTR( (SvTableWindow *)mdiWin );
	
     mdiWin->setCaption( caption );

     if(fid_util == "_All_Paths")
	  mdiWin->name = "0x" +QString::number(svDevices->at(origin)->getFID(),16) + 
	       "_0x" + QString::number(svDevices->at(terminus)->getFID(),16) + "_All_Paths"; 
     else
	  mdiWin->name = "0x" + QString::number(svDevices->at(terminus)->getFID(),16) + fid_util;

     mdiWin->setIcon( QPixmap((const char ** )document_xpm));
     return false;
}
void SvFabric::showClickedPorts()
{
     if(terminus >= svDevices->count()) return;

     isTableExist("_Show_Port");
     showPorts(terminus);    
}
//////////////////////////////////////////////////////////////////////
void SvFabric::showClickedSFC()
{
     if(terminus >= svDevices->count()) return;

     isTableExist("_Show_SFC");
     showSFC(terminus);
}

//----------------------------------------------------------------showReg
void SvFabric::showSFC(U32 i)
{
     U32 ii;
     QString str;

     QString regName[MAX_REG] = 
     { "VID", "DID", "DRVR ID", "HW REV", "PROTOCOL", "CLASS", 
       "RESVD", "PIF", "FID", "CAP", "ELP", "CNTRL", "RESET" };

     QString regMeaning[MAX_REG] = 
     { "STARGEN", "?", "", "", "", "?", 
       "", "", svDevices->at(i)->showFID(), "ADDR", "", "", "" };
     
     if( svDevices->at(i)->spc_header.did ==  ARUBA_DID )    
     {
	  regMeaning[1] = "SG2010";
	  regMeaning[5] = "EDGE";
     } 
    else if( svDevices->at(i)->spc_header.did == BAHAMA_DID )    
     {
	  regMeaning[1] = "SG1010";
	  regMeaning[5] = "SWITCH";
     }
     else if ( svDevices->at(i)->spc_header.did == MAUI_DID )   
     {
	  regMeaning[1] = "SG3010";
	  regMeaning[5] = "EDGE";
     }	
     else
     {
	  if( svDevices->at(i)->fid_type == SV_SG_EDGE )  
	  {
	       regMeaning[1] = "EDGE";
	       regMeaning[5] = "EDGE";
	  }
	  else
	  {
	       regMeaning[1] = "SG1010";
	       regMeaning[5] = "SWITCH";
	  }
	  
     }
     if( svDevices->at(i)->spc_header.caps == 0 )  //CAP=9 
	  regMeaning[9] = "PATH";

    mdiWin->table->setNumCols( 3 );

     mdiWin->table->horizontalHeader()->setLabel(0, " REG   ");
     mdiWin->table->horizontalHeader()->setLabel(1, " VALUE ");
     mdiWin->table->horizontalHeader()->setLabel(2, "     DECODE");

     for(ii = 0; ii < MAX_REG; ii++) 
     {
	  mdiWin->table->setText(ii, 0, regName[ii] );
	  mdiWin->table->setText
	       ( ii, 1, " 0x" + str.sprintf
		 ( "%08X", ((U32 *)(&(svDevices->at(i)->spc_header.vid)))[ii] ) + " " ); 

	  mdiWin->table->setText(ii, 2, " " + regMeaning[ii] );
     }  
     mdiWin->table->adjustColumn ( 1 );
     mdiWin->table->adjustColumn ( 2 );

     mdiWin->table->setCurrentCell(-1, -1);

     int y = (int)(mdiWin->table->rowHeight(1)*(mdiWin->table->numRows() + 2.6));//311
     int x = (int)(3.8*mdiWin->table->columnWidth(1));

     display->show();
     display->menuBar()->show();
     display->showNormal();
     mdiWin->showMaximized();
     display->resize(x, y);
}
//----------------------------------------------------------------showPorts
void SvFabric::showPorts(U32 i)
{
     U32 ii;
     QString str;

     mdiWin->table->setNumCols( 3 );
     mdiWin->table->verticalHeader()->setOrientation(QHeader::Vertical);
     mdiWin->table->horizontalHeader()->setOrientation(QHeader::Horizontal);

     mdiWin->table->horizontalHeader()->setLabel(0, " FID(p/tc/tn)");
     mdiWin->table->horizontalHeader()->setLabel(1, "    FID (hex)");
     mdiWin->table->horizontalHeader()->setLabel(2, "  Link(s)");
     for(ii = 0; ii < svDevices->at(i)->portFids->count(); ii++) 
     {
	  mdiWin->table->verticalHeader()->setLabel(ii, str.sprintf( "pt%d ", ii ));
	  mdiWin->table->setText
	       (ii, 0, str.sprintf(" %-15s", (const char *)(svDevices->at(i)->showDstPort(ii))));

	  mdiWin->table->setText
	       (ii, 1, str.sprintf( " 0x%08X ", ( svDevices->at(i)->getAdjFID(ii) )));

	  if(svDevices->at(i)->link[ii] != -1)
	  {
	       if(svDevices->at(i)->bundledLink[ii] != -1)
		    mdiWin->table->setText
			 (ii, 2, str.sprintf("  %d, %d ", svDevices->at(i)->link[ii],
					 svDevices->at(i)->bundledLink[ii]));
	       else
		    mdiWin->table->setText
			 (ii, 2, str.sprintf(" %-8d ", svDevices->at(i)->link[ii]));
	  }
     }    
     mdiWin->table->verticalHeader()->setLabel(ii, "nadj ");
     mdiWin->table->setText(ii, 0, str.sprintf
			    ( " %-15d  ", svDevices->at(i)->getMaxAdj()));
     mdiWin->table->verticalHeader()->setLabel(++ii, "pFID ");
     mdiWin->table->setText
	  (ii, 0, str.sprintf( " %-s", (const char *)(svDevices->at(i)->showFID
						     (svDevices->at(i)->getParentFID()))));
     mdiWin->table->verticalHeader()->setLabel(++ii, "nch ");
     mdiWin->table->setText
	  (ii++, 0, str.sprintf( " %-15d  ", svDevices->at(i)->getchildNum() ));
     for(; ii < (U32)mdiWin->table->numRows(); ii++) 
     {
	  mdiWin->table->verticalHeader()->setLabel(ii, " ");    
     } 
     mdiWin->table->adjustColumn ( 1 );
     mdiWin->table->adjustColumn ( 2 );

     mdiWin->table->setCurrentCell(-1, -1);

     int y = (int)(mdiWin->table->rowHeight(0)*(mdiWin->table->numRows() + 2.6));
     int x = (int)(3.6*mdiWin->table->columnWidth(1));
     display->show();
     display->menuBar()->show();
     display->showNormal();
     mdiWin->showMaximized();
     display->resize(x, y);
}
//-------------------------------------------------------------------showConn()
void SvFabric::showConn()
{     
     if(terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          
     U32 ii, j;
     QString str;
     
     if(sg_isAgentOpen && client)
     {	
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }
     if(!isTableExist("_Show_Connection"))     
     {  
	  mdiWin->deleteConnPopup = new QPopupMenu( this );
	  CHECK_PTR( mdiWin->deleteConnPopup );
	  mdiWin->deleteConnPopup->insertItem( " Remove Connection", 
					       this, SLOT( deleteConnCommand()) );
	  connect(mdiWin->table, SIGNAL(pressed(int, int, int, const QPoint &)),
                                      //(int row, int col, int button, const QPoint & mousePos)));
		  this,SLOT(deleteConnection(int, int, int)));
     }
     QString connName[SG_MAX_CONN_FIELD] = //22
     { 
       " connHandle ", " size "       ,  
       " dstFID  "   , " srcChannel  ", " dstChannel  ",   
       " CoS  "      , " turnPath  "  , " steIndex  ",          
       " barIndex  " , " numPaths  "  , " srcFlags  " ,
       " dstFlags  " , " srcFID  "    , " msBits ",
       " predRdAmt  ", " pathProt0  " , " pathProt1  ", 
       " mcasGroup  ", " specFlags  " , " dstTrAddr ", 
       " srcTrAddr " , " connState  "
     };
     mdiWin->svDeviceNum = terminus;     
     if(write_to_file)
	  writeConnHead(fwrite_conn, connName, 19);

     if(vfile_fab == "file")  //read from file or from fabric ( = "" )
	  initConnFromFile(fread_conn);      
     else
	  m_get_ioctl_conn( svDevices->at(terminus)->getFID() );

     mdiWin->table->setNumCols( SG_MAX_CONN_FIELD );

     if( mdiWin->table->numRows() <= (int)conn->count() )
	  mdiWin->table->setNumRows( conn->count() );
                   
     for(ii = 0; ii < (U32)mdiWin->table->numRows(); ii++) 
     {	
	  mdiWin->table->verticalHeader()->setLabel(ii, " ");
	  for(j = 0; j < (U32)mdiWin->table->numCols(); j++) 
	  {		  
	       mdiWin->table->clearCell(ii, j);
	  }
     }
     QHeader * hzheader = mdiWin->table->horizontalHeader();
    
     for(ii = 0; ii < (U32)mdiWin->table->numCols(); ii++) 
     {
	  hzheader->setLabel(ii,connName[ii]);
     }
     for(ii = 0; ii < conn->count(); ii++) 
     {	  
	  mdiWin->table->verticalHeader()->setLabel(ii, str.sprintf("# %2d",ii+1) );
	  j=0; 
	  mdiWin->table->setText( ii, j++, u64toString(conn->at(ii)->path_spec.conn_handle) + " ");

	  mdiWin->table->setText( ii, j++, u64toString(conn->at(ii)->path_spec.size) + " " );
	 	 	 	 
	  mdiWin->table->setText( ii, j++, str.sprintf
				  ("%s  ",(const char *)show_FID(conn->at(ii)->path_spec.dst.fid)));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.src.channel ));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.dst.channel ));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.CoS ));


	  mdiWin->table->setText( ii, j++, str.sprintf
				  ("%s  ",(const char *)show_FID(conn->at(ii)->path_spec.u0.turn_path)));
	  //verb_flag option
	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.gen_param[ARUBA_STE_AND_PTE_INDEX]));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.gen_param[ARUBA_BAR_INDEX]));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.num_paths ));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.src.flags ));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.dst.flags ));
	  mdiWin->table->setText( ii, j++, str.sprintf
				  ("%s  ",(const char *)show_FID(conn->at(ii)->src_fid)));

	  mdiWin->table->setText( ii, j++, u64toString(conn->at(ii)->path_spec.ms_bits) + " ");
						      
	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.src.pred_rd_amt));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.dst.path_prot[0]));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.dst.path_prot[1]));
	 
	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.mcast_group ));

	  mdiWin->table->setText( ii, j++, str.sprintf( " 0x%08X  ", 
						      conn->at(ii)->path_spec.flags ));	 
	  	 
	  mdiWin->table->setText(ii, j++,u64toString(conn->at(ii)->path_spec.dst.trans_addr) + " ");
	  
	  mdiWin->table->setText(ii, j++,u64toString(conn->at(ii)->path_spec.src.trans_addr) + " ");

	  mdiWin->table->setText( ii, j++,  str.sprintf( " 0x%08X  ",conn->at(ii)->conn_state ));
          //j=22
	  if( terminus < svDevices->count() )
	       if(svDevices->at(terminus)->getFID() == conn->at(ii)->path_spec.dst.fid)
		    m_turn_path = ii;
	  if(write_to_file)
	       writeConnToFile(ii, fwrite_conn);	
     }    
     mdiWin->table->setCurrentCell(-1, -1);
     for(ii = 0; ii < (U32)mdiWin->table->numCols(); ii++) 
     {
	  mdiWin->table->adjustColumn ( ii );
     }   
     int y = (int)(mdiWin->table->rowHeight(0)*(mdiWin->table->numRows() + 3.3));
     int x = (int)(mdiWin->table->cellGeometry(0,10).topRight().x());
     mdiWin->setMaximumSize(x + 400, y + 20);
     display->setMaximumSize(x + 400, y + 20);

     if( mdiWin->table->numRows() > 24)
        y = (int)(mdiWin->table->rowHeight(0)*28);

     display->show();
     display->menuBar()->show();
     display->showNormal();
     mdiWin->showMaximized();
     display->resize(x, y);
}
void SvFabric::deleteConnection(int row, int col, int button)
{
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
          return;
     }          	
     if( button != Qt::RightButton ) return;
     if(mdiWin->name.right(10) == "Connection")
     {
	  if(col || (row >= (int)conn->count())) return;
	  mdiWin->m_currentRow = row;
	  mdiWin->deleteConnPopup->exec(QCursor::pos());
     }
     if(mdiWin->name.right(10) == "_Multicast")
     {
	  if(col != 1) return;
	  if(mdiWin->table->text(row, col).stripWhiteSpace().isEmpty())
	  { 
	       return;
	  }
	  mdiWin->m_currentRow = row;
	  mdiWin->deleteMcastPopup->exec(QCursor::pos());
     }
}
void SvFabric::deleteConnCommand()
{
     if(mdiWin->m_currentRow == -1) return;
     int row = mdiWin->m_currentRow;
     S32 status = SG_ERROR;
     bool ok;
     sg_remove_conn_ioctl_t * co;
     
     co = new sg_remove_conn_ioctl_t;
     if (co == 0) {
	  SG_PRINT("Error: unable to allocate connection opctl\n");
	  QMessageBox::warning( this, "Connection removal unsuccessful",
				"Error: unable to allocate connection opctl" 	
				"\n\n", "Ok",0, 0, 0, 1 );
	  return;
     }
     QString handle_str = mdiWin->table->text(row, 0).stripWhiteSpace();
     handle_str = handle_str.right(handle_str.length() - 2);

     memset(co, 0, sizeof(sg_remove_conn_ioctl_t));
     mdiWin->m_currentRow = -1;
     co->version = 0;
     if(handle_str.length() > 8)
     {
	  co->path_spec.conn_handle = 
	       handle_str.left( handle_str.length() - 8 ).toULong(&ok, 16); 
	  co->path_spec.conn_handle = (sg_conn_handle_t)(co->path_spec.conn_handle << 32);
	  co->path_spec.conn_handle |= (sg_conn_handle_t)handle_str.right( 8 ).toULong(&ok, 16);
     }
     else
	  co->path_spec.conn_handle = (sg_conn_handle_t)handle_str.toULong(&ok, 16);
     // get the source fid 
     co->path_spec.src.fid = svDevices->at(mdiWin->svDeviceNum)->getFID();
     // call into the fabric to remove a connection
     status = m_drop_ioctl_conn(co);
     
     if (status != SG_SUCCESS) {
	if(co->path_spec.u0.turn_path == 0xFFFFFFFF)
	{
	  QMessageBox::warning( this, "Connection removal unsuccessful",
				"Error: connection removal unsuccessful" 	
				"\n connection lost \n", "Ok",0, 0, 0, 1 );
	  SG_PRINT("Error: connection removal unsuccessful, connection lost\n");
	}
	else
	{
	  QMessageBox::warning( this, "Connection removal unsuccessful",
				"Error: connection removal unsuccessful" 	
				"\n\n", "Ok",0, 0, 0, 1 );
	  if(display)
	       display->setActiveWindow(); 
	}
     }
     else {
#if 0
	  QLabel* connRemovedLabel = new QLabel(
	       "Connection handle: " + handle_str + " removed\n\n",
	       0 ,"connRemovedLabel", WDestructiveClose);
	  connRemovedLabel->setCaption( "Connection removed" );
	  connRemovedLabel->setIndent( 10 );
	  connRemovedLabel->show();
	  QTimer::singleShot( 2000, connRemovedLabel, SLOT(close()) ); 
#endif
	  if(mdiWin->caption() != 
	     QString(svDevices->at(mdiWin->svDeviceNum)->showFID() + " " + 
					svDevices->at(mdiWin->svDeviceNum)->getDeviceName() + "_Show_Connection"))
	  {
	       mdiWin->setCaption(svDevices->at(mdiWin->svDeviceNum)->showFID() + " " + 
				  svDevices->at(mdiWin->svDeviceNum)->getDeviceName() + "_Show_Connection");
	       mdiWin->isUpdatingTable = true;
	  }
	  else
	       mdiWin->isUpdatingTable = false;
	  
	  QPoint winPos(0,0);
	  if(display)
	     winPos = display->pos();       
	  showConn();
	   if(winPos.x() != 0)
	      display->move(winPos);
	  QTimer::singleShot( 3000, this, SLOT(setConnWinCaption()) );  
	  mdiWin->setCaption( mdiWin->caption() + QString(". Connection handle: " + handle_str + " removed."));
	  
	  showConnPath = false;		  
     }
     delete co;
     co = 0;
}
void SvFabric::setConnWinCaption()
{
     if(mdiWin)
     {
	  if(mdiWin->isUpdatingTable)
	       mdiWin->isUpdatingTable = false;
	  else
	       mdiWin->setCaption(svDevices->at(mdiWin->svDeviceNum)->showFID() + " " + 
				  svDevices->at(mdiWin->svDeviceNum)->getDeviceName() + "_Show_Connection");
     }
}
void SvFabric::deleteMcastGroupCommand()
{
     if(mdiWin->m_currentRow == -1) return;
     int row = mdiWin->m_currentRow;
     S32 status = SG_ERROR;
     bool ok;
     sg_remove_mcast_ioctl_t * mcast;
     mcast = new sg_remove_mcast_ioctl_t;
     if (mcast == 0) {
	  SG_PRINT("Error: unable to allocate sg_remove_mcast_ioctl_t\n");
	  makeMCastWin->makeMCastWidget->show_info_label->setText
	       (tr("Error: Multicast group removal unsuccessful,\n unable to allocate sg_make_mcast_ioctl_t\n"));
	  return;
     }
     memset(mcast, 0, sizeof(sg_remove_mcast_ioctl_t));

     mdiWin->m_currentRow = -1;
     mcast->mcast_spec.src_fid = svDevices->at(mdiWin->svDeviceNum)->getFID();
     mcast->mcast_spec.mcast_group_num = 
	  mdiWin->table->text(row, 1).stripWhiteSpace().toULong(&ok, 10);
     mcast->version = m_fabric_version;

     status = m_remove_ioctl_mcast(mcast);
     
     if (status != SG_SUCCESS) {
	if(mcast->mcast_spec.bandwidth == 0xFFFF)
	{
	     if(DEBUG_PRINT)
	  SG_PRINT("Error: Multicast group removal unsuccessful, connection lost\n");
	  QMessageBox::warning( this, "Multicast group removal unsuccessful",
				"Error: Multicast group removal unsuccessful \n connection lost" 	
				"\n\n", "Ok",0, 0, 0, 1 );
	}
	else
	{
	   if(DEBUG_PRINT)
	  SG_PRINT("Error: Multicast group removal unsuccessful\n");

	  QMessageBox::warning( this, "Multicast group removal unsuccessful",
				"Error: Multicast group removal unsuccessful" 	
				"\n\n", "Ok",0, 0, 0, 1 );
	  if(display)
	       display->setActiveWindow(); 
	}
     }
     else {
#if 0
	  QString str;
	  QLabel* mcastRemovedLabel = new QLabel(
	       "Multicast Source Fid: " + svDevices->at(mdiWin->svDeviceNum)->showFID() +          
	       str.sprintf( "\nMulticast Group: %d removed.\n", mcast->mcast_spec.mcast_group_num),
	       0 ,"mcastRemovedLabel", WDestructiveClose);
	  mcastRemovedLabel->setCaption( "Multicast Group removed" );
	  mcastRemovedLabel->setIndent( 10 );
	  mcastRemovedLabel->show();
	  QTimer::singleShot( 3000, mcastRemovedLabel, SLOT(close()) );            
#endif	  
#if DEBUG_PRINT
	       SG_PRINT( "srcFid: %s \n Multicast Group: %d ",
			 (const char *)svDevices->at(mdiWin->svDeviceNum)->showFID(),         
			 mcast->mcast_spec.mcast_group_num);
#endif
	       
	       if(mdiWin->caption() != 
		  QString(svDevices->at(mdiWin->svDeviceNum)->showFID() + " " + 
					     (svDevices->at(mdiWin->svDeviceNum)->getDeviceName() + 
					      "_Show_Multicast")))
	       {
		    mdiWin->setCaption(svDevices->at(mdiWin->svDeviceNum)->showFID() + " " + 
				       svDevices->at(mdiWin->svDeviceNum)->getDeviceName() + 
				       "_Show_Multicast");
		    mdiWin->isUpdatingTable = true;
	       }
	       else
		    mdiWin->isUpdatingTable = false;

	  QPoint winPos(0,0);
	  if(display)
	     winPos = display->pos();       
	       showMcastGroup();
	   if(winPos.x() != 0)
	       display->move(winPos);

	       QTimer::singleShot( 3000, this, SLOT(setMcastWinCaption()) );  
	       mdiWin->setCaption( mdiWin->caption() + QString(". Multicast Group: %1 removed.").arg
				   (mcast->mcast_spec.mcast_group_num));
     }           
     delete mcast;
}
void SvFabric::setMcastWinCaption()
{
     if(mdiWin)
     {
	  if(mdiWin->isUpdatingTable)
	       mdiWin->isUpdatingTable = false;
	  else
	       mdiWin->setCaption(svDevices->at(mdiWin->svDeviceNum)->showFID() + " " + 
				  svDevices->at(mdiWin->svDeviceNum)->getDeviceName() + 
				  "_Show_Multicast" );
     }
}
void SvFabric::populateMcastWin(SvTableWindow* mdiWin, U32 srcFid)
{
     int ii = 0, j = 0;
     QString str;
     U32 prev_mcast_group_num = (U32)(-1); /* first rev_mcast_group_num must be set to -1 */
     int mcast_group_count = 0, mcast_dst_count = 0;
     int group_state_stamp = 0, member_state_stamp = 0;
     sg_mcast_dest_t dst_member;
     sf_get_nxt_mcast_group_ioctl_t *mcast_group = 
	new sf_get_nxt_mcast_group_ioctl_t;
     
     mcast_group->mcast_spec.mcast_group_num = 0;
     /* loop through all mcast groups */ 
     while (mcast_group->mcast_spec.mcast_group_num != (U32)-1) 
     {
	  memset(mcast_group, 0, sizeof(sf_get_nxt_mcast_group_ioctl_t));
	  mcast_group->prev_mcast_group_num = prev_mcast_group_num;

	  if (m_get_ioctl_mcast_group(mcast_group) == SG_ERROR) {
	   qWarning(" ioctl SF_IOCG_MCAST_GROUP failed group_count_num %d", mcast_group_count);
	   if(mcast_group->mcast_spec.bandwidth == 0xFFFF)
	      SG_PRINT("Error: mcast_group unsuccessful, connection lost\n");

	   delete mcast_group;
	   return;
	}
	/* if not last mcast group */
	if (mcast_group->mcast_spec.mcast_group_num != (U32)(-1)) 
	{	 
	   if (mcast_group_count == 0)
	      group_state_stamp = mcast_group->group_state_stamp;
	   
	   if(mcast_group->group_state_stamp != group_state_stamp) 
	   {	 
	      qWarning(" new group_state_stamp %08X != prev. group_state_stamp %08X\n",
		       mcast_group->group_state_stamp, group_state_stamp);
	      delete mcast_group;
	      return;
	   }
	   if(mcast_group->mcast_spec.src_fid != srcFid) {
		prev_mcast_group_num = mcast_group->mcast_spec.mcast_group_num;
	      continue;
	  }
	   mcast_group_count++;
	   j=0; 
	   if( mdiWin->table->numRows() <= ii )
	      mdiWin->table->setNumRows( ii + 1 );
	   
	   mdiWin->table->verticalHeader()->setLabel(ii, str.sprintf( "%2d ", mcast_group_count));
	   
	   mdiWin->table->setText(ii, j++, str.sprintf(" %s ",(const char *)show_FID
						       (mcast_group->mcast_spec.src_fid)));
	   mdiWin->table->setText(ii, j++, str.sprintf(" %2d  ", 
						       mcast_group->mcast_spec.mcast_group_num));
	   mdiWin->table->setText(ii, j++, str.sprintf(" %2d  ", 
						       mcast_group->mcast_spec.member_count));
	   j += 4; 
	   mdiWin->table->setText(ii, j++, str.sprintf(" 0x%X  ", 
						       mcast_group->mcast_spec.flags));
	   mdiWin->table->setText(ii, j++, str.sprintf(" %3d  ", 
						       mcast_group->mcast_spec.dest_channel));
	   mdiWin->table->setText(ii, j++, u64toString(mcast_group->mcast_spec.mcast_handle) + " ");
	   
	   mdiWin->table->setText(ii, j++, u64toString(mcast_group->mcast_spec.size) + " ");
	   /* first prev_member_fid must be set to -1 */
	   mcast_group->prev_member_fid = (sg_fid_t)(-1);
	   
	   mcast_group->mcast_spec.members = &dst_member;
	   mcast_group->mcast_spec.members[0].fid = 0;
	   mcast_dst_count = 0;	      	   
	   /* loop through all dst members */
	   while (mcast_group->mcast_spec.members[0].fid != (sg_fid_t)(-1)) 
	   {
		memset(mcast_group->mcast_spec.members, 0, sizeof(sg_mcast_dest_t));

		if (m_get_ioctl_mcast_group_member(mcast_group) == SG_ERROR) {
		 qWarning("Error: ioctlm_get_ioctl_mcast_member failed mcast_dst_count %d",
				       mcast_dst_count);
		 if(mcast_group->mcast_spec.bandwidth == 0xFFFF)
		    SG_PRINT("Error: mcast_group_member unsuccessful, connection lost\n");
		 delete mcast_group;
		 return;
	      }
	      /* if not last dst */
	      if(mcast_group->mcast_spec.members[0].fid != (sg_fid_t)(-1)) 
	      {
		 if (mcast_dst_count == 0)
		    member_state_stamp = mcast_group->member_state_stamp;
		 
		 if(mcast_group->member_state_stamp != member_state_stamp) 
		 {	 
		    qWarning(" new member_state_stamp %08X != prev. member_state_stamp %08X\n",
					  mcast_group->member_state_stamp, member_state_stamp);
		    delete mcast_group;
		    return;
		 }
		 mcast_dst_count++;
		 
		 ii++;
		 j = 3; 
		 if( mdiWin->table->numRows() <= ii )
		    mdiWin->table->setNumRows( ii + 1 );
		 
		 mdiWin->table->verticalHeader()->setLabel(ii, str.sprintf( " " ));
		 
		 mdiWin->table->setText(ii, j++, str.sprintf(" %s ",(const char *)show_FID
							     (mcast_group->mcast_spec.members[0].fid)));      
		 mdiWin->table->setText(ii, j++, u64toString
					(mcast_group->mcast_spec.members[0].trans_addr) + " ");
		    
		 mdiWin->table->setText(ii, j++, str.sprintf(" 0x%X  ", 
							     mcast_group->mcast_spec.members[0].path_prot[0]));
		 mdiWin->table->setText(ii, j++, str.sprintf(" 0x%X  ", 
							     mcast_group->mcast_spec.members[0].path_prot[1]));
		 mdiWin->table->setText(ii, j++, str.sprintf(" 0x%X  ", 
							     mcast_group->mcast_spec.members[0].flags));
	      }
	      mcast_group->prev_member_fid = mcast_group->mcast_spec.members[0].fid;
	      if(mcast_dst_count > 300)
	      {
		 fprintf( stderr," mcast_dst_count > 300 ???\n");	
		 delete mcast_group;
		 return;
	      }	
	   }
	   ii++;
	}
	prev_mcast_group_num = mcast_group->mcast_spec.mcast_group_num;
	
	if (mcast_group_count > 64)
	{
	   fprintf( stderr," mcast_group_count == 64 ???\n");	
	   delete mcast_group;
	   return;
	}	
     } 
     delete mcast_group;
     return; 
}
//--------------------------------------------------------------------------------showMcastGroup
void SvFabric::showMcastGroup()
{ 
     if(terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          
     U32 ii, j;
     QString str;
     
     if(sg_isAgentOpen && client)
     {	
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     }
     if(!isTableExist("_Show_Multicast"))   
     {
	  mdiWin->hide();
	  mdiWin->deleteMcastPopup = new QPopupMenu( this );
	  CHECK_PTR( mdiWin->deleteMcastPopup );
	  mdiWin->deleteMcastPopup->insertItem( " Remove McastGroup", 
						this, SLOT( deleteMcastGroupCommand()) );
	  connect(mdiWin->table, SIGNAL(pressed(int, int, int, const QPoint &)),
		  //(int row, int col, int button, const QPoint & mousePos)));
		  this,SLOT(deleteConnection(int, int, int)));
     }  
     QString mcastName[11] = 
     { 
       " srcFID ", "grNum  ", "dstCnt  ", " dstFID  ",
       " tranAddr ", "prot0  ","prot1  ", "flags  ", 
       "dstCh  ", " mcHandle  ", " size    "
     };     

     mdiWin->table->setNumCols( 11 );
     mdiWin->table->setNumRows( 2 );
     mdiWin->table->verticalHeader()->setOrientation(QHeader::Vertical);
     mdiWin->table->horizontalHeader()->setOrientation(QHeader::Horizontal);
     mdiWin->svDeviceNum = terminus;     

     for(ii = 0; ii < (U32)mdiWin->table->numRows(); ii++) 
     {	  
	  for(j = 0; j < (U32)mdiWin->table->numCols(); j++) 
	  {		  
	       mdiWin->table->clearCell(ii, j);
	  }
     }
     for(ii = 0; ii < (U32)mdiWin->table->numCols(); ii++) 
     {
	  mdiWin->table->horizontalHeader()->setLabel(ii, mcastName[ii]);
     }
     populateMcastWin(mdiWin, svDevices->at(terminus)->getFID());

     mdiWin->table->setCurrentCell(-1, -1);
     for(ii = 0; ii < (U32)mdiWin->table->numCols(); ii++) 
     {
	  mdiWin->table->adjustColumn ( ii );
     }    
     int y = (int)(mdiWin->table->rowHeight(0)*(mdiWin->table->numRows() + 3.3));
     int x = (int)(mdiWin->table->cellGeometry(0,10).topRight().x() + 53);

     if( mdiWin->table->numRows() > 29)
        y = (int)(mdiWin->table->rowHeight(0)*27.9);

     mdiWin->setMaximumSize(x, y + 20);
     display->setMaximumSize(x, y + 20);

     display->show();
     display->menuBar()->show();
     display->showNormal();
     mdiWin->showMaximized();
     display->resize(x, y);
}
//-----------------------------------------------------------------------showMCastWin
void SvFabric::showMCastWin()
{
     if(terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "Driver info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
	  svDevices->at(terminus)->setSelected(false);
          return;
     }          
     if(!getDevCount() || (vfile_fab == "file")) return;

     QString fid_info_str = 
	  "Multicast Source FID: " + svDevices->at(terminus)->showFID();

     if(!makeMCastWin) 
     {
	  makeMCastWin = new SvMakeMCastWindow(terminus, svDevices, 0, 0, WDestructiveClose );
	  makeMCastWin->name = "MakeMCast";
	  makeMCastWin->setCaption( "Make Multicast Group" ); 
	  connect(makeMCastWin->makeMCastWidget->makeMCastButton, SIGNAL( clicked() ), 
		  this, SLOT(makeMCastCommand()));
	  connect(makeMCastWin->makeMCastWidget->removeMCastButton, SIGNAL( clicked() ), 
		  this, SLOT(deleteMCastButtonCommand()));
     }
     else
     {
	if(makeMCastWin->makeMCastWidget)
	{
	   if(makeMCastWin->terminus != terminus)
	   {
	      makeMCastWin->makeMCastWidget->updateMCastWin
		 (terminus, makeMCastWin->terminus, svDevices);		
	   }
	}
     }
     makeMCastWin->terminus = terminus;
     makeMCastWin->setActiveWindow(); 	 
     makeMCastWin->raise();
     makeMCastWin->show();
}
//--------------------------------------------------------------active_MCastWindow()
void SvFabric::active_MCastWindow()
{     
     if( !makeMCastWin ) return;
      
     if( makeMCastWin->isMinimized() )
     {
	  makeMCastWin->show();  
	  makeMCastWin->showNormal();	  	    
     }
     else
     {            
	  if( !makeMCastWin->isActiveWindow() || !makeMCastWin->isVisible() ||
	      makeMCastWin->isHidden() )
	  {	  
	       makeMCastWin->setActiveWindow(); 	 
	       makeMCastWin->raise();
	       makeMCastWin->show();
	       return;
	  }
	  makeMCastWin->hide();
	  makeMCastWin->showMinimized();
	  makeMCastWin->showNormal();
     }     
}
void SvFabric::makeMCastCommand()
{
     if(makeMCastWin->terminus >= svDevices->count()) return;
     if( !sg_isDriverOpen ){
	  QMessageBox::warning( this, "StarView info",
				"StarView failed to open connection with the driver."	
				"\n\n", "Ok", 0, 0, 0, 1 );
          qWarning("StarView failed to open connection with the driver.");
	  svDevices->at(makeMCastWin->terminus)->setSelected(false);
          return;
     }          
     if(MCastDst::count == 0)
     {
	makeMCastWin->makeMCastWidget->show_info_label->setText
	   (tr("Error: Add destination nodes\n\n"));
	  return;
     }
     if(makeMCastWin->isMakingMcastGroup)return;
     S32 status = SG_ERROR;
     sg_make_mcast_ioctl_t * mcast;
     mcast = new sg_make_mcast_ioctl_t;
     if (mcast == 0) {
	  SG_PRINT("Error: unable to allocate sg_make_mcast_ioctl_t\n");
	  makeMCastWin->makeMCastWidget->show_info_label->setText
	       (tr("Error: Make Multicast unsuccessful,\n unable to allocate sg_make_mcast_ioctl_t\n"));
	  return;
     }
     memset(mcast, 0, sizeof(sg_make_mcast_ioctl_t));
     mcast->version = m_fabric_version;
     mcast->mcast_spec.src_fid = svDevices->at(makeMCastWin->terminus)->getFID();
     mcast->mcast_spec.member_count = MCastDst::count;

     if(makeMCastWin->makeMCastWidget->setMCastDstInfo(mcast) == SG_ERROR)
     {
	//delete[] mcast->mcast_spec.members in setMCastDstInfo(mcast)
	  delete mcast;
	  return;
     }
     makeMCastWin->isMakingMcastGroup = true;
     status = m_make_ioctl_mcast(mcast);
    
     if (status != SG_SUCCESS) {
	if(mcast->mcast_spec.bandwidth == 0xFFFF)
	{
	  SG_PRINT("Error: Make Multicast unsuccessful, connection lost\n");
	  makeMCastWin->makeMCastWidget->show_info_label->setText
	       (tr("Error: Make Multicast unsuccessful, \n connection lost\n"));
	}
	else
	{
	  SG_PRINT("Error: Make Multicast unsuccessful\n");
	  makeMCastWin->makeMCastWidget->show_info_label->setText
	       (tr("Error: Make Multicast unsuccessful\n\n"));
	}
     }
     else {
	  if(makeMCastWin && makeMCastWin->makeMCastWidget)
	  {
	       QString str;
	       makeMCastWin->makeMCastWidget->show_info_label->setText
		  ( tr( "Multicast handle: " + u64toString(mcast->mcast_spec.mcast_handle)          
			+ str.sprintf("\nMulticast Group: %d, DestChannel %d, Member Count %d\n",
				      mcast->mcast_spec.mcast_group_num, mcast->mcast_spec.dest_channel,
				      mcast->mcast_spec.member_count))); 
#if DEBUG_PRINT
	       SG_PRINT( "srcFid: %s \n Multicast Group: %d DestChannel %d Member Count %d ",
		       (const char *)svDevices->at(makeMCastWin->terminus)->showFID(),         
		       mcast->mcast_spec.mcast_group_num, mcast->mcast_spec.dest_channel,
			 mcast->mcast_spec.member_count);
	       SG_PRINT( "mcast_handle %s \n", (const char *)u64toString(mcast->mcast_spec.mcast_handle)); 
#endif
	  }
	  else
	  {
	       SG_PRINT( "makeMCastWin == 0 srcFid: %s \n Multicast Group: %d DestChannel %d",
			 (const char *)svDevices->at(makeMCastWin->terminus)->showFID(),         
			 mcast->mcast_spec.mcast_group_num, mcast->mcast_spec.dest_channel );
	  }
	  if(makeMCastWin)
	     terminus = makeMCastWin->terminus;	  
     }           
     delete[] mcast->mcast_spec.members;
     delete mcast;
     if(makeMCastWin)
	makeMCastWin->isMakingMcastGroup = false;
}
void SvFabric::deleteMCastButtonCommand()
{
     if(makeMCastWin->terminus >= svDevices->count()) return;

     S32 status = SG_ERROR;
     bool ok;
     sg_remove_mcast_ioctl_t * mcast;
     mcast = new sg_remove_mcast_ioctl_t;
     if (mcast == 0) {
	  SG_PRINT("Error: unable to allocate sg_remove_mcast_ioctl_t\n");
	  makeMCastWin->makeMCastWidget->show_info_label->setText
	       (tr("Error: Multicast group removal unsuccessful,\n unable to allocate sg_make_mcast_ioctl_t\n"));
	  return;
     }
     memset(mcast, 0, sizeof(sg_remove_mcast_ioctl_t));

     if(makeMCastWin->makeMCastWidget->group_num_combo->currentText() != "") 
     {
	  mcast->mcast_spec.mcast_group_num =
	       makeMCastWin->makeMCastWidget->group_num_combo->currentText().toULong(&ok, 10);
     }
     else
     {
	makeMCastWin->makeMCastWidget->show_info_label->setText
	   (tr("Error: Type in group number.\n\n"));
	  delete mcast;
	  return;
     }
     mcast->version = m_fabric_version;
     mcast->mcast_spec.src_fid = svDevices->at(makeMCastWin->terminus)->getFID();

     status = m_remove_ioctl_mcast(mcast);
     
     if (status != SG_SUCCESS) {
	if(mcast->mcast_spec.bandwidth == 0xFFFF)
	{
	     if(DEBUG_PRINT)
	  SG_PRINT("Error: Multicast group removal unsuccessful, connection lost\n");
	  makeMCastWin->makeMCastWidget->show_info_label->setText
	       (tr("Error: Multicast group removal unsuccessful, \n connection lost\n"));
	}
	else
	{
	     if(DEBUG_PRINT)
	  SG_PRINT("Error: Multicast group removal unsuccessful\n");
	  makeMCastWin->makeMCastWidget->show_info_label->setText
	       (tr("Error: Multicast group removal unsuccessful\n\n"));
	}
     }
     else {
	  if(makeMCastWin && makeMCastWin->makeMCastWidget)
	  {
	       QString str;
	       makeMCastWin->makeMCastWidget->show_info_label->setText
		  ( tr( "Multicast Source Fid: " + svDevices->at(makeMCastWin->terminus)->showFID()         
			+ str.sprintf( "\nMulticast Group: %d removed.\n", mcast->mcast_spec.mcast_group_num)));
#if DEBUG_PRINT
	       SG_PRINT( "srcFid: %s \n Multicast Group: %d ",
			 (const char *)svDevices->at(makeMCastWin->terminus)->showFID(),         
			 mcast->mcast_spec.mcast_group_num);
#endif
	  }
	  if(makeMCastWin)
	     terminus = makeMCastWin->terminus;	  
     }           
     delete mcast;
}
/////////////////////////////////////////////// end SvFabric class /////////
SvMakeMCastWindow::SvMakeMCastWindow(U32 _terminus, SvDevices * svDevices, 
				     QWidget* parent, const char* name, int wflags )
     : QMainWindow( parent, name, wflags )
{
     terminus = 0;
     MCastDst::count = 0;
     isMakingMcastGroup = false;
     makeMCastWidget = new MakeMCastWidget( _terminus, svDevices, this, "MakeMCast" );
     CHECK_PTR( makeMCastWidget );
     makeMCastWidget->setFont( QFont::defaultFont() );
     setFocusProxy( makeMCastWidget );

     QScrollView *mcastFrame = new QScrollView( this, "mcastFrame" );
     CHECK_PTR( mcastFrame );
     mcastFrame->setFrameShape( QFrame::StyledPanel );
     mcastFrame->setFrameShadow( QFrame::Raised );
     mcastFrame->addChild(makeMCastWidget);
     setCentralWidget(mcastFrame );
     if(makeMCastWidget->height() < 680 )
	  setMaximumSize(makeMCastWidget->width() + 5, makeMCastWidget->height() + 5); 
     else
	  setMaximumSize(makeMCastWidget->width() + 5, 680); 
     QWidget::setEnabled (true);
    
     QWidget::setMouseTracking(true);
}
SvMakeMCastWindow::~ SvMakeMCastWindow()
{
}
MCastDst::MCastDst(QWidget* parent, const char* name) 
     :  QPushButton(parent, name )
{
   setText(tr("Remove Node"));
   adjustSize();
   setMinimumWidth(width());
   setMaximumWidth(width());
}
MCastDst::~MCastDst()
{}
//----------------------------------------------------------- MakeConnWidget
MakeMCastWidget::MakeMCastWidget(U32 _terminus, SvDevices * svDevices, 
				 QWidget *parent, const char *name)
    : QGroupBox( 0, Horizontal, "", parent, name )
{
     int margin  = 1;
     mCastDstArr = 0;
     setMargin( 3 );

     QVBoxLayout* box = new QVBoxLayout( layout() );  
     
     // widget which is used for layouting
     QHBoxLayout *row0 = new QHBoxLayout( box );
     row0->setMargin( margin );
     
     src_fid_label = new QLabel("Multicast Source FID: " + svDevices->at(_terminus)->showFID(), this);
     row0->addWidget( src_fid_label );
     
     QHBoxLayout *row1 = new QHBoxLayout( box );
     row1->setMargin( margin );
     
     QLabel* label = new QLabel( "Size: ", this );
     row1->addWidget( label );
     
     size_combo = new QComboBox( TRUE, this );
     size_combo->setSizeLimit(16);
     row1->addWidget( size_combo );
     size_combo->insertItem( "8000", -1 );
     size_combo->insertItem( "1000", -1 );
     size_combo->insertItem( "2000", -1 );
     size_combo->insertItem( "4000", -1 );
     size_combo->insertItem( "10000", -1 );
     
     QHBoxLayout *row2 = new QHBoxLayout( box );
     row2->setMargin( margin );
     
     label = new QLabel( "Group Num: ", this );
     row2->addWidget( label );
     
     group_num_combo = new QComboBox( TRUE, this );
     row2->addWidget( group_num_combo );
     group_num_combo->insertItem( "", -1 );
     group_num_combo->insertItem( "0", -1 );
     group_num_combo->insertItem( "1", -1 );
     group_num_combo->insertItem( "2", -1 );
     group_num_combo->insertItem( "3", -1 );
     group_num_combo->insertItem( "4", -1 );
     group_num_combo->insertItem( "5", -1 );
     group_num_combo->insertItem( "6", -1 );
     group_num_combo->insertItem( "7", -1 );
   
     makeMCastButton = new QPushButton( this, "makeMCastButton" );
     CHECK_PTR( makeMCastButton );

     mCastDstArr = new MCastDstArr(); 
     CHECK_PTR( mCastDstArr );
     mCastDstArr->setAutoDelete(true);

     for(U32 ii = 0; ii < svDevices->count(); ii++)
     {
	if(svDevices->at(ii)->getDeviceName() == "SG1010" ||
	   svDevices->at(_terminus)->getFID() == svDevices->at(ii)->getFID() ||
	   svDevices->at(ii)->getDeviceName() == "SGBridge")
	   continue;

	  mCastDstArr->resize(mCastDstArr->size() + 1);
	  mCastDstArr->insert(mCastDstArr->size() - 1, new MCastDst( this, "makeMCastButton" ));
	  CHECK_PTR(mCastDstArr->at(mCastDstArr->size() - 1)); 

	  QHBoxLayout *row = new QHBoxLayout( box );
	  row->setMargin( margin );

	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_fid_str_label = 
	       new QLabel( "Dst FID: " , this );
	  row->addWidget(mCastDstArr->at(mCastDstArr->size() - 1)->dst_fid_str_label);

	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_fid_label = 
	       new QLabel( svDevices->at(ii)->showFID(), this );
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_fid = 
	     svDevices->at(ii)->getFID();

	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_fid_label->setMinimumWidth(70);
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_fid_label->setMargin( margin );
	  row->addWidget(mCastDstArr->at(mCastDstArr->size() - 1)->dst_fid_label);

	  label = new QLabel( "Trans Addr: ", this );
	  row->addWidget(label);
	  // Create a Combobox 
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo = 
	       new QComboBox( TRUE, this );
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo->setMinimumWidth(100);
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo->setSizeLimit(16);
	  
	  row->addWidget( mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo );
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo->insertItem( "0");
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo->insertItem( "8000", -1 );
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo->insertItem( "10000", -1 );
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo->insertItem( "20000", -1 );
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo->insertItem( "40000", -1 );
	  mCastDstArr->at(mCastDstArr->size() - 1)->dst_trans_addr_combo->insertItem( "80000", -1 );

	  label = new QLabel( " ", this );
	  row->addWidget(label);

	  mCastDstArr->at(mCastDstArr->size() - 1)->add_node = false;

	  mCastDstArr->at(mCastDstArr->size() - 1)->setText( tr( "  Add Node " ) );
	  row->addWidget( mCastDstArr->at(mCastDstArr->size() - 1) );

	  connect(mCastDstArr->at(mCastDstArr->size() - 1) , SIGNAL( clicked() ), 
		  mCastDstArr->at(mCastDstArr->size() - 1), SLOT(updateMCastDstNode()));

	  connect(mCastDstArr->at(mCastDstArr->size() - 1) , SIGNAL( signalSetMakeButton(bool) ), 
	  makeMCastButton, SLOT( setEnabled(bool)));

     } 
     //info row
     QHBoxLayout *last_row = new QHBoxLayout( box );
     last_row->setMargin( margin );

     show_info_label = new QLabel( " \n\n", this );
     last_row->addWidget( show_info_label );

     //Remove - Make buttons    
     QHBoxLayout *row3 = new QHBoxLayout( box );
     row3->setMargin( margin );
     
     removeMCastButton = new QPushButton( this, "removeMCastButton" );
     CHECK_PTR( removeMCastButton );
     removeMCastButton->setText( tr( "&Remove Multicast" ) );
     row3->addWidget( removeMCastButton );
     removeMCastButton->setEnabled(false);

     label = new QLabel( " ", this );
     row3->addWidget(label);

     makeMCastButton->setText( tr( "&Make Multicast" ) );
     row3->addWidget( makeMCastButton );
     makeMCastButton->setEnabled(false);

     connect(group_num_combo, SIGNAL(textChanged( const QString &)), 
        this, SLOT( updateRemMCastButtonState( const QString &) ) );

}
MakeMCastWidget::~MakeMCastWidget()
{}
void MakeMCastWidget::updateRemMCastButtonState( const QString & groupNumStr)
{
     if( groupNumStr.stripWhiteSpace().isEmpty() )
	  removeMCastButton->setEnabled(false);
     else
	  removeMCastButton->setEnabled(true);	  
}
int MakeMCastWidget::setMCastDstInfo(sg_make_mcast_ioctl_t *mcast)
{
     bool ok;
     U32 dst_count = 0;
     if(size_combo->currentText().length() > 8)
     {
	  QString size_str = 
	       size_combo->currentText();
	  mcast->mcast_spec.size = 
	       size_str.left( size_str.length() - 8 ).toULong(&ok, 16);
	  mcast->mcast_spec.size = mcast->mcast_spec.size << 32;
	  mcast->mcast_spec.size |= size_str.right( 8 ).toULong(&ok, 16);
     }
     else
	  mcast->mcast_spec.size = 
	       size_combo->currentText().toULong(&ok, 16);
     if(group_num_combo->currentText() != "") 
     {
	  mcast->mcast_spec.mcast_group_num =
	       group_num_combo->currentText().toULong(&ok, 10);
	  mcast->mcast_spec.flags = SG_MCAST_FLAGS_USE_GROUP;
     }
     mcast->mcast_spec.members = new sg_mcast_dest_t[mcast->mcast_spec.member_count];
     if (mcast->mcast_spec.members == 0) {
	SG_PRINT("Error: unable to allocate sg_mcast_dest_t\n");
	show_info_label->setText
	   (tr("Error: Make Multicast unsuccessful,\n unable to allocate sg_mcast_dest_t\n"));
	  return  SG_ERROR;
     }
     memset(mcast->mcast_spec.members, 0, mcast->mcast_spec.member_count*sizeof(sg_mcast_dest_t));
     if(DEBUG_PRINT)
     printf( "make: srcFid %08x DestCount %d  mcast_group_num %d Flags %d \n",
	     mcast->mcast_spec.src_fid, mcast->mcast_spec.member_count,
	     mcast->mcast_spec.mcast_group_num,mcast->mcast_spec.flags);

     for(U32 ii = 0; ii < mCastDstArr->count(); ii++)
     {
	  if(mCastDstArr->at(ii)->add_node)
	  {
	       if(dst_count >= mcast->mcast_spec.member_count)
	       {
		    SG_PRINT("Error: dst_count >= MCastDst::count");
		    delete[] mcast->mcast_spec.members;
		    return SG_ERROR;
	       }
	       mcast->mcast_spec.members[dst_count].fid = mCastDstArr->at(ii)->dst_fid;
	       if(mCastDstArr->at(ii)->dst_trans_addr_combo->currentText().length() > 8)
	       {
		    QString addr_str = mCastDstArr->at(ii)->dst_trans_addr_combo->currentText();
		    mcast->mcast_spec.members[dst_count].trans_addr =  
			 addr_str.left( addr_str.length() - 8 ).toULong(&ok, 16); 
		    mcast->mcast_spec.members[dst_count].trans_addr = 
		       mcast->mcast_spec.members[dst_count].trans_addr << 32;
		    mcast->mcast_spec.members[dst_count].trans_addr |= 
		       addr_str.right( 8 ).toULong(&ok, 16); 	  
	       }
	       else
		    mcast->mcast_spec.members[dst_count].trans_addr =
			 mCastDstArr->at(ii)->dst_trans_addr_combo->currentText().toULong(&ok, 16);
	       //populate turn_path not done yet
	       if(mcast->mcast_spec.members[dst_count].turn_path != 0)
		    mcast->mcast_spec.members[dst_count].flags |= SG_DST_FIXED_PATH;

	       if(DEBUG_PRINT)
	       {
	       printf("dstFID[%d] %08X,",dst_count, mcast->mcast_spec.members[dst_count].fid);
	       printf(" Base[%d] %LX\n",dst_count, mcast->mcast_spec.members[dst_count].trans_addr);
	       }
	       dst_count++; 
	  }
     }
     if(dst_count != mcast->mcast_spec.member_count)
     {
	  SG_PRINT("Error: dst_count != MCastDst::count - 1");
	  delete[] mcast->mcast_spec.members;
	  return SG_ERROR;
     }
     return SG_SUCCESS;
}
void MakeMCastWidget::updateMCastWin(U32 _terminus, U32 old_terminus, SvDevices * svDevices)
{
   src_fid_label->setText(tr("Multicast Source FID: " + svDevices->at(_terminus)->showFID()));

   for(U32 ii = 0; ii < mCastDstArr->count(); ii++)
   {
      mCastDstArr->at(ii)->add_node = false;
      mCastDstArr->at(ii)->setText( tr( "  Add Node " ) );
      
      if(mCastDstArr->at(ii)->dst_fid == svDevices->at(_terminus)->getFID())
      {
	 if(old_terminus >= svDevices->count())
	    break;
	 mCastDstArr->at(ii)->dst_fid_label->setText(tr(svDevices->at(old_terminus)->showFID()));
	 mCastDstArr->at(ii)->dst_fid = 
	    svDevices->at(old_terminus)->getFID();
      }
   }
   MCastDst::count = 0;
   makeMCastButton->setEnabled(false);
   show_info_label->setText(tr(" \n\n"));
}
int MCastDst::count = 0;
void MCastDst::updateMCastDstNode()
{
     if(add_node)
     {
	  add_node = false;
	  setText( tr( "  Add Node " ) );
	  count--;
	  if(count == 0)
	       emit signalSetMakeButton(false);
     }
     else
     {
	  add_node = true;
	  setText( tr( "Remove Node" ) );
	  if(count == 0)
	       emit signalSetMakeButton(true);
	  count++;
     }
}
//----------------------------------------SetClearBitWindow::SetClearBitWindow
SetClearBitWindow::SetClearBitWindow( SvDevice * svDevice,
				    QWidget* parent, const char *name )
     : QMainWindow( parent, name, WDestructiveClose ),
       offsetComboBox( 0 )
{
     int gate_way_cfg_offset = ARUBA_CHAN_255_CSR_OFFSET + AGATECFG; //0x4000 + 0x1900
     int bridge_cfg_offset = ARUBA_CHAN_255_CSR_OFFSET + ABRIDGECFG; //0x4000 + 0x1800
     QToolBar* toolbar = new QToolBar( this );
     addToolBar( toolbar, "Toolbar");

     buttonGroupBox = new QGroupBox(1, QGroupBox::Horizontal,
     			    "", this  );
     CHECK_PTR( buttonGroupBox );

     setBitButton = new QPushButton( buttonGroupBox, "Set Bit(s)" );
     CHECK_PTR( setBitButton );
     setBitButton->setText( tr( "&Set Bit(s)" ) );

     clearBitButton = new QPushButton( buttonGroupBox, "Clear Bit(s)" );
     CHECK_PTR( clearBitButton );
     clearBitButton->setText( tr( "&Clear Bit(s)" ) );

     QFont _font(  this->font());
     _font.setFamily( "courier" );
     _font.setPointSize( 9 );
     _font.setWeight(QFont::Normal);
     this->setFont( _font ); 

     setCaption( tr( svDevice->showFID() + " " + svDevice->getDeviceName() + " Tune Bit " ) );

     offsetLabel = new QLabel( tr("        Reg offset:"), toolbar );
     offsetComboBox = new QComboBox( TRUE, toolbar );
     offsetComboBox->setSizeLimit ( 16 );
     offsetComboBox->setDuplicatesEnabled(false);
     offsetComboBox->setFont( _font ); 
     bitLabel = new QLabel( tr( "  Bit:" ), toolbar );
     bitComboBox = new QComboBox( TRUE, toolbar );

     setCentralWidget( buttonGroupBox );

     setRightJustification( TRUE );
     setDockEnabled( Left, FALSE );
     setDockEnabled( Right, FALSE );
     svDeviceNum = svDevice->getSvDeviceNum();
          
     if(svDevice->getName() == "SvSG1010")
     {                                                                       /* scratch offset 0x8e8*/
	  offsetDict.insert( "Scratch Offset",  new QString(QString("").sprintf("%x", BSCRATCHBASE)));
	  offsetDict.insert( "Port State Offset", new QString(QString("").sprintf
							    ("%x", svDevice->elp_pst.offset)));
	  offsetDict.insert( "Link State Offset", new QString(QString("").sprintf
							    ("%x", svDevice->elp_lst.offset)));
	  offsetComboBox->insertItem( "Scratch Offset" );
	  offsetComboBox->insertItem( "Port State Offset" );
	  offsetComboBox->insertItem( "Link State Offset" );
     }
     else if(svDevice->getName() == "SvSG3010")
     {                                                                       /* scratch offset 0x8e8*/
	  offsetDict.insert( "Scratch Offset",  new QString(QString("").sprintf("%x", 0x1880)));
	  offsetDict.insert( "Port State Offset", new QString(QString("").sprintf
							    ("%x", svDevice->elp_pst.offset)));
	  offsetDict.insert( "Link State Offset", new QString(QString("").sprintf
							    ("%x", svDevice->elp_lst.offset)));
	  offsetComboBox->insertItem( "Scratch Offset" );
	  offsetComboBox->insertItem( "Port State Offset" );
	  offsetComboBox->insertItem( "Link State Offset" );
     }
     else if(svDevice->getName() == "SvSG2010")
     {
	  /* Gateway configuration space offsets: gate_way_cfg_offset + const */
	  offsetDict.insert( "Data Retention ",new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x95)));
	  offsetDict.insert( "Write combining", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x95)));

	  offsetDict.insert( "Fast BB (AR Root)", new QString(QString("").sprintf
							    ("%x", bridge_cfg_offset + 0x05)));
	  offsetDict.insert( "Fast BB (AR Leaf)", new QString(QString("").sprintf
							    ("%x", bridge_cfg_offset + 0x3e)));
	  offsetDict.insert( "Fast BB (PR)", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x05)));
	  offsetDict.insert( "Manage Delayed Trans", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x96)));

	  offsetDict.insert( "MemRead Prefetch=4L", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x94)));
	  offsetDict.insert( "MemRead Prefetch=2L", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x94)));

	  offsetDict.insert( "MemRead Line Prefetch=8L", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x94)));
	  offsetDict.insert( "MemRead Line Prefetch=2L", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x94)));

	  offsetDict.insert( "MemRead Mul Prefetch=16L", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x95)));
	  offsetDict.insert( "MemRead Mul Prefetch=4L", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset + 0x95)));
	  offsetDict.insert( "Scratch Offset", new QString(QString("").sprintf    /* scratch offset 0x4010*/
							   ("%x", ARUBA_CHAN_255_CSR_OFFSET + ASCRATCHBASE))); 
	  offsetDict.insert( "Port State Offset", new QString(QString("").sprintf
							    ("%x", svDevice->elp_pst.offset)));
	  offsetDict.insert( "Link State Offset", new QString(QString("").sprintf
							    ("%x", svDevice->elp_lst.offset)));
	  offsetDict.insert( "GetWay Config Offset", new QString(QString("").sprintf
							    ("%x", gate_way_cfg_offset)));

	  offsetComboBox->insertItem( "Data Retention " );
	  offsetComboBox->insertItem( "Write combining" );

	  offsetComboBox->insertItem( "Fast BB (AR Root)" );
	  offsetComboBox->insertItem( "Fast BB (AR Leaf)" );
	  offsetComboBox->insertItem( "Fast BB (PR)" );
	  offsetComboBox->insertItem( "Manage Delayed Trans" );

	  offsetComboBox->insertItem( "MemRead Prefetch=4L" );
	  offsetComboBox->insertItem( "MemRead Prefetch=2L" );

	  offsetComboBox->insertItem( "MemRead Line Prefetch=8L" );
	  offsetComboBox->insertItem( "MemRead Line Prefetch=2L" );

	  offsetComboBox->insertItem( "MemRead Mul Prefetch=16L" );
	  offsetComboBox->insertItem( "MemRead Mul Prefetch=4L" );
	  offsetComboBox->insertItem( "Scratch Offset" );
	  offsetComboBox->insertItem( "Port State Offset" );
	  offsetComboBox->insertItem( "Link State Offset" );
	  offsetComboBox->insertItem( "GetWay Config Offset" );
	  bitComboBox->hide();
	  bitLabel->hide();
     }
     else
     {    
                                                                   /* scratch offset 0x8e8*/
	  offsetDict.insert( "Port State Offset", new QString(QString("").sprintf
							    ("%x", svDevice->elp_pst.offset)));
	  offsetDict.insert( "Link State Offset", new QString(QString("").sprintf
							    ("%x", svDevice->elp_lst.offset)));
	  offsetComboBox->insertItem( "Port State Offset" );
	  offsetComboBox->insertItem( "Link State Offset" );
     }

     showOffset(0);
     bitComboBox->insertItem( "0", 0 );
     bitComboBox->insertItem( "1", 1 );
     bitComboBox->insertItem( "2", 2 );
     bitComboBox->insertItem( "3", 3 );
     bitComboBox->insertItem( "4", 4 );
     bitComboBox->insertItem( "5", 5 );
     bitComboBox->insertItem( "6", 6 );
     bitComboBox->insertItem( "7", 7 );
     offsetComboBox->adjustSize(); 
}
void SetClearBitWindow::showOffset(int index)
{
     if(offsetComboBox->currentText() == "Scratch Offset"  || 
	offsetComboBox->currentText() == "Port State Offset"  || 
	offsetComboBox->currentText() == "Link State Offset"  || 
	offsetComboBox->currentText() == "GetWay Config Offset"
	  )
     {
	  offsetLabel->setText( (const char *)offsetComboBox->currentText() );
	   offsetComboBox->setEditText((const char *)
	  	  (*offsetDict[offsetComboBox->text(index)])); 
	  bitComboBox->show();
	  bitLabel->show();
     }
     else if(offsetComboBox->currentText().length() <= 8)
	  
     {
	  offsetLabel->setText( "        Reg offset:");
	  bitComboBox->show();
	  bitLabel->show();
     }

     else
     {
#if 0
	  if ( offsetDict[offsetComboBox->text(index)] )
	       offsetLabel->setText( (const char *)
				     (*offsetDict[offsetComboBox->text(index)] + 
				      " Reg offset:"));
	  else
#endif
	       offsetLabel->setText( "        Reg offset:");
	  bitComboBox->hide();
	  bitLabel->hide();
     }
}

void SetClearBitWindow::showOffset(const QString & text )
{
     if ( offsetDict[text] )
	  offsetLabel->setText( (const char *)(*offsetDict[text] + " Reg offset:"));
     else
	  offsetLabel->setText( "        Reg offset:");
}
U32 SetClearBitWindow::getOffset()
{
     bool ok;
     if(offsetComboBox->currentText().length() > 8)
     {
	  if ( offsetDict[offsetComboBox->currentText()])
	       return (*offsetDict[offsetComboBox->currentText()]).toUInt(&ok, 16);
	  else
	       return 0;
     }
     return offsetComboBox->currentText().toUInt(&ok, 16);
}

U8 SetClearBitWindow::getValue(U8 *u8value, bool set_bit)
{
     U8 bit = 8;
     if(offsetComboBox->currentText() == "Data Retention ")
	  bit = 3;	 
     else if(offsetComboBox->currentText() == "Write combining")
	  bit = 4;
     else if(offsetComboBox->currentText() == "Fast BB (AR Root)")
	  bit = 1;
     else if(offsetComboBox->currentText() == "Fast BB (AR Leaf)")
	  bit = 7;
     else if(offsetComboBox->currentText() == "Fast BB (PR)")
	  bit = 1;
     else if(offsetComboBox->currentText() == "Manage Delayed Trans")
	  bit = 7;
     else if(offsetComboBox->currentText() == "Scratch Offset"  || 
	     offsetComboBox->currentText() == "Port State Offset"  || 
	     offsetComboBox->currentText() == "Link State Offset"  || 
	     offsetComboBox->currentText() == "GetWay Config Offset" ||
	     offsetComboBox->currentText().length() <= 8 )
	  bit = (U8)bitComboBox->currentItem();

     if(bit < 8)
     {
	  if(set_bit)
	       *u8value = SG_SET_BIT(*u8value, bit);
	  else
	       *u8value = SG_CLEAR_BIT(*u8value, bit);
	  return SG_SUCCESS;
     }

     if(offsetComboBox->currentText() == "MemRead Prefetch=4L")
	  bit = 4;
     else if(offsetComboBox->currentText() == "MemRead Line Prefetch=8L")
	  bit = 6;
     else if(offsetComboBox->currentText() == "MemRead Mul Prefetch=16L")
	  bit = 0;

     if(bit < 8)
     {
	  if(set_bit)
	  {
	       *u8value = SG_SET_BIT(*u8value, bit);
	       bit++;
	       
	       if(offsetComboBox->currentText() == "MemRead Prefetch=4L")
		    *u8value = SG_CLEAR_BIT(*u8value, bit );
	       else
		    *u8value = SG_SET_BIT(*u8value, bit );
	  }
	  else
	  {
	       *u8value = SG_CLEAR_BIT(*u8value, bit);
	       bit++;
	       *u8value = SG_CLEAR_BIT(*u8value, bit );
	  }
	  return SG_SUCCESS;
     }
     
     if(offsetComboBox->currentText() == "MemRead Prefetch=2L")
	  bit = 4;
     else if(offsetComboBox->currentText() == "MemRead Line Prefetch=2L")
	  bit = 6;
     else if(offsetComboBox->currentText() == "MemRead Mul Prefetch=4L")
	  bit = 0;
     
    *u8value = SG_CLEAR_BIT(*u8value, bit);
     bit++;
     
     if(set_bit)
	  return  SG_SET_BIT(*u8value, bit );
     else
	  return  SG_CLEAR_BIT(*u8value, bit );
}
SetClearBitWindow::~SetClearBitWindow()
{}

/////////////////////////////////////////////////////////////////////

/*
 */
