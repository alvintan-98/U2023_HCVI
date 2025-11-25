//*****************************************************************************
//
//  Revision Information:
//
//  ---------------------------------------------------------------------------
//  $Revision:      1 $
//  $Date:          13.11.03 19:28 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      Commands.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           13.11.03
//
//  Author:         Victor Dallakyan
//
//  Description:    interface for the CCommands class.
//
//-----------------------------------------------------------------------------

// Commands.h: interface for the CCommands class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_COMMANDS_H__C011F793_F7BE_4755_8118_B510E8AC337A__INCLUDED_)
#define AFX_COMMANDS_H__C011F793_F7BE_4755_8118_B510E8AC337A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include <afxtempl.h>

//////////////////////////
//	types 
/**
* Enumeration, which used to indicate the parameter types of the message
* templates for command composition.
*/
enum prm_type   { type_int = 0, type_float, type_str , type_array };

/**
* Enumeration, which used to indicate the parameter attributes of the message
* templates for command composition.
*/
enum prm_attrib { attr_def = 1, attr_min = 2, attr_max = 4 };


//////////////////////////
//	constants
//#define	DVC_FILE_NAME       "Devices.ini"
//#define	CMD_FILE_NAME		"commands.ini"
//#define	SML_FILE_NAME       "SMLMessages.xml"

#define	TYPE_INT	        "int"
#define	TYPE_FLOAT	        "float"
#define	TYPE_STR        	"str"
#define	TYPE_ARRAY        	"array"

//////////////////////////
//	classes for parameters
typedef	CList<void*, void*>	CVoidList;

//	base abstract class
class CParam
{
protected:
	DWORD		m_dwAttrMask;
	CString	    m_sName;

protected:
	CParam()
            { m_dwAttrMask = 0; m_sName = ""; }
	virtual void	LoadParam(const char* sFileName, const char* sSecName) = 0;

public:
	virtual ~CParam();

    /** This function sets the parameter name.
    *
    * @param sName A pointer to parameter name text buffer.
    *
    * @return BOOL:
    */
	BOOL				SetName(const char* sName);

    // This function gets the parameter name.
	const char*			GetName(void)
                            { return m_sName; }

	virtual prm_type	GetType() = 0;
	virtual const char* GetTypeStr() = 0;
	virtual BOOL		SupportsAttrib(prm_attrib attr)
                            { return TRUE; }	
	virtual BOOL		AttribSet(prm_attrib attr)
                            { return ((m_dwAttrMask & attr) != 0); }	
	virtual BOOL		GetAttribStr(prm_attrib attr, CString& str) = 0;
	virtual BOOL		SetAttribStr(prm_attrib attr, const char* str) = 0;
	virtual CVoidList*	GetValues() = 0;
	virtual BOOL		Validate(const char* sValue) = 0;
	virtual BOOL		ConvertToString(void* pValue, CString& str) = 0;
	static	CParam*		Load(const char* sFileName, const char* sSecName);
	virtual BOOL		Save(const char* sFileName, const char* sSecName);
	virtual BOOL		AddValueStr(const char* sValue) = 0;
	virtual int			GetValueCount() = 0;
	virtual POSITION	GetFirstValuePos()  = 0;
	virtual BOOL		GetValueStr(POSITION& pos, CString& str) = 0;
};

