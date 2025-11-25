#pragma once
// ****************************** Unison ***************************************
// Backdoor.h
// Internal structured variable definitions
// ****************************** Unison ***************************************

#include "VarSupport.h"
#include <utl_ObjHdr.h>
#include <BaseObjSupport.h>
#include <ArrSupport.h>
#include "/vobs/vars/include/user/ObjectBase.h"
#include "/vobs/vars/include/templates/Utils.h"
#include <RefSupport.h>
#include <UTLErrorHandlerEnum.hxx>
#include <VarExtSupport.h>
#include "/vobs/vars/include/user/UnisonGlobals.h"
#include <list>
#include <vector>
#include <string>
#include <sstream>
#include <cosmlib/thread_support/AtomicCounter.h>

// ***************************************************************************** 
#include "templates/ExtendedData.h"
#include "templates/VarSInHdr.h"
#include "VarMutex.h"
#include <mutex>


// ***************************************************************************** 
// utl_BackDoor - back door class is used to cast external variable to internal
// variable. This technique should not be given to anyone that is working in the
// applications domain. The internal class include files along with this file will
// not be shipped with the release. This code can only be used in source that is
// becomes part of the enVision release.

class utl_BackDoor : public UTL::BasicVar {
    public:
        utl_BackDoor(const UTL::BasicVar &ot) : UTL::BasicVar(UTL::SV_TYPE_NONE, UTL::SV_CONFIG_NONE, 0)
        {
            HD = ((utl_BackDoor *)&ot) -> HD;
        }
        utl_BackDoor(const UTL::Object &ot) : UTL::BasicVar(UTL::SV_TYPE_NONE, UTL::SV_CONFIG_NONE, 0)
        {
            HD = ((utl_BackDoor *)&ot) -> HD;
        }
        ~utl_BackDoor()
        {
            HD = UTL::UTL_HDVOID;
        }
        inline utl_BasicVar *GetRawPtr()
        {
            return utl_SVHdr::GetHdr(HD).RD.GetPtr();
        }
        inline const utl_BasicVar *GetRawPtr() const
        {
            return utl_SVHdr::GetHdr(HD).RD.GetPtr();
        }
        inline utl_BasicVar *GetPtr(UTL::SV_TYPE type, UTL::SV_CONFIG config)
        {
            utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
            if ((hd.RD.Type == type) && (hd.RD.Cfg == config))
                return hd.RD.GetPtr();
            return NULL;
        }
        inline const utl_BasicVar *GetPtr(UTL::SV_TYPE type, UTL::SV_CONFIG config) const
        {
            const utl_SVHdr &hd = utl_SVHdr::GetHdr(HD);
            if ((hd.RD.Type == type) && (hd.RD.Cfg == config))
                return hd.RD.GetPtr();
            return NULL;
        }
        /*inline utl_SVHdr &GetHdr()
        {
            return utl_SVHdr::GetHdr(HD);
        }*/
        inline const utl_SVHdr &GetHdr() const
        {
            return utl_SVHdr::GetHdr(HD);
        }
        inline static bool Setup(UTL::BasicVar &ot, UTL::SV_TYPE type, UTL::SV_CONFIG config)
        {
            utl_SVHdr &hd = utl_SVHdr::GetHdr(((utl_BackDoor *)&ot)->HD);
            if (hd.RD.IsBasic) {
              hd.RD.Type = type;
              hd.RD.Cfg = config;
              if (IsInHeader(type,config))
              {
                  hd.RD.IsInHdr = true;
                  hd.RD.Val().SetVoid(true);
              }
              
              return true;
            }
            return false;
        }
        inline static void SetRefBit(UTL::BasicVar &ot, bool stat)
        {
            utl_SVHdr::GetHdr(((utl_BackDoor *)&ot) -> HD).RD.IsRef = stat;
        }
        inline static void SetSlaveBit(UTL::BasicVar &ot, bool stat)
        {
            utl_SVHdr::GetHdr(((utl_BackDoor *)&ot) -> HD).RD.IsSlave = stat;
        }
        inline static void ForceSmartCopy(UTL::BasicVar &ot)
        {
            const utl_StdHdr & hd = reinterpret_cast<const utl_StdHdr &>(ot);
            if (!hd.RD.IsInHdr)
            {
                utl_BasicVar *ptr = utl_SVHdr::GetHdr(((utl_BackDoor *)&ot) -> HD).RD.GetPtr();
                if ((ptr != NULL) && (ptr -> GetNumCopys() > 1 && ptr -> GetNumRefs() == 0))
                    ((utl_BackDoor *)&ot) -> HD = ptr -> ForceCopy(ptr);
            }
        }
        inline static UTL::BasicVar *GetSlaveVar(UTL::BasicVar &ot, UTL::SITE site)
        {
            utl_BasicVar * ptr = utl_SVHdr::GetHdr(((utl_BackDoor *)&ot) -> HD).RD.GetPtr();
            if (ptr != NULL)
                return ptr -> GetSlaveVar(site);
            return NULL;
        }
        inline static utl_StdHdr *GetHeader(UTL::BasicVar &ot)
        {
                return &(utl_StdHdr::GetHdr(((utl_BackDoor *)&ot) -> HD));
        }
        inline static const utl_StdHdr *GetHeader(const UTL::BasicVar &ot)
        {
                return &(utl_StdHdr::GetHdr(((utl_BackDoor *)&ot) -> HD));
        }
        inline static utl_StdHdr *GetHeader(UTL::Object &ot)
        {
                return &(utl_StdHdr::GetHdr(((utl_BackDoor *)&ot) -> HD));
        }
        inline static const utl_StdHdr *GetHeader(const UTL::Object &ot)
        {
                return &(utl_StdHdr::GetHdr(((utl_BackDoor *)&ot) -> HD));
        }
                // The AssignObject method is dangerous so use it with caution. This is intended
                // for internal software in the Test object interface.
        inline static void AssignObject(UTL::BasicVar &ot, const UTL::Object &obj)
        {
            utl_StdHdr &hd = (utl_StdHdr::GetHdr(((utl_BackDoor *)&ot) -> HD));
            utl_StdHdr &ohd = (utl_StdHdr::GetHdr(((utl_BackDoor *)&obj) -> HD));
            if (hd.IsObject())
                ((UTL::Object *)&ot) -> Clear();
            else
                ot.Clear();
            hd.HD = ohd.HD;                     // assume all the object configuration
            hd.EO.PtrIndex = 0;                 // remove any pointers to internal data
            *((UTL::Object *)&ot) = obj;        // have Object copy internal content
        }
        inline static const UTL::Object *GetObject(const UTL::BasicVar &ot)
        {
            const utl_StdHdr &hd = (utl_StdHdr::GetHdr(((const utl_BackDoor *)&ot) -> HD));
            if (hd.IsObject())
                return ((const UTL::Object *)&ot);
            return NULL;
        }
        inline static UTL::Object *GetObject(UTL::BasicVar &ot)
        {
            utl_StdHdr &hd = (utl_StdHdr::GetHdr(((utl_BackDoor *)&ot) -> HD));
            if (hd.IsObject())
                return ((UTL::Object *)&ot);
            return NULL;
        }
    private:
};

