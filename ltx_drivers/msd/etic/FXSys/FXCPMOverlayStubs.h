#ifndef FXCPMOVERLAYSTUBS_H
#define FXCPMOVERLAYSTUBS_H

#include "EV_Attr.hxx"

extern int32 ev_MSD_AllocCPMOverlayId ();
extern void ev_MSD_DeallocCPMOverlayId (int32 cpm_overlay_id);

extern boolean ev_MSD_CreateCPMOverlay (int32 cpm_overlay_id, int32 first_addr, \
                                        int32 last_addr, EVP_ExecutionMode exec_mode);
extern boolean ev_MSD_RestoreCPMOverlay (int32 cpm_overlay_id);


#endif
