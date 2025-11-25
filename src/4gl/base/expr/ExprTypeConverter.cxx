//
// Copyright (C) Trillium A Division of LTX 1998
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily - Contractor
// Module: ExprTypeConverter.cxx
// Created: Feb 09, 1998
// Description:
//

#include <ExprTypeConverter.hxx>
#include <math.h>
#include <strings.h>
#include <EV_Buf.hxx>


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

ExprTypeConverterPtr::ExprTypeConverterPtr(const ExprTypeConverterPtr &conv)
  : ExprTypeConverterSimplePtr()
{
    *this = conv;
}

void ExprTypeConverterPtr::operator=(const ExprTypeConverterPtr &conv)
{
    if (this == &conv)
        return;

    destruct();
    
    if (conv.dref())
        ExprTypeConverterSimplePtr::operator=(*new(BASE_SHMINFO) ExprTypeConverter(*conv.dref()));
}

void ExprTypeConverterPtr::operator=(ExprTypeConverter *ptr)
{
    destruct();
    
    if (ptr)
        ExprTypeConverterSimplePtr::operator=(*ptr);
}


int ExprTypeConverterPtr::operator==(const ExprTypeConverterPtr &e) const
{
    int rtnVal = 0;
    
    if (dref()  &&  e.dref())
        // neither are null, call ExprTypeConverter::operator==
        rtnVal =  (*dref() == *e.dref());

    else if (dref() == NULL  &&  e.dref() == NULL)
        // both are null so consider them equal
        rtnVal = 1;

    return rtnVal;
}

void ExprTypeConverterPtr::destruct()
{
    ExprTypeConverter *thisPtr = dref();
    if (thisPtr) {
      delete thisPtr;
      SetNull();
    }
}


ExprTypeConverter::ExprTypeConverter()
  : UnitTypeConverterArray(BASE_SHARED_SHMINFO), numConverters(0), primitive(FALSE)
{
}

ExprTypeConverter::ExprTypeConverter(const ExprTypeConverter &converter)
  : UnitTypeConverterArray(BASE_SHARED_SHMINFO),
    numConverters(converter.numConverters),
    primitive(converter.primitive)
{
   for (int i = numConverters - 1; i >= 0; i--)
   {
      const UnitTypeConverter *unitConverter = converter[i].dref();
      if (unitConverter != NULL)
         (*this)[i] = unitConverter->makeCopy();
   }
}

ExprTypeConverter::~ExprTypeConverter()
{
   for (int i = 0; i < numConverters; i++)
       (*this)[i]->destruct();
}


void ExprTypeConverter::Append(ExprTypeConverter *&converter,
                               UnitTypeConverter *unitConverter)
{
    if (!converter)
        converter = new(BASE_SHARED_SHMINFO) ExprTypeConverter;
    (*converter)[converter->numConverters] = unitConverter;
    converter->numConverters++;
}


void ExprTypeConverter::Initialize()
{
    // ExprType::do_initialization calls this after it has initialized
    // its static unit exponent arrays.
    UnitTypeConverter::Initialize();
    
}

boolean ExprTypeConverter::IsPrimitive(const signed char unit_exp[MAX_NO_OF_EXPONENTS])
{
    // A primitive is a unit with a single column set to 1, and all the rest set to 0.
    boolean isPrimitive = FALSE;
    for (int column = 0; column < MAX_NO_OF_EXPONENTS; column++)
        if (unit_exp[column] == 1) {
            if (isPrimitive) {
                // this is the second 1 - not primitive
                isPrimitive = FALSE;
                break;
            }
            else
                isPrimitive = TRUE;
        }
        else if (unit_exp[column] != 0) {
            isPrimitive = FALSE;
            break;
        }

    return isPrimitive;
}


ExprTypeConverter*
ExprTypeConverter::MakeConverter(const signed char unit_exp[MAX_NO_OF_EXPONENTS])
{
    ExprTypeConverter *converter = NULL;
    
    // First see if we have a primitive - a unit with a single column set to 1,
    // and all the rest set to 0.
    boolean isPrimitive = IsPrimitive(unit_exp);

    // Now create a converter for each exponent that has one
    for (int column = 0; column < MAX_NO_OF_EXPONENTS; column++) {
        if (unit_exp[column] != 0) {

            UnitTypeConverter::ConverterType cType = UnitTypeConverter::GetExponentConverter(column);

            UnitTypeConverter *newConverter = NULL;
            switch (cType) {
              case UnitTypeConverter::PercentConverter:
              case UnitTypeConverter::PpmConverter:
                newConverter = RatioTypeConverter::MakeConverter(cType,
                                                                 unit_exp[column],
                                                                 isPrimitive);
                break;

              case UnitTypeConverter::OctaveConverter:
              case UnitTypeConverter::DecadeConverter:
                newConverter = ExpRatioTypeConverter::MakeConverter(cType,
                                                                    unit_exp[column],
                                                                    isPrimitive);
                break;
                
              case UnitTypeConverter::PercentFsConverter:
                newConverter = PercentFsTypeConverter::MakeConverter(cType,
                                                                     unit_exp[column],
                                                                     isPrimitive);
                break;
                
              case UnitTypeConverter::DbvConverter:
              case UnitTypeConverter::DbmvConverter:
              case UnitTypeConverter::DbuvConverter:
                newConverter = VoltsTypeConverter::MakeConverter(cType,
                                                                 unit_exp[column],
                                                                 isPrimitive);
                break;

              case UnitTypeConverter::DbmConverter:
                newConverter = WattsTypeConverter::MakeConverter(cType,
                                                                 unit_exp[column],
                                                                 isPrimitive);
                break;

              case UnitTypeConverter::DbConverter:
                newConverter = DbTypeConverter::MakeConverter(cType,
                                                              unit_exp[column],
                                                              isPrimitive);
                break;

              case UnitTypeConverter::Dbm0Converter:
              case UnitTypeConverter::Dbm0cConverter:
              case UnitTypeConverter::Dbm0pConverter:
              case UnitTypeConverter::Dbrnc0Converter:
              case UnitTypeConverter::DbcConverter:
              case UnitTypeConverter::DbCConverter:  
                newConverter = DbUnknownRefTypeConverter::MakeConverter(cType,
                                                                        unit_exp[column],
                                                                        isPrimitive);
                break;

              case UnitTypeConverter::DegreeConverter:
              case UnitTypeConverter::RadianConverter:
                newConverter = AngleTypeConverter::MakeConverter(cType,
                                                                 unit_exp[column],
                                                                 isPrimitive);
                break;
                
              default:
                // this is not one that is converted
                break;
            }
            if (newConverter)
                ExprTypeConverter::Append(converter, newConverter);
        }
    }

    if (converter)
        converter->primitive = isPrimitive;
    
    return converter;
}


