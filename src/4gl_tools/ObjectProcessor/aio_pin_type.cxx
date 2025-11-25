#include <stdio.h>
// #include "CodedString.hxx"
// #include "aio.hxx"
// #include "include/object_load.hxx"
// #include "aio.tab.h"
#include "BaseSymbolLoadVisitor.h"
#include "ObjectProcessorUtils.h"
#include "ProgramDataObjectFactory.h"
#include "program_data/PinType.h"
#include "include/PinType.hxx"

using namespace std;
using namespace stgcore;
using namespace stgcore::ObjectProcessor;

// Register the GetPinType function (which takes a PinType BaseSymbol object as input and
// outputs a ProgramData::PinType object) with the central dispatcher.
std::shared_ptr<ProgramData::PinType> GetPinType(const BaseSymbol* object);
namespace {
    RegisterFactoryFunction registerPinType(EV_PIN_TYPE, GetPinType);
}

void BaseSymbolLoadVisitor::visit(const ProgramData::PinType& programDataPinType)
{
    if (object->GetType() != EV_PIN_TYPE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    EVO_PinType* pinType = static_cast<EVO_PinType*>(object);

    if (pinType == nullptr || pinType->IsLoaded())
        return;

    pinType->SetLoaded();

    // Transfer base object properties to base symbol
    LoadBaseSymbol(programDataPinType, pinType);

    int type = -1;
    if (programDataPinType.type)
    {
        int         flag    = 0;
        std::string typeStr = ProgramData::to_string(*programDataPinType.type);
        int         tt      = EVO_PinType::GetPinTypeIndexAIO(typeStr.c_str(), flag);
        if (tt >= 0)
            type = static_cast<int>(EVO_PinType::GetPinTypeType(tt));
        else
            ObjectProcessorError("Illegal Type %s on PinType", typeStr.c_str());

        if (type != -1)
            pinType->SetType(static_cast<ev_RTLS_pin_type>(type));
    }

    if (programDataPinType.direction)
    {
        std::string dirStr = ProgramData::to_string(*programDataPinType.direction);
        int         Dir    = EVO_PinType::GetDirectionIndex(dirStr.c_str());
        if (Dir != -1)
        {
            if (pinType->ValidDirection()) // pintype supports direction
                pinType->SetDirection(static_cast<ev_RTLS_pin_direction>(Dir));
            else if (type == NORMAL_PIN)
            {
                tr_error_handler(ERR_ADVISORY, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                                 __FILE__, __LINE__, "Direction has been deprecated "
                                                     "from the digital PinType and will be removed "
                                                     "on test program saving");
            }
        }
        else
            ObjectProcessorError("Illegal Dir %s on PinType", dirStr.c_str());
    }

    if (programDataPinType.coupling && !programDataPinType.coupling->empty())
    {
        int coupling = EVO_PinType::GetCouplingIndex(programDataPinType.coupling->c_str());
        if (coupling >= 0)
            pinType->SetCoupling(static_cast<EVP_Coupling>(coupling));
        else
            ObjectProcessorError("Illegal Coupling %s on PinType", programDataPinType.coupling->c_str());
    }

    if (programDataPinType.syncWord && programDataPinType.syncWord->inputString)
        pinType->SetSyncWord(programDataPinType.syncWord->inputString->c_str());

    pinType->SetMux(programDataPinType.mux ? *programDataPinType.mux : false);
    pinType->SetManagedPower(programDataPinType.managedPower ? *programDataPinType.managedPower : false);

    for (auto&& behaviorFlag : programDataPinType.behaviorFlags)
    {
        if (behaviorFlag && behaviorFlag->behaviorFlag && behaviorFlag->setting)
        {
            if (behaviorFlag->behaviorFlag.value() == stgcore::ProgramData::PinType_BehaviorFlags::ReloadAtStart || 
                behaviorFlag->behaviorFlag.value() == stgcore::ProgramData::PinType_BehaviorFlags::ReloadAtTest)
                ObjectProcessorError("In PinType %s, Control flag %s has been deprecated. Flag will be ignored and will not be saved with the program.", 
                    programDataPinType.name.value_or("").c_str(),
                    stgcore::ProgramData::to_string(behaviorFlag->behaviorFlag.value()).c_str());
            else
                pinType->SetBehaviorFlag(static_cast<int>(*behaviorFlag->behaviorFlag), *behaviorFlag->setting);
        }
    }

    for (auto&& nameValue : programDataPinType.minValues)
    {
        if (nameValue->name)
        {
            auto name = to_string(nameValue->name.value());
            int column = EVO_PinType::GetAllRowIndexAIO(name.c_str());
            if (nameValue->value && nameValue->value->inputString && column >= 0)
            {
                int index = EVO_PinType::GetRowIndex(static_cast<ev_RTLS_pin_type>(type), column);
                if (index >= 0)
                    pinType->SetValue(index, EVP_AllColumn::EVP_ColumnMin, nameValue->value->inputString->c_str());
            }
            else
                ObjectProcessorError("Illegal param %s on PinType", name.c_str());
        }
    }

    for (auto nameValue : programDataPinType.maxValues)
    {
        if (nameValue->name)
        {
            auto name = to_string(nameValue->name.value());
            int column = EVO_PinType::GetAllRowIndexAIO(name.c_str());
            if (nameValue->value && nameValue->value->inputString && column >= 0)
            {
                int index = EVO_PinType::GetRowIndex(static_cast<ev_RTLS_pin_type>(type), column);
                if (index >= 0)
                    pinType->SetValue(index, EVP_AllColumn::EVP_ColumnMax, nameValue->value->inputString->c_str());
            }
            else
                ObjectProcessorError("Illegal param %s on PinType", name.c_str());
        }
    }

    //If type is PowerPin
    EVP_BasePowerPinType* power = pinType->GetBasePowerPinType();
    if (power)
    {
        if (programDataPinType.supplyType)
            if (programDataPinType.supplyType->inputString)
                power->SetPwrField(EVP_PWR_STYPE, programDataPinType.supplyType->inputString->c_str());

        if (programDataPinType.setupSelection)
            if (programDataPinType.setupSelection->inputString)
                power->SetPwrField(EVP_PWR_SELECT, programDataPinType.setupSelection->inputString->c_str());

        /*
        * EVA_PinType will store the setups from index 0, however
        * the Safe row is created at index 0 upon construction, so
        * when adding rows and setting the values within rows use
        * the my_setups index + 1.
        */
        int i = 1;
        for (auto setup : programDataPinType.setups)
        {
            if (setup->name)
                power->AddSetup(setup->name->c_str(), i);

            if (setup->integratorTimeConstant)
                if (setup->integratorTimeConstant->inputString)
                    power->SetSetupField(EVP_PWR_T2, i, setup->integratorTimeConstant->inputString->c_str());

            if (setup->gain)
                if (setup->gain->inputString)
                    power->SetSetupField(EVP_PWR_GAIN, i, setup->gain->inputString->c_str());
            ++i;
        }
    }
}

std::shared_ptr<ProgramData::PinType> GetPinType(const BaseSymbol* object)
{
    tr_check_shm_sem_c                    CheckShm(__FILE__, __LINE__);
    std::shared_ptr<ProgramData::PinType> rval = std::shared_ptr<ProgramData::PinType>(new ProgramData::PinType());

    // verify passed in object is expected type
    if (!object || object->GetType() != EV_PIN_TYPE)
        throw runtime_error(string(__PRETTY_FUNCTION__) + " incorrect BaseSymbol type passed in. Got: " + ev_type_to_string(object->GetType()));

    SaveBaseSymbol(object, *rval); // transfer base object fields from BaseSymbol to ProgramData object

    EVO_PinType* pinType = static_cast<EVO_PinType*>(const_cast<BaseSymbol*>(object));

    rval->type = pinType->GetPinTypeNameAIO(pinType->GetType());

    if (pinType->ValidDirection())
        rval->direction = pinType->GetDirectionName(pinType->GetDirectionIndex(pinType->GetDirection()));

    if (pinType->ValidMux())
        rval->mux = pinType->GetMux();

    if (pinType->ValidCoupling())
    {
        const std::string couplingName = pinType->GetCouplingName(pinType->GetCouplingIndex(pinType->GetCoupling()));
        const std::string defaultName  = pinType->GetCouplingName(EVP_COUPLING_DC);
        if (couplingName != defaultName)
            rval->coupling = couplingName;
    }

    if (pinType->ValidSyncWord())
    {
        const Expr* expr = pinType->GetSyncWord();
        if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rval->syncWord = GetExpression(expr);
    }

    int num_flags = pinType->GetNumBehaviorFlags();
    for (int ii = 0; ii < num_flags; ii++)
    {
        // write only if not false
        if (pinType->GetBehaviorFlag(ii))
        {
            std::string flagName = pinType->GetBehaviorFlagName(ii);
            // These behavior flags are deprecated, do not save them
            if ((stgcore::ProgramData::to_string(stgcore::ProgramData::PinType_BehaviorFlags::ReloadAtStart) == flagName) ||
                (stgcore::ProgramData::to_string(stgcore::ProgramData::PinType_BehaviorFlags::ReloadAtTest) == flagName))
                continue;

            ProgramData::PinType_BehaviorFlagSetting behaviorFlag;
            behaviorFlag.behaviorFlag = flagName;
            behaviorFlag.setting = true;
            rval->behaviorFlags.push_back(behaviorFlag);
        }
    }

    for (int column = 0; column < pinType->GetNumColumns(); column++)
    {
        std::vector<ProgramData::Field<ProgramData::PinType_NameValue>>* value = nullptr;
        ;
        bool col_found = false;
        for (int row = 0; row < pinType->GetNumRows(); row++)
        {
            const Expr* expr = pinType->GetUserExpr(row, column);
            if (expr != NULL)
            {
                if (!col_found)
                {
                    std::string colName = pinType->GetColumnName(column) ?: "";
                    value               = ((colName == "Min") ? &rval->minValues : ((colName == "Max") ? &rval->maxValues : nullptr));
                    col_found           = TRUE;
                }
                if (value)
                {
                    ProgramData::PinType_NameValue nameValue;
                    nameValue.name  = pinType->GetRowName(row) ?: "";
                    nameValue.value = GetExpression(expr);
                    value->push_back(nameValue);
                }
            }
        }
    }

    //If type is PowerPin
    EVP_BasePowerPinType* power = pinType->GetBasePowerPinType();
    if (power)
    {
        const Expr* expr = power->ValidField(EVP_PWR_STYPE) ? power->GetPwrField(EVP_PWR_STYPE) : NULL;
        if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rval->supplyType = GetExpression(expr);

        if (power->ValidManagedPower())
            rval->managedPower = power->GetManagedPower();

        int num = power->GetNumSetup();
        expr    = power->ValidField(EVP_PWR_SELECT) ? power->GetPwrField(EVP_PWR_SELECT) : NULL;
        if (num <= 1)
        {
            const EVO_PinType* parent = power->GetParentConst();
            if (parent && expr && expr->GetString())
            {
                const std::string nameStr = std::string(parent->GetName() ?: "") + ".Select.Safe.e4";
                const std::string exprStr = expr->GetString();
                if (nameStr == exprStr || exprStr == "0") // default Safe expression
                    expr = nullptr;
            }
            else
                expr = nullptr;
        }
        if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            rval->setupSelection = GetExpression(expr);

        for (int ii = 0; ii < num; ii++)
        {
            const std::string setupName = power->GetSetupName(ii) ?: "";
            bool              saveSetup = power->SaveSetup(ii);
            if (!setupName.empty() && saveSetup)
            {
                ProgramData::PinType_Setup setup;
                setup.name = setupName;

                expr = power->ValidField(EVP_PWR_T2) ? power->GetSetupField(EVP_PWR_T2, ii) : NULL;
                if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                    setup.integratorTimeConstant = GetExpression(expr);

                expr = power->ValidField(EVP_PWR_GAIN) ? power->GetSetupField(EVP_PWR_GAIN, ii) : NULL;
                if (expr && !expr->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
                    setup.gain = GetExpression(expr);

                rval->setups.push_back(setup);
            }
        }
    }

    return rval;
}

#ifdef LEGACY_ASCII

//------------------------------------------------------------------------------
boolean EVA_PinType::PowerPinLoad(EVP_BasePowerPinType* the_pin)
{
    if (the_pin == NULL)
        return TRUE;

    if (my_CapacitancePerBulkCap)
   {
      const char* str = my_CapacitancePerBulkCap->GetString();
        if (str)
            the_pin->SetPwrField(EVP_PWR_CAP, str);
    }

    if (my_NumBulkCaps)
   {
      const char* str = my_NumBulkCaps->GetString();
        if (str)
            the_pin->SetPwrField(EVP_PWR_NUM_CAP, str);
    }

    if (my_EsrPerBulkCap)
   {
      const char* str = my_EsrPerBulkCap->GetString();
        if (str)
            the_pin->SetPwrField(EVP_PWR_CAP_ESR, str);
    }

    if (my_SupplyType)
   {
      const char* str = my_SupplyType->GetString();
        if (str)
            the_pin->SetPwrField(EVP_PWR_STYPE, str);
   }

   /*
    * EVA_PinType will store the setups from index 0, however
    * the Safe row is created at index 0 upon construction, so
    * when adding rows and setting the values within rows use
    * the my_setups index + 1.
    */
    for (int ii = 0; ii <= my_setups.get_last(); ii++)
        if (my_setups[ii])
      {
	 const char* str = my_setups[ii]->get_name();
            if (str)
                the_pin->AddSetup(str, ii + 1);

	 str = my_setups[ii]->GetBulkCapTimeConstant();
            if (str)
                the_pin->SetSetupField(EVP_PWR_T1, ii + 1, str);

	 str = my_setups[ii]->GetIntegratorTimeConstant();
            if (str)
                the_pin->SetSetupField(EVP_PWR_T2, ii + 1, str);

	 str = my_setups[ii]->GetGain();
            if (str)
                the_pin->SetSetupField(EVP_PWR_GAIN, ii + 1, str);
        }

    if (my_SetupSelection)
   {
      const char* str = my_SetupSelection->GetString();
        if (str)
            the_pin->SetPwrField(EVP_PWR_SELECT, str);
   }
   return TRUE;
} // EVA_PinType::PowerPinLoad */

//------------------------------------------------------------------------------

boolean EVA_PinType::
    Load()
{
    throw std::runtime_error(__PRETTY_FUNCTION__);


    if (GetShmAddr() != NULL)
        return TRUE;

    EVO_PinType* temp_pt = NULL;

    if (GetName() != NULL)
    {
	  // object should already exist for new ObjectProcessor
        temp_pt = (EVO_PinType*)TR_FindSymbol(GetName(), GetObjType());
        if (temp_pt == NULL)
            return FALSE;

           boolean request = FALSE;
           boolean overlay = FALSE;
        InternalObjectValue* iov     = ObjectProcess::RequestOverlay(temp_pt,
                                                                     request,
                                                                 overlay);
        if (request && overlay)
           {
              temp_pt->Destruct(TRUE);         // LTXtr11686 - add new overlay flag
            temp_pt = new (BASE_SHMINFO) EVO_PinType(GetName());
            if (iov)
                iov->set_internal_value(temp_pt);
           } // if request overlay and do overlay

        if (iov)
            delete iov;
           temp_pt->ResetOverlay();

        if (temp_pt->IsLoaded())
            return TRUE; // Already load, dont load again
           temp_pt->SetLoaded();
        if (request && !overlay)
            return TRUE; // Ask for overlay, but dont want
    }
    else
    {
        temp_pt = new (BASE_SHMINFO) EVO_PinType();
    }

    tr_assert(temp_pt != NULL);
	SetShmAddr(temp_pt);

	if (GetAioPath() != NULL)
        temp_pt->PutAioPathName(GetAioPath());
	if (GetAioFile() != NULL)
        temp_pt->PutAioFileName(GetAioFile());

	CodedString	buf;
    if (GetComment() != NULL)
        temp_pt->PutComment(buf.GetDecodeString(GetComment()));

    if (GetFlavorFilter() != NULL)
        temp_pt->PutFlavorFilter(GetFlavorFilter());


    if (!TypeAsciiStr.empty())
    {
        int tt = EVO_PinType::GetPinTypeIndexAIO(TypeAsciiStr.c_str(), ConversionFlags);
        if (tt >= 0)
            Type = (int)EVO_PinType::GetPinTypeType(tt);
        else
            EV_AIO_ERR_1("Illegal Type %s on PinType", TypeAsciiStr.c_str());

	if (Type != -1)
            temp_pt->SetType((ev_RTLS_pin_type)Type);
    }

    if (!DirAsciiStr.empty())
    {
        if ((Dir = EVO_PinType::GetDirectionIndex(DirAsciiStr.c_str())) != -1)
        {
           if (temp_pt->ValidDirection()) // pintype supports direction
                temp_pt->SetDirection((ev_RTLS_pin_direction)Dir);
           else if (Type == NORMAL_PIN)
	        tr_error_handler(ERR_ADVISORY, EV_OBJLOAD, TR, "ERROR_1_STR", 0,
                                 __FILE__, __LINE__, "Direction has been deprecated "
                                 "from the digital PinType and will be removed "
                                 "on test program saving");
        }
        else
            EV_AIO_ERR_1("Illegal Dir %s on PinType", DirAsciiStr.c_str());
    }
    if (!CouplingAsciiStr.empty())
    {
        if ((Coupling = EVO_PinType::GetCouplingIndex(CouplingAsciiStr.c_str())) >= 0)
            temp_pt->SetCoupling((EVP_Coupling)Coupling);
        else
            EV_AIO_ERR_1("Illegal Coupling %s on PinType", CouplingAsciiStr.c_str());
    }
    if (SyncWord != NULL)
    {
        const char* str = SyncWord->GetString();
        if (str)
        {
		temp_pt->SetSyncWord(str);  // need to check the string is valid
	    }
	}

	temp_pt->SetMux(Mux);
	temp_pt->SetManagedPower(ManagedPower);

	int ii = 0;
	int num_flags = temp_pt->GetNumBehaviorFlags();
    if (ConversionFlags >= 0)
    {
	    	for (ii = 0; ii < num_flags; ii++)
			temp_pt->SetBehaviorFlag(ii, (ConversionFlags & (1 << ii)) ? true : false);
	}
    for (ii = 0; ii < Flags.size(); ii++)
    {
        for (int zz = 0; zz < num_flags; zz++)
        {
            if (Flags[ii] == temp_pt->GetBehaviorFlagName(zz))
            {
			 	temp_pt->SetBehaviorFlag(zz, FlagStates[ii]);
				break;
			}
		}
	}
    for (auto colExprPair : MinAsciiMap)
    {
        int       column = EVO_PinType::GetAllRowIndexAIO(colExprPair.first.c_str());
        EVA_Expr* expr   = colExprPair.second;
        if (expr && column >= 0)
        {
            const char* string = expr->GetString();
            int         index  = EVO_PinType::GetRowIndex((ev_RTLS_pin_type)Type, column);
            if (index >= 0)
            {
                temp_pt->SetValue(index, EVP_ColumnMin, string);
            }
        }
        else
            EV_AIO_ERR_1("Illegal param %s on PinType", colExprPair.first.c_str());
    }

    for (auto colExprPair : MaxAsciiMap)
    {
        int       column = EVO_PinType::GetAllRowIndexAIO(colExprPair.first.c_str());
        EVA_Expr* expr   = colExprPair.second;
        if (expr && column >= 0)
        {
            const char* string = expr->GetString();
            int         index  = EVO_PinType::GetRowIndex((ev_RTLS_pin_type)Type, column);
            if (index >= 0)
            {
                temp_pt->SetValue(index, EVP_ColumnMax, string);
            }
        }
        else
            EV_AIO_ERR_1("Illegal param %s on PinType", colExprPair.first.c_str());
	}

	boolean success = TRUE;
    if (temp_pt)
    {
        EVP_BasePowerPinType* powert = temp_pt->GetBasePowerPinType();
        if (powert)
        {
            success = PowerPinLoad(powert);
	    }
	}
	return success;
	return true;
}


void EVO_PinType::
    Save__vtl(FILE* parent_file_ptr, int indent)
{

    tr_check_shm_sem_c CheckSem(__FILE__, __LINE__);

    EVResource KeyWord(EV_KEYWORD);

    const char* name_str     = GetName();
    FILE*       obj_file_ptr = NULL;
        /* first, save the fields associated with base symbol */
        SaveCommonFields(parent_file_ptr, indent, &obj_file_ptr);

        if (obj_file_ptr == NULL)
          return;

        /* second, save the specific object's fields */
    fprintf(obj_file_ptr, "%s%s %s {\n", EV_NS(Indent(indent)), EV_NS(ev_GetAsciiTypeStr(EV_PIN_TYPE)), EV_NS((name_str != NULL ? name_str : "")));
    const char* comment = BaseSymbol::GetComment();
	CodedString	buf;

	indent++;

	if (comment != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_COMMENT)),
			EV_NS(buf.GetEncodeString(comment)));
	if (GetFlavorFilter() != NULL)
        fprintf(obj_file_ptr, "%s%s = \"%s\";\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_FLAVOR_FILTER)), EV_NS(GetFlavorFilter()));

    fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_TYPE)), EV_NS(GetPinTypeNameAIO(Type)));

    if (ValidDirection())
    {
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)),
                EV_NS(MAKE_KEYWORD(EVA_DIRECTION)), EV_NS(GetDirectionName(GetDirectionIndex(GetDirection()))));
    }
    if (ValidMux())
    {
        fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_MUX)),
                MAKE_BOOL_STR(GetMux() == TRUE));
    }
    if (ValidCoupling())
    {
        const char* coup_name    = GetCouplingName(GetCouplingIndex(GetCoupling()));
        const char* default_name = GetCouplingName(EVP_COUPLING_DC);
        if (strcmp(coup_name, default_name) != 0)
        {
            fprintf(obj_file_ptr, "%s%s = %s;\n", EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_COUPLING)), EV_NS(GetCouplingName(GetCouplingIndex(GetCoupling()))));
        }
    }
    if (ValidSyncWord())
    {
	    const Expr* ee = GetSyncWord();
        if ((ee != NULL) && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
        {
            fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent)),
                    EV_NS(MAKE_KEYWORD(EVA_SYNCWORD)));
		ee->Save(obj_file_ptr, indent);
	    }
	}
	int num_flags = GetNumBehaviorFlags();
    for (int ii = 0; ii < num_flags; ii++)
    {
        if (GetBehaviorFlag(ii) == true)
        {
            fprintf(obj_file_ptr, "%s%s %s = %s;\n", EV_NS(Indent(indent)), EV_NS(MAKE_KEYWORD(EVA_CONTROL_FLAGS)), EV_NS(GetBehaviorFlagName(ii)), MAKE_BOOL_STR(TRUE));
        }
    }


    for (int column = 0; column < GetNumColumns(); column++)
    {
	    boolean col_found = FALSE;
        for (int row = 0; row < GetNumRows(); row++)
        {
            const Expr* expr = GetUserExpr(row, column);
            if (expr != NULL)
            {
                if (!col_found)
                {
                    fprintf(obj_file_ptr, "%s%s {\n", EV_NS(Indent(indent)), EV_NS(GetColumnName(column)));
                    col_found = TRUE;
                }
                fprintf(obj_file_ptr, "%s%s = ", EV_NS(Indent(indent + 1)), EV_NS(GetRowName(row)));
                expr->Save(obj_file_ptr, indent);
            }
        }
        if (col_found)
        {
            fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
        }
    }

    EVP_BasePowerPinType* powert = GetBasePowerPinType();
    if (powert)
    {
        powert->Save(obj_file_ptr, indent);
	}

	indent--;

    fprintf(obj_file_ptr, "%s}\n", EV_NS(Indent(indent)));
}

