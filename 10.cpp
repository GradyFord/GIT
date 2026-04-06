#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include "Example.h"
using namespace std;

// -----------------------------
// STRUCT TO STORE TEAM DATA
// -----------------------------
struct Team
{
    string teamName;
    string sport;
    int skill;
    int morale;
    int money;
    int wins;
    int losses;
    int equipmentLevel;
    int points;
};

// -----------------------------
// FUNCTION PROTOTYPES
// -----------------------------
void clearInput();
int getValidatedChoice(int min, int max);
int clampStat(int value, int minVal, int maxVal);

void printTitle();
void printIntro();
int chooseDifficulty();
int choosePlayerCount();

void setupTeam(Team teams[], int index, int difficulty);
void showStats(const Team& team, int currentGame, int totalGames, int teamNumber);
void applyDecision(Team& team, int choice, int difficulty);
void randomEvent(Team& team, int difficulty);
bool simulateMatch(Team& team, int difficulty);
void updatePoints(Team& team);
void sortStandings(Team teams[], int teamCount);
bool isTeamBetter(const Team& a, const Team& b);
void displayStandings(Team teams[], int teamCount, int currentRound);
void endSeason(Team teams[], int teamCount, int totalGames);
bool playAgain();

// -----------------------------
// MAIN FUNCTION
// -----------------------------
int main()
{
    srand(static_cast<unsigned int>(time(0)));

    bool again = true;
    PrintFromExample();
    while (again)
    {
        const int MAX_TEAMS = 4;
        Team teams[MAX_TEAMS];
        int totalGames = 10;

        printTitle();
        printIntro();

        int difficulty = chooseDifficulty();
        int teamCount = choosePlayerCount();

        for (int i = 0; i < teamCount; i++)
        {
            cout << "\n========================================\n";
            cout << "SETUP FOR TEAM " << i + 1 << "\n";
            cout << "========================================\n";
            setupTeam(teams, i, difficulty);
        }

        cout << "\nThe season is starting now.\n";

        for (int currentGame = 1; currentGame <= totalGames; currentGame++)
        {
            cout << "\n========================================\n";
            cout << "ROUND " << currentGame << " OF " << totalGames << "\n";
            cout << "========================================\n";

            for (int i = 0; i < teamCount; i++)
{
    Team* currentTeam = &teams[i];  // ← POINTER ADDED HERE

    cout << "\n----------------------------------------\n";
    cout << "TEAM " << i + 1 << " TURN\n";
    cout << "----------------------------------------\n";

                        showStats(*currentTeam, currentGame, totalGames, i + 1);

                cout << "\nChoose your management decision:\n";
                cout << "1. Train the team\n";
                cout << "2. Rest players\n";
                cout << "3. Upgrade equipment ($120)\n";
                cout << "4. Sign a new player ($180)\n";
                cout << "5. Do nothing this round\n";
                cout << "Enter choice: ";

                int choice = getValidatedChoice(1, 5);

                applyDecision(teams[i], choice, difficulty);
                randomEvent(teams[i], difficulty);

                bool won = simulateMatch(teams[i], difficulty);

                if (won)
                {
                    teams[i].wins++;

                    int reward;
                    if (difficulty == 3)
                    {
                        reward = 75 + rand() % 26; // 75 to 100
                    }
                    else
                    {
                        reward = 90 + rand() % 41; // 90 to 130
                    }

                    teams[i].money += reward;
                    cout << "You won the match.\n";
                    cout << "You earned $" << reward << " from ticket sales and bonuses.\n";
                }
                else
                {
                    teams[i].losses++;

                    int consolation;
                    if (difficulty == 3)
                    {
                        consolation = 20 + rand() % 21; // 20 to 40
                    }
                    else
                    {
                        consolation = 30 + rand() % 31; // 30 to 60
                    }

                    teams[i].money += consolation;
                    cout << "You lost the match.\n";
                    cout << "You still earned $" << consolation << " from attendance.\n";
                }

                if (won)
                {
                    teams[i].morale += 6;
                }
                else
                {
                    if (difficulty == 3)
                    {
                        teams[i].morale -= 7;
                    }
                    else
                    {
                        teams[i].morale -= 6;
                    }
                }

                teams[i].skill = clampStat(teams[i].skill, 0, 100);
                teams[i].morale = clampStat(teams[i].morale, 0, 100);
                teams[i].money = clampStat(teams[i].money, 0, 100000);

                updatePoints(teams[i]);

                cout << "\nPress Enter to continue to the next team...";
                cin.get();
            }

            displayStandings(teams, teamCount, currentGame);

            cout << "\nPress Enter to continue to the next round...";
            cin.get();
        }

        endSeason(teams, teamCount, totalGames);
        again = playAgain();
    }

    cout << "\nThanks for playing the Sports Management Game.\n";
    return 0;
}

