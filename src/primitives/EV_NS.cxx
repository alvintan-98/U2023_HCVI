#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
 // In solaris you must check for a null string and if so return a
 // "(null)". SunOS does this automatically while on solaris the
 // program SEGV's. This maintains same functionality for both
 // operating systems.

// #defined this in ev_ns.hxx  -Brune

#define MAXPATH 2048

#if defined(TMS)
#include <statement_id.h>
const char* statement_id_to_name( statement_id )
{  // This is only for phase TMS_SIM which uses libltx_com.so, every where else
   // it's defined in enum_names.cxx 
   return "";
};
#endif

static const char* extracting_tools( const char* the_toolbuffer,
                                     const char* the_toolname )
{
   char tool_buf[ MAXPATH ] = "";
   memset( tool_buf, 0, sizeof( tool_buf ));
   strcpy( tool_buf, the_toolbuffer );

   char* buf_ptr = tool_buf;
   char* ret_ptr = NULL;
   char* l;
   while(( ret_ptr = strtok_r( buf_ptr, ":", &l )) != NULL )
   {
      buf_ptr = NULL;
      if( strcmp( ret_ptr, the_toolname ) == 0 ) return the_toolname;
   } // while

   return NULL;
} // extracting_tools */

struct instructmentTool
{
      instructmentTool( const char* the_env = NULL, const char* the_ext = NULL )
         : my_env( the_env ),
           my_ext( the_ext )
      {}

      bool empty( void ) const { return bool( my_env == NULL ); }
      const char* my_env;
      const char* my_ext;
};

const char* get_pure_tool( const char* the_toolname )
{
   if(( the_toolname == NULL ) || ( the_toolname[0] == 0 )) return the_toolname;
   static char toolname[ MAXPATH ] = "";
   memset( toolname, 0, sizeof( toolname ));

   const instructmentTool envArray[] = { instructmentTool( "PURIFY_TOOLS", "purify" ),
                                         instructmentTool( "PURECOV_TOOLS", "purecov" ),
                                         instructmentTool( "QUANTIFY_TOOLS", "quantify" ),
                                         instructmentTool( "VALGRIND_TOOLS", "valgrind" ),
                                         NULL };
   for( int ii = 0; !envArray[ii].empty(); ii++ )
   {
      const char* env = getenv( envArray[ii].my_env );
      if( env )
      {
         if(( ii == 0 ) &&
            ( strcmp( env, "AllTools" ) == 0 ) &&
            ( strcmp( the_toolname, "led" ) != 0 ))
         {
            sprintf( toolname, "%s.%s", the_toolname, envArray[ii].my_ext );
            return toolname;
         }

         const char* tool = extracting_tools( env, the_toolname );
         if( tool && tool[0] )
         {
            sprintf( toolname, "%s.%s", the_toolname, envArray[ii].my_ext );
            return toolname;
         }
      }
   }

   return the_toolname; // No environment for any of this
} // get_pure_tool */


#ifdef __INSURE__
#define INSURE_RUNTIME_FILE "$CUSTOMER_DIR/../../parasoft/.psrc.runtime"
static char nxtword[MAXPATH+1];

static char *
ev_basename(char *name)
{

   static char *p;

   for (p = name;; ++p) {
      if (!*p) {
         if (p > name)
            return("/");
         else
            return("");
      }
      if (*p != '/')
         break;
   }

   /* remove trailing slashes */
   for (; *p; ++p)
      continue;
   while (*--p == '/')
      continue;
   *++p = '\0';

   /* remove prefix of string up to last slash */
   while (--p >= name)
      if (*p == '/')
         break;
   ++p;

   return p;

}

static char *parse_nxtword(char **str)
{
        int cnt = 0;
        if (str != (char **) NULL) {
                if (*str != (char *) NULL) {
                        for(cnt = 0; cnt < MAXPATH && (**str != '\0' && **
str != '/'); cnt++) {
                                nxtword[cnt] = *((*str)++);
                        }
                }
        }
        nxtword[cnt] = '\0';
        return(&(nxtword[0]));
}

static char *expand_filename ( char *str )
{
    int cnt = 0;
    char *tmp = NULL;
    char *env = NULL;
    static char fullname[MAXPATH+1] = "";
    extern char *parse_nxtword(char **);

    if ( str != (char *) NULL)
    {
        for(cnt = 0; cnt < MAXPATH && (*str != '\0') ; )
        {
            switch(*str)
            {
              case '$':
                str++;
                tmp = parse_nxtword(&str);
                if ((env = getenv(tmp)) != (char *) NULL)
                {
                    strcpy(&(fullname[cnt]),env);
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

static void
set_insure_options( int use_insure )
{

   FILE *fp = NULL;
   char buf[1024] = "";
   char option[1024] = "";
   char value[1024] = "";

   if ( use_insure ) {
      _Insure_set_option("runtime", "on");
   }
   else {
      _Insure_set_option("runtime", "off");
   }

   if ((fp = fopen(expand_filename(INSURE_RUNTIME_FILE), "r")) == NULL) {
      fprintf(stderr,"Can't open '%s'\n", expand_filename(INSURE_RUNTIME_FILE));
      return;
   }
   else {
      while (fgets( buf, sizeof(buf), fp) != NULL) {
	 buf[strlen(buf) - 1] = '\0';
	 if ( sscanf(buf, "Insure++.%s %[^$]", option, value) == 2 ) {
            _Insure_set_option(option, value);
	 }
	 else if ( sscanf(buf, "insure++.%s %[^$]", option, value) == 2 ) {
            _Insure_set_option(option, value);
	 }
      }
   }

   if ( fp != NULL ) {
      fclose(fp);
   }
}

void setup_insure_tool( char* the_toolname )
{
   int use_insure = 0;

   char *new_toolname = new char [ strlen( the_toolname ) + 1 ];
   memset( new_toolname , 0, sizeof(new_toolname) );
   strcpy( new_toolname , ev_basename( the_toolname ) );

   if(( new_toolname == NULL ) || ( new_toolname[0] == 0 )) return;

   const char* env = getenv( "INSURE_TOOLS" );
   if( env )
   {
      const char* tool = extracting_tools( env, new_toolname );
      if( tool && tool[0] )
      {
         use_insure = 1;
      }
   }

   if ( new_toolname ) delete [] new_toolname;

   set_insure_options( use_insure );
} // get_insure_tool */
#endif /* __INSURE__ */
