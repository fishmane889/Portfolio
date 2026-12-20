#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <iomanip>
#include <limits>

using namespace std;

class GroceryTracker {
private:
    map<string, int> itemFrequency;

public:

    // Read grocery items from the input file
    void ReadFile() {
        ifstream inputFile("CS210_Project_Three_Input_File.txt");

        string item;

        if (!inputFile.is_open()) {
            cout << "Error: Unable to open input file." << endl;
            return;
        }

        while (inputFile >> item) {
            itemFrequency[item]++;
        }

        inputFile.close();

        // Automatically create backup file
        CreateBackupFile();
    }

    // Create frequency.dat backup file
    void CreateBackupFile() {
        ofstream outputFile("frequency.dat");

        if (!outputFile.is_open()) {
            cout << "Error: Unable to create backup file." << endl;
            return;
        }

        for (const auto& item : itemFrequency) {
            outputFile << item.first << " "
                << item.second << endl;
        }

        outputFile.close();
    }

    // Menu Option 1
    void SearchItem() {
        string item;

        cout << "\nEnter the item you wish to search for: ";
        cin >> item;

        if (itemFrequency.find(item) != itemFrequency.end()) {
            cout << item << " was purchased "
                << itemFrequency[item]
                << " times." << endl;
        }
        else {
            cout << item << " was purchased 0 times." << endl;
        }
    }

    // Menu Option 2
    void DisplayAllItems() {
        cout << "\nITEM PURCHASE FREQUENCY" << endl;
        cout << "------------------------" << endl;

        for (const auto& item : itemFrequency) {
            cout << left << setw(15) << item.first
                << item.second << endl;
        }
    }

    // Menu Option 3
    void DisplayHistogram() {
        cout << "\nGROCERY ITEM HISTOGRAM" << endl;
        cout << "------------------------" << endl;

        for (const auto& item : itemFrequency) {
            cout << left << setw(15) << item.first;

            for (int i = 0; i < item.second; i++) {
                cout << "*";
            }

            cout << endl;
        }
    }

    // Display main menu
    void DisplayMenu() {
        cout << "\n================================" << endl;
        cout << "       CORNER GROCER" << endl;
        cout << "================================" << endl;

        cout << "1. Search for an item" << endl;
        cout << "2. Display all item frequencies" << endl;
        cout << "3. Display histogram" << endl;
        cout << "4. Exit program" << endl;

        cout << "================================" << endl;
        cout << "Enter your choice: ";
    }

    // Run the program
    void Run() {
        int choice = 0;

        ReadFile();

        do {
            DisplayMenu();

            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Invalid input. Enter a number from 1 to 4."
                    << endl;
                continue;
            }

            switch (choice) {
            case 1:
                SearchItem();
                break;

            case 2:
                DisplayAllItems();
                break;

            case 3:
                DisplayHistogram();
                break;

            case 4:
                cout << "\nThank you for using Corner Grocer!"
                    << endl;
                break;

            default:
                cout << "Invalid choice. Please enter 1-4."
                    << endl;
                break;
            }

        } while (choice != 4);
    }
};

int main() {
    GroceryTracker tracker;

    tracker.Run();

    return 0;
}