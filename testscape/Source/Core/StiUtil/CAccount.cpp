#include "StdAfx.h"
#include "CAccount.h"
#include <malloc.h>
#include "StiException.h"

StiAccount::StiAccount ()
{
	accounts = (StiUserAccount **) 0;
	accountsNum = 0;
	accountsSpace = 0;
	activeAccount = (StiUserAccount *) 0;
	properties = (StiUserAccount *) 0;
}

void StiAccount::DestroyAccounts ( void )
{
	int acc;

	if ( !accounts )
	{
		accountsNum = 0;
		accountsSpace = 0;
		return;
	}

	for ( acc = 0; acc < accountsNum; acc++ )
	{
		accounts[acc]->AccountCleanUp ();
		delete accounts[acc];
	}

	free (accounts);

	accountsNum = 0;
	accountsSpace = 0;
	activeAccount = (StiUserAccount *) 0;
	properties = (StiUserAccount *) 0;

	return;
}

// bool StiAccount::VerifyPermissions ( const StiAccountPermissions permissions, const int index )
// {
// 	if ( !activeAccount )
// 		return false;
// 
// 	switch (permissions)
// 	{
// 	case STI_ACCOUNT_EDIT:
// 		if (accounts[index]->MatchName (ACCOUNT_DEFAULT_ADMINISTRATOR))
// 			return false;
// 	STI_PASSWORD_CHANGE,
// 	STI_SETTINGS_CHANGE
// 
// }
// 
int StiAccount::LogIn ( const char * name, const char * password )
{
	int acc = AccountLookup (name);

	if ( acc == -1 )
		return -2;

	if (accounts[acc]->MatchPassword (password))
		return -1;

	activeAccount = accounts[acc];
	return acc;
}

StiAccount::~StiAccount()
{
	DestroyAccounts();
}

bool StiAccount::InitAccounts ( void )
{
	DestroyAccounts();

	accounts = (StiUserAccount **) malloc (sizeof (StiUserAccount *) * STI_ACCOUNT_PAGE_INCR);

	if ( accounts == NULL )
	{
		accounts = (StiUserAccount **) 0;
		return false;
	}

	accountsNum		= 0;
	accountsSpace	= STI_ACCOUNT_PAGE_INCR;

	return true;
}

int StiAccount::CreateAccount (const char * name, const char * password)
{
	DWORD AccountError;

	int acc;

	for ( acc = 0; acc < accountsNum; acc++ )
		if ( !accounts[acc]->MatchName (name) )
			return -1;

	if ( accountsNum == accountsSpace )
	{
		accounts = (StiUserAccount **) realloc (accounts, sizeof (StiUserAccount *) * (accountsSpace + STI_ACCOUNT_PAGE_INCR) );
		accountsSpace += STI_ACCOUNT_PAGE_INCR;
	}

	accounts[accountsNum] = new StiUserAccount ();

	if ( (AccountError = accounts[accountsNum]->CreateAccount (name, password)) )
	{
		delete accounts[accountsNum];
		return -1;
	}

	accountsNum++;
	return (accountsNum-1);
}
	
int StiAccount::ImportAccount ( const StiAccount &db, const int index, const bool overwrite )
{
	if ( index < 0 || index >= db.GetAccountNumber () )
		return -1;

	int ind;

	if ( (ind = AccountLookup ( db.AccountName(index) )) != -1 && !overwrite )
		return -1;

	if ( ind >= 0 )
		DeleteAccount ( ind );

	if ( accountsNum == accountsSpace )
	{
		accounts = (StiUserAccount **) realloc (accounts, sizeof (StiUserAccount *) * (accountsSpace + STI_ACCOUNT_PAGE_INCR) );
		accountsSpace += STI_ACCOUNT_PAGE_INCR;
	}

	accounts[accountsNum] = new StiUserAccount ();

	accounts[accountsNum]->CreateAccount (db.GetUserAccount (index));
	accountsNum++;
	return (accountsNum-1);
}

bool StiAccount::DeleteAccount ( int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	delete accounts[index];

	if ( index < (int)accountsNum - 1 )
		memcpy (&(accounts[index]), &(accounts[index+1]), sizeof (StiUserAccount *) * (accountsNum - index - 1) );

	accountsNum--;
	accounts[accountsNum] = (StiUserAccount *) 0;

	return true;
}

bool StiAccount::DeleteAccount ( const char * AccountName )
{
	int index = AccountLookup (AccountName);

	if ( index == -1 )
		return false;

	return DeleteAccount (index);
}


int StiAccount::LogInVerify ( const char * name, const char * password )
{
	int acc = AccountLookup (name);

	if ( acc == -1 )
		return -2;

	if (accounts[acc]->MatchPassword (password))
		return -1;

	if ( IsDisabled(acc) )
		return -2;

	return acc;
}

