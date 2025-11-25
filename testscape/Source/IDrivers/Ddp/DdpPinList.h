#ifndef DDPPINLIST_H
#define DDPPINLIST_H

#ifdef WIN32
#pragma inline_depth( 8 )       // To get the proper recursion on inline functions.
#endif

#include "../../IDrivers/DynamicDigital/Include/DdpCommon.h"
#include "../../IDrivers/DynamicDigital/Include/DpcSys.h"
#include "../../IDrivers/DynamicDigital/Include/DsqSys.h"
#include "DdpSharedData.h"

class IDRIVERS_API VPinMap
{
  friend class VPinList;

public:

// VPinMap::VPinMap - Default constructor (Invokes default mapping)
   VPinMap();

// VPinMap::MapPin - Maps single virtual pin to physical slot, channel and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short pin  - 1-based DUT pin number
//             const short slot - 1-based slot number
//             const short chan - 1-based pin card channel number
//             BOOL  shared     - if the channel is shared, TRUE - can be mapped to a different sites
// Return Value: NONE
// Notes: This fuction flags an error if slot&channel combination is already mapped to a different virtual pin,
//        or if slot is mapped as a virtual unit (see MapPinCard) to a different site.
   static void MapPin ( const short siteNum,
                        const short pinNum,
                        const short slotNum,
                        const short chanNum,
						BOOL shared = FALSE
                      );

// VPinMap::MapPin - Maps single virtual pin to physical slot, channel and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short pin  - 1-based DUT pin number
//             const short slot - 1-based slot number
//             const short chan - 1-based pin card channel number
//             BOOL  shared     - if the channel is shared, TRUE - can be mapped to a different sites
// Return Value: NONE
// Notes: This fuction flags an error if slot&channel combination is already mapped to a different virtual pin,
//        or if slot is mapped as a virtual unit (see MapPinCard) to a different site.
   static void MapPin ( const short pinNum,
                        const short slotNum,
                        const short chanNum,
						BOOL shared = FALSE
                      );

// VPinMap::MapPinCard - Maps single virtual unit to physical slot and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short unit - 1-based DPC unit number
//             const short slot - 1-based slot number
// Return Value: NONE
// Notes: This fuction flags an error if slot is already mapped to a different virtual unit,
//        or if any channel from this slot is mapped as a virtual pin (see MapPin) to a different site.
   static void MapPinCard ( const short siteNum,
                            const short unitNum,
                            const short slotNum
                          );

// VPinMap::MapPinCard - Maps single virtual unit to physical slot and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short unit - 1-based DPC unit number
//             const short slot - 1-based slot number
// Return Value: NONE
// Notes: This fuction flags an error if slot is already mapped to a different virtual unit,
//        or if any channel from this slot is mapped as a virtual pin (see MapPin) to a different site.
   static void MapPinCard ( const short unitNum,
                            const short slotNum
                          );



// VPinMap::Pin - Retrieves single virtual pin by physical slot, channel and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short slot - 1-based slot number
//             const short chan - 1-based pin card channel number
// Return Value:
//             const short - 1-based DUT pin number
// Notes: site parameter can be provided as a pointer to type short, in which case the lookup will be done on all sites
//        and site number (1-based) will be returned along with the virtual pin.
   static const short Pin   ( short * siteNum,
                              const short slotNum,
                              const short chanNum,
							  BOOL shared = FALSE
                            );


// VPinMap::Unit - Retrieves single virtual unit by physical slot and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short slot - 1-based slot number
// Return Value:
//             const short - 1-based unit number
// Notes: site parameter can be provided as a pointer to type short, in which case the lookup will be done on all sites
//        and site number (1-based) will be returned along with the virtual unit.
   static const short Unit ( short * siteNum, 
                             const short slotNum 
                           );

// VPinMap::operator () - Retrieves if single virtual pin is defined in the system.
// Use of operator requires a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short slot - 1-based slot number
// Return Value:
//             const true  - if pin is defined
//             const false - if pin is not defined
   const bool operator () ( const short siteNum,
                            const short pinNum
                          ) const;

// VPinMap::operator () - Retrieves if single virtual pin is defined in the system.
// Use of operator requires a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short slot - 1-based slot number
// Return Value:
//             const true  - if pin is defined
//             const false - if pin is not defined
   const bool operator () ( const short pinNum
                          ) const;



// VPinMap::UnMap - Resets all mapping to default
// This function member is static and does not require a class object.
// Parameters:   NONE
// Return Value: NONE
   static void UnMap ( const bool reMap = true );
   
// VPinMap::EnableSite - Enables the site for use in multi-site applications.
// This function member is static and does not require a class object.
// Parameters:   
//             const short site - 1-based site number
// Return Value: NONE
// Notes: all virtual pins and virtual units used thereafter must be mapped on all enabled sites in order
//        for system to work correctly.
   static void EnableSite   ( const short numSite 
                            );

// VPinMap::DisableSite - Disables the site from use in multi-site applications.
// This function member is static and does not require a class object.
// Parameters:   
//             const short site - 1-based site number
// Return Value: NONE
// Notes: this function will flag an error and do nothing if the site supplied is the last site enabled.
//        this function will reset current site to default if it points to the site to be disabled 
//        (see SetCurrentSite/CurrentSite).
   static void DisableSite  ( const short numSite 
                            );

// VPinMap::IsSiteEnabled - Checks if the site is enabled for use in multi-site applications.
// This function member is static and does not require a class object.
// Parameters:   
//             const short site - 1-based site number
// Return Value: 
//             const true  - the site is enabled
//             const false - the site is disabled
   static const bool IsSiteEnabled ( const short numSite 
                                                 );

// VPinMap::SitesEnabled - Retrieves the total number of sites enabled for use in multi-site applications.
// This function member is static and does not require a class object.
// Parameters: NONE  
// Return Value: 
//             const short - the number of sites enabled
   static const short SitesEnabled ( void );

// VPinMap::MaxSite - Retrieves the number of the highest site enabled for use in multi-site applications.
// This function member is static and does not require a class object.
// Parameters: NONE  
// Return Value: 
//             const short - the number of the highest site enabled.
   static const short MaxSite ( void );

// VPinMap::NumberOfSites - Retrieves the number of the highest site mapped for use in multi-site applications.
// This function member is static and does not require a class object.
// Parameters: NONE  
// Return Value: 
//             const short - the number of the highest site mapped.
//                           return value of zero signifies that nothing was mapped.
   static const short NumberOfSites ( void );

// VPinMap::SetCurrentSite - Sets the site to be used for TMU.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number.
//             const 0          - resets current site to default
// Return Value: NONE
// Notes: by default current site is always pointing to the first site enabled.
//        this function will flag an error if the site specified is not enabled.
   static void SetCurrentSite ( const short numSite 
                              );

// VPinMap::SetCurrentSite - Retrieves the current setting for the site to be used with TMU.
// This function member is static and does not require a class object.
// Parameters:   NONE
// Return Value: 
//             const short site - 1-based site number.
// Notes: by default (if SetCurrentSite was never called or called with 0) current site is pointing
//        to the first site enabled.
   static const short CurrentSite ( void );

// VPinMap::MapHVDP - Maps single HVDP to DPC.
// This function member is static and does not require a class object.
// Parameters:
//             const short DPC  - 1-based DPC slot number
//             const short HVDP - 1-based HVDP slot number
// Return Value: NONE
   static void  MapHVDP    ( const short numDPC, 
                             const short numHVDP 
                           );


