/*
 *  This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation.
 */

/*
 *  tad_archive.c - Tester Archive - archive routines
 *
 *  Revision History:                                                   
 *
 *  99-07-16    alam    Modified type_of_dlog_file() to use the new re_*() functions in util
 *  98-12-22    ll      changes to files_to_archive() and archive_files() (LTXun01865)
 *  98-07-28    ll      created
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <dirent.h>
#include <limits.h>
#include <errno.h>
#include <sys/stat.h>
#include <include/regex.h>
#include <include/strlib.h>
#include "include/ltx_names.h"
#include "tad.h"
#include "tad_mail.h"
#include "tad_rtns.h"
#include "tad_archive.h"
#include "tad_def_param.h"

#define  DLOG_TYPE_PASS     1
#define  DLOG_TYPE_FAIL     0

extern BOOL debug;

/* private functions */
static VOID    add_file_to_archive( TEXT* full_fn );
static BOOL    add_file_to_head_archive( TEXT *full_fn, TEXT *fn_pfx, WORD head, WORD dlog_type );
static COUNT   type_of_dlog_file(const char *fn, TEXT *fn_pfx);
static BOOL    create_directory( TEXT *dirname );
static COUNT   get_new_archive_number( DirList &list );
static BOOL    mail_file( BOOL is_dlog, TEXT *fn, TEXT *fn_pfx, WORD head );
static COUNT   find_head_number( TEXT *fn_pfx );
static LCOUNT  get_dir_blocks( TEXT *dirname );
static VOID    reduce_head_dir_size( TEXT *hd_dir_name, LWORD size_reduction );
static VOID    delete_list_of_lists( DirList **dlog_type_list, WORD dlog_type_len );
static VOID    get_prefix( TEXT *name, TEXT *prefix );
static BOOL    canExecute(struct stat *stat_buf);
static VOID    run_dir_scripts(TEXT *scriptDir, TEXT scriptsRun[][MAX_SCRIPTS_TO_RUN], LWORD *scriptsRunCount);

/******************************** PUBLIC ROUTINES ****************************************/

/*-h- BOOL files_to_archive( DirList &lst )
 *
 * Returns TRUE if there are any files waiting to be archived
 * (any files in archive/.spool ). Additionally lst is filled
 * with files to archive.
 */
BOOL files_to_archive( DirList &lst )
    {
    TEXT            dir_name[PATH_MAX+1];

    sprintf( dir_name,"%s/%s", archive_dir, ARCHIVE_SPOOL_DIR );
    
    lst.read_dir( dir_name );

    if( lst.count() > 1 ) return TRUE;

    if( lst.count() == 1 )
        {
        /* ignore the file being currently copied into the spool directory */
        if( !strcmp( lst.get_name(0), ARCHIVE_CPY_TMP_FILE ) )
            return FALSE;
        else
            return TRUE;
        }
    return FALSE;
    }

/*-h-  VOID    archive_files( DirList &lst )
 * lst - the list of the files found in the ../archive/.spool directory
 *
 * This routine archives files found in the spool directory
 */
VOID    archive_files( DirList &lst )
    {
    TEXT        buf[PATH_MAX+1];
    TEXT        *ptr;
    LWORD       i;

    for( i = 0; i<lst.count(); i++ )
        {
        /* get the name of the next file on the list in the time order */
        ptr = lst.time_order_get_name(i);

        /* skip temporary file being copied into spool directory */
        if( !strcmp( ptr, ARCHIVE_CPY_TMP_FILE ) ) continue;

        strcpy( buf, lst.time_order_get_full_name( i ));
        
        /* check if any prefix from the file prefix list matches the file name */
        if( file_pfx_list.search_pfx( ptr ) > -1 )
            {
            add_file_to_archive( buf );
            }
        else
            {
            log( LOG_ALL, "tad: archive_files(): file: %s doesn't match any file prefix\n"
                          "     file has not been archived and will be removed!\n", ptr );
            unlink( lst.time_order_get_full_name(i) );
            }
        }
    }

/*-h- static VOID runDirScripts
 * Runs the scripts in the given directory unless the script's name is already in the 
 * list of scripts that have been run.
 *
 *  scriptDir - directory to be checked for scripts
 *  scriptsRun - 2 dimensional text array that holds the names of scripts already run
 *  scriptsRunCount - holds the number of scripts in the scriptsRun array
 */