bool StiAccount::ResetPassword ( int index, const char * AccountPassword )
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	if (accounts[index]->ResetAccount (AccountPassword))
		return false;

	return true;
}

int StiAccount::AccountLookup ( const char * name )
{
	int acc;

	for ( acc = 0; acc < (int) accountsNum; acc++ )
		if ( !accounts[acc]->MatchName (name) )
			return acc;

	return -1;
}

bool StiAccount::SaveToFile ( const LPCTSTR filename )
{
	FILE * fOut;
	int acc;

	if ( filename != NULL )
		fileName = filename;

	if(! (fOut = fopen(fileName,"wb")) )
        return false;

	for ( acc = 0; acc < accountsNum; acc++ )
		if ( accounts[acc]->SaveToFile(fOut) )
		{
			fclose (fOut);
			return false;
		}

	fclose (fOut);

	return true;
}

bool StiAccount::LoadAccounts ( const LPCTSTR file, const LPCTSTR integrity )
{
	FILE * fIn;
	DWORD err;

	if ( !file || file == NULL || !file[0] )
		return false;

	if(! (fIn = fopen(file,"rb")) )
        return false;

	char full[_MAX_PATH];

    if( _fullpath( full, file, _MAX_PATH ) == NULL )
		fileName = file;
    else
		fileName = full;

	InitAccounts ();

	while ( !feof(fIn) )
	{
		if ( accountsNum == accountsSpace )
		{
			accounts = (StiUserAccount **) realloc (accounts, sizeof (StiUserAccount *) * (accountsSpace + STI_ACCOUNT_PAGE_INCR) );
			if ( accounts == NULL )
			{
				accounts = (StiUserAccount **) 0;
				throw StiException (ACCOUNT_DATA_ERROR);
				return false;
			}

			accountsSpace += STI_ACCOUNT_PAGE_INCR;
		}

		accounts[accountsNum] = new StiUserAccount ();

		if ( (err = accounts[accountsNum]->LoadFromFile (fIn)) )
		{
			if ( err == ERROR_HANDLE_EOF )
			{
				delete accounts[accountsNum];
				if ( !VerifyIntegrity ( integrity ) )
				{
					InitAccounts ();
					return false;
				}

				return true;
			}

			return false;
		}

		if ( !accounts[accountsNum]->AccountName || !accounts[accountsNum]->AccountName[0] )
			delete accounts[accountsNum];
		else
			accountsNum++;
	}

	if ( !VerifyIntegrity ( integrity ) )
	{
		InitAccounts ();
		return false;
	}

	return true;
}

bool StiAccount::CreateDefault ( void )
{
	InitAccounts ();

// Create default administrative account
	CString name = ACCOUNT_DEFAULT_ADMINISTRATOR;
	CString pass = ACCOUNT_DEFAULT_ADMINISTRATOR;
	pass.MakeLower ();

	int index = CreateAccount ( name, pass );
	if ( index == -1 )
	{
		throw StiException ("Unable to acquire security content.");
		return false;
	}

	SetAccountType     (STI_ACCOUNT_ADMINISTRATOR, index);
	SetAccountFullName ("Default Administrative Account", index);
	SetAccountFlag     (ACCOUNT_DEFAULT, true, index);
	SetAccountComment  ("This is a default administrative account.\nThis should be deleted after initialization.", index);

// Create settings account
	name = ACCOUNT_PROPERTY_SETTINGS;
	pass.Empty ();

	index = CreateAccount ( name, pass );
	if ( index == -1 )
	{
		throw StiException ("Unable to acquire security content.");
		return false;
	}

	SetAccountType     (STI_ACCOUNT_ERROR, index);
	accounts[index]->_GenerateRandomSeed ();
	pass = accounts[index]->Seed;
	SetAccountFullName (pass, index);
	SetAccountFlag     (ACCOUNT_PROPERTIES, true, index);
	SetAccountComment  ("", index);

    HANDLE h = RegisterEventSource (NULL, TEXT("TestScape"));
	if (h == NULL) throw StiException ("Unable to open event log"); 

	const char * report = _strdup ("Default account database was created successfully");
	if (!ReportEvent(h, EVENTLOG_WARNING_TYPE, 0, 
					 0, NULL, 1, 0,
					 &report, NULL))
		throw StiException ("Unable to append a report to event log.");
 
	free ((void *)report);
	DeregisterEventSource(h); 

	return true;
}

const LPCTSTR StiAccount::GetIntegrityValue ( void )
{
	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return ("");

	return accounts[index]->GetFullName ();
}

const bool StiAccount::NoPasswordAllowed  ( void )
{
	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return false;

	return ( accounts[index]->GetAccountFlags() & ACCOUNT_NOPASSWORD ) ? true : false;
}

void StiAccount::NoPasswordAllowed		  ( const bool value )
{
	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return;

	if ( value )
		accounts[index]->SetAccountFlag (ACCOUNT_NOPASSWORD, ACCOUNT_NOPASSWORD);
	else
		accounts[index]->SetAccountFlag (ACCOUNT_NOPASSWORD, 0);
}

