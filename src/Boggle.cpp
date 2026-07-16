/*
 * File: Boggle.cpp
 * ----------------
 * Main driver file for the Boggle word game. Handles game setup,
 * the player's turn (word entry and validation), and the computer's
 * turn (exhaustive search for all remaining valid words on the board).
 */

#include <iostream>
#include "gboggle.h"
#include "grid.h"
#include "gwindow.h"
#include "lexicon.h"
#include "random.h"
#include "simpio.h"
using namespace std;

/* Constants */

const int BOGGLE_WINDOW_WIDTH = 650;
const int BOGGLE_WINDOW_HEIGHT = 350;

const string STANDARD_CUBES[16]  = {
    "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
    "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
    "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
    "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};
 
const string BIG_BOGGLE_CUBES[25]  = {
    "AAAFRS", "AAEEEE", "AAFIRS", "ADENNN", "AEEEEM",
    "AEEGMU", "AEGMNN", "AFIRSY", "BJKQXZ", "CCNSTW",
    "CEIILT", "CEILPT", "CEIPST", "DDLNOR", "DDHNOT",
    "DHHLOR", "DHLNOR", "EIIITT", "EMOTTT", "ENSSSU",
    "FIPRSY", "GORRVW", "HIPRRY", "NOOTUW", "OOOTTU"
};

/* Function prototypes */

void welcome();
void giveInstructions();
void addCharacters(Vector<char>& charVec, const string STANDARD_CUBES[]);
void getRandom(Vector<char>& charVec);
void playerStart(Vector<char>& charVec);
void computerStart(Vector<char>& charVec);
void fillGrid(Vector<char>& charVec, Grid<char>& letterGrid);
void checkWord(string word, Grid<char>& letterGrid, Lexicon& lexic, Set<string>& playerWords, int& playerScore);
void dehighlight(Grid<char>& letterGrid);
void computerTurn(Grid<char>& letterGrid, Lexicon lexic, Set<string>& computerWords, int& computerScore, Set<string>& playerWords);

/* Main program */

int main() {
    GWindow gw(BOGGLE_WINDOW_WIDTH, BOGGLE_WINDOW_HEIGHT);
    initGBoggle(gw);
    welcome();
    giveInstructions();
    Lexicon lexic("EnglishWords.dat");
    int tries = 0;
    while (true) {
        if (tries > 0) {
            string response = getLine("Do you want to try again? (comment YES or NO): ");  // if player want to try again
            if (response == "NO") {
                break;
            }
        }
        Vector<char> charVec;
        string deal = getLine("Do you want to create cube yourself? (comment YES or NO): "); // get if olayer wants to generate string for cubes
        if (deal == "YES") {
            playerStart(charVec);
        }
        else {
            computerStart(charVec);
        }
        drawBoard(4, 4);
        Grid<char> letterGrid(4, 4); // creating board
        fillGrid(charVec, letterGrid);
        Set<string> playerWords;
        int playerScore = 0;
        while (true) {
            string word = getLine("Enter word (Empty string to finish): ");
            word = toUpperCase(word);
            dehighlight(letterGrid); // erase color from cubes
            if (word == "") {
                break;
            }
            checkWord(word, letterGrid, lexic, playerWords, playerScore);
        }

        Set<string> computerWords;
        int computerScore = 0;
        computerTurn(letterGrid, lexic, computerWords, computerScore, playerWords);
        tries++;
    }
    
    return 0;
}

/*
 * Function: welcome
 * Usage: welcome();
 * -----------------
 * Print out a cheery welcome message.
 */

void welcome() {
    cout << "Welcome!  You're about to play an intense game ";
    cout << "of mind-numbing Boggle.  The good news is that ";
    cout << "you might improve your vocabulary a bit.  The ";
    cout << "bad news is that you're probably going to lose ";
    cout << "miserably to this little dictionary-toting hunk ";
    cout << "of silicon.  If only YOU had a gig of RAM..." << endl << endl;
}

/*
 * Function: giveInstructions
 * Usage: giveInstructions();
 * --------------------------
 * Print out the instructions for the user.
 */

void giveInstructions() {
    cout << endl;
    cout << "The boggle board is a grid onto which I ";
    cout << "I will randomly distribute cubes. These ";
    cout << "6-sided cubes have letters rather than ";
    cout << "numbers on the faces, creating a grid of ";
    cout << "letters on which you try to form words. ";
    cout << "You go first, entering all the words you can ";
    cout << "find that are formed by tracing adjoining ";
    cout << "letters. Two letters adjoin if they are next ";
    cout << "to each other horizontally, vertically, or ";
    cout << "diagonally. A letter can only be used once ";
    cout << "in each word. Words must be at least four ";
    cout << "letters long and can be counted only once. ";
    cout << "You score points based on word length: a ";
    cout << "4-letter word is worth 1 point, 5-letters ";
    cout << "earn 2 points, and so on. After your puny ";
    cout << "brain is exhausted, I, the supercomputer, ";
    cout << "will find all the remaining words and double ";
    cout << "or triple your paltry score." << endl << endl;
    cout << "Hit return when you're ready...";
    getLine();
}

void playerStart(Vector<char>& charVec) {
    string arr[16];
    for (int i = 0; i < 16; i++) {
        string str = getLine("Enter string: ");
        str = toUpperCase(str);
        arr[i] = str;
    }
    addCharacters(charVec, arr);
    getRandom(charVec);
}

void computerStart(Vector<char>& charVec) {
    addCharacters(charVec, STANDARD_CUBES);
    getRandom(charVec);
    return;
}

void addCharacters(Vector<char>& charVec, const string STANDARD_CUBES[]) {
    for (int i = 0; i < 16; i++) {
        int x = randomInteger(0, 5);
        charVec.add(STANDARD_CUBES[i][x]);
    }
}

void getRandom(Vector<char>& charVec) {
    for (int i = 0; i < charVec.size(); i++) {
        int x = randomInteger(i, charVec.size() - 1);
        swap(charVec[i], charVec[x]);
    }
    return;
}

void fillGrid(Vector<char>& charVec, Grid<char>& letterGrid) {
    for (int i = 0; i < letterGrid.numRows(); i++) {
        for (int j = 0; j < letterGrid.numCols(); j++) {
            letterGrid[i][j] = charVec[i * letterGrid.numCols() + j];
            labelCube(i, j, letterGrid[i][j]);
        }
    }
    return;
}

void dehighlight(Grid<char>& letterGrid) {
    for (int i = 0; i < letterGrid.numRows(); i++) {
        for (int j = 0; j < letterGrid.numCols(); j++) {
            highlightCube(i, j, false);
        }
    }
}

bool canConstruct(string word, Grid<char>& letterGrid, Grid<bool>& chosen, int i, int j, int index) {
    if (index == word.length()) {
        return true;
    }
    if (!letterGrid.inBounds(i, j)) {
        return false;
    }
    if (chosen[i][j] == true) {
        return false;
    }
    if (letterGrid[i][j] != word[index]) {
        return false;
    }

    chosen[i][j] = true;
    highlightCube(i, j, true);
    if (canConstruct(word, letterGrid, chosen, i, j + 1, index + 1)) {
        return true;
    }
    if (canConstruct(word, letterGrid, chosen, i, j - 1, index + 1)) {
        return true;
    }
    if (canConstruct(word, letterGrid, chosen, i + 1, j, index + 1)) {
        return true;
    }
    if (canConstruct(word, letterGrid, chosen, i - 1, j, index + 1)) {
        return true;
    }
    if (canConstruct(word, letterGrid, chosen, i + 1, j + 1, index + 1)) {
        return true;
    }
    if (canConstruct(word, letterGrid, chosen, i - 1, j + 1, index + 1)) {
        return true;
    }
    if (canConstruct(word, letterGrid, chosen, i + 1, j - 1, index + 1)) {
        return true;
    }
    if (canConstruct(word, letterGrid, chosen, i - 1, j - 1, index + 1)) {
        return true;
    }
    chosen[i][j] = false;
    highlightCube(i, j, false);
    return false;
}

void checkWord(string word, Grid<char>& letterGrid, Lexicon& lexic, Set<string>& playerWords, int& playerScore) {
    if (word.length() < 4) {
        cout << "Enter word with 4 letters min" << endl;
        return;
    }

    if (!lexic.contains(word)) {
        cout << "Is not english word" << endl;
        return;
    }

    if (playerWords.contains(word)) {
        cout << "Already chosen word" << endl;
        return;
    }

    Grid<bool> chosen(4, 4);

    for (int i = 0; i < chosen.numRows(); i++) {
        for (int j = 0; j < chosen.numCols(); j++) {
            chosen[i][j] = false;
        }
    }

    for (int i = 0; i < letterGrid.numRows(); i++) {
        for (int j = 0; j < letterGrid.numCols(); j++) {
            if (letterGrid[i][j] == word[0]) {
                if (canConstruct(word, letterGrid, chosen, i, j, 0)) {
                    playerWords.add(word);
                    playerScore += word.length();
                    recordWordForPlayer(word, HUMAN);
                    return;
                }
            }
        }
    }

    cout << "Can't be constructed" << endl;
    return;
}


void computerRecursion(Grid<char>& letterGrid, Lexicon& lexic, Set<string>& computerWords, int& computerScore, int i, int j, string word, Grid<bool>& chosen, Set<string>& playerWords) {
    if (!lexic.containsPrefix(word)) {
        return;
    }
    if (lexic.contains(word) && !computerWords.contains(word) && word.length() >= 4 && !playerWords.contains(word)) {
        computerWords.add(word);
        computerScore += word.length();
        recordWordForPlayer(word, COMPUTER);
    }
    if (chosen[i][j] == true) {
        return;
    }

    chosen[i][j] = true;
    if (letterGrid.inBounds(i, j + 1)) {
        computerRecursion(letterGrid, lexic, computerWords, computerScore, i, j + 1, word + letterGrid[i][j], chosen, playerWords);
    }
    if (letterGrid.inBounds(i, j - 1)) {
        computerRecursion(letterGrid, lexic, computerWords, computerScore, i, j - 1, word + letterGrid[i][j], chosen, playerWords);
    }
    if (letterGrid.inBounds(i + 1, j)) {
        computerRecursion(letterGrid, lexic, computerWords, computerScore, i + 1, j, word + letterGrid[i][j], chosen, playerWords);
    }
    if (letterGrid.inBounds(i - 1, j)) {
        computerRecursion(letterGrid, lexic, computerWords, computerScore, i - 1, j, word + letterGrid[i][j], chosen, playerWords);
    }
    if (letterGrid.inBounds(i + 1, j + 1)) {
        computerRecursion(letterGrid, lexic, computerWords, computerScore, i + 1, j + 1, word + letterGrid[i][j], chosen, playerWords);
    }
    if (letterGrid.inBounds(i - 1, j + 1)) {
        computerRecursion(letterGrid, lexic, computerWords, computerScore, i - 1, j + 1, word + letterGrid[i][j], chosen, playerWords);
    }
    if (letterGrid.inBounds(i + 1, j - 1)) {
        computerRecursion(letterGrid, lexic, computerWords, computerScore, i + 1, j - 1, word + letterGrid[i][j], chosen, playerWords);
    }
    if (letterGrid.inBounds(i - 1, j - 1)) {
        computerRecursion(letterGrid, lexic, computerWords, computerScore, i - 1, j - 1, word + letterGrid[i][j], chosen, playerWords);
    }
    chosen[i][j] = false;
    return;
}

void computerTurn(Grid<char>& letterGrid, Lexicon lexic, Set<string>& computerWords, int& computerScore, Set<string>& playerWords) {
    Grid<bool> chosen(4, 4);
    for (int i = 0; i < letterGrid.numRows(); i++) {
        for (int j = 0; j < letterGrid.numCols(); j++) {
            computerRecursion(letterGrid, lexic, computerWords, computerScore, i, j, "", chosen, playerWords);
        }
    }
    return;
}


