#pragma once
#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions
//------------------------------------------------------------------------------
namespace {

    //--------------------------------------------------------------------------
    // Reused classes
    //--------------------------------------------------------------------------

    class LicenseRestriction
    {
    public:
        LicenseRestriction(int count)
        {
            FILE *fp = fopen("license_restrictions.xml", "w");
            if (fp != NULL) {
                fprintf(fp, "<?xml version=\"1.0\"?>\n");      
                fprintf(fp, "<root>\n");
                fprintf(fp, "  <feature name=\"MIMA\" count=\"%d\"/>\n", count);
                fprintf(fp, "</root>\n");
                fclose(fp);

                // Load the new FNE license restriction file:
                try
                {
                    std::cout << "LicenseRestriction()::LoadLicenseRestrictions()" << std::endl;
                    stgcore::Licensing::LoadLicenseRestrictions("./");                      
                }
                catch(std::exception &e)
                {
                    std::cout << "Exception for LTXC::Licensing::LoadLicenseRestrictions() " << e.what() << std::endl;
                }
            }
        }

        ~LicenseRestriction()
        {
            system("/bin/rm -f license_restrictions.xml");
        }
    };
    
    const char *nullUnaFile=NULL;

}; // end namespace

