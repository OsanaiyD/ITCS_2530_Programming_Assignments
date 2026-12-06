#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

// Enum Skill rating for the player (Beginner = 0, Amateur = 1, Pro = 2)
enum SkillLevel { BEGINNER, AMATEUR, PRO };

// Number of weeks of practice we track
const int WEEKS = 5;

//Console color
void changeColor()
{
    system("color 0A");
}

//Display
void displayBanner()
{
    cout << "===============================================\n";
    cout << "          WELCOME TO THE TENNIS REPORT\n";
    cout << "===============================================\n\n";
}

string getPlayerName()
{
    string playerName;

    cout << "Please type your full name: ";
    getline(cin, playerName);

    while (playerName.empty())
    {
        cout << "Invalid input. Please enter your full name: ";
        getline(cin, playerName);
    }

    return playerName;
}

// Get a line of text that can't be left empty
string getValidText(string prompt)
{
    string text;

    cout << prompt;
    getline(cin, text);

    while (text.empty())
    {
        cout << "Invalid input. Please type something: ";
        getline(cin, text);
    }

    return text;
}



int getValidMatches(string prompt)
{
    int matches;

    cout << prompt;
    cin >> matches;

    while (cin.fail() || matches < 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input. Please enter a whole number 0 or greater: ";
        cin >> matches;
    }

    cin.ignore(1000, '\n');

    return matches;
}


double getValidPracticeHours(string prompt)
{
    double practiceHours;

    cout << prompt;
    cin >> practiceHours;

    while (cin.fail() || practiceHours < 0 || practiceHours > 168)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input. Please enter a number from 0 to 168: ";
        cin >> practiceHours;
    }

    cin.ignore(1000, '\n');

    return practiceHours;
}

// turn the enum into text with a switch
string getSkillName(SkillLevel level)
{
    switch (level)
    {
    case BEGINNER:
        return "Beginner";
    case AMATEUR:
        return "Amateur";
    case PRO:
        return "Pro";
    }
    return "Unknown";
}

// Display and validate the tennis menu
int displayMenu()
{
    int dashboard;

    cout << "\n===============================================\n";
    cout << "              TENNIS OPTIONS MENU\n";
    cout << "===============================================\n";
    cout << "1. View Weekly Practice Information\n";
    cout << "2. View Match Information\n";
    cout << "3. Exit Program\n";
    cout << "Enter your choice: ";

    cin >> dashboard;

    while (cin.fail() || dashboard < 1 || dashboard > 3)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid menu choice. Enter 1, 2, or 3: ";
        cin >> dashboard;
    }

    cin.ignore(1000, '\n');

    return dashboard;
}


// CLASS: keeps all the tennis data private and has the functions that work on it
class TennisTracker
{
private:
    // STRUCT: groups together everything about one week of tennis practice.
    struct PracticeWeek
    {
        int weekNumber;   // which week this is (1 - 5)
        double hours;     // hours practiced that week
        string focus;     // skill worked on that week (ex: serve, backhand)
    };

    //tennis information (these used to live in main)
    string playerName;
    double yearlyPracticeHours;
    double averageMatchesPerWeek;
    int tennismatches;
    double practiceHoursPerWeek;
    int matchesPerMonth;
    PracticeWeek practiceWeeks[WEEKS];   // array of structs
    double averageLoggedHours;
    SkillLevel level;

    //STRUCT: process the array of structs to find avg weekly hours
    double calculateAverageHours() const
    {
        double total = 0;

        for (int i = 0; i < WEEKS; i++)
        {
            total += practiceWeeks[i].hours;
        }
        return total / WEEKS;
    }

    //STRUCT: print one week as a row of the practice table
    void displayWeek(const PracticeWeek& week) const
    {
        cout << left << setw(8) << week.weekNumber
            << setw(10) << week.hours
            << week.focus << '\n';
    }

