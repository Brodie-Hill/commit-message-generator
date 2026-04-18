/*
Commit Message Generator
WinHelper.h - Various functions to interact with windows.

Copyright (c) 2025 Brodie Hill
Licensed under the MIT License
*/


#pragma once

#include <windows.h>
#include <string>
#include <fstream>
#include <filesystem>
#include <memory>

#include "ConsoleTools.h"

namespace fs = std::filesystem;

const static auto g_savesRoot = fs::absolute("./saves");


namespace WinHelper
{
	/*
	Turns C string into a wide string.
	*/
	static inline std::unique_ptr<wchar_t[]> convertToWStr(const char* input)
	{
		int size = MultiByteToWideChar(CP_UTF8, 0, input, -1, NULL, 0);
		std::unique_ptr<wchar_t[]> wideStr(new wchar_t[size]);
		MultiByteToWideChar(CP_UTF8, 0, input, -1, wideStr.get(), size);
		return wideStr;
	}

	/*
	Copy text to windows clipboard (equivilent to ctrl+C).
	*/
	static inline void copy(std::string& _text)
	{
		if (OpenClipboard(nullptr))
		{
			EmptyClipboard();

			HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, _text.size() + 1);
			memcpy(GlobalLock(hMem), _text.c_str(), _text.size() + 1);
			GlobalUnlock(hMem);

			SetClipboardData(CF_TEXT, hMem);
			CloseClipboard();
		}
	}

	/*
	Open a URL in the system default web browser.
	*/
	static inline bool openUrl(const char* _url)
	{
		auto winStr = convertToWStr(_url);

		HINSTANCE result = ShellExecuteW(
			nullptr,            // parent win
			L"open",            // do operation 'open'
			winStr.get(),       // operate on this file
			nullptr,            // no command line params
			nullptr,            // deafult directory
			SW_SHOWNORMAL       // 
		);

		// more than 32 would indicate success but 32 or less is an error:
		// https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shellexecutew
		if ((int)result <= 32)
		{
			ConsoleTools::printErr("Windows Error! (code 4000)\n");
			ConsoleTools::printErr("Reason: Clipboard-Copy operation failed.");
			ConsoleTools::nl();
			ConsoleTools::enterAny("Press Enter to return to menu...");
			
			return false;
		}

		return true;
	}

	/*
	Open a file in the system default program for that extension.
	*/
	static inline bool openProg(fs::path _path)
	{
		if (!fs::exists(_path)) return;

		// get windows string
		std::wstring wpath = _path.wstring();

		HINSTANCE result = ShellExecuteW(
			nullptr,            // parent win
			L"open",            // do operation 'open'
			wpath.c_str(),      // operate on this file
			nullptr,            // no launch params
			nullptr,            // ??
			SW_SHOWNORMAL       // ??
		);

		// more than 32 would indicate success but 32 or less is an error:
		// https://learn.microsoft.com/en-us/windows/win32/api/shellapi/nf-shellapi-shellexecutew
		if ((int)result <= 32)
		{
			ConsoleTools::printErr("Windows Error! (code 4001)\n");
			ConsoleTools::printErr("Reason: Open program operation failed.");
			ConsoleTools::nl();
			ConsoleTools::enterAny("Press Enter to return to menu...");
			
			return false;
		}

		return true;
	}

	/*
	Safety func to ensure paths are within the program directory
	and not some important file elsewhere.
	*/
	static bool isPathInBounds(const fs::path& p)
	{
		auto absPath = fs::absolute(p);

		if (fs::is_directory(absPath) && absPath == g_savesRoot) return false;

		return std::mismatch(g_savesRoot.begin(), g_savesRoot.end(), absPath.begin()).first == g_savesRoot.end();
	}

	/*
	Upward propagated deletion of empty fodlers, stops when first occupied folder is found up the path.
	*/
	static inline void prune(fs::path _path)
	{
		_path = _path.parent_path();

		while (!_path.empty() && fs::is_directory(_path) && fs::is_empty(_path) && isPathInBounds(_path))
		{
			if (fs::remove(_path))
			{
				_path = _path.parent_path();
			}
			else
			{
				break;
			}
		}
	}

	/*
	Create a new file then open it with the default windows app for the file's extension.
	*/
	static inline bool createAndOpen(fs::path _name)
	{
		if (!isPathInBounds(_name))
		{
			ConsoleTools::printErr("Filesystem error! (code 3000)\n");
			ConsoleTools::printErr(("Reason: Try to create file in out-of-bounds location: " + _name.string() + ".\n").c_str());
			ConsoleTools::nl();
			ConsoleTools::enterAny("Press Enter to return to menu...");
			return false;
		}

		fs::create_directories(_name.parent_path());

		std::ofstream file(_name, std::ios::trunc);
		if (!file)
		{
			ConsoleTools::printErr("Filesystem error! (code 3001)\n");
			ConsoleTools::printErr("Reason: Failed to create the file.\n");
			ConsoleTools::nl();
			ConsoleTools::enterAny("Press Enter to return to menu...");
			return false;
		}

		file.close();

		openProg(_name);
	}

	/*
	Delete a file/folder.
	*/
	static inline bool trash(fs::path _path)
	{
		if (!isPathInBounds(_path))
		{
			ConsoleTools::printErr("Filesystem error! (code 3002)\n");
			ConsoleTools::printErr(("Reason: Try to delete file in out-of-bounds location: " + _path.string() + ".\n").c_str());
			ConsoleTools::nl();
			ConsoleTools::enterAny("Press Enter to return to menu...");
			return false;
		}

		fs::remove(_path);

		prune(_path.parent_path());

		return true;
	}

	/*
	Renames one path to be another. This is same as moving the file too.
	*/
	static inline bool rename(fs::path _path, str _newName)
	{
		fs::path ext = _path.extension();
		fs::path newName = _path.parent_path() / (_newName + ext.string());

		if (!(isPathInBounds(_path) && isPathInBounds(newName)))
		{
			ConsoleTools::printErr("Filesystem error! (code 3002)\n");
			ConsoleTools::printErr(("Reason: Try to move to/from out-of-bounds location:\n  From Path: "+ fs::absolute(_path).string() + "\n  To Path: " + fs::absolute(newName).string()).c_str());
			ConsoleTools::nl();
			ConsoleTools::enterAny("Press Enter to return to menu...");
			return false;
		}

		fs::create_directories(newName.parent_path());

		fs::rename(_path, newName);

		prune(_path);

		return true;
	}
};