/*Mini Project on Attendance Management System*/

//Header Files
#include<iostream>
#include<conio.h>
#include<unistd.h>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <string>

using namespace std;

void gehulogo();               //Gehu logo
void homepage();               //Main Menu
void adminLogin();             //Admin Login
void studentlogin();           //Student Loigin
void adminMenu();              //Admin Menu
void createStudentFile();      //Resgister New Student
int isfileexist(string);       //Check if file with a name exist or not
void markAttendence();         //To mark attendance of student
void attendenceStatus(string); //To give attendance status i.e.,Present or Absent
void attendencelist();         //Shows list of attendance of students


//Main Function
int main(){
     homepage();
    return 0;

}

/*Class Student Definition*/
class student {
	// variable to store name and Enrollment number
	string UserId, name;

public:
	void readStudentData()
	{
		cout << "\n\tEnter the name: ";
		cin >> name;
		cout << "\n\tEnter the User Id: ";
		cin >> UserId;
	}

	string getUsId() { return UserId; }

	string getName() { return name; }
};


/*Functions Definition*/
/*Function for GEHU LOGO*/
void gehulogo(){
    cout<<"\n\n";
    cout<<"\t************    ************    ***      ***    ***      ***\n";
    cout<<"\t************    ************    ***      ***    ***      ***\n";
    cout<<"\t***      ***    ***             ***      ***    ***      ***\n";
    cout<<"\t***             ***             ***      ***    ***      ***\n";
    cout<<"\t***             **********      ************    ***      ***\n";
    cout<<"\t***   ******    **********      ************    ***      ***\n";
    cout<<"\t***   ******    ***             ***      ***    ***      ***\n";
    cout<<"\t***      ***    ***             ***      ***    ***      ***\n";
    cout<<"\t************    ************    ***      ***    ************\n";
    cout<<"\t************    ************    ***      ***    ************\n";
    cout<<"\t============================================================\n";
    cout<<"\t                 GRAPHIC ERA  HILL UNIVERSITY               \n";
    cout<<"\t------------------------------------------------------------\n";
    cout<<"\t                 ATTENDANCE MANAGEMENT SYSTEM               \n";
    cout<<"\t============================================================\n";

}

/*Homepage Function Definition*/
void homepage(){

    system("cls");
    gehulogo();
    cout<<"\n\t------------------------------------------------------------";
    cout<<"\n\t1. Admin Login";
    cout<<"\n\t2. Student Login";
    cout<<"\n\t3. Exit";
    cout<<"\n\t------------------------------------------------------------";
    cout<<"\n\tEnter your choice : ";
    int ch;
    cin>>ch;

    switch(ch){

        case 1: system("cls");
                gehulogo();
                cout<<"\n\t------------------------------------------------------------";
                adminLogin();
                cout<<"\n\t------------------------------------------------------------";
                getch();
                system("cls");
                break;

        case 2: system("cls");
                gehulogo();
                studentlogin();
                cout<<"\n\t------------------------------------------------------------";
                getch();
                system("cls");
                break;

        case 3: system("cls");
                gehulogo();
                cout<<"\n\tAre you sure and want to exit ";
                getch();
                cout<<"\n\tExiting";
                sleep(1);
                cout<<".";
                sleep(1);
                cout<<".";
                sleep(1);
                cout<<".";
                system("cls");
                exit(0);

        default : system("cls");
                  gehulogo();
                  cout<<"\n\tInvalid Choice ";
                  cout<<"\n\tEnter Again ";
                  getch();
                  homepage();


    }

}



// function to help in admin in logging in

void adminLogin(){
        system("cls");
        gehulogo();
		string username,password;
        cout<<"\n\tEnter Admin Name: ";
        cin>>username;
        cout<<"\tEnter Password: ";
        cin>>password;
        if(username=="Admin" && password=="Admin123"){
            adminMenu();}
        else{
            cout<<"\n\tInvlaid Admin Name or Password";
            cout<<"\n\tTry Again (press any key)";
            getch();
			adminLogin();
        }
}

// function for admin dashboard
void adminMenu()
{
	  system("cls");
        gehulogo();
        cout<<"\n\t1. Mark Attendance";
        cout<<"\n\t2. Register Student";
        cout<<"\n\t3. Students Attendance List";
        cout<<"\n\t4. Back";
		cout<<"\n\t5. Exit\n";

        int ch;
        cout<<"\n\tEnter Your Choice: ";
        cin>>ch;
        switch(ch){
            case 1: system("cls");
                    markAttendence();//function to student attendance
                    break;
            case 2: system("cls");
                    createStudentFile();//Register Student
                    break;
            case 3: system("cls");
                    attendencelist(); //Display Attendance List of Students
                    break;
            case 4: system("cls");
                    homepage();
                    break;
            case 5: system("cls");
                    gehulogo();
                    cout<<"\n\tAre you sure and want to exit";
                    getch();
                    cout<<"\n\tExiting";
                    sleep(1);
                    cout<<".";
                    sleep(1);
                    cout<<".";
                    sleep(1);
                    cout<<".";
                    system("cls");
                    exit(0);

            default: cout<<"\n\tInvalid Choice";
                     cout<<"\n\tTry Again(press any key)";
                     getch();
                     adminMenu();
                    break;
        }

}

