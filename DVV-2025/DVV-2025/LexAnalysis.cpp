#include "LexAnalysis.h"
#include "Graphs.h"
#include "Error.h"
#include "Log.h"
#include <stack>
#include <string>

#pragma warning(disable : 4996)

int DecimicalNotation(std::string input, int scaleofnot) {
	try {
		if (input.empty()) return 0;
		bool isNegative = input[0] == '-';
		int prefixOffset = 0;
		int checkPos = isNegative ? 1 : 0;

		if (input.size() > checkPos + 1 && input[checkPos] == '0') {
			char next = input[checkPos + 1];
			if (next == 'b' || next == 'B') {
				prefixOffset = 2;
			}
		}

		std::string cleanStr = input.substr((isNegative ? 1 : 0) + prefixOffset);
		int value = std::stoi(cleanStr, nullptr, scaleofnot);
		return isNegative ? -value : value;
	}
	catch (...) {
		return 0;
	}
}

namespace Lexer
{
	Graph graphs[N_GRAPHS] =
	{
		{ LEX_SEPARATORS, FST::FST(GRAPH_SEPARATORS) },
		{ LEX_LITERAL, FST::FST(GRAPH_INT_LITERAL) },
		{ LEX_LITERAL, FST::FST(GRAPH_STRING_LITERAL) },
		{ LEX_LITERAL, FST::FST(GRAPH_CHAR_LITERAL) },
		{ LEX_VAR, FST::FST(GRAPH_VAR) },
		{ LEX_MAIN, FST::FST(GRAPH_MAIN) },
		{ LEX_ID_TYPE, FST::FST(GRAPH_NUMBER) },
		{ LEX_ID_TYPE, FST::FST(GRAPH_STRING) },
		{ LEX_ID_TYPE, FST::FST(GRAPH_CHAR) },
		{ LEX_FUNCTION, FST::FST(GRAPH_FUNCTION) },
		{ LEX_VOID, FST::FST(GRAPH_VOID) },
		{ LEX_RETURN, FST::FST(GRAPH_RETURN) },
		{ LEX_WRITE, FST::FST(GRAPH_WRITE) },
		{ LEX_NEWLINE, FST::FST(GRAPH_NEWLINE) },
		{ LEX_LITERAL_BIN, FST::FST(GRAPH_BIN_LITERAL) },
		{ LEX_CONDITION, FST::FST(GRAPH_KEYWORD_IS) },
		{ LEX_ISTRUE, FST::FST(GRAPH_KEYWORD_ISTRUE) },
		{ LEX_ISFALSE, FST::FST(GRAPH_KEYWORD_ISFALSE) },
		{ LEX_CYCLE, FST::FST(GRAPH_KEYWORD_CYCLE) },
		{ LEX_SWITCH, FST::FST(GRAPH_KEYWORD_SWITCH) },
		{ LEX_CASE, FST::FST(GRAPH_KEYWORD_CASE) },
		{ LEX_BREAK, FST::FST(GRAPH_KEYWORD_BREAK) },
		{ LEX_DEFAULT, FST::FST(GRAPH_KEYWORD_DEFAULT) },
		{ LEX_ID, FST::FST(GRAPH_ID) }
	};

	char* getScopeName(IT::IdTable idtable, char* prevword)
	{
		static char main_scope[] = "main";
		if (strcmp(prevword, MAIN) == 0)
			return main_scope;

		for (int i = idtable.size - 1; i >= 0; i--)
		{
			if (idtable.table[i].idtype == IT::IDTYPE::F)
			{
				if (strcmp(idtable.table[i].id, prevword) == 0)
					return idtable.table[i].id;
			}
		}
		return nullptr;
	}

