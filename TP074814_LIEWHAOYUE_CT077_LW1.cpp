// to compile file, paste "g++ -std=c++11 -o assignment LiewHaoYue_TP074814.cpp" in terminal
// to run file, paste ".\assignment" in terminal

#include <iostream> //to print
#include <fstream> //to read csv files
#include <sstream> //split text
#include <chrono> //measure time
using namespace std;

char sort_direction = 'A'; //default sort direction is ascending

struct Student{ //create student attributes
    char student_id[12];
    char full_name[100];
    char programme_code[10];
    int year_of_study;
    double cgpa;
    char contact_number[16];
};

const int maximum_size = 30150; //maximum size of student students
Student student_data[maximum_size]; //create an array can hold 30150 students with attributes on top
int students_stored = 0;

struct Programme {
    char programme_code[10];
    char programme_name[100];
    char faculty[60];
    int duration;
};

const int max_programmes = 30;
Programme programme_data[max_programmes];
int programmes_stored = 0;

Programme* findProgramme(const char* code){
    for (int i = 0; i < programmes_stored; i++){
        bool match = true;
        for (int j = 0; code[j] != '\0' || programme_data[i].programme_code[j] != '\0'; j++){
            if (code[j] != programme_data[i].programme_code[j]){
                match = false;
                break;
            }
        }
        if (match) return &programme_data[i];
    }
    return nullptr; // not found
}

void printRecords(Student s){ //Student refers to the struct defined above, s is the name of the variable
    cout << "\n";
    cout << "Student ID: " << s.student_id << "\n";
    cout << "Name: " << s.full_name << "\n";
    cout << "Programme Code: " << s.programme_code << "\n";

    Programme* programme_data = findProgramme(s.programme_code);
    if (programme_data != nullptr){
        cout << "Programme Name: " << programme_data->programme_name << "\n";
        cout << "Faculty: " << programme_data->faculty << "\n";
        cout << "Duration: " << programme_data->duration << " years\n";
    } else{
        cout << "Programme data not found.\n";
    }

    cout << "Year of Study: " << s.year_of_study << "\n";
    cout << "CGPA: " << s.cgpa << "\n";
    cout << "Contact Number: " << s.contact_number << "\n";
    cout << "-----------------------------\n";
}

void loadCSV(const char* filename){ //read file ONLY
    ifstream file(filename); //creates a tool to read the file stored to variable named 'file'

    if (!file.is_open()){
        cout << "Cannot Find File\n";
        return;
    }

    string line;
    getline(file, line); //skip the header row

    students_stored = 0;
    while (getline(file, line)){

        string student_attributes[6]; //array to store the 6 attributes of a student
        int col = 0; //track current column
        string current_attribute = ""; //store current attribute being read

        for (int i = 0; i < line.length(); i++){
            if (line[i] == ','){ //checks for the end of an attribute
                student_attributes[col] = current_attribute; //store attribute
                col++; //move to next column
                current_attribute = ""; //reset current attribute
            }
            else{
                current_attribute += line[i]; //add character to current attribute
            }
        }
        student_attributes[col] = current_attribute; //store last attribute

        // copy student_id
        for (int i = 0; i < 12 && i < student_attributes[0].length(); i++)
            student_data[students_stored].student_id[i] = student_attributes[0][i];
        student_data[students_stored].student_id[student_attributes[0].length()] = '\0'; 

        // copy full_name
        for (int i = 0; i < 100 && i < student_attributes[1].length(); i++)
            student_data[students_stored].full_name[i] = student_attributes[1][i];
        student_data[students_stored].full_name[student_attributes[1].length()] = '\0'; 

        // copy programme_code
        for (int i = 0; i < 10 && i < student_attributes[2].length(); i++)
            student_data[students_stored].programme_code[i] = student_attributes[2][i];
        student_data[students_stored].programme_code[student_attributes[2].length()] = '\0'; 

        // copy year_of_study
        student_data[students_stored].year_of_study = stoi(student_attributes[3]);

        // copy cgpa
        student_data[students_stored].cgpa = stod(student_attributes[4]);

        // copy contact_number
        for (int i = 0; i < 16 && i < student_attributes[5].length(); i++)
            student_data[students_stored].contact_number[i] = student_attributes[5][i];
        student_data[students_stored].contact_number[student_attributes[5].length()] = '\0'; 

        students_stored++; //move to next slot
    }

    file.close();
    cout << "Loaded " << students_stored << " records.\n";
}

