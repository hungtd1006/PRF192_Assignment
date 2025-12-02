#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

typedef struct {
	char rollNumber [100]; // key
	char firstName [100];
	char lastName [100];
	int gender;
	float score;
} student;

student *list = NULL; // con trỏ trỏ đến đầu danh sách sinh viên
int no = 0; // number of students

int maxLen_rollNumber = 10;
int maxLen_fullName = 8;

int menu () {
	printf ("\n");
	printf ("FUNCTION MENU");
	printf ("\n");
	printf ("1. Add student");
	printf ("\n");
	printf ("2. Edit student's scores");
	printf ("\n");
	printf ("3. Edit student's information");
	printf ("\n");
	printf ("4. Delete student");
	printf ("\n");
	printf ("5. Arrange the students' scores in descending order");
	printf ("\n");
	printf ("6. Arrange the students' name in ascending order");
	printf ("\n");
	printf ("7. Report data");
	printf ("\n");
	printf ("8. View student's information");
	printf ("\n");
	printf ("9. Report data by scores");
	printf ("\n");
	printf ("10. Report average scores, max scores, min scores");
	printf ("\n");
	printf ("Any other key to exit");
	printf ("\n");
	printf ("\n");
	printf ("Enter a function: ");
	int number;
	scanf ("%d", &number);
	return number;
}

// Arrange score in descending order // used for functions 5
int compareByScore (const void *a, const void *b) {
    student *s1 = (student *)a;
    student *s2 = (student *)b;

    if (s1 -> score < s2 -> score){
		return 1;
	}
    if (s1 -> score > s2 -> score) {
		return -1;
	}
    return 0;
}

// Arrange score in descending order // used for functions 6
int compareByName (const void *a, const void *b) {
    student *s1 = (student *) a;
    student *s2 = (student *) b;
    int cmp = strcmp(s1->lastName, s2->lastName);
    if (cmp != 0) {
        return cmp;
    }
    return strcmp(s1->firstName, s2->firstName);
}

// Add student // Completed
void function1 (){
	int n;
	while (1) {
		printf ("\n");
		printf ("Enter 1 to add, 0 to exit: ");
		scanf ("%d", &n);
		
		if (n == 1){
			student temp; // temporary student
			
			// Enter roll number
			while (1){
				printf ("Enter roll number: ");
				scanf ("%s", temp.rollNumber);
				
				// duplicate check
				int i;
				for (i = 0; i < no; i ++){
					if (strcmp (temp.rollNumber, list[i].rollNumber) == 0){
						printf ("\n");
						printf ("Student %s already exists. Please enter again", temp.rollNumber);
						printf ("\n");
						break;
					}
				}
				if (i == no){
					break;
				}
			}
			
			// Enter last name
			fflush (stdin);
			printf ("Enter last name: ");
			gets (temp.lastName);
			
			// Enter first name
			printf ("Enter first name: ");
			scanf ("%s", temp.firstName);
			fflush (stdin);
			
			// Enter gender
			while (1){	
				printf ("Gender");
				printf ("\n");
				printf ("Enter 1 for female, 0 for male: ");
				scanf ("%d", &temp.gender);
				if (temp.gender == 1 || temp.gender == 0){
					break;
				} else {
					printf ("Invalid input. Please try again");
					printf ("\n");
				}
			}
			
			// Enter score
			while (1){
				printf ("Enter score: ");
				scanf ("%f", &temp.score);
				if (temp.score >= 0 && temp.score <= 10){
					break;
				} else {
					printf ("Invalid input. Please try again");
					printf ("\n");
				}
			}
			printf ("Student added successfully");
			printf ("\n");
			
			// Add student
			student *newList = realloc(list, (no + 1) * sizeof(student));
			list = newList;
			
			// To use in function7 // start;
			if (strlen (temp.rollNumber) > maxLen_rollNumber){
				maxLen_rollNumber = strlen (temp.rollNumber);
			}
			if (strlen (temp.lastName) + strlen (temp.firstName) + 1 > maxLen_fullName){
				maxLen_fullName = strlen (temp.lastName) + strlen (temp.firstName) + 1;
			}
			// To use in function7 // stop;
			
			int pos = 0;
			while (pos < no && strcmp (list[pos].rollNumber, temp.rollNumber) < 0){
				pos ++;
			}
			int i;
			for (i = no; i > pos; i --){
				list [i] = list [i - 1]; 
			}
			list[pos] = temp;
			no ++;
		} else if (n == 0) {
			break;
		} else {
			printf ("Invalid. Please try again");
		}
	}
}

