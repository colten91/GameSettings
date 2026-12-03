/*
 * Program Name: Simple Game Settings & Player Profile Manager
 * Course Work:  C++ Programming
 * Library Used: mINI (https://github.com/metayeti/mINI)
 * Description:  Simple console program that reads, edits, searches, and
 *               saves game settings and player profiles in an .ini file.
 */

#include <iostream>
#include <string>
#include "mini/ini.h"

using namespace std;

// name of the INI file
const string CONFIG_FILE = "game_settings.ini";


// function prototypes

string makeLowercase(string text);
int getValidInt(string prompt, int minVal, int maxVal);
string getYesOrNo(string prompt);
string getSimpleWord(string prompt);

void fillDefaultSettings(mINI::INIStructure & ini);
bool loadConfigFile(mINI::INIFile & file, mINI::INIStructure & ini);
void printMenu(bool hasUnsavedChanges);

void viewAllSettings(mINI::INIStructure & ini);
void editGraphicsSettings(mINI::INIStructure & ini, bool & changed);
void editAudioSettings(mINI::INIStructure & ini, bool & changed);
void addPlayerProfile(mINI::INIStructure & ini, bool & changed);
void viewPlayerProfile(mINI::INIStructure & ini);
void deletePlayerProfile(mINI::INIStructure & ini, bool & changed);
void searchSetting(mINI::INIStructure & ini);
void saveSettings(mINI::INIFile & file, mINI::INIStructure & ini, bool & changed);
void resetSettings(mINI::INIFile & file, mINI::INIStructure & ini, bool & changed);


// Input Validation:


// converts uppercase to lower
string makeLowercase(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = text[i] + ('a' - 'A');
        }
    }
    return text;
}

// whole number between min and max
int getValidInt(string prompt, int minVal, int maxVal) {
    int number = 0;
    bool valid = false;

    while (!valid) {
        cout << prompt << " (" << minVal << " to " << maxVal << "): ";
        cin >> number;

        // must be a number
        if (!cin.good()) {
            cerr << "Error: You must enter a whole integer number!\n";
            cin.clear();
            cin.ignore(256, '\n');
            continue;
        }

        // error decimals
        char nextChar = (char)cin.peek();
        if (nextChar != '\n') {
            cerr << "Error: Enter only a whole number without decimals or letters!\n";
            cin.ignore(256, '\n');
            continue;
        }

        //clear input buffer
        cin.ignore(256, '\n');

        if (number < minVal || number > maxVal) {
            cerr << "Error: Number must be between " << minVal << " and " << maxVal << "!\n";
            continue;
        }

        valid = true;
    }
    return number;
}

// yes/no prompt
string getYesOrNo(string prompt) {
    string answer = "";
    while (true) {
        cout << prompt << " (yes/no): ";
        getline(cin, answer);
        answer = makeLowercase(answer);

        if (answer == "yes" || answer == "y") {
            return "true";
        }
        if (answer == "no" || answer == "n") {
            return "false";
        }
        cerr << "Error: Please type 'yes' or 'no'!\n";
    }
}
//read word
string getSimpleWord(string prompt) {
    string word = "";
    while (true) {
        cout << prompt;
        getline(cin, word);

        if (word.length() == 0) {
            cerr << "Error: Input cannot be empty!\n";
            continue;
        }
        if (word.length() > 20) {
            cerr << "Error: Maximum length is 20 characters!\n";
            continue;
        }

        bool onlyAllowedChars = true;
        for (int i = 0; i < (int)word.length(); i++) {
            char c = word[i];
            bool isLetter = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
            bool isDigit = (c >= '0' && c <= '9');

            if (!isLetter && !isDigit && c != '_') {
                onlyAllowedChars = false;
                break;
            }
        }

        if (!onlyAllowedChars) {
            cerr << "Error: Use only letters, numbers, and underscores (no spaces)!\n";
            continue;
        }
        return makeLowercase(word);
    }
}


//helper functions:


