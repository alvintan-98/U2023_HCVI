#pragma once

#include "program_data/Visitor.h"
#include "symtab.hxx"
#include "ErrorMgmt.hxx"
#include <memory>

namespace stgcore { namespace ObjectProcessor {
    struct BaseSymbolLoadVisitor : public ProgramData::ConstVisitor
    {
        virtual ~BaseSymbolLoadVisitor() {}

        virtual void visit(ProgramData::AdapterBoard const&) override;
        virtual void visit(ProgramData::AliasMap const&) override;
        virtual void visit(ProgramData::ApplicationLibrary const&) override;
        virtual void visit(ProgramData::Axis const&) override;
        virtual void visit(ProgramData::Bin const&) override;
        virtual void visit(ProgramData::BinMap const&) override;
        virtual void visit(ProgramData::Breakpoint const&) override;
        virtual void visit(ProgramData::Calibration const&) override;
        virtual void visit(ProgramData::ConcurrentTestGroup const&) override;
        virtual void visit(ProgramData::DeviceSetup const&) override;
        virtual void visit(ProgramData::ExternalInterface const&) override;
        virtual void visit(ProgramData::ExternalReference const&) override;
        virtual void visit(ProgramData::Flow const&) override;
        virtual void visit(ProgramData::FlowNode const&) override;
        virtual void visit(ProgramData::FormatSet const&) override;
        virtual void visit(ProgramData::FunctionCall const&) override;
        virtual void visit(ProgramData::GraphicalDebug const&) override;
        virtual void visit(ProgramData::ImmediateMode const&) override;
        virtual void visit(ProgramData::Levels const&) override;
        virtual void visit(ProgramData::LimitTable const&) override;
        virtual void visit(ProgramData::Margin const&) override;
        virtual void visit(ProgramData::Mask const&) override;
        virtual void visit(ProgramData::MemoryBitMap const&) override;
        virtual void visit(ProgramData::MemoryDescriptor const&) override;
        virtual void visit(ProgramData::OperatorVariable const&) override;
        virtual void visit(ProgramData::PatternDebug const&) override;
        virtual void visit(ProgramData::PatternSetup const&) override;
        virtual void visit(ProgramData::PinGroup const&) override;
        virtual void visit(ProgramData::PinState const&) override;
        virtual void visit(ProgramData::PinType const&) override;
        virtual void visit(ProgramData::Shmoo const&) override;
        virtual void visit(ProgramData::Spec const&) override;
        virtual void visit(ProgramData::SubFlow const&) override;
        virtual void visit(ProgramData::SuspendState const&) override;
        virtual void visit(ProgramData::SyncTable const&) override;
        virtual void visit(ProgramData::TestGroup const&) override;
        virtual void visit(ProgramData::TestProgram const&) override;
        virtual void visit(ProgramData::WaferDescriptor const&) override;
        virtual void visit(ProgramData::WaveformCapture const&) override;
        virtual void visit(ProgramData::WaveformTable const&) override;

        BaseSymbolLoadVisitor(BaseSymbol* object, bool partial = false)
            : object(object)
            , partial(partial)
            , errorMgmt(std::shared_ptr<ErrorMgmt>(new ErrorMgmt("Loading Object")))
        {
        }

    private:
        BaseSymbol*                object;  // object to be loaded
        bool                       partial; // special flag used only for some objects to stage the load process
        std::shared_ptr<ErrorMgmt> errorMgmt;
    };

    // This is a class that keeps track of what BaseSymbol objects were created for each
    // ProgramData object
    class AsciiIOObjectRegistry
    {
    public:
        static AsciiIOObjectRegistry& instance()
        {
            static AsciiIOObjectRegistry* ptr = new AsciiIOObjectRegistry();
            return *ptr;
        }
        void                                     initialize();
        void                                     registerObject(const std::shared_ptr<ProgramData::BaseObject>& baseObject, BaseSymbol* baseSymbol);
        BaseSymbol*                              getAndOptionallyCreateBaseSymbol(const std::shared_ptr<ProgramData::BaseObject>& baseObject);
        bool                                     haveObject(const std::shared_ptr<ProgramData::BaseObject>& baseObject) const;
        BaseSymbol*                              getBaseSymbol(const std::shared_ptr<ProgramData::BaseObject>& baseObject) const;
        std::shared_ptr<ProgramData::BaseObject> getBaseObject(const BaseSymbol* baseSymbol) const;
        std::shared_ptr<ProgramData::BaseObject> getBaseObject(const std::string& name) const;

    private:
        AsciiIOObjectRegistry() {}
        std::map<std::shared_ptr<ProgramData::BaseObject>, BaseSymbol*> baseObjectToBaseSymbolMap;
    };
}}