// Update student's scores // Completed
void function2 (){
	printf ("\n");
	printf ("Enter student's roll number to update the score: ");
	char input[100];
	scanf ("%s", input);
	int i = 0;
	int j = no - 1;
	while (i < j){
		int m = (i + j) / 2;
		if (strcmp (input, list[m].rollNumber) > 0){
			i = m + 1;
		} else {
			j = m;
		}
	}
	if (strcmp (input, list[i].rollNumber) == 0){
		while (1){
			printf ("Enter score: ");
			scanf ("%f", &list[i].score);
			if (list[i].score >= 0 && list[i].score <= 10){
				printf ("Updated successfully");
				printf ("\n");
				break;
			} else {
				printf ("Invalid input. Please try again");
				printf ("\n");
			}
		}
	} else {
		printf ("Student not found.");
		printf ("\n");
	}
}

// Edit student's information // Completed
void function3 (){
	printf ("\n");
	printf ("Enter student's roll number to update information: ");
	char input[100];
	scanf ("%s", input);
	int i = 0;
	int j = no - 1;
	while (i < j){
		int m = (i + j) / 2;
		if (strcmp (input, list[m].rollNumber) > 0){
			i = m + 1;
		} else {
			j = m;
		}
	}
	if (strcmp (input, list[i].rollNumber) == 0){
		while (1){
			printf ("\n");
			printf ("INFORMATION");
			printf ("\n");
			printf ("1. Last name");
			printf ("\n");
			printf ("2. First name");
			printf ("\n");
			printf ("3. Gender");
			printf ("\n");
			int n;
			printf ("\n");
			printf ("Information to update: ");
			scanf ("%d", &n);
			if (n >= 1 && n <= 3){
				while (1){
					if (n == 1){ // Last name
						printf ("Enter last name: ");
						fflush (stdin);
						gets (list[i].lastName);
						printf ("Update successfully.");
						printf ("\n");
					} else if (n == 2){ // First name
						printf ("Enter first name: ");
						fflush (stdin);
						gets (list[i].firstName);
						printf ("Update successfully.");
						printf ("\n");
					} else if (n == 3){ // Gender
						while (1){
							printf ("Enter 1 for female, 0 for male: ");
							scanf ("%d", &list[i].gender);
							if (list[i].gender == 0 || list[i].gender == 1){
								printf ("Update successfully.");
								printf ("\n");
								break;
							} else {
								printf ("Invalid input. Please try again!");
								printf ("\n");
							}
						}
					}
					break;
				}
				break;
			} else { 
				printf ("\n");
				printf ("Your input is invalid input. Please try again");
			}	
		}
	} else {
		printf ("Not found the student.");
		printf ("\n");
	}
}

// Delete student // Completed
void function4 (){
	printf ("\n");
	printf ("Enter the student's roll number to delete: ");
	char input[100];
	scanf ("%s", input);
	int i = 0;
	int j = no - 1;
	while (i < j){
		int m = (i + j) / 2;
		if (strcmp (input, list[m].rollNumber) > 0){
			i = m + 1;
		} else {
			j = m;
		}
	}
	if (strcmp (input, list[i].rollNumber) == 0){
		printf ("Please check the student's information before deleting.");
		printf ("\n");
		printf ("Fullname: %s %s", list[i].lastName, list[i].firstName);
		printf ("\n");printf ("Gender: ");if (list[i].gender == 1){
			printf ("Female");
		} else {
			printf ("Male");
		}
		printf ("\n");
		printf ("Score %.2f", list[i].score);
		printf ("\n");
		while (1){
			printf ("Enter 1 to delete, 0 to stop: ");
			int n;
			scanf ("%d", &n);
			if (n == 1){
				int j;
				for (j = i + 1; j < no; j ++){
					list[j - 1] = list[j]; 
				}
				no --;
				printf ("Deleted successfully");
				printf ("\n");
				break;
			} else if (n == 0){
				printf ("Deletion canceled");
				printf ("\n");
				break;
			} else {
				printf ("Your input is invalid input. Please try again");
				printf ("\n");
			}
		}
	} else {
		printf ("Not found the student.");
		printf ("\n");
	}
}