static VOID run_dir_scripts(TEXT *scriptDir, TEXT scriptsRun[][MAX_SCRIPTS_TO_RUN], LWORD *scriptsRunCount) {
    TEXT        *ptr;
    TEXT        *shortName;
    struct stat *stat_buf;    
    const char  *mode = "r";
    FILE        *filePtr;
    DirList     lst;
    char        line[1024];
    char        command[1024];
    LWORD       i, j;
    BOOL        ranIt;

    if ( !lst.read_dir (scriptDir)) { /* use default to get all the regular files */
        if (debug) log( LOG_ALL,"tad: run_dir_scripts():cannot read the directory %s\n", scriptDir);
        return;
    }

    for (i = 0; i<lst.count(); i++) {

        ptr = lst.get_full_name(i);

        ranIt = FALSE;
        /* See if has already been run.
         * We only want to run the first script we encounter of a particular name.
         * This allows the customer to modify (or turn off) scripts by putting 
         * scripts of the same name in the tester's directory or the site directory.
         */
        shortName = lst.get_name(i);
        for (j = 0; j< *scriptsRunCount; j++) {
            if (!strcmp(scriptsRun[j], shortName))
                ranIt = TRUE;
        }

        if (ranIt) {
            if (debug) log( LOG_VER,"tad_archive: run_dir_scripts() already ran %s, skipping\n", shortName);
            continue;
        }

        
        stat_buf = lst.get_stat(i);
        if (canExecute(stat_buf)) {
            if (debug) log( LOG_VER,"tad_archive: run_dir_scripts() running %s\n", shortName);
            sprintf(command, "%s %s", ptr, tester_dir);
            filePtr = popen(command, mode);

            if (filePtr) {
                while (fgets(line, 1024, filePtr) != NULL) {
                    line[strlen(line)-1] = '\0'; /* remove the newline */
                    log(LOG_ALL, "run_dir_scripts: %s\n", line);
                }
                pclose(filePtr);
            } else {
                log(LOG_ALL, "run_dir_scripts: popen of '%s' failed.\n", command);
            }

            /* Whether or not the popen succeeded, consider this script run */
            strcpy(scriptsRun[(*scriptsRunCount)++], shortName);
        }
    }
}
/*-h- VOID check_scripts ( )
 *  This routine will run every executable script in the various locations
 *  of ARCHIVE_SCRIPTS_DIR.
 *  Each script decides whether or not it is time to resend and if it is, puts
 *  the file to send in ARCHIVE_SEND_DIR. Each file in that directory will be
 *  gzipped or encrypted and sent individually by email.
 */

VOID check_scripts ( )
{
    TEXT        scriptDir[PATH_MAX+1];
    TEXT        sendDir[PATH_MAX+1];
    TEXT        *ptr;
    DirList     lst;
    LWORD       i;
    TEXT        outputPath[PATH_MAX+1];
    TEXT        scriptsRun[PATH_MAX+1][MAX_SCRIPTS_TO_RUN];
    LWORD       scriptsRunCount = 0;
    
    /* If there are scripts, run them.
     * The algorithm for finding scripts is look in the tester dir, LTX_SITE and, LTX_SYS.
     * Once an executable script with a certain name is found and run, scripts with
     * the same name at a higher level are ignored.
     * To turn off running the scripts that are shipped in /ltx/sys simply put an empty
     * script in the tester or site directory.
     */
    sprintf (scriptDir, "%s/%s", archive_dir, ARCHIVE_SCRIPTS_DIR);
    run_dir_scripts(scriptDir, scriptsRun, &scriptsRunCount);

    sprintf (scriptDir, "%s/%s", LTX_SITE, ARCHIVE_SCRIPTS_DIR);
    run_dir_scripts(scriptDir, scriptsRun, &scriptsRunCount);

    sprintf (scriptDir, "%s/%s", LTX_SYS, ARCHIVE_SCRIPTS_DIR);
    run_dir_scripts(scriptDir, scriptsRun, &scriptsRunCount);
    
    /* if there is output in the send directory, send it */
    sprintf (sendDir, "%s/%s", archive_dir, ARCHIVE_SEND_DIR);
    if ( !lst.read_dir (sendDir)) { 
        log (LOG_ALL, "tad: check_scripts():cannot read the directory %s\n", sendDir);
        return;
    }

    if (lst.count() == 0) {
        return; /* no files in send directory */
    }

    for (i = 0; i<lst.count(); i++) {
        ptr = lst.get_full_name(i);
        
        /* If we are encrypting just mail the file. mail_file() will do
         * the encryption. We only need unlink the original when we are done.
         */
        if (encrypting) {
            if ( ! mail_file (FALSE, ptr, lst.get_name(i), 0) ) {
                log( LOG_ALL,"tad: check_scripts(): could not mail file: %s\n", ptr);
            }
            
            /* Whether we emailed or not, delete the file so we don't run the risk
             * of filling up the disk with these files.
             */
            if (unlink(ptr)) {
                log( LOG_ALL,"tad: check_scripts(): could not unlink file %s\n",ptr);
            }
            continue;
        }

        /* If we are here we aren't encrypting. Gzip the file, mail that one, and
         * delete both the original and gzipped.
         */
        sprintf( outputPath, "%s%s", ptr, gzipped_suffix );
        if (! gzip_file (ptr, outputPath) ) {
            log( LOG_ALL,"tad: check_scripts(): could not compress file: %s\n to output path %s\n",
                 ptr, outputPath );
            if (unlink(ptr)) {
                log( LOG_ALL,"tad: check_scripts(): could not unlink file %s\n",ptr);
            }
            continue;
        }

        if ( ! mail_file (FALSE, outputPath, lst.get_name(i), 0) ) {
            log( LOG_ALL,"tad: check_scripts(): could not mail file: %s\n", outputPath);
        }

        /* Whether we emailed or not, delete the file so we don't run the risk
         * of filling up the disk with these files.
         */
        if (unlink(ptr)) {
            log( LOG_ALL,"tad: check_scripts(): could not unlink file %s\n",ptr);
        }
        if (unlink(outputPath)) {
            log( LOG_ALL,"tad: check_scripts(): could not unlink file %s\n",outputPath);
        }
    }
    return;
}

