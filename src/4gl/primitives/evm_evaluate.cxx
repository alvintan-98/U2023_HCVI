#include <pwd.h>
#include <unistd.h>
#include <enVaccessLib.hxx>

//
// ********************************************************************
// expand_tilde  ( formerly process_mask_string() )
// Purpose: process the mask string for ~
// ********************************************************************
char *expand_tilde ( const char *name )
{
    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0, "ENTER expand_tilde(%s)", name);
    static char tmpbuf [PATH_MAX];   // BB 8/96 -made this static since we're returning it
    tmpbuf [0] = '\0';

    if ( name != NULL )
    {
        //char buf [PATH_MAX];
        //char filename [PATH_MAX];
        FILE *expand = NULL;
        char *end_string = NULL;
        char *rval = NULL;
        //buf [0] = '\0';
        //filename [0] = '\0';

        // expand ~/
        if ( ( (strlen(name) > 1) && (name[0] == '~') && (name[1] == '/') ) ||
             ( (strlen(name) == 1) && (name[0] == '~') ) )
        {
            char buf_passw[1024];
            int rc;
            struct passwd password;
            struct passwd *wd = NULL;
            const char *tmpchar = NULL;

            rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &wd);

            if ( wd == NULL )
            {
                if (rc != 0)
                    errno = rc;
                strncpy (tmpbuf, name, sizeof(tmpbuf));
                return (tmpbuf ); // return input on failure...
            }
            if (strlen(name) > 1)
            {
                tmpchar = &name[1];
                if ((strlen(wd->pw_dir) + strlen(tmpchar)) > PATH_MAX)
                {
                    strncpy (tmpbuf, name, sizeof(tmpbuf));
                    return (tmpbuf ); // return input on failure...
                }
                sprintf (tmpbuf, "%s%s", EV_NS(wd->pw_dir), EV_NS(tmpchar));
            }
            else strncpy (tmpbuf, wd->pw_dir, sizeof(tmpbuf));
            TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,
                        "expand_tilde(): tmpbuf = %s", tmpbuf);
            return ( tmpbuf );
        }
        else if (name[0] == '~')   // expand ~
        {
            char username[PATH_MAX];
            int ii = 1;
            memset(username,0,sizeof(username));
            while ((name[ii] != '/') && (ii < strlen(name)))
            {
                username[ii-1] = name[ii];
                ii++;
            }
            char buf_passw[1024];
            //int rc;
            struct passwd password;
            struct passwd *wd;

            /*rc =*/ getpwnam_r(username, &password, buf_passw, 1024, &wd);
            if (wd != NULL && wd->pw_dir != NULL)
            {
                const char *tmpchar = NULL;
                tmpchar = &name[ii];
                if ( (strlen(wd->pw_dir) + strlen (tmpchar) ) > PATH_MAX )
                {
                    strncpy (tmpbuf, name, sizeof(tmpbuf));
                    return (tmpbuf ); // return input on failure...
                }
                sprintf(tmpbuf, "%s%s", EV_NS(wd->pw_dir), EV_NS(tmpchar));
            }
            else
            {
                strncpy (tmpbuf, name, sizeof(tmpbuf));
                return (tmpbuf ); // return input on failure...
            }
            TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,
                        "expand_tilde(): tmpbuf = %s", tmpbuf);
            return ( tmpbuf );
        }
        else // no tildes are present, return same string
        {
            strncpy (tmpbuf, name, sizeof(tmpbuf));
            return ( tmpbuf );
        }
    }
    else // input was NULL, return the same thing
        return ( NULL );
    // expand $ support removed, bob has a better way...
}



char *
evm_parse_fullname(const char *str)
{
    int cnt = 0;
    char *tmp = NULL;
    char *env = NULL;
    static char fullname[PATH_MAX+1] = "";

    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,  "evm_parse_fullname (%s)", str );
    if ( str != (char *) NULL)
    {
        for(cnt = 0; cnt < PATH_MAX && (*str != '\0') ; )
        {
            switch(*str)
            {
              case '$':
                str++;
                tmp = parse_nxtword(&str);
                if ((env = getenv(tmp)) != (char *) NULL)
                {
                    strncpy(&(fullname[cnt]),env, PATH_MAX+1);
                    cnt = cnt + strlen(env);
                }
                else
                {
                    strcpy(&(fullname[cnt]),"$");
                    cnt += 1;
                    strcpy(&(fullname[cnt]),tmp);
                    cnt = cnt + strlen(tmp);
                }
                break;
              default:
                fullname[cnt++] = *(str++);
                break;
            }
        }
    }
    fullname[cnt] = '\0';
    return(&(fullname[0]));
}

// this function will open a pipe to the shell and pass the string with
// the environment variable in it for evaluation.  Trailing '*'s are
// removed and trailing '/' are added to the expression if missing.
// The expression is checked for valid characters before passing onto
// the shell for evaluation. Now automatically expands '~' if present.
// (LTXtr05170 3-13-96 VG)
char *
evm_evaluate( const char *name )
{
    char value[PATH_MAX+10] = "";
    static char evm_evaluate_buf[PATH_MAX+10] = "";

    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,  "evm_evaluate(%s)", name);
    if ( name == NULL )
    {
        evm_evaluate_buf[0] = '\0';
        return( evm_evaluate_buf );
    }
    sprintf( value, "%s", EV_NS(expand_tilde ( name )) );  // added expand_tilde 3-13-96 VG
    if ( value[strlen(value)-1] == '*')
    {
        value[strlen(value)-1] = '\0';
    }
    sprintf( evm_evaluate_buf, "%s", EV_NS(evm_parse_fullname(value)) );
    if ( strlen( evm_evaluate_buf ) < 2 )
    {
        sprintf( evm_evaluate_buf, value );  // changed from 'name' to 'value'
    }
    return( evm_evaluate_buf );
}


// this function will check to see if the filter argument has a
// '$' in it. Now it checks for '~' also (LTXtr05170 3-13-96 VG)
int
evm_need_to_evaluate(const char *name)
{
    int i = 0;
    int found=0;
    TR_DEBUG1 ( UI_SUPPORT, BIT_2, 0,  "evm_need_to_evaluate(%s)", name);

    if ( name == NULL ) return(found);

    for (i=0; i<strlen(name); i++)
    {
        if (name[i] == '$' || name[i] == '~' )
        {
            found = 1;
            break;
        }
    }
    return(found);
}