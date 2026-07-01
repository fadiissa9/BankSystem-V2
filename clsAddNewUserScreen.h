#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsUser.h"
#include "clsInputValidate.h"
using namespace std;

class clsAddNewUserScreen :protected clsScreen
{

private:
	static int ReadPermissionsToSet() {
		int Permissions = 0;
		char Answer = 'Y';

		cout << "Do you want to give full access? y/n ";
		cin >> Answer;
		if (toupper(Answer) == 'Y')
		{
			return -1;
		}
		else
		{
			cout << "\nDo you want to give access to :\n";
			cout << "\nShow Client List? y/n ";
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				Permissions += clsUser::enPermission::eShowClient;
			}

			cout << "\nAdd New Client? y/n ";
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				Permissions += clsUser::enPermission::eAddClient;
			}

			cout << "\nDelet Client? y/n ";
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				Permissions += clsUser::enPermission::eDeleteClient;
			}

			cout << "\nUpdate Client? y/n ";
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				Permissions += clsUser::enPermission::eUpdateClient;
			}

			cout << "\nFind Client? y/n ";
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				Permissions += clsUser::enPermission::eFindClient;
			}

			cout << "\nTransaction? y/n ";
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				Permissions += clsUser::enPermission::eTransaction;
			}

			cout << "\nMange Users? y/n ";
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				Permissions += clsUser::enPermission::eMangeUsers;
			}

			cout << "\nLogin Register? y/n ";
			cin >> Answer;
			if (toupper(Answer) == 'Y')
			{
				Permissions += clsUser::enPermission::eLoginRegister;
			}

		}
		return Permissions;
	}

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

	static void _ReadUserInfo(clsUser& User) {
		cout << "First Name: ";
		User.FirstName = clsInputValidate::ReadString();

		cout << "Last Name: ";
		User.LastName = clsInputValidate::ReadString();

		cout << "Email: ";
		User.Email = clsInputValidate::ReadString();

		cout << "Phone: ";
		User.Phone = clsInputValidate::ReadString();

		cout << "Password: ";
		User.Password = clsInputValidate::ReadString();

		cout << "Permissions: ";
		User.Permissions = ReadPermissionsToSet();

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
		cout << "\nPermissions : \n" ;
		_PrintPermissionsText(User);
		cout << "\n___________________\n";

	}


public:

	static void ShowAddNewUserScreen() {

		_DrawScreenHeader("\t  Add New User Screen");

		string UserName = "";

		cout << "Please Enter UserName: ";
		UserName = clsInputValidate::ReadString();

		while (clsUser::IsUserExist(UserName)) {
			cout << "\nUserName Is Already Used, Choose another one: ";
			UserName = clsInputValidate::ReadString();
		}
		clsUser NewUser = clsUser::GetAddNewUserObject(UserName);

		_ReadUserInfo(NewUser);

		clsUser::enSaveResults SaveResult;

		SaveResult = NewUser.Save();

		switch (SaveResult) {

		case clsUser::enSaveResults::SaveSucceded: {

			cout << "\nAccount Addeded Successfully :-)\n";
			_PrintUser(NewUser);
			break;
		}

		case clsUser::enSaveResults::SaveFaildEmptyObject: {

			cout << "\nError account was not saved because it's Empty";
			break;
		}
		}

	}
};