// -----------------------------
// INPUT HELPERS
// -----------------------------
void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getValidatedChoice(int min, int max)
{
    int choice;

    while (true)
    {
        if (cin >> choice && choice >= min && choice <= max)
        {
            clearInput();
            return choice;
        }

        cout << "Invalid choice. Enter a number from " << min << " to " << max << ": ";
        clearInput();
    }
}

int clampStat(int value, int minVal, int maxVal)
{
    if (value < minVal) return minVal;
    if (value > maxVal) return maxVal;
    return value;
}

// -----------------------------
// DISPLAY FUNCTIONS
// -----------------------------
void printTitle()
{
    cout << "========================================\n";
    cout << "       SPORTS MANAGEMENT GAME\n";
    cout << "========================================\n";
}

void printIntro()
{
    cout << "Manage your teams through a full season.\n";
    cout << "Balance skill, morale, and finances to finish first in the standings.\n";
}

int chooseDifficulty()
{
    cout << "\nChoose difficulty:\n";
    cout << "1. Easy\n";
    cout << "2. Normal\n";
    cout << "3. Hard\n";
    cout << "Enter choice: ";

    return getValidatedChoice(1, 3);
}

int choosePlayerCount()
{
    cout << "\nHow many teams do you want to control?\n";
    cout << "1. One team\n";
    cout << "2. Two teams\n";
    cout << "3. Three teams\n";
    cout << "4. Four teams\n";
    cout << "Enter choice: ";

    return getValidatedChoice(1, 4);
}

// -----------------------------
// TEAM SETUP
// -----------------------------
void setupTeam(Team teams[], int index, int difficulty)
{
    cout << "Enter your team name: ";
    getline(cin, teams[index].teamName);

    cout << "\nChoose your sport:\n";
    cout << "1. Hockey\n";
    cout << "2. Basketball\n";
    cout << "3. Soccer\n";
    cout << "Enter choice: ";

    int sportChoice = getValidatedChoice(1, 3);

    if (sportChoice == 1)
        teams[index].sport = "Hockey";
    else if (sportChoice == 2)
        teams[index].sport = "Basketball";
    else
        teams[index].sport = "Soccer";

    if (difficulty == 1) // Easy
    {
        teams[index].skill = 65;
        teams[index].morale = 70;
        teams[index].money = 500;
    }
    else if (difficulty == 2) // Normal
    {
        teams[index].skill = 55;
        teams[index].morale = 60;
        teams[index].money = 400;
    }
    else // Hard, but now more fair
    {
        teams[index].skill = 45;
        teams[index].morale = 50;
        teams[index].money = 275;
    }

    teams[index].wins = 0;
    teams[index].losses = 0;
    teams[index].equipmentLevel = 1;
    teams[index].points = 0;
}

// -----------------------------
// SHOW STATS
// -----------------------------
void showStats(const Team& team, int currentGame, int totalGames, int teamNumber)
{
    cout << "\nTeam #" << teamNumber << ": " << team.teamName << "\n";
    cout << "Sport: " << team.sport << "\n";
    cout << "Season Progress: Round " << currentGame << " / " << totalGames << "\n";
    cout << "----------------------------------------\n";
    cout << "Skill: " << team.skill << "\n";
    cout << "Morale: " << team.morale << "\n";
    cout << "Money: $" << team.money << "\n";
    cout << "Equipment Level: " << team.equipmentLevel << "\n";
    cout << "Wins: " << team.wins << "\n";
    cout << "Losses: " << team.losses << "\n";
    cout << "Points: " << team.points << "\n";
}