void loadProgrammes(){
    ifstream file("programmes.csv");

    if (!file.is_open()){
        cout << "Cannot find programmes.csv\n";
        return;
    }

    string line;
    getline(file, line); // skip header

    programmes_stored = 0;
    while (getline(file, line)){
        string programme_attributes[4];
        int col = 0;
        string current = "";

        for (int i = 0; i < line.length(); i++){
            if (line[i] == ','){
                programme_attributes[col] = current;
                col++;
                current = "";
            } else {
                current += line[i];
            }
        }
        programme_attributes[col] = current;

        //extract Programme Code
        for (int i = 0; i < 10 && i < programme_attributes[0].length(); i++)
            programme_data[programmes_stored].programme_code[i] = programme_attributes[0][i];
        programme_data[programmes_stored].programme_code[programme_attributes[0].length()] = '\0';
        
        //extract Programme Name
        for (int i = 0; i < 100 && i < programme_attributes[1].length(); i++)
            programme_data[programmes_stored].programme_name[i] = programme_attributes[1][i];
        programme_data[programmes_stored].programme_name[programme_attributes[1].length()] = '\0';
        
        //extract Faculty
        for (int i = 0; i < 60 && i < programme_attributes[2].length(); i++)
            programme_data[programmes_stored].faculty[i] = programme_attributes[2][i];
        programme_data[programmes_stored].faculty[programme_attributes[2].length()] = '\0';
        
        //extract Duration
        programme_data[programmes_stored].duration = stoi(programme_attributes[3]);

        programmes_stored++;
    }

    file.close();
}

void displayAllRecords(){
    if (students_stored == 0){
        cout << "No records found.\n";
        return;
    }
    for (int i = 0; i < students_stored; i++){
        printRecords(student_data[i]);
    }

    cout << "Total Records: " << students_stored << "\n";
}

void addStudent(){
    char id[12], name[100], programme_code[10], contact[16];
    int year;
    double cgpa;

    cout << "Enter Student ID: ";
    cin >> id;
    cout << "Enter Full Name: ";
    cin.ignore();
    cin.getline(name, 100);
    cout << "Enter Programme Code: ";
    cin >> programme_code;
    cout << "Enter Year of Study: ";
    cin >> year;
    cout << "Enter CGPA: ";
    cin >> cgpa;
    cout << "Enter Contact Number: ";
    cin >> contact;

    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i < 12; i++) student_data[students_stored].student_id[i] = id[i];
    for (int i = 0; i < 100; i++) student_data[students_stored].full_name[i] = name[i];
    for (int i = 0; i < 10; i++) student_data[students_stored].programme_code[i] = programme_code[i];
    student_data[students_stored].year_of_study = year;
    student_data[students_stored].cgpa = cgpa;
    for (int i = 0; i < 16; i++) student_data[students_stored].contact_number[i] = contact[i];
    students_stored++;

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count();

    cout << "Student added successfully!\n";
    cout << "Time taken to add student: " << duration << " microseconds\n";
}

void deleteStudent(const char* student_id){
    int search_index = -1;
    for (int i = 0; i < students_stored; i++){
        
        bool student_id_matches = true;
        for (int j = 0; student_id[j] != '\0' || student_data[i].student_id[j] != '\0'; j++){
            if (student_id[j] != student_data[i].student_id[j]){
                student_id_matches = false;
                break;
            }
        }
        if (student_id_matches){
            search_index = i;
            break;
        }
    }

    // if student id not found
    if (search_index == -1){
        cout << "Student ID not found.\n";
        return;
    }

    char deleted_student_name[100];
    for (int i = 0; i < 100; i++){
        deleted_student_name[i] = student_data[search_index].full_name[i];
    }

    // move everything to 1 slot in front
    for (int i = search_index; i < students_stored - 1; i++){
        student_data[i] = student_data[i + 1];
    }

    students_stored-- ;
    cout << "Student deleted successfully!\n";
}

