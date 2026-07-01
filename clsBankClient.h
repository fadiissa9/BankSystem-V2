#pragma once
#include <iostream>
#include <string>
#include "clsPerson.h"
#include "clsString.h"
#include <vector>
#include <fstream>
#include "Global.h"

using namespace std;

class clsBankClient :public clsPerson
{
private:

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

	enMode _Mode;
	string _AccountNumber;
	string _PinCode;
	double _AccountBalance;
	bool MarkForDelete = false;


	string _PrepareTransferRecord(float Amount , clsBankClient DestinationClient,
	string UserName, string Seperator = "#//#") {

		string TransferRecord = "";
		TransferRecord += clsDate::GetSystemDateTimeString() + Seperator;
		TransferRecord += AccountNumber() + Seperator;
		TransferRecord += DestinationClient.AccountNumber() + Seperator;
		TransferRecord += to_string(Amount) + Seperator;
		TransferRecord += to_string(AccountBalance) + Seperator;
		TransferRecord += to_string(DestinationClient.AccountBalance) + Seperator;
		TransferRecord += UserName;
		return TransferRecord;
	}


	void _RegisterTransferLog(float Amount, clsBankClient DestinationClient, string UserName) {
		fstream MyFile;
		string stDataLine = _PrepareTransferRecord(Amount, DestinationClient, UserName);
		
		MyFile.open("TransferLog.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static clsBankClient _ConvertLineToClientObject(string Line, string Seperator = "#//#") {

		vector <string> vClientData;
		vClientData = clsString::Split(Line, Seperator);

		return clsBankClient(enMode::UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3], vClientData[4], vClientData[5], stod(vClientData[6]));
	}

	static string _ConverClientObjectToLine(clsBankClient Client, string Seperator = "#//#") {

		string stClientRecord = "";
		stClientRecord += Client.FirstName + Seperator;
		stClientRecord += Client.LastName + Seperator;
		stClientRecord += Client.Email + Seperator;
		stClientRecord += Client.Phone + Seperator;
		stClientRecord += Client.AccountNumber() + Seperator;
		stClientRecord += Client.PinCode + Seperator;
		stClientRecord += to_string(Client.AccountBalance);
		
		return stClientRecord;
	}

	static vector<clsBankClient> _LoadClientsDataFromFile() {

		vector <clsBankClient> vClients;

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);

		if (MyFile.is_open())
		{
			string Line;

			while (getline(MyFile, Line)) {

				clsBankClient Client = _ConvertLineToClientObject(Line);
				vClients.push_back(Client);
			}
			MyFile.close();
		}
		return vClients;

	}

	static void _SaveCleintsDataToFile(vector<clsBankClient> vClients) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::out);//overwrite

		string DataLine;

		if (MyFile.is_open())
		{

			for (clsBankClient C : vClients)
			{
				if (C.MarkForDelete == false)
				{
					DataLine = _ConverClientObjectToLine(C);
					MyFile << DataLine << endl;
				}
				
			}

			MyFile.close();

		}

	}

	struct stTransferLogRecord;

	static stTransferLogRecord _ConvertTransferLogLineToRecord(string Line, string Seperator = "#//#") {

		stTransferLogRecord TransferLogRecord;

		vector <string>TransferLogToDataLine = clsString::Split(Line, Seperator);

		TransferLogRecord.DateTime = TransferLogToDataLine[0];
		TransferLogRecord.sAccountNumber = TransferLogToDataLine[1];
		TransferLogRecord.dAccountNumber = TransferLogToDataLine[2];
		TransferLogRecord.Amount = stoi(TransferLogToDataLine[3]);
		TransferLogRecord.sBalance = stoi(TransferLogToDataLine[4]);
		TransferLogRecord.dBalance = stoi(TransferLogToDataLine[5]);
		TransferLogRecord.UserName = TransferLogToDataLine[6];


		return TransferLogRecord;

	}


	void _Update() {

		vector <clsBankClient> _vClients;
		_vClients = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClients)
		{
			if (C.AccountNumber() == AccountNumber())
			{
				C = *this;
				break;
			}

		}

		_SaveCleintsDataToFile(_vClients);


	}

	void _AddNew() {
		return _AddDataLineToFile(_ConverClientObjectToLine(*this));
	}

	void _AddDataLineToFile(string  stDataLine)
	{
		fstream MyFile;
		MyFile.open("Clients.txt", ios::out | ios::app);

		if (MyFile.is_open())
		{

			MyFile << stDataLine << endl;

			MyFile.close();
		}

	}

	static clsBankClient _GetEmptyClientOpject() {
		return clsBankClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
	}

