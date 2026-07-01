#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include <iomanip>
using namespace std;


class clsCurrenciesListScreen :protected clsScreen
{

private:
	static void _PrintCurrencyRecordToLine(clsCurrency Currency) {
		cout << "| " << setw(35) << left << Currency.Country();
		cout << "| " << setw(10) << left << Currency.CurrencyCode();
		cout << "| " << setw(35) << left << Currency.CurrencyName();
		cout << "| " << setw(15) << left << Currency.Rate();
		cout << endl;
	}

public:

	static void ShowCurrencyList() {

		vector <clsCurrency>Currency = clsCurrency::GetCurrenciesList();

		string Title = "\t  Currency List Screen";
		string SubTitle = "\t    (" + to_string(Currency.size()) + ") Currency.";

		clsScreen::_DrawScreenHeader(Title, SubTitle);

		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		cout << "| " << setw(35) << left << "Country";
		cout << "| " << setw(10) << left << "Code";
		cout << "| " << setw(35) << left << "Name";
		cout << "| " << setw(15) << left << "Rate/(1$)";
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;

		if (Currency.size() == 0)
		{
			cout << "\t\t\t\t\tNo Currency Available In System!";
		}
		for (clsCurrency C : Currency) {
			_PrintCurrencyRecordToLine(C);
		}
		cout << "\n_______________________________________________________";
		cout << "_____________________________________________________\n" << endl;
	}

};