/******************************** static ROUTINES ****************************************/

/*-h- static VOID  add_file_to_archive( TEXT* full_fn )
 * fn       - the dlog file name (in the archive/.spool directory )
 *
 * This functions adds the file given by its name to the Tester Archive.
 */
static VOID add_file_to_archive( TEXT* full_fn )
    {
    const char *fn;
    COUNT   dlog_type;
    TEXT    dlog_pfx[MAX_DLOG_NAME+1];
    COUNT   head;
    TEXT    buf[PATH_MAX+1];

    /* get the leafname */
    fn = leafname( full_fn );

    log( LOG_VER, "tad: add_file_to_archive(): adding file: %s\n", fn );

    /* find out whether it is passed or failed dlog */
    dlog_type = type_of_dlog_file( fn, dlog_pfx );
    
    if( dlog_type == -1 )   /* unknown dlog type */
        {
        log( LOG_ALL,"tad: add_file_to_archive(): cannot determine whether the dlog is from passed or failed diag (%s)\n"
                     "     the file will not be archived an will be deleted\n", fn);
        unlink( full_fn );
        return;
        }
    
    /* find the head number this dlog is related to */
    head = find_head_number( dlog_pfx );
    if( ! head )
        {
        log( LOG_ALL,
           "tad: add_file_to_archive(): head number not present in the dlog file name (%s)\n"
           "     the file will not be archived and will be deleted\n", fn);
        unlink( full_fn );
        return;
        }

    /* add file to the apropriate head's archive */
    if( ! add_file_to_head_archive( full_fn, dlog_pfx, head, dlog_type ) )
        {
        log( LOG_ALL,"tad: add_file_to_archive(): dlog file (%s) has not been added to archive due to an error\n");
        if( dlog_type == DLOG_TYPE_FAIL )
            {
            log( LOG_VER,"      FAIL dlog - trying to mail this file anyway...\n");
            sprintf( buf,"/tmp/%s%s", fn, gzipped_suffix );
            if( gzip_file( full_fn, buf ) )
                {
                mail_file( TRUE, buf, dlog_pfx, head );
                }
            }
        }
    /* remove link to the file we have just finished with */
    if( unlink(full_fn) < 0 )
        {
        char szError[1024]; 
        log( LOG_ALL,"tad: add_file_to_archive(): couldn't unlink file: (%s)\n"
                     "     Error: %s\n", full_fn, strerror_r(errno, szError, 1024) );
        }
    }


/*-h- static BOOL add_file_to_head_archive( TEXT *full_fn, TEXT *fn_pfx, WORD head, WORD dlog_type )
 * fn           - the name of the dlog file
 * fn_pfx       - the prefix of the dlog file name
 * head         - head number (1 or 2 )
 * dlog_type    - the type of the dlog file (DLOG_TYPE_PASS of DLOG_TYPE_FAIL)
 *
 * This function adds the dlog file to the specific head archive. 
 */
