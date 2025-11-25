#ifndef __EVE_MSDDEBUGSUPPORT_HXX_
#define __EVE_MSDDEBUGSUPPORT_HXX_

    
#include <etic/BaseEtic.hxx>
#include <etic/EVe_Utilities.hxx>
#include <Multisite.hxx>
#include <Pgid.hxx>
#include <mtplib/mtp_endian.hxx>
#include <Vx6_Attr.hxx>

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx>
#endif


#if !TPA


#endif /* !TPA */

#if defined (TPA)

struct evD_register_seg_storage_t {
    reg_names reg;
    int32 value[ev_MaxSegment];
};

#endif

#endif /* __EVE_MSDDEBUGSUPPORT_HXX_ */
