#ifndef XS_SYSTEM_SUPPORT_H
#define XS_SYSTEM_SUPPORT_H

// ***************************************************************************** 
// XS_SystemSupport.h
// System support drivers for XS digital.
// ***************************************************************************** 

#ifndef PIN_SUPPORT_H
#include <dev/PinSupport.h>
#endif

// ---------------------------------------------------------------------------

// Forward declarations
class XS_SystemSupport;

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Class XS_SystemSupport
// ---------------------------------------------------------------------------
class XS_SystemSupport {
public:
    // Update the TPA side system LoadedSites based on utl_Sites
    static void UpdateLoadedSites ();
    // Update the TPA side system ActiveSites based on utl_Sites
    static void UpdateActiveSites ();
    // Update the TPA side system PinMap's resources
    static void UpdatePinMap (utl_IPinML &pinML);
    // Update the TPA side for segment context change events
    static void SegmentContextEvent (int event, unsigned int param);
    // Set or Unset the TPA Pin Filter
    static void SetPinFilter (int pgid);
    static void UnsetPinFilter ();
    // Setup Active FlowNodeID and active Calibration ID in TPA code
    static void StartOfFlowNode ();

private:
    XS_SystemSupport ();  // Not supported
    XS_SystemSupport (const XS_SystemSupport &other);  // Not supported
    XS_SystemSupport &operator= (const XS_SystemSupport &other);  // Not supported
}; // class XS_SystemSupport

// ---------------------------------------------------------------------------

#endif // #ifndef XS_SYSTEM_SUPPORT_H
