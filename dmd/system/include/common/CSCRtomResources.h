#ifndef  _CSC_DMD_RTOM_RESOURCES_H_

#include <string>

namespace CSC {
namespace DMD {

const std::string RESDEF_FILE      = "/resource.dat";   //    file name for resdef information
const float       RESDEF_VER       = 1.0;               //    file version for resdef information
const std::string SIGMAP_FILE      = "/sigmap.dat";     //    file name for sigmap information
const float       SIGMAP_VER       = 1.0;               //    file version for sigmap information
const std::string SIGINFO_FILE     = "/signals.dat";    //    file name for signal information
const float       SIGINFO_VER      = 1.0;               //    file version for signal information
const std::string RESMAP_FILE      = "/resmap.dat";     //    file name for resmap information
const float       RESMAP_VER       = 1.0;               //    file version for resmap information
const std::string PATDB_FILE       = "/pattern.dat";    //    file name for pattern information
const float       PATDB_VER        = 1.0;               //    file version for pattern information

const std::string TIMINGDB_FILE    = "/timing.dat";     //    file name for timing information
const float       TIMINGDB_VER1     = 1.0;               //    file version for timing information
const float       TIMINGDB_VER2     = 2.0;               //    file version for correct supporting 1.5.2 dsc -FI1 in 2.0.0
const float       TIMINGDB_VER     = TIMINGDB_VER2;


const std::string DCLEVELSDB_FILE  = "/dcLevels.dat";   //    file name for DCLevels information
const float       DCLEVELSDB_VER   = 1.0;               //    file version for DCLevels information
const std::string PINPMUDB_FILE    = "/pinPmu.dat";     //    file name for PinPmu information.
const std::string PINPMUDB_VER    = "1.0";     //    file version for PinPmu information.
const std::string DPSDB_FILE    = "/dps.dat";     //    file name for DPS information.
const std::string DPSDB_VER    = "1.0";     //    file version for DPS information.
const std::string VISDB_FILE    = "/vis.dat";     //    file name for VIS information.
const std::string VISDB_VER    = "1.0";     //    file version for vis information.
const std::string HDVIDB_FILE    = "/hdvi.dat";     //    file name for HDVI information.
const std::string HDVIDB_VER    = "1.0";     //    file version for hdvi information.
const std::string SPECDB_FILE      = "/spec.dat";       //    file name spec database info.
const float       SPECDB_VER       = 1.0;               //    file version spec database info.
const std::string PATEXEC_FILE     = "/patExec.dat";    //    file name for patternExec info.
const float       PATEXEC_VER      = 1.0;               //    file version for patternExec info.
const std::string TIMINGPATEXEC_FILE= "/timingPatExec.dat";    //    file name for timing block name and patternExec info.
const float       TIMINGPATEXEC_VER= 1.0;               //    file version for patternExec info.
const std::string APGPATDB_FILE    = "/apgPatData.dat"; //    file name for apg pattern info.
const float       APGPATDB_VER     = 1.0;               //    file version for apg pattern info.
const std::string SEQBUF_FILE      = "/seqbuf.dat";     //    file name for sequencer buffer
const float       SEQBUF_VER       = 1.0;               //    file version for sequencer buffer
const std::string RTOMVER_FILE     = "/version.dat";    //    file name for RTOM version info.
const float       RTOMXMLFORMAT_VER= 1.0;               //    file version for XML-based RTOM format.
const float       RTOMFORMAT_VER20 = 2.0;               //    file version for RTOM format version 2.0.
const float       RTOMFORMAT_VER21 = 2.1;               //    file version for RTOM format version 2.1.
const float       RTOMFORMAT_VER22 = 2.2;               //    file version for RTOM format version 2.2.
const float       RTOMFORMAT_VER23 = 2.3;               //    file version for RTOM format version 2.3.
const float       RTOMFORMAT_VER24 = 2.4;               //    file version for RTOM format version 2.4.
const float       RTOMFORMAT_VER25 = 2.5;               //    file version for RTOM format version 2.5 (add DCM serialization into CSCPT_Pattern and CSCPT_PatternManager).
const float       RTOMFORMAT_VER26 = 2.6;               //    file version for RTOM format version 2.6. Add additional APG patterns (m_mapApgPatterns) in CSCPT_Pattern
const float       RTOMFORMAT_VER27 = 2.7;               //    file version for RTOM format version 2.7. Add DSM pattern positions into CSCPT_Pattern
//    The version format should follow this coding VVVSSS.RRRPPP (Version, Subversion, Revision, Patch) 
const float       RTOMFORMAT_REL_2_0_2 = 2000.002;      //    for software release v2.0.2 
const float       RTOMFORMAT_REL_2_1_0 = 2001.000;      //    for software release v2.1.0 
//    current version of the RTOM. Should be always the last one. Don't use this value in comparison expresions because it changes.
const float       RTOMFORMAT_VER   = RTOMFORMAT_REL_2_1_0;
const std::string IDLE_WFT_NAME_OLD = "DMD_IDLE_WFT";

} // namespace CSC
} // namespace DMD

#define   _CSC_DMD_RTOM_RESOURCES_H_
#endif // _CSC_DMD_RTOM_RESOURCES_H_
