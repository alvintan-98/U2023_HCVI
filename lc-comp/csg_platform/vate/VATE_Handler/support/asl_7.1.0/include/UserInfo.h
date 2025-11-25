#ifndef INC_USERINFO
#define INC_USERINFO

#ifdef TEST_EXE
#include "misc.h" // class STRING
#endif 
 
#ifdef _USRDLL	//4.40PR84
#define UI_CLASS __declspec(dllimport)
#else
#define UI_CLASS __declspec(dllexport)
#endif

// This class encapsulates all the information about one user
class UI_CLASS UserInfo : public StoredObject
{
public:
	UserInfo (void);
	~UserInfo (void);

    long GetStorageSizeBytes (void);
    long SaveToBuffer (void *);
    long LoadFromBuffer (const void *);

	BOOL Assign (const char *);
	const char *GetDetailsString (void);
    const char *GetSaveString (void);

	void AssignUserName (const char *name);
    void AssignUserPassword (const char *pwd);
	void AssignOperatorPriv (BOOL);
	void AssignMaintenancePriv (BOOL);
	void AssignEngineeringPriv (BOOL);
	void AssignProgrammingPriv (BOOL);
	void AssignSysAdminPriv (BOOL);

	const char *GetUserName (void);
	const char *GetUserPassword (void);
	BOOL HasOperatorPriv (void);
	BOOL HasMaintenancePriv (void);
	BOOL HasEngineeringPriv (void);
	BOOL HasProgrammingPriv (void);
	BOOL HasSysAdminPriv (void);

	BOOL HasOnlyOperatorPriv (void);

	void AssignLoggedOnAsOperator (BOOL);
	void AssignLoggedOnAsEngineer (BOOL);
	void AssignLoggedOnAsCreate	(BOOL);
	void AssignLoggedOnAsSupervisor  (BOOL);
	void AssignLoggedOnAsMaintenance (BOOL);

	BOOL LoggedOnAsOperator (void);
	BOOL LoggedOnAsEngineer (void);
	BOOL LoggedOnAsCreate	(void);
	BOOL LoggedOnAsSupervisor  (void);
	BOOL LoggedOnAsMaintenance (void);

	const char *GetLoggedOnStatusString (void);

protected:

	STRING m_user_name;
    STRING m_password;

    union 
    {
        BYTE m_status_priv;

	    struct
	    {
		    BYTE oper : 1;
		    BYTE main : 1;
		    BYTE engn : 1;
		    BYTE prog : 1;
		    BYTE sysa : 1;
	    } m_priv;

    };


	STRING m_log_status;
	void clear_log_status (void);

    union
    {
        BYTE m_log_on_status;

	    struct 
	    {
		    BYTE m_log_oper : 1;
		    BYTE m_log_main : 1;
		    BYTE m_log_engn : 1;
		    BYTE m_log_prog	: 1;
		    BYTE m_log_sysa : 1;
	    };
    };
};

#endif

