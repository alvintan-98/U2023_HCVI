#include "DLL_Installation.hxx"
#include <sys/stat.h>
#include <unistd.h>

static EV_RefString EVSOTemporaryPath;

//------------------------------------------------------------------------------
EV_RefString DLL_Installation::TEMPDIR4EVSO(bool rmdir)
{
    if (EVSOTemporaryPath.isEmpty())
    {
        if (tr_sp && tr_sp->tester_name && tr_sp->tester_name[0] != '\0')
            EVSOTemporaryPath.sprintf("/tmp/UNSO.%s/", tr_sp->tester_name);
        else
            EVSOTemporaryPath.sprintf("/tmp/UNSO.NoSimulator.%d/", getpid());
    }

    if (!EVSOTemporaryPath.isEmpty())
    {
        if (rmdir && access(EVSOTemporaryPath, F_OK) == 0)
        { // remove directory
            char cmd[128];
            // tmp has a sticky bit(t) to not allow removal by other than the owner
            // even if the directory is open with 0777 and rm gets a permission error.
            // it still deletes files in the directory so just send the message to /dev/null.
            sprintf(cmd, "rm -rf %s >& /dev/null", EVSOTemporaryPath.getSafeString());
            system(cmd);
        }
        if (access(EVSOTemporaryPath, R_OK | X_OK) == -1)
        {
            if (mkdir(EVSOTemporaryPath, 0777) == -1)
                return "";
            chmod(EVSOTemporaryPath, 0777);
        }
    }

    return EVSOTemporaryPath;
} // DLL_Installation::TEMPDIR4EVSO */


//------------------------------------------------------------------------------
const char* DLL_Installation::getTemporaryPath(bool rmdir)
{
    if (EVSOTemporaryPath.isEmpty())
        DLL_Installation::TEMPDIR4EVSO(rmdir);

    return EVSOTemporaryPath.getString();
}

//------------------------------------------------------------------------------
// RETURNS: the string of the linking type
// RECEIVE: the_type - the type of the linking
const char* DLL_Installation::LINK_TYPE_STR(link_type the_type)
{
    switch (the_type)
    {
    case LINK: return "Linking";
    case UNLINK: return "Unlinking";
    }
    return "Unknown";
} // DLL_Installation::LINK_TYPE_STR */
