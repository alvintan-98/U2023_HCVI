#ifndef _STI_CACCOUNT_H_
#define _STI_CACCOUNT_H_

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0400
#endif

#include <WinCrypt.h>

#define SESSION_PROVIDER		MS_DEF_PROV
#define SESSION_PROV_TYPE		PROV_RSA_FULL
#define STI_KEY_NAME			"TestScapeInternalKey"
#define SESSION_KEY_ALG			CALG_MD5
#define SESSION_KEY_LENGTH		(56<<16)
#define STI_ENCRYPT_ALGORITHM	CALG_RC4
#define STI_ENCRYPT_BLOCK_SIZE	8
#define STI_ACCOUNT_PAGE_INCR	15

#ifndef CRYPT_SILENT	// This is defined only for Windows 2000 or later
#define CRYPT_SILENT	0
#endif

#define ACCOUNT_DATA_ERROR		"Data integrity failure."

// File structure for acoounts.oem file
// Length of encrypted pulic data.
// Encrypted public data.
// Length of encrypted public key.
// Public key.
// Per user entries:
// Length of private encrypted data.
// Private encrypted data.

typedef enum 
{
	STI_ACCOUNT_ERROR = 0,
	STI_ACCOUNT_OPERATOR,
	STI_ACCOUNT_MAINTENANCE,
	STI_ACCOUNT_ENGINEERING,
	STI_ACCOUNT_ADMINISTRATOR
} StiAccountType;

#define ACCOUNT_PROPERTY_TRANSFER "UserTransferAccount"
#define ACCOUNT_PROPERTY_SETTINGS "TestScapeSettingsAccount"

#define ACCOUNT_DEFAULT_ADMINISTRATOR "Administrator"

// NOTE: All public functions in the following classes have inverted logic:
//       Each function returns 0 (zero) if successful and positive error code otherwise.
typedef enum
{
	STI_ACCOUNT_EDIT = 0,
	STI_PASSWORD_CHANGE,
	STI_SETTINGS_CHANGE
} StiAccountPermissions;

class StiUserAccount;

class StiAccount
{
friend class StiUserAccount;

public:
	// Base Constructor for the class
	StiAccount ();

	// Base Destructor for the class
	~StiAccount();

	// Creates an Empty account database
	// Returns false if initialization failed.
	bool InitAccounts  ( void );

	bool CreateDefault ( void );

	bool LoadAccounts  ( const LPCTSTR file, const LPCTSTR integrity );

	// Creates a new account.
	// Returns an index of an account. -1 indicates an error.
	int   CreateAccount (const LPCTSTR AccountName,
		                 const LPCTSTR AccountPassword);

	bool DeleteAccount ( const int index );
	bool DeleteAccount ( const LPCTSTR AccountName );

	int  LogInVerify   ( const LPCTSTR AccountName, const LPCTSTR AccountPassword );
	int  LogIn         ( const LPCTSTR AccountName, const LPCTSTR AccountPassword );

	bool ResetPassword ( const int index, const LPCTSTR AccountPassword );

	bool SaveToFile ( const LPCTSTR filename = NULL);
	const LPCTSTR GetIntegrityValue ( void );

// This function returns Number of Accounts instead of error. (Zero will identify an error).
	int GetAccountNumber ( void ) const { return accountsNum; }

// This function returns index instead of error. (-1 will identify an error).
	int AccountLookup ( const LPCTSTR AccountName );

// Empty string means invalid index. This will also cut the data to the string supplied.
// This function retunrs the pointer to supplied string.
	const LPCTSTR AccountName ( int index ) const;


// Empty string means invalid index. This will also cut the data to the string supplied.
// This function retunrs the pointer to supplied string.
	const LPCTSTR AccountFullName ( int index );
	const LPCTSTR AccountComment  ( int index );

	StiAccountType AccountType    ( int index );
	bool IsDisabled               ( int index );
	bool CanChangePassword        ( int index );
	bool IsSettings               ( int index );
	bool IsDefaultAccount         ( int index );
	bool IsCurrentAccount		  ( int index );

	const bool NoPasswordAllowed  ( void );
	void NoPasswordAllowed		  ( const bool );

//	const StiAccountType EmptyLogin ( void );
//	void EmptyLogin ( const StiAccountType );

