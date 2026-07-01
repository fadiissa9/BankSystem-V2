#pragma once

#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateCurrencyRateScreen.h"
#include "clsCurrencyCalculatorScreen.h";

using namespace std;

class clsCurrancyExchangeMenuScreen :protected clsScreen
{
private:
    enum enCurrencyExchangMenueOptions {
        eListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3,
        eCurrencyCalculator = 4, eMainMenue = 5
    };

    static short _ReadCurrencyExchangManuOptions() {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 5]? ";
        short Choise = clsInputValidate::ReadShortNumberBetween(1, 5, "Enter Number between 1 to 5? ");
        return Choise;
    }

    static  void _GoBackToCurrencyExchangMenue()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

        system("pause>0");
        ShowCurrencyExchangMenue();
    }


    static void _ShowListCurrenciesScreen() {
        clsCurrenciesListScreen::ShowCurrencyList();
    }

    static void _ShowFindCurrencyScreen() {
        clsFindCurrencyScreen::FindCurrency();
    }

    static void _ShowUpdateRateScreen() {
        clsUpdateCurrencyRateScreen::UpdateCurrencyRateScreen();
    }

    static void _ShowCurrencyCalculatorScreen() {
        clsCurrencyCalculatorScreen::CurrencyCalculateScreen();
    }


    static void _PerfromCurrancyExchangeMenueOption(enCurrencyExchangMenueOptions CurrencyExchangMenueOptions) {

        switch (CurrencyExchangMenueOptions) {

        case enCurrencyExchangMenueOptions::eListCurrencies: {
            system("cls");
            _ShowListCurrenciesScreen();
            _GoBackToCurrencyExchangMenue();
            break;
        }
        case enCurrencyExchangMenueOptions::eFindCurrency: {
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrencyExchangMenue();
            break;
        }
        case enCurrencyExchangMenueOptions::eUpdateRate: {
            system("cls");
            _ShowUpdateRateScreen();
            _GoBackToCurrencyExchangMenue();
            break;
        }
        case enCurrencyExchangMenueOptions::eCurrencyCalculator: {
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyExchangMenue();
            break;
        }

        case enCurrencyExchangMenueOptions::eMainMenue: {


        }


        }
    }



public:


    static void ShowCurrencyExchangMenue() {

        if (!CheckAccessRights(clsUser::enPermission::eTransaction))
        {
            return;
        }
        system("cls");
        _DrawScreenHeader("\tCurrency Exchange Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\tCurrency Exchange Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies.\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency.\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate.\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator.\n";
        cout << setw(37) << left << "" << "\t[5] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromCurrancyExchangeMenueOption((enCurrencyExchangMenueOptions)_ReadCurrencyExchangManuOptions());


    }

};

