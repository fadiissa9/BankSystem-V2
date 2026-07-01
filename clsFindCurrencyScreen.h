#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"
using namespace std;

class clsFindCurrencyScreen :protected clsScreen
{

private:

	static void _PrintCurrency(clsCurrency Currency)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << Currency.Country();
		cout << "\nLastName    : " << Currency.CurrencyCode();
		cout << "\nFull Name   : " << Currency.CurrencyName();
		cout << "\nEmail       : " << Currency.Rate();
		cout << "\n___________________\n";

	}

	static void _ShowResults(clsCurrency Currency) {

		if (!Currency.IsEmpty())
		{
			cout << "\nCurrency Found :-)\n";
			_PrintCurrency(Currency);
		}
		else {
			cout << "\nCurrency Was not Found :-(\n";
		}

	}

public:

	static void FindCurrency() {


		_DrawScreenHeader("\t Find Currency Screen");

		short SearchType;
		cout << "Find By: [1] Cod or [2] Country ? ";
		SearchType = clsInputValidate::ReadShortNumberBetween(1, 2);

		if (SearchType == 1)
		{
			string CurrencyCode;
			cout << "Please Enter Currency Code: ";
			CurrencyCode = clsInputValidate::ReadString();

			while (!clsCurrency::IsCurrencyExist(CurrencyCode)) {
				cout << "Account Number Is't Found, Chose Another One: ";
				CurrencyCode = clsInputValidate::ReadString();
			}

			clsCurrency Currency1 = clsCurrency::FindByCode(CurrencyCode);
			_ShowResults(Currency1);

			

		}

		else if (SearchType ==2)
		{
			string CountryName;
			cout << "Please Enter Country Name: ";
			CountryName = clsInputValidate::ReadString();

			clsCurrency Country1 = clsCurrency::FindByCountry(CountryName);
			_ShowResults(Country1);

		}
		
	}
};

