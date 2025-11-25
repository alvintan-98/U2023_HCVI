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
 * @(#)$RCSfile: cmdsrom.cpp,v $ $Revision: 1.54.2.37.2.28 $ (StarGen) $Date: 2004/01/09 19:31:53 $
 */

#include <qapplication.h>
#include <qaccel.h>
#include <qdir.h>

#include "cmdline.h" 

extern QString show_FID(U32 fid1);
extern QString showVersion(int version);
extern QString comp_date;
extern U32  sg_starview_version;
extern bool sg_isDriverOpen;
extern bool sg_isAgentOpen;



QWaitCondition waitCondition;

LogFile::LogFile(QString logFileName)
{
     log_file = new QFile(logFileName);
}
LogFile::~LogFile()
{
     if(log_file != NULL)
     {
	  log_file->close();
	  delete log_file;
	  log_file = NULL;
     }
}
//-------------------------------------------------------------------SvCommandLine::

//////////////////////////////  comline file  /////////////////////////
void SvCommandLine::initCommands()
{
     if(cmds != 0) return;

     cmds  = new Commands();
     CHECK_PTR( cmds );	
     cmds->setAutoDelete( true ); 
 
     if ( QFile::exists(".commandhistory") ) { 
	  QFile f(".commandhistory");
	  if ( f.open( IO_ReadOnly) ) {
	       QTextStream ts( &f );
	       
	       while ( (!ts.eof()) )      // until end of file...
	       {
		    cmds->resize(numCommand()+1);		 
		    cmds->insert(numCommand(), new QString(ts.readLine()));
		    cmdNum = numCommand();
	       }
	       f.close();
	       if ( num_comm_in_hist < numCommand() )
		    num_comm_in_hist = numCommand();
	  }
     }      
}
/////////////////////////////////////////////////////////////////////////SvCommandLine::
SvCommandLine::SvCommandLine( QWidget* parent,  const char* name)
     : QMultiLineEdit( parent, name )
{
     c_move      = false;
     isDone      = false;
     debug_on    = false;
     cmd_found   = false;
     num_reg_on  = false;
     c_inCommand = false;
 
     returnPressed = false;
     controlPressed = false;
     isExecutingLoop = false;
     isExecutingSrom = false;
     isExecutingFlash = false; 
     isExecutingGoback = false;

     marked_text = "";
     line   = 0;
     col    = 0;
     cmdNum = 0;
     num_comm_in_hist = 30;
     logFile = NULL;

     //from iodevice
     m_fid    = 0;
     m_value  = 0;
     m_reg_offset = 0;
     m_fabric_version = 0;
     m_path_list_entries = 0;
     m_turn_path = (U32)(-1);

     lnode = 0;

     node  = 0; 
     reg   = 0;
     conn  = 0;
     cmds  = 0;
     param = 0;
     blink = 0;
     flash = 0;    
     
     loopTimer = new QTimer( this );  
     flashTimer = new QTimer( this );  
     setAlignment(Qt::AlignLeft);
     setEnabled (true);

     this->setFont( QFont( "courier", 11, QFont::Normal ) ); 

     setFocusPolicy(QWidget::StrongFocus); 

     setMouseTracking(true);
     insertLine(">> ");

#if 0
     QAccel *a = new QAccel( this);        // create accels for myWindow
     a->connectItem( a->insertItem(ALT + Key_Up), // adds ALT + Key_Up accelerator
                     this,                  // to resize SvCommandLine up
                     SLOT(windowUp()) );        
     a->connectItem( a->insertItem(ALT + Key_Down), // adds ALT + Key_Down accelerator
                     this,                  // to resize SvCommandLine down
                     SLOT(windowDown()) );        
#endif   
     connect( this, SIGNAL(height_Changed_signal()),
	      parent, SLOT(zoomDefault()));
 
     m_open();
}
//-------------------------------------------------------------------~SvCommandLine::-
SvCommandLine::~SvCommandLine()
{
     m_close();
}
//-------------------------------------------------------------------getStringLine-
QString * SvCommandLine::getStringLine(int line)
{
     return getString( line );
}
//-------------------------------------------------------------------getParameter-
const QString SvCommandLine::getParameter(int i)
{
     return *(param->at(i));
}
//-------------------------------------------------------------------getParameter-
const QString SvCommandLine::getCommand(int i)
{
     return *(cmds->at(i));
}
//-------------------------------------------------------------------numParameters-
int SvCommandLine::numParameters()
{
     return param->count();
}
//-------------------------------------------------------------------numParameters-
int SvCommandLine::numCommand()
{
     return cmds->count();
}
bool SvCommandLine::isSwitch(const QString parameter)
{
     if (parameter == "")
          return false;
     
     // switches must non-empty
     // must have at least one character after the '-'
     int len = parameter.length();
     if (len <= 1) {
          return false;
     }     
     // switches always start with '-'
     if (parameter[0] == "-"){ 
          // allow negative numbers as arguments.
          // ie., don't count them as switches
	  bool ok;
	  parameter.toInt(&ok, 10);
          return (!ok);	  
     }
     else {
          return false;
     }
}
const QString SvCommandLine::getArgument(const QString Switch, int iIdx)
{
     for(int num = 0; num < numParameters(); num++)
     {
	  if( Switch == getParameter(num) )
	       if( num + iIdx + 1 < numParameters() )
	       {
		    for(int i = 0; i <= iIdx; i++)
		    {		     
			 if(isSwitch(getParameter(num + i + 1)))    
			      return "";
		    }
		    return getParameter(num + iIdx + 1);
	       }
     }
     return "";
}
//-------------------------------------------------------------------setParameters-
void SvCommandLine::setParameters() //of command lane
{
     QString  s;
     initCommands();

     getCursorPosition( &line, &col );

     s = textLine( line );   
     s = s.right( s.length() - 3 ); 
     QRegExp r("[^;, \t]");
     if( r.find(s, 0) == -1 )
	  s = " ";
     if( s != " " )
     {	 
	  cmds->resize(numCommand()+1);		 
	  cmds->insert(numCommand(), new QString(s));
	  cmdNum = numCommand()-1;
	  s = getCommand( numCommand()-1 );	
     } 
     lastCmmand = s;
     parseParameters( s );
}
//------------------------------------------------------------------parseParameters
void SvCommandLine::parseParameters( QString  s )
{
     int i = 0;
     QString  temp = " ";
     
     if(param == 0)
     {
	  param = new Parameters(1);
	  CHECK_PTR( param );
	  param->setAutoDelete( true );  
     }
     s.replace( QRegExp( "[;, \t]+"), " " ); 
      
     QTextIStream iStream ( &s );
           
     while( !iStream.atEnd() )
     {	
	  param->resize(i+1);
	
	  iStream >> temp;    
	  param->insert( i, new QString(temp) );    
	  	    
	  i++;	  
     }    
}
//---------------------------------------------------readScript( const char *fleName )
void SvCommandLine::readScript( const char *fleName )
{
     QDir d = QDir::current(); 
     if(!d.exists(fleName)) 
	  d.cd("scripts");
     QFile f( (const char *)d.filePath(fleName) );
     if ( !f.open( IO_ReadOnly ) )
     {
	  insertLine(QString("Can't open \"%1\" file.").arg(fleName));
	  return;
     }
     QTextStream t(&f);
     while ( !t.eof() ) {
	  QString s = t.readLine();

	  QRegExp r("[^;, \t]");
	  if( r.find(s, 0) == -1  || s == "")continue;

	  if( s != " " )
	  {	 
	     cmds->resize(numCommand()+1);		 
	     cmds->insert(numCommand(), new QString(s));
	     cmdNum = numCommand()-1;
	     s = getCommand( numCommand()-1 );	
	  } 
	  lastCmmand = s;
	  parseParameters( s );

	  if ( (getParameter( 0 ) == "#") || (getParameter( 0 ) == "//") )
	       insertLine( s );
	  else
	       insertLine( "executing command: " + s );

	  if(numParameters() > 0)
	       processComLine();
	  insertLine("");
     }
     f.close();    
}
//------------------------------------------------------------------load-
void SvCommandLine::load( const char *flefabricLabel )
{
     QDir d = QDir::current(); 
     if(!d.exists(flefabricLabel))
	  d.cd("scripts");

     QFile f1(  (const char *)d.filePath(flefabricLabel) );
     if ( !f1.open( IO_ReadOnly ) )
     {
	  insertLine(QString("Can't open \"%1\" file.").arg(flefabricLabel));
	  return;
     }
     setAutoUpdate( FALSE );

     QTextStream t1(&f1);
     while ( !t1.eof() ) {
	  append( t1.readLine() );
     }
     f1.close();

     setAutoUpdate( TRUE );
     repaint();
     setEdited( FALSE );
     setCaption( flefabricLabel );
     insertLine(QString("Loaded document %1").arg(flefabricLabel));
}
//----------------------------------------------------------------SvCommandLine::save
void SvCommandLine::saveText ( QString flename)
{
     QFile f( flename );
     if ( !f.open( IO_WriteOnly | IO_Translate) ) {
	  insertLine( QString("Could not write to %1").arg(flename),
		      2000 );
	  return;
     }
     QTextStream t( &f );
     t << text();
     f.close();

     setEdited( FALSE );

     setCaption( flename );

     insertLine( QString("Text is saved in the File %1 ").arg( flename ), 2000 );
}
//------------------------------------------------------------------printParameters-
void SvCommandLine::printParameters()
{
     for(int i = 0; i < numParameters(); i++)
     {
	  insertLine( getParameter( i ) );
     }
     insertLine
	  ( QString("We have %1 parameters.").arg( numParameters() ) );
}
//-------------------------------------------------------------------mousePressEvent-   
void SvCommandLine::mousePressEvent( QMouseEvent * e  )
{          
     if(isExecutingFlash || isExecutingLoop)	
     {	  
	  setReadOnly(true); 
	  return;
     }
     setEchoMode( Normal);
     if( e->button() & RightButton || e->button() & MidButton)
     {		
	  getCursorPosition( &line, &col );
             
	  if(line < numLines()) line = numLines();
      
	  if(col < 3) col = 3;

	  setCursorPosition( line, col);

	  insert( (const char *)marked_text );
	  return;
     }       
     setReadOnly(true);
     point = QPoint( e->pos());
           
     if(  e->pos().y() < 10 && e->pos().y() > -10 )
     {
	  c_move = true; 
	  setCursor( sizeVerCursor );
     }
     else
	  QMultiLineEdit::mousePressEvent( e );
     m_height = height();
}
//----------------------------------------------------------------windowUp()
void SvCommandLine::windowUp() //resize CommandLine up
{
     if(height() < 550) 
	  setFixedHeight( height() + 15 );	
}
void SvCommandLine::windowDown() //resize CommandLine down
{
     if( height() >152) 
	  setFixedHeight( height() - 15 );	
}
//-------------------------------------------------------------------mouseMoveEvent- 
void SvCommandLine::mouseMoveEvent( QMouseEvent * e )
{       
     if(  e->pos().y() < 10 && e->pos().y() > -10 )
     {	
	  setCursor( sizeVerCursor );
     }
     else
     {
	  if(!c_move)
	       setCursor( arrowCursor );	
     }     
//-----------------------------------------------------------------------------
     if(  e->pos().y() > 3 || e->pos().y() < -3 )
     {
	  if( c_move && (e->state())) 
	  {
	       if(  e->pos().y() < 45 && e->pos().y() > -45 )
	       {
		    int size = height() - e->pos().y();

		    if( size > 138 && size < 567 )
			 setFixedHeight( size );	
	       }
	  }     	    	       
     }
     QMultiLineEdit::mouseMoveEvent( e );
}//-------------------------------------------------------------end mouseMoveEvent
//-------------------------------------------------------------------mouseReleaseEvent 
void SvCommandLine::mouseReleaseEvent( QMouseEvent * e )
{ 
     if(isExecutingFlash || isExecutingLoop)	
     {	  
	  setReadOnly(true); 
	  return;
     }     
     if( e->button() & MidButton)
	  return;
     QMultiLineEdit::mouseReleaseEvent( e );

     if( hasMarkedText() )
     {
	  marked_text = markedText();
	  getCursorPosition( &line, &col );
	  setCursorPosition( line, col , true); 
     }
     setReadOnly(false);
      
     if( c_move)
	  repaint(false);
     c_move = false;
     setFocus();
     if(m_height != height())
     {
	  emit height_Changed_signal();
     }
}
//-------------------------------------------------------------------readFile-
void SvCommandLine::readFile(QString flename, int w)
{
     QFile f(flename);
     if ( !f.open(IO_ReadOnly) ) {    // file NOT opened successfully	  
	  qWarning(QString("Could not write to %1").arg(flename));
	  return;
     }
     QTextStream t( &f );        // use a text stream
     QString  s;

     setMaxLength(14*w+3);

     while ( !t.eof() ) {        // until end of file...
	  s = t.readLine();       // line of text excluding '\n'
	    
	  insertLine((const char *)s);
	  s = "";
     }
     insertLine("");	
 
     f.close();    
}	
//------------------------------------------------------------View::iocall() test
void SvCommandLine::cursor_back()
{    
     if(sg_isAgentOpen && client)
	  if(client->m_flush()== SG_ERROR)
	       qWarning("can't flush");
     setFocus(); 
     append( ">> ");	   
     line = numLines();	  
     setCursorPosition(line, 3, false);
     setReadOnly(false);
     end();
     returnPressed = true;
     repaint();
}
void SvCommandLine::keyReleaseEvent( QKeyEvent * e )
{
     QMultiLineEdit::keyReleaseEvent( e );   
     const int choice = e->key(); 
   
     switch ( choice ) {

     case Key_Alt:
	  
	  if(m_height != height())
	  {
	       emit height_Changed_signal();
	  }
     }
}
void SvCommandLine::quitLoopCommand()
{
     if(!loopTimer->isActive())
     {
	  QTimer::singleShot( 3, this, SLOT(stopLoopCommand()) ); 
	  return;	  
     }	  
     loopTimer->stop();
     loopTimer->disconnect( this );
     if(isExecutingLoop)
     {
	  delete reg;
	  reg = 0;
     }
     isExecutingLoop = false;  
     isExecutingGoback = false;
     cursor_back();	
}
void SvCommandLine::stopLoopCommand()
{
     if(!loopTimer->isActive())
     {
	  QTimer::singleShot( 2, this, SLOT(quitLoopCommand()) ); 
	  return;	  
     }	  
     loopTimer->stop();
     loopTimer->disconnect( this );
     if(isExecutingLoop)
     {
	  delete reg;
	  reg = 0;
     }
     isExecutingLoop = false;    
     isExecutingGoback = false;
     cursor_back();	
}
//----------------------------------------------------------------kbhit()
bool SvCommandLine::kbhit()
{
     if(c_inCommand)
     {
	  c_inCommand = false;
          return true;
     }
     return false;
}
//-------------------------------------------------------------------keyPressEvent-
void SvCommandLine::keyPressEvent( QKeyEvent * e )
{    
     if( isHidden() ) return;
     setFocus();
     setReadOnly(false);                
     c_inCommand = true;
     if(isExecutingLoop || isExecutingGoback)	//for loop_command
     {
	  stopLoopCommand();
	  return;
     }   
     if(blink)	//for blink_command
     {
	  stop_blink_command();
	   return;
     }  
     const int choice = e->key(); 

     if(choice != Key_Control && !(choice == Key_C && controlPressed))
     {
     	  getCursorPosition( &line, &col );
	  if( line < numLines())
	  {
	       line = numLines();
	       if(col < 3) col = 3;
		
	       setCursorPosition( line, col , false); 
	  }
     }
     if(choice == Key_Control )
	  controlPressed=true;
     else
	  controlPressed=false;
   
     switch ( choice ) {
//------------------------------------------------------
     case Key_Left :	
     case Key_Backspace :	

	  getCursorPosition( &line, &col );
	  if ( col > 3 )
	       QMultiLineEdit::keyPressEvent( e );
	  else
	  {
	       e->ignore();
	       setFocus();	      
	       return;
	  }
	  break;
//------------------------------------------------------Key_Return
     case Key_Return :
	  if(sg_isAgentOpen && client)
	  {
	       if(client && client->m_flush()== SG_ERROR)
		    qWarning("can't flush");
	       clearFocus();  
	  }
	  setReadOnly(true);
	  setParameters();	   
	  processComLine();

	  if(isExecutingFlash || isExecutingLoop || isExecutingGoback || blink)	
	  {	       	        
	       break;
	  }	 
	  if(!isExecutingFlash)
	       cursor_back();
	  break;
//------------------------------------------------------Key_Up
     case Key_Up :	  
	  if(cmds == 0)
	  {
	       e->ignore();
	       setFocus();
	       end();
	       return;
	  }
//------------------------------------------------------
	  if (cmdNum >= 0)
	  {
	       setAutoUpdate( FALSE );
	       line = numLines();
	      
	       if (line > 0 && numCommand() > 0)	    
		    removeLine(line-1);  
 
	       if (cmdNum > 0 && (returnPressed == false))
	       {		  
		    --cmdNum;
	       }
	       returnPressed=false;

	       if(numCommand() > 0 && (cmdNum <= numCommand()-1))
		    insertLine(">> "+ getCommand( cmdNum ));	
	       setAutoUpdate( TRUE );
	       repaint();	
	       setCursorPosition( line, 3);
	  }
	  setFocus();	  
	  end();
	   if(height() < 550) 
		m_height = height();
	  break;
//------------------------------------------------------Key_Down
     case Key_Down :		
	  if(cmds == 0)
	  {
	       e->ignore();
	       setFocus();
	       end();
	       return;
	  }
//------------------------------------------------------
	  if (cmdNum < numCommand()-1)
	  {
	       setAutoUpdate( FALSE );
	       line = numLines();
	       removeLine(line-1);

	       if (returnPressed == false)
		    ++cmdNum;
	       returnPressed=false;
	       insertLine(">> "+ getCommand( cmdNum ));	
	       setAutoUpdate( TRUE );
	       repaint(false);	       	            
	       setCursorPosition( line, 3);
	  }		  
	  setFocus();
	  end();
	  m_height = height();
	  break;
//---------------------------------------Key_A
     case Key_A  : 
     case Key_B  :
     case Key_Z  : 
	  QMultiLineEdit::keyPressEvent( e );

	  getCursorPosition( &line, &col );
       
	  if(col < 3) col = 3;

	  setCursorPosition( line, col);
	  break;

     case Key_V  :
      	 
	  getCursorPosition( &line, &col );
             
	  if(line < numLines()) line = numLines();
      
	  if(col < 3) col = 3;

	  setCursorPosition( line, col);
	  QMultiLineEdit::keyPressEvent( e );
	  break;
	       
//------------------------------------------------------
     default:
     {	   
	  if(isExecutingFlash || isExecutingSrom)	
	  {	       
	       setReadOnly(true); 
	       break;
	  }
	  QMultiLineEdit::keyPressEvent( e );
     }	   
     }
} 
//---------------------------------------------------------execute_goback() 
int SvCommandLine::execute_goback() 
{
     int size = numOfCommands;
     int com_number = size - numGoback;

     for (; com_number < size; com_number++) 
     {
	  QString s =  getCommand( com_number );	
	  QRegExp r("[^;, \t]");
	  if( r.find(s, 0) == -1 || s == "" )continue;
	  
	  lastCmmand = s;
	  parseParameters( s );
	  if ( (getParameter( 0 ) == "#") || (getParameter( 0 ) == "//") )
	       insertLine( s );
	  else
	       insertLine( "executing command: " + s );
	  if(getParameter( 0 ) == "goback" || getParameter( 0 ) == "load" || 
	     getParameter( 0 ) == "lo")continue;
	  if(numParameters() > 0)
	       processComLine();
	  insertLine("");
     }
     return SG_SUCCESS;
}     
//////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------processComLine
void SvCommandLine::processComLine()
{   
     bool ok;    
//-------------------------------------------------------   --------- "conn"
     if ((getParameter( 0 ) == "co")||(getParameter( 0 ) == "conn"))
     {
	  conn_command();
	  cmd_found = true;
     }
//---------------------------------------------------------------------"graph" 
     if ((getParameter( 0 ) == "gr")||(getParameter( 0 ) == "graph"))
     {
	  graph_command();
	  cmd_found = true;
     }
//---------------------------------------------------------------------"mcast" 
     if ((getParameter( 0 ) == "mc")||(getParameter( 0 ) == "mcast"))
     {
	  mcast_command();
	  cmd_found = true;
     }
//--------------------------------------------------------------------"elp" 
     if (getParameter( 0 ) == "elp")
     {
	  elp_command();
	  cmd_found = true;
     }
//---------------------------------------------------------------------"leds" 
     if (getParameter( 0 ) == "leds")
     {
	  blink_command();
	  cmd_found = true;
     }
//---------------------------------------------------------------------"reg    
     if ((getParameter( 0 ) == "reg")||(getParameter( 0 ) == "register"))
     {
	  reg_command();
	  cmd_found = true;
     }
//----------------------------------------------------------------- "flash"
     if (getParameter( 0 ) == "flash") 
     {
	  isExecutingFlash = true;
	  flash_command();
	  cmd_found = true;
     }
//-------------------------------------------------------------------"srom"  
     if (getParameter( 0 ) == "srom") 
     {	
	  isExecutingSrom = true;
	  srom_command();
	  cmd_found = true;
     }

//------------------------------------------------------------------  "loop"
     if (getParameter( 0 ) == "loop")
     {
	  isExecutingLoop = true;
	  loop_command();
	  cmd_found = true;
     }
//-------------------------------------------------------------------"clear"
     if((getParameter( 0 ) == "c")||(getParameter( 0 ) == "clear") )
     {
	  if(numParameters() == 1)
	  {
	       clear();
	       cmd_found = true;
	  }
     }
//----------------------------------------------------------------------"#"
     if ((getParameter( 0 ) == "#")||(getParameter( 0 ) == "//"))
     {
	  cmd_found = true;
     }
//----------------------------------------------------------------save"
     if ((getParameter( 0 ) == "save")||(getParameter( 0 ) == "sa"))
     {
	  if (numParameters() > 1)
	       saveText ( getParameter( 1 ));
	  else
	       saveText();

	  cmd_found = true;
     }
//-------------------------------------------------------------------"script" 
     if ((getParameter( 0 ) == "lo") || (getParameter( 0 ) == "load"))
     {
	  if (numParameters() != 2)
	  {
	       insertLine("usage: [sc]ript ([lo]ad) filename.ext or filename[.txt]");
	  }
	  else 
	  {
	       QString scpt = getParameter( 1 );
	       QRegExp r("\\.");               // matches  point
	       
	       if( r.find( getParameter( 1 ), 0) == -1 )		 
		    scpt = getParameter( 1 ) + ".txt";
		   
	       readScript( scpt );
	  }	      
	  cmd_found = true;
     }     
//--------------------------------------------------------------------------"show"
     if ((getParameter( 0 ) == "sh")||(getParameter( 0 ) == "show"))
     {
	  if (numParameters() != 2)
	  {
	       insertLine("usage: [sh]ow filename.ext or filename[.txt]");
	  }
	  else 
	  {
	       QString sct = getParameter( 1 );
	       QRegExp r("\\.");               // matches  point
	       
	       if( r.find( getParameter( 1 ), 0) == -1 )
		    sct = getParameter( 1 ) + ".txt";	     

	       load( sct );
	  }
	  cmd_found = true;
     }
//---------------------------------------------------------------------"goback"

     if (getParameter( 0 ) == "goback") 
     {
	  int num_parameters = numParameters();
	  if (num_parameters == 1) {
	       insertLine("usage: goback lines [iterations] ");
	  }
	  else 
	  {
	       int iter = 0;
	       numGoback = getParameter( 1 ).toInt(&ok, 10);
	       numOfCommands = numCommand() - 1;
		    
	       if (numOfCommands < numGoback) {
		    insertLine(QString("%1").sprintf
			       ("goback: not enough history to go back %d",
				numGoback));
	       }
	       else 
	       {
		    isExecutingGoback = true;
		    if (num_parameters == 3) 
		    {
			 iter = getParameter( 2 ).toInt(&ok, 10);
			 for (int f = 0; f < iter; f++) 
			      execute_goback();
		    }
		    else
		    {			  
			 execute_goback();
		    }
		    isExecutingGoback = false;
	       }
	  }
	  cmd_found = true;
	  return;
     }	
//---------------------------------------------------------------------"history"
     if ((getParameter( 0 ) == "history") || 
	 (getParameter( 0 ) == "his") || (getParameter( 0 ) == "!")) 
     {
	  int size = numCommand() - 1;
	  int back = size;
	  if (numParameters() == 2) 		    
	       back = getParameter( 1 ).toInt(&ok, 10);	             
	  insertLine(QString("%1").sprintf("history stack size %d",size));
	  for (int c= size - back; c < size; c++) {
	       insertLine(QString("%1").sprintf(" h.%d: ", c) + getCommand(c) );
	  }
	  cmd_found = true;
     }	     
//--------------------------------------------------------------------closeAgent 
     if ((getParameter( 0 ) == "close_agent")) 
     {
	  cmd_found = true;
          if( !sg_isDriverOpen ){
               insertLine("StarView failed to open connection with the driver.");
               return;
          } 
	  if(sg_isAgentOpen && client)
	       client->m_close_server_svagent();
	  else
	  {
               insertLine("StarView not connected to the svagent.");
               return;
	  }
     }	     
//------------------------------------------------------------------------"f2h" 
     if (getParameter( 0 ) == "f2h")
     {
	  sg_fid_t fid = 1;
	
	  if ((numParameters() == 1) ||
	      (getParameter( 1 ) == "-h")||(getParameter( 1 ) == "help"))
	  {
	       insertLine("usage: f2h fid(f), fid to hex convert");
	       return;
	  }
	  else 
	  {
	       if (ParseFID(getParameter( 1 ),&fid) != MSG_SUCCESS) {
		    insertLine( QString("Error: bad FID %1").arg( 
			 (const char *)getParameter( 1 )));
	       }
	       else {
		    insertLine( QString("%1").sprintf("fid: 0x%08X\n",fid));
	       }
	  }
	  cmd_found = true;
     }
//-----------------------------------------------------------------------"f2f"    
     if (getParameter( 0 ) == "h2f")
     {
	  if ((numParameters() == 1) || 
	      (getParameter( 1 ) == "-h")||(getParameter( 1 ) == "help"))
	  {
	       insertLine("usage: h2f hex_fid(x), hex to fid convert");
	       return;
	  }
	  else {
	       U32 fid = getParameter( 1 ).toUInt(&ok, 16);
	       insertLine( QString( "fid: %1").arg( (const char *)show_FID(fid))); 
	  }
	  cmd_found = true;
     }
////////////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------ "log"
     if (getParameter( 0 ) == "log")
     {
	  QString log_file_name;
	  if (numParameters() == 2) {
	       log_file_name = getParameter( 1 );
	  }
	  else {
#if (defined(_WIN32) || defined(_WS_WIN_))
	       log_file_name = "c:\\debug.log";
#else//use _WS_X11_ for X11 and _WS_QWS_ for Embedded platform
	       log_file_name = "debug_log";
	       insertLine("in the current dir.");
#endif
	  }
	  insertLine(QString("opening log file %1").arg(log_file_name));
	  logFile = new LogFile(log_file_name);
	  if ( !logFile->log_file->open( IO_WriteOnly | IO_Translate ))
	  {		
	       insertLine(QString("Unable to open file %1").arg(log_file_name));	
	       delete logFile;
	       logFile = NULL;
	  }
	  logFile->text_lendth = text().length();
	  cmd_found = true;
     }
//----------------------------------------------------------------- "unlog"
     if (getParameter( 0 ) == "unlog") 
     {      
	  if( logFile != NULL)			
	  {
	       if( logFile->log_file != NULL)	
	       {
		    QTextStream t( logFile->log_file );
		    t << text().right(text().length() - logFile->text_lendth);
	       }
	       delete logFile;
	       logFile = NULL;
	  }
	  cmd_found = true;
     }
//-------------------------------------------------------------------"num_com" 
     if (getParameter( 0 ) == "num_command")
     {
	  if (numParameters() != 2)
	  {
	       insertLine("usage: num_com_in_hist  num_com(d)");
	       return;
	  }
	  num_comm_in_hist = getParameter( 1 ).toUInt(&ok, 10);
	  cmd_found = true;
     }
//---------------------------------------------------------------------- "help"
     if ((getParameter( 0 ) == "h")||(getParameter( 0 ) == "help")) {
	  char *hStrings[] = {"StarView Help\n",
			      "Help Commands",
			      "reg[ister]...access registers space contents",   
			      "loop.........loop specified command repeatedly",
			      "elp..........access registers using ELP mechanism", 
			      "leds.........find a component and repeatedly cycle its link LEDs",
			      "co[nn].......send connection object commands", 
			      "gr[aph]......send graph object commands",     
			      "mc[ast]......send multicast commands",     
			      "wait.........wait command",
			      "time.........time command",
			      "goback.......goback command",
			      "his[tory]....history command", 
			      "f2h..........convert fid format to hex",       
			      "h2f..........convert hex to fid format",       
			      "srom.........update SROM contents",  
			      "flash........update Flash ROM contents", 
			      "sa[ve].......save text to a file",
			      "log..........enable log file",                
			      "unlog........disable log file",                
			      "v[er]........display StarView  version", 
			      "sh[ow].......load the file",                   
			      "c[lear]......clear display",                  
			      "p[rint]......print parameters",               
			      "lo[ad].......read and execute script", 
			      "close_agent..close svagent on the server",    
			      "debug_on.....enable to show fid format",    
			      "debug_off....disable to show fid format",   
			      "num_command..num command in the history",
			      "e[xit].......exit StarView",             
			      "For more help on the command type command name",
			      "NULL"};
               
	  for (int i=0;hStrings[i] != NULL;i++) 
	  {
	       insertLine(hStrings[i]);
	  }
	  cmd_found = true;
     }
//-----------------------------------------------------------------"debug_on" 
     if ((getParameter( 0 ) == "_on")||(getParameter( 0 ) == "debug_on"))
     {
	  debug_on  = true;
	  cmd_found = true;
     }
//---------------------------------------------------------------"debug_off" 
     if ((getParameter( 0 ) == "_off")||(getParameter( 0 ) == "debug_off"))
     {
	  debug_on  = false;
	  cmd_found = true;
     }
//------------------------------------------------------------"time" 
     if (getParameter( 0 )  == "time")
     {	      
	  insertLine( "time: " + QTime::currentTime().toString() );
	  cmd_found = true;
     }
//------------------------------------------------------------"wait" 
     if (getParameter( 0 ) == "wait")
     {
	  if (numParameters() != 2)
	  {
	       insertLine("usage: wait  sec(d)");
	       return;
	  }
	  unsigned int y = getParameter( 1 ).toUInt(&ok, 10);
	  waitCondition.wait(y*1000);
	  cmd_found = true;
     }
//-------------------------------------------------------------------"ver" 
     
     if ((getParameter( 0 ) == "v")||(getParameter( 0 ) == "ver"))
     {	
	insertLine("StarView Version: " + showVersion(sg_starview_version) + 
		    QString("Updated on: ") + comp_date);
	  cmd_found = true;
     }
//--------------------------------------------------------------------"print"
     if ((getParameter( 0 ) == "p")||(getParameter( 0 ) == "print") )
     {
	  printParameters();
	  insertLine(getArgument("-srcfid", 0));
	  insertLine(getArgument("-dstfid", 0));
	  insertLine(getArgument("-handle", 0));
	  insertLine(getArgument("-value", 0));
	  insertLine(getArgument("-value", 1));
	  cmd_found = true;
     }
//---------------------------------------------------------------------"exit"
     if ((getParameter( 0 ) == "e")||(getParameter( 0 ) == "exit") )
     {
	  QApplication::exit();
	  cmd_found = true;
     }
//-----------------------------------------------------------------------"rt"  
     if (getParameter( 0 ) == "rt") {

	  for (int x=0;x<25;x++) {
	       insertLine(QString("hello %1\r").arg(x,8,16));
	  }
	  cmd_found = true;      
     }
#if 0
//---------------------------------------------------------------"num_reg_on" 
     if ((getParameter( 0 ) == "reg_on")||(getParameter( 0 ) == "num_reg_on"))
     {	  
	num_reg_on  = true;
	cmd_found = true;
     }
//--------------------------------------------------------------"dnum_reg_off" 
     if ((getParameter( 0 ) == "reg_off")||(getParameter( 0 ) == "num_reg_off"))
     {	  
	num_reg_on  = false;
	cmd_found = true;
     }
//----------------------------------------------------------------- "quit" 
     if ((getParameter( 0 ) == "q")||(getParameter( 0 ) == "quit"))
     {	        
	hide();
	cmd_found = true;
     }	 
#endif
//---------------------------------------------------------------------------      
     // accept the case when there is just a CR
     if (getParameter( 0 ) == "" || getParameter( 0 ) == " ") cmd_found = true;
          
     if (!cmd_found)  
     {	
	  insertLine( QString("warning: unknown command:  \"%1\" ").arg( 
	       (const char*) getParameter( 0 )));	
     }
     cmd_found = false;
}
//---------------------------------------------------------end processComLine

U32 rom_size = 8192;
U32 spc_offset = 0;
U32 csr_offset = 0;
U32 rom_control = 0;
U32 rom_address = 0;
U32 rom_data = 0;

//------------------------------------------------------------flash_command()
void SvCommandLine::flash_command()
{
     FILE *file;
     QString wr;
    
     insertLine("Flash ROM updater");
     if (numParameters() != 3) {
          insertLine("usage: flash fid(f) file.ext");
	  isExecutingFlash = false;
          return;
     }     
     if( !sg_isDriverOpen ){
          insertLine("StarView failed to open connection with the driver.");
	  isExecutingFlash = false;
          return;
     }     
     /* parse all the arguments */
     /* parse filename */

     if (ParseFID(getParameter(1),&m_fid) != MSG_SUCCESS) {
          insertLine(wr.sprintf("Error: bad FID %s",
                                (const char *)getParameter(1)));
          isExecutingFlash = false;
          return;
     }          
     file = fopen(getParameter(2),"rb");
     
     /* make sure we can open it */
     if (file == NULL) {
          insertLine(wr.sprintf("Unable to open file %s",(const char*)getParameter(2)));
	  isExecutingFlash = false;
          return;
     }     
     flash = new rom_info_t;
     /* fill in flash structure */
     memset(flash, 0, sizeof(rom_info_t));

     flash->file_name            = NULL;
     flash->image_bytes          = 0;
     flash->flags                = 0;
     flash->block_size           = FROM_DEFAULT_BLOCK_SIZE;
     flash->total_blocks         = FROM_DEFAULT_TOTAL_BLOCKS;
     flash->base_address         = FROM_DEFAULT_START_ADDRESS;
     
     /* get file specifics */
     fseek(file, (long)0, SEEK_END);
     flash->image_bytes = (U32)ftell(file);
     fseek(file, (long)0, SEEK_SET);
     
     insertLine(wr.sprintf("image %s = %d bytes",(const char*)getParameter(2), flash->image_bytes));
     insertLine(wr.sprintf("flashing block %d",flash->base_address/flash->block_size));
     
     /* allocate enough space for the entire file */
     flash->image = new U8[flash->image_bytes];
     
     /* generate checksum */
     flash->image_checksum = 0;
     for (U32 i = 0;i < flash->image_bytes; i++) {
          flash->image[i] = fgetc(file);
          flash->image_checksum += flash->image[i];
     }
     fclose(file);
     flash->image_checksum &= 0xFF;
     insertLine(wr.sprintf("image loaded, checksum: 0x%02x", flash->image_checksum));
   
     spc_offset = 0;
     csr_offset = 0x4000;

     rom_control = AGATECFG + 0x58 + csr_offset;
     rom_address = AGATECFG + 0x5C + csr_offset;
     rom_data    = AGATECFG + 0x60 + csr_offset;

     m_create_new_sg_one_reg_ioctl(m_fid); // new reg
//------------------------------------------------------------- 
     char * dev_type; 
     int known_device = 0;
     dev_type = (char*) "Unknown";
     
     m_read_reg( spc_offset+0x0, &m_value, sizeof(U32) ); 
     if (m_value == STARGEN_ID)//srom.ven_id
     {
          m_read_reg( spc_offset+0x4, &m_value, sizeof(U32));    

          if (m_value == SG2010_ID) {//srom.dev_id
               dev_type = (char*) "SG2010";     
               known_device = 1;
          }
     }    
     if (!known_device) {
          insertLine(wr.sprintf(" %s device.",dev_type));        
          delete reg;
          reg = 0;
          delete[]flash->image;
          flash->image = 0;
	  delete flash;     
	  flash = 0;    
	  isExecutingFlash = false;
          return;
     }
//------------------------------------------------------------------
     m_value = FROM_ACC_TIME|FROM_STROBE;
     m_write_reg( rom_control, &m_value, sizeof(U32) );
     
     insertLine("reading ROM type");

     if(flash_read_vendor())
     {
          delete reg;
          reg = 0;
	  delete[]flash->image;
          flash->image = 0;
	  delete flash;     
	  flash = 0;    
	  isExecutingFlash = false;
	  return;
     }
     insertLine("erasing flash ROM");
     flash_erase();
}
//-------------------------------------------------------------------------
void SvCommandLine::flash_image()
{
     f_ptr = flash->image;

     line = numLines(); 
     count_adr = flash->base_address;
     connect( flashTimer, SIGNAL(timeout()), this,SLOT(flash_write_byte_timer()) );
     flashTimer->start( 1, true);   
}
//----------------------------------------------------------flash_write_byte_timer()
void SvCommandLine::flash_write_byte_timer()
{
   if(!flash)
   {
      insertLine("Can't update, flash == 0"); 
      if(reg)
          delete reg;                     
      reg = 0;  
      cursor_back();
      return;
   }
     int status;
     QString wr;

     if( count_adr < (flash->image_bytes + flash->base_address) )
     {
          for (U32 i = 0; i < 160; i++) 
          {
               status = flash_write_byte( count_adr, *f_ptr++);
               count_adr++;
               if (!(count_adr % 4096)) 
               {                    
                    removeLine(line);
                    insertLine(wr.sprintf("%d", count_adr / 4096), line);
               }          
               if (status) return;
          }
          flashTimer->start( 1, true); 
     }
     else
     {    
          flashTimer->stop();
          flashTimer->disconnect( this );         
          insertLine("done update");              
          delete reg;                     
          reg = 0;
          delete[]flash->image;          
          flash->image = 0;    
	  delete flash;     
	  flash = 0;    
	  isExecutingFlash = false; 
          cursor_back();
     }
}
//-------------------------------------------------------------------------
int SvCommandLine::flash_erase()
{
     count_adr = 0;
     flash->offset = FROM_DEFAULT_START_ADDRESS;
     connect( flashTimer, SIGNAL(timeout()), this,SLOT(flash_erase_block_timer()) );
     flashTimer->start( 1, true);  

     return 0;
}
//-------------------------------------------------------------flash_write_byte_timer()
void SvCommandLine::flash_erase_block_timer()
{
   if(!flash)
   {
      insertLine("Can't erase ROM, flash == 0");   
      if(reg)
	 delete reg;                     
      reg = 0;  
      cursor_back();
      return;
   }
   QString wr;

     if( count_adr < FROM_DEFAULT_TOTAL_BLOCKS )
     {   
          insertLine(wr.sprintf("erasing block %d",count_adr));

          if (flash_erase_block(flash->offset) != 0) 
          {
               flashTimer->stop();
               flashTimer->disconnect( this );  
               insertLine("Can't erase ROM");   
               delete reg;
	       reg = 0;
               delete[]flash->image;     
	       flash->image = 0;    
               delete flash;     
	       flash = 0;    
               cursor_back();
               return;
          }            
          flash->offset += FROM_DEFAULT_BLOCK_SIZE;
          count_adr++;
                  
          flashTimer->start( 33, true); 
     }
     else
     {    
          flashTimer->stop();
          flashTimer->disconnect( this );         
          insertLine("done erasing");   
          insertLine("updating flash ROM");
          flash_image();
     }
}
//-------------------------------------------------------------flash_erase_block
int SvCommandLine::flash_erase_block( U32 address)
{
     U8 status;        
     U32 r_address = address;

     setAddress(address, r_address);
        
     /* erase the flash block*/
     aruba_flash_write(address, FROM_ERASE_COMMAND);
     aruba_flash_write( address, FROM_ERASE_CONFIRM);

     /* poll on ready */
     while (!(aruba_flash_read(r_address) & FROM_READY));
    
     /* read status byte */
     status = aruba_flash_read( r_address);

     /* clear status */
     aruba_flash_write(address, FROM_CLEAR_STATUS);

     /* jam into read mode */
     aruba_flash_write( address, FROM_READ_ARRAY);
     
     return (status & (FROM_VPP_ERROR | FROM_CMD_SEQ_ERROR));
}
//--------------------------------------------------------setAddress
void SvCommandLine::setAddress(U32 &address, U32 &r_address)
{
     /* clean off the upper bits */
     address &= 0xFFFFFF;
     r_address &= 0xFFFFFF;
     /* set go and select bits */
     address = address | (ROM_START_BUSY_WRITE | FROM_SELECT | FROM_BYTE_MODE);
     r_address = r_address | (ROM_START_BUSY_READ | FROM_SELECT | FROM_BYTE_MODE);
}
//-------------------------------------------------------------------------
int SvCommandLine::flash_write_byte(U32 address, U8 data)
{
     U8 status, i;
     U32 r_address = address;

     setAddress(address, r_address);

     for (i = 0; i < FROM_MAX_WRITE_RETRYS; i++) 
     {
          /* write the flash */
          aruba_flash_write(address, FROM_WRITE_COMMAND);
          aruba_flash_write(address, data);

          /* poll on ready */
          while (!(aruba_flash_read( r_address) & FROM_READY));
          
          /* read status byte */
          status = aruba_flash_read(r_address);

          /* clear status */
          aruba_flash_write(address, FROM_CLEAR_STATUS);

          /* jam into read mode */
          aruba_flash_write(address, FROM_READ_ARRAY);

          if (status & FROM_VPP_ERROR) return 1;

          /* check for error, breakout if none */
          if ((status & FROM_WRITE_ERROR) == 0) break;
     } 
     if (i == FROM_MAX_WRITE_RETRYS) {
          insertLine("Error: maximum retries");
          return 1;
     }
     return 0;
}       
//-------------------------------------------------------------------------
U8 SvCommandLine::aruba_flash_read( U32 address)
{ 
     m_write_reg(rom_address, &address, sizeof(U32));
    
     read_in_loop_reg(rom_address, ROM_START_BUSY_READ, &address, sizeof(U32));

     m_read_reg( rom_data, &address, 1 );

     return (U8)address;
}
//------------------------------------------------ aruba_flash_write_timer()
void SvCommandLine::aruba_flash_read_timer()
{
     m_read_reg( rom_address, &m_value, sizeof(U32));
     if((m_value & ROM_DONE_MASK) == ROM_START_BUSY_READ)
     {
          flashTimer->stop();
          flashTimer->disconnect( this );
          insertLine("flashTimer->stop()");
     }
}
//-------------------------------------------------------------------------     
void SvCommandLine::aruba_flash_write(U32 address, U8 data)
{     
     /* put the data into the data register */
     m_write_reg(rom_data, (U32 *)(&data), 1);

     m_write_reg(rom_address, &address, sizeof(U32));

     // m_write_reg(ROM_ADDRESS);
     read_in_loop_reg(rom_address, ROM_START_BUSY_WRITE, &address, sizeof(U32));
}   
//------------------------------------------------ aruba_flash_write_timer()
void SvCommandLine::aruba_flash_write_timer()
{
     m_read_reg( rom_address, &m_value, sizeof(U32));
     if((m_value & ROM_DONE_MASK) == ROM_START_BUSY_WRITE)
     {
          flashTimer->stop();
          flashTimer->disconnect( this );
          insertLine("flashTimer->stop()");
     }
}
//-------------------------------------------------------------------
int SvCommandLine::flash_read_vendor()
{
     U8 vendor, dev_code, lock_status;
     U32 address = 0, r_address = 0;
     QString wr;
	
     setAddress(address, r_address);     
    
     /* jam into read mode */
     aruba_flash_write(address, FROM_READ_ARRAY);
     
     /* read vendor byte */
     aruba_flash_write( address, FROM_READ_ID_CODES);
     vendor = aruba_flash_read(r_address);

     /* read device code */
     aruba_flash_write( address, FROM_READ_ID_CODES);

     setAddress(address, r_address = 1);  
     dev_code = aruba_flash_read(r_address);
          
     /* read lock status byte */
     aruba_flash_write( address, FROM_READ_ID_CODES);

     setAddress(address, r_address = 2);  
     lock_status = aruba_flash_read(r_address);
     vendor = SWB(vendor);
     insertLine( wr.sprintf("Flash ROM vendor: 0x%02X", vendor));

     if(vendor != 0x89)
     {
	  insertLine( wr.sprintf("Wrong Flash ROM vendor: not 0x89"));
	  return 1;
     }
     /* jam into read mode */
     aruba_flash_write( address, FROM_READ_ARRAY);
     return 0;
}
///////////////////////////////////////////////////////////////////////////////
/*=========================================================*/
/* SROM command routines to update or dump the contents of */
/* the SROM device.                                        */
/*=========================================================*/
//------------------------------------------------------------srom_command()
void SvCommandLine::srom_command()
{
     rom_info_t srom;
     FILE *file = 0;
     U32 action = 0;     
     char *dev_type;
     U32 bad_alignment;
     int known_device = 0;
     QString wr;	

     insertLine("Serial ROM updater v0.03");
     if (numParameters() < 3) {
          insertLine(wr.sprintf("srom: default SROM size: %d bytes",rom_size));
          usage();
	  isExecutingSrom = false;
          return;
     }
     if( !sg_isDriverOpen ){
          insertLine("StarView failed to open connection with the driver.");
	  isExecutingSrom = false;
          return;
     }          
     if ((getParameter(1) == "-b")||(getParameter(1) == "-burn"  )) action = 1;
     if ((getParameter(1) == "-d")||(getParameter(1) == "-dump"  )) action = 2;
     if ((getParameter(1) == "-v")||(getParameter(1) == "-verify")) action = 3;
     if ((getParameter(1) == "-e")||(getParameter(1) == "-erase" )) action = 4;
     if ((getParameter(1) == "-s")||(getParameter(1) == "-size"  )) action = 5;
     
     if (action == 0 || ((action == 1 || action == 3) && numParameters() < 4)){
          usage();
	  isExecutingSrom = false;
          return;
     }
        
     if (action == 5) {
          bool ok;
          rom_size = getParameter(2).toUInt(&ok, 10);
          insertLine(wr.sprintf("srom: setting default SROM size to %d",rom_size));
	  isExecutingSrom = false;
          return;
     }
     else
     {
          if (ParseFID(getParameter(2),&m_fid) != MSG_SUCCESS) {
               insertLine(wr.sprintf("Error: bad FID %s",
                                     (const char *)getParameter(2)));  
	       isExecutingSrom = false;
               return;
          }     
     }     
     /* fill in srom structure */
     srom.image_bytes           = 0;
     srom.flags                 = 0;
     
     if ((action == 1) || (action == 3)) { 
          /* parse filename */
          file = fopen(getParameter(3),"rb");

          /* make sure we can open it */
          if (file == NULL) {
               insertLine(wr.sprintf("Unable to open file %s",
                                     (const char*)getParameter(3)));
	       isExecutingSrom = false;
               return;
          }       
          insertLine(wr.sprintf("Loading file %s",(const char*)getParameter(3)));
          /* get file specifics */
          fseek(file, (long)0, SEEK_END);
          srom.image_bytes = (U32)ftell(file);
          fseek(file, (long)0, SEEK_SET);
          // check if the type of image is binary, if not this 
          // means we have to parse ascii text for the image

          QRegExp r("bin"); 
          QRegExp br("BIN"); // matches  point
               
          if( r.find( getParameter( 3 ), 0) == -1 && br.find( getParameter( 3 ), 0) == -1)
          {
               /* allocate enough space for the entire file */
               srom.image = (PU8) malloc(srom.image_bytes);
               memset(srom.image, 0, srom.image_bytes);
   
               // we need to allow for user to use 256 character lines
               char str[256];         
               int ii = 0;
                       
               // setup typical delimiters between words on command line
               
               const QString delims(" \t,;\n\r");

               memset(str, 0, 256);

               while (fgets(str, 256, file) != NULL) {
                    
                    // what we want to do is break up the command string into an array of
                    // parameters. 
                    QString s( str );    

                    QRegExp r("[^;, \t]");
                    if( r.find(s, 0) == -1  || s == "")continue;

                    parseParameters( s );
                   
                    U32 tmp;
                    
                    for (int x=0;x<numParameters()-1;x++) {
                         sscanf(getParameter( x ),"%x",&tmp);
                         srom.image[ii++] = (U8) tmp;
                    }
                    // groan... clean them out.             
                    s = "";
                    memset(str, 0, 256);
               }
               parseParameters( lastCmmand );
               
               // fixup the image size. Since the file is ascii, the binary 
               // will always be smaller. So allocate based on ascii file size.
               // 
               srom.image_bytes = ii;
               insertLine(wr.sprintf(" image %s = %d bytes generated",
                                     (const char*)getParameter(3), srom.image_bytes)); 
               // align after to dword boundary
               bad_alignment = srom.image_bytes & 3;
               
               if (bad_alignment) {
                    srom.image_bytes += (4 - bad_alignment); 
               }
          } 
          // binary image
          else {         
               insertLine(wr.sprintf(" image %s = %d bytes",
                                     (const char*)getParameter(3), srom.image_bytes));  
               bad_alignment = srom.image_bytes & 3;
               
               if (bad_alignment) {
                    srom.image_bytes += (4 - bad_alignment); 
               }
               /* allocate enough space for the entire file */
               srom.image = (PU8) malloc(srom.image_bytes);
               memset(srom.image, 0, srom.image_bytes);
               
               for (U32 i = 0; i < srom.image_bytes; i++) {
                    srom.image[i] = fgetc(file);
               }
          }
     }
     spc_offset = 0;
     csr_offset = 0x4000;
     m_create_new_sg_one_reg_ioctl(m_fid);

     m_read_reg( spc_offset+0x0, &m_value, sizeof(U32));
     srom.ven_id = m_value;

     m_read_reg( spc_offset+0x4, &m_value, sizeof(U32));
     srom.dev_id = m_value;

     m_read_reg( spc_offset+0xC, &m_value, sizeof(U32));
     srom.revision = m_value;

     dev_type = (char*) "Unknown";
     srom.offset = 0;
     if ((srom.ven_id == STARGEN_ID) && (srom.dev_id == SG2010_ID)) {
          dev_type = (char*) "SG2010";
          /* revision 0 has a bug in the offset (ACK) */
          if (srom.revision == 0) 
               srom.offset = 0x400;
          else 
               srom.offset = 0x100;
          known_device = 1;

          rom_control = AGATECFG + 0x58 + csr_offset;
          rom_address = AGATECFG + 0x5C + csr_offset;
          rom_data    = AGATECFG + 0x60 + csr_offset;

          /* write the ROM control register */
          m_value = FROM_ACC_TIME|FROM_STROBE;
          m_write_reg( rom_control, &m_value, sizeof(U32) );
     }
     if ((srom.ven_id == STARGEN_ID) && (srom.dev_id == SG1010_ID)) {
          dev_type = (char*) "SG1010";
          known_device = 1;
          /* no control register in the SG1010 */
          rom_address = BBRIDGECFG + 0x48;
          rom_data    = BBRIDGECFG + 0x4C;
          if (srom.revision == 0) 
               srom.offset = 0x400;
          else 
               srom.offset = 0x100;
     } 
     if ((srom.ven_id == STARGEN_ID) && (srom.dev_id == SG3010_ID)) {
	  dev_type = (char*) "SG3010";
	  known_device = 1;
	  rom_address = 0x3500;
	  rom_data    = 0x3504;
	  srom.offset = 0x100;
     }
   
     if (!known_device) {
          insertLine(wr.sprintf(" %s device.",dev_type));

          if ((action == 1) || (action == 3)) { 
               free(srom.image);   
	       fclose(file);			 
          }
          delete reg;
          reg = 0;
	  isExecutingSrom = false;
          return;
     }
     insertLine(wr.sprintf(" %s device registers mapped",dev_type));
   
     if (action == 1) {
          insertLine("updating SROM");
          srom_write(&srom);
          srom_verify(&srom);
          insertLine("done update");
          free(srom.image);     
          fclose(file);
     }
     if (action == 2) {
          srom_read();    
     }
     if (action == 3) {
          srom_verify(&srom);
          free(srom.image);     
          fclose(file);
     }        
     if (action == 4) {
          /* load the image with 0's */
          srom.image_bytes = rom_size;
          srom.image = (PU8) malloc(srom.image_bytes);
          /* erase from offset 0 */
          srom.offset = 0;                 
          srom_erase(&srom);
          free(srom.image);     
     }
     delete reg;
     reg = 0;
     isExecutingSrom = false;
}//----------------------------------end srom_command()
//------------------------------------------------------------------ usage()    
void SvCommandLine::usage()
{
     insertLine("usage: srom -b[urn]   fid(f) file.ext");//csr_address(x)
     insertLine("usage: srom -d[ump]   fid(f) ");
     insertLine("usage: srom -e[rase]  fid(f) ");
     insertLine("usage: srom -v[erify] fid(f) file.ext");
     insertLine("usage: srom -s[ize]   rom_size_bytes(d)");
     insertLine("i.e.   srom -b        fid(f) 2010R0x.bin");//f5800000
}
//------------------------------------------------------------------------srom_verify-
void SvCommandLine::srom_verify(rom_info_t* srom)
{
     U32 x;
     PU32 buffer = (PU32)srom->image;
     U32 data;
     QString wr;

     insertLine("srom: verifying");
     for (x=0;x<srom->image_bytes/4;x++) {
          data = aruba_srom_read((x*4)+srom->offset);
          if (buffer[x] != data) {
               insertLine(wr.sprintf(
                    "Error: bad compare. act:0x%08x, exp:0x%08x, addr:0x%08x (%d)",
                    data,buffer[x],x*4,(x*4)+srom->offset));
               return;
          }
     }
     insertLine(wr.sprintf("successful compare to image %s (%d bytes)",
                           (const char*)getParameter(3), srom->image_bytes));
}
//------------------------------------------------------------------------srom_write-
void SvCommandLine::srom_write(rom_info_t* srom)
{
     U32 x;
     PU32 buffer = (PU32)srom->image;

     insertLine("srom: writing");
     for (x=0;x<srom->image_bytes/4;x++) {
          aruba_srom_write((x*4)+srom->offset,buffer[x]);
     }
}
void SvCommandLine::srom_erase(rom_info_t* srom)
{
     U32 x;
     memset(srom->image, 0, srom->image_bytes);

     insertLine("srom: erasing...");
     for (x=0;x<srom->image_bytes/4;x++) {
          aruba_srom_erase((x*4)+srom->offset,((PU32)srom->image)[x]);
     }
     insertLine("srom: done erasing");
}
//---------------------------------------------------------------------aruba_srom_write 
void SvCommandLine::aruba_srom_erase(U32 address, U32 data)
{
     QString wr;	 
    /* put the data into the data register */
     m_write_reg(rom_data, &data, sizeof(U32) );

     /* clean off the upper bits */
     address &= 0xFFFFFF;

     /* set go and select bits */
     address |= (ROM_START_BUSY_WRITE); 

     m_write_reg(rom_address, &address, sizeof(U32));

     read_in_loop_reg(rom_address, ROM_START_BUSY_WRITE, &address, sizeof(U32));
}

//-------------------------------------------------------------------------srom_read
void SvCommandLine::srom_read()
{
     U32 x;
     QString wr;

     insertLine("srom: reading 2K from offset 0");
     for (x=0;x<(rom_size/4);x++) {
          insertLine(wr.sprintf("srom: value %d: %08x",x,aruba_srom_read((x*4))));
     }
}  
//---------------------------------------------------------------------aruba_srom_read  
U32 SvCommandLine::aruba_srom_read( U32 address)
{
     /* clean off the upper bits */
     address &= 0xFFFFFF;
     /* set go and select bits */
     address |= (ROM_START_BUSY_READ); 
     m_write_reg(rom_address, &address, sizeof(U32) );

     read_in_loop_reg(rom_address, ROM_START_BUSY_READ, &address, sizeof(U32));
     /* poll on done */
     m_read_reg( rom_data, &address, sizeof(U32));
     return address;
}
//---------------------------------------------------------------------aruba_srom_write 
void SvCommandLine::aruba_srom_write(U32 address, U32 data)
{
     QString wr;	 
    /* put the data into the data register */
     insertLine(wr.sprintf(" data: %08x", data));
     m_write_reg(rom_data, &data, sizeof(U32) );

     /* clean off the upper bits */
     address &= 0xFFFFFF;

     /* set go and select bits */
     address |= (ROM_START_BUSY_WRITE); 

     insertLine(wr.sprintf(" address: %08x", address));
     m_write_reg(rom_address, &address, sizeof(U32));

     read_in_loop_reg(rom_address, ROM_START_BUSY_WRITE, &address, sizeof(U32));
}
////////////////////////////////  commands file  ////////////////////////////
//--------------------------------------------------------------------------loop_command()
void SvCommandLine::loop_command()
{    
     enum loopTypes {LOOP_BYTE_READ,LOOP_SHORT_READ,LOOP_DWORD_READ,LOOP_DWORD_DUMP,
                     LOOP_BYTE_WRITE,LOOP_SHORT_WRITE,LOOP_DWORD_WRITE,
                     LOOP_BYTE_TEST,LOOP_SHORT_TEST,LOOP_DWORD_TEST,LOOP_BUG_TEST};
     U8 command=100;
     int found = 0;
     QString wr;

     if (numParameters() > 1 )
     {
          if (getParameter(1) == "-rb") { command = LOOP_BYTE_READ; found = 1;}
          else if (getParameter(1) == "-rs") { command = LOOP_SHORT_READ; found = 1;}
          else if (getParameter(1) == "-rd") { command = LOOP_DWORD_READ; found = 1; }
          else if (getParameter(1) == "-wb") { command = LOOP_BYTE_WRITE; found = 1 ;}
          else if (getParameter(1) == "-ws") { command = LOOP_SHORT_WRITE; found = 1;}
          else if (getParameter(1) == "-wd") { command = LOOP_DWORD_WRITE; found = 1;}
          else if (getParameter(1) == "-tb") { command = LOOP_BYTE_TEST; found = 1 ;}
          else if (getParameter(1) == "-ts") { command = LOOP_SHORT_TEST; found = 1;}
          else if (getParameter(1) == "-td") { command = LOOP_DWORD_TEST; found = 1;}
     }
     if (!found || numParameters() < 4)
     {
          insertLine("usage: loop -rb|rs|rd|wb|ws|wd|tb|ts|td fid(x) offset [value]");
	  isExecutingLoop = false;
     }
     else 
     {
          if( !sg_isDriverOpen ){
               insertLine("StarView failed to open connection with the driver.");
	       isExecutingLoop = false;
               return;
          }     
		  if (ParseFID(getParameter(2),&m_fid) != MSG_SUCCESS) {
               insertLine(wr.sprintf("Error: bad FID %s",
                                     (const char *)getParameter(2)));  
	       isExecutingLoop = false;
               return;
          }     

          getOffsetAndValue();
          m_create_new_sg_one_reg_ioctl(m_fid);

          switch (command)
          {
               
          case LOOP_BYTE_READ:
               if (numParameters() != 4) {insertLine("usage: loop -rb fid(x) offset(x)");delete reg;return;}
              
               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_bw_read()) );
               insertLine("press any key to stop");
	       setFocus();
               loopTimer->start( 1, true);

               break;
          case LOOP_SHORT_READ:
               if (numParameters() != 4) {insertLine("usage: loop -rs fid(x) offset(x)");delete reg;return;}

               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_sw_read()) );
               insertLine("press any key to stop");
	       setFocus();
               loopTimer->start( 1, true);

               break;
          case LOOP_DWORD_READ:
               if (numParameters() != 4) {insertLine("usage: loop -rd fid(x) offset(x)");delete reg;return;}
                   
               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_dw_read()) );
               insertLine("press any key to stop");
	       setFocus();
               loopTimer->start( 1, true);
               
               break;
          case LOOP_BYTE_WRITE:
               if (numParameters() != 5) {insertLine("usage: loop -wb fid(x) offset(x) val(x)");delete reg;return;}

               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_bw_write()) );
               insertLine("press any key to stop");
	       setFocus();
               loopTimer->start( 1, true);
                       
               break;
          case LOOP_SHORT_WRITE:
               if (numParameters() != 5) {insertLine("usage: loop -ws fid(x) offset(x) val(x)");delete reg;return;}
               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_sw_write()) );
               insertLine("press any key to stop");
	       setFocus();
               loopTimer->start( 1, true);            
               
               break;
          case LOOP_DWORD_WRITE:
               if (numParameters() != 5) {insertLine("usage: loop -wd fid(x) offset(x) val(x)");delete reg;return;}

               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_dw_write()) ); 
               insertLine("press any key to stop");
	       setFocus();
	       loopTimer->start( 1, true);
     
               break;

          case LOOP_BYTE_TEST:
          {
               mask = 0;
                
               if ((numParameters() != 4) && (numParameters() != 5)) {
                    insertLine("usage: loop -tb fid(x) offset(x) val(x)");
                    delete reg;
                    reg = 0;
		    isExecutingLoop = false;
                    return;
               }               
               if (numParameters() == 4) {
                    insertLine("testing with internal data patterns");
                    
               }
               if (numParameters() == 5) {
                    m_value = getParameter(4).toInt(&ok, 16);
               }
               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_sw_test()) );
               insertLine("press any key to stop");
	       setFocus();
               loopTimer->start( 1, true);
               
               break;
          }
          case LOOP_SHORT_TEST:
          {
               mask = 0;
                       
               if ((numParameters() != 4) && (numParameters() != 5)) {
                    insertLine("usage: loop -ts fid(x) offset(x) val(x)");
                    delete reg;
                    reg = 0;
		    isExecutingLoop = false;
                    return;
               }
               if (numParameters() == 4) {
                    insertLine("testing with internal data patterns");            
               }
               if (numParameters() == 5) {
                    m_value = getParameter(4 ).toInt(&ok, 16);
               }
               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_sw_test()) );
               insertLine("press any key to stop");
	       setFocus();
               loopTimer->start( 1, true);
                       
               break;
          }
          case LOOP_DWORD_TEST:
          {
               mask = 0;
	       
               if ((numParameters() != 4) && (numParameters() != 5)) {
                    insertLine("usage: loop -td fid(x) offset(x) val(x)");
                    delete reg;
                    reg = 0;
		    isExecutingLoop = false;
                    return;
               }
               if (numParameters() == 4) {
                    insertLine("testing with internal data patterns");
               }
               if (numParameters() == 5) {
                    m_value = getParameter(4 ).toInt(&ok, 16);
               }
               connect( loopTimer, SIGNAL(timeout()), this,SLOT(loop_dw_test()) );
               insertLine("press any key to stop");
	       setFocus();
               loopTimer->start( 1, true);

               break;
          }
          }      
     }
}  //---------------------------------------------------------------end loop_command()
//----------------------------------------------------------loop_bw_read()
void SvCommandLine::loop_bw_read()
{
     for (U32 i = 0; i < 30; i++)
          m_read_reg( m_reg_offset, &m_value, 1);
     loopTimer->start( 9, true);
}
void SvCommandLine::loop_sw_read()
{
     m_reg_offset = m_reg_offset - m_reg_offset%2;

     for (U32 i = 0; i < 30; i++)
          m_read_reg( m_reg_offset, &m_value, sizeof(U16));
     loopTimer->start( 9, true);
}
void SvCommandLine::loop_dw_read()
{
     m_reg_offset = m_reg_offset - m_reg_offset%4;
     for (U32 i = 0; i < 30; i++)        
          m_read_reg( m_reg_offset, &m_value, sizeof(U32));  
     loopTimer->start( 9, true);
}
//------------------------------------------------loop_bw_write()
void SvCommandLine::loop_bw_write()
{
     for (U32 i = 0; i < 30; i++)
          m_write_reg(m_reg_offset, &m_value, 1);
     loopTimer->start( 9, true);
}
void SvCommandLine::loop_sw_write()
{
     m_reg_offset = m_reg_offset - m_reg_offset%2;
     for (U32 i = 0; i < 30; i++)        
          m_write_reg(m_reg_offset, &m_value, sizeof(U16));   
     loopTimer->start( 9, true);
}
void SvCommandLine::loop_dw_write()
{
     m_reg_offset = m_reg_offset - m_reg_offset%4;
     for (U32 i = 0; i < 30; i++)      
          m_write_reg(m_reg_offset, &m_value, sizeof(U32));
     loopTimer->start( 9, true);
}
//----------------------------------------------------loop_bw_test()
void SvCommandLine::loop_bw_test()
{    
     QString wr;
     for (U32 i = 0; i < 15; i++) 
     {
          if (numParameters() == 4)
          {
               static U8 dataVal[]={0xFF,0x00,0xAA,0x55,0xC3,0x3C,0xA5,0x5A};
          
               m_value =  dataVal[mask++] ; 
          }
          m_write_reg(m_reg_offset, &m_value, 1);
          U8 u8Val = (U8)m_value;
          m_read_reg( m_reg_offset, &m_value, 1);
          if (u8Val != (U8)m_value) {
               insertLine(wr.sprintf("Error: miscompare... act:%02X exp:%02X",
                                     (U8)m_value,u8Val));
               loopTimer->stop();
               loopTimer->disconnect( this );
               cursor_back();
               delete reg;
               reg = 0;
               return;
          }                     
          mask&=7;   
     }
     loopTimer->start( 9, true);
}
//----------------------------------------------------loop_sw_test()
void SvCommandLine::loop_sw_test()
{
 	QString wr;
    m_reg_offset = m_reg_offset - m_reg_offset%2;
     for (U32 i = 0; i < 15; i++) 
     {
          if (numParameters() == 4)
          {
               static U16 dataVal[]={0xFFFF,0x0000,0xAAAA,0x5555,
                                     0xC3C3,0x3C3C,0xA5A5,0x5A5A};
               m_value =  dataVal[mask++] ; 
          }
          m_write_reg(m_reg_offset, &m_value, sizeof(U16));
          U16 u16Val = (U16)m_value;
          m_read_reg(m_reg_offset, &m_value, sizeof(U16));
          if (u16Val != (U16)m_value) {
               insertLine(wr.sprintf("Error: miscompare... act:%04X exp:%04X",
                                     (U16)m_value,u16Val));       
               loopTimer->stop();
               loopTimer->disconnect( this );
               cursor_back();
               delete reg;
               reg = 0;
               return;
          }     
          mask&=7;    
     }
     loopTimer->start( 9, true);
}
//----------------------------------------------------loop_dw_test()
void SvCommandLine::loop_dw_test()
{
 	 QString wr;
     m_reg_offset = m_reg_offset - m_reg_offset%4;
     for (U32 i = 0; i < 15; i++) 
     {
          if (numParameters() == 4)
          {
               static U32 dataVal[]={0xFFFFFFFF,0x00000000,
                                     0xAAAAAAAA,0x55555555,
                                     0xC3C3C3C3,0x3C3C3C3C,
                                     0xA5A5A5A5,0x5A5A5A5A};          
               m_value =  dataVal[mask++] ;
          }
          m_write_reg(m_reg_offset, &m_value, sizeof(U32));
          U32 u32Val = m_value;
          m_read_reg(m_reg_offset, &m_value, sizeof(U32));
          if (u32Val != m_value) {
               insertLine(wr.sprintf("Error: miscompare... act:%08X exp:%08X",
                                     m_value,u32Val));    
               loopTimer->stop();
               loopTimer->disconnect( this );
               cursor_back();
               delete reg;
               reg = 0;
               return;
          }             
          mask&=7;    
     }
     loopTimer->start( 9, true);
}
//--------------------------------------------------------------------------reg_command()
void SvCommandLine::reg_command()
{
     enum memTypes {REG_BYTE_READ,REG_SHORT_READ,REG_DWORD_READ,REG_DWORD_DUMP,
                    REG_BYTE_WRITE,REG_SHORT_WRITE,REG_DWORD_WRITE,REG_DWORD_FILL,
                    REG_CREDIT, REG_LINK_STATE };
     U8 command =0;
     int found = 0; 
     int offset = 0;
     QString wr, showLine;

     if (numParameters() > 1 )
     {
          if (getParameter(1) == "-rb") { command = REG_BYTE_READ; found = 1;}
          else if (getParameter(1) == "-rs") { command = REG_SHORT_READ; found = 1;}
          else if (getParameter(1) == "-rd") { command = REG_DWORD_READ; found = 1; }
          else if (getParameter(1) == "-wb") { command = REG_BYTE_WRITE; found = 1 ;}
          else if (getParameter(1) == "-ws") { command = REG_SHORT_WRITE; found = 1;}
          else if (getParameter(1) == "-wd") { command = REG_DWORD_WRITE; found = 1;}
          else if (getParameter(1) == "-dump") { command = REG_DWORD_DUMP; found = 1;}
          else if (getParameter(1) == "-fill") { command = REG_DWORD_FILL; found = 1;}
          else if ((getParameter(1) == "-credits")||(getParameter(1) == "-cr"))
          {command = REG_CREDIT; found = 1;}
          else if ((getParameter(1) == "-linkstate")||(getParameter(1) == "-ls")) 
          {command = REG_LINK_STATE; found = 1;}

          if(!found)
               insertLine("wrong second parameter.");
     } 
     if (!found || numParameters() < 4)
     {  
          insertLine("usage: reg -rb|rs|rd  fid(f) offset(x) ");
          insertLine("usage: reg -wb|ws|wd  fid(f) offset(x) val(x) ");  
          insertLine("usage: reg -dump      fid(f) offset(x) [end_offset(x)] ");                  
          insertLine("usage: reg -fill      fid(f) offset(x) end_offset(x) val(x) inc(x)"); 
          insertLine("usage: reg -cr[edits] fid(f) offset(x) ");
          insertLine("usage: reg -linkstate fid(f) offset(x) ");
     }
     else 
     {
          if( !sg_isDriverOpen ){
               insertLine("StarView failed to open connection with the driver.");
               return;
          } 
          if (ParseFID(getParameter(2),&m_fid) != MSG_SUCCESS) {
               insertLine(wr.sprintf("Error: bad FID %s",
                                     (const char *)getParameter(2)));     
               return;
          }                              
          switch (command)
          {

          case REG_CREDIT:
          {    
               if (numParameters() != 4) {insertLine("usage: reg -cr[edits] fid(f) offset(x) ");return;}
               read_write_reg( REG_READ_ID , offset, 1, sizeof(U32));

               insertLine("[Credit Counters (decimal)]");
               read_write_reg( REG_READ_ID , offset+0x18, 1, sizeof(U32));
             
               insertLine(wr.sprintf(" wr: async:%02d, isoc:%02d, hp-a:%02d, multi:%02d, ", 
                                     m_value&0xFF, (m_value&0xFF00)>>8,(m_value&0xFF0000)>>16,(m_value&0xFF000000)>>24));
              
               read_write_reg( REG_READ_ID , offset+0x1C, 1, sizeof(U32));
               insertLine(wr.sprintf("addr:%02d, hp-i:%02d, prov:%02d", 
                                     m_value&0xFF, (m_value&0xFF00)>>8,(m_value&0xFF0000)>>16));
               
               read_write_reg( REG_READ_ID , offset+0x20, 1, sizeof(U32));
               insertLine(wr.sprintf(" wr: turns 0:%02d, 1:%02d, 2:%02d, 3:%02d, ",
                                     m_value&0xFF, (m_value&0xFF00)>>8,(m_value&0xFF0000)>>16,(m_value&0xFF000000)>>24));
              
               read_write_reg( REG_READ_ID , offset+0x24, 1, sizeof(U32));
               insertLine(wr.sprintf("4:%02d, 5:%02d, 6:%02d, 7:%02d",
                                     m_value&0xFF, (m_value&0xFF00)>>8,(m_value&0xFF0000)>>16,(m_value&0xFF000000)>>24));
            
               read_write_reg( REG_READ_ID , offset+0x28, 1, sizeof(U32));
               insertLine(wr.sprintf(" rq: async:%02d, isoc:%02d, hp-a:%02d, multi:na, ", 
                                     m_value&0xf, (m_value&0xF0)>>4,(m_value&0xFF00)>>8));
               insertLine(wr.sprintf("addr:%02d, hp-i:%02d, prov:%02d", 
                                     (m_value&0xF0000)>>16, (m_value&0xF00000)>>20,(m_value&0xFF000000)>>24));
              
               read_write_reg( REG_READ_ID , offset+0x2C, 1, sizeof(U32));
               insertLine(wr.sprintf(" rq: turns 0:%02d, 1:%02d, 2:%02d, 3:%02d, ",
                                     m_value&0xF, (m_value&0xF0)>>4,(m_value&0xF00)>>8,(m_value&0xF000)>>12));

               insertLine(wr.sprintf("4:%02d, 5:%02d, 6:%02d, 7:%02d",
                                     (m_value&0xF0000)>>16, (m_value&0xF00000)>>20,(m_value&0xF000000)>>24,
                                     (m_value&0xF0000000)>>28));        
               break;
          }
          case REG_BYTE_READ:
          {
               if (numParameters() != 4)
               {
                    insertLine(" Number of parameters != 4.");
                    insertLine("usage: reg -rb|rs|rd fid(f) offset(x) ");                  
                    return;}
              
               read_write_reg( REG_READ_ID, offset, 1, 1);
               break;
          }
//----------------------------------------------------------------------REG_SHORT_READ:
          case REG_SHORT_READ:
          {
               if (numParameters() != 4)
               {
                    insertLine(" Number of parameters != 4.");
                    insertLine("usage: reg -rb|rs|rd fid(f) offset(x) ");                  
                    return;}
              
               read_write_reg( REG_READ_ID, offset, 1, sizeof(U16));
               break;
          }
//----------------------------------------------------------------------REG_DWORD_READ:
          case REG_DWORD_READ:
          {
               if (numParameters() != 4)
               {
                    insertLine(" Number of parameters != 4.");
                    insertLine("usage: reg -rb|rs|rd fid(f) offset(x) ");                  
                    return;}
              
               read_write_reg( REG_READ_ID, offset, 1, sizeof(U32));// per_reg_size = 4
               break;
          }
//-------------------------------------------------------------------------REG_DWORD_DUMP:
          case REG_DWORD_DUMP: 
          {
               
               if (numParameters() != 5 && numParameters() != 4){
                    insertLine(" Number of parameters != 5 or 4.");
                    insertLine("usage: reg -dump     fid(f) offset(x) [end_offset(x)] ");
                    return;}

               read_write_reg( REG_READ_ID , offset, 1, sizeof(U32));
               break;
          }
///////////////////////////////////////////////////////////////////////////////////////////
          case REG_LINK_STATE:
          {
               if (numParameters() != 4) {insertLine("usage: reg -linkstate fid(f) offset(x)");return;}
               read_write_reg( REG_READ_ID , offset, 1, sizeof(U32));
               insertLine("[Control Register]");
               insertLine(wr.sprintf("    portnum: %d, ldis: %d, root:%d",m_value&0xF, 
                                     (m_value&0x10)>>4, (m_value&0x20)>>5));
               insertLine(wr.sprintf("    linkst: %d, hlinkst: %d rlinkst: %d, rhlinkst: %d",(m_value&0x300)>>8, 
                                     (m_value&0xC00)>>10, (m_value&0x3000)>>12, (m_value&0xC000)>>14));
               insertLine(wr.sprintf("    comtyp: %d, tena: %d",  (m_value&0xF0000)>>16,
                                     (m_value&0x1000000)>>24));
               read_write_reg( REG_READ_ID , offset + 4 , 1, sizeof(U32));
               insertLine("[Link Parter Info]");
               insertLine(wr.sprintf("    FID: %s, tena: %d", 
                                     (const char *)show_FID( m_value&0xFFFFFFF0 ), 
                                     (m_value&0x8)>>3));
               read_write_reg( REG_READ_ID , offset + 8 , 1, sizeof(U32));
               insertLine("[Error Counters(decimal)]");
               insertLine(wr.sprintf("    8B/10B: %d, CRC: %d", 
                                     (m_value&0xFFFF0000)>>16, (m_value&0xFFFF)));
               read_write_reg( REG_READ_ID , offset + 0xC , 1, sizeof(U32));
               insertLine("[Counters (decimal)]");
               insertLine(wr.sprintf("    Frames: %u, ", m_value));
               read_write_reg( REG_READ_ID , offset + 0x10 , 1, sizeof(U32));
               insertLine(wr.sprintf("Lines: %u, ", m_value));
               read_write_reg( REG_READ_ID , offset + 0x14 , 1, sizeof(U32));
               insertLine(wr.sprintf("Empty: %u", m_value));

               insertLine("[Credit Counters (decimal)]");
               read_write_reg( REG_READ_ID , offset + 0x18 , 1, sizeof(U32));
               insertLine(wr.sprintf("    async: %d, isoc: %d, multi: %d, ", m_value&0xFF, (m_value&0xFF00)>>8,
                                     (m_value&0xFF000000)>>24));
               read_write_reg( REG_READ_ID , offset + 0x1C , 1, sizeof(U32));
               insertLine(wr.sprintf("address: %d, provision: %d", m_value&0xFF, (m_value&0xFF0000)>>16));
               break;
          }
//REG_WRITE_ID,  offset = 0, num_reg = MAX_REG, per_reg_size = 4
//---------------------------------------------------------------------------REG_DWORD_FILL:
          case REG_DWORD_FILL:
          {                     
               if (numParameters() != 7) {
                    insertLine(" Number of parameters != 7.");
                    insertLine(
                         "usage: reg -fill fid(f) offset(x) end_offset(x) val(x) inc(x)");
                    return;}

               read_write_reg( REG_WRITE_ID, offset, 1, sizeof(U32));// per_reg_size = 4

               break;
          }
//------------------------------------------------------------------------------REG_WRITE_ID
          case REG_BYTE_WRITE: 
          {                     
               if (numParameters() != 5) {
                    insertLine(" Number of parameters != 5.");
                    insertLine("usage: reg -wb fid(x) offset(x) val(x)");
                    return;}

               read_write_reg( REG_WRITE_ID, offset, 1, 1);

               break;
          }
//------------------------------------------------------------------------------REG_WRITE_ID
          case REG_SHORT_WRITE: 
          {                     
               if (numParameters() != 5) {
                    insertLine(" Number of parameters != 5.");
                    insertLine("usage: reg -ws fid(x) offset(x) val(x)");
                    return;}

               read_write_reg( REG_WRITE_ID, offset, 1, sizeof(U16));

               break;
          }
//------------------------------------------------------------------------------REG_WRITE_ID
          case REG_DWORD_WRITE: 
          {                     
               if (numParameters() != 5) {
                    insertLine(" Number of parameters != 5.");
                    insertLine("usage: reg -wd fid(x) offset(x) val(x)");
                    return;}

               read_write_reg( REG_WRITE_ID, offset, 1, sizeof(U32));// per_reg_size = 4

               break;
          }
//----------------------------------------------------------------------
          }
     }
}   //-------------------------------------------------------end reg_command
//-------------------------------------------------------read_write_reg
void SvCommandLine::read_write_reg(int id, int offset, int num_reg, int per_reg_size)
{  
     bool ok;     
     QString wr;
     U32 * buffer;
     int j, end_offset;
    
     offset = offset + getParameter(3).toUInt(&ok, 16);

     offset = offset - offset%per_reg_size;          
//--------------------------------------------------------------------- -dump and -fill only  
     if(numParameters() == 4 && (getParameter(1) == "-dump"))
     {
          num_reg = 16;
          end_offset = offset + 64;
     }
     else if(numParameters() > 4 && (getParameter(1) == "-dump" || getParameter(1) == "-fill"))
     {  
          if(num_reg_on)    //num_reg parameter not end_offset
          {
               num_reg = getParameter(4).toUInt(&ok, 10);       
               end_offset = offset + (num_reg*per_reg_size);             
          } 
          else
          {
               end_offset = getParameter(4 ).toUInt(&ok, 16);
               end_offset = end_offset - end_offset%4;
               if(end_offset <= offset)
               {
                    insertLine("Warning! End offset less or equal to offset.");
                    return;
               }
               num_reg = (int)((end_offset - offset)/sizeof(U32));
          }
     }  
     else
          end_offset = offset + per_reg_size;
#if 0
     if(end_offset > 0x10000)   //no more 10000
     {
          insertLine("Warning! End offset more then 0x10000.");
          return;
     } 
#endif
     if(num_reg*per_reg_size > 0x1000)   //no more 1000
     {
          insertLine("Warning! more then 0x1000 bytes.");
          return;
     } 
//------------------------------------------------------------------end -dump and -fill only  
     buffer = new U32[num_reg];
     memset(buffer, 0, (num_reg)*sizeof(U32));

     if( id == REG_WRITE_ID && numParameters() == 5)//"usage: reg -wb|ws|wb  fid(f) offset(x) val(x) "
          buffer[0] = getParameter(4 ).toUInt(&ok, 16);

     //"usage: reg -fill fid(f) offset(x) end_offset(x) val(x) inc(x)"     
     if (numParameters() == 7)
     {   
          buffer[0] = getParameter(5).toUInt(&ok, 16);
          int inc = getParameter(6).toUInt(&ok, 16);

          for(j=0; j < num_reg-1; j++)
          {     
               buffer[j+1] = buffer[j] + inc;
          }
     } 
     if(!( ((getParameter(1) == "-linkstate") || (getParameter(1) == "-ls") || 
            (getParameter(1) == "-credits") || (getParameter(1) == "-cr")) && debug_on == false ))
          insertLine( wr.sprintf( "aligned: offset: %05X bytes, end_offset: %05X bytes, "
                                  "num_regs(d): %d, per_reg_size: %X bytes.", 
                                  offset, end_offset, num_reg, per_reg_size ) );

     ioctl_read_write_reg(id, offset, num_reg, per_reg_size, buffer);

     delete[]buffer;
     buffer = 0;
}
//-------------------------------------------------------getOffsetAndValue
void SvCommandLine::getOffsetAndValue()
{  
     m_reg_offset = getParameter(3).toUInt(&ok, 16);
#if 0     
     if(m_reg_offset + 4 > 0x10000)   // no more 10000
     {
          insertLine("Warning! End offset more then 0x10000.");
          return;
     } 
#endif    
     if( numParameters() == 5)//"usage: reg -wb|ws|wb  fid(f) offset(x) val(x) "
          m_value = getParameter(4 ).toUInt(&ok, 16);
     else
          m_value = 0;
}
//------------------------------------------------------io_read_write_reg    
void  SvCommandLine::ioctl_read_write_reg(int id, int offset, int num_reg, 
                                        int per_reg_size, U32 * buffer, int version)
{     
     S32 status = SG_ERROR;
     QString wr, showLine;
     sg_reg_val_ioctl_t *reg = new sg_reg_val_ioctl_t;
     memset(reg, 0, sizeof(sg_reg_val_ioctl_t)); 

     reg->version      = version;      //int
     reg->fid          = m_fid;          //U32    
     reg->offset       = offset;       //int  from SPC header of node/fid       
     reg->num_regs     = num_reg;      //int
     reg->per_reg_size = per_reg_size; //int  1/byte, 2/word, 4/dword  
     reg->buf          = buffer;       //void*

     if(id == REG_READ_ID)    
	  status = m_ioctl_reg_read( reg ); 
     else
	  status = m_ioctl_reg_write( reg );
	 
     if (status != SG_SUCCESS) {
	  insertLine("IOCTL_FABRIC_reg_write_REG_READ failed.");  
     }
     else
     {          
          if(!( ((getParameter(1) == "-linkstate") || (getParameter(1) == "-ls") || 
                 (getParameter(1) == "-credits") || (getParameter(1) == "-cr")) && debug_on == false ))
          {
               int j, jj;
               for(jj=0; jj < num_reg; jj++)
               {        
                    if( (jj%4) == 0 )
                    {   
                         QTextStream sreg( &showLine, IO_WriteOnly | IO_Translate );
                   
                         for(j=0; j < 4; j++)
                         {      
                              if( jj + j >= num_reg )
                                   break;		
			      sreg << wr.sprintf(" [%02X]: %0" + wr.sprintf("%d",2*per_reg_size) +
						 "X, ", (jj + j)*per_reg_size, buffer[(jj + j)]);
                         }
                         insertLine( showLine );        
                         showLine = "";   
                    }
               }        
          }       
     }
     m_value = 0;
     m_value = buffer[0];
     delete reg;
     reg = 0;
}   
void SvCommandLine::setDeviceInfo(int *ven_id, int *dev_id, int *revision) 
{
     m_value = 0;
     m_read_reg( spc_offset+0x0, &m_value, sizeof(U32));
     *ven_id = m_value;
     
     m_read_reg( spc_offset+0x4, &m_value, sizeof(U32));
     *dev_id = m_value;
     
     m_read_reg( spc_offset+0xC, &m_value, sizeof(U32));
     *revision = m_value;
} 
bool SvCommandLine::ifKnownDevice(QString &dev_type)
{
    QString wr;
    int known_device = 0;
     int ven_id, dev_id, revision;

     setDeviceInfo(&ven_id, &dev_id, &revision);     
     dev_type = "Unknown";
     
     if ((ven_id == STARGEN_ID) && (dev_id == SG2010_ID)) {
	  dev_type = "SG2010";
	  known_device = 1;
     }
     if ((ven_id == STARGEN_ID) && (dev_id == SG1010_ID)) {
	  dev_type = "SG1010";
	  known_device = 1;
     } 
     if ((ven_id == STARGEN_ID) && (dev_id == 4)) {
	  dev_type = "SG3010";
	  known_device = 1;
     }  
     if ((ven_id == STARGEN_ID) && (dev_id == 3)) {
	  dev_type = "SGFPGA";
	  known_device = 1;
     }       
     if ((ven_id == STARGEN_ID) && (dev_id == 5)) {
	  dev_type = "SG2020";
	  known_device = 1;
     }       
     if ((ven_id == STARGEN_ID) && (dev_id == 6)) {
	  dev_type = "SG4010";
	  known_device = 1;
     }            
     if (!known_device) {
	  insertLine(wr.sprintf(" %s device.",(const char *)dev_type));
	  return false;
     }
     return true;
}
//------------------------------------------------end read_write_reg
void SvCommandLine::elp_command()
{
     if (numParameters() < 2 || numParameters() > 4) {
           insertLine
		("usage: elp fid(f) [-lst|pst|csr|sct|dct|pmt|mcrt|pt|st|sp|ev|regpp|sem|sgf|vpd|sromt|tdmt entry(d)]");
          return;
     }
     if( !sg_isDriverOpen ){
	  insertLine("StarView failed to open connection with the driver.");
	  return;
     } 
	 QString wr, dev_type;

     if (ParseFID(getParameter( 1 ),&m_fid) != MSG_SUCCESS) {
	  insertLine(wr.sprintf( "Error: bad FID %s",(const char *)getParameter( 1 )));
	 return;
     }
     sg_spc_elp_t * elp = new sg_spc_elp_t;
     memset(elp, 0, sizeof(sg_spc_elp_t)); 

     m_create_new_sg_one_reg_ioctl(m_fid);
     if(ifKnownDevice(dev_type) == false)
     {
	  delete elp;
	  delete reg;
	  reg = 0;
	  return;
     }
     if (numParameters() > 2) 
     {
	  if      (getParameter(2) == "-lst")  { elp->id = SG_SPC_ELPID_LST;}
	  else if (getParameter(2) == "-pst")  { elp->id = SG_SPC_ELPID_PST;}
	  else if (getParameter(2) == "-csr")  { elp->id = SG_SPC_ELPID_CSR;}
	  else if (getParameter(2) == "-sct")  { elp->id = SG_SPC_ELPID_SCT;}
	  else if (getParameter(2) == "-dct")  { elp->id = SG_SPC_ELPID_DCT;}
	  else if (getParameter(2) == "-pmt")  { elp->id = SG_SPC_ELPID_PMT;}
	  else if (getParameter(2) == "-sem")  { elp->id = SG_SPC_ELPID_SEM;}
	  else if (getParameter(2) == "-sgf" && dev_type == "SG3010")  { elp->id =  M_SPC_ELPID_SGF;}
	  else if (getParameter(2) == "-sgf")  { elp->id = SG_SPC_ELPID_SGF;}
	  else if (getParameter(2) == "-vpd")  { elp->id = SG_SPC_ELPID_VPD;}
	  else if (getParameter(2) == "-mcrt") { elp->id = SG_SPC_ELPID_MCGT;}
	  else if (getParameter(2) == "-regpp"){ elp->id = SG_SPC_ELPID_REGPP;}
	  else if (getParameter(2) == "-ev")   { elp->id = SG_SPC_ELPID_EV;}
	  else if (getParameter(2) == "-sp")   { elp->id = SG_SPC_ELPID_SP;}
	  else if (getParameter(2) == "-pt" && dev_type == "SG2010")   { elp->id = SG_SPC_ELPID_PT;}
	  else if (getParameter(2) == "-st" && dev_type == "SG2010")   { elp->id = SG_SPC_ELPID_ST;}
	  else if (getParameter(2) == "-sromt" && dev_type == "SG3010")  { elp->id = SG_SPC_ELPID_PT;} // or M_SPC_ELPID_SROM ELP ID 0x80000002
	  else if (getParameter(2) == "-tdmt" && dev_type == "SG3010") { elp->id = SG_SPC_ELPID_ST;} // or M_SPC_ELPID_TDMPLT ELP ID 0x80000001
	  else {
           insertLine("Wrong third parameter.");
           insertLine
		("usage: elp fid(f) [-lst|pst|csr|sct|dct|pmt|mcrt|pt|st|sp|ev|regpp|sem|sgf|vpd|sromt|tdmt entry(d)]");
	       delete elp;
	       return;
	  }
     }
     //elp offset 0x28
     m_read_reg(SG_SPC_HDR_ELPOFFSET, &elp->next, sizeof(U32));
     if(elp->next == 0xffffffff)
     {
	  insertLine("Error: elp->next == 0xffffffff");
	  delete elp;
	  delete reg;
	  reg = 0;
	  return;
     }
     QString showLine, elpEntryStr;
     QString headNameStr  = "     ElpID  NextOffset     Version   ElpOffset  NumEntries   EntrySize";
     QString underLineStr = "----------  ----------  ----------  ----------  ----------  ----------";
     QTextStream s( &showLine, IO_WriteOnly | IO_Translate );

     if(numParameters() > 2) 
     {
	  if(elp_get_info(elp) != SG_SUCCESS)
	  {
	       insertLine("Error: elp_get_info(elp) != SG_SUCCESS");
	       delete elp;
	       delete reg;
	       reg = 0;
	       return;
	  }
	  if(elp->rev == (U32)(-1))
	  {
	       insertLine("Function not supported.");
	       delete elp;
	       delete reg;
	       reg = 0;
	       return;
	  }	       
	  for(int i = 0; i < 6; i++)
	  {
	       s << wr.sprintf("  %08X  ",((U32 *)elp)[i]);
	  }
	  insertLine(headNameStr);
	  insertLine(underLineStr);

	  insertLine(showLine);

	  insertLine(underLineStr);

	  switch(elp->id) {
	  case SG_SPC_ELPID_CSR: 
	  {
	       int  size = elp->num_ents*elp->ent_size;
	       
	       insertLine("Entries equal '[N]:00000000, 00000800 or 00008000' not shown.");
	       if(size > 0x1000)
	       {
		    elp->ent_size = 0x1000;
		    for(int i = 0; (int)(i*elp->ent_size) < size; i++)
		    {
			 insertLine(wr.sprintf(" offset: %X",elp->offset));
			 showElpTable(elp, dev_type);
			 elp->offset += elp->num_ents*elp->ent_size;
		    }
		    delete elp;
		    delete reg;
		    reg = 0;			 
		    return;
	       }
	  }
	  break;		    
	  case SG_SPC_ELPID_EV: 
	       if(dev_type == "SG1010")
		    elp->ent_size = SG_SvSG1010_EV_SIZE;// 0x1e4;
	       else if(dev_type == "SG2010")
		    elp->ent_size = SG_SvSG2010_EV_SIZE; // 0x2e4;
	       else if(dev_type == "SG3010")
		    elp->ent_size = SG_SvSG3010_EV_SIZE;  // 0x120; 
	       else
		    elp->ent_size = SG_SvSG3010_EV_SIZE;  // 0x120;
	       insertLine(wr.sprintf(" %s device, dumping block size is: %08X ",
				     (const char *)dev_type, elp->ent_size));
	       break;
	  case SG_SPC_ELPID_SGF:
	  case M_SPC_ELPID_SGF:
	       if(dev_type == "SG1010")
		    elp->ent_size = SG_SvSG1010_SGF_SIZE; // 0x10
	       else if(dev_type == "SG2010")
		    elp->ent_size = SG_SvSG2010_SGF_SIZE;  // 0xA8
	       else if(dev_type == "SG3010")
		    elp->ent_size = SG_SvSG3010_SGF_SIZE;   // 0x10 
	       else
		    elp->ent_size = SG_SvSG1010_SGF_SIZE;   // 0x10 

	       insertLine(wr.sprintf(" %s device, dumping block size is: %08X ",
				     (const char *)dev_type, elp->ent_size));
	       break;
	  case SG_SPC_ELPID_SEM:
	       insertLine("     #         Clear           Set     Decrement     Increment"
			  "     Reserved0 Increment if0     Reserved1 Incrt if not0");
	       insertLine("------ ------------- ------------- ------------- -------------"
			  " ------------- ------------- ------------- -------------");
	       break;
	  }	 
	  if(elp->id == SG_SPC_ELPID_PT && dev_type == "SG3010")// or M_SPC_ELPID_SROM ELP ID 0x80000002
	  {
	       elp->num_ents = 1;
	       elp->ent_size = 8;
	  }	  
	  if (numParameters() > 3) 
	  {
	       bool ok;   
	       U32 num_entry = getParameter(3 ).toUInt(&ok, 10);
	       if (num_entry >= elp->num_ents) 
	       {
		    insertLine("Wrong forth parameter: num_entry >= elp->num_ents.");
		    insertLine
			 ("usage: elp fid(f) [-lst|pst|csr|sct|dct|pmt|mcrt|pt|st|sp|ev|regpp|sem|sgf|vpd|sromt|tdmt entry(d)]");
		    delete elp;
		    delete reg;
		    reg = 0;
		    return;
	       }
	       else
		    showElpEntry(num_entry, elp, dev_type);
	  }
	  else
	  {
	       if(elp->id == SG_SPC_ELPID_ST && dev_type == "SG2010")
	       {
		    int  size = elp->num_ents*elp->ent_size;
		    insertLine("Entries equal '[N]:00000800(PVAL:1) [N + 4]:00008000(DCHID:80)' not shown.");
		    elp->num_ents = 0x100;
		    for(int i = 0; (int)(i*elp->num_ents*elp->ent_size) < size; i++)
		    {
			 showSTElpTable(i, elp);
			 elp->offset += elp->num_ents*elp->ent_size;
		    }
	       }
	       else
	       {
		    showElpTable(elp, dev_type);
	       }
	  }
     }
     else
     {
	  // headNameStr  = " #  FunctionName  " + headNameStr;
	  // underLineStr = "--  ------------  " + underLineStr;
	  headNameStr  = "Function Name         switch  " + headNameStr;
	  underLineStr = "----------------------------  " + underLineStr;
	  insertLine(headNameStr);
	  insertLine(underLineStr);

	  showElpTables(s, elp, dev_type);
	  insertLine(showLine);
     }
     delete elp;
     delete reg;
     reg = 0;
}
void SvCommandLine::showElpTables(QTextStream &s, sg_spc_elp_t * elp, QString dev_type)
{
     QString wr, tableName;
     reg->num_regs = sizeof(sg_spc_elp_t)/sizeof(U32);
     reg->buf      = elp; 
     
     while (elp->next != 0 && elp->next != 0xffffffff) {
	  reg->offset = elp->next;                      
	  if( m_ioctl_reg_read( reg ) )
	  {
	       qWarning("IOCTL_FABRIC_read_one_reg failed.");
	       break;
	  }
	  else
	  {
	       switch(elp->id) {
	       case SG_SPC_ELPID_SEM:
		    // tableName = "SEMaphorereg";
		    tableName = "Semaphore Table       -sem  ";
		    break;
	       case SG_SPC_ELPID_SGF:
	       case M_SPC_ELPID_SGF:
		    // tableName = "SoftGenFrame";
		    tableName = "Software Gen Frame    -sgf  ";
		    break;
	       case SG_SPC_ELPID_PST:
		    // tableName = "PortStateTb ";
		    tableName = "Port State Table      -pst  ";
		    break;
	       case SG_SPC_ELPID_LST:
		    //tableName = "LinkStateTb ";
		    tableName = "Link State Table      -lst  ";
		    break;
	       case SG_SPC_ELPID_EV: 
		    // tableName = "EVent reg   ";
		    tableName = "Event Table           -ev   ";
		    break;
	       case SG_SPC_ELPID_PMT:
		    // tableName = "PortMapTable";
		    tableName = "Port Map Table        -pmt  ";
		    break;
	       case SG_SPC_ELPID_MCGT: 
		    //tableName = "MultiCastRTb";
		    tableName = "MultiCast Table       -mcrt ";
		    break;      
	       case SG_SPC_ELPID_ST: 
	       {
		    if(dev_type == "SG2010")
			 //	 tableName = "SegmentTable";
			 tableName = "Segment Table         -st   ";
		    else if(dev_type == "SG3010") // or M_SPC_ELPID_TDMPLT ELP ID 0x80000001
			 // tableName = "TDM path LUT";
			 tableName = "TDM Path Lookup Table -tdmt ";
	       }
		    break;
	       case SG_SPC_ELPID_PT:
	       {
		    if(dev_type == "SG2010")
			 // tableName = "PathTable   ";
			 tableName = "Path Table            -pt   ";
		    else if(dev_type == "SG3010") // or M_SPC_ELPID_SROM ELP ID 0x80000002
			 //tableName = "SROMaccessTb";
			 tableName = "SROM Access Table     -sromt";
	       }
		    break;
	       case SG_SPC_ELPID_DCT:
		    //tableName = "DstChannelTb";
		    tableName = "Destination Channels  -dct  ";
		    break;
	       case SG_SPC_ELPID_SCT:
		    //tableName = "SrcChannelTb";
		    tableName = "Source Channels       -sct  ";
		    break;
	       case SG_SPC_ELPID_REGPP:
		    //tableName = "REGPathProte";
		    tableName = "CH255 Path Protection -regpp";
		    break;
	       case SG_SPC_ELPID_SP:
		    // tableName = "ScratchPad  ";
		    tableName = "ScratchPad            -sp   ";
		    break;
	       case SG_SPC_ELPID_CSR:
		    // tableName = "CSR_ch255reg";
		    tableName = "Channel 255 Registers -csr  ";
		    break;
	       case SG_SPC_ELPID_VPD:
		    // tableName = "Vital Product Data";
		    tableName = "Vital Product Data    -vpd  ";
		    break;
	       }
	       // s << wr.sprintf("%2d  ",++count) << tableName << "  ";
	       s  << tableName << "  ";
	       for(int i = 0; i < 6; i++)
	       {
		    s << wr.sprintf("  %08X  ",((U32 *)elp)[i]);
	       }
	       if(elp->next != 0 && elp->next != 0xffffffff)
		    s << "\n";
	  }	       
     }
}
void SvCommandLine::showElpTable(sg_spc_elp_t * elp, QString dev_type)
{
     QString wr, showLine = "";
     int  num_in_line = 0, count = 0, size = elp->num_ents*elp->ent_size;
     reg->num_regs = size/sizeof(U32);
     U32 j = 0, jj = 0, i = 0;
     U32 *pnumber = &i;
     U32 *elp_buffer = new U32[reg->num_regs];

     memset(elp_buffer, 0, size);
     m_read_reg(elp->offset,elp_buffer, sizeof(U32));

     if(elp->id == SG_SPC_ELPID_LST )
	  pnumber = &j;

     for(jj = 0; jj < elp->num_ents; jj++)
     { 
	  QTextStream sreg( &showLine, IO_WriteOnly | IO_Translate );
	  if(elp->id != SG_SPC_ELPID_CSR)
	       sreg << wr.sprintf("%2d ",count++) << "ent ";

	  for(j=0; j < elp->ent_size/sizeof(U32); j++)
	  {     
	       if(elp->id == SG_SPC_ELPID_CSR)
	       {
		    if((elp_buffer[i] == 0x00000800 || elp_buffer[i] == 0x00000000 || 
			elp_buffer[i] == 0x00008000))
		    {
			 i++;
			 continue;
		    }
		    if(num_in_line > 8 || (j > 0) && ((j%8) == 0))
		    {
			 num_in_line = 0;
			 sreg  << "\n"; 			 
		    }
		    num_in_line++;
	       }
	       else
	       {
		    if((j > 0) && ((j%8) == 0))
			 sreg  << "\n       "; 
	       }
	       if( jj + j >= size/sizeof(U32) )
		    break;	
	
	       sreg << wr.sprintf("[%02X]:%08X ", (*pnumber)*reg->per_reg_size, elp_buffer[i]);
	       i++;
	  }
	  insertLine( showLine );
     }
     switch(elp->id) {
     case SG_SPC_ELPID_SGF:
     case M_SPC_ELPID_SGF:
	  if(elp->ent_size == SG_SvSG2010_SGF_SIZE) // 0xA8 dev_type == "SG2010
	  {
	       insertLine(wr.sprintf(" Last 16 bytes(offset: %08x).", elp->offset + 0x98));
	       i = 0x98/4;
	       insertLine(wr.sprintf(" [SGF DESTINATION Address] SGF_DADR: %X, SGF_LADR: %03X, SGF_BADR: %05X%08X.",
				     (elp_buffer[i]&0x6)>>2, (elp_buffer[i]&0x3FF0)>>4,elp_buffer[i]>>14, elp_buffer[i + 1]));
	       insertLine(wr.sprintf(" [Control and Status Reg]  SEND_SGF: %X, RESP_OUT:   %X, SGF_DONE: %X, SGF_NSNT: %X," 
				     " CMPSTAT: %X, SGFOUT: %X, WADIS: %X.",
				     elp_buffer[i + 2]&0x1, (elp_buffer[i + 2]&0x2)>>1, (elp_buffer[i + 2]&0x4)>>2,
				     (elp_buffer[i + 2]&0x8)>>3, (elp_buffer[i + 2]&0x30)>>4, (elp_buffer[i + 2]&0x200)>>9,
				     (elp_buffer[i + 2]&0x10000)>>16));
	       insertLine(wr.sprintf(" [SGF Bytes Received]         SGFBR: %03X.", (elp_buffer[i + 3]&0x1FFC)>>2));

	  }
	  else if(elp->ent_size == SG_SvSG1010_SGF_SIZE || elp->ent_size == SG_SvSG3010_SGF_SIZE) // 0x10 dev_type == SG1010 or SG3010
	  {
	       i = 0;
	       insertLine(wr.sprintf(" [Control and Status Reg]  offset: %08X SEND_SGF: %X, SGF_DONE: %X, SGF_NSNT: %X," 
				     " SGFOUT: %X.",elp->offset + 0xC, elp_buffer[i + 2]&0x1, (elp_buffer[i + 2]&0x4)>>2,
				     (elp_buffer[i + 2]&0x8)>>3, (elp_buffer[i + 2]&0x200)>>9));
	  }
	  break;
     case SG_SPC_ELPID_VPD:
	  insertLine(wr.sprintf(" [VPD Reg] VPDECPID: %02X, VPDNPNR: %02X, VPDADDR: %02X, VPDFLAG: %X",
				elp_buffer[0]&0xFF, (elp_buffer[0]&0xFF00)>>8, (elp_buffer[0]&0xFF0000)>>16,(elp_buffer[0])>>31));
	  insertLine(wr.sprintf(" [VPD DATA] : %X", elp_buffer[1]));	  
	  break;
     case SG_SPC_ELPID_PT: // or M_SPC_ELPID_SROM ELP ID 0x80000002
	  if(dev_type == "SG3010")
	  {
	       insertLine(wr.sprintf(" [SROM Access Control and Status] ROMADDR: %04X, SBF: %X",
				     elp_buffer[0]&0xFFFF, elp_buffer[0]>>31));
			  insertLine(wr.sprintf(" [SROM Data] ROMData: %X", elp_buffer[1]));
	  }	  
	  break;

     }
     delete elp_buffer;
}
void SvCommandLine::showSTElpTable(int blockNum, sg_spc_elp_t * elp)
{
     QString wr, showLine = "";
     int count = 0, size = elp->num_ents*elp->ent_size;
     reg->num_regs = size/sizeof(U32);
     U32 j = 0, jj = 0, i = 0;
     U32 *elp_buffer = new U32[reg->num_regs];

     memset(elp_buffer, 0, size);
     m_read_reg(elp->offset,elp_buffer, sizeof(U32));


     for(jj = 0; jj < elp->num_ents; jj++)
     { 
	  if(elp_buffer[i] == 0x00000800 && elp_buffer[i+1] == 0x00008000)
	  {
	       count++;
	       i += 2;
	       continue;
	  }
	  QTextStream sreg( &showLine, IO_WriteOnly | IO_Translate );
	  sreg << wr.sprintf("%2d ",blockNum*elp->num_ents + count++) << "ent ";

	  for(j=0; j < elp->ent_size/sizeof(U32); j++)
	  {     
	       if((j > 0) && ((j%8) == 0))
		    sreg  << "\n       "; 
	       if( jj + j >= size/sizeof(U32) )
		    break;	
	
	       sreg << wr.sprintf("[%02X]:%08X ", (2*blockNum*elp->num_ents + i)*reg->per_reg_size, elp_buffer[i]);
	       i++;
	  }
	  insertLine( showLine );
     }
     delete elp_buffer;
}
void SvCommandLine::showElpEntry(U32 num_entry, sg_spc_elp_t * elp, QString dev_type)
{
     QString wr;
     int offset = elp->offset + num_entry*elp->ent_size;
     reg->num_regs = 1;
     m_read_reg(offset, &m_value, 4);
     insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset, m_value));
	  
     switch(elp->id) {
	  case SG_SPC_ELPID_LST:  // REG_LINK_STATE:
	  {			 
	       m_read_reg(offset, &m_value, sizeof(U32));
	       insertLine(wr.sprintf(" [Control Register]  portnum: %d, ldis(Bit:4): %d, root(Bit:5): %d,",m_value&0xF, 
				     (m_value&0x10)>>4, (m_value&0x20)>>5));
	       insertLine(wr.sprintf("    linkst: %d, hlinkst: %d rlinkst: %d, rhlinkst: %d comtyp: %d, tena(Bit:24): %d"
				     ,(m_value&0x300)>>8,(m_value&0xC00)>>10, (m_value&0x3000)>>12, 
				     (m_value&0xC000)>>14, (m_value&0xF0000)>>16,(m_value&0x1000000)>>24));
	       
	       m_read_reg(offset + 4, &m_value, sizeof(U32));
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 4, m_value));
	       insertLine(wr.sprintf(" [Link Parter Info]  FID: %s, lp_tena(Bit:3): %d", 
				     (const char *)show_FID( m_value&0xFFFFFFF0 ), (m_value&0x8)>>3));
	       
	       m_read_reg(offset + 8, &m_value, sizeof(U32));
	       insertLine(wr.sprintf(" [Error Counters(decimal)]  8B/10B: %d, CRC: %d",
				     (m_value&0xFFFF0000)>>16, (m_value&0xFFFF)));
	       
	       m_read_reg(offset + 0xC, &m_value, sizeof(U32));
	       insertLine(wr.sprintf(" [Counters (decimal)]  Frames: %u, ", m_value));
	       
	       m_read_reg(offset + 0x10, &m_value, sizeof(U32));
	       insertLine(wr.sprintf("                        Lines: %u, ", m_value));
	       
	       m_read_reg(offset + 0x14, &m_value, sizeof(U32));
	       insertLine(wr.sprintf("                        Empty: %u", m_value));
	       
	       //REG_CREDIT:
	       m_read_reg(offset + 0x18, &m_value, sizeof(U32));
	       insertLine(wr.sprintf(" [Credit Counters (decimal)]  wr: async:%02d, isoc:%02d, hp-a:%02d, multi:%02d, ", 
				     m_value&0xFF,(m_value&0xFF00)>>8,(m_value&0xFF0000)>>16,(m_value&0xFF000000)>>24));
	       
	       m_read_reg(offset+0x1C, &m_value, sizeof(U32));              
	       insertLine(wr.sprintf("    addr:%02d, hp-i:%02d, prov:%02d", 
                                     m_value&0xFF, (m_value&0xFF00)>>8,(m_value&0xFF0000)>>16));
	       
	       m_read_reg(offset+0x20, &m_value, sizeof(U32));               
	       insertLine(wr.sprintf("    wr: turns 0:%02d, 1:%02d, 2:%02d, 3:%02d, ",
                                     m_value&0xFF, (m_value&0xFF00)>>8,(m_value&0xFF0000)>>16,(m_value&0xFF000000)>>24));
	       
	       m_read_reg(offset+0x24, &m_value, sizeof(U32));              
	       insertLine(wr.sprintf("    4:%02d, 5:%02d, 6:%02d, 7:%02d",
                                     m_value&0xFF, (m_value&0xFF00)>>8,(m_value&0xFF0000)>>16,(m_value&0xFF000000)>>24));
	       
	       m_read_reg(offset+0x28, &m_value, sizeof(U32));            
	       insertLine(wr.sprintf("    rq: async:%02d, isoc:%02d, hp-a:%02d, multi:na, ", 
                                     m_value&0xf, (m_value&0xF0)>>4,(m_value&0xFF00)>>8));
	       insertLine(wr.sprintf("    addr:%02d, hp-i:%02d, prov:%02d", 
				     (m_value&0xF0000)>>16, (m_value&0xF00000)>>20,(m_value&0xFF000000)>>24));
	       
	       m_read_reg(offset+0x2C, &m_value, sizeof(U32));              
	       insertLine(wr.sprintf("    rq: turns 0:%02d, 1:%02d, 2:%02d, 3:%02d, ",
				     m_value&0xF, (m_value&0xF0)>>4,(m_value&0xF00)>>8,(m_value&0xF000)>>12));
	       
	       insertLine(wr.sprintf("    4:%02d, 5:%02d, 6:%02d, 7:%02d",
				     (m_value&0xF0000)>>16, (m_value&0xF00000)>>20,(m_value&0xF000000)>>24,
				     (m_value&0xF0000000)>>28)); 
	       break;
	  }
	  case SG_SPC_ELPID_PST: // PORT STATE Tb
	  {		
	       if(dev_type == "SG3010")
		    	       insertLine(wr.sprintf(" [Link Map]  P2LMAP: %X",m_value&0x1F));
	       else
		    insertLine(wr.sprintf(" [Link Map]  P2LMAP: %X",m_value&(0x3F >> (6 - elp->num_ents))));
	       
	       m_read_reg(offset + 4, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 4, m_value));
	       
	       insertLine(wr.sprintf(" [Control and Status] PORTUP(Bit:0): %X, ROOT(Bit:2): %X, "
				     "PMTENA: %X, SARENA: %X, RESETDIS: %X.", m_value&0x1, (m_value&0x4)>>2,
				     (m_value&0x10)>>4, (m_value&0x20)>>5, (m_value&0x40)>>6));
	       break;
	  }
	  case SG_SPC_ELPID_ST: // REG_SEGMENT Tb
	  {	
	       if(dev_type == "SG2010")
	       {
		    
		    insertLine(wr.sprintf(" [Path Index/Multicast ID]  PIND : %X",m_value&0x7F));
		    
		    insertLine(wr.sprintf(" [Exit Port/Path Length]    PTHL : %X, PVAL: %X, EXIT: %X", 
					  (m_value&0x700)>>8, (m_value&0x800)>>11, (m_value&0x1000)>>12));
		    
		    insertLine(wr.sprintf(" [First and Last Turn]      TURN0: %X, LAST: %X", 
					  (m_value&0x70000)>>16, (m_value&0x380000)>>19));
	       
		    insertLine(wr.sprintf(" [Channel Control/COS]     SRC_EN: %X, COS: %X", 
					  (m_value&0x1000000)>>24, (m_value&0xE000000)>>25));
		    
		    m_read_reg(offset + 4, &m_value, 4);
		    insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 4, m_value));
		    
		    insertLine(wr.sprintf(" [Sourse Channel ID]        SRCID: %02X", m_value&0x7));
		    
		    insertLine(wr.sprintf(" [Destination Channel ID]   DCHID: %02X", (m_value&0xFF00)>>8));
		    
		    insertLine(wr.sprintf(" [MSB Address]            MSBADDR: %03X", (m_value&0x1FF0000)>>16));
	       }
	       else if(dev_type == "SG3010") // or M_SPC_ELPID_TDMPLT ELP ID 0x80000001
	       {
		    insertLine(wr.sprintf(" [Channel Buffer Primary Control] ChBufEna: %X, TxOutRxIn: %X, TxPathAMcstEna: %X,",
					  m_value&0x1, (m_value&0x2)>>1, (m_value&0x4)>>2)); 
		    insertLine(wr.sprintf( "   TxPathBMcstEna: %X, TxPathAIsocVal: %X, TxPathBIsocVal: %X",
					  (m_value&0x8)>>3, (m_value&0x10)>>4, (m_value&0x20)>>5));
	       
		    insertLine(wr.sprintf("    CoS Path A: %02X, LastAddrPathA: %02X, DestChPathA: %02X", 
					  (m_value&0x3000)>>12, (m_value&0x7F0000)>>16, (m_value&0x7F000000)>>24));
		    
		    m_read_reg(offset + 4, &m_value, 4);
		    insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 4, m_value));

		    insertLine(wr.sprintf(" [Channel Buffer Primary Path] PathA: %06X, ENA_Port0: %X, ENA_Port1: %X",
					  m_value&0x1FFFFF, (m_value&0x400000)>>22, (m_value&0x800000)>>23));
		    
		    m_read_reg(offset + 8, &m_value, 4);
		    insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 8, m_value));
		    
		    insertLine(wr.sprintf(" [Channel Buffer Secondary Control] CoS Path B: %02X, LastAddrPathB: %02X, DestChPathB: %02X", 
					  (m_value&0x3000)>>12, (m_value&0x7F0000)>>16, (m_value&0x7F000000)>>24));
		    
		    m_read_reg(offset + 0xC, &m_value, 4);
		    insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 0xC, m_value));

		    insertLine(wr.sprintf(" [Channel Buffer Secondary Path] PathB: %06X, ENA_Port0: %X, ENA_Port1: %X",
					  m_value&0x1FFFFF, (m_value&0x400000)>>22, (m_value&0x800000)>>23));
	       }
	       break;
	  }		
	  case SG_SPC_ELPID_PT: // PATH Tb
	  {			 
	       if(dev_type == "SG2010")
	       {
		    
		    insertLine(wr.sprintf(" [PATH]  Turn 1: %o", m_value&07));
		    insertLine(wr.sprintf("         Turn 2: %o",(m_value&070)>>3));
		    insertLine(wr.sprintf("         Turn 3: %o",(m_value&0700)>>6));
		    insertLine(wr.sprintf("         Turn 4: %o",(m_value&07000)>>9));
		    insertLine(wr.sprintf("         Turn 5: %o",(m_value&070000)>>12));
	       }
	       else if(dev_type == "SG3010") // or M_SPC_ELPID_SROM ELP ID 0x80000002
	       {
		    showElpTable(elp, dev_type);
	       }
	       break;
	  }  
	  case SG_SPC_ELPID_DCT:
	  {		
	       reg->num_regs = 2;
	       U64 u64value;
	       m_read_reg(offset, (U32 *)&u64value, 4);
	       u64value = u64value>>12;
	       insertLine(" [Translation Adress]  DCTA:" + u64toString(u64value) );
	       m_read_reg(offset + 8, (U32 *)&u64value, 4);
	       ((U32 *)&u64value)[0] = (((U32 *)&u64value)[0])&0xFFFFF000;
	       ((U32 *)&u64value)[1] = (((U32 *)&u64value)[1])&0x1FFF;
	       u64value = u64value>>12;
	       insertLine(" [Offset Range]        DCAC:" + u64toString(u64value) );
	       m_value = ((U32 *)&u64value)[1];
	       insertLine(wr.sprintf(" [Control]            DCPPE: %X", (m_value&0x10000)>>16));

	       reg->num_regs = 1;
	       m_read_reg(offset + 16, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 16, m_value));
	       
	       insertLine(wr.sprintf(" [Path Protection 0]  DCFPR: %03X, INPUT: %X, PTHSEL: %X",
				     m_value&0xFFFFFF, (m_value&0x1000000)>>24, (m_value&0x10000000)>>28));

	       m_read_reg(offset + 20, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 20, m_value));
	       
	       insertLine(wr.sprintf(" [Path Protection 1]  DCFPR: %03X, INPUT: %X, PTHSEL: %X",
				     m_value&0xFFFFFF, (m_value&0x1000000)>>24, (m_value&0x10000000)>>28));
	       break;
	  }
	  case SG_SPC_ELPID_SCT:
	  {		
	       reg->num_regs = 2;
	       U64 u64value;
	       m_read_reg(offset, (U32 *)&u64value, 4);
	       u64value = (u64value&0xFFFFF000)>>12;
	       ((U32 *)&u64value)[0] = (((U32 *)&u64value)[0])&0xFFFFF000;
	       ((U32 *)&u64value)[1] = (((U32 *)&u64value)[1])&0x1FFF;
	       u64value = u64value>>12;
	       insertLine(" [Translation Adress]  SCTW:" + u64toString(u64value) );

	       m_read_reg(offset + 8, (U32 *)&u64value, 4);
	       u64value = (u64value&0xFFFFF000)>>12;
	       ((U32 *)&u64value)[0] = (((U32 *)&u64value)[0])&0xFFFFF000;
	       ((U32 *)&u64value)[1] = (((U32 *)&u64value)[1])&0x1FFF;
	       u64value = u64value>>12;
	       insertLine(" [Address Range]       SCAR:" + u64toString(u64value) );

	       m_value = ((U32 *)&u64value)[1];
	       insertLine(wr.sprintf(" [Control]            SCPRA: %03X, PRE_ENA: %X, WA_ENA: %X",
				     (m_value&0x1FF0000)>>16, (m_value&0x4000000)>>26, m_value>>31));
	       break;
	  }  	
          case SG_SPC_ELPID_MCGT: // MultiCast Reg Tb
	  {			  	       
	       insertLine(wr.sprintf(" [MultiCast Reg] MGPORT: %X, MGACK: %X, NTS: %X, NSL: %X, CLRACK: %X, "
				     "MGINPUT: %X.", m_value&0x3, (m_value&0x30000)>>16, (m_value&0x2000000)>>25,
				     (m_value&0x4000000)>>26,(m_value&0x8000000)>>27, (m_value&0x10000000)>>28));
	       break;
	  }
          case SG_SPC_ELPID_REGPP: // REG Path Prote
	  {			  	       
	       insertLine(wr.sprintf(" [REG Path Protection] RPP: %06X, INPUT: %X, PPEN: %X.",
				     m_value&0x1FFFFF, (m_value&0xE00000)>>21, (m_value&0x80000000)>>31));
	       break;
	  }
	  case SG_SPC_ELPID_PMT: // PORT MAP Tb  
	  {			  
	       insertLine(wr.sprintf(" [Port Map Command and Bridge Control]  CMDP: %04X,    BCP: %04X.",
				     m_value&0xFFFF, (m_value&0xFFFF000)>>16));
	       
	       m_read_reg(offset + 4, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 4, m_value));
	       
	       insertLine(wr.sprintf(" [Port Map Numbers]        PRBUS: %02X, SECBUS:   %02X, SUBBUS:   %02X.",
				     m_value&0xFF, (m_value&0xFF00)>>8,(m_value&0xFF0000)>>16));
	       m_read_reg(offset + 8, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 8, m_value));
	       
	       insertLine(wr.sprintf(" [Port Map I/O Base and Limit]          PIOB:    %X,   PIOL:    %X.",
				     (m_value&0xF0)>>4, (m_value&0xF00)>>12));
	       m_read_reg(offset + 0xC, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 0xC, m_value));
	       
	       insertLine(wr.sprintf(" [Port Map Memory Base and Limit]        PMB:  %03X,    PML:  %03X.",
				     (m_value&0xFFFF0)>>4, (m_value&0xFFF00000)>>20));
	       m_read_reg(offset + 0x10, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 0x10, m_value));
	       
	       insertLine(wr.sprintf(" [Port Map Prefetch Mem Base and Limit] PPMB:  %03X,   PPML:  %03X.",
				     (m_value&0xFFFF0)>>4, (m_value&0xFFF00000)>>20));

	       m_read_reg(offset + 0x14, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value [Port Map Prefetch Mem Base Upper 32 Bits]"
				     " PPMBU: is: %08X",offset + 0x14, m_value));
	       
	       m_read_reg(offset + 0x18, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value [Port Map Prefetch Mem Limit Upper 32 Bits]"
				     "PPMBU: is: %08X",offset + 0x18, m_value));

	       m_read_reg(offset + 0x1C, &m_value, 4);
	       insertLine(wr.sprintf("offset: %08X, 4 bytes reg value is: %08X",offset + 0x1C, m_value));
	       
	       insertLine(wr.sprintf(" [Port Map I/O Base and Limit Upper 16 Bits]         PIOBU: %04X, PIOLU: %04X.",
				     m_value&0xFFFF, (m_value&0xFFFF000)>>16));
	       break;
	       case SG_SPC_ELPID_SEM:
		    elp->num_ents = 1;
		    elp->offset   = offset;
		    showElpTable(elp, dev_type);
		    break;
	       case SG_SPC_ELPID_SGF:
	       case M_SPC_ELPID_SGF:
	       case SG_SPC_ELPID_VPD:
		    showElpTable(elp, dev_type);
		    break;
	  }
	  default:
	       insertLine("Field recognition not implemented.");
     }
}
//////////////////////////////////////////////////////////////////////////////////     
void SvCommandLine::blink_command()
{
     if (numParameters() < 2) {
           insertLine("usage: leds fid(f) [link number(d)]");
          return;
     }
     if( !sg_isDriverOpen ){
	  insertLine("StarView failed to open connection with the driver.");
	  return;
     } 
     QString wr;
     if (ParseFID(getParameter( 1 ),&m_fid) != MSG_SUCCESS) {
	  insertLine(wr.sprintf( "Error: bad FID %s",(const char *)getParameter( 1 )));
	 return;
     }
	 U32 value;	
     char *dev_type;
     int known_device = 0; 

     blink = new Blink();
     if(!blink || !blink->reg) 
     {
	  insertLine("Error: unable to allocate blink obj");
	  return;
     }
     if (numParameters() > 2) 
	blink->link = getParameter( 2 ).toInt(&ok, 10);    


     blink->reg->version      = 0;
     blink->reg->num_regs     = 1;     
     blink->reg->fid          = m_fid;       
     blink->reg->per_reg_size = sizeof(U32);     
     blink->reg->buf          = &value; 

     value = 0;
     blink->reg->offset = spc_offset+0x0;
     if( m_ioctl_reg_read( blink->reg ) )
     {
	  insertLine(wr.sprintf( "Error: m_ioctl_reg_read IOCTL_FABRIC failed offset %08X", blink->reg->offset));
	  delete blink;
	  blink = 0;
	  return;
     }
     blink->ven_id = value;

     value = 0;
     blink->reg->offset = spc_offset+0x4;
     if( m_ioctl_reg_read( blink->reg ) )
     {
	  insertLine(wr.sprintf( "Error: m_ioctl_reg_read IOCTL_FABRIC failed offset %08X", blink->reg->offset));
	  delete blink;
	  blink = 0;
	  return;
     }
     blink->dev_id = value;
     
     value = 0;
     blink->reg->offset = spc_offset+0xC;
     if( m_ioctl_reg_read( blink->reg ) )
     {
	  insertLine(wr.sprintf( "Error: m_ioctl_reg_read IOCTL_FABRIC failed offset %08X", blink->reg->offset));
	  delete blink;
	  blink = 0;
	  return;
     }
     blink->revision = value;

     dev_type = (char*) "Unknown";
     
     if ((blink->ven_id == STARGEN_ID) && (blink->dev_id == SG2010_ID)) {
          dev_type = (char*) "SG2010";
          known_device = 1;
	  blink->reg_offset = ARUBA_CHAN_255_CSR_OFFSET + ALEDCNTRL;   /* 0x4000 + 8 LED Control */
     }
     if ((blink->ven_id == STARGEN_ID) && (blink->dev_id == SG3010_ID)) {
          dev_type = (char*) "SG3010";
          known_device = 1;
	  blink->reg_offset = M_LEDCNTRL;   /*  LED Control M_SFR_BS + 0x2600 = 0x3600 */
	  blink->led_num = 2;
     }
     if ((blink->ven_id == STARGEN_ID) && (blink->dev_id == SG1010_ID)) {
          dev_type = (char*) "SG1010";
          known_device = 1;
	  blink->max_link_number = SG_SvSG1010_CURRENT_PORT_MAX; //6
	  blink->reg_offset = BLEDCNTRL; /* 0x0930 LED Control */
     }    
     if (!known_device) {
          insertLine(wr.sprintf(" %s device.",dev_type));
	  delete blink;
	  blink = 0;
          return;
     }
     //read LEDx  
     blink->leds_state = 0;
     blink->reg->num_regs     = 1;     
     blink->reg->per_reg_size = 4;     
     blink->reg->offset       = blink->reg_offset;         
     blink->reg->buf          = &blink->leds_state; 
     
     if( m_ioctl_reg_read( blink->reg ) )
     {
	insertLine(wr.sprintf( "Error: read LEDx Control mode IOCTL_FABRIC failed offset %08X", blink->reg->offset));
	delete blink;
	blink = 0;
	return;
     }     
      //read LEDx Control mode 
     blink->reg->offset   = blink->reg_offset + 0x3;         
     blink->reg->buf      = &blink->mode_value; 
     blink->reg->per_reg_size = 1;     
    
     if( m_ioctl_reg_read( blink->reg ) )
     {
	  insertLine(wr.sprintf( "Error: read LEDx Control mode IOCTL_FABRIC failed offset %08X", blink->reg->offset));
	  delete blink;
	  blink = 0;
	  return;
     }
     if (blink->link == -1) 
     {
	  for(int i = 0; i < blink->max_link_number; i++)
	       blink->mode_value = SG_SET_BIT((U8)blink->mode_value, i);
	  //set LEDx Control mode to software state
	  if( m_ioctl_reg_write( blink->reg ) )
	  {
	     insertLine(wr.sprintf( "Error: m_ioctl_reg_write IOCTL_FABRIC failed offset %08X", blink->reg->offset));
	       delete blink;
	       blink = 0;
	       return;
	  }      
	  blink->link_offset = 3;
     }          
     else
     {
	  if ((int)blink->link < 0 || blink->link >= blink->max_link_number) {
	       insertLine(wr.sprintf("Error: link number %d.",blink->link));
	       delete blink;
	       blink = 0;
	       return;
	  }
	  blink->mode_value = SG_SET_BIT((U8)blink->mode_value, blink->link );
	  //set LEDx Control mode to software state
	  if( m_ioctl_reg_write( blink->reg ) )
	  {	
	     insertLine(wr.sprintf( "Error: m_ioctl_reg_write IOCTL_FABRIC failed offset %08X", blink->reg->offset));
	       delete blink;
	       blink = 0;
	       return;
	  }      
	  blink->reg_offset = int(blink->reg_offset + int(blink->link/2));
	  blink->link_offset = int((blink->link%2)*blink->led_num);
     }
     blink->mode_value = (blink->mode_value | 0xFF)<<24;
     connect( blink, SIGNAL(timeout()), this,SLOT(blinkTheLid()) );
     insertLine("press any key to stop");
     setFocus();
     end();
     blink->start(1, true);
}
void SvCommandLine::blinkTheLid()
{
   QString wr;
   U32 reg_value = 0;
   blink->reg->offset       = spc_offset + 0;         
   blink->reg->per_reg_size = sizeof(U32);     
   blink->reg->buf          = &reg_value; 
   
   if ( m_ioctl_reg_read( blink->reg ) || reg_value != STARGEN_ID)
   {
      insertLine(wr.sprintf( "Error: blinkTheLid: m_ioctl_reg_read IOCTL_FABRIC failed offset %08X", blink->reg->offset));
      blink->stop();
      blink->disconnect( this );
      delete blink;
      blink = 0;
      isExecutingGoback = false;
      cursor_back();
      return;
   }
   blink->reg->per_reg_size = 1;     
   blink->reg->offset       = blink->reg_offset;         

   if( blink->link == -1)
   {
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
	if(blink->dev_id == SG1010_ID)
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
   }
   else
   {
	reg_value = 0;
	reg_value = SG_SET_BIT((U8)reg_value, (blink->link_offset + (blink->mask)++) );
	
	if( m_ioctl_reg_write( blink->reg ) )
	{
	     qWarning("blinkTheLid: IOCTL_FABRIC_write_one_reg failed.");	       
	}      
	if(blink->mask%blink->led_num == 0)
	       blink->mask = 0;
   }
   blink->start(120, true);
} 
void SvCommandLine::stop_blink_command()
{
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
     blink->reg->offset = int(blink->reg_offset - int(blink->link/2));
     blink->reg->per_reg_size = 4;     

     if( m_ioctl_reg_write( blink->reg ) )
     {
	  qWarning("stop_blink_command: IOCTL_FABRIC_write_one_reg failed.");	       
     }      
     delete blink;
     blink = 0;
     isExecutingGoback = false;
     cursor_back();	
}
void SvCommandLine::quit_Blink_Command()
{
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
     blink->reg->offset = int(blink->reg_offset - int(blink->link/2));
     blink->reg->per_reg_size = 4;     

     if( m_ioctl_reg_read( blink->reg ) )
     {
	  qWarning("quit_Blink_Command: IOCTL_FABRIC_read_one_reg failed.");	       
     }
     delete blink;
     blink = 0;
     isExecutingGoback = false;
     cursor_back();	
}
//-----------------------------------------------------------------------------conn_command
void SvCommandLine::conn_command()
{
     enum connTypes {CMD_CONN_MAKE,CMD_CONN_MAKEFIX,CMD_CONN_MAKEALT,CMD_CONN_SHOW,CMD_CONN_REMOVE,CMD_CONN_REMOVE_ALT};
     U8 command = 0;
     int found = 0;
     bool ok;
     QString wr;

     if (numParameters() == 1)
     {
          insertLine("usage: conn -show (-sh) [-vb]");
          insertLine("usage: conn -make (-mk) src(f) dst(f) addr(x) size(x) CoS(d) 255_flag(b)");
          insertLine("usage: conn -makefix (-mkf) src(f) dst(f) addr(x) size(x) CoS(d) 255_flag(b) path(f)"); 
	  insertLine("usage: conn -makealt (-mka) src(f) dst(f) addr(x) size(x) CoS(d) 255_flag(b) path(f) conn_handle(x)");  
          insertLine("usage: conn -remove (-rm) conn_handle(x) src(f)");
          return;
     }
     else
     {
          if ((getParameter(1) == "-make")||(getParameter(1) == "-mk")){ command = CMD_CONN_MAKE; found = 1;}
          else if ((getParameter(1) == "-makefix")||(getParameter(1) == "-mkf")) { command = CMD_CONN_MAKEFIX; found = 1;}
          else if ((getParameter(1) == "-makealt")||(getParameter(1) == "-mka")) { command = CMD_CONN_MAKEALT; found = 1;}
          else if ((getParameter(1) == "-show")||(getParameter(1) == "-sh")) { command = CMD_CONN_SHOW; found = 1;}
          else if ((getParameter(1) == "-remove")||(getParameter(1) == "-rm")) { command = CMD_CONN_REMOVE; found = 1;}
     }
     if (!found)
     {
          insertLine("usage: conn -show (-sh) [-vb]");
          insertLine("usage: conn -make (-mk) src(f) dst(f) addr(x) size(x) CoS(d) 255_flag(b)");
          insertLine("usage: conn -makefix (-mkf) src(f) dst(f) addr(x) size(x) CoS(d) 255_flag(b) path(f)"); 
	  insertLine("usage: conn -makealt (-mka) src(f) dst(f) addr(x) size(x) CoS(d) 255_flag(b) path(f) conn_handle(x)");  
          insertLine("usage: conn -remove (-rm) conn_handle(x) src(f)");
     }
     else 
     {
          if( !sg_isDriverOpen ){
               insertLine("StarView failed to open connection with the driver.");
               return;
          } 
          switch(command) {
//----------------------------------------------------------------------------------CONN_MAKE:
          case CMD_CONN_MAKE:
          case CMD_CONN_MAKEFIX:
          case CMD_CONN_MAKEALT:
          {
               S32 status = SG_ERROR;
               U8 chan255Flag;
	       QString srcfid_str, dstfid_str;	       
               sg_make_conn_ioctl_t * co;
                    
               if (numParameters() >= 8){
                    co = new sg_make_conn_ioctl_t;
                    if (co == 0) {
                         qWarning("Error: unable to allocate connection opctl");
                         insertLine("Error: unable to allocate connection opctl");
                         return;
                    }
                    memset(co, 0, sizeof(sg_make_conn_ioctl_t));
                    co->version = m_fabric_version;
		    
		    srcfid_str = getArgument("-srcfid", 0);
		    if(srcfid_str == "")
			 srcfid_str = getParameter( 2 );

                    if (ParseFID(srcfid_str,&co->path_spec.src.fid) != MSG_SUCCESS) {
                         insertLine(wr.sprintf( "Error: bad src FID %s",(const char *)srcfid_str));
			 delete co;
			 co = 0;		    
                         return;
                    }
		    dstfid_str = getArgument("-dstfid", 0);
		    if(dstfid_str == "")
			 dstfid_str = getParameter( 3 );

                    if (ParseFID(dstfid_str,&co->path_spec.dst.fid) != MSG_SUCCESS) {
                         insertLine(wr.sprintf("Error: bad dst FID %s",(const char *)dstfid_str));
			 delete co;
			 co = 0;		    
                         return;
                    }   
                    if(numParameters() >= 4){
			 if(getParameter( 4 ).length() > 8)
			 {
			      co->path_spec.dst.trans_addr = 
				   getParameter( 4 ).left( getParameter( 4 ).length() - 8 ).toULong(&ok, 16); 
				   co->path_spec.dst.trans_addr = co->path_spec.dst.trans_addr << 32;
			      co->path_spec.dst.trans_addr |= getParameter( 4 ).right( 8 ).toULong(&ok, 16); 
			 }
			 else
			      co->path_spec.dst.trans_addr = getParameter( 4 ).toULong(&ok, 16); 
	
			 if(getParameter( 5 ).length() > 8)
			 {
			      co->path_spec.size = 
				   getParameter( 5 ).left( getParameter( 5 ).length() - 8 ).toULong(&ok, 16);
				   co->path_spec.size = co->path_spec.size << 32;
			      co->path_spec.size |= getParameter( 5 ).right( 8 ).toULong(&ok, 16);
			 }
			 else
			      co->path_spec.size = getParameter( 5 ).toULong(&ok, 16);

                         co->path_spec.CoS         = getParameter( 6 ).toUShort(&ok, 16);
			 co->path_spec.dst.flags   = 0;
			 co->path_spec.dst.channel = 0; 
                         chan255Flag               = getParameter( 7 ).toUShort(&ok, 10);
                         if(chan255Flag){
			      // co->path_spec.dst.flags  |= SG_DST_USE_CHANNEL;
                              co->path_spec.dst.channel = 255; 
                              co->path_spec.CoS         = SG_CONN_CH255_CLASS;
                         }
			 else
			 {
			      if(co->path_spec.CoS == 3 || co->path_spec.CoS == 4)
			      {
				   insertLine("Error: Wrong CoS");
				   delete co;
				   co = 0;		    
				   return;
			      }
			 }
                    } 
                    if (numParameters() >= 9) {
			 co->path_spec.flags = SG_FIXED_PATH;
                         if (ParseFID(getParameter( 8 ),&co->path_spec.u0.turn_path) != MSG_SUCCESS) {
                              insertLine(wr.sprintf("Error: bad FID %s",(const char *)getParameter( 8 )));
			      delete co;
			      co = 0;		    
                              return;
                         }
                    }               
                    if (numParameters() >= 10) {
                         co->path_spec.flags = SG_ALTERNATE_PATH;
			 if(getParameter( 9 ).length() > 8)
			 {
			      co->path_spec.conn_handle = 
				   getParameter( 9 ).left( getParameter( 9 ).length() - 8 ).toULong(&ok, 16); 
			      co->path_spec.conn_handle = (sg_conn_handle_t)(co->path_spec.conn_handle << 32);
			      co->path_spec.conn_handle |= (sg_conn_handle_t)getParameter( 9 ).right( 8 ).toULong(&ok, 16);
			 }
			 else
			      co->path_spec.conn_handle = (sg_conn_handle_t)getParameter( 9 ).toULong(&ok, 16);
                    }
    
                    status = m_make_ioctl_conn(co);

                    if (status != SG_SUCCESS) {
                         insertLine("Error: connection unsuccessful");
			 isFidInTheGraph(co->path_spec.src.fid);
			 isFidInTheGraph(co->path_spec.dst.fid);
			 if(co->path_spec.u0.turn_path == 0xFFFFFFFF)
			 {
			    insertLine("connection lost");
			    SG_PRINT("Error: connection unsuccessful, connection lost\n");
			 }
                    }
                    else {
                         insertLine( wr.sprintf( "srcFid: %s conn handle: %s",
                                                 (const char *)getParameter( 2 ),         
                                                 (const char *)u64toString(co->path_spec.conn_handle) ) ); 
                    }           
                    delete co;
                    co = 0;
               }                   
               else {
                    insertLine("usage: conn -make (-mk) src(f) dst(f) addr(x) size(x) CoS(d) 255_flag(b)");
               }
               break;
          }
//--------------------------------------------------------------------------------REMOVE
          case CMD_CONN_REMOVE: 
          {
               S32 status = SG_ERROR;
               sg_remove_conn_ioctl_t * co;

               if (numParameters() == 4){
                    co = new sg_remove_conn_ioctl_t;
                    if (co == 0) {
                         insertLine("Error: unable to allocate connection opctl");
                         return;
                    }
                    memset(co, 0, sizeof(sg_remove_conn_ioctl_t));
                    co->version = m_fabric_version;
			 if(getParameter( 2 ).length() > 8)
			 {
			      co->path_spec.conn_handle = 
				   getParameter( 2 ).left( getParameter( 2 ).length() - 8 ).toULong(&ok, 16); 
			      co->path_spec.conn_handle = (sg_conn_handle_t)(co->path_spec.conn_handle << 32);
			      co->path_spec.conn_handle |= (sg_conn_handle_t)getParameter( 2 ).right( 8 ).toULong(&ok, 16);
			 }
			 else
			      co->path_spec.conn_handle = (sg_conn_handle_t)getParameter( 2 ).toULong(&ok, 16);
                    // get the source fid from the user
                    if (ParseFID(getParameter(3),&co->path_spec.src.fid) != MSG_SUCCESS) {
                         insertLine(wr.sprintf("Error: bad FID %s",(const char *)getParameter(3)));
			 delete co;
			 co = 0;		    
                         return;
                    }
                    // call into the fabric to remove a connection
                    status = m_drop_ioctl_conn(co);

                    if (status != SG_SUCCESS) {
                         insertLine("Error: connection removal unsuccessful");
			 isFidInTheGraph(co->path_spec.src.fid);
			 if(co->path_spec.u0.turn_path == 0xFFFFFFFF)
			 {
			    insertLine("connection lost");
			    SG_PRINT("Error: connection removal unsuccessful, connection lost\n");
			 }
                    }
                    else {
                         insertLine(wr.sprintf("conn handle: %s removed.",
                                               (const char *)u64toString(co->path_spec.conn_handle) ) );        
                    }
                    delete co;
                    co = 0;
               }
               else {
                    insertLine("usage: conn -remove (-rm) conn_handle(x) src(f)");
               }
               break;
          }
//--------------------------------------------------------------------------------SHOW
          case CMD_CONN_SHOW: 
          {
	       int verb_flag = 0;
               if (numParameters() > 2)
               {
		    if (getParameter(2) == "-vb")
			 verb_flag = 1;
		    else
		    {
			 insertLine("usage: conn -show (-sh) [-vb]");
			 return;
		    }
               }                              
               S32 status = SG_ERROR;         
               int  i, count = 0;       
               QString showConn;

	       sg_get_lfid_ioctl_t *local_node; 
               sg_get_nxt_node_ioctl_t *node = new sg_get_nxt_node_ioctl_t;       
               
               if ( node == 0 ) {
                    insertLine("Error: unable to allocate sg_get_nxt_node_ioctl_t");
                    return;
               }   
	       local_node = new sg_get_lfid_ioctl_t;
	       if ( local_node == 0 ) {
		  insertLine("CMD_CONN_SHOW Error: unable to allocate sg_get_lfid_ioctl_t");
		  delete node;
		  return;
	       }              
	       memset(local_node, 0, sizeof(sg_get_lfid_ioctl_t));
	       memset(node, 0, sizeof(sg_get_nxt_node_ioctl_t));
	       /* call only for remote svagent to
		  set first one needs prev_fid set to -1 */
	       if( m_get_ioctl_lnode( local_node ) )
	       {            
		  delete local_node;
		  delete node;
		  insertLine("CMD_CONN_SHOW Error: IOCTL_FABRIC_GET_LOCAL_FID failed !");
		  return;
	       }	       
               /* first one needs prev_fid set to -1 */
               node->prev_fid =(U32)( -1);
	       delete local_node;

               insertLine("                                                                       ");
//--------------------------------------------------------------------------------------------ioctl_filter( NOD_ID, node )
               while ( !m_get_ioctl_node( node ) )
               {
                    if(node->curr_fid == (U32)( -1))    
                    {
                         delete node;
			 node = 0;
                         return;
                    }
                    if((node->fid_type != SV_SG_EDGE) && (node->fid_type != SV_SG_SWITCH))
                    {
                         insertLine(wr.sprintf("Error: Class ID is %d  FID: %s (%08X).",node->fid_type, 
					       (const char *)show_FID( node->curr_fid ),node->curr_fid));
                         delete node;
			 node = 0;
			 return;
                   }
		    count++;
		    if(count > 500)
                    {
		       insertLine("More then 500 nodes!");
		       m_delete_new_sg_node_reg_lfid_ioctl();
		       return;
                    }
                    status = SG_SUCCESS;
                    node->prev_fid = node->curr_fid;
//----------------------------------------------------------------------------------------------get_ioctl_conn  
                    m_get_ioctl_conn( node->curr_fid );

		    if(m_getConnNum() != 0 )
		    {
			 insertLine(wr.sprintf("FID: %s (%08X).", (const char *)show_FID( node->curr_fid ), 
					       node->curr_fid));
			 
			 for( i = 0; i < m_getConnNum(); i++)
			 {        
			      showConn = "";
			      QTextStream s( &showConn, IO_WriteOnly | IO_Translate );
			      
			      m_print_conn(s, i, verb_flag);
			      
			      insertLine( showConn); 
			 }    
		    }                                              
               }
               if (status == SG_ERROR) {
                    insertLine("Error: graph object return error");
               }              
               delete node;
               node = 0;
               break;
          } 
          default:
               insertLine(wr.sprintf("unknown: %s %s\n", 
                                     (const char *)getParameter(0), 
                                     (const char *)getParameter(1)));
          }
     }    
}//-------------------------------------------end conn_command
void SvCommandLine::mcast_command()
{
     enum mkTypes {CMD_MCAST_MAKE,CMD_MCAST_SHOW,CMD_MCAST_REMOVE};
     U8 command = 0;
     int found = 0;
     QString wr;

     if (numParameters() == 1)
     {
	  insertLine("usage: mcast(mc) -show (-sh) [group numbers (d)...]");
          return;
     }
     else
     {
          if ((getParameter(1) == "-show") || (getParameter(1) == "-sh")) 
	  { command = CMD_MCAST_SHOW; found = 1; }
     }
     if (!found)
     {
	  insertLine("usage: mcast(mc) -show (-sh) [group numbers (d)...]");
          return;
     }
     if( !sg_isDriverOpen ){
	  insertLine("StarView failed to open connection with the driver.");
	  return;
     } 
     switch(command) {
     case CMD_MCAST_SHOW:
     {
	U32 prev_mcast_group_num = (U32)(-1);/* first rev_mcast_group_num must be set to -1 */
	int mcast_group_count = 0, mcast_dst_count = 0;
	int group_state_stamp = 0, member_state_stamp = 0;
	sg_mcast_dest_t dst_member;
	sf_get_nxt_mcast_group_ioctl_t *mcast_group = 
	   new sf_get_nxt_mcast_group_ioctl_t;

	int fid_w = 5 + SvIOCTL::m_maxTC; 
	if(SvIOCTL::m_maxTC == 0)
	   fid_w = 6;	
	mcast_group->mcast_spec.mcast_group_num = 0;

	if(numParameters() == 2)
	{	
	/* loop through all mcast groups */ 
	while (mcast_group->mcast_spec.mcast_group_num != (U32)-1) 
	{
	     memset(mcast_group, 0, sizeof(sf_get_nxt_mcast_group_ioctl_t));
	     mcast_group->prev_mcast_group_num = prev_mcast_group_num;

	     if (m_get_ioctl_mcast_group(mcast_group) == SG_ERROR) {
	      insertLine(wr.sprintf("Error: ioctl MCAST_GROUP failed group_num %d",
				    mcast_group_count));
	      qWarning(" ioctl SF_IOCG_MCAST_GROUP failed group_num %d", mcast_group_count);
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
		 insertLine(wr.sprintf("new group_state_stamp %08X != prev. group_state_stamp %08X\n",
			  mcast_group->group_state_stamp, group_state_stamp));
		 delete mcast_group;
		 return;
	      }
	      mcast_group_count++;

	      insertLine(wr.sprintf
	      ("srcFID:%" + wr.sprintf("%d",fid_w) + "s (%08X), groupNum %2d, dstCount %d, flags 0x%X, dstChn %d, handle%s, size%s:",
	       (const char *)show_FID(mcast_group->mcast_spec.src_fid), 
	       mcast_group->mcast_spec.src_fid, mcast_group->mcast_spec.mcast_group_num,
	       mcast_group->mcast_spec.member_count, mcast_group->mcast_spec.flags,
	       mcast_group->mcast_spec.dest_channel,
	       (const char *)u64toString(mcast_group->mcast_spec.mcast_handle),
	       (const char *)u64toString(mcast_group->mcast_spec.size)));
	      	      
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
		    insertLine(wr.sprintf("Error: ioctlm_get_ioctl_mcast_member failed mcast_dst_count %d",
					  mcast_dst_count));
		    qWarning("*** ioctl m_get_ioctl_mcast_member failed mcast_dst_count %d",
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
		       insertLine(wr.sprintf(" new member_state_stamp %08X != prev. member_state_stamp %08X\n",
					     mcast_group->member_state_stamp, member_state_stamp));
		       delete mcast_group;
		       return;
		    }
		    mcast_dst_count++;
		    insertLine(wr.sprintf
		    (" dstFID%" + wr.sprintf("%d",fid_w) + 
		     "s (%08X), transAddres%s, flags 0x%X, prot0 0x%08X, prot1 0x%08X",
		     (const char *)show_FID(mcast_group->mcast_spec.members[0].fid), 
		     mcast_group->mcast_spec.members[0].fid, (const char *)
		     u64toString(mcast_group->mcast_spec.members[0].trans_addr),
		     mcast_group->mcast_spec.members[0].flags,
		     mcast_group->mcast_spec.members[0].path_prot[1],
		     mcast_group->mcast_spec.members[0].path_prot[1]));	 
		 }
		 mcast_group->prev_member_fid = mcast_group->mcast_spec.members[0].fid;
		 if(mcast_dst_count > 300)
		 {
		    fprintf( stderr," mcast_dst_count > 300 ???\n");	
		    delete mcast_group;
		    return;
		 }	
	      }
	      if(mcast_dst_count == 0)
		 insertLine(" 0 Multicast group dst member");
	   }
	   prev_mcast_group_num = mcast_group->mcast_spec.mcast_group_num;
	   
	   if (mcast_group_count > 64)
	   {
	      insertLine("mcast_group_count > 64 ???");
	      fprintf( stderr," mcast_group_count == 64 ???\n");	
	      delete mcast_group;
	      return;
	   }	
	} 
	}
	else if(numParameters() > 2)
	{
	   bool ok;
	   U32 paramCount, max_param = 32;
	   U32 group_num[32];
	   memset(group_num, 0xff, sizeof(U32)*32);  

	   for(paramCount = 0; paramCount < max_param; paramCount++)
	   {
	      if(numParameters() > (int)(2 + paramCount))
	      {
		 group_num[paramCount] = getParameter( 2 + paramCount ).toULong(&ok, 10);
	      }
	      else
		 break;
	   }
	   max_param = paramCount;
	/* loop through all mcast groups */ 
	while (mcast_group->mcast_spec.mcast_group_num != (U32)-1) 
	{
	     memset(mcast_group, 0, sizeof(sf_get_nxt_mcast_group_ioctl_t));
	     mcast_group->prev_mcast_group_num = prev_mcast_group_num;

	     if (m_get_ioctl_mcast_group(mcast_group) == SG_ERROR) {
	      insertLine(wr.sprintf("Error: ioctl MCAST_GROUP failed group_num %d",
				    mcast_group_count));
	      qWarning(" ioctl SF_IOCG_MCAST_GROUP failed group_num %d", mcast_group_count);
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
		 insertLine(wr.sprintf("new group_state_stamp %08X != prev. group_state_stamp %08X\n",
			  mcast_group->group_state_stamp, group_state_stamp));
		 delete mcast_group;
		 return;
	      }
	      for(paramCount = 0; paramCount < max_param; paramCount++)
	      {
		 if(mcast_group->mcast_spec.mcast_group_num == group_num[paramCount]) 
		    break;
	      }
	      if(paramCount == max_param)
	      {
		 prev_mcast_group_num = mcast_group->mcast_spec.mcast_group_num;
		 continue;
	      }
	      mcast_group_count++;
	      insertLine(wr.sprintf
	      ("srcFID:%" + wr.sprintf("%d",fid_w) + "s (%08X), groupNum %2d, dstCount %d, flags 0x%X, dstChn %d, handle%s, size%s:",
	       (const char *)show_FID(mcast_group->mcast_spec.src_fid), 
	       mcast_group->mcast_spec.src_fid, mcast_group->mcast_spec.mcast_group_num,
	       mcast_group->mcast_spec.member_count, mcast_group->mcast_spec.flags,
	       mcast_group->mcast_spec.dest_channel,
	       (const char *)u64toString(mcast_group->mcast_spec.mcast_handle),
	       (const char *)u64toString(mcast_group->mcast_spec.size)));
	      	      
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
		    insertLine(wr.sprintf("Error: ioctlm_get_ioctl_mcast_member failed mcast_dst_count %d",
					  mcast_dst_count));
		    qWarning("*** ioctl m_get_ioctl_mcast_member failed mcast_dst_count %d",
			     mcast_dst_count);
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
		       insertLine(wr.sprintf(" new member_state_stamp %08X != prev. member_state_stamp %08X\n",
					     mcast_group->member_state_stamp, member_state_stamp));
		       delete mcast_group;
		       return;
		    }
		    mcast_dst_count++;
		    insertLine(wr.sprintf
		    (" dstFID%" + wr.sprintf("%d",fid_w) + 
		     "s (%08X), transAddres%s, flags 0x%X, prot0 0x%08X, prot1 0x%08X",
		     (const char *)show_FID(mcast_group->mcast_spec.members[0].fid), 
		     mcast_group->mcast_spec.members[0].fid, (const char *)
		     u64toString(mcast_group->mcast_spec.members[0].trans_addr),
		     mcast_group->mcast_spec.members[0].flags,
		     mcast_group->mcast_spec.members[0].path_prot[1],
		     mcast_group->mcast_spec.members[0].path_prot[1]));	 
		 }
		 mcast_group->prev_member_fid = mcast_group->mcast_spec.members[0].fid;
		 if(mcast_dst_count > 300)
		 {
		    fprintf( stderr," mcast_dst_count > 300 ???\n");	
		    delete mcast_group;
		    return;
		 }	
	      }
	      if(mcast_dst_count == 0)
		 insertLine(" 0 Multicast group dst member");
	   }
	   prev_mcast_group_num = mcast_group->mcast_spec.mcast_group_num;
	   
	   if (mcast_group_count > 64)
	   {
	      insertLine("mcast_group_count > 64 ???");
	      fprintf( stderr," mcast_group_count == 64 ???\n");	
	      delete mcast_group;
	      return;
	   }	
	}      
	}
	delete mcast_group;

	if(mcast_group_count > 1)
	   insertLine(wr.sprintf(" %d Multicast groups", mcast_group_count));
	else
	   insertLine(wr.sprintf(" %d Multicast group", mcast_group_count));
	break;
     }
     default:
	insertLine(wr.sprintf("unknown: %s %s\n", 
			      (const char *)getParameter(0), 
			      (const char *)getParameter(1)));
     }
}

