#include "Generator.h"
#include "Parm.h"
#include "LexAnalysis.h"
#include "IT.h"
#include "LT.h"
#include <sstream>
#include <cstring>
#include <iostream>
#include <stack>
#include <vector>
#include <string>

using namespace std;

namespace Gener
{
	string itoS(int x) { stringstream r;  r << x;  return r.str(); }

	bool isOperation(char lex)
	{
		return lex == LEX_PLUS || lex == LEX_MINUS || lex == LEX_STAR ||
			lex == LEX_DIRSLASH || lex == LEX_PERSENT ||
			lex == LEX_LEFT || lex == LEX_RIGHT;
	}

	bool isComparison(char lex)
	{
		return lex == LEX_LESS || lex == LEX_MORE || lex == LEX_EQUALS ||
			lex == LEX_NOTEQUALS || lex == LEX_MOREEQUALS || lex == LEX_LESSEQUALS;
	}

	string makeName(IT::Entry& e)
	{
		if (e.idtype == IT::IDTYPE::S) return string(e.id);
		if (e.idtype == IT::IDTYPE::L) return string(e.id);
		return "user_" + string(e.id);
	}

	vector<string> startFillVector(Lexer::LEX& tables)
	{
		vector<string> v;
		v.push_back(BEGIN);
		v.push_back(EXTERN);
		v.push_back(CONST);
		v.push_back(DATA);

		for (int i = 0; i < tables.idtable.size; i++)
		{
			IT::Entry e = tables.idtable.table[i];
			if (e.idtype == IT::IDTYPE::F || e.idtype == IT::IDTYPE::S || e.idtype == IT::IDTYPE::P) continue;

			string name = makeName(e);
			string str = "\t" + name;

			if (e.idtype == IT::IDTYPE::L)
			{
				if (e.iddatatype == IT::IDDATATYPE::STR || e.iddatatype == IT::IDDATATYPE::CHAR)
					str += " byte '" + string(e.value.vstr.str) + "', 0";
				else
					str += " sdword " + itoS(e.value.vint);
			}
			else
			{
				if (e.iddatatype == IT::IDDATATYPE::STR) str += " byte 256 dup(0)";
				else if (e.iddatatype == IT::IDDATATYPE::CHAR) str += " byte 0, 0";
				else str += " sdword 0";
			}
			v.push_back(str);
		}

		v.push_back(CODE);
		return v;
	}

	struct ControlBlock {
		int id;
		string type;     
		int jumpLabelId; 
		bool isConditionProcessing; 
		bool hasElse;
	};

