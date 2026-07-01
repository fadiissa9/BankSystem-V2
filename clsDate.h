#pragma once
#include<iostream>
#include <iomanip>
#include <string>
#include <vector>
#include"clsString.h"
#pragma warning(disable : 4996)
using namespace std;
class clsDate
{
private:
	short _Day;
	short _Month;
	short _Year;


public:
	clsDate() {
		time_t t = time(0);
		tm* now = localtime(&t);
		_Year = now->tm_year + 1900;
		_Month = now->tm_mon + 1;
		_Day = now->tm_mday;
	}
	clsDate(short Day, short Month, short Year) {
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}
	clsDate(string StringDate) {
		StringToDate(StringDate);
	}
	clsDate(short DayOrdar, short Year) {
		GetDateFromDayOrderInYear(DayOrdar, Year);
	}

	void SetDay(short Day) {
		_Day = Day;
	}
	short GetDay() {
		return _Day;
	}
	__declspec(property(get = GetDay, put = SetDay)) short Day;


	void SetMonth(short Month) {
		_Month = Month;
	}
	short GetMonth() {
		return _Month;
	}
	__declspec(property(get = GetMonth, put = SetMonth)) short Month;


	void SetYear(short Year) {
		_Year = Year;
	}
	short GetYear() {
		return _Year;
	}
	__declspec(property(get = GetYear, put = SetYear)) short Year;


