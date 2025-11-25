#include <stdio.h>
#include <pwd.h>
#include <sys/param.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <errno.h>

#include "tester.hxx"
#include "include/ltx_services.h"

// libxml2
#include <libxml/parser.h>
#include <libxml/xpath.h>

// boost
#include <boost/filesystem.hpp>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <boost/uuid/uuid_generators.hpp>

// CosmLib includes.
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/string_util/EnvAccess.h"

//-h- const char* DefaultTesterName()
//
//  When the host workstation is a tester, returns the name of the tester;
//  else, returns NULL;
const char* DefaultTesterName()
{
    static char tester_name[MAXPATHLEN] = "";
    static BOOL done = FALSE; //cache    
    static char* p = NULL; //cache

    if (done)
        return p;
    else
        done = TRUE; //done below

    int len = readlink("/opt/ltx/sys/node_data/ltx", tester_name, MAXPATHLEN);
    if (len > 0)
    {
        tester_name[len] = '\0';
        p = strrchr(tester_name, '/');
        if (!p)
            p = tester_name;
        else
            ++p; //pass the last
    }
    else
        p = NULL;

    return p;
}

//given the current OS, test if t1 and t2 are links to the same tester
//sometimes a teser has an alias (e.g. s7275 and infin are the same)
BOOL is_same_tester(const char *ltx_os, const char *t1, const char *t2)
{
    char tpath1[PATH_MAX] = "";
    char tpath2[PATH_MAX] = "";

    sprintf(tpath1, "%s/testers/%s", ltx_os, t1);
    sprintf(tpath2, "%s/testers/%s", ltx_os, t2);

    //assume the path exists, read the link
    char realpath1[PATH_MAX] = "";
    char realpath2[PATH_MAX] = "";
    readlink(tpath1, realpath1, PATH_MAX);
    readlink(tpath2, realpath2, PATH_MAX);

    if (*realpath1 && *realpath2 && strcmp(realpath1, realpath2) == 0)
        return TRUE;
    else
        return FALSE;
}

//same as above but if it's not connected with a real tester, return the user's default sim
void DefaultSimTesterName(char *tester_name)
{
    static char st_name[MAXPATHLEN] = ""; //the return sim/tester name
    static BOOL done = FALSE;

    if (done)
    {
        strcpy(tester_name, st_name);
        return;
    }
    else
        done = TRUE;
    
    //try default tester name
    const char *tester = DefaultTesterName();
    if (tester)
    {
        strcpy(st_name, tester);
        strcpy(tester_name, tester);
        return;
    }

    //get user name
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *upasswd = NULL;

    rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &upasswd);
    if (upasswd)
        sprintf(st_name, "%s_sim", upasswd->pw_name);
    else
        sprintf(st_name, "%s_sim", "something_is_wrong"); //this will not happen

    strcpy(tester_name, st_name);
    return;
}
        
        
//Given a tester/simulator name, return it's full path, see the comments inside
//code for explaination
const char *GetTesterDir(const char *tester_name)
{
    static char tester_dir[MAXPATHLEN] = "";

    // Full tester path check for unit_tests
    if (tester_name != NULL || tester_name[0] == '/') 
    {
        int has_access = !access(tester_name, R_OK);
        if (has_access)
        {
            std::string pwrup = std::string(tester_name) + "/" + "pwrup";
            has_access = !access(pwrup.c_str(), R_OK);
            if (has_access)
                return tester_name;
        }
        
    }

    char default_name[MAXPATHLEN];
    bool use_default_tester = false;
    if (!tester_name) {
        DefaultSimTesterName((char*)tester_name); //use default
	use_default_tester = true;
    }
    else {
	    DefaultSimTesterName(default_name);
	if (strcmp(tester_name, default_name) == 0)
	    use_default_tester = true;
    }
    //first check the default tester dir, for a tester and started simulator, this should be there
    sprintf(tester_dir, "/opt/ltx/testers/%s", tester_name);
    int no_access = access(tester_dir, R_OK);
    if (no_access) //can't access
    {
        BOOL sim = (strstr(tester_name, "_sim") != NULL); //is sim?
        if (sim)
        {
            char buf_passw[1024];
            int rc;
            struct passwd password;
            struct passwd *upasswd = NULL;

            rc = getpwuid_r(getuid(), &password, buf_passw, 1024, &upasswd);

            if (upasswd)
            {
                sprintf(tester_dir, "%s/synchro_sim/%s", upasswd->pw_dir, tester_name);
                no_access = access(tester_dir, R_OK);
                if (no_access)
                {
		    if (false == use_default_tester)  // restart_tester will create a default tester so don't print error.
			fprintf(stderr, "Error: you currently don't have a simulator called '%s'\n", tester_dir);
                    return NULL;
                }
            }
            else
            {
                fprintf(stderr, "Error: can't get your account information. getpwuid() failed!\n");
                return NULL; //should not happen
            }
        }
        else
        {
            //real tester, has to be an error
            fprintf(stderr, "Error: tester '%s' does not exist!\n", tester_name);
            return NULL;
        }
    }

    //if we get here, tester_dir is the answer
    return tester_dir;
}
                
    