// -----------------------------
// PLAYER DECISIONS
// -----------------------------
void applyDecision(Team& team, int choice, int difficulty)
{
    cout << "\nManagement decision result:\n";

    switch (choice)
    {
        case 1: // Train
            if (difficulty == 3)
            {
                team.skill += 7;
                team.morale -= 6;
            }
            else
            {
                team.skill += 8;
                team.morale -= 5;
            }

            cout << "The team trained hard.\n";
            cout << "Skill increased, but players are more tired.\n";
            break;

        case 2: // Rest
            if (difficulty == 3)
            {
                team.morale += 9;
            }
            else
            {
                team.morale += 10;
            }

            cout << "The players got some rest.\n";
            cout << "Morale increased.\n";
            break;

        case 3: // Upgrade equipment
            if (team.money >= 120)
            {
                team.money -= 120;

                if (difficulty == 3)
                {
                    team.skill += 4;
                    team.morale += 2;
                }
                else
                {
                    team.skill += 5;
                    team.morale += 3;
                }

                team.equipmentLevel++;
                cout << "You upgraded the team's equipment.\n";
                cout << "Performance should improve.\n";
            }
            else
            {
                cout << "Not enough money for an equipment upgrade.\n";
            }
            break;

        case 4: // Sign player
            if (team.money >= 180)
            {
                team.money -= 180;

                if (difficulty == 3)
                {
                    team.skill += 8;
                    team.morale += 2;
                }
                else
                {
                    team.skill += 9;
                    team.morale += 2;
                }

                cout << "You signed a new player.\n";
                cout << "The roster looks stronger.\n";
            }
            else
            {
                cout << "Not enough money to sign a new player.\n";
            }
            break;

        case 5: // Do nothing
            if (difficulty == 3)
            {
                team.morale -= 1;
                cout << "You made no major changes this round.\n";
                cout << "The team feels a little less motivated.\n";
            }
            else
            {
                cout << "You made no major changes this round.\n";
            }
            break;
    }

    team.skill = clampStat(team.skill, 0, 100);
    team.morale = clampStat(team.morale, 0, 100);
    team.money = clampStat(team.money, 0, 100000);
}

// -----------------------------
// RANDOM EVENTS
// -----------------------------
void randomEvent(Team& team, int difficulty)
{
    int eventRoll = rand() % 100;

    if (difficulty == 3)
    {
        if (eventRoll < 38)
        {
            int eventType = rand() % 6;

            cout << "\nRandom Event:\n";

            switch (eventType)
            {
                case 0:
                    cout << "A sponsor donated funds to the club.\n";
                    team.money += 90;
                    break;
                case 1:
                    cout << "A player picked up a minor injury.\n";
                    team.skill -= 8;
                    team.morale -= 5;
                    break;
                case 2:
                    cout << "The fans are energized after a big media interview.\n";
                    team.morale += 6;
                    break;
                case 3:
                    cout << "Team chemistry improved during practice.\n";
                    team.skill += 3;
                    team.morale += 3;
                    break;
                case 4:
                    cout << "A veteran player is frustrated about management decisions.\n";
                    team.morale -= 7;
                    break;
                case 5:
                    cout << "Unexpected repair costs hit the team budget.\n";
                    team.money -= 50;
                    break;
            }
        }
    }
    else
    {
        if (eventRoll < 35)
        {
            int eventType = rand() % 5;

            cout << "\nRandom Event:\n";

            switch (eventType)
            {
                case 0:
                    cout << "A sponsor donated funds to the club.\n";
                    team.money += 100;
                    break;
                case 1:
                    cout << "A minor injury happened in practice.\n";
                    team.skill -= 6;
                    team.morale -= 4;
                    break;
                case 2:
                    cout << "The fans are energized after a big media interview.\n";
                    team.morale += 8;
                    break;
                case 3:
                    cout << "Team chemistry improved during practice.\n";
                    team.skill += 4;
                    team.morale += 4;
                    break;
                case 4:
                    cout << "A veteran player is frustrated about management decisions.\n";
                    team.morale -= 7;
                    break;
            }
        }
    }

    team.skill = clampStat(team.skill, 0, 100);
    team.morale = clampStat(team.morale, 0, 100);
    team.money = clampStat(team.money, 0, 100000);
}

