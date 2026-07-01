#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsMainScreen.h"
#include "Global.h"

using namespace std;

class clsLoginScreen :protected clsScreen
{

private:
	static bool _Login() {
		bool LoginFaild = false;
		short LoginFailedCounter = 0;

		string UserName, Password;

		do
		{
			if (LoginFaild)
			{
				LoginFailedCounter++;
				cout << "\nInvlaid UserName/Password!\n";
				cout << "You have " << 3 - LoginFailedCounter << " Trials to Login\n\n";
			}
			if (LoginFailedCounter == 3)
			{
				cout << "You are locked after 3 faild trails \n\n";
				return false;
			}

			cout << "Enter UserName? ";
			cin >> UserName;

			cout << "Enter Password? ";
			cin >> Password;
			
			CurrentUser = clsUser::Find(UserName, Password);

			LoginFaild = CurrentUser.IsEmpty();


		} while (LoginFaild);

		CurrentUser.RegisterLogIn();
		clsMainScreen::ShowMainMenue();
		return true;
	}

public:

	static bool ShowLoginScreen() {

		system("cls");
		_DrawScreenHeader("\t    Login Screen");
		return _Login();
	}

};