ExprTypeConverter*
ExprTypeConverter::CombineAndConvert(ExprType &eType,
                                     const ExprTypeConverter *c1,
                                     const ExprTypeConverter *c2)
{
    // First see if any of the given exponents requires converters from external
    // format. When we combine types such as EXPR_EXP_RATIO or EXPR_DB with
    // reals, they show up in the resulting exponents array in their external
    // format. 
    ExprTypeConverter *converter = MakeConverter(eType.unit_exponents);

    if (converter)
        converter->convertTypeToInternal(eType);
    else {
        // If we didn't make a converter then it is possible that we have
        // some unit whose internal formats that may now be in their pure state
        // (I am not referring to this as "primitive" because some of the internal 
        // formats such as Watts, are not primitive units). These may require a type
        // converter. Note that if the call to MakeConverter made a converter then
        // this case is not possible.
        //
        // To try to keep this as simple as possible I am only going to call
        // this function for the converters whose types have an internal format
        // in the exponents array, namely, ratio, volts and watts. If we add
        // others later, then this will need to be updated.
        UnitTypeConverter *unitConverter = NULL;
        unitConverter =
            UnitTypeConverter::MakeMatchingConverter(UnitTypeConverter::RatioConverter,
                                                     eType.unit_exponents, c1, c2);
        if (unitConverter == NULL)
          unitConverter =
             UnitTypeConverter::MakeMatchingConverter(UnitTypeConverter::VoltsConverter,
                                                      eType.unit_exponents, c1, c2);
        if (unitConverter == NULL)
          unitConverter =
             UnitTypeConverter::MakeMatchingConverter(UnitTypeConverter::WattsConverter,
                                                      eType.unit_exponents, c1, c2);

        // If we made a converter then we are done, append it, convert the type
        // if needed and return.
        if (unitConverter != NULL) {
            ExprTypeConverter::Append(converter, unitConverter);

            // If we are here then by definition the external unit is primitive
            // (even thought the internal unit may not be)
            //converter->primitive = IsPrimitive(eType.unit_exponents);
            converter->primitive = TRUE;

            // We may need to do a type conversion, e.g. if we have a primitive
            // n_ratio, so handle that
            if (unitConverter->needsTypeConversion(converter->primitive))
                unitConverter->convertTypeToInternal(eType, converter->primitive);
            
            return converter;
        }
        
    }

    // Now see if we need to add any converters that we don't have yet.
    // This is only relevant for n_ratio combinations - so just deal with that
    // specific case. All the other combinations for types whose external and
    // internal types differ, revert to their internal type when combined.
    int ratioColumn =
            UnitTypeConverter::GetConverterColumn(UnitTypeConverter::RatioConverter);
    if (eType.unit_exponents[ratioColumn] != 0) {
        // make sure we have a ratio converter and make one if we don't
        int haveRatioConverter = 0;
        if (converter)
            for (int i = 0; i < converter->numConverters; i++) {
                const UnitTypeConverter *unitConv = (*converter)[i].dref();
                if (unitConv  &&
                    unitConv->derivesFrom() == UnitTypeConverter::RatioConverter)
                    haveRatioConverter = 1;
            }

        if (!haveRatioConverter) {
            int exp = eType.unit_exponents[ratioColumn];
            UnitTypeConverter *unitConverter =
                                 RatioTypeConverter::MakeConverter(c1, c2, exp);

            // if that didn't make a converter then something is wrong with the
            // converters we were passed.
            EV_ASSERT0(unitConverter != NULL, "Ratio converter creation failed!!");

            ExprTypeConverter::Append(converter, unitConverter);
        }
    }
    
    
    return converter;
}


/************************************************************
*
* First version...
*
ExprTypeConverter*
ExprTypeConverter::CombineAndConvert(ExprType &eType,
                                     const ExprTypeConverter *c1,
                                     const ExprTypeConverter *c2)
{
    ExprTypeConverter *converter = MakeConverter(eType.unit_exponents);

    int ratioColumn =
            UnitTypeConverter::GetConverterColumn(UnitTypeConverter::RatioConverter);
    if (!converter &&
        eType.unit_exponents[ratioColumn] == 1  &&
        IsPrimitive(eType.unit_exponents))
    {
        UnitTypeConverter *unitConverter = RatioTypeConverter::MakeConverter(c1, c2);

        // if that didn't make a converter then something is wrong with the
        // converters we were passed.
        EV_ASSERT0(unitConverter != NULL, "Ratio converter creation failed!!");

        // use the ratio converter to convert the type
        unitConverter->convertTypeToInternal(eType, TRUE);
        
        ExprTypeConverter::Append(converter, unitConverter);
        converter->primitive = TRUE;
        
        return converter;
    }
    
    // this array will keep track of which unit converters we already have
    int haveConverter[UnitTypeConverter::MaxUnitConverter];
    bzero((char*)haveConverter, sizeof(int)*UnitTypeConverter::MaxUnitConverter);

    if (converter) {
        // First convert any external types that we found to internal as needed
        converter->convertTypeToInternal(eType);
        
        // Now see if we need to replace any of the new converters based on
        // the original ones. 
        for (int i = 0; i < converter->numConverters; i++)
        {
          UnitTypeConverter *myUnitConv = (*converter)[i].dref();
          if (myUnitConv != NULL  &&
              myUnitConv->derivesFrom() != UnitTypeConverter::MaxUnitConverter) {
            // keep track of which converters we have so far
            haveConverter[myUnitConv->derivesFrom()] = 1;

            // Now see if we need to replace any of the new ones. Determined as follows.
            // If I have a new converter and an original one that both derive
            // from the same subtype, and the two are not the same type, then
            // replace the new one with the original type.
            int replaced = 0;
            for (int j = 0; j < 2  && !replaced; j++) {
              const ExprTypeConverter *conv = c1;
              if (j == 1)
                conv = c2;
              for (int k = 0; conv && k < conv->numConverters  &&  !replaced; k++) {
                const UnitTypeConverter *otherUnitConv = (*conv)[k].dref();
                if (otherUnitConv  &&
                    myUnitConv->derivesFrom() == otherUnitConv->derivesFrom() &&
                    myUnitConv->getConverterType() != otherUnitConv->getConverterType())
                {
                  (*converter)[i] = otherUnitConv->makeCopy(myUnitConv->getExponent());
                  myUnitConv->destruct();
                  replaced = 1;
                }
              }
            }
          }
        }
    }

    for (int column = 0; column < MAX_NO_OF_EXPONENTS; column++) {
        int expValue = eType.unit_exponents[column];
        if (expValue != 0) {
            int replaced = 0;
            for (int j = 0; j < 2  && !replaced; j++) {
              const ExprTypeConverter *conv = c1;
              if (j == 1)
                conv = c2;
              for (int k = 0; conv && k < conv->numConverters  &&  !replaced; k++) {
                const UnitTypeConverter *otherUnitConv = (*conv)[k].dref();
                ConverterType baseConverter = otherUnitConv->derivesFrom();
                if (otherUnitConv &&
                    baseConverter != UnitTypeConverter::MaxUnitConverter  &&
                    UnitTypeConverter::GetConverterColumn(baseConverter) == column  &&
                    !haveConverter[baseConverter])
                {
                  ExprTypeConverter::Append(converter,
                                            otherUnitConv->makeCopy(expValue));
                  haveConverter[otherUnitConv->derivesFrom()] = 1;
                  replaced = 1;
                }
              }
            }
        }
    }

    return converter;
}
************************************************************/