	void CodeGeneration(Lexer::LEX& tables, Parm::PARM& parm, Log::LOG& log)
	{
		ofstream ofile(parm.out);
		if (!ofile.is_open()) return;

		vector<string> v = startFillVector(tables);
		stack<ControlBlock> controlStack;
		stack<int> operandStack;
		stack<IT::IDDATATYPE> typeStack;

		int labelCounter = 0;
		string currentProcName = "";
		int lastStmtLabel = 0;
		bool nextLiteralIsCase = false;

		
		int pendingAssignTarget = -1;
		bool pendingOutput = false;
		bool pendingReturn = false;
		bool pendingNewline = false; 

		for (int i = 0; i < tables.lextable.size; i++)
		{
			char lex = tables.lextable.table[i].lexema;
			int idx = tables.lextable.table[i].idxTI;

			
			if (i > 0 && (tables.lextable.table[i - 1].lexema == LEX_SEPARATOR ||
				tables.lextable.table[i - 1].lexema == LEX_LEFTBRACE ||
				tables.lextable.table[i - 1].lexema == LEX_BRACELET ||
				tables.lextable.table[i - 1].lexema == LEX_DIEZ))
			{
				lastStmtLabel = ++labelCounter;
				v.push_back("L_stmt_" + itoS(lastStmtLabel) + ":");
			}

			if (lex == LEX_MAIN)
			{
				v.push_back(SEPSTR("MAIN"));
				v.push_back("main PROC");
				currentProcName = "main";
			}
			else if (lex == LEX_FUNCTION || lex == LEX_VOID)
			{
				int k = i + 1;
				while (k < tables.lextable.size && tables.lextable.table[k].lexema != LEX_ID) k++;
				if (k < tables.lextable.size)
				{
					string fnName = makeName(tables.idtable.table[tables.lextable.table[k].idxTI]);
					v.push_back(SEPSTR(fnName));
					string procLine = fnName + " PROC USES EBX ECX EDX";
					k++;
					if (k < tables.lextable.size && tables.lextable.table[k].lexema == LEX_LEFTHESIS) {
						k++;
						bool first = true;
						while (k < tables.lextable.size && tables.lextable.table[k].lexema != LEX_RIGHTTHESIS) {
							if (tables.lextable.table[k].lexema == LEX_ID) {
								if (first) procLine += " "; else procLine += ", ";
								procLine += makeName(tables.idtable.table[tables.lextable.table[k].idxTI]) + ":DWORD";
								first = false;
							}
							k++;
						}
					}
					v.push_back(procLine);
					currentProcName = fnName;
					while (i < tables.lextable.size && tables.lextable.table[i].lexema != LEX_RIGHTTHESIS && tables.lextable.table[i].lexema != LEX_LEFTBRACE) i++;
					if (tables.lextable.table[i].lexema == LEX_RIGHTTHESIS) i++;
					i--;
				}
			}
			else if (lex == LEX_BRACELET) 
			{
				bool handledInternal = false;
				if (!controlStack.empty()) {
					ControlBlock top = controlStack.top();
					if (top.type == "case" || top.type == "default") {
						v.push_back("L_skip_case_" + itoS(top.id) + ":");
						controlStack.pop();
						handledInternal = true;
					}
					else if (top.type == "if" || top.type == "else" || top.type == "cycle" || top.type == "switch") {
						handledInternal = true;
					}
				}

				if (!handledInternal && !currentProcName.empty()) {
					v.push_back(currentProcName + "_end:");
					if (currentProcName == "main") {
						v.push_back("\tpush 0");
						v.push_back("\tcall ExitProcess");
						v.push_back("main ENDP");
					}
					else {
						v.push_back("\tret");
						v.push_back(currentProcName + " ENDP");
						v.push_back("");
					}
					currentProcName = "";
				}
			}
			else if (lex == LEX_SWITCH)
			{
				int lbl = ++labelCounter;
				controlStack.push({ lbl, "switch", 0, true, false });
			}
			else if (lex == LEX_CASE) nextLiteralIsCase = true;
			else if (lex == LEX_DEFAULT) controlStack.push({ ++labelCounter, "default", 0, false, false });
			else if (lex == LEX_BREAK) {
				if (!controlStack.empty()) {
					stack<ControlBlock> temp = controlStack;
					while (!temp.empty()) {
						if (temp.top().type == "switch") {
							v.push_back("\tjmp L_switch_end_" + itoS(temp.top().id));
							break;
						}
						temp.pop();
					}
				}
			}
			else if (lex == LEX_CONDITION) 
			{
				int lbl = ++labelCounter;
				controlStack.push({ lbl, "if", 0, true, false });
			}
			else if (lex == LEX_DIEZ) 
			{
				if (!controlStack.empty()) {
					ControlBlock& cb = controlStack.top();

					if (cb.isConditionProcessing) {
						if (cb.type == "switch") {
							v.push_back("\tpop eax");
							v.push_back("\tmov temp_switch, eax");
							cb.isConditionProcessing = false;
						}
						else {
							bool isCycle = false;
							int k = i + 1;
							while (k < tables.lextable.size && (tables.lextable.table[k].lexema == LEX_NEWLINE || tables.lextable.table[k].lexema == ' ')) k++;
							if (k < tables.lextable.size && tables.lextable.table[k].lexema == LEX_CYCLE) isCycle = true;

							if (isCycle) {
								cb.type = "cycle";
								cb.jumpLabelId = lastStmtLabel;
							}

							v.push_back("\tpop eax");
							v.push_back("\tcmp eax, 0");
							v.push_back("\tje L_block_false_" + itoS(cb.id));
							cb.isConditionProcessing = false;
						}
					}
					else {
						if (cb.type == "switch") {
							v.push_back("L_switch_end_" + itoS(cb.id) + ":");
						}
						else if (cb.type == "cycle") {
							v.push_back("\tjmp L_stmt_" + itoS(cb.jumpLabelId));
							v.push_back("L_block_false_" + itoS(cb.id) + ":");
						}
						else {
							v.push_back("L_block_end_" + itoS(cb.id) + ":");
							if (!cb.hasElse) {
								v.push_back("L_block_false_" + itoS(cb.id) + ":");
							}
						}
						controlStack.pop();
					}
				}
			}
			else if (lex == LEX_ISFALSE) 
			{
				if (!controlStack.empty()) {
					ControlBlock& cb = controlStack.top();
					v.push_back("\tjmp L_block_end_" + itoS(cb.id));
					v.push_back("L_block_false_" + itoS(cb.id) + ":");
					cb.type = "else";
					cb.hasElse = true;
				}
			}
			else if (lex == LEX_EQUAL) 
			{
				if (!operandStack.empty()) {
					pendingAssignTarget = operandStack.top();
					operandStack.pop();
					if (!typeStack.empty()) typeStack.pop();
					v.push_back("\tpop edx");
				}
			}
			else if (lex == LEX_WRITE) pendingOutput = true;
			else if (lex == LEX_NEWLINE) pendingNewline = true; 
			else if (lex == LEX_RETURN) pendingReturn = true;
			else if (lex == LEX_SEPARATOR) 
			{
				if (pendingAssignTarget != -1) {
					v.push_back("\tpop eax");
					IT::Entry e = tables.idtable.table[pendingAssignTarget];
					string varName = makeName(e);
					if (e.iddatatype == IT::IDDATATYPE::INT) {
						v.push_back("\tmov " + varName + ", eax");
					}
					else {
						v.push_back("\tinvoke copystr, offset " + varName + ", eax");
					}
					pendingAssignTarget = -1;
				}
				else if (pendingOutput) {
					bool isString = false;
					if (!typeStack.empty()) {
						IT::IDDATATYPE t = typeStack.top();
						if (t == IT::IDDATATYPE::STR || t == IT::IDDATATYPE::CHAR) isString = true;
					}
					v.push_back("\tpop eax");
					if (isString) v.push_back("\tinvoke outrad, eax");
					else v.push_back("\tinvoke outlich, eax");
					v.push_back("\tinvoke outrad, offset newline");
					pendingOutput = false;
				}
				else if (pendingNewline) { 
					v.push_back("\tinvoke outrad, offset newline");
					pendingNewline = false;
				}
				else if (pendingReturn) {
					if (!operandStack.empty()) v.push_back("\tpop eax");
					v.push_back("\tjmp " + currentProcName + "_end");
					pendingReturn = false;
				}

				while (!operandStack.empty()) operandStack.pop();
				while (!typeStack.empty()) typeStack.pop();
			}
			else if (lex == LEX_ID || lex == LEX_LITERAL)
			{
				if (idx == NULLDX_TI) continue;
				IT::Entry e = tables.idtable.table[idx];

				if (nextLiteralIsCase && lex == LEX_LITERAL) {
					nextLiteralIsCase = false;
					int val = e.value.vint;
					int caseLbl = ++labelCounter;
					v.push_back("\tmov eax, " + itoS(val));
					v.push_back("\tcmp eax, temp_switch");
					v.push_back("\tjne L_skip_case_" + itoS(caseLbl));
					controlStack.push({ caseLbl, "case", 0, false, false });
					continue;
				}

				string name = makeName(e);

				if (e.idtype == IT::IDTYPE::F)
				{
					v.push_back("\tcall " + name);
					if (e.iddatatype != IT::IDDATATYPE::PROC) {
						v.push_back("\tpush eax");
						operandStack.push(-1);
						typeStack.push(e.iddatatype);
					}
				}
				else if (e.idtype == IT::IDTYPE::S)
				{
					string stdName = string(e.id);
					int params = 1;
					if (stdName == "concat" || stdName == "compare" || stdName == "poww") params = 2;

					if (params == 2) {
						v.push_back("\tpop ebx");
						v.push_back("\tpop ecx");
						if (stdName == "concat" || stdName == "copystr" || stdName == "compare")
							v.push_back("\tinvoke " + stdName + ", offset buffer, ecx, ebx");
						else
							v.push_back("\tinvoke " + stdName + ", ecx, ebx");
					}
					else {
						v.push_back("\tpop ebx");
						if (stdName == "slength" || stdName == "atoii" || stdName == "copystr")
							v.push_back("\tinvoke " + stdName + ", offset buffer, ebx");
						else
							v.push_back("\tinvoke " + stdName + ", ebx");
					}
					v.push_back("\tpush eax");
					operandStack.push(-1);

					if (stdName == "concat" || stdName == "copystr") typeStack.push(IT::IDDATATYPE::STR);
					else typeStack.push(IT::IDDATATYPE::INT);
				}
				else
				{
					if (e.idtype == IT::IDTYPE::L) {
						if (e.iddatatype == IT::IDDATATYPE::INT) v.push_back("\tpush " + itoS(e.value.vint));
						else v.push_back("\tpush offset " + name);
					}
					else {
						if (e.iddatatype == IT::IDDATATYPE::INT) v.push_back("\tpush " + name);
						else v.push_back("\tpush offset " + name);
					}
					operandStack.push(idx);
					typeStack.push(e.iddatatype);
				}
			}
			else if (lex == LEX_PLUS || lex == LEX_MINUS || lex == LEX_STAR || lex == LEX_DIRSLASH || lex == LEX_PERSENT || lex == LEX_LEFT || lex == LEX_RIGHT)
			{
				v.push_back("\tpop ebx");
				v.push_back("\tpop eax");
				if (lex == LEX_PLUS) v.push_back("\tadd eax, ebx");
				else if (lex == LEX_MINUS) v.push_back("\tsub eax, ebx");
				else if (lex == LEX_STAR) v.push_back("\timul eax, ebx");
				else if (lex == LEX_DIRSLASH) { v.push_back("\tcdq"); v.push_back("\tidiv ebx"); }
				else if (lex == LEX_PERSENT) { v.push_back("\tcdq"); v.push_back("\tidiv ebx"); v.push_back("\tmov eax, edx"); }
				else if (lex == LEX_LEFT) { v.push_back("\tmov ecx, ebx"); v.push_back("\tshl eax, cl"); }
				else if (lex == LEX_RIGHT) { v.push_back("\tmov ecx, ebx"); v.push_back("\tshr eax, cl"); }
				v.push_back("\tpush eax");

				if (operandStack.size() >= 2) { operandStack.pop(); operandStack.pop(); }
				operandStack.push(-1);
				if (typeStack.size() >= 2) { typeStack.pop(); typeStack.pop(); }
				typeStack.push(IT::IDDATATYPE::INT);
			}
			else if (lex == LEX_LESS || lex == LEX_MORE || lex == LEX_EQUALS || lex == LEX_NOTEQUALS || lex == LEX_MOREEQUALS || lex == LEX_LESSEQUALS)
			{
				v.push_back("\tpop ebx");
				v.push_back("\tpop eax");
				v.push_back("\tcmp eax, ebx");

				string setOp = "sete";
				if (lex == LEX_NOTEQUALS) setOp = "setne";
				else if (lex == LEX_MORE) setOp = "setg";
				else if (lex == LEX_LESS) setOp = "setl";
				else if (lex == LEX_MOREEQUALS) setOp = "setge";
				else if (lex == LEX_LESSEQUALS) setOp = "setle";

				v.push_back("\t" + setOp + " al");
				v.push_back("\tmovzx eax, al");
				v.push_back("\tpush eax");

				if (operandStack.size() >= 2) { operandStack.pop(); operandStack.pop(); }
				operandStack.push(-1);
				if (typeStack.size() >= 2) { typeStack.pop(); typeStack.pop(); }
				typeStack.push(IT::IDDATATYPE::INT);
			}
		}

		if (!currentProcName.empty()) {
			v.push_back(currentProcName + "_end:");
			if (currentProcName == "main") {
				v.push_back("\tpush 0");
				v.push_back("\tcall ExitProcess");
				v.push_back("main ENDP");
			}
			else {
				v.push_back("\tret");
				v.push_back(currentProcName + " ENDP");
			}
		}

		v.push_back(END);
		for (const auto& l : v) ofile << l << endl;
		ofile.close();
		std::wcout << L"Code generation completed: " << parm.out << std::endl;
	}
};