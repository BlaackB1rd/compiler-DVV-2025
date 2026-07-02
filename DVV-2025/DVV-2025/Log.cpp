#include "stdafx.h"
#include "Log.h"
#include <iostream>
#include <ctime>
#include <fstream>
#include <cstdarg>
#include <set> 

#pragma warning(disable : 4996)

namespace Log
{
	LOG getstream(wchar_t logfile[])
	{
		LOG stream;
		stream.stream = new std::ofstream;
		stream.stream->open(logfile);
		if (!stream.stream->is_open())
			throw ERROR_THROW(103);
		wcscpy_s(stream.logfile, logfile);
		return stream;
	}

	void writeLog(LOG& log)
	{
		char buffer[80];
		time_t seconds = time(NULL);
		tm* timeinfo = localtime(&seconds);
		const char* format = "%d.%m.%Y %H:%M:%S";
		strftime(buffer, 80, format, timeinfo);
		*log.stream << "\n----------- Протокол ------------ Дата: " << buffer << " ------------ \n\n";
	}

	void writeLine(std::ostream* stream, char* c, ...)
	{
		char** ptr = &c;
		while (*ptr != nullptr && strcmp(*ptr, "") != 0)
		{
			*stream << *ptr;
			ptr++;
		}
		*stream << std::endl;
	}

	void writeParm(LOG& log, Parm::PARM& parm)
	{
		char inTxt[PARM_MAX_SIZE], outTxt[PARM_MAX_SIZE], logTxt[PARM_MAX_SIZE];
		wcstombs(inTxt, parm.in, wcslen(parm.in) + 1);
		wcstombs(outTxt, parm.out, wcslen(parm.out) + 1);
		wcstombs(logTxt, parm.log, wcslen(parm.log) + 1);
		*log.stream << "\n----- Параметры --------";
		*log.stream << "\n-in: " << inTxt << "\n-out: " << outTxt << "\n-log: " << logTxt;
	}

	void writeIn(std::ostream* stream, In::IN& in)
	{
		*stream << "\n---- Исходные данные ------";
		*stream << "\nКоличество символов: " << std::setw(3) << in.size
			<< "\nПроигнорировано: " << std::setw(3) << in.ignor
			<< "\nКоличество строк: " << std::setw(3) << in.lines << "\n\n";
	}

	void writeError(std::ostream* stream, Error::ERROR e)
	{
		
		static std::set<std::pair<int, int>> reportedErrors;

	
		if (reportedErrors.count({ e.id, e.position.line }))
			return;

		
		reportedErrors.insert({ e.id, e.position.line });
		

		if (stream == NULL)
		{
			std::cout << std::endl << "Ошибка N" << e.id << ": " << e.message;
			if (e.position.line != -1) std::cout << " Строка: " << e.position.line;
			if (e.position.col != -1) std::cout << " Позиция: " << e.position.col;
			std::cout << std::endl;
		}
		else
		{
			*stream << std::endl << "Ошибка N" << e.id << ": " << e.message;
			if (e.position.line != -1) *stream << " Строка: " << e.position.line;
			if (e.position.col != -1) *stream << " Позиция: " << e.position.col;
			*stream << std::endl;
		}
	}

	void writeWords(std::ostream* stream, In::InWord* words)
	{
		*stream << " ------------------ ТАБЛИЦА СЛОВ: ------------------" << std::endl;
		for (int i = 0; i < words->size; i++)
			*stream << std::setw(2) << i << std::setw(3) << words[i].line << " |  " << words[i].word << std::endl;
	}

	void Close(LOG& log)
	{
		if (log.stream)
		{
			log.stream->close();
			delete log.stream;
			log.stream = nullptr;
		}
	}
};