int ExprTypeConverter::operator==(const ExprTypeConverter &converter) const
{
    // must have the same number of converters or definitely not equal
    if (numConverters != converter.numConverters)
        return 0;
    
    // if there is only one converter its easy, just compare them
    if (numConverters == 0)
        // this shouldn't happen but if it does I guess they are equal
        return 1;

    if (numConverters == 1) {
        const UnitTypeConverter *myUnitConverter = (*this)[0].dref();
        const UnitTypeConverter *otherUnitConverter = converter[0].dref();
        
        // they should always be allocated, but handle even if they aren't
        if (myUnitConverter  &&  otherUnitConverter)
            return *myUnitConverter == *otherUnitConverter;
        else if (myUnitConverter == NULL  &&  otherUnitConverter == NULL)
            return 1;
        else
            return 0;
    }
    
    // more than one converter and it is not sufficient to compare the
    // corresponding entries...
    // so first make an int array that will keep track of which unit converters
    // in converter have already been matched.
    int *matched = new int[numConverters];
    bzero((char*)matched, sizeof(int)*numConverters);
    
    int foundMatch = 0;
    for (int i = 0; i < numConverters; i++)
    {
        const UnitTypeConverter *myUnitConverter = (*this)[i].dref();
        if (myUnitConverter != NULL) {
            foundMatch = 0;
            for (int j = 0; j < numConverters && !foundMatch; j++) {
                const UnitTypeConverter *otherUnitConverter = converter[j].dref();
                if (otherUnitConverter != NULL) {
                    if (*myUnitConverter == *otherUnitConverter &&
                        matched[j] == 0) {
                        // this otherUnitConverter matches and we haven't matched
                        // it already
                        matched[j] = 1;
                      foundMatch = 1;
                    }
                }
            }
            if (!foundMatch)
                break;
        }
    }

    delete [] matched;
    
    return foundMatch;
    
}

double ExprTypeConverter::convertValueToInternal(double value) const
{
    double newValue = value;
    for (int i = 0; i < GetSize(); i++) {
      const UnitTypeConverter *unitConverter = (*this)[i].dref();
      if (unitConverter != NULL)
        newValue = unitConverter->convertValueToInternal(newValue);
    }
    
    return newValue;
}

        
double ExprTypeConverter::convertValueToExternal(double value) const
{
    double newValue = value;
    //    for (int i = 0; i < GetSize(); i++) 
    for (int i = GetSize() - 1; i >= 0; i--) {
      const UnitTypeConverter *unitConverter = (*this)[i].dref();
      if (unitConverter != NULL)
        newValue = unitConverter->convertValueToExternal(newValue);
    }
    
    return newValue;
}


void ExprTypeConverter::convertTypeToInternal(ExprType &eType) const
{
    for (int i = 0; i < numConverters; i++) {
      const UnitTypeConverter *unitConverter = (*this)[i].dref();
      if (unitConverter != NULL)
        unitConverter->convertTypeToInternal(eType, isPrimitive());
    }
}


// This was not structured to handle complex units. Solving that will probably require
// updates to the method load/unload args and I'm not prepared to deal with that.
// I don't think it's an issue because almost no one uses complex units anyway
// let alone passing them to test methods.
const char* ExprTypeConverter::GetMethodInputValueConvFnName() const
{
  if (numConverters == 1)
    return (*this)[0].dref()->GetMethodInputValueConvFnName();
  else
    return "NULL";
}

ExprValueConversionFn ExprTypeConverter::GetMethodInputValueConvFn() const
{
  if (numConverters == 1)
    return (*this)[0].dref()->GetMethodInputValueConvFn();
  else
    return NULL;
}

const char* ExprTypeConverter::GetMethodOutputValueConvFnName() const
{
  if (numConverters == 1)
    return (*this)[0].dref()->GetMethodOutputValueConvFnName();
  else
    return "NULL";
}

ExprValueConversionFn ExprTypeConverter::GetMethodOutputValueConvFn() const
{
  if (numConverters == 1)
    return (*this)[0].dref()->GetMethodOutputValueConvFn();
  else
    return NULL;
}

const char*
ExprTypeConverter::printUnit(signed char unit_exp[MAX_NO_OF_EXPONENTS]) const
{
    char unitStr[100];
    char denomStr[100];
    unitStr[0] = '\0';
    denomStr[0] = '\0';
    
    for (int i = 0; i < GetSize(); i++) {
      const UnitTypeConverter *unitConverter = (*this)[i].dref();
      if (unitConverter != NULL) {
          if (unitConverter->getExponent() > 0)
              strcat(unitStr, unitConverter->printUnit(unit_exp, primitive));
          else if (unitConverter->getExponent() < 0)
              strcat(denomStr, unitConverter->printUnit(unit_exp, primitive));
      }
    }
    if (denomStr[0] != '\0') {
        strcat(unitStr, "/");
        strcat(unitStr, denomStr);
    }

    return EV_Buffer::Submit (unitStr);
}



/////////////////////////////////////////////////////////////////////////////////////
//
//
//
//                         UNIT TYPE CONVERTERS
//
//
//
/////////////////////////////////////////////////////////////////////////////////////
void UnitTypeConverter::Initialize()
{
    // Initialize static array UnitColumnToConverter.
    // For each column in the unit table, store the enum for the corresponding
    // UnitConverter. The entries for those units which have no corresponding
    // converter, are set to MaxUnitConverter.
    int column = 0;
    for (column = 0; column < MAX_NO_OF_EXPONENTS; column++)
        UnitColumnToConverter[column] = MaxUnitConverter;

    for (int table_index = 0; ExprType::exprUnits[table_index].name != NULL;
         table_index++)
    {
      // See if this table entry is one of the ones we are looking for.
      for (int i = 0; i < MaxUnitConverter; i++)
        if (strcmp(UnitTypeInfo[i].name, ExprType::exprUnits[table_index].name) == 0) {
          // Found one, so find the column whose value is 1.
          // That's the column that corresponds to this unit.
          // Obviously we assume that the exteranl form of the units that are
          // converted are primitive (i.e. have a value in only 1 column).
          for (column = 0; column < MAX_NO_OF_EXPONENTS; column++)
              if (ExprType::exprUnits[table_index].exponents[column] == 1) {
                UnitColumnToConverter[column] = UnitTypeInfo[i].type;
                UnitTypeInfo[i].unitColumnIndex = column;
              }
          // Now set the unit info row entry
          UnitTypeInfo[i].unitRowIndex = table_index;
        }
    }
    
    // Make sure we found everything, ok to have -1s if unit name is null string
    for (int i = 0; i < MaxUnitConverter; i++)
      if ((UnitTypeInfo[i].unitColumnIndex == -1  ||  UnitTypeInfo[i].unitRowIndex == -1)
          &&  UnitTypeInfo[i].name[0] != '\0')
          EV_ASSERT1(0,
                     "ExprType Converter couldn't find initialization data for entry %d",
                     i);
}

