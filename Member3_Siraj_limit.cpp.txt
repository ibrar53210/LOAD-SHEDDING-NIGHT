#include <iostream>
using namespace std;



int limit(int value)
{
    if (value < 0)
        return 0;

    if (value > 100)
        return 100;

    return value;
}

// Temporary test main()
int main()
{
    int number;

    cout << "LOAD SHEDDING NIGHT\n";
    cout << "Enter an energy value: ";
    cin >> number;

    int result = limit(number);

    cout << "Value after applying limit: "
        << result << endl;

    return 0;
}
