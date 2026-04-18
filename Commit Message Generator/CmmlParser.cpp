/*
Commit Message Generator
CmmlParser.cpp - Implementations for CmmlParser.h

Copyright (c) 2025 Brodie Hill
Licensed under the MIT License
*/


#include "CmmlParser.h"

#include "ConsoleTools.h"
#include "tinyxml2/tinyxml2.h"
#include "WinHelper.h"

#include <iostream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;
using namespace tinyxml2;
using namespace ConsoleTools;


std::string Cmml::getCommitMessage()
{
	// ask which file to read
	fs::path file = ConsoleTools::getFile("Select Cmml to Use: ", ".cmml", "saves", true);

	// read the file
	tinyxml2::XMLDocument doc(true, tinyxml2::PRESERVE_WHITESPACE);
	
	auto res = doc.LoadFile(file.string().c_str());
	if (res != XML_SUCCESS)
	{
		printErr("Invalid cmml file! (code 1000)\n");
		printErr((str("Reason: ") + doc.ErrorStr() + "\n").c_str());
		nl();
		ConsoleTools::enterAny("Press Enter to return to menu...");
		return {};
	}
	
	// parse it to get the commit message
	str o = parseCmml(&doc);

	// automatically put the message result on ctrl+v
	if (!o.empty())
		WinHelper::copy(o);
	else
	{
		// assumed error occured
	}

	return o;
}

EnumMap Cmml::mapEnums(tinyxml2::XMLElement* _docRoot)
{
	EnumMap enums;

	for (auto enumDef = _docRoot->FirstChildElement("enumdef"); enumDef; enumDef = enumDef->NextSiblingElement("enumdef"))
	{
		int id = -1;
		auto res = enumDef->QueryIntAttribute("id", &id);

		if (res != tinyxml2::XML_SUCCESS)
		{
			printWarn("Bad cmml file! (code 2000)\n");
			printWarn("Reason: No 'id' attribute found in one or more enumdefs. This attribute is required.\n");
			nl();
			ConsoleTools::enterAny("Press Enter to continue generation...");
			continue;
		}

		std::vector<std::string> results = {};
		for (auto enumItem = enumDef->FirstChildElement("item"); enumItem; enumItem = enumItem->NextSiblingElement("item"))
		{
			if (auto txt = enumItem->GetText())
			{
				results.push_back(txt);
			}
		}
		if (results.empty())
		{
			printWarn("Bad cmml file! (code 2001)\n");
			printWarn((str() + "Reason: Enumdef '" + std::to_string(id) + "' is empty and will be ignored. Any enum referring to it will be detached.\n").c_str());
			nl();
			ConsoleTools::enterAny("Press Enter to continue generation...");
			continue;
		}

		enums.insert({ id, results });
	}

	return enums;
}

std::string Cmml::parseCmml(tinyxml2::XMLDocument* _doc)
{
	// file must have root
	auto root = _doc->FirstChildElement("root");
	if (!root)
	{
		printErr("Invalid cmml file! (code 1001)\n");
		printErr("Reason: No 'root' tag found.\n");
		nl();
		ConsoleTools::enterAny("Press Enter to return to menu...");
		return {};
	}
	if (auto additionalRoot = root->NextSiblingElement("root"))
	{
		printWarn("Bad Cmml file! (code 1003)\n");
		printWarn("Reason: Additional 'root' tag(s) found. These will be ignored.\n");
		nl();
		ConsoleTools::enterAny("Press Enter to continue generation...");
	}
	// collect enum defs
	EnumMap enumMaps = mapEnums(root);

	// find format tag
	tinyxml2::XMLElement* format = root->FirstChildElement("format");
	if (!format)
	{
		printErr("Invalid cmml file! (code 1002)\n");
		printErr("Reason: No 'format' tag found.\n");
		nl();
		ConsoleTools::enterAny("Press Enter to return to menu...");
		return {};
	}
	if (auto additionalFormat = format->NextSiblingElement("format"))
	{
		printWarn("Bad Cmml file! (code 1004)\n");
		printWarn("Reason: Additional 'format' tag(s) found. These will be ignored.\n");
		nl();
		ConsoleTools::enterAny("Press Enter to continue generation...");
	}
	// parse commit message
	str output = parseFormat(format, enumMaps);

	return output;
}

std::string Cmml::parseInlineBlock(tinyxml2::XMLElement* _parent, EnumMap& _enums, std::optional<str> _exitOn)
{
	std::string output = "";

	for (tinyxml2::XMLNode* node = _parent->FirstChild(); node; node = node->NextSibling())
	{
		if (auto txt = node->ToText())
		{
			output.append(txt->Value());
			continue;
		}

		if (auto elem = node->ToElement())
		{
			str name = elem->Name();

			// blocks
			if (name == "opt") { output.append(parseOpt(elem, _enums)); continue; }
			
			// inlines (misc)
			if (name == "n") { 
				output.append("\n"); continue; }
			if (name == "t") { output.append("\t"); continue; }

			// inlines (prompts)
			std::optional<str> input = std::nullopt;
			if (name == "enum") input = parseEnum(elem, _enums, _exitOn.has_value());
			if (name == "txt") input = parseTxt(elem, _exitOn.has_value());
			if (name == "num") input = parseNum(elem, _exitOn.has_value());

			if (_exitOn.has_value() && input == _exitOn.value()) return {};
			if (input.has_value()) output.append(input.value());

		}
	}

	return output;
}