    // Pick a skill level (compound conditions)
    SkillLevel determineSkillLevel() const
    {
        if (averageLoggedHours >= 10 && matchesPerMonth >= 8)
        {
            return PRO;
        }
        else if (averageLoggedHours >= 5 && matchesPerMonth >= 3)
        {
            return AMATEUR;
        }
        else
        {
            return BEGINNER;
        }
    }

public:
    // Constructor: start everything at a safe value
    TennisTracker()
    {
        playerName = "";
        yearlyPracticeHours = 0;
        averageMatchesPerWeek = 0;
        tennismatches = 0;
        practiceHoursPerWeek = 0;
        matchesPerMonth = 0;
        averageLoggedHours = 0;
        level = BEGINNER;

        for (int i = 0; i < WEEKS; i++)
        {
            practiceWeeks[i].weekNumber = i + 1;
            practiceWeeks[i].hours = 0;
            practiceWeeks[i].focus = "";
        }
    }

    void collectInput()
    {
        playerName = getPlayerName();

        tennismatches = getValidMatches(
            "How many tennis matches do you watch per month? ");

        practiceHoursPerWeek = getValidPracticeHours(
            "How many hours do you practice tennis every week? ");

        matchesPerMonth = getValidMatches(
            "How many matches do you play every month? ");
    }

    // STRUCT + ARRAY: fill array with practice hours for each of the last 5 weeks
    void fillPracticeWeeks()
    {
        cout << "\nEnter your practice info for each of the last " << WEEKS << " weeks: \n";

        for (int i = 0; i < WEEKS; i++)
        {
            cout << "\n Week " << i + 1 << '\n';
            practiceWeeks[i].weekNumber = i + 1;
            practiceWeeks[i].hours = getValidPracticeHours(" Hours practiced: ");
            practiceWeeks[i].focus = getValidText(" What did you focus on (ex: serve, backhand)");
        }
    }

    void calculateStats()
    {
        yearlyPracticeHours = practiceHoursPerWeek * 52;

        averageMatchesPerWeek = matchesPerMonth / 4.0;

        averageLoggedHours = calculateAverageHours();
        level = determineSkillLevel();
    }

    //Display the tennis summary report
    void displayReport() const
    {
        cout << fixed << setprecision(2);

        cout << "\n===============================================\n";
        cout << "                 TENNIS SUMMARY\n";
        cout << "===============================================\n";

        cout << left << setw(30) << "Player Name"
            << ": " << playerName << '\n';

        cout << left << setw(30) << "Matches Watched Per Month"
            << ": " << tennismatches << '\n';

        cout << left << setw(30) << "Practice Hours Per Week"
            << ": " << practiceHoursPerWeek << '\n';

        cout << left << setw(30) << "Matches Played Per Month"
            << ": " << matchesPerMonth << '\n';

        cout << left << setw(30) << "Average Matches Per Week"
            << ": " << averageMatchesPerWeek << '\n';

        cout << left << setw(30) << "Yearly Practice Hours"
            << ": " << yearlyPracticeHours << '\n';

        cout << left << setw(30) << "Avg Logged Hours (5 Weeks)"
            << ": " << averageLoggedHours << '\n';

        cout << left << setw(30) << "Skill Level"
            << ": " << getSkillName(level) << '\n';

        cout << "===============================================\n";

        // array of structs contents, one row per week
        cout << "\nPRACTICE LOG\n";
        cout << left << setw(8) << "Week" << setw(10) << "Hours" << "Focus\n";
        cout << "-----------------------------------------------\n";

        for (int i = 0; i < WEEKS; i++)
        {
            displayWeek(practiceWeeks[i]);
        }


        // First if/else
        cout << "\nTENNIS PRACTICE EVALUATION\n";

        if (practiceHoursPerWeek >= 6 && matchesPerMonth >= 5)
        {
            cout << "You are a regular tennis player!\n";
        }
        else
        {
            cout << "You can still improve your tennis skills by practicing more.\n";
        }

        // Second if/else
        cout << "\nTENNIS INTEREST EVALUATION\n";

        if (tennismatches >= 3 && matchesPerMonth >= 2)
        {
            cout << "You have a good interest in tennis!\n";
        }
        else
        {
            cout << "Try watching or playing more tennis matches!\n";
        }
    }

