//   07-16-97  RST  Adding Region Timer.


#include <stdio.h>
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
// #include "CodedString.hxx"
#include <evIterator.hxx>

#define EVA_LINE_BREAK 		"\n"
#define EVA_PIN_DELIMITER 	'*'
#include <PinState.hxx>
#include <SuspendState.hxx>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

#include "program_data/SuspendState.h"
#include "program_data/PinState.h"
#include "ObjectProcessorUtils.h"
#include "TestProg.hxx"
#include "ProgramDataObjectFactory.h"
#include "BaseSymbolLoadVisitor.h"
#include "include/SuspendState.hxx"
#include "include/Device.hxx"
#include <memory>

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetSuspendState function (which takes a EVO_ExternalRef BaseSymbol object as input and
// outputs a ProgramData::SuspendState object) with the central dispatcher.
std::shared_ptr<ProgramData::SuspendState> GetSuspendState(const BaseSymbol* object);
std::shared_ptr<ProgramData::PinState>     GetPinState(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction regSuspendState(EV_SUSPEND, GetSuspendState);
    RegisterFactoryFunction regPinState(EV_PIN_STATE, GetPinState);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::SuspendState& programDataSuspendState)
{

    if (object->GetType() != EV_SUSPEND)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_SuspendState* suspend = static_cast<EVO_SuspendState*>(object);
    if (suspend == nullptr || suspend->IsLoaded())
        return;

    suspend->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataSuspendState, suspend);
    int setupObjectIndex = 0;
    for (const ProgramData::Field<ProgramData::ObjectReference>& entryReference : programDataSuspendState.entry)
    {
        if (entryReference)
        {
            BaseSymbol* setupObject = ObjectProcessor::GetReferencedObject(*entryReference);
            if (setupObject)
                suspend->PutSetupObject(setupObject, setupObjectIndex);
        }
        ++setupObjectIndex;
    }
}

std::shared_ptr<ProgramData::SuspendState> GetSuspendState(const BaseSymbol* object)
{
    tr_check_shm_sem_c                         CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::SuspendState> rval(new ProgramData::SuspendState());

    // verify passed in object is suspend
    if (!object || object->GetType() != EV_SUSPEND)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object
    const EVO_SuspendState* suspend = static_cast<const EVO_SuspendState*>(object);

    int numSetupObject = suspend->NumSetupObj();
    for (int setupObjectIndex = 0; setupObjectIndex < numSetupObject; ++setupObjectIndex)
    {
        const BaseSymbol* setupObject = suspend->GetSetupObj(setupObjectIndex);

        if (setupObject)
            rval->entry.push_back(GetReferenceToBaseSymbol(setupObject));
        else
            rval->entry.push_back(ProgramData::Field<ProgramData::ObjectReference>());
    }
    return rval;
}

void BaseSymbolLoadVisitor::visit(const ProgramData::PinState& programDataPinState)
{
    if (object->GetType() != EV_PIN_STATE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_PinState* pinState = static_cast<EVO_PinState*>(object);

    if (pinState == nullptr || pinState->IsLoaded())
        return;

    pinState->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataPinState, object);

    for (auto&& state : programDataPinState.pinStates)
    {
        EVO_Pin* Pin = (EVO_Pin*)TR_FindSymbol(state->pin->c_str(), EV_PIN);
        if (Pin)
            pinState->SetState(EV_Pgid(Pin->GetPinNumber()), *state->state);
        else // pin name does not exsit, warn the user
            EV_WARNING1(FALSE, "Pin %s does not exist", (state->pin->c_str()));
    }
}

std::shared_ptr<ProgramData::PinState> GetPinState(const BaseSymbol* object)
{
    tr_check_shm_sem_c                     CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::PinState> rval = std::shared_ptr<ProgramData::PinState>(new ProgramData::PinState());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_PIN_STATE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));


    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_PinState* pinState = static_cast<EVO_PinState*>(const_cast<BaseSymbol*>(object));

    for (int ii = 0; ii < EVO_PinState::LAST_PIN_STATE_TYPE; ii++)
    {
        const EV_Pgid& pins = pinState->Pins(static_cast<EVO_PinState::PinStateTypes>(ii));
        EV_Pgid        single_pin;
        evPinIterator  PinIter(pins);
        while ((single_pin = PinIter.Next()) != EV_Pgid::NIL)
        {
            ProgramData::PinState_State pinStateState;
            pinStateState.pin   = single_pin.GetName() ?: "";
            pinStateState.state = pinState->GetState(single_pin);
            rval->pinStates.push_back(pinStateState);
        }
    }
    return rval;
}