//	class for integer parameter
class CIntParam : public CParam
{
protected:
	CList<int, int>	m_params;
	int							m_nMin;
	int							m_nMax;
	int							m_nDef;

protected:
	virtual void	LoadParam(const char* sFileName, const char* sSecName);

public:
	CIntParam();
	virtual ~CIntParam(void);
	virtual prm_type	GetType(void)
                            { return type_int; }
	virtual const char* GetTypeStr(void)
                            { return TYPE_INT; }
	virtual BOOL		GetAttribStr(prm_attrib attr, CString& str);
	virtual BOOL		SetAttribStr(prm_attrib attr, const char* str);
	virtual CVoidList*	GetValues(void)
                            { return (CVoidList*)&m_params; }
	virtual BOOL		Validate(const char* sValue);
	virtual BOOL		ConvertToString(void* pValue, CString& str);
	virtual BOOL		Save(const char* sFileName, const char* sSecName);
	void				SetMin(int nValue)
                            { m_nMin = nValue; m_dwAttrMask |= attr_min; }
	void				SetMax(int nValue)
                            { m_nMax = nValue; m_dwAttrMask |= attr_max; }
	void				SetDef(int nValue)
                            { m_nDef = nValue; m_dwAttrMask |= attr_def; }
	void				AddValue(int nValue)
                            { m_params.AddTail(nValue); }
	virtual BOOL		AddValueStr(const char* sValue);
	virtual int			GetValueCount(void)
                            { return m_params.GetCount(); }
	virtual POSITION	GetFirstValuePos(void)
                            { return m_params.GetHeadPosition(); }
	virtual BOOL		GetValueStr(POSITION& pos, CString& str);
};

//	class for float parameter
class CFloatParam : public CParam
{
protected:
	CList<double, double>	m_params;
	double					m_fMin;
	double					m_fMax;
	double					m_fDef;
protected:
	virtual void	LoadParam(const char* sFileName, const char* sSecName);
public:
	CFloatParam();
	virtual ~CFloatParam();
	virtual prm_type		GetType(void)
                                { return type_float; }
	virtual const char*     GetTypeStr(void)
                                { return TYPE_FLOAT; }
	virtual BOOL			GetAttribStr(prm_attrib attr, CString& str);
	virtual BOOL			SetAttribStr(prm_attrib attr, const char* str);
	virtual CVoidList*	    GetValues(void)
                                { return (CVoidList*)&m_params; }
	virtual BOOL			Validate(const char* sValue);
	virtual BOOL			ConvertToString(void* pValue, CString& str);
	virtual BOOL			Save(const char* sFileName, const char* sSecName);
	void					SetMin(double fValue)
                                { m_fMin = fValue; m_dwAttrMask |= attr_min; }
	void					SetMax(double fValue)
                                { m_fMax = fValue; m_dwAttrMask |= attr_max; }
	void					SetDef(double fValue)
                                { m_fDef = fValue; m_dwAttrMask |= attr_def; }
	void					AddValue(double fValue)
                                { m_params.AddTail(fValue); }
	virtual BOOL			AddValueStr(const char* sValue);
	virtual int				GetValueCount(void)
                                { return m_params.GetCount(); }
	virtual POSITION		GetFirstValuePos(void)
                                { return m_params.GetHeadPosition(); }
	virtual BOOL			GetValueStr(POSITION& pos, CString& str);
};

//	class for string parameter
class CStrParam : public CParam
{
protected:
	CList<CString, CString>	m_params;
	CString					m_sDef;
protected:
	virtual void	LoadParam(const char* sFileName, const char* sSecName);
public:
	CStrParam();
	virtual ~CStrParam();
	virtual prm_type	GetType(void)
                            { return type_str; }
	virtual const char* GetTypeStr(void)
                            { return TYPE_STR; }
	virtual BOOL		GetAttribStr(prm_attrib attr, CString& str);
	virtual BOOL		SetAttribStr(prm_attrib attr, const char* str);
	virtual BOOL		SupportsAttrib(prm_attrib attr)
                            { return (attr != attr_min && attr != attr_max); }
	virtual CVoidList*	GetValues(void)
                            { return (CVoidList*)&m_params; }
	virtual BOOL		Validate(const char* sValue);
	virtual BOOL		ConvertToString(void* pValue, CString& str);
	virtual BOOL		Save(const char* sFileName, const char* sSecName);
	void				SetDef(const char* sValue)
                            { m_sDef = sValue; m_dwAttrMask |= attr_def; }
	void				AddValue(const char* sValue)
                            { m_params.AddTail(sValue); }
	virtual BOOL		AddValueStr(const char* sValue);
	virtual int			GetValueCount(void)
                            { return m_params.GetCount(); }
	virtual POSITION	GetFirstValuePos(void)
                            { return m_params.GetHeadPosition(); }
	virtual BOOL		GetValueStr(POSITION& pos, CString& str);
};

