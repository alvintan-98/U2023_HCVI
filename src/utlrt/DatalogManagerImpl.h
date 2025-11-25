#include "uxi/UxiIf.h"


//-----------------------------------------------------------------------------
//
// This class implements the DatalogManagerServant servant.
//
//-----------------------------------------------------------------------------

class DatalogManagerImpl : public LTXC::Uxi::DatalogManagerServant
{
public:
    virtual std::vector<std::string>            GetDatalogMethods() override;
    virtual void                                SetDatalogFilter(LTXC::Uxi::DatalogFilter Filter) override;
    virtual LTXC::Uxi::DatalogFilter            GetDatalogFilter() override;
    virtual void                                SetScanFailcount(int32_t Failcount) override;
    virtual int32_t                             GetScanFailcount() override;
    virtual void                                SetAfterFailcount(int32_t Failcount) override;
    virtual void                                SetFunctionFailcount(int32_t Failcount) override;
    virtual int32_t                             GetFunctionFailcount() override;
    virtual bool                                GetCollectTestSummaryInfo() override;
    virtual void                                SetCollectTestSummaryInfo(bool CollectSummaryInfo) override;
    
    virtual LTXC::Uxi::DatalogSetup             GetSetup(int32_t index) override;
    virtual void                                SetTestIdFilter(int32_t index, std::string&& Expression) override;
    virtual std::string                         GetTestIdFilter(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode) override;
    virtual void                                SetFileDestination(int32_t index, std::string&& Expression) override;
    virtual std::string                         GetFileDestination(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode) override;
    virtual void                                SetFileFrequency(int32_t index, std::string&& Expression) override;
    virtual std::string                         GetFileFrequency(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode) override;
    virtual void                                SetMethod(int32_t index, std::string&& Expression) override;
    virtual std::string                         GetMethod(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode) override;
    virtual void                                SetSampleFrequency(int32_t index, std::string&& Frequency) override;
    virtual std::string                         GetSampleFrequency(int32_t index) override;
    virtual void                                SetType(int32_t index, LTXC::Uxi::DatalogType Type) override;
    virtual LTXC::Uxi::DatalogType              GetType(int32_t index) override;
    virtual void                                SetAttribute(int32_t index, std::string&& Name, bool Value) override;
    virtual std::vector<LTXC::Uxi::NamedBool>   GetAttributes(int32_t index) override;
    virtual void                                SetMode(int32_t index, LTXC::Uxi::DatalogMode Mode) override;
    virtual LTXC::Uxi::DatalogMode              GetMode(int32_t index) override;
    virtual void                                SetEnable(int32_t index, std::string&& Expression) override;
    virtual std::string                         GetEnable(int32_t index, LTXC::Uxi::DatalogDisplayMode DisplayMode) override;
};