static BOOL add_file_to_head_archive( TEXT *full_fn, TEXT *fn_pfx, WORD head, WORD dlog_type )
    {
    const char  *fn;
    TEXT        *ptr;
    DirList     lst;
    COUNT       archive_number;
    TEXT        hd_dir[PATH_MAX+1];
    TEXT        buf[PATH_MAX+1];
    LCOUNT      dir_blocks;
    LWORD       max_blocks, size_reduction, len;

    /* build the head archive dir */
    sprintf( hd_dir, "%s/%s", archive_dir, (head==1) ? ARCHIVE_HD1_SUBDIR : ARCHIVE_HD2_SUBDIR );
    
    /* first of all check if the directory exists */
    if( access( hd_dir, F_OK ) < 0 )
        {
        if( !create_directory( hd_dir ) )
            {
            log( LOG_ALL, "tad: add_file_to_head_archive(): head subdirectory: (%s) \n"
                          "     couldn't be created. Can't add dlog file: (%s) to the Tester Archive\n",
                 hd_dir, fn );
            return FALSE;
            }
        }
    
    /* next check if we have full set of permissions to that directory */
    if( access( hd_dir, R_OK | W_OK | X_OK ) < 0 )
        {
        /* if not try to change the permission bits */
        if( chmod( hd_dir, 0777) < 0 )
            {
            char szError[1024]; 
            log( LOG_ALL,"tad: add_file_to_head_archive(): Couldn't set apropriate permission bits of the directory (%s)\n"
                         "     Error: %s\n", hd_dir, strerror_r(errno, szError, 1024) );
            return FALSE;
            }
        }
    /* now we can read the contents of the head directory */
    lst.read_dir( hd_dir, fn_pfx, FM_PFX );

    /* determine the archive  number a new file should be assigned */
    archive_number = get_new_archive_number( lst );

    /* get the leafname of the file */
    fn = leafname( full_fn );

    /* prepare the output filename */
    /* first - concatenate dest dir and filename */
    snprintf( buf, sizeof(buf), "%s/%s", hd_dir, fn );

    /* get rid of the time stamp at the end of the filename */
    ptr = buf + ( strlen(buf) - 1 );
    while( isdigit( *ptr ) ) ptr--;
    /* if it is a dot - set EOS here, otherwise at the position of the first digit */
    if( *ptr=='.' ) *ptr = '\0';
    else( *++ptr = '\0' );

    /* add suffix and the archive number */
    len = strlen(buf);
    snprintf( &buf[len], sizeof(buf) - len, "%s.%03d", gzipped_suffix, archive_number );

    /* compress file */
    log( LOG_VER, "tad: add_file_to_head_archive(): adding to archive: %s\n", buf );
    if( !gzip_file( full_fn, buf ) )
        {
        log( LOG_ALL,"tad: add_file_to_head_archive(): problems with compressing the file: %s\n"
                     "     destination file: %s\n", full_fn, buf );
        return FALSE;
        }
    
    /* OK, the file has been added, now we may mail it if it is a failed dlog */
    if( dlog_type == DLOG_TYPE_FAIL )
        {
        if( ! mail_file( TRUE, buf, fn_pfx, head ) )
            {
            log( LOG_ALL,"tad: add_file_to_head_archive(): compressed dlog file: %s\n"
                 "     couldn't be mailed\n", buf );
            return FALSE;
            }
        }

    /* get the current size of the directory (in blocks ) */
    dir_blocks = get_dir_blocks( hd_dir );
    if( dir_blocks < 0 )
        {
        log( LOG_ALL,"tad: add_file_to_head_archive(): get_dir_blocks( %s ) returned negative number \n");
        return FALSE;
        }

    /* check if adding new file causes the size limit to be exceeded */
    if( dir_blocks > ( max_blocks = archive_dir_size * BLOCKS_PER_MEGABYTE))
        {
        /* calculate minimal reduction size */
        size_reduction = dir_blocks - max_blocks;
        /* reduce size */
        reduce_head_dir_size( hd_dir, size_reduction );
        }

    return TRUE;
    }

/*-h- static VOID reduce_head_dir_size( TEXT *head_dir_name, LWORD size_reduction )
 * head_dir_name    - the name of the head archive
 * size_reduction   - the size of the requested reduction
 */