#ifdef LEGACY_ASCII

//////////////////////////////////////////////////////////
// Legacy


void EVA_PinHdr::
    AddHdr(const EV_Pgid& pins)
{
    EV_Pgid       single_pin;
    evPinIterator PinIter(pins);
    while ((single_pin = PinIter.Next()) != EV_Pgid::NIL)
    {
        pinNames.push_back(single_pin.GetName());
    }
    num_of_pins = pinNames.size();
}

void EVA_PinHdr::
    Save(FILE* file, int indent)
{


    if (pinNames.empty())
        return;

    int pinNum       = pinNames.size();
    int num_of_lines = 0;
    for (auto pinName : pinNames)
        num_of_lines = max((size_t)num_of_lines, pinName.size());

    if (num_of_lines <= 0)
        return;

    vector<string> out_buf(num_of_lines);
    for (int ii = 0; ii < num_of_lines; ii++)
        out_buf[ii].resize(pinNum, ' ');

	int out_idx = 0;
    for (int ii = 0; ii < pinNum; ii++)
    {
        for (int jj = 0; jj < pinNames[ii].size(); jj++)
        {
            out_buf[jj][ii] = pinNames[ii][jj];
        }
    }

    (void)fprintf(file, "%s{\n", EV_NS(BaseSharedObject::Indent(indent + 1)));
    (void)fprintf(file, "%s\"", EV_NS(BaseSharedObject::Indent(indent + 2)));
    (void)fprintf(file, "%c%s%c", EVA_PIN_DELIMITER, out_buf[0].c_str(), EVA_PIN_DELIMITER);
    for (int ii = 1; ii < num_of_lines; ii++)
    {
        (void)fprintf(file, "\n%s %c%s%c", EV_NS(BaseSharedObject::Indent(indent + 2)), EVA_PIN_DELIMITER, out_buf[ii].c_str(), EVA_PIN_DELIMITER);
    }
    (void)fprintf(file, "\"\n");
    (void)fprintf(file, "%s}\n", EV_NS(BaseSharedObject::Indent(indent + 1)));
}

boolean EVA_PinState::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_PinState* pin_state_obj = NULL;
    if (GetName() != NULL)
    {
        EVO_PinState* an_obj = (EVO_PinState*)TR_FindSymbol(GetName(),
                                                            GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_PinState(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
        } // if request overlay and do overlay

        if (iov)
            delete iov;
        an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
           pin_state_obj = an_obj;
    }
    else
    {
        pin_state_obj = new (BASE_SHMINFO) EVO_PinState;
    }

        SetShmAddr(pin_state_obj);

    if (pin_hdr)
        {
        const std::vector<std::string>& pinNames = pin_hdr->GetPinNames();
        for (int ii = 0; ii < pinNames.size(); ii++)
        {

            EVO_Pin* Pin = (EVO_Pin*)TR_FindSymbol(pinNames[ii].c_str(), EV_PIN);
            if (Pin != NULL)
                pin_state_obj->SetState(EV_Pgid(Pin->GetPinNumber()), pin_state[ii]);
            else // pin name does not exsit, warn the user
                EV_WARNING1(FALSE, "Pin %s does not exist", pinNames[ii].c_str());
        }
    }

    return TRUE;
}


void EVO_PinState::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);

    EVResource  KeyWord(EV_KEYWORD);
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

    /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n",
            EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));

    CodedString buf;
    const char* comment = BaseSymbol::GetComment();
    if (comment != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
    if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));
 
	EVA_PinHdr pin_hdr;

    for (int ii = 0; ii < EVO_PinState::LAST_PIN_STATE_TYPE; ii++)
    {
        pin_hdr.AddHdr(pin_expr[ii].GetPgid());
    }
    pin_hdr.Save(obj_file_ptr, indent);
	
	char state[EV_MAX_POSSIBLE_TESTER_PINS + 1];
    (void)memset(state, (char)0, EV_MAX_POSSIBLE_TESTER_PINS + 1);
	int idx = 0;
    int num_states = pin_expr[EVO_PinState::OFF].GetPgid().NumPins();
    (void)memset(state, PIN_STATE_OFF, num_states);
	idx += num_states;
    num_states = pin_expr[EVO_PinState::ON_LO].GetPgid().NumPins();
    (void)memset(&state[idx], PIN_STATE_ON_LO, num_states);
    idx += num_states;
    num_states = pin_expr[EVO_PinState::ON_HI].GetPgid().NumPins();
    (void)memset(&state[idx], PIN_STATE_ON_HI, num_states);
    idx += num_states;
    num_states = pin_expr[EVO_PinState::PAT].GetPgid().NumPins();
    (void)memset(&state[idx], PIN_STATE_PAT, num_states);
    idx += num_states;
    num_states = pin_expr[EVO_PinState::DISC].GetPgid().NumPins();
    (void)memset(&state[idx], PIN_STATE_DISC, num_states);

    (void)fprintf(obj_file_ptr, "%s\"%c%s%c\"\n", EV_NS(Indent(indent + 2)), EVA_PIN_DELIMITER, EV_NS(state), EVA_PIN_DELIMITER);
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}


