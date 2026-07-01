#pragma once
#include <iostream>
#include <iomanip>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUserListScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsManageUsersMenueScreen :protected clsScreen
{

private:

    enum enManageUsersMenueOptions {
        eListUsers = 1, eAddNewUser = 2, eDeleteUser = 3, UpdateUser = 4, eFindUser = 5, eMainMenue = 6
    };

    static short _ReadManageUsersMenueManuOptions() {
        cout << setw(37) << left << "" << "Choose what do you want to do? [1 to 6]? ";
        short Choise = clsInputValidate::ReadShortNumberBetween(1, 6, "Enter Number between 1 to 6? ");
        return Choise;
    }

    static  void _GoBackToManageUsersMenue()
    {
        cout << setw(37) << left << "" << "\n\tPress any key to go back to Main Menue...\n";

        system("pause>0");
        ShowManageUsersMenue();
    }

    static void _ShowListUserScreen()
    {
       // cout << "\nClient List Screen Will be here...\n";
        clsUserListScreen::ShowUsersList();
    }

    static void _ShowAddNewUserScreen()
    {
        //cout << "\n_ShowAddNewUserScreen Will be here...\n";
        clsAddNewUserScreen::ShowAddNewUserScreen();
    }

    static void _ShowDeleteUserScreen()
    {
       //cout << "\n_ShowDeleteUserScreen Will be here...\n";
        clsDeleteUserScreen::DeleteUser();
    }

    static void _ShowUpdateUserScreen()
    {
       //cout << "\n_ShowUpdateUserScreen Will be here...\n";
        clsUpdateUserScreen::UpdateUser();
    }

    static void _ShowFindUserScreen()
    {
        //cout << "\n_ShowFindUserScreen Will be here...\n";
        clsFindUserScreen::FindUser();
    }


    static void _PerfromManageUsersMenueOption(enManageUsersMenueOptions ManageUsersMenueOptions) {

        switch (ManageUsersMenueOptions) {

        case enManageUsersMenueOptions::eListUsers: {
            system("cls");
            _ShowListUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eAddNewUser: {
            system("cls");
            _ShowAddNewUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eDeleteUser: {
            system("cls");
            _ShowDeleteUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::UpdateUser: {
            system("cls");
            _ShowUpdateUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eFindUser: {
            system("cls");
            _ShowFindUserScreen();
            _GoBackToManageUsersMenue();
            break;
        }

        case enManageUsersMenueOptions::eMainMenue: {


        }


        }
    }

public:

    static void ShowManageUsersMenue() {

        if (!CheckAccessRights(clsUser::enPermission::eMangeUsers))
        {
            return;
        }

        system("cls");

        _DrawScreenHeader("\tManage Users Screen");

        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t\tManage Users Menue Menue\n";
        cout << setw(37) << left << "" << "===========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Users.\n";
        cout << setw(37) << left << "" << "\t[2] Add New User.\n";
        cout << setw(37) << left << "" << "\t[3] Delete User.\n";
        cout << setw(37) << left << "" << "\t[4] Update User.\n";
        cout << setw(37) << left << "" << "\t[5] Find User.\n";
        cout << setw(37) << left << "" << "\t[6] Main Menue.\n";
        cout << setw(37) << left << "" << "===========================================\n";

        _PerfromManageUsersMenueOption((enManageUsersMenueOptions)_ReadManageUsersMenueManuOptions());



    }
};