UnitTypeConverter::ConverterType UnitTypeConverter::GetExponentConverter(int column)
{
    if (column >= 0  &&  column < MAX_NO_OF_EXPONENTS)
        return UnitColumnToConverter[column];

    return MaxUnitConverter;
}


int UnitTypeConverter::GetConverterColumn(ConverterType type)
{
    return UnitTypeInfo[type].unitColumnIndex;
}



UnitTypeConverter*
UnitTypeConverter::MakeMatchingConverter(ConverterType cType,
                                         const signed char unit_exp[MAX_NO_OF_EXPONENTS],
                                         const ExprTypeConverter *c1,
                                         const ExprTypeConverter *c2)
{
    // see if we have an exact match of the exponents with the given type
    int tableRow = UnitTypeInfo[cType].unitRowIndex;
    int i = 0;
    for (i = 0; i < MAX_NO_OF_EXPONENTS; i++)
      if (unit_exp[i] != ExprType::exprUnits[tableRow].exponents[i])
          break;

    if (i == MAX_NO_OF_EXPONENTS)
        // copy the first matching converter we find - set its exponent to 1
        for (int k = 0; k < 2; k++) {
            const ExprTypeConverter *conv = c1;
            if (k == 1)
                conv = c2;
        
            for (int ii = 0; conv && ii < conv->getNumConverters(); ii++) {
                const UnitTypeConverter *unitConv = (*conv)[ii].dref();
                if (unitConv  &&  unitConv->derivesFrom(cType))
                    return unitConv->makeCopy(1);
            }
        }

    return NULL;
}



void UnitTypeConverter::destruct()
{
    SetVPtr();
    delete this;  
}


UnitTypeConverter::UnitTypeConverter(ConverterType ctype, ExprFundementalType ftype,
                                     int internalRow, int exp)
  : convType(ctype), fundType(ftype), internalUnitRow(internalRow), exponent(exp)
{
}


int UnitTypeConverter::operator==(const UnitTypeConverter &converter) const
{
    return convType == converter.convType  &&  exponent == converter.exponent;
}


void UnitTypeConverter::convertTypeToInternal(ExprType &et, boolean primitive) const
{
    if (needsTypeConversion(primitive))

        // This will reset the unit exponents for me
        // The FALSE tells SetType not to do type conversion - that's what
        // we're already doing...
        et.SetType(fundType, FALSE);
    
    else if (needsUnitConversion(primitive)) {
        
        et.unit_exponents[UnitTypeInfo[convType].unitColumnIndex] = 0;

        for (int c = 0; c < MAX_NO_OF_EXPONENTS; c++)
            et.unit_exponents[c] +=
                      ExprType::exprUnits[internalUnitRow].exponents[c] * exponent;

    }
    else
        ; // I don't think we should be here...
}

const char*
UnitTypeConverter::printUnit(signed char unit_exp[MAX_NO_OF_EXPONENTS],
                             boolean primitive) const
{
    char unitStr[100];
    unitStr[0] = '\0';

    // build the unit string
    int absExp = abs(exponent);
    for (int i = 0; i < absExp; i++)
        strcat(unitStr, UnitTypeInfo[convType].name);

    // If we converted the units, then there are elements in the units array for
    // this unit. We need to subtract out the relevant exponents so that
    // ExprType::PrintUnit doesn't print anything for this unit (we already did that).
    if (needsUnitConversion(primitive))
        for (int c = 0; c < MAX_NO_OF_EXPONENTS; c++)
            unit_exp[c] -= ExprType::exprUnits[internalUnitRow].exponents[c] * exponent;

    return EV_Buffer::Submit (unitStr);
}


const char* UnitTypeConverter::GetMethodInputValueConvFnName() const
{
  return UnitTypeInfo[convType].methodInputValueConvFnName;
}

ExprValueConversionFn UnitTypeConverter::GetMethodInputValueConvFn() const
{
  return UnitTypeInfo[convType].methodInputValueConvFn;
}

const char* UnitTypeConverter::GetMethodOutputValueConvFnName() const
{
  return UnitTypeInfo[convType].methodOutputValueConvFnName;
}

ExprValueConversionFn UnitTypeConverter::GetMethodOutputValueConvFn() const
{
  return UnitTypeInfo[convType].methodOutputValueConvFn;
}

void UnitTypeConverter::SetVPtr() const
{
    SetVPtr(this, convType);
}

boolean UnitTypeConverter::derivesFrom(ConverterType type) const
{
    SetVPtr();
    return v_derivesFrom(type);
}

UnitTypeConverter::ConverterType UnitTypeConverter::derivesFrom() const
{
    SetVPtr();
    return v_derivesFrom();
}

boolean UnitTypeConverter::v_derivesFrom(ConverterType) const
{
    return FALSE;
}


UnitTypeConverter::ConverterType UnitTypeConverter::v_derivesFrom() const
{
    return MaxUnitConverter;
}


UnitTypeConverter* UnitTypeConverter::makeCopy(int exp) const
{
    SetVPtr();
    int newExp = exp;
    if (newExp == 0)
        newExp = exponent;
    return v_makeCopy(newExp);
}
    
double UnitTypeConverter::convertValueToInternal(double value) const
{
    SetVPtr();
    return v_convertValueToInternal(value);
}

double UnitTypeConverter::convertValueToExternal(double value) const
{
    SetVPtr();
    return v_convertValueToExternal(value);
}

boolean UnitTypeConverter::needsTypeConversion(boolean primitive) const
{
    SetVPtr();
    return v_needsTypeConversion(primitive);
}

boolean UnitTypeConverter::needsUnitConversion(boolean primitive) const
{
    SetVPtr();
    return v_needsUnitConversion(primitive);
}




//////////////////////////////////////////////////////////////////////////////////
//
//
//
//                 RatioTypeConverter and its subclasses
//
//
//
//////////////////////////////////////////////////////////////////////////////////
RatioTypeConverter::~RatioTypeConverter()
{
}


RatioTypeConverter::RatioTypeConverter(ConverterType ctype, int exp, int factor)
  : UnitTypeConverter(ctype, EXPR_RATIO, UnitTypeInfo[RatioConverter].unitRowIndex, exp),
    ratioFactor(factor)
{
}