// creating a file to store student data
void createStudentFile()
{   gehulogo();
	student s;
	int year, month, day, pa;
	s.readStudentData();
	string usn, name;
	usn = s.getUsId();
	name = s.getName();
	string filename = usn + ".txt";
	time_t now = time(0);
	tm* ltm = localtime(&now);
	year = ltm->tm_year + 1900;
	month = ltm->tm_mon + 1;
	day = ltm->tm_mday;
	pa = 2;
	if (!isfileexist(filename)) {
		cout << "\n\tStudent already enrolled\n";
	}
	else {
		fstream seperatef, commonf, usnf;
		seperatef.open(filename, ios::out);
		seperatef << usn << "\t" << name << "\t" << pa
				<< "\t" << day << "\t" << month << "\t"
				<< year << "\n";
		commonf.open("studentlist.txt", ios::app);
		commonf << usn << "\t" << name << "\n";
		usnf.open("UsnFile.txt", ios::app);
		usnf << usn << "\n";
		commonf.close();
		usnf.close();
		seperatef.close();
		cout<<"\n\tSaving";
        sleep(1);
        cout<<".";
        sleep(1);
        cout<<".";
        sleep(1);
        cout<<".";
        cout << "\n\tStudent successfully added to the list\n";
	}
	cout<<"\n\tPress any key to Back";
    getch();
    adminMenu();
}

// function to mark attendence with date
void markAttendence()
{   gehulogo();
	string filename, Eno, name;
	int pa, day, month, year;
	time_t now = time(0);
	tm* ltm = localtime(&now);
	year = ltm->tm_year + 1900;
	month = ltm->tm_mon + 1;
	day = ltm->tm_mday;
	cout << "\n\tEnter 1 for Present and 0 for Absent\n\n";
	fstream sfile, usnfile;
	sfile.open("studentlist.txt", ios::in);

	while (sfile >> Eno >> name) {
		filename = Eno + ".txt";
		usnfile.open(filename, ios::app);
		cout << "\tUser Id: " << Eno
			<< "\tName: " << name << "\t";
		cin >> pa;
		usnfile << Eno << "\t" << name << "\t" << pa << "\t"
				<< day << "\t" << month << "\t" << year
				<< "\n";
		usnfile.close();
	}

	cout << "\n\tAll attendance marked\n";
	sfile.close();
    cout<<"\n\tPress any key to back ";
    getch();
    adminMenu();
}

// utility function to check whether the file with the given
// name exists
int isfileexist(string filename)
{
	fstream f;
	f.open(filename, ios::in);
	if (f) {
		f.close();
		return 0;
	}
	f.close();
	return 1;
}



// function to print attendence list
void attendencelist()
{   string usn, name;
	int totaldays = 0, p = 0, a = 0, flag = 0, pa, day,
		month, year;
	float per = 0.0;
	fstream sepf, usnf;
	usnf.open("UsnFile.txt", ios::in);
	while (usnf >> usn) {
		flag = 0;
		p = 0;
		a = 0;
		per = 0;
		totaldays = 0;
		usn = usn + ".txt";
		sepf.open(usn, ios::in);
		while (sepf >> usn >> name >> pa >> day >> month
			>> year) {
			if (flag == 0) {
				cout << "\n\n\tUser Id:" << usn << "\t\t"<< "Name: " << name << endl;
                cout<<"\t------------------------------------------------------------\n";
				flag = 1;
				continue;
			}
			totaldays++;
			if (pa == 1)
				p++;
			else
				a++;
		}
		sepf.close();
		per = ((float)p / totaldays) * 100;
		cout << "\tPresent:" << p << "\tAbsent:" << a
			<< "\tAttendance percentage:" << per << endl;
	}
	usnf.close();
    cout<<"\n\tPress any key to back ";
    getch();
	adminMenu();
}

// function to check attendence status
void attendenceStatus(string filename)
{
	fstream f, usnfile;
	string usn, name, usnfilename;
	int pa, day, month, year, pcount, acount,
		totaldays = 0, p = 0, a = 0, flag = 0;
	float per = 0.0;

	usnfile.open(filename, ios::in);
	while (usnfile >> usn >> name >> pa >> day >> month
		>> year) {
		if (flag == 0) {
			cout << "\n\tName:" << name
				<< "\tUser Id:" << usn << endl;
			flag = 1;
			continue;
		}
		totaldays++;
		if (pa == 1) {
			p++;
			cout << "\t" << day << "-" << month << "-"
				<< year << "\tPresent\n";
		}
		else {
			a++;
			cout << "\t" << day << "-" << month << "-"
				<< year << "\tAbsent\n";
		}
	}
	usnfile.close();
	per = ((float)p / totaldays) * 100;

	cout << "\n\n\tPresent:" << p << "\tAbsent:" << a
		<< "\tAttendance percentage:" << per << endl
		<< endl;
    cout<<"\n\tPress any key to back ";
    getch();
    homepage();
}

// student login page
void studentlogin()
{

	cout << "\n\t----------------------- STUDENT MENU -----------------------\n";
	string password, username, fUsername, fPassword;
	int successf = 0;
	cout << "\n\tEnter username : ";
	cin >> username;
	cout << "\n\tEnter password : ";
	cin >> password;
	string filename = password + ".txt";
	ifstream sflogin;
	sflogin.open("studentlist.txt");
	while (sflogin >> fPassword >> fUsername) {
		if (password.compare(fPassword) == 0
			&& username.compare(fUsername) == 0) {
			successf = 1;
			attendenceStatus(filename);
			sflogin.close();
			break;
		}
	}
	if (successf == 0) {
		sflogin.close();
		cout << "\n\tError ! Invalid Credentials..";
        cout<<"\n\tPress any key to back";
        getch();
        system("cls");
        gehulogo();
        homepage();
	}
	sflogin.close();
}