   static void ConnectHVDP ( const short site, const short pin );
   static void ConnectHVDP ( const short pin );
   static void DisconnectHVDP ( const short site, const short pin );
   static void DisconnectHVDP ( const short pin );

// VPinMap::GetLastError - Retrives last flagged error.
// This function member is static and does not require a class object.
// Parameters: NONE
// Return Value:
//             unsigned int - last error flagged.
// Notes: this function resets an error status after been called.
   static unsigned int GetLastError ();

// VPinMap::slot - Retrieves single physical slot corresponding to virtual pin and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short pin  - 1-based virtual pin number
// Return Value:
//             const short - 1-based slot number
   static const short slot ( const short siteNum,
                             const short pinNum
                           );

// VPinMap::slot - Retrieves single physical slot corresponding to virtual pin and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short pin  - 1-based virtual pin number
// Return Value:
//             const short - 1-based slot number
   static const short slot ( const short pinNum
                           );

// VPinMap::chan - Retrieves single physical channel corresponding to virtual pin and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short pin  - 1-based virtual pin number
// Return Value:
//             const short - 1-based channel number
   static const short chan ( const short siteNum,
                             const short pinNum
                           );

// VPinMap::chan - Retrieves single physical channel corresponding to virtual pin and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short pin  - 1-based virtual pin number
// Return Value:
//             const short - 1-based channel number
   static const short chan ( const short pinNum
                           );

// VPinMap::shared - Retrieves shared status corresponding to virtual pin and site.
// This function member is static and does not require a class object.
// Parameters:
//             const short site - 1-based site number (optional)
//             const short pin  - 1-based virtual pin number
// Return Value:
//             const BOOL - shared status
   static const BOOL shared ( const short siteNum,
                             const short pinNum
                           );


// VPinMap::GetDefaultPin - Retrieves single physical slot and channel corresponding to the default mapping of
//                          the virtual pin.
// This function member is static and does not require a class object.
// Parameters:
//             const short pin  - 1-based virtual pin number
//             short * slot     - returns 1-based slot number
//             short * chan     - returns 1-based channel number
// Return Value: NONE
// Notes: default mapping is hardwared in the digital system and applies only to site 1.
   static void GetDefaultPin ( const short pinNum, 
                               short * slotNum,
                               short * chanNum 
                             );

// VPinMap::GetDefaultPin - Retrieves single physical slot and channel corresponding to the default mapping of
//                          the virtual pin.
// This function member is static and does not require a class object.
// Parameters:
//             const short pin  - 1-based virtual pin number
//             short * slot     - returns 1-based slot number
//             short * chan     - returns 1-based channel number
// Return Value: NONE
// Notes: default mapping is hardwared in the digital system and applies only to site 1.
   static void GetDefaultPin ( short * pinNum,
                               const short slotNum,
                               const short chanNum
                             );

// VPinMap::GetDefaultPin - Retrieves single virtual unit corresponding to the default mapping of
//                          the physical slot.
// This function member is static and does not require a class object.
// Parameters:
//             short * unit     - returns 1-based virtual unit number
//             const short slot - 1-based slot number
// Return Value: NONE
// Notes: default mapping is hardwared in the digital system and applies only to site 1.
   static void GetDefaultUnit ( short * unitNum, 
                                const short slotNum 
                              );

