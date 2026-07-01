#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTrasnferLogScreen.h"
using namespace std;

class clsTransactionsScreen :protected clsScreen
{
private:
    enum enTransactionsMenueOptions {
        eDeposit = 1, eWithdraw = 2, eTotalBalnce = 3, eTransfer = 4 ,eTransferLog = 5,  eMainMenue = 6
    };

    static short _ReadTransactionsMenueManuOptions() {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choise = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter Number between 1 to 6? ");
        return Choise;
    }

    static  void _GoBackToTransactionsMenue()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

        system("pause>0");
        ShowTransactionsMenue();
    }

    static void _ShowDepositScreen()
    {
        //cout << "\nClient List Screen Will be here...\n";
        clsDepositScreen::DepositScreen();
    }

    static void _ShowWithdrawScreen()
    {
      //cout << "\nClient List Screen Will be here...\n";
        clsWithdrawScreen::WithdrawScreen();
    }

    static void _ShowTotalBalanceScreen()
    {
        //cout << "\nClient List Screen Will be here...\n";
        clsTotalBalancesScreen::ShowTotalBalnce();
    }

    static void _ShowTransferScreen()
    {
        //cout << "\nClient List Screen Will be here...\n";
        clsTransferScreen::TransferScreen();
    }

    static void _ShowTransferLogScreen()
    {
        //cout << "\nClient List Screen Will be here...\n";
        clsTrasnferLogScreen::ShowTransferLogListScreen();
    }

    static void _PerfromTransactionsMenueOption(enTransactionsMenueOptions TransactionsMenueOptions) {

        switch (TransactionsMenueOptions) {

        case enTransactionsMenueOptions::eDeposit: {
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eWithdraw: {
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eTotalBalnce: {
            system("cls");
            _ShowTotalBalanceScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eTransfer: {
            system("cls");
            _ShowTransferScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eTransferLog: {
            system("cls");
            _ShowTransferLogScreen();
            _GoBackToTransactionsMenue();
            break;
        }
        case enTransactionsMenueOptions::eMainMenue: {
            
            
        }
       

        }
    }

public:
    static void ShowTransactionsMenue() {

        if (!CheckAccessRights(clsUser::enPermission::eTransaction))
        {
            return;
        }
        system("cls");
        _DrawScreenHeader("\tTransactions Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\tTransactions Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit.\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw.\n";
        cout << setw(37) << left << "" << "\t[3] Total Balance.\n";
        cout << setw(37) << left << "" << "\t[4] Transfer.\n";
        cout << setw(37) << left << "" << "\t[5] Transfer Log.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromTransactionsMenueOption((enTransactionsMenueOptions)_ReadTransactionsMenueManuOptions());
    
        
    
    }
};

