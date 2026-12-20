/*
 * Corner Grocer - CS 210 Project Three
 * Reads grocery purchases, counts item frequencies, and provides a menu.
 * The program also writes the accumulated counts to frequency.dat.
 */

#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

// Convert text to lowercase so searches are not case-sensitive.
string ToLower(string text) {
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char character) {
            return static_cast<char>(tolower(character));
        });
    return text;
}

// Read the input file and count each grocery item.
map<string, int> ReadGroceryData(const string& fileName) {
    map<string, int> itemFrequency;
    ifstream inputFile(fileName);
    string item;

    if (!inputFile.is_open()) {
        cerr << "Error: Could not open " << fileName << "." << endl;
        return itemFrequency;
    }

    while (getline(inputFile, item)) {
        // Remove any extra spaces at the beginning or end.
        size_t first = item.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            continue;
        }

        size_t last = item.find_last_not_of(" \t\r\n");
        item = item.substr(first, last - first + 1);

        // Store the original item spelling while counting without case sensitivity.
        string key = ToLower(item);
        if (itemFrequency.find(key) == itemFrequency.end()) {
            itemFrequency[key] = 1;
        } else {
            itemFrequency[key]++;
        }
    }

    inputFile.close();
    return itemFrequency;
}

// Save all item counts so the data is available in a separate file.
void WriteFrequencyFile(const map<string, int>& itemFrequency) {
    ofstream outputFile("frequency.dat");

    if (!outputFile.is_open()) {
        cerr << "Error: Could not create frequency.dat." << endl;
        return;
    }

    for (const auto& entry : itemFrequency) {
        outputFile << entry.first << " " << entry.second << endl;
    }

    outputFile.close();
}

// Option 1: Display the number of times one item was purchased.
void SearchForItem(const map<string, int>& itemFrequency) {
    string searchItem;

    cout << "Enter the item you want to look for: ";
    getline(cin, searchItem);

    string key = ToLower(searchItem);
    auto foundItem = itemFrequency.find(key);

    if (foundItem != itemFrequency.end()) {
        cout << searchItem << " was purchased "
             << foundItem->second << " time(s)." << endl;
    } else {
        cout << searchItem << " was not found." << endl;
    }
}

// Option 2: Display every item and its purchase frequency.
void PrintAllItems(const map<string, int>& itemFrequency) {
    cout << "\nItems purchased and their frequencies:" << endl;

    for (const auto& entry : itemFrequency) {
        cout << entry.first << " " << entry.second << endl;
    }
}

// Option 3: Display a text-based histogram.
void PrintHistogram(const map<string, int>& itemFrequency) {
    cout << "\nItem purchase histogram:" << endl;

    for (const auto& entry : itemFrequency) {
        cout << entry.first << " ";

        for (int count = 0; count < entry.second; count++) {
            cout << "*";
        }

        cout << endl;
    }
}

int main() {
    const string inputFileName = "CS210_Project_Three_Input_File.txt";
    map<string, int> itemFrequency = ReadGroceryData(inputFileName);

    if (itemFrequency.empty()) {
        cout << "No grocery data was loaded. Make sure the input file is "
             << "in the same folder as the program." << endl;
        return 1;
    }

    // Create the backup data file when the program starts.
    WriteFrequencyFile(itemFrequency);

    int menuChoice = 0;

    while (menuChoice != 4) {
        cout << "\n========== Corner Grocer ==========" << endl;
        cout << "1. Search for an item" << endl;
        cout << "2. Display all item frequencies" << endl;
        cout << "3. Display item frequency histogram" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";

        string choiceInput;
        getline(cin, choiceInput);

        // Validate that the menu choice is a single number from 1 through 4.
        if (choiceInput.length() != 1 ||
            choiceInput[0] < '1' || choiceInput[0] > '4') {
            cout << "Invalid choice. Please enter 1, 2, 3, or 4." << endl;
            continue;
        }

        menuChoice = choiceInput[0] - '0';

        switch (menuChoice) {
        case 1:
            SearchForItem(itemFrequency);
            break;
        case 2:
            PrintAllItems(itemFrequency);
            break;
        case 3:
            PrintHistogram(itemFrequency);
            break;
        case 4:
            cout << "Thank you for using Corner Grocer. Goodbye!" << endl;
            break;
        default:
            cout << "Invalid menu choice." << endl;
            break;
        }
    }

    return 0;
}