boolean EVA_SuspendState::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_SuspendState* suspend = NULL;
 
	boolean rval = FALSE;
    if (GetName() != NULL)
    {
        EVO_SuspendState* an_obj = (EVO_SuspendState*)TR_FindSymbol(GetName(),
                                                                    GetObjType());
        if (an_obj == NULL)
            return FALSE;

        boolean              request = FALSE;
        boolean              overlay = FALSE;
        InternalObjectValue* iov
            = ObjectProcess::RequestOverlay(an_obj, request, overlay);
        if (request && overlay)
        {
            an_obj->Destruct(TRUE); // LTXtr11686 - add new overlay flag
            an_obj = new (BASE_SHMINFO) EVO_SuspendState(GetName());
            if (iov)
                iov->set_internal_value(an_obj);
        } // if request overlay and do overlay

        if (iov)
            delete iov;
        an_obj->ResetOverlay();
        if (an_obj->IsLoaded())
            return TRUE;
        an_obj->SetLoaded();
        if (request && !overlay)
            return TRUE;
           suspend = an_obj;
	}
    else
    {
        suspend = new (BASE_SHMINFO) EVO_SuspendState();
    }

    SetShmAddr(suspend);

    if (GetAioPath() != NULL)
        suspend->PutAioPathName(GetAioPath());
    if (GetAioFile() != NULL)
        suspend->PutAioFileName(GetAioFile());

    CodedString buf;
    if (GetComment() != NULL)
    {
        suspend->PutComment(buf.GetDecodeString(GetComment()));
    }
    if (GetFlavorFilter() != NULL)
        suspend->PutFlavorFilter(GetFlavorFilter());

    for (int ii = 0; ii <= Entry.get_last(); ii++)
    {
        if (Entry[ii] && Entry[ii]->IsValid())
        {
            Entry[ii]->SetOperationFlag(); /*mark the object to be loaded */
            BaseSymbol* sym = Entry[ii]->GetObjAndLoad();
			if (sym == NULL)
                sym = Entry[ii]->GetForwardRef();
            boolean result = suspend->PutSetupObject(sym, ii);
			if (!result)
				return FALSE;
		}
	}


	return TRUE;
}


void EVO_SuspendState::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckShm(__FILE__, __LINE__);
 
    EVResource  KeyWord(EV_KEYWORD);
    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
    /* first, save the fields associated with base symbol */
    SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

    if (obj_file_ptr == NULL)
        return;

    /* second, save the specific object's fields */
    (void)fprintf(obj_file_ptr, "%s%s %s {\n",
                  EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(GetType())), EV_NS((name_str != NULL ? name_str : "")));
    CodedString buf;
    const char* comment = BaseSymbol::GetComment();
    if (comment != NULL)
        (void)fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                      EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)), EV_NS(buf.GetEncodeString(comment)));
    if (GetFlavorFilter() != NULL)
        (void)fprintf(obj_file_ptr, "%s%s = \"%s\";\n",
                      EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));

    int size = setup_objs.LargestDefined() + 1;
    for (int ii = 0; ii < size; ii++)
    {
        BaseSymbol* symbol = (BaseSymbol*)setup_objs[ii].dref();
        if (symbol != NULL)
        {
            (void)fprintf(obj_file_ptr, "%s%s[%d] = ",
                          EV_NS(Indent(indent + 1)), EV_NS(MAKE_KEYWORD(EVA_ENTRY)), ii);
            if (symbol->GetName() != NULL)
                (void)fprintf(obj_file_ptr, "%s;\n", EV_NS(symbol->GetName()));
            else
                symbol->Save(obj_file_ptr, indent + 1);
        }
    }
    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}
#endif