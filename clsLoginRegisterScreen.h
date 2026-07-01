#pragma once
#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include <fstream>
#include "clsUser.h"
using namespace std;

class clsLoginRegisterScreen :protected clsScreen
{

private:

	static void _PrintLoginRegisterRecordToLine(clsUser::stLoginRegisterRecord LoginRegisterRecord) {
		cout << "| " << setw(25) << left << LoginRegisterRecord.DateTime;
		cout << "| " << setw(20) << left << LoginRegisterRecord.UserName;
		cout << "| " << setw(15) << left << LoginRegisterRecord.Password;
		cout << "| " << setw(15) << left << LoginRegisterRecord.Permission;
		cout << endl;
	}

public:

	static void ShowLoginRegisterListScreen() {

		if (!CheckAccessRights(clsUser::enPermission::eLoginRegister))
		{
			return;
		}

		vector <clsUser::stLoginRegisterRecord>vLoginRegisterRecord = clsUser::GetLoginRegisterList();

		string Title = "\t  Login Registe List Screen";
		string SubTitle = "\t    (" + to_string(vLoginRegisterRecord.size()) + ") Record(s).";

		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		cout << "| " << setw(25) << left << "Date-Time";
		cout << "| " << setw(20) << left << "UserName";
		cout << "| " << setw(15) << left << "Password";
		cout << "| " << setw(15) << left << "Permissions";

		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		if (vLoginRegisterRecord.size() == 0)
		{
			cout << "\t\t\t\t\tNo Clients Available In System!";
		}
		else
		{
			for (clsUser::stLoginRegisterRecord U : vLoginRegisterRecord) {

				_PrintLoginRegisterRecordToLine(U);
			}
		}
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;
	}



};

