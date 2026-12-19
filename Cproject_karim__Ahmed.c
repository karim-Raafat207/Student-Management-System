#include <stdio.h>
#include <stdlib.h>

/* Define a structure to store student information */
struct student
{
	int id;                  // Student ID
	char name[50];           // Student Name
	int age;                 // Student Age
	float gpa;               // Student GPA
};

/* Define a structure to represent a node in the linked list */
struct node
{
	struct student data;        // Student data stored in this node
	struct node *next;          // Pointer to the next node in the list
};

/* Global pointer to the head of the linked list */
struct node *head = NULL;

/* Function addStudent to add new a student in the linked list
 * The function takes ptr (pointer to a student structure containing the new student's data)
 * The function return nothing */
void addStudent(const struct student *const ptr)
{
	// local pointer to move in the linked list
	struct node *current = head;

	// loop on the linked list
	while(current != NULL)
	{
		// condition to check if student ID already exits
		if(current->data.id == ptr->id)
		{
			printf("The ID: %d already reserved\n",ptr->id);
			return;   // End the function
		}
		// move the pointer to the next node
		current = current->next;
	}

    // Allocate memory for the new node
	struct node *link = (struct node*) malloc(sizeof(struct node));

	// check if memory allocation was successful
	if(link == NULL)
	{
		printf("Memory allocation failed\n");
		return; // End the function
	}

	// Copy student data to the new node and initialize next pointer
	link->data = *ptr;
	link->next = NULL;

	// If list is empty, make the new node the head
	if(head==NULL)
	{
		head = link;
		return; // End the function
	}
	// traverse to the end of the list and append the new node
	current = head;
	while(current->next != NULL)
	{
		// move the pointer to the next node
		current = current->next;
	}
	// append the new node at the end of the list
	current->next = link;
}

/* Function to display all students in the linked list
 * The function takes nothing and return nothing  */
void displayStudents(void)
{
	// check if list is empty
	if(head==NULL)
	{
		printf("No student details present in the linked list\n");
		return; // End the function
	}
	// local pointer to move in the linked list
	struct node *current = head;

	// loop to traverse the list and print each student's information
	while(current != NULL)
	{
		printf("[ ID: %d, Name: %s, Age: %d, GPA: %.2f ]\n",
				current->data.id,
				current->data.name,
				current->data.age,
				current->data.gpa);
		// move the pointer to the next node
		current = current->next;
	}
}

/* Function to searches for a student by their ID and displays their information
 * The function takes id (the student ID to search for) and return nothing*/
void searchStudentByID(int id)
{
	// local pointer to move in the linked list
	struct node *current = head;

	// Traverse the list looking for the matching ID
	while(current != NULL)
	{
		// Check if ID exists
		if(current->data.id == id)
		{
			// Student found - display their information
			printf("[ ID: %d, Name: %s, Age: %d, GPA: %.2f ]\n",
					current->data.id,
					current->data.name,
					current->data.age,
					current->data.gpa);

			return; // End the function
		}
		// move the pointer to the next node
		current = current->next;
	}
	// ID not found
	printf("Student with ID %d not found\n",id);
}

/* The function Updates an existing student's information (except ID)
 * The function takes id (the student ID to update) and return nothing */
void updateStudent(int id)
{
	// local pointer to move in the linked list
	struct node *current = head;
	// Search for the student with the given ID
	while(current != NULL)
	{
		if(current->data.id == id)
		{
			// Student found - get new information from user
			printf("Enter new details for the student with ID %d\n",id);

			printf("Enter new name: ");
			fflush(stdout);  // Ensure prompt is displayed
			scanf("%s",current->data.name);

			printf("Enter new age: ");
			fflush(stdout);
			scanf("%d",&current->data.age);

			printf("Enter new GPA: ");
			fflush(stdout);
			scanf("%f",&current->data.gpa);

			printf("Student details updated successfully.\n");
			return; // End the function
		}
		// move the pointer to the next node
		current = current->next;
	}
	// Student not found
	printf("Student with ID %d not found\n",id);
}

/* The function calculates and returns the average GPA of all students
 * The function takes nothing
 * The function returns float (the average GPA), or 0.0 if no students exist */
float calculateAverageGPA(void)
{
	float total_gpa = 0.0 ;
	int student_count = 0;

	// Return 0.0 if list is empty
	if(head==NULL)
	{
		return 0.0; // End the function
	}
	// local pointer to move in the linked list
	struct node *current = head;
	// Traverse the list and sum all GPAs
	while (current != NULL)
	{
		total_gpa += current->data.gpa;
		student_count++;
		current = current->next;
	}
	// Return the average
	return total_gpa/student_count;
}

