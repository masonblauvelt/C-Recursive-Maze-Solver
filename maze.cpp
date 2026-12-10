// Name: Mason Blauvelt
// File Name: maze.cpp
// Date: 1 September, 2026
// Program Description: escapes a maze using recursion

#include <iostream> //import
#include <fstream>
using namespace std;

const int MAXR = 10; //max row
const int MAXC = 10; //max column
char mazes[MAXR][MAXC]; //initliaizes array with the row and column size

void loadMaze(); //loads maze in
void printMaze(char mazes[MAXR][MAXC]); //prints maze
int exploreMaze(char mazes[MAXR][MAXC], int cr, int cc, bool &exit); //recursive method 
/**
* main method
**/
int main() {
	
	loadMaze();  //loads maze
	printMaze(mazes); //prints maze

	int sr, sc; //starting row and column
	cout << "\nEnter your starting position(row): ";
	cin >> sr;
	cout << "\nEnter your starting position(column): ";
	cin >> sc;

	sr--; //decreases by one so it can match the user input with the coordinates of the maze
	sc--;
	
	while (mazes[sr][sc] == '#') { //validation for starting position
		cout << "Inavlid Position." << endl;
		cout << "\nEnter your starting position(row): ";
		cin >> sr;
		cout << "\nEnter your starting position(column): ";
		cin >> sc;
		sr--;
		sc--;
	}
	

	bool exit = false; //initilaizes exit to false

	int reachable = exploreMaze(mazes, sr, sc, exit); //counter for spots reached

	cout << "Explored maze: ";
	cout << endl;
	mazes[sr][sc] = 'S'; //puts the s at where we are starting
	printMaze(mazes); //prints maze

	// Display results
	cout << "\nNumber of reachable cells: " << reachable << endl;
	if (exit)
		cout << "The exit was reached.\n";
	else
		cout << "The exit was not reached.\n";

	return 0;
}
/**
* gets the maze loaded in from txt file
**/
void loadMaze() {

	ifstream inFile("maze.txt"); //gets file
	
	if (!inFile) {
		cout << "Error opening file."; //checks if file opened
		return;
	}
	
	for (int i = 0; i < MAXR; i++) {
		for (int j = 0; j < MAXC; j++) { //reads in the file with the loop
			inFile >> mazes[i][j];
		}
	}

}
/**
* prints the maze
**/
void printMaze(char mazes[MAXR][MAXC]) { 
	
	for (int i = 0; i < MAXR; i++) { //uses nested for loop to print
		for (int j = 0; j < MAXC; j++) {
			cout << mazes[i][j];
		}
		cout << endl; //for spacing
	}
}
/**
* recursively explores through maze
**/
int exploreMaze(char mazes[MAXR][MAXC], int cr, int cc, bool &exit) { //uses reference boolean

	
	if (cr < 0 || cr >= MAXR || cc < 0 || cc >= MAXC) { //checks if out of bounds
		return 0;
	}
	
	char current = mazes[cr][cc]; //current position
	
	if (current != '.' && current != 'E') { //keeps moving if *
		return 0;
	}

	if (current == 'E') { //finds exit and returns true
		exit = true;
	}
	
	else if (current == '.') { //turns . into *
		mazes[cr][cc] = '*';
	}

	int count = 1; //counter

	count += exploreMaze(mazes, cr - 1, cc, exit);	//explore up

	count += exploreMaze(mazes, cr + 1, cc, exit);	//explore down
	
	count += exploreMaze(mazes, cr, cc - 1, exit);	//explore left

	count += exploreMaze(mazes, cr, cc + 1, exit);	//explore right


	return count; //returns count of moves
}
