// ========================================================================= 
// Launch a separate process.
//
// Fully qualified string to process.
// The wait parameter will optionally hang this thread until the process terminates.
// ========================================================================= 

extern DWORD LaunchStandardProcess (const CString&, BOOL wait = FALSE, const CString& commandLine = "");
extern DWORD LaunchSecureProcess   (const CString&, BOOL wait = FALSE, const CString& commandLine = "");
extern void  VerifySystemFile      (const CString& fileName);
