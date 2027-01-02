
#include <iostream>
#include <limits>
#include <cstdlib>
using namespace std;



// Supporting input function for menu testing
int readChoice(int low, int high)
{
    int choice;

    while (true)
    {
        cout << "Enter your choice (" << low
            << " to " << high << "): ";

        if (cin >> choice)
        {
            if (choice >= low && choice <= high)
            {
                return choice;
            }
            else
            {
                cout << "Invalid choice! Try again.\n";
            }
        }
        else
        {
            if (cin.eof())
                exit(0);

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Please enter a valid number.\n";
        }
    }
}

// Malik's assigned function
int showMenu()
{
    cout << "\n================================\n";
    cout << "       LOAD SHEDDING NIGHT\n";
    cout << "================================\n";
    cout << "1. START GAME\n";
    cout << "2. HELP\n";
    cout << "3. EXIT\n";
    cout << "================================\n";

    int choice = readChoice(1, 3);

    return choice;
}

// Temporary test main()
int main()
{
    int selectedOption = showMenu();

    cout << "\nYou selected: ";

    if (selectedOption == 1)
        cout << "START GAME\n";
    else if (selectedOption == 2)
        cout << "HELP\n";
    else
        cout << "EXIT\n";

    return 0;
}