//Given a tester/simulator name, return the owner information,
//application: this can be called by the 'ltx' processes to figure out the real owner of the
//tester/simulator
void GetSimTesterOwner(const char *tester_name, char* sim_owner)
{
    //safe guard
    if (!tester_name)
        return;
    
    char tester_dir[MAXPATHLEN] = "";

    //first check the default tester dir, for a tester and started simulator, this should be there
    sprintf(tester_dir, "/opt/ltx/testers/%s", tester_name);

    //read the owner information
    struct stat sbuf; //we want to check what the link links to
    if (stat(tester_dir, &sbuf) != 0)
        return; //can not read the link

    //get owner info based on the uid of sbuf
    char buf_passw[1024];
    int rc;
    struct passwd password;
    struct passwd *opw;

    rc = getpwuid_r(sbuf.st_uid, &password, buf_passw, 1024, &opw);
    if (opw == NULL)
    {
        if (rc != 0)
            errno = rc;
        return;
    }
    strcpy(sim_owner, opw->pw_name);
}


//check if the customer cite has the kill tester restriction enabled
BOOL kill_tester_permission_ctrl_enabled()
{
    char permission_file[PATH_MAX] = "";
    sprintf(permission_file, "%s/%s", PERMISSION_FILE_PATH, PERMISSION_FILE_NAME);
    struct stat psts;
    if (stat(permission_file, &psts) == 0)
    {
        //the file needs to be owned by root, and readable by anyone
        if (access(permission_file, R_OK) == 0 && psts.st_uid == ROOT_UID)
            return TRUE;
    }
    return FALSE; //no control
}

