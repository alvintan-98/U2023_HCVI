/* Library includes
 */
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include <ctype.h>

/* Program includes
 */
#include "fdstypes.h"
#include "common.h"
#include "utils.h"
#include "trace.h"
#include "ExtIpc.h"
#include "ltxTSEM.h"

#include "fdset.h"
#include "gemcontrol.h"
#include "gemnotify.h"

#include "test.h"

CMenu * CMenu::s_pCurrent = NULL;

CMenu					menu;
CTest					test;


CMenu::CMenu
(
	CMenu *				pParent
)
:
	m_pParent(pParent)
{
	s_pCurrent = this;
}

CMenu::~CMenu
(
)
{
}

void
CMenu::newItem
(
	char				cTag,
	char *				szDesc,
	void				(*fp)(char*)
)
{
	menuItem_t			item(cTag, szDesc, fp);

	s_pCurrent->m_menuList.push_back(item);
}

void
CMenu::newItem
(
	char				cTag,
	char *				szDesc
)
{
	CMenu *				pMenu = new CMenu(s_pCurrent);
	menuItem_t			item(cTag, szDesc, pMenu);

	pMenu->m_pParent->m_menuList.push_back(item);
}

bool
CMenu::process
(
	char *				pcLine
)
{
	bool				blRet = false;

	//*pcLine = toupper((int)*pcLine);


	switch( *pcLine )
	{
		case 'q':
		case 'Q':
                      {
			blRet = true;
			break;
                      }
		case '\e':
                      {
			if(s_pCurrent->m_pParent)
			{
				s_pCurrent = s_pCurrent->m_pParent;
			}

			s_pCurrent->show();
			break;
                      }
		case 'h':
		case 'H':
		case '?':
                      {
			s_pCurrent->show();
			break;
                      }  
		default:
		{
			MenuList_T::iterator it = s_pCurrent->m_menuList.begin();

			while ( it != s_pCurrent->m_menuList.end() )
			{
				if( *pcLine == it->cTag )
				{
					if(it->pMenu)
					{
						s_pCurrent = it->pMenu;
						s_pCurrent->show();
					}
					else if(it->fp)
					{
						it->fp( pcLine );
					}
					break;
				}
				it++;
			}
			break;
		}
	}

	return blRet;
}

void
CMenu::show
(
)
{
	MenuList_T::iterator it = s_pCurrent->m_menuList.begin();

	while ( it != s_pCurrent->m_menuList.end() )
	{
		printf(" %c%c%s\n", it->cTag, it->pMenu ? '>' : ' ', it->sDesc.c_str());
		it++;
	}
}

void
CMenu::showMenu
(
	CMenu *				pMenu,
	int					iDepth
)
{
	MenuList_T::iterator it = pMenu->m_menuList.begin();

	while ( it != pMenu->m_menuList.end() )
	{
		printf("%*c %c %s\n", iDepth, ' ', it->cTag, it->sDesc.c_str());

		if(it->pMenu != NULL)
		{
			showMenu( it->pMenu, iDepth + 1 );
		}
		it++;
	}
}

void
CMenu::up
(
)
{
	if( s_pCurrent->m_pParent )
	{
		s_pCurrent = s_pCurrent->m_pParent;
	}
}

void
CMenu::deleteMenu
(
	CMenu *				pMenu
)
{
	MenuList_T::iterator it = pMenu->m_menuList.begin();

	while ( it != pMenu->m_menuList.end() )
	{
		if(it->pMenu != NULL)
		{
			deleteMenu( it->pMenu );
		}
		it++;
	}
	delete pMenu;
}

static void
h1
(
	char *					pcIn
)
{
	std::string				s;
	StringList_T			sl;
	StringList_T::iterator	it;
	int						ii;

	char					seps[]   = " ,\t\n";
	char *					token;
    char* 					l;
	token = strtok_r( pcIn, seps, &l );

	switch(*token)
	{

		case 'o':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				test.getCtlPtr()->OpenRecipe( token, s);
				trace(CTrace::TRACE_FLOW, "%s", s.c_str() );
				test.getCtlPtr()->CloseRecipe( token );
			}
			break;
		case 'd':
			token = strtok_r( NULL, seps, &l );
			while(token)
			{
			  // common/test_programs/Help_example/Example_1.eva
			  char path_buffer[PATH_MAX] ;
			  snprintf(path_buffer, sizeof(path_buffer), "%s/../common/test_programs/Help_example/Example_1.eva", 
				   getenv("LTXHOME") ? getenv("LTXHOME") : "") ;

				test.getCtlPtr()->DeleteRecipe( token );
				test.getCtlPtr()->CreateRecipe( token,"/ltx/customer/test_programs/Help_example/Example_1.eva");
				token = strtok_r( NULL, seps, &l );
			}
			break;
		case 'l':
			test.getCtlPtr()->GetRecipeList( sl );

			trace(CTrace::TRACE_FLOW, "Count: %d", sl.size() );

			for (it = sl.begin(), ii = 0; it != sl.end(); it++, ii++)
			{
				trace(CTrace::TRACE_FLOW, "%d %s", ii, it->c_str() );
			}
			break;
		case 'L':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				test.getCtlPtr()->LoadRecipe( token );
			}
			break;
		case 'D':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				test.getCtlPtr()->DownloadRecipe( token );
			}
			break;
		case 'U':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				test.getCtlPtr()->UploadRecipe( token );
			}
			break;

		default:
			break;
	}
};

