/*
 *  * Name: Aruthra Sathish Kumar
 *   * G-number: G01514430
 *    * Assignment 3: IPv4 Address and Alias Management
 *     */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
void load_file();
void add_address();
void lookup_address();
void update_address();
void delete_address();
void display_list();
void display_aliases_for_location();
void save_to_file();
void menu();

// Defining the structure for the linked list
struct address_t {
	int octet[4]; //To store 4 parts of the IPv4 address
	char alias[11]; //To store the alias (up to 10 characters)
	struct address_t *next; //Pointer to the next node in the linked list
};

// Global variable for the head of the linked list
struct address_t *head = NULL;

// Function to load data from the file
void load_file() {
	FILE *file = fopen("CS531_Inet.txt", "r");
	if (!file) {
		printf("Error: Cannot open file.\n");
		return;
	}
	while (!feof(file)) {
		struct address_t *new_node = (struct address_t*)malloc(sizeof(struct address_t));
		if (fscanf(file, "%d.%d.%d.%d %s",
					&new_node->octet[0], &new_node->octet[1],
					&new_node->octet[2], &new_node->octet[3],
					new_node->alias) == 5) {
			new_node->next = head;
			head = new_node;
		}
	}
	fclose(file);
}

void add_address() {
       	//Function to add a new address/alias pair
	//Add to the linked list
	struct address_t *new_node = (struct address_t*)malloc(sizeof(struct address_t));
	printf("Enter IPv4 address (e.g., 192.168.1.1): ");
	scanf("%d.%d.%d.%d", &new_node->octet[0], &new_node->octet[1],
		&new_node->octet[2], &new_node->octet[3]);
	printf("Enter alias: ");
	scanf("%s", new_node->alias);
	new_node->next = head;
	head = new_node;
	printf("Address added successfully!\n");
}

void lookup_address() {
       	//Function to look up an address by alias
	char search_alias[11];
	printf("Enter alias to find: ");
	scanf("%s", search_alias);
	struct address_t *current = head;
	while (current) {
		if (strcmp(current->alias, search_alias) == 0) {
			printf("Found: %d.%d.%d.%d\n",
					current->octet[0], current->octet[1],
					current->octet[2], current->octet[3]);
			return;
		}
		current = current->next;
	}
	printf("Alias not found.\n");
}
void update_address() {
       	//Function to update an existing address
	char search_alias[11];
	printf("Enter alias to update: ");
	scanf("%s", search_alias);
	struct address_t *current = head;
	while (current) {
		if (strcmp(current->alias, search_alias) == 0) {
			printf("Enter new IPv4 address: ");
			scanf("%d.%d.%d.%d", &current->octet[0], &current->octet[1],
					&current->octet[2], &current->octet[3]);
	printf("Address updated!\n");
	return;
    }
current = current->next;
  }
printf("Alias not found.\n");
}

void delete_address() {
       	//Function to delete an address/alias pair
	char search_alias[11];
	printf("Enter alias to delete: ");
	scanf("%s", search_alias);
	struct address_t *current = head, *prev = NULL;
	while (current) {
		if (strcmp(current->alias, search_alias) == 0) {
			if (prev) prev->next = current->next;
			else head = current->next;
			free(current);
			printf("Address deleted!\n");
			return;
		}
		prev = current;
		current = current->next;
	}
	printf("Alias not found.\n");
}

void display_list() {
       	//Function to display all address/alias pairs
	struct address_t *current = head;
	if (!current) {
		printf("List is empty.\n");
		return;
	}
	while (current) {
		printf("%d.%d.%d.%d %s\n",
				current->octet[0], current->octet[1],
				current->octet[2], current->octet[3],
				current->alias);
		current = current->next;
	}
}

void display_aliases_for_location() {
	//Function to display aliases for a specific location
	int loc1, loc2;
	printf("Enter location (two numbers 0-255): ");
	scanf("%d.%d", &loc1, &loc2);
	struct address_t *current = head;
	int found = 0;
	while (current) {
		if (current->octet[0] == loc1 && current->octet[1] == loc2) {
			printf("%s\n", current->alias);
			found = 1;
		}
		current = current->next;
	}
	if (!found) printf("No aliases found for this location.\n");
}

void save_to_file() {
       	//Function to save the list to a file
	char filename[20];
	printf("Enter filename to save: ");
	scanf("%s", filename);
	FILE *file = fopen(filename, "w");
	if (!file) {
		printf("Error opening file!\n");
		return;
	}
	struct address_t *current = head;
	while (current) {
		fprintf(file, "%d.%d.%d.%d %s\n",
				current->octet[0], current->octet[1],
				current->octet[2], current->octet[3],
				current->alias);
		current = current->next;
	}
	fclose(file);
	printf("File saved successfully!\n");
}

//Function to display menu and handle user input
void menu() {
	int choice;
	do {
		//Display menu
		printf("\nMenu:\n");
		printf("1) Add address\n");
		printf("2) Look up address\n");
		printf("3) Update address\n");
		printf("4) Delete address\n");
		printf("5) Display list\n");
		printf("6) Display aliases for location\n");
		printf("7) Save to file\n");
		printf("8) Quit\n");
		printf("Enter your choice: ");
		scanf("%d", &choice);

		//Handle menu options
		switch (choice) {
			case 1: add_address(); break;
			case 2: lookup_address(); break;
			case 3: update_address(); break;
			case 4: delete_address(); break;
			case 5: display_list(); break;
			case 6: display_aliases_for_location(); break;
			case 7: save_to_file(); break;
			case 8: printf("Exiting program...\n"); break;
			default: printf("Invalid choice. Please try again.\n");
		}
	} while (choice != 8);
}

//Main function
int main() {
	load_file();
	menu();
	return 0;
}