   static void SetSharedMemoryPtr( void * ptr );
   static void InitSharedMemory();

   // replace current mapping with default for the current tester type
   static void MapDefault ( void ); 

   // initialize data.pinMapDefault depending on the tester type 
   static void InitDefaultMapping ( void ); 
private:
   static void InitDefaultMappingCx ( void );
   static void InitDefaultMappingCobra ( void );
   static void InitDefaultMappingAMX ( void );
   static void InitDefaultMappingDMX ( void );
   static void InitDefaultMappingMX20C ( void );
   static void MapDefaultHVDP( SYS_TYPE sysType ); 
   /*
   static void MapDefaultHVDPCx( void ); 
   static void MapDefaultHVDPDMX( void ); 
   static void MapDefaultHVDPAMX( void ); 
   static void MapDefaultHVDPCobra( void );
   */
   static bool InitStatus;
   static bool InMapping;

   static PinMapData data;
};

class IDRIVERS_API VPinList
{
public:
   
// Copy constructor
   VPinList ( const VPinList &a );

// Creates pin list out of the string.
// If string contains .chmap name the multisite notation will be applied.
// Otherwise, if string consists of numbers, no multisite notations will be applied.
   VPinList ( const char * channelMap );

//   VPinList ( const short n, const short * a );

   // Creates a virtual list from unit to traverse it thru the sites.
   // NOTE: Site information is read at the time of creation. Any change thereafter will be ignored.
   VPinList ( const short unit );
   
   ~VPinList ();
   
   
   const short operator () ( void ) const;
   const VPinList &operator ++ ( void );
   const VPinList &operator -- ( void );
   const VPinList &operator ++ ( int );
   const VPinList &operator -- ( int );
   const short operator & ( void ) const;
   operator bool ( void ) const;
   const VPinList &operator = (const VPinList &a);

   const VPinList &EndList ( void );
   const VPinList &OneSite ( void );

   const short GetPos ( void ) const;

   DpcSys * Dpc() const;

   DsqSys * Dsq() const;

   int GetCage() const;

   const unsigned int Size ( void ) const;
   
// Resets current value to the first pin in the sequence
   void Reset ( void );

   short slot;
   short chan;
   short site;

   char cageStr[8];


protected:
// Default constructor. Should NOT be used.
   VPinList (); 

private:
   bool MultiSite;
   bool PhysicalList;

   short * fullPinList;
   short allPins;
   short * pinList;
   short numPins;
   
   short currentPin;
   short currentSite;
   
   static VPinMap pinMap;
};

#endif
