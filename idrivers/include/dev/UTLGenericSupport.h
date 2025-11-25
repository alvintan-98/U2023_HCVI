#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

// @cond INTERNAL
#include "UTLProperty.h"
#include "cosmlib/string_util/PooledString.h"

namespace UTL
{

	static const   char *GENERIC_NAME              =       "generic";
    //      define enums outside of the class

    enum GENERIC_PR {
        GENERIC_PR_INVALID = -1, 
        GENERIC_PR_VFORCE_ID,
        GENERIC_PR_VRANGE_ID,
        GENERIC_PR_IFORCE_ID,
        GENERIC_PR_IRANGE_ID,
        NUM_GENERIC_PROPS               //      total number of GENERIC properties
    };

    class UTL_TOKENVAL_NEST : public UTL_GENERIC_STRUCT {
    public:
        class ElemVal {
            LTXC::Cosmos::PooledString _token;
            BasicVar           _value;
            UTL_TOKENVAL_NEST *_subLevel;
        public:
            virtual ~ElemVal();              // SubLevel deleted on destruction.
            ElemVal();
            ElemVal(const LTXC::Cosmos::PooledString&); // Token name.
            ElemVal(const LTXC::Cosmos::PooledString&, const BasicVar&);

            virtual bool isValid()   const; // True if token and value / subField has any data.

            bool isVoid()      const; // True if value is UTL_VOID

            bool isBoolS()     const; // True if value is or can be const mapped to this type.
            bool isBoolS1D()   const; // True if value is or can be const mapped to this type.
            bool isBoolM()     const; // True if value is or can be const mapped to this type.
            bool isBoolM1D()   const; // True if value is or can be const mapped to this type.

            bool isIntS()      const; // True if value is or can be const mapped to this type.
            bool isIntS1D()    const; // True if value is or can be const mapped to this type.
            bool isIntS2D()    const; // True if value is or can be const mapped to this type.
            bool isIntM()      const; // True if value is or can be const mapped to this type.
            bool isIntM1D()    const; // True if value is or can be const mapped to this type.
            bool isIntM2D()    const; // True if value is or can be const mapped to this type.

            bool isFloatS()    const; // True if value is or can be const mapped to this type.
            bool isFloatS1D()  const; // True if value is or can be const mapped to this type.
            bool isFloatS2D()  const; // True if value is or can be const mapped to this type.
            bool isFloatM()    const; // True if value is or can be const mapped to this type.
            bool isFloatM1D()  const; // True if value is or can be const mapped to this type.
            bool isFloatM2D()  const; // True if value is or can be const mapped to this type.

            bool isStringS()   const; // True if value is or can be const mapped to this type.
            bool isStringS1D() const; // True if value is or can be const mapped to this type.
            bool isStringS2D() const; // True if value is or can be const mapped to this type.
            bool isStringM()   const; // True if value is or can be const mapped to this type.
            bool isStringM1D() const; // True if value is or can be const mapped to this type.
            bool isStringM2D() const; // True if value is or can be const mapped to this type.

            bool isNested()   const; // True if subLevel is valid

            const LTXC::Cosmos::PooledString &token() const { return _token; }
            const UTL_TOKENVAL_NEST &getSubLevel() const; // Default returns empty sublevel.

            //-------------------------------------------------------
            // Const read access.
            const BasicVar  &getBasicVar()  const { return _value; } 

            const BoolS     &getBoolS()     const; // Return value or Null_Val if not const ref mapable.
            const BoolS1D   &getBoolS1D()   const; // Return value or Null_Val if not const ref mapable.
            const BoolM     &getBoolM()     const; // Return value or Null_Val if not const ref mapable.
            const BoolM1D   &getBoolM1D()   const; // Return value or Null_Val if not const ref mapable.

            const IntS      &getIntS()      const; // Return value or Null_Val if not const ref mapable.
            const IntS1D    &getIntS1D()    const; // Return value or Null_Val if not const ref mapable.
            const IntS2D    &getIntS2D()    const; // Return value or Null_Val if not const ref mapable.
            const IntM      &getIntM()      const; // Return value or Null_Val if not const ref mapable.
            const IntM1D    &getIntM1D()    const; // Return value or Null_Val if not const ref mapable.
            const IntM2D    &getIntM2D()    const; // Return value or Null_Val if not const ref mapable.

            const FloatS    &getFloatS()    const; // Return value or Null_Val if not const ref mapable.
            const FloatS1D  &getFloatS1D()  const; // Return value or Null_Val if not const ref mapable.
            const FloatS2D  &getFloatS2D()  const; // Return value or Null_Val if not const ref mapable.
            const FloatM    &getFloatM()    const; // Return value or Null_Val if not const ref mapable.
            const FloatM1D  &getFloatM1D()  const; // Return value or Null_Val if not const ref mapable.
            const FloatM2D  &getFloatM2D()  const; // Return value or Null_Val if not const ref mapable.

