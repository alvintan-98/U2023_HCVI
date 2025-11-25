#include <util/ltx_trans_path.h>
#include "include/filename.hxx"

int main ()
{

TEXT fullname[256];
STS sts;

uicFile ("sd.if", fullname, sts);
if (!sts.ok())
    printf ("%s\n", sts.msg());
else
    printf ("FOUND %s\n", fullname);

}
