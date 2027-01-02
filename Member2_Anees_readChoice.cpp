#include <iostream>
#include <limits>
#include <cstdlib>
using namespace std;


// First Working Function: readChoice()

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
            {
                exit(0);
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Please enter a valid number.\n";
        }
    }
}

// Temporary test main() for testing readChoice()
int main()
{
    cout << "LOAD SHEDDING NIGHT\n";
    cout << "1. Start Game\n";
    cout << "2. Help\n";
    cout << "3. Exit\n\n";

    int result = readChoice(1, 3);

    cout << "\nYour selected choice is: " << result << endl;

    return 0;
}