
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
using namespace std;

// Game Constants
const int SUBJECTS = 3;
const int TOPICS = 4;
const int HOURS = 12;
const int WIN_TOPICS = 8;

const int START_ENERGY = 70;
const int START_BATTERY = 40;
const int STUDY_COST = 15;
const int REST_GAIN = 30;
const int GUEST_GAIN = 20;
const int CHARGE_GAIN = 35;
const int DARK_COST = 25;
const int LOW_ENERGY = 20;

const string NAMES[SUBJECTS] = {
    "Math", "Physics", "Programming"
};

// Player Structure
struct Player {
    int energy;
    int battery;
    int learned;
};

// Function 1: Limit values between 0 and 100
int limit(int value) {
    if (value > 100) return 100;
    if (value < 0) return 0;
    return value;
}

// Function 2: Validate player input
int readChoice(int low, int high) {
    int choice;

    while (true) {
        cout << "Your choice: ";

        if (cin >> choice && choice >= low && choice <= high) {
            return choice;
        }

        if (cin.eof()) {
            exit(0);
        }

        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Wrong input! Please try again.\n";
    }
}

// Function 3: Display Main Menu
int showMenu() {
    cout << "\n========================================\n";
    cout << "          LOAD SHEDDING NIGHT\n";
    cout << "          EXAM PREPARATION GAME\n";
    cout << "========================================\n";
    cout << "1. Start Game\n";
    cout << "2. Help / Instructions\n";
    cout << "3. Exit\n";
    cout << "========================================\n";

    return readChoice(1, 3);
}

// Function 4: Display Help
void showHelp() {
    cout << "\n========== GAME INSTRUCTIONS ==========\n";

    cout << "Your exam is tomorrow!\n";
    cout << "You have 12 hours to learn at least 8 topics.\n";

    cout << "\nGAME RULES:\n";
    cout << "1. Studying uses 15 energy points.\n";
    cout << "2. Resting restores 30 energy points.\n";
    cout << "3. Charging restores 35 battery points.\n";
    cout << "4. Electricity goes out every third hour.\n";
    cout << "5. Studying in darkness uses 25 battery points.\n";
    cout << "6. Guests arrive during the fifth hour.\n";
    cout << "7. Sitting with guests restores 20 energy points.\n";
    cout << "8. Energy and battery stay between 0 and 100.\n";
    cout << "9. Studying is not allowed at energy 20 or below.\n";
    cout << "10. Charging is unavailable during darkness\n";
    cout << "    and the charger-blocked period.\n";
    cout << "11. Choosing Continue Studying in hour 5 blocks charging\n";
    cout << "    during hours 6 and 7.\n";

    cout << "\nPLAYER CHOICES:\n";
    cout << "1. Study\n";
    cout << "2. Rest\n";
    cout << "3. Charge Battery\n";
    cout << "4. Sit with Guests (hour 5)\n";
    cout << "5. Continue Studying (hour 5)\n";

    cout << "\nWINNING CONDITION:\n";
    cout << "Learn at least 8 topics within 12 hours.\n";

    cout << "\nLOSING CONDITION:\n";
    cout << "Learn fewer than 8 topics after 12 hours.\n";

    cout << "======================================\n";
}

// Function 5: Display Game Screen
void showScreen(
    const Player* p,
    int hour,
    const int book[SUBJECTS][TOPICS],
    bool dark
) {
    cout << "\n========================================\n";
    cout << " LOAD SHEDDING NIGHT   Hour "
        << hour << "/" << HOURS << "\n";

    cout << (dark ? " [ LIGHT IS GONE ]\n" : " [ Light is on ]\n");

    cout << "----------------------------------------\n";

    cout << "Energy: " << p->energy
        << "   Battery: " << p->battery
        << "   Topics: " << p->learned
        << "/" << (SUBJECTS * TOPICS)
        << " (Target: " << WIN_TOPICS << ")\n";

    for (int s = 0; s < SUBJECTS; s++) {
        cout << " " << NAMES[s] << ": ";

        for (int t = 0; t < TOPICS; t++) {
            cout << (book[s][t] ? "[X]" : "[ ]");
        }

        cout << "\n";
    }

    cout << "========================================\n";
}