const LPCTSTR StiAccount::DefaultLogin ( void )
{
	static char comment[1024];
		
	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return NULL;

	if ( accounts[index]->GetAccountFlags() & ACCOUNT_LOGINDEFAULT )
	{
		if ( accounts[index]->GetComment () == NULL )
			return NULL;

		strcpy (comment, accounts[index]->GetComment ());
		int i = 0;
		while (comment[i] != '\13' && comment[i] != '\0') 
			i++;
		if ( comment[i] == '\0' ) // Old Style
			return comment;

		comment[i] = '\0';

		return comment;
	}
	else
		return NULL;
}

void StiAccount::DefaultLogin ( const LPCTSTR value )
{
	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return;

	char comment[1024];

	if ( accounts[index]->GetComment () == NULL )
		comment[0] = '\0';
	else
		strcpy (comment, accounts[index]->GetComment ());

	int i = 0;
	while (comment[i] != '\13' && comment[i] != '\0') 
		i++;

	char newcomment[1024];

	if ( value == NULL )
	{
		accounts[index]->SetAccountFlag (ACCOUNT_LOGINDEFAULT, 0 );
		strcpy (newcomment, &(comment[i]));
		accounts[index]->SetAccountComment (newcomment);
	}
	else
	{
		accounts[index]->SetAccountFlag (ACCOUNT_LOGINDEFAULT, ACCOUNT_LOGINDEFAULT );
		strcpy (newcomment, value);
		strcat (newcomment, &(comment[i]));
		accounts[index]->SetAccountComment (newcomment);
	}
}


const LPCTSTR StiAccount::SProcessName ( void )
{
	static char comment[1024];
	char * sname;
		
	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return NULL;

	if ( accounts[index]->GetAccountFlags() & ACCOUNT_SECUREPROCESS )
	{
		if ( accounts[index]->GetComment () == NULL )
			return NULL;

		strcpy (comment, accounts[index]->GetComment ());
		int i = 0;
		while (comment[i] != '\13' && comment[i] != '\0') 
			i++;

		if ( comment[i] == '\0' ) // Old Style
			return NULL;

		comment[i] = '\0';
		i++; sname = &(comment[i]);

		while (comment[i] != '\13' && comment[i] != '\0') 
			i++;

		comment[i] = '\0';

		return sname;
	}
	else
		return NULL;
}

const LPCTSTR StiAccount::SProcessPass ( void )
{
	static char comment[1024];
	char * spass;
		
	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return NULL;

	if ( accounts[index]->GetAccountFlags() & ACCOUNT_SECUREPROCESS )
	{
		if ( accounts[index]->GetComment () == NULL )
			return NULL;

		strcpy (comment, accounts[index]->GetComment ());
		int i = 0;
		while (comment[i] != '\13' && comment[i] != '\0') // Skip default login
			i++;
		if ( comment[i] == '\0' ) // Old Style
			return NULL;
		i++;

		while (comment[i] != '\13' && comment[i] != '\0') // Skip secure name
			i++;
		if ( comment[i] == '\0' ) // No Pass???
			return NULL;
		i++;
		spass = &(comment[i]);	// There should be nothing after secure password

		return spass;
	}
	else
		return NULL;
}

void StiAccount::SProcess ( const LPCTSTR name, const LPCTSTR pass)
{
	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return;

	char comment[1024];

	if ( accounts[index]->GetComment () == NULL )
		comment[0] = '\0';
	else
		strcpy (comment, accounts[index]->GetComment ());

	int i = 0;
	while (comment[i] != '\13' && comment[i] != '\0') 
		i++;

	comment[i] = '\0';

	char newcomment[1024];

	if ( name == NULL || pass == NULL )
	{
		accounts[index]->SetAccountFlag (ACCOUNT_SECUREPROCESS, 0 );
		strcpy (newcomment, comment);
		strcat (newcomment, "\13\13");
		accounts[index]->SetAccountComment (newcomment);
	}
	else
	{
		accounts[index]->SetAccountFlag (ACCOUNT_SECUREPROCESS, ACCOUNT_SECUREPROCESS );
		strcpy (newcomment, comment);
		strcat (newcomment, "\13");
		strcat (newcomment, name);
		strcat (newcomment, "\13");
		strcat (newcomment, pass);
		accounts[index]->SetAccountComment (newcomment);
	}
}

bool StiAccount::VerifyIntegrity ( const LPCTSTR integrity )
{
	if ( ! strcmp ("internal_new", integrity) )
		return true;

	int index = AccountLookup (ACCOUNT_PROPERTY_SETTINGS);

	if ( index < 0 )
		return false;

	if ( strcmp (accounts[index]->GetFullName (), integrity) )
		return false;

	return true;
}


