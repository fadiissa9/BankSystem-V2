#pragma once
#include<iostream>
#include<vector>
using namespace std;


class clsString
{
private:
	string _Value;
	
public:

	clsString() {
		_Value = "";
	}
	clsString(string Value) {
		_Value = Value;
		
	}

	void SetValue(string Value) {
		_Value = Value;
	}
	string GetValue() {
		return _Value;
	}

	__declspec(property(get = GetValue, put = SetValue))string Value;


	static short Length(string S1) {
		return S1.length();
	}
	short Length() {
		return _Value.length();
	}

	static short CountWords(string s1) {

		string delim = " ";
		short pos = 0;
		string sWorld;
		short Counter = 0;

		while ((pos = s1.find(delim)) != std::string::npos) {

			sWorld = s1.substr(0, pos);
			if (sWorld != "")
			{
				Counter++;
			}

			s1.erase(0, (pos + delim.length()));
		}
		if (s1 != "")
		{
			Counter++;
		}
		return Counter;
	}
	short CountWords() {
		return CountWords(_Value);
	}


	static void PrintFirstLetterOfEachWord(string S1) {

		bool FirstLatter = true;

		for (int i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && FirstLatter)
			{
				cout << S1[i] << endl;
			}
			FirstLatter = (S1[i] == ' ' ? true : false);

		}

	}
	void PrintFirstLetterOfEachWord() {
		PrintFirstLetterOfEachWord(_Value);
	}
	  

	static string UpperFirstLetterOfEachWord(string S1) {

		bool isUpperCase = true;

		for (int i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && isUpperCase)
			{
				S1[i] = toupper(S1[i]);
			}
			isUpperCase = (S1[i] == ' ' ? true : false);
		}
		return S1;
	}
	void UpperFirstLetterOfEachWord() {
		_Value = UpperFirstLetterOfEachWord(_Value);
	}


	static string LowerFirstLetterOfEachWord(string S1) {

		bool isUpperCase = true;

		for (int i = 0; i < S1.length(); i++)
		{
			if (S1[i] != ' ' && isUpperCase)
			{
				S1[i] = tolower(S1[i]);
			}
			isUpperCase = (S1[i] == ' ' ? true : false);
		}
		return S1;
	}
	void LowerFirstLetterOfEachWord() {
		_Value = LowerFirstLetterOfEachWord(_Value);
	}


	static string UpperAllString(string S1) {

		for (int i = 0; i < S1.length(); i++)
		{
			S1[i] = toupper(S1[i]);
		}

		return S1;
	}
	void UpperAllString() {
		_Value = UpperAllString(_Value);
	}


	static string LowerAllString(string S1) {

		for (int i = 0; i < S1.length(); i++)
		{
			S1[i] = tolower(S1[i]);
		}

		return S1;
	}
	void LowerAllString() {
		_Value = LowerAllString(_Value);
	}


	static char InvertLetterCase(char char1) {
		return isupper(char1) ? tolower(char1) : toupper(char1);
	}


	static string InvertAllStringCase(string s1) {

		for (int i = 0; i < s1.length(); i++)
		{
			s1[i] = InvertLetterCase(s1[i]);

		}

		return s1;
	}
	void InvertAllStringCase() {
		_Value = InvertAllStringCase(_Value);
	}

	enum enWhatToCount { SmallLetters = 0, CapitalLetters = 1, All = 3 };

	static short CountLetters(string S1, enWhatToCount WhatToCount = enWhatToCount::All)
	{


		if (WhatToCount == enWhatToCount::All)
		{
			return S1.length();
		}

		short Counter = 0;

		for (short i = 0; i < S1.length(); i++)
		{

			if (WhatToCount == enWhatToCount::CapitalLetters && isupper(S1[i]))
				Counter++;


			if (WhatToCount == enWhatToCount::SmallLetters && islower(S1[i]))
				Counter++;


		}

		return Counter;

	}


	static short CountSmallLetter(string s1) {
		int Counter = 0;

		for (int i = 0; i < s1.length(); i++)
		{
			if (islower(s1[i])) {
				Counter++;
			}
		}
		return Counter;
	}
	short CountSmallLetter() {
		return CountSmallLetter(_Value);
	}


	static short CountUpperLetter(string s1) {
		int Counter = 0;

		for (int i = 0; i < s1.length(); i++)
		{
			if (isupper(s1[i])) {
				Counter++;
			}
		}
		return Counter;
	}
	short CountUpperLetter() {
		return CountUpperLetter(_Value);
	}


	static short CountSpecificLetter(string s1, char c) {

		short Counter = 0;
		s1 = LowerAllString(s1);
		c = tolower(c);
		for (int i = 0; i < s1.length(); i++)
		{
			if (s1[i] == c)
			{
				Counter++;
			}
		}
		return Counter;
	}
	short CountSpecificLetter(char C) {
		return CountSpecificLetter(_Value, C);
	}


	static bool IsVowelChar(char c) {
		c = tolower(c);
		return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
	}

	static short VowelCount(string s1) {

		int counter = 0;

		for (int i = 0; i < s1.length(); i++)
		{


			if (IsVowelChar(s1[i])) {
				counter++;
			}
		}
		return counter;
	}
	short VowelCount() {
		return VowelCount(_Value);
	}


	static void PrintVowels(string s1) {

		int counter = 0;

		for (int i = 0; i < s1.length(); i++)
		{


			if (IsVowelChar(s1[i])) {
				cout << s1[i] << "   ";
			}
		}

	}
	void PrintVowels() {
		return PrintVowels(_Value);
	}


	static void PrintEachWordInString(string s1) {

		string delim = " ";
		short pos = 0;
		cout << "\nYour string world is:\n\n";
		string sWorld;

		while ((pos = s1.find(delim)) != std::string::npos) {

			sWorld = s1.substr(0, pos);
			if (sWorld != "")
			{
				cout << sWorld << endl;
			}

			s1.erase(0, (pos + delim.length()));
		}
		if (s1 != "")
		{
			cout << s1 << endl;
		}

	}
	void PrintEachWordInString() {
		return PrintEachWordInString(_Value);
	}


	static vector<string> Split(string s1, string delim) {

		vector<string> vString;
		short pos = 0;
		string word;

		while ((pos = s1.find(delim)) != std::string::npos) {

			word = s1.substr(0, pos);

			if (word != "") {

				vString.push_back(word);

			}
			s1.erase(0, pos + delim.length());
		}

		if (s1 != "") {
			vString.push_back(s1);
		}
		return vString;
	}
	vector<string> Split(string delim) {

		return Split(_Value, delim);
	}


	static string TrimLeft(string s1) {

		for (int i = 0; i < s1.length(); i++)
		{
			if (s1[i] != ' ') {
				return s1.substr(i, s1.length() - 1);
			}
		}
		return "";
	}
	void TrimLeft() {
		_Value = TrimLeft(_Value);
	}


	static string TrimRight(string s1) {

		for (int i = s1.length() - 1; i >= 0; i--)
		{
			if (s1[i] != ' ') {
				return s1.substr(0, 1 + i);
			}
		}
		return "";
	}
	void TrimRight() {
		_Value = TrimRight(_Value);
	}


	static string Trim(string s1) {
		return TrimLeft(TrimRight(s1));
	}
	void Trim() {
		_Value = Trim(_Value);
	}


	static string ReplaceWord(string S1, string StringToReplace, string sRepalceTo, bool MatchCase = true)
	{

		vector<string> vString = Split(S1, " ");

		for (string& s : vString)
		{

			if (MatchCase)
			{
				if (s == StringToReplace)
				{
					s = sRepalceTo;
				}

			}
			else
			{
				if (LowerAllString(s) == LowerAllString(StringToReplace))
				{
					s = sRepalceTo;
				}

			}

		}

		return JoinString(vString, " ");
	}
	string ReplaceWord(string StringToReplace, string sRepalceTo)
	{
		return ReplaceWord(_Value, StringToReplace, sRepalceTo);
	}

	static string RemovePunctuations(string s1) {

		string s2 = "";

		for (int i = 0; i < s1.length(); i++)
		{
			if (!ispunct(s1[i]))
			{

				s2 += s1[i];
			}

		}

		return s2;
	}
	void RemovePunctuations() {
		_Value = RemovePunctuations(_Value);
	}


	static string JoinString(vector<string> vString, string Delim)
	{

		string S1 = "";

		for (string& s : vString)
		{
			S1 = S1 + s + Delim;
		}

		return S1.substr(0, S1.length() - Delim.length());


	}


	static string JoinString(string arrString[], short Length, string Delim)
	{

		string S1 = "";

		for (short i = 0; i < Length; i++)
		{
			S1 = S1 + arrString[i] + Delim;
		}

		return S1.substr(0, S1.length() - Delim.length());

	}


	static string ReverseWordsInString(string S1)
	{

		vector<string> vString;
		string S2 = "";

		vString = Split(S1, " ");

		// declare iterator
		vector<string>::iterator iter = vString.end();

		while (iter != vString.begin())
		{

			--iter;

			S2 += *iter + " ";

		}

		S2 = S2.substr(0, S2.length() - 1); //remove last space.

		return S2;
	}
	void ReverseWordsInString()
	{
		_Value = ReverseWordsInString(_Value);
	}


};

