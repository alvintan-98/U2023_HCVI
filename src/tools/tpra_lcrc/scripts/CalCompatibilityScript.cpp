/*
 * CalCompatibilityScript.cpp
 *
 *  Created on: July 31, 2015
 *      Author: rmancuso
 */

#include <vector>
#include <string>
#include <map>
#include <iostream>
#include <iomanip>
#include <utility>
#include <stdio.h>
#include <algorithm>
#include "util/ltx_trans_path.h"
#include "classlib/release_path.hxx"
#include "tpra/tpra.h"
#include "include/UnisonPlugin.h"
#include "include/UnisonRev.h"
#include "uxi/RevisionCompare.h"

static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");

int main( int argc, const char* argv[] )
{
    // Get default software release name and path
    resolve_release_path();

    std::string currentOS = DefaultSWReleaseName;
    
    /**
     * Compare TPRA releases for incompatible calibration revisions to
     * prevent the user from running with an uncalibrated instrument.
     * If the cal revision of an instrument doesn't match, we need to notify 
     * the user in Engineering Mode, and prevent them from running in Production mode.
     */
    LTXC::Uxi::TpraRevisionCompare compare;

    // CURRENT OS 
    std::vector<std::string> currentPaths = UTL::TPRA::GetCalRevisionPaths(currentOS);
    for (auto itr = currentPaths.begin(); itr != currentPaths.end(); ++itr)
        compare.appendLatestReleaseXMLFile(*itr  + "/calibration_revisions.xml");
    
    // Get listing of all operating systems on the network
    std::vector<std::string> osReleases = UTL::Plugin::GetDirListing("/opt/ltx/releases");
    int dirCount = osReleases.size();
    std::sort(osReleases.begin(), osReleases.end());

    std::cout << "\n\n                  ------TPRA Compatibility Report------             \n" << std::endl;
    std::cout << "Target OS:  " << currentOS << "\n" << std::endl;
    std::cout << "Comparison OS                Incompatible Instruments" << std::endl;
    std::cout << "-------------                ------------------------" << std::endl;

    bool allCompatible = true;
    
    // Loop over the OS releases and run a comparison
    // check on their XML files
    for (int i=0; i < dirCount; ++i)
    {
        // Make sure the OS is an official release and not a daily build
        UTL::UnisonRev unisonRev(osReleases[i].c_str());
        if (unisonRev.Valid())
        {
            // Clear out any previous data
            compare.clearTpraData();

            // Check this OS
            std::vector<std::string> currentPaths = UTL::TPRA::GetCalRevisionPaths(osReleases[i].c_str());
            for (auto itr = currentPaths.begin(); itr != currentPaths.end(); ++itr)
                compare.appendTpraXMLFile(*itr  + "/calibration_revisions.xml");

            // Compare XML files
            auto xmlProblems = compare.compareCalRevisions();

            // Print results to stdout
            std::cout << std::setw(25) << std::left << osReleases[i];
            
            if (xmlProblems.size() != 0)
            {
                allCompatible = false;
                
                std::cout << std::setw(9) << std::right;
                
                for (size_t ii=0; ii < xmlProblems.size(); ++ii)
                {
                    if (ii != 0)
                        std::cout << ", ";
                    std::cout << xmlProblems[ii].incompatibleInstrument;
                }
            }
                
            std::cout << std::endl;
        }
    }

    if (allCompatible)
        std::cout << "\nSUMMARY:  ALL RELEASES HAVE COMPATIBLE INSTRUMENT CAL FILES!\n" << std::endl;
    else
        std::cout << "\nSUMMARY:  *** WARNING -- SOME INCOMPATIBLE OS'S FOUND ***\n" << std::endl;
}
