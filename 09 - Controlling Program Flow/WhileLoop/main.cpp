// Section 9
// While Loop

#include <iostream>
#include <limits>

using namespace std;

int main() {
    // 1. Countdown
    int countdown_num{};
    cout << "Enter a positive integer - start the countdown: ";
    if (!(cin >> countdown_num)) {
        return 1;
    }

    while (countdown_num > 0) {
        cout << countdown_num << endl;
        --countdown_num;
    }
    cout << "Blast off!" << endl;

    // 2. Count up
    int count_up_num{};
    cout << "Enter a positive integer to count up to: ";
    if (!(cin >> count_up_num)) {
        return 1;
    }

    int i{1};
    while (i <= count_up_num) {
        cout << i << endl;
        ++i;
    }

    // 3. Validate integer less than 100
    int limit_number{};
    while (true) {
        cout << "Enter an integer less than 100: ";
        if (!(cin >> limit_number)) {
            if (cin.eof()) {
                return 1;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, try again" << endl;
            continue;
        }
        if (limit_number < 100) {
            break;
        }
        cout << "Out of range, try again" << endl;
    }

    cout << "Thanks" << endl;

    // 4. Validate integer between 1 and 5
    bool done{false};
    int menu_number{0};

    while (!done) {
        cout << "Enter an integer between 1 and 5: ";
        if (!(cin >> menu_number)) {
            if (cin.eof()) {
                return 1;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input, try again" << endl;
            continue;
        }

        if (menu_number < 1 || menu_number > 5) {
            cout << "Out of range, try again" << endl;
        } else {
            cout << "Thanks!" << endl;
            done = true;
        }
    }

    cout << endl;
    return 0;
}
