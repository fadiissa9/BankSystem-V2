#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"
using namespace std;

class clsFindUserScreen :protected clsScreen
{
private:

	static void _PrintPermissionsText(clsUser User) {

		if (User.Permissions == clsUser::enPermission::eAll) // أو الرقم -1 حسب تعريفك لـ eAll
		{
			cout << "\t-Full Access\n";
			return;
		}
		if (User.CheckAccessPermission(clsUser::enPermission::eShowClient))
		{
			cout << "\t-List Client\n";

		}
		if (User.CheckAccessPermission(clsUser::enPermission::eAddClient))
		{
			cout << "\t-Add Client\n";

		}
		if (User.CheckAccessPermission(clsUser::enPermission::eDeleteClient))
		{
			cout << "\t-Delete Client\n";

		}
		if (User.CheckAccessPermission(clsUser::enPermission::eDeleteClient))
		{
			cout << "\t-Update Client\n";

		}
		if (User.CheckAccessPermission(clsUser::enPermission::eFindClient))
		{
			cout << "\t-Find Client \n";

		}
		if (User.CheckAccessPermission(clsUser::enPermission::eTransaction))
		{
			cout << "\t-Transaction\n";
		}
		if (User.CheckAccessPermission(clsUser::enPermission::eMangeUsers))
		{
			cout << "\t-Manage Users\n";

		}
		if (User.CheckAccessPermission(clsUser::enPermission::eLoginRegister))
		{
			cout << "\t-Login Register\n";

		}
	}

	static void _PrintUser(clsUser User)
	{
		cout << "\nUser Card:";
		cout << "\n___________________";
		cout << "\nUserName    : " << User.UserName;
		cout << "\nFirstName   : " << User.FirstName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.FullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.Phone;
		cout << "\nPassword    : " << User.Password;
		cout << "\nPermissions : \n";
		_PrintPermissionsText(User);
		cout << "\n___________________\n";

	}

public:

	static void FindUser() {
		_DrawScreenHeader("\t Find User Screen");

		string UserName = "";
		cout << "Please Enter User Account Number: ";
		UserName = clsInputValidate::ReadString();

		while (!clsUser::IsUserExist(UserName)) {
			cout << "Account Number Is't Found, Chose Another One: ";
			UserName = clsInputValidate::ReadString();
		}

		clsUser User1 = clsUser::Find(UserName);

		if (!User1.IsEmpty())
		{
			cout << "\nUser Found :-)\n";
		}
		else {
			cout << "\nUser Was not Found :-(\n";
		}

		_PrintUser(User1);
	}


};