int searchById(const char* student_id){
    for (int i = 0; i < students_stored; i++){

        //comparing student id
        bool student_id_matches = true;
        for (int j = 0; student_id[j] != '\0' || student_data[i].student_id[j] != '\0'; j++){
            if (student_id[j] != student_data[i].student_id[j]){
                student_id_matches = false;
                break;
            }
        }

        if (student_id_matches){
            return i; //return the index of the student found
        }
    }
    return -1; //return not found
}

int binarySearch(double target, char direction){
    int low = 0;
    int high = students_stored - 1;

    while (low <= high){
        int mid = low + (high - low) / 2;

        double difference = student_data[mid].cgpa - target;
        if (difference < 0) difference = -difference;

        if (difference < 0.001){
            return mid; // found
        }
        else if (direction == 'A' || direction == 'a'){
            if (student_data[mid].cgpa < target)
                low = mid + 1;
            else
                high = mid - 1;
        }
        else{
            // descending — go left if too small
            if (student_data[mid].cgpa > target)
                low = mid + 1;
            else
                high = mid - 1;
        }
    }
    return -1;
}

void binarySearchMenu(){
    if (students_stored == 0){
        cout << "No records loaded!\n";
        return;
    }

    cout << "WARNING: Binary Search requires the records to be sorted by CGPA first. Please sort the records before using this function.\n";

    double target_cgpa;
    cout << "Enter the CGPA to search: \n";
    cin >> target_cgpa;

    auto start = chrono::high_resolution_clock::now(); //start time
    int index = binarySearch(target_cgpa, sort_direction); 
    auto end = chrono::high_resolution_clock::now(); //end time
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count();

    if (index != -1){
        cout << "Student found!\n";
        printRecords(student_data[index]);
    }
    else{
        cout << "Student with CGPA " << target_cgpa << " not found.\n";
    }
    cout << "Time taken to search student: " << duration << " microseconds\n";
}

void bubbleSort(){
    char swap_direction;
    bool valid = false;

    while (valid == false){
        cout << "Would you like to sort in Ascending (A) or Descending (D) order? ";
        cin >> swap_direction;

        if (swap_direction == 'A' || swap_direction == 'a' || swap_direction == 'D' || swap_direction == 'd'){
            valid = true;
            sort_direction = swap_direction;
        }
        else{
            cout << "Invalid input. Please enter (A) for Ascending or (D) for Descending.\n";
        }
    }

    // start timer AFTER user input
    auto start = chrono::high_resolution_clock::now();

    for (int i = 0; i < students_stored - 1; i++){
        bool swapped = false;
        for (int j = 0; j < students_stored - i - 1; j++){
            bool should_swap;

            if (swap_direction == 'A' || swap_direction == 'a'){
                should_swap = student_data[j].cgpa > student_data[j + 1].cgpa;
            }
            else{
                should_swap = student_data[j].cgpa < student_data[j + 1].cgpa;
            }

            if (should_swap){
                Student temp = student_data[j];
                student_data[j] = student_data[j + 1];
                student_data[j + 1] = temp;
                swapped = true;
            }
        }

        if (swapped == false){
            break;
        }
    }

    // end timer
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count();

    if (swap_direction == 'A' || swap_direction == 'a'){
        cout << "Records are sorted in Ascending order.\n";
    }
    else{
        cout << "Records are sorted in Descending order.\n";
    }

    cout << "Time taken to sort: " << duration << " microseconds\n";
}