//	class for array parameter
class CArrayParam : public CStrParam
{
public:
	CArrayParam();
	virtual ~CArrayParam();
    virtual prm_type	GetType(void)
                            { return type_array; }
	virtual const char* GetTypeStr(void)
                            { return TYPE_ARRAY; }
};


//	class for command
typedef	CList<CParam*, CParam*>	CPrmList;

class CCommand
{
protected:
	CString		m_sName;
    CString		m_sAbbreviation;
	CString		m_sHeader;
	CString		m_sMsg;
	CString		m_sDesc;
	CPrmList	m_listParams;

protected:
	void	ClearParams();
    
private:    
    void	ExtractAbbreviation();

public:
	CCommand();
//            { m_sName = ""; m_sAbbreviation = ""; m_sMsg = ""; m_sDesc = ""; }
	virtual ~CCommand();
	BOOL		SetName(const char* sName);
	const char*	GetName(void)
                    { return m_sName; }

    BOOL	SetAbbreviation(const char* sAbbreviation);

    const char*	GetAbbreviation(void)
                    { return m_sAbbreviation; }

	BOOL		SetHeader(const char* sHeader);

	const char*	GetHeader(void)
                    { return m_sHeader; }

	BOOL		SetMsg(const char* sMsg);

	const char*	GetMsg(void)
                    { return m_sMsg; }

	BOOL		SetDesc(const char* sDesc);

	const char*	GetDesc(void)
                    { return m_sDesc; }

/**
* This method adds parameter as a pointer to a CParam object to parameter list
* of a this command.
*
* @param pList A pointer to CPrmList object which is used for 
* command parameter list setting.
*/
	void		GetInfo(CString& info);

/**
* This method adds parameter as a pointer to a CParam object to parameter list
* of a this command.
*
* @param pList A pointer to CPrmList object which is used for 
* command parameter list setting.
*/
	void		AddParam(CParam* pParam)
                    { if (pParam) m_listParams.AddTail(pParam); }

/**
* Set command parameter list
*
* @param pList A pointer to CPrmList object which is used for 
* command parameter list setting.
*/ 	
    void		SetParams(CPrmList* pList);

/** 
* This method retrieves the number of elements in parameter list.
*
* @return an integer value containing the parameter count.
*/
	int			GetParamsCount(void)
                    { return m_listParams.GetCount(); }

/** 
* Retrieves the position of the head element of parameter list.
*
* @return A POSITION value that can be used for iteration or object pointer 
* retrieval; it is NULL if the list is empty.
*/
    POSITION	GetFirstParamPos(void)
                    { return m_listParams.GetHeadPosition(); }

/** 
* Get next pointer to the parameter CParam object of a command 
* by its position in the parameter list.
*
* @param pPos A reference to a POSITION value. 
* The pos is set to the POSITION value of the next entry in the list.
* 
* @return The pointer to the CParam object.
*/
    CParam*		GetNextParam(POSITION& pos)
                    { return m_listParams.GetNext(pos); }

/** 
* Get pointer to the parameter CParam object of a command 
* by its position in the parameter list.
*
* @param pPos A parameter position in the parameter list.
* 
* @return The pointer to the CParam object.
*/
	CParam*	    GetParam(POSITION pos)
                    { return m_listParams.GetAt(pos); }

/** 
* Get pointer to the parameter CParam object of a command 
* by its index.in the parameter list.
*
* @param nIndex A parameter index.
*
* @param pPos A pointer to parameter position value in the parameter list.
* 
* @return The pointer to the CParam object.
*/
	CParam*	    GetParam(int nIndex, POSITION* pPos);

/**
* Load command from ini (Commands.ini) file.
*
* @param sFileName The pointer to the INI type file name.
*
* @param sSecName The section name of the loading command
*
* @return TRUE if the commands are loaded successfully,
* Otherwise the FALSE is returned.
*/
	BOOL		Load(const char* sFileName, const char* sSecName);

/**
* Save command in ini (Commands.ini) file.
*
* @param sFileName The pointer to the INI type file name.
*
* @param sSecName The section name for saving command
*
* @return TRUE if the commands are saved successfully,
* Otherwise the FALSE is returned.
*/
	BOOL		Save(const char* sFileName, const char* sSecName);
};

