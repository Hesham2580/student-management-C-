#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cctype>
using namespace std;
bool valid = false; 
struct student_inf {
    int id;
    string frist_name, last_name;
    string phone_number;
    int level;
    string major;
    int marks[6];
    int total_marks;
    float grade;};
    
bool chackletter(const string& str){
    for(size_t i = 0; i < str.size(); i++){
    	if(!isalpha(str[i])){
    		return false;	}	}	
	return true;}
	
string capitlwords(const string& input) {
    string result = input;
    bool capitl = true; 
    for (size_t i = 0; i < result.size(); ++i) {
        if (isspace(result[i])) {
            capitl = true;
        } else if (capitl) {
            result[i] = toupper(result[i]);
            capitl = false;
        } else {
            result[i] = tolower(result[i]);} }return result;}
            
//testing phone_number
int phonenum(const string& x) {
    if (x.size() != 9)
        return 0;
    for (size_t i = 0; i < x.size(); i++) {
        if (!isdigit(x[i]))
            return 0;}
    if ((x[0] == '7') && (x[1] == '7' || x[1] == '8' || x[1] == '3'))
        return 1;
    return 0;}	

// read from the file
void read(vector<student_inf>& student) {
    ifstream file("regist.txt");
    if (!file.is_open()) {
        cout << "Error: Unable to open file 'regist.txt'.\n";
        return;}
    student.clear();
    string line;
    while (getline(file, line)) {
        stringstream read(line);
        student_inf p;
        read >> p.id;
        read.ignore();
        getline(read, p.frist_name, ',');
        getline(read, p.last_name, ',');
        getline(read, p.phone_number, ',');
        read >> p.level;
        read.ignore();
        getline(read, p.major, ',');
        p.total_marks = 0;
        int i = 0;
        while (i < 6) {
            read >> p.marks[i];
            p.total_marks += p.marks[i];
            if (i < 5) read.ignore();
            i++;}
        p.grade=static_cast<float>(p.total_marks)/6;
        student.push_back(p);}
    file.close();}

// write to the file
void write(const vector<student_inf>& student) {
    ofstream file("regist.txt", ios::trunc);
    if (!file.is_open()) {
        cout << "Error: Unable to open file for writing.\n";
        return; }
    for (vector<student_inf>::const_iterator it = student.begin(); it != student.end(); ++it) {
        file << it->id << "," << it->frist_name << "," << it->last_name << "," 
             << it->phone_number << "," << it->level << "," << it->major;
        int i = 0;
        while (i < 6) {
            file << "," << it->marks[i];
            i++; }
        file << "," << it->total_marks << "," << it->grade << "\n";}
    file.close();}

//to add a new student 
void add(vector<student_inf>& student) {
	system("COLOR 5F");
    student_inf p;
        cout << "Enter ID (only numbers and unique): ";
        cin >> p.id;cin.ignore();
   do {cout << "Enter frist_name (only letters): ";
        getline(cin, p.frist_name);
        p.frist_name= capitlwords(p.frist_name);
        if (!chackletter(p.frist_name)) {
            cout << "Error: First name must contain only letters.\n";}
    } while (!chackletter(p.frist_name));

    do { cout << "Enter last_name (only letters): ";
        getline(cin, p.last_name);
        p.last_name= capitlwords(p.last_name);
        if (!chackletter(p.last_name)) {
            cout << "Error: Last name must contain only letters.\n";}
    } while (!chackletter(p.last_name));

    do {cout << "Enter phone_number : ";
        getline(cin, p.phone_number);
        if (!phonenum(p.phone_number))
            cout << "Invalid phone number. Try again.\n";
    } while (!phonenum(p.phone_number));
    do{cout << "Enter level from 1 to 4: ";
    cin >> p.level;
    if(p.level>=1&&p.level<=4)
 	{valid=true;}
 	else
 		cout<<"enter correct level try  again -_-\n";
 }while(!valid);
    cin.ignore();
   do{
    cout << "Enter major from (AI - CS - CYS - IS - IT - DS ): ";
    getline(cin, p.major);
    if(p.major=="AI" ||p.major == "CS"||p.major=="IS"||p.major=="IT"||p.major=="CYS"||p.major=="DS"){
    	valid=true;
	}
	else
		cout<<"uncorret major enter agine \n";
	}while(!valid);	
	
    cout << "Enter 6 marks : ";
    p.total_marks = 0;
    int i = 0;
    while (i < 6) { 
    do{cout<<"Enter "<<i+1<<" subject : ";cin >> p.marks[i];
    if(p.marks[i]<1||p.marks[i]>100)
 	{
	 cout<<"enter correct marks between (1-100)try  again -_-\n";}
	
     }while(p.marks[i]<1||p.marks[i]>100);
      p.total_marks += p.marks[i];
        i++;}
        
    p.grade= static_cast<float>(p.total_marks)/6;
    student.push_back(p);
    write(student);
    cout << "student information added successfully!\n";}