	void StringToDate(string StringDate) {


		vector<string>vDate = clsString::Split(StringDate, "/");

		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[2]);

	}


	static clsDate GetSystemDate()
	{
		//system date
		time_t t = time(0);
		tm* now = localtime(&t);
		short Day, Month, Year;
		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;
		return clsDate(Day, Month, Year);
	}

	static string GetSystemDateTimeString() {

		time_t t = time(0);
		tm* now = localtime(&t);
		short Day, Month, Year, Hour, Minute, Second;

		Year = now->tm_year + 1900;
		Month = now->tm_mon + 1;
		Day = now->tm_mday;
		Hour = now->tm_hour;
		Minute = now->tm_min;
		Second = now->tm_sec;


		return (to_string(Day) + "/" + to_string(Month) + "/"
			+ to_string(Year) + " - "
			+ to_string(Hour) + ":" + to_string(Minute)
			+ ":" + to_string(Second));
	}


	void Print() {

		cout << DateToString() << endl;
	}


	static string DateToString(clsDate Date) {
		return to_string(Date._Day) + "/" + to_string(Date._Month) + "/" + to_string(Date._Year);
	}
	string DateToString() {
		return DateToString(*this);
	}

	static bool isLeapYear(short year) {

		return (year % 400 == 0) || (year % 100 != 0 && year % 4 == 0);

	}
	bool isLeapYear() {
		return isLeapYear(_Year);
	}


	static short NumberOfDaysInAMonth(short year, short month) {

		if (month < 1 || month>12)
			return 0;
		short arrDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return (month == 2) ? (isLeapYear(year) ? 29 : 28) : arrDays[month - 1];

	}
	short NumberOfDaysInAMonth() {
		return NumberOfDaysInAMonth(_Year, _Month);
	}


	static short NumberOfDaysFromTheBeginingOfTheYear(short year, short month, short day) {

		short TotalDays = 0;

		for (int i = 1; i <= month - 1; i++)
		{
			TotalDays += NumberOfDaysInAMonth(year, i);
		}
		TotalDays += day;
		return TotalDays;

	}
	short NumberOfDaysFromTheBeginingOfTheYear() {
		return NumberOfDaysFromTheBeginingOfTheYear(_Year, _Month, _Day);
	}


	static short DaysOrder(short month, short year, short day) {

		short a, m, y;
		a = (14 - month) / 12;
		y = year - a;
		m = month + 12 * a - 2;

		return (day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}
	short DaysOrder() {
		return DaysOrder(_Month, _Year, _Day);
	}


	static string DayName(short DayOrder) {

		string Daysname[7] = { "Sun" ,"Mon" ,"Tue" ,"Wednes" ,"Thurs" ,"Fri" ,"Satur" };

		return Daysname[DayOrder];
	}
	string DayName() {
		return DayName(DaysOrder());
	}


	static string MonthName(short MonthOrder) {

		string MonthName[] = { "Jan" ,"Feb" ,"Mar" ,"Apr" ,"May" ,"Jun" ,"July", "Augst" ,"Sep","Oct","Nov","Dec" };
		return MonthName[MonthOrder - 1];
	}
	string MonthName() {
		return MonthName(_Month);
	}


	static void PrintMonthCalendar(short year, short month) {

		short NumberOfDays;
		NumberOfDays = NumberOfDaysInAMonth(year, month);
		short Cliender = DaysOrder(month, year, 1);

		cout << "_______________" << MonthName(month) << "____________________\n\n";

		printf("   Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

		int i;
		for (i = 0; i < Cliender; i++) {
			printf("     ");
		}
		for (short j = 1; j <= NumberOfDays; j++)
		{
			printf("%5d", j);
			if (++i == 7) {
				i = 0;
				printf("\n");
			}
		}
		cout << "\n______________________________________\n";
	}
	void PrintMonthCalendar() {
		return PrintMonthCalendar(_Year, _Month);
	}


	static void PrintYearCalender(short year) {


		for (int i = 1; i <= 12; i++)
		{
			PrintMonthCalendar(year, i);
			cout << endl << endl;
		}

	}
	void PrintYearCalender() {
		return PrintYearCalender(_Year);
	}


	void GetDateFromDayOrderInYear(short DateOrderInYear, short Year) {

		short RemainingDays = DateOrderInYear;
		_Year = Year;
		_Month = 1;

		while (true) {
			short NumberOfMonth = NumberOfDaysInAMonth(Year, _Month);

			if (NumberOfMonth < RemainingDays)
			{
				RemainingDays -= NumberOfMonth;
				_Month++;
			}
			else
			{
				_Day = RemainingDays;
				break;
			}
		}

	}


	void DateAfterAddingDays(int DaysNumber) {

		short NumberOfMonth = 0;
		int RemainingDays = DaysNumber + NumberOfDaysFromTheBeginingOfTheYear(_Year, _Month, _Day);
		_Month = 1;

		while (true) {

			NumberOfMonth = NumberOfDaysInAMonth(_Year, _Month);

			if (NumberOfMonth < RemainingDays)
			{
				RemainingDays -= NumberOfMonth;
				_Month++;
				if (_Month > 12)
				{
					_Year++;
					_Month = 1;
				}
			}
			else
			{
				_Day = RemainingDays;
				break;
			}

		}

	}


	static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
	{
		return  (Date1.Year < Date2.Year) ? true : ((Date1.Year == Date2.Year) ? (Date1.Month < Date2.Month ? true : (Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false)) : false);
	}
	bool IsDate1BeforeDate2(clsDate Date2)
	{
		//note: *this sends the current object :-) 
		return  IsDate1BeforeDate2(*this, Date2);

	}


	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));

	}
	bool IsDateAfterDate2(clsDate Date2)
	{
		return IsDate1AfterDate2(*this, Date2);
	}


	static bool IsDate1EqualDate2(clsDate Date1, clsDate Date2)
	{
		return  (Date1.Year == Date2.Year) ? ((Date1.Month == Date2.Month) ? ((Date1.Day == Date2.Day) ? true : false) : false) : false;
	}
	bool IsDateEqualDate2(clsDate Date2)
	{
		return  IsDate1EqualDate2(*this, Date2);
	}


	bool IsLastDayInMonth() {

		return NumberOfDaysInAMonth(_Year, _Month) == _Day;
	}


	bool IsLastMonthInYear() {

		return _Month == 12;
	}


	static void DateSwap(clsDate& Date1, clsDate& Date2) {
		clsDate Temp;

		Temp._Year = Date1.Year;
		Temp._Month = Date1.Month;
		Temp._Day = Date1.Day;

		Date1.Year = Date2._Year;
		Date1.Month = Date2._Month;
		Date1.Day = Date2._Day;

		Date2._Year = Temp._Year;
		Date2._Month = Temp._Month;
		Date2._Day = Temp._Day;

	}
	
	void DateSwap(clsDate& Date2) {
		DateSwap(*this ,Date2);
	}

	void IncreaseDateByOneDay() {

		if (IsLastDayInMonth())
		{
			_Day = 1;

			if (IsLastMonthInYear())
			{
				_Year++;
				_Month = 1;
			}
			else
			{
				_Month++;
			}

		}
		else
		{
			_Day++;
		}
	}


	int GetDiffrenceInDays(clsDate Date2, bool IncludeEndDay = false) {

		int Days = 0;
		short SwapFalgValue = 1;
		if (!IsDate1BeforeDate2(Date2))
		{
			DateSwap(Date2);
			SwapFalgValue = -1;
		}

		while (IsDate1BeforeDate2(Date2)) {

			IncreaseDateByOneDay();
			Days++;
		}
		return (IncludeEndDay) ? ++Days * SwapFalgValue : Days * SwapFalgValue;
	}


	//----------------------------------------------------------------------------------

	void IncreaseDateByXDay(int DaysTooAdd) {

		for (int i = 1; i <= DaysTooAdd; i++)
		{
			IncreaseDateByOneDay();
		}

	}

	void IncreaseDateByoneWeek() {

		for (int i = 1; i <= 7; i++)
		{
			IncreaseDateByOneDay();
		}

	}

	void IncreaseDateByXWeek(int WeekToAdd) {

		for (int i = 1; i <= WeekToAdd; i++)
		{
			IncreaseDateByoneWeek();
		}

	}

	void IncreaseDateByOneMonth() {

		if (_Month == 12)
		{
			_Month = 1;
			_Year++;
		}
		else
		{
			_Month++;
		}
		short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(_Year, _Month);

		if (_Day > NumberOfDaysInCurrentMonth)
		{
			_Day = NumberOfDaysInCurrentMonth;
		}


	}

	void IncreaseDateByXMonth(int MonthToAdd) {

		for (int i = 1; i <= MonthToAdd; i++)
		{
			IncreaseDateByOneMonth();
		}

	}

	void IncreaseDateByOneYear() {
		_Year++;

	}

	void IncreaseDateByXYear(int YearToAdd) {

		_Year += YearToAdd;

	}

	void IncreaseDateByOneDecode() {
		_Year += 10;

	}

	void IncreaseDateByXDecode(int DecodeToAdd) {

		_Year += DecodeToAdd * 10;

	}

	void IncreaseDateByOneCentury() {
		_Year += 100;

	}

	void IncreaseDateByOneMillennium() {
		_Year += 1000;

	}


	void DecreaseDateByOneDay() {

		if (_Day == 1)
		{

			if (_Month == 1)
			{
				_Month = 12;
				_Day = 31;
				_Year--;
			}
			else
			{
				_Month--;
				_Day = NumberOfDaysInAMonth(_Year, _Month);
			}
		}

		else
		{
			_Day--;
		}


	}

	void DecreaseDateByXDay(int DaysTooSub) {

		for (int i = 1; i <= DaysTooSub; i++)
		{
			DecreaseDateByOneDay();
		}

	}

	void DecreaseDateByoneWeek() {

		for (int i = 1; i <= 7; i++)
		{
			DecreaseDateByOneDay();
		}

	}

	void DecreaseDateByXWeek(int WeekToAdd) {

		for (int i = 1; i <= WeekToAdd; i++)
		{
			DecreaseDateByoneWeek();
		}

	}

	void DecreaseDateByOneMonth() {

		if (_Month == 1)
		{
			_Month = 12;
			_Year--;
		}
		else
		{
			_Month--;
		}
		short NumberOfDaysInCurrentMonth = NumberOfDaysInAMonth(_Year, _Month);

		if (_Day > NumberOfDaysInCurrentMonth)
		{
			_Day = NumberOfDaysInCurrentMonth;
		}


	}

	void DecreaseDateByXMonth(int MonthToSub) {

		for (int i = 1; i <= MonthToSub; i++)
		{
			DecreaseDateByOneMonth();
		}

	}

	void DecreaseDateByOneYear() {
		_Year--;

	}

	void DecreaseDateByXYear(int YearToSub) {

		_Year -= YearToSub;

	}


	//----------------------------------------------------------------------------------

	short IsEndOfWeek() {

		return DaysOrder() == 6;
	}

	bool IsWeekEnd() {
		short DayIndex = DaysOrder();
		return (DayIndex == 0 || DayIndex == 6);
	}

	bool IsBusinessDay() {
		return !IsWeekEnd();
	}

	short DaysUntilEndOfWeek() {
		return 6 - DaysOrder();
	}

	short DaysUntilEndOfMonth() {

		return NumberOfDaysInAMonth() - _Day + 1;
	}

	short DaysUntilEndOfYear() {

		if (isLeapYear())
		{
			return 366 - NumberOfDaysFromTheBeginingOfTheYear() + 1;
		}
		else {
			return 365 - NumberOfDaysFromTheBeginingOfTheYear() + 1;
		}

	}

	//----------------------------------------------------------------------------------

	void CalculateVacationReturnDate(short VacationDays) {


		while (VacationDays != 0) {

			if (IsBusinessDay())
			{
				VacationDays--;
			}
			IncreaseDateByOneDay();
		}
		while (IsWeekEnd()) {
			IncreaseDateByOneDay();
		}

	}


	static bool IsValid(clsDate Date) {

		return (Date._Month <= 12 && Date._Day <= NumberOfDaysInAMonth(Date.Year,Date.Month));
	}
	
	bool IsValid() {

		return IsValid(*this);
	}


	enum enDateCompare { Before = -1, Equal = 0, After = 1 };

	static enDateCompare CompareDates(clsDate Date1, clsDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enDateCompare::Before;

		if (IsDate1EqualDate2(Date1, Date2))
			return enDateCompare::Equal;

		/* if (IsDate1AfterDate2(Date1,Date2))
			 return enDateCompare::After;*/

			 //this is faster
		return enDateCompare::After;

	}

	enDateCompare CompareDates( clsDate Date2)
	{
		return CompareDates(*this, Date2);
	}


};