//	class for command collection
typedef	CList<CCommand*, CCommand*>	CCmdList;

class CCommands  
{
protected:
	CCmdList			m_listCommands;	//	list of the commands
	CMapStringToPtr		m_mapCommands;	//	map command name to POSITION in
                                        //  the m_listCommands
    int m_nLoadableCmdCount;
    int m_nLoadedCmdCount;
    CString m_FirstErrorLoadCmdSection;

protected:
	void			Clear();
    
public:
	CCommands();
	virtual ~CCommands();

/**
* Get the number of commands in the command list.
*
* @return The number of commands in the command list.
*/
	int				GetCount(void);

/**
* Get the position of the head element of the command list.
*
* @return The position of the pointer to the head CCommand object in the list.
*/
	POSITION	    GetFirstPosition(void);

/**
* Get next command in the list.
*
* @param pos The position of the pointer to the getting command CCommand object
* in the list. It takes on a value of the next command.
*
* @return The position of the pointer to CCommand object in the list.
*/
	CCommand*	    GetNext(POSITION& pos);

/**
* Add command to the list
*
* @param pCmd The pointer to the command CCommand object to be added.
*
* @return The position of the pointer to CCommand object in the list.
*/
	POSITION        AddCommand(CCommand* pCmd);

/**
* Remove command from list.
*
* @param pCmd The pointer to the command CCommand object to be removed.
*
* @return TRUE If command is found and removed. Otherwise, FALSE.
*/
	BOOL    		RemCommand(CCommand* pCmd);

/**
* Get command from list by its name
*
* @param sName The command name.
*
* @return The pointer to the CCommand object.
*/
	CCommand*       GetCommand(const char* sName);

/**
* Get command like the given name.
*
* @param sName The name or template of command name.
*
* @param pos The beginning position in the list.
*
* @return The pointer to the CCommand object.
*/
	CCommand*	    GetCommandLike(const char* sName, POSITION& pos);

/**
* Get command from command list by position.
*
* @param pos Position in the list.
*
* @return The pointer to the CCommand object.
*/
    CCommand*	    GetCommand(POSITION pos);
    
/**
* Load commands from ini (Commands.ini) file.
* If any command section is damaged or omitted the loading is continues 
* for next one.
* @param sFileName The pointer to the INI type file name of the 
* predefined commands.
*
* @return TRUE if the commands are loaded successfully, 
* FALSE if file is not found or any command section is damaged or omitted.
*/
	BOOL			Load(const char* sFileName);

/**
* Save commands in ini (Commands.ini) file.
*
* @param sFileName The pointer to the INI type file name.
*
* @return TRUE if the commands are svaed successfully,
* Otherwise the FALSE is returned.
*/
    BOOL			Save(const char* sFileName);

/**
* Get the number of loadable commands from Commands.ini file.
*
* @return the number of loadable commands from Commands.ini file.
*/
    int         GetLoadableCmdCount(void);

/**
* Get the number of loaded commands from Commands.ini file.
*
* @return the number of loaded commands from Commands.ini file.
*/
    int         GetLoadedCmdCount(void);

/**
* Get the first command section while loading process is failed.
*
* @return the name of failed laoding command section.
*/
    CString 	GetFirstErrorLoadCmdSection(void);

};


#endif // !defined(AFX_COMMANDS_H__C011F793_F7BE_4755_8118_B510E8AC337A__INCLUDED_)