static VOID reduce_head_dir_size( TEXT *head_dir_name, LWORD size_reduction )
    {
    DirList *obj_ptr = NULL;
    DirList **new_dlog_type_list;
    DirList **dlog_type_list = NULL;
    WORD    dlog_type_max   = 0;
    WORD    dlog_type_len   = 0;
    DirList head_dir_lst;
    TEXT    *name;
    TEXT    name_pfx[MAX_DLOG_NAME+1];
    LWORD   deleted_size = 0;
    DirList *chosen_type = NULL;
    DirList passing_list;
    LWORD   idx;
    WORD    i;
    LCOUNT  idx1, idx2;

    /* get the full listing of the head directory */
    head_dir_lst.read_dir( head_dir_name );

    dlog_type_list = (DirList**)calloc( 100, sizeof( DirList*) );
    if( ! dlog_type_list )
        {
        log( LOG_ALL,"tad: reduce_head_dir_size(): cannot allocate memory\n");
        return;
        }
    dlog_type_max = 100;
    
    while( head_dir_lst.count() )
        {
        /* get the prefix of the first file on the list */
        name = head_dir_lst.name_order_get_name( 0 );
        get_prefix( name, name_pfx );
        
        /* move files of that kind to the new object */
        obj_ptr = new DirList;
        if( ! obj_ptr )
            {
            log( LOG_ALL,"tad: reduce_head_dir_size(): cannot allocate memory for new DirList object\n");
            delete_list_of_lists( dlog_type_list, dlog_type_len );
            return;
            }
        
        obj_ptr->move_with_filter( head_dir_lst, name_pfx, FM_PFX );
        
        /* check if the list has free room */
        if( dlog_type_len >= dlog_type_max )
            {
            new_dlog_type_list = (DirList**)realloc( dlog_type_list, sizeof( DirList*) * ( dlog_type_max + 50 ) );
            if( ! new_dlog_type_list )
                {
                log( LOG_ALL,"tad: reduce_head_dir_size(): memory allocation problem\n");
                delete_list_of_lists( dlog_type_list, dlog_type_len );
                return;
                }
            dlog_type_list = new_dlog_type_list;
            dlog_type_max += 50;
            }

        /* insert into the list */
        dlog_type_list[dlog_type_len++] = obj_ptr;
        }
    /* now enter deleting loop */
    while( deleted_size < size_reduction )
        {
        /* first of all find the dlog type with the largest number of files */
        chosen_type = dlog_type_list[0];
        for( i=1; i<dlog_type_len; i++)
            {
            obj_ptr = dlog_type_list[i];
            if( chosen_type->count() > obj_ptr->count() ) continue;
            if( chosen_type->count() < obj_ptr->count() )
                {
                chosen_type = obj_ptr;
                continue;
                }
            /* in case the same number of files  - the oldest file which might be deleted wins */
            idx1 = chosen_type->get_oldest_to_delete();
            idx2 = obj_ptr->get_oldest_to_delete();
            if( idx1 > -1 && idx2 > -1 )
                {
                if( chosen_type->get_stat( idx1 )->st_mtime > obj_ptr->get_stat( idx2 )->st_mtime )
                    {
                    chosen_type = obj_ptr;
                    }
                }
            }
        
        /* delete the selected file */
        idx = chosen_type->get_oldest_to_delete();
        name = chosen_type->get_full_name( idx );
        log( LOG_VER,"tad: reduce_dir_size(): removing file: %s\n", name );
        if( unlink( name ) < 0 )
            {
            char szError[1024]; 
            log( LOG_ALL,"tad: reduce_head_dir_size(): Couldn't delete file(%s)\n"
                         "     Error: %s\n", chosen_type->get_name(idx), strerror_r(errno, szError, 1024) );
            delete_list_of_lists( dlog_type_list, dlog_type_len );
            return;
            }
        /* update deleted size */
        deleted_size += chosen_type->get_stat(idx)->st_blocks;

        /*remove deleted file from the list */
        chosen_type->remove_elem( idx );
        }
    
    delete_list_of_lists( dlog_type_list, dlog_type_len );
    }

/*-h- static VOID delete_list_of_lists( DirList **dlog_type_list, WORD dlog_type_len )
 *
 */
static VOID delete_list_of_lists( DirList **dlog_type_list, WORD dlog_type_len )
    {
    DirList     *ptr;
    WORD        i;

    if( dlog_type_list )
        {
        for( i = 0 ; i<dlog_type_len; i++ )
            {
            if( (ptr = dlog_type_list[i]) ) free ( ptr );
            }
		free( dlog_type_list );
        }
    }

/*-h- static VOID get_prefix( TEXT *name, TEXT *prefix )
 *
 * It returns the prefix part of the dlog archive file
 * ( the part before ".h1." or ".h2." )
 */
static VOID get_prefix( TEXT *name, TEXT *prefix )
    {
    WORD    i,j;
    TEXT    *ptr;

    for( i=0, ptr=name; i<strlen(name); i++, ptr++ )
        {
        if( *ptr != '.' ) continue;
        if( !strncmp( ptr, ".h1.", 4 ) || !strncmp( ptr, ".h2.", 4 ) )
            {
            strncpy( prefix, name, j = (ptr - name ) );
            prefix[j]='\0';
            return;
            }
        }
    *prefix = '\0';
    }

/*-h- static COUNT get_new_archive_number( DirList &list )
 *
 *
 */