// Function 6: Mark Next Unlearned Topic
void learnTopic(Player* p, int book[SUBJECTS][TOPICS]) {
    for (int s = 0; s < SUBJECTS; s++) {
        for (int t = 0; t < TOPICS; t++) {

            if (book[s][t] == 0) {
                book[s][t] = 1;
                p->learned++;

                cout << "You learned "
                    << NAMES[s] << " topic "
                    << t + 1 << ".\n";

                return;
            }
        }
    }

    cout << "All topics are already learned.\n";
}

// Function 7: Study Action
bool study(
    Player* p,
    int book[SUBJECTS][TOPICS],
    bool dark
) {
    // Improvement 1: Check remaining topics first
    if (p->learned >= SUBJECTS * TOPICS) {
        cout << "All topics are already learned.\n";
        return false;
    }

    if (p->energy <= LOW_ENERGY) {
        cout << "You are too tired. Please rest before studying.\n";
        return false;
    }

    if (dark && p->battery < DARK_COST) {
        cout << "No light and not enough battery.\n";
        return false;
    }

    if (dark) {
        p->battery -= DARK_COST;
    }

    p->energy = limit(p->energy - STUDY_COST);

    learnTopic(p, book);

    return true;
}

// Function 8: Load Best Score
int loadBest() {
    int best = 0;

    ifstream file("best_score.txt");

    if (file) {
        file >> best;
    }

    return best;
}

// Function 9: Save Best Score
void saveBest(int best) {
    ofstream file("best_score.txt");

    // Improvement 3: Check file opening
    if (!file) {
        cout << "Error: Unable to save best score.\n";
        return;
    }

    file << best;

    if (!file) {
        cout << "Error: Score could not be written.\n";
        return;
    }

    cout << "New best score saved successfully.\n";
}

// Function 10: Main Function
int main() {

    while (true) {

        int menuChoice = showMenu();

        if (menuChoice == 2) {
            showHelp();
            continue;
        }

        if (menuChoice == 3) {
            cout << "\nThank you for playing!\n";
            break;
        }

        // Initialize a new game
        Player player = {
            START_ENERGY,
            START_BATTERY,
            0
        };

        int book[SUBJECTS][TOPICS] = { 0 };

        int noCharger = 0;
        int best = loadBest();

        cout << "\nYou have an exam tomorrow.\n";
        cout << "The electricity keeps going out.\n";

        cout << "Learn " << WIN_TOPICS
            << " topics in " << HOURS << " hours.\n";

        cout << "Best score: " << best << "\n";

        // Main 12-hour game loop
        for (int hour = 1; hour <= HOURS; hour++) {

            bool dark = (hour % 3 == 0);
            bool done = false;

            bool chargerBlocked = noCharger > 0;

            if (chargerBlocked) {
                noCharger--;
            }

            showScreen(&player, hour, book, dark);

            while (!done) {

                // Guest Event
                if (hour == 5) {

                    cout << "Guests have come!\n";
                    cout << "1. Sit with them\n";
                    cout << "2. Keep studying\n";

                    if (readChoice(1, 2) == 1) {

                        player.energy =
                            limit(player.energy + GUEST_GAIN);

                        done = true;
                    }
                    else if (player.energy <= LOW_ENERGY) {

                        cout << "Too tired to study. Sit with them.\n";
                    }
                    else {

                        done = study(&player, book, dark);

                        if (done) {
                            noCharger = 2;
                        }
                    }
                }

                // Normal Game Choices
                else {

                    cout << "\n1. Study\n";
                    cout << "2. Rest\n";
                    cout << "3. Charge phone\n";

                    int choice = readChoice(1, 3);

                    if (choice == 1) {

                        done = study(&player, book, dark);
                    }

                    else if (choice == 2) {

                        player.energy =
                            limit(player.energy + REST_GAIN);

                        done = true;
                    }

                    else if (dark || chargerBlocked) {

                        cout << "You cannot charge right now.\n";
                    }

                    else {

                        player.battery =
                            limit(player.battery + CHARGE_GAIN);

                        done = true;
                    }
                }
            }
        }

        // Final Game Result
        cout << "\n========== MORNING ==========\n";

        cout << "You learned "
            << player.learned << " topics.\n";

        if (player.learned >= WIN_TOPICS) {
            cout << "YOU WIN!\n";
        }
        else {
            cout << "YOU LOSE!\n";
        }

        // Save New Best Score
        if (player.learned > best) {
            saveBest(player.learned);
        }

        cout << "=============================\n";
    }

    return 0;
}
