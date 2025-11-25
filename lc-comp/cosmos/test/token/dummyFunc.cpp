// dummyFunc.cpp : Dummy functions remoted from main source 
//                  so optimizer does not remove from execution loops.
#include "cosmlib/token/Token.h"
#include <map>
#include <iostream>

int dummyFunc(LTXC::Cosmos::Token::KeyType i) {
	return (int) i & 0xffff;
}
