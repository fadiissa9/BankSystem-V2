#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsWithdrawScreen :protected clsScreen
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

	static string _ReadAccountNumber() {

		string AccountNumber;
		cout << "Please Enter Account Number? ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "Account Number Is't Found, Chose Another One: ";
			AccountNumber = clsInputValidate::ReadString();
		}
		return AccountNumber;
	}


public:

	static void WithdrawScreen() {

		_DrawScreenHeader("\t Withdraw Screen");

		string AccountNumber = _ReadAccountNumber();

		clsBankClient Client1 = clsBankClient::Find(AccountNumber);

		_PrintClinet(Client1);

		double Amount = 0;
		cout << "Please enter Withdraw amount? ";
		Amount = clsInputValidate::ReadDoubleNumber();

		char y_n = 'n';
		cout << "Are you sure do want to Perform this Transaction y/n? ";
		cin >> y_n;

		if (tolower(y_n) == 'y')
		{
			if (Client1.Withdraw(Amount))
			{
				
				cout << "\nAmount Withdraw sucssufuly\n";
				cout << "\nNew Blance Is: " << Client1.AccountBalance << endl;
			}
			else
			{
				cout << "\nAmount Withdraw, Insuffecient Balance!\n";
			}
		}
		else
		{
			cout << "\nOperation Was Cancelled.\n";
		}
	}

};

