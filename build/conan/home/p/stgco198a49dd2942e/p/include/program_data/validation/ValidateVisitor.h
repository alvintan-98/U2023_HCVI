#include "program_data/validation/ProgramDataValidation.h"
#include "program_data/Visitor.h"

namespace stgcore { namespace ProgramData {
    class Store;

    class ValidateVisitor : public ConstVisitor
    {
    public:
        ValidateVisitor() {}
        virtual ~ValidateVisitor() override {}

        virtual void visit(BaseObject const& object) override;
        virtual void visit(AdapterBoard const& object) override;
        virtual void visit(AliasMap const& object) override;
        virtual void visit(ApplicationLibrary const& object) override;
        virtual void visit(Axis const& object) override;
        virtual void visit(Bin const& object) override;
        virtual void visit(BinMap const& object) override;
        virtual void visit(Breakpoint const& object) override;
        virtual void visit(Calibration const& object) override;
        virtual void visit(ConcurrentTestGroup const& object) override;
        virtual void visit(DeviceSetup const& object) override;
        virtual void visit(ExternalInterface const& object) override;
        virtual void visit(ExternalReference const& object) override;
        virtual void visit(Flow const& object) override;
        virtual void visit(FlowNode const& object) override;
        virtual void visit(FormatSet const& object) override;
        virtual void visit(FunctionCall const& object) override;
        virtual void visit(GraphicalDebug const& object) override;
        virtual void visit(ImmediateMode const& object) override;
        virtual void visit(Levels const& object) override;
        virtual void visit(LimitTable const& object) override;
        virtual void visit(Margin const& object) override;
        virtual void visit(Mask const& object) override;
        virtual void visit(MemoryBitMap const& object) override;
        virtual void visit(MemoryDescriptor const& object) override;
        virtual void visit(MTDPattern const& object) override;
        virtual void visit(OperatorVariable const& object) override;
        virtual void visit(Pattern const& object) override;
        virtual void visit(PatternDebug const& object) override;
        virtual void visit(PatternSetup const& object) override;
        virtual void visit(PinGroup const& object) override;
        virtual void visit(PinState const& object) override;
        virtual void visit(PinType const& object) override;
        virtual void visit(Shmoo const& object) override;
        virtual void visit(Spec const& object) override;
        virtual void visit(SubFlow const& object) override;
        virtual void visit(SuspendState const& object) override;
        virtual void visit(SyncTable const& object) override;
        virtual void visit(TestGroup const& object) override;
        virtual void visit(TestProgram const& object) override;
        virtual void visit(WaferDescriptor const& object) override;
        virtual void visit(WaveformCapture const& object) override;
        virtual void visit(WaveformTable const& object) override;

        ValidateResults              results;
        std::string                  context;
        std::shared_ptr<Store const> store;
    };

}}