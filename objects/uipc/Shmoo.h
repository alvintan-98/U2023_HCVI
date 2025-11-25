#pragma once
#include "Object.h"
#include "client_lib/ShmooInterface.h"
#include "client_lib/Common.h"

namespace UTL { class Shmoo; }
class UNO_Shmoo;

namespace LTXC
{
    namespace ObjectAccess
    {
        class ShmooServantImpl : virtual public LTXC::ObjectAccess::ShmooServant, virtual public ObjectServantImpl
        {
        public:
            ShmooServantImpl(BaseSymbol * ptr);
            virtual ~ShmooServantImpl() {}
            virtual LTXC::ObjectAccess::ObjectData Clone(std::string const &);

            virtual AllShmooData GetData(GetDataContext const &);

            virtual void SetTitle(const std::string &Title);
            virtual void SetComment(const std::string &Comment);
            virtual void SetAxis(uint32_t Index, const LTXC::Uipc::Object &Axis);
            virtual void SetAxis(uint32_t Index, const std::string &Axis);
            virtual void DeleteAxis(int32_t Row);
            virtual void InsertAxis(int32_t Row, const LTXC::Uipc::Object &axis, IndexOption Option);
            virtual void InsertAxis(int32_t Row, const std::string &axis, IndexOption Option);
            virtual void SwapAxes(int32_t Row1, int32_t Row2);
            virtual void MoveAxis(int32_t FromRow, int32_t ToRow, IndexOption Option);
            virtual void SetExecType(LTXC::ObjectAccess::ShmooExecType ExecType);
            virtual void SetTestGroup(const std::string &GroupName);
            virtual void SetShmooByPin(bool PinMode);
            virtual void SetAlgorithm(const std::string &Algorithm);
            virtual void SetFormatter(const std::string &Formatter);
            virtual void Execute(const LTXC::Uipc::Object &cb, uint32_t loops);
            virtual void Execute(const LTXC::Uipc::Object &cb, const std::vector<LTXC::ObjectAccess::Point> &points);
            virtual void Restore();
            virtual void Cleanup();
            virtual LTXC::ObjectAccess::ObjectData Zoom(const LTXC::ObjectAccess::Point &min, const LTXC::ObjectAccess::Point &max);

            UTL::Shmoo & get();

            UNO_Shmoo * getUNO_Shmoo();

            std::vector<LTXC::ObjectAccess::ObjectData> GetAxes();
            void expandChildren(ObjectData &);
        };
    }
}
