#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;


class clsAddNewClientsScreen :protected clsScreen
{
private:

	static void _ReadClientInfo(clsBankClient& Client) {
		cout << "First Name: ";
		Client.FirstName = clsInputValidate::ReadString();

		cout << "Last Name: ";
		Client.LastName = clsInputValidate::ReadString();

		cout << "Email: ";
		Client.Email = clsInputValidate::ReadString();

		cout << "Phone: ";
		Client.Phone = clsInputValidate::ReadString();

		cout << "PinCode: ";
		Client.PinCode = clsInputValidate::ReadString();

		cout << "Balance: ";
		Client.AccountBalance = clsInputValidate::ReadFloatNumber();

	}
	static void _PrintClinet(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << Client.FirstName;
		cout << "\nLastName    : " << Client.LastName;
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nEmail       : " << Client.Email;
		cout << "\nPhone       : " << Client.Phone;
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nPin Code    : " << Client.PinCode;
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}
	
public:

	static void AddNewClient() {
		if (!CheckAccessRights(clsUser::enPermission::eAddClient))
		{
			return;
		}
		_DrawScreenHeader("\t  Add New Client Screen");

		string AccountNumber = "";
		cout << "Please Enter Client Account Number: ";
		AccountNumber = clsInputValidate::ReadString();

		while (clsBankClient::IsClientExist(AccountNumber)) {
			cout << "Account Number Is Exist, Chose Another One: ";
			AccountNumber = clsInputValidate::ReadString();
		}


		clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

		_ReadClientInfo(NewClient);

		clsBankClient::enSaveResults SaveResult;

		SaveResult = NewClient.Save();

		switch (SaveResult) {

		case clsBankClient::enSaveResults::SaveSucceded: {

			cout << "\nAccount Addeded Successfully :-)\n";
			_PrintClinet(NewClient);
			break;
		}

		case clsBankClient::enSaveResults::SaveFaildEmptyObject: {

			cout << "\nError account was not saved because it's Empty";
			break;
		}


		}
	}
};