std::string Cmml::parseFormat(tinyxml2::XMLElement* _format, EnumMap& _enums)
{
	return parseInlineBlock(_format, _enums);
}

std::string Cmml::parseOpt(tinyxml2::XMLElement* _opt, EnumMap& _enums)
{
	std::string output = "";

	const char* failureAttr = "";
	auto res = _opt->QueryStringAttribute("failureOn", &failureAttr);
	
	str exitOptionalOn(failureAttr);

	return parseInlineBlock(_opt, _enums, exitOptionalOn);
}

std::string Cmml::parseEnum(tinyxml2::XMLElement* _elem, EnumMap& _enums, bool _acceptEmpty)
{
	str name = _elem->Name();
	if (name != "enum") return {};

	// attrib 'id' (required)
	int idAttrib = -1;
	auto res = _elem->QueryIntAttribute("id", &idAttrib);

	if (res != tinyxml2::XML_SUCCESS)
	{
		printErr("Invalid cmml file! (code 2002)\n");
		printErr("Reason: No 'id' attribute found in enum. This attribute is required.\n");
		nl();
		ConsoleTools::enterAny("Press Enter to return to menu...");
		return {};
	}
	auto e = _enums.find(idAttrib);
	if (e == _enums.end() || e->second.size() == 0)
	{
		printErr("Invalid cmml file! (code 2003)\n");
		printErr("Reason: 'id' attribute in enum does not correspond to an enumdef.\n");
		nl();
		ConsoleTools::enterAny("Press Enter to return to menu...");
		return {};
	}

	// attrib 'label' (optional)
	const char* labelAttr = nullptr;
	res = _elem->QueryStringAttribute("label", &labelAttr);
	bool useLabel = (res == tinyxml2::XML_SUCCESS && labelAttr);

	int defaultAttr = 0;
	res = _elem->QueryIntAttribute("default", &defaultAttr);
	bool hasDefault = (res == XML_SUCCESS);

	// execute element logic
	std::vector<Enum<std::string>::Option> enumOptions;

	for (auto enumName : _enums.at(idAttrib))
		enumOptions.push_back({ enumName, enumName });

	std::string prompt = "Choose";
	if (useLabel) prompt.append(" \"" + str(labelAttr) + "\"");
	prompt.append(": ");

	str value;
	if (hasDefault) value = enumOptions[defaultAttr].second;

	ConsoleTools::Enum chooseEnum(prompt, enumOptions);
	chooseEnum.getChoice(value, _acceptEmpty || hasDefault);

	return value;
}

std::string Cmml::parseTxt(tinyxml2::XMLElement* _elem, bool _acceptEmpty)
{
	str name = _elem->Name();
	if (name != "txt") return {};

	const char* labelAttr = nullptr;
	auto res = _elem->QueryStringAttribute("label", &labelAttr);
	bool useLabel = (res == tinyxml2::XML_SUCCESS && labelAttr);

	const char* defaultAttr = nullptr;
	res = _elem->QueryStringAttribute("default", &defaultAttr);
	bool hasDefault = (res == XML_SUCCESS);

	int minLen = 0;
	int maxLen = 256;
	_elem->QueryIntAttribute("minlen", &minLen);
	_elem->QueryIntAttribute("maxlen", &maxLen);

	std::string prompt = "Enter text";
	if (useLabel) prompt.append(" for \"" + str(labelAttr) + "\"");
	prompt.append(": ");

	str value(hasDefault ? defaultAttr : "");
	ConsoleTools::getStr(value, prompt.c_str(), minLen, maxLen, _acceptEmpty || hasDefault);

	return value;
}

std::string Cmml::parseNum(tinyxml2::XMLElement* _elem, bool _acceptEmpty)
{
	str name = _elem->Name();
	if (name != "num") return {};

	const char* labelAttr = nullptr;
	auto res = _elem->QueryStringAttribute("label", &labelAttr);
	bool useLabel = (res == tinyxml2::XML_SUCCESS && labelAttr);

	int defaultAttr = 0;
	res = _elem->QueryIntAttribute("default", &defaultAttr);
	bool hasDefault = (res == XML_SUCCESS);

	int min = MININT;
	int max = MAXINT;
	_elem->QueryIntAttribute("min", &min);
	_elem->QueryIntAttribute("max", &max);

	std::string prompt = "Enter number";
	if (useLabel) prompt.append(" for \"" + str(labelAttr) + "\"");
	prompt.append(": ");

	int value;
	if (ConsoleTools::getInt(value, prompt.c_str(), min, max, _acceptEmpty || hasDefault))
		return std::to_string(value);

	return hasDefault ? std::to_string(defaultAttr) : "";
}
