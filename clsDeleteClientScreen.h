#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsBankClient.h"
#include "clsInputValidate.h"
using namespace std;

class clsDeleteClientScreen : protected clsScreen
{
private:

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

	static void DeleteClient() {
		if (!CheckAccessRights(clsUser::enPermission::eDeleteClient))
		{
			return;
		}
		_DrawScreenHeader("\t Delete Client Screen");

		string AccountNumber = "";
		cout << "Please Enter Client Account Number: ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "Account Number Is't Found, Chose Another One: ";
			AccountNumber = clsInputValidate::ReadString();
		}

		clsBankClient Client1 = clsBankClient::Find(AccountNumber);
		_PrintClinet(Client1);

		char y_n = 'n';
		cout << "Are you sure do want Delete this Client y/n? ";
		cin >> y_n;

		if (tolower(y_n) == 'y')
		{
			Client1.Delete();
			cout << "Client deleted sucssufuly\n";
			_PrintClinet(Client1);

		}
		else
		{
			cout << "client was not deleted";
		}
	}


};