StiUserAccount * StiAccount::GetUserAccount ( int index ) const
{
	if ( index < 0 || index >= (int)accountsNum )
		return NULL;

	return accounts[index];
}

const LPCTSTR StiAccount::AccountName ( int index ) const
{
	if ( index < 0 || index >= (int)accountsNum )
		return ("");

	return accounts[index]->GetAccountName ();
}

const LPCTSTR StiAccount::AccountFullName ( int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return ("");

	return accounts[index]->GetFullName ();
}

const LPCTSTR StiAccount::AccountComment ( int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return ("");

	return accounts[index]->GetComment ();
}

StiAccountType StiAccount::AccountType ( int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return STI_ACCOUNT_ERROR;

	return accounts[index]->GetAccountType();
}

bool StiAccount::IsDisabled (int index)
{
	if ( index < 0 || index >= (int)accountsNum )
		return true;

	return ( accounts[index]->GetAccountFlags() & ACCOUNT_DISABLED ) ? true : false;
}

bool StiAccount::IsSettings (int index)
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	return ( accounts[index]->GetAccountFlags() & ACCOUNT_PROPERTIES ) ? true : false;
}

bool StiAccount::IsDefaultAccount (int index)
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	return ( accounts[index]->GetAccountFlags() & ACCOUNT_DEFAULT ) ? true : false;
}

bool StiAccount::IsCurrentAccount ( int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	return (accounts[index] == activeAccount);
}

bool StiAccount::CanChangePassword ( int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	return ( accounts[index]->GetAccountFlags() & ACCOUNT_PASSWORD_NO_CHANGE ) ? false : true;
}

bool StiAccount::SetAccountFullName ( const LPCTSTR FullName, int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	accounts[index]->SetAccountFullName (FullName);

	return true;
}

bool StiAccount::SetAccountType ( const StiAccountType type, int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	accounts[index]->SetAccountType (type);
	return true;
}

bool StiAccount::SetAccountFlag ( const ULONG mask, const bool state, int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	if ( state )
		accounts[index]->SetAccountFlag (mask, mask);
	else
		accounts[index]->SetAccountFlag (mask, 0);

	return true;
}

bool StiAccount::SetAccountComment ( const LPCTSTR Comment, int index )
{
	if ( index < 0 || index >= (int)accountsNum )
		return false;

	accounts[index]->SetAccountComment (Comment);

	return true;
}














// Show Messages for both classes are using the same memory space for synchronization.
DWORD StiUserAccount::CRYPT_USE_MACHINE_KEYSET = CRYPT_MACHINE_KEYSET;

StiUserAccount::StiUserAccount ()
{
	AccountName = (char *) 0;
	EncryptedData = (PBYTE) 0;
	AccountType = STI_ACCOUNT_ERROR;
	FullName = (char *) 0;
	Comment = (char *) 0;
	AccountFlags = 0;

	Provider = 0;
	Key = 0;
	Hash = 0;
}

StiUserAccount::~StiUserAccount ()
{
	AccountCleanUp();
}

DWORD StiUserAccount::_CreateProviderVerify ( void )
{
	DWORD Result = _CreateProvider ();

	if ( Result == NTE_EXISTS )			// Force delete content provider
	{
		if( ! CryptAcquireContext   // Attempt to link to the existing key
			(
			&Provider,           // Handle to the CSP
			STI_KEY_NAME,        // Container name 
			SESSION_PROVIDER,    // Use the default provider
			SESSION_PROV_TYPE,   // Provider type
			CRYPT_USE_MACHINE_KEYSET // Store keys in workstation space, not in the local space
			| CRYPT_DELETEKEYSET // Delete all security content
			| CRYPT_SILENT       // Do not display any messages or inquiries
			)
		)
		{
			Result = GetLastError ();

			if ( Result == NTE_BAD_KEYSET )
			{
				if ( !CRYPT_USE_MACHINE_KEYSET )
					return Result;
				else
				{
					CRYPT_USE_MACHINE_KEYSET = 0;
					return _CreateProviderVerify ();		// Attempt to use local user settings
				}
			}

			return Result;
		}

		Provider = 0;
		Key = 0;
		Hash = 0;

		return _CreateProvider ();
	}

	return Result;
}

