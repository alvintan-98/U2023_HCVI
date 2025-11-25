#include <SaUi_Utility.hxx>
#define CHAR_BUFF 1024

static char path_buf [CHAR_BUFF];
char *tr_find_file ( const char *path,  const char *filename ) // simulated tr_find_file
{
   char *buf_ptr = NULL, *return_ptr = NULL;

   if ((path == NULL) || (filename == NULL)) return NULL;
   if (strlen (path) > sizeof (path_buf))
   {
      fprintf (stderr, "ERROR: %s %d: 1st parameter string is too long in my_find_file(%s,%s)\n",
            __FILE__, __LINE__, path, filename);
      return NULL;
   }
   strcpy (path_buf, path);
   buf_ptr = path_buf;
   char* l;
   while ((return_ptr = strtok_r (buf_ptr, ":", &l)) != NULL)
   {
      static char path_buf1[CHAR_BUFF];
      int stat_result;
      struct stat stat_buf;
      buf_ptr = NULL;
      sprintf (path_buf1, "%s/%s", return_ptr, filename);
      stat_result = stat (path_buf1, &stat_buf);
      if (stat_result == 0)
         return path_buf1;
   }
    return NULL;
}



int tr_error_handler(Severity severity, statement_id module, err_type error_type,
                     const char *, int uxerrno, const char *sccs, int lineno,
                     ...)
{
	fprintf(stderr, "Severity (%d), statement_id (%d), err_type(%d), \n", 
			(int)severity, (int) module, (int)error_type);
	fprintf(stderr, "\tuxerrno(%d), sccs(%s)\n", uxerrno, sccs);   
	fprintf(stderr, "\tlineno(%d)\n", lineno);
	return 1; // Yes or Continue
}



int  non_fatal_X11_errors (Display *dP, XErrorEvent *x_error )
{ 
    char msg[132];
    XGetErrorText ( dP, x_error->error_code, msg, 132 );
    fprintf( stderr, "Warning - X11 error on display %X, %s, error code %d\n",
         dP, msg, x_error->error_code );
    return 0;
}

int fatal_X11_errors ( Display *dP )
{
   fprintf( stderr, "Fatal X11 error on display %X\n", dP );
   return 0;
}

void ev_setup_X11_error_handlers()       
{
   XSetErrorHandler ( non_fatal_X11_errors );
   XSetIOErrorHandler ( fatal_X11_errors );
}

void ev_reset_X11_error_handlers()       
{
   XSetErrorHandler ( NULL );
   XSetIOErrorHandler ( NULL );
}

void evSetupX11ErrorHandlers(void * non_fatal_func, void* fatal_func)       
{
    if (non_fatal_func == NULL) {
        XSetErrorHandler ( non_fatal_X11_errors );
    }
    else {
        XSetErrorHandler ( (NON_FATAL_X_FUNC_PTR)non_fatal_func );
    }
    if (fatal_func == NULL) {
        XSetIOErrorHandler ( fatal_X11_errors );
    }
    else {
        XSetIOErrorHandler ( (FATAL_FUNC_X_PTR)fatal_func );
    }
}