UnitTypeConverter* RatioTypeConverter::MakeConverter(ConverterType cType, int exponent,
                                                     boolean /*primitive*/)
{
    UnitTypeConverter *newConverter = NULL;

    // We always convert regardless of whether the type is primitive.
    switch(cType) {
      case PercentConverter:
        newConverter = new(BASE_SHARED_SHMINFO) PercentTypeConverter(exponent);
        break;
      case PpmConverter:
        newConverter = new(BASE_SHARED_SHMINFO) PpmTypeConverter(exponent);
        break;
      default:
        break;
    }
    return newConverter;
}


UnitTypeConverter* RatioTypeConverter::MakeConverter(const ExprTypeConverter *c1,
                                                     const ExprTypeConverter *c2,
                                                     int exponent)
{
    // copy the first ratio converter we find 
    for (int k = 0; k < 2; k++) {
        const ExprTypeConverter *conv = c1;
        if (k == 1)
            conv = c2;
        
        for (int i = 0; conv && i < conv->getNumConverters(); i++) {
            const UnitTypeConverter *unitConv = (*conv)[i].dref();
            if (unitConv  &&  unitConv->derivesFrom(RatioConverter))
                return unitConv->makeCopy(exponent);
        }
    }
    
    return NULL;
}



boolean RatioTypeConverter::v_derivesFrom(ConverterType type) const 
{
    if (type == RatioConverter)
        return TRUE;

    return FALSE;
}


RatioTypeConverter::ConverterType RatioTypeConverter::v_derivesFrom() const 
{
    return RatioConverter;
}


double RatioTypeConverter::v_convertValueToInternal(double value) const
{
     return (value / pow(ratioFactor, exponent));   
}

double RatioTypeConverter::v_convertValueToExternal(double value) const
{
    return (value * pow(ratioFactor, exponent));
}

boolean RatioTypeConverter::v_needsTypeConversion(boolean primitive) const
{
    // Type is converted to EXPR_RATIO when the unit is primitive
    if (primitive)
        return TRUE;

    return FALSE;
}

boolean RatioTypeConverter::v_needsUnitConversion(boolean primitive) const
{
    // If the unit is not primitive then the ratio portion of the
    // unit is converted to n_ratio
    if (!primitive)
        return TRUE;

    return FALSE;
}


PercentTypeConverter::~PercentTypeConverter()
{
}

PercentTypeConverter::PercentTypeConverter(int exp)
  : RatioTypeConverter(PercentConverter, exp, 100)
{
}


UnitTypeConverter* PercentTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) PercentTypeConverter(exp);
}


PpmTypeConverter::~PpmTypeConverter()
{
}

PpmTypeConverter::PpmTypeConverter(int exp)
  : RatioTypeConverter(PpmConverter, exp, 1000000)
{
}

UnitTypeConverter* PpmTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) PpmTypeConverter(exp);
}



//////////////////////////////////////////////////////////////////////////////////
//
//
//
//                        PercentFsTypeConverter
//
//
//
//////////////////////////////////////////////////////////////////////////////////
PercentFsTypeConverter::~PercentFsTypeConverter()
{
}

// Note the use of the PercentFs Row as the "internal" row index. Because there
// is only one unit, namely %FS, which is of type PercentFsRatio, I am able to use
// the same exponent for both the internal and external representation (unlike Ratio
// which includes both % and ppm and requires a separate unit n_ratio for its
// internal form).
PercentFsTypeConverter::PercentFsTypeConverter(int exp)
  : UnitTypeConverter(PercentFsConverter, EXPR_FS_RATIO,
                      UnitTypeInfo[PercentFsConverter].unitRowIndex, exp)
{
}


UnitTypeConverter* PercentFsTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) PercentFsTypeConverter(exp);
}


UnitTypeConverter* PercentFsTypeConverter::MakeConverter(ConverterType cType,
                                                         int exponent,
                                                         boolean /*primitive*/)
{
    UnitTypeConverter *newConverter = NULL;

    // We always convert regardless of whether the type is primitive.
    switch(cType) {
      case PercentFsConverter:
        newConverter = new(BASE_SHARED_SHMINFO) PercentFsTypeConverter(exponent);
        break;
      default:
        break;
    }
    return newConverter;
}


boolean PercentFsTypeConverter::v_derivesFrom(ConverterType type) const 
{
    if (type == PercentFsConverter)
        return TRUE;

    return FALSE;
}


PercentFsTypeConverter::ConverterType PercentFsTypeConverter::v_derivesFrom() const 
{
    return PercentFsConverter;
}


double PercentFsTypeConverter::v_convertValueToInternal(double value) const
{
     return (value / pow(100, exponent));   
}

double PercentFsTypeConverter::v_convertValueToExternal(double value) const
{
    return (value * pow(100, exponent));
}


boolean PercentFsTypeConverter::v_needsTypeConversion(boolean primitive) const
{
    // Type is converted to EXPR_FS_RATIO when the unit is primitive
    if (primitive)
        return TRUE;

    return FALSE;
}

boolean PercentFsTypeConverter::v_needsUnitConversion(boolean primitive) const
{
    // If the unit is not primitive then the %FS portion of the unit is not
    // actually converted because we set the internal row to be that same
    // as the %FS row. But we do normalize the value and treat this like a
    // converted unit.
    if (!primitive)
        return TRUE;
    
    return FALSE;
}



//////////////////////////////////////////////////////////////////////////////////
//
//
//
//                 ExpRatioTypeConverter and its subclasses
//
//
//
//////////////////////////////////////////////////////////////////////////////////
ExpRatioTypeConverter::~ExpRatioTypeConverter()
{
}

ExpRatioTypeConverter::ExpRatioTypeConverter(ConverterType ctype, int exp, int factor)
  : UnitTypeConverter(ctype, EXPR_EXP_RATIO,
                      UnitTypeInfo[ExpRatioConverter].unitRowIndex,
                      exp),
    ratioFactor(factor)
{
}

UnitTypeConverter* ExpRatioTypeConverter::MakeConverter(ConverterType cType,
                                                        int exponent,
                                                        boolean primitive)
{
    UnitTypeConverter *newConverter = NULL;

    // Convert only if primitive
    if (primitive) 
        switch(cType) {
          case OctaveConverter:
            newConverter = new(BASE_SHARED_SHMINFO) OctaveTypeConverter(exponent);
            break;
          case DecadeConverter:
            newConverter = new(BASE_SHARED_SHMINFO) DecadeTypeConverter(exponent);
            break;
          default:
            break;
        }
    
    return newConverter;
}

boolean ExpRatioTypeConverter::v_derivesFrom(ConverterType type) const 
{
    if (type == ExpRatioConverter)
        return TRUE;

    return FALSE;
}


ExpRatioTypeConverter::ConverterType ExpRatioTypeConverter::v_derivesFrom() const 
{
    return ExpRatioConverter;
}



