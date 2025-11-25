/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: ev_copy - perform efficient copies of files - use hardlinks
			where possible. Overwrite existing files if requested.

	Created: Don Organ - August 29, 1990

	Purpose: The Unix cp and ln commands are awkard to use within our
		build. This provides the capability we want:
		- use hardlinks where possible (saves disk space and is
			much faster)
		- copy files otherwise (allows to do builds to other devices).
		- support the staging area (if the file to be copied can be
			found in this directory, use it as a default - i.e.
			files in the staging area prempt the files in the
			source area).

 ***************************************************************************/


#define DEBUG_PRINT1(arg1,arg2) printf(arg1,arg2)
#define DEBUG_PRINT2(arg1,arg2,arg3) printf(arg1,arg2,arg3)

/*
 * Take this out for now #ifndef _POSIX_SOURCE #define _POSIX_SOURCE #endif
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/param.h>
#include <unistd.h>
#include <dirent.h>
#include <errno.h>
#include <tr_typedefs.h>
#include <signal.h>

int verbose_flag = 0;
int MakeCopy = 0;
char *TaskDir = NULL;
char *Name = NULL;
int error_return_status = 1;	       /* what to pass in exit() on a failure */
const char *program_name = NULL;

/* Global Variables - used only for the Metrics on directory copy! */
int file_count = 0;		       /* How many hard-links have been created. */
int dir_count = 0;		       /* How many directories have been encountered. */
int symbolic_link_count = 0;	       /* How many soft-links have been created. */
int ignored_entries = 0;	       /* How many directory entries have been skipped because of
				          their suffix. */


int HardLinkCount = 0;
int SoftLinkCount = 0;
int MkdirCount = 0;
int CopyCount = 0;
int OverwriteCount = 0;
/*-------------------------------------------
	metrics_dump()
  -------------------------------------------*/
void
metrics_dump ()
{

#ifdef OLD_WAY
    printf ("%s: hard-linked %d file%s, and soft-linked %d file%s in %d director%s (ignored %d file%s)\n", 
	    EV_NS(program_name), file_count, EV_NS(file_count == 1 ? "" : "s"),
	    symbolic_link_count, EV_NS(symbolic_link_count == 1 ? "" : "s"),
	    dir_count, EV_NS(dir_count == 1 ? "y" : "ies"),
	    ignored_entries, EV_NS(ignored_entries == 1 ? "" : "s"));
#else
    printf ("%s:\n\thardlinked %d file%s\n\tsoftlinked %d file%s\n\tcopied %d file%s\n\toverwrote %d file%s\n\tcreated %d director%s\n\tin %d director%s (ignored %d file%s)\n", 
	    EV_NS(program_name), HardLinkCount, EV_NS(HardLinkCount == 1 ? "" : "s"),
	    SoftLinkCount, EV_NS(SoftLinkCount == 1 ? "" : "s"),
	    CopyCount, EV_NS(CopyCount == 1 ? "" : "s"),
	    OverwriteCount, EV_NS(OverwriteCount == 1 ? "" : "s"),
	    MkdirCount, EV_NS(MkdirCount == 1 ? "y" : "ies"),
	    dir_count, EV_NS(dir_count == 1 ? "y" : "ies"),
	    ignored_entries, EV_NS(ignored_entries == 1 ? "" : "s"));
#endif


}

/*-------------------------------------------
	usage()
  -------------------------------------------*/