// to display all the student
void display(const vector<student_inf>& student) {
    if (student.empty()) {
        cout << "No students information found.\n";
        return; }
    for (vector<student_inf>::const_iterator it = student.begin(); it != student.end(); ++it) {
        cout << "ID: " << it->id << " | frist_name: " << it->frist_name 
             << " | last_name: " << it->last_name << " | Phone Number: " << it->phone_number 
             << " | Level: " << it->level << " | Major: " << it->major 
             << " | Marks: ";
        int i = 0;
        while (i < 6) {
            cout << it->marks[i] << (i < 5 ? ", " : "");
            i++;}
        cout << " | Total Marks: " << it->total_marks 
             << " | Grade: " << it->grade << "\n";}
}
void displayId(vector<student_inf> student) {
    for (size_t i = 0; i < student.size(); ++i) {
        for (size_t j = i + 1; j < student.size(); ++j) {
            if (student[i].id > student[j].id) {
                swap(student[i], student[j]);}}}
    display(student);}

void displayname(vector<student_inf> student) {
    for (size_t i = 0; i < student.size(); ++i) {
        for (size_t j = i + 1; j < student.size(); ++j) {
            if (student[i].frist_name > student[j].frist_name) {
                swap(student[i], student[j]); }}}
    display(student);}


void displaygrade(vector<student_inf> student) {
    for (size_t i = 0; i < student.size(); ++i) {
        for (size_t j = i + 1; j < student.size(); ++j) {
            if (student[i].grade < student[j].grade) {
                swap(student[i], student[j]); }} }
    display(student);}

// to edit student 
void edit(vector<student_inf>& student) {
	system("COLOR 2F");
    int id;
    cout << "Enter ID to edit: ";cin >> id;
    for (vector<student_inf>::iterator it = student.begin(); it != student.end(); ++it) {
        if (it->id == id) {
            cin.ignore();
            do {
                cout << "Enter new frist_name (only letters): ";
                getline(cin, it->frist_name);
                it->frist_name= capitlwords(it->frist_name);
                if (!chackletter(it->frist_name)) {
                    cout << "Error: First name must contain only letters.\n";}
            } while (!chackletter(it->frist_name));
             do {
                cout << "Enter new last_name (only letters): ";
                getline(cin, it->last_name);
                it->last_name= capitlwords(it->last_name);
                if (!chackletter(it->last_name)) {
                    cout << "Error: Last name must contain only letters.\n";
                }
            } while (!chackletter(it->last_name));
            do {
                cout << "Enter new phone_number : ";
                getline(cin, it->phone_number);
                if (!phonenum(it->phone_number))
                    cout << "Invalid phone number. Try again.\n";
            } while (!phonenum(it->phone_number));
			do{
            cout << "Enter  new level from 1 to 4: ";
            cin >> it->level;
            if(it->level>=1&&it->level<=4)
 	        {valid=true;}
 	        else
 		    cout<<"enter correct level try  again -_-\n";
            }while(!valid);
            cin.ignore();
            do{
            cout << "Enter a new  major from (AI - CS - CYS - IS - IT - DS ):  ";
            getline(cin, it->major);
             if(it->major=="AI" ||it->major == "CS"||it->major=="IS"||it->major=="IT"||it->major=="CYS"||it->major=="DS"){
    	      valid=true;}
	          else
		      cout<<"uncorret major enter agine \n";
		      }while(!valid);
            cout << "Enter 6 new marks : ";
            it->total_marks = 0;
            int i = 0;
              while (i < 6) { 
                do{cout<<"Enter "<<i+1<<" subject : ";cin >> it->marks[i];
                if(it->marks[i]<1||it->marks[i]>100){
	            cout<<"enter correct marks between (1-100)try  again -_-\n";}
	
                }while(it->marks[i]<1||it->marks[i]>100);
                it->total_marks += it->marks[i];
                 i++;}
            it->grade = static_cast<float>(it->total_marks)/6;
            write(student);
            cout << "student_inf updated successfully!\n";
            return;}}
    cout << "student_inf not found.\n";}

