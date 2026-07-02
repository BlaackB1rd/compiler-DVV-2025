#include "stdafx.h"
#include "PolishNotation.h"
#include <stack>
#include <cstring>
#include <iostream> 

using namespace std;
namespace Polish
{
	int getPriority(LT::Entry& e)
	{
		switch (e.lexema)
		{
		case LEX_CONDITION:
			return 0;
		case LEX_LEFTHESIS:
		case LEX_RIGHTTHESIS:
		case LEX_COMMA:
			return 1;
		case LEX_EQUALS:
		case LEX_NOTEQUALS:
		case LEX_MORE:
		case LEX_LESS:
		case LEX_MOREEQUALS:
		case LEX_LESSEQUALS:
			return 2;
		case LEX_PLUS:
		case LEX_MINUS:
			return 3;
		case LEX_STAR:
		case LEX_DIRSLASH:
		case LEX_PERSENT:
		case LEX_LEFT:  
		case LEX_RIGHT: 
			return 4;
		default:
			return -1;
		}
	}

	bool PolishNotation(Lexer::LEX& tbls, Log::LOG& log)
	{
		unsigned curExprBegin = 0;
		ltvec v;
		LT::LexTable new_table = LT::Create(tbls.lextable.maxsize);
		intvec vpositions = getExprPositions(tbls);

		for (int i = 0; i < tbls.lextable.size; i++)
		{
			if (curExprBegin < vpositions.size() && i == vpositions[curExprBegin])
			{
				int lexcount = fillVector(i, tbls.lextable, v);
				if (lexcount > 0)
				{
					bool rc = setPolishNotation(tbls.idtable, log, i, v);
					if (!rc) return false;
					addToTable(new_table, tbls.idtable, v);
					i += lexcount - 1;
				}
				curExprBegin++;
				continue;
			}
			LT::Add(new_table, tbls.lextable.table[i]);
			if (tbls.lextable.table[i].lexema == LEX_ID || tbls.lextable.table[i].lexema == LEX_LITERAL)
			{
				if (tbls.lextable.table[i].idxTI != NULLDX_TI) {
					tbls.idtable.table[tbls.lextable.table[i].idxTI].idxfirstLE = new_table.size - 1;
				}
			}
		}
		delete[] tbls.lextable.table;
		tbls.lextable = new_table;
		return true;
	}

	int __cdecl fillVector(int posExprBegin, LT::LexTable& lextable, ltvec& v)
	{
		v.clear();
		for (int i = posExprBegin; i < lextable.size; i++)
		{
			char lex = lextable.table[i].lexema;

			if (lex == LEX_SEPARATOR || lex == LEX_DIEZ || lex == LEX_LEFTBRACE)
				break;
			else
				v.push_back(LT::Entry(lextable.table[i]));
		}
		return v.size();
	}

	void addToTable(LT::LexTable& new_table, IT::IdTable& idtable, ltvec& v)
	{
		for (unsigned i = 0; i < v.size(); i++)
		{
			LT::Add(new_table, v[i]);
			if (v[i].lexema == LEX_ID || v[i].lexema == LEX_LITERAL)
			{
				if (v[i].idxTI != NULLDX_TI)
					idtable.table[v[i].idxTI].idxfirstLE = new_table.size - 1;
			}
		}
	}

	intvec getExprPositions(Lexer::LEX& tbls)
	{
		intvec v;
		for (int i = 0; i < tbls.lextable.size; i++)
		{
			char lex = tbls.lextable.table[i].lexema;
			int start = -1;

			if (lex == LEX_EQUAL || lex == LEX_RETURN || lex == LEX_WRITE || lex == LEX_CONDITION || lex == LEX_SWITCH)
			{
				start = i + 1;
			}

			if (start != -1 && start < tbls.lextable.size)
			{
				char nextLex = tbls.lextable.table[start].lexema;

				if (nextLex != LEX_SEPARATOR && nextLex != LEX_DIEZ && nextLex != LEX_LEFTBRACE)
				{
					v.push_back(start);

					while (i < tbls.lextable.size) {
						char l = tbls.lextable.table[i].lexema;
						if (l == LEX_SEPARATOR || l == LEX_DIEZ || l == LEX_LEFTBRACE) break;
						i++;
					}
				}
			}
		}
		return v;
	}

	bool __cdecl setPolishNotation(IT::IdTable& idtable, Log::LOG& log, int lextable_pos, ltvec& v)
	{
		ltvec result;
		stack<LT::Entry> s;

		for (unsigned i = 0; i < v.size(); i++)
		{
			char lex = v[i].lexema;

			if (lex == LEX_ID || lex == LEX_LITERAL)
			{
				bool isFunc = false;
				if (lex == LEX_ID && v[i].idxTI != NULLDX_TI) {
					IT::Entry entry = idtable.table[v[i].idxTI];
					if (entry.idtype == IT::IDTYPE::F || entry.idtype == IT::IDTYPE::S) {
						isFunc = true;
					}
				}
				if (isFunc) s.push(v[i]);
				else result.push_back(v[i]);
				continue;
			}

			int priority = getPriority(v[i]);

			if (priority != -1)
			{
				if (lex == LEX_LEFTHESIS) {
					s.push(v[i]);
					continue;
				}
				if (lex == LEX_RIGHTTHESIS) {
					while (!s.empty() && s.top().lexema != LEX_LEFTHESIS) {
						result.push_back(s.top());
						s.pop();
					}
					if (!s.empty()) s.pop();
					if (!s.empty() && s.top().lexema == LEX_ID) {
						result.push_back(s.top());
						s.pop();
					}
					continue;
				}
				if (lex == LEX_COMMA) {
					while (!s.empty() && s.top().lexema != LEX_LEFTHESIS) {
						result.push_back(s.top());
						s.pop();
					}
					continue;
				}
				while (!s.empty() && getPriority(s.top()) >= priority) {
					if (s.top().lexema == LEX_LEFTHESIS) break;
					result.push_back(s.top());
					s.pop();
				}
				s.push(v[i]);
				continue;
			}
		}

		while (!s.empty()) {
			if (s.top().lexema != LEX_LEFTHESIS && s.top().lexema != LEX_RIGHTTHESIS)
				result.push_back(s.top());
			s.pop();
		}
		v = result;
		return true;
	}
}