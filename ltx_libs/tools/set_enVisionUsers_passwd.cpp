//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// Author: Shery Ittoop
// set_evAccess_passwd.cxx
//
// Created: Oct 12, 1999
// 
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <crypt.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <pwd.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>


#define  MAXPATHLEN        255
#define  MAX_CRYPT         13

const char PASSWD_FILE[]     =  "enVisionUsers.passwd";
const char TMP_PASSWD_FILE[] =  "Tmp_passwd";
const char ENG_TAG_NAME[]    =  "DeviceEngr";

const char ACCESS_NAME[]     =  "evAccess";
const char DELIMITERS[]      =  "\t :";

static   FILE *fp;
static   char engr_pwd_file[MAXPATHLEN];
static   char new_pwd_file[MAXPATHLEN];
static   char passwd_file_path[MAXPATHLEN];

static int DisplayMenu()
{
  int choice;
    

    system("clear");


    printf("\n\n\n");
    printf("			L T X     C o r p o r a t i o n\n");
    printf("			- - -     - - - - - - - - - - -\n");
    printf("\n");
    printf("\n");
    printf("	1.   Change existing password\n");
    printf("\n");
    printf("	2.   Create New engineer password \n");
    printf("\n");
    printf("	3.   Exit \n");
    printf("\n");
    printf("	   Enter Your Choice    : ");
    fflush(stdin);
    scanf("%d",&choice);
    printf("\n");
    return(choice);
}

static char* get_evAccess_pwd(FILE *fp)
{
   char lpass[MAXPATHLEN+1];
   char buff[MAXPATHLEN+1];
    char* l;
    while (fgets(buff, MAXPATHLEN, fp) != NULL)
    {
        char *tok = strtok_r(buff, DELIMITERS, &l);
        if ((tok == NULL) || (tok[0] == '#'))
            continue;

        if (strcmp(tok, ENG_TAG_NAME) == 0)
        {
            if ((tok = strtok_r(NULL, DELIMITERS, &l)) == NULL)
                continue;
            else
            {
 
               fclose(fp);
               return tok;
            }
        }
    }
   fclose(fp);
   return(NULL);
}

static int put_evAccess_pwd(FILE *fp, char *newpass)
{
   char newbuff[MAXPATHLEN+1];
   char buff[MAXPATHLEN+1];
   char TmpBuff[MAXPATHLEN+1];
   char newfile[MAXPATHLEN+1];
   unsigned short found = 0;
   FILE *newFp;

     sprintf(new_pwd_file,"%s/%s",passwd_file_path,TMP_PASSWD_FILE);
     newFp = fopen(new_pwd_file,"w");
     if (newFp == NULL)
        return(-1);
     sprintf(newbuff,"%s:%s",ENG_TAG_NAME,newpass);
     if (fp == NULL)
     {
           fprintf(newFp,"%s\n",newbuff);
           fclose(newFp);
           return(0);;
     }
     char* l;
     while (fgets(buff, MAXPATHLEN, fp) != NULL)
     {
        strcpy(TmpBuff,buff);
        char *tok = strtok_r(buff, DELIMITERS, &l);
        if ((tok == NULL) || (tok[0] == '#'))
        {
           fprintf(newFp,"%s",TmpBuff);
            continue;
        }

        if (strcmp(tok, ENG_TAG_NAME) == 0)
        {
           found = 1;
           fprintf(newFp,"%s\n",newbuff);
        }
        else
           fprintf(newFp,"%s",TmpBuff);
     }
     if (found == 0)
        fprintf(newFp,"%s\n",newbuff);
     return(0);
}

// PASS_MAX defined in limits.h for UNIX, but not in the same file limits.h on LINUX
#ifdef LINUX_TARGET
#define PASS_MAX 8
#endif

