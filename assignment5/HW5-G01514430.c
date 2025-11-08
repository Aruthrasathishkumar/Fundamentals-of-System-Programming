/*
 *  * Name: Aruthra Sathish Kumar
 *   * G-number: G01514430
 *    * Assignment 3: IPv4 Address and Alias Management using BST
 *     */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function prototypes
struct address_t* insert(struct address_t* node, struct address_t* new_node);
struct address_t* search(struct address_t* node, char* alias);
struct address_t* minValueNode(struct address_t* node);
struct address_t* deleteNode(struct address_t* node, char* alias);
void inorder_display(struct address_t* node);
void inorder_location_search(struct address_t* node, int loc1, int loc2, int *found);
void inorder_save(struct address_t* node, FILE* file);
void free_tree(struct address_t* node);
void load_file();
void add_address();
void lookup_address();
void update_address();
void delete_address();
void display_list();
void display_aliases_for_location();
void save_to_file();
void menu();

// Defining the structure for the Binary Search Tree
struct address_t {
	int octet[4]; //To store 4 parts of IPv4 address
	char alias[11]; //To store the alias (up to 11 characters)
	struct address_t *leftChild, *rightChild; //Pointer for BST
};

// Global variable for the root of the BST
struct address_t *root = NULL;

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
		 new_node->leftChild = new_node->rightChild = NULL;
		 root = insert(root, new_node);
	} else {
		free(new_node);
	}
}
fclose(file);
}

// Function to insert a new node into the BST based on alias comparison
struct address_t* insert(struct address_t* node, struct address_t* new_node) {
	if (node == NULL) return new_node;
	int cmp = strcmp(new_node->alias, node->alias);
	if (cmp < 0) {
		node->leftChild = insert(node->leftChild, new_node);
	} else if (cmp > 0) {
		node->rightChild = insert(node->rightChild, new_node);
	} else {
		printf("Error: Alias '%s' already exists!\n", new_node->alias);
		free(new_node);
	}
	return node;
}

// Function to add a new address/alias pair
void add_address() {
	struct address_t *new_node = (struct address_t*)malloc(sizeof(struct address_t));
	// To get IPv4 address from user
	printf("Enter IPv4 address (e.g., 192.168.1.1): ");
	if (scanf("%d.%d.%d.%d",
				&new_node->octet[0], &new_node->octet[1],
				&new_node->octet[2], &new_node->octet[3]) != 4) {
		printf("Invalid address format!\n");
		free(new_node);
		return;
	}

	// To get alias from user
	printf("Enter alias (max 10 chars): ");
	scanf("%10s", new_node->alias);
	new_node->leftChild = new_node->rightChild = NULL;

	// To check for duplicate address
	struct address_t *existing = search(root, new_node->alias);
	if (existing) {
		printf("Error: Alias '%s' already exists for address %d.%d.%d.%d\n",
				existing->alias, existing->octet[0], existing->octet[1],
				existing->octet[2], existing->octet[3]);
		free(new_node);
		return;
	}

	// To Insert into BST
	root = insert(root, new_node);
	printf("Address added successfully!\n");
}

// Function to search BST for a node with matching alias
struct address_t* search(struct address_t* node, char* alias) {
	if (node == NULL) return NULL;
	int cmp = strcmp(alias, node->alias);
	if (cmp == 0) return node;
	else if (cmp < 0) return search(node->leftChild, alias);
	else return search(node->rightChild, alias);
}

// Function to look up an address to alias
void lookup_address() {
	char search_alias[11];
	printf("Enter alias to find: ");
	scanf("%10s", search_alias);
	struct address_t* result = search(root, search_alias);
	if (result) {
		printf("%s: %d.%d.%d.%d\n", result->alias,
				result->octet[0], result->octet[1],
				result->octet[2], result->octet[3]);
	} else {
		printf("Error: Alias '%s' not found.\n", search_alias);
	}
}

// Function to update an existing address
void update_address() {
	char search_alias[11];
	printf("Enter alias to update: ");
	scanf("%10s", search_alias);
	struct address_t* result = search(root, search_alias);
	if (result) {
		printf("Current address: %d.%d.%d.%d\n",
				result->octet[0], result->octet[1],
				result->octet[2], result->octet[3]);
		printf("Enter new IPv4 address: ");
		if (scanf("%d.%d.%d.%d",
					&result->octet[0], &result->octet[1],
					&result->octet[2], &result->octet[3]) == 4) {
			printf("Address updated successfully!\n");
		} else {
			printf("Invalid address format!\n");
		}
	} else {
		printf("Error: Alias '%s' not found.\n", search_alias);
	}
}

// Function to find the node with minimum value in a subtree
struct address_t* minValueNode(struct address_t* node) {
	struct address_t* current = node;
	while (current && current->leftChild != NULL)
		current = current->leftChild;
	return current;
}

