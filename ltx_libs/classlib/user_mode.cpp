#include <sys/param.h>
#include <sys/types.h>
#include <crypt.h>
#include <grp.h>
#include <pwd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

#include <user_mode.hxx>

#define PASSWD_LEN           14
const char ACCESS_NAME[]   = "evAccess";
const char USER_FILE[]     = "enVisionUsers.def";
const char DELIMITERS[]    = "\t ,(\n\\";
const char PASSWD_DELIM[]  = "\t :\n";
const char DEFAULT_NAME[]  = "evDefault";
const char GROUP_NAME[]    = "evGroup";
const char USER_NAME[]     = "evUser";
const char ENGR_PWD_FILE[] = "enVisionUsers.passwd";  // engineer password file
const char ENG_TAG_NAME[]  = "DeviceEngr";     // tag in evAccess_passwd file

char Passwd_Err_Str[] = "Invalid Password";

struct ev_user_token_t {
    const char *token;
    evu_UserMode value;
};

struct ev_user_token_t Modes[] = {
    { "All",            evu_NormalMode },
    { "Operator",       evu_Operator },
    { "DeviceEngr",     evu_DeviceEngr },
    { "TestEngr",       evu_TestEngr },
    { "Maintenance",    evu_Maintenance },
    { "LTXFieldEngr",   evu_FieldEngr },
    { "LTXAppsEngr",    evu_AppsEngr },
    { "enVisionDev",    evu_EnvisionDeveloper },
};

evu_UserMode evu_GetUserMode()
{
    evu_UserMode def_priv = evu_TestEngr;
    evu_UserMode user_priv = evu_TestEngr;
    evu_UserMode group_priv = evu_TestEngr;
    char buff[MAXPATHLEN+1];
    int user_priv_flag = -1;
    int group_priv_flag = -1;
    
    char evaccess[10];
    strcpy( evaccess, ACCESS_NAME );
	 for( int ii = 0; evaccess[ii]; ++ii )
    {
        if(( 'A' <= evaccess[ii] ) && ( evaccess[ii] <= 'Z' ))
        {
            evaccess[ii] = (char) (evaccess[ii] - 'A' + 'a');
        }
    }

    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *pwd;

    rc = getpwnam_r(evaccess, &password, buf_passw, 1024, &pwd);
    if (pwd == NULL)
    {
         if (rc != 0)
         {
             errno = rc;
         }
       
         rc = getpwnam_r(ACCESS_NAME, &password, buf_passw, 1024, &pwd);
         if (pwd == NULL)
         {
             if (rc != 0)
             {
                 errno = rc;
             }
             return def_priv;
         }
    }

    sprintf(buff,"%s/%s",pwd->pw_dir,USER_FILE);
    FILE *r_file = fopen(buff, "r");
    if (r_file == NULL)
       return def_priv;

    rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &pwd);

    if (pwd == NULL)
    {
        if (rc != 0)
        {
            errno = rc;
        }
        return def_priv;
    }

    struct group group;
    struct group* grpptr=&group;
    struct group* tempGrpPtr;
    char grpbuffer[200];
    int  grplinelen = sizeof(grpbuffer);
    
    if (0 != getgrgid_r(getgid(), grpptr, grpbuffer, grplinelen, &tempGrpPtr))
    {
      // getgrgid_r() error
      return def_priv;
    }
    char* l;
    while (fgets(buff, MAXPATHLEN, r_file) != NULL)
    {
        char *tok = strtok_r(buff, DELIMITERS, &l);
        if ((tok == NULL) || (tok[0] == '#'))
            continue;

        if (strcmp(tok, DEFAULT_NAME) == 0)
        {
            if ((tok = strtok_r(NULL, DELIMITERS, &l)) == NULL)
                continue;

            for (int ii = 0; ii < (signed)(sizeof(Modes) / sizeof(Modes[0]));ii++)
            {
                if (strcmp(tok, Modes[ii].token) == 0)
                {
                    def_priv = Modes[ii].value;
                    break;
                }
            }
        }
        else if (strcmp(tok, GROUP_NAME) == 0)
        {
            if (((tok = strtok_r(NULL, DELIMITERS, &l)) == NULL)
                || (grpptr == NULL)
                || (strcmp(tok, grpptr->gr_name) != 0))
                continue;

            if ((tok = strtok_r(NULL, DELIMITERS, &l)) == NULL)
                continue;

            for (int ii = 0; ii < (signed)(sizeof(Modes) / sizeof(Modes[0])); ii++)
            {
                if (strcmp(tok, Modes[ii].token) == 0)
                {
                    group_priv = Modes[ii].value;
		    group_priv_flag = 1;
                    break;
                }
            }
        }
        else if (strcmp(tok, USER_NAME) == 0)
        {
            if (((tok = strtok_r(NULL, DELIMITERS, &l)) == NULL) ||
                (pwd == NULL) ||
                (strcmp(tok, pwd->pw_name) != 0))
                continue;

            if ((tok = strtok_r(NULL, DELIMITERS, &l)) == NULL)
                continue;

            for (int ii = 0; ii < (signed)(sizeof(Modes) / sizeof(Modes[0])); ii++)
            {
                if (strcmp(tok, Modes[ii].token) == 0)
                {
                    user_priv = Modes[ii].value;
		    user_priv_flag = 1;
                    break;
                }
            }
        }
    }
    fclose(r_file);
    //This should help us not overriding the privilages
    if (user_priv_flag == 1)
	def_priv = user_priv;
    else if (group_priv_flag == 1)
	def_priv = group_priv;
    
    return def_priv;
}