//check if the called of this function is allowed to kill tester
//started by another user
BOOL kill_tester_permission_allowed(const char *tester, char **reason)
{
    STS sts;
    //store the reason in a local static char array, so the caller does not need to worry about
    //memory allocation or free and we still allow pass NULL as the default
    static char info[256] = ""; 

    //setup return pointer
    if (reason)
        *reason = (char *)info;
    
    BOOL allowed = TRUE;

    uid_t uid = getuid();
    struct passwd *pwd = NULL;
    char buf_passw[1024];
    int rc;
    struct passwd password;

    char tester_owner[256] = "unknown";

    //check if owner
    TEXT service_file[PATH_MAX] = "";
    const char *ltxHome = getenv("LTXHOME");
    if (!ltxHome)
        ltxHome = getenv("LTX");
    if (!ltxHome)
        ltxHome = "/ltx";
    snprintf(service_file, PATH_MAX,"%s/testers/%s/ports/%s", ltxHome, tester, get_service_name(eDspif, sts)); //use nicif file
    struct stat sfstat;
    if (stat((const char *)service_file, &sfstat) != 0)
    {
        //if the port file is not there, it means either the tester is already stopped, or
        //somehow the tester is in a bad state
        //however, since nicif always restarted by nicmond if terminated prematurely, so although
        //this is not the perfect solution, we can pretty reliablly take this case as tester is stopped
        if (reason)
        {
            //check nicmond process existance
            int found_nicmond = 0;
            char owner[100] = ""; //record owner of tester
            /* I decided to comment the checking for nicmond code out because it's problematic,
               nicmond exists or not does not really tell me if the tester is killed already, or is being
               killed, or is in a bad state, we can not tell
            char cmd[256] = "/bin/ps -elf | /bin/grep nicmond | /bin/grep -v grep";
            FILE *pp = popen(cmd, "r");
            if (pp)
            {
                char result[256] = "";
                char *p = NULL; //general walking pointer
                while (fgets(result, 256, pp))
                {
                    if (result[strlen(result)-1] == '\n')
                        result[strlen(result)-1] = '\0';
                    if (*result)
                    {
                        //match "nicmond" " -t" "testername" in order
                        if ((p = strstr(result, " nicmond")) && (p = strstr(p, " -t ")) && (p = strstr(p, tester)))
                        {
                            //found it
                            found_nicmond = 1;
                            //get owner, toknize result, since we don't need it anymore, it's ok to use it directly
                            strtok(result, " \t"); //tokenize the result string, get the third one (process owner name)
                            strtok(NULL, " \t"); //sckip the firt two tokens (F/S)
                            strcpy(owner, strtok(NULL, " \t")); 
                            break;
                        }
                    }
                }
                pclose(pp);
            }*/

            if (found_nicmond) //currently this is always false
            {
                //note: since nicif terminates before nicmond (nicmond asks all children processes to dies first),
                //this could also mean the tester is being killed
                sprintf(info, "TesterOwner=%s Reason=tester_state_bad",
                        *owner ? owner : "unknown"); //nicmond is running, assume bad state
            }
            else
            {
                strcpy(info, "TesterOwner=N/A Reason=tester_stopping_or_stopped");
            }
        }
        return allowed; //file does not exist, assume allowed
    }
    else
    {
        struct passwd *pwd;
        rc = getpwuid_r(sfstat.st_uid, &password, buf_passw, 1024, &pwd); //get tester owner information
        if (pwd == NULL)
        {
            if (rc != 0)
                errno = rc;
            return (!allowed);
        }

        if (pwd && pwd->pw_name && *(pwd->pw_name))
            strcpy (tester_owner, pwd->pw_name); // must save, or subsequent calls to getpwuid will overwrite
        if (sfstat.st_uid == uid) //the owner is always allowed
        {
            if (reason)
            {
                sprintf(info, "TesterOwner=%s Reason=owner_always_allowed", tester_owner);
            }
            return allowed;
        }
        else if (uid == 0) //root kill tester is always allowed
        {
            if (reason)
            {
                sprintf(info, "TesterOwner=%s Reason=root_always_allowed", tester_owner);
            }
            return allowed;
        }
    }

    //not owner and not root, check permission control
    char permission_file[PATH_MAX] = "";
    sprintf(permission_file, "%s/%s", PERMISSION_FILE_PATH, PERMISSION_FILE_NAME);
    //first check if it exist, then check if user is allowed
    FILE *fp = fopen(permission_file, "r");
    if (fp)
    {
        //we require the file to be owned by 'root'
        //compare the uid with 'root' uid, or compare user name with 'root'
        allowed = FALSE; //set default to be FALSE here
        struct stat fs;
        fstat(fileno(fp), &fs);
        //root uid is 0
        if (fs.st_uid != ROOT_UID)
        {
            //exits and not owned by 'root', deny permission
            if (reason)
            {
                sprintf(info, "TesterOwner=%s Reason=restrictions_file_not_root_owned", tester_owner);
            }
            return FALSE;
        }
        
        //exists and can read, check user
        char line[256] = "";
        //get user info
        struct passwd *pw;
        rc = getpwuid_r(uid, &password, buf_passw, 1024, &pw); //get tester owner information
        if (pw == NULL)
        {
            if (rc != 0)
                errno = rc;
            return (!allowed);
        }
        const char *user = (pw && pw->pw_name) ? pw->pw_name : "ltx"; //default 'ltx', which shouldn't happen
        while (!feof(fp))
        {
            fgets(line, 256, fp);
            if (line[strlen(line) - 1] == '\n')
                line[strlen(line) - 1] = '\0'; //convert newline into terminator char
            if (strcmp(line, user) == 0)
            {
                //allowed
                allowed = TRUE;
                break;
            }
        }

        if (reason)
        {
            if (allowed)
                sprintf(info, "TesterOwner=%s Reason=user_in_restrictions_file", tester_owner);
            else
                sprintf(info, "TesterOwner=%s Reason=user_not_in_restrictions_file", tester_owner);
        }
            
        fclose(fp);
    }
    else
    {
        //permission file is not readable by user - either does not exist or read permission is not allowed
        //note in all cases the errno will be EACCESS, there's no way to tell which is the case
        //note: allowed is still TRUE here. 
        if (reason)
        {
            sprintf(info, "TesterOwner=%s Reason=restrictions_file_missing_or_unreadable", tester_owner);
        }
    }

    return allowed;
}