/* Tell the user how to use this program - then bail */
void
usage (char *prog_name)
{
    fprintf (stderr, "Usage:\t%s {Options} filename1 filename2\n", EV_NS(prog_name));
    fprintf (stderr, "\t%s {Options} filename ... directory\n", EV_NS(prog_name));
    fprintf (stderr, "\t%s -r {Options} directory ... directory\n", EV_NS(prog_name));
    fprintf (stderr, "Options:\n");
    fprintf (stderr, "\t-c\tCopy - create a copy like cp instead of a link\n");
    fprintf (stderr, "\t-nName\tName - tell that 'Name' is the absolute name of the file to copy. (-nMultisite/OSpins.cxx)\n");
    fprintf (stderr, "\t-f\tForce - overwrite an existing file (as in rm then cp)\n");
    fprintf (stderr, "\t-F\tForce - rewrite the existing file (affects all hardlinks)\n");
    fprintf (stderr, "\t-s\tSymbolic - create a symbolic link\n");
    fprintf (stderr, "\t-p\tPreserve - preserve modification time and permission modes\n");
    fprintf (stderr, "\t-P\tPartial - create directories if they don't fully exists (as in -p in mkdir)\n");
    fprintf (stderr, "\t-v\tVerbose - say what is happening\n");
    fprintf (stderr, "\t-a\tAlternate source - use file of same name in directory (if available)\n\t\tas source. Can't be used with -r.\n");
    fprintf (stderr, "\t-d\tFile Prefix - a list of : separated paths that is prepended to filename1.\n\t\tCan't be used with -r.\n");
    fprintf (stderr, "\t-t\tTask dir - allows for alternative master source directories.\n\t\tCan't be used with -r.\n");
    fprintf (stderr, "\t-o\tOverride errors - return success status whether or not %s was successful.\n", EV_NS(prog_name));
    fprintf (stderr, "\t\tUseful for accessing optional files from within shell scripts.\n");
    fprintf (stderr, "\t-r\tRecursive - copy a directory. Can't be used with -a, -d or -t.\n");
    fprintf (stderr, "\t-x\tExclude 'non-useful' suffixes - useful only with '-r'. Ignores entries\n\t\twith theses suffixes: .tr_bak .BAK .orig .ms .tr .bak\n");
    fprintf (stderr, "\t-m\tMetrics - useful only with '-r'. Report on number of files and directories, etc. copied.\n");
    fprintf (stderr, "Notes:\n");
    fprintf (stderr, "\t1\tthe cp command's internactive flag is not supported.\n");
    fprintf (stderr, "%s\n", EV_NS(__FILE__));
    exit (1);
};				       /* usage() */



/*-------------------------------------------
	ev_basename()
  -------------------------------------------*/
/* return the filename component of a pathname (skip all the directory stuff) */
/* If -nName was given, just return Name as the filename component */
const char *
ev_basename (const char *path)
{
    if (Name != NULL) {
	return Name;
    } else {
    	for (int ii = strlen (path) - 1; ii >= 0; ii--) {
		if (path[ii] == '/')
			return path + ii + 1;
	}
    }
    return path;
};				       /* ev_basename */


/*-------------------------------------------
	Exits()
  -------------------------------------------*/
int
Exists (const char *file)
{
    static struct stat buf;
    int result = stat (file, &buf);

    if (verbose_flag) {
	printf ("stat(%s) %s successful.\n", EV_NS(file), EV_NS(result == 0 ? "is" : "is not"));
    }
    return (!result);
}


/*-------------------------------------------
	process_copy()
  -------------------------------------------*/