// Arrange the students' scores in descending order // Completed
void function5 (){
	if (no == 0) {
        printf("There are no students.");
        printf ("\n");
    } else {
    	student temp_data[no];
    	memcpy (temp_data, list, sizeof(student) * no);
    	qsort(temp_data, no, sizeof(student), compareByScore);
    	printf ("\n");
    	printf ("-----   Data report   -----");
		printf ("\n");
		
		int maxLen_no = log10 (no + 1) + 1;
		if (maxLen_no < 2){
			maxLen_no = 2;
		}
		
		// Header
		printf ("%-*s", maxLen_no + 2, "No");
        printf ("%-*s", maxLen_rollNumber + 2, "Rollnumber");
        printf ("%-*s", maxLen_fullName + 2, "Full name");
        printf ("%-8s", "Gender");
		printf ("%5s", "Score");
		printf ("\n");
		
		// Data
		int i;
		int j = 1;
		for (i = 0; i < no; i ++){
			printf ("%-*d", maxLen_no + 2, j);
			j ++;
	        printf ("%-*s", maxLen_rollNumber + 2, temp_data[i].rollNumber);
	        char temp[201] = "";
	        strcpy(temp, temp_data[i].lastName);
	        strcat (temp, " ");
	        strcat (temp, temp_data[i].firstName);
	        printf ("%-*s", maxLen_fullName + 2, temp);
	        if (temp_data[i].gender == 1){
				printf ("%-8s", "Female");
			} else {
				printf ("%-8s", "Male");
			}
	        printf ("%*.*f", 5, 2, temp_data[i].score);
			printf ("\n");
		}
	}
}

// Arrange the students' name in ascending order // Completed
void function6 (){
	if (no == 0) {
        printf("There are no students.");
        printf ("\n");
    } else {
    	student temp_data[no];
    	memcpy (temp_data, list, sizeof(student) * no);
    	qsort(temp_data, no, sizeof(student), compareByName);
    	printf ("\n");
    	printf ("-----   Data report   -----");
		printf ("\n");
		
		int maxLen_no = log10 (no + 1) + 1;
		if (maxLen_no < 2){
			maxLen_no = 2;
		}
		
		// Header
		printf ("%-*s", maxLen_no + 2, "No");
        printf ("%-*s", maxLen_rollNumber + 2, "Rollnumber");
        printf ("%-*s", maxLen_fullName + 2, "Full name");
        printf ("%-8s", "Gender");
		printf ("%5s", "Score");
		printf ("\n");
		
		// Data
		int i;
		int j = 1;
		for (i = 0; i < no; i ++){
			printf ("%-*d", maxLen_no + 2, j);
			j ++;
	        printf ("%-*s", maxLen_rollNumber + 2, temp_data[i].rollNumber);
	        char temp[201] = "";
	        strcpy(temp, temp_data[i].lastName);
	        strcat (temp, " ");
	        strcat (temp, temp_data[i].firstName);
	        printf ("%-*s", maxLen_fullName + 2, temp);
	        if (temp_data[i].gender == 1){
				printf ("%-8s", "Female");
			} else {
				printf ("%-8s", "Male");
			}
	        printf ("%*.*f", 5, 2, temp_data[i].score);
			printf ("\n");
		}
	}
}

// Report data // Completed
void function7 (){
	printf ("\n");
	if (no == 0){
		printf ("There are no students");
		printf ("\n");
	} else {
		printf ("-----   Student Report   -----");
		printf ("\n");
		
		int maxLen_no = log10 (no + 1) + 1;
		if (maxLen_no < 2){
			maxLen_no = 2;
		}
		
		// Header
		printf ("%-*s", maxLen_no + 2, "No");
        printf ("%-*s", maxLen_rollNumber + 2, "Rollnumber");
        printf ("%-*s", maxLen_fullName + 2, "Full name");
        printf ("%-8s", "Gender");
		printf ("%5s", "Score");
		printf ("\n");
		
		// Data
		int i;
		for (i = 0; i < no; i ++){
			printf ("%-*d", maxLen_no + 2, i + 1);
	        printf ("%-*s", maxLen_rollNumber + 2, list[i].rollNumber);
	        char temp[201] = "";
	        strcpy (temp, list[i].lastName);
	        strcat (temp, " ");
	        strcat (temp, list[i].firstName);
	        printf ("%-*s", maxLen_fullName + 2, temp);
	        if (list[i].gender == 1){
				printf ("%-8s", "Female");
			} else {
				printf ("%-8s", "Male");
			}
	        printf ("%*.*f", 5, 2, list[i].score);
			printf ("\n");
		}
	}
}

