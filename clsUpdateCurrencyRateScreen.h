#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"
#include "clsInputValidate.h"
using namespace std;

class clsUpdateCurrencyRateScreen :protected clsScreen
{

private:

	static float _ReadNewRate() {
		cout << "Enter New Rate: ";
		float NewRate = 0;

		NewRate = clsInputValidate::ReadFloatNumber();
		return NewRate;

	}

	static void _PrintCurrency(clsCurrency Currency)
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nCountry     : " << Currency.Country();
		cout << "\nCode        : " << Currency.CurrencyCode();
		cout << "\nName        : " << Currency.CurrencyName();
		cout << "\nRate(1$) =  : " << Currency.Rate();
		cout << "\n___________________\n";

	}


public:

	static void UpdateCurrencyRateScreen() {


		_DrawScreenHeader("\t Update Currency Screen");

		string CurrencyCode = "";

		cout << "Please Enter Currency Code: ";
		CurrencyCode = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode)) {
			cout << "Currency Code Is't Found, Chose Another One: ";
			CurrencyCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency1 = clsCurrency::FindByCode(CurrencyCode);
		_PrintCurrency(Currency1);

		cout << "\nAre you sure you want to update the rate of this currency y/n? ";
		char y_n = 'n';
		cin >> y_n;
		if (toupper(y_n) == 'Y')
		{

			cout << "\n\nUpdate Currency Rate:";
			cout << "\n--------------------\n";
			Currency1.UpdateRate(_ReadNewRate());
			cout << "\nCurrency Rate Updated Successfully :-)\n";
			_PrintCurrency(Currency1);

		}


	}
};