DWORD StiUserAccount::_CreateProvider ( void )
{
	DWORD CryptError;
	
	_ReleaseProvider();

	if( ! CryptAcquireContext   // Attempt to link to the existing key
	    (
		 &Provider,           // Handle to the CSP
		 STI_KEY_NAME,        // Container name 
		 SESSION_PROVIDER,    // Use the default provider
		 SESSION_PROV_TYPE,   // Provider type
		 CRYPT_USE_MACHINE_KEYSET // Store keys in workstation space, not in the local space
		 | CRYPT_SILENT       // Do not display any messages or inquiries
		)
	  )
	{
		CryptError = GetLastError ();

		if ( CryptError == NTE_BAD_KEYSET )
		{
			if( ! CryptAcquireContext   // Attempt to create a new key
				(
				 &Provider,           // Handle to the CSP
				 STI_KEY_NAME,        // Container name 
				 SESSION_PROVIDER,    // Use the default provider
				 SESSION_PROV_TYPE,   // Provider type
				 CRYPT_USE_MACHINE_KEYSET // Store keys in workstation space, not in the local space
				 | CRYPT_SILENT       // Do not display any messages or inquiries
				 | CRYPT_NEWKEYSET    // Create new key
				)
			  )
			{
				CryptError = GetLastError ();
				return CryptError;
			}
		}
		else if ( CryptError == NTE_KEYSET_ENTRY_BAD ) // Corrupted key found
		{
			if( ! CryptAcquireContext   // Attempt to destroy the corrupted key
				(
				 &Provider,           // Handle to the CSP
				 STI_KEY_NAME,        // Container name 
				 SESSION_PROVIDER,    // Use the default provider
				 SESSION_PROV_TYPE,   // Provider type
				 CRYPT_USE_MACHINE_KEYSET // Store keys in workstation space, not in the local space
				 | CRYPT_SILENT       // Do not display any messages or inquiries
				 | CRYPT_DELETEKEYSET // Delete corrupted key
				)
			  )
			{
				CryptError = GetLastError ();
				return CryptError;
			}

			if( ! CryptAcquireContext   // Attempt to create a new key
				(
				 &Provider,           // Handle to the CSP
				 STI_KEY_NAME,        // Container name 
				 SESSION_PROVIDER,    // Use the default provider
				 SESSION_PROV_TYPE,   // Provider type
				 CRYPT_USE_MACHINE_KEYSET // Store keys in workstation space, not in the local space
				 | CRYPT_SILENT       // Do not display any messages or inquiries
				 | CRYPT_NEWKEYSET    // Create new key
				)
			  )
			{
				CryptError = GetLastError ();
				return CryptError;
			}
		}
		else
		{
			return CryptError;
		}
	}

	return 0;
}

DWORD StiUserAccount::_ReleaseProvider ( void )
{
	if ( Provider )
		CryptReleaseContext(Provider, 0);  // Release handle if already in use.

	Provider = 0;

	return 0;
}


DWORD StiUserAccount::_GeneratePrivateKey ( const char * password )
{
	//--------------------------------------------------------------------
	// Create a hash object. 

	if( !CryptCreateHash( Provider, SESSION_KEY_ALG, 0, 0, &Hash))
    {
        return GetLastError ();
    }

	//--------------------------------------------------------------------
	// Hash the password. 

	if( !CryptHashData( Hash, (BYTE *)password, _StrLen(password), 0))
    {
        return GetLastError ();
    }

	//--------------------------------------------------------------------
	// Derive a session key from the hash object. 

	if( !CryptDeriveKey( Provider, STI_ENCRYPT_ALGORITHM, Hash, SESSION_KEY_LENGTH, &Key))
    {
        return GetLastError ();
    }

	return 0;
}

DWORD StiUserAccount::_GenerateRandomSeed ( void )
{
	if(!CryptGenRandom(Provider, 32, Seed)) 
    {
        return GetLastError ();
    }
    unsigned int s = 1;
	for (int i = 0; i < 32; i++)
		if (!Seed[i]) Seed[i] = (BYTE) (rand_r(&s)*0xff/RAND_MAX+1);
//		Seed[i] = '!'+Seed[i] * ('~'-'!') / 0xff;

	Seed[32]=0;

	return 0;
}

DWORD StiUserAccount::_ReleaseKey ( void )
{
	if ( Key )
	    CryptDestroyKey(Key);

	Key = 0;

	return 0;
}

DWORD StiUserAccount::_DestroyHash ( void )
{
	if ( Hash )
		CryptDestroyHash(Hash);

	Hash = 0;

	return 0;
}


void StiUserAccount::AccountCleanUp ( void )
{
	if (AccountName)	
		AccountName.Empty();

	if (EncryptedData) 
	{
		memset (EncryptedData, 0, _msize(EncryptedData)); // make sure content cannot be retrieved later on.
		free (EncryptedData);
		EncryptedData = (PBYTE) 0;
	}

	AccountType = STI_ACCOUNT_ERROR;
	AccountFlags = 0;

	if (FullName) 
		FullName.Empty();

	if (Comment) 
		Comment.Empty();
}

DWORD StiUserAccount::CreateAccount (const char * name, const char * password)
{
	AccountCleanUp ();
	AccountName = _strdup (name);
	return ResetAccount(password);
}

DWORD StiUserAccount::CreateAccount ( const StiUserAccount *account)
{
	AccountCleanUp ();
	AccountName = account->AccountName;
	AccountType = account->AccountType;
	FullName = account->FullName;
	Comment = account->Comment;
	AccountFlags = account->AccountFlags;

	DWORD dwCount = _StrLen (AccountName);

	EncryptedData = (PBYTE) malloc (dwCount);
	memcpy (EncryptedData, account->EncryptedData, dwCount);

	return 0;
}

