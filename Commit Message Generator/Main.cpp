/*
Commit Message Generator
Main.cpp - Entry point of the application

Copyright (c) 2025 Brodie Hill
Licensed under the MIT License
*/


#include <iostream>
#include "CmmlParser.h"
#include "ConsoleTools.h"
#include "WinHelper.h"


#ifdef _DEBUG
#define BUILD_MODE_STR "debug"
#else
#define BUILD_MODE_STR "release"
#endif
#define VERSION_STR BUILD_MODE_STR " 1.3"


using namespace ConsoleTools;


bool confirm()
{
	bool answer = false;
	Menu confirm(
		"Are You Sure?",
		"",
		"Choose: ",
		{
			{"No", [&] { answer = false; }},
			{"Yes", [&] { answer = true; }}
		}
	);
	confirm.executeChoice();

	return answer;
}


/*
Run the cmml options screen.
*/
void cmmlOptions()
{
	bool goBack = false;
	Menu cmmlOptions(
		"Commit-Message Markup Lang",
		"Learn and Create your own CMML templates to use when generating commit messages.",
		"Choose: ",
		{
			{
				"Back",
				[&] { goBack = true; }
			},
			{
				"New",
				[&]
		{
					str file;
					ConsoleTools::getStr(file, "Enter Name for New Cmml: ");
					WinHelper::createAndOpen(fs::path("saves") / fs::path(file + ".cmml"));
				}
			},
			{
				"Rename/Move",
				[&]
				{
					auto file = ConsoleTools::getFile("Select File: ", ".cmml", "saves", true);
					str newName;
					ConsoleTools::getStr(newName, "Enter New File Path/Name): ");
					WinHelper::rename(file, newName);
				}
			},
			{
				"Delete",
				[&]
				{
					auto file = ConsoleTools::getFile("Select File: ", ".cmml", "saves", true);
					if (confirm())
						WinHelper::trash(file);
				}
			},
			{
				"Open",
				[&]
				{
					auto file = ConsoleTools::getFile("Select File: ", ".cmml", "saves", true);
					WinHelper::openProg(file);
				}
			},
			{
				"Open Folder",
				[&] { WinHelper::openProg("saves"); }
			},
			{
				"View Docs",
				[&]
				{
					WinHelper::openUrl("https://docs.google.com/document/d/14b7hYey_OU8j_rgjHu_9sQscy_XxgQ4Dn93u62qbDz8/edit?usp=sharing");
					goBack = true;
				}
			}
		}
	);
	while (!goBack)
		cmmlOptions.executeChoice();
}

/*
Show the overall app options screen (unused for now).
*/
void appOptions()
{
	bool goBack = false;
	Menu appOptions(
		"Options",
		"Personalize your CMG.",
		"Choose: ",
		{
			{ "Back", [&] { goBack = true; } }
		}
	);

	while (!goBack)
		appOptions.executeChoice();
}

/*
Show the app credits screen.
*/
void credits()
{
	Menu credits(
		"Credits",
		"Program Made by Brodie H\n"
		"XML parser by Lee T: github.com/leethomason/tinyxml2",
		"Press Enter to return...",
		{}
	);
	credits.executeChoice();
}

/*
Show the app changelog screen.
*/
void changelog()
{
	Menu changelog(
		"Changelog",
		"Version: " VERSION_STR "\n\n"
		"1.3 "
		"\tAdded warning message notifying of duplicate CMML format and root elements.\n"
		"\tLinked menu option [Cmml > View Docs] to open docs URL in default browser.\n"
		"1.2 "
		"\tAdded warning message notifying of empty CMML enumdefs.\n"
		"1.1: "
		"\tImproved windows file handling and safety.\n"
		"1.0: "
		"\tFirst full release!",
		"Press Enter to return...",
		{}
	);
	changelog.executeChoice();
}

/*
Show the main menu screen and process options repeatedly until quit.
*/
int main()
{
	Menu main(
		"Commit Message Generator",
		"Generate consistent commit messages!",
		"Choose: ",
		{
			{ "Generate", Cmml::getCommitMessage },
			{ "Cmml", cmmlOptions },
			//{ "Options", appOptions },
			{ "Credits", credits },
			{ "Changelog", changelog },
			{ "Quit", [] { if (confirm()) exit(0); } },
		}
	);
	// wanna add a line above the menu for version, so clear manually instead of everytime menu shows
	main.dontClear();

	while (true)
	{
		// clear and print version line
		system("CLS");
		nl();
		std::cout << "\x1b[90mversion: "<< VERSION_STR <<"\x1b[0m" << std::endl;

		main.executeChoice();
	}
}