	int getLiteralIndex(IT::IdTable ittable, char* value, IT::IDDATATYPE type, Log::LOG log, int line)
	{
		for (int i = 0; i < ittable.size; i++)
		{
			if (ittable.table[i].idtype == IT::IDTYPE::L && ittable.table[i].iddatatype == type)
			{
				switch (type)
				{
				case IT::IDDATATYPE::INT: {
					if (ittable.table[i].value.vint == atoi(value))
						return i;
					break;
				}
				case IT::IDDATATYPE::STR:
				case IT::IDDATATYPE::CHAR:
					char buf[STR_MAXSIZE];
					unsigned len = strlen(value);
					if (len > 2) {
						for (unsigned j = 1; j < len - 1; j++)
							buf[j - 1] = value[j];
						buf[len - 2] = IN_CODE_NULL;
					}
					else {
						buf[0] = IN_CODE_NULL;
					}
					if (strcmp(ittable.table[i].value.vstr.str, buf) == 0)
						return i;
					break;
				}
			}
		}
		return NULLIDX_TI;
	}

	IT::IDDATATYPE getType(char* curword, char* idtype)
	{
		if (idtype) {
			if (!strcmp(TYPE_VOID, idtype)) return IT::IDDATATYPE::PROC;
			if (!strcmp(TYPE_STRING, idtype)) return IT::IDDATATYPE::STR;
			if (!strcmp(TYPE_CHAR, idtype)) return IT::IDDATATYPE::CHAR;
			if (!strcmp(TYPE_DIGIT, idtype)) return IT::IDDATATYPE::INT;
		}

		if (isdigit(*curword) || *curword == LEX_MINUS)
			return IT::IDDATATYPE::INT;
		else if (*curword == IN_CODE_QUOTE)
			return IT::IDDATATYPE::STR;
		else if (*curword == IN_CODE_QUOTE2)
			return IT::IDDATATYPE::CHAR;

		return IT::IDDATATYPE::UNDEF;
	}

	int getIndexInLT(LT::LexTable& lextable, int itTableIndex)
	{
		if (itTableIndex == NULLIDX_TI)
			return lextable.size;
		for (int i = 0; i < lextable.size; i++)
			if (itTableIndex == lextable.table[i].idxTI)
				return i;
		return NULLIDX_TI;
	}

	bool isLiteral(char* id)
	{
		if (isdigit(*id) || *id == IN_CODE_QUOTE || *id == IN_CODE_QUOTE2 || *id == LEX_MINUS)
			return true;
		return false;
	}

	IT::STDFNC getStandFunction(char* id)
	{
		if (!strcmp(POW, id)) return IT::STDFNC::F_POW;
		if (!strcmp(COMPARE, id)) return IT::STDFNC::F_COMPARE;
		if (!strcmp(CONCAT, id)) return IT::STDFNC::F_CONCAT;
		if (!strcmp(LENGHT, id)) return IT::STDFNC::F_LENGHT;
		if (!strcmp(ATOII, id)) return IT::STDFNC::F_ATOII;
		if (!strcmp(COPY, id)) return IT::STDFNC::F_COPY;
		return IT::STDFNC::F_NOT_STD;
	}

	char* getNextLiteralName()
	{
		static int literaldigit = 1;
		char* buf = new char[SCOPED_ID_MAXSIZE];
		char lich[10] = { 0 };
		strcpy_s(buf, SCOPED_ID_MAXSIZE, "LTRL");
		_itoa_s(literaldigit++, lich, 10);
		strcat_s(buf, SCOPED_ID_MAXSIZE, lich);
		return buf;
	}