static COUNT get_new_archive_number( DirList &list )
    {
    TEXT    *ptr;
    TEXT    *ptr2;
    COUNT   nr;
    LCOUNT   i;
    TEXT    buf[PATH_MAX+1];
    DirList l;
    
    /* if no elements - return 0 */
    if( !list.count() ) return 0;

    i = list.count() - 1;

    for( i = list.count() - 1; i>=0 ; i-- )
        {
        /* get the name of the newest file */
        ptr = list.time_order_get_name( i );

        /* set pointer to last three characters) */
        ptr += (strlen(ptr) - ARCHIVE_NUM_DIGITS);

        /* try to read the number */
        if( sscanf( ptr,"%hd", &nr ) == 1 )
            {
            /* success - break the loop */
            break;
            }
        }
    /* set a new number */
    for( i = 0; i<1000; i++ ) /* max 1000 times */
        {
        nr++;
        if( nr == 1000 ) nr = 0;
        /* prepare filter */
        sprintf( buf, ".%03d", nr );
        
        /* search if there is a file with such a number (e.g. very old passed dlog) */
        l.copy_with_filter( list, buf, FM_SUFFIX );

        /* if no file with such a suffix found - we've got the number we need */
        if( !l.count() )
            {
            return nr;
            }
        }
    /*if we still don't have a number - we have to delete the oldest file - provided that
      it isn't the newest  PASS dlog */
    /* first of all find the newest PASS dlog */
    l.copy_with_filter( list, ".PASS.", FM_SUB );
    if( l.count() > 0 )
        ptr = l.time_order_get_name( l.count()-1 );
    else
        ptr = NULL;

    /* find the oldest file of that kind of dlog  that is not a newest passing dlog file*/
    /* get the oldest file */
    i = 0;
    ptr2 = list.time_order_get_name( i );
    if( !strcmp( ptr, ptr2 ) )
        {
        /* bad luck - the oldest file is the newest passing dlog - we have to choose next oldest file */
        i++;
        ptr2 = list.time_order_get_name( i );
        }

    /* get the full pathname of the file */
    ptr2 = list.time_order_get_full_name( i );

    /* remove that file */
    if( unlink( ptr2 ) < 0 )
        {
        log( LOG_ALL, "tad: get_new_archive_number(): couldn't remove old archive file: (%s)\n", ptr2 );
        }
    
    /* read the number of the removed file */
    ptr = ptr2 + ( strlen(ptr2) - ARCHIVE_NUM_DIGITS );
    sscanf( ptr, "%hd", &nr);

    return nr;
    }

/*-h- static BOOL mail_file( BOOL is_dlog, TEXT *fn, TEXT *fn_pfx, WORD head )
 * is_dlog  - true if mailing a dlog file
 * fn       - the name of the failed dlog in the archive directory
 * fn_pfx   - the prefix if is_dlog is true, otherwise the leaf name of the file
 * head     - the head the dlog is related to
 */