DWORD StiUserAccount::ResetAccount ( const char * password)
{
	DWORD LastError = 0;

	LastError = _CreateProviderVerify ();
	if (!LastError) LastError = _GeneratePrivateKey (password);
	_DestroyHash ();
	if (!LastError) LastError = _ResetAccount ();
	_ReleaseKey ();
	_ReleaseProvider ();

	return LastError;
}

DWORD StiUserAccount::_ResetAccount ()
{
	PBYTE pbBuffer; 
	DWORD dwBlockLen; 
	DWORD dwBufferLen; 
	DWORD dwCount; 

	//--------------------------------------------------------------------
	// Determine number of bytes to encrypt at a time. 
	// This must be a multiple of ENCRYPT_BLOCK_SIZE.
	// ENCRYPT_BLOCK_SIZE is set by a #define statement.

	dwBlockLen = 1000 - 1000 % STI_ENCRYPT_BLOCK_SIZE; 

	//--------------------------------------------------------------------
	// Determine the block size. If a block cipher is used, 
	// it must have room for an extra block. 

	if(STI_ENCRYPT_BLOCK_SIZE > 1) 
		dwBufferLen = dwBlockLen + STI_ENCRYPT_BLOCK_SIZE; 
	else 
		dwBufferLen = dwBlockLen; 
    
	//--------------------------------------------------------------------
	// Allocate memory. 
	if (!(pbBuffer = (BYTE *)malloc(dwBufferLen)))
    {
        return GetLastError ();
    }

	//--------------------------------------------------------------------
	// Create source data. 
	dwCount = _StrLen (AccountName);

	memcpy ( pbBuffer, AccountName, _StrLen (AccountName) );

	//--------------------------------------------------------------------
	// Encrypt data. 
	if( !CryptEncrypt( Key, 0, TRUE, 0, pbBuffer, &dwCount, dwBufferLen ) )
    {
		free (pbBuffer);
        return GetLastError ();
    }

	//--------------------------------------------------------------------
	// Record data. 

	EncryptedData = (PBYTE) malloc (dwCount);
	memcpy (EncryptedData, pbBuffer, dwCount);

	//--------------------------------------------------------------------
	// Record Account Name. NOTE: Account Name is Case-Sensitive

	free (pbBuffer);
	return 0;
} 

DWORD StiUserAccount::MatchName     ( const char * name )
{
	if ( _stricmp (name, AccountName) )
		return 1;
	else
		return 0;
}

DWORD StiUserAccount::MatchPassword ( const char * password )
{
	DWORD LastError = 0;

	LastError = _CreateProviderVerify ();
	if (!LastError) LastError = _GeneratePrivateKey (password);
	_DestroyHash ();
	if (!LastError) LastError = _MatchPassword ();
	_ReleaseKey ();
	_ReleaseProvider ();

	return LastError;
}

DWORD StiUserAccount::_MatchPassword ( void  )
{
	PBYTE pbBuffer; 
	DWORD dwBufferLen; 
	DWORD dwCount; 

	char * tolerance;

	//--------------------------------------------------------------------
	// Allocate memory. 
	dwBufferLen = 1000 - 1000 % STI_ENCRYPT_BLOCK_SIZE; 
	if (!(pbBuffer = (BYTE *)malloc(dwBufferLen)))
    {
        return GetLastError ();
    }

	//--------------------------------------------------------------------
	// Create source data. 
	memcpy ( pbBuffer, EncryptedData, _msize(EncryptedData) );
	dwCount = _msize(EncryptedData);

	//--------------------------------------------------------------------
	// Decrypt data. 
	if(!CryptDecrypt(Key, 0, TRUE, 0, pbBuffer, &dwCount))
    {
        return GetLastError ();
    }

	tolerance = (char *) malloc (dwCount+1);
	memcpy (tolerance, pbBuffer, dwCount);
	tolerance[dwCount] = '\0';

	DWORD result = strcmp (tolerance, AccountName);

	free (tolerance);
	free (pbBuffer);

	return result;
}

unsigned int StiUserAccount::_StrLen ( const char * string )
{
	if (!string)
		return 0;
	else
		return strlen (string);
}