/* The function finds and displays the student with the highest GPA
 * The function takes nothing and return nothing */
void searchHighestGPA(void)
{
	// local pointer to move in the linked list
	struct node *current = head;
	// local pointer to point the node with highest GPA in the linked list
	struct node *highest_gpa = NULL;

	// Check if list is empty
	if(head==NULL)
	{
		printf("No student in the system\n");
		return; // End the function
	}
	// Initialize highest_gpa to the first student
	highest_gpa = current;
	// Traverse the list to find the student with highest GPA
	while (current != NULL)
	{
		if(highest_gpa->data.gpa < current->data.gpa)
		{
			highest_gpa = current;
		}
		// move the pointer to the next node
		current = current->next;
	}
	// Display the student with highest GPA
	printf("Student with the highest GPA\n");
	printf("[ ID: %d, Name: %s, Age: %d, GPA: %.2f ]\n",
			highest_gpa->data.id,
			highest_gpa->data.name,
			highest_gpa->data.age,
			highest_gpa->data.gpa);
}

/* The function deletes a student from the linked list by ID
 *  The function takes id (the student ID to delete) and return nothing*/
void deleteStudent(int id)
{
	// local pointer to move in the linked list
	struct node *current = head;
	// local pointer to point the node to be deleted in the linked list
	struct node * delete_node = NULL;

	// Check if list is empty
	if(head==NULL)
	{
		printf("student with ID: %d is not found\n",id);
		return;
	}

	// Special case: deleting the first node (head)
	if(head->data.id == id)
	{
		delete_node = head;

		head = head->next; // Update head to point to next node

		free(delete_node); // Free memory
		printf("Student with ID: %d deleted successfully\n",id);
		return;
	}
	// Search for the node to delete (looking at next node's ID)
	while(current != NULL && current->next != NULL)
	{
		if(current->next->data.id == id)
		{
			delete_node = current->next; // Node to delete
			current->next = delete_node->next; // Skip over the node to delete
			free(delete_node); // Free memory
			printf("Student with ID: %d deleted successfully\n",id);
			return; // End the function
		}
		// move the pointer to the next node
		current = current->next;
	}

	// Student not found
	printf("student with ID: %d is not found\n",id);
}

/* The function main program loop - displays menu and handles user input
 * Returns: 0 on successful program termination */
int main(void)
{
	int choice, id;
	float avg_gpa;
	struct student new_student;

	// Main program loop
	for(;;)
	{
		// Display menu options
		printf("----------------------------------------------------------------------\n");
		printf("1. Add Student\n");
		printf("2. Display Students\n");
		printf("3. Search Student by ID\n");
		printf("4. Update Student Information\n");
		printf("5. Delete Student\n");
		printf("6. Calculate Average GPA\n");
		printf("7. Search for Student with Highest GPA\n");
		printf("8. Exit\n");

		printf("Enter choice: ");
		fflush(stdout); // Ensure prompt is displayed immediately
		scanf("%d",&choice);

		// Process user's menu choice
		switch(choice) {
		case 1:
			// Add a new student
			printf("Enter student ID: ");
			fflush(stdout);
			scanf("%d",&new_student.id);

			printf("Enter student name: ");
			fflush(stdout);
			scanf("%s",new_student.name);

			printf("Enter student age: ");
			fflush(stdout);
			scanf("%d",&new_student.age);

			printf("Enter student GPA: ");
			fflush(stdout);
			scanf("%f",&new_student.gpa);

			addStudent(&new_student);
			break;

		case 2:
			// Display all students
			displayStudents();
			break;

		case 3:
			// Search for a student by ID
			printf("Enter student ID to search: ");
			fflush(stdout);
			scanf("%d",&id);

			searchStudentByID(id);
			break;

		case 4:
			// Update student information
			printf("Enter student ID to update it's information: ");
			fflush(stdout);
			scanf("%d",&id);

			updateStudent(id);
			break;

		case 5:
			// Delete a student
			printf("Enter student ID to delete it's data: ");
			fflush(stdout);
			scanf("%d",&id);

			deleteStudent(id);
			break;

		case 6:
			// Calculate and display average GPA
			avg_gpa = calculateAverageGPA();

			if (avg_gpa == 0.0)
			{
				printf("No students in the system.\n");
			}
			else
			{
				printf("Average GPA = %f\n",avg_gpa);
			}
			break;

		case 7:
			// Find and display student with highest GPA
			searchHighestGPA();
			break;

		case 8:
			// Exit the program
			printf("the program has ended\n");
			return 0;

		default:
			// Handle invalid menu choices
			printf("Invalid choice!");
		}
	}
}