// -----------------------------
// MATCH SIMULATION
// -----------------------------
bool simulateMatch(Team& team, int difficulty)
{
    cout << "\nMatch Simulation:\n";

    int teamPower = team.skill + (team.morale / 2) + (team.equipmentLevel * 3) + (rand() % 16);

    int opponentBase;
    int opponentRandom;

    if (difficulty == 1)
    {
        opponentBase = 55;
        opponentRandom = 20;
    }
    else if (difficulty == 2)
    {
        opponentBase = 68;
        opponentRandom = 28;
    }
    else
    {
        opponentBase = 80;   // easier than before
        opponentRandom = 25; // also less punishing
    }

    int opponentPower = opponentBase + (rand() % opponentRandom);

    cout << "Your team power: " << teamPower << "\n";
    cout << "Opponent power: " << opponentPower << "\n";

    return teamPower >= opponentPower;
}

// -----------------------------
// STANDINGS / POINTS
// -----------------------------
void updatePoints(Team& team)
{
    team.points = team.wins * 3;
}

bool isTeamBetter(const Team& a, const Team& b)
{
    if (a.points != b.points) return a.points > b.points;
    if (a.wins != b.wins) return a.wins > b.wins;
    if (a.skill != b.skill) return a.skill > b.skill;
    if (a.morale != b.morale) return a.morale > b.morale;
    if (a.money != b.money) return a.money > b.money;
    return a.teamName < b.teamName;
}

void sortStandings(Team teams[], int teamCount)
{
    for (int i = 0; i < teamCount - 1; i++)
    {
        for (int j = 0; j < teamCount - i - 1; j++)
        {
            if (!isTeamBetter(teams[j], teams[j + 1]))
            {
                Team temp = teams[j];
                teams[j] = teams[j + 1];
                teams[j + 1] = temp;
            }
        }
    }
}

void displayStandings(Team teams[], int teamCount, int currentRound)
{
    sortStandings(teams, teamCount);

    cout << "\n========================================\n";
    cout << "STANDINGS AFTER ROUND " << currentRound << "\n";
    cout << "========================================\n";

    cout << "Rank  Team Name            Pts  W   L   Skill  Morale  Money\n";
    cout << "------------------------------------------------------------\n";

    for (int i = 0; i < teamCount; i++)
    {
        cout << i + 1 << "     ";

        cout << teams[i].teamName;
        int spaces = 20 - static_cast<int>(teams[i].teamName.length());
        if (spaces < 1) spaces = 1;

        for (int s = 0; s < spaces; s++)
        {
            cout << " ";
        }

        cout << teams[i].points << "    ";
        cout << teams[i].wins << "   ";
        cout << teams[i].losses << "   ";
        cout << teams[i].skill << "     ";
        cout << teams[i].morale << "      ";
        cout << "$" << teams[i].money << "\n";
    }

    cout << "\nTie-breakers used in this order: points, wins, skill, morale, money.\n";
}

// -----------------------------
// END OF SEASON
// -----------------------------
void endSeason(Team teams[], int teamCount, int totalGames)
{
    sortStandings(teams, teamCount);

    cout << "\n========================================\n";
    cout << "             SEASON COMPLETE\n";
    cout << "========================================\n";

    displayStandings(teams, teamCount, totalGames);

    cout << "\nChampion: " << teams[0].teamName << "\n";
    cout << "This team finished first overall in the standings.\n";

    for (int i = 0; i < teamCount; i++)
    {
        cout << "\n----------------------------------------\n";
        cout << "Final Summary for " << teams[i].teamName << "\n";
        cout << "----------------------------------------\n";
        cout << "Sport: " << teams[i].sport << "\n";
        cout << "Record: " << teams[i].wins << " - " << teams[i].losses << "\n";
        cout << "Points: " << teams[i].points << "\n";
        cout << "Skill: " << teams[i].skill << "\n";
        cout << "Morale: " << teams[i].morale << "\n";
        cout << "Money: $" << teams[i].money << "\n";
        cout << "Equipment Level: " << teams[i].equipmentLevel << "\n";
    }
}

// -----------------------------
// REPLAY OPTION
// -----------------------------
bool playAgain()
{
    cout << "\nWould you like to play again?\n";
    cout << "1. Yes\n";
    cout << "2. No\n";
    cout << "Enter choice: ";

    int choice = getValidatedChoice(1, 2);
    return choice == 1;
}