static BOOL mail_file( BOOL is_dlog, TEXT *fn, TEXT *fn_pfx, WORD head )
    {
    DirList lst, lst2;
    TEXT    mime_fn[PATH_MAX+1];
    TEXT    buf[PATH_MAX+1];
    TEXT    encryptedFile[PATH_MAX+1];
    TEXT    cur_date[30];
    TEXT    *ptr;
    FILE    *mime_file;
    time_t  cur_time;

    sprintf( mime_fn, "%s/%s", archive_dir, ARCHIVE_MIME_FILE );
    if( !(mime_file = open_throwaway_file_for_write( mime_fn)) )
        {
        char szError[1024]; 
        log( LOG_ALL, "tad: mail_file(): coldn't create file: (%s)\n"
                      "     Error: %s\n", mime_fn, strerror_r(errno, szError, 1024) );
        return FALSE;
        }
    /* create subject */
    cur_time = time(NULL);
    char tb[32];
    strcpy( cur_date, ctime_r(&cur_time, tb) );
    /* remove trailing '\n' in the date string */
    if( cur_date[strlen(cur_date)-1] == '\n' )
    cur_date[strlen(cur_date)-1] = '\0';

    if (is_dlog) {
        sprintf( buf, ARCHIVE_FAILED_DLOG_REPORT, TESTER_TA_DEFAULT, tester_sn, cur_date );
    } else {
        sprintf( buf, ARCHIVE_SCRIPT_OUTPUT, TESTER_TA_DEFAULT, tester_sn, cur_date, fn_pfx );
    }
    log( LOG_VER, "tad: mail_file(): Writing new MIME file\n"
         "      Subject: %s\n", buf );

    /* write a MIME header */
    if( !mime_write_header( mime_file, to_address, from_address, buf ) )
        {
        log( LOG_ALL, "tad: mail_file(): couldn't write the MIME header: %s\n");
        return FALSE;
        }

    /* add file, encrypted if necessary */
    if (encrypting) 
        {
        /* Note that we may be encrypting a compressed file, which is a bit strange */
        sprintf( encryptedFile, "%s%s", fn, encrypt_suffix );
        if (encrypt_file(fn))
            {
            log( LOG_VER, "tad: mail_file(): adding ascii file: %s\n", encryptedFile );
            if (!mime_add_ascii_file( mime_file, encryptedFile )) 
                {
                log( LOG_ALL, "tad: mail_file(): couldn't add the file: %s to the MIME file\n", encryptedFile );
                return FALSE;
                }
                    
            /* remove the compressed file */
            unlink( encryptedFile );
            }
        else 
            {
            log( LOG_VER, "tad: mail_file(): could not encrypt file: %s. Will not be sent.\n", fn );
            }
        }
    else 
        {
        log( LOG_VER, "tad: mail_file(): adding binary file: %s\n", fn );
        if( !mime_add_binary_file( mime_file, fn ) )
            {
            log( LOG_ALL, "tad: mail_file(): couldn't add the file: %s to the MIME file\n", fn );
            return FALSE;
            }
        }

    if (is_dlog) {
        /* find the latest passing dlog */
        sprintf( buf, "%s/%s", archive_dir, (head==1) ? ARCHIVE_HD1_SUBDIR : ARCHIVE_HD2_SUBDIR );
        lst.read_dir( buf, fn_pfx, FM_PFX );
        lst2.move_with_filter( lst, ARCHIVE_PASS_DLOG, FM_SUB );
        if( lst2.count() )
            {
                ptr = lst2.time_order_get_full_name( lst2.count() -1 );
                if (encrypting) 
                    {
                    /* Note that we may be encrypting a compressed file, but it is not
                     * worth the time hit to uncompress and then encrypt.
                     * The receiving end know just what to do with this files.
                     */
                    sprintf( encryptedFile, "%s%s", ptr, encrypt_suffix );
                    log( LOG_VER, "tad: mail_file(): adding ascii file: %s\n", encryptedFile );
                    if (encrypt_file(ptr))
                        {
                        if (!mime_add_ascii_file( mime_file, encryptedFile )) 
                            {
                            log( LOG_ALL, "tad: mail_file(): couldn't add the file: %s to the MIME file\n", encryptedFile );
                            unlink( encryptedFile );
                            return FALSE;
                            }
                        unlink( encryptedFile );
                        }
                    }
                else 
                    {
                    log( LOG_VER, "tad: mail_file(): adding binary file: %s\n", ptr );
                    if( !mime_add_binary_file( mime_file, ptr ) )
                        {
                        log( LOG_ALL, "tad: mail_file(): couldn't add the file: %s to the MIME file\n", ptr );
                        return FALSE;
                        }
                    }
            }
    }

    /* close the file */
    mime_write_closing_boundary( mime_file );
    fclose( mime_file );
    
    /* mail so prepared dlog file */
    if( !mail_mime_file( mime_fn, to_address ) )
        {
        log( LOG_ALL, "tad: mail_file(): couldn't send MIME file: %s \n", mime_fn );
        return FALSE;
        }
    
    return TRUE;
    }       
    
/*-h- static COUNT type_of_dlog_file( TEXT *fn )
 * fn       - the name of the dlog file
 *
 * This routine parses the name of the dlog file and returns what kind of dlog file it is
 * (it searches for substring FAIL or PASS at the end of the file name )
 *
 * Returned values:
 * 1  - PASS dlog
 * 0  - FAIL dlog
 * -1 - unknown type
 *
 * if the dlog file type has been determined - part of the fn BEFORE suffix is copied into fn_pfx.
 * if the dlog file is of unknown type, fn_pfx is unchanged;
 * the file name prefix will not be written to fn_pfx if it is NULL
 */