void
process_copy (const char *from_path, const char *to, int force, int symbolic, int preserve, int partial)
{
    struct stat to_buf;
    struct stat from_buf;
    stat (from_path, &from_buf);
    int overwrite_flag = 0;	       /* 1 means rewrite the same file */

    if (verbose_flag)
	printf ("from_path=%s\n", EV_NS(from_path));

    /* See if the to file exists. If it does - should we overwrite it (yes if -f, no otherwise).
       Need to see if the destination is on the same physcial device as the from file. If it is,
       then we can use hardlinks, otherwise just do a copy. */
    if (Exists (to)) {
	/* Here the file already exists. This is an error unless the force flag is set. */

	stat (to, &to_buf);	       /* See if the to file is actually the same file! (This is
				          common in patching our builds. */
	if (to_buf.st_dev == from_buf.st_dev)	/* Then on same device */
	    if (to_buf.st_ino == from_buf.st_ino) {	/* Same inode - means these are 2 links to
							   the same file! (Consider the file
							   already copied - no need to do anymore
							   here. */
		if (verbose_flag)
		    printf ("%s and %s are already linked!\n", EV_NS(from_path), EV_NS(to));
		return;
	    }

	switch (force) {
	case 0:
	    fprintf (stderr, "Can't copy %s to %s - already exists! (use -f or -F to overwrite)\n", EV_NS(from_path), EV_NS(to));
	    exit (error_return_status);
	case 1:
	    DEBUG_PRINT1("ev_copy: unlinking %s\n",to);
	    unlink (to);
	    break;
	case 2:
	    overwrite_flag = 1;
	    break;
	default:
	    fprintf (stderr, "Unusable value for force (%d) [%s,%d]\n",  force, EV_NS(__FILE__), __LINE__);
	    exit (error_return_status);
	}			       /* switch */
    }
    else {			       /* the file does not yet exist - try the directory it will
				          be in */
	char to_dir[500];

	strcpy (to_dir, to);
	int ii=0;
	for (ii = strlen (to) - 2; ii > 0; ii--)
	    if (to_dir[ii] == '/') {
		to_dir[ii + 1] = '\0';
		break;
	    }
	if (ii == 0)		       /* No slashes in the path! - must be copying to the working
				          directory */
	    sprintf (to_dir, ".");
	if (!Exists (to_dir)) {
	    if (partial) {
		char buffer[200];
		DEBUG_PRINT1("ev_copy: making directory %s\n",EV_NS(to_dir));
		snprintf (buffer, sizeof(buffer), "mkdir -p %s", EV_NS(to_dir));

		system( buffer ); // run command


		if (!Exists (to_dir)) {
		    fprintf (stderr, "Couldn't create directory %s!\n", EV_NS(to_dir));
		    exit (error_return_status);
		}
	    }
	    else {
		fprintf (stderr, "Can't copy to %s!\n", EV_NS(to_dir));
		exit (error_return_status);
	    }
	}			       /* if to_result == 0 */
	stat (to_dir, &to_buf);
    }				       /* if Exists(to) else */

    /* When here, both the stats are valid */


    int on_same_device = (to_buf.st_dev == from_buf.st_dev);
    int dest_in_vob = !strncmp("/vobs/", EV_NS(to), 6);
    if (dest_in_vob)
    {
        // Don't make hard-links in the vob; clearcase loses the config record
        on_same_device = 0;
    }

    if (verbose_flag)
    {
        if (dest_in_vob) {
            printf ("Destination is in a VOB: %s.\n", 
                EV_NS(to));
        } else {
            printf ("Source %s and destination %s are %son the same device.\n", 
                EV_NS(from_path), EV_NS(to), EV_NS(on_same_device ? "" : "not "));
        }
    }

    if (!MakeCopy && on_same_device && (!symbolic) && (!overwrite_flag))
    {
	DEBUG_PRINT2("ev_copy: creating hard link from %s to %s\n",from_path,to);
	int link_result = link (from_path, to);
	HardLinkCount++;
        
	if (verbose_flag)
	    printf ("Linking from %s to %s: %s\n", EV_NS(from_path), EV_NS(to), EV_NS(link_result == 0 ? "successful" : "failed"));

	if (link_result != 0)
        {
	    fprintf (stderr, "link(%s,%s) failed!\n", EV_NS(from_path), EV_NS(to));
            error_return_status = -1; 
	}			       /* if link_result */
    }				       /* if on_same_device */
    else
    {			       /* if on different device - or if symbolic */
	char command_line[500];
	if (symbolic)
        {
	    DEBUG_PRINT2("ev_copy: creating soft link from %s to %s\n",to,from_path);
	    int symlink_result = symlink (from_path, to);
	    SoftLinkCount++;
	    if (verbose_flag)
		printf ("Symbolic Linking from %s to %s: %s\n", 
			EV_NS(from_path), EV_NS(to), EV_NS(symlink_result == 0 ? "successful" : "failed"));
	    if (symlink_result != 0)
            {
		fprintf (stderr, "Error in calling symlink(%s,%s):\n", EV_NS(from_path), EV_NS(to));
		perror ("symlink");
                error_return_status = -1; 
	    }			       /* if symlink_result */
	}
	else {
	    if (overwrite_flag) {
		sprintf (command_line, "cat %s > %s", EV_NS(from_path), EV_NS(to));
		OverwriteCount++;
	    }
	    else {
		sprintf (command_line, "cp %s %s %s", EV_NS(preserve ? "-p" : ""), EV_NS(from_path), EV_NS(to));
		CopyCount++;
	    }
	    DEBUG_PRINT1("ev_copy: executing: %s\n",command_line);
	    if (verbose_flag)
		printf ("Executing system(%s)\n", EV_NS(command_line));

	    system( command_line ); // run command


	}
    }				       /* if on_same_device - else */
}

/*-------------------------------------------
	process_pre_path()
  -------------------------------------------*/
