/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include <mutex>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include "ThorCalData.h"
#include <map>

using namespace LTXC;
using namespace std;

namespace {
    // Singleton pattern for thread safety and destruction safety:
    std::recursive_mutex &mtx() {
        static std::recursive_mutex *instance(new std::recursive_mutex);
        return *instance;
    }

    // CalData revision id. Attached to calFile, along with the SW release ID
    // used for calibration.
    const double _CalDataRevision (0.1);
  
    static std::map <int, std::string> & getThorCalTable() {
        static std::map <int, std::string> _thorCalTable;
        return _thorCalTable;
    }
    
    // Find the thor cal table for enclosure # n (one-based), if any.
    // Returns the calfile name for the instance found.
    std::string findThorCalTable(int encNum) {
        std::map<int ,std::string>::iterator it;
        
        it = getThorCalTable().find(encNum);
        if (it != getThorCalTable().end())
            return it->second;
        else 
            return "";
    }
   
    // Insert a cal file name into the table for enclosure N (one-based).
    void insertThorCalTable(int encNum, std::string calFileName) {
        std::map<int ,std::string>::iterator it;
        getThorCalTable()[encNum] = calFileName;
    }

} // end (unnamed) namespace

ThorCalData::ThorCalData(const Core::InstrumentInfo &info,
      std::string calFileName) :
      RFGenericCalData(info, calFileName)
{
    for (unsigned int i=0; i < maxThorSites; i++)
        installedSite[i] = false; // initialize all sites to false
    //std::string enclSerial[maxThorSites]; // initialize all to empty string
    finalizeConstruction();
}

ThorCalData::~ThorCalData()
{
}

ThorCalData &ThorCalData::reference(
      const Core::InstrumentInfo& info, std::string tibSerial,
      std::string encSerial, int encNum, int calMode)
{
    std::lock_guard<std::recursive_mutex> lock(mtx());
    ThorCalData *mycal(dynamic_cast<ThorCalData*>(findCalTable(info.getSlotId())));
    std::string calFileName("ThorCalibration/" + tibSerial + "_" + encSerial + "_SITE_" + std::to_string(encNum));
    if (!mycal)
        mycal = new ThorCalData(info, calFileName);
    else  {
        if (PREVIOUS_CALMODE == calMode)
            calMode = mycal->getCalMode();
    }

#ifdef CHARACTERIZER_DEBUG
        std::cout<<std::endl;
        mycal->displayInfo(std::cout);
        std::cout<<std::endl;
#endif
    
    insertThorCalTable(encNum-1, calFileName);
    mycal->setSerial(encNum-1, encSerial);
    mycal->setInstalled(encNum-1, true);
    return *mycal;
}

void ThorCalData::setSerial(unsigned enclosure, std::string serial)
{
    if (enclosure < maxThorSites && enclosure >= 0)
        enclSerial[enclosure] = serial;
}

const std::string ThorCalData::getSerial(unsigned enclosure) const
{
    if (enclosure < maxThorSites && enclosure >= 0)
        return enclSerial[enclosure];
    return "";
}

bool ThorCalData::isValid() const
{
    // Return true if cal data are valid.  For THOR, this means simply that
    // the cal file is present.
    char *testerName=0;
    if ((testerName=getenv("LTX_TESTER")) == 0) {
        std::ostringstream msg;
        msg << "Environment variable $LTX_TESTER is not defined.  " 
          << __FILE__ << " line " << __LINE__ ;
        COSMOS_THROW(Cosmos::RuntimeError, "", msg.str());
    }
    char inventoryDir[2048];
    sprintf(inventoryDir, "/opt/ltx/testers/%s/calfiles/", testerName);
    if (strlen(inventoryDir) < 1) {
        std::ostringstream msg;
        msg << "Xseries drivers have not been properly intialized." 
          << __FILE__ << " line " << __LINE__ ;
        COSMOS_THROW(Cosmos::RuntimeError, "", msg.str());
    }
    
    for (unsigned i = 0; i < maxThorSites; i++) {
        if (isInstalled(i)) {
            std::string calFileName = inventoryDir + findThorCalTable(i);

            struct stat buf;
            int statval = stat(calFileName.c_str(), &buf);
            if (statval != 0)
                return false;
        }
    }
    return true;
}

void ThorCalData::setInstalled(unsigned enclosure, bool installed)
{
    if (enclosure < maxThorSites)
        installedSite[enclosure] = installed;
    // fail silently if array index is out of bounds
}

const bool ThorCalData::isInstalled(unsigned enclosure) const
{
    if (enclosure < maxThorSites)
        return installedSite[enclosure];
    // fail silently if array index is out of bounds
    return false;
}
