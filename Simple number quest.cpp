// ============================================================
//  NUMBER QUEST - a 4-digit number guessing game
//  Beginner-friendly version
//
//  What the program does:
//    1. Shows a menu
//    2. Single Player: the computer picks a secret number
//    3. Two Player: Player 1 picks the secret number
//    4. The guesser has 10 tries. Fewer tries = higher score
//    5. The top 5 scores are kept on a leaderboard
// ============================================================

#include <iostream>
#include <cstdlib>    // for rand() (random numbers)
#include <ctime>      // for time() (to make the random numbers different each run)
#include <string>     // for string (text)

using namespace std;


// ------------------------------------------------------------
// FUNCTION DECLARATIONS
// These tell the computer which functions exist.
// The full code for each one is further down.
// ------------------------------------------------------------
//These function declarations located outside of the main function is known as global functions OR function prototype
void showMenu();
int  playGame(int secretNumber, string playerName);
int  addScore(string names[], int scores[], int count, string playerName, int score);
void showLeaderboard(string names[], int scores[], int count);
int  singlePlayer(string names[], int scores[], int count);
int  twoPlayer(string names[], int scores[], int count);


// ------------------------------------------------------------
// MAIN - where the program starts
// ------------------------------------------------------------
int main()
{
    // Leaderboard storage: up to 5 names and 5 scores.
    // names[0] and scores[0] belong to the same player, and so on.
    string names[5];  //Holds up to 5 playerNames
    int scores[5];    //Holds up to 5 playerScores

    int count = 0;     // To keep track of how many players scores are on the leaderboard right now
    int choice;        // the menu option the user types

    srand(time(0));    // start the random number generator

    // Keep showing the menu until the user picks 4 (Exit)
    // do-while loop
    do
    {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            count = singlePlayer(names, scores, count);
        }
        else if (choice == 2)
        {
            count = twoPlayer(names, scores, count);
        }
        else if (choice == 3)
        {
            showLeaderboard(names, scores, count);
        }
        else if (choice == 4)
        {
            cout << "Thank you for playing Number Quest!" << endl;
        }
        else
        {
            cout << "Invalid choice! Please try again." << endl;
        }

    } while (choice != 4);

    return 0;
}


// ------------------------------------------------------------
// showMenu - prints the main menu
// ------------------------------------------------------------
void showMenu()
{
    cout << endl;
    cout << "====================" << endl;
    cout << "    NUMBER QUEST    " << endl;
    cout << "  4-DIGIT CHALLENGE " << endl;
    cout << "====================" << endl;
    cout << "1. Single Player" << endl;
    cout << "2. Two Player" << endl;
    cout << "3. Leaderboard" << endl;
    cout << "4. Exit" << endl;
}


// ------------------------------------------------------------
// playGame - the guessing game itself
//   secretNumber = the number to guess
//   playerName   = who is guessing
//   RETURNS the score (0 if the player did not win)
// ------------------------------------------------------------
int playGame(int secretNumber, string playerName)
{
    int guess;
    int attempts = 0;      // how many valid guesses so far

    cout << "Hello, " << playerName << "!" << endl;
    cout << "You have 10 attempts to guess the number." << endl;

    // Repeat while the player still has attempts left
    while (attempts < 10)
    {
        cout << "Enter your 4-digit guess: ";
        cin >> guess;

        // A 4-digit number is between 1000 and 9999
        if (guess < 1000 || guess > 9999)
        {
            cout << "Invalid! Enter a 4-digit number." << endl;
            continue;      // go back to the top, this does NOT use up an attempt
        }

        attempts = attempts + 1;   // a valid guess was made

        if (guess > secretNumber)
        {
            cout << "Too HIGH! Try again." << endl;
        }
        else if (guess < secretNumber)
        {
            cout << "Too LOW! Try again." << endl;
        }
        else
        {
            // The guess is correct
            int score = 110 - (attempts * 10);   // 1 try = 100 points, 10 tries = 10 points

            cout << "CONGRATULATIONS! YOU WIN!" << endl;
            cout << "Attempts used: " << attempts << endl;
            cout << "Your score: " << score << endl;

            return score;   // leave the function and give back the score
        }
    }

    // If the code reaches here, all 10 attempts were used and no win
    cout << "GAME OVER" << endl;
    cout << "The secret number was: " << secretNumber << endl;

    return 0;   // no points for losing
}


// ------------------------------------------------------------
// addScore - puts a new score on the leaderboard
//   Keeps only the top 5, sorted from highest to lowest.
//   RETURNS the new number of players on the leaderboard.
// ------------------------------------------------------------
int addScore(string names[], int scores[], int count, string playerName, int score)
{
    if (count < 5)
    {
        // There is still space: add at the end
        names[count] = playerName;
        scores[count] = score;
        count = count + 1;
    }
    else if (score > scores[count - 1])
    {
        // Board is full: replace the last place only if the new score is better
        names[count - 1] = playerName;
        scores[count - 1] = score;
    }

    // Sort highest to lowest (bubble sort):
    // compare neighbours and swap them if they are in the wrong order
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - 1 - i; j++)
        {
            if (scores[j] < scores[j + 1])
            {
                // swap the scores
                int tempScore = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = tempScore;

                // swap the names too, so they stay matched to their scores
                string tempName = names[j];
                names[j] = names[j + 1];
                names[j + 1] = tempName;
            }
        }
    }

    return count;
}


// ------------------------------------------------------------
// showLeaderboard - prints the top scores
// ------------------------------------------------------------
void showLeaderboard(string names[], int scores[], int count)
{
    cout << endl;
    cout << "================================" << endl;
    cout << "          LEADERBOARD" << endl;
    cout << "================================" << endl;

    if (count == 0)
    {
        cout << "No scores recorded yet!" << endl;
    }
    else
    {
        for (int i = 0; i < count; i++)
        {
            cout << i + 1 << ". " << names[i] << " - " << scores[i] << " points" << endl;
        }
    }
}


// ------------------------------------------------------------
// singlePlayer - computer picks the number, one person guesses
// ------------------------------------------------------------
int singlePlayer(string names[], int scores[], int count)
{
    string playerName;

    cout << endl << "Enter your name (one word): ";
    cin >> playerName;

    // rand() % 9000 gives 0 to 8999, adding 1000 makes it 1000 to 9999
    int secretNumber = rand() % 9000 + 1000;

    int score = playGame(secretNumber, playerName);

    count = addScore(names, scores, count, playerName, score);
    return count;
}


// ------------------------------------------------------------
// twoPlayer - Player 1 picks the number, Player 2 guesses
// ------------------------------------------------------------
int twoPlayer(string names[], int scores[], int count)
{
    int secretNumber;
    string playerName;

    cout << endl << "PLAYER 1: Enter a secret 4-digit number: ";
    cin >> secretNumber;

    // Keep asking until Player 1 types a valid 4-digit number
    while (secretNumber < 1000 || secretNumber > 9999)
    {
        cout << "Invalid! Enter a 4-digit number: ";
        cin >> secretNumber;
    }

    // Print empty lines so Player 2 cannot see the secret number
    for (int i = 0; i < 50; i++)
    {
        cout << endl;
    }

    cout << "Please pass the keyboard to Player 2." << endl;
    cout << "PLAYER 2: Enter your name (one word): ";
    cin >> playerName;

    int score = playGame(secretNumber, playerName);

    count = addScore(names, scores, count, playerName, score);
    return count;
}

