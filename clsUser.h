#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "clsPerson.h"
#include "clsDate.h"
#include "clsString.h"
#include "clsUtil.h"


class clsUser :public clsPerson
{

private:

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

	enMode _Mode;
	string _UserName;
	string _Password;
	int _Permissions;
	bool MarkForDelete = false;
	struct stLoginRegisterRecord;

	string _PrepareLogInRecord(string Seperator = "#//#") {

		string LoginRecord = "";
		LoginRecord += clsDate::GetSystemDateTimeString() + Seperator;
		LoginRecord += UserName + Seperator;
		LoginRecord += clsUtil::EncryptText(Password) + Seperator;
		LoginRecord += to_string(Permissions);
		return LoginRecord;
	}

	static clsUser _ConvertLineToUserObject(string Line, string Seperator = "#//#") {

		vector <string> vUserData;
		vUserData = clsString::Split(Line, Seperator);

		return clsUser(enMode::UpdateMode, vUserData[0], vUserData[1], vUserData[2], vUserData[3], vUserData[4], clsUtil::DecryptionText(vUserData[5]), stoi(vUserData[6]));
	}

	static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#") {

		string stClientRecord = "";
		stClientRecord += User.FirstName + Seperator;
		stClientRecord += User.LastName + Seperator;
		stClientRecord += User.Email + Seperator;
		stClientRecord += User.Phone + Seperator;
		stClientRecord += User.UserName + Seperator;
		stClientRecord += clsUtil::EncryptText(User.Password) + Seperator;
		stClientRecord += to_string(User.Permissions);

		return stClientRecord;
	}


	static stLoginRegisterRecord _ConvertLoginRegisterLineToRecord(string Line, string Seperator = "#//#") {

		stLoginRegisterRecord LoginRegisterRecord;

		vector <string>LoginRegiserToDataLine = clsString::Split(Line, Seperator);

		LoginRegisterRecord.DateTime = LoginRegiserToDataLine[0];
		LoginRegisterRecord.UserName = LoginRegiserToDataLine[1];
		LoginRegisterRecord.Password = clsUtil::DecryptionText(LoginRegiserToDataLine[2]);
		LoginRegisterRecord.Permission = stoi(LoginRegiserToDataLine[3]);
		
		return LoginRegisterRecord;

	}

	static vector<clsUser> _LoadUsersDataFromFile() {

		vector <clsUser> vUsers;

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line)) {

				clsUser User = _ConvertLineToUserObject(Line);
				vUsers.push_back(User);
			}
			MyFile.close();
		}
		return vUsers;

	}

	static void _SaveUsersDataToFile(vector<clsUser> vUsers) {

		fstream MyFile;
		MyFile.open("Users.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsUser C : vUsers)
			{
				if (C.MarkForDelete == false)
				{
					DataLine = _ConverUserObjectToLine(C);
					MyFile << DataLine << endl;
				}

			}

			MyFile.close();

		}

	}


	void _Update() {

		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& C : _vUsers)
		{
			if (C.UserName == UserName)
			{
				C = *this;
				break;
			}

		}

		_SaveUsersDataToFile(_vUsers);


	}

	void _AddNew() {
		return _AddDataLineToFile(_ConverUserObjectToLine(*this));
	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Users.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static clsUser _GetEmptyClientOpject() {
		return clsUser(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}


public:

	enum enPermission {
		eAll = -1, eShowClient = 1, eAddClient = 2, eDeleteClient = 4, eUpdateClient = 8,
		eFindClient = 16, eTransaction = 32, eMangeUsers = 64, eLoginRegister = 128
	};
	
	clsUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, int Permissions)
		:clsPerson(FirstName, LastName, Email, Phone) {

		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;
	}

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	bool MarkedForDeleted()
	{
		return MarkForDelete;
	}

	void SetUserName(string UserName) {
		_UserName = UserName;
	}

	string GetUserName() {
		return _UserName;
	}

	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;

	void SetPassword(string Password) {
		_Password = Password;
	}

	string GetPassword() {
		return _Password;
	}

	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}

	int GetPermissions()
	{
		return _Permissions;
	}

	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

	static clsUser Find(string UserName) {

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);
				if (User.UserName == UserName)
				{
					MyFile.close();
					return User;
				}

			}

			MyFile.close();

		}

		return _GetEmptyClientOpject();
	}

	static clsUser Find(string UserName, string Password) {

		fstream MyFile;
		MyFile.open("Users.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsUser User = _ConvertLineToUserObject(Line);
				if ((User.UserName == UserName) && (User.Password == Password))
				{
					MyFile.close();
					return User;
				}

			}

			MyFile.close();

		}

		return _GetEmptyClientOpject();
	}

	enum enSaveResults { SaveSucceded = 0, SaveFaildEmptyObject = 1, SaveFaildAccNumberExist = 2 };

	enSaveResults Save() {

		switch (_Mode)
		{

		case enMode::EmptyMode: {

			if (IsEmpty())
			{
				return enSaveResults::SaveFaildEmptyObject;
			}
		}

		case enMode::UpdateMode: {

			_Update();
			return enSaveResults::SaveSucceded;

		}

		case enMode::AddNewMode: {

			if (clsUser::IsUserExist(UserName))
			{
				return enSaveResults::SaveFaildAccNumberExist;
			}
			else
			{
				_AddNew();
				_Mode = enMode::UpdateMode;
				return enSaveResults::SaveSucceded;
			}
		}

		}
	}

	static bool IsUserExist(string UserName) {

		clsUser User = clsUser::Find(UserName);
		return (!User.IsEmpty());

	}

	static clsUser GetAddNewUserObject(string UserName) {
		return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
	}

	bool Delete() {
		vector <clsUser> _vUsers;
		_vUsers = _LoadUsersDataFromFile();

		for (clsUser& C : _vUsers) {

			if (C.UserName == UserName)
			{
				C.MarkForDelete = true;
				break;
			}
		}
		_SaveUsersDataToFile(_vUsers);
		*this = _GetEmptyClientOpject();
		return true;
	}

	static vector <clsUser> GetUsersList() {

		return _LoadUsersDataFromFile();

	}

	bool CheckAccessPermission(enPermission Permission) {
		
		if (this->Permissions == enPermission::eAll)
		{
			return true;
		}
		if ((Permission & this->Permissions) == Permission)
		{
			return true;
		}
		else {
			return false;
		}

	}

	void RegisterLogIn() {

		fstream MyFile;
		string stDataLine = _PrepareLogInRecord();
		MyFile.open("LoginRegister.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}
	}
	
	struct stLoginRegisterRecord
	{
		string DateTime;
		string UserName;
		string Password;
		short Permission;
	};

	static vector<stLoginRegisterRecord> GetLoginRegisterList() {

		vector<stLoginRegisterRecord> vLoginRegisterRecord;

		fstream Myfile;
		Myfile.open("LoginRegister.txt" , ios::in);

		if (Myfile.is_open())
		{
			string Line;

			stLoginRegisterRecord LoginRegisterRecord;

			while (getline(Myfile, Line)) {

				LoginRegisterRecord = _ConvertLoginRegisterLineToRecord(Line);
				vLoginRegisterRecord.push_back(LoginRegisterRecord);
			}

			Myfile.close();

		}
		return vLoginRegisterRecord;
	}

};

