#ifndef _CORE_TESTERBUS_INSTRUMENTPOGOMAP_H_
#define _CORE_TESTERBUS_INSTRUMENTPOGOMAP_H_
/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * InstrumentTransitionMap provides a connection translation interface
 *  between:
 *     User Test program loadboard map file
 *       and
 *     Instrument ResourceItems:  (channels / pins / ... )
 *
 *     Accounting for the Physical interface implace on the system.
 *     The mechanism is designed to be extenable to allow user defined 
 *      translation to also be supported (in theory, **needs code to support this**).
 *
 *  A PogoMap is required by each instrument.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include <string>
#include <vector>

namespace LTXC
{
	namespace Core {
		class InstrumentInfo;
		class ResourceItem;

		class InstrumentPogoMap {
		public:

			// SurfaceType is used to define the loadboard interface surface type.
			//  Mating a loadboard / system with a mismatch in surface types
			//  will typical result in physical damage to the Hw interface surface.
			//  The Surface type is defined in the case the SW has a chance to 
			//   validate a loadboard prior to full physical mating and stop the 
			//   destructive mating process.
			typedef enum {
				PLANAR_SURFACE    = 0,
				HICURRENT_SURFACE = 1,
				RF16_SURFACE      = 2,
				RF32_SURFACE      = 3,
				UNDEFINED_SURFACE } SurfaceType;

			virtual bool isSurfaceCompatible(SurfaceType loadboardSurface) const {
				return _surfaceType == loadboardSurface;
			}
			SurfaceType getSurfaceType() const { return _surfaceType; }
			static const std::string &surfaceName(SurfaceType);

			virtual ~InstrumentPogoMap();

			virtual const ResourceItem *findResourceItem(const std::string&) const =0;
			virtual std::string getPogo(const ResourceItem&) const =0;
			typedef std::vector<std::string> PogoList;
			virtual PogoList listPogos() const =0;			
			virtual void print(std::ostream &str) const =0;

		protected:
			// Only instantiable by sub-classing interfaces.
			InstrumentPogoMap(SurfaceType, const InstrumentInfo&);

			const InstrumentInfo &_instrInfo;
			const SurfaceType     _surfaceType;

		private: // Disallow copies of any kind.
			InstrumentPogoMap(const InstrumentPogoMap&);
			InstrumentPogoMap &operator=(const InstrumentPogoMap&);
		};
	}
}

#endif //_CORE_TESTERBUS_INSTRUMENTPOGOMAP_H_