int process_pre_path (const char *from, const char *to, const char *pre_path, int force, int symbolic, int preserve, int partial)
{
    static char current_path[500];
    static const char *current_ptr;
    static const char *return_ptr;

    current_ptr = pre_path;
    char* l;
    while ((return_ptr = strtok_r ((char *) current_ptr, ":", &l)) != NULL) {
	current_ptr = NULL;
	if (TaskDir == NULL) {
	    sprintf (current_path, "%s/%s", EV_NS(return_ptr), EV_NS(from));
	}
	else {
	    sprintf (current_path, "%s/%s/%s", EV_NS(return_ptr), EV_NS(TaskDir), EV_NS(from));
	}
	if (Exists (current_path)) {
	    process_copy (current_path, to, force, symbolic, preserve, partial);
	    return (1);
	}
    }
    return (0);
}

/*-------------------------------------------
	do_the_copy()
  -------------------------------------------*/

/*
 * This does the work. It may make a physical copy (if on different device),
 * a hardlink (if on same device) or a softlink (if requested).
 */
int
do_the_copy (const char *from, const char *to, const char *alternate_dir, const char *pre_path, int force, int symbolic, int preserve, int partial)
{
    if (verbose_flag)
	printf ("do_the_copy(from=%s,to=%s,alternate=%s,task=%s,pre_path=%s,force=%d,symbolic=%d,preserve=%d,partial=%d)\n", 
		EV_NS(from), EV_NS(to), EV_NS(alternate_dir), EV_NS(TaskDir), EV_NS(pre_path), force, symbolic, preserve, partial);

    const char *from_path = NULL;

    /* First - if there is a search path, look through that first */
    if (pre_path == NULL || process_pre_path (ev_basename (from), to, pre_path, force, symbolic, preserve, partial) != 1) {
	if (alternate_dir != NULL) {

	    /* Second - figure out where to copy from. If an alternate_dir is specified, then
	       create a pathname to the file in the alternate_dir - and see if it exists. If it
	       does then use it. Otherwise stick with the original pathname. */
	    if (!Exists (from)) {      /* failure - if the file is not in the primary directory,
				          then check alternate dir */
		static char alternate_path[500];

		sprintf (alternate_path, "%s/%s", EV_NS(alternate_dir), EV_NS(ev_basename (from)));
		if (!Exists (alternate_path)) {
		    fprintf (stderr, "Can't access %s! (intended to copy to %s)\n", EV_NS(alternate_path), EV_NS(to));
		    exit (error_return_status);
		}
		else
		    from_path = alternate_path;

	    }
	    else {		       /* use primary path */
		from_path = from;
	    }
	}
	/* alternate_dir == NULL */
	else {			       /* No alternate_dir specified - just verify that the from
				          file exists. */
	    if (!Exists (from)) {
		fprintf (stderr, "Can't access %s!! (intended to copy to %s)\n", EV_NS(from), EV_NS(to));
		exit (error_return_status);
	    }
	    else
		from_path = from;
	}			       /* if alternate_dir - else */

	/* Now we know the from file (and it exists!). The path name is in from_path. */
	process_copy (from_path, to, force, symbolic, preserve, partial);
    }
    return (0);
}				       /* do_the_copy() */


/*-------------------------------------------
	copy_dir()
  -------------------------------------------*/
 /* DVO 11/2/93 - I hacked this routine out of ev_DupDir.cxx. It is 80% the same, but I don't know
    how to generalize the 20% that is different. And it is relatively small (I'm rationalizing why
    I am cutting and pasting code). */
