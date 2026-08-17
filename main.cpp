#include <iostream>
#include <string>
#include <cstdlib>   // for rand(), srand()
#include <ctime>     // for time()
#include <fstream>   // for saving results
#include <conio.h>   // for _getch() function 
#include <windows.h> // for Sleep(), SetConsoleTitle()

using namespace std;

// Constants
const int TOTAL_SUBJECTS   = 4;
const int QUESTIONS_IN_BANK = 20;
const int QUESTIONS_PER_QUIZ = 5;

// Subjects names
string subjectNames[TOTAL_SUBJECTS] = {"Computer", "Physics", "Maths", "English"};

//structure of questions
struct Question {
    string prompt;
    string options[4];
    int correctIndex; // 0=A, 1=B, 2=C, 3=D
};

// data
Question questionBank[TOTAL_SUBJECTS][QUESTIONS_IN_BANK];

// Student info
string studentName  = "";
string studentRegNo = "";

// Score tracking per subject
int  scoreCorrect[TOTAL_SUBJECTS]   = {0, 0, 0, 0};
int  scoreAttempted[TOTAL_SUBJECTS] = {0, 0, 0, 0};
bool subjectDone[TOTAL_SUBJECTS]    = {false, false, false, false};

// HELPER FUNCTIONS 

void clearScreen() {
    system("cls");
}

void printLine(char ch, int len) {
    cout << "  ";
    for (int i = 0; i < len; i++) cout << ch;
    cout << "\n";
}

void printHeader(string title) {
    cout << "\n";
    cout << "       TERMINAL QUIZ APP🧾  |  " << title << "\n";
    printLine('-', 54);
}

void waitForKey(string msg = "Press any key to continue...") {
    cout << "\n  " << msg << "\n";
    _getch();
}

// to shuffle mcqs
void shuffleArray(int arr[], int size) {
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i]   = arr[j];
        arr[j]   = temp;
    }
}

