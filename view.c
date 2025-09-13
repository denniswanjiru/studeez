#include <stdio.h>
#include "view.h"
#include "students.h"

void show_menu() {
	printf("==== Students Management System ====\n");
	printf("1. Add Student\n");
	printf("2. List Students\n");
	printf("3. Search Student\n");
	printf("4. Update Student\n");
	printf("5. Delete Student\n");
	printf("6. Save & Exit\n");
	printf("Enter choice: ");
}

struct Student collect_student_info() {
	struct Student s;

	printf("Student Name: ");
	scanf("%s", s.name);
	printf("Student Age: ");
	scanf("%d", &s.age);
	printf("Student GPA: ");
	scanf("%f", &s.gpa);

	return s;
}

int get_student_id() {
	int id;

	printf("Student ID: ");
	scanf("%d", &id);
	printf("id *: %d\n", id);

	return id;
}

int update_student(struct Student *s) {
	int option;

	printf("Which property would you like to update?\n");
	printf("1. Name\n");
	printf("2. Age\n");
	printf("3. GPA\n");
	printf("Enter your choice: ");
	scanf("%d", &option);

	switch(option) {
		case 1:
			printf("New Name: ");
			scanf("%s", s->name);
			break;
		case 2:
			printf("New Age: ");
			scanf("%d", &s->age);
			break;
		case 3:
			printf("New GPA: ");
			scanf("%f", &s->gpa);
			break;
		default:
			printf("Invalid Option\n");
			break;
	}

	return 0;
}

char* get_search_query() {
	static char query[50];
	printf("Seach by student id or name: ");
	scanf("%49s", query);

	return query;
}