void
copy_dir (const char *source, const char *destination, int force = 0, int symbolic = 0, int preserve = 0, int exclude = 0)
{
    if (verbose_flag)
	printf ("copy_dir(source=%s,dest=%s,force=%d,symbolic=%d,preserve=%d,exclude=%d)\n", EV_NS(source), EV_NS(destination), force, symbolic, preserve, exclude);
    char error_buf[200];
    /*---------------------------------------------------------*/
    /* Open the source directory                               */
    /*---------------------------------------------------------*/
    DIR *dir_pointer = opendir (source);
    if (dir_pointer == NULL)
    {
	snprintf (error_buf, sizeof(error_buf), "%s: opendir(%s) failed!\n", EV_NS(program_name), EV_NS(source));
	perror (error_buf);
        error_return_status = -1; 
	return;
    }

    /*---------------------------------------------------------*/
    /* Create the new destination directory.                   */
    /*---------------------------------------------------------*/
    if (Exists (destination)) {
	struct stat stat_struct;
	int result = lstat ((char *) destination, &stat_struct);
	if (!S_ISDIR (stat_struct.st_mode)) {
	    fprintf (stderr, "%s: The intended destination directory %s already exists - but is not a directory!\n", EV_NS(program_name), EV_NS(destination));
	    exit (error_return_status);
	}
    }
    else {
	DEBUG_PRINT1("ev_copy: making directory %s\n",destination);
	int mkdir_result = mkdir (destination, 0777);
	MkdirCount++;
	if (mkdir_result != 0) {
	    sprintf (error_buf, "%s: mkdir(%s) failed!\n", EV_NS(program_name), EV_NS(destination));
	    perror (error_buf);
            error_return_status = -1; 
	    return;
	}
    }
    dir_count++;


    /*---------------------------------------------------------*/
    /* Loop through all the entries in the source directory.   */
    /*---------------------------------------------------------*/
    struct dirent *dir_entry = NULL;
    errno = 0;
    while (true) {	/* Get next directory entry. */
	dir_entry = readdir(dir_pointer);
	if(!dir_entry)
	    break;

        if (errno == EINTR) {
          // readdir was interruped, retry the readdir
           errno = 0;
	   continue;
	}

	const char *entry_name = dir_entry -> d_name;	/* a short-cut name */
	if ((strcmp (entry_name, ".") == 0) ||
	    (strcmp (entry_name, "..") == 0))
	    continue;

	if (exclude) {
	    char *last_period = (char *)strrchr (entry_name, '.');	/* find last '.' - want to compare
								   the suffix with a list of those
								   we want to skip. */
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
	}			       /* exclude */

	/* Stat the entry to find out more about it (is it a file or a directory or a soft-link?) */
	struct stat stat_struct;
	char source_entry[MAXPATHLEN + 1], dest_pathname[MAXPATHLEN + 1];
	sprintf (source_entry, "%s/%s", EV_NS(source), EV_NS(entry_name));
	sprintf (dest_pathname, "%s/%s", EV_NS(destination), EV_NS(entry_name));
	int result = lstat (source_entry, &stat_struct);

	if (S_ISDIR (stat_struct.st_mode)) {	/* Is a directory */
	    copy_dir (source_entry, dest_pathname, force, symbolic, preserve, exclude);	/* recursively call this
											   routine on this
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
                error_return_status = -1; 
		continue;
	    }
	    original_link[result] = '\0';	/* Joe-Unix-Genius who wrote readlink wasn't smart
						   enough to NULL-terminate. */
	    DEBUG_PRINT2("ev_copy: creating symlink from %s to %s\n",dest_pathname,original_link);
	    int symlink_result = symlink (original_link, dest_pathname);
	    SoftLinkCount++;
	    if (symlink_result) {
		if (force) {
		    DEBUG_PRINT1("ev_copy: unlinking %s\n",dest_pathname);
		    unlink (dest_pathname);
		    DEBUG_PRINT2("ev_copy: creating symlik from %s to %s\n",dest_pathname,original_link);
		    symlink_result = symlink (original_link, dest_pathname);
		}
	    }
	    if (symlink_result != 0) {
		fprintf (stderr, "Error in calling symlink(%s,%s):\n", EV_NS(original_link), EV_NS(dest_pathname));
                error_return_status = -1; 
		perror ("symlink");
	    }			       /* if symlink_result */

	    if (verbose_flag)
		printf ("symlink(%s,%s)\n", EV_NS(original_link), EV_NS(dest_pathname));
	    symbolic_link_count++;
	}
	else if (S_ISREG (stat_struct.st_mode)) {	/* is a "regular" file */
	    (void) do_the_copy (source_entry, dest_pathname, NULL, NULL, force, symbolic, preserve, 1);
	    if (verbose_flag)
		printf ("do_the_copy(%s,%s)\n", EV_NS(source_entry), EV_NS(dest_pathname));
	    file_count++;
	}
	else if (verbose_flag)
	    printf ("%s: Directory entry %s is neither a file nor a directory! Ignored.\n", 
		    EV_NS(program_name), EV_NS(source_entry));


    };				       /* while */
    closedir (dir_pointer);
};				       /* copy_dir() */

/*-------------------------------------------
	main()
  -------------------------------------------*/