static char* get_enVisionUsers_passwd()
{
   //char lpass[PASSWD_LEN+1];
   char buff[MAXPATHLEN+1];
   char evAccesspath[MAXPATHLEN+1];

   char evaccess[10];
   strcpy( evaccess, ACCESS_NAME );
   for( int ii = 0; evaccess[ii]; ++ii )
   {
       if(( 'A' <= evaccess[ii] ) && ( evaccess[ii] <= 'Z' ))
       {
           evaccess[ii] = evaccess[ii] - 'A' + 'a';
       }
   }

   size_t len = sysconf(_SC_GETPW_R_SIZE_MAX);
   if (len == -1)
      len = 16384;

   char* buf_passw = (char*)malloc(len);
   if (buf_passw == NULL)
   {
       perror("get_enVisionUsers_passwd : malloc");
       return (NULL);
   }
   int rc;
   struct passwd password;
   struct passwd *pwd;

   rc = getpwnam_r(evaccess, &password, buf_passw, 1024, &pwd);
   if (pwd == NULL)
   {
       if (rc != 0)
       {
          errno = rc;
       }
       
       rc = getpwnam_r(ACCESS_NAME, &password, buf_passw, 1024, &pwd);
       if (pwd == NULL)
       {
           if (rc != 0)
           {
              char szError[1024];
              errno = rc;
              sprintf(Passwd_Err_Str,"%s : %s",ACCESS_NAME,strerror_r(errno, szError, 1024));
           }
           return (NULL);
       }
    }

    strcpy(evAccesspath,pwd->pw_dir);
    sprintf(buff,"%s/%s",evAccesspath,ENGR_PWD_FILE);

    FILE *r_file = fopen(buff, "r");
    if (!r_file)
    {
       char szError[1024];
       sprintf(Passwd_Err_Str,"%s : %s",buff,strerror_r(errno, szError, 1024));
       return ((char*)r_file);
    }
    char* l;
    while (fgets(buff, MAXPATHLEN, r_file) != NULL)
    {
        char *tok = strtok_r(buff, PASSWD_DELIM, &l);
        if ((tok == NULL) || (tok[0] == '#'))
            continue;

        if (strcmp(tok, ENG_TAG_NAME) == 0)
        {
            if ((tok = strtok_r(NULL, PASSWD_DELIM, &l)) == NULL)
                continue;
            else
            {
               fclose(r_file);
               return tok;
            }
        }
    }
   fclose(r_file);
   char szError[1024];
   strcpy(Passwd_Err_Str,strerror_r(errno, szError, 1024));
   return (NULL);
}

static int  validate_engr_pwd(char *password, crypt_data& cryptData)
{
   char  crypt_passwd[PASSWD_LEN];
   char *localpass;
   int fail = -1;
   int result;
   
        // get Encrypted password of engr
   localpass = get_enVisionUsers_passwd();
   if (! localpass)
   {
      return(fail);
   }
   if (crypt_r(password, localpass, &cryptData) == NULL) // SPR 171431. Don't crash if encryption fails
       return(fail);
   strncpy(crypt_passwd,crypt_r(password, localpass, &cryptData), PASSWD_LEN); // Never exceed buffer length

   if ((result = strcmp(crypt_passwd, localpass )) == 0)
      return(result);
   else
      return(fail);
}

int evAccessValidate(char* password)
{
  crypt_data cryptData;
  cryptData.initialized = 0;
  return(validate_engr_pwd(password, cryptData));
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