bool SvCommandLine::isFidInTheGraph(U32 fid)
{
     QString wr;
     S32 status = SG_ERROR;         
     
     sg_get_lfid_ioctl_t *local_node; 
         sg_get_nxt_node_ioctl_t *node  = new sg_get_nxt_node_ioctl_t;       
     
     if ( node == 0 ) {
	  insertLine("isFidInTheGraph Error: unable to allocate  sg_get_nxt_node_ioctl_t");
	  return false;
     }              
     local_node = new sg_get_lfid_ioctl_t;
     if ( local_node == 0 ) {
	insertLine("CMD_CONN_SHOW Error: unable to allocate sg_get_lfid_ioctl_t");
	delete node;
	return false;
     }              
     memset(local_node, 0, sizeof(sg_get_lfid_ioctl_t));
     memset(node, 0, sizeof(sg_get_nxt_node_ioctl_t));
     /* call only for remote svagent to
	set first one needs prev_fid set to -1 */
     if( m_get_ioctl_lnode( local_node ) )
     {            
	delete local_node;
	delete node;
	insertLine("isFidInTheGraph Error: IOCTL_FABRIC_GET_LOCAL_FID failed !");
	return false;
     }	       
     /* first one needs prev_fid set to -1 */
     node->prev_fid =(U32)( -1);
     delete local_node;
     
     while ( !m_get_ioctl_node( node ) )
     {
	  if(node->curr_fid == (U32)( -1))    
	  {
	     insertLine(wr.sprintf("FID: %s(%08X) not in the graph.", 
				   (const char *)show_FID( fid ), fid));  
	       delete node;
	       return false;
	  }
	  if((node->fid_type != 1) && (node->fid_type != 2))
	  {
	       insertLine(wr.sprintf("Error: Class ID is %d Fid is %08X ",
				     node->fid_type, node->curr_fid));
	       delete node;
	       return false;
	  }
	  status = SG_SUCCESS;
	  node->prev_fid = node->curr_fid;
	  if(node->curr_fid == fid)
	       return true;
     }
     if (status == SG_ERROR) {
	  insertLine("Error: graph object return error");
     }   
     insertLine(wr.sprintf("FID: %s(%08X) not in the graph.", 
			   (const char *)show_FID( fid ), fid));  
     delete node;
     return false;
}
//------------------------------------------------------------graph_command()
void SvCommandLine::graph_command()
{
     enum graphTypes {CMD_GRAPH_ADD_NODE,CMD_GRAPH_SHOW,CMD_GRAPH_GET_PATH_LIST,
                      CMD_GRAPH_REMOVE_NODE,CMD_GRAPH_GET_PATH,CMD_GRAPH_GET_PORT_PATH};
     U8 command = 0;
     int found;
     QString wr;

     found = 0;
     if (numParameters() == 1)
     {
          insertLine("usage: graph -show (-sh)");
	  insertLine("usage: graph -getpath (-gp) srcfid(f) dstfid(f)");
	  insertLine("usage: graph -getpathlist (-gpl) srcfid(f) dstfid(f) [path number(d)]");
	  insertLine("usage: graph -getportpath (-gpp) srcfid(f) dstfid(f)");
          return;
     }
     else
     {
          if((getParameter(1) == "-show")||(getParameter(1) == "-sh"))
          {command = CMD_GRAPH_SHOW; found = 1;}
	  else if((getParameter(1) == "-getpath")||(getParameter(1) == "-gp")) 
	  { command = CMD_GRAPH_GET_PATH; found = 1;}
	  else if((getParameter(1) == "-getpathlist")||(getParameter(1) == "-gpl")) 
	  { command = CMD_GRAPH_GET_PATH_LIST; found = 1;}
	  else if((getParameter(1) == "-getportpath")||(getParameter(1) == "-gpp")) 
	  { command = CMD_GRAPH_GET_PORT_PATH; found = 1;}

     }
     if (!found)
     {
          insertLine("usage: graph -show (-sh)");
	  insertLine("usage: graph -getpath (-gp) srcfid(f) dstfid(f)");
	  insertLine("usage: graph -getpathlist (-gpl) srcfid(f) dstfid(f) [path number(d)]");
	  insertLine("usage: graph -getportpath (-gpp) srcfid(f) dstfid(f)");
     }
     else {
          if( !sg_isDriverOpen ){
               insertLine("StarView failed to open connection with the driver.");
               return;
          } 
          switch(command) {
          
          case CMD_GRAPH_SHOW:
          {
               S32 status = SG_ERROR;
               U32 buffer[MAX_REG + 2];
               int i, count = 0;
               QString showLine, deviceID_str = "bridge";

               if( !m_create_new_sg_node_reg_lfid_ioctl() )
               {
                    insertLine("Error: unable to allocate graph opctl");
                    return;
               } 
	       reg->offset       = 0;
               reg->per_reg_size = sizeof(U32);   
               reg->num_regs     = MAX_REG;
               reg->buf          = buffer;

               insertLine("                                                                       ");
//--------------------------------------------------------------------------------------------ioctl_filter( LFD_ID, lnode )
               if( m_get_ioctl_lnode( lnode ) )
               {            
                    insertLine("CMD_GRAPH_SHOW: IOCTL_FABRIC_GET_LOCAL_FID failed !");
               
                    lnode->local_fid = 0;//SvDevice::root;  
               }
               else
                    insertLine(wr.sprintf(" Local FID %s (%08X). ", (const char *)show_FID(lnode->local_fid),
					  lnode->local_fid));
//--------------------------------------------------------------------------------------------ioctl_filter( NOD_ID, node )
               while ( !m_get_ioctl_node( node ) )
               {
                    if(node->curr_fid == (U32)( -1))    
                    {
                        m_delete_new_sg_node_reg_lfid_ioctl();
                         return;
                    }
                    if((node->fid_type != SV_SG_EDGE) && (node->fid_type != SV_SG_SWITCH))
                    {
                         insertLine(wr.sprintf("Error: Class ID is %d  FID: %s (%08X).",node->fid_type, 
					       (const char *)show_FID( node->curr_fid ),node->curr_fid));
			 // m_delete_new_sg_node_reg_lfid_ioctl();
			 // return;
                    }
		    count++;
		    if(count > 500)
                    {
		       insertLine("More then 500 nodes!");
		       m_delete_new_sg_node_reg_lfid_ioctl();
		       return;
                    }
                    status = SG_SUCCESS;
                    node->prev_fid = node->curr_fid;

                    int max;
                    if(node->fid_type == SV_SG_SWITCH)
		       max = SG_SvSG1010_CURRENT_PORT_MAX;
		    else
		       max = SG_SvSG2010_CURRENT_PORT_MAX;

		    int fid_w = 5 + SvIOCTL::m_maxTC;
		    if(SvIOCTL::m_maxTC == 0)
			 fid_w = 6;
                    reg->fid = node->curr_fid;                                    

		    if( m_ioctl_reg_read(reg) )
		    {
			 qWarning("IOCTL_FABRIC_REG_FID failed");	
		    }	
		    if(buffer[1] == ARUBA_DID)
			 deviceID_str = "SG2010";
		    else if(buffer[1] == BAHAMA_DID)  
			 deviceID_str = "SG1010";
		    else if(buffer[1] == MAUI_DID)
			 deviceID_str = "SG3010";
		    else if(buffer[1] == 3)
			 deviceID_str = "SGFPGA";
		    else if(buffer[1] == 5)
			 deviceID_str = "SG2020";
		    else if(buffer[1] == 6)
			 deviceID_str = "SG4010";
		    else if(node->fid_type == SV_SG_SWITCH)
			 deviceID_str = "SG1010";
		    else
		    {
		       if(node->fid_type == SV_SG_EDGE)
			   deviceID_str = "BRIDGE";
		       else
		       {
			  deviceID_str = "Unknown";
			  max = SG_SvSG1010_CURRENT_PORT_MAX;
		       }
		    }
		    QTextStream s( &showLine, IO_WriteOnly | IO_Translate );
                    
                    s << wr.sprintf("FID%" + wr.sprintf("%d",fid_w) + "s(%08X) dev %s ", 
                                    (const char *)show_FID( node->curr_fid ), 
				    node->curr_fid, (const char *)deviceID_str);
		    QString fid_str;
                    for( i = 0; i < max; i++)
                    {
			 if(node->adj_fid_port[i] != 0xffffffff)
			 {
			      fid_str = show_FID(node->adj_fid_port[i]);		
			 }
			 else
			 {			      
			      fid_str = "-----";
			      if(fid_w > 6)
			      {
				   for(int ii = 6; ii < fid_w; ii++)
				   {
					fid_str += "-"; 
				   }	
			      }
			 }
			 s << wr.sprintf("adj[%d] %-" + wr.sprintf("%d",fid_w) + "s", i, (const char *)fid_str);

                    }
                    insertLine(showLine);
                    showLine = "";
               }                           
               if (status == SG_ERROR) {
                    insertLine("Error: graph object return error");
               }              
               m_delete_new_sg_node_reg_lfid_ioctl();
               break;
          }      
	  case CMD_GRAPH_GET_PATH:
          {
	       if (numParameters() != 4 )
	       {
		    insertLine("usage: graph -getpath (-gp) srcfid(f) dstfid(f)");
		    return;
	       }
	       S32 status = SG_SUCCESS;

	       sg_get_path_ioctl_t * path = new sg_get_path_ioctl_t;
      
	       memset(path, 0, sizeof(sg_get_path_ioctl_t));

	       path->version         = 0;
	       path->path_spec.flags = 0;
	       if (ParseFID(getParameter(2),&path->path_spec.src.fid) != MSG_SUCCESS) {
		    insertLine(wr.sprintf("Error: bad FID %s",(const char *)getParameter(2)));  
		    delete path;
		    return;
	       } 
	       if (ParseFID(getParameter(3),&path->path_spec.dst.fid) != MSG_SUCCESS) {
		    insertLine(wr.sprintf("Error: bad FID %s",(const char *)getParameter(3)));  
		    delete path;
		    return;
	       } 
	       status = m_get_ioctl_path( path );
	       
	       if (status != SG_SUCCESS) {
		    qWarning("Error: get_path_ioctl unsuccessful");
		    insertLine(wr.sprintf("Error: get_path_ioctl unsuccessful"));
		    isFidInTheGraph(path->path_spec.src.fid);
		    isFidInTheGraph(path->path_spec.dst.fid);
	       }
	       else
		    insertLine(wr.sprintf("path : %s", (const char *)show_FID(path->path_spec.u0.turn_path)));
	       
	       delete path;	       
               break;
          }
	  case CMD_GRAPH_GET_PATH_LIST:
          {
	       if (numParameters() < 4 || numParameters() > 5)
	       {
		    insertLine("usage: graph -getpathlist (-gpl) srcfid(f) dstfid(f) [path number(d)]");
		    return;
	       }
	       S32 status = SG_SUCCESS;
	       S32 path_list_entries;

	       if (numParameters() == 4)
		    path_list_entries = 10;
	       else
		    path_list_entries = getParameter(4).toUShort(&ok, 10);

	       path_list = new sg_turn_path_t[path_list_entries];

	       if (path_list == 0) {
                    insertLine("Error: unable to allocate path_list");		    
                    return;
               }  
	       SG_MEMSET(path_list, 0, sizeof(sg_turn_path_t)*path_list_entries);

	       sf_get_path_list_ioctl_t * paths = new sf_get_path_list_ioctl_t;
               
               if (paths == 0) {
                    insertLine("Error: unable to allocate sf_get_path_list_ioctl_t");
		    delete path_list;
		    path_list = 0;
                    return;
               }               
               SG_MEMSET(paths, 0, sizeof(sf_get_path_list_ioctl_t));

	       paths->path_spec = new sg_path_spec_t;

               if (paths->path_spec == 0) {
                    insertLine("Error: unable to allocate path_spec in sf_get_path_list_ioctl_t");
		    delete path_list;
                    delete paths;
		    path_list = 0;
                    return;
               }
               SG_MEMSET(paths->path_spec, 0, sizeof(sg_path_spec_t));

	       if (ParseFID(getParameter(2),&paths->path_spec->src.fid) != MSG_SUCCESS) {
		    insertLine(wr.sprintf("Error: bad FID %s",(const char *)getParameter(2)));  
		    delete paths->path_spec;
		    delete path_list;
		    delete paths;
		    path_list = 0;
		    return;
	       } 
	       if (ParseFID(getParameter(3),&paths->path_spec->dst.fid) != MSG_SUCCESS) {
		    insertLine(wr.sprintf("Error: bad FID %s",(const char *)getParameter(3)));  
		    delete paths->path_spec;
		    delete path_list;
		    delete paths;
		    path_list = 0;
		    return;
	       } 
               paths->version = m_fabric_version;
	       paths->path_spec->flags = 0;
	       paths->path_list = path_list;
	       paths->num_path_list_entries = &path_list_entries;

	       status = m_get_ioctl_paths( paths );

               if (status == SG_SUCCESS) {
                    insertLine(wr.sprintf("%d path(s) from %s to %s",path_list_entries,
					  (const char *)getParameter(2), (const char *)getParameter(3)));

		    for (int i=0;i<path_list_entries;i++) {
			 insertLine(wr.sprintf("path[%d]: %s", i,(const char *)show_FID(path_list[i])));
		    }
               }
               if (status == SG_ERROR) {
                    insertLine("Error: sf_get_path_list_ioctl_t return error");
		    isFidInTheGraph(paths->path_spec->src.fid);
		    isFidInTheGraph(paths->path_spec->dst.fid);
               }                    
	       delete paths->path_spec;
	       delete path_list;
               delete paths;
	       path_list = 0;
               break;
          }
          case CMD_GRAPH_GET_PORT_PATH:
          {
               S32 status = SG_SUCCESS;
               sf_get_port_path_ioctl_t * path;
	       sg_path_spec_t path_spec;
               path = new sf_get_port_path_ioctl_t;
               
               if (path == 0) {
                    insertLine("GRAPH_GET_PORT_PATH Error: unable to allocate sf_get_port_path_ioctl_t");
                    return;
               }               
               memset(path, 0, sizeof(sf_get_port_path_ioctl_t));

               path->path_spec = &path_spec;

               memset(path->path_spec, 0, sizeof(sg_path_spec_t));

	       if (ParseFID(getParameter(2),&path->path_spec->src.fid) != MSG_SUCCESS) {
		    insertLine(wr.sprintf("Error: bad FID %s",(const char *)getParameter(2)));  
		    delete path;
		    return;
	       } 
	       if (ParseFID(getParameter(3),&path->path_spec->dst.fid) != MSG_SUCCESS) {
		    insertLine(wr.sprintf("Error: bad FID %s",(const char *)getParameter(3)));  
		    delete path;
		    return;
	       } 
               path->version = 0;
               path->path_spec->flags = 0;

	       status = m_get_ioctl_port_path( path );

               if (status == SG_SUCCESS) {
                    for (int i=0; i<path->num_entries; i++) {
                         insertLine(wr.sprintf("comp %d, inp: % 2d, exitp: % 2d, fid: %s",
                                  i,
                                  path->port_path[i].input_port,
                                  path->port_path[i].exit_port,
                                  (const char *)show_FID(path->port_path[i].fid)));
                    }
               }
               if (status == SG_ERROR) {
                    insertLine("GRAPH_GET_PORT_PATH Error: graph object return error");
		    isFidInTheGraph(path->path_spec->src.fid);
		    isFidInTheGraph(path->path_spec->dst.fid);
               }   
               delete path;
	       return;
          }
          default:
               insertLine(wr.sprintf("unknown: %s %s",
                                     (const char *)getParameter(0),
                                     (const char *)getParameter(1)));
          }
     }   
}
//----------------------------------------------------------------------end graph_command()