	const LPCTSTR SProcessName ( void );
	const LPCTSTR SProcessPass ( void );
	void SProcess ( const LPCTSTR name, const LPCTSTR pass);

	const LPCTSTR DefaultLogin ( void );
	void DefaultLogin ( const LPCTSTR );

	bool SetAccountFullName ( const LPCTSTR FullName, int index );
	bool SetAccountType ( const StiAccountType type, int index );
	bool SetAccountFlag ( const ULONG mask, const bool state, int index );
	bool SetAccountComment ( const LPCTSTR Comment, int index );

	int ImportAccount ( const StiAccount &db, const int index, const bool overwrite = false );

	const CString & GetDBFile ( void ) const { return fileName; };

private:
	void DestroyAccounts ( void );
	bool VerifyIntegrity ( const LPCTSTR );
//	bool VerifyPermissions ( const StiAccountPermissions, const int );
	StiUserAccount * GetUserAccount ( int ) const;

	int accountsNum, accountsSpace;
	StiUserAccount * activeAccount;
	StiUserAccount * properties;
	StiUserAccount ** accounts;

	CString fileName;
};

#define ACCOUNT_VERSION_CURRENT			((1<<24)|(0<<16)|(0<<8)|(0))		// Version 1.0.0.0

// Flags

#define ACCOUNT_DISABLED				0x00000001
#define ACCOUNT_PASSWORD_NO_CHANGE		0x00000002
#define ACCOUNT_PROPERTIES              0x00000004
#define ACCOUNT_DEFAULT                 0x00000008

#define ACCOUNT_NOPASSWORD              0x00010000
#define ACCOUNT_LOGINDEFAULT			0x00020000
#define ACCOUNT_SECUREPROCESS			0x00040000

#define ACCOUNT_DEFAULT_TYPE_SHIFT      36
#define ACCOUNT_DEFAULT_TYPE_MASK       0x00f00000

class StiUserAccount
{
friend class StiAccount;

public:
	DWORD MatchName     ( const LPCTSTR name );
	DWORD MatchPassword ( const LPCTSTR password );

	const LPCTSTR GetAccountName  ( void );
	const LPCTSTR GetFullName     ( void );
	const LPCTSTR GetComment      ( void );
	StiAccountType GetAccountType ( void );
	ULONG GetAccountFlags         ( void );

protected:
	DWORD CreateAccount ( const LPCTSTR name,
		                  const LPCTSTR password);
	DWORD CreateAccount ( const StiUserAccount *account);
	DWORD ResetAccount  ( const LPCTSTR password);
	DWORD SaveToFile    ( FILE * fOut );
	DWORD LoadFromFile  ( FILE * fIn  );

	void SetAccountFullName ( const LPCTSTR FullName );
	void SetAccountType     ( const StiAccountType type );
	void SetAccountFlag     ( const ULONG mask, const ULONG state );
	void SetAccountComment  ( const LPCTSTR Comment );

	StiUserAccount ();
	~StiUserAccount ();

private:
	void AccountCleanUp ( void );

	DWORD _CreateProvider ( void );
	DWORD _CreateProviderVerify ( void );
	DWORD _ReleaseProvider ( void );

	DWORD _GeneratePrivateKey ( const LPCTSTR password );
	DWORD _GenerateRandomSeed ( void );
	DWORD _ReleaseKey ( void );

	DWORD _DestroyHash ( void );

	DWORD _ResetAccount  ( void );
	DWORD _MatchPassword ( void );

	DWORD _SaveToFile    ( FILE * fOut );
	DWORD _LoadFromFile  ( FILE * fIn  );

	const unsigned char * GetFromBuffer ( const unsigned char * buffer, const unsigned int pSize );

	unsigned int _StrLen ( const LPCTSTR string );

	CString AccountName;
	PBYTE EncryptedData;
	StiAccountType AccountType;
	CString FullName;
	CString Comment;
	ULONG AccountFlags;

	HCRYPTPROV Provider;
	HCRYPTKEY Key;
	HCRYPTHASH Hash;
	BYTE Seed[56];

	static DWORD CRYPT_USE_MACHINE_KEYSET;
};

#endif