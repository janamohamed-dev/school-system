#ifndef SCHOOL_H
#define SCHOOL_H

#include <string>

// Function prototypes
int read_positive(std::string message);
int read_choice();
std::string** create_names(int num_of_classes, int num_of_students);
void read_names(std::string** names, int num_of_classes, int num_of_students);
void delete_names(std::string** names, int num_of_classes);
void print_line(int width);
void display_table(std::string** names, int num_of_classes, int num_of_students);
void add_classes(std::string**& names, int& num_of_classes, int num_of_students, int count_to_add);
void add_students(std::string** names, int num_of_classes, int& num_of_students, int count_to_add);
void reduce_classes(std::string**& names, int& num_of_classes, int count_to_remove);
void reduce_students(std::string** names, int num_of_classes, int& num_of_students, int count_to_remove);
bool confirm_action(std::string message);
void menu(std::string**& names, int& num_of_classes, int& num_of_students);

#endif
