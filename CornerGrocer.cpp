#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <limits>

using namespace std;

class GroceryTracker {
private:
    map<string, int> itemFrequencies;
    string inputFileName;
    string backupFileName;

public:
    // Constructor sets file names
    GroceryTracker(const string& inputFile, const string& backupFile) {
        inputFileName = inputFile;
        backupFileName = backupFile;
    }

    // Reads the input file and stores item frequencies in the map
    void LoadData() {
        ifstream inputFile(inputFileName);
        string itemName;

        if (!inputFile.is_open()) {
            cout << "Error: Could not open input file." << endl;
            return;
        }

        while (inputFile >> itemName) {
            itemFrequencies[itemName]++;
        }

        inputFile.close();
    }

    // Creates frequency.dat automatically for backup
    void CreateBackupFile() {
        ofstream outputFile(backupFileName);

        if (!outputFile.is_open()) {
            cout << "Error: Could not create backup file." << endl;
            return;
        }

        for (const auto& item : itemFrequencies) {
            outputFile << item.first << " " << item.second << endl;
        }

        outputFile.close();
    }

    // Returns frequency of one specific item
    int GetItemFrequency(const string& itemName) const {
        auto it = itemFrequencies.find(itemName);

        if (it != itemFrequencies.end()) {
            return it->second;
        }

        return 0;
    }

    // Prints all items and numeric frequencies
    void PrintAllFrequencies() const {
        cout << endl;
        cout << "Item Purchase Frequencies" << endl;
        cout << "-------------------------" << endl;

        for (const auto& item : itemFrequencies) {
            cout << item.first << " " << item.second << endl;
        }

        cout << endl;
    }

    // Prints histogram using asterisks
    void PrintHistogram() const {
        cout << endl;
        cout << "Item Purchase Histogram" << endl;
        cout << "-----------------------" << endl;

        for (const auto& item : itemFrequencies) {
            cout << item.first << " ";
            for (int i = 0; i < item.second; ++i) {
                cout << "*";
            }
            cout << endl;
        }

        cout << endl;
    }

    // Displays the menu
    void DisplayMenu() const {
        cout << "Corner Grocer Menu" << endl;
        cout << "------------------" << endl;
        cout << "1. Search for an item frequency" << endl;
        cout << "2. Display all item frequencies" << endl;
        cout << "3. Display histogram" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
    }
};

int main() {
    // Create GroceryTracker object with required file names
    GroceryTracker tracker("CS210_Project_Three_Input_File.txt", "frequency.dat");

    // Load data and create backup file at the start of the program
    tracker.LoadData();
    tracker.CreateBackupFile();

    int userChoice = 0;

    do {
        tracker.DisplayMenu();

        // Input validation for menu choice
        while (!(cin >> userChoice)) {
            cout << "Invalid input. Please enter a number from 1 to 4: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (userChoice) {
        case 1: {
            string itemToSearch;
            cout << "Enter the item you want to search for: ";
            cin >> itemToSearch;

            int frequency = tracker.GetItemFrequency(itemToSearch);
            cout << itemToSearch << " was purchased " << frequency << " time(s)." << endl;
            cout << endl;
            break;
        }

        case 2:
            tracker.PrintAllFrequencies();
            break;

        case 3:
            tracker.PrintHistogram();
            break;

        case 4:
            cout << "Exiting program." << endl;
            break;

        default:
            cout << "Invalid option. Please enter a number from 1 to 4." << endl;
            cout << endl;
            break;
        }

    } while (userChoice != 4);

    return 0;
}