// Function to delete node
struct address_t* deleteNode(struct address_t* node, char* alias) {
	if (node == NULL) return node;
	int cmp = strcmp(alias, node->alias);
	if (cmp < 0) {
		node->leftChild = deleteNode(node->leftChild, alias);
	} else if (cmp > 0) {
		node->rightChild = deleteNode(node->rightChild, alias);
	} else {
		// Node with only one child or no child
		if (node->leftChild == NULL) {
			struct address_t* temp = node->rightChild;
			free(node);
			return temp;
		} else if (node->rightChild == NULL) {
			struct address_t* temp = node->leftChild;
			free(node);
			return temp;
		}

		// Node with two children: get inorder successor (smallest in right subtree)
		struct address_t* temp = minValueNode(node->rightChild);

		// Copy the successor's content to this node
		strcpy(node->alias, temp->alias);
		for (int i = 0; i < 4; i++) node->octet[i] = temp->octet[i];

		// Delete the inorder successor
		node->rightChild = deleteNode(node->rightChild, temp->alias);
	}
	return node;
}

// Function to delete an address/alias pair
void delete_address() {
	char search_alias[11];
	printf("Enter alias to delete: ");
	scanf("%10s", search_alias);

	if (search(root, search_alias)) {
		root = deleteNode(root, search_alias);
		printf("Alias '%s' deleted successfully!\n", search_alias);
	} else {
		printf("Error: Alias '%s' not found.\n", search_alias);
	}
}

// Function to inorder display
void inorder_display(struct address_t* node) {
	if (node != NULL) {
		inorder_display(node->leftChild);
		printf("%s %d.%d.%d.%d\n", node->alias,
				node->octet[0], node->octet[1],
				node->octet[2], node->octet[3]);
		inorder_display(node->rightChild);
	}
}

// Function to display all address/alias pairs
void display_list() {
	if (root == NULL) {
		printf("The tree is empty.\n");
		return;
	}
	printf("Address/Alias pairs in sorted order:\n");
	inorder_display(root);
}

// Function to inorder location search
void inorder_location_search(struct address_t* node, int loc1, int loc2, int *found) {
	if (node != NULL) {
		inorder_location_search(node->leftChild, loc1, loc2, found);
		if (node->octet[0] == loc1 && node->octet[1] == loc2) {
			printf("%s\n", node->alias);
			*found = 1;  // Set flag to indicate we found at least one alias
		}
		inorder_location_search(node->rightChild, loc1, loc2, found);
	}
}

// Function to display aliases for location
void display_aliases_for_location() {
	int loc1, loc2;
	printf("Enter location (two numbers 0-255, e.g., 131.250): ");
	if (scanf("%d.%d", &loc1, &loc2) != 2) {
		printf("Invalid location format!\n");
		// Clear input buffer
		while (getchar() != '\n');
		return;
	}

	// Validate the location numbers are within range
	if (loc1 < 0 || loc1 > 255 || loc2 < 0 || loc2 > 255) {
		printf("Error: Location numbers must be between 0 and 255\n");
		return;
	}

	printf("Aliases for location %d.%d:\n", loc1, loc2);

	// Add a flag to track if any aliases were found
	int found = 0;
	inorder_location_search(root, loc1, loc2, &found);

	if (!found) {
		printf("Error: No aliases found for location %d.%d\n", loc1, loc2);
	}
}

// Function to inorder save

void inorder_save(struct address_t* node, FILE* file) {
	if (node != NULL) {
		inorder_save(node->leftChild, file);
		fprintf(file, "%d.%d.%d.%d %s\n",
				node->octet[0], node->octet[1],
				node->octet[2], node->octet[3],
				node->alias);
		inorder_save(node->rightChild, file);
	}
}

// Function to save file

void save_to_file() {
	char filename[256];
	printf("Enter filename to save: ");
	scanf("%255s", filename);

	FILE *file = fopen(filename, "w");
	if (!file) {
		printf("Error: Cannot open file '%s' for writing.\n", filename);
		return;
	}

	inorder_save(root, file);
	fclose(file);
	printf("Data saved to '%s' successfully!\n", filename);
}

// Function to free_tree (Recursively frees all nodes in the BST (postorder traversal))
void free_tree(struct address_t* node) {
	if (node != NULL) {
		free_tree(node->leftChild);
		free_tree(node->rightChild);
		free(node);
	}
}

// Function to display menu and handle user input
void menu() {
	int choice;
	do {
		printf("\nMenu Options:\n");
		printf("1) Add address\n");
		printf("2) Look up address\n");
		printf("3) Update address\n");
		printf("4) Delete address\n");
		printf("5) Display list\n");
		printf("6) Display aliases for location\n");
		printf("7) Save to file\n");
		printf("8) Quit\n");
		printf("Enter your choice (1-8): ");

		if (scanf("%d", &choice) != 1) {
			printf("Invalid input. Please enter a number.\n");
			while (getchar() != '\n'); // Clear input buffer
			continue;
		}

		switch (choice) {
			case 1: add_address(); break;
			case 2: lookup_address(); break;
			case 3: update_address(); break;
			case 4: delete_address(); break;
			case 5: display_list(); break;
			case 6: display_aliases_for_location(); break;
			case 7: save_to_file(); break;
			case 8: printf("Goodbye!\n"); break;
			default: printf("Invalid choice. Please enter 1-8.\n");
		}
	} while (choice != 8);
}

// Main Function

int main() {
	load_file(); 
	menu(); 
	free_tree(root);
	return 0;
}




