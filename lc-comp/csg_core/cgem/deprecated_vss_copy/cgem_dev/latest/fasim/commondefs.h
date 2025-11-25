//  commondefs.h

#if !defined(COMMONDEFS_H__INCLUDED_)
#define COMMONDEFS_H__INCLUDED_


#include "LogBuf.h"
#include "secsapi.h"

//	custom messages
#define	UM_EQUIPMENTDETAILS		WM_USER + 333	/* sent when equipment details are opened */
#define	UM_CHILDCLOSED			WM_USER + 334	/* sent when a MDI child window is closed */
//#define	UM_CMDSCHANGED			WM_USER + 335	/* sent when the list of commands is chaged */
//																						/* WPARAM = CMD_ADDED | CMD_CHANGED | CMD_DELETED */
//																						/* LPARAM = CCommand* */
//#define	UM_MSGRECEIVED			WM_USER + 336	/* message has been received */
//																						/* LPARAM = HEQUIPMENT */
#define	UM_USRINPUT				WM_USER + 337	/* user input */
																						/* LPARAM = POSITION in the m_arrCommands list */

//#define	UM_SAVEVARLIST			WM_USER + 339	/* sent when the list of variables and their id should be saved  */
//																						/* LPARAM = HEQUIPMENT */

#define	UM_COMMANDISSELECTED    WM_USER + 341	/* */

//	WPARAM values for UM_CMDSCHANGED message
//#define	CMD_ADDED				1
//#define	CMD_CHANGED				2
//#define	CMD_DELETED				3

//	constants
#define BUF_SIZE				256     /*	small buffer size	            */
#define BUF_SIZE_BIG			4096	/*	large buffer size           	*/
//#define COMMSTATECHECK_TIMEOUT	100		/*	timeout for communication state */ 
//                                        /*       checking theread = 1 sec	*/
#define INVALID_HANDLE			(-1)	/*	invalid handle for HEQUIPMENT   */


typedef UINT	HEQUIPMENT;
typedef UINT	HCOMMAND;

struct EquipmentInfo
{
	HEQUIPMENT	Id;
	int			iEquipmentOrderNumber; 
	char		szAddr[16];
	UINT		uiPort;
	UINT		uiSecsDevId;
	HANDLE		hReceiveHandle;	
};


//	Equipment information structure
struct equip_info_S
{
	HEQUIPMENT			m_hEquipment;   /*	equipment handle	            */
	CWnd*				m_pDetailsWnd;	/*	equipment details window	    */
	HTREEITEM			m_hPos;			/*	equipment position in the tree	*/
	CLogBuf				m_logBuf;		/*	equipment log               	*/
	CString				m_sName;		/*	equipment name              	*/
	EquipmentInfo*		m_pInfo;		/*	equipment Secs information  	*/
};

// SML message information structure
struct CSMLMsgInfo 
{
    SECS_BIT    m_bDirection;   // 0 - Primary_in,  1 - Secondary_in, 
                                // 2 - Primary_out, 3 - Secondary_out(Msg_Direction}
	UINT		m_hEquipment;   // Equipment number
	DWORD		m_dwTicket;     // ticket
	BYTE		m_ucStream;		// stream code
	BYTE		m_ucFunction;	// function code
	bool		m_bWFlag;		// W flag
	char*		m_pszSMLText;	// pointer to message SML text
    bool        m_success;      // Message is sent or received successfully
};

// TEXT message information structure
struct CTXTMsgInfo 
{
	UINT		m_hEquipment;   // Equipment number
    UCHAR       m_uchType;      // 0 - text_in_p,  1 - text_in_s, 
                                // 2 - text_out_p, 3 - text_out_s, 5 - text_diagnos (Text_Type)
	char*		m_pszText;	    // pointer to message text
    bool        m_success;      // successfulness 
};

#endif
