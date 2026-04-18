/*
Commit Message Generator
ConsoleTools.cpp - Implementations for ConsoleTools.h

Copyright (c) 2025 Brodie Hill
Licensed under the MIT License
*/

#include "ConsoleTools.h"


namespace ConsoleTools
{
	void nl(char _count)
	{
		for (char i = 0; i < _count; ++i)
			std::cout << std::endl;
	}

	void line(char _len, char _char)
	{
		std::cout << std::string(_len, _char) << std::endl;
	}

	void boxTxt(std::string& _content, BoxParams _style)
	{
		char width = _content.size() + 2 * _style.padH + 2;

		std::cout << "\033[90m"; // grey line work
		line(width, _style.lineH);

		std::string s = _style.lineV + std::string(width - 2, ' ') + _style.lineV;
		for (char i = 0; i < _style.padV; ++i) std::cout << s << std::endl;

		auto hPad = std::string(_style.padH, ' ');

		std::cout << _style.lineV << hPad;
		std::cout << "\033[0m"; // reset for central text
		std::cout << _content;
		std::cout << "\033[90m"; // grey again
		std::cout << hPad << _style.lineV << std::endl;

		for (char i = 0; i < _style.padV; ++i) std::cout << s << std::endl;

		line(width, _style.lineH);

		std::cout << "\033[0m"; // reset
	}

	bool getInt(int& _value, const char* _prompt, int _min, int _max, bool _acceptEmpty)
	{
		while (true)
		{
			std::cout << _prompt;

			std::string line;
			std::getline(std::cin, line);

			// shortcut - press enter to return
			if (line.empty())
			{
				if (_acceptEmpty) return false;
				else
				{
					std::cout << "\x1b[31mInput cannot be empty!\x1b[0m" << std::endl;
					continue;
				}
			}

			try
			{
				_value = std::stoll(line);

				if (_value < _min || _value > _max) throw std::exception();
				else return true;
			}
			catch (const std::exception&)
			{
				std::cout << "\x1b[31mInvalid Input!\x1b[0m" << std::endl;
				// repeat
			}

			nl();
		}
	}

	bool getStr(std::string& _value, const char* _prompt, int _minLen, int _maxLen, bool _acceptEmpty)
	{
		while (true)
		{
			std::cout << _prompt;

			std::string line;
			std::getline(std::cin, line);

			// shortcut - press enter to return
			if (line.empty())
			{
				if (_acceptEmpty) return false;
				else
				{
					std::cout << "\x1b[31mInput cannot be empty!\x1b[0m" << std::endl;
					continue;
				}
			}

			try
			{
				_value = line;

				if (_value.size() < _minLen || _value.size() > _maxLen) throw std::exception();
				else return true;
			}
			catch (const std::exception&)
			{
				std::cout << "\x1b[31mInvalid Input!\x1b[0m" << std::endl;
				// repeat
			}

			nl();
		}
	}

	fs::path getFile(const char* _prompt, fs::path _extension, fs::path _relativeFolder, bool _recursive)
	{
		if (!fs::exists(_relativeFolder) || !fs::is_directory(_relativeFolder))
			_relativeFolder = ".";

		std::vector<Enum<fs::path>::Option> fileOptions;

		auto iterate = [&fileOptions, &_relativeFolder, _extension](auto&& dirIter)
		{
			for (const auto& item : dirIter)
			{
				if (item.is_directory()) continue;

				if (item.path().extension() == _extension)
				{
					auto name = fs::relative(item.path(), _relativeFolder);
					fileOptions.push_back({ (name.parent_path() / name.stem()).string() , item.path()});
				}
			}
		};

		if (_recursive) iterate(fs::recursive_directory_iterator(_relativeFolder));
		else iterate(fs::directory_iterator(_relativeFolder));

		Enum<fs::path> chooseFile(_prompt, fileOptions);

		fs::path selectedFile;
		chooseFile.getChoice(selectedFile, Enum<fs::path>::EmptyOptionAction::Reject); // important we reject since MUST get a file path

		return selectedFile;
	}

	bool enterAny(const char* _prompt)
	{
		std::cout << _prompt;

		std::string line;
		std::getline(std::cin, line);
		return !line.empty();
	}

	void printWarn(const char* _msg)
	{
		std::cerr << "\x1b[33m" << _msg << "\x1b[0m";
	}

	void printErr(const char* _msg)
	{
		std::cerr << "\x1b[31m" << _msg << "\x1b[0m";
	}

	bool Menu::getChoice(std::function<void()>& _val, bool _acceptEmpty)
	{
		if (m_clear)
			system("CLS");
		nl(2);

		boxTxt(m_header, BoxParams{ .padH = 6,.padV = 1 });
		nl(1);

		if (!m_description.empty())
		{
			std::cout << m_description;
			nl(2);
		}

		return Enum::getChoice(_val, _acceptEmpty);
	}
	bool Menu::executeChoice()
	{
		std::function<void()> func;

		if (m_options.empty())
			return getChoice(func, true);

		func = m_options[0].second;

		bool res;
		if (res = getChoice(func, true));
			func();

		return res;
	}
}