// ALL QUESTIONS OOP
void loadQuestions() {

    //  COMPUTER
    questionBank[0][0]  = {"Which component of the CPU performs math calculations?",
                            {"Control Unit", "ALU", "RAM", "Register"}, 1};

    questionBank[0][1]  = {"What is the main difference between RAM and ROM?",
                            {"RAM is permanent", "ROM is volatile", "RAM is volatile", "ROM is faster"}, 2};

    questionBank[0][2]  = {"Which of the following is an example of System Software?",
                            {"MS Word", "Web Browser", "Operating System", "Photoshop"}, 2};

    questionBank[0][3]  = {"Which logic gate outputs HIGH only when all inputs are HIGH?",
                            {"OR", "NAND", "AND", "XOR"}, 2};

    questionBank[0][4]  = {"What is the binary equivalent of decimal 10?",
                            {"1001", "1010", "1100", "1111"}, 1};

    questionBank[0][5]  = {"What does CPU stand for?",
                            {"Central Power Unit", "Central Processing Unit", "Control Processing Unit", "Central Printing Unit"}, 1};

    questionBank[0][6]  = {"Which memory speeds up data transfer between CPU and RAM?",
                            {"ROM", "Cache", "Hard Disk", "Optical Drive"}, 1};

    questionBank[0][7]  = {"What does LAN stand for in networking?",
                            {"Long Area Network", "Light Access Node", "Local Area Network", "Logically Assigned Net"}, 2};

    questionBank[0][8]  = {"Which protocol is used for transferring files over the internet?",
                            {"HTTP", "SMTP", "FTP", "IP"}, 2};

    questionBank[0][9]  = {"The device that connects multiple computers in a network is a:",
                            {"Router", "Switch", "Modem", "Hub"}, 3};

    questionBank[0][10] = {"In C++, which symbol is used for single-line comments?",
                            {"#", "//", "/*", "--"}, 1};

    questionBank[0][11] = {"What is the shortcut key for Copy in most Windows apps?",
                            {"Ctrl+X", "Ctrl+V", "Ctrl+C", "Ctrl+Z"}, 2};

    questionBank[0][12] = {"What does URL stand for?",
                            {"United Resource Link", "Uniform Resource Locator", "Universal Radio Link", "User Remote Line"}, 1};

    questionBank[0][13] = {"What does HTML stand for?",
                            {"High Tech Mail Language", "Hyper Text Markup Language", "Hyper Tool Main Link", "Home Text Modern Loop"}, 1};

    questionBank[0][14] = {"The term 'bit' stands for:",
                            {"Binary Information", "Basic Integer", "Binary Digit", "Boolean Item"}, 2};

    questionBank[0][15] = {"What type of software is MS Word?",
                            {"Operating System", "Word Processor", "Spreadsheet", "Database"}, 1};

    questionBank[0][16] = {"The first generation of computers used which technology?",
                            {"Vacuum tubes", "Transistors", "ICs", "Microprocessors"}, 0};

    questionBank[0][17] = {"Which logic gate is known as the universal gate?",
                            {"AND", "OR", "NAND", "NOT"}, 2};

    questionBank[0][18] = {"Which key is used to refresh a webpage in most browsers?",
                            {"F2", "F5", "F9", "F12"}, 1};

    questionBank[0][19] = {"Which device converts digital signals to analog over phone lines?",
                            {"Router", "Switch", "Modem", "Hub"}, 2};

    //  PHYSICS
    questionBank[1][0]  = {"Which Newton's law: every action has equal & opposite reaction?",
                            {"First Law", "Second Law", "Third Law", "Law of Gravitation"}, 2};

    questionBank[1][1]  = {"What is the SI unit of force?",
                            {"Joule", "Newton", "Watt", "Pascal"}, 1};

    questionBank[1][2]  = {"If an object moves at constant velocity, net force is:",
                            {"Zero", "Equal to weight", "Constant", "Infinite"}, 0};

    questionBank[1][3]  = {"What is the SI unit of work?",
                            {"Newton", "Watt", "Joule", "Pascal"}, 2};

    questionBank[1][4]  = {"Approximate acceleration due to gravity on Earth:",
                            {"5 m/s^2", "15 m/s^2", "10 m/s^2", "20 m/s^2"}, 2};

    questionBank[1][5]  = {"Rate of change of momentum is equal to:",
                            {"Velocity", "Acceleration", "Applied Force", "Displacement"}, 2};

    questionBank[1][6]  = {"Which of the following is a scalar quantity?",
                            {"Velocity", "Force", "Speed", "Acceleration"}, 2};

    questionBank[1][7]  = {"The energy of motion is called:",
                            {"Potential energy", "Kinetic energy", "Chemical energy", "Thermal energy"}, 1};

    questionBank[1][8]  = {"A transformer works on the principle of:",
                            {"Electrolysis", "Electromagnetic induction", "Photoelectric effect", "Nuclear fission"}, 1};

    questionBank[1][9]  = {"What is the SI unit of power?",
                            {"Joule", "Newton", "Watt", "Pascal"}, 2};

    questionBank[1][10] = {"Least distance of distinct vision for normal human eye:",
                            {"10 cm", "15 cm", "25 cm", "50 cm"}, 2};

    questionBank[1][11] = {"What is the SI unit of frequency?",
                            {"Hertz", "Pascal", "Joule", "Newton"}, 0};
    questionBank[1][12] = {"What is the SI unit of temperature?",
                            {"Celsius", "Fahrenheit", "Kelvin", "Joule"}, 2};

    questionBank[1][13] = {"Which mirror is used in car headlamps?",
                            {"Plane", "Convex", "Concave", "Cylindrical"}, 2};

    questionBank[1][14] = {"Property of a body to resist change in state is:",
                            {"Force", "Momentum", "Inertia", "Friction"}, 2};

    questionBank[1][15] = {"What is the SI unit of viscosity?",
                            {"Pascal.s", "Pa.s (Poiseuille)", "N/m", "kg/m"}, 1};

    questionBank[1][16] = {"Right-Hand Grip Rule is used to find direction of:",
                            {"Current", "Resistance", "Magnetic field", "Voltage"}, 2};

    questionBank[1][17] = {"Formula for heat change involving specific heat capacity:",
                            {"Q=mcT", "Q=mT", "Q=cT", "Q=mc"}, 0};

    questionBank[1][18] = {"Formula for centripetal force:",
                            {"mv^2", "mv^2/r", "mr/v", "m/rv"}, 1};

    questionBank[1][19] = {"Formula for calculating work:",
                            {"Force x Time", "Force x Distance", "Mass x Accel.", "Power x Time"}, 1};

    //  MATHS
    questionBank[2][0]  = {"What is the derivative of x^2?",
                            {"x", "2x", "x^2", "2"}, 1};

    questionBank[2][1]  = {"If f(x)=x^2 and g(x)=2x, what is f(g(x))?",
                            {"2x^2", "4x", "4x^2", "2x^2+1"}, 2};

    questionBank[2][2]  = {"What is the value of sin(90)?",
                            {"0", "1", "-1", "0.5"}, 1};

    questionBank[2][3]  = {"What is the value of cos(0)?",
                            {"0", "1", "-1", "0.5"}, 1};

    questionBank[2][4]  = {"A matrix with 3 rows and 2 columns is of order:",
                            {"2x3", "3x2", "2x2", "3x3"}, 1};

    questionBank[2][5]  = {"Probability of getting a 3 when a fair die is rolled:",
                            {"1/3", "1/6", "1/2", "1/4"}, 1};

    questionBank[2][6]  = {"If x^2 - 5x + 6 = 0, what are the values of x?",
                            {"2,4", "2,3", "3,4", "1,6"}, 1};

    questionBank[2][7]  = {"Which is the correct result of (a+b)^2?",
                            {"a^2+2ab+b^2", "a^2+b^2", "a^2-2ab+b^2", "2a+2b"}, 0};

    questionBank[2][8]  = {"What is the derivative of sin(x)?",
                            {"cos(x)", "-cos(x)", "sin(x)", "-sin(x)"}, 0};

    questionBank[2][9]  = {"What is the value of i^2 (where i = sqrt(-1))?",
                            {"1", "i", "-1", "-i"}, 2};

    questionBank[2][10] = {"What is the domain of f(x) = 1/(x-2)?",
                            {"All real numbers", "All real except x=2", "All real except x=0", "x > 2"}, 1};

    questionBank[2][11] = {"Formula for the area of a circle with radius r:",
                            {"2*pi*r", "pi*r^2", "pi*d", "2*pi*r^2"}, 1};

    questionBank[2][12] = {"Perimeter of a square with side a:",
                            {"a^2", "2a", "4a", "6a"}, 2};

    questionBank[2][13] = {"Sum of infinite geometric series a/(1-r), condition |r|<1. a=3,r=1/2:",
                            {"4", "5", "6", "3"}, 2};

    questionBank[2][14] = {"What is the value of log(100) base 10?",
                            {"1", "2", "10", "100"}, 1};

    questionBank[2][15] = {"Sum of first n positive integers:",
                            {"n(n-1)/2", "n(n+1)", "n(n+1)/2", "n^2"}, 2};

    questionBank[2][16] = {"Midpoint of line joining (2,4) and (6,8):",
                            {"(4,6)", "(3,5)", "(5,7)", "(2,4)"}, 0};

    questionBank[2][17] = {"A set with no elements is called:",
                            {"Universal set", "Singleton set", "Empty set", "Power set"}, 2};

    questionBank[2][18] = {"Solution to the equation 2x + 3 = 7:",
                            {"1", "2", "3", "4"}, 1};

    questionBank[2][19] = {"If P(A) = 0.3, what is P(A NOT occurring)?",
                            {"0.3", "0.6", "0.7", "1.0"}, 2};

    // ENGLISH
    questionBank[3][0]  = {"Choose the correct synonym of 'benevolent':",
                            {"Cruel", "Kind", "Greedy", "Harsh"}, 1};

    questionBank[3][1]  = {"Choose the correct antonym of 'scarce':",
                            {"Rare", "Abundant", "Insufficient", "Precious"}, 1};

    questionBank[3][2]  = {"He is not only smart ______ also hardworking.",
                            {"but", "and", "so", "or"}, 0};

    questionBank[3][3]  = {"Identify the error: 'The books on the shelf is dusty.'",
                            {"The", "books", "on the shelf", "is"}, 3};

    questionBank[3][4]  = {"Choose the correct synonym of 'abundant':",
                            {"Plentiful", "Small", "Rare", "Scanty"}, 0};

    questionBank[3][5]  = {"Choose the correct antonym of 'vague':",
                            {"Unclear", "Precise", "General", "Dark"}, 1};

    questionBank[3][6]  = {"Identify the correctly spelled word:",
                            {"Receive", "Recieve", "Recive", "Receve"}, 0};

    questionBank[3][7]  = {"Neither he nor his friends ______ present.",
                            {"was", "were", "is", "been"}, 1};

    questionBank[3][8]  = {"What is the past participle of 'fly'?",
                            {"flew", "flown", "flying", "flyed"}, 1};

    questionBank[3][9]  = {"Fill in: I have been waiting here ______ two hours.",
                            {"since", "for", "from", "during"}, 1};

    questionBank[3][10] = {"'Brevity' is the synonym of:",
                            {"Conciseness", "Wisdom", "Lengthiness", "Honesty"}, 0};

    questionBank[3][11] = {"What is the antonym of 'artificial'?",
                            {"Fake", "Natural", "Synthetic", "Bright"}, 1};

    questionBank[3][12] = {"Choose the correct meaning: 'A piece of cake.'",
                            {"Very tasty", "Very easy", "Very rare", "Very expensive"}, 1};

    questionBank[3][13] = {"Identify the conjunction: 'I went to bed because I was tired.'",
                            {"I", "went", "because", "tired"}, 2};

    questionBank[3][14] = {"Choose the synonym of 'courteous':",
                            {"Polite", "Rude", "Bold", "Fast"}, 0};

    questionBank[3][15] = {"Fill in: If I ______ rich, I would travel the world.",
                            {"am", "was", "were", "will be"}, 2};

    questionBank[3][16] = {"Identify the adjective in: 'The loud music woke me up.'",
                            {"loud", "music", "woke", "up"}, 0};

    questionBank[3][17] = {"Fill in: He is afraid ______ spiders.",
                            {"of", "with", "from", "to"}, 0};

    questionBank[3][18] = {"Choose the correct antonym of 'gloomy':",
                            {"Dark", "Cheerful", "Sad", "Heavy"}, 1};

    questionBank[3][19] = {"'To kick the bucket' means:",
                            {"To win", "To die", "To fall", "To move"}, 1};
}