double ExpRatioTypeConverter::v_convertValueToInternal(double value) const
{
    /*
     *
    // We know the exponent has to be 1 because we only created this
    // converter for primitive exponential ratios. We don't know what it
    // means to have octave or decades with exponents of anything
    // other than 1.
    return pow(ratioFactor, value);
     *
     */
    
    // There is no longer a value conversion for expontial ratios
    // We convert during evaluation now since this necessity is limited to
    // addition or subtraction of an exp ratio - this solved the problem
    // of needing them to be normalized when converted to EXPR_EXP_RATIO
    // and somehow converted back when recombined in a real.
    return value;
}

double ExpRatioTypeConverter::v_convertValueToExternal(double value) const
{
    /*
     *
    // What I need here is "log-base-ratioFactor of value", but we don't
    // have a general log function analogous to the general power function.
    // For the sake of this explanation, let mylog(a, x) mean "log-base-a of x"
    // Then use the conversion rule:              mylog(b, x)
    //                                mylog(a, x) = ---------
    //                                            mylog(b, a)
    // Hence, with this formula we can compute a log for any base using the
    // log of any other base.
    // Note that in the standard math library we have only log(x) which
    // computes natural log and log10(x) which computes log base 10. 
    return log(value)/log(ratioFactor);
     *
     */
    
    // There is no longer a value conversion for expontial ratios
    // We convert during evaluation now since this necessity is limited to
    // addition or subtraction of an exp ratio - this solved the problem
    // of needing them to be normalized when converted to EXPR_EXP_RATIO
    // and somehow converted back when recombined in a real.
    return value;
}



boolean ExpRatioTypeConverter::v_needsTypeConversion(boolean primitive) const
{
    // Type is converted to EXPR_EXP_RATIO when the unit is primitive
    if (primitive)
        return TRUE;

    return FALSE;
}

boolean ExpRatioTypeConverter::v_needsUnitConversion(boolean /*primitive*/) const
{
    // There are no unit conversions for exponential ratios
    // if they are not primitive we just let the user combine them like any
    // other engineering unit.
    return FALSE;
}


OctaveTypeConverter::~OctaveTypeConverter()
{
}

OctaveTypeConverter::OctaveTypeConverter(int exp)
  : ExpRatioTypeConverter(OctaveConverter, exp, 2)
{
}

UnitTypeConverter* OctaveTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) OctaveTypeConverter(exp);
}


DecadeTypeConverter::~DecadeTypeConverter()
{
}

DecadeTypeConverter::DecadeTypeConverter(int exp)
  : ExpRatioTypeConverter(DecadeConverter, exp, 10)
{
}

UnitTypeConverter* DecadeTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DecadeTypeConverter(exp);
}



//////////////////////////////////////////////////////////////////////////////////
//
//
//
//                      DbValueTypeConverter
//
//
//
//////////////////////////////////////////////////////////////////////////////////

DbValueTypeConverter::~DbValueTypeConverter()
{
}

DbValueTypeConverter::DbValueTypeConverter(ConverterType ctype,
                                           int internalRowIndex,
                                           int exp, int d, int m)
  : UnitTypeConverter(ctype, EXPR_REAL, internalRowIndex, exp),
    denominator(d), modifier(m)
{
}

UnitTypeConverter* DbValueTypeConverter::MakeConverter(ConverterType cType,
                                                        int exponent,
                                                        boolean /*primitive*/)
{
    UnitTypeConverter *newConverter = NULL;

    // Convert always regardless of primitive status
    switch(cType) {
      case DbvConverter:
        newConverter = new(BASE_SHARED_SHMINFO) DbvTypeConverter(exponent);
        break;
      case DbmvConverter:
        newConverter = new(BASE_SHARED_SHMINFO) DbmvTypeConverter(exponent);
        break;
      case DbuvConverter:
        newConverter = new(BASE_SHARED_SHMINFO) DbuvTypeConverter(exponent);
        break;
      case DbmConverter:
        newConverter = new(BASE_SHARED_SHMINFO) DbmTypeConverter(exponent);
        break;
      default:
        break;
    }
    
    return newConverter;
}



//
// The following examples should help explain the code in the next 2 value converters.
//
// dBV examples with value = 7 (** means "raised to the power of")
// 1. exponents = 1, i.e. 7dBV
//    7dBV == 10**(7/20)V
// 2. exponents = 2, i.e. 7dBVdBV  (dBV squared)
//    7dBVdBV = 7dBV * 1dBV = 10**(7/20) * 10**(1/20) V-squared
//                          = 10**(8/20) V-squared
//    Hence, for each power of dBV (>1), add 1 to the original value.
// 3. exponents = -1
//    7/dBV = 7 / 1dBV = 7 / [10 ** (1/20) V]
//                     = (7 * [10 ** (-1/20)]) / V
//
// dBm is exactly the same except
// 1. the denominator is 10 instead 20 in the fractional power of 10
// 2. the post-conversion unit is Watts instead of Volts
// 3. there is no milli or micro modifier for dBm
double DbValueTypeConverter::v_convertValueToInternal(double value) const
{
    double rtnValue = 0;

    // these dB units are only suppose to be primitive - so make sure
    //EV_ASSERT0(exponent == 1,
    //         "Invalid exponent discovered for a DbValueTypeConverter!!");
    if (exponent != 1)
        printf("Invalid exponent %d in DbValueTypeConverter!!!!!!!!!!\n", exponent);
    
    /*
     * here is the code for a general exponent... decided to simplify it
     * since we only allow exponent==1 now
     *
    if (exponent > 0)
        rtnValue = pow(10, (value + exponent - 1)/denominator);
    else  // exponents < 0
        // the denominator is cast to a double so we don't get integer division
        rtnValue = value * pow(10, exponent/(double)denominator);
    if (modifier != 0)
      rtnValue *= pow(10, modifier * exponent);
    
     *
     *
     */

    
    // First do dBV/dBm conversion, then take milli, micro, etc. modifiers into account
    rtnValue = pow(10, value/denominator);
    rtnValue *= pow(10, modifier);
    
    return rtnValue;
}

double DbValueTypeConverter::v_convertValueToExternal(double value) const
{
    double rtnValue = value;

    // these dB units are only suppose to be primitive - so make sure
    //EV_ASSERT0(exponent == 1,
    //         "Invalid exponent discovered for a DbValueTypeConverter!!");
    if (exponent != 1)
        printf("Invalid exponent %d in DbValueTypeConverter!!!!!!!!!!\n", exponent);
    
    /*
     * here is the code for a general exponent... decided to simplify it
     * since we only allow exponent==1 now
    
    // First take milli, micro, etc. modifiers into account
    if (modifier != 0)
        rtnValue /= pow(10, modifier * exponent);
    
    // Now do dBV/dBm conversion:
    if (exponent > 0)
        rtnValue = denominator * log10(rtnValue) - (exponent - 1);
    else  // exponents < 0, should not =0, but if it did this leaves value unchanged
        // the denominator is cast to a double so we don't get integer division
        rtnValue = rtnValue / pow(10, exponent/(double)denominator);
    
     *
     *
     */

    // First take milli, micro, etc. modifiers into account, then do dBV/dBm conversion:
    rtnValue /= pow(10, modifier);
    rtnValue = denominator * log10(rtnValue);
    
    return rtnValue;
}

