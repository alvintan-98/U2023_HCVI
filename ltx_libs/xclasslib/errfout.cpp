#include "include/errfout.hxx"

 ErrorFileOutput::ErrorFileOutput (VOID)
{
    f = NULL;
    bOpened = NO;
}

 ErrorFileOutput::ErrorFileOutput (FILE *fMyFile)
{
    f = fMyFile;
    bOpened = NO;
}

 ErrorFileOutput::ErrorFileOutput (TEXT *szFileName, 
                                              TEXT *szFileMode)
{
    bOpened = ((f = fopen (szFileName, szFileMode)) != NULL);
}

 ErrorFileOutput::~ErrorFileOutput ()
{
    // Close the file if we opened it.
    if (bOpened)
        {
            fclose (f);
        }
}

VOID ErrorFileOutput::issueError(const char *szAppName, WORD wErrorType,
                                  TEXT *szMsg) const
{
    // Print the message out onto the file.
    fprintf (f, "%s%s%s: %s", szAppName, (wErrorType != ERR_INFO) ? " " : "",
             errorText (wErrorType), szMsg);
}

const char *ErrorFileOutput::questionError(const char *szAppName,
                                      WORD wErrorType, const char *szMsg,
                                      const char *szOption1, const char *szOption2,
                                      const char *szOption3,
                                      const char *szDefaultOption) const
{
   TEXT  szResponse [MAX_MESSAGE_LEN];
   const char    *szResult;
    
    // Output the question.
    printf ("%s %s: %s", szAppName, errorText (wErrorType), szMsg);
    
    // Output the options.
    printf (" (");
    if (szOption1 != NULL)
        {
            printf ("%s%s%s%s", 
                    (szDefaultOption == szOption1) ? "[" : "",
                    szOption1, 
                    (szDefaultOption == szOption1) ? "]" : "",
                    (szOption2 != NULL || szOption3 != NULL) ? "," : "");
        }
    if (szOption2 != NULL)
        {
            printf ("%s%s%s%s%s", 
                    (szOption1 != NULL) ? " " : "",
                    (szDefaultOption == szOption2) ? "[" : "",
                    szOption2, 
                    (szDefaultOption == szOption2) ? "]" : "",
                    (szOption3 != NULL) ? "," : "");
        }
    if (szOption3 != NULL)
        {
            printf ("%s%s%s%s", 
                    (szOption1 != NULL || szOption2 != NULL) ? " " : "",
                    (szDefaultOption == szOption3) ? "[" : "",
                    szOption3,
                    (szDefaultOption == szOption3) ? "]" : "");
        }
    printf (") ");
    
    // Wait for a response
    szResult = NULL;
    char* l;
    while (szResult == NULL)
        {
            TEXT    *szToken;
            
            fgets (szResponse, MAX_MESSAGE_LEN, stdin);
            szToken = strtok_r (szResponse, " \t\n", &l);
            // LTXun19923 - daj - If the user just hits return on stdin,
            //  strtok_r() will return a null pointer because no tokens are
            //  found.  Catch this condition and use the default selection.
            if (szToken == NULL) {
                szResult = szDefaultOption;
                break;
            }
            if (strlen (szToken) == 0)
                {
                    szResult = szDefaultOption;
                }
            else if (szOption1 != NULL && 
                     strncasecmp(szToken, szOption1, strlen(szToken)) == 0)
                {
                    szResult = szOption1;
                }
            else if (szOption2 != NULL && 
                     strncasecmp(szToken, szOption2, strlen(szToken)) == 0)
                {
                    szResult = szOption2;
                }
            else if (szOption3 != NULL && 
                     strncasecmp(szToken, szOption3, strlen(szToken)) == 0)
                {
                    szResult = szOption3;
                }
        }
    
    return (szResult);
}

VOID ErrorFileOutput::setFile (FILE *fMyFile)
{
    // Close the existing file if there is one and we opened it.
    if (f != NULL && bOpened)
        {
            fclose (f);
        }
    
    // Setup the new file.
    f = fMyFile;
    bOpened = NO;
}