public:

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AccountNumber, string PinCode, float AccountBalance)
		:clsPerson(FirstName, LastName, Email, Phone) {
		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_AccountBalance = AccountBalance;
	}

	bool IsEmpty() {
		return (_Mode == enMode::EmptyMode);
	}

	string AccountNumber() {
		return _AccountNumber;
	}

	void SetPinCode(string PinCode) {
		_PinCode = PinCode;
	}

	string GetPinCode() {
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetAccountBalance(float AccountBalance) {
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance() {
		return _AccountBalance;
	}

	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;
	
 

	void Print()
	{
		cout << "\nClient Card:";
		cout << "\n___________________";
		cout << "\nFirstName   : " << FirstName;
		cout << "\nLastName    : " << LastName;
		cout << "\nFull Name   : " << FullName();
		cout << "\nEmail       : " << Email;
		cout << "\nPhone       : " << Phone;
		cout << "\nAcc. Number : " << _AccountNumber;
		cout << "\nPassword    : " << _PinCode;
		cout << "\nBalance     : " << _AccountBalance;
		cout << "\n___________________\n";

	}

	
	

	static clsBankClient Find(string AccountNumber) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if (Client.AccountNumber() == AccountNumber)
				{
					MyFile.close();
					return Client;
				}

			}

			MyFile.close();

		}

		return _GetEmptyClientOpject();
	}

	static clsBankClient Find(string AccountNumber, string PinCode) {

		fstream MyFile;
		MyFile.open("Clients.txt", ios::in);
		if (MyFile.is_open())
		{
			string Line;
			while (getline(MyFile, Line))
			{
				clsBankClient Client = _ConvertLineToClientObject(Line);
				if ((Client.AccountNumber() == AccountNumber) && (Client.PinCode == PinCode))
				{
					MyFile.close();
					return Client;
				}

			}

			MyFile.close();

		}

		return _GetEmptyClientOpject();
	}

	enum enSaveResults { SaveSucceded = 0, SaveFaildEmptyObject = 1, SaveFaildAccNumberExist = 2};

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

			if (clsBankClient::IsClientExist(_AccountNumber))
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

	static bool IsClientExist(string AccountNumber) {

		clsBankClient Client = clsBankClient::Find(AccountNumber);
		return (!Client.IsEmpty());

	}

	static clsBankClient GetAddNewClientObject(string AccountNumber) {
		return clsBankClient(enMode::AddNewMode, "", "", "", "",AccountNumber, "", 0);
	}

	bool Delete() {
		vector <clsBankClient> _vClient;
		_vClient = _LoadClientsDataFromFile();

		for (clsBankClient& C : _vClient) {

			if (C.AccountNumber() == _AccountNumber)
			{
				C.MarkForDelete = true;
				break;
			}
		}
		_SaveCleintsDataToFile(_vClient);
		*this = _GetEmptyClientOpject();
		return true;
	}

	static vector <clsBankClient> GetClientsList() {	

		return _LoadClientsDataFromFile();

	}

	void Deposit(double Amount) {
		_AccountBalance +=Amount;
		Save();
	}

	bool Withdraw(double Amount) {
		if (Amount>_AccountBalance)
		{
			return false;
		}
		else
		{
			_AccountBalance -= Amount;
			Save();
			return true;
		}
		
	}

	bool Transfer(float Amount, clsBankClient& DestinationClient) {

		if (Amount>AccountBalance)
		{
			return false;
		}
		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		_RegisterTransferLog(Amount, DestinationClient, CurrentUser.UserName);
		return true;
	}

	struct stTransferLogRecord
	{
		string DateTime;
		string sAccountNumber;
		string dAccountNumber;
		int Amount;
		int sBalance;
		int dBalance;
		string UserName;
	};

	static vector<stTransferLogRecord> GetTransferLogList() {

		vector<stTransferLogRecord> vTransferLogRecord;

		fstream Myfile;
		Myfile.open("TransferLog.txt", ios::in);

		if (Myfile.is_open())
		{
			string Line;

			stTransferLogRecord TransferLogRecord;

			while (getline(Myfile, Line)) {

				TransferLogRecord = _ConvertTransferLogLineToRecord(Line);
				vTransferLogRecord.push_back(TransferLogRecord);
			}

			Myfile.close();

		}
		return vTransferLogRecord;
	}

	static double GetTotalBalance() {

		vector <clsBankClient> vClient = clsBankClient::GetClientsList();
		double TotalBalnce = 0;

		for (clsBankClient Client : vClient) {
			TotalBalnce += Client.AccountBalance;
		}
		return TotalBalnce;

	}




};