// fills default settings
void fillDefaultSettings(mINI::INIStructure & ini) {
    ini.clear();

    // [general]
    ini["general"]["game_title"] = "StarQuest";
    ini["general"]["active_profile"] = "player1";

    // [graphics]
    ini["graphics"]["width"] = "1920";
    ini["graphics"]["height"] = "1080";
    ini["graphics"]["fullscreen"] = "true";
    ini["graphics"]["fps_limit"] = "60";

    // [audio]
    ini["audio"]["master_volume"] = "80";
    ini["audio"]["music_volume"] = "60";
    ini["audio"]["muted"] = "false";

    // default
    ini["profile_player1"]["difficulty"] = "normal";
    ini["profile_player1"]["hero_class"] = "warrior";
}

// read file or create default
bool loadConfigFile(mINI::INIFile & file, mINI::INIStructure & ini) {
    bool readSuccess = file.read(ini);

    if (!readSuccess || ini.size() == 0) {
        cout << "Config file '" << CONFIG_FILE << "' not found. Creating default file...\n";
        fillDefaultSettings(ini);

        //writes clean file with spaces around =
        if (!file.generate(ini, true)) {
            cerr << "Error: Could not create '" << CONFIG_FILE << "'!\n";
            return false;
        }
        cout << "Default file '" << CONFIG_FILE << "' created successfully.\n";
        return true;
    }

    cout << "Loaded '" << CONFIG_FILE << "' (" << ini.size() << " sections).\n";
    return true;
}
//main menu
void printMenu(bool hasUnsavedChanges) {
    cout << "\n========================================\n";
    cout << "   GAME SETTINGS & PROFILE MANAGER\n";
    if (hasUnsavedChanges) {
        cout << "   Status: [UNSAVED CHANGES]\n";
    } else {
        cout << "   Status: [ALL SAVED]\n";
    }
    cout << "========================================\n";
    cout << "  1. View all settings\n";
    cout << "  2. Edit graphics settings\n";
    cout << "  3. Edit audio settings\n";
    cout << "  4. Add a new player profile\n";
    cout << "  5. View a player profile\n";
    cout << "  6. Delete a player profile\n";
    cout << "  7. Search for a setting\n";
    cout << "  8. Save changes to file\n";
    cout << "  9. Reset all settings to defaults\n";
    cout << "  0. Exit\n";
    cout << "----------------------------------------\n";
}


// menu functions:


// prints every section
void viewAllSettings(mINI::INIStructure & ini) {
    cout << "\n========== ALL SETTINGS ==========\n";
    if (ini.size() == 0) {
        cout << "There are no settings stored right now.\n";
        return;
    }

    // Loop through every section in the mINI structure
    for (auto const & section : ini) {
        string sectionName = section.first;
        auto const & keys = section.second;
        cout << "\n[" << sectionName << "]\n";

        // Loop through every key-value pair inside this section
        for (auto const & item : keys) {
            cout << "  " << item.first << " = " << item.second << "\n";
        }
    }
    cout << "\n==================================\n";
}

