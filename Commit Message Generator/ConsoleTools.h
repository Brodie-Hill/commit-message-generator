/*
Commit Message Generator
ConsoleTools.h - Tools for console use, such as formatting and input.

Copyright (c) 2025 Brodie Hill
Licensed under the MIT License
*/


#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <initializer_list>
#include <functional>
#include <filesystem>

namespace fs = std::filesystem;
using str = std::string;


namespace ConsoleTools
{
	struct BoxParams
	{
		char lineH = '-';
		int padH = 3;
		char lineV = '|';
		int padV = 0;
	};

	template <typename T>
	struct Enum
	{
		using Option = std::pair<std::string, T>;

	public:

		enum EmptyOptionAction
		{
			Reject,
			DefaultAction,
			Allow
		};

		Enum(str _prompt, std::initializer_list<Option> _options) :
			m_prompt(_prompt),
			m_options(_options)
		{ }

		Enum(str _prompt, std::vector<Option> _options) :
			m_prompt(_prompt),
			m_options(_options)
		{ }

		virtual bool getChoice(T& _value, bool _acceptEmpty = false);
		
	protected:

		std::vector<Option> m_options;

		str m_prompt;
	};

	struct Menu : public Enum<std::function<void()>>
	{
	public:

		Menu(str _header, str _description, str _prompt, std::initializer_list<Option> _options) :
			Enum(_prompt, _options),
			m_header(_header),
			m_description(_description)
		{ }

		Menu(str _header, str _description, str _prompt, std::vector<Option> _options) :
			Enum(_prompt, _options),
			m_header(_header),
			m_description(_description)
		{ }

		virtual bool getChoice(std::function<void()>& _value, bool _acceptEmpty = true) override;

		bool executeChoice();

		inline void dontClear() { m_clear = false; }

	private:

		str m_header;

		str m_description;

		bool m_clear = true;
	};

	void nl(char _count = 1);

	void line(char _len, char _char);

	void boxTxt(std::string& _content, BoxParams _style = BoxParams{});

	bool getInt(int& _value, const char* _prompt, int _min = 0, int _max = 9999, bool _acceptEmpty = false);

	bool getStr(std::string& _value, const char* _prompt, int _minLen = 0, int _maxLen = 256, bool _acceptEmpty = false);

	fs::path getFile(const char* _prompt, fs::path _extension, fs::path _relativeFolder = ".", bool _recursive = false);
	
	bool enterAny(const char* _prompt);
	
	void printWarn(const char* _msg);

	void printErr(const char* _msg);

	template<typename T>
	inline bool Enum<T>::getChoice(T& _value, bool _acceptEmpty)
	{
		if (m_options.size() > 0)
		{
			for (char i = 0; i < m_options.size(); ++i)
			{
				std::cout << std::to_string(i + 1) << ": " << m_options.at(i).first << std::endl;
			}
			nl(1);
		}

		int choice;
		bool gotEntry = getInt(choice, m_prompt.c_str(), 1, m_options.size(), _acceptEmpty);

		if (gotEntry)
			_value = m_options.at(choice - 1).second;

		return gotEntry;
	}
};