// SHOW ONE QUESTION 
void showQuestion(int qNum, int total, Question q) {
    cout << "\n";
    cout << "  Question " << qNum << " of " << total << "\n";
    printLine('-', 54);
    cout << "  " << q.prompt << "\n\n";
    cout << "    A) " << q.options[0] << "\n";
    cout << "    B) " << q.options[1] << "\n";
    cout << "    C) " << q.options[2] << "\n";
    cout << "    D) " << q.options[3] << "\n";
    printLine('-', 54);
    cout << "  Your answer (A/B/C/D) | ESC to exit: ";
}

//RUN ONE SUBJECT
void runSubject(int subjectIndex) {
    // Already done check
    if (subjectDone[subjectIndex]) {
        clearScreen();
        printHeader(subjectNames[subjectIndex]);
        cout << "\n  You already attempted this subject.\n";
        cout << "  Score: " << scoreCorrect[subjectIndex]
             << " / " << scoreAttempted[subjectIndex] << "\n";
        waitForKey();
        return;
    }

    // Pick 5 random questions using shuffle
    int indices[QUESTIONS_IN_BANK];
    for (int i = 0; i < QUESTIONS_IN_BANK; i++) indices[i] = i;
    shuffleArray(indices, QUESTIONS_IN_BANK);

    int correct   = 0;
    int attempted = 0;

    // Ask QUESTIONS_PER_QUIZ questions
    for (int i = 0; i < QUESTIONS_PER_QUIZ; i++) {
        clearScreen();
        printHeader(subjectNames[subjectIndex]);
        cout << "  (ESC = exit safely)\n";

        Question q = questionBank[subjectIndex][indices[i]];
        showQuestion(i + 1, QUESTIONS_PER_QUIZ, q);

        // Get valid answer
        char key = 0;
        while (true) {
            key = _getch();
            if (key == 27) break; // ESC;
            if (key >= 'a' && key <= 'd') key -= 32; // lowercase to upper
            if (key == 'A' || key == 'B' || key == 'C' || key == 'D') break;
        }

        if (key == 27) {
            cout << "\n\n  [ESC] Exiting this subject...\n";
            Sleep(800);
            break;
        }

        attempted++;
        int answerIndex = key - 'A'; // A=0, B=1, C=2, D=3

        if (answerIndex == q.correctIndex) {
            correct++;
            cout << "\n  >> CORRECT!\n";
        } else {
            cout << "\n  >> Wrong! Correct answer was: "
                 << (char)('A' + q.correctIndex) << "\n";
        }
    }

    // Save results
    scoreCorrect[subjectIndex]   = correct;
    scoreAttempted[subjectIndex] = attempted;
    subjectDone[subjectIndex]    = true;

    // Show subject result
    clearScreen();
    printHeader(subjectNames[subjectIndex] + " - DONE");
    cout << "\n  Subject : " << subjectNames[subjectIndex] << "\n";
    cout << "  Score   : " << correct << " / " << attempted << "\n";
    printLine('-', 54);
    waitForKey();
}
// SHOW FINAL RESULT
void showFinalResult() {
    clearScreen();
    cout << "\n\n";
    printLine('=', 54);
    cout << "QUIZ RESULT\n";
    printLine('=', 54);
    cout << "  Name   : " << studentName  << "\n";
    cout << "  Reg No : " << studentRegNo << "\n";
    printLine('-', 54);
    cout << "  SUBJECT-WISE SCORES:\n\n";

    int totalCorrect   = 0;
    int totalAttempted = 0;

    for (int i = 0; i < TOTAL_SUBJECTS; i++) {
        cout << "  " << subjectNames[i] << "\t: ";
        if (subjectDone[i]) {
            cout << scoreCorrect[i] << " / " << scoreAttempted[i] << "\n";
            totalCorrect   += scoreCorrect[i];
            totalAttempted += scoreAttempted[i];
        } else {
            cout << "Not attempted\n";
        }
    }

    printLine('-', 54);
    cout << "  TOTAL  : " << totalCorrect << " / " << totalAttempted << "\n";
    printLine('=', 54);
    cout << "\n";

    // Save to file
    ofstream file("results.txt", ios::app);
    if (file.is_open()) {
        file << "----------------------------------------\n";
        file << "Name    : " << studentName  << "\n";
        file << "Reg No  : " << studentRegNo << "\n";
        file << "----------------------------------------\n";
        for (int i = 0; i < TOTAL_SUBJECTS; i++) {
            file << subjectNames[i] << ": ";
            if (subjectDone[i])
                file << scoreCorrect[i] << "/" << scoreAttempted[i] << "\n";
            else
                file << "Not attempted\n";
        }
        file << "Total: " << totalCorrect << "/" << totalAttempted << "\n";
        file << "---------------------------------------\n\n";
        file.close();
        cout << "  [Saved] Results written to results.txt\n";
    } else {
        cout << "  [Warning] Could not save results.txt\n";
    }

    waitForKey("Press any key to exit...");
}