//[graphics]
void editGraphicsSettings(mINI::INIStructure & ini, bool & changed) {
    cout << "\n- Edit Graphics Settings -\n";

    cout << "Current width:      " << ini.get("graphics").get("width") << "\n";
    cout << "Current height:     " << ini.get("graphics").get("height") << "\n";
    cout << "Current fullscreen: " << ini.get("graphics").get("fullscreen") << "\n";
    cout << "Current FPS limit:  " << ini.get("graphics").get("fps_limit") << "\n\n";

    int width = getValidInt("Enter screen width", 640, 7680);
    int height = getValidInt("Enter screen height", 480, 4320);

    if (width < height) {
        cout << "Note: Width is smaller than height (vertical screen mode).\n";
    }

    string fullscreen = getYesOrNo("Enable fullscreen?");
    int fps = getValidInt("Enter FPS limit", 30, 360);

    // save the new values in []
    ini["graphics"]["width"] = to_string(width);
    ini["graphics"]["height"] = to_string(height);
    ini["graphics"]["fullscreen"] = fullscreen;
    ini["graphics"]["fps_limit"] = to_string(fps);

    changed = true;
    cout << "Graphics settings updated in memory.\n";
}
//[audio]
void editAudioSettings(mINI::INIStructure & ini, bool & changed) {
    cout << "\n- Edit Audio Settings -\n";
    cout << "Current master volume: " << ini.get("audio").get("master_volume") << "%\n";
    cout << "Current music volume:  " << ini.get("audio").get("music_volume") << "%\n";
    cout << "Current muted:         " << ini.get("audio").get("muted") << "\n\n";

    int master = getValidInt("Enter master volume %", 0, 100);
    int music = getValidInt("Enter music volume %", 0, 100);
    string muted = getYesOrNo("Mute all sound?");

    if (muted == "true" && master > 0) {
        cout << "Note: Sound is muted. Volume will apply after unmuting.\n";
    }

    ini["audio"]["master_volume"] = to_string(master);
    ini["audio"]["music_volume"] = to_string(music);
    ini["audio"]["muted"] = muted;

    changed = true;
    cout << "Audio settings updated in memory.\n";
}

//create new player profile
void addPlayerProfile(mINI::INIStructure & ini, bool & changed) {
    cout << "\n- Add New Player Profile -\n";
    string name = getSimpleWord("Enter new profile name: ");
    string sectionName = "profile_" + name;

    //check if profile already exists
    if (ini.has(sectionName)) {
        cerr << "Error: Profile '" << name << "' already exists!\n";
        return;
    }

    cout << "Choose difficulty (1 = Easy, 2 = Normal, 3 = Hard):\n";
    int diffChoice = getValidInt("Select difficulty", 1, 3);
    string difficulty = "normal";
    if (diffChoice == 1) {
        difficulty = "easy";
    } else if (diffChoice == 3) {
        difficulty = "hard";
    }

    cout << "Choose hero class (1 = Warrior, 2 = Mage, 3 = Archer):\n";
    int classChoice = getValidInt("Select class", 1, 3);
    string heroClass = "warrior";
    if (classChoice == 2) {
        heroClass = "mage";
    } else if (classChoice == 3) {
        heroClass = "archer";
    }

    // store keys for the new profile
    ini[sectionName]["difficulty"] = difficulty;
    ini[sectionName]["hero_class"] = heroClass;

    string setActive = getYesOrNo("Set '" + name + "' as the active profile?");
    if (setActive == "true") {
        ini["general"]["active_profile"] = name;
    }

    changed = true;
    cout << "Profile '" << name << "' created successfully!\n";
}

// display player profile
void viewPlayerProfile(mINI::INIStructure & ini) {
    cout << "\n--- View Player Profile ---\n";
    string name = getSimpleWord("Enter profile name to view: ");
    string sectionName = "profile_" + name;

    if (!ini.has(sectionName)) {
        cerr << "Error: Profile '" << name << "' was not found!\n";
        return;
    }

    cout << "\nProfile: " << name << "\n";
    cout << "  Difficulty: " << ini.get(sectionName).get("difficulty") << "\n";
    cout << "  Hero Class: " << ini.get(sectionName).get("hero_class") << "\n";
    if (ini.get("general").get("active_profile") == name) {
        cout << "  Status:     ACTIVE PROFILE\n";
    }
}

// delete player profile
void deletePlayerProfile(mINI::INIStructure & ini, bool & changed) {
    cout << "\n--- Delete Player Profile ---\n";
    string name = getSimpleWord("Enter profile name to delete: ");
    string sectionName = "profile_" + name;

    if (!ini.has(sectionName)) {
        cerr << "Error: Profile '" << name << "' does not exist!\n";
        return;
    }

    string confirm = getYesOrNo("Are you sure you want to delete '" + name + "'?");
    if (confirm != "true") {
        cout << "Deletion cancelled.\n";
        return;
    }

    //remove profile section
    ini.remove(sectionName);

    if (ini.get("general").get("active_profile") == name) {
        ini["general"]["active_profile"] = "none";
        cout << "Notice: Active profile was deleted and set to 'none'.\n";
    }

    changed = true;
    cout << "Profile '" << name << "' deleted.\n";
}