static void
h2
(
	char *					pcIn
)
{
	char					seps[]   = " ,\t\n";
	char *					token;
    char*					l;
	token = strtok_r( pcIn, seps, &l );

	switch(*token)
	{

		case 'l':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				bool blParam = (atoi( token ) == 1);
				test.getCtlPtr()->SetLinkState( blParam );;
			}
			break;
		case 'L':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				bool blParam = (atoi( token ) == 1);
				test.getCtlPtr()->SetDefaultLinkState( blParam );;
			}
			break;
		case 'c':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				OnlineState_T state = atoi( token ) == 1 ? online : offline;
				test.getCtlPtr()->SetControlState( state );
			}
			break;
		case 'C':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				ControlState_T state = static_cast<ControlState_T>( atoi( token ) );
				test.getCtlPtr()->SetDefaultControlState( state );
			}
			break;
		case 'r':
			token = strtok_r( NULL, seps, &l );
			if(token)
			{
				OnlineSubState_T state = atoi( token ) == 1 ? Sub_onlineRemote : Sub_onlineLocal;
				test.getCtlPtr()->SetControlState( state );
			}
			break;
		case 'g':
                        {
			trace(CTrace::TRACE_FLOW, "GetLinkState %d",test.getCtlPtr()->GetLinkState() );
			break;
                        }
		case 'G':
                        {
			trace(CTrace::TRACE_FLOW, "GetDefaultLinkState %d", test.getCtlPtr()->GetDefaultLinkState() );
			break;
                        }
		case 'i':
                        {
			trace(CTrace::TRACE_FLOW, "%s::%d: GetControlState %d", test.getCtlPtr()->GetControlState() );
			break;
                        }
		case 'I':
                        {
			trace(CTrace::TRACE_FLOW, "%s::%d: GetDefaultControlState %d", test.getCtlPtr()->GetDefaultControlState() );
			break;
                        }
		case 's':
                        {
			trace(CTrace::TRACE_FLOW, "%s::%d: GetSpoolState %d", test.getCtlPtr()->GetSpoolState() );
			break;
                        }
		case 'a':
                        {
			test.getCtlPtr()->AckMsgReceived();
			break;
                        }
		case 't':
                        {
			token = strtok_r( NULL, "\"", &l );
			if( token )
			{
				test.getCtlPtr()->SendMsgToHost( token );
			}
			break;
                        }

		default:
			break;
	}
};

bool
CTest::handleStdin
(
)
{
	char			buf[80];
	int				iRead;

	trace(CTrace::TRACE_FLOW, "...");
	iRead = read(fileno(stdin), buf, sizeof(buf));

	/* do 'stty -icanon' before running for unbuffered input
	 */
	//buf[0] = toupper((int)buf[0]);

	buf[iRead] = '\0';

	return menu.process(buf);
}

int
CTest::loop
(
	void
)
{
	int				ifdCount;
	int				ifdStdin = fileno(stdin);
	CFdset			fdset;

	trace(CTrace::TRACE_FLOW, "...");

        const char *testerName = "foo"; 
	m_pnfy                 = new GemNotify(testerName);
	m_pctl                 = new GemControl(testerName);

	if( m_pnfy->GetSocketId() < 0 )
	{
		trace(TRACEERR, "failed to connect to notify server");
		return 1;
	}
	
	fdset.add( ifdStdin );
	fdset.add( m_pnfy->GetSocketId() );

	for(;;)
	{
		ifdCount = select( fdset.getmax() + 1, fdset.getptr(), NULL, NULL, NULL );

		if(ifdCount > 0)
		{
			if( fdset.isSet( ifdStdin ) )
			{
				if( handleStdin() )
				{
					break;
				}
			}
			if( fdset.isSet( m_pnfy->GetSocketId() ))
			{
				if( m_pnfy->Respond( m_pnfy->GetSocketId() ) == GEM_IPCERROR )
				{
					trace(TRACEERR, "lost connection to notify server");
					fdset.remove( m_pnfy->GetSocketId() );
					break;
				}
			}
		}
		else if(ifdCount < 0)
		{
			if ( errno == EINTR )
			{
				trace(CTrace::TRACE_FLOW, "EINTR");
				continue;
			}
			else
			{
				trace(CTrace::TRACE_FLOW, "select failure");
			}
		}
	}
	return 0;
}

int
main
(
	void
)
{
	CTrace::createTrace(stderr,"ic.log",CTrace::logopnNew,true,"test");
	GETTRC->setLevels(CTrace::TRACE_VERBOSE,CTrace::TRACE_VERBOSE);
	trace(CTrace::TRACE_FLOW, "...");

	menu.newItem( 'r', "recipe stuff");
		menu.newItem( 'o', "open/close ppid",			
			h1 );
		menu.newItem( 'd', "delete/create ppid",			
			h1 );
		menu.newItem( 'l', "list",					
			h1 );
		menu.newItem( 'L', "load ppid",					
			h1 );
		menu.newItem( 'D', "download ppid",	
			h1 );
		menu.newItem( 'U', "upload ppid",	
			h1 );

	menu.up();
	menu.newItem( 'l', "link stuff");
		menu.newItem( 'l', "Set link state enable 0/1",		
			h2 );
		menu.newItem( 'L', "Set def link state enable 0/1",		
			h2 );
		menu.newItem( 'c', "Set control state online 0/1",	
			h2 );
		menu.newItem( 'C', "Set def control state 1-5",	
			h2 );
		menu.newItem( 'r', "Set control state remote 0/1",	
			h2 );
		menu.newItem( 'g', "get link state",	
			h2 );
		menu.newItem( 'G', "get def link state",	
			h2 );
		menu.newItem( 'i', "get control state",	
			h2 );
		menu.newItem( 'I', "get def control state",	
			h2 );
		menu.newItem( 's', "get spool state",	
			h2 );
		menu.newItem( 'a', "ack msg",	
			h2 );
		menu.newItem( 't', "terminal message",	
			h2 );



	menu.up();
	menu.showMenu(&menu);

	test.loop();

	menu.deleteMenu(&menu);

	return 0;
}