// MAIN MENU
// Returns: 0-3 (subject), 4 (exit)
int showMainMenu() {
    clearScreen();
    printHeader("MAIN MENU");
    cout << "\n  Student : " << studentName
         << "  |  Reg: " << studentRegNo << "\n\n";

    for (int i = 0; i < TOTAL_SUBJECTS; i++) {
        cout << "  " << (i + 1) << ". " << subjectNames[i];
        if (subjectDone[i])
            cout << "  [DONE - " << scoreCorrect[i] << "/" << scoreAttempted[i] << "]";
        cout << "\n";
    }

    cout << "  5. Exit & Show Final Result\n";
    printLine('-', 54);
    cout << "  Select (1-5): ";

    while (true) {
        char ch = _getch();
        if (ch == '1') return 0;
        if (ch == '2') return 1;
        if (ch == '3') return 2;
        if (ch == '4') return 3;
        if (ch == '5' || ch == 27) return 4;
    }
}

// LOGIN SCREEN 
void showLogin() {
    clearScreen();
    printHeader("LOGIN");
    cout << "\n  Welcome! Please enter your details.\n\n";
    cout << "  Name            : ";
    getline(cin, studentName);
    cout << "  Registration No : ";
    getline(cin, studentRegNo);

    clearScreen();
    printHeader("WELCOME");
    cout << "\n  Hello, " << studentName << " (" << studentRegNo << ")!\n";
    cout << "  Use KEYBOARD ONLY to answer questions.\n";
    cout << "  Press ESC at any time to leave a subject.\n";
    waitForKey();
}

// MAIN 
int main() {
    // Setup
    srand((unsigned)time(0)); // seed random
    SetConsoleTitle(TEXT("Quiz Application - FOP Project"));

    

    // Load all questions
    loadQuestions();

    // Login
    showLogin();

     while (true) {
        int choice = showMainMenu();

        if (choice == 4) { // Exit function

            break;
        }

        // Run chosen subject (0-3)
        runSubject(choice);
    }

    // Show and save final result
    showFinalResult();

    return 0;
}
