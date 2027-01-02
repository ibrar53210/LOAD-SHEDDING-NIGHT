#include <iostream>
#include <fstream>
using namespace std;


int loadBest()
{
    ifstream file("best_score.txt");

    int best = 8;

    if (file.is_open())
    {
        file >> best;
        file.close();
    }

    return best;
}

// Temporary test main()
int main()
{
    int score = loadBest();

    cout << "LOAD SHEDDING NIGHT\n";
    cout << "Previous Best Score: "
        << score << endl;

    return 0;
}
