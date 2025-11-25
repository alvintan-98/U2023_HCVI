#ifndef EVM_CHANMAP_H
#define EVM_CHANMAP_H

#include "EVm_Include.h"
#include <Pgid.hxx>

MSD_FX1_ETIC_API(EV_Pgid EVm_ChannelToPgid(int chan));

MSD_ETIC_API MSD_STATUS EVm_MapDUTPin(const int pin, const ev_SiteNumber site, const int chan);

MSD_ETIC_API MSD_STATUS EVm_SetEnabledSites ( ev_SiteInfo sites);


MSD_ETIC_API MSD_STATUS EVm_SetSiteLoaded ( const ev_SiteNumber siteNum);
MSD_ETIC_API MSD_STATUS EVm_SetLoadedSites ( const ev_SiteInfo sites);


MSD_FX1_ETIC_API(bool msd_is_valid_pin(const EV_Pgid& pin));

MSD_ETIC_API int32 MultiIntToInt(ev_multi_int32& result_multi);
extern int MsdObjectID();
inline int MsdVSegmentID() {return 0;}


#endif //EVM_CHANMAP_H
