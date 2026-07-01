#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"
#include <iomanip>
using namespace std;

class clsClientListScreen:protected clsScreen
{
private:
	static void _PrintClientRecordToLine(clsBankClient Client) {
		cout << "| " << setw(15) << left << Client.AccountNumber();
		cout << "| " << setw(20) << left << Client.FullName();
		cout << "| " << setw(15) << left << Client.Phone;
		cout << "| " << setw(25) << left << Client.Email;
		cout << "| " << setw(10) << left << Client.PinCode;
		cout << "| " << setw(15) << left << Client.AccountBalance;
		cout << endl;
	}

public:

	static void ShowClientList() {

		if (!CheckAccessRights(clsUser::enPermission::eShowClient))
		{
			return;
		}

		vector <clsBankClient>Clients = clsBankClient::GetClientsList();

		string Title = "\t  Client List Screen";
		string SubTitle = "\t    (" + to_string(Clients.size()) + ") Client(s).";

		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		cout << "| " << setw(15) << left << "Account Number";
		cout << "| " << setw(20) << left << "Client Name";
		cout << "| " << setw(15) << left << "Phone";
		cout << "| " << setw(25) << left << "Email";
		cout << "| " << setw(10) << left << "Pin Code";
		cout << "| " << setw(15) << left << "Balance";
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		if (Clients.size() == 0)
		{
			cout << "\t\t\t\t\tNo Clients Available In System!";
		}
		for (clsBankClient C : Clients) {
			_PrintClientRecordToLine(C);
		}
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;
	}

};