    // Repeat menu until the user exits (this was the do-while in main)
    void showMenu() const
    {
        int dashboard;
        double totalPracticeHours = 0;

        do
        {
            dashboard = displayMenu();

            // Select menu option
            switch (dashboard)
            {
            case 1:
                cout << "\nWEEKLY PRACTICE INFORMATION\n";

                cout << "Practice hours per week: "
                    << practiceHoursPerWeek << '\n';

                cout << "Practice hours per year: "
                    << yearlyPracticeHours << '\n';

                // For loop: display five weeks of practice
                cout << "\nFIVE-WEEK PRACTICE SUMMARY\n";

                totalPracticeHours = 0;

                for (int week = 1; week <= WEEKS; week++)
                {
                    totalPracticeHours += practiceWeeks[week - 1].hours;

                    cout << "Week " << week
                        << " | Practice Hours: " << practiceWeeks[week - 1].hours
                        << " | Total Hours: " << totalPracticeHours
                        << " | Focus: " << practiceWeeks[week - 1].focus << '\n';
                }

                break;

            case 2:
                cout << "\nMATCH INFORMATION\n";

                cout << "Matches watched per month: "
                    << tennismatches << '\n';

                cout << "Matches played per month: "
                    << matchesPerMonth << '\n';

                cout << "Average matches per week: "
                    << averageMatchesPerWeek << '\n';

                break;

            case 3:
                cout << "\nExiting the menu...\n";
                break;
            }

        } while (dashboard != 3);
    }

    // Save report file
    void saveReport() const
    {
        ofstream reportFile("report.txt");

        if (reportFile.is_open())
        {
            reportFile << fixed << setprecision(2);

            reportFile << "\n===============================================\n";
            reportFile << "                 TENNIS SUMMARY\n";
            reportFile << "===============================================\n";

            reportFile << left << setw(30) << "Player Name"
                << ": " << playerName << '\n';

            reportFile << left << setw(30) << "Matches Watched Per Month"
                << ": " << tennismatches << '\n';

            reportFile << left << setw(30) << "Practice Hours Per Week"
                << ": " << practiceHoursPerWeek << '\n';

            reportFile << left << setw(30) << "Matches Played Per Month"
                << ": " << matchesPerMonth << '\n';

            reportFile << left << setw(30) << "Average Matches Per Week"
                << ": " << averageMatchesPerWeek << '\n';

            reportFile << left << setw(30) << "Yearly Practice Hours"
                << ": " << yearlyPracticeHours << '\n';

            reportFile << left << setw(30) << "Avg Logged Hours (5 Weeks)"
                << ": " << averageLoggedHours << '\n';

            reportFile << left << setw(30) << "Skill Level"
                << ": " << getSkillName(level) << '\n';

            reportFile << "===============================================\n";

            // array of structs contents, one row per week
            reportFile << "\nPRACTICE LOG\n";
            reportFile << left << setw(8) << "Week" << setw(10) << "Hours" << "Focus\n";
            reportFile << "-----------------------------------------------\n";

            for (int i = 0; i < WEEKS; i++)
            {
                reportFile << left << setw(8) << practiceWeeks[i].weekNumber
                    << setw(10) << practiceWeeks[i].hours
                    << practiceWeeks[i].focus << '\n';
            }

            // First if/else report
            reportFile << "\nTENNIS PRACTICE EVALUATION\n";

            if (practiceHoursPerWeek >= 6 && matchesPerMonth >= 5)
            {
                reportFile << "You are a regular tennis player!\n";
            }
            else
            {
                reportFile << "You can still improve your tennis skills by practicing more.\n";
            }

            // Second if/else report
            reportFile << "\nTENNIS INTEREST EVALUATION\n";

            if (tennismatches >= 3 && matchesPerMonth >= 2)
            {
                reportFile << "You have a good interest in tennis!\n";
            }
            else
            {
                reportFile << "Try watching or playing more tennis matches!\n";
            }

            reportFile.close();
        }
        else
        {
            cout << "Unable to save the report file.\n";
        }
    }
};


int main()
{
    // local object of the class (it holds all the tennis data)
    TennisTracker tracker;

    // Call the console color function
    changeColor();

    // Call the welcome banner function
    displayBanner();

    // Collect tennis information
    tracker.collectInput();

    // fill the array of structs
    tracker.fillPracticeWeeks();

    // Calculate tennis statistics
    tracker.calculateStats();

    // Display tennis report
    tracker.displayReport();

    // Repeat menu until the user exits
    tracker.showMenu();

    // Save report to file
    tracker.saveReport();

    cout << "\nYour report has been saved to report.txt.\n";
    cout << "Thank you for using the Tennis Report!\n";

    return 0;
}