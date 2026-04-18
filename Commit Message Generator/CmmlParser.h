/*
Commit Message Generator
CmmlParser.h - Parses Commit Message Markup files using TinyXML2, generating the output to clipboard.

Copyright (c) 2025 Brodie Hill
Licensed under the MIT License
*/


#pragma once

#include <string>
#include <unordered_map>
#include <optional>

namespace tinyxml2 { class XMLElement; class XMLDocument; }

using EnumMap = std::unordered_map<int, std::vector<std::string>>;


class Cmml final
{
public:

	/*
	Forms the commit message.
	*/
	static std::string getCommitMessage();

private:

	static EnumMap mapEnums(tinyxml2::XMLElement* _docRoot);

	static std::string parseCmml(tinyxml2::XMLDocument* _doc);

	static std::string parseInlineBlock(tinyxml2::XMLElement* _opt, EnumMap& _enums, std::optional<std::string> _exitOn = std::nullopt);

	static std::string parseFormat(tinyxml2::XMLElement* _format, EnumMap& _enums);

	static std::string parseOpt(tinyxml2::XMLElement* _opt, EnumMap& _enums);

	static std::string parseEnum(tinyxml2::XMLElement* _elem, EnumMap& _enums, bool _acceptEmpty = true);

	static std::string parseTxt(tinyxml2::XMLElement* _elem, bool _aceptEmpty);

	static std::string parseNum(tinyxml2::XMLElement* _elem, bool _acceptEmpty);
};

