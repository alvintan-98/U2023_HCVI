//////////////////////////////////////////////////////////////////////
//             Copyright 2003, LTX Corporation, Westwood, MA
//
// Author: David Phu
// config_gem.cxx  --  
// 
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>

#include "classlib/tester.hxx"
#include <util/ltx_trans_path.h>

#define MAX_BUFFER_LEN 512

char *execName = NULL, *testerName = NULL;
bool verbose = false;

void print_help(const char *header = NULL);
void create_config_file(const char *filename, bool force = false);
void update_gem_config(bool);
int  get_wildcarded_filename(char *filename);

void print_help(const char *header)
    {
    fprintf(stderr, "\n");
    if (header)
        fprintf(stderr, "%s\n", header);

    fprintf(stderr, "\nUsage:  %s <tester_name> [options] \n", execName);
    fprintf(stderr, " Options:\n");
    fprintf(stderr, "          -e[nable]     : enable Gem for this tester\n");
    fprintf(stderr, "          -d[isable]    : disable Gem for this tester\n");
    fprintf(stderr, "          -r[eset]      : restore the Gem files to their default settings.\n");
    fprintf(stderr, "          -v[erbose]    : more messages during configuration\n");
    fprintf(stderr, "Note: default is -disable\n\n");
    }


void create_config_file(const char *filename, bool force)
    { 
    char dest[MAX_BUFFER_LEN], buf[MAX_BUFFER_LEN];

    if (!filename)
	return;

    // Get the path to the tester directory
    const char *testerDir = GetTesterDir(testerName);
    if (!testerDir)
        {
        fprintf(stderr, "Please make sure a valid tester/simulator name is given.\n");
        exit (1);
        }
    
    // Get the full path to the dest file
    char *leafname = (char *)strrchr(filename, '/');
    if (leafname)
        leafname++;
    else
        leafname = (char *)filename;
    sprintf(dest, "%s/pwrup/%s", testerDir, leafname);

    // Check for existence.  Create one if not already existed or if the user
    // explicitly asks so
    if (access(dest, F_OK) != 0 || force) // not exist, create a new one
        {
	if (verbose)
	{ 
	    if (force)
		fprintf(stderr, "Force create %s\n", dest);
	    else
		fprintf(stderr, "%s does not exist. Creating a new file...\n", dest);
	}

    sprintf(buf, "/bin/cp %s %s", filename, dest);

    int result = system( buf ); // run command

    if (result == -1)
        {
        fprintf(stderr, "Error: Unix system call failed: %s\n", strerror(errno));
        exit(1);
        }

	chmod(dest, S_IRWXU | S_IRWXG | S_IRWXO);
        if (access(dest, F_OK) != 0) // failed to copy the file
            {
            fprintf(stderr, "Failed to create %s\n", dest);
            exit(1);
            }
        }
    else
        {
	if (verbose)
	    fprintf(stderr, "%s already exists. Leaving it alone.\n", dest);
        }
    }

int  get_wildcarded_filename(char *filename)
	{
    char temp_file[MAX_BUFFER_LEN], unix_cmd[MAX_BUFFER_LEN];
    FILE *temp_fp;
    
    sprintf(temp_file, "/tmp/%s_%d_tmp", execName, (int)getpid());
    // Use system shell to expand wildcards to resolve to a filename.
    // Use tail to get the last file if multiple are found, in case 
    // there is a revision number in the file name.
    sprintf(unix_cmd, "/bin/ls %s | tail -1 > %s", filename, temp_file);
    int result = system( unix_cmd ); // run command
    if (result != 0)
        {
        fprintf(stderr, "Error: Unix system call failed: %s\n", strerror(errno));
        return 1;
        }
    
    if ((temp_fp = fopen(temp_file, "r")) == NULL)
        {
        fprintf(stderr, "Error: Failed to open %s for reading.\n", temp_file);
    	unlink(temp_file);
        return 2;
        }
    
    fgets(filename, MAX_BUFFER_LEN, temp_fp);
    fclose(temp_fp);
    unlink(temp_file);
    if (strlen(filename) > 1)
    	filename[strlen(filename)-1] = 0; // get rid of return at end
    return 0;
	}


void update_gem_config(bool enabled)
    {
    FILE *fp, *temp_fp;
    char line[MAX_BUFFER_LEN], buf[MAX_BUFFER_LEN], temp_file[MAX_BUFFER_LEN], unix_cmd[128];
    char gem_config_file[MAX_BUFFER_LEN];
    bool found = false;
    const char *key = "START_GEM";
    char *token;
    
    if (verbose) 
	fprintf(stderr, "%s gem in tester '%s'\n", enabled ? "Enabling" : "Disabling", testerName);
	
    // Get the path to the tester directory
    const char *testerDir = GetTesterDir(testerName);
    if (!testerDir)
        {
        fprintf(stderr, "Please make sure a valid tester/simulator name is given.\n");
        exit (1);
        }

    sprintf(gem_config_file, "%s/pwrup/%s", testerDir, "gem_config");

    // copy the current config_file to a temp file
    sprintf(temp_file, "/tmp/%s_%d_tmp", execName, (int)getpid());
    sprintf(unix_cmd, "/bin/cp %s %s", gem_config_file, temp_file);
    
    // using system call to copy the gem_config file to a temp file

    
    int result = system( unix_cmd ); // run command

    if (result == -1)
        {
        fprintf(stderr, "Error: Unix system call failed: %s\n", strerror(errno));
        return;
        }
    
    if ((temp_fp = fopen(temp_file, "r")) == NULL)
        {
        fprintf(stderr, "Error: Failed to open %s for reading.\n", temp_file);
        sprintf(unix_cmd, "/bin/rm %s", temp_file);
        
        system( unix_cmd ); // run command
        return;
        }
    
    if ((fp = fopen(gem_config_file, "w")))
        {
        while (fgets(line, MAX_BUFFER_LEN, temp_fp) != NULL) 
            {
            strcpy(buf, line);
            
            if ((token = strtok(buf, " ")) != NULL)
                {
                if ((strcmp(token, key) == 0)) // override the current value
                    {
                    fprintf(fp, "%s %s\n", key, enabled ? "YES" : "NO");
                    found = true;
                    }
                else // don't care what line it is; just copy it over
                    fprintf(fp, "%s", line);
                }
            
            }
        
        if (!found)
            {
            fprintf(fp, "%s %s\n", key, enabled ? "YES" : "NO");
            }
        
        fclose(temp_fp);
        fclose(fp);
        
        // make the file read/writable by others
        chmod(gem_config_file, S_IRWXU | S_IRWXG | S_IRWXO);
        unlink(temp_file);
        return;
        }
    else
        {
        fprintf(stderr, "Error: Failed to open %s for writing\n", gem_config_file);
        return;
        }
    }


int main(int argc, char *argv[])
    {
    char *temp;
    bool enabled = false;
    bool do_reset = false;
    int  status = 0;

    execName = argv[0];
    if ((temp = strrchr(execName, '/')))
        execName = ++temp;

    if (argc < 2) // make sure a tester/simulator name is given
        {
        print_help("Error: Need to specify a tester/simulator name!");
        exit (0);
        }

    if (strncmp(argv[1], "-h", 2) == 0)
        {
	print_help("User requests help");
	return 0;
        }

    // Process argument list
    testerName = argv[1];
    for (int i = 2; i < argc;  i++)
        {
        if (strncmp(argv[i], "-e", 2) == 0)
            {
	    enabled = true;
            }
	else if (strncmp(argv[i], "-d", 2) == 0)
            {
	    enabled = false;
            }
        else if (strncmp(argv[i], "-h", 2) == 0)
            {
            print_help("User requests help");
            return 0;
            }
	else if (strncmp(argv[i], "-r", 2) == 0)
	    {
	    do_reset = true;
	    }
	else if (strncmp(argv[i], "-v", 2) == 0)
	    {
	    verbose = true;
	    }
        else
            {
            char err_msg[MAX_BUFFER_LEN];
            sprintf(err_msg, "Unknown argument: %s\n", argv[i]);
            print_help(err_msg);
            return 1;
            }
        }


    // Create cgemEvxa-<rev>.xml and gem_config files in the tester pwrup dir if needed
    // Get the path to /ltx/sys directory
    char file[MAX_BUFFER_LEN];
    sprintf(file, "%s/cgemEvxa-*.xml", ltx_transform_path("/ltx/sys"));
    if (get_wildcarded_filename(file) == 0) {
    	create_config_file(file, do_reset);}
    else {
        ++status; }
    sprintf(file, "%s/gem_config", ltx_transform_path("/ltx/sys"));
    create_config_file(file, do_reset);

    // Update the gem_config
    update_gem_config(enabled);

    fprintf(stderr, "Please check Gem configuration files in %s/pwrup directory\n"
	    "to make sure they were configured correctly.\n", GetTesterDir(testerName));
    return status;
    }


//
// Local Variables:
// c-file-style: "ltx"
// End:
//







