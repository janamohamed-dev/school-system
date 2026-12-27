#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
using namespace std;

// Function prototypes
int read_positive(string message);
int read_choice();
string** create_names(int num_of_classes, int num_of_students);
void read_names(string** names, int num_of_classes, int num_of_students);
void delete_names(string** names, int num_of_classes);
void print_line(int width);
void display_table(string** names, int num_of_classes, int num_of_students);
void add_classes(string**& names, int& num_of_classes, int num_of_students, int count_to_add);
void add_students(string** names, int num_of_classes, int& num_of_students, int count_to_add);
void reduce_classes(string**& names, int& num_of_classes, int count_to_remove);
void reduce_students(string** names, int num_of_classes, int& num_of_students, int count_to_remove);
bool confirm_action(string message);
void menu(string**& names, int& num_of_classes, int& num_of_students);

// Read a positive integer
int read_positive(string message) {
    int number;

    while (true) {
        cout << message;
        cin >> number;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
        }
        else if (number < 1) {
            cout << "Invalid value. Enter 1 or more.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return number;
        }
    }
}

// Read menu choice
int read_choice() {
    int choice;

    while (true) {
        cout << "\nYour choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number from 1 to 5.\n";
        }
        else if (choice < 1 || choice > 5) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Choose between 1 and 5.\n";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
    }
}

// Create dynamic 2D array
string** create_names(int num_of_classes, int num_of_students) {
    string** names = new string*[num_of_classes];

    for (int i = 0; i < num_of_classes; i++) {
        names[i] = new string[num_of_students];
    }

    return names;
}

// Read student names
void read_names(string** names, int num_of_classes, int num_of_students) {
    for (int i = 0; i < num_of_classes; i++) {
        for (int j = 0; j < num_of_students; j++) {
            cout << "Enter student " << j + 1
                 << " name in class " << i + 1 << ": ";

            getline(cin, names[i][j]);
        }
    }
}

// Delete dynamic 2D array
void delete_names(string** names, int num_of_classes) {
    for (int i = 0; i < num_of_classes; i++) {
        delete[] names[i];
    }

    delete[] names;
}

// Print separator line
void print_line(int width) {
    cout << setfill('-') << setw(width) << "" << setfill(' ') << endl;
}

// Display students table
void display_table(string** names, int num_of_classes, int num_of_students) {
    const int width = 40;

    print_line(width);
    cout << "          CLASS AND STUDENTS LIST\n";
    print_line(width);

    for (int i = 0; i < num_of_classes; i++) {
        cout << "\nClass " << i + 1 << ":\n";

        for (int j = 0; j < num_of_students; j++) {
            cout << right << setw(4) << j + 1 << ". "
                 << left << names[i][j] << endl;
        }

        print_line(width);
    }
}

// Confirm an operation
bool confirm_action(string message) {
    char answer;

    cout << message << " (y/n): ";
    cin >> answer;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return answer == 'y' || answer == 'Y';
}

// Add new classes
void add_classes(string**& names, int& num_of_classes,
                 int num_of_students, int count_to_add) {

    string** new_names = new string*[num_of_classes + count_to_add];

    for (int i = 0; i < num_of_classes; i++) {
        new_names[i] = names[i];
    }

    for (int i = num_of_classes; i < num_of_classes + count_to_add; i++) {
        new_names[i] = new string[num_of_students];
    }

    delete[] names;
    names = new_names;

    for (int i = num_of_classes; i < num_of_classes + count_to_add; i++) {
        for (int j = 0; j < num_of_students; j++) {
            cout << "Enter student " << j + 1
                 << " name in class " << i + 1 << ": ";

            getline(cin, names[i][j]);
        }
    }

    num_of_classes += count_to_add;

    cout << "\nClasses added successfully!\n";
}

// Add new students to every class
void add_students(string** names, int num_of_classes,
                  int& num_of_students, int count_to_add) {

    int new_size = num_of_students + count_to_add;

    for (int i = 0; i < num_of_classes; i++) {
        string* new_students = new string[new_size];

        for (int j = 0; j < num_of_students; j++) {
            new_students[j] = names[i][j];
        }

        delete[] names[i];
        names[i] = new_students;

        for (int j = num_of_students; j < new_size; j++) {
            cout << "Enter student " << j + 1
                 << " name in class " << i + 1 << ": ";

            getline(cin, names[i][j]);
        }
    }

    num_of_students = new_size;

    cout << "\nStudents added successfully!\n";
}

// Remove classes
void reduce_classes(string**& names, int& num_of_classes,
                    int count_to_remove) {

    int new_count = num_of_classes - count_to_remove;
    string** new_names = new string*[new_count];

    for (int i = 0; i < new_count; i++) {
        new_names[i] = names[i];
    }

    for (int i = new_count; i < num_of_classes; i++) {
        delete[] names[i];
    }

    delete[] names;
    names = new_names;
    num_of_classes = new_count;

    cout << "\nClasses removed successfully!\n";
}

// Remove students from every class
void reduce_students(string** names, int num_of_classes,
                     int& num_of_students, int count_to_remove) {

    int new_size = num_of_students - count_to_remove;

    for (int i = 0; i < num_of_classes; i++) {
        string* new_students = new string[new_size];

        for (int j = 0; j < new_size; j++) {
            new_students[j] = names[i][j];
        }

        delete[] names[i];
        names[i] = new_students;
    }

    num_of_students = new_size;

    cout << "\nStudents removed successfully!\n";
}

// Main menu
void menu(string**& names, int& num_of_classes, int& num_of_students) {
    int choice;

    do {
        display_table(names, num_of_classes, num_of_students);

        cout << "\n========== MENU ==========\n";
        cout << "1) Add classes\n";
        cout << "2) Add students\n";
        cout << "3) Remove classes\n";
        cout << "4) Remove students\n";
        cout << "5) Exit\n";

        choice = read_choice();

        if (choice == 1) {
            int count = read_positive("How many classes to add? ");

            add_classes(names, num_of_classes, num_of_students, count);
        }

        else if (choice == 2) {
            int count = read_positive("How many students to add per class? ");

            add_students(names, num_of_classes, num_of_students, count);
        }

        else if (choice == 3) {
            int count = read_positive("How many classes to remove? ");

            if (count >= num_of_classes) {
                cout << "You must keep at least one class.\n";
            }
            else if (confirm_action("Are you sure you want to remove these classes?")) {
                reduce_classes(names, num_of_classes, count);
            }
            else {
                cout << "Operation cancelled.\n";
            }
        }

        else if (choice == 4) {
            int count = read_positive("How many students to remove per class? ");

            if (count >= num_of_students) {
                cout << "You must keep at least one student per class.\n";
            }
            else if (confirm_action("Are you sure you want to remove these students?")) {
                reduce_students(names, num_of_classes, num_of_students, count);
            }
            else {
                cout << "Operation cancelled.\n";
            }
        }

    } while (choice != 5);

    cout << "\nThank you for using the program!\n";
}

// Main function
int main() {
    int num_of_classes;
    int num_of_students;

    num_of_classes = read_positive("Enter the number of classes: ");
    num_of_students = read_positive("Enter the number of students per class: ");

    string** names = create_names(num_of_classes, num_of_students);

    read_names(names, num_of_classes, num_of_students);

    menu(names, num_of_classes, num_of_students);

    delete_names(names, num_of_classes);

    return 0;
}