boolean DbValueTypeConverter::v_needsTypeConversion(boolean /*primitive*/) const
{
    // Type is never converted
    return FALSE;
}

boolean DbValueTypeConverter::v_needsUnitConversion(boolean primitive) const
{
    // Note that the unit table mask restricts these units so that they
    // must be primitive, hence if we are here, primitive better be true
    //EV_ASSERT0(primitive,
    //    "dBV, dBmV, dBuV and dBm is part of a complex unit - this shouldn't happen!");
    if (!primitive)
        printf("dBV, dBmV, dBuV and dBm is part of a complex unit - this shouldn't happen!\n");
       
    // Unit is always converted 
    //    dBm is converted to Watts
    //    dBv, etc are converted to Volts
    return TRUE;
}




//////////////////////////////////////////////////////////////////////////////////
//
//
//
//             VoltsTypeConverter and its subclasses
//
//
//
//////////////////////////////////////////////////////////////////////////////////
VoltsTypeConverter::~VoltsTypeConverter()
{
}

VoltsTypeConverter::VoltsTypeConverter(ConverterType ctype, int exp, int m)
  : DbValueTypeConverter(ctype, UnitTypeInfo[VoltsConverter].unitRowIndex, exp, 20, m)
{
}


boolean VoltsTypeConverter::v_derivesFrom(ConverterType type) const 
{
    if (type == VoltsConverter)
        return TRUE;

    return FALSE;
}


VoltsTypeConverter::ConverterType VoltsTypeConverter::v_derivesFrom() const 
{
    return VoltsConverter;
}


//
//
// DbvTypeConverter
//
//
DbvTypeConverter::~DbvTypeConverter()
{
}

DbvTypeConverter::DbvTypeConverter(int exp)
  : VoltsTypeConverter(DbvConverter, exp, 0)
{
}

UnitTypeConverter* DbvTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DbvTypeConverter(exp);
}


//
//
// DbmvTypeConverter
//
//
DbmvTypeConverter::~DbmvTypeConverter()
{
}

DbmvTypeConverter::DbmvTypeConverter(int exp)
  : VoltsTypeConverter(DbmvConverter, exp, -3)
{
}

UnitTypeConverter* DbmvTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DbmvTypeConverter(exp);
}

//
//
// DbuvTypeConverter
//
//
DbuvTypeConverter::~DbuvTypeConverter()
{
}

DbuvTypeConverter::DbuvTypeConverter(int exp)
  : VoltsTypeConverter(DbuvConverter, exp, -6)
{
}

UnitTypeConverter* DbuvTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DbuvTypeConverter(exp);
}




//////////////////////////////////////////////////////////////////////////////////
//
//
//
//             WattsTypeConverter and its subclass
//
//
//
//////////////////////////////////////////////////////////////////////////////////
WattsTypeConverter::~WattsTypeConverter()
{
}

WattsTypeConverter::WattsTypeConverter(ConverterType ctype, int exp, int m)
  : DbValueTypeConverter(ctype, UnitTypeInfo[WattsConverter].unitRowIndex, exp, 10, m)
{
}

boolean WattsTypeConverter::v_derivesFrom(ConverterType type) const
{
    if (type == WattsConverter)
        return TRUE;
    
    return FALSE;
}


WattsTypeConverter::ConverterType WattsTypeConverter::v_derivesFrom() const
{
    return WattsConverter;
}



//
//
// DbmTypeConverter
//
//
DbmTypeConverter::~DbmTypeConverter()
{
}

DbmTypeConverter::DbmTypeConverter(int exp)
  : WattsTypeConverter(DbmConverter, exp, -3)
{
}

UnitTypeConverter* DbmTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DbmTypeConverter(exp);
}






//////////////////////////////////////////////////////////////////////////////////
//
//
//
//             DB converters
//
//
//
//////////////////////////////////////////////////////////////////////////////////
DbTypeConverter::~DbTypeConverter()
{
}

DbTypeConverter::DbTypeConverter(int exp)
  : UnitTypeConverter(DbConverter, EXPR_DB,
                      UnitTypeInfo[DbConverter].unitRowIndex,
                      exp)
{
}

UnitTypeConverter* DbTypeConverter::MakeConverter(ConverterType cType,
                                                  int exponent,
                                                  boolean primitive)
{
    UnitTypeConverter *newConverter = NULL;

    // Convert only if primitive
    if (primitive) 
        switch(cType) {
          case DbConverter:
            newConverter = new(BASE_SHARED_SHMINFO) DbTypeConverter(exponent);
            break;
          default:
            break;
        }
    
    return newConverter;
}


UnitTypeConverter* DbTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DbTypeConverter(exp);
}

double DbTypeConverter::v_convertValueToInternal(double value) const
{
    // there is no value conversion for dB
    return value;
}

double DbTypeConverter::v_convertValueToExternal(double value) const
{
    // there is no value conversion for dB
    return value;
}

boolean DbTypeConverter::v_needsTypeConversion(boolean primitive) const
{
    // Type is converted to EXPR_DB when the unit is primitive
    if (primitive)
        return TRUE;

    return FALSE;
}

boolean DbTypeConverter::v_needsUnitConversion(boolean /*primitive*/) const
{
    // There is no unit conversion for dB
    // if it is not primitive we just let the user combine them like any
    // other engineering unit.
    return FALSE;
}







//////////////////////////////////////////////////////////////////////////////////
//
//
//
//             DB Unknown Ref converters
//
//
//
//////////////////////////////////////////////////////////////////////////////////
DbUnknownRefTypeConverter::~DbUnknownRefTypeConverter()
{
}

DbUnknownRefTypeConverter::DbUnknownRefTypeConverter(ConverterType ctype, int exp)
  : UnitTypeConverter(ctype, EXPR_DB_UNKNOWN_REFERENCE,
                      UnitTypeInfo[DbUnknownRefConverter].unitRowIndex,
                      exp)
{
}