DWORD StiUserAccount::_SaveToFile ( FILE * fOut )
{
	PBYTE dwBuffer;
	PBYTE pbBuffer; 
	DWORD pbBufferLen;
	DWORD dwBufferLen;
	DWORD dwBlockLen; 
	DWORD dwCount; 
	DWORD itemLen;

	fwrite (&Seed, 1, 32, fOut);
	if (ferror(fOut))
    {
	    return GetLastError ();
	}

	pbBufferLen = + sizeof (ULONG)							// Account Version
		          + sizeof (DWORD) + _StrLen(AccountName)	// Login Name
				  + sizeof (StiAccountType)					// Login Type
				  + sizeof (DWORD) + _StrLen(FullName)		// User name
				  + sizeof (DWORD) + _StrLen(Comment)		// Comments
				  + sizeof (ULONG);							// Flags

	if (! (pbBuffer = (PBYTE) malloc (pbBufferLen) ))
    {
        return GetLastError ();
    }

	PBYTE pBuffer = pbBuffer;

	ULONG version = ACCOUNT_VERSION_CURRENT;
	memcpy (pBuffer, &version, sizeof (ULONG)); pBuffer += sizeof (ULONG);

	itemLen = _StrLen(AccountName); memcpy (pBuffer, &itemLen, sizeof(DWORD)); pBuffer += sizeof(DWORD);
	memcpy (pBuffer, AccountName, itemLen); pBuffer += itemLen;

	memcpy (pBuffer, &AccountType, sizeof(StiAccountType)); pBuffer += sizeof(StiAccountType);

	itemLen = _StrLen(FullName); memcpy (pBuffer, &itemLen, sizeof(DWORD)); pBuffer += sizeof(DWORD);
	memcpy (pBuffer, FullName, itemLen); pBuffer += itemLen;

	itemLen = _StrLen(Comment); memcpy (pBuffer, &itemLen, sizeof(DWORD)); pBuffer += sizeof(DWORD);
	memcpy (pBuffer, Comment, itemLen); pBuffer += itemLen;

	memcpy (pBuffer, &AccountFlags, sizeof(ULONG)); pBuffer += sizeof(ULONG);

	//--------------------------------------------------------------------
	// Determine number of bytes to encrypt at a time. 
	// This must be a multiple of ENCRYPT_BLOCK_SIZE.
	// ENCRYPT_BLOCK_SIZE is set by a #define statement.

	dwBlockLen = pbBufferLen - pbBufferLen % STI_ENCRYPT_BLOCK_SIZE; 

	//--------------------------------------------------------------------
	// Determine the block size. If a block cipher is used, 
	// it must have room for an extra block. 

	if	(STI_ENCRYPT_BLOCK_SIZE > 1) 
		dwBufferLen = dwBlockLen + STI_ENCRYPT_BLOCK_SIZE; 
	else 
		dwBufferLen = dwBlockLen; 
    
	//--------------------------------------------------------------------
	// Allocate memory. 
	if(!(dwBuffer = (BYTE *)malloc(dwBufferLen)))
    {
        return GetLastError ();
    }

	memcpy (dwBuffer, pbBuffer, pbBufferLen); 
	dwCount = pbBufferLen;
	//--------------------------------------------------------------------
	// Encrypt data. 

	if ( !CryptEncrypt(Key, 0, TRUE, 0, dwBuffer, &dwCount, dwBufferLen) )
    {
	    return GetLastError ();
	}

	//--------------------------------------------------------------------
	// Write data to the destination file. 

	fwrite (&dwCount, 1, sizeof (DWORD), fOut);
	fwrite (dwBuffer, 1, dwCount, fOut); 

	if (ferror(fOut))
    {
	    return GetLastError ();
	}

	free (pbBuffer);
	free (dwBuffer);

	dwCount = _msize (EncryptedData);

	fwrite (&dwCount, 1, sizeof (DWORD), fOut);
	fwrite (EncryptedData, 1, dwCount, fOut); 

	if (ferror(fOut))
    {
	    return GetLastError ();
	}

	return 0;
}

DWORD StiUserAccount::SaveToFile ( FILE * fOut )
{
	DWORD LastError = 0;

	LastError = _CreateProviderVerify ();
	if (!LastError) LastError = _GenerateRandomSeed();
	if (!LastError) LastError = _GeneratePrivateKey ((char *)Seed);
	_DestroyHash ();
	if (!LastError) LastError = _SaveToFile (fOut);
	_ReleaseKey ();
	_ReleaseProvider ();

	return LastError;
}