// to delete a student 
void delete_(vector<student_inf>& student) {
	system("COLOR 4F");
    int id;
    cout << "Enter ID to delete: ";
    cin >> id;
    for (vector<student_inf>::iterator it = student.begin(); it != student.end(); ++it) {
        if (it->id == id) {
            student.erase(it);
            write(student);
            cout << "student_inf deleted successfully!\n";
            return; }}
    cout << "student_inf not found.\n";}

// to search with id
void searchid(const vector<student_inf>& student) {
    int id;
    cout << "Enter ID to search: ";cin >> id;
    for (vector<student_inf>::const_iterator it = student.begin(); it != student.end(); ++it) {
        if (it->id == id) {
            cout << "Found: ID: " << it->id << " | frist_name: " << it->frist_name 
                 << " | last_name: " << it->last_name << " | Phone Number: " << it->phone_number 
                 << " | Level: " << it->level << " | Major: " << it->major 
                 << " | Marks: ";
            int i = 0;
            while (i < 6) {
                cout << it->marks[i] << (i < 5 ? ", " : "");
                i++;
            }
            cout << " | Total Marks: " << it->total_marks 
                 << " | Grade: " << it->grade << "\n";
            return; } }
    cout << "student_inf not found.\n";}
// to search with name
void searchname(const vector<student_inf>& student){
     string name;
     cin.ignore();
    cout << "Enter first_name to search: ";
    getline(cin, name);
    for (vector<student_inf>::const_iterator it = student.begin(); it != student.end(); ++it) {
        if (it->frist_name == name) {
            cout << "Found: ID: " << it->id << " | frist_name: " << it->frist_name 
                 << " | last_name: " << it->last_name << " | Phone Number: " << it->phone_number 
                 << " | Level: " << it->level << " | Major: " << it->major 
                 << " | Marks: ";
            int i = 0;
            while (i < 6) {
                cout << it->marks[i] << (i < 5 ? ", " : "");
                i++;}
            cout << " | Total Marks: " << it->total_marks 
                 << " | Grade: " << it->grade << "\n";
            return;}}
    cout << "student_inf not found.\n";}
void list1(){
	system("COLOR 1F");
	cout<<endl<<endl;
	cout<<"\t\t\t\t\t =================================="<<endl;
	cout<<"\t\t\t\t\t|              STUDENT             |"<<endl;
	cout<<"\t\t\t\t\t|                                  |"<<endl;
    cout<<"\t\t\t\t\t|          MANAGEMENT SYSTEM       |"<<endl;
	cout<<"\t\t\t\t\t ==================================\n"<<endl;
	cout<<"\t\t\t\t\t =================================="<<endl;
	cout<<"\t\t\t\t\t|           THE MENU:-             |"<<endl;
	cout<<"\t\t\t\t\t|1. Add  a new student record      |"<<endl;
	cout<<"\t\t\t\t\t|2. Edit a student record          |"<<endl;
	cout<<"\t\t\t\t\t|3. Delete a student record        |"<<endl;
	cout<<"\t\t\t\t\t|4. Search for a student record    |"<<endl;
	cout<<"\t\t\t\t\t|5. Display All of the student     |"<<endl;
	cout<<"\t\t\t\t\t|6. Exit                           |"<<endl;
	cout<<"\t\t\t\t\t =================================="<<endl;
    cout<<endl<<"\t\t\t\t\tEnter your choice: ";}
void list2(){
	system("COLOR 9F");
	cout<<"\n 1. search by the student's id : ";
			cout<<"\n 2. search by the student's name : "<<endl;}
void list3(){
	system("COLOR B0");
	cout << "\nChoose display option:\n";
           cout << "1. Display by ID\n";
           cout << "2. Display by Name\n";
           cout << "3. Display by Grade\n";
           cout << "Enter your choice: ";}

