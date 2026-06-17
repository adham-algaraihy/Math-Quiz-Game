#include <iostream>
#include <cmath>
#include <string>
#include <cstdlib>
#include <random>
#include <ctime>   
#include <windows.h>

using namespace std;

enum enlevel { easy = 1, medium = 2, hard = 3, mixed = 4 };
enum enoperation { addition = 1, subtraction = 2, multiplication = 3, division = 4, mixOp = 5 };
enum enagain { yes = 1, no = 2 };

void readquestions(int& numQuestions)
{
    cout << "How many questions would you like to answer? ";
    cin >> numQuestions;
}

void readlevel(enlevel& level)
{
    int levelInput;
    cout << "Select a difficulty level ( {1} for easy, {2} for medium, {3} for hard, {4} for mixed): ";
    cin >> levelInput;
    level = static_cast<enlevel>(levelInput);
}

void readoperation(enoperation& operation)
{
    int operationInput;
    cout << "Select an operation ( {1} for addition, {2} for subtraction, {3} for multiplication, {4} for division, {5} for mixOp): ";
    cin >> operationInput;
    operation = static_cast<enoperation>(operationInput);
}

void cheakOP_le(enoperation operation, enlevel level, int numQuestions)
{
    int score = 0;

    for (int i = 1; i <= numQuestions; i++)
    {
        int minRange = 1, maxRange = 10;
        enlevel currentLevel = level;

        if (level == mixed)
        {
            currentLevel = static_cast<enlevel>((rand() % 3) + 1);
        }

        switch (currentLevel)
        {
        case easy:
            minRange = 1;
            maxRange = 10;
            break;
        case medium:
            minRange = 10;
            maxRange = 50;
            break;
        case hard:
            minRange = 50;
            maxRange = 100;
            break;
        }

        int num1 = (rand() % (maxRange - minRange + 1)) + minRange;
        int num2 = (rand() % (maxRange - minRange + 1)) + minRange;

        enoperation currentOperation = operation;
        if (operation == mixOp)
        {
            currentOperation = static_cast<enoperation>((rand() % 4) + 1);
        }

        int correctResult = 0;
        char opSign = '+';

        switch (currentOperation)
        {
        case addition:
            correctResult = num1 + num2;
            opSign = '+';
            break;

        case subtraction:
            if (num1 < num2) swap(num1, num2);
            correctResult = num1 - num2;
            opSign = '-';
            break;

        case multiplication:
            correctResult = num1 * num2;
            opSign = '*';
            break;

        case division:
            num1 = num1 * num2;
            correctResult = num1 / num2;
            opSign = '/';
            break;
        }

        int userAnswer = 0;
        cout << "\nQuestion [" << i << " --> " << numQuestions << "]:\n";
        cout << num1 << " " << opSign << " " << num2 << " = ";
        cin >> userAnswer;

        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

        if (userAnswer == correctResult)
        {
            SetConsoleTextAttribute(hConsole, 10);
            cout << "Excellent! Correct Answer. \n";
            SetConsoleTextAttribute(hConsole, 7);
            score++;
        }
        else
        {
            SetConsoleTextAttribute(hConsole, 12);
            cout << "Wrong Answer! The correct answer is: " << correctResult << "\n";
            Beep(523, 500);
            SetConsoleTextAttribute(hConsole, 7);
        }
    }

    cout << "\n     -----------------------------------\n";
    cout << "                Quiz Finished!\n";
    cout << "          Your Final Score is: " << score << " out of " << numQuestions << "\n";
    cout << "      -----------------------------------\n";
}

bool checkagain()
{
    int again;
    cout << "Do You Want To Play Again? Yes={1}, No={2}: ";
    cin >> again;

    return (again == enagain::yes);


}

int main()
{
    srand(time(0));
    bool playAgain = true;

    do
    {
        int numQuestions;
        readquestions(numQuestions);

        enlevel level;
        readlevel(level);

        enoperation operation;
        readoperation(operation);

        cout << "\n===================================";
        cout << "\n   Get Ready! The Quiz is Starting ";
        cout << "\n===================================\n";

        cheakOP_le(operation, level, numQuestions);

        playAgain = checkagain();

        cout << "\n -----------------------------------\n";


    } while (playAgain);

    cout << "\nThank you for using our Math Quiz Program! \n";

    return 0;
}