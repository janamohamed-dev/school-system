#include "school.h"

// Main function
int main() {
    int num_of_classes;
    int num_of_students;

    num_of_classes = read_positive("Enter the number of classes: ");
    num_of_students = read_positive("Enter the number of students per class: ");

    std::string** names = create_names(num_of_classes, num_of_students);

    read_names(names, num_of_classes, num_of_students);

    menu(names, num_of_classes, num_of_students);

    delete_names(names, num_of_classes);

    return 0;
}
