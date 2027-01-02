#include <iostream>
using namespace std;
int main()
{
    int choice;

    cout << "================================\n";
    cout << "       LOAD SHEDDING NIGHT\n";
    cout << "================================\n";

    do
    {
        cout << "\n1. START GAME\n";
        cout << "2. HELP\n";
        cout << "3. EXIT\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            cout << "\nGame is starting...\n";
            cout << "Welcome to LOAD SHEDDING NIGHT!\n";
        }
        else if (choice == 2)
        {
            cout << "\nHELP\n";
            cout << "Learn 8 topics within 12 hours.\n";
            cout << "Manage your energy and battery.\n";
        }
        else if (choice == 3)
        {
            cout << "\nThank you for playing!\n";
        }
        else
        {
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 3);

    return 0;
}