int main (int argc, char *argv[])
{
    program_name = argv[0];

    int force_flag = 0;		       /* 0 means don't change existing files, 1 means unlink
				          first, 2 means change */
    int symbolic_flag   = 0;
    int preserve_flag   = 0;
    int partial_flag    = 0;
    int recursive_flag  = 0;
    int exclude_flag    = 0;
    int metrics_flag    = 0;
    char *target_dir    = NULL;
    char *alternate_dir = NULL;
    char *pre_path      = NULL;
    error_return_status = 0; 
    if (argc == 1)
	usage (argv[0]);
    char *destination = argv[argc - 1];/* The last command line argument must be the destination. */
    struct stat buf;
    int return_value = stat (destination, &buf);

    int destination_is_a_directory = 0;

    if (return_value == 0 /* success */ )
	destination_is_a_directory = S_ISDIR (buf.st_mode);

    int copied = 0;
    char *from_file = NULL;

    for (int arg_index = 1; arg_index < argc - 1; arg_index++) {
	if (argv[arg_index][0] == '-')
	    switch (argv[arg_index][1]) {
	    case 'f':
		force_flag = 1;
		break;
	    case 'F':
		force_flag = 2;
		break;
	    case 'c':
	    case 'C':
		MakeCopy = 1;
		break;
	    case 'p':
		preserve_flag = 1;
		break;
	    case 'P':
		partial_flag = 1;
		break;
	    case 's':
	    case 'S':
		symbolic_flag = 1;
		break;
	    case 'v':
	    case 'V':
		verbose_flag = 1;
		if (verbose_flag)
		    printf ("Destination (%s) is %sa directory.\n", EV_NS(destination), EV_NS(destination_is_a_directory ? "" : "not "));
		break;
	    case 'n':
	    case 'N':
		Name = &argv[arg_index][2];
		break;
	    case 't':
	    case 'T':
		TaskDir = &argv[arg_index][2];
		break;
	    case 'd':
	    case 'D':
		pre_path = &argv[arg_index][2];
		break;
	    case 'o':
	    case 'O':
		error_return_status = 0;
		break;
	    case 'a':
	    case 'A':
		alternate_dir = &argv[arg_index][2];
		break;
	    case 'r':
	    case 'R':
		recursive_flag = 1;
		break;
	    case 'x':
	    case 'X':
		exclude_flag = 1;
		break;
	    case 'm':
	    case 'M':
		metrics_flag = 1;
		break;
	    default:
		usage (argv[0]);
		break;
	    }			       /* switch */
	else {			       /* Command line argument without a '-' (other then the last
				          argument) */
	    if (recursive_flag && ((TaskDir != NULL) || (pre_path != NULL) || (alternate_dir != NULL))) {
		fprintf (stderr, "Illegal arguments used with '- r'!\n");
		usage (argv[0]);
	    }
	    if (destination_is_a_directory) {
		char destination_file_name[500];

		sprintf (destination_file_name, "%s/%s", EV_NS(destination), EV_NS(ev_basename (argv[arg_index])));
		if (recursive_flag)
		    copy_dir (argv[arg_index], destination_file_name, force_flag, symbolic_flag, preserve_flag, exclude_flag);
		else
		    do_the_copy (argv[arg_index], destination_file_name, alternate_dir, pre_path, force_flag, symbolic_flag, preserve_flag, partial_flag);
	    }
	    else {		       /* Destination is not a directory */
		if (from_file == NULL) {
		    from_file = argv[arg_index];
		}
		/* from_file == NULL */
		else if (recursive_flag)
		    copy_dir (from_file, destination, force_flag, symbolic_flag, preserve_flag, exclude_flag);
		else		       /* Illegal command line arguments - multiple files to copy
				          to a file. */
		    usage (argv[0]);
	    }			       /* destination_is_a_directory */
	}			       /* if else */
    }				       /* for arg_index */

    if (!destination_is_a_directory) {
	if (recursive_flag)
	    copy_dir (from_file, destination, force_flag, symbolic_flag, preserve_flag, exclude_flag);
	else
	    do_the_copy (from_file, destination, alternate_dir, pre_path, force_flag, symbolic_flag, preserve_flag, partial_flag);
    }
    if (metrics_flag)
	metrics_dump ();
    exit (error_return_status);
}				       /* main */

#if 0
const char *
EV_NS(const char *str)
{
   return str ? str : "(null)";
}
 
char *
EV_NS(char *str)
{
   return str ? str : (char*)"(null)";
}

#endif