// search for key
void searchSetting(mINI::INIStructure & ini) {
    cout << "\n- Search for a Setting -\n";
    string sectionName = "";
    string keyName = "";

    cout << "Enter section name (example: graphics, AUDIO, general): ";
    getline(cin, sectionName);
    if (sectionName.length() == 0) {
        cerr << "Error: Section name cannot be empty!\n";
        return;
    }
    if (!ini.has(sectionName)) {
        cerr << "Section [" << sectionName << "] was not found!\n";
        return;
    }

    cout << "Enter key name (example: width, master_volume): ";
    getline(cin, keyName);
    if (keyName.length() == 0) {
        cerr << "Error: Key name cannot be empty!\n";
        return;
    }

    auto sectionData = ini.get(sectionName);
    if (!sectionData.has(keyName)) {
        cerr << "Key '" << keyName << "' was not found in [" << sectionName << "]!\n";
        return;
    }

    cout << "Found: [" << sectionName << "] " << keyName
         << " = " << sectionData.get(keyName) << "\n";
}

void saveSettings(mINI::INIFile & file, mINI::INIStructure & ini, bool & changed) {
    cout << "\n- Save Settings to File -\n";
    cout << "  1. Smart Write (keeps comments inside settings file)\n";
    cout << "  2. Clean Generate \n";
    int saveChoice = getValidInt("Choose save mode", 1, 2);

    bool ok = false;
    if (saveChoice == 1) {
        ok = file.write(ini, true);
    } else {
        ok = file.generate(ini, true);
    }

    if (ok) {
        changed = false;
        cout << "Settings saved to '" << CONFIG_FILE << "'!\n";
    } else {
        cerr << "Error: Could not save settings to disk!\n";
    }
}

void resetSettings(mINI::INIFile & file, mINI::INIStructure & ini, bool & changed) {
    cout << "\n- Reset to Factory Defaults -\n";
    string confirm = getYesOrNo("Reset all settings and delete custom profiles?");

    if (confirm != "true") {
        cout << "Reset cancelled.\n";
        return;
    }

    fillDefaultSettings(ini);
    if (file.generate(ini, true)) {
        changed = false;
        cout << "All settings reset to default and saved.\n";
    } else {
        cerr << "Error: file save failed!\n";
    }
}


// main function:

int main() {
    // create the file handler and the in-memory
    mINI::INIFile configFile(CONFIG_FILE);
    mINI::INIStructure iniData;

    cout << "Starting Game Settings & Profile Manager\n";
    if (!loadConfigFile(configFile, iniData)) {
        return 1;
    }

    bool hasUnsavedChanges = false;
    bool running = true;

    while (running) {
        printMenu(hasUnsavedChanges);
        int choice = getValidInt("Choose an option", 0, 9);

        switch (choice) {
            case 1: viewAllSettings(iniData); break;
            case 2: editGraphicsSettings(iniData, hasUnsavedChanges); break;
            case 3: editAudioSettings(iniData, hasUnsavedChanges); break;
            case 4: addPlayerProfile(iniData, hasUnsavedChanges); break;
            case 5: viewPlayerProfile(iniData); break;
            case 6: deletePlayerProfile(iniData, hasUnsavedChanges); break;
            case 7: searchSetting(iniData); break;
            case 8: saveSettings(configFile, iniData, hasUnsavedChanges); break;
            case 9: resetSettings(configFile, iniData, hasUnsavedChanges); break;
            case 0:
                if (hasUnsavedChanges) {
                    string saveBeforeExit = getYesOrNo("Save unsaved changes before exiting?");
                    if (saveBeforeExit == "true") {
                        if (configFile.write(iniData, true)) {
                            cout << "Changes saved.\n";
                        } else {
                            cerr << "Error: Failed to save changes!\n";
                        }
                    }
                }
                cout << "Goodbye!\n";
                running = false;
                break;
        }
    }

    return 0;
}