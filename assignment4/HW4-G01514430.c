/*
 *  * Name: Aruthra Sathish Kumar
 *   * G-number: G01514430
 *    * Assignment: Tower of Hanoi
 *     */

# include <stdio.h>

//Function to solve Tower of hanoi problem

void towerOfHanoi(int n, char from_rod, char to_rod, char aux_rod) {
	if (n == 1) {
		printf("Moving disk 1 from Rod %c to Rod %c;\n", from_rod, to_rod);
		return;
	}

	//Move (n-1) disks from the source rod to the auxiliary rod
	towerOfHanoi(n - 1, from_rod, aux_rod, to_rod);

	//Move the nth disk from the source rod to the destination rod
	printf("Moving disk %d from Rod %c to Rod %c;\n", n, from_rod, to_rod);

	//Move (n-1) disks from the auxiliary rod to the destination rod
	towerOfHanoi(n - 1, aux_rod, to_rod, from_rod);
}

//Main function
int main() {
	int n;

	//Prompt the user for the number of disks
	printf("Enter the number of disks (n < 15): ");
	scanf("%d", &n);

	//Validating the input
	if (n < 1 || n >= 15) {
		printf("Error: Number of disks must be between 1 and 14.\n");
		return 1;
	}

	//Solve the Tower of Hanoi Problem
	printf("Solving Tower of Hanoi for %d disks:\n", n);
	towerOfHanoi(n, 'A', 'B', 'C');

	return 0;
}
