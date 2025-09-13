#include <stdio.h>
#include "view.h"
#include "students.h"

void triage(int choice) {
	switch (choice)	{
		case 1:
			add_student();
			break;

		case 2:
			list_students();
			break;

		case 3:
			search_student();
			break;

		case 4:
			update_student_record();
			break;

		case 5:
			delete_by_id();
			break;

		default : break;
	}
}

int main() {
	int choice;

	show_menu();
	scanf("%d", &choice);
	triage(choice);	

	return 0;
}