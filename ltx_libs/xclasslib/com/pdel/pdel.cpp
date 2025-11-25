//
// Revision History
// ~~~~~~~~~~~~~~~~
// 29-dec-94    sherryl Deletes multiple properties.
//                      Added help, now prints "no such property" if not a property.
// 05-17-94     alski   Changed from the use of cout to printf since it cuts
//                      the binary size down by 2 thirds.
// ??-??-??     judd    Created.

#include <stdlib.h>
#include <stdio.h>
#include <Xm/Xm.h>

#include "include/context.hxx"

TEXT *usage = (TEXT *) "\
\nUsage: %s [-h[elp], -?] <property name> ...\
\nDelete given X properties or give this help message.\
\n";


int main (int argc, char *argv[])
{

  // If the first argument is -h, -help or -? give help and exit
    if ( argc == 1 || !strcmp(argv[1], "-help") || !strcmp(argv[1], "-h") ||
            !strcmp(argv[1], "-?"))
        {
        fprintf(stderr, usage, argv[0]);
        exit(0);
        }

    CONTEXT context;

    TEXT * property_name;
    TEXT * property_value;
    for ( int i = 1; i < argc; i++)
        {
        property_name = argv[i];
        context.get_property (property_name, &property_value);

        if (!property_value)
            {
            fprintf(stderr,"%s: no such property\n", property_name);
            continue;
            }
        context.del_property (property_name);
        }

    return (0);
}


