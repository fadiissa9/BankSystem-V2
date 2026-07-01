#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
using namespace std;

class clsTransferScreen :protected clsScreen
{
private:

	static void _PrintClinet(clsBankClient Client)
	{
		cout << "\nClient Card:";
		cout << "\n___________________\n";
		cout << "\nFull Name   : " << Client.FullName();
		cout << "\nAcc. Number : " << Client.AccountNumber();
		cout << "\nBalance     : " << Client.AccountBalance;
		cout << "\n___________________\n";

	}

	static string _ReadAccountNumber() {

		string AccountNumber;
		cout << "\nPlease Enter Account Number? ";
		AccountNumber = clsInputValidate::ReadString();

		while (!clsBankClient::IsClientExist(AccountNumber)) {
			cout << "Account Number Is't Found, Chose Another One: ";
			AccountNumber = clsInputValidate::ReadString();
		}
		return AccountNumber;
	}

	static float ReadAmount(clsBankClient SoursClient) {

		float Amount;
		cout << "\nEnter Transfer Amount? ";
		Amount = clsInputValidate::ReadFloatNumber();

		while (Amount > SoursClient.AccountBalance) {
			cout << "\nAmount Exceeds the available Balance, Enter another Amount? ";
			Amount = clsInputValidate::ReadFloatNumber();
		}
		return Amount;
	}

public:

	static void TransferScreen() {

		_DrawScreenHeader("\t Transfer Screen");

		clsBankClient SoursClient = clsBankClient::Find(_ReadAccountNumber());

		_PrintClinet(SoursClient);


		clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber());

		_PrintClinet(DestinationClient);

		float Amount = ReadAmount(SoursClient);

		char y_n = 'n';
		cout << "\nAre you sure do want to Perform this Transaction y/n? ";
		cin >> y_n;

		if (tolower(y_n) == 'y')
		{
			SoursClient.Transfer(Amount,DestinationClient);
			cout << "\nTransfer Done sucssufuly\n";
			_PrintClinet(SoursClient);
			_PrintClinet(DestinationClient);

		}
		else
		{
			cout << "\nOperation Was Cancelled.\n";
		}
	}

};

