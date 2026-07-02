#pragma once
#include "LT.h"
#include "IT.h"
#include "In.h"
#include "Log.h"
#include "FST.h"

#define TYPE_DIGIT		"number"
#define TYPE_STRING		"line"
#define TYPE_CHAR		"char"
#define TYPE_VOID		"proc"
#define CONCAT			"concat"
#define POW				"poww"
#define COMPARE			"compare"
#define ATOII			"atoii"
#define MAIN			"main"
#define LENGHT			"slength"
#define COPY			"copystr"


#define ISTYPE(str) ( !strcmp(str, TYPE_DIGIT) || !strcmp(str, TYPE_STRING)|| !strcmp(str, TYPE_CHAR) )

namespace Lexer
{
	struct LEX
	{
		LT::LexTable lextable;
		IT::IdTable	idtable;
		LEX() {
			lextable.size = 0;
			lextable.table = nullptr;
			idtable.size = 0;
			idtable.table = nullptr;
		}
	};
	struct Graph
	{
		char lexema;
		FST::FST graph;
	};

	IT::Entry* getEntry
	(
		Lexer::LEX& tables,
		char lex,
		char* id,
		char* idtype,
		bool isParam,
		bool isFunc,
		Log::LOG log,
		int line,
		int col, 
		bool& rc_err,
		In::IN& in,
		int i_idx
	);

	struct ERROR_S
	{
		int id;
		char message[ERROR_MAXSIZE_MESSAGE];
		struct
		{
			short line = -1;
			short col = -1;
		} position;
	};
	bool analyze(LEX& tables, In::IN& in, Log::LOG& log, Parm::PARM& parm);
	int	getIndexInLT(LT::LexTable& lextable, int itTableIndex);
};