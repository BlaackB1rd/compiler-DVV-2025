#pragma once
#include "LT.h"
#include "IT.h"
#include "LexAnalysis.h"
#include "Log.h"
#include "Parm.h"
#include <fstream>
#include <string>

#define SEPSTR(x) "\n;----------- " + std::string(x) + " ------------\n"

#define BEGIN ".586\n"\
".model flat, stdcall\n"\
"includelib \"../Debug/StaticLibrary.lib\"\n"\
"ExitProcess PROTO :DWORD\n"\
".stack 4096\n"

#define END "\nend main"

#define EXTERN "\n outlich PROTO : SDWORD"\
"\n outrad PROTO : DWORD"\
"\n slength PROTO : DWORD, : DWORD"\
"\n atoii PROTO : DWORD, : DWORD"\
"\n copystr PROTO : DWORD, : DWORD"\
"\n compare PROTO : DWORD, : DWORD, : DWORD"\
"\n concat PROTO : DWORD, : DWORD, : DWORD"\
"\n poww PROTO : DWORD, : DWORD\n"

#define CONST ".const\n\tnewline byte 13, 10, 0"
#define DATA ".data\n\tbuffer byte 256 dup(0)\n\ttemp_switch sdword 0\n"
#define CODE ".code"

namespace Gener
{
	void CodeGeneration(Lexer::LEX& tables, Parm::PARM& parm, Log::LOG& log);
};