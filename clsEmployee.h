#pragma once

#include <iostream>
#include "clsPerson.h";
using namespace std;



class clsEmployee : public clsPerson {

private:
	string _Title;
	string _Department;
	float _Salary;

public:

	clsEmployee(string FirstName, string LastName, string Email, string Phone, string Title, string Department, float Salary)
		: clsPerson(FirstName, LastName, Email, Phone) {

		_Title = Title;
		_Department = Department;
		_Salary = Salary;
	}

	void SetTitle(string Title) {
		_Title = Title;
	}
	string Title()
	{
		return _Title;
	}

	void SetDepartment(string Department)
	{
		_Department = Department;
	}
	string Department()
	{
		return _Department;
	}

	void SetSalary(float Salary)
	{
		_Salary = Salary;
	}

	float Salary()
	{
		return _Salary;
	}

	void Print() {
		cout << "\n\nInfo:\n";
		cout << "----------------------------------\n";

		cout << "FirstName : " << FirstName << endl;
		cout << "LastName  : " << LastName << endl;
		cout << "FullName  : " << FullName() << endl;
		cout << "Email     : " << Email << endl;
		cout << "Phone     : " << Phone << endl;
		cout << "Title     : " << _Title << endl;
		cout << "Department: " << _Department << endl;
		cout << "Salary    : " << _Salary << endl;
		cout << "----------------------------------\n";
		//clsPerson::Print(); لمنادات الطباعة القديمة
	}
};