/////////////////////////////////  utils file  //////////////////////////////
// Public Methods
//////////////////////////////////////////////////////////////////////

S8
SvCommandLine::ParseFID(QString sFID,PU32 pu32FID)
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

     if (debug_on)
          insertLine(wr.sprintf("fidParse: Returning FID=%x",*pu32FID));
     return (MSG_SUCCESS);
}       
//////////////////////////////////////////////////////////////////////
// Private Methods
//////////////////////////////////////////////////////////////////////

S8
SvCommandLine::CheckMinLength()
{
     QString wr;
     if ( sUserInput.isEmpty() )
     {
          insertLine("ERROR: Empty FID string.\n");
          return (MSG_FAILURE);
     }
     if ( sUserInput.length() < 5)
     {
          insertLine("ERROR: Entered FID does not meet minimum length.");
          return (MSG_FAILURE);
     }
     return(MSG_SUCCESS);
}

S8
SvCommandLine::CheckDelim()
{
     QString wr;
     if ((sUserInput.at(1) != '/') || (sUserInput.at(3) != '/'))
     {
          insertLine("ERROR: Improper FID delimiters used or not found.");
          return (MSG_FAILURE);
     }
     return(MSG_SUCCESS);
}

S8
SvCommandLine::CheckValues()
{
     QString sPathEntered;
     QString wr;
     QChar cPFN, cTC, cLeftMost;
     U8 i;

     cPFN = sUserInput.at(0);

     if ((cPFN > '7') || (cPFN < '0'))
     {
          insertLine("ERROR: Bad PFN number.");
          return (MSG_FAILURE);
     }
     else
     {
          PFN = U8(cPFN)-48;
     }

     cTC = sUserInput.at(2);
     if ((cTC > '7') || (cTC < '0'))
     {
          insertLine("ERROR: Bad turn count.");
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
               insertLine("ERROR: A turn count of 0 must have (R)oot, (L)eaf or (N)ull path.");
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
               insertLine("ERROR: Turn list not long enough for given turn count.");
               return(MSG_FAILURE);
          }

          for (i=0; i < TC;i++)
          {
               QChar cTurn=sPathEntered.at(i);
               if ((cTurn > '7') || (cTurn < '0'))
               {
                    insertLine("ERROR: Bad turn value in turn list.");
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
SvCommandLine::ToOct(U8 u8Octet, U8 u8Position)
{
     U32 u32FinalValue;

     u32FinalValue = u8Octet;
     u32FinalValue <<= u8Position;
     return(u32FinalValue);
}

/*
 */
 
