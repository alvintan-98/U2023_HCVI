#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <sys/utsname.h>

/*
 * Return the arch name in the form <machine_id>_<sysname>_<kernel>
 * Omit if the kernel is 2.4
 */

char * evx_arch_name()
{

   static char evx_arch_name[1024];
   struct utsname name;

   uname( &name );

   // Solaris
   if (strcmp(name.sysname,"SunOS") == 0) {
      sprintf(evx_arch_name, "sun4_solaris");
   }

   // Linux
   if (strcmp(name.sysname,"Linux") == 0) {

      if (strncmp(name.release, "2.4", 3) == 0) {
         sprintf(evx_arch_name, "%s_%s", name.machine, name.sysname);
      }
      else {
         sprintf(evx_arch_name, "%s_%s_%s", name.machine, name.sysname, name.release);
      }

      for (int ii=0; ii<strlen(evx_arch_name); ii++) {
         evx_arch_name[ii] = tolower( evx_arch_name[ii] );
         if (evx_arch_name[ii] == '-') {
            evx_arch_name[ii] = '\0';
	    break;
         }
      }

   }

   return( evx_arch_name );

}

int
show_legacy_builds()
{

   int legacy_builds = 0;
   struct utsname name;

   uname( &name );

   // Solaris
   if (strcmp(name.sysname,"SunOS") == 0) {
      legacy_builds = 1;
   }

   // Linux
   if (strcmp(name.sysname,"Linux") == 0) {
      if (strncmp(name.release, "2.4", 3) == 0) {
         legacy_builds = 1;
      }
   }

   return( legacy_builds );

}

#ifdef NEVER
int
main()
{

   printf("%s\n", envision_arch_name());
   return 0;

}
#endif /* NEVER */

