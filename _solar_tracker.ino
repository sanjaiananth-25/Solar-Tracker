#include <iostream>     // For input/output (cin, cout)
#include <iomanip>      // For formatting output (setw, setfill)
#include <ctime>        // For date and time functions
#include <chrono>       // For precise timing control
#include <thread>       // For delay/sleep operations
#include <cstdlib>      // For system() function (to clear screen)
using namespace std;
using namespace std::chrono;

// Clear screen function
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// 🕒 DIGITAL CLOCK FUNCTION
void digitalClock() {
    int runTime;
    cout << "\n----------------------------\n";
    cout << "     🕒 DIGITAL CLOCK (IST)\n";
    cout << "----------------------------\n";
    cout << "Enter how many seconds you want the clock to run: ";
    cin >> runTime;

    for (int i = 0; i < runTime; i++) {
        time_t now = time(0);
        tm *ltm = gmtime(&now);  // get UTC time

        // Convert UTC to IST (+5:30)
        int hour = (ltm->tm_hour + 5) % 24;
        int minute = ltm->tm_min + 30;
        int second = ltm->tm_sec;
        int day = ltm->tm_mday;
        int month = 1 + ltm->tm_mon;
        int year = 1900 + ltm->tm_year;

        // Adjust overflow
        if (minute >= 60) {
            minute -= 60;
            hour = (hour + 1) % 24;
        }

        clearScreen();
        cout << "-----------------------------------\n";
        cout << "          DIGITAL CLOCK\n";
        cout << "-----------------------------------\n";
        cout << setfill('0') << setw(2) << hour << ":"
             << setfill('0') << setw(2) << minute << ":"
             << setfill('0') << setw(2) << second << " (IST)\n";
        cout << "-----------------------------------\n";
        cout << "Date: " << day << "/" << month << "/" << year << endl;
        cout << "Running... (" << i + 1 << "/" << runTime << " sec)" << endl;

        this_thread::sleep_for(chrono::seconds(1));
    }

    cout << "\n✅ Clock stopped after " << runTime << " seconds.\n";
}

// ⏱ STOPWATCH FUNCTION
void stopwatch() {
    int hrInput, minInput, secInput;
    cout << "\n----------------------------\n";
    cout << "        ⏱ STOPWATCH\n";
    cout << "----------------------------\n";
    cout << "Enter hours: ";
    cin >> hrInput;
    cout << "Enter minutes: ";
    cin >> minInput;
    cout << "Enter seconds: ";
    cin >> secInput;

    int totalSeconds = (hrInput * 3600) + (minInput * 60) + secInput;

    if (totalSeconds <= 0) {
        cout << "Invalid time entered! Stopwatch cannot run.\n";
        return;
    }

    cout << "Press Enter to start...";
    cin.ignore();
    cin.get();

    auto start = steady_clock::now();

    for (int i = 0; i < totalSeconds; i++) {
        clearScreen();

        auto now = steady_clock::now();
        auto elapsed = duration_cast<seconds>(now - start).count();

        int hr = elapsed / 3600;
        int min = (elapsed % 3600) / 60;
        int sec = elapsed % 60;

        cout << "-----------------------------------\n";
        cout << "           STOPWATCH\n";
        cout << "-----------------------------------\n";
        cout << setfill('0') << setw(2) << hr << ":"
             << setfill('0') << setw(2) << min << ":"
             << setfill('0') << setw(2) << sec << endl;
        cout << "-----------------------------------\n";
        cout << "Elapsed: " << elapsed << " seconds\n";

        this_thread::sleep_for(chrono::seconds(1));
    }

    cout << "\n✅ Stopwatch stopped after "
         << hrInput << " hr " << minInput << " min " << secInput << " sec.\n";
}

// 🧭 MAIN MENU
int main() {
    int choice;
    do {
        clearScreen();
        cout << "===================================\n";
        cout << "     ⏰ DIGITAL CLOCK PROJECT\n";
        cout << "===================================\n";
        cout << "1. Show Digital Clock (IST)\n";
        cout << "2. Use Stopwatch\n";
        cout << "3. Exit\n";
        cout << "-----------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                digitalClock();
                break;
            case 2:
                stopwatch();
                break;
            case 3:
                cout << "\nThank you for using the clock program!\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
                this_thread::sleep_for(chrono::seconds(2));
        }

        if (choice != 3) {
            cout << "\nPress Enter to go back to menu...";
            cin.ignore();
            cin.get();
        }
    } while (choice != 3);

    return 0;
}