            const StringS   &getStringS()   const; // Return value or Null_Val if not const ref mapable.
            const StringS1D &getStringS1D() const; // Return value or Null_Val if not const ref mapable.
            const StringS2D &getStringS2D() const; // Return value or Null_Val if not const ref mapable.
            const StringM   &getStringM()   const; // Return value or Null_Val if not const ref mapable.
            const StringM1D &getStringM1D() const; // Return value or Null_Val if not const ref mapable.
            const StringM2D &getStringM2D() const; // Return value or Null_Val if not const ref mapable.

            //-------------------------------------------------------
            // Write access.
            BasicVar &accessBasicVar() { return _value; } 

            BoolS     *accessBoolS();    // Return pointer to modifiable value or Null if not correct type.
            BoolS1D   *accessBoolS1D();  // Return pointer to modifiable value or Null if not correct type.
            BoolM     *accessBoolM();    // Return pointer to modifiable value or Null if not correct type.
            BoolM1D   *accessBoolM1D();  // Return pointer to modifiable value or Null if not correct type.

            IntS      *accessIntS();     // Return pointer to modifiable value or Null if not correct type.
            IntS1D    *accessIntS1D();   // Return pointer to modifiable value or Null if not correct type.
            IntS2D    *accessIntS2D();   // Return pointer to modifiable value or Null if not correct type.
            IntM      *accessIntM();     // Return pointer to modifiable value or Null if not correct type.
            IntM1D    *accessIntM1D();   // Return pointer to modifiable value or Null if not correct type.
            IntM2D    *accessIntM2D();   // Return pointer to modifiable value or Null if not correct type.

            FloatS    *accessFloatS();   // Return pointer to modifiable value or Null if not correct type.
            FloatS1D  *accessFloatS1D(); // Return pointer to modifiable value or Null if not correct type.
            FloatS2D  *accessFloatS2D(); // Return pointer to modifiable value or Null if not correct type.
            FloatM    *accessFloatM();   // Return pointer to modifiable value or Null if not correct type.
            FloatM1D  *accessFloatM1D(); // Return pointer to modifiable value or Null if not correct type.
            FloatM2D  *accessFloatM2D(); // Return pointer to modifiable value or Null if not correct type.

            StringS   *accessStringS();   // Return pointer to modifiable value or Null if not correct type.
            StringS1D *accessStringS1D(); // Return pointer to modifiable value or Null if not correct type.
            StringS2D *accessStringS2D(); // Return pointer to modifiable value or Null if not correct type.
            StringM   *accessStringM();   // Return pointer to modifiable value or Null if not correct type.
            StringM1D *accessStringM1D(); // Return pointer to modifiable value or Null if not correct type.
            StringM2D *accessStringM2D(); // Return pointer to modifiable value or Null if not correct type.

            //-------------------------------------------------------

            void setToken(const LTXC::Cosmos::PooledString&);
            void setVal  (const BasicVar&);
            void stuffSub(UTL_TOKENVAL_NEST*); // Element now owns TokenVal nest.
            UTL_TOKENVAL_NEST *access(); // Allows access without ownership
            UTL_TOKENVAL_NEST *takeSub(); // Clears pointer.
            void clearSub(bool deleteSub=true);

            virtual void print(std::ostream&, bool, const std::string&) const;

            ElemVal(const ElemVal&) = delete;
            ElemVal &operator=(const ElemVal&) = delete;
        };

        UTL_TOKENVAL_NEST();
        virtual ~UTL_TOKENVAL_NEST();

        int size() const;
        const ElemVal &operator[](int) const; // Returns empty val is index is out of bounds
        const ElemVal &operator[](const LTXC::Cosmos::PooledString&) const; // Return first element with name, otherwise returns empty val.
        ElemVal *access(int); // Returns 0 if index is out of bounds.
        ElemVal *access(const LTXC::Cosmos::PooledString&); // Return first element with name, otherwise returns 0
        virtual ElemVal &pushBack(const LTXC::Cosmos::PooledString&);
        void clear();

        virtual void print(std::ostream&, bool xmlFormat=true, const std::string &offs="") const;

        UTL_TOKENVAL_NEST(const UTL_TOKENVAL_NEST&)            = delete; // Copy not supported.
        UTL_TOKENVAL_NEST &operator=(const UTL_TOKENVAL_NEST&) = delete; // Assignment not supported.

    protected:
        std::vector<ElemVal*> _elemTable;
    };
}
// @endcond