DWORD StiUserAccount::_LoadFromFile ( FILE * fIn )
{
	PBYTE dwBuffer;
	PBYTE pbBuffer; 
	DWORD dwBufferLen;
	DWORD dwBlockLen; 
	DWORD dwCount; 
	DWORD itemLen;

	//--------------------------------------------------------------------
	// Determine number of bytes to encrypt at a time. 
	// This must be a multiple of ENCRYPT_BLOCK_SIZE.
	// ENCRYPT_BLOCK_SIZE is set by a #define statement.

	fread (&dwCount, 1, sizeof (DWORD), fIn);

	dwBlockLen = dwCount - dwCount % STI_ENCRYPT_BLOCK_SIZE; 

	//--------------------------------------------------------------------
	// Determine the block size. If a block cipher is used, 
	// it must have room for an extra block. 

	if	(STI_ENCRYPT_BLOCK_SIZE > 1) 
		dwBufferLen = dwBlockLen + STI_ENCRYPT_BLOCK_SIZE; 
	else 
		dwBufferLen = dwBlockLen; 
    
	//--------------------------------------------------------------------
	// Allocate memory. 
	if(!(dwBuffer = (BYTE *)malloc(dwBufferLen)))
    {
        return GetLastError ();
    }

	//--------------------------------------------------------------------
	// Read data from the source file. 
	fread (dwBuffer, 1, dwCount, fIn); 
	if (ferror(fIn))
    {
	    return GetLastError ();
	}

	//--------------------------------------------------------------------
	// Decrypt data. 

	if ( !CryptDecrypt(Key, 0, TRUE, 0, dwBuffer, &dwCount) )
    {
	    return GetLastError ();
	}

	pbBuffer = dwBuffer;

	ULONG version = *(ULONG *)pbBuffer;
	pbBuffer += sizeof (ULONG);

	// Following code must alter in accord with the version of Account file to be backward compatible.
	// No items can be removed from the Q, thus making it forward compatible by leaving buffer unread.

	if (version != ACCOUNT_VERSION_CURRENT)
	{
		return ERROR_BAD_FORMAT;
	}

	itemLen = *(DWORD *)pbBuffer;
	pbBuffer += sizeof (DWORD);
	AccountName = GetFromBuffer (pbBuffer, itemLen);
	pbBuffer += itemLen;

	AccountType = *(StiAccountType *) pbBuffer;
	pbBuffer += sizeof (StiAccountType);

	itemLen = *(DWORD *)pbBuffer;
	pbBuffer += sizeof (DWORD);
	FullName = GetFromBuffer(pbBuffer, itemLen);
	pbBuffer += itemLen;

	itemLen = *(DWORD *)pbBuffer;
	pbBuffer += sizeof (DWORD);
	Comment = GetFromBuffer(pbBuffer, itemLen);
	pbBuffer += itemLen;

	AccountFlags = *(ULONG *)pbBuffer;
	pbBuffer += sizeof (ULONG);

	// End of buffer parsing.

	free (dwBuffer);

	fread (&dwCount, 1, sizeof (DWORD), fIn);
	if(!(EncryptedData = (PBYTE) malloc (dwCount)))
    {
        return GetLastError ();
    }
	fread (EncryptedData, 1, dwCount, fIn); 

	if (ferror(fIn))
    {
	    return GetLastError ();
	}

	return 0;
}

DWORD StiUserAccount::LoadFromFile ( FILE * fIn )
{
	DWORD LastError = 0;

	AccountCleanUp();
	LastError = _CreateProviderVerify ();

	if (!fread (&Seed, 1, 32, fIn))
	{
		return ERROR_HANDLE_EOF;
	}

	if (ferror(fIn))
    {
	    return GetLastError ();
	}

	Seed[32] = '\0';

	if (!LastError) LastError = _GeneratePrivateKey ((char *)Seed);
	_DestroyHash ();
	if (!LastError) LastError = _LoadFromFile (fIn);
	_ReleaseKey ();
	_ReleaseProvider ();

	return LastError;
}

const unsigned char * StiUserAccount::GetFromBuffer ( const unsigned char * buffer, const unsigned int pSize )
{
	static unsigned char * lBuffer = (unsigned char *) 0;

	if ( !lBuffer )
	{
		if ( ( lBuffer = (unsigned char *) malloc (pSize+1) ) == NULL )
			throw StiException (ACCOUNT_DATA_ERROR);
	}
	else if ( _msize (lBuffer) < (pSize + 1) )
	{
		if ( ( lBuffer = (unsigned char *) realloc (lBuffer, pSize+1) ) == NULL )
			throw StiException (ACCOUNT_DATA_ERROR);
	}

	memcpy (lBuffer, buffer, pSize);
	memset (&(lBuffer[pSize]), 0, _msize(lBuffer)-pSize);

	return lBuffer;
}

const LPCTSTR StiUserAccount::GetAccountName ( void )
{
	return AccountName;
}

const LPCTSTR StiUserAccount::GetFullName    ( void )
{
	return FullName;
}

const LPCTSTR StiUserAccount::GetComment     ( void )
{
	return Comment;
}

StiAccountType StiUserAccount::GetAccountType ( void )
{
	return AccountType;
}

ULONG StiUserAccount::GetAccountFlags ( void )
{
	return AccountFlags;
}

void StiUserAccount::SetAccountFullName ( const LPCTSTR fullName )
{
	FullName = fullName;
}

void StiUserAccount::SetAccountType     ( const StiAccountType type )
{
	AccountType = type;
}

void StiUserAccount::SetAccountFlag     ( const ULONG mask, const ULONG state )
{
	AccountFlags = (AccountFlags & ~mask) | (mask & state);
}

void StiUserAccount::SetAccountComment  ( const LPCTSTR comment )
{
	Comment = comment;
}

