#include <iostream>
#include"finalproject.h"
using namespace std;
int main() {
    vector<student_inf> student;
    read(student); 
    int choice ,option;
    do {
        list1();
		cin >> choice;
        system("cls");
        switch (choice) {
            case 1: add(student); break;
            case 2: edit(student); break;
            case 3: delete_(student); break;
            case 4:
           list2();
			cin>>option;
			switch(option){
			case 1:	
			 searchid(student); break;
			 case 2:
			 searchname(student); break;}
			 break;
			case 5:
           list3();
           cin >> option;
            system("cls");
           switch (option){
		    case 1: displayId(student);break;
            case 2:  displayname(student);break;
            case 3:displaygrade(student);break;
            default: cout << "Invalid choice.\n";
           break;}break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);
    return 0;
}