int main(int argc, char *argv[])
{ char old_pw[PASS_MAX + 1];
    char new_pw[PASS_MAX + 1];
    char confirm[PASS_MAX + 1];
    char *crypt_pw;
    uid_t uid;
    int MenuItem;

    char evaccess[10];
    strcpy( evaccess, ACCESS_NAME );
    for( int ii = 0; evaccess[ii]; ++ii )
        if(( 'A' <= evaccess[ii] ) && ( evaccess[ii] <= 'Z' ))
            evaccess[ii] = evaccess[ii] - 'A' + 'a';


   char buf_passw[1024];
   int rc;
   struct passwd password;
   struct passwd *pwd;

   rc = getpwnam_r(evaccess, &password, buf_passw, 1024, &pwd);
    if( pwd == NULL )
   {
       if (rc != 0)
          errno = rc;
       
       rc = getpwnam_r(ACCESS_NAME, &password, buf_passw, 1024, &pwd);
       if (pwd == NULL)
       {
           if (rc != 0)
              errno = rc;

           exit(1);
       }
   }

    if (pwd->pw_dir)
       strcpy(passwd_file_path, pwd->pw_dir);
    else
    {
       printf("\n Could not find %s directory \n",ACCESS_NAME);
       exit(1);
    }

    uid= getuid();
    if (uid != pwd->pw_uid)  // Check whether  evAccess or not
    {
     printf(" You have to login as '%s' to change/create engr password !!!\n",
            ACCESS_NAME);
     exit(0);
    }

    MenuItem = DisplayMenu();
    while((MenuItem >3) || (MenuItem < 1))
       MenuItem = DisplayMenu();

    struct crypt_data cryptData;
    cryptData.initialized = 0; // SPR 171431. The man page says this must be initialized to 0.
    if(MenuItem == 3)
      exit(1);

    else if(MenuItem == 1)
    {
        strncpy(old_pw, getpass("	   Enter old password   : "), sizeof(old_pw)); 
        sprintf(engr_pwd_file,"%s/%s",passwd_file_path,PASSWD_FILE);
        
        if((access(engr_pwd_file,W_OK|R_OK)) <0)
        {
          char szError[1024];
          printf("%s:  %s \n",engr_pwd_file,strerror_r(errno, szError, 1024));
          exit(1);
        }

        fp = fopen(engr_pwd_file, "r");

        if(fp == NULL)
        {
            fprintf(stderr, "Can't read from file %s.\n", engr_pwd_file);
            exit (1);
        }

        crypt_pw = get_evAccess_pwd(fp);
        if (crypt_pw == NULL)
           exit(1);

        if (strncmp(crypt_pw, crypt_r(old_pw, crypt_pw, &cryptData), sizeof(crypt_pw)) != 0)
        {
            printf("\nIncorrect password. Bye!\n\n");
            exit(1);
        }
        fclose(fp);

    }
    
    printf("\n");
    strncpy(new_pw, getpass("	   Enter new password   : "), sizeof(new_pw)); 
    printf("\n");
    strncpy(confirm, getpass("	   Confirm new password :"), sizeof(confirm)); 

    if (strcmp(new_pw, confirm) != 0)
    {
        fprintf(stderr, "\nConfirmation failed. Bye!\n\n");
        exit (1);
    }
    sprintf(engr_pwd_file,"%s/%s",passwd_file_path,PASSWD_FILE);

    fp = fopen(engr_pwd_file, "r");

    if(fp == NULL)
        printf("Creating new file %s \n",engr_pwd_file);

    char salt[3];
	unsigned int s = time(0);

    for (int i = 0; i <= 1; i++)
    {
        char c;
        while (! isalnum(c = (char)(rand_r(&s) % 128))); // SPR 171431. Legal salt characters are [a-zA-Z0-9]

        salt[i] = c;
    }

    salt[2] = '\0';
    crypt_pw =  crypt_r(new_pw, salt, &cryptData);

    if ((put_evAccess_pwd(fp, crypt_pw)) < 0)
       printf("can not write new password into file \n");
    if (MenuItem == 1)
       fclose(fp);
    rename(new_pwd_file, engr_pwd_file);
    chmod(engr_pwd_file,S_IRUSR|S_IWUSR|S_IRGRP|S_IROTH);

#ifdef DEBUG
    fprintf(stderr, "password = [%s],  salt = [%s],  encryption = [%s].\n",
            new_pw, salt, crypt_pw);
#endif

    printf("\n");
    printf("\n");
    fprintf(stderr, "D o n e.......\n");
    printf("\n");
    
    exit (0);
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//