void EVP_BasePowerPinType::Save(FILE* the_file, int the_indent) const
{
    EVResource  KeyWord(EV_KEYWORD);
   const Expr* ee = ValidField(EVP_PWR_CAP) ? GetPwrField(EVP_PWR_CAP) : NULL;
    if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
   {
        fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                MAKE_KEYWORD(EVA_CAPACITANCE_PER_BULK));
        ee->Save(the_file, the_indent);
   }

   ee = ValidField(EVP_PWR_NUM_CAP) ? GetPwrField(EVP_PWR_NUM_CAP) : NULL;
    if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
   {
        fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                MAKE_KEYWORD(EVA_NUM_BULK_CAPS));
        ee->Save(the_file, the_indent);
   }

   ee = ValidField(EVP_PWR_CAP_ESR) ? GetPwrField(EVP_PWR_CAP_ESR) : NULL;
    if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
   {
        fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                MAKE_KEYWORD(EVA_ESR_PER_BULK_CAP));
        ee->Save(the_file, the_indent);
   }

   int num = GetNumSetup();
   ee = ValidField(EVP_PWR_SELECT) ? GetPwrField(EVP_PWR_SELECT) : NULL;
    if (num <= 1)
    {
        const EVO_PinType* parent = GetParentConst();
        if ((parent != NULL) && (ee != NULL) && (ee->GetString() != NULL))
        {
	    char buff1[256];
	    sprintf(buff1, "%s.Select.Safe.e4", parent->GetName());
            if ((strcmp(buff1, ee->GetString()) == 0) || (strcmp(ee->GetString(), "0") == 0)) // default Safe expression
		ee = NULL;
	}
	else
	    ee = NULL;
   }
    if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
   {
        fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                MAKE_KEYWORD(EVA_SETUP_SELECTION));
        ee->Save(the_file, the_indent);
   }

   ee = ValidField(EVP_PWR_STYPE) ? GetPwrField(EVP_PWR_STYPE) : NULL;
    if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
   {
        fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                MAKE_KEYWORD(EVA_SUPPLY_TYPE));
        ee->Save(the_file, the_indent);
    }
    if (ValidManagedPower())
    {
        fprintf(the_file, "%s%s = %s;\n", EV_NS(Indent(the_indent)), EV_NS(MAKE_KEYWORD(EVA_MANAGED_POWER)),
                MAKE_BOOL_STR(GetManagedPower() == TRUE));
    }

    for (int ii = 0; ii < num; ii++)
    {
        const char* name      = GetSetupName(ii);
        boolean     savesetup = SaveSetup(ii);
        if (name && name[0] && savesetup)
        {
            fprintf(the_file, "%s%s %s {\n", EV_NS(Indent(the_indent)),
                    MAKE_KEYWORD(EVA_SETUP), name);

	 the_indent++;

            ee = ValidField(EVP_PWR_T1) ? GetSetupField(EVP_PWR_T1, ii) : NULL;
            if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
	 {
                fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                        MAKE_KEYWORD(EVA_BULK_CAP_TIME_CONSTANT));
                ee->Save(the_file, the_indent);
            }

            ee = ValidField(EVP_PWR_T2) ? GetSetupField(EVP_PWR_T2, ii) : NULL;
            if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            {
                fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                        MAKE_KEYWORD(EVA_INTEGRATOR_TIME_CONSTANT));
                ee->Save(the_file, the_indent);
            }

            ee = ValidField(EVP_PWR_GAIN) ? GetSetupField(EVP_PWR_GAIN, ii) : NULL;
            if (ee && !ee->IsStatusFlagSet(SYSTEM_DEFAULTED_VALUE))
            {
                fprintf(the_file, "%s%s = ", EV_NS(Indent(the_indent)),
                        MAKE_KEYWORD(EVA_GAIN));
                ee->Save(the_file, the_indent);
	 }

	 the_indent--;

            fprintf(the_file, "%s}\n", EV_NS(Indent(the_indent)));
      }
   }
}
#endif
