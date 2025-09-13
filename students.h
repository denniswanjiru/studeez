#ifndef STUDENTS_H
#define STUDENTS_H

#include <stdio.h>

struct Student {
	int id;
	char name[50];
	int age;
	float gpa;
};

int add_student();
int list_students();
int delete_by_id();
int update_student_record();
int search_student();

#endif