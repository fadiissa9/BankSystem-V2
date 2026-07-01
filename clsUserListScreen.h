#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
using namespace std;

class clsUserListScreen :protected clsScreen
{
private:

	static void _PrintUserRecordToLine(clsUser User) {
		cout << "| " << setw(15) << left << User.UserName;
		cout << "| " << setw(20) << left << User.FullName();
		cout << "| " << setw(15) << left << User.Phone;
		cout << "| " << setw(25) << left << User.Email;
		cout << "| " << setw(10) << left << User.Password;
		cout << "| " << setw(15) << left << User.Permissions;
		cout << endl;
	}

public:

	static void ShowUsersList() {
		vector <clsUser>Users = clsUser::GetUsersList();

		string Title = "\t  Users List Screen";
		string SubTitle = "\t    (" + to_string(Users.size()) + ") User(s).";

		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		cout << "| " << setw(15) << left << "UserName";
		cout << "| " << setw(20) << left << "Full Name";
		cout << "| " << setw(15) << left << "Phone";
		cout << "| " << setw(25) << left << "Email";
		cout << "| " << setw(10) << left << "Password";
		cout << "| " << setw(15) << left << "Permissions";
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		if (Users.size() == 0)
		{
			cout << "\t\t\t\t\tNo Users Available In System!";
		}
		for (clsUser C : Users) {
			_PrintUserRecordToLine(C);
		}
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;
	}

};