// View student's information // Completed
void function8 (){
	printf ("\n");
	printf ("Enter student's roll number: ");
	char input[100];
	scanf ("%s", input);
	int i = 0;
	int j = no - 1;
	while (i < j){
		int m = (i + j) / 2;
		if (strcmp (input, list[m].rollNumber) > 0){
			i = m + 1;
		} else {
			j = m;
		}
	}
	if (strcmp (input, list[i].rollNumber) == 0){
		printf ("Fullname: %s %s", list[i].lastName, list[i].firstName);
		printf ("\n");
		printf ("Gender: ");
		if (list[i].gender == 1){
			printf ("Female");
		} else {
			printf ("Male");
		}
		printf ("\n");
		printf ("Score %.2f", list[i].score);
		printf ("\n");
	} else {
		printf ("Student not found.");
		printf ("\n");
	}
}

// Report data by scores // Completed
void function9 (){
	printf ("\n");
	printf ("Enter a range of score to search");
	printf ("\n");
	float score_min;
	printf ("Lowest: ");
	scanf ("%f", &score_min);
	printf ("Highest: ");
	float score_max;
	scanf ("%f", &score_max);
	
	int i;
	for (i = 0; i < no; i ++){
		if (list[i].score >= score_min && list[i].score <= score_max){
			printf ("\n");
			printf ("-----   Students with scores between %.2f and %.2f -----", score_min, score_max);
			printf ("\n");
			break;
		}
	}
	if (i == no){
		printf ("No students have scores between %.2f and %.2f", score_min, score_max);
		printf ("\n");
	} else {
		int j;
		int maxLen_no = log10 (no + 1) + 1;
		if (maxLen_no < 2){
			maxLen_no = 2;
		}
		// Header
		printf ("%-*s", maxLen_no + 2, "No");
       	printf ("%-*s", maxLen_rollNumber + 2, "Rollnumber");
        printf ("%-*s", maxLen_fullName + 2, "Fullname");
        printf ("%-8s", "Gender");
		printf ("%5s", "Score");
		printf ("\n");
		
		//Data
		int count = 1;
		for (j = i; j < no; j ++){
			if (list[j].score >= score_min && list[j].score <= score_max){
				printf ("%-*d", maxLen_no + 2, count);
				count ++;
				printf ("%-*s", maxLen_rollNumber + 2, list[j].rollNumber);
				char temp[201] = "";
	        	strcpy (temp, list[j].lastName);
	        	strcat (temp, " ");
	        	strcat (temp, list[j].firstName);
	        	printf ("%-*s", maxLen_fullName + 2, temp);
	        	if (list[j].gender == 1){
					printf ("%-8s", "Female");
				} else {
					printf ("%-8s", "Male");
				}
	        	printf ("%*.*f", 5, 2, list[j].score);
				printf ("\n");
			}
		}
	}
}

// Report average scores, max scores, min scores // Completed
void function10 (){
	if (no == 0){
		printf ("\n");
		printf ("There are no students");
		printf ("\n");
	} else {
		float average = 0.0;
		float sum = list[0].score;
		float max = list[0].score;
		float min = list[0].score;
		int i;
		for (i = 1; i < no; i ++){
			sum += list[i].score;
			if (list[i].score > max){
				max = list[i].score;
			}
			if (list[i].score < min){
				min = list[i].score;
			}
		}
		printf ("\n");
		average = sum / no;
		printf ("Average score: %.2f", average);
		printf ("\n");
		printf ("Max score: %.2f", max);
		printf ("\n");
		printf ("Min score: %.2f", min);
		printf ("\n");
	}
}

int main () {
	int choice;
	do {
		choice = menu ();
		switch (choice) {
			case 1:
				function1 ();
				break;
			case 2:
				function2 ();
				break;
			case 3:
				function3 ();
				break;
			case 4:
				function4 ();
				break;
			case 5:
				function5 ();
				break;
			case 6:
				function6 ();
				break;
			case 7:
				function7 ();
				break;
			case 8:
				function8 ();
				break;
			case 9:
				function9 ();
				break;
			case 10:
				function10 ();
				break;
			default:
				printf ("\n");
				printf ("Goodbye!");
		}
	} while (choice >= 1 && choice <= 10);
	return 0;
}