#include <algorithm>
#include <vector>
#include <iostream>
using namespace std;



int main() {
	vector<int> vec;
	int n;
	cin >> n;
	for (int i = 0; i < n; i++) {
		vec.push_back(rand() % 100);
	}
	for (int i : vec) {
		cout << i << "";
	}
	int r;
	cin >> r;
	auto it = find(vec.begin(), vec.end(), r);
	if (it != vec.end()) {
		cout << *it;
	}
	else {
		cout << "Not found";
	}
	int c = count_if(vec.begin(), vec.end(), [](int i) {
		return i % 3 == 0;
		});
	cout << c;
	sort(vec.begin(), vec.end());

	bool find(vector<int> &vec, int bg, int end, int r) {
		if (*vec.end() == r) {
			return true;
		}
	}

}

