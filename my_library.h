#pragma once
#include <iostream>
using namespace std;

namespace mylib {

	int read_number() {
		int num;
		cin >> num;
		while (cin.fail()) {
			cin.clear();
			cin.ignore(std::numeric_limits < std::streamsize >::max(), '\n');
			cout << "invalid input try again : ";
			cin >> num;
		}
		return num;
	}

	int get_positive_number() {
		int num;
		do {
			cout << " enter positive number : ";
			num = read_number();
		} while (num <= 0);
		return num;
	}

	int get_number_in_range(int from, int to) {
		int num;
		do {
			cout << "enter number between " << from << " and " << to << " : ";
			num = read_number();
		} while (!(num >= from && num <= to));
		return num;
	}

	int get_random_number(int from, int to) {
		return from + rand() % (to - from + 1);
	}

}
