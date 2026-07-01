#pragma once
#include<iostream>
#include<string>
#include"clsDate.h"

using namespace std;


class clsUtil
{
public:

	static void Srand() {
		srand((unsigned)time(NULL));
	}
	static int RandomNumber(int From, int To)
	{	
		int RandNum = rand() % (To - From + 1) + From;
		return RandNum; // 4
	}

	enum enCharTayp { SmallLetter = 1, CapitalLetter = 2, Digit = 3, MixChar = 4 };
	
	static char GetRandomCharacter(enCharTayp CharType)
	{
		switch (CharType)
		{
		case enCharTayp::SmallLetter:
		{
			return char(RandomNumber(97, 122)); 
			break;
		}
		case enCharTayp::CapitalLetter:
		{
			return char(RandomNumber(65, 90));
			break;
		}
		case enCharTayp::Digit:
		{
			return char(RandomNumber(48, 57));
			break;
		}
		case enCharTayp::MixChar:
		{
			return GetRandomCharacter((enCharTayp)RandomNumber(1, 3));
			break;
		}
	
		}
	}

	static string GenerateWord(enCharTayp CharType, short Length)
	{
		string Word;
		for (int i = 1; i <= Length; i++) // 1 <= 4 ? | 2 <= 4 ...
		{
			Word += GetRandomCharacter(CharType);
		}
		return Word;
	}

	static string GenerateKey(enCharTayp CharType)
	{
		string Key = "";
		Key = GenerateWord(CharType, 4) + "-";
		Key = Key + GenerateWord(CharType, 4) + "-";
		Key = Key + GenerateWord(CharType, 4) + "-";
		Key = Key + GenerateWord(CharType, 4);
		return Key;
	}

	static void GenerateKeys(short NumberOfKeys , enCharTayp CharType)
	{
		for (int i = 1; i <= NumberOfKeys; i++)
		{
			cout << "Kay [" << i << "] : " << GenerateKey(CharType) << endl;
		}
	}

	static void Swap(int& Num1, int& Num2) {

		int Temp;
		Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;
	}

	static void Swap(double& Num1, double& Num2) {

		double Temp;
		Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;
	}

	static void Swap(string& S1, string& S2) {

		string Temp;
		Temp = S1;
		S1 = S2;
		S2 = Temp;
	}

	static  void Swap(char& A, char& B)
	{
		char Temp;

		Temp = A;
		A = B;
		B = Temp;
	}

	static void Swap(clsDate& Date1, clsDate& Date2) {
		clsDate::DateSwap(Date1, Date2);
	}

	static void FillArrayWithRandomNumbers(int arr[], int arrLength , int from , int to)

	{

		for (int i = 0; i < arrLength; i++)
			arr[i] = RandomNumber(from, to); 
	}

	static void ShuffleArray(int arr[], int arrLength)
	{
		for (int i = 0; i < arrLength; i++)
		{
			Swap(arr[RandomNumber(1, arrLength) - 1], arr[RandomNumber(1, arrLength) - 1]);
		}
	}

	static void ShuffleArray(string arr[], int arrLength)
	{
		for (int i = 0; i < arrLength; i++)
		{
			Swap(arr[RandomNumber(1, arrLength) - 1], arr[RandomNumber(1, arrLength) - 1]);
		}
	}

	static void FillArrayWithRandomWords(string arr[], int arrLength, enCharTayp CharType, int WordLength)
	{

		for (int i = 0; i < arrLength; i++)
			arr[i] = GenerateWord(CharType, WordLength);
	}

	static void FillArrayWithRandomKeys(string arr[], int arrLength, enCharTayp CharType)
	{

		for (int i = 0; i < arrLength; i++)
			arr[i] = GenerateKey(CharType);
	}

	static string Tabs(int short NumberOfTabs) {
		string tab = "";
		for (int i = 0; i < NumberOfTabs; i++)
		{			     
			tab += "	";
		}
		return tab;
	}

	static string EncryptText(string Text, short EncryptionKey = 2)
	{

		for (int i = 0; i <= Text.length(); i++)
		{ 
			Text[i] = char((int)Text[i] + EncryptionKey);
			
		}
		return Text; 
	}

	static string DecryptionText(string Text, short EncryptionKey = 2)
	{
		for (int i = 0; i <= Text.length(); i++)
		{
			Text[i] = char((int)Text[i] - EncryptionKey);
			
		}
		return Text;
	}

	static string NumberToText(int Number)
	{

		if (Number == 0)
		{
			return "";
		}

		if (Number >= 1 && Number <= 19)
		{
			string arr[] = { "", "One","Two","Three","Four","Five","Six","Seven",
		"Eight","Nine","Ten","Eleven","Twelve","Thirteen","Fourteen",
		  "Fifteen","Sixteen","Seventeen","Eighteen","Nineteen" };

			return  arr[Number] + " ";

		}

		if (Number >= 20 && Number <= 99)
		{
			string arr[] = { "","","Twenty","Thirty","Forty","Fifty","Sixty","Seventy","Eighty","Ninety" };
			return  arr[Number / 10] + " " + NumberToText(Number % 10);
		}

		if (Number >= 100 && Number <= 199)
		{
			return  "One Hundred " + NumberToText(Number % 100);
		}

		if (Number >= 200 && Number <= 999)
		{
			return   NumberToText(Number / 100) + "Hundreds " + NumberToText(Number % 100);
		}

		if (Number >= 1000 && Number <= 1999)
		{
			return  "One Thousand " + NumberToText(Number % 1000);
		}

		if (Number >= 2000 && Number <= 999999)
		{
			return   NumberToText(Number / 1000) + "Thousands " + NumberToText(Number % 1000);
		}

		if (Number >= 1000000 && Number <= 1999999)
		{
			return  "One Million " + NumberToText(Number % 1000000);
		}

		if (Number >= 2000000 && Number <= 999999999)
		{
			return   NumberToText(Number / 1000000) + "Millions " + NumberToText(Number % 1000000);
		}

		if (Number >= 1000000000 && Number <= 1999999999)
		{
			return  "One Billion " + NumberToText(Number % 1000000000);
		}
		else
		{
			return   NumberToText(Number / 1000000000) + "Billions " + NumberToText(Number % 1000000000);
		}


	}

};


