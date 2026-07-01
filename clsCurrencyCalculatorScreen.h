#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrency.h"
using namespace std;

class clsCurrencyCalculatorScreen :protected clsScreen
{
private:

	static void _PrintCurrencyCard(clsCurrency Currency, string Massege)
	{
		cout << "\n"<<Massege<<"";
		cout << "\n___________________";
		cout << "\nCountry     : " << Currency.Country();
		cout << "\nCode        : " << Currency.CurrencyCode();
		cout << "\nName        : " << Currency.CurrencyName();
		cout << "\nRate(1$) =  : " << Currency.Rate();
		cout << "\n___________________\n";

	}

	static clsCurrency ReadCurrancy() {
		string CurrencyCode = "";

		cout << "Please Enter Currency Code: ";
		CurrencyCode = clsInputValidate::ReadString();

		while (!clsCurrency::IsCurrencyExist(CurrencyCode)) {
			cout << "Currency Code Is't Found, Chose Another One: ";
			CurrencyCode = clsInputValidate::ReadString();
		}

		clsCurrency Currency1 = clsCurrency::FindByCode(CurrencyCode);

		return Currency1;
	}

	static int ReadAmount() {
		cout << "Enter Amount to Exchange:";
		int Amount = clsInputValidate::ReadIntNumber();
		return Amount;
	}

	static void _PrintCalculationResult(clsCurrency Currency1, clsCurrency Currency2, float Amount) {

		_PrintCurrencyCard(Currency1, "Convert From:");

		float AmountInUSD = Currency1.ConvertToUSD(Amount);

		cout << Amount << " " << Currency1.CurrencyCode()
			<< " = " << AmountInUSD << " USD\n";

		if (Currency2.CurrencyCode() == "USD")
		{
			return;
		}

		cout << "\nConverting from USD to:\n";

		_PrintCurrencyCard(Currency2, "To:");

		float AmountInCurrrency2 = Currency1.ConverToOtherCurrency(Amount, Currency2);

		cout << Amount << " " << Currency1.CurrencyCode()
			<< " = " << AmountInCurrrency2 << " " << Currency2.CurrencyCode();

	}

public:
	static void CurrencyCalculateScreen() {
		char Continue = 'y';

		while(toupper(Continue) == 'Y') {

			system("cls");
			_DrawScreenHeader("\t Currency Calculate Screen");

			clsCurrency Currancy1 = ReadCurrancy();
			clsCurrency Currancy2 = ReadCurrancy();
			int Amount = ReadAmount();
			_PrintCalculationResult(Currancy1, Currancy2, Amount);
			cout << "\n\nDo you want to perform another calculation? y/n ? ";
			cin >> Continue;

		}

		

		
		


	}
};