	IT::Entry* getEntry(
		Lexer::LEX& tables,
		char lex,
		char* id,
		char* unused_idtype,
		bool isParam,
		bool isFunc,
		Log::LOG log,
		int line,
		int col, 
		bool& lex_ok,
		In::IN& in,
		int i_idx)
	{
		char* idtype = nullptr;
		if (isFunc && i_idx > 1) {
			if (strcmp(in.words[i_idx - 1].word, "function") == 0)
				idtype = in.words[i_idx - 2].word;
			else
				idtype = in.words[i_idx - 1].word;
		}
		else if (i_idx > 0) {
			idtype = in.words[i_idx - 1].word;
		}

		IT::IDDATATYPE type = getType(id, idtype);
		int index = IT::isId(tables.idtable, id);

		if (lex == LEX_LITERAL)
			index = getLiteralIndex(tables.idtable, id, type, log, line);

		if (index != NULLIDX_TI)
			return nullptr;

		IT::Entry* itentry = new IT::Entry;
		itentry->iddatatype = type;
		itentry->idxfirstLE = getIndexInLT(tables.lextable, index);

		if (lex == LEX_LITERAL)
		{
			bool int_ok = IT::SetValue(itentry, id);
			if (!int_ok) {
				
				Log::writeError(log.stream, Error::GetError(313, line, col)); lex_ok = false;
			}

			if (itentry->iddatatype == IT::IDDATATYPE::CHAR) {
				if (itentry->value.vstr.len == 0) {
					
					Log::writeError(log.stream, Error::GetError(310, line, col)); lex_ok = false;
				}
				if (itentry->value.vstr.len > CHAR_MAXSIZE) {
					
					Log::writeError(log.stream, Error::GetError(319, line, col)); lex_ok = false;
				}
			}
			strcpy_s(itentry->id, getNextLiteralName());
			itentry->idtype = IT::IDTYPE::L;
		}
		else
		{
			if (type == IT::IDDATATYPE::STR || type == IT::IDDATATYPE::CHAR) {
				strcpy_s(itentry->value.vstr.str, "");
				itentry->value.vstr.len = STR_DEFAULT;
			}
			else {
				itentry->value.vint = INT_DEFAULT;
			}

			if (isFunc) {
				IT::STDFNC stdfunc = getStandFunction(id);
				if (stdfunc != IT::STDFNC::F_NOT_STD) {
					itentry->idtype = IT::IDTYPE::S;
					switch (stdfunc) {
					case IT::STDFNC::F_POW: itentry->iddatatype = POW_TYPE; itentry->value.params.count = POW_PARAMS_CNT; itentry->value.params.types = new IT::IDDATATYPE[POW_PARAMS_CNT]; for (int k = 0; k < POW_PARAMS_CNT; k++) itentry->value.params.types[k] = IT::POW_PARAMS[k]; break;
					case IT::STDFNC::F_CONCAT: itentry->iddatatype = CONCAT_TYPE; itentry->value.params.count = CONCAT_PARAMS_CNT; itentry->value.params.types = new IT::IDDATATYPE[CONCAT_PARAMS_CNT]; for (int k = 0; k < CONCAT_PARAMS_CNT; k++) itentry->value.params.types[k] = IT::CONCAT_PARAMS[k]; break;
					case IT::STDFNC::F_COMPARE: itentry->iddatatype = COMPARE_TYPE; itentry->value.params.count = COMPARE_PARAMS_CNT; itentry->value.params.types = new IT::IDDATATYPE[COMPARE_PARAMS_CNT]; for (int k = 0; k < COMPARE_PARAMS_CNT; k++) itentry->value.params.types[k] = IT::COMPARE_PARAMS[k]; break;
					case IT::STDFNC::F_LENGHT: itentry->iddatatype = LENGHT_TYPE; itentry->value.params.count = LENGHT_PARAMS_CNT; itentry->value.params.types = new IT::IDDATATYPE[LENGHT_PARAMS_CNT]; for (int k = 0; k < LENGHT_PARAMS_CNT; k++) itentry->value.params.types[k] = IT::LENGHT_PARAMS[k]; break;
					case IT::STDFNC::F_ATOII: itentry->iddatatype = ATOII_TYPE; itentry->value.params.count = ATOII_PARAMS_CNT; itentry->value.params.types = new IT::IDDATATYPE[ATOII_PARAMS_CNT]; for (int k = 0; k < ATOII_PARAMS_CNT; k++) itentry->value.params.types[k] = IT::ATOII_PARAMS[k]; break;
					case IT::STDFNC::F_COPY: itentry->iddatatype = COPY_TYPE; itentry->value.params.count = COPY_PARAMS_CNT; itentry->value.params.types = new IT::IDDATATYPE[COPY_PARAMS_CNT]; for (int k = 0; k < COPY_PARAMS_CNT; k++) itentry->value.params.types[k] = IT::COPY_PARAMS[k]; break;
					}
				}
				else {
					itentry->idtype = IT::IDTYPE::F;
				}
			}
			else if (isParam) {
				itentry->idtype = IT::IDTYPE::P;
			}
			else {
				itentry->idtype = IT::IDTYPE::V;
			}
			strncpy_s(itentry->id, id, SCOPED_ID_MAXSIZE);
		}

		int i = tables.lextable.size;
		if (i > 1 && itentry->idtype == IT::IDTYPE::V && tables.lextable.table[i - 2].lexema != LEX_VAR) {
			
			Log::writeError(log.stream, Error::GetError(304, line, col)); lex_ok = false;
		}

		bool isStandardFunc = (i > 0 && tables.lextable.table[i - 1].lexema == LEX_FUNCTION);
		bool isTypedFunc = (i > 1 && tables.lextable.table[i - 1].lexema == LEX_FUNCTION && tables.lextable.table[i - 2].lexema == LEX_ID_TYPE);

		if (itentry->idtype == IT::IDTYPE::F && !isStandardFunc && !isTypedFunc) {
			
			Log::writeError(log.stream, Error::GetError(303, line, col)); lex_ok = false;
		}

		if (itentry->iddatatype == IT::IDDATATYPE::UNDEF) {
			
			Log::writeError(log.stream, Error::GetError(300, line, col)); lex_ok = false;
		}

		return itentry;
	}

