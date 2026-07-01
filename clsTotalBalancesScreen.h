#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsUtil.h"
using namespace std;

class clsTotalBalancesScreen :protected clsScreen
{
private:

	static void _PrintClientRecordBalanceToLine(clsBankClient Client) {

		cout << "| " << setw(15) << left << Client.AccountNumber();
		cout << "| " << setw(50) << left << Client.FullName();
		cout << "| " << setw(15) << left << Client.AccountBalance;
		cout << endl;
	}

public:

	static void ShowTotalBalnce() {

		vector <clsBankClient>Clients = clsBankClient::GetClientsList();
		string Tiitle = "\tBalances List Screen";
		string SubTiitle = "    Client List (" + to_string(Clients.size()) + ") Client(s).";

		_DrawScreenHeader(Tiitle, SubTiitle);



		cout << "_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		cout << "| " << setw(15) << left << "Account Number";
		cout << "| " << setw(50) << left << "Client Name";
		cout << "| " << setw(15) << left << "Balance";

		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		double TotolBalnce = clsBankClient::GetTotalBalance();

		if (Clients.size() == 0)
		{
			cout << "\t\t\t\t\tNo Clients Available In System!";
		}

		for (clsBankClient C : Clients) {
			_PrintClientRecordBalanceToLine(C);
		}
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;
		cout << "\t\t\t\tTotal Balances = " << TotolBalnce << endl;
		cout << "\t\t\t\t(" << clsUtil::NumberToText(TotolBalnce) << ")\n";


	}

};

