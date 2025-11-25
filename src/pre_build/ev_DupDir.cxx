/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: ev_DupDir.cxx - Duplicate a directory. Intended to quickly
		make a copy of a directory ON THE SAME DISK as the original
		by creating hard-links to each file. Hard-links are relatively
		fast (the files are not copied). Intended to allow a "snapshot"
		of MasterSource to be taken at the beginning of a build (so that
		subsequent changes in MasterSource do not affect the build.
		By using hard-links - this duplication is relatively quick,
		minimizing the time when we are vulnerable to changes in
		MasterSource. (Presumably this duplicated directory would then
		by copied to whatever disk the build is to be performed on.)

	Created: Don Organ - August 14, 1993

	Bugs - there probably should be some protection against a recursive
		run-away if the destination directory is contained in the
		source directory.

 ***************************************************************************/

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/param.h>
#include <errno.h>
#include <tr_typedefs.h>

int file_count = 0;		       /* How many hard-links have been created. */
int dir_count = 0;		       /* How many directories have been encountered. */
int symbolic_link_count = 0;	       /* How many soft-links have been created. */
int ignored_entries = 0;	       /* How many directory entries have been skipped because of
				          their suffix. */
char *program_name = NULL;
char error_buf[200];		/* Allocate it once here just as a convience (I'm lazy) */


/*-------------------------------------------
	copy_dir()
  -------------------------------------------*/
void
copy_dir (const char *source, const char *destination)
{
    /*---------------------------------------------------------*/
    /* Create the new destination directory.                   */
    /*---------------------------------------------------------*/
    int mkdir_result = mkdir (destination, 0777);
    if (mkdir_result != 0) {
	snprintf (error_buf, sizeof(error_buf), "%s: mkdir(%s) failed!\n", EV_NS(program_name), EV_NS(destination));
	perror (error_buf);
	return;
    }
    dir_count++;

    /*---------------------------------------------------------*/
    /* Open the source directory and loop through all entries. */
    /*---------------------------------------------------------*/
    DIR *dir_pointer = opendir (source);
    if (dir_pointer == NULL) {
	snprintf (error_buf, sizeof(error_buf), "%s: opendir(%s) failed!\n", EV_NS(program_name), EV_NS(source));
	perror (error_buf);
	return;
    }
    struct dirent *dir_entry = NULL;
    errno = 0;
    while (true) {	/* Get next directory entry. */
        dir_entry = readdir(dir_pointer);
        if (!dir_entry)
           break;

        if (errno == EINTR) {
	  // readdir was interrupped, retry the readdir
	    errno = 0;
            continue;
        }
        else if (errno != 0)
            break;
	const char *entry_name = dir_entry -> d_name;	/* a short-cut name */
	if ((strcmp (entry_name, ".") == 0) ||
	    (strcmp (entry_name, "..") == 0))
	    continue;
	char *last_period = (char *)strrchr (entry_name, '.');	/* find last '.' - want to compare the
							   suffix with a list of those we want to
							   skip. */
	if (last_period) {
	    if ((strcmp (last_period, ".tr_bak") == 0) ||
		(strcmp (last_period, ".BAK") == 0) ||
		(strcmp (last_period, ".orig") == 0) ||
		(strcmp (last_period, ".ms") == 0) ||
		(strcmp (last_period, ".tr") == 0) ||
		(strcmp (last_period, ".bak") == 0)) {
		ignored_entries++;
		continue;
	    }
	}			       /* if last_period */

	/* Stat the entry to find out more about it (is it a file or a directory or a soft-link?) */
	struct stat stat_struct;
	char source_entry[MAXPATHLEN+1], dest_pathname[MAXPATHLEN+1];
	sprintf (source_entry, "%s/%s", EV_NS(source), EV_NS(entry_name));
	sprintf (dest_pathname, "%s/%s", EV_NS(destination), EV_NS(entry_name));
	lstat (source_entry, &stat_struct);

	if (S_ISDIR (stat_struct.st_mode)) {	/* Is a directory */
	    copy_dir (source_entry, dest_pathname);	/* recursively call this routine on this
							   sub-directory */
	}
	else if (S_ISLNK (stat_struct.st_mode)) {	/* is a symbolic link - read the contents
							   of the link and create a link (in the
							   destination) with the same contents */
	    char original_link[2000];
	    int result = readlink (source_entry, original_link, sizeof (original_link));
	    if (result == -1) {
		snprintf (error_buf, sizeof(error_buf), "%s: readlink(%s,%s,%zu) failed!\n", EV_NS(program_name), EV_NS(source_entry), original_link, sizeof (original_link));
		perror (error_buf);
		continue;
	    }
	    original_link[result] = '\0';	/* Joe-Unix-Genius who wrote readlink wasn't smart
						   enough to NULL-terminate. */

	    int link_result = symlink (original_link, dest_pathname);	/* create the new link */
	    if (link_result != 0) {
		snprintf (error_buf, sizeof(error_buf), "%s: symlink(%s,%s) failed!\n", EV_NS(program_name), EV_NS(original_link), EV_NS(dest_pathname));
		perror (error_buf);
	    }
	    symbolic_link_count++;

	}
	else if (S_ISREG (stat_struct.st_mode)) {	/* is a "regular" file - create a hardlink */
	    int link_result = link (source_entry, dest_pathname);
	    if (link_result != 0) {
		snprintf (error_buf, sizeof(error_buf), "%s: link(%s,%s) failed!\n", EV_NS(program_name), EV_NS(source_entry), EV_NS(dest_pathname));
		perror (error_buf);
	    }
	    file_count++;
	}
	else
	    fprintf (stderr, "%s: Directory entry %s is neither a file nor a directory! Ignored.\n", 
		     EV_NS(program_name), EV_NS(source_entry));


    };				       /* while */

    closedir (dir_pointer);
}


/*-------------------------------------------
	usage()
  -------------------------------------------*/
void
usage (const char *program_name)
{
    printf ("Usage: %s source_directory destination_directory\n", EV_NS(program_name));
    printf ("\tdestination_directory will be created. Both source and\n");
    printf ("\tdestination must be on the same disk (hardlinks are\n");
    printf ("\tcreated in the destination directory to each file\n");
    printf ("\tin the source directory).\n");
    exit (0);

}				       /* usage() */

/*-------------------------------------------
	main()
  -------------------------------------------*/

int main (int argc, char *argv[])
{
    program_name = argv[0];
    if (argc != 3)
	usage (program_name);
    copy_dir (argv[1], argv[2]);
    printf ("%s: hard-linked %d files, and soft-linked %d files in %d directories (ignored %d files)\n", 
	    EV_NS(program_name), file_count, symbolic_link_count, dir_count, ignored_entries);
   return 0;
}

#if 0
const char *
EV_NS(const char *str)
{
   return str ? str : "(null)";
}
 
char *
EV_NS(char *str)
{
   return str ? str : (char *)"(null)";
}

#endif
