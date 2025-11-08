/*
 * Name : Aruthra Sathish Kumar
 * G-number : G01514430
 * Assignment 2 : Basics and Strings
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h> // For toupper()

// Function to check if a string contains invalid characters
int hasInvalidChars(char*str) {
	char invalidChars[] = "#$%^@()";
	for (int i = 0; i < strlen(str); i++) {
		if (strchr(invalidChars, str[i]) != NULL) {
			return 1; // Invalid character found
		}
	}
	return 0; // No invalid characters
}

// Function to check for duplicate strings
int isDuplicate(char strings[10][26], int count, char*str) {
	for (int i = 0; i < count; i++) {
		if (strcmp(strings[i], str) == 0) {
			return 1; // Duplicate found
		}
	}
	return 0; // No duplicates
}

// Function to sort strings in Ascending or Descending order
void sortStrings(char strings[10][26], int order) {
	char temp[26];
	for (int i = 0; i < 9; i++) {
		for (int j = i + 1; j < 10; j++) {
			if ((order == 'A' && strcmp(strings[i], strings[j]) > 0) ||
			    (order == 'D' && strcmp(strings[i], strings[j]) < 0)) {
			    strcpy(temp, strings[i]);
			    strcpy(strings[i], strings[j]);
			    strcpy(strings[j], temp);
			}
		}
	}
}

// Function to print strings
void printStrings(char strings[10][26]) {
	for (int i = 0; i < 10; i++) {
		printf("%s\n", strings[i]);
	}
}

// Main function
int main() {
	char strings[10][26]; // Array to store 10 strings (max length 25)
	char order;
	int i;

	// Prompt for 10 unique strings
	for (i = 0; i < 10; i++) {
		printf("Enter string %d: ", i + 1);
		scanf("%s", strings[i]);

		// Checking error
		if (strlen(strings[i]) < 1 || strlen(strings[i]) > 25) {
			printf("Error: String length must be between 1 and 25.\n");
			i--; // Re-prompt for this string
		} else if (hasInvalidChars(strings[i])) {
			printf("Error: String contains invalid characters.\n");
			i--;
		} else if (isDuplicate(strings, i, strings[i])) {
			printf("Error: Duplicate string.\n");
			i--;
		}
	}

	// For sorting order
	printf("Sort in Ascending (A) or Descending (D) order? ");
	scanf(" %c", &order);
	order = toupper(order); //Convert to uppercase
	if (order != 'A' && order != 'D') {
		printf("Error: Invalid sort order. Use 'A' or 'D'.\n");
		return 1; // Exit program with error
	}

	// Sort and print strings
	sortStrings(strings, order);
	printf("\nSorted strings:\n");
	printStrings(strings);

	// Find and print strings with  lowest and highest ASCII values
	printf("\nString with lowest ASCII value: %s\n", strings[0]);
	printf("String with highest ASCII value: %s\n", strings[9]);
	return 0;
}
	