UnitTypeConverter* DbUnknownRefTypeConverter::MakeConverter(ConverterType cType,
                                                            int exponent,
                                                            boolean primitive)
{
    UnitTypeConverter *newConverter = NULL;

    // Convert only if primitive
    if (primitive) 
        switch(cType) {
          case Dbm0Converter:
            newConverter = new(BASE_SHARED_SHMINFO) Dbm0TypeConverter(exponent);
            break;
          case Dbm0cConverter:
            newConverter = new(BASE_SHARED_SHMINFO) Dbm0cTypeConverter(exponent);
            break;
          case Dbm0pConverter:
            newConverter = new(BASE_SHARED_SHMINFO) Dbm0pTypeConverter(exponent);
            break;
          case Dbrnc0Converter:
            newConverter = new(BASE_SHARED_SHMINFO) Dbrnc0TypeConverter(exponent);
            break;
          case DbcConverter:
            newConverter = new(BASE_SHARED_SHMINFO) DbcTypeConverter(exponent);
            break;
          case DbCConverter:
            newConverter = new(BASE_SHARED_SHMINFO) DbCTypeConverter(exponent);
            break;
          default:
            break;
        }
    
    return newConverter;
}

boolean DbUnknownRefTypeConverter::v_derivesFrom(ConverterType type) const
{
    if (type == DbUnknownRefConverter)
        return TRUE;
    
    return FALSE;
}


DbUnknownRefTypeConverter::ConverterType DbUnknownRefTypeConverter::v_derivesFrom() const
{
    return DbUnknownRefConverter;
}

double DbUnknownRefTypeConverter::v_convertValueToInternal(double value) const
{
    // there is no value conversion for dBs of unknown reference
    return value;
}

double DbUnknownRefTypeConverter::v_convertValueToExternal(double value) const
{
    // there is no value conversion for dBs of unknown reference
    return value;
}

boolean DbUnknownRefTypeConverter::v_needsTypeConversion(boolean primitive) const
{
    // Type is converted to EXPR_DB_UNKNOWN_REFERENCE when the unit is primitive
    if (primitive)
        return TRUE;

    return FALSE;
}

boolean DbUnknownRefTypeConverter::v_needsUnitConversion(boolean /*primitive*/) const
{
    // There is no unit conversion for dBs of unknown reference
    return FALSE;
}



//
//
// Dbm0TypeConverter
//
//
Dbm0TypeConverter::~Dbm0TypeConverter()
{
}

Dbm0TypeConverter::Dbm0TypeConverter(int exp)
  : DbUnknownRefTypeConverter(Dbm0Converter, exp)
{
}

UnitTypeConverter* Dbm0TypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) Dbm0TypeConverter(exp);
}


//
//
// Dbm0cTypeConverter
//
//
Dbm0cTypeConverter::~Dbm0cTypeConverter()
{
}

Dbm0cTypeConverter::Dbm0cTypeConverter(int exp)
  : DbUnknownRefTypeConverter(Dbm0cConverter, exp)
{
}

UnitTypeConverter* Dbm0cTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) Dbm0cTypeConverter(exp);
}




//
//
// Dbm0pTypeConverter
//
//
Dbm0pTypeConverter::~Dbm0pTypeConverter()
{
}

Dbm0pTypeConverter::Dbm0pTypeConverter(int exp)
  : DbUnknownRefTypeConverter(Dbm0pConverter, exp)
{
}

UnitTypeConverter* Dbm0pTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) Dbm0pTypeConverter(exp);
}




//
//
// Dbrnc0TypeConverter
//
//
Dbrnc0TypeConverter::~Dbrnc0TypeConverter()
{
}

Dbrnc0TypeConverter::Dbrnc0TypeConverter(int exp)
  : DbUnknownRefTypeConverter(Dbrnc0Converter, exp)
{
}

UnitTypeConverter* Dbrnc0TypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) Dbrnc0TypeConverter(exp);
}




//
//
// DbcTypeConverter
//
//
DbcTypeConverter::~DbcTypeConverter()
{
}

DbcTypeConverter::DbcTypeConverter(int exp)
  : DbUnknownRefTypeConverter(DbcConverter, exp)
{
}

UnitTypeConverter* DbcTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DbcTypeConverter(exp);
}




//
//
// DbCTypeConverter
//
//
DbCTypeConverter::~DbCTypeConverter()
{
}

DbCTypeConverter::DbCTypeConverter(int exp)
  : DbUnknownRefTypeConverter(DbCConverter, exp)
{
}

UnitTypeConverter* DbCTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DbCTypeConverter(exp);
}


//////////////////////////////////////////////////////////////////////////////////
//
//
//
//                 AngularTypeConverter and its subclasses
//
//
//
//////////////////////////////////////////////////////////////////////////////////
AngleTypeConverter::~AngleTypeConverter()
{
}

AngleTypeConverter::AngleTypeConverter(ConverterType ctype, int exp, double cFactor)
  : UnitTypeConverter(ctype, EXPR_REAL, UnitTypeInfo[AngularConverter].unitRowIndex, exp),
    convFactor(cFactor)
{
}

UnitTypeConverter* AngleTypeConverter::MakeConverter(ConverterType cType, int exponent,
                                                     boolean /*primitive*/)
{
    UnitTypeConverter *newConverter = NULL;

    // We always convert regardless of whether the type is primitive.
    switch(cType) {
      case DegreeConverter:
        newConverter = new(BASE_SHARED_SHMINFO) DegreeTypeConverter(exponent);
        break;
      case RadianConverter:
        newConverter = new(BASE_SHARED_SHMINFO) RadianTypeConverter(exponent);
        break;
      default:
        break;
    }
    return newConverter;
}

boolean AngleTypeConverter::v_derivesFrom(ConverterType type) const 
{
    if (type == AngularConverter)
        return TRUE;

    return FALSE;
}


AngleTypeConverter::ConverterType AngleTypeConverter::v_derivesFrom() const 
{
    return AngularConverter;
}


double AngleTypeConverter::v_convertValueToInternal(double value) const
{
     return value / convFactor;
}

double AngleTypeConverter::v_convertValueToExternal(double value) const
{
    return value * convFactor;
}

boolean AngleTypeConverter::v_needsTypeConversion(boolean /*primitive*/) const
{
    // Type is never converted - angles just remain as real
    return FALSE;
}

boolean AngleTypeConverter::v_needsUnitConversion(boolean /*primitive*/) const
{
    // The unit is always converted to n_angle
    // unit is converted to n_ratio
    return TRUE;
}


DegreeTypeConverter::~DegreeTypeConverter()
{
}

DegreeTypeConverter::DegreeTypeConverter(int exp)
  : AngleTypeConverter(DegreeConverter, exp, 1.0)
{
}

UnitTypeConverter* DegreeTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) DegreeTypeConverter(exp);
}



RadianTypeConverter::~RadianTypeConverter()
{
}

RadianTypeConverter::RadianTypeConverter(int exp)
  : AngleTypeConverter(RadianConverter, exp, M_PI/180.0)
{
    // Notes: 1. M_PI is defined in math.h
    //        2. Conversions:  x degrees = x * M_PI/180 radians
}

UnitTypeConverter* RadianTypeConverter::v_makeCopy(int exp) const
{
    return new(BASE_SHARED_SHMINFO) RadianTypeConverter(exp);
}


