#if !defined(TEST_H)
#define TEST_H

/*	
 *	Class CMenu
 *	
 */

class CMenu
{

	struct menuItem_t
	{
		char					cTag;
		std::string				sDesc;
		void					(*fp) (char*);
		CMenu *					pMenu;

		menuItem_t
		(
			char					Tag,
			char *					szDesc,
			void					(*newfp) (char*)
		)
		:
			cTag(Tag),
			sDesc(szDesc),
			fp(newfp),
			pMenu(NULL)
		{
		};

		menuItem_t
		(
			char					Tag,
			char *					szDesc,
			CMenu *					pMenu
		)
		:
			cTag(Tag),
			sDesc(szDesc),
			fp(NULL),
			pMenu(pMenu)
		{
		};

		menuItem_t
		(
		)
		:
			cTag('~'),
			sDesc(""),
			fp(NULL)
		{
		};
			
	};
	typedef std::vector<menuItem_t> MenuList_T;

	MenuList_T				m_menuList;
	CMenu *					m_pParent;
	static CMenu *			s_pCurrent;

public:

	CMenu
	(
		CMenu *				pParent = NULL
	);

    virtual ~CMenu();

	bool
	process
	(
		char *				pcLine
	);

	void
	newItem
	(
		char				cTag,
		char *				szDesc,
		void				(*fp) (char*)
	);

	void
	newItem
	(
		char				cTag,
		char *				szDesc
	);

	void
	show
	(
	);

	void
	showMenu
	(
		CMenu *				pMenu,
		int					iDepth = 1
	);

	void
	up
	(
	);

	void
	deleteMenu
	(
		CMenu *				pNode
	);
};

class CTest
{
	GemNotify *		m_pnfy;
	GemControl *	m_pctl;

public:

	int
	loop
	(
		void
	);

	bool
	handleStdin
	(
		void
	);

	GemControl *
	getCtlPtr
	(
		void
	) 
	{
		return m_pctl;
	}
};

#endif 

//////////////////////////////////////////////////////////////////////
//
//			T H E   E N D
//
//////////////////////////////////////////////////////////////////////
