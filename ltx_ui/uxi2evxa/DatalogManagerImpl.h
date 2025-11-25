#include "uxi/idl/UxiIf.h"
// #include <vector>

//-----------------------------------------------------------------------------
//
// This class implements the DatalogManagerImpl servant.
//
//-----------------------------------------------------------------------------

#define MAX_DATALOG_NUMBER 10

class DatalogManagerImpl : public LTXC::Uxi::DatalogManagerServant
{
public:
    DatalogManagerImpl();
    virtual ~DatalogManagerImpl();

    virtual std::vector<std::string>            GetDatalogMethods() CLASS_MEMBER_OVERRIDE;
    virtual void                                SetDatalogFilter(LTXC::Uxi::DatalogFilter Filter) CLASS_MEMBER_OVERRIDE;
    virtual LTXC::Uxi::DatalogFilter            GetDatalogFilter() CLASS_MEMBER_OVERRIDE;
    virtual void                                SetScanFailcount(int32_t Failcount) CLASS_MEMBER_OVERRIDE;
    virtual int32_t                             GetScanFailcount() CLASS_MEMBER_OVERRIDE;
    virtual void                                SetAfterFailcount(int32_t Failcount) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetFunctionFailcount(int32_t Failcount) CLASS_MEMBER_OVERRIDE;
    virtual int32_t                             GetFunctionFailcount() CLASS_MEMBER_OVERRIDE;
    virtual bool                                GetCollectTestSummaryInfo() CLASS_MEMBER_OVERRIDE;
    virtual void                                SetCollectTestSummaryInfo(bool CollectSummaryInfo) CLASS_MEMBER_OVERRIDE;

    virtual LTXC::Uxi::DatalogSetup             GetSetup(int32_t index) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetTestIdFilter(int32_t index, std::string&& Expression) CLASS_MEMBER_OVERRIDE;
    virtual std::string                         GetTestIdFilter(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetFileDestination(int32_t index, std::string&& Expression) CLASS_MEMBER_OVERRIDE;
    virtual std::string                         GetFileDestination(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetFileFrequency(int32_t index, std::string&& Expression) CLASS_MEMBER_OVERRIDE;
    virtual std::string                         GetFileFrequency(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetMethod(int32_t index, std::string&& /* MethodName*/) CLASS_MEMBER_OVERRIDE;
    virtual std::string                         GetMethod(int32_t index, LTXC::Uxi::DatalogDisplayMode /* DisplayMode*/) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetMode(int32_t index, LTXC::Uxi::DatalogMode /* Mode*/) CLASS_MEMBER_OVERRIDE;
    virtual LTXC::Uxi::DatalogMode              GetMode(int32_t index) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetEnable(int32_t index, std::string&& /* Expression*/) CLASS_MEMBER_OVERRIDE;
    virtual std::string                         GetEnable(int32_t index, LTXC::Uxi::DatalogDisplayMode /* DisplayMode*/) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetSampleFrequency(int32_t index, std::string&& Frequency) CLASS_MEMBER_OVERRIDE;
    virtual std::string                         GetSampleFrequency(int32_t index) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetType(int32_t index, LTXC::Uxi::DatalogType Type) CLASS_MEMBER_OVERRIDE;
    virtual LTXC::Uxi::DatalogType              GetType(int32_t index) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetAttribute(int32_t index, std::string&& Name, bool Value) CLASS_MEMBER_OVERRIDE;
    virtual std::vector<LTXC::Uxi::NamedBool>   GetAttributes(int32_t index) CLASS_MEMBER_OVERRIDE;

private:
};
