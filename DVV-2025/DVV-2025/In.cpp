#include "Error.h"
#include "Parm.h"
#include "In.h"
#include "Log.h"
#define	LEX_MINUS		 '-'	
#define	MAXSIZE_LT		 4096	

int In::InWord::size = NULL;

namespace In
{
	IN getin(wchar_t infile[], std::ostream* stream)
	{
		unsigned char* text = new unsigned char[IN_MAX_LEN_TEXT];
		std::ifstream instream(infile);
		if (!instream.is_open())
			throw ERROR_THROW(102);
		IN in;
		int pos = 0;
		while (true)
		{
			unsigned char uch = instream.get();
			if (instream.eof()) break;

			
			if (uch == '/' && instream.peek() == '/')
			{
				while (!instream.eof() && uch != IN_CODE_ENDL)
				{
					uch = instream.get();
				}
				
				if (uch == IN_CODE_ENDL)
				{
					text[in.size++] = IN_CODE_ENDL;
					in.lines++;
					pos = -1;
				}
				continue;
			}
			

			switch (in.code[uch])
			{
			case IN::N:
				text[in.size++] = uch;
				in.lines++;
				pos = -1;
				break;
			case IN::T:
			case IN::P:
			case IN::S:
			case IN::Q:
				text[in.size++] = uch;
				break;
			case IN::F:
				
				Log::writeError(stream, Error::GetError(200, in.lines, pos));
				in.ignor++;
				break;
			case IN::I:
				in.ignor++;
				break;
			default:
				text[in.size++] = in.code[uch];
			}
			pos++;
		}
		text[in.size] = IN_CODE_NULL;
		in.text = text;
		instream.close();
		return in;
	}

	void addWord(InWord* words, char* word, int line, int col)
	{
		if (*word == IN_CODE_NULL) return;
		words[InWord::size].line = line;
		words[InWord::size].col = col;
		strcpy_s(words[InWord::size].word, strlen(word) + 1, word);
		InWord::size++;
	}

	InWord* getWordsTable(std::ostream* stream, unsigned char* text, int* code, int textSize)
	{
		InWord* words = new InWord[MAXSIZE_LT];

		int buffer_pos = 0;
		char buffer[MAX_LEN_BUFFER] = "";

		int current_line = 1;
		int current_col = 1;
		int word_start_line = 1;
		int word_start_col = 1;

		for (int i = 0; i < textSize; i++)
		{
			unsigned char c = text[i];
			int type = code[c];

			if (type == IN::S)
			{
				if (buffer_pos > 0) {
					buffer[buffer_pos] = IN_CODE_NULL;
					addWord(words, buffer, word_start_line, word_start_col);
					buffer_pos = 0;
				}
				if (c == LEX_MINUS && isdigit(text[i + 1])) {
					word_start_line = current_line;
					word_start_col = current_col;
					buffer[buffer_pos++] = c;
				}
				else {
					char sep[] = { (char)c, IN_CODE_NULL };
					addWord(words, sep, current_line, current_col);
				}
			}
			else if (type == IN::Q)
			{
				if (buffer_pos > 0) {
					buffer[buffer_pos] = IN_CODE_NULL;
					addWord(words, buffer, word_start_line, word_start_col);
					buffer_pos = 0;
				}
				word_start_line = current_line;
				word_start_col = current_col;
				buffer[buffer_pos++] = (char)c;

				bool isChar = (c == IN_CODE_QUOTE2);
				char quote = isChar ? IN_CODE_QUOTE2 : IN_CODE_QUOTE;
				i++; current_col++;

				while (i < textSize) {
					unsigned char next = text[i];
					if (next == quote) {
						buffer[buffer_pos++] = next;
						break;
					}
					if (code[next] == IN::N) {
						Log::writeError(stream, Error::GetError(311, current_line, current_col));
						break;
					}
					buffer[buffer_pos++] = next;
					i++; current_col++;
				}
				buffer[buffer_pos] = IN_CODE_NULL;
				addWord(words, buffer, word_start_line, word_start_col);
				buffer_pos = 0;
			}
			else if (type == IN::P || type == IN::N)
			{
				if (buffer_pos > 0) {
					buffer[buffer_pos] = IN_CODE_NULL;
					addWord(words, buffer, word_start_line, word_start_col);
					buffer_pos = 0;
				}
			}
			else
			{
				if (buffer_pos == 0) {
					word_start_line = current_line;
					word_start_col = current_col;
				}
				buffer[buffer_pos++] = (char)c;
			}

			if (code[c] == IN::N) {
				current_line++;
				current_col = 1;
			}
			else {
				current_col++;
			}
		}
		return words;
	}

	void printTable(InWord* table)
	{
		std::cout << " ------------------ ÒÀÁËÈÖÀ ÑËÎÂ: ------------------" << std::endl;
		for (int i = 0; i < table->size; i++)
			std::cout << std::setw(2) << i << " Line:" << std::setw(3) << table[i].line << " Col:" << std::setw(3) << table[i].col << " |  " << table[i].word << std::endl;
	}
};