	bool analyze(LEX& tables, In::IN& in, Log::LOG& log, Parm::PARM& parm)
	{
		static bool lex_ok = true;
		tables.lextable = LT::Create(MAXSIZE_LT);
		tables.idtable = IT::Create(MAXSIZE_TI);

		bool isParam = false, isFunc = false;
		int enterPoint = NULL;
		char curword[MAX_LEN_BUFFER];
		char nextword[MAX_LEN_BUFFER];
		int curline;
		std::stack <char*> scopes;

		for (int i = 0; i < In::InWord::size; i++)
		{
			strcpy_s(curword, MAX_LEN_BUFFER, in.words[i].word);
			if (i < In::InWord::size - 1)
				strcpy_s(nextword, MAX_LEN_BUFFER, in.words[i + 1].word);
			else
				nextword[0] = '\0';

			curline = in.words[i].line;
			int curcol = in.words[i].col; 
			isFunc = false;
			int idxTI = NULLIDX_TI;

			for (int j = 0; j < N_GRAPHS; j++)
			{
				FST::FST fst(curword, graphs[j].graph);
				if (FST::execute(fst))
				{
					char lexema = graphs[j].lexema;

					switch (lexema)
					{
					case LEX_MAIN: enterPoint++; break;
					case LEX_SEPARATORS:
					{
						switch (*curword) {
						case LEX_LEFTHESIS:
							isParam = true;
							if (*nextword == LEX_RIGHTTHESIS || ISTYPE(nextword)) {
								char* scopename = (i > 0) ? getScopeName(tables.idtable, in.words[i - 1].word) : nullptr;
								if (scopename) {
									char* functionname = new char[MAXSIZE_ID];
									strcpy_s(functionname, MAXSIZE_ID, scopename);
									scopes.push(functionname);
								}
							}
							break;
						case LEX_RIGHTTHESIS:
							isParam = false;
							if (i > 0 && (*in.words[i - 1].word == LEX_LEFTHESIS || (i > 2 && tables.lextable.table[tables.lextable.size - 2].lexema == LEX_ID_TYPE)))
								if (!scopes.empty()) scopes.pop();
							break;
						case LEX_LEFTBRACE:
							if (i > 0) {
								char* prev = in.words[i - 1].word;
								char funcNameCandidate[MAXSIZE_ID] = "";
								if (strcmp(prev, ")") == 0) {
									int balance = 1;
									int k = i - 2;
									while (k >= 0 && balance > 0) {
										if (strcmp(in.words[k].word, ")") == 0) balance++;
										else if (strcmp(in.words[k].word, "(") == 0) balance--;
										k--;
									}
									if (k >= 0 && balance == 0) {
										strcpy_s(funcNameCandidate, MAXSIZE_ID, in.words[k].word);
									}
								}
								else {
									strcpy_s(funcNameCandidate, MAXSIZE_ID, prev);
								}

								
								bool isControlKeyword = (
									strcmp(funcNameCandidate, "istrue") == 0 ||
									strcmp(funcNameCandidate, "isfalse") == 0 ||
									strcmp(funcNameCandidate, "cycle") == 0 ||
									strcmp(funcNameCandidate, "switch") == 0 ||
									strcmp(funcNameCandidate, "case") == 0 ||
									strcmp(funcNameCandidate, "default") == 0);

								if (!isControlKeyword) {
									char* scopename = getScopeName(tables.idtable, funcNameCandidate);
									if (scopename) {
										char* functionname = new char[MAXSIZE_ID];
										strcpy_s(functionname, MAXSIZE_ID, scopename);
										scopes.push(functionname);
									}
								}
							}
							break;
						case LEX_BRACELET:
							if (i < In::InWord::size - 1) {
								char* nW = in.words[i + 1].word;
								if (strcmp(nW, "number") == 0 || strcmp(nW, "line") == 0 || strcmp(nW, "char") == 0 || strcmp(nW, "proc") == 0 || strcmp(nW, "main") == 0)
									if (!scopes.empty()) scopes.pop();
							}
							if (i == In::InWord::size - 1 && !scopes.empty()) scopes.pop();
							break;
						}
						lexema = *curword;
						break;
					}

					case LEX_LITERAL_BIN:
					{
						int value = DecimicalNotation(curword, 2);
						char buffer[64];
						sprintf_s(buffer, "%d", value);
						strcpy_s(in.words[i].word, MAX_LEN_BUFFER, buffer);
						strcpy_s(curword, MAX_LEN_BUFFER, buffer);
						lexema = LEX_LITERAL;
					}

					case LEX_LITERAL:
					case LEX_ID:
					{
						if (lexema == LEX_ID && strlen(curword) > MAXSIZE_ID) {
							
							Log::writeError(log.stream, Error::GetError(204, curline, curcol)); lex_ok = false; break;
						}
						char id[STR_MAXSIZE] = "";
						idxTI = NULLDX_TI;
						if (*nextword == LEX_LEFTHESIS) isFunc = true;

						if (!isFunc && !scopes.empty()) strncpy_s(id, scopes.top(), MAXSIZE_ID);
						strncat(id, curword, MAXSIZE_ID);

						if (isLiteral(curword)) strcpy_s(id, curword);

						
						IT::Entry* itentry = getEntry(tables, lexema, id, nullptr, isParam, isFunc, log, curline, curcol, lex_ok, in, i);
						if (itentry != nullptr)
						{
							if (isFunc && getStandFunction(id) == IT::STDFNC::F_NOT_STD) {
								itentry->value.params.count = 0;
								itentry->value.params.types = new IT::IDDATATYPE[MAX_PARAMS_COUNT];
								for (int k = i; k < In::InWord::size && in.words[k].word[0] != LEX_RIGHTTHESIS; k++) {
									if (in.words[k].word[0] == LEX_SEPARATOR) break;
									if (ISTYPE(in.words[k].word)) {
										if (itentry->value.params.count < MAX_PARAMS_COUNT)
											itentry->value.params.types[itentry->value.params.count++] = getType(NULL, in.words[k].word);
									}
								}
							}
							IT::Add(tables.idtable, *itentry);
							idxTI = tables.idtable.size - 1;
						}
						else
						{
							idxTI = IT::isId(tables.idtable, id);
							char* prevWord = (i > 0) ? in.words[i - 1].word : nullptr;
							if (lexema == LEX_LITERAL)
								idxTI = getLiteralIndex(tables.idtable, curword, getType(id, prevWord), log, curline);
						}
						break;
					}
					}

					{
						LT::Entry* ltentry = new LT::Entry(lexema, curline, in.words[i].col, idxTI);
						LT::Add(tables.lextable, *ltentry);
					}

				BREAK_GRAPH_LOOP:
					break;
				}
				else if (j == N_GRAPHS - 1)
				{
					
					Log::writeError(log.stream, Error::GetError(201, curline, in.words[i].col));
					lex_ok = false;
				}
			}
		}

		if (enterPoint == NULL) { Log::writeError(log.stream, Error::GetError(301)); lex_ok = false; }
		if (enterPoint > 1) { Log::writeError(log.stream, Error::GetError(302)); lex_ok = false; }
		return lex_ok;
	}
};