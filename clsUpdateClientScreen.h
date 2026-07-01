#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;

class clsUpdateClientScreen :protected clsScreen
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

	static void UpdateClient() {
		if (!CheckAccessRights(clsUser::enPermission::eUpdateClient))
		{
			return;
		}
		
		_DrawScreenHeader("\t Update Client Screen");

		string AccountNumber = "";

		cout << "Please Enter Client Account Number: ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "Account Number Is't Found, Chose Another One: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		_PrintClinet(Client1);

		cout << "\n\nUpdate Client Info:";
		cout << "\n--------------------\n";
		_ReadClientInfo(Client1);

		clsBankClient::enSaveResults SaveResulte;
		SaveResulte = Client1.Save();

		switch (SaveResulte) {
		case clsBankClient::enSaveResults::SaveFaildEmptyObject: {
			cout << "Error account was not saved because it's Empty";
			break;
		}
		case clsBankClient::enSaveResults::SaveSucceded: {
			cout << "Account Updated Successfully :-)\n";
			_PrintClinet(Client1);
			break;
		}
		}
	}

};