int main(){
    loadProgrammes(); //load programme data first so that student records can reference it when printing
    int userChoice;

    while (true){
        cout << "\n";
        cout << "----------------------------------\n";
        cout << "Student Record Management System\n";
        cout << "----------------------------------\n";
        cout << "Please select an option:\n";
        cout << "1. Load student records from CSV file\n";
        cout << "2. Display all student records\n";
        cout << "3. Add a new student record\n";
        cout << "4. Delete a student record \n";
        cout << "5. Linear Search for a student by ID\n";
        cout << "6. Sort student records by CGPA (Ascending and Descending)\n";
        cout << "7. Binary Search for a student by CGPA\n";

        cout << "Press any other key to exit\n\n";
        cout << "Enter your choice: ";
        cin >> userChoice;

        //load csv file
        if (userChoice == 1){
            int file_to_load;
            cout << "Select the CSV file to load (1-4) \n";
            cout << "1. students_500.csv\n";
            cout << "2. students_2000.csv\n";
            cout << "3. students_8000.csv\n";
            cout << "4. students_30000.csv\n";
            cout << "Enter your choice: ";
            cin >> file_to_load;
            cout << "\n";
            char filename[50];
            if (file_to_load == 1){
                auto start = chrono::high_resolution_clock::now(); //start time
                loadCSV("students_500.csv");
                auto end = chrono::high_resolution_clock::now(); //end time
                auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count(); //calculate
                cout << "Time taken to load students_500.csv: " << duration << " microseconds\n";
            }
            else if (file_to_load == 2){
                auto start = chrono::high_resolution_clock::now(); //start time
                loadCSV("students_2000.csv");
                auto end = chrono::high_resolution_clock::now(); //end time
                auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count(); //calculate
                cout << "Time taken to load students_2000.csv: " << duration << " microseconds\n";
            }
            else if (file_to_load == 3){
                auto start = chrono::high_resolution_clock::now(); //start time
                loadCSV("students_8000.csv");
                auto end = chrono::high_resolution_clock::now(); //end time
                auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count(); //calculate
                cout << "Time taken to load students_8000.csv: " << duration << " microseconds\n";
            }
            else if (file_to_load == 4){
                auto start = chrono::high_resolution_clock::now(); //start time
                loadCSV("students_30000.csv");
                auto end = chrono::high_resolution_clock::now(); //end time
                auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count(); //calculate
                cout << "Time taken to load students_30000.csv: " << duration << " microseconds\n";
            }
            else{
                cout << "Invalid choice. Returning to main menu.\n";
            }
        }
        //display csv data
        else if (userChoice == 2){
            auto start = chrono::high_resolution_clock::now(); //start time
            displayAllRecords();
            auto end = chrono::high_resolution_clock::now(); //end time
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count();
            cout << "Time taken to display records: " << duration << " microseconds\n";
        }
        //add student to csv
        else if (userChoice == 3){
            addStudent();
        }
        //delete student from csv
        else if (userChoice == 4){
            char student_id[12];
            cout << "Enter the Student ID to delete: ";
            cin >> student_id;
            auto start = chrono::high_resolution_clock::now(); //start time
            deleteStudent(student_id);
            auto end = chrono::high_resolution_clock::now(); //end time
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count();
            cout << "Time taken to delete student: " << duration << " microseconds\n";
        }
        //search student by id
        else if (userChoice == 5){
            char student_id[12];
            cout << "----------------------------------\n";
            cout << "Enter the Student ID to search: \n";
            cin >> student_id;
            auto start = chrono::high_resolution_clock::now(); //start time
            int searchResult = searchById(student_id);
            auto end = chrono::high_resolution_clock::now(); //end time
            auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count();
            if (searchResult == -1){
                cout << "Student not found.\n";
            }
            else{
                printRecords(student_data[searchResult]);
            }
            cout << "Time taken to search student: " << duration << " microseconds\n";

        }
        //sort student by cgpa
        else if (userChoice == 6){
            bubbleSort();
        }
        //search student by cgpa
        else if (userChoice == 7){
            binarySearchMenu();
        }
        //invalid input
        else{ 
            cout << "Exiting program. Have a nice day :D\n";
            break;
        }
    }
}