// if there is not a TestCellIdentity.xml file in the sys directory under the NIC directory,
// // then create it by copying the default TestCellIdentity.xml file from the build target (customer/SiteConfig directory)
// // and then edit it to add unique numbers for the default identifiers using boost::uuid to get unique numbers. 

static void setEntryValue(xmlXPathObjectPtr obj, const char* entryName, const char* value)
{
    if(xmlXPathNodeSetIsEmpty(obj->nodesetval))
        return;

    for (int i=0; i < obj->nodesetval->nodeNr; i++)
    {
        xmlNodePtr node = obj->nodesetval->nodeTab[i];

        if (!xmlStrcmp(node->name, (const xmlChar *)"entry"))
        {
            xmlChar *name = xmlGetProp(node, (const xmlChar *)"name");
            if (!xmlStrcmp(name, (const xmlChar *)entryName))
            {
                xmlFree(name);
                xmlNodeSetContent(node, (const xmlChar *)value);
                return;
            }
            xmlFree(name);
        }
    }
}

static std::string utl_unit_test_identity_path;

void set_unit_test_TestCellIdentity_path(const char *path)
{
    if (path == NULL)
        utl_unit_test_identity_path = "";
    utl_unit_test_identity_path = path;
}

const char* pathToTestCellIdentityXml()
{
    if (utl_unit_test_identity_path.size() > 0)
        return utl_unit_test_identity_path.c_str();
    const char* testerDir  = NULL;
    static char path[MAXPATHLEN] = "";
    char *tester_name = getenv("LTX_TESTER");
    if (tester_name == NULL) {
        char def_tester_path[MAXPATHLEN];
        DefaultSimTesterName(def_tester_path);
        if (!(testerDir = GetTesterDir(def_tester_path)))
            return NULL;
    }
    else {
        if (!(testerDir = GetTesterDir(tester_name)))
            return NULL;
    }

    snprintf(path, MAXPATHLEN, "%s/sys/TestCellIdentity.xml", testerDir);
    return path;
}

bool checkTestCellIdentityXml()
{
    const char* testerDir     = NULL;
    const char* fullFileName  = NULL;
    std::string srcFileName;

    xmlDocPtr doc               = NULL;
    xmlXPathContextPtr context  = NULL;
    xmlXPathObjectPtr  identity = NULL;

    fullFileName = pathToTestCellIdentityXml();
    if (fullFileName == NULL)
        return false;		// do not proceed. This says the default simulator is not there.

    // if file exists then do nothing
    if (access(fullFileName, R_OK) == 0)
        return true;

    // copying the default TestCellIdentity.xml file from the build target (customer/SiteConfig directory)
    LTXC::Cosmos::BaseException::defineProductName("UNISON");
    std::string custDir(LTXC::Cosmos::EnvAccess::getStr("CUSTOMER_DIR","/ltx"));
    srcFileName = custDir+"/SiteConfig/sys/TestCellIdentity.xml";

    try {
        boost::filesystem::copy_file(srcFileName, fullFileName, boost::filesystem::copy_options::overwrite_existing);
    }
    catch(boost::filesystem::filesystem_error const & e) {
        return false;
    }
        
    if (!(doc = xmlParseFile(fullFileName)))
        return false;

    if (!(context = xmlXPathNewContext(doc)))
        return false;

    if (!(identity = xmlXPathEvalExpression((xmlChar*)"/root/identity/entry", context)))
        return false;

    boost::uuids::random_generator generator;
    boost::uuids::uuid uuid_1 = generator();
    boost::uuids::uuid uuid_2 = generator();
    boost::uuids::uuid uuid_3 = generator();

    setEntryValue(identity, "CELL_ID",     boost::uuids::to_string(uuid_1).c_str());
    setEntryValue(identity, "CELL_NAME",     boost::uuids::to_string(uuid_1).c_str());
    setEntryValue(identity, "FLOOR_ID",   boost::uuids::to_string(uuid_2).c_str());
    setEntryValue(identity, "FACILITY_ID", boost::uuids::to_string(uuid_3).c_str());

    xmlXPathFreeObject(identity);
    xmlXPathFreeContext(context);

    try {
        boost::filesystem::remove(fullFileName);
    }
    catch(boost::filesystem::filesystem_error const & e) {
        // do not care if it fails
    }
    xmlSaveFile(fullFileName, doc);

    xmlFreeDoc(doc);
    xmlCleanupParser();
    
    return true;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