static COUNT type_of_dlog_file(const char *fn, TEXT *fn_pfx = NULL)
    {
    static TEXT pass_pattern[] = "\\" ARCHIVE_PASS_DLOG;
    static TEXT fail_pattern[] = "\\" ARCHIVE_FAIL_DLOG;
    TEXT    *comp_result;
    const char *ptr;
    INT     exec_result;
    COUNT   type = -1;
    WORD    i;
    
    /* eliminate NULL end empty names */
    if( !fn ) return -1;
    if( !*fn ) return -1;

    /* try PASS pattern */
    comp_result = re_comp(pass_pattern);
    if( comp_result )
        {
        log( LOG_ALL,"tad: type_of_dlog_file(): memory allocation problem or incorrect pattern: %s\n",comp_result);
        return -1;
        }
    exec_result = re_exec( fn );
    
    if( exec_result )
        {
        /* pattern found - we have passed dlog */
        type = DLOG_TYPE_PASS;
        }
    else
        {
        /* pattern not found - let's try second pattern */
        comp_result = re_comp( fail_pattern );
        if( comp_result )
            {
            log( LOG_ALL,"tad: type_of_dlog_file(): memory allocation problem or incorrect pattern: %s\n",comp_result);
            return -1;
            }
        exec_result = re_exec( fn );
        
        /* if pattern found - set return value */
        if( exec_result ) type = DLOG_TYPE_FAIL;
        }
    
    /* if we found the type - we have to copy to fn_pfx everything before the pattern starts */
    if( type > -1 )
        {

	const char *pref_str = strstr(fn,".PASS");
	if (!pref_str)
	    pref_str = strstr(fn,".FAIL");

	if (pref_str)
	    {
	    int pref_index = pref_str - fn;
	    for( i = 0, ptr = fn; i<strlen(fn); i++, ptr++ )
		{
		/* don't continue when the pointer reaches the point the match starts */
		if( i == pref_index )
		    {
		    fn_pfx[i] = '\0';
		    break;
		    }
		fn_pfx[i] = *ptr;
		}
	    }
        }
    return type;
    }

/*-h- static COUNT find_head_number( TEXT *fn_pfx )
 * fn_pfx       - file name prefix (without FAIL/PASS suffix)
 * 
 * searches for ".h1" or ".h2" string in the fn_pfx.
 * Additionally if such a substring has been found, it inserts
 * EOS before the head substring leaving pure dlog prefix
 *
 * Returned value:
 * head number  - if success
 * 0            - if head number not found
 */
static COUNT find_head_number( TEXT *fn_pfx )
    {
    TEXT *ptr;
    BOOL match_found = FALSE;

    /* set ptr to the end of the fn_pfx */
    ptr = fn_pfx + strlen( fn_pfx );

    while( ptr != fn_pfx )
        {
        /* first of all find a dot */
        if( *--ptr == '.' )
            {
            if( !strncmp( ptr, ".h", 2 ) )
                {
                if( *(ptr+2) == '1' )
                    {
                    *ptr = '\0';
                    return 1;
                    }
                else if( *(ptr+2) == '2' )
                    {
                    *ptr = '\0';
                    return 2;
                    }
                }
            }
        }
    return 0;
    }


/*-h- static BOOL create_directory( TEXT *dirname )
 *
 * This routine tries to create the directory.
 * TRUE is returned if the directory has been created.
 */
static BOOL create_directory( TEXT *dirname )
    {
    mode_t old_umask;
    BOOL   ret;

    old_umask = umask(0);
    
    if( mkdir( dirname, 0777 ) )
        {
        char szError[1024]; 
        log(LOG_ALL,"tad: create_directory(): couldn't create: (%s)\n"
                    "     Error: %s\n", dirname, strerror_r(errno, szError, 1024));
        ret = FALSE;
        }
    else
        {
        ret = TRUE;
        }
    
    umask( old_umask );
    return ret;
    }


/*-h- static LCOUNT get_dir_blocks( TEXT *dir_name )
 *
 * Returns number of blocks the files in the specified directory occupy
 * on the disk (except "." and ".." files )
 * -1 is returned if any error
 */
static LCOUNT get_dir_blocks( TEXT *dir_name )
    {
    DirList lst;

    if( ! dir_name ) return -1;
    
    lst.read_dir( dir_name );
    if( !lst.get_dir_name() || lst.error() ) return -1;

    return lst.blocks();
    }

/*-h- static BOOL canExecute(struct stat *stat_buf)
 * Follows the rules outlined in Advanced Programming in the  Unix Environment
 * by Stevens page 80 for determining if a file is executable (except the 
 * root check since the tad process should always run at the user ltx).
 * Returns true if the modes passed in show that the file can be executed
 * by the current user, otherwise returns false.
 */
static BOOL canExecute(struct stat *stat_buf)
{
    static uid_t myUid = geteuid();
    static gid_t myGid = getegid();

    if (stat_buf->st_uid == myUid) {
        if ((stat_buf->st_mode & S_IXUSR) == S_IXUSR)
            return TRUE;
    }

    if (stat_buf->st_gid == myGid) {
        if ((stat_buf->st_mode & S_IXGRP) == S_IXGRP)
            return TRUE;
    }

    if ((stat_buf->st_mode & S_IXOTH) == S_IXOTH) 
        return TRUE;

    return FALSE;
    
}
