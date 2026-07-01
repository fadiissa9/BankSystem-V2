#pragma once

#include <iostream>
#include "clsScreen.h"
#include <iomanip>
#include <fstream>
#include "clsBankClient.h"
using namespace std;

class clsTrasnferLogScreen :protected clsScreen
{

private:

	static void _PrintTransferLogRecordToLine(clsBankClient::stTransferLogRecord TransferLogRecord) {
		cout << "| " << setw(25) << left << TransferLogRecord.DateTime;
		cout << "| " << setw(10) << left << TransferLogRecord.sAccountNumber;
		cout << "| " << setw(10) << left << TransferLogRecord.dAccountNumber;
		cout << "| " << setw(15) << left << TransferLogRecord.Amount;
		cout << "| " << setw(15) << left << TransferLogRecord.sBalance;
		cout << "| " << setw(15) << left << TransferLogRecord.dBalance;
		cout << "| " << setw(10) << left << TransferLogRecord.UserName;
		cout << endl;
		
	}

public:

	static void ShowTransferLogListScreen() {

		vector <clsBankClient::stTransferLogRecord>vTransferLogRecord = clsBankClient::GetTransferLogList();

		string Title = "\t Transfer Log List Screen";
		string SubTitle = "\t    (" + to_string(vTransferLogRecord.size()) + ") Record(s).";

		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		cout << "| " << setw(25) << left << "Date-Time";
		cout << "| " << setw(10) << left << "s.Acct";
		cout << "| " << setw(10) << left << "d.Acct";
		cout << "| " << setw(15) << left << "Amount";
		cout << "| " << setw(13) << left << "s.Balance";
		cout << "| " << setw(13) << left << "d.Balance";
		cout << "| " << setw(10) << left << "User";

		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		if (vTransferLogRecord.size() == 0)
		{
			cout << "\t\t\t\t\tNo Clients Available In System!";
		}
		else
		{
			for (clsBankClient::stTransferLogRecord T : vTransferLogRecord) {

				_PrintTransferLogRecordToLine(T);
			}
		}
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;
	}


};

