// Container class for faproc communication bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{

    class UTL_FAPROC
    {
    public:
	UTL_FAPROC();
	~UTL_FAPROC();




	static BoolS Invoke(const StringS &Command);



	static BoolM Invoke(const StringM &Command);


	static BoolS Invoke(const StringS &Command, const StringS &Param);


	static BoolM Invoke(const StringM &Command, const StringM &Param); 



	static BoolS Set(const StringS &Token, const IntS &Value);



	static BoolM Set(const StringM &Token, const IntM &Value);


	static BoolS Set(const StringS &Token, const StringS &Value);


	static BoolM Set(const StringM &Token, const StringM &Value);



	static BoolS Get(const StringS &Token, StringSRef Value);



	static BoolM Get(const StringM &Token, StringMRef Value);


	static BoolS Get(const StringS &Token, IntSRef Value);


	static BoolM Get(const StringM &Token, IntMRef Value);



	static BoolS SendCommand(const StringS &Command, const StringS &SVal, const IntS &IVal, const BoolS BVal);
    };

    extern UTL_FAPROC FAPROC; /* Instantiated class for "FAPROC.*" built-in prober/handler functions */
}

