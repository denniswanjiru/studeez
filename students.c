#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "students.h"
#include "view.h"

int get_last_id(FILE *fp) {
	struct Student s;
	int fs = fseek(fp, -sizeof(s), SEEK_END);
	fread(&s, sizeof(s), 1, fp);

	if(s.id && fs != -1) return s.id;
	return 0;	
}

int add_student() {
	struct Student s = collect_student_info();

	FILE *fp = fopen("students.dat", "ab");
	FILE *fpr = fopen("students.dat", "rb");

	int last_id = get_last_id(fpr);
	s.id = last_id+1;
	fclose(fpr);

	fwrite(&s, sizeof(struct Student), 1, fp);
	fclose(fp);

	printf("Student added successfully 🎉!!\n");
	return 0;
}

int list_students() {
	FILE *fp = fopen("students.dat", "rb");

	if(fp == NULL) {
		perror("Error opening file");
		return 1;
	}

	struct Student s;

	printf("\nID\t Name\t Age\t GPA\n");

	while (fread(&s, sizeof(struct Student), 1, fp) == 1) {
		printf("%d\t %s\t %d\t %.1f\n", s.id, s.name, s.age, s.gpa);
	}

	return 0;
}

int search_student() {
    char *endptr;
	FILE *fp = fopen("students.dat", "rb");

	if (fp == NULL)	{
		perror("Error opening file");
		return 1;
	}

	struct Student s;
	char* query = get_search_query();

	while(fread(&s, sizeof(s), 1, fp) == 1) {
		long id = strtol(query, &endptr, 10);  // base 10 conversion

		if (*endptr != '\0') {
			if(strcmp(s.name, query) == 0) {
				printf("\nID\t Name\t Age\t GPA\n");
				printf("%d\t %s\t %d\t %.1f\n", s.id, s.name, s.age, s.gpa);
				return 0;
			}
		} else {
			if(s.id == id) {
				printf("\nID\t Name\t Age\t GPA\n");
				printf("%d\t %s\t %d\t %.1f\n", s.id, s.name, s.age, s.gpa);
				return 0;
			}
		}
	}

	printf("Student not found!\n");
	return 0;
}

int delete_by_id() {
	int id = get_student_id();
	FILE *fp = fopen("students.dat", "rb");
	FILE *tfp = fopen("temp.dat", "wb");

	if (fp == NULL || tfp == NULL)	{
		perror("Error opening file");
		return 1;
	}

	struct Student s;

	while(fread(&s, sizeof(s), 1, fp) == 1) {
		if(s.id != id) {
			fwrite(&s, sizeof(s), 1, tfp);
		} else {
			printf("%s remove from students list!\n", s.name);
		}
	}

	fclose(fp);
	fclose(tfp);
	remove("students.dat");
	rename("temp.dat", "students.dat");

	return 0;
}

int update_student_record() {
	int id = get_student_id();

	struct Student cs;

	FILE *fp = fopen("students.dat", "rb+");

	if(fp == NULL) {
		perror("Error opening file: ");
		return 1;
	}

	while(fread(&cs, sizeof(cs), 1, fp) == 1) {
		if(cs.id == id) {
			update_student(&cs);
			fseek(fp, -sizeof(cs), SEEK_CUR);

			fwrite(&cs, sizeof(cs), 1, fp);
			fflush(fp); 
			break;
		}
	}


	printf("Student record updated successfully!");
